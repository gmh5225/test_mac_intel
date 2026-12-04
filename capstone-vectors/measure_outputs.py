from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp

def collect(r,w,base,ref,trained_c,trained_r,original,flags,source,manifest,cases,save):
    from fixed_program import FixedProgram
    from firmware_inputs import firmware
    from static_pe32 import extend
    def get(*args):return sp.check_output(args,text=True).strip()
    def run(*args):
        output=sp.run(args,capture_output=True,text=True)
        if output.returncode:raise RuntimeError(str(list(map(str,args)))+' '+(output.stdout+output.stderr)[-5000:])
    def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
    driver=w/'observed-profile.o';trained=w/'score-profile'
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',w/'driver.cpp',
        '-fprofile-use='+str(w/'capstone.profdata'),'-Werror=profile-instr-out-of-date','-o',driver)
    run('clang++',driver,trained_c,trained_r,*flags,'-o',trained)
    proof=json.loads((r/'base-images.json').read_bytes())['x86_64']
    images={}
    stages=('prior','base','profile')
    for tag in stages:
        f=w/('score-'+tag);shutil.copyfile(f,w/(f.name+'-copy'))
        images[tag]=sha(f)
    assert len(set(images.values()))==3 and images['prior']==proof['score_program']
    assert sha(w/'text_observer.o') and sha(w/'driver.o')!=sha(driver)
    save('images',dict(programs=images,observer=sha(w/'text_observer.o'),driver=sha(w/'driver.o'),profile_driver=sha(driver)))
    for tag,library in (('base',ref),('profile',trained_c)):
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',library,
            '-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',w/'pe32-real-full')
    panels=extend(w,cases,[w/'base.so',w/'profile.so'],get,json.loads((r/'published-panels.json').read_bytes()),'score-profile')
    assert len(panels)==4;save('panels',panels)
    bios,spans,fw=firmware(w,images);assert fw['records']==8709;save('firmware',fw)
    cases['seabios16/0']=(0,bios,spans,'16')
    prog=FixedProgram(w,'score',save);audit={};times={}
    kinds=('length','null','buffer','digest');apis=('private','capstone','fast')
    for name in ('libmvec-amd64','libssl3t64-amd64','sqlite-pe32','openssl-ifma','seabios16'):
        _,data,index,bits=cases[name+'/0']
        original=get(w/'score-prior','audit','0','1',data,index,bits)
        lines=[list(map(int,x.split())) for x in original.splitlines()]
        assert lines and all(x[3]==x[4] and x[5]==x[1] for x in lines)
        for tag in stages:
            assert get(w/('score-'+tag),'audit','0','1',data,index,bits)==original
        audit[name]=dict(attempts=sum(v[4] for v in lines),sha256=hashlib.sha256(original.encode()).hexdigest(),text=sha(data),spans=sha(index))
        for mode in (1,2):
            def visit(stage,api,kind,n):
                bare=stage.removesuffix('-copy')
                return list(map(int,get('setarch',platform.machine(),'-R',prog.select(stage),api,str(mode),str(n),data,index,bits,
                                        *([] if bare=='prior' else [str(kinds.index(kind))])).split()))
            anchors={api:visit('prior',api,'length',1) for api in apis}
            assert len({tuple(v[2:5]) for v in anchors.values()})==1
            assert all(v[2]+v[3]==audit[name]['attempts'] for v in anchors.values())
            reps=max(1,math.ceil(4e6/min(v[0] for v in anchors.values())))
            weak={api:visit('prior',api,'length',reps)[2:] for api in apis}
            full={api:visit('base',api,'digest',reps)[2:] for api in apis}
            assert all(full[a][:-1]==v[:-1] and full[a][-1]!=v[-1] for a,v in weak.items())
            kind_labels=[(tag+s,api,kind) for tag in stages for s in ('','-copy') for api in apis
                         for kind in (('length',) if tag=='prior' else kinds)]
            key=name+'/'+str(mode)
            rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key)
            blocks=[]
            for _ in range(15):
                labels=kind_labels.copy();rng.shuffle(labels);block={}
                for tag,api,kind in labels+labels[::-1]:
                    v=visit(tag,api,kind,reps)
                    expected=full if kind=='digest' else weak
                    assert v[2:]==expected[api] and min(v[:2])>0,(tag,api,kind,name,mode,v,expected[api])
                    pair=block.setdefault('/'.join((tag,api,kind)),[0,0])
                    pair[0]+=v[0];pair[1]+=v[1]
                blocks.append(block)
            times[key]=dict(expected=weak,full_digest=full,repeats=reps,blocks=blocks)
            save('timings',times)
    save('complete',dict(complete=True,source=source,iced=manifest['iced_revision'],programs=images,audits=audit,workloads=len(times),stages=stages,kinds=kinds))

