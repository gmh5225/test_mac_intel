from pathlib import Path
import hashlib
import io
import json
import math
import os
import platform
import random
import shutil
import subprocess as sp

from elftools.elf.elffile import ELFFile
from bolt_training import fetch
from profile_corpus import deb_binary
from openblas import prepare as openblas
from vlc import cases as vlc_cases

def group(r,w,base,build,lib,ice,flags,save,config,cases):
    read=lambda p:json.loads(p.read_bytes())
    sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
    run=lambda *args,**kwargs:sp.run(args,check=True,**kwargs)
    get=lambda *args,**kwargs:sp.check_output(args,text=True,**kwargs).strip()
    reports={}
    native=platform.machine()
    assert native=="x86_64"
    save("cpu",json.loads(get("lscpu","--json")))
    affinity=["setarch",native,"-R"]
    initial=next(s.split("=",1)[1] for s in (build/"CMakeCache.txt").read_text().splitlines()
                 if s.startswith("CMAKE_C_FLAGS:STRING="))
    compiler=get("clang","-dumpversion").split(".")[0]
    profdata=shutil.which("llvm-profdata-"+compiler) or shutil.which("llvm-profdata")
    assert profdata and ("version "+compiler+".") in get(profdata,"--version")
    configure=lambda flag:run("cmake","-S",w/"project","-B",build,"-DCMAKE_C_FLAGS="+(initial+" "+flag).strip())
    compile_options=["clang++","-std=c++17","-O3","-DNDEBUG","-I",base,"-I",base/"include"]
    drivers={"intel":r/"intel-driver.cpp","att":r/"att-driver.cpp","api":r/"public-only.cpp"}
    wrappers=["-Wl,--wrap="+n for n in ("X86_get_op_access","X86_option","X86_postprinter",
                                        "X86_scanNativeBatch","X86_decodeRegisterFallback32","X86_decodeATT32VectorMiss")]
    wrappers.append("-Wl,-T,"+str(base/"arch/X86/X86PrinterAccess.ld"))
    for key, filename in drivers.items():
        run(*compile_options,"-c",filename,"-o",w/(key+".o"))
    run(*compile_options,r/"intel-only.cpp",ice,*flags,"-o",w/"ice")
    builds={}
    def stage(tag,flag):
        if flag:
            configure(flag)
        run("cmake","--build",build,"--target","capstone_static","capstone_x86_printer_access","--parallel","4")
        helper,=build.rglob("libcapstone_x86_printer_access.a")
        for kind in drivers:
            run("clang++",w/(kind+".o"),lib,*flags,helper,*wrappers,*([flag] if tag == "train" else []),"-o",w/(kind+"-"+tag))
        builds[tag]=dict(library=sha(lib),helper=sha(helper),
                         executables={k:sha(w/(k+"-"+tag)) for k in drivers})
        save("builds",builds)

    stage("base","")
    raw=w/"raw";raw.mkdir()
    stage("train","-fprofile-generate="+str(raw))
    training=fetch(r,w)
    controls={}
    for recipe in read(r/"training.json"):
        arch=recipe["arch"]
        deb=w/(arch+".deb")
        run("curl","-fsSL","--retry","3","--max-time","110",recipe["url"],"-o",deb)
        assert sha(deb)==recipe["package_sha256"]
        result={}
        for label in ("sort","ls"):
            blob=deb_binary(deb,label)
            section=ELFFile(io.BytesIO(blob)).get_section_by_name(".text")
            data=w/(arch+"-"+label+".text")
            data.write_bytes(section.data())
            result[label]=dict(path=str(data),address=section["sh_addr"],sha256=sha(data))
        deb.unlink()
        controls["aarch64" if arch=="arm64" else arch]=result
    assert len(controls)==5 and len(training)==6
    def invoke(program,args,record=False):
        env=dict(os.environ,LLVM_PROFILE_FILE=str(raw/"span-%p.profraw")) if record else None
        data=list(map(int,get(*affinity,program,*map(str,args),env=env).split()))
        assert len(data)==6 and min(data[:2])>0
        return data
    training_audit={}
    for sample in training:
        name=sample["name"]
        bits=32 if sample["arch"]=="i386" else 64
        path=w/(name+".text"); ix=w/(name+".ranges")
        for dialect in ("att","intel"):
            for mode in ((1,2) if dialect=="att" else (0,1,2)):
                for engine in ("private","capstone"):
                    args=(engine,mode,2,path,ix,bits)
                    before=invoke(w/(dialect+"-base"),args)[2:]
                    after=invoke(w/(dialect+"-train"),args,True)[2:]
                    assert before==after,(name,dialect,mode,engine)
                    training_audit[f"{name}/{dialect}/{mode}/{engine}"]=after
    for arch,items in controls.items():
        x=items["sort"]
        for mode in (0,1,2):
            args=(arch,x["path"],mode,3,x["address"])
            base_read=invoke(w/"api-base",args)[2:]
            stepped=invoke(w/"api-train",args,True)[2:]
            assert base_read==stepped,(arch,mode)
            training_audit[f"{arch}/{mode}"]=stepped

    traces=sorted(raw.glob("*.profraw"))
    assert len(traces)>=60 and min(t.stat().st_size for t in traces)>0
    data=w/"capstone.profdata"
    run(profdata,"merge","-o",data,*traces)
    assert sha(data)
    save("profile",dict(traces=len(traces),sha256=sha(data),bytes=data.stat().st_size,
                        tool=get(profdata,"--version"),training=training_audit))
    shutil.rmtree(raw)
    stage("profile","-fprofile-use="+str(data))
    assert builds["base"]["library"] != builds["profile"]["library"]

    blas,_=openblas(w,read(r/"openblas.json"))
    vlc,_=vlc_cases(w,read(r/"vlc.json"))
    sample_names=("libmvec-amd64","putty-complete","openssl-expanded","openblas-i386-nehalem",
                  "vlc-x264-sse2","vlc-avcodec-avx2")
    x86={k:cases[k+"/0"][1:] for k in sample_names if k+"/0" in cases}
    x86.update({k:v for k,v in (blas|vlc).items() if k in sample_names})
    assert set(x86)==set(sample_names)
    training_hashes={s["text_sha256"] for s in training}|{q["sort"]["sha256"] for q in controls.values()}
    held_out={sha(v[0]) for v in x86.values()}|{q["ls"]["sha256"] for q in controls.values()}
    assert training_hashes.isdisjoint(held_out)
    save("inputs",dict(training=sorted(training_hashes),held_out=sorted(held_out)))
    comparisons={}
    def sample(key,choices,args,ice_args=None,repeat_position=2):
        order=list(choices)
        first={tag:invoke(prog,ice_args if tag=="iced" else args) for tag,prog in choices.items()}
        assert first["base"][2:]==first["profile"][2:],key
        if "iced" in choices:
            assert first["base"][2:5]==first["iced"][2:5],key
        reps=max(1,math.ceil(12e6/min(t[0] for t in first.values())))
        def repeat(tag):
            a=list(ice_args if tag=="iced" else args)
            a[repeat_position]=reps
            return invoke(choices[tag],a)
        expected={t:repeat(t)[2:] for t in order}
        blocks=[]
        rng=random.Random(key+platform.node()+os.environ["GITHUB_RUN_ID"])
        for _ in range(15):
            rng.shuffle(order)
            block={t:[0,0] for t in order}
            for tag in order+order[::-1]:
                step=repeat(tag)
                assert step[2:]==expected[tag],(key,tag)
                block[tag][0]+=step[0]
                block[tag][1]+=step[1]
            blocks.append(block)
        comparisons[key]=dict(blocks=blocks,records=expected,repeats=reps)
    for name in sample_names:
        path,ix,bits=x86[name]
        for dialect in ("intel","att"):
            for mode in ((0,1,2) if dialect=="intel" else (1,2)):
                variants={k:w/(dialect+"-"+k) for k in ("base","profile")}
                if dialect=="intel" and mode:
                    variants["iced"]=w/"ice"
                sample(f"{name}/{dialect}/{mode}",variants,("private",mode,1,path,ix,bits),
                       ("fast",mode,1,path,ix,bits))
    for arch,files in controls.items():
        x=files["ls"]
        for mode in (0,1,2):
            # The public driver uses (architecture, input, output mode, repeats, address).
            key=f"{arch}/public/{mode}"
            sample(key,{k:w/("api-"+k) for k in ("base","profile")},(arch,x["path"],mode,1,x["address"]),repeat_position=3)
    save("timings",comparisons)
    assert len(comparisons)==45
    save("complete",dict(complete=True,source=read(r/"source.json"),cases=len(comparisons)))
