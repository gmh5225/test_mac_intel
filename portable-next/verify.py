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
    cfg=['cmake','-G','Ninja','-S',project,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_RISCV_SUPPORT=ON','-DCAPSTONE_BUILD_SHARED_LIBS=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=ON']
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

    ref={n:json.loads((d/(n+'.json')).read_bytes()) for n in ('dedicated','mixed','candidate')}
    outcomes={}
    def switch(stage):
        g('reset','--hard',ref[stage]['parent'])
        raw=sp.check_output(['git','-C',d.parent,'cat-file','blob','HEAD:portable-next/'+stage+'.patch'])
        assert sha(raw)==ref[stage]['sha256']
        path=t/'current.patch';path.write_bytes(raw);g('apply','--index',str(path));assert g('write-tree')==ref[stage]['tree']
    def receipt(build,executable):
        candidates=list(build.rglob(executable+('.exe' if win else '')));assert len(candidates)==1,candidates
        objects={str(f.relative_to(build)):sha(f.read_bytes())for f in build.rglob('*') if f.is_file() and f.suffix in ('.o','.obj')}
        archives={str(f.relative_to(build)):sha(f.read_bytes())for f in build.rglob('*')if f.is_file() and f.name.lower() in ('libcapstone.a','capstone.lib','capstone_static.lib')}
        assert any('RISCVInstPrinter.c.' in k for k in objects) and archives
        return dict(objects=objects,archive=archives,image=sha(candidates[0].read_bytes()))
    def checked(profile_name, reference, stage, build, executable):
        outcome=outcomes.setdefault(profile_name,{})
        outcome[stage]=receipt(build,executable)
        if stage=='candidate':
            a,b0=outcome[reference],outcome[stage]
            assert a['objects'].keys()==b0['objects'].keys()
            outcome['comparison']=dict(objects=len(a['objects']),changed=[k for k in a['objects'] if a['objects'][k]!=b0['objects'][k]],archive=a['archive']==b0['archive'],executable=a['image']==b0['image'])
        save('profile-binaries',outcomes)
    units=['riscv_writeback_postprocess','riscv_mapping_index','riscv_scan_options','riscv_instruction_groups','riscv_op_count_iter','riscv_sysreg','riscv_reg_access','riscv_insn_name_segv'] if profile=='full' else ['riscv_scan_options']
    for stage in ('dedicated','candidate'):
        switch(stage);cmd('config-'+stage,cfg)
        cmd('build-'+stage,['cmake','--build',b,'--parallel','4','--target','records_static','records_shared',*units])
        cmd('units-'+stage,['ctest','--test-dir',b,'--no-tests=error','--output-on-failure','-R','^unit_('+'|'.join(units)+')$'])
        checked('dedicated','dedicated',stage,b,'records_static')
        env=dict(os.environ)
        if win:
            dll,=[f for f in b.rglob('*.dll')if 'capstone' in f.name.lower()];env['PATH']=str(dll.parent)+os.pathsep+env['PATH']
        for link in ('static','shared'):
            exe,=[z for z in b.rglob('records_'+link+('.exe'if win else'')) if z.is_file()]
            result={n+'/'+str(opt):sp.check_output([exe,'105',path,str(opt)],text=True,env=env).split() for n,path in texts.items()for opt in range(8)}
            if stage=='dedicated' and link=='static':canonical=result
            assert result==canonical
    if verify_mixed:
        bmix=t/'mixed'
        for stage in ('mixed','candidate'):
            switch(stage)
            cmd('mixed-config-'+stage,['cmake','-S',product,'-B',bmix,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release'])
            cmd('mixed-build-'+stage,['cmake','--build',bmix,'--parallel','4','--target','consumer'])
            checked('mixed','mixed',stage,bmix,'consumer')
    save('complete',dict(complete=True,source=ref,rows=len(canonical),profiles=list(outcomes),linux=linux,profile=profile))
finally:
    size=sum(f.stat().st_size for f in t.rglob('*')if f.is_file()and not f.is_symlink());shutil.rmtree(t);save('cleanup',dict(removed=not t.exists(),bytes=size))
