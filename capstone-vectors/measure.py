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
    def image(tag):
        out=w/(tag+'.so')
        run('clang','-O2','-fPIC','-shared','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-o',out)
        if tag in ('prior','now'):
            from layout import symbols
            unit,=build.rglob('X86VectorFallback64.c.o')
            save('layout-'+tag,dict(program=symbols(w/'runner'),unit=symbols(unit,True)))
        return dict(archive=sha(lib),objects={t.relative_to(build).as_posix():sha(t) for t in build.rglob('*.c.o')},program=sha(w/'runner'))
    before=image('prior');pat=r/'candidate.patch';assert sha(pat)==q['sha256']
    run('git','-C',base,'apply','--index',pat);assert get('git','-C',base,'write-tree').strip()==q['tree']
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',w/'runner');after=image('now')
    changed=[name for name,k in before['objects'].items() if k!=after['objects'][name]]
    assert {Path(k).name for k in changed}=={'X86VectorFallback64.c.o'} and set(before['objects'])==set(after['objects']),(changed,platform.machine())
    save('objects',dict(before=before,after=after,changed=changed,source=q))
    for name in ('mask-guard','records-public','records-fixed'):
        run('clang++','-O2','-std=c++17','-I',base/'include',r/(name+'.cpp'),'-ldl','-o',w/name)
    images=[w/'prior.so',w/'now.so']
    trial={str(i):list(map(int,get(w/'mask-guard',*images,str(i)).split())) for i in (0,1)}
    assert all(v[0]==4300800 and 0<v[2]<v[1]<v[0] for v in trial.values())
    real={}
    for name in m['samples']:
        _,blob,ext,bits=cases[name+'/0']
        real[name]={route:get(w/('records-'+route),*images,blob,ext,bits).split() for route in ('public','fixed')}
        assert all(len(v)==8 for v in real[name].values())
    save('differential',dict(mask_guard=trial,programs=real))
    # Compile a second image for counting. The clocked executable keeps the original bytes.
    src=base/'arch/X86/X86VectorFallback64.c';v=src.read_text();include_marker='#include "X86VexSibTransfer.h"';assert v.count(include_marker)==1
    src.write_text(v.replace(include_marker,'__attribute__((visibility("default"))) uint64_t measure_transfer_hits[7];'+chr(10)+'#define COUNT_MIXED_SIB'+chr(10)+include_marker))
    header=base/'arch/X86/X86VexSibTransfer.h';v=header.read_text();mark=chr(10)+chr(9)+'return true;';assert v.count(mark)==1
    header.write_text(v.replace(mark,chr(10)+'#ifdef COUNT_MIXED_SIB'+chr(10)+chr(9)+'++measure_transfer_hits[form];'+chr(10)+'#endif'+mark))
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    image('labeled')
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'mask-hits.cpp','-ldl','-o',w/'mask-hits')
    hits={}
    for name in m['samples']:
        _,blob,ext,bits=cases[name+'/0'];vals=list(map(int,get(w/'mask-hits',images[0],w/'labeled.so',blob,ext,bits).split()))
        assert len(vals)==36 and vals[28:]==list(map(int,real[name]['fixed'])) and vals[:7]==vals[7:14] and not any(vals[14:28]) and (bits!='32' or not any(vals[:7]))
        hits[name]=[vals[i:i+7] for i in (0,7,14,21)]
    assert all(sum(hits[n][0])>0 for n in ('libmvec-amd64','libssl3t64-amd64')) and sha(w/'runner')==after['program'] and sha(w/'prior-runner')==before['program']
    save('mask-hits',hits)
    from pair import compare_releases
    compare_releases(w,cases,save)
    save('complete',dict(complete=True,source=q,neverd=dev,iced=m['iced_revision'],cpu=get('lscpu'),cases=list(cases)))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
