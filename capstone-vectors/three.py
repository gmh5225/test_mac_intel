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
    raw_xed,=kit.rglob('libxed.a')
    policy=rd(r/'canonical.json');save('canonical',policy)
    xed=w/'ordered-xed.a'
    raw_digest=sha(raw_xed)
    meta=json.loads(get(sys.executable,'-B',r/'order_xed.py',raw_xed,xed))
    assert raw_digest==meta['source_sha256']==sha(raw_xed)
    assert sha(xed)==meta['ordered_sha256']==policy['ordered']
    assert hashlib.sha256(json.dumps(meta['members'],sort_keys=True).encode()).hexdigest()==policy['objects']
    assert list(meta['members'])==sorted(meta['members']) and len(meta['members'])==100
    save('receipt',meta)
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
    for tag,node in policy["stages"].items():
        patch=r/(('increment'if tag=='entry'else tag)+'.patch')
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
            if tag=='entry':
                expected=policy['inputs']['parent']
                assert all(sha(k)==expected[k.name]for k in [obj,helper,zy,corelib,rust] if k!=obj or tool=='decoder-compare')
                assert sha(lib)!=expected[lib.name]
            elif tool=='decoder-compare':
                assert sha(c/tool)==policy['result'][tag]
                assert {k.name:sha(k)for k in [obj,lib,helper,zy,corelib,rust]}==policy['inputs'][tag]
            else:
                assert sha(c/tool)==policy['snapshot'][tag]
        programs[tag]=dict(exe=sha(c/'decoder-compare'),snapshot=sha(c/'decoder-snapshot'),lib=sha(lib),helper=sha(helper),args=list(map(str,command)),wraps=wrap)
    assert sha(r/'entry.patch')==spec['entry']['sha256']
    save('reference',programs.pop('parent'))
    from linked import layout
    layouts={}
    layout(w,lambda key,value:layouts.update({key:value}))
    save('layout',layouts['layout'])
    for item in layouts['layout'].values():
        extra='.cs_x86_pe32_vex_register'
        assert item['count'][0]+1==item['count'][1] and list(item['functions'])==['X86_writeAdmittedVector32','tryOutput32']
        left,right=item['functions']['tryOutput32']
        assert left[0][:3]==right[0][:3] and left[0][1:3]==[2292,'.cs_x86_i386_text']
        new=item['functions']['X86_writeAdmittedVector32']
        assert new[0] is None and new[1][0][1:3]==[19,extra]
        assert {'.cs_x86_i386_text',extra} <=set(item['sections'])<={'.cs_x86_i386_text',extra,'.eh_frame','.eh_frame_hdr','.note.gnu.build-id','.gcc_except_table'}
        assert item['sections'][extra][0] is None and item['sections'][extra][1][0]==new[1][0][0]
        assert all(a[:2]==b[:2]for k,(a,b) in item['sections'].items() if k!=extra)
    meta=dict(source=spec,others=deps,programs=programs,compiler=get('clang','--version'),rust=get('rustc','--version'),neverd=m['neverd'],iced=m['iced_revision'],cpu=get('lscpu','--json'),build='Release -O3 no LTO',dirty=False)
    (w/'build-inputs.json').write_text(json.dumps(meta))
    os.sched_setaffinity(0,{core})
    report=w/'report'
    run('setarch','x86_64','-R',sys.executable,drivers/'measure.py','--baseline',w/'compare-base/decoder-compare','--candidate',w/'compare-entry/decoder-compare','--metadata',w/'build-inputs.json','--manifest',w/'manifest.json','--out',report,'--samples','7')
    save('report',rd(report/'report.json'))
    import random, math
    from elftools.elf.elffile import ELFFile
    from itertools import product
    report=rd(report/'report.json')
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
    save('shapes',shapes)
    rows={}
    active=w/'active-scalar-client'
    for c in report['calibration']:
        name,mode=c['case'],c['mode']
        if name not in ext and not name.startswith('scalar') and not (name in ('putty-32-0.85','libmvec-amd64') and mode!='scan'):continue
        item=next(e for e in manifest if e['name']==name)
        order=list(files)+['iced']
        def play(tag,n):
            binary=files['base'] if tag=='iced' else files[tag]
            active.unlink(missing_ok=True)
            os.link(binary,active)
            value=json.loads(get('setarch','x86_64','-R',active,'iced' if tag=='iced' else 'capstone',mode,str(item['bits']),str(n),item['path']))
            return [value[k] for k in ('cpu_ns','wall_ns','instructions','rejected','boundary_hash','value_hash')]
        cold={t:play(t,1)for t in order}
        repeats=max(1,math.ceil(c['repeats']*.18))
        first={t:play(t,repeats)for t in order}
        assert len({tuple(v[2:5])for v in first.values()})==1
        assert len({tuple(first[t][2:])for t in files})==1
        key=name+'/'+mode
        rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key)
        blocks=[]
        for i in range(19):
            rng.shuffle(order)
            block={t:[0,0]for t in order}
            for t in order+order[::-1]:
                z=play(t,repeats)
                assert z[2:]==first[t][2:] and min(z[:2])>0
                for k in [0,1]:block[t][k]+=z[k]
            blocks.append(block)
        rows[key]=dict(repeats=repeats,records=first,blocks=blocks)
    assert len(rows)==22
    save('paired',rows)
    checks={}
    for k in manifest:
        infile=Path(k['path'])
        probes=[(infile,0)]
        if k['name'].startswith('scalar') or k['name'] in ext:
            probes.append((infile,1))
        for file,offset in probes:
            for att,text,detail in [(0,0,0),(0,1,0),(0,1,1),(1,1,1)]:
                digest=[]
                for tag in spec:
                    sample=w/'stream.bin'
                    with sample.open('wb') as s:run(w/('compare-'+tag)/'decoder-snapshot',*map(str,[k['bits'],att,text,detail,offset]),file,stdout=s)
                    assert sample.stat().st_size>0
                    with sample.open('rb') as s:digest.append(hashlib.file_digest(s,'sha256').hexdigest())
                    sample.unlink()
                assert digest[0]==digest[1],(k,att,text,detail,offset)
                checks[k['name']+'/'+str((att,text,detail,offset))]=digest[0]
    save('complete',dict(complete=True,source=spec,rows=len(rows),snapshot=checks))
def rdjson(s):return json.loads(s)
