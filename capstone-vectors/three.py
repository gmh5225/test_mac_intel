import hashlib, json, platform, subprocess as sp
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
            run('cmake','--build',build,'--target','capstone_static','capstone_x86_printer_access','--parallel','4')
        assert get('git','-C',base,'write-tree') == node['tree']
        objects = {n:sha(sp.check_output(['ar','p',lib,n])) for n in get('ar','t',lib).splitlines()}
        if ref is None:
            ref = objects
        else:
            assert set(ref) <= set(objects)
            assert set(objects)==set(ref)
            changed={n for n in objects if objects[n] != ref.get(n)}
            assert changed == ({'cs.c.o','X86Sse64Output.c.o'} if host == 'x86_64' else set()), (host, changed)
        save('objects-'+tag,objects)
        batch = w / 'x86-batch.o'
        batch.write_bytes(sp.check_output(['ar','p',lib,'X86BatchScan.c.o']))
        with batch.open('rb') as obj:
            symbols = ELFFile(obj)
            wanted = {sec.name: [sec['sh_size'], sha(sec.data())]
                      for sec in symbols.iter_sections() if sec['sh_flags'] & 4}
            publish = [sym.name for sym in symbols.get_section_by_name('.symtab').iter_symbols()
                       if sym.name == 'X86_readAMD64RepeatScanRecord']
            assert not publish
            save('batch-code-'+tag, wanted)
        batch.unlink()
        repeat = sp.check_output(['ar','p',lib,'X86PE32VectorScan.c.o'])
        assert b'decodeGenericScanOtherMode' in repeat
        run('python3','-B',base/'suite/synctools/alias_pattern_rows.py','--check')
        for name in ('AArch64','RISCV','PPC','Mips'):
            member = w/(name+'-mapping.o')
            object_name = name+'Mapping.c.o'
            member.write_bytes(sp.check_output(['ar','p',lib,object_name]))
            function = name+('_set_detail_op_reg' if name=='AArch64' else '_add_cs_detail_0')
            output = get('objdump','-dr','--disassemble='+function,member)
            save(name+'-machine-'+tag,dict(operand_writer=output,hash=objects[object_name],
                symbols=get('nm','-S','--defined-only',member),sections=get('objdump','-h',member)))
            member.unlink()
        run('cmake','--build',build,'--target','capstone_x86_printer_access','--parallel','4')
        helper, = build.rglob('libcapstone_x86_printer_access.a')
        linker = 'X86PrinterAccessAArch64.ld' if host=='aarch64' else 'X86PrinterAccess.ld'
        extra = [helper,'-Wl,--wrap=X86_get_op_access','-Wl,--wrap=X86_option','-Wl,--wrap=X86_postprinter',
                 '-Wl,-T,'+str(base/'arch/X86'/linker),
                 '-Wl,--wrap='+('X86_decodeI386Full' if host=='aarch64' else 'X86_scanNativeBatch')]
        if host=='x86_64':
            extra+=['-Wl,--wrap=cs_option','-Wl,--wrap=X86_decodeRegisterFallback32',
                    '-Wl,--wrap=X86_decodeATT32VectorMiss',
                    '-Wl,--undefined=X86_disasmIterText', '-Wl,--wrap=X86_getInstructionAfterExtensions']
        if host == 'x86_64':
            extra += ['-Wl,--wrap=X86_get_insn_id']
        link(r,w,base,lib,[*flags,*extra],tag,save)
        # Report per-object input extents from GNU ld, with only aggregate text.
        lines=(w/('api-'+tag+'.map')).read_text().splitlines()
        groups = {}
        name = None
        for line in lines:
            if line.startswith('.') and not line.startswith('..'):
                fields=line.split()
                name=fields[0] if fields else None
            if name not in ('.text','.rodata','.data.rel.ro','.eh_frame','.eh_frame_hdr',
                            '.cs_x86_operand_access_text','.cs_x86_amd64_rodata'):
                continue
            if line.strip() and any(k in line for k in ('libcapstone','.o','*fill*','rodata','Discarded','LINKER')):
                groups.setdefault(name,[]).append(line)
        save('linked-groups-'+tag, groups)
        with (w/('api-'+tag)).open('rb') as data:
            elf=ELFFile(data)
            save('elf-'+tag,dict(sections={s.name:[s['sh_addr'],s['sh_size'],sha(s.data())]
                         for s in elf.iter_sections() if s['sh_flags'] & 2}))
        for name in ('cs.c.o','X86Sse64Output.c.o','X86DisassemblerDecoder.c.o'):
            member=w/(name+'.bin')
            member.write_bytes(sp.check_output(['ar','p',lib,name]))
            with member.open('rb') as obj:
                elf=ELFFile(obj)
                save('object-'+tag+'-'+name,{s.name:[s['sh_size'],s['sh_addralign'],sha(s.data())]
                                             for s in elf.iter_sections() if s['sh_flags'] & 2})
            member.unlink()
    save('complete',dict(complete=True,source=spec,isa=host))
