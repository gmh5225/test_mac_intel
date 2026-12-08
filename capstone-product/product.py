from pathlib import Path
import hashlib,io,json,os,platform,shutil,struct,subprocess as sp,sys,tempfile,xml.etree.ElementTree as ET,zipfile
import avx_corpus,corpus,frozen_ssl64,static_pe32
r=Path(__file__).resolve().parent;nd=r.parent/'neverd';cs=nd/'third_party/capstone';ll=nd/'third_party/llvm-project';out=r.parent/'product-evidence';out.mkdir(exist_ok=True)
m=json.loads((r/'source.json').read_bytes())
def save(n,v):(out/(n+'.json')).write_text(json.dumps(v,indent=2)+'\n')
def get(*args,**kw):return sp.check_output(args,text=True,**kw).strip()
def command(args,label,cwd=None):
    print(label,flush=True)
    with (out/(label+'.log')).open('w') as f:
        z=sp.run(args,cwd=cwd,stdout=f,stderr=sp.STDOUT)
    if z.returncode:print((out/(label+'.log')).read_text(errors='replace')[-3000:],flush=True);z.check_returncode()
def git(repo,*args):return get('git','-C',repo,*args)
def sha(x):return hashlib.sha256(x).hexdigest()
assert git(nd,'rev-parse','HEAD')==m['dev'] and git(nd,'rev-parse','HEAD:third_party/capstone')==git(cs,'rev-parse','HEAD')==m['checkout']
llvm=git(ll,'rev-parse','HEAD');remote=git(ll,'ls-remote','origin','refs/heads/main').split()[0]
if llvm!=remote:
    command(['git','-C',ll,'fetch','--depth','1','origin','refs/heads/main'],'refresh-llvm');command(['git','-C',ll,'checkout','-q','--detach','FETCH_HEAD'],'checkout-llvm');llvm=git(ll,'rev-parse','HEAD')
