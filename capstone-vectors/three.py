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
    from pc_profile import image_symbols
    from profile_dso import decode_snapshot
    runner=w/'profile.so'
    run('clang','-Wall','-Wextra','-Werror','-O2','-std=c11','-shared','-fPIC',r/'profile-ip.c','-o',runner)
    helper, = build.rglob('libcapstone_x86_printer_access.a')
    interpose = ['-Wl,--wrap=X86_getInstructionAfterExtensions','-Wl,--wrap=X86_get_insn_id']
    run(*drivers,'-DBOUNDED_TEXT_SIZE','-c',r/'placement.cpp','-o',w/'placement.o')
    probe=w/'placed'
    run("clang++",w/'placement.o',lib,*flags,helper,*wrappers,*interpose,'-o',probe)
    positions,symbols=image_symbols(probe)
    save('identity',dict(original=digest,probe=sha256(probe.read_bytes()).hexdigest()))
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    data={}
    order=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME'])
    for key,(buf,index,bits)in selected.items():
        def go(binary,reps,env):
            # Do not start ITIMER_PROF in setarch: signal dispositions reset on exec.
            inner=dict(env)
            commands=['setarch','x86_64','-R']
            if 'CS_PROFILE_OUT' in inner:
                commands += ['env', 'LD_PRELOAD='+inner.pop('LD_PRELOAD'), 'CS_PROFILE_OUT='+inner.pop('CS_PROFILE_OUT')]
            return list(map(int,sp.check_output([*commands,binary,'capstone','2',str(reps),buf,index,bits],env=inner,text=True).split()))
        base=go(exe,8,os.environ)
        assert min(base[:2])>0
        reps=max(1,math.ceil(28e9/base[0]))
        reference=go(exe,reps,os.environ)
        loc=[4096,0,1424,3472,3488,3680,3840]
        order.shuffle(loc)
        data[key]=dict(reps=reps,reference=reference,runs={})
        for k in loc:
            env=dict(os.environ,PLACE=str(k))
            plain=go(probe,8,env)
            assert plain[7:]==base[2:]
            record=w/'sampled'
            measured=go(probe,reps,dict(env,LD_PRELOAD=str(runner),CS_PROFILE_OUT=str(record)))
            assert len(measured)==11 and measured[7:]==reference[2:]
            assert measured[1]==(measured[0]if k==4096 else k)
            _,stats=decode_snapshot(record,probe,positions,symbols)
            record.unlink()
            assert len(stats['fill_span'])==1 and 1400<=stats['total']<32768
            data[key]['runs'][k]=dict(positions=measured[:5],cpu=measured[5],wall=measured[6],stats=stats)
        save('positions',data)
    save("complete",dict(complete=True,source=source))
