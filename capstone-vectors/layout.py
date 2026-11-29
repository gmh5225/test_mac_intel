from hashlib import sha256
from pathlib import Path
from elftools.elf.elffile import ELFFile

def symbols(path, all_functions=False):
    with path.open('rb') as file:
        elf=ELFFile(file)
        table=elf.get_section_by_name('.symtab')
        names={'X86_decodeOutputMiss64','decodeVexSibFallback64','writeVexSibTransfer','tryOutput32','tryOutput64','X86_disasmIterText','cs_disasm_iter','X86_reg_access','X86_writeVectorOutput','writeVexIndexedOutput','X86_disasmIter32','X86_getInstruction','cs_decode_full_insn'}
        rows={}
        section_bytes={}
        for sym in table.iter_symbols():
            idx=sym['st_shndx'];size=sym['st_size']
            if sym['st_info']['type']!='STT_FUNC' or not isinstance(idx,int) or not size:continue
            if not all_functions and sym.name not in names:continue
            section=elf.get_section(idx);start=sym['st_value']-section['sh_addr']
            if idx not in section_bytes:section_bytes[idx]=section.data()
            code=section_bytes[idx][start:start+size]
            assert len(code)==size
            rows.setdefault(sym.name,[]).append(dict(address=sym['st_value'],length=size,sha256=sha256(code).hexdigest(),section=section.name))
        assert 'X86_decodeOutputMiss64' in rows
        return rows

