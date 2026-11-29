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
    from elftools.elf.elffile import ELFFile
    from elftools.elf.relocation import RelocationSection
    from io import BytesIO
    from hashlib import sha256
    import shlex
    def func(obj,name):
        with obj.open('rb') as f:
            elf=ELFFile(f);tab=elf.get_section_by_name('.symtab');syms=tab.get_symbol_by_name(name)
            assert len(syms)==1;v=syms[0];idx=v['st_shndx'];st=v['st_value'];n=v['st_size'];assert n>0
            code=elf.get_section(idx).data()[st:st+n];rel=[]
            for sec in elf.iter_sections():
                if not isinstance(sec,RelocationSection) or sec['sh_info']!=idx:continue
                symtab=elf.get_section(sec['sh_link'])
                for reloc in sec.iter_relocations():
                    offset=reloc['r_offset']-st
                    if 0<=offset<n:
                        sym=symtab.get_symbol(reloc['r_info_sym']);rel.append([offset,reloc['r_info_type'],sym.name,reloc.entry.get('r_addend',0)])
            return dict(digest=sha256(code).hexdigest(),length=n,relocations=rel)
    unit=base/'arch/X86/X86Mapping.c';obj,=build.rglob('X86Mapping.c.o')
    original=unit.read_text();ref=func(obj,'X86_reg_access');patch=r/'candidate.patch';assert sha(patch)==q['sha256']
    run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree').strip()==q['tree']
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    target=func(obj,'X86_reg_access');v=unit.read_text();a=v.index('void X86_reg_access(');b=v.index(chr(10)+'}',a)+2
    alternate=v[a:b].replace('void X86_reg_access(', '__attribute__((section(".cs_bench_reg_access"))) void observed_vector_access(')
    unit.write_text(original+chr(10)+'#ifndef CAPSTONE_DIET'+chr(10)+alternate+chr(10)+'#endif'+chr(10))
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    primary=func(obj,'X86_reg_access');alternate=func(obj,'observed_vector_access')
    proof=dict(reference=ref,prototype=target,stock=primary,alternative=alternate);save('access-code',proof);assert ref==primary and target==alternate and ref!=target,proof
    row=next(v for v in rd(build/'compile_commands.json') if Path(v['file']).name=='X86Mapping.c')
    cmd=shlex.split(row['command']);cmd[cmd.index('-o')+1]=str(w/'choose.o');cmd[cmd.index('-c')+1]=str(r/'choose-access.c')
    run(*cmd,'-I',base,cwd=row['directory'])
    run('clang++',w/'driver.o',w/'choose.o',lib,ice_lib,'-Wl,--wrap=cs_malloc',*flags,'-o',w/'runner');shutil.copyfile(w/'runner',w/'prior-runner')
    c=next(iter(cases.values()));proof={}
    for stage in ('0','1'):
        got=sp.run([w/'runner','private','2','1',*c[1:]],env=dict(os.environ,CAPSTONE_TRACE_ACCESS='1',CAPSTONE_MEASURE_ACCESS=stage),capture_output=True,text=True,check=True)
        messages=got.stderr.splitlines();assert messages and set(messages)=={stage},messages;proof[stage]=messages
    save('route',dict(trace=proof,selected=sha(w/'runner'),stock=ref,prototype=target))
    from pair import compare_releases
    compare_releases(w,cases,save)
    save('complete',dict(complete=True,source=q,neverd=dev,iced=m['iced_revision'],cpu=get('lscpu'),cases=list(cases)))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
