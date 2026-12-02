"""Compare a shipping binary with both VEX register writers for identical real ranges."""
from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,src,build,lib,iced,flags,save,m,cases):
    def get(*a):return sp.check_output(a,text=True).strip()
    def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
    def run(*a):sp.run(a,check=True)
    host=platform.machine();stages=('base','syntax','scalar','both');cfg=json.loads((r/'source.json').read_bytes());prior=json.loads((r/'reference-images.json').read_bytes())[host];images={};objects={};target='X86VexRegisterImmediate.c.o'
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',src,'-I',src/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    run('clang++','-O2','-std=c++17','-I',src/'include',r/'mask-domain.cpp','-ldl','-o',w/'mask-domain')
    from counts import measure
    for i,st in enumerate(stages):
        if i:
            q=cfg[st];patch=r/(st+'.patch');assert sha(patch)==q['increment_sha256'] and q['patch_base']==cfg[stages[i-1]]['commit']
            get('git','-C',src,'apply','--index',patch);assert get('git','-C',src,'write-tree')==q['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4');run('clang++',w/'driver.o',lib,iced,*flags,'-o',w/('score-'+st))
        else:shutil.copyfile(w/'runner',w/'score-base')
        run('clang++',w/'att.o',lib,iced,*flags,'-o',w/('att-'+st))
        for stem in ('score','att'):
            exe=w/(stem+'-'+st);exe.chmod(0o755);shutil.copyfile(exe,w/(stem+'-'+st+'-copy'))
        members=get('ar','t',lib).splitlines();assert len(set(members))==len(members)
        objects[st]={k:hashlib.sha256(sp.check_output(['ar','p',lib,k])).hexdigest()for k in members}
        images[st]=dict(archive=sha(lib),executable=sha(w/('score-'+st)),att=sha(w/('att-'+st)),commit=cfg[st]['commit'])
        if st in ('base','syntax'):assert images[st]==prior[st],(host,st,images[st],prior[st])
        measure(r,w,src,build,lib,st,cases,save,domain=True)
    deltas={}
    for left,right,expected in (('base','syntax',{'X86VectorFallback64.c.o','X86VexRegisterImmediate.c.o'}),('base','scalar',{'X86MemoryFallback32.c.o','X86RegisterFallback32.c.o'}),('syntax','both',{'X86MemoryFallback32.c.o','X86RegisterFallback32.c.o'}),('scalar','both',{'X86VectorFallback64.c.o','X86VexRegisterImmediate.c.o'})):
        delta={k for k,v in objects[left].items()if objects[right][k]!=v}
        assert delta==(expected if host=='aarch64'else set()),(left,right,delta)
        deltas[left+'/'+right]=sorted(delta)
    save('images',images);save('objects',dict(changed=deltas))
    if host=='x86_64':
        assert all(images[st][k]==images['base'][k]for st in stages for k in ('archive','executable','att'))
        save('complete',dict(complete=True,host=host,source=cfg,byte_identical=True));return
    host_cpu=min(os.sched_getaffinity(0));os.sched_setaffinity(0,{host_cpu});seed=os.environ['GITHUB_RUN_ID']+'/'+os.environ['RUNNER_NAME'];rng=random.Random(seed);results={}
    tags=[s+z for s in stages for z in ('','-copy')]
    for stem in ('score','att'):
        subject=FixedProgram(w,stem,save)
        for name in (('putty-32-0.85','libssl3t64-i386','openssl-ifma','libmvec-amd64','jpeg-avx2-i386')if stem=='score' else ('putty-32-0.85','openssl-ifma')):
            for mode in (1,2):
                _,data,ix,bits=cases[name+'/'+str(mode)]
                for engine in (('private','capstone') if (stem=='score'and name in ('openssl-ifma','putty-32-0.85')) else ('private',)):
                    def visit(label,n):
                        return list(map(int,get('setarch',host,'-R',subject.select(label),engine,str(mode),str(n),data,ix,bits).split()))
                    once=[visit(t,1)for t in stages];assert len(once[0])==6 and len({tuple(z[2:])for z in once})==1
                    count=sum(once[0][2:4]);assert count>0
                    reps=max(1,math.ceil(8e6/min(z[0]for z in once)));truth=visit('base',reps)[2:];blocks=[]
                    for b in range(19):
                        order=tags.copy();rng.shuffle(order);block={}
                        for t in order+order[::-1]:
                            row=visit(t,reps);assert row[2:]==truth
                            value=block.setdefault(t,[0,0]);value[0]+=row[0];value[1]+=row[1]
                        blocks.append(block)
                    key='/'.join((stem,engine,name,str(mode)));results[key]=dict(reps=reps,records=once[0][2:],blocks=blocks)
    assert len(results)==18
    save('timings',results);save('complete',dict(complete=True,host=host,source=cfg,rows=len(results),affinity=host_cpu,seed=seed))
