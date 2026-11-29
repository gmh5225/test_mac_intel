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
    assert q==rd(r/'source.json')['base'] and q['commit']==m['base_commit']==m['checkout_commit']
    assert get('git','-C',root,'rev-parse',dev+':third_party/capstone').strip()==q['commit']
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
    def objects():
        return {str(f.relative_to(build)):sha(f)for f in build.rglob('*.c.o')}
    from elftools.elf.elffile import ELFFile
    def inventory(path):
        with path.open('rb')as f:
            elf=ELFFile(f);sections={};addresses={};code={};all_text={}
            for sec in elf.iter_sections():
                if sec['sh_flags']&2:
                    sections[sec.name]=[sec['sh_addr'],sec['sh_size'],sec['sh_addralign']]
            for sym in elf.get_section_by_name('.symtab').iter_symbols():
                if not isinstance(sym['st_shndx'],int)or sym['st_info']['type']!='STT_FUNC'or not sym['st_size']:continue
                idx=sym['st_shndx'];sec=elf.get_section(idx)
                if idx not in all_text:all_text[idx]=sec.data()
                off=sym['st_value']-sec['sh_addr'];body=all_text[idx][off:off+sym['st_size']];assert len(body)==sym['st_size']
                name=sec.name+'/'+sym.name
                addresses.setdefault(name,[]).append([sym['st_value'],sym['st_size']])
                code.setdefault(name,[]).append(hashlib.sha256(body).hexdigest())
            for xs in (addresses,code):
                for entries in xs.values():entries.sort()
        return dict(sections=sections,functions=addresses,code=code)
    stages=rd(r/'subjects.json');prev=q
    store={};layouts={};changes={}
    for tag in stages:
        spec=stages[tag]
        if tag!='shipping':
            patch=r/(tag+'.patch');assert sha(patch)==spec['increment_sha256']and spec['patch_base']==prev['commit']
            run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree').strip()==spec['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        fn=w/('image-'+tag)
        run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',fn)
        store[tag]=dict(archive=sha(lib),image=sha(fn),objects=objects());assert len(store[tag]['objects'])==60
        run('clang','-O2','-I',base/'include',r/'unit-is4.c',lib,'-o',w/'is4')
        unit=sp.run([w/'is4'],text=True,capture_output=True)
        save('unit-'+tag,dict(rc=unit.returncode,diagnostic=unit.stderr[:500]))
        if tag in ('select','lookup'):
            assert unit.returncode==0,unit.stderr
        else:
            assert unit.returncode and 'byte=80' in unit.stderr,unit.stderr
        layouts[tag]=inventory(fn)
        if tag!='shipping':
            control='shipping' if tag=='metadata' else 'metadata';ref=store[control];a=layouts[control];b=layouts[tag]
            delta=[k for k,v in ref['objects'].items()if v!=store[tag]['objects'][k]]
            assert bool(delta)==(ref['image']!=store[tag]['image'])==(ref['archive']!=store[tag]['archive'])
            objs={Path(k).name for k in delta}
            if tag=='metadata':
                assert objs=={'X86Mapping.c.o'},objs
            else:
                assert objs and objs<={'X86Disassembler.c.o','X86DisassemblerDecoder.c.o'},objs
            report={}
            for k in ('sections','functions','code'):
                x,y=a[k],b[k];report[k]=[name for name in sorted(set(x)|set(y))if x.get(name)!=y.get(name)]
            changes[tag]=report
        prev=spec
    save('objects',store);save('layouts',layouts);save('changes',changes)
    save('complete',dict(complete=True,host=platform.machine(),source=stages,dev=dev,iced=m['iced_revision']))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
