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
def compare(key,cmd):
    tags=[t+dup for t in ('base','bounded','fields','ifma')for dup in ('','+copy')]
    def go(tag,n):return list(map(int,get(*cmd(tag.partition('+')[0],n)).split()))
    warm={t:go(t,1) for t in tags};assert all(v[2:]==warm['base'][2:]for v in warm.values())
    n=max(1,math.ceil(22e6/min(v[0]for v in warm.values())))
    checks={t:go(t,n)[2:]for t in tags};assert all(c==checks['base']for c in checks.values())
    rng=random.Random('darwin-i386-memory-test/'+key);order=tags[:];blocks=[]
    for _ in range(21):
        rng.shuffle(order);data={}
        for t in order+order[::-1]:
            v=go(t,n);assert v[2:]==checks[t]
            row=data.setdefault(t,[0,0]);row[0]+=v[0];row[1]+=v[1]
        blocks.append(data)
    return dict(reps=n,checks=checks,blocks=blocks)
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
    if sys.platform.startswith("linux"):os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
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
    from training import fetch
    foreign=fetch(r,w);assert len(foreign)==5;save('foreign-corpus',foreign)
    run('clang++','-O3','-std=c++17','-I',base/'include','-c',r/'foreign.cpp','-o',w/'foreign.o')
    for route in ('public','fixed'):
        run('clang++','-O2','-std=c++17','-I',base/'include',r/('records-'+route+'.cpp'),'-o',w/('records-'+route))
    identities={};targets={t:rd(r/(t+'.json'))for t in ('bounded','fields','ifma')}
    for tag in ('base','bounded','fields','ifma'):
        run('git','-C',base,'restore','--source=HEAD','--staged','--worktree','--','.')
        if tag!='base':
            spec=targets[tag];patch=r/(tag+'.patch')
            assert spec['parent']==q['commit'] and sha(patch)==spec['sha256']
            run('git','-C',base,'apply','--index',patch)
            assert get('git','-C',base,'write-tree').strip()==spec['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        for driver,args in [('x86',[w/'driver.o',lib,ice_lib,*flags]),('foreign',[w/'foreign.o',lib])]:
            # ld embeds the output name in the Mach-O ad hoc signing identifier.
            program=w/driver
            run('clang++',*args,'-o',program)
            shutil.copy2(program,w/(driver+'-'+tag))
        run('clang','-dynamiclib','-I',base/'include',r/'export.c','-Wl,-force_load,'+str(lib),'-o',w/(tag+'.dylib'))
        identities[tag]=dict(x86=sha(w/('x86-'+tag)),foreign=sha(w/('foreign-'+tag)),objects={str(f.relative_to(build)):sha(f)for f in build.rglob('*.c.o')})
    changed={tag:[f for f,h in identities['base']['objects'].items() if identities[tag]['objects'][f]!=h]for tag in targets}
    save('compiled',dict(source=targets,changed=changed,images=identities))
    for tag in ('bounded','fields'):
        assert [Path(f).name for f in changed[tag]]==['X86Vex32Output.c.o'],changed[tag]
    fx=[Path(f).name for f in changed['ifma']]
    assert 'X86DisassemblerDecoder.c.o' in fx and all(n.startswith('X86') for n in fx),fx
    timing={};checks={}
    for name,z in subjects_meta.items():
        _,image,ext,bits=cases[name+'/1']
        checks[name]={t+'/'+route:get(w/('records-'+route),w/'base.dylib',w/(t+'.dylib'),image,ext,bits).splitlines()for t in targets for route in ('public','fixed')}
        assert all(len(v)==4 and all(t==v[0]for t in v) for v in checks[name].values())
        for mode in (0,1,2):
            for route in ('capstone','private'):
                key=route+'/'+name+'/'+str(mode)
                cmds={tag:[w/('x86-'+tag),route,str(mode)]for tag in ('base','bounded','fields','ifma')}
                timing[key]=compare(key,lambda tag,n:[*cmds[tag],str(n),image,ext,bits])
                save('timings',timing)
    for item in foreign:
        name=item['name']
        for mode in (0,1,2):
            key='foreign/'+name+'/'+str(mode)
            timing[key]=compare(key,lambda tag,n:[w/('foreign-'+tag),item['arch'],w/(name+'.text'),str(mode),str(n)])
            save('timings',timing)
    assert len(timing)==39
    save('records',checks)
    save('complete',dict(complete=True,source=targets,base=q,neverd=dev,cpu=get('sysctl','-n','machdep.cpu.brand_string').strip(),machine=platform.machine(),cases=list(timing)))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
