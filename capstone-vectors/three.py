"""Compare native handle allocation with matched and deliberately shifted heap size in the same linked programs."""
from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def get(*args):
        return sp.check_output(args,text=True).strip()
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    subjects=json.loads((r/'source.json').read_bytes())
    stages=('base','owned','selected')
    assert list(subjects)==list(stages)
    sp.run(['clang','-O2','-std=c11','-I',base/'include','-c',r/'observe.c','-o',w/'observe.o'],check=True)
    images={}
    before='base'
    for stage in stages:
        if stage!='base':
            desc=subjects[stage];f=r/(stage+'.patch')
            assert desc['patch_base']==subjects[before]['commit'] and desc['increment_sha256']==sha(f)
            get('git','-C',base,'apply','--index',f)
            sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
        assert get('git','-C',base,'write-tree')==subjects[stage]['tree']
        exe=w/('position-'+stage)
        sp.run(['clang++',w/'driver.o',w/'observe.o',lib,ice_lib,*flags,'-Wl,--wrap=calloc,--wrap=cs_open,--wrap=cs_malloc','-o',exe],check=True)
        images[stage]=dict(commit=subjects[stage]['commit'],archive=sha(lib),image=sha(exe))
        shutil.copyfile(exe,w/('position-'+stage+'-copy'));before=stage
    save('images',images)
    program=FixedProgram(w,'position',save)
    measured={}
    for case,api in [('putty-32-0.85/1','private'),('putty-32-0.85/2','private'),('putty-32-0.85/2','capstone'),('jpeg-avx2-i386/2','private'),('openssl-ifma/2','private')]:
        mode,f,index,bits=cases[case]
        def visit(stage,count,capacity,trace=False):
            env=dict(os.environ,HANDLE_BYTES='%08d'%capacity,HANDLE_LOG=str(int(trace)))
            result=sp.run(['setarch',platform.machine(),'-R',program.select(stage),api,str(mode),str(count),f,index,str(bits)],env=env,text=True,capture_output=True)
            if result.returncode:raise RuntimeError((case,api,stage,capacity,result.returncode,result.stdout,result.stderr))
            row=list(map(int,result.stdout.split()))
            assert len(row)==6 and min(row[:3])>0
            if not trace:assert not result.stderr;return row
            addr=list(map(int,result.stderr.split()))
            assert len(addr)==5 and addr[1]>=addr[0] and addr[2] and addr[3] and bool(addr[4])==(mode==2)
            return row,addr
        natural={stage:visit(stage,1,0,True) for stage in stages}
        need=max(x[1][0] for x in natural.values())
        assert natural['owned'][1][0]==natural['selected'][1][0]==natural['base'][1][0]+8
        options={'natural':0,'equal':need,'shift':need+16}
        labels=[(s,t) for s in stages for t in options]
        observed={s+'/'+t:visit(s,1,options[t],True) for s,t in labels}
        assert len({tuple(x[0][2:]) for x in observed.values()})==1
        reps=max(1,math.ceil(12e6/min(item[0][0] for item in observed.values())))
        expected=visit('base',reps,0)[2:];blocks=[];rng=random.Random(case+'/'+api)
        for block in range(25):
            rng.shuffle(labels);row={}
            for s,t in labels+labels[::-1]:
                val=visit(s,reps,options[t]);assert val[2:]==expected
                pair=row.setdefault(s+'/'+t,[0,0])
                pair[0]+=val[0];pair[1]+=val[1]
            blocks.append(row)
        measured[case+'/'+api]=dict(addresses={k:v[1]for k,v in observed.items()},single=next(iter(observed.values()))[0][2:],expected=expected,reps=reps,options=options,blocks=blocks)
        save('positions-and-times',measured)
    save('complete',dict(complete=True,source=subjects,isa=platform.machine(),images=images,rows=len(measured)))
