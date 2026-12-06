import hashlib
from elftools.elf.elffile import ELFFile
from relocations import prove

def image_tail(path):
    with path.open('rb') as f:
        elf=ELFFile(f)
        loads=[(s['p_vaddr'],s['p_memsz'],s['p_flags']) for s in elf.iter_segments() if s['p_type']=='PT_LOAD']
        tail={n:(elf.get_section_by_name(n)['sh_addr'],elf.get_section_by_name(n)['sh_size'])
              for n in ('.cs_x86_operand_access_text','.cs_x86_operand_access_rodata')}
        conventional={}
        for name in ('.text','.rodata','.data','.fini','.cs_x86_att_public_guard','.eh_frame_hdr','.eh_frame','.data.rel.ro','.got','.bss'):
            section=elf.get_section_by_name(name)
            if section:
                conventional[name]=(section['sh_addr'],section['sh_size'])
        symbols=elf.get_section_by_name('.symtab')
        riscv,=symbols.get_symbol_by_name('RISCV_appendRegister')
        address=riscv['st_value']
        tracked={}
        for symbol in ('X86_isATT32RecordLead.leads','cs_disasm_iter', 'cs_decode_full_insn', 'X86_scanBatch',
                       'X86_getInstructionScanResult', 'X86_decodeATT32Record',
                       'X86_getInstruction', 'X86_ATT_printInst', 'X86_postprinter',
                       'ARM_getInstruction', 'ARM_printInst',
                       'AArch64_getInstruction', 'AArch64_printInst',
                       'Mips_getInstruction', 'PPC_getInstruction',
                       'RISCV_getInstruction', 'RISCV_appendRegister'):
            matches=[s for s in symbols.get_symbol_by_name(symbol) or ()
                     if isinstance(s['st_shndx'], int) and s['st_size']]
            if len(matches) != 1:
                continue
            match=matches[0]
            section=elf.get_section(match['st_shndx'])
            start=match['st_value']-section['sh_addr']
            data=section.data()[start:start+match['st_size']]
            tracked[symbol]=dict(address=match['st_value'], size=match['st_size'],
                                 sha256=hashlib.sha256(data).hexdigest())
        return dict(load_end=(max(x+n for x,n,_ in loads)+4095)&~4095,tail=tail,
                    conventional=conventional,tracked=tracked,riscv_address=address,
                    riscv_offset=address-tail['.cs_x86_operand_access_text'][0])

def compare(before,after,active):
    if not active:
        assert before.read_bytes()==after.read_bytes()
        return dict(exact=True)
    result=prove(before,after,before.with_name(before.name+'-reloc'),after.with_name(after.name+'-reloc'),
                 ())
    placement={tag:image_tail(path) for tag,path in (('before',before),('after',after))}
    return dict(exact=False,accesses=result['routes'],hot_sections_identical_without_access_calls=result['verified'],
                unrecognized=result['failures'],sections=result['section_count'],placement=placement,
                same_load_end=placement['before']['load_end']==placement['after']['load_end'])
