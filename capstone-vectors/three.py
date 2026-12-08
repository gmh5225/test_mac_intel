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
    assert tuple(source) == ("base","suffix","both","inline_suffix","inline_rep")
    save("cpu",json.loads(get("lscpu","--json")))
    blas,blas_meta = openblas(w,rd(r/"openblas.json"))
    vlc,vlc_meta = vlc_cases(w,rd(r/"vlc.json"))
    names = ("vlc-avcodec-avx2","vlc-x264-sse2","openblas-i386-nehalem","vlc-swscale-avx2")
    selected = {k:(blas|vlc)[k] for k in names}
    selected["libmvec-amd64"] = cases["libmvec-amd64/0"][1:]
    save("inputs",dict(openblas=blas_meta,vlc=vlc_meta))
    wrappers = ["-Wl,--wrap="+n for n in ("X86_get_op_access","X86_option","X86_postprinter",
                "X86_scanNativeBatch","X86_decodeRegisterFallback32","X86_decodeATT32VectorMiss")]
    wrappers.append("-Wl,-T,"+str(base/"arch/X86/X86PrinterAccess.ld"))
    dialects = ("intel","att")
    for route in dialects:
        run("clang++","-O3","-DNDEBUG","-std=c++17","-I",base,"-I",base/"include",
            "-c",r/(route+"-driver.cpp"),"-o",w/(route+".o"))
    images = {}
    payloads = {}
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
        images[tag] = {}
        payloads[tag] = {}
        for route in dialects:
            with (w/(route+"-"+tag)).open("rb") as f:
                elf = ELFFile(f)
                sections = {s.name:[s["sh_addr"],s["sh_size"],sha256(s.data()).hexdigest()]
                            for s in elf.iter_sections() if s["sh_flags"]&2}
                owner, = [s for s in elf.get_section_by_name(".symtab").iter_symbols()
                           if s.name=="X86_decodeATT32Record" and s["st_size"]]
                sec = elf.get_section(owner["st_shndx"])
                offset = owner["st_value"] - sec["sh_addr"]
                assert sec.name==".cs_x86_operand_access_text"
                images[tag][route] = dict(sections=sections,size=owner["st_size"],
                                          address=owner["st_value"],offset=offset)
                payloads[tag][route] = sec.data()
    owned = ".cs_x86_operand_access_text"
    for tag,phase in images.items():
        for route,client in phase.items():
            orig=images["base"][route]
            a,b = orig["sections"],client["sections"]
            changed={k for k in a if a[k]!=b[k]}
            only=changed <= {owned,".eh_frame",".eh_frame_hdr"}
            fixed=all(a[k][:2]==b[k][:2] for k in a)
            prior=orig["offset"]
            prefix=payloads["base"][route][:prior]==payloads[tag][route][:prior]
            tail=prior+orig["size"]
            suffix=payloads["base"][route][tail:]==payloads[tag][route][tail:]
            client["proof"] = dict(changes=sorted(changed),same_section_placement=fixed,
                                    precise_owner=only and prefix and suffix,
                                    same_writer_entry=orig["address"]==client["address"],
                                    nonoverlap=set(a)==set(b))
    save("images",images)
    controls = {}
    affinity = ("setarch","x86_64","-R")
    for name,(buf,index,bits) in selected.items():
        for route in dialects:
            if route=="intel" and name not in ("vlc-avcodec-avx2","openblas-i386-nehalem","libmvec-amd64"):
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
    assert len(controls)==16
    save("complete",dict(complete=True,source=source))
