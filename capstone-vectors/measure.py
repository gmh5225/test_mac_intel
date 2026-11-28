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
    ad.mkdir()
    for f in ('Cargo.lock','iced.rs'):shutil.copyfile(r/f,ad/f)
    (ad/'Cargo.toml').write_text((r/'Cargo.toml').read_text().replace('ICED_ROOT',str(ice)))
    run('cargo','build','--release','--locked',cwd=ad)
    ice_lib=ad/'target/release/libiced_compare.a'
    shutil.copyfile(r/'driver.cpp',w/'driver.cpp')
    flags=['-lpthread','-lm']+(['-framework','Security','-framework','CoreFoundation','-liconv']if sys.platform=='darwin'else['-ldl','-no-pie'])
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',w/'driver.cpp','-o',w/'driver.o')
    run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',w/'runner')
    save('linked',dict(archive=sha(lib),program=sha(w/'runner'),drivers=m['drivers'],compiler=get('clang','--version'),rust=get('rustc','--version'),source=q,neverd=dev,iced=m['iced_revision']))
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'section-traces.cpp',lib,ice_lib,*flags,'-o',w/'section-traces')
    run('clang++','-std=c++17','-O2','-I',base,'-I',base/'include',r/'records.cpp',lib,'-o',w/'records')
    from zlib_inputs import subjects
    from spans import ranges
    subjects_meta=subjects(w);assert subjects_meta==m['provenance']
    save('frozen-subjects',subjects_meta)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    cases={};receipts={}
    for name,meta in subjects_meta.items():
        bits=str(meta['bits']);f=w/(name+'.text');prefix=w/name
        run(w/'section-traces',bits,str(meta['address']),f,prefix)
        trace=[Path(str(prefix)+'.'+tag).read_bytes() for tag in ('cs0','cs1','cs2','iced')]
        selected,z=ranges(trace,meta['size'])
        assert z['valid'] and selected
        path=w/(name+'.tsv')
        path.write_text(''.join(('%d %d %d' % (a,b-a,meta['address']+a))+chr(10) for a,b in selected))
        z['omitted_words']=[dict(offset=a,data=f.read_bytes()[a:min(a+16,b)].hex(),length=b-a) for a,b in z['omitted']]
        z['span_sha256']=sha(path);z['span_count']=len(selected)
        if 'checked_extents' in m:assert {k:z[k] for k in m['checked_extents'][name]}==m['checked_extents'][name]
        checks=[list(map(int,row.split()))for row in get(w/'runner','audit','0','1',f,path,bits).splitlines()]
        assert len(checks)==len(selected) and all(y[1]==y[5] and y[3]==y[4] for y in checks)
        state=sp.run([w/'records',bits,f,path],capture_output=True,text=True)
        z['record_check']=dict(code=state.returncode,stdout=state.stdout,stderr=state.stderr)
        receipts[name]=z;save('zlib-extents',receipts)
        assert state.returncode==0,(name,state.stderr)
        records=[list(map(int,row.split()))for row in state.stdout.splitlines()]
        assert records==[[z['valid'],z['invalid']]]*2
        for mode in (0,1,2):cases[name+'/'+str(mode)]=(mode,f,path,bits)
    assert len(cases)==12
    clean=sha(w/'runner')
    # Only the separate prepass binary links the counters and output probes.
    import shlex
    original=(base/'cs.c').read_text();marker='/* Keep the generic copy specialized';assert original.count(marker)==1
    orig=original.replace(marker,'unsigned long long observed_text_splits;'+chr(10)+marker);needle=chr(9)+'SStream_trimls(OS);';assert orig.count(needle)==1
    (base/'cs.c').write_text(orig.replace(needle,chr(9)+'++observed_text_splits;'+chr(10)+needle))
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    probes=[]
    for bits,unit in ((32,'X86Vex32Output.c'),(64,'X86Sse64Output.c')):
        row=next(v for v in rd(build/'compile_commands.json') if Path(v['file']).name==unit)
        args=shlex.split(row['command']);obj=w/('probe'+str(bits)+'.o')
        args[args.index('-o')+1]=str(obj);args[args.index('-c')+1]=str(r/('probe'+str(bits)+'.c'))
        run(*args,'-I',base,cwd=row['directory']);probes.append(obj)
    run('clang++','-O2','-std=c++17','-I',base,'-I',base/'include',r/'label.cpp',*probes,lib,*flags,'-o',w/'label')
    assert sha(w/'runner')==clean
    import windows
    windows.visit(r,w,cases,save)
    save('complete',dict(complete=True,source=q,neverd=dev,iced=m['iced_revision'],cpu=get('lscpu'),cases=list(cases)))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
