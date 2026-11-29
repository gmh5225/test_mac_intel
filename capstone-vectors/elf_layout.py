from pathlib import Path
import hashlib,subprocess
from elftools.elf.elffile import ELFFile
def inspect(path):
    with path.open('rb')as f:
        elf=ELFFile(f);rows={s.name:[s['sh_addr'],s['sh_size'],hashlib.sha256(s.data()).hexdigest()]for s in elf.iter_sections()if s['sh_flags']&2 and s['sh_type']!='SHT_NOBITS'}
        search=('cs_disasm','cs_disasm_default','cs_disasm_iter','X86_disasmIterText','X86_decodeBatch64','X86_tryFixedOutput64','X86_scanNativeBatch')
        symbols={s.name for s in elf.get_section_by_name('.symtab').iter_symbols()if s['st_shndx']!='SHN_UNDEF'}
        return dict(size=path.stat().st_size,sections=rows,symbols={sym:sym in symbols for sym in search})
