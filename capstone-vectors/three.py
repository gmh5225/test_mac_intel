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
    selected.update({k:v for k,v in blas.items() if k.startswith('openblas-amd64-')})
    selected["openssl-expanded"]=cases["openssl-expanded/0"][1:]
    del selected['putty-32-0.85']
    assert len(selected)==6
    save('inputs',blas_meta)
    for tag_stage,node in source.items():
        tag=tag_stage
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
        assert len(digest)==64
        run(*drivers, "-DBOUNDED_TEXT_SIZE","-c",r/"counts.cpp","-o",w/"counts.o")
        helper, = build.rglob('libcapstone_x86_printer_access.a')
        probes=['X86_decodeOutputMiss64','X86_decodeIntel64ScalarMiss','cs_decode_full_insn',
            'X86_decodeOutputMiss32','X86_writeVectorOutput','X86_writeLegacyVectorOutput32','X86_writeMemoryOutput','X86_writeVexOutputMiss','cs_disasm_iter_default','X86_decodeEarlyEVEXScan']
        interpose = ['-Wl,--wrap='+n for n in ['X86_getInstructionAfterExtensions','X86_get_insn_id']+probes]
        probe=w/'probe'
        run("clang++",w/"counts.o",lib,*flags,helper,*wrappers,*interpose,"-o",probe)
        save('identity' if tag_stage=='entry' else 'base-identity',dict(sha=digest,probe=sha256(probe.read_bytes()).hexdigest(),edges=probes))
        stats={}
        for name,(buf,index,bits)in selected.items():
            for m in ((0,1,2) if tag_stage=="entry" else (0,)):
                tag=name+'/'+str(m)
                for engine in (('capstone','private') if m else ('capstone',)):
                    args=[engine,str(m),'1',buf,index,bits]
                    expected=list(map(int,get(exe,*args).split()[2:]))
                    rows=get(probe,*args).splitlines()
                    assert list(map(int,rows[0].split()[2:]))==expected
                    groups=[]
                    for row in rows[1:]:
                        path,lead,op,mem,count=row.split('\t')
                        groups.append([int(path),lead,op,int(mem),int(count)])
                    record=dict(fields=expected,groups=groups)
                    if engine=='capstone':stats[tag]=record
                    else:assert stats[tag]==record
                save('samples' if tag_stage=='entry' else 'scans-base',stats)
    save("complete",dict(complete=True,source=source))
