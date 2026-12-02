"""Restore the shared iterator address in the original PE32 Intel and AT&T clients."""
import hashlib
import json
import math
import os
import platform
import random
import shutil
import signal
import subprocess as sp
from fixed_program import FixedProgram
from writer_layout import capture

def collect(r,w,src,build,lib,iced,flags,save,manifest,cases):
    def run(*args):
        return sp.check_output(args,text=True).strip()
    read = lambda f: json.loads(f.read_bytes())
    host = platform.machine()
    expected = read(r/"expected.json")[host]
    candidate = read(r/"once.json")
    run("clang++","-O3","-DNDEBUG","-std=c++17","-I",src,"-I",src/"include","-c",r/"att-driver.cpp","-o",w/"att.o")
    def link(stage):
        outputs={}
        for kind,obj in (("att","att.o"),("score","driver.o")):
            exe=w/(kind+"-"+stage)
            run("clang++",w/obj,lib,iced,*flags,"-o",exe)
            if stage!="witness":
                shutil.copyfile(exe,w/(exe.name+"-copy"))
            outputs[kind]=capture(exe)
        return outputs
    def rebuild():
        run("cmake","--build",build,"--target","capstone_static","--parallel","4")
    layouts={"base":link("base")}
    assert layouts["base"]==expected["base"]
    patch=r/"once.patch"
    assert hashlib.sha256(patch.read_bytes()).hexdigest()==candidate["sha256"]
    run("git","-C",src,"apply","--index",patch)
    assert run("git","-C",src,"write-tree")==candidate["tree"]
    rebuild()
    layouts["once"]=link("once")
    assert layouts["once"]==expected["once"]
    addr=lambda image:image["functions"]["cs_disasm_iter"][0][1]
    deltas={addr(layouts["base"][kind])-addr(layouts["once"][kind]) for kind in ("att","score")}
    assert len(deltas)==1
    delta=deltas.pop()
    assert delta=={"x86_64":1024,"aarch64":768}[host]
    source=src/"arch/X86/X86DisassemblerDecoder.c"
    original=source.read_text()
    start=original.index("bool X86_getInstructionScanResult(csh ud,")
    pos=original.index("\n{",start)+2
    units=delta//4 if host=="aarch64" else delta
    for stage,op in (("matched","nop"),("witness","brk #0" if host=="aarch64" else "int3")):
        block=f'\n\t__asm__ volatile (".rept {units}\\n\\t{op}\\n\\t.endr");'
        source.write_text(original[:pos]+block+original[pos:])
        rebuild()
        layouts[stage]=link(stage)
    def coords(image):
        return {k:[s[:3] for s in z] for k,z in image["functions"].items()}
    matched={}
    for kind in ("att","score"):
        base=layouts["base"][kind]; restored=layouts["matched"][kind]; witness=layouts["witness"][kind]
        assert addr(base)==addr(restored)==addr(witness)
        assert coords(restored)==coords(witness)
        assert {k:z[:2] for k,z in restored["sections"].items()}=={k:z[:2] for k,z in witness["sections"].items()}
        matched[kind]={k:coords(restored).get(k)==v for k,v in coords(base).items()}
    save("placement",dict(layouts=layouts,matched=matched,bytes=delta,source=candidate))
    from profile_client import run as profile_client
    profile_client(r,w,cases,save,layouts,read(r/'images-to-profile.json'))
