from pathlib import Path
import hashlib,itertools,json,math,os,platform,random,shutil,statistics,subprocess as sp,sys,tempfile
r=Path(__file__).resolve().parent;p=r.parent
e=p/'evidence';e.mkdir(exist_ok=True);rd=lambda f:json.loads(f.read_text())
q=rd(r/'tree.json');m=rd(r/'experiment.json');dev=m['neverd'];base=p/'source';root=p/'neverd-config';ice=p/'iced-source'
def save(name,value):
    f=e/(name+'.json');temp=f.with_suffix('.tmp');temp.write_text(json.dumps(value,indent=2)+'\n');temp.replace(f)
def get(*args,**kwargs):return sp.check_output(args,text=True,**kwargs)
def run(*args,**kwargs):sp.run(args,check=True,**kwargs)
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def interval(values):
    x=sorted(values);n=len(x)
    def rank(q):
        return next(k for k in range(1,n+1) if 40*sum(math.comb(n,i)*k**i*(n-k)**(n-i) for i in range(n//2+1,n+1))>=q*n**n)-1
    return [statistics.median(x),x[rank(1)],x[rank(39)]]
w=Path(tempfile.mkdtemp());project=w/'project';build=w/'build';ad=w/'adapter'
try:
    assert get('git','-C',base,'rev-parse','HEAD').strip()==m['checkout_commit'] and get('git','-C',base,'write-tree').strip()==m['checkout_tree']
    assert get('git','-C',root,'rev-parse','HEAD').strip()==dev
    assert get('git','-C',ice,'rev-parse','HEAD').strip()==m['iced_revision']
    assert all(sha(r/f)==v for f,v in m['drivers'].items())
    (project/'third_party').mkdir(parents=True);(project/'third_party/capstone').symlink_to(base)
    (project/'cmake').mkdir();cm='cmake/NeverDCapstoneCompilerOptions.inc'
    (project/cm).write_bytes(sp.check_output(['git','-C',root,'show',dev+':'+cm]))
    v=get('git','-C',root,'show',dev+':CMakeLists.txt')
    (project/'CMakeLists.txt').write_text('cmake_minimum_required(VERSION 3.22)\nproject(Layers LANGUAGES C CXX)\n'+v[v.index('# --- Capstone (our fork'):v.index('# --- NeverD CMake helpers')])
    run('cmake','-G','Ninja','-S',project,'-B',build,'-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON')
    run('cmake','--build',build,'--target','capstone_static','--parallel','4');lib,=build.rglob('libcapstone.a')
    files={Path(c['file']).name for c in rd(build/'compile_commands.json')};assert {'MipsMapping.c','AArch64Mapping.c','ARMMapping.c','X86Sse64Output.c'}<=files and 'X86PublicOutput.c' not in files
    from training import fetch
    fixtures=fetch(r,w);assert len(fixtures)==5;save('corpus',fixtures)
    import shlex
    conf=next(z for z in rd(build/'compile_commands.json')if Path(z['file']).name=='cs.c')
    slots=rd(r/'demand-entries.json');sources=['observe']+['demand-'+arch for arch in ('ARM','AArch64','Mips','PPC','RISCV')]
    objs=[]
    for name in sources:
        args=shlex.split(conf['command']);obj=w/(name+'.o');args[args.index('-o')+1]=str(obj);args[args.index('-c')+1]=str(r/(name+'.c'));args.extend(['-I',str(base)])
        run(*args,cwd=conf['directory']);objs.append(obj)
    run('clang++','-O3','-std=c++17','-I',base/'include','-c',r/'foreign.cpp','-o',w/'driver.o')
    run('clang++',w/'driver.o',lib,'-no-pie','-o',w/'original')
    run('clang++',w/'driver.o',*objs,*['-Wl,--wrap='+e['entry']for e in slots],lib,'-no-pie','-o',w/'traced')
    data={};a={'arm':'ARM','arm64':'AArch64','mips64el':'Mips','ppc64el':'PPC','riscv64':'RISCV'}
    for f in fixtures:
        for mode in (0,1,2):
            args=[f['arch'],w/(f['name']+'.text'),str(mode),'1']
            orig=list(map(int,get(w/'original',*args).split()))[2:];trace=sp.run([w/'traced',*args],text=True,capture_output=True,check=True)
            assert list(map(int,trace.stdout.split()))[2:]==orig
            per_entry={}
            for line in trace.stderr.splitlines():
                slot,group,unused,requested=map(int,line.split());entry=slots[slot];assert entry['arch']==a[f['arch']]
                assert mode==2 or not requested
                per_entry.setdefault(entry['entry'],{})[str(group)]=[unused,requested]
            counts=[sum(v[k]for groups in per_entry.values()for v in groups.values())for k in (0,1)]
            data[f['name']+'/'+str(mode)]=dict(records=orig,entries=per_entry,total=counts);save('counted-operands',data)
    assert len(data)==15
    save('complete',dict(complete=True,source=q,neverd=dev,library=sha(lib),isa=platform.machine(),entries=slots,cases=len(data)))

finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
