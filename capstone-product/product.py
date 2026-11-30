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
assert all(sha(r/(stage+'.patch'))==m[stage]['sha256'] for stage in ('shipping','base','registers','mask'))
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
    identities={};results={}
    footprints={}
    for stage in ('shipping','base','registers','mask'):
        git(cs,'restore','--source','HEAD','--worktree','--staged','--','.')
        patches={name:([name] if m[name]['commit']!=m['checkout'] else []) for name in ('shipping','base','registers','mask')}
        for name in patches[stage]:
            command(['git','apply','--index',r/(name+'.patch')],'apply-'+stage+'-'+name,cs)
        assert git(cs,'write-tree')==m[stage]['tree']
        command([sys.executable,nd/'scripts/build.py',build,'--target','LLVMSwiftDemangle','capstone-product',*(['capstone-reference'] if stage=='shipping' else []),*targets,'--parallel','4'],'build-'+stage,nd)
        assert git(cs,'write-tree')==m[stage]['tree'] and not git(cs,'diff','--name-only') and git(ll,'rev-parse','HEAD')==llvm and not git(ll,'diff','HEAD','--name-only')
        command(['ctest','--test-dir',build,'--no-tests=error','--parallel','4','--output-on-failure','--output-junit',out/(stage+'.xml'),'-L','^('+'|'.join(targets)+')$'],'tests-'+stage)
        lib,=build.rglob('libcapstone.a');binary,=build.rglob('capstone-product')
        names=sp.check_output(['nm','--defined-only',binary],text=True)
        assert all(' '+sym in names for sym in ('X86_scanNativeBatch','X86_disasmIterText','RISCV_compact_operands','cs_disasm_iter'))
        objs={str(f.relative_to(build)):sha(f) for f in build.rglob('*.c.o') if '/capstone' in str(f.relative_to(build)) or f.name=='RISCVMapping.c.o'}
        assert len(objs)>=60 and any(k.endswith('RISCVMapping.c.o') for k in objs),list(objs)
        members=sp.check_output(['ar','t',lib],text=True).splitlines()
        assert members==json.loads((r/'archive-members.json').read_bytes());save('members-'+stage,members)
        assert {Path(name).name:value for name,value in objs.items()}==json.loads((r/'expected-objects.json').read_bytes())[stage]
        identities[stage]=dict(archive=sha(lib),exe=sha(binary),objects=objs,llvm=llvm,decoder=sha(nd/'lib/decode/Decoder.cpp'))
        from product_layout import record_layout
        save('elf-'+stage,record_layout(binary))
        command([sys.executable,'-B',cs/'suite/synctools/x86_mnemonic_sizes.py','--check'],'check-att-generator-'+stage)
        from elftools.elf.elffile import ELFFile
        obj,=build.rglob('X86ATTInstPrinter.c.o')
        def symbols(el):
            return [z for z in el.get_section_by_name('.symtab').iter_symbols() if z.entry.st_info.type=='STT_FUNC' and z.entry.st_size and isinstance(z.entry.st_shndx,int)]
        with obj.open('rb')as f:
            el=ELFFile(f);syms={x.name:x for x in symbols(el)};first=syms['X86_ATT_printInst']
            selected={nm:[syms[nm].entry.st_value-first.entry.st_value,syms[nm].entry.st_size]for nm in ('X86_ATT_printInst','printInstruction','printMemReference')}
            text=el.get_section(first.entry.st_shndx);footprints[stage]=dict(object_section=[text.name,text['sh_size'],text['sh_addralign']],offsets=selected)
        with binary.open('rb')as f:
            el=ELFFile(f);syms=symbols(el);origin=next(x.entry.st_value for x in syms if x.name=='X86_ATT_printInst')
            pos={}
            for name,(off,count)in selected.items():
                x,=[z for z in syms if z.name==name and z.entry.st_value==origin+off and z.entry.st_size==count]
                pos[name]=[x.entry.st_value,count]
            footprints[stage]['linked_functions']=pos
        save('printer-footprints',footprints)

        command(['clang','-O2','-I',cs/'include','-I',cs/'tests/unit/include',r/'riscv-syntax-unit.c',lib,'-o',t/'riscv-syntax-unit'],'link-riscv-syntax-'+stage)
        unit=sp.run([t/'riscv-syntax-unit'],capture_output=True,text=True)
        corrected=stage in ('base','mask')
        assert (unit.returncode==0 if corrected else unit.returncode!=0 and 'numeric=1: x10 / a0' in unit.stderr),(stage,unit)
        if corrected:
            command([sys.executable,'-B',cs/'suite/synctools/riscv_register_names.py','--check'],'register-generator-'+stage)
        save('syntax-'+stage,dict(rc=unit.returncode,out=unit.stdout,err=unit.stderr))
        if stage=='shipping':
            reference,=build.rglob('capstone-reference');shutil.copy2(reference,t/'oracle-product')
        command(['clang','-std=c11','-O2','-I',cs/'include',cs/'tests/unit/x86_evex_vpcmp_id.c',lib,'-o',t/'compare-unit'],'link-compare-'+stage)
        command([t/'compare-unit'],'test-compare-'+stage)
        command(['clang','-std=c11','-O2','-I',cs/'include',r/'unit-is4.c',lib,'-o',t/'check-is4'],'link-is4-'+stage)
        observed=sp.run([t/'check-is4'],capture_output=True,text=True)
        assert observed.returncode!=0 and 'byte=80' in observed.stderr,(stage,observed.stderr)
        save('is4-'+stage,dict(rc=observed.returncode,output=observed.stderr))
        command(['clang','-std=c11','-O2','-I',cs/'include',r/'unit-vpermil2.c',lib,'-o',t/'check-vpermil2'],'link-vpermil2-'+stage)
        observed=sp.run([t/'check-vpermil2'],capture_output=True,text=True)
        assert observed.returncode==0,(stage,observed.stderr)
        save('vpermil2-'+stage,dict(rc=observed.returncode,output=observed.stderr))
        small=t/'compare.text';small.write_bytes(bytes.fromhex('c5fbc2da0662f14c0bc2d0a562f36d481fcb06'))
        replay={}
        for mode in range(6):
            argv=[small,'64',str(mode),'1'];actual=list(map(int,sp.check_output([binary,*argv]).split()))[1:];oracle=list(map(int,sp.check_output([t/'oracle-product',*argv],env=(dict(os.environ,EXPECT_TYPED_SCAN='1') if stage in ('shipping','base','registers','mask') else os.environ)).split()))[1:]
            assert actual[:3]==oracle[:3] and actual[:2]==[3,0],(stage,mode,actual,oracle)
            if stage in ('shipping','base','registers','mask') or mode in (0,2,3,5):assert actual==oracle,(stage,mode,actual,oracle)
            if stage not in ('shipping','base','registers','mask') and mode in (1,4):assert actual!=oracle,(stage,mode,actual,oracle)
            replay[mode]=dict(actual=actual,oracle=oracle)
        save('replay-'+stage,replay)
        if (cs/'tests/unit/x86_vex_ifma.c').is_file():
            command(['clang','-std=c99','-O2','-I',cs/'include',cs/'tests/unit/x86_vex_ifma.c',lib,'-o',t/'ifma-unit'],'link-ifma-unit-'+stage)
            command([t/'ifma-unit'],'test-ifma-unit-'+stage)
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
        rows={};reference_rows={};typed_rows={}
        for c in cases:
            sel=str(c['selector']) if c['selector'] in (32,64) else {0:'arm64',1:'arm',2:'riscv64',3:'ppc64el',4:'mips64el'}[c['selector']]
            for mode in (range(6) if c['selector'] in (32,64) else range(3)):
                args=[binary,c['path'],sel,str(mode),'1',*([c['intervals']] if 'intervals' in c else [])]
                values=list(map(int,sp.check_output(args,text=True).split()))
                assert len(values)==5 and values[0]>0 and values[1]>0,(c['name'],mode,values)
                rows[c['name']+'/'+str(mode)]=dict(text=c['text_sha256'],counts=values[1:3],boundary=values[3],score=values[4])
                if stage=='shipping':
                    truth=list(map(int,sp.check_output([t/'oracle-product',*args[1:]]).split()))
                    assert truth[1:4]==values[1:4]
                    key=c['name']+'/'+str(mode);reference_rows[key]=dict(rows[key],score=truth[4])
                    full=list(map(int,sp.check_output([t/'oracle-product',*args[1:]],env=dict(os.environ,EXPECT_TYPED_SCAN='1')).split())) if c['selector'] in (32,64) and mode in (0,3) else truth
                    assert full[1:4]==values[1:4]
                    typed_rows[key]=dict(rows[key],score=full[4])
        if stage=='shipping':
            save('reference-records',reference_rows);save('typed-records',typed_rows)
        ssl=next(c for c in cases if c['name']=='libssl3t64-amd64')
        corrected={}
        for mode in range(6):
            argv=[binary,ssl['path'],'64',str(mode),'1',r/'recovered-ifma.tsv']
            vals=list(map(int,sp.check_output(argv,text=True).split()));assert len(vals)==5 and vals[1:3]==[3277,0],(stage,mode,vals)
            corrected[mode]=vals[1:]
        save('ifma-'+stage,corrected)
        assert len(rows)==69
        results[stage]=rows;save('products',identities);save('records',results)
    assert json.loads((out/'ifma-base.json').read_bytes())==json.loads((out/'ifma-mask.json').read_bytes())
    oracle=json.loads((out/'reference-records.json').read_bytes());assert all(results[tag]==(json.loads((out/'typed-records.json').read_bytes()) if tag in ('shipping','base','registers','mask') else results['shipping']) for tag in results)
    comparisons={}
    for before,after in [('shipping', 'base'), ('shipping', 'registers'), ('shipping', 'mask'), ('base', 'registers'), ('base', 'mask'), ('registers', 'mask')]:
        a,b=identities[before],identities[after]
        ao,bo=a['objects'],b['objects']
        delta={Path(k).name for k in ao.keys()|bo.keys() if ao.get(k)!=bo.get(k)}
        expected_baseline=json.loads((r/'expected-objects.json').read_bytes());expected={k for k in expected_baseline[before] if expected_baseline[before][k]!=expected_baseline[after][k]}
        assert delta==expected,(before,after,delta,expected)
        comparisons[before+'/'+after]=sorted(delta)
    save('checked-objects',comparisons)
    # Compare the addresses and machine code of every defined ELF function, including the real C++ consumer.
    from product_layout import all_functions
    funcs={stage:all_functions(t/(stage+'.exe')) for stage in ('shipping','base','registers','mask')}
    delta={}
    for previous,next_stage in [('shipping', 'base'), ('shipping', 'registers'), ('shipping', 'mask'), ('base', 'registers'), ('base', 'mask'), ('registers', 'mask')]:
        x,y=funcs[previous],funcs[next_stage]
        keys=set(x)|set(y)
        changed={k:[x.get(k),y.get(k)] for k in sorted(keys) if x.get(k)!=y.get(k)}
        delta[previous+'/'+next_stage]=dict(total=len(keys),changed=changed)
    save('all-function-changes',delta)
    sections=['.cs_x86_memory_fallback32_text','.cs_x86_native_batch_text','.cs_x86_batch32_text','.cs_x86_batch64_text']
    elfs={k:json.loads((out/('elf-'+k+'.json')).read_bytes())['sections']for k in ('shipping','base','registers','mask')}
    save('scan-placement',{sec:{k:layout[sec] for k,layout in elfs.items()}for sec in sections})

    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    image=t/'selected';shutil.copy2(t/'base.exe',image);ino=image.stat().st_ino
    blobs={k:(t/(k+'.exe')).read_bytes() for k in ('shipping','base','registers','mask')}
    for tag in ('shipping','base','registers','mask'):blobs[tag+'_copy']=blobs[tag]
    total=max(map(len,blobs.values()));blobs={k:v+bytes(total-len(v)) for k,v in blobs.items()}
    page_bytes=4096;diff=[n for n in range(0,total,page_bytes) if len({v[n:n+page_bytes] for v in blobs.values()})>1]
    assert bool(diff) == any(comparisons.values())
    if not diff:diff=[0]
    image.write_bytes(blobs['base']);checked={}
    def execute(k,c,mode,reps):
        import errno
        deadline=time.monotonic()+2
        while True:
            try:
                out_image=image.open('r+b',buffering=0)
                break
            except OSError as error:
                if error.errno!=errno.ETXTBSY or time.monotonic()>=deadline:raise
                time.sleep(0.001)
        with out_image as f:
            for at in diff:
                f.seek(at);part=blobs[k][at:at+page_bytes];assert f.write(part)==len(part)
        assert image.stat().st_ino==ino and image.stat().st_size==total
        if k not in checked:
            checked[k]=sha(image);assert checked[k]==hashlib.sha256(blobs[k]).hexdigest()
        sel=str(c['selector']) if c['selector'] in (32,64) else {0:'arm64',1:'arm',2:'riscv64',3:'ppc64el',4:'mips64el'}[c['selector']]
        args=['setarch',os.uname().machine,'-R',image,c['path'],sel,str(mode),str(reps),*([c['intervals']] if 'intervals'in c else [])]
        values=list(map(int,sp.check_output(args,text=True,env=dict(os.environ,NEVERD_PROBE_BOTH_CLOCKS='1')).split()))
        assert len(values)==6 and min(values[0],values[-1])>0
        return values[:-1],values[-1]
    seed='per-handle RISC-V names on both x86 writer trees '+os.environ['RUNNER_NAME']+' '+os.environ['GITHUB_RUN_ID'];rng=random.Random(seed);save('timing-seed',seed);timings={}
    restored=dict(ssl,intervals=r/'recovered-ifma.tsv');observations={}
    opts=tuple(blobs)
    for mode in range(6):
        v,_=execute('base',restored,mode,1)
        assert v[1:3]==[3277,0]
        it=max(1,round(12000/v[0]));expected=execute('base',restored,mode,it)[0][1:]
        cycles=[]
        for i in range(23):
            order=list(opts);rng.shuffle(order);sample_block={tag:[] for tag in order}
            for tag in order+order[::-1]:
                vals,wall=execute(tag,restored,mode,it);assert vals[1:]==expected,(tag,mode,vals,expected)
                sample_block[tag].append([vals[0],wall])
            cycles.append(sample_block)
        observations[mode]=dict(reps=it,fields=expected,cycles=cycles);save('restored-times',observations)
    for c in cases:
        for mode in (range(6) if c['selector'] in (32,64) else range(3)):
            key=c['name']+'/'+str(mode)
            first,_=execute('base',c,mode,1)
            focus=c['name'] in ('jpeg-avx2-i386','libmvec-amd64','libssl3t64-amd64','putty-32-0.85','libssl3t64-i386') and mode in (1,2,4,5)
            focus=focus or (c['name']=='riscv64-ls' and mode in (0,1,2))
            reps=max(1,round((40000 if focus else 15000)/first[0]));expected=execute('base',c,mode,reps)[0][1:]
            wanted={stage:[*expected[:3],results[stage][key]['score']*reps]for stage in ('shipping','base','registers','mask')}
            assert wanted['base']==expected
            count=63 if focus else (35 if mode in (1,2) and c['selector']==32 else 17);cycles=[]
            for rep in range(count):
                order=list(blobs);rng.shuffle(order);trial={k:[]for k in order}
                for stage in order+order[::-1]:
                    sample,wall=execute(stage,c,mode,reps)
                    assert sample[1:]==wanted[stage.removesuffix('_copy')],(key,stage,reps,sample,wanted)
                    trial[stage].append([sample[0],wall])
                cycles.append(trial)
            timings[key]=dict(cycles=cycles,reps=reps,fields=expected,sha=c['text_sha256']);save('timings',timings)
            print('Timed',key,len(timings),'of 69',flush=True)
    assert set(checked)==set(blobs) and checked['shipping']==checked['shipping_copy'] and checked['mask']==checked['mask_copy'] and (checked['shipping']!=checked['base'])==bool(comparisons['shipping/base'])
    assert all(checked[k+'_copy']==checked[k] for k in ('shipping','base','registers','mask'))
    save('fixed-image',dict(inode=ino,verified=checked,bytes=total,blocks=len(diff)))
    save('complete',dict(complete=True,inputs=len(cases),workloads=len(timings),llvm=llvm,dev=dev,source=m,active=True))
finally:
    size=sum(f.stat().st_size for f in t.rglob('*')if f.is_file()and not f.is_symlink());shutil.rmtree(t);save('cleanup',dict(bytes=size,removed=not t.exists()))
