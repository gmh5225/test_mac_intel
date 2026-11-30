from elftools.elf.elffile import ELFFile
import hashlib
def symbols(p):
    out={}
    with p.open('rb') as f:
        elf=ELFFile(f)
        for sym in elf.get_section_by_name('.symtab').iter_symbols():
            k=sym.name;idx=sym['st_shndx'];length=sym['st_size']
            if sym['st_info']['type']!='STT_FUNC' or not isinstance(idx,int) or not length:continue
            if not ('riscv' in k.lower() or k.startswith(('cs_disasm','cs_decode_','decodeInstruction','fetchInstruction'))):continue
            sec=elf.get_section(idx);addr=sym['st_value'];base=sec['sh_addr'];f.seek(sec['sh_offset']+addr-base);code=f.read(length)
            assert len(code)==length;out.setdefault(k,[]).append([addr,length,hashlib.sha256(code).hexdigest()])
    assert all(k in out for k in ('RISCV_LLVM_printInstruction','RISCV_reg_name','cs_disasm_iter','RISCV_LLVM_getInstruction'))
    return out
