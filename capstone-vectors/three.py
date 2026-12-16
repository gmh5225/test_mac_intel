from elftools.elf.elffile import ELFFile
from hashlib import sha256
import json
import math
import os
import random
import shutil
import subprocess as sp

from openblas import prepare as openblas
from vlc import cases as vlc_cases


def group(r, w, base, build, lib, ice, flags, save, config, cases):
    def run(*args):
        sp.run(args, check=True)

    def get(*args):
        return sp.check_output(args, text=True).strip()

    read = lambda p: json.loads(p.read_bytes())
    source = read(r / "source.json")
    assert tuple(source) == ("base","entry")
    save("cpu", json.loads(get("lscpu", "--json")))
    blas, blas_meta = openblas(w, read(r / "openblas.json"))
    selected={k:cases[k+'/0'][1:] for k in ('putty-complete','libmvec-amd64','putty-32-0.85')}
    selected['openblas-i386-core2']=blas['openblas-i386-core2']
    save('inputs',blas_meta)
    for tag,node in source.items():
        assert get("git","-C",base,"write-tree")==node["from_tree"]
        patch = r / (tag + ".patch")
        assert sha256(patch.read_bytes()).hexdigest()==node["sha256"]
        if patch.stat().st_size:run('git','-C',base,'apply','--index',patch)
        assert get('git','-C',base,'write-tree')==node["tree"]
    wrappers = ["-Wl,--wrap=" + n for n in ("X86_get_op_access", "X86_option", "X86_postprinter",
                "X86_scanNativeBatch", "X86_decodeRegisterFallback32", "X86_decodeATT32VectorMiss", "cs_option")]
    wrappers.append("-Wl,-T," + str(base / "arch/X86/X86PrinterAccess.ld"))
    dialects = ("intel",)
    drivers = ["clang++", "-O3", "-DNDEBUG", "-std=c++17", "-I", base, "-I", base / "include"]
    for route in dialects:
        run(*drivers, "-DBOUNDED_TEXT_SIZE", "-c", r / (route + "-driver.cpp"), "-o", w / (route + ".o"))
    run(*drivers, r / "gas.cpp", ice, *flags, "-o", w / "gas")
    save('origins',{name:[sha256(a.read_bytes()).hexdigest(),sha256(b.read_bytes()).hexdigest(),int(bits)]for name,(a,b,bits)in selected.items()})
    def build_one(output):
        run('cmake','--build',build,'--parallel','4','--target','capstone_static','capstone_x86_printer_access')
        helper, = build.rglob('libcapstone_x86_printer_access.a')
        interpose = ['-Wl,--wrap=X86_getInstructionAfterExtensions','-Wl,--wrap=X86_get_insn_id']
        run("clang++",w/'intel.o',lib,*flags,helper,*wrappers,*interpose,'-o',output)
    exe=w/'base-standard'
    build_one(exe)
    digest=sha256(exe.read_bytes()).hexdigest()
    assert digest=='6f63418e0e2b31965ec046c63ea68a5eb2887daacd1105a0eb5a42f8ce551ff9'
    helper, = build.rglob('libcapstone_x86_printer_access.a')
    interpose = ['-Wl,--wrap=X86_getInstructionAfterExtensions','-Wl,--wrap=X86_get_insn_id']
    run(*drivers, "-DBOUNDED_TEXT_SIZE","-c",r/"positions.cpp","-o",w/"positions.o")
    run(*drivers,"-c",r/"clear.cpp","-o",w/"clear.o")
    run("clang++",w/"positions.o",w/"clear.o",lib,*flags,helper,*wrappers,*interpose,"-Wl,--wrap=memset","-o",w/"probe")
    body=get("objdump","-dr",w/"clear.o")
    assert "rep stos"not in body and "vmov"in body and "__real_memset" in body
    save("writer",dict(probe=sha256((r/"clear.cpp").read_bytes()).hexdigest(),object=sha256((w/"clear.o").read_bytes()).hexdigest(),code=body.replace(str(w),"[build]")))
    save("identity",dict(original=digest,probe=sha256((w/"probe").read_bytes()).hexdigest()))
    def path(exe,name):
        with exe.open('rb')as f:
            elf=ELFFile(f);sym,=elf.get_section_by_name('.symtab').get_symbol_by_name(name)
            sec=elf.get_section(sym['st_shndx'])
            i=sym['st_value']-sec['sh_addr'];n=sym['st_size']
            return [sym['st_value'],n]
    maps={name:[path(e,name)for e in (exe,w/'probe')]for name in ['tryScalarOutput64','X86_disasmIterIntelPrepared64','X86_writeMemoryOutput','writeIntel32Vector','tryOutput32']}
    assert all(a[1]==b[1]for a,b in maps.values())
    save("layout",maps)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    os.environ["ORDER_SEED"]=str(int(os.environ['GITHUB_RUN_ID'])+int(sha256(os.environ['RUNNER_NAME'].encode()).hexdigest()[:5],16))
    sample={}
    for key,(buf,index,bits)in selected.items():
        def once(name,reps):
            return get("setarch","x86_64","-R",w/name,"capstone","2",str(reps),buf,index,bits)
        ref=list(map(int,once('base-standard',1).split()))
        reps=max(1,math.ceil(5500000/ref[0]))
        timed=list(map(int,once('base-standard',reps).split()))
        rows=[list(map(int,line.split())) for line in once("probe",reps).splitlines()]
        header,one=rows[:2]
        assert header[4]==624 and ref[2:]==one
        kinds=1+max(z[2]//8192 for z in rows[2:])
        assert kinds in (5,8)
        expected={pos+k*8192 for k in range(kinds)for pos in (4096,0,3472,3488,3680,3840,4080)}
        blocks=[{}for i in range(19)]
        for i,order,pos,cpu,wall,boundaries,values in rows[2:]:
            assert min(cpu,wall)>0 and [boundaries,values]==timed[4:]
            slot=blocks[i].setdefault(pos,[])
            assert len(slot)==order
            slot.append([cpu,wall])
        assert all(set(block)==expected and all(len(pair)==2 for pair in block.values())for block in blocks)
        sample[key]=dict(header=header,reference=ref,timed=timed,repetitions=reps,blocks=blocks)
        save('samples',sample)
    save('complete',dict(complete=True,source=source))
