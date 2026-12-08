from elftools.elf.elffile import ELFFile
from hashlib import sha256
import json
import math
import os
import random
import subprocess as sp

from openblas import prepare as openblas
from vlc import cases as vlc_cases


def group(r,w,base,build,lib,ice,flags,save,config,cases):
    def get(*args):
        return sp.check_output(args,text=True).strip()
    def run(*args):
        sp.run(args,check=True)
    rd = lambda f: json.loads(f.read_bytes())
    source = rd(r/"source.json")
    assert tuple(source) == ("base","wide","wide_held","isolated")
    save("cpu",json.loads(get("lscpu","--json")))
    blas,blas_meta = openblas(w,rd(r/"openblas.json"))
    vlc,vlc_meta = vlc_cases(w,rd(r/"vlc.json"))
    names = ("vlc-avcodec-avx2","vlc-x264-sse2","openblas-i386-core2","openblas-i386-nehalem")
    selected = {k:(blas|vlc)[k] for k in names}
    save("inputs",dict(openblas=blas_meta,vlc=vlc_meta))
    wrappers = ["-Wl,--wrap="+n for n in ("X86_get_op_access","X86_option","X86_postprinter",
                "X86_scanNativeBatch","X86_decodeRegisterFallback32","X86_decodeATT32VectorMiss")]
    wrappers.append("-Wl,-T,"+str(base/"arch/X86/X86PrinterAccess.ld"))
    dialects = ("intel","att")
    for route in dialects:
        run("clang++","-O3","-DNDEBUG","-std=c++17","-I",base,"-I",base/"include",
            "-c",r/(route+"-driver.cpp"),"-o",w/(route+".o"))
    images = {}
    legacy = {}
    for tag,node in source.items():
        run("git","-C",base,"read-tree","--reset","-u","HEAD")
        patch = r/(tag+".patch")
        assert sha256(patch.read_bytes()).hexdigest() == node["sha256"]
        if patch.stat().st_size:
            run("git","-C",base,"apply","--index",patch)
        assert get("git","-C",base,"write-tree")==node["tree"]
        run("cmake","--build",build,"--parallel","4","--target","capstone_static","capstone_x86_printer_access")
        helper, = build.rglob("libcapstone_x86_printer_access.a")
        for route in dialects:
            run("clang++",w/(route+".o"),lib,*flags,helper,*wrappers,"-o",w/(route+"-"+tag))
        with (w/("intel-"+tag)).open("rb") as f:
            elf = ELFFile(f)
            sections = {s.name:[s["sh_addr"],s["sh_size"],sha256(s.data()).hexdigest()]
                        for s in elf.iter_sections() if s["sh_flags"]&4}
            names = ("__wrap_X86_decodeRegisterFallback32","writeIntel32Vector","writeVex32IndexedMemory",
                    "writeIntel32Vex3Lane","X86_writeDisplacement","writeIntel32Vex2ShortMove")
            symbols = {}
            for s in elf.get_section_by_name(".symtab").iter_symbols():
                if s.name not in names or not s["st_size"]:
                    continue
                body = elf.get_section(s["st_shndx"])
                address,size = s["st_value"],s["st_size"]
                offset = address-body["sh_addr"]
                symbols[s.name] = [address,size,sha256(body.data()[offset:offset+size]).hexdigest()]
            assert set(symbols) == set(names)
            images[tag] = dict(sections=sections,symbols=symbols)
            text = elf.get_section_by_name(".cs_x86_legacy32_memory")
            legacy[tag] = text["sh_addr"],text.data()
    save("images",images)
    for tag in images:
        orig,after = (images[k]["sections"] for k in ("base",tag))
        assert orig.keys()==after.keys()
        assert all(orig[k][:2]==after[k][:2] for k in orig)
    for name in ("writeVex32IndexedMemory","writeIntel32Vex3Lane","X86_writeDisplacement"):
        assert images["wide"]["symbols"][name][0]+768 == images["wide_held"]["symbols"][name][0]
        assert images["wide_held"]["symbols"][name] == images["base"]["symbols"][name]
    assert images["wide"]["symbols"]["writeIntel32Vex2ShortMove"] == images["wide_held"]["symbols"]["writeIntel32Vex2ShortMove"]
    changed = [k for k,v in images["wide"]["sections"].items() if v != images["wide_held"]["sections"][k]]
    assert set(changed) == {".cs_x86_intel32_vector",".cs_x86_legacy32_memory"}, changed
    # The identical SSE fallback still calls the displacement writer after
    # we restore its address. Verify that only the rel32 operands changed.
    target = "X86_writeDisplacement"
    address,a = legacy["wide"]
    address1,b = legacy["wide_held"]
    assert address==address1 and len(a)==len(b)
    first = images["wide"]["symbols"][target][0]
    second = images["wide_held"]["symbols"][target][0]
    cover = set()
    callsites = []
    for pos in range(len(a) - 4):
        if a[pos]!=b[pos] or a[pos] not in (0xe8,0xe9):
            continue
        end=address+pos+5
        old=int.from_bytes(a[pos+1:pos+5],"little",signed=True)
        new=int.from_bytes(b[pos+1:pos+5],"little",signed=True)
        if (end+old,end+new)==(first,second):
            callsites.append(hex(address+pos))
            cover.update(range(pos+1,pos+5))
    assert callsites and all(i in cover for i,(x,y) in enumerate(zip(a,b)) if x!=y)
    save("placement-proof",dict(rel32_calls=callsites,before=first,after=second))
    controls = {}
    affinity = ("setarch","x86_64","-R")
    for name,(buf,index,bits) in selected.items():
        for route in dialects:
            if route=="att" and "avcodec" not in name:
                continue
            for mode in (1,2):
                key = f"{name}/{route}/{mode}"
                order = list(source)
                def play(tag,n):
                    data=list(map(int,get(*affinity,w/(route+"-"+tag),"private",str(mode),str(n),buf,index,bits).split()))
                    assert len(data)==6 and min(data[:2])>0
                    return data
                first={k:play(k,1) for k in order}
                assert len({tuple(v[2:]) for v in first.values()})==1, key
                reps=max(1,math.ceil(9e6/min(v[0] for v in first.values())))
                records={k:play(k,reps)[2:] for k in order}
                assert len({tuple(v) for v in records.values()})==1,key
                rng=random.Random(key+os.environ["GITHUB_RUN_ID"]+os.environ["RUNNER_NAME"])
                blocks=[]
                for _ in range(19):
                    rng.shuffle(order)
                    block={k:[0,0] for k in order}
                    for tag in order+order[::-1]:
                        row=play(tag,reps)
                        assert row[2:]==records[tag]
                        for c in (0,1):
                            block[tag][c]+=row[c]
                    blocks.append(block)
                controls[key]=dict(reps=reps,records=records,blocks=blocks)
    save("timings",controls)
    assert len(controls)==10
    save("complete",dict(complete=True,source=source))
