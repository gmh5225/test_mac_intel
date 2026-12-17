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
    from inputs16 import extra
    ext=extra(r,w,save)
    manifest=[]
    def add(k,path,bits):
        manifest.append(dict(name=k,path=str(path),bits=int(bits)))
    for name,(flat,bin,idx) in ext.items():add(name,flat,16)
    for bits in (16,32,64):
        obj=w/('scalar'+str(bits)+'.o')
        run('clang','-O2','-ffreestanding','-fno-vectorize','-fno-slp-vectorize','-m'+str(bits),'-c',r/'scalar.c','-o',obj)
        text=obj.with_suffix('.text')
        run('objcopy','-O','binary','-j','.text',obj,text)
        add('scalar'+str(bits),text,bits)
    for name in ('putty-32-0.85','putty-64-0.85','jpeg-avx2-i386','libmvec-amd64'):
        _,f,index,bits=cases[name+'/0'];add(name,f,bits)
    (w/'manifest.json').write_text(json.dumps(manifest))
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
        programs[tag]=dict(exe=sha(c/'decoder-compare'),snapshot=sha(c/'decoder-snapshot'),lib=sha(lib),helper=sha(helper),args=list(map(str,command)),wraps=wrap)
    meta=dict(source=spec,others=deps,programs=programs,compiler=get('clang','--version'),rust=get('rustc','--version'),neverd=m['neverd'],iced=m['iced_revision'],cpu=get('lscpu','--json'),build='Release -O3 no LTO',dirty=False)
    (w/'build-inputs.json').write_text(json.dumps(meta))
    cores=sorted(os.sched_getaffinity(0))
    assert len(cores)>1 and core in cores
    os.sched_setaffinity(0,{core})
    save('programs',programs)
    save('metadata',meta)
    import random, math
    from elftools.elf.elffile import ELFFile
    from itertools import product
    functions={}
    files={}
    shapes={}
    for tag in spec:
        f=w/('compare-'+tag)/'decoder-compare'
        files[tag]=f
        files[tag+'-copy']=w/(tag+'-copy')
        shutil.copy2(f,files[tag+'-copy'])
        assert sha(f)==sha(files[tag+'-copy'])
        with f.open('rb') as data:
            elf=ELFFile(data)
            shapes[tag]={s.name:[s['sh_addr'],s['sh_size'],hashlib.sha256(s.data()).hexdigest()] for s in elf.iter_sections() if s['sh_flags']&2}
            sections={}
            funcs=functions[tag]={}
            for z in elf.get_section_by_name('.symtab').iter_symbols():
                if z['st_info']['type']!='STT_FUNC' or not z['st_size'] or type(z['st_shndx'])!=int:continue
                idx=z['st_shndx']
                if idx not in sections:
                    sec=elf.get_section(idx);sections[idx]=sec['sh_addr'],sec.data()
                start,data=sections[idx]
                off=z['st_value']-start
                funcs.setdefault(z.name,[]).append([z['st_value'],z['st_size'],hashlib.sha256(data[off:off+z['st_size']]).hexdigest()])
    first,second=functions.values()
    save('diff',dict(changed={k:[sorted(v),sorted(second.get(k,[]))]for k,v in first.items()if sorted(v)!=sorted(second.get(k,[]))},added=sorted(set(second)-set(first)),count=len(first)))
    save('shapes',shapes)
    rows={}
    active=w/'active-scalar-client'
    # Only the calling harness changes. Rebuild identical inputs, executables,
    # copies and original invocation, on fixed as well as randomized mappings.
    order=list(files)
    items=[('syslinux-mbr','format'),('syslinux-gptmbr','format'),('seabios16','detail')]
    for (name,kind),cpu,stable in product(items,(core,cores[-1]),(True,False)):
        item=next(e for e in manifest if e['name']==name)
        os.sched_setaffinity(0,{cpu})
        key=name+'/'+kind+'/'+str(cpu)+('/fixed' if stable else '/native')
        def play(tag,n):
            active.unlink(missing_ok=True)
            os.link(files[tag],active)
            data=json.loads(get('setarch','x86_64',*(['-R']if stable else []),active,'capstone',kind,str(item['bits']),str(n),item['path']))
            return [data[k]for k in ('cpu_ns','wall_ns','instructions','rejected','boundary_hash','value_hash')]
        cold=[play(t,1)for t in order]
        assert all(v[2:]==cold[0][2:]for v in cold)
        # A single 43-instruction boot decode mostly measures one-time setup.
        # Calibrate the repeated work and retain the realized CPU windows.
        rep=1
        for trial in range(12):
            actual=min(play(tag,rep)[0] for tag in order)
            if actual>=50e6:break
            rep=max(rep+1,min(rep*32,math.ceil(rep*60e6/max(1,actual))))
        assert actual>=50e6
        save('calibration-'+str(len(rows)),dict(key=key,repeats=rep,cpu=actual))
        first=play('base',rep)
        rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key)
        blocks=[]
        for i in range(31):
            rng.shuffle(order);block={t:[0,0] for t in order}
            for tag in order+order[::-1]:
                z=play(tag,rep)
                assert z[2:]==first[2:] and min(z[:2])>0
                for j in [0,1]:block[tag][j]+=z[j]
            blocks.append(block)
        rows[key]=dict(repeats=rep,records=first[2:],one=cold[0][2:],blocks=blocks)
        save('paired',rows)
    assert len(rows)==12
    save('complete',dict(complete=True,source=spec,rows=len(rows),cores=[core,cores[-1]]))
def rdjson(s):return json.loads(s)
