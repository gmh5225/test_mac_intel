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
    def link(file,c_library,r_library,options=()):
        run('clang++',w/'driver.o',c_library,r_library,*flags,*options,'-o',file)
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
    c_raw=w/'c-raw';r_raw=w/'r-raw';c_raw.mkdir();r_raw.mkdir()
    c_inst=build_c('-fprofile-generate='+str(c_raw))
    cexe=w/'train-capstone';capi=w/'train-public'
    link(cexe,c_inst,rust_lib,['-fprofile-generate='+str(c_raw)])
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
                args=[engine,mode,2,w/(name+'.text'),w/(name+'.ranges'),bits]
                selected=cexe if engine in ('private','capstone') else rexe
                val=list(map(int,get('setarch',platform.machine(),'-R',selected,*map(str,args),env=dict(os.environ,LLVM_PROFILE_FILE=str((c_raw if selected==cexe else r_raw)/'%m.profraw'))).split()))[2:];assert val==visit(original,args)[2:]
                traces[name+'/'+engine+'/'+str(mode)]=val
    for row in public:
        if row['command']!='sort':continue
        for mode in range(3):
            args=[row['target'],row['path'],mode,2,row['address']]
            val=visit(capi,args)[2:];assert val==visit(api,args)[2:]
            traces[row['target']+'/public/'+str(mode)]=val
    assert len(traces)==81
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
    trained=w/'score-profile';link(trained,trained_c,trained_r);link_api(w/'api-profile',trained_c)
    dll(w/'base.so',ref);dll(w/'profile.so',trained_c)
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',w/'pe32-real-full')
    from static_pe32 import extend
    panels=extend(w,cases,[w/'base.so',w/'profile.so'],get,json.loads((r/'published-panels.json').read_bytes()),'score-profile');save('panels',panels)
    from firmware_inputs import firmware
    bios,bounds,evidence=firmware(w,{k:dict(score=sha(w/('score-'+k))) for k in ('base','profile')})
    assert evidence['records']==8709;save('firmware',evidence)
    for mode in range(3):cases['seabios16/'+str(mode)]=(mode,bios,bounds,'16')
    assert not training.intersection({sha(v[1])for v in cases.values()})
    for stem in ('score','api'):
        for phase in ('base','profile'):shutil.copyfile(w/(stem+'-'+phase),w/(stem+'-'+phase+'-copy'))
    targets={stem:FixedProgram(w,stem,save) for stem in ('score','api')};times={};checks={}
    def measure(key,stem,engines,make_args):
        prog=targets[stem];expected={eng:visit(prog.select('base'),make_args(eng,1)) for eng in engines}
        n=max(1,math.ceil(5e6/min(v[0] for v in expected.values())))
        labels=[(tag+suffix,engine) for tag in ('base','profile') for suffix in ('','-copy') for engine in engines]
        expected={e:visit(prog.select('base'),make_args(e,n))[2:] for e in engines}
        if len(engines)>1:assert len({tuple(v[:3]) for v in expected.values()})==1
        blocks=[];rng=random.Random(key+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME'])
        for _ in range(15):
            rng.shuffle(labels);block={}
            for tag,eng in labels+labels[::-1]:
                v=visit(prog.select(tag),make_args(eng,n));assert v[2:]==expected[eng] and min(v[:2])>0
                b=block.setdefault(tag+'/'+eng,[0,0]);b[0]+=v[0];b[1]+=v[1]
            blocks.append(block)
        times[key]=dict(repeats=n,expected=expected,blocks=blocks);save('timings',times)
    for key,(mode,path,ix,bits) in cases.items():
        if mode==0:
            raw=get(original,'audit','0','1',path,ix,bits)
            assert raw==get(trained,'audit','0','1',path,ix,bits)
            rows=[list(map(int,s.split())) for s in raw.splitlines()];assert all(z[3]==z[4] and z[1]==z[5] for z in rows)
            checks[key]=dict(rows=len(rows),digest=hashlib.sha256(raw.encode()).hexdigest())
        engines=('private','capstone','iced','fast') if mode else ('private','capstone','iced')
        measure('x86/'+key,'score',engines,lambda e,n:[e,mode,n,path,ix,bits])
    for row in public:
        if row['command']!='ls':continue
        for mode in range(3):
            measure(row['target']+'/'+str(mode),'api',['capstone'],lambda e,n:[row['target'],row['path'],mode,n,row['address']])
    assert len(times)==57 and len(checks)==14
    save('boundary-audit',checks)
    save('complete',dict(complete=True,source=source,iced=manifest['iced_revision'],independent_training=11,heldout_x86=len(checks),cases=len(times),images={k:{s:sha(w/(s+'-'+k)) for s in ('api','score')} for k in ('base','profile')}))

