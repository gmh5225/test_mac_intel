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
    from training import fetch
    foreign=fetch(r,w);assert len(foreign)==5;save('foreign-corpus',foreign)
    run('clang++','-O3','-std=c++17','-I',base/'include','-c',r/'foreign.cpp','-o',w/'foreign.o')
    ref=w/'native.c';ref.write_text('#include "arch/X86/X86ScanAdapter.h"\n__attribute__((used)) static __typeof__(&X86_disasmIterText) const keep = X86_disasmIterText;\n')
    run('clang','-O2','-I',base,'-I',base/'include','-c',ref,'-o',w/'ref.o')
    assert platform.machine()=='x86_64'
    from layout import geometry,verify
    unit=base/'arch/X86/X86Vex32Output.c';original=unit.read_text()
    tags={'base':(0,0),'text':(m['deltas'][0],0),'data':(0,m['deltas'][1]),'both':tuple(m['deltas'])}
    images={};geom={};objs={}
    for tag,(text,data) in tags.items():
        asm=''
        for n,name,attr in [(text,'.cs_x86_evex_output','ax'),(data,'.cs_x86_evex_output_rodata','a')]:
            if n:
                line=f'.pushsection {name},"{attr}",@progbits\\n.zero {n}\\n.popsection'
                asm+='__asm__('+json.dumps(line.replace('\\n','\n'))+');\n'
        # Only the experiment's CI checkout receives this assembly prefix.
        if asm:
            unit.write_text(asm+original)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',w/('x86-'+tag))
        run('clang','-fPIC','-shared','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-o',w/(tag+'.so'))
        obj=next(build.rglob('X86Vex32Output.c.o'))
        geom[tag]={k:geometry(v)for k,v in [('member',obj),('client',w/('x86-'+tag))]}
        save('geometry-'+tag,geom[tag])
        objs[tag]={str(z.relative_to(build)):sha(z)for z in build.rglob('*.c.o')}
        images[tag]=dict(x86=sha(w/('x86-'+tag)),archive=sha(lib))
    unit.write_text(original)
    for tag in ('text','data','both'):
        assert [Path(k).name for k,v in objs['base'].items()if objs[tag][k]!=v]==['X86Vex32Output.c.o']
    verify(geom,tags);save('four-geometries',dict(controls=geom,images=images,tags=tags,observed=m['observed_run']))
    os.link(w/'x86-base',w/'runner')
    for route in ('public','fixed'):run('clang++','-O2','-std=c++17','-I',base/'include',r/('records-'+route+'.cpp'),'-ldl','-o',w/('records-'+route))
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
    records={};timings={};tags_list=list(tags)
    for key,(mode,blob,ext,bits) in cases.items():
        if bits!='32':continue
        name=key.split('/')[0]
        if mode==0:
            for t in tags_list[1:]:
                for route in ['public','fixed']:
                    v=get(w/('records-'+route),w/'base.so',w/(t+'.so'),blob,ext,bits)
                    rows=[list(map(int,z.split()))for z in v.splitlines()]
                    assert len(rows)==4 and all(z==rows[0]for z in rows)
                    records[name+'/'+t+'/'+route]=rows
            save('identical-records',records)
        for route in ('private','capstone'):
            variants={t+a:t for t in tags for a in ('','+copy')}
            def call(t,n):
                return list(map(int,get('setarch',platform.machine(),'-R',w/('x86-'+variants[t]),route,str(mode),str(n),blob,ext,bits).split()))
            warm={t:call(t,1)for t in variants};n=max(1,math.ceil(15e6/min(z[0]for z in warm.values())))
            checks={t:call(t,n)[2:]for t in variants};assert all(v==checks['base']for v in checks.values())
            a=list(variants);rng=random.Random('four-layouts/'+key+'/'+route);blocks=[]
            for _ in range(35):
                rng.shuffle(a);block={}
                for t in a+a[::-1]:
                    z=call(t,n);assert z[2:]==checks[t]
                    pair=block.setdefault(t,[0,0]);pair[0]+=z[0];pair[1]+=z[1]
                blocks.append(block)
            timings[route+'/'+key]=dict(checks=checks,n=n,blocks=blocks);save('timings',timings)
    assert len(records)==18 and len(timings)==18
    save('complete',dict(complete=True,source=q,neverd=dev,iced=m['iced_revision'],cpu=get('lscpu'),cases=list(timings)))

finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
