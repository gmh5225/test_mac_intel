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
            assert set(objects)-set(ref) == {'ARMDetailInit.c.o'} and not set(ref)-set(objects)
            changed={n for n in ref if objects[n] != ref[n]}
            assert changed <= {'ARMMapping.c.o'},changed
            save('changed-core-objects',sorted(changed))
        unit, = (s for s in rd(build/'compile_commands.json') if Path(s['file']).name=='ARMMapping.c')
        cc = shlex.split(unit['command'])
        assert '-DCAPSTONE_ARM_INIT_CLEARED_OPERANDS' not in cc, (tag, cc)
        assert ('-DCAPSTONE_ARM_ISOLATED_DETAIL_INIT' in cc)==(tag=='entry')
        checked = w/'arm-defaults'
        driver=r/'arm-defaults.c'
        if tag=='entry':
            trial=w/'arm-defaults-optimized.c'
            code=driver.read_text().replace('void ARM_init_cs_detail(MCInst *);',
                         'void ARM_init_detail_defaults(cs_detail *);')
            code=code.replace('ARM_init_cs_detail(&mi);',
                              'if (detail_is_set(&mi)) ARM_init_detail_defaults(get_detail(&mi));')
            assert 'ARM_init_cs_detail' not in code
            trial.write_text(code)
            driver=trial
        run(*cc[:cc.index('-o')],'-I',base,driver,lib,'-lm','-o',checked)
        checks = list(map(int,get(checked).split()))
        assert checks[0] == 8448
        save('arm-defaults-'+tag,checks)
        member = w/'arm-mapping.o'
        member.write_bytes(sp.check_output(['ar','p',lib,'ARMMapping.c.o' if tag=='base' else 'ARMDetailInit.c.o']))
        output = get('objdump','-dr','--disassemble='+('ARM_init_detail_defaults' if tag=='entry' else 'ARM_init_cs_detail'),member)
        (w/('arm-init-'+tag+'.txt')).write_text(output+'\n')
        save('arm-machine-'+tag,dict(init=output,hash=objects['ARMMapping.c.o']))
        member.unlink()
        run('cmake','--build',build,'--target','capstone_x86_printer_access','--parallel','4')
        helper, = build.rglob('libcapstone_x86_printer_access.a')
        linker = 'X86PrinterAccessAArch64.ld' if host=='aarch64' else 'X86PrinterAccess.ld'
        extra = [helper,'-Wl,--wrap=X86_get_op_access','-Wl,--wrap=X86_option','-Wl,--wrap=X86_postprinter',
                 '-Wl,-T,'+str(base/'arch/X86'/linker),
                 '-Wl,--wrap='+('X86_decodeI386Full' if host=='aarch64' else 'X86_scanNativeBatch')]
        link(r,w,base,lib,[*flags,*extra],tag,save)
        with (w/('api-'+tag)).open('rb') as data:
            elf=ELFFile(data)
            names = ('ARM_init_cs_detail','ARM_init_detail_defaults','ARM_setup_op','cs_disasm_iter','AArch64_getInstruction',
                     'PPC_getInstruction','Mips_getInstruction','RISCV_getInstruction')
            symbols=elf.get_section_by_name('.symtab')
            wrapper = symbols.get_symbol_by_name('ARM_init_detail_defaults')
            assert bool(wrapper) == (tag=='entry')
            if wrapper:
                assert elf.get_section(wrapper[0]['st_shndx']).name=='.cs_arm_detail_init'
            save('text-'+tag,dict(start=elf.get_section_by_name('.text')['sh_addr'],
                                 size=elf.get_section_by_name('.text')['sh_size']))
            save('addresses-'+tag,{n: sorted({(s['st_value'],s['st_size']) for s in (symbols.get_symbol_by_name(n) or [])}) for n in names})
        run('clang','-shared','-fPIC','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive',*extra,'-lm','-o',w/(tag+'.so'))
    check_public(r,w,base,cases,save,host)
    save('complete',dict(complete=True,source=spec,isa=host))
