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
    run('cmake','-S',build.parent/'project','-B',build,'-DCMAKE_C_FLAGS=-gline-tables-only')
    sym=w/'symbolized'
    build_one(sym)
    from pc_profile import attribute,loadable_code
    def code_rows(f):
        return {k:[addr,len(data),sha256(data).hexdigest()] for k,(addr,data)in loadable_code(f).items()}
    actual,debug=code_rows(exe),code_rows(sym)
    changes=[k for k in set(actual)|set(debug) if actual.get(k)!=debug.get(k)]
    save('identity',dict(sha=digest,actual=actual,debug=debug,changes=changes))
    if not changes:
        exe.unlink();sym.rename(exe)
    attribute(r,w,selected,w/'gas',save)
    save("complete",dict(complete=True,source=source))
