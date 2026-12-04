from pathlib import Path
import hashlib,json,math,os,platform,random,shlex,shutil,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice,flags,save,m,cases):
    def run(*a):sp.run(a,check=True)
    def get(*a):return sp.check_output(a,text=True).strip()
    rd=lambda f:json.loads(f.read_bytes());sha=lambda raw:hashlib.sha256(raw).hexdigest()
    src=rd(r/'source.json');control=rd(r/'base-images.json')['x86_64'];images={};evidence={};assert platform.machine()=='x86_64'
    for stage in ('base','records'):
        if stage=='records':
            raw=(r/'records.patch').read_bytes();assert sha(raw)==src[stage]['sha256'];run('git','-C',base,'apply','--index',r/'records.patch');run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[stage]['tree']
        objs={name:sha(sp.check_output(['ar','p',lib,name])) for name in get('ar','t',lib).splitlines()}
        if stage=='base':old=objs
        changed=sorted(k for k in objs if objs[k]!=old[k]);assert objs.keys()==old.keys()
        if stage=='records':assert 'X86Vex3MemoryOutput.c.o' in changed and set(changed)<={'X86Vex3MemoryOutput.c.o','X86VectorFallback64.c.o'},changed
        ep,=[z for z in rd(build/'compile_commands.json') if Path(z['file']).name=='X86Vex3MemoryOutput.c']
        cmd=shlex.split(ep['command']);i=cmd.index('-o');del cmd[i:i+2];cmd.remove('-c');macro=sp.check_output(cmd+['-dM','-E'],cwd=ep['directory'],text=True)
        assert ('#define X86_VEX_MEMORY_DETAIL_SHAPE' in macro)==(stage=='records'),(stage,[l for l in macro.splitlines() if any(k in l for k in ('CAPSTONE_X86','SHARED_X86','VEX_MEMORY_DETAIL','__clang_major__'))])
        obj=w/(stage+'.o');obj.write_bytes(sp.check_output(['ar','p',lib,'X86Vex3MemoryOutput.c.o']));listing=get('objdump','-drw',obj);facts={k:[l.strip() for l in listing.splitlines() if k in l and 'R_X86_64_' in l] for k in ('memset','memcpy','initial')}
        facts['symbols']=[l.strip() for l in get('nm','-aS',obj).splitlines() if 'initial' in l];save('object-'+stage,facts)
        exe=w/('score-'+stage);run('clang++',w/'driver.o',lib,ice,*flags,'-o',exe);shutil.copy2(exe,w/(exe.name+'-copy'))
        images[stage]=dict(archive=sha(lib.read_bytes()),score=sha(exe.read_bytes()),changed=changed,object=sha(obj.read_bytes()));save('images',images)
        if stage=='base':assert images[stage]['archive']==control['archive'] and images[stage]['score']==control['score']
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(stage+'.so'))
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'real-full.cpp','-ldl','-o',w/'real-check')
    samples=('openssl-ifma','openssl-expanded','libmvec-amd64','jpeg-avx2-i386','libssl3t64-i386','putty-32-0.85','putty-64-0.85')
    for k in samples:
        _,f,ix,bits=cases[k+'/0'];evidence[k]=dict(text=sha(f.read_bytes()),spans=sha(ix.read_bytes()),compare=[])
        for mode in range(8):
            raw=list(map(int,get(w/'real-check',w/'base.so',w/'records.so',f,ix,bits,str(mode)).split()));assert raw[0]>0;evidence[k]['compare'].append(raw)
    save('records',evidence);os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});fp=FixedProgram(w,'score',save);times={}
    for k in samples:
        for mode in range(3):
            _,f,ix,bits=cases[k+'/'+str(mode)];peer='fast' if mode else 'iced'
            tags=[(t,s,'private') for t in ('base','records') for s in ('','-copy')]+[('records',s,peer) for s in ('','-copy')]
            def visit(item,n):
                t,s,eng=item;v=list(map(int,get('setarch','x86_64','-R',fp.select(t+s),eng,str(mode),str(n),f,ix,bits).split()));assert len(v)>=3 and min(v[:3])>0;return v
            first=[visit(t,1) for t in tags];n=max(1,math.ceil(8e6/min(v[0] for v in first)));expected={tag:visit(tag,n)[2:] for tag in tags}
            assert len({tuple(val) for tag,val in expected.items() if tag[2]=='private'})==1 and len({val[0] for val in expected.values()})==1
            rng=random.Random(k+str(mode)+os.environ['RUNNER_NAME']+os.environ['GITHUB_RUN_ID']);blocks=[]
            for _ in range(19):
                rng.shuffle(tags);block={}
                for tag in tags+tags[::-1]:
                    z=visit(tag,n);assert z[2:]==expected[tag];t,s,eng=tag;key=t+s if eng=='private' else peer+s;a=block.setdefault(key,[0,0]);a[0]+=z[0];a[1]+=z[1]
                blocks.append(block)
            times[k+'/'+str(mode)]=dict(reps=n,blocks=blocks,expected=first[0][2:]);save('timings',times)
    save('complete',dict(complete=True,isa=platform.machine(),source=src,images=images,iced=m['iced_revision'],cases=len(times)))

