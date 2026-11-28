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
    object_info={};images={};symbols={};src={t:rd(r/(t+'.json')) for t in ('lane','word')};relative_header='arch/X86/X86SimpleOutputImpl.h'
    for tag in ('base','lane','word'):
        if tag!='base':
            fix=src[tag];patch=r/(tag+'.patch')
            assert fix['parent']==q['commit'] and sha(patch)==fix['sha256']
            run('git','-C',base,'restore','--source='+q['commit'],'--staged','--worktree','--','.')
            run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree').strip()==fix['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',w/('x86-'+tag))
        run('clang++',w/'foreign.o',w/'ref.o',lib,*flags,'-o',w/('foreign-'+tag))
        run('clang','-fPIC','-shared','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-o',w/(tag+'.so'))
        symbols[tag]={}
        for file in (w/('x86-'+tag),w/('foreign-'+tag),next(build.rglob('X86Vex32Output.c.o'))):
            defined=get('nm','-S','-n','--defined-only',file).splitlines()
            target={'tryOutput32','tryOutput64','cs_disasm_iter','X86_disasmIterText','printInstruction','decodeInstructionFull','cs_decode_full_insn'}
            if file.name.startswith(('x86-','foreign-')):
                import hashlib
                code=w/'code.bin';run('objcopy','--dump-section','.text='+str(code),file)
                symbols[tag][file.name.partition('-')[0]+'-text']=hashlib.sha256(code.read_bytes()).hexdigest();code.unlink()
            symbols[tag][file.name.partition('-')[0]]=[row.split() for row in defined if row.split() and row.split()[-1] in target]
        save('native-layout',symbols)
        obj=next(build.rglob('X86Vex32Output.c.o'))
        function_list=get('nm','-S','--defined-only',obj)
        target_functions={}
        for label in ('X86Vex32Output','X86Sse64Output','X86ImmediateOutput'):
            unit=next(build.rglob(label+'.c.o'))
            target_functions[label]=[v for v in get('nm','-S','--defined-only',unit).splitlines() if 'X86_writeSimpleDetail' in v or 'tryOutput' in v]
        object_info[tag]=dict(sections=get('readelf','-SW',obj).splitlines(),functions=function_list.splitlines(),detail=target_functions)
        asm=get('objdump','-d','--disassemble=tryOutput32',obj)
        object_info[tag]['try32']=asm.splitlines()
        save('relative-object-info',object_info)
        objs={str(p.relative_to(build)):sha(p)for p in build.rglob('*.c.o')};assert len(objs)>=60
        images[tag]=dict(x86=sha(w/('x86-'+tag)),foreign=sha(w/('foreign-'+tag)),archive=sha(lib),objects=objs)
    changed={tag:[Path(k).name for k,v in images['base']['objects'].items() if images[tag]['objects'][k]!=v] for tag in src}
    save('linked',dict(images=images,changed=changed,source=src,dev=dev,iced=m['iced_revision']))
    assert set(changed['lane'])<={'X86Vex32Output.c.o'},changed
    assert 'X86Vex32Output.c.o' in changed['word'] and all(name.startswith('X86') for name in changed['word']),changed
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'pairs.cpp','-ldl','-o',w/'pairs')
    guards={tag:list(map(int,get(w/'pairs',w/'base.so',w/(tag+'.so')).split())) for tag in src}
    assert guards['lane']==guards['word'] and guards['word'][0]==2654208 and guards['word'][2]==9216,guards
    save('pair-boundaries',guards)
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'addresses.cpp','-ldl','-o',w/'targets')
    targets={t:list(map(int,get(w/'targets',w/'base.so',w/(t+'.so')).split())) for t in src}
    assert targets['lane']==targets['word'] and targets['word'][2]==7168
    save('independent-addresses',targets)
    run('clang++','-O2','-std=c++17','-I',base/'include',base/'suite/synctools/x86_simple_output.cpp',lib,'-o',w/'generate')
    gen=get(w/'generate','--i386-disp8-endings');inc=base/'arch/X86/X86GenDisp8Ending32.inc'
    assert gen==inc.read_text()
    save('generated-ending',dict(count=256,sha256=sha(inc)))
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
    from boundaries import verify_ranges
    verify_ranges(w,save)
    from compare import run_programs
    run_programs(r,w,cases,foreign,save)
    # Rebuild a separate observer only after all uninstrumented measurements.
    run('git','-C',base,'restore','--source='+q['commit'],'--staged','--worktree','--','.')
    unit=base/'arch/X86/X86Vex32Output.c'
    the=unit.read_text();key='#define X86_BASE_ONLY_SIB';assert the.count(key)==1
    unit.write_text(the.replace(key,'static uint64_t measure_counts[6];\n__attribute__((visibility("default"))) const uint64_t *measure_address_counters(void) { return measure_counts; }\n'+key))
    hdr=base/'arch/X86/X86MemoryOutputImpl.h';v=hdr.read_text();key='\treturn true;';assert v.count(key)==1
    hdr.write_text(v.replace(key,'#ifdef X86_BASE_ONLY_SIB\n\t++measure_counts[disp_size == 4 ? 2 : disp_size];\n\tmeasure_counts[3] += sib;\n\tmeasure_counts[4] += disp32_only;\n\tmeasure_counts[5] += index != NULL;\n#endif\n'+key))
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    run('clang','-fPIC','-shared','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-o',w/'observer.so')
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'probe.cpp','-ldl','-o',w/'observe')
    census={}
    for name,bits,f,spans,_ in fixtures:
        if bits!=32:continue
        by=[list(map(int,get(w/'observe',w/'observer.so',f,w/(name+'.tsv'),str(opt)).split())) for opt in range(2)]
        assert by[0]==by[1] and len(by[0])==8,census
        census[name]=by[0]
    assert len(census)==3 and any(z[3]>0 for z in census.values())
    save('address-census',census)
    save('complete',dict(complete=True,source=src,neverd=dev,iced=m['iced_revision'],cpu=get('lscpu'),cases=list(cases)))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
