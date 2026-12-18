"""Use NeverD's unmodified comparison and snapshot clients with source-pinned dependencies."""
from pathlib import Path
import json,hashlib,sys,shutil,os,subprocess as sp

def group(r,w,base,build,lib,ice,flags,save,m,cases):
    def run(*a,**kw):sp.run(a,check=True,**kw)
    def get(*a,**kw):return sp.check_output(a,text=True,**kw).strip()
    def rd(f):return json.loads(f.read_bytes())
    def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
    root=r.parent
    drivers=root/'neverd-config/tools/neverd-bench/decoder-comparison'
    spec=rd(r/'source.json')
    deps=rd(r/'dep-pins.json')
    for name,pin in deps.items():
        assert get('git','-C',root/name,'rev-parse','HEAD')==pin
    save('cpu',rdjson(get('lscpu','--json')))
    core=min(os.sched_getaffinity(0))
    os.sched_setaffinity(0, set(range(os.cpu_count())))
    z=root/'zydis'; zb=w/'zybuild'
    run('cmake','-G','Ninja','-S',z,'-B',zb,'-DCMAKE_C_COMPILER=clang','-DCMAKE_BUILD_TYPE=Release',
        '-DZYDIS_BUILD_SHARED_LIB=OFF','-DZYDIS_BUILD_TOOLS=OFF','-DZYDIS_BUILD_TESTS=OFF','-DZYDIS_BUILD_EXAMPLES=OFF')
    run('cmake','--build',zb,'--parallel','4','--target','Zydis')
    zy,=zb.rglob('libZydis.a');corelib,=zb.rglob('libZycore.a')
    tools=w/'tools';tools.mkdir()
    for name in ['ar','ranlib','nm','strip']:
        path=shutil.which('llvm-'+name) or shutil.which('llvm-'+name+'-18') or shutil.which(name)
        assert path
        (tools/('llvm-'+name)).symlink_to(path)
    os.environ['PATH']=str(tools)+':'+os.environ['PATH']
    kit=w/'xed-kit'
    run(sys.executable,'mfile.py','--compiler=clang','--opt=3','--no-encoder','-j','4','--install-dir='+str(kit),'install',cwd=root/'xed')
    xed,=kit.rglob('libxed.a')
    ad=w/'public-iced'
    ad.mkdir()
    shutil.copyfile(drivers/'iced.rs',ad/'iced.rs')
    shutil.copyfile(r/'Cargo.lock',ad/'Cargo.lock')
    (ad/'Cargo.toml').write_text((r/'Cargo.toml').read_text().replace('ICED_ROOT',str(root/'iced-source')).replace(',"gas"','').replace(',"fast_fmt"',''))
    run('cargo','build','--locked','--release',cwd=ad)
    rust=ad/'target/release/libiced_compare.a'
    policy=rd(r/'policy.json')
    save('policy',policy)
    # Extract exact bytes, reject duplicate names or a thin archive; never recompile an input.
    def inspect(lib):
        assert lib.read_bytes()[:8]==b'!<arch>\n'
        names=get('ar','t',lib).splitlines()
        assert len(names)==len(set(names)) and all(Path(k).name==k and k.endswith('.o') for k in names)
        return {k:hashlib.sha256(sp.check_output(['ar','p',lib,k])).hexdigest() for k in names}
    objects=inspect(xed);assert len(objects)>40
    save('objects',objects)
    members=w/'members';members.mkdir()
    run('ar','x',xed,cwd=members)
    assert {p.name:sha(p)for p in members.iterdir()}==objects
    order=dict(native=list(objects),**policy['orders'])
    archives={'native':xed}
    assert hashlib.sha256(json.dumps(objects,sort_keys=True).encode()).hexdigest()==policy['objects']
    for key,names in list(order.items())[1:]:
        path=w/(key+'.a')
        run('llvm-ar','rcsD',path,*names,cwd=members)
        rebuilt=inspect(path);assert list(rebuilt)==names and rebuilt==objects
        assert sha(path)==policy['archives'][key]
        archives[key]=path
    save('archives',{k:dict(sha=sha(v),order=order[k])for k,v in archives.items()})
    from elftools.elf.elffile import ELFFile
    def image(f):
        with f.open('rb')as stream:
            elf=ELFFile(stream)
            return {s.name:[s['sh_addr'],s['sh_size'],hashlib.sha256(s.data()).hexdigest()] for s in elf.iter_sections() if s['sh_flags']&2}
    out={};images={}
    programs={};mode='Release'
    for tag,node in spec.items():
        patch=r/(tag+'.patch')
        assert get('git','-C',base,'write-tree')==node['from_tree'] and sha(patch)==node['sha256']
        if patch.stat().st_size:run('git','-C',base,'apply','--index',patch)
        assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--target','capstone_static','capstone_x86_printer_access','--parallel','4')
        helper,=build.rglob('libcapstone_x86_printer_access.a')
        c=w/('compare-'+tag)
        wrap=['-Wl,--wrap='+sym for sym in ('X86_get_op_access','X86_option','X86_postprinter','X86_scanNativeBatch','X86_decodeRegisterFallback32','X86_decodeATT32VectorMiss','X86_getInstructionAfterExtensions','X86_get_insn_id','cs_option')]
        command=['cmake','-S',drivers,'-B',c,'-G','Ninja','-DCMAKE_BUILD_TYPE='+mode,'-DCMAKE_CXX_COMPILER=clang++',
                 '-DCAPSTONE_SOURCE='+str(base),'-DCAPSTONE_LIBRARY='+str(lib),'-DZYDIS_SOURCE='+str(z),'-DZYDIS_LIBRARY='+str(zy),
                 '-DZYCORE_LIBRARY='+str(corelib),'-DXED_KIT='+str(kit),'-DXED_LIBRARY='+str(xed),'-DICED_LIBRARY='+str(rust)]
        run(*command);run('cmake','--build',c,'--parallel','4')
        for tool in ['decoder-compare','decoder-snapshot']:
            obj,=(c/'CMakeFiles'/(tool+'.dir')).glob('*.cpp.o')
            extra=[zy,corelib,xed,rust]if tool=='decoder-compare' else []
            run('clang++','-O3',obj,lib,helper,*wrap,'-Wl,-T,'+str(base/'arch/X86/X86PrinterAccess.ld'),*extra,*flags,'-o',c/tool)
            if tool!='decoder-compare':continue
            raw=sha(c/tool)
            z0=out[tag]=dict(raw=raw,inputs={k.name:sha(k)for k in [obj,lib,helper,zy,corelib,rust]},results={})
            assert z0['inputs']==policy['inputs'][tag]
            for kind,ar in archives.items():
                alt=c/('linked-'+kind);mp=c/'result.map'
                run('clang++','-O3',obj,lib,helper,*wrap,'-Wl,-T,'+str(base/'arch/X86/X86PrinterAccess.ld'),zy,corelib,ar,rust,*flags,'-Wl,-Map='+str(mp),'-o',alt)
                text=mp.read_text()
                lines=text[text.index('\n.rodata '):].splitlines()[1:]
                sections=[]
                for line in lines:
                    if line.startswith('.') and sections:break
                    if '.rodata' in line or '*fill*' in line or '/' in line:
                        sections.append(line.replace(str(ar),'$XED').replace(str(w),'$TMP').replace(str(root),'$ROOT'))
                assert any('$XED('in v for v in sections)
                save(tag+'-'+kind+'-rodata',sections)
                attrs=image(alt)
                z0['results'][kind]=dict(exe=sha(alt),sections=attrs)
                if kind in ('native','same'):assert sha(alt)==raw and attrs==image(c/tool)
                if kind!='native':
                    assert sha(alt)==policy['stock'][kind][tag]
                    images[kind+'/'+tag]=alt.read_bytes()
                mp.unlink();alt.unlink()
            save('order-'+tag,z0)
        out[tag]['snapshot']=sha(c/'decoder-snapshot')
        assert out[tag]['snapshot']==policy['snapshot'][tag]
    from paired import compare
    compare(r,w,core,policy,{k:images[k]for k in policy['labels']},get,save)
    save('complete',dict(complete=True,source=spec,cpu=rdjson(get('lscpu','--json')),results=out,clang=get('clang','--version'),rust=get('rustc','--version'),ld=get('ld','--version'),ar=get('llvm-ar','--version'),fs=get('stat','-f','-c','%T',xed)))
def rdjson(s):return json.loads(s)
