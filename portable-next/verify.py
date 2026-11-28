from pathlib import Path
import hashlib,io,json,os,platform,shutil,subprocess as sp,tarfile,tempfile
import corpus
d=Path(__file__).resolve().parent;s=d.parent/'source';out=d.parent/'evidence';out.mkdir(exist_ok=True);profile=os.environ['SCAN_PROFILE'];q=json.loads((d/'tree.json').read_text());source=json.loads((d/'sample.json').read_text());win=os.name=='nt';t=Path(tempfile.mkdtemp())
sha=lambda raw:hashlib.sha256(raw).hexdigest()
def save(n,v):(out/(n+'.json')).write_text(json.dumps(v,indent=2)+'\n')
def cmd(label,argv,env=None):
    with (out/(label+'.log')).open('w')as f:z=sp.run(argv,stdout=f,stderr=sp.STDOUT,env=env)
    if z.returncode:print((out/(label+'.log')).read_text(errors='replace')[-2000:]);z.check_returncode()
def g(*args):return sp.check_output(['git','-C',s,*args],text=True).strip()
def extract(pkg):
    assert pkg[:8]==b'!<arch>\n';pos=8
    while pos+60<=len(pkg):
        head=pkg[pos:pos+60];size=int(head[48:58]);assert head[58:60]==b'\x60\n'
        if head[:16].strip().rstrip(b'/').startswith(b'data.tar'):
            with tarfile.open(fileobj=io.BytesIO(pkg[pos+60:pos+60+size]),mode='r:*')as ar:
                return {name:ar.extractfile(next(z for z in ar.getmembers() if z.isfile() and z.name.lstrip('./') in ('bin/'+name,'usr/bin/'+name))).read() for name in source['programs']}
        pos+=60+size+(size%2)
    raise ValueError('missing package member')
