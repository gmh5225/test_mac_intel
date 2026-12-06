from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
from pe_vectors import prepare
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes())
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a,**kw):sp.run(a,check=True,**kw)
    save('cpu',json.loads(get('lscpu','--json')))
    spec=rd(r/'source.json')
    meta=prepare(w,rd(r/'pe-inputs.json'));save('inputs',meta)
    bins={'intel':ice_lib}
    adapter=w/'held-out-gas';adapter.mkdir();iced_src=r.parent/'iced-source'
    assert get('git','-C',iced_src,'rev-parse','HEAD')==m['iced_revision']
    cargo=(r/'Cargo.toml').read_text().replace('ICED_ROOT',str(iced_src));assert cargo.count('"intel"')==1
    (adapter/'Cargo.toml').write_text(cargo.replace('"intel"','"gas"'))
    rust=(r/'iced.rs').read_text();assert rust.count('IntelFormatter')==3
    (adapter/'iced.rs').write_text(rust.replace('IntelFormatter','GasFormatter')+(r/'gas-smoke.rs').read_text());shutil.copyfile(r/'Cargo.lock',adapter/'Cargo.lock')
    smoke=sp.check_output(['cargo','test','--locked','--release','--lib','--','--nocapture'],cwd=adapter,text=True)
    assert 'gas_example=add' in smoke and '1 passed' in smoke
    run('cargo','build','--locked','--release',cwd=adapter);bins['att']=adapter/'target/release/libiced_compare.a'
    compare={'intel':r/'intel-equivalence.cpp','att':r/'address-compare.cpp'}
    frozen={};ids={}
    def identity(f):return [f.stat().st_ino,f.stat().st_size,sha(f)]
    for dialect,archive in bins.items():
        only=r/('intel-only.cpp' if dialect=='intel' else 'gas-only.cpp')
        f=w/('iced-'+dialect);run('clang++','-O3','-DNDEBUG','-std=c++17',only,archive,*flags,'-o',f);f.chmod(0o555)
        syms=get('nm','--defined-only',f);assert ' iced_run' in syms and ' cs_disasm_iter' not in syms and ' cs_open' not in syms
        frozen[dialect]=f;ids[dialect]=identity(f)
        run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/(dialect+'-driver.cpp'),'-o',w/(dialect+'.o'))
        run('clang++','-O2','-std=c++17','-I',base/'include',compare[dialect],'-ldl','-o',w/('compare-'+dialect))
    data=w/'libjpeg-pe32.text';boundary={};records={};hits={};members={};all_hits={}
    for tag,node in spec.items():
        patch=r/(tag+'.patch');assert sha(patch)==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree']
        if patch.stat().st_size:run('git','-C',base,'apply','--index',patch)
        assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        active=platform.machine()=='x86_64'
        helpers=[]
        if active:
            run('cmake','--build',build,'--target','capstone_x86_printer_access','--parallel','4')
            helper,=build.rglob('libcapstone_x86_printer_access.a')
            script=base/'arch/X86/X86PrinterAccess.ld'
            helpers=[helper,'-Wl,--wrap=X86_get_op_access','-Wl,-T,'+str(script)]
            if tag=='entry':helpers+=['-Wl,--wrap=X86_option']
        objects={s:hashlib.sha256(sp.check_output(['ar','p',lib,s])).hexdigest() for s in get('ar','t',lib).splitlines()}
        ar=dict(archive=sha(lib),objects=objects)
        assert ar==rd(r/'expected-images.json')[platform.machine()]['base']['ar']
        save('archive-'+tag,ar)
        # The unaccelerated direct and whole-archive forms stay byte-identical.
        raw_bridge=w/('raw-'+tag+'.so')
        run('clang','-shared','-fPIC','-I',base/'include',r/'bridge.c','-Wl,--whole-archive',lib,
            '-Wl,--no-whole-archive','-lm','-o',raw_bridge)
        if tag!='base':assert sha(raw_bridge)==sha(w/'raw-base.so')
        if not active:
            shutil.copyfile(raw_bridge,w/(tag+'.so'))
        else:
            run('clang','-shared','-fPIC','-I',base/'include',r/'bridge.c',
                '-Wl,--whole-archive',lib,'-Wl,--no-whole-archive',*helpers,'-lm','-o',w/(tag+'.so'))
        from public_clients import link
        link(r,w,base,lib,[*flags,*helpers],tag,save)
        if tag=='base':
            padded=w/'equal-heap.ld'
            layout=script.read_text()
            needle='    *(.cs_x86_operand_access_rodata)'
            assert layout.count(needle)==1
            padded.write_text(layout.replace(needle,needle+'\\n    . += 16992;'))
            link(r,w,base,lib,[*flags,helper,'-Wl,--wrap=X86_get_op_access','-Wl,-T,'+str(padded)],'padded',save)
        run('cmake','--build',build,'--target','capstone_probe','--parallel','4')
        route,=build.rglob('capstone_probe')
        syms=get('nm','--defined-only',route)
        assert (' __wrap_X86_get_op_access' in syms)==active
        assert (' __wrap_X86_option' in syms)==(active and tag=='entry')
        raw=sp.check_output([route]);assert len(raw)==4*2*(15297+3)*15
        if tag=='base':canonical=raw
        assert raw==canonical,tag
        if active:
            unit=w/'generator-check'
            run('clang','-std=c11','-O2','-DX86_VERIFY_ACCESS_ROWS','-DCAPSTONE_HAS_X86','-I',base,'-I',base/'include',
                base/'suite/synctools/x86_access_rows.c',lib,'-lm','-o',unit)
            assert get(unit)=='15297 163'
            hw=w/'x87-hardware'
            run('clang','-std=gnu11','-O2','-I',base/'include',base/'tests/unit/x86_x87_environment_hardware.c',
                lib,*helpers,'-lm','-o',hw)
            log=get(hw)
            assert 'translated=0' in log and '608 x87 CPU memory-boundary/access observations' in log
            save('x87-hardware-'+tag,dict(output=log))
        save('opcode-access-'+tag,dict(bytes=len(raw),records=len(raw)//15,sha256=hashlib.sha256(raw).hexdigest()))
        unit=w/'cache-unit';run('clang','-std=c11','-O2','-I',base/'include',base/'tests/unit/detail_option.c',lib,*helpers,'-lm','-o',unit);run(unit)
        seq=w/'transitions';run('clang','-O2','-std=c11','-I',base/'include',r/'transitions.c',lib,*helpers,'-lm','-o',seq)
        transition_rows=[list(map(int,v.split())) for v in get(seq).splitlines()]
        save('transitions-'+tag,transition_rows)
        assert transition_rows==rd(r/'transition-oracle.json'),transition_rows
        unit=w/'mode-switch'
        run('clang','-std=c11','-O2','-I',base/'include',r/'mode-switch.c',lib,*helpers,'-lm','-o',unit)
        record=sp.check_output([unit])
        assert record
        if tag=='base':original_modes=record
        assert record==original_modes,tag
        save('mode-switch-'+tag,dict(bytes=len(record),sha256=hashlib.sha256(record).hexdigest()))
        if active and tag=='entry':
            asm=get('objdump','-dr','--disassemble=print_att32_vector',helper)
            save('att-dispatch-machine-code',dict(assembly=asm[-6000:]))
            import re
            sections=get('objdump','-h',helper)
            regular=re.findall(r'(?m)^\s+\d+\s+(\.text(?:\.[^\s]+)?)\s+([0-9a-f]+)',sections)
            assert regular and all(int(size,16)==0 for _,size in regular),regular
            save('att-isolated-objects',dict(legacy_text_sections=regular))
        if tag=='entry':
            run('python3','-B',base/'suite/synctools/x86_att_register_forms.py','--check')



        from call_cost import cost,measured_source
        if tag=='base':run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',measured_source(r,w,'att-driver.cpp'),'-o',w/'profile.o')
        run('clang++',w/'profile.o',lib,bins['att'],*flags,*helpers,'-o',w/('profile-'+tag))
        probe=w/'boundaries';run('clang++','-O2','-std=c++17','-I',base/'include',r/'boundaries.cpp',lib,ice_lib,*flags,*helpers,'-o',probe)
        boundary[tag]={};records[tag]={}
        for key,info in meta['sets'].items():
            ix=w/(key+'.tsv');v=list(map(int,get(probe,data,ix).split()))
            assert len(v)==4 and v[0]==info['functions'] and v[1]>1000 and (key.endswith('sse2') or v[3]>1000);boundary[tag][key]=v
            for dialect in bins:
                eq=list(map(int,get(w/('compare-'+dialect),w/'base.so',w/(tag+'.so'),data,ix,'32').split()))
                assert eq==[4*(v[1]+v[2]),4*v[1]],(tag,key,dialect,eq,v);records[tag][key+'/'+dialect]=eq
        assert boundary[tag]==boundary['base'] and records[tag]==records['base'];save('boundaries',boundary);save('records',records)
        for dialect in bins:
            exe=w/(dialect+'-'+tag);run('clang++',w/(dialect+'.o'),lib,bins[dialect],*flags,*helpers,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
    assert platform.machine()=='x86_64'
    from elftools.elf.elffile import ELFFile
    images={}
    for label in ('base','padded','entry'):
        with (w/('api-'+label)).open('rb') as f:
            elf=ELFFile(f)
            loads=[(seg['p_vaddr'],seg['p_memsz'],seg['p_flags']) for seg in elf.iter_segments() if seg['p_type']=='PT_LOAD']
            hot={x.name:(x['sh_addr'],x['sh_size'],x['sh_flags'],hashlib.sha256(x.data()).hexdigest())
                 for x in elf.iter_sections() if (x['sh_flags']&4 or x.name=='.rodata' or x.name.startswith('.cs_'))
                 and x.name not in ('.cs_x86_operand_access_text','.cs_x86_operand_access_rodata')}
            end=max(v+n for v,n,_ in loads)
            images[label]=dict(end=end,page_end=(end+4095)&~4095,hot=hot,loads=loads)
    assert images['base']['hot']==images['padded']['hot']
    assert images['entry']['page_end']==images['padded']['page_end']==images['base']['page_end']+16384
    save('placement',images)
    from public_samples import check_public
    check_public(r,w,base,cases,save,'x86_64')
    save('complete',dict(complete=True,source=spec,isa='x86_64'))
