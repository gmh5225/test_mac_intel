from elftools.elf.elffile import ELFFile
import hashlib
def record(path):
    rows={}
    with path.open('rb') as stream:
        elf=ELFFile(stream);syms=elf.get_section_by_name('.symtab')
        for sym in syms.iter_symbols():
            if sym.name not in ('X86_scanNativeBatch','X86_disasmIterText','cs_disasm_iter','tryOutput64','tryOutput32','X86_writeVexOutputMiss','X86_decodeOutputMiss64','X86_ATT_printInst','writeVexIndexedOutput','X86_getInstruction'):
                continue
            sec_id=sym['st_shndx'];n=int(sym['st_size'])
            if not isinstance(sec_id,int) or not n:continue
            sec=elf.get_section(sec_id);address=int(sym['st_value']);off=address-int(sec['sh_addr'])
            stream.seek(int(sec['sh_offset'])+off);raw=stream.read(n);assert len(raw)==n
            rows.setdefault(sym.name,[]).append(dict(va=address,bytes=n,sha256=hashlib.sha256(raw).hexdigest()))
    assert 'cs_disasm_iter' in rows and 'X86_disasmIterText' in rows
    return rows

