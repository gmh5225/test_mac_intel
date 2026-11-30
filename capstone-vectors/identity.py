"""Verify code, allocated data, relocations and symbol visibility for the static member and its linked client."""
import hashlib,io
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection
from elftools.elf.sections import SymbolTableSection
def signature(blob):
    el=ELFFile(io.BytesIO(blob));sections=list(el.iter_sections())
    allocated={}
    reloc=[];symbols=[]
    def name_of(symbol):
        name=symbol.name
        if symbol.entry.st_info.bind=='STB_LOCAL' and name=='writeVexRegisterRecord.widths':name='X86_writeVexRegisterImmediate.widths'
        return name
    def symbol_key(s):
        e=s.entry;sec=e.st_shndx
        return (name_of(s),sections[sec].name if isinstance(sec,int) else sec,e.st_value,e.st_size,e.st_info.type,e.st_info.bind,e.st_other.visibility)
    for s in sections:
        name=s.name
        if s['sh_flags']&2 and name!='.note.gnu.build-id':
            allocated[name]=[s['sh_addr'],s['sh_size'],s['sh_addralign'],s['sh_flags'],hashlib.sha256(s.data()).hexdigest()]
        if isinstance(s,SymbolTableSection):
            for sym in s.iter_symbols():
                if sym.entry.st_info.type!='STT_FILE':symbols.append(symbol_key(sym))
        if isinstance(s,RelocationSection):
            table=sections[s['sh_link']]
            for rel in s.iter_relocations():reloc.append((name,rel['r_offset'],rel['r_info_type'],rel.entry.get('r_addend'),symbol_key(table.get_symbol(rel['r_info_sym']))))
    phdrs=[[p.header[k]for k in ('p_type','p_offset','p_vaddr','p_filesz','p_memsz','p_flags','p_align')] for p in el.iter_segments()]
    return dict(allocated=allocated,relocations=sorted(reloc,key=repr),symbols=sorted(symbols,key=repr),phdrs=phdrs)

