from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,statistics,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def run(*args):sp.run(args,check=True)
    def get(*args,env=None):return sp.check_output(args,text=True,env=env).strip()
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    src=json.loads((r/'source.json').read_bytes());p=w/'x86-build';images={};objects={};stages=('base','records')
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    for stage in stages:
        if stage!='base':
            f=r/'records.patch';assert sha(f)==src[stage]['sha256'];get('git','-C',base,'apply','--index',f)
        assert get('git','-C',base,'write-tree')==src[stage]['tree']
        run('cmake','-G','Ninja','-S',base,'-B',p,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_X86_SUPPORT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON')
        run('cmake','--build',p,'--target','capstone_static','--parallel','4')
        cmds=json.loads((p/'compile_commands.json').read_bytes());row=next(x for x in cmds if x['file'].endswith('/X86Vex32Output.c'));assert 'X86_I386_MODRM_PLANS' in row['command'] and 'CAPSTONE_X86_ONLY' in row['command']
        lib,=p.rglob('libcapstone.a');members=get('ar','t',lib).splitlines();assert len(members)==len(set(members));objects[stage]={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in members}
        images[stage]={'archive':sha(lib),'tree':src[stage]['tree']}
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+stage);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copy(exe,w/(exe.name+'-copy'));images[stage][stem]=sha(exe)
        run('clang','-O2','-fPIC','-shared','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(stage+'.so'))
    delta={k for k in objects['base'].keys()|objects['records'].keys() if objects['base'].get(k)!=objects['records'].get(k)}
    assert delta=={'X86Vex32Output.c.o'},delta;save('images',images)
    expected=json.loads((r/'qualified-images.json').read_bytes())[platform.machine()]
    assert images==expected and len(cases)==27
    reference=json.loads((r/'reference-spans.json').read_bytes())[platform.machine()]
    spans={}
    for case,(mode,data,index,bits) in cases.items():
        if mode:continue
        rows=get(w/'score-records','audit','0','1',data,index,bits)
        decoded=[list(map(int,line.split())) for line in rows.splitlines()]
        assert all(z[3]==z[4] and z[1]==z[5] for z in decoded)
        spans[case]=[hashlib.sha256(rows.encode()).hexdigest(),len(decoded),sum(z[4] for z in decoded)]
    assert spans==reference;save('spans',spans)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    target=FixedProgram(w,'score',save);out={}
    for case,(mode,data,index,bits) in cases.items():
        engines=('capstone','private','iced','fast') if mode else ('capstone','private','iced')
        tags=[(engine,copy) for engine in engines for copy in ('','-copy')]
        def visit(tag,reps):
            engine,copy=tag
            exe=target.select('records'+copy)
            return list(map(int,get('setarch',platform.machine(),'-R',exe,engine,str(mode),str(reps),data,index,bits).split()))
        once={t:visit(t,1) for t in tags}
        assert len({tuple(a[2:5]) for a in once.values()})==1
        reps=max(1,math.ceil(5e6/min(a[0] for a in once.values())))
        hashes={t:visit(t,reps)[2:] for t in tags}
        assert all(hashes[t]==hashes[(t[0],'')] for t in tags)
        blocks=[];rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+case)
        for _ in range(17):
            rng.shuffle(tags);block={}
            for tag in tags+tags[::-1]:
                sample=visit(tag,reps);assert min(sample[:2])>0 and sample[2:]==hashes[tag]
                val=block.setdefault(''.join(tag),[0,0]);val[0]+=sample[0];val[1]+=sample[1]
            blocks.append(block)
        out[case]=dict(reps=reps,checks={e:hashes[(e,'')] for e in engines},blocks=blocks)
        save('timings',out)
    save('complete',dict(complete=True,src=src,images=images,isa=platform.machine(),iced=m['iced_revision'],cases=len(out)))
