from pathlib import Path
import hashlib,json,time,os,random,shutil,statistics,subprocess as sp,sys,tempfile
import corpus,avx_corpus,load_ssl
from fixed_program import FixedProgram
from writer_layout import capture
r=Path(__file__).resolve().parent;nd=r.parent/'neverd';out=r.parent/'product-evidence';out.mkdir(exist_ok=True)
cs=nd/'third_party/capstone';ll=nd/'third_party/llvm-project'
def save(n,v):(out/(n+'.json')).write_text(json.dumps(v,indent=2)+'\n')
def command(args,label,cwd=None):
    print(label,flush=True)
    with (out/(label+'.log')).open('w')as f:z=sp.run(list(map(str,args)),stdout=f,stderr=sp.STDOUT,cwd=cwd)
    if z.returncode:print((out/(label+'.log')).read_text(errors='replace')[-3500:],flush=True);z.check_returncode()
def git(path,*args):return sp.check_output(['git','-C',path,*args],text=True).strip()
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
m=json.loads((r/'source.json').read_text());dev=m['dev']
assert git(nd,'rev-parse','HEAD')==dev and git(cs,'rev-parse','HEAD')==m['checkout']
assert all(sha(r/(stage+'.patch'))==m[stage]['sha256'] for stage in ('base', 'correct', 'mapped', 'shared'))
assert git(cs,'write-tree')==git(cs,'rev-parse','HEAD^{tree}')
llvm=git(ll,'rev-parse','HEAD');remote=git(ll,'ls-remote','origin','refs/heads/main').split()[0];assert llvm==remote
save('source',dict(m,llvm=llvm,main_at_start=remote,prebuilt=False))
t=Path(tempfile.mkdtemp(dir=os.environ['RUNNER_TEMP']))
try:
    build=t/'build';cases=corpus.prepare(r,t,out,command)
    foreign=[z for z in cases if z['name'].startswith(('arm64-','mips64el-'))]
    selected={'putty-32-0.85','putty-64-0.85','arm64-ls','mips64el-ls','arm-ls','ppc64el-ls','riscv64-ls'}
    cases=[c for c in cases if c['name'] in selected]
    assert {c['name']for c in cases}==selected
    specs=json.loads((r/'mips-samples.json').read_text())['fixtures']
    ls=next(c for c in cases if c['name']=='mips64el-ls');pkg=t/'corpus'/ls['package_sha256']
    for name,spec in specs.items():
        assert sha(pkg)==spec['package'];elf=corpus.deb_binary(pkg,spec['command'])
        assert corpus.digest(elf)==spec['binary_sha256'];data=corpus.elf_text(elf)
        assert corpus.digest(data)==spec['sha256']
        if name==ls['name']:assert ls['text_sha256']==spec['sha256'];continue
        dest=t/(name+'.text');dest.write_bytes(data)
        case=dict(name=name,path=str(dest),selector=4,text_sha256=spec['sha256']);cases.append(case)
        if not any(x['name']==name for x in foreign):foreign.append(case)
    save('mips-inputs',specs)
    ppc=json.loads((r/'ppc-samples.json').read_bytes())['fixtures']
    pkg=t/'corpus'/ppc['ppc64el-ls']['package'];assert sha(pkg)==ppc['ppc64el-ls']['package']
    for name,spec in ppc.items():
        if name=='ppc64el-ls':
            assert next(c for c in cases if c['name']==name)['text_sha256']==spec['sha256']
            continue
        data=corpus.elf_text(corpus.deb_binary(pkg,name.split('-')[1]))
        assert len(data)==spec['bytes'] and corpus.digest(data)==spec['sha256']
        dest=t/(name+'.text');dest.write_bytes(data)
        cases.append(dict(name=name,path=str(dest),selector=3,text_sha256=spec['sha256']))
    save('ppc-inputs',ppc)
    rv=next(c for c in cases if c['name']=='riscv64-ls')
    elf=corpus.deb_binary(t/'corpus'/rv['package_sha256'],'ls')
    assert corpus.digest(elf)==rv['binary_sha256'] and corpus.digest(corpus.elf_text(elf))==rv['text_sha256']
    assert elf[:6]==b'\x7fELF\x02\x01' and int.from_bytes(elf[48:52],'little')&1
    assert b'rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_' in elf
    save('new-architectures',dict(riscv=rv['binary_sha256'],ppc=next(c['binary_sha256'] for c in cases if c['name']=='ppc64el-ls')))
    for f in ('libmvec.py','libmvec.json'):shutil.copy2(r/f,t/f)
    command([sys.executable,t/'libmvec.py'],'libmvec')
    glibc=json.loads((t/'libmvec.json').read_text());cases.append(dict(name='libmvec-amd64',selector=64,path=str(t/'libmvec.text'),text_sha256=glibc['text_sha256']))
    cases.append(avx_corpus.prepare(r,t,out,command))
    data=load_ssl.prepare(r,t,out,command)
    cases.append(data)
    shutil.copyfile(r/'probe.cpp',nd/'capstone-product.cpp')
    with (nd/'CMakeLists.txt').open('a') as f:f.write('\nadd_executable(capstone-product capstone-product.cpp)\ntarget_link_libraries(capstone-product PRIVATE NeverDDecode)\n')
    shutil.copyfile(r/'reference.cpp',nd/'capstone-reference.cpp')
    with (nd/'CMakeLists.txt').open('a') as f:f.write('\nadd_executable(capstone-reference capstone-reference.cpp)\ntarget_link_libraries(capstone-reference PRIVATE NeverDDecode)\n')
    command(['cmake','-S',nd,'-B',build,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCMAKE_C_FLAGS=-Wno-error=incompatible-pointer-types-discards-qualifiers','-DNEVERD_LLVM_PREBUILT=OFF','-DBUILD_TESTING=ON','-DNEVERD_ENABLE_WEB_ANALYSIS=OFF','-DNEVERD_ENABLE_CPU_EMULATION=OFF','-DNEVERD_ENABLE_DRIVER_EMULATION=OFF','-DNEVERD_ENABLE_PYTHON_PLUGINS=OFF','-DNEVERD_BUILD_GUI=OFF'],'configure')
    assert 'NEVERD_LLVM_PREBUILT:BOOL=OFF'in (build/'CMakeCache.txt').read_text()
    command(['clang++','-std=c++20','-fsyntax-only','-I',nd/'include','-I',ll/'llvm/include','-I',build/'third_party/llvm-project/llvm/include','-I',cs/'include',nd/'capstone-product.cpp'],'probe-compile-check',nd)
    targets=['NeverDX86DecodeDetailTests','NeverDX86MpxEncodingTests','NeverDX86NoIndexAddressTests']
    stages=('base', 'correct', 'mapped', 'shared')
    results={};images={};object_sets={};tokens={}
    for stage in stages:
        git(cs,'read-tree','--reset','-u','HEAD')
        assert not git(cs,'diff','HEAD','--name-only')
        if stage!='base':
            command(['git','apply','--index',r/(stage+'.patch')],'apply-'+stage,cs)
        assert git(cs,'write-tree')==m[stage]['tree']
        command([sys.executable,nd/'scripts/build.py',build,'--target','LLVMSwiftDemangle','capstone-product',*(['capstone-reference']if stage=='base'else []),*targets,'--parallel','4'],'build-'+stage,nd)
        assert git(cs,'write-tree')==m[stage]['tree'] and not git(cs,'diff','--name-only')
        assert git(ll,'rev-parse','HEAD')==llvm and not git(ll,'diff','HEAD','--name-only')
        command(['ctest','--test-dir',build,'--no-tests=error','--parallel','4','--output-on-failure','--output-junit',out/(stage+'.xml'),'-L','^('+'|'.join(targets)+')$'],'tests-'+stage)
        lib,=build.rglob('libcapstone.a');binary,=build.rglob('capstone-product')
        symbols=sp.check_output(['nm','--defined-only',binary],text=True)
        assert all(' '+k in symbols for k in ('X86_scanNativeBatch','X86_disasmIterText','X86_ATT_printInst','cs_disasm_iter'))
        memberlist=sp.check_output(['ar','t',lib],text=True).splitlines()
        assert len(memberlist)==len(set(memberlist))
        objects={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest()for n in memberlist}
        object_sets[stage]=objects
        if stage!='base':
            previous=object_sets['base' if stage=='correct' else 'correct']
            changes={n for n in objects.keys()|previous.keys() if objects.get(n)!=previous.get(n)}
            order=list(previous)
            if stage=='correct':expected={'X86Mapping.c.o'}
            else:
                expected={'X86VexRegisterImmediate.c.o'}
                if os.uname().machine=='aarch64':
                    expected.add('X86Sse64Output.c.o')
                    if stage=='shared':expected.add('X86VectorFallback64.c.o')
                    if stage=='mapped':
                        leaf='X86Vex2MemoryOutput.c.o';expected.add(leaf)
                        peers=['X86MemoryFallback32.c.o','X86RegisterFallback32.c.o','AliasPatternLookup.c.o',leaf]
                        order=[n for n in order if n not in peers]
                        j=order.index('X86Vex32Output.c.o')+1;order[j:j]=peers
            assert changes==expected and list(objects)==order,(stage,changes,expected,order,list(objects))
        images[stage]=dict(archive=sha(lib),program=sha(binary),members=memberlist);save('images',images)
        shutil.copy2(binary,t/(stage+'.exe'))
        if stage=='base':
            ref,=build.rglob('capstone-reference');shutil.copy2(ref,t/'oracle-product')
        if stage=='base':
            import frozen_ssl64
            name,bits,path,spans,metadata=next(iter(frozen_ssl64.prepare(t)));q=json.loads((r/'ssl64-extents.json').read_text())
            assert name=='libssl3t64-amd64' and bits==64 and len(spans)==q['input_functions'] and sha(path)==q['text_sha256']
            intervals=t/'openssl-amd64.tsv';intervals.write_text(''.join('%d %d %d\n'%s for s in spans))
            command(['clang++','-O2','-I',cs/'include',r/'vectors.cpp',lib,'-o',t/'vectors'],'vectors')
            views=[list(map(int,x.split()))for x in sp.check_output([t/'vectors','64',path,intervals],text=True).splitlines()]
            assert len(views)==len(spans)
            skip={tuple(s[:3]) for s in q['excluded_incompatible_extents']}
            chosen=[z for z,(total,vectors) in zip(spans,views)if tuple(z)not in skip and vectors>=8 and vectors>=.15*total]
            intervals.write_text(''.join('%d %d %d\n'%s for s in chosen));assert len(chosen)==320 and sha(intervals)==q['extent_sha256']
            cases.append(dict(name=name,selector=bits,path=str(path),intervals=str(intervals),text_sha256=q['text_sha256']))
            save('openssl64-input',dict(extents=len(chosen),bytes=sum(n for _,n,_ in chosen),input=q))
        if stage=='base':
            assert len(cases)==17
            ssl=next(c for c in cases if c['name']=='libssl3t64-amd64')
            cases.append(dict(ssl,name='openssl-ifma',intervals=str(r/'recovered-ifma.tsv')))
        assert len(cases)==18
        def args(c,style,reps):
            sel=str(c['selector']) if c['selector'] in (32,64) else {0:'arm64',1:'arm',2:'riscv64',3:'ppc64el',4:'mips64el'}[c['selector']]
            return [c['path'],sel,str(style),str(reps),*([c['intervals']] if 'intervals' in c else [])]
        def native(exe,c,style,reps,env=None):
            return list(map(int,sp.check_output([exe,*args(c,style,reps)],text=True,env=env).split()))
        rows={}
        for case in cases:
            for style in (range(6) if case['selector'] in (32,64) else range(3)):
                key=case['name']+'/'+str(style);v=native(binary,case,style,1);assert len(v)==5 and v[1]>0
                env=dict(os.environ)
                if case['selector'] in (32,64) and style in (0,3):env['EXPECT_TYPED_SCAN']='1'
                if stage!='base':env['EXPECT_MODE_VECTOR_WRITES']='1'
                oracle=native(t/'oracle-product',case,style,1,env)
                assert v[1:]==oracle[1:],(stage,key,v,oracle)
                if stage!='base' and (case['selector']!=32 or style not in (2,5)):
                    assert v[1:]==results['base'][key],(stage,key,v)
                rows[key]=v[1:]
        assert len(rows)==75;results[stage]=rows;save('records',results)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    for st in stages:
        shutil.copy2(t/(st+'.exe'),t/('product-'+st))
        shutil.copy2(t/(st+'.exe'),t/('product-'+st+'-copy'))
    fixed=FixedProgram(t,'product',save);aff=['setarch',os.uname().machine,'-R']
    def timed(tag,c,style,n):
        env=dict(os.environ,NEVERD_PROBE_BOTH_CLOCKS='1')
        x=list(map(int,sp.check_output([*aff,fixed.select(tag),*args(c,style,n)],text=True,env=env).split()))
        assert len(x)==6 and min(x[0],x[-1])>0
        return x
    targets_by_case={'putty-32-0.85':(0,1,2,4,5),'putty-64-0.85':(1,2,4,5),'jpeg-avx2-i386':(1,2,4,5),
                     'libmvec-amd64':(1,2,4,5),'libssl3t64-i386':(1,2),'libssl3t64-amd64':(1,2),'openssl-ifma':(1,2,4,5),
                     'arm-ls':(0,1,2),'arm64-ls':(0,1,2),'mips64el-ls':(0,1,2),'ppc64el-ls':(0,1,2),'riscv64-ls':(0,1,2)}
    assert set(targets_by_case)<={c['name'] for c in cases}
    timings={}
    for c in cases:
        for style in targets_by_case.get(c['name'],()):
            key=c['name']+'/'+str(style);one=timed('base',c,style,1)
            # The C++ consumer reports CPU and wall microseconds.
            reps=max(1,round(10000/one[0]));want={st:timed(st,c,style,reps)[1:-1] for st in stages}
            labels=[stage+suffix for stage in stages for suffix in ('','-copy')];blocks=[]
            rng=random.Random('ATT product '+key+' '+os.environ['RUNNER_NAME']+' '+os.environ['GITHUB_RUN_ID'])
            for _ in range(19):
                rng.shuffle(labels);block={}
                for tag in labels+labels[::-1]:
                    val=timed(tag,c,style,reps);assert val[1:-1]==want[tag.removesuffix('-copy')]
                    z=block.setdefault(tag,[0,0]);z[0]+=val[0];z[1]+=val[-1]
                blocks.append(block)
            timings[key]=dict(blocks=blocks,reps=reps,checksum=want);save('timings',timings)
    save('complete',dict(complete=True,stages=stages,source=m,dev=dev,llvm=llvm,workloads=len(timings),semantic_cases=75,isa=os.uname().machine,images=images))
finally:
    n=sum(x.stat().st_size for x in t.rglob('*') if x.is_file() and not x.is_symlink());shutil.rmtree(t);save('cleanup',dict(bytes=n,removed=not t.exists()))