try:
    assert g('rev-parse','HEAD')==q['parent']
    pkg=t/'sample.deb';cmd('download',['curl','--retry','3','--retry-all-errors','-fsSL',source['url'],'-o',pkg]);data=pkg.read_bytes();assert sha(data)==source['package_sha256']
    texts={}
    for name,elf in extract(data).items():
        fields=source['programs'][name];raw=corpus.elf_text(elf);assert sha(elf)==fields['elf_sha256'] and sha(raw)==fields['section_sha256']
        text=t/(name+'.text');text.write_bytes(raw);texts[name]=text
    project=t/'project';project.mkdir();b=t/'build'
    lines=['cmake_minimum_required(VERSION 3.22)','project(RiscvRecords LANGUAGES C CXX)','enable_testing()',f'add_subdirectory("{s.as_posix()}" capstone)']
    for suffix in ('static','shared'):
        lines.extend([f'add_executable(records_{suffix} "{(d/"raw.cpp").as_posix()}")',f'target_compile_features(records_{suffix} PRIVATE cxx_std_17)',f'target_link_libraries(records_{suffix} PRIVATE capstone_{suffix})'])
    linux=platform.system()=='Linux'
    if linux and profile=='full':
        lines.extend([f'add_executable(rv_time "{(d/"riscv_options.cpp").as_posix()}")','target_compile_features(rv_time PRIVATE cxx_std_17)','target_link_libraries(rv_time PRIVATE capstone_static)','target_link_options(rv_time PRIVATE -no-pie)'])
    (project/'CMakeLists.txt').write_text('\n'.join(lines)+'\n')
    cfg=['cmake','-G','Ninja','-S',project,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_RISCV_SUPPORT=ON','-DCAPSTONE_BUILD_SHARED_LIBS=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=ON']
    chosen=os.environ.get('NATIVE_COMPILER','')
    if chosen in ('gcc','clang'):
        os.environ.update(CC=chosen,CXX='g++' if chosen=='gcc' else 'clang++')
    if win:cfg+=['-DCMAKE_C_COMPILER=cl','-DCMAKE_CXX_COMPILER=cl','-DCAPSTONE_BUILD_STATIC_MSVC_RUNTIME=ON','-DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded']
    if profile=='diet':cfg.append('-DCAPSTONE_BUILD_DIET=ON')
    mixed_sources=d.parent/'neverd-config'
    verify_mixed=linux and profile=='full'
    if verify_mixed:
        expected_dev='e56cbd41ad935219fe977b156c7e1706c7e51862'
        assert sp.check_output(['git','-C',mixed_sources,'rev-parse','HEAD'],text=True).strip()==expected_dev
        product=t/'consumer';(product/'third_party').mkdir(parents=True);(product/'third_party/capstone').symlink_to(s)
        (product/'cmake').mkdir();cm='cmake/NeverDCapstoneCompilerOptions.inc'
        shutil.copyfile(mixed_sources/cm,product/cm)
        code=(mixed_sources/'CMakeLists.txt').read_text()
        opts=code[code.index('# --- Capstone (our fork'):code.index('# --- NeverD CMake helpers')]
        (product/'CMakeLists.txt').write_text(chr(10).join(('cmake_minimum_required(VERSION 3.22)','project(Mixed LANGUAGES C CXX)',opts,'add_executable(consumer reader.cpp)','target_link_libraries(consumer PRIVATE capstone_static)','')))
        shutil.copyfile(d/'riscv_options.cpp',product/'reader.cpp')
    variants={};mixed={};libs={}
    selected_host=linux and profile=='full' and platform.machine()=='aarch64' and chosen=='clang'
    dedicated_images={}

    if verify_mixed:
        timing=t/'mixed-timing';timing.mkdir()
        for name,path in texts.items():shutil.copyfile(path,timing/(name+'.text'))

    for stage in ('base','candidate'):
        if stage=='candidate':
            patch=t/'source.patch';patch.write_bytes(sp.check_output(['git','-C',d.parent,'cat-file','blob','HEAD:portable-next/candidate.patch']));assert sha(patch.read_bytes())==q['sha256'];g('apply','--index',str(patch));assert g('write-tree')==q['tree']
        units=['riscv_writeback_postprocess', 'riscv_mapping_index', 'riscv_scan_options', 'riscv_instruction_groups', 'riscv_op_count_iter', 'riscv_sysreg', 'riscv_reg_access', 'riscv_insn_name_segv'] if profile=='full' else ['riscv_scan_options']
        targets=['records_static','records_shared',*units]+(['rv_time'] if linux and profile=='full' else [])
        cmd('configure-'+stage,cfg);cmd('build-'+stage,['cmake','--build',b,'--parallel','4','--target',*targets])
        if linux and profile=='full':shutil.copyfile(b/'rv_time',t/('riscv-option-'+stage))
        ccdb=json.loads((b/'compile_commands.json').read_bytes())
        command=next(z['command']for z in ccdb if Path(z['file']).name=='RISCVMapping.c')
        on='-DCAPSTONE_RISCV_INLINE_OPERAND_DETAILS' in command
        assert on==(selected_host and stage=='candidate'),(chosen,profile,platform.machine(),on,command)
        if linux:
            objs={str(p.relative_to(b)):sha(p.read_bytes()) for p in b.rglob('*.o')}
            lib,=b.rglob('libcapstone.a');shared,=[p for p in b.rglob('libcapstone.so')if p.is_file()]
            dedicated_images[stage]=dict(objects=objs,static=sha(lib.read_bytes()),shared=sha(shared.read_bytes()))
            if profile=='full':dedicated_images[stage]['consumer']=sha((b/'rv_time').read_bytes())
            if stage=='candidate':
                base=dedicated_images['base'];delta=sorted(Path(k).name for k,v in base['objects'].items()if objs[k]!=v)
                if selected_host:
                    assert set(delta)=={'RISCVDisassembler.c.o','RISCVInstPrinter.c.o','RISCVMapping.c.o'},delta
                else:assert base==dedicated_images[stage],delta
                save('dedicated-binaries',dict(selected=selected_host,changed=delta,images=dedicated_images))

        if units:cmd('units-'+stage,['ctest','--test-dir',b,'--no-tests=error','--output-on-failure','-R','^unit_('+'|'.join(units)+')$'])
        env=dict(os.environ)
        if win:
            dll,=[f for f in b.rglob('*.dll')if 'capstone' in f.name.lower()];env['PATH']=str(dll.parent)+os.pathsep+env['PATH']
        if not win and profile=='full':
            ext='dylib' if platform.system()=='Darwin' else 'so'
            lib,=[p for p in b.rglob('libcapstone.'+ext)if p.is_file()]
            libs[stage]=t/(stage+'.'+ext);shutil.copyfile(lib,libs[stage])
        outputs={}
        for suffix in ('static','shared'):
            exe,=[f for f in b.rglob('records_'+suffix+('.exe'if win else'')) if f.is_file()]
            rows={}
            for name,path in texts.items():
                for opt in range(8):
                    v=list(map(int,sp.check_output([exe,'105',path,str(opt)],text=True,env=env).split()));assert v[0]>0
                    rows[name+'/'+str(opt)]=v
            outputs[suffix]=rows
        assert outputs['static']==outputs['shared']
        variants[stage]=outputs
        if verify_mixed:
            bmix=t/'mixed'
            cmd('mixed-config-'+stage,['cmake','-S',product,'-B',bmix,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON'])
            cmd('mixed-build-'+stage,['cmake','--build',bmix,'--parallel','4','--target','consumer'])
            commands=json.loads((bmix/'compile_commands.json').read_text())
            names={Path(c['file']).name for c in commands};assert {'X86Mapping.c','MipsMapping.c','PPCMapping.c','ARMMapping.c','AArch64Mapping.c','RISCVInstPrinter.c'}<=names
            assert all('CAPSTONE_RISCV_ONLY' not in row['command']for row in commands if row['file'].endswith('/RISCVInstPrinter.c'))
            objects={str(p.relative_to(bmix)):sha(p.read_bytes())for p in bmix.rglob('*.o')};lib,=bmix.rglob('libcapstone.a')
            mixed[stage]=dict(objects=objects,library=sha(lib.read_bytes()),consumer=sha((bmix/'consumer').read_bytes()))
            save('mixed-product',dict(source=q,neverd=expected_dev,stages=mixed))
            shutil.copyfile(bmix/'consumer',timing/('riscv-option-'+stage))
            import shlex
            dedicated=json.loads((b/'compile_commands.json').read_bytes())
            compile_row=next(k for k in dedicated if Path(k['file']).name=='cs.c')
            compiler=shlex.split(compile_row['command']);obj=t/'trace.o'
            compiler[compiler.index('-o')+1]=str(obj);compiler[compiler.index('-c')+1]=str(d/'demand.c')
            compiler.extend(['-I',str(s)]+(['-DTRACE_FIXED'] if selected_host and stage=='candidate' else []))
            sp.run(compiler,cwd=compile_row['directory'],check=True)
            name='RISCV_record_operand_detail' if selected_host and stage=='candidate' else 'RISCV_add_cs_detail_0'
            lib,=b.rglob('libcapstone.a')
            exe=t/'demand';cxx=os.environ.get('CXX','c++')
            cmd('demand-link-'+stage,[cxx,'-O2','-std=c++17','-I',s/'include',d/'riscv_options.cpp',obj,'-Wl,--wrap='+name,lib,'-o',exe])
            traced={}
            for n,path in texts.items():
                for mode in range(6):
                    tr=sp.run([exe,'riscv64',path,str(mode),'1'],capture_output=True,text=True,check=True)
                    tr2=sp.run([b/'rv_time','riscv64',path,str(mode),'1'],capture_output=True,text=True,check=True)
                    assert tr.stdout.split()[2:]==tr2.stdout.split()[2:]
                    requested,unused=map(int,tr.stderr.split());traced[n+'/'+str(mode)]=[requested,unused]
            save('demand-'+stage,traced)
    if verify_mixed:
        a,both=mixed['base']['objects'],mixed['candidate']['objects']
        assert a.keys()==both.keys()
        delta=[Path(p).name for p in a if a[p]!=both[p]]
        assert not delta and mixed['base']==mixed['candidate'],(delta,mixed['base']['library'],mixed['candidate']['library'])

    if not win and profile=='full':
        cmd('numeric-build',[os.environ.get('CXX','c++'),'-std=c++17','-O2','-I',s/'include',d/'numeric.cpp','-o',t/'numeric']+(['-ldl']if linux else []))
        rows={}
        for name,path in texts.items():
            z=sp.run([t/'numeric',libs['base'],libs['candidate'],path],text=True,capture_output=True)
            if z.returncode:raise RuntimeError((z.returncode,z.stderr))
            rows[name]=json.loads(z.stdout)
        save('numeric',rows)
        cmd('compressed-guard-build',[os.environ.get('CXX','c++'),'-std=c++17','-O2','-I',s/'include',d/'compressed-guard.cpp','-o',t/'scan-guard']+(['-ldl'] if linux else []))
        raw=list(map(int,sp.check_output([t/'scan-guard',libs['base'],libs['candidate']],text=True).split()))
        assert raw[0]==2*7*65536*3*2 and raw[0]==raw[1]+raw[2] and min(raw)>0
        cmd('scan-census-build',[os.environ.get('CXX','c++'),'-std=c++17','-O2','-I',s/'include',d/'count.cpp',next(b.rglob('libcapstone.a')),'-o',t/'scan-census'])
        census={name:list(map(int,sp.check_output([t/'scan-census',data],text=True).split()))for name,data in texts.items()}
        save('compressed-scan',dict(states=raw,census=census))



    if linux and profile=='full':
        from riscv_time import measure
        os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
        measure([dict(arch='riscv64',name=n)for n in texts],t,save)

    assert variants['base']==variants['candidate'];save('complete',dict(complete=True,source=q,profile=profile,platform=platform.platform(),records=variants['candidate']['static'],programs=source['programs'],linkages=2))
finally:
    size=sum(f.stat().st_size for f in t.rglob('*')if f.is_file()and not f.is_symlink());shutil.rmtree(t);save('cleanup',dict(removed=not t.exists(),bytes=size))
