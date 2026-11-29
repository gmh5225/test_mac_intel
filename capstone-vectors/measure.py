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
    for f in ('frozen_deb.py','jpeg_archive.py','pe_panels.py','pdata.py','pe-images.json','inputs.json','vectors.cpp','libmvec.py','libmvec.json'):shutil.copyfile(r/f,w/f)
    run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',w/'runner')
    run('clang++','-O2','-I',base/'include',w/'vectors.cpp',lib,'-o',w/'vectors')
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    cases={}
    inputs=rd(w/'inputs.json');(w/'inputs.json').write_text(json.dumps({n:v for n,v in inputs.items()if n in m['samples']}))
    sys.path.insert(0,str(w));import pe_panels,frozen_deb
    run(sys.executable,'-B',w/'libmvec.py');raw=rd(w/'libmvec.json')
    fixtures=list(itertools.chain([('libmvec-amd64',64,w/'libmvec.text',[(0,raw['bytes'],raw['address'])],raw)],pe_panels.prepare(w),frozen_deb.prepare(w)))
    assert {row[0]for row in fixtures}==set(m["samples"])
    for name,bits,f,spans,_ in fixtures:
        spec=m['provenance'][name]
        assert sha(f)==spec['text_sha256']
        selected=[s for s in spans if tuple(s) not in {tuple(a[:3]) for a in spec['excluded_incompatible_extents']}]
        path=w/(name+'.tsv')
        def emit(v):path.write_text(''.join('%d %d %d\n'%tuple(a) for a in v))
        emit(selected)
        if m['samples'][name]=='simd-functions':
            view=[list(map(int,z.split())) for z in get(w/'vectors',str(bits),f,path).splitlines()]
            assert len(view)==len(selected)
            selected=[s for s,x in zip(selected,view)if x[1]>=8 and x[1]>=.15*x[0]];emit(selected)
        assert sha(path)==spec['extent_sha256']
        checks=[list(map(int,row.split()))for row in get(w/'runner','audit','0','1',f,path,str(bits)).splitlines()]
        assert len(checks)==len(selected) and all(z[3]==z[4] and z[1]==z[5] for z in checks)
        for mode in (0,1,2):
            cases[name+'/'+str(mode)]=(mode,f,path,str(bits))
    assert len(cases)==18
    shutil.copyfile(w/'runner',w/'prior-runner')
    def scalar_symbols(path):
        from collections import defaultdict
        import re
        symbols=defaultdict(list)
        for line in get('nm','-A','-S','-P','--defined-only',path).splitlines():
            match=re.search(r' (x86_simple_(?:outputs|plans|registers)|x86_shift_rows|x86_push_rows) [rR] ([0-9a-fA-F]+) ([0-9a-fA-F]+)$',line)
            if match:
                symbol,addr,size=match.groups()
                owner=line[:match.start()].rsplit('/',1)[-1].rstrip(':')
                symbols[symbol].append(dict(owner=owner,offset=int(addr,16),bytes=int(size,16)))
        assert 'x86_simple_outputs' in symbols and 'x86_simple_plans' in symbols,(path,symbols)
        return dict(symbols)
    def image(tag):
        out=w/(tag+'.so')
        run('clang','-O2','-fPIC','-shared','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-o',out)
        save('scalar-storage-'+tag,dict(archive=scalar_symbols(lib),program=scalar_symbols(w/'runner')))
        return dict(archive=sha(lib),objects={t.relative_to(build).as_posix():sha(t) for t in build.rglob('*.c.o')},program=sha(w/'runner'))
    before=image('prior');run('git','-C',base,'restore','--source=HEAD','--worktree','--staged','--','.')
    pat=r/'candidate.patch';assert sha(pat)==q['sha256']
    run('git','-C',base,'apply','--index',pat);assert get('git','-C',base,'write-tree').strip()==q['tree']
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',w/'runner');after=image('now')
    changed=[name for name,k in before['objects'].items() if k!=after['objects'][name]]
    assert {Path(k).name for k in changed}=={'X86Vex32Output.c.o'} and set(before['objects'])==set(after['objects']),(changed,platform.machine())
    save('objects',dict(before=before,after=after,changed=changed,source=q))
    gen=base/'suite/synctools/x86_simple_output.cpp';include=base/'arch/X86/X86GenSimpleOutput.inc'
    run('clang++','-std=c++17','-O2','-I',base/'include',gen,lib,'-o',w/'generate')
    data=sp.check_output([w/'generate'])
    ref=rd(r/'scalar-row-domain.json');assert ref['source']==q
    compact=sp.check_output([w/'generate','--i386-scalar']);inc=base/'arch/X86/X86GenSimple32Output.inc'
    assert data==include.read_bytes() and compact==inc.read_bytes()
    assert sha(inc)==ref['i386_sha256'] and sha(include)==ref['full_sha256']
    save('generated',dict(full_file_equal=True,compact_equal=True,full=sha(include),compact=sha(inc),rows=ref['i386_rows']))
    for name in ('pairs','mode-changes','records-public','records-fixed'):
        run('clang++','-O2','-std=c++17','-I',base/'include',r/(name+'.cpp'),'-ldl','-o',w/name)
    images=[w/'prior.so',w/'now.so']
    trial=list(map(int,get(w/'mode-changes',*images).split()));assert trial[0]==294912 and 0<trial[1]<trial[0]
    real={}
    for name in m['samples']:
        _,blob,ext,bits=cases[name+'/0']
        real[name]={route:get(w/('records-'+route),*images,blob,ext,bits).split() for route in ('public','fixed')}
        assert all(len(v)==8 for v in real[name].values())
    save('differential',dict(changed_mode=trial,programs=real))
    edges={}
    for route in ('private','public'):
        env=dict(os.environ)
        if route=='public':env['MODRM_PUBLIC']='1'
        values=list(map(int,get(w/'pairs',*images,env=env).split()));assert values[0]==10616832 and values[2]==9216,(route,values)
        edges[route]=values
    assert edges['public']==edges['private']
    save('pair-boundaries',dict(checked=edges['private'],routes=edges,source=q))
    from pair import compare_releases
    compare_releases(w,cases,save)
    save('complete',dict(complete=True,source=q,neverd=dev,iced=m['iced_revision'],cpu=get('lscpu'),cases=list(cases)))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
