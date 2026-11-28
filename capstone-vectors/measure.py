from pathlib import Path
import ctypes,hashlib,itertools,json,math,os,platform,random,shutil,statistics,subprocess as sp,sys,tempfile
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
    images={};symbols={};src={t:rd(r/(t+'.json')) for t in ('lane','word')}
    bindings={}
    for tag in ('base','lane','word'):
        if tag!='base':
            fix=src[tag];patch=r/(tag+'.patch')
            assert fix['parent']==q['commit'] and sha(patch)==fix['sha256']
            run('git','-C',base,'reset','--hard',q['commit'])
            run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree').strip()==fix['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',w/('x86-'+tag))
        run('clang++',w/'foreign.o',w/'ref.o',lib,*flags,'-o',w/('foreign-'+tag))
        run('clang++',w/'foreign.o',lib,*flags,'-o',w/('ordinary-'+tag))
        export=w/'count.c';export.write_text((r/'export.c').read_text()+'''
static uint64_t calls,hits;
uint64_t count_vex2(bool success){return success?hits:calls;}
#ifdef VEX_COUNTER
extern uint32_t __real_X86_scanIteratorWord(cs_mode,const uint8_t*,size_t);
uint32_t probe_scan_word(cs_mode mode,const uint8_t *p,size_t n){
    return __real_X86_scanIteratorWord(mode,p,n);
}
uint32_t __wrap_X86_scanIteratorWord(cs_mode mode,const uint8_t *p,size_t n){
    uint32_t word=__real_X86_scanIteratorWord(mode,p,n);++calls;hits+=word!=0;return word;
}
#endif
''')
        instrumentation=[] if tag=='base'else ['-DVEX_COUNTER','-Wl,--wrap=X86_scanIteratorWord']
        run('clang','-fPIC','-shared','-I',base/'include',export,r/'handoff.c',*instrumentation,*(['-DPUBLIC_HANDOFF']if tag!='base'else []),'-Wl,--wrap=X86_disasmIterText','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-o',w/(tag+'.so'))
        bindings[tag]={}
        for client in ('ordinary','foreign','x86'):
            exe=w/(client+'-'+tag)
            lines=[v.split()for v in get('nm','-n','--defined-only',exe).splitlines()]
            names={v[-1]:v[0] for v in lines if len(v)>=3}
            assert 'cs_disasm_iter' in names
            selected=[name for name in ('X86_scanIteratorWord',) if name in names]
            assert len(selected)==(0 if tag=='base' else 1),(tag,client,selected)
            bindings[tag][client]={'public':names['cs_disasm_iter'],'records':{k:names[k] for k in selected}}
            readers=[name for name in ('X86_disasmIterText','X86_disasmIter32') if name in names]
            assert len(readers)==(0 if tag=='base' and client=='ordinary' else 2),(tag,client,readers)
            bindings[tag][client]['readers']={k:names[k] for k in readers}
        handoffs=ctypes.CDLL(str(w/(tag+'.so'))).public_reader_handoffs()
        assert handoffs==(0 if tag=='base' else 4),(tag,handoffs)
        bindings[tag]['x86']['public_text_handoffs']=handoffs
        save('actual-bindings',bindings)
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
        objs={str(p.relative_to(build)):sha(p)for p in build.rglob('*.c.o')};assert len(objs)>=60
        images[tag]=dict(x86=sha(w/('x86-'+tag)),foreign=sha(w/('foreign-'+tag)),archive=sha(lib),objects=objs)
    changed={tag:[Path(k).name for k,v in images['base']['objects'].items() if images[tag]['objects'][k]!=v] for tag in src}
    save('linked',dict(images=images,changed=changed,source=src,dev=dev,iced=m['iced_revision']))
    for tag,objects in changed.items():
        assert 'X86DisassemblerDecoder.c.o' in objects and set(images['base']['objects'])<=set(images[tag]['objects']),objects
        extra=set(images[tag]['objects'])-set(images['base']['objects'])
        assert {Path(k).name for k in extra}=={'X86IteratorScanPlan.c.o'},extra
    save('isolated-objects',{tag:{Path(k).name:v for k,v in images[tag]['objects'].items() if Path(k).name in ('X86IteratorScanPlan.c.o','X86BatchScan.c.o')} for tag in images})
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'scan.cpp','-ldl','-o',w/'vex')
    vex={tag:list(map(int,get(w/'vex',w/'base.so',w/(tag+'.so')).split()))for tag in src}
    assert vex['lane'][:2]==vex['word'][:2] and all(v[3] for v in vex.values());save('public-scan-contract',vex)
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'options.cpp','-ldl','-o',w/'options')
    options={tag:list(map(int,get(w/'options',w/'base.so',w/(tag+'.so')).split())) for tag in src}
    assert options['lane']==options['word'] and options['lane'][0]>500000 and options['lane'][2]>0;save('entry-options',options)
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
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'projection.cpp','-ldl','-o',w/'projection')
    census={}
    for key,case in cases.items():
        if case[0]:continue
        name=key.rsplit('/',1)[0]
        bins={tag:[list(map(int,ln.split()))for ln in get(w/'projection',w/(tag+'.so'),*case[1:]).splitlines()]for tag in ('lane','word')}
        assert all(len(z)==4 and all(len(row)==5 and row[3]<=row[2]<=row[0] and row[3]<=row[4]<=row[1] for row in z)for z in bins.values()),(name,bins)
        assert [v[:2]+v[4:]for v in bins['lane']]==[v[:2]+v[4:]for v in bins['word']] and bins['word'][0][2:4]==[0,0],(name,bins)
        census[name]=bins;save('scan-program-projections',census)
    assert len(cases)==18
    from boundaries import verify_ranges
    verify_ranges(w,save)
    from compare import run_programs
    run_programs(r,w,cases,foreign,save)
    save('complete',dict(complete=True,source=src,neverd=dev,iced=m['iced_revision'],cpu=get('lscpu'),cases=list(cases)))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
