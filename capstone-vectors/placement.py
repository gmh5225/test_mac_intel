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
    panels={
        "att":[(api,name,mode) for api in ("capstone","private") for name in ("putty-32-0.85","openssl-ifma") for mode in (1,2)]
              +[(api,"putty-complete",2) for api in ("capstone","private")],
        "score":[("capstone",name,mode) for name in ("putty-32-0.85","jpeg-avx2-i386") for mode in (1,2)]}
    observations={}
    affinity=["setarch",host,"-R"]
    for kind,entries in panels.items():
        target=FixedProgram(w,kind,save)
        for api,name,mode in entries:
            _,binary,index,bits=cases[name+"/"+str(mode)]
            key="/".join((kind,api,name,str(mode)))
            def command(exe,reps):
                return [*affinity,exe,api,str(mode),str(reps),binary,index,bits]
            def visit(tag,reps):
                values=list(map(int,run(*command(target.select(tag),reps)).split()))
                assert len(values)==6 and min(values[:3])>0
                return values
            original_time=visit("base",1)
            witness=sp.run(command(w/(kind+"-witness"),1),text=True,capture_output=True)
            if witness.returncode==-signal.SIGTRAP:
                observations[key]=dict(witness_entered=True,signal=witness.returncode)
                save("observations",observations)
                continue
            witness.check_returncode()
            assert list(map(int,witness.stdout.split()))[2:]==original_time[2:]
            tags=[s+c for s in ("base","once","matched") for c in ("","-copy")]
            once={t:visit(t,1) for t in tags}
            assert all(v[2:]==original_time[2:] for v in once.values())
            reps=max(1,math.ceil(9e6/min(v[0] for v in once.values())))
            truth=visit("base",reps)[2:]
            blocks=[]
            seed=key+os.environ["GITHUB_RUN_ID"]+os.environ.get("RUNNER_NAME",host)
            rng=random.Random(seed)
            for _ in range(23):
                rng.shuffle(tags)
                block={}
                for t in tags+tags[::-1]:
                    v=visit(t,reps)
                    assert v[2:]==truth
                    counters=block.setdefault(t,[0,0])
                    counters[0]+=v[0];counters[1]+=v[1]
                blocks.append(block)
            observations[key]=dict(witness_entered=False,seed=seed,single=original_time[2:],checks=truth,reps=reps,blocks=blocks)
            save("observations",observations)
    assert len(observations)==14
    save("complete",dict(complete=True,source=candidate,host=host,bytes=delta,matched=matched))

