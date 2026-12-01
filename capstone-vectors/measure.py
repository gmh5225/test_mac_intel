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
    assert q==rd(r/'source.json')['base'] and q['commit']==m['base_commit']
    assert get('git','-C',root,'rev-parse',dev+':third_party/capstone').strip()==m['checkout_commit']
    patch=r/'source-parent.patch';assert sha(patch)==m['source_patch_sha256']
    if patch.stat().st_size:run('git','-C',base,'apply','--index',patch)
    assert get('git','-C',base,'write-tree').strip()==q['tree']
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
    run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',w/'runner')
    save('linked',dict(archive=sha(lib),program=sha(w/'runner'),drivers=m['drivers'],compiler=get('clang','--version'),rust=get('rustc','--version'),source=q,neverd=dev,iced=m['iced_revision']))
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
    for label,kind in [('openssl-ifma','restored'),('openssl-expanded','expanded')]:
        n='libssl3t64-amd64';_,binary,old_index,bits=cases[n+'/1']
        extra=[row[:3]for row in m['provenance'][n]['excluded_incompatible_extents']];assert len(extra)==6
        rows=extra if kind=='restored'else sorted(extra+[list(map(int,x.split()))for x in old_index.read_text().splitlines()])
        ix=w/(label+'.tsv');ix.write_text(''.join('%d %d %d\n'%tuple(v)for v in rows))
        assert len(rows)==(6 if kind=='restored'else 326) and sha(ix)==rd(r/'expanded-indices.json')[label]
        for mode in (0,1,2):cases[label+'/'+str(mode)]=(mode,binary,ix,bits)

    mode,binary,_,bits=cases['putty-64-0.85/0']
    index=r/'putty-complete.tsv'
    assert sha(index)=='cd0a2801739c0079643c89e82fbd0a0af727553d23e61e99ba312dc64f1042bb' and len(index.read_text().splitlines())==2430
    for mode in (0,1,2):cases['putty-complete/'+str(mode)]=(mode,binary,index,bits)
    stages=rd(r/'source.json');libs={};outputs={};states={};coverage={}
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'all-records.cpp','-ldl','-o',w/'compare')
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'domain.cpp','-ldl','-o',w/'domain')
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'public-vex-domain.cpp','-ldl','-o',w/'public-vex')
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'public-pair-domain.cpp','-ldl','-o',w/'public-pairs')
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'switches.cpp','-ldl','-o',w/'switches')
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'i386-immediate-domain.cpp','-ldl','-o',w/'private-i386')
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'vex3-mask-domain.cpp','-ldl','-o',w/'vex-mask')
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'foreign-states.cpp','-ldl','-o',w/'foreign-states')
    private={};foreign={};masks={}
    selected={};vex={};switches={}
    multibuild=w/'multi' 
    units=['text_option','x86_simple_output','x86_buffer_bounds','x86_mapping_counts','arm_reg_access','aarch64_scan','mips_scan','riscv_reg_access']
    configs=('Release','Debug')
    arches=('X86','ARM','AARCH64','MIPS','PPC','RISCV')
    run('cmake','-G','Ninja Multi-Config','-S',base,'-B',multibuild,'-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCMAKE_CONFIGURATION_TYPES=Debug;Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF',*['-DCAPSTONE_'+a+'_SUPPORT=ON'for a in arches],'-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF')
    suites={}
    assert sha(lib)==rd(r/'base-images.json')[platform.machine()]['archive']
    for st in ('base','fields','pairs'):
        if st!='base':
            patch=r/(st+'.patch');expected=stages[st];assert sha(patch)==expected['increment_sha256']
            if patch.stat().st_size:run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree').strip()==expected['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        # Compile the underlying reader with the stage's options on this native CPU, and keep timing binaries untouched.
        flags={'base':[],'fields':['-DX86_FIXED_VEX_MEMORY_BYTES'],'pairs':['-DX86_VEX_HEX_BYTE_PAIRS']}[st]
        label='baseline' if st=='base' else 'candidate'
        probe=(r/'wrap.c').read_text().replace('NAME',label);(w/'wrap.c').write_text(probe)
        run('clang','-std=c11','-O2','-DNDEBUG','-DCAPSTONE_HAS_X86','-I',base,'-I',base/'include',*flags,'-c',w/'wrap.c','-o',w/(st+'-writer.o'))
        if st!='base':
            checks={}
            for name in ('guard','displacement'):
                run('clang','-std=c11','-D_DEFAULT_SOURCE','-O2','-I',base/'include',r/(name+'.c'),w/'base-writer.o',w/(st+'-writer.o'),'-o',w/'writer-check')
                checks[name]=list(map(int,get(w/'writer-check').split()))
            assert checks=={'guard':[319488,13526,305962],'displacement':[2131154]},checks
            save('writer-domain-'+st,checks)
        suites[st]={}
        for config in configs:
            run('cmake','--build',multibuild,'--config',config,'--target',*units,'--parallel','4')
            raw=get('ctest','--test-dir',multibuild,'--build-config',config,'--no-tests=error','--output-on-failure','-R','^unit_('+'|'.join(units)+')$')
            assert '100% tests passed' in raw and all('unit_'+name in raw for name in units)
            suites[st][config]=sorted(units)
        save('object-clients',suites)
        libs[st]=sha(lib);run('clang','-shared','-fPIC','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(st+'.so'))
        if st=='base':continue
        pair=[w/'base.so',w/(st+'.so')];outputs[st]={};states[st]={}
        output=get(w/'foreign-states',*pair,'256').splitlines()[-1]
        assert output.startswith('equal foreign public records, cursor and errors for ') and output.endswith(' inputs');foreign[st]=int(output.split()[-2]);assert foreign[st]>100000;save('foreign-states',foreign)
        switches[st]=list(map(int,get(w/'switches',*pair).split()));assert switches[st][0]>10000
        save('option-transitions',switches)
        masks[st]=list(map(int,get(w/'vex-mask',*pair).split()));assert masks[st][0]==9531392;save('vex-masks',masks)
        private[st]=list(map(int,get(w/'private-i386',*pair).split()))
        assert private[st][0]==689216 and 0<private[st][2]<=private[st][1]<private[st][0]
        save('private-i386-domain',private)
        vex[st]=list(map(int,get(w/'public-vex',*pair).split()))
        assert vex[st][0]==8386560 and 0<vex[st][2]<=vex[st][1]<vex[st][0]
        save('public-vex-domain',vex)
        selected[st]=list(map(int,get(w/'public-pairs',*pair,r/'plans.tsv').split()));assert selected[st]==[346752,257608,128804]
        save('public-pair-domain',selected)
        for api in (0,1):
            obs=list(map(int,get(w/'domain',*pair,str(api)).split()));assert obs[0]==4423680 and obs[2]>0;states[st][str(api)]=obs
        save('evex-domain',states)
        for key,(mode,data,index,bits)in cases.items():
            if mode!=0:continue
            n=key.rsplit('/',1)[0];outputs[st][n]=[list(map(int,get(w/'compare',*pair,data,index,bits,str(i)).split()))for i in range(8)]
        save('record-comparisons',outputs)
    assert all(v==states['pairs']for v in states.values()) and all(v==outputs['pairs']for v in outputs.values())
    save('complete',dict(complete=True,source=stages,host=platform.machine(),archives=libs,records=sum(x[0]+x[1]for row in outputs['pairs'].values()for x in row),domains=states,object_clients=suites,private_i386=private,public_vex=vex,option_transitions=switches))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
