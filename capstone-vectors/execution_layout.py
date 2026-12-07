import hashlib
from elftools.elf.elffile import ELFFile

SYMBOLS = {
    'cs_disasm_iter', 'cs_decode_full_insn', 'X86_getInstruction', 'X86_get_insn_id',
    'X86_disasmIter32', 'X86_disasmIterText', 'X86_decodeOutputMiss32',
    'X86_decodeATT32Record', 'X86_decodeRegisterFallback32Direct',
    '__wrap_X86_decodeRegisterFallback32', '__wrap_X86_get_op_access',
    '__wrap_X86_postprinter', 'X86_Intel_printInst', 'X86_ATT_printInst',
    '__wrap_X86_option', 'writeVex32IndexedMemory', 'writeVex32Memory',
    'writeExtraOutput32', 'writeIntel32Vex3Lane', 'writeIntel32Vector',
    'decodeATTExtra32', 'writeATT32Vex3Lane', 'decodeATT32Vex3Miss',
    'x86_mapping_counts', 'x86_i386_modrm_plans', 'att32_lane_rows', 'vex32_memory_rows',
    '__wrap_X86_scanNativeBatch', 'X86_scanNativeBatch',
    'print_att32_vector', 'print_att_vector_row',
    'ARM_getInstruction', 'AArch64_getInstruction', 'Mips_getInstruction',
    'PPC_getInstruction', 'RISCV_getInstruction',
}

def execution_layout(path):
    with path.open('rb') as handle:
        elf = ELFFile(handle)
        def item(address, contents):
            return [address,len(contents),hashlib.sha256(contents).hexdigest()]
        sections = {s.name:item(s['sh_addr'],s.data()) for s in elf.iter_sections()
                    if s.name.startswith('.cs_') or s.name in (
                        '.text','.rodata','.data.rel.ro','.data','.got','.got.plt','.eh_frame','.eh_frame_hdr')}
        syms = {}
        for s in elf.get_section_by_name('.symtab').iter_symbols():
            if s.name.split('.')[0] not in SYMBOLS or not isinstance(s['st_shndx'],int):
                continue
            section = elf.get_section(s['st_shndx'])
            offset = s['st_value'] - section['sh_addr']
            syms[s.name] = item(s['st_value'], section.data()[offset:offset+s['st_size']])
        loads = [dict(start=seg['p_vaddr'],offset=seg['p_offset'],filesz=seg['p_filesz'],
                      memsz=seg['p_memsz'],flags=seg['p_flags']) for seg in elf.iter_segments()
                 if seg['p_type']=='PT_LOAD']
    return dict(sections=sections,symbols=syms,loads=loads)
