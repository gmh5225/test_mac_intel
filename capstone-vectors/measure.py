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
    parent=rd(r/'array-parent.json')
    assert parent['source']['commit']==m['checkout_commit']==q['parent']==rd(r/'minimal.json')['parent']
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
    save('linked',dict(archive=sha(lib),program=sha(w/'runner'),drivers=m['drivers'],compiler=get('clang','--version'),rust=get('rustc','--version'),source=q,neverd=dev,iced=m['iced_revision']))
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
    ranges=r/'restored-ranges.tsv';f=cases['libssl3t64-amd64/0'][1];ex=rd(r/'experiment.json')['provenance']['libssl3t64-amd64']['excluded_incompatible_extents']
    assert [list(map(int,k.split()))for k in ranges.read_text().splitlines()]==[a[:3]for a in ex]
    aud=[list(map(int,row.split()))for row in get(w/'runner','audit','0','1',f,ranges,'64').splitlines()]
    assert len(aud)==6 and all(z[3]!=z[4] or z[1]!=z[5] for z in aud);save('outstanding-ifma-boundaries',aud)
    for mode in (0,1,2):cases['openssl-ifma-restored/'+str(mode)]=(mode,f,ranges,'64')

    from training import fetch
    foreign=fetch(r,w);assert len(foreign)==5;save('foreign-corpus',foreign)
    run('clang++','-O3','-std=c++17','-I',base/'include','-c',r/'bulk.cpp','-o',w/'bulk.o')
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'api-compare.cpp','-ldl','-o',w/'api-compare')
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base/'include','-c',r/'foreign.cpp','-o',w/'foreign.o')
    shared=(r/'bulk.cpp').read_text().split('static void plan(')[0]
    assert 'static csh open_handle(' in shared and 'int main(' not in shared
    (w/'bulk_shared.h').write_text(shared)
    run('clang++','-O3','-std=c++17','-I',base/'include','-I',w,'-c',r/'replay.cpp','-o',w/'replay.o')
    libs={}
    for stage in ('base','minimal','fixed'):
        if stage!='base':
            if stage=='fixed':
                run('git','-C',base,'apply','--index','--reverse',r/'minimal.patch')
            assert get('git','-C',base,'write-tree').strip()==parent['source']['tree']
            item=q if stage=='fixed' else rd(r/'minimal.json')
            patch=r/('candidate.patch' if stage=='fixed' else 'minimal.patch');assert sha(patch)==item['sha256']
            run('git','-C',base,'apply','--index',patch)
            assert get('git','-C',base,'write-tree').strip()==item['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        path=w/('bulk-'+stage);run('clang++',w/'bulk.o',lib,*flags,'-o',path)
        assert ('CAPSTONE_X86_FIXED_BATCH' in (build/'compile_commands.json').read_text())==(stage!='base')
        symbols=get('nm','--defined-only',path)
        assert ' X86_decodeBatch32' not in symbols and ' X86_decodeBatch64' not in symbols
        assert (' cs_disasm_default' in symbols)==(stage!='base')
        assert (' X86_tryFixedOutput32' in symbols)==(' X86_tryFixedOutput64' in symbols)==(stage=='minimal')
        units=('X86Vex32Output.c.o','X86Sse64Output.c.o','X86MemoryFallback32.c.o','X86VectorFallback64.c.o')
        obj={key:sha(next(build.rglob(key))) for key in units};save('width-objects-'+stage,obj)
        if stage=='fixed':assert obj==rd(e/'width-objects-base.json')
        run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',w/('iter-'+stage))
        run('clang++',w/'foreign.o',lib,*flags,'-o',w/('foreign-'+stage))
        run('clang++',w/'replay.o',lib,*flags,'-o',w/('replay-'+stage))
        shutil.copy2(w/('replay-'+stage),w/('replay-'+stage+'-copy'))
        run('clang','-shared','-Wl,-Bsymbolic','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-o',w/(stage+'.so'))
        for stem in ('iter','foreign'):
            binary=w/(stem+'-'+stage);shutil.copy2(binary,w/(binary.name+'-copy'))
        libs[stage]=dict(archive=sha(lib),exe=sha(path),size=path.stat().st_size,normal=sha(w/('iter-'+stage)),foreign=sha(w/('foreign-'+stage)))
        import elf_layout
        for stem,link in [('bulk',path),('iterator',w/('iter-'+stage)),('foreign',w/('foreign-'+stage))]:
            info=elf_layout.inspect(link)
            libs[stage][stem+'_layout']=info
            assert info['symbols']['cs_disasm']==(stage=='base' or stem=='bulk'),(stage,stem,info['symbols'])
        save('bulk-images',libs)
    for tag in ('base','fixed','minimal'):shutil.copy2(w/('bulk-'+tag),w/('bulk-'+tag+'-copy'))
    save('bulk-images',libs)
    verified={}
    for key,(mode,file,rg,bits)in cases.items():
        if mode:continue
        for stage in ('minimal','fixed'):
            for scene in range(6):
                v=list(map(int,get(w/'api-compare',bits,str(scene),file,rg,w/'base.so',w/(stage+'.so')).split()))
                assert len(v)==3 and v[0]>0 and v[1]>0 and v[2]==0
                verified['/'.join((key,stage,str(scene)))]=v
        save('api-fields',verified)
    assert len(verified)==84
    from iterators import compare
    compare(w,cases,foreign,save)
    from arrays import check
    check(w,cases,foreign,save)
    save('complete',dict(complete=True,source=q,neverd=dev,iced=m['iced_revision'],cpu=get('lscpu'),cases=list(cases)))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
