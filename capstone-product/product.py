from pathlib import Path
import hashlib,json,time,os,random,shutil,statistics,subprocess as sp,sys,tempfile
import corpus,avx_corpus,load_ssl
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
assert all(sha(r/(stage+'.patch'))==m[stage]['sha256'] for stage in ('shipping','base','mask'))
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
    command(['cmake','-S',nd,'-B',build,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCMAKE_C_FLAGS=-Wno-error=incompatible-pointer-types-discards-qualifiers','-DNEVERD_LLVM_PREBUILT=OFF','-DBUILD_TESTING=ON','-DNEVERD_ENABLE_WEB_ANALYSIS=OFF','-DNEVERD_ENABLE_CPU_EMULATION=OFF','-DNEVERD_ENABLE_DRIVER_EMULATION=OFF','-DNEVERD_ENABLE_PYTHON_PLUGINS=OFF','-DNEVERD_BUILD_GUI=OFF'],'configure')
    assert 'NEVERD_LLVM_PREBUILT:BOOL=OFF'in (build/'CMakeCache.txt').read_text()
    command(['clang++','-std=c++20','-fsyntax-only','-I',nd/'include','-I',ll/'llvm/include','-I',build/'third_party/llvm-project/llvm/include','-I',cs/'include',nd/'capstone-product.cpp'],'probe-compile-check',nd)
    targets=['NeverDX86DecodeDetailTests','NeverDX86MpxEncodingTests','NeverDX86NoIndexAddressTests']
    from att_tables import locate,modify,compare
    identities={};results={};layouts={}
    for stage in ('shipping','base','seven','eight'):
        patch_stage=stage if stage in ('shipping','base')else 'base'
        git(cs,'restore','--source','HEAD','--worktree','--staged','--','.')
        patches={name:([name] if m[name]['commit']!=m['checkout'] else []) for name in ('shipping','base','mask')}
        for name in patches[patch_stage]:
            command(['git','apply','--index',r/(name+'.patch')],'apply-'+stage+'-'+name,cs)
        assert git(cs,'write-tree')==m[patch_stage]['tree']
        expected_dirty=[]
        if stage in ('seven','eight'):
            import plans
            width=7 if stage=='seven'else 8
            meta=plans.build(cs,width);stored=meta.pop('storage')
            assert meta==json.loads((r/'reference-tables.json').read_bytes())[str(width)]
            command(['cmake','--build',build,'--target','capstone-product',*targets,'--parallel','4'],'build-'+stage,nd)
            expected_dirty=['arch/X86/X86GenAsmWriter.inc']
        else:
            command([sys.executable,nd/'scripts/build.py',build,'--target','LLVMSwiftDemangle','capstone-product',*targets,'--parallel','4'],'build-'+stage,nd)
        assert git(cs,'write-tree')==m[patch_stage]['tree'] and git(cs,'diff','--name-only').splitlines()==expected_dirty and git(ll,'rev-parse','HEAD')==llvm and not git(ll,'diff','HEAD','--name-only')
        command(['ctest','--test-dir',build,'--no-tests=error','--parallel','4','--output-on-failure','--output-junit',out/(stage+'.xml'),'-L','^('+'|'.join(targets)+')$'],'tests-'+stage)
        lib,=build.rglob('libcapstone.a');binary,=build.rglob('capstone-product')
        names=sp.check_output(['nm','--defined-only',binary],text=True)
        assert all(' '+sym in names for sym in ('X86_scanNativeBatch','X86_disasmIterText','RISCV_compact_operands','cs_disasm_iter'))
        objs={str(f.relative_to(build)):sha(f) for f in build.rglob('*.c.o') if '/capstone' in str(f.relative_to(build)) or f.name=='RISCVMapping.c.o'}
        assert len(objs)>=60 and any(k.endswith('RISCVMapping.c.o') for k in objs),list(objs)
        identities[stage]=dict(archive=sha(lib),exe=sha(binary),objects=objs,llvm=llvm,decoder=sha(nd/'lib/decode/Decoder.cpp'))
        from product_layout import record_layout
        save('elf-'+stage,record_layout(binary))
        if stage in ('seven','eight'):
            from static_study import observe_table
            layouts[stage]=observe_table(binary,dict(storage=stored))
        else:
            layouts[stage]=locate(binary,cs)
        save('source-layouts',layouts)
        if stage=='shipping':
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

        assert len(cases)==17 and len({v['name'] for v in cases})==17
        assert sum(6 if c['selector'] in (32,64) else 3 for c in cases)==69
        shutil.copyfile(binary,t/(stage+'.exe'));(t/(stage+'.exe')).chmod(0o755)
        rows={}
        for c in cases:
            sel=str(c['selector']) if c['selector'] in (32,64) else {0:'arm64',1:'arm',2:'riscv64',3:'ppc64el',4:'mips64el'}[c['selector']]
            for mode in (range(6) if c['selector'] in (32,64) else range(3)):
                args=[binary,c['path'],sel,str(mode),'1',*([c['intervals']] if 'intervals' in c else [])]
                values=list(map(int,sp.check_output(args,text=True).split()))
                assert len(values)==5 and values[0]>0 and values[1]>0,(c['name'],mode,values)
                rows[c['name']+'/'+str(mode)]=dict(text=c['text_sha256'],counts=values[1:3],boundary=values[3],score=values[4])
        ssl=next(c for c in cases if c['name']=='libssl3t64-amd64')
        corrected={}
        for mode in range(6):
            argv=[binary,ssl['path'],'64',str(mode),'1',r/'recovered-ifma.tsv']
            vals=list(map(int,sp.check_output(argv,text=True).split()));assert len(vals)==5 and (vals[1:3]==[3277,0])==(stage!='shipping'),(stage,mode,vals)
            corrected[mode]=vals[1:]
        save('ifma-'+stage,corrected)
        assert len(rows)==69
        results[stage]=rows;save('products',identities);save('records',results)
    assert all(v==results['base']for v in results.values())
    assert all(json.loads((out/('ifma-'+stage+'.json')).read_bytes())==json.loads((out/'ifma-base.json').read_bytes())for stage in ('seven','eight'))
    originals=identities['base']['objects']
    for stage in ('seven','eight'):
        new=identities[stage]['objects'];assert set(new)==set(originals)
        diff=sorted(Path(k).name for k in new if new[k]!=originals[k])
        assert diff==['X86ATTInstPrinter.c.o'],(stage,diff)
    from static_study import compare
    compare(t,cases,save)
    save('complete',dict(complete=True,workloads=12,common=len(results['base']),source=m,dev=dev,llvm=llvm,products=identities,active=True))
finally:
    size=sum(f.stat().st_size for f in t.rglob('*')if f.is_file()and not f.is_symlink());shutil.rmtree(t);save('cleanup',dict(bytes=size,removed=not t.exists()))
