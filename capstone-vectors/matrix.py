from pathlib import Path
import hashlib
import json
import math
import os
import platform
import random
import shutil
import subprocess as sp

def collect(r,w,base,ref,trained_c,rust_lib,trained_r,host,flags,src,manifest,cases,save):
    from fixed_program import FixedProgram
    from firmware_inputs import firmware
    from static_pe32 import extend
    def get(*args):
        return sp.check_output(args,text=True).strip()
    def run(*args,env=None,cwd=None):
        q=sp.run(args,env=env,cwd=cwd,capture_output=True,text=True)
        if q.returncode:
            raise RuntimeError(str(list(map(str,args)))+' '+(q.stdout+q.stderr)[-6800:])
    def sha(path):
        return hashlib.sha256(path.read_bytes()).hexdigest()
    wrapper=w/'filter-rust'
    shutil.copyfile(r/'filter-rust.py',wrapper)
    wrapper.chmod(0o755)
    archives={'base':rust_lib,'both':trained_r}
    invocations={}
    for scope in ('neutral','libraries','callers'):
        destination=w/('rust-'+scope)
        log=w/('rust-'+scope+'.jsonl')
        env=dict(os.environ,CARGO_TARGET_DIR=str(destination),RUSTC_WRAPPER=str(wrapper),
                 RUSTFLAGS='-Cprofile-use='+str(w/'iced.profdata'),ICED_PROFILE_SCOPE=scope,
                 ICED_PROFILE_INVOCATIONS=str(log))
        run('cargo','build','--release','--locked','--target',host,cwd=w/'adapter',env=env)
        invocations[scope]=rows=[json.loads(v) for v in log.read_text().splitlines()]
        for crate in ('iced_x86','iced_compare'):
            bits=[v['trained'] for v in rows if v['crate']==crate]
            assert bits and all(v==((scope=='callers' and crate=='iced_compare') or
                                    (scope=='libraries' and crate=='iced_x86')) for v in bits),(scope,rows)
        archive=w/('iced-'+scope+'.a')
        shutil.copyfile(destination/host/'release/libiced_compare.a',archive)
        archives[scope]=archive
        shutil.rmtree(destination)
    driver=w/'driver.o';profile_driver=w/'driver-profile.o'
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',
        w/'driver.cpp','-fprofile-use='+str(w/'capstone.profdata'),
        '-Werror=profile-instr-out-of-date','-o',profile_driver)
    assert sha(profile_driver)!=sha(driver) and sha(trained_c)!=sha(ref)
    stages={'base':(driver,ref,rust_lib),'neutral':(driver,ref,archives['neutral']),
            'libraries':(driver,trained_c,archives['libraries']),
            'callers':(profile_driver,ref,archives['callers']),
            'mixed':(driver,trained_c,trained_r),'both':(profile_driver,trained_c,trained_r)}
    image={}
    for label,(d,c,rs) in stages.items():
        exe=w/('score-'+label)
        run('clang++',d,c,rs,*flags,'-o',exe)
        shutil.copyfile(exe,w/(exe.name+'-copy'))
        image[label]=dict(driver=sha(d),capstone=sha(c),rust=sha(rs),score=sha(exe))
    proof=json.loads((r/'base-images.json').read_bytes())['x86_64']
    assert image['base']['score']==proof['score_program'] and image['base']['capstone']==proof['archive']
    assert len({image[k]['rust'] for k in ('neutral','callers','libraries','both')})==4
    save('ownership',dict(invocations=invocations,images=image,
                          c_profile=get(os.environ['CLANG_PROFILE_TOOL'],'show','--function=main','--counts',w/'capstone.profdata')[:4400]))
    # Reproduce the audited, complete PE32 boundaries used in the preceding runs.
    for label,lib in [('base',ref),('both',trained_c)]:
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(label+'.so'))
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',w/'pe32-real-full')
    panels=extend(w,cases,[w/'base.so',w/'both.so'],get,json.loads((r/'published-panels.json').read_bytes()),'score-both')
    assert len(panels)==4;save('panels',panels)
    bios,spans,fw=firmware(w,image)
    assert fw['records']==8709
    save('firmware',fw)
    cases['seabios16/0']=(0,bios,spans,'16')
    prog=FixedProgram(w,'score',save)
    times={};audit={}
    for name in ('libmvec-amd64','libssl3t64-amd64','sqlite-pe32','openssl-ifma','seabios16'):
        _,data,index,bits=cases[name+'/0']
        reference=get(w/'score-base','audit','0','1',data,index,bits)
        lines=[list(map(int,v.split())) for v in reference.splitlines()]
        assert all(x[3]==x[4] and x[5]==x[1] for x in lines)
        for st in stages:
            assert get(w/('score-'+st),'audit','0','1',data,index,bits)==reference
        audit[name]=dict(attempts=sum(x[4] for x in lines),boundary_sha256=hashlib.sha256(reference.encode()).hexdigest(),text=sha(data),spans=sha(index))
        for mode in (1,2):
            key=name+'/'+str(mode)
            labels=[(st+suf,api) for st in stages for suf in ('','-copy') for api in ('private','capstone','fast')]
            def visit(tag,api,n):
                return list(map(int,get('setarch',platform.machine(),'-R',prog.select(tag),api,str(mode),str(n),data,index,str(bits)).split()))
            once={api:visit('base',api,1) for _,api in labels[:3]}
            assert len(once)==3 and len({tuple(v[2:5]) for v in once.values()})==1
            assert all(v[2]+v[3]==audit[name]['attempts'] for v in once.values())
            reps=max(1,math.ceil(5e6/min(v[0] for v in once.values())))
            expected={api:visit('base',api,reps)[2:] for api in once}
            blocks=[];rng=random.Random(key+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME'])
            for _ in range(15):
                rng.shuffle(labels);row={}
                for tag,api in labels+labels[::-1]:
                    out=visit(tag,api,reps)
                    assert min(out[:2])>0 and out[2:]==expected[api]
                    b=row.setdefault(tag+'/'+api,[0,0]);b[0]+=out[0];b[1]+=out[1]
                blocks.append(row)
            times[key]=dict(once=once,repeats=reps,expected=expected,blocks=blocks)
            save('timings',times)
    save('complete',dict(complete=True,source=src,iced=manifest['iced_revision'],
                         images=image,records=audit,workloads=len(times),stages=list(stages)))
