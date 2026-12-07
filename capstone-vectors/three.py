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
            assert {n for n in objects if objects[n] != ref[n]} == {'RISCVMapping.c.o'}
        unit, = (s for s in rd(build/'compile_commands.json') if Path(s['file']).name=='RISCVMapping.c')
        cc = shlex.split(unit['command'])
        assert ('-DCAPSTONE_RISCV_REUSE_OPERAND_ROW' in cc) == (tag=='entry'), (tag, cc)
        member = w/'riscv-mapping.o'
        member.write_bytes(sp.check_output(['ar','p',lib,'RISCVMapping.c.o']))
        output = get('objdump','-dr','--disassemble=RISCV_add_cs_detail_0',member)
        save('riscv-machine-'+tag,dict(operand_writer=output,hash=objects['RISCVMapping.c.o']))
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
            names = ('RISCV_add_cs_detail_0','ARM_getInstruction','cs_disasm_iter','AArch64_getInstruction',
                     'PPC_getInstruction','Mips_getInstruction','RISCV_getInstruction')
            symbols=elf.get_section_by_name('.symtab')
            save('addresses-'+tag,{n: sorted({(s['st_value'],s['st_size']) for s in (symbols.get_symbol_by_name(n) or [])}) for n in names})
        run('clang','-shared','-fPIC','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive',*extra,'-lm','-o',w/(tag+'.so'))
    check_public(r,w,base,cases,save,host)
    save('complete',dict(complete=True,source=spec,isa=host))
