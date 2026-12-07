import hashlib, json, platform, shlex, subprocess as sp
from pathlib import Path
from public_clients import link
from public_samples import check_public
from elftools.elf.elffile import ELFFile

def group(r, w, base, build, lib, ice_lib, flags, save, m, cases):
    rd = lambda f: json.loads(f.read_bytes())
    sha = lambda b: hashlib.sha256(b).hexdigest()
    get = lambda *a: sp.check_output(a, text=True).strip()
    def run(*a):
        sp.run(a, check=True)
    host = platform.machine()
    spec = rd(r/'source.json')
    save('cpu', json.loads(get('lscpu','--json')))
    ref = None
    for tag, node in spec.items():
        assert get('git','-C',base,'write-tree') == node['from_tree']
        patch = r/(tag+'.patch')
        assert sha(patch.read_bytes()) == node['sha256']
        if patch.stat().st_size:
            run('git','-C',base,'apply','--index',patch)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree') == node['tree']
        objects = {n:sha(sp.check_output(['ar','p',lib,n])) for n in get('ar','t',lib).splitlines()}
        if ref is None:
            ref = objects
        else:
            assert set(objects) == set(ref)
            changed={n for n in objects if objects[n] != ref[n]}
            assert changed <= {'ARMMapping.c.o'},changed
            save('changed-core-objects',sorted(changed))
        unit, = (s for s in rd(build/'compile_commands.json') if Path(s['file']).name=='ARMMapping.c')
        cc = shlex.split(unit['command'])
        assert '-DCAPSTONE_ARM_INIT_CLEARED_OPERANDS' not in cc
        route = ['-Wl,--wrap=cs_option'] if tag!='base' else []
        checked = w/'arm-defaults'
        run(*cc[:cc.index('-o')],'-I',base,r/'arm-defaults.c',lib,'-lm','-o',checked)
        checks = list(map(int,get(checked).split()))
        assert checks[0] == 8448
        save('arm-defaults-'+tag,checks)
        member = w/'arm-mapping.o'
        member.write_bytes(sp.check_output(['ar','p',lib,'ARMMapping.c.o']))
        output = get('objdump','-dr','--disassemble=ARM_init_cs_detail',member)
        (w/('arm-init-'+tag+'.txt')).write_text(output+'\n')
        save('arm-machine-'+tag,dict(init=output,hash=objects['ARMMapping.c.o']))
        member.unlink()
        run('cmake','--build',build,'--target','capstone_x86_printer_access','--parallel','4')
        helper, = build.rglob('libcapstone_x86_printer_access.a')
        linker = 'X86PrinterAccessAArch64.ld' if host=='aarch64' else 'X86PrinterAccess.ld'
        extra = [helper,'-Wl,--wrap=X86_get_op_access','-Wl,--wrap=X86_option','-Wl,--wrap=X86_postprinter',
                 '-Wl,-T,'+str(base/'arch/X86'/linker),
                 '-Wl,--wrap='+('X86_decodeI386Full' if host=='aarch64' else 'X86_scanNativeBatch'),*route]
        link(r,w,base,lib,[*flags,*extra],tag,save)
        with (w/('api-'+tag)).open('rb') as data:
            elf=ELFFile(data)
            assert not any(x['p_flags'] & 3 == 3 for x in elf.iter_segments() if x['p_type']=='PT_LOAD')
            names = ('ARM_init_cs_detail','ARM_setup_op','cs_disasm_iter','__wrap_cs_option','AArch64_getInstruction',
                     'PPC_getInstruction','Mips_getInstruction','RISCV_getInstruction')
            symbols=elf.get_section_by_name('.symtab')
            wrapper=symbols.get_symbol_by_name('__wrap_cs_option')
            assert bool(wrapper)==(tag!='base')
            if wrapper:
                assert elf.get_section(wrapper[0]['st_shndx']).name=='.cs_arm_detail_init'
            file = w/('api-'+tag)
            save('elf-'+tag,dict(sections={s.name:{'address':s['sh_addr'],'size':s['sh_size'],'sha256':sha(s.data())}
                                             for s in elf.iter_sections() if s['sh_flags']&2},
                                 loads=[dict(seg.header) for seg in elf.iter_segments() if seg['p_type']=='PT_LOAD']))
            save('text-'+tag,dict(start=elf.get_section_by_name('.text')['sh_addr'],size=elf.get_section_by_name('.text')['sh_size']))
            link_image=next((v for v in w.iterdir() if v.name=='api-base'),None)
            if tag != 'base':
                with link_image.open('rb') as current:
                    origin=ELFFile(current).get_section_by_name('.text').data()
                    other=elf.get_section_by_name('.text').data()
                    text=elf.get_section_by_name('.text')
                    assert len(origin)==len(other)
                    addresses={text['sh_addr']+i for i,(a,b) in enumerate(zip(origin,other)) if a!=b}
                    funcs={s.name: len([a for a in addresses if s['st_value'] <= a < s['st_value']+s['st_size']])
                           for s in symbols.iter_symbols() if s['st_info']['type']=='STT_FUNC' and s['st_size']}
                    save('text-difference-'+tag,dict(bytes=len(addresses),symbols={n:c for n,c in funcs.items() if c}))
            save('addresses-'+tag,{n: sorted({(s['st_value'],s['st_size']) for s in (symbols.get_symbol_by_name(n) or [])}) for n in names})
        run('clang','-shared','-fPIC','-I',base/'include',r/'option-bridge.c','-Wl,--whole-archive',
            lib,'-Wl,--no-whole-archive',*extra,'-lm','-o',w/(tag+'.so'))
    for tag in spec:
        with (w/(tag+'.so')).open('rb') as data:
            elf=ELFFile(data)
            assert not any(x['p_flags'] & 3 == 3 for x in elf.iter_segments() if x['p_type']=='PT_LOAD')
            dynamic=elf.get_section_by_name('.dynsym')
            assert dynamic.get_symbol_by_name('cs_option') and dynamic.get_symbol_by_name('nd_probe_option')
    check_public(r,w,base,cases,save,host)
    save('complete',dict(complete=True,source=spec,isa=host))
