from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from profile_corpus import deb_binary
from bolt_training import fetch
import hashlib,io,json,math,os,platform,random,shutil,subprocess as sp

def group(r,w,base,build,lib,rust_lib,flags,save,manifest,cases):
    def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*a,env=None):return sp.check_output(a,text=True,env=env).strip()
    def run(*a,env=None,cwd=None):
        cp=sp.run(a,text=True,stdout=sp.PIPE,stderr=sp.STDOUT,env=env,cwd=cwd)
        if cp.returncode:raise RuntimeError(str(list(map(str,a)))+' '+cp.stdout[-6200:])
    def link(file,c_library,r_library,options=(),driver=None):
        run('clang++',driver or w/'driver.o',c_library,r_library,*flags,*options,'-o',file)
    def link_api(file,library,options=()):
        run('clang++','-O3','-std=c++17','-I',base/'include',r/'public-only.cpp',library,*flags,*options,'-o',file)
    def visit(file,args):
        return list(map(int,get('setarch',platform.machine(),'-R',file,*map(str,args)).split()))
    def dll(file,library):
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',library,'-Wl,--no-whole-archive','-lm','-o',file)
    def build_c(flag):
        run('cmake','-S',w/'project','-B',build,'-DCMAKE_C_FLAGS='+' '.join([initial,flag]).strip())
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        return lib
    def build_rust(option):
        target=w/'rust-profile-build'
        run('cargo','build','--release','--locked','--target',host,cwd=w/'adapter',env=dict(os.environ,CARGO_TARGET_DIR=str(target),RUSTFLAGS=option))
        return target/host/'release/libiced_compare.a'
    assert platform.machine()=='x86_64'
    source=json.loads((r/'source.json').read_bytes())['base']
    assert get('git','-C',base,'write-tree')==source['tree']
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    # All archives share source, codegen target and driver. The two profile
    # runtimes are linked into different training programs.
    initial=next(s.split('=',1)[1] for s in (build/'CMakeCache.txt').read_text().splitlines() if s.startswith('CMAKE_C_FLAGS:STRING='))
    ref=w/'untrained-capstone.a';shutil.copyfile(lib,ref)
    original=w/'score-base';link(original,ref,rust_lib)
    proof=json.loads((r/'base-images.json').read_bytes())['x86_64']
    assert sha(ref)==proof['archive'] and sha(original)==proof['score_program']
    api=w/'api-base';link_api(api,ref)
    train=fetch(r,w);assert len(train)==6
    public=[]
    for row in json.loads((r/'training.json').read_bytes()):
        arch=row['arch'];target='aarch64' if arch=='arm64' else arch
        deb=w/('pgo-'+arch+'.deb')
        run('curl','-fsSL','--retry','3','--max-time','120',row['url'],'-o',deb);assert sha(deb)==row['package_sha256']
        for command in ('sort','ls'):
            data=deb_binary(deb,command);section=ELFFile(io.BytesIO(data)).get_section_by_name('.text')
            path=w/('pgo-'+arch+'-'+command+'.text');path.write_bytes(section.data())
            public.append(dict(target=target,command=command,text=sha(path),package=sha(deb),path=str(path),address=section['sh_addr']))
        deb.unlink()
    testing={sha(v[1]) for v in cases.values()}|{v['text'] for v in public if v['command']=='ls'}
    training={v['text_sha256'] for v in train}|{v['text'] for v in public if v['command']=='sort'}
    assert len(training)==11 and not testing.intersection(training)
    save('fixtures',dict(training=train,public=public,heldout=sorted(testing)))
    sysroot=Path(get('rustc','--print','sysroot'));host=next(v.split(': ',1)[1] for v in get('rustc','-vV').splitlines() if v.startswith('host: '))
    rust_merge=sysroot/'lib/rustlib'/host/'bin/llvm-profdata';assert rust_merge.is_file()
    clang_major=get('clang','-dumpversion').split('.')[0]
    cm=shutil.which('llvm-profdata-'+clang_major) or shutil.which('llvm-profdata')
    assert cm and ('LLVM version '+clang_major+'.' in get(cm,'--version') or 'version '+clang_major+'.' in get(cm,'--version'))
    save('toolchains',dict(rust=get('rustc','-vV'),clang=get('clang','--version'),rust_merge=get(rust_merge,'--version'),clang_merge=get(cm,'--version')))
    shutil.copy2(original,w/'score-prior')
    assert os.access(w/'score-prior',os.X_OK) and sha(w/'score-prior')==proof['score_program']
    shutil.copyfile(r/'observed.cpp',w/'driver.cpp')
    shutil.copyfile(r/'observed.rs',w/'adapter'/'iced.rs')
    sink=w/'text_observer.o'
    run('clang','-std=c11','-O2','-c',r/'text_observer.c','-o',sink)
    run('clang','-std=c11','-O2','-DOBSERVER_TEST',r/'text_observer.c','-o',w/'observer-test')
    run(w/'observer-test')
    flags=[*flags,sink]
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',w/'driver.cpp','-o',w/'driver.o')
    built=build_rust('')
    rust_lib=w/'observed-iced.a';shutil.copyfile(built,rust_lib)
    link(original,ref,rust_lib)
    c_raw=w/'c-raw';r_raw=w/'r-raw';c_raw.mkdir();r_raw.mkdir()
    c_inst=build_c('-fprofile-generate='+str(c_raw))
    cexe=w/'train-capstone';capi=w/'train-public'
    os.environ['CLANG_PROFILE_TOOL']=cm
    cdriver=w/'driver-instrumented.o'
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',w/'driver.cpp','-fprofile-generate='+str(c_raw),'-o',cdriver)
    link(cexe,c_inst,rust_lib,['-fprofile-generate='+str(c_raw)],driver=cdriver)
    link_api(capi,c_inst,['-fprofile-generate='+str(c_raw)])
    rust_intr=build_rust('-Cprofile-generate='+str(r_raw))
    profiler,=Path(get('rustc','--print','target-libdir')).glob('libprofiler_builtins-*.rlib')
    rexe=w/'train-iced'
    # The C++ driver provides main. Link the runtime shipped with this rustc,
    # selecting its initialization hook even on a purely counter-based profile.
    link(rexe,ref,rust_intr,['-Wl,-u,__llvm_profile_runtime',profiler])
    save('profile-runtime',dict(rust_archive=profiler.name,sha256=sha(profiler)))
    traces={}
    for row in train:
        name=row['name'];bits=32 if row['arch']=='i386' else 64
        for mode in (0,1,2):
            for engine in (('capstone','private','iced','fast') if mode else ('capstone','private','iced')):
                selected=cexe if engine in ('private','capstone') else rexe
                args=[engine,mode,2,w/(name+'.text'),w/(name+'.ranges'),bits]
                prior=visit(w/'score-prior',args)[2:]
                for kind in (range(4) if mode else (0,)):
                    command=[*args,kind]
                    val=list(map(int,get('setarch',platform.machine(),'-R',selected,*map(str,command),
                                         env=dict(os.environ,LLVM_PROFILE_FILE=str((c_raw if selected==cexe else r_raw)/'%m.profraw'))).split()))[2:]
                    assert val==visit(original,command)[2:]
                    assert val[:-1]==prior[:-1] and ((val[-1]==prior[-1]) if kind<3 else (val[-1]!=prior[-1]))
                    key='/'.join((name,engine,str(mode),str(kind)))
                    traces[key]=val
                    if selected==rexe:
                        other=list(map(int,get('setarch',platform.machine(),'-R',cexe,*map(str,command),
                                               env=dict(os.environ,LLVM_PROFILE_FILE=str(c_raw/'%m.profraw'))).split()))[2:]
                        assert other==val;traces['cpp/'+key]=other
    for row in public:
        if row['command']!='sort':continue
        for mode in range(3):
            args=[row['target'],row['path'],mode,2,row['address']]
            val=visit(capi,args)[2:];assert val==visit(api,args)[2:]
            traces[row['target']+'/public/'+str(mode)]=val
    assert len(traces)==327
    profiles={}
    for tool,label,raw in [(cm,'capstone',c_raw),(rust_merge,'iced',r_raw)]:
        bins=list(raw.glob('*.profraw'));assert bins and sum(x.stat().st_size for x in bins)>0
        out=w/(label+'.profdata');run(tool,'merge','-o',out,*bins)
        profiles[label]=dict(bytes=out.stat().st_size,sha256=sha(out),summary=get(tool,'show',out)[-5500:])
        shutil.rmtree(raw)
    save('profiles',dict(profiles=profiles,traces=traces))
    trained_c=build_c('-fprofile-use='+str(w/'capstone.profdata')+' -Werror=profile-instr-out-of-date')
    trained_r=build_rust('-Cprofile-use='+str(w/'iced.profdata'))
    assert sha(trained_c)!=sha(ref) and sha(trained_r)!=sha(rust_lib)
    from measure_outputs import collect
    collect(r,w,base,ref,trained_c,trained_r,original,flags,source,manifest,cases,save)