assert llvm==remote
save('source',dict(m,llvm=llvm,llvm_main_at_start=remote,prebuilt=False))
save('cpu',json.loads(get('lscpu','--json')))
w=Path(tempfile.mkdtemp(dir=os.environ['RUNNER_TEMP']))
try:
    b=w/'build';all_cases=corpus.prepare(r,w,out,command);wanted={'putty-32-0.85','putty-64-0.85','arm64-ls','arm-ls','mips64el-ls','ppc64el-ls','riscv64-ls'}
    cases=[q for q in all_cases if q['name'] in wanted];assert {q['name'] for q in cases}==wanted
    cases.append(avx_corpus.prepare(r,w,out,command))
    name,bits,f,spans,metadata=next(iter(frozen_ssl64.prepare(w)));manifest=json.loads((r/'ssl64-extents.json').read_bytes());assert name=='libssl3t64-amd64' and bits==64 and sha(Path(f).read_bytes())==manifest['text_sha256']
    cases.append(dict(name='openssl-ifma',selector=64,path=str(f),intervals=str(r/'recovered-ifma.tsv'),text_sha256=manifest['text_sha256']))
    for k in ('libmvec.py','libmvec.json'):shutil.copyfile(r/k,w/k)
    command([sys.executable,w/'libmvec.py'],'libmvec');f=w/'libmvec.text';digest=json.loads((w/'libmvec.json').read_bytes())['text_sha256'];assert sha(f.read_bytes())==digest
    cases.append(dict(name='libmvec-amd64',selector=64,path=str(f),text_sha256=digest))
    pack=w/'python.zip';command(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','180',static_pe32.URL,'-o',pack],'download-pe32');assert sha(pack.read_bytes())==static_pe32.PACKAGE
    with zipfile.ZipFile(pack) as zipped:
        ext=json.loads((r/'pe32-extension-inputs.json').read_bytes())
        assert ext['package']==static_pe32.PACKAGE and ext['url']==static_pe32.URL
        modules=dict(static_pe32.FILES)
        for member in ('pyexpat.pyd','_ctypes.pyd'):
            q=ext['modules'][member];modules[member]=(member,q['file_sha256'],q['bytes'],q['text_sha256'])
        for label,(member,digest,length,section) in modules.items():
            row=ext['modules'][member];assert [digest,length,section]==[row['file_sha256'],row['bytes'],row['text_sha256']]
            raw=zipped.read(member);assert sha(raw)==digest;pe=struct.unpack_from('<I',raw,0x3c)[0];opt=pe+24;nsec=struct.unpack_from('<H',raw,pe+6)[0];size=struct.unpack_from('<H',raw,pe+20)[0];off,=[i for i in range(opt+size,opt+size+40*nsec,40) if raw[i:i+8].rstrip(bytes(1))==b'.text']
            vs,rva,rs,begin=struct.unpack_from('<4I',raw,off+8);text=raw[begin:begin+min(vs,rs)];assert len(text)==length and sha(text)==section
            assert rva+struct.unpack_from('<I',raw,opt+28)[0]==row['base']
            f=w/(label+'.bin');f.write_bytes(text);ix=w/(label+'.tsv');ix.write_text(f'0 {length} {rva+struct.unpack_from("<I",raw,opt+28)[0]}\n')
            cases.append(dict(name=label,selector=32,path=str(f),intervals=str(ix),text_sha256=section))
    refs=json.loads((r/'ppc-inputs.json').read_bytes())
    package=w/'corpus'/'e957dbba78571202de4302b94b977157d461c772f1710be8502e2ef920d7c124'
    assert sha(package.read_bytes())==package.name
    for label,record in refs.items():
        raw=corpus.deb_binary(package,label.split('-',1)[1]);text=corpus.elf_text(raw)
        assert sha(raw)==record['binary'] and sha(text)==record['text'] and len(text)==record['bytes']
        if label=='ppc64el-ls':
            assert [row['text_sha256'] for row in cases if row['name']==label]==[record['text']]
            continue
        f=w/(label+'.text');f.write_bytes(text)
        ix=w/(label+'.tsv');ix.write_text(f'0 {len(text)} {record["address"]}\n')
        cases.append(dict(name=label,selector=3,path=str(f),intervals=str(ix),text_sha256=record['text']))
    import kernel_inputs
    kernels=kernel_inputs.prepare(r,w,command);cases.extend(kernels)
    from pe_vectors import prepare as jpeg_pe32
    dll=jpeg_pe32(w,json.loads((r/'pe-inputs.json').read_bytes()))
    save('windows-simd',dll)
    for name in dll['sets']:
        cases.append(dict(name=name,selector=32,path=str(w/'libjpeg-pe32.text'),intervals=str(w/(name+'.tsv')),text_sha256=dll['text']))
    from vlc import cases as prepare_vlc
    vlc_samples, vlc_manifest = prepare_vlc(w, json.loads((r/'vlc.json').read_bytes()))
    for name, (binary, index, bits) in vlc_samples.items():
        assert bits == '32'
        cases.append(dict(name=name,selector=32,path=str(binary),intervals=str(index),
                          text_sha256=vlc_manifest[name]['text']))
    save('vlc-samples',vlc_manifest)
    assert len({c['name'] for c in cases})==len(cases)==36;save('inputs',{c['name']:c['text_sha256'] for c in cases})
    shutil.copyfile(r/'product-records.cpp',nd/'capstone-product.cpp');shutil.copyfile(r/'public-route.cpp',nd/'capstone-public.cpp')
    with (nd/'CMakeLists.txt').open('a') as f:
        template=(r/'reference.cmake').read_text()
        f.write(chr(10)+template.replace('@PROBE_PYTHON@',sys.executable).replace('@PROBE_SCRIPT@',str(r/'public_member.py'))+chr(10))
    save('toolchain',dict(cmake=get('cmake','--version').splitlines()[0],clang=get('clang','--version').splitlines()[0],
                          linker=get('ld','--version').splitlines()[0]))
    command(['cmake','-S',nd,'-B',b,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCMAKE_C_FLAGS=-Wno-error=incompatible-pointer-types-discards-qualifiers','-DNEVERD_LLVM_PREBUILT=OFF','-DBUILD_TESTING=ON','-DNEVERD_ENABLE_WEB_ANALYSIS=OFF','-DNEVERD_ENABLE_CPU_EMULATION=OFF','-DNEVERD_ENABLE_DRIVER_EMULATION=OFF','-DNEVERD_ENABLE_PYTHON_PLUGINS=OFF','-DNEVERD_BUILD_GUI=OFF'],'configure')
    assert 'NEVERD_LLVM_PREBUILT:BOOL=OFF' in (b/'CMakeCache.txt').read_text()
    command(['clang++','-fsyntax-only','-std=c++20','-I',nd/'include','-I',ll/'llvm/include','-I',b/'third_party/llvm-project/llvm/include','-I',cs/'include',nd/'capstone-product.cpp',nd/'capstone-public.cpp'],'syntax',nd)
    targets=['NeverDX86DecodeDetailTests','NeverDX86MpxEncodingTests','NeverDX86NoIndexAddressTests']
    import random
    from fixed_program import FixedProgram
    def args(c,mode,reps):
        sel=c['selector'];arch=str(sel) if sel in (32,64) else {0:'arm64',1:'arm',2:'riscv64',3:'ppc64el',4:'mips64el'}[sel]
        return [c['path'],arch,str(mode),str(reps)]+([c['intervals']] if 'intervals' in c else [])
    scores={};images={};counts={};tests_by_stage={};stages=tuple(m['variants']);expected=json.loads((r/'expected-objects.json').read_bytes())[platform.machine()];assert stages==tuple(expected)
    for stage,spec in m['variants'].items():
        git(cs,'read-tree','--reset','-u',m['checkout'])
        if spec['sha256'] != sha(b''):
            patch=r/(stage+'.patch');assert sha(patch.read_bytes())==spec['sha256']
            command(['git','apply','--index',patch],'apply-'+stage,cs)
        assert git(cs,'write-tree')==spec['tree'] and not git(cs,'diff','--name-only')
        command([sys.executable,nd/'scripts/build.py',b,'--target','LLVMSwiftDemangle','capstone-product','capstone-reference',*targets,'--parallel','4'],'build-'+stage,nd)
        assert git(cs,'write-tree')==spec['tree'] and not git(cs,'diff','--name-only') and git(ll,'rev-parse','HEAD')==llvm
        xml=out/(stage+'.xml')
        command(['ctest','--test-dir',b,'--no-tests=error','--parallel','4','--output-on-failure','--output-junit',xml,'-L','^('+'|'.join(targets)+')$'],'tests-'+stage,nd)
        tests=ET.parse(xml).findall('.//testcase')
        assert len(tests)>=43 and not any(t.find('failure') is not None or t.find('error') is not None for t in tests)
        tests_by_stage[stage]=[t.get('name') for t in tests if t.find('skipped') is not None]
        prod,=b.rglob('capstone-product');ref,=b.rglob('capstone-reference');lib,=b.rglob('libcapstone.a')
        public_symbol=' neverd_probe_public_iter';assert public_symbol in get('nm','--defined-only',ref) and public_symbol not in get('nm','--defined-only',prod)
        syms=get('nm','--defined-only',prod);assert all(' '+k in syms for k in ('X86_scanNativeBatch','X86_disasmIterText','cs_disasm_iter'))
        members=get('ar','t',lib).splitlines();assert len(members)==len(set(members))
        # Record object identities independent of the linker's executable build ID.
        objects={k:sha(sp.check_output(['ar','p',lib,k])) for k in members}
        if stage=='base':base_objects=objects
        changed=sorted(k for k in objects if objects[k]!=base_objects.get(k))
        assert set(base_objects)<=set(objects)
        added=sorted(set(objects)-set(base_objects))
        save('added-objects-'+stage,added)
        images[stage]=dict(archive=sha(lib.read_bytes()),program=sha(prod.read_bytes()),oracle=sha(ref.read_bytes()),changed=changed)
        save('images',images)
        # Compare exact real records even when a changed private header produces
        # a different x86 object list on this compiler.
        assert set(expected[stage]) - set(changed) <= {'X86ATTPlainEvexOutput.c.o'}
        assert all(k.startswith('X86') for k in set(changed) - set(expected[stage]))
        active=platform.machine()=='x86_64'
        assert ' __wrap_X86_scanNativeBatch' in syms
        assert ' X86_disasmIterATT64' in syms
        for target in (prod,ref):
            symbols=get('nm','--defined-only',target)
            assert (' __wrap_X86_option' in symbols)==active
            assert (' X86_decodeATT32Record' in symbols)==active
            assert (' RISCV_appendRegister' in symbols)==active
            assert (' att_output_opcode_delta' in symbols)==active
        for suffix in ('','-copy'):shutil.copy2(prod,w/('product-'+stage+suffix))
        for suffix in ('','-copy'):shutil.copy2(ref,w/('reference-'+stage+suffix))
        test=w/'cache-transitions'
        command(['clang','-std=c11','-O2','-I',cs/'include',r/'transitions.c',lib,'-lm','-o',test],'compile-cache-'+stage)
        states=[list(map(int,line.split())) for line in get(test).splitlines()]
        assert states==json.loads((r/'transition-oracle.json').read_bytes())
        save('cache-'+stage,states)
        rows={}
        for c in cases:
            sel=c['selector']
            for mode in (range(6) if sel in (32,64) else range(3)):
                key=c['name']+'/'+str(mode);arg=args(c,mode,1);need=sel in (32,64) and mode in (1,2,4,5)
                v=list(map(int,get(prod,*arg).split()));q=list(map(int,get(ref,*arg,env=dict(os.environ,VERIFY_PUBLIC_TEXT=str(int(need)))).split()))
                assert len(v)==len(q)==5 and v[1]>0 and v[1:]==q[1:],(stage,key,v,q)
                rows[key]=v[1:]
        assert len(rows)==165
        if stage!='base':assert rows==counts['base']
        counts[stage]=rows;save('records',counts)
    from layout import compare as compare_layout
    from elftools.elf.elffile import ELFFile
    def addresses(program, stage):
        with (w / (program + "-" + stage)).open("rb") as f:
            elf = ELFFile(f)
            return {s.name: [s["sh_addr"], s["sh_size"]] for s in elf.iter_sections() if s["sh_flags"]&2}
    comparisons = [('base','moved'),('base','released'),('released','restored')]
    save('layout-proof', {program: {
        left + '/' + right: compare_layout(w/(program+'-'+left), w/(program+'-'+right), platform.machine()=='x86_64')
        for left, right in comparisons} for program in ('product','reference')})
    save('layout-addresses', {program: {stage: addresses(program, stage) for stage in stages}
                             for program in ('product','reference')})
    assert images['base']['archive'] == images['moved']['archive']
    assert images['released']['archive'] == images['restored']['archive']
    isa=platform.machine()
    if isa in ('x86_64','aarch64'):
        os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
        def timed(tag,c,mode,reps):
            val=list(map(int,get('setarch',isa,'-R',fixed.select(tag),*args(c,mode,reps),env=dict(os.environ,NEVERD_PROBE_BOTH_CLOCKS='1')).split()))
            assert len(val)==6 and min(val[0],val[-1])>0
            return val
        detail_names={'putty-32-0.85','libjpeg-pe32-sse2','libjpeg-pe32-avx2','libmvec-amd64'}
        controls={'arm-ls','arm64-ls','riscv64-ls','ppc64el-ls','mips64el-ls'}
        views={c['name']:((0,2,5) if c['name'] in detail_names else
                           (0,2) if c['name'] in controls else (0,)) for c in cases}
        views['libmvec-amd64']+=(1,4,)
        views['putty-64-0.85']+=(4,5)
        for name in vlc_samples:
            views[name]+=(1,2,3,4,5)
        for name in ('libjpeg-pe32-sse2','libjpeg-pe32-avx2','putty-32-0.85'):
            views[name]+=(3,)
        formatted={name:(0,2) if name in controls else (0,) for name in
                   (controls|detail_names|{'cpython-pe32','jpeg-avx2-i386'})}
        formatted['libmvec-amd64']=(0,1,2)
        views = {
            'putty-32-0.85': (2, 3, 5), 'libjpeg-pe32-sse2': (5,), 'libjpeg-pe32-avx2': (5,),
            'vlc-avcodec-avx2': (5,), 'vlc-x264-sse2': (5,),
            'libmvec-amd64': (1, 2), 'arm64-ls': (2,), 'riscv64-ls': (2,), 'ppc64el-ls': (2,),
        }
        formatted = {'libmvec-amd64': (1, 2)}
        for program,rows in [('product',views),('reference',formatted)]:
            fixed=FixedProgram(w,program,save,stages)
            for c in cases:
                for mode in rows.get(c['name'],()):
                    key=('public/' if program=='reference' else '')+c['name']+'/'+str(mode);reps=max(1,round(9000/timed('base',c,mode,1)[0]));want=timed('base',c,mode,reps)[1:-1]
                    rng=random.Random(key+os.environ['RUNNER_NAME']+os.environ['GITHUB_RUN_ID'])
                    labels=[s+suffix for s in stages for suffix in ('','-copy')];blocks=[]
                    for _ in range(15):
                        rng.shuffle(labels);block={}
                        for tag in labels+labels[::-1]:
                            v=timed(tag,c,mode,reps);assert v[1:-1]==want
                            pair=block.setdefault(tag,[0,0]);pair[0]+=v[0];pair[1]+=v[-1]
                        blocks.append(block)
                    scores[key]=dict(reps=reps,checksum=want,blocks=blocks);save('timings',scores)
                    print('completed workload',key,len(scores),flush=True)
    else:
        assert isa=='aarch64' and len({v['archive'] for v in images.values()})==1 and all(not v['changed'] for v in images.values())
    save('complete',dict(complete=True,source=m,llvm=llvm,isa=isa,records=len(counts['base']),samples=len(cases),tests=len(tests),skipped=tests_by_stage,images=images,timed=len(scores)))
finally:
    size=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=size))

