"""Record the same linked functions for the score, AT&T and foreign executables before timing."""
from elftools.elf.elffile import ELFFile
import hashlib
def capture(path):
    digest=lambda data:hashlib.sha256(data).hexdigest()
    wanted={'writeVectorRegisters','X86_writeVectorOutput','X86_scanNativeBatch','scanBatch32','scanBatch64',
            'X86_ATT_printInst','cs_disasm_iter','X86_disasmIterText','RISCV_LLVM_getInstruction','cs_decode_full_insn'}
    wanted.update(('X86_ATT_appendRegister','X86_LLVM_printInst','decodeInstructionFull','X86_getInstruction','PPC_getInstruction','PPC_LLVM_printInst','PPC_LLVM_getInstruction','RISCV_getInstruction','RISCV_LLVM_printInstruction','ARM_init_cs_detail','ARM_LLVM_printInstruction','Mips_LLVM_printInst','AArch64_LLVM_printInstruction','SStream_concat','printRegName'))
    with path.open('rb') as src:
        elf=ELFFile(src)
        secs={s.name:[s['sh_addr'],s['sh_size'],digest(s.data())] for s in elf.iter_sections() if ((s['sh_flags']&4) or 'rodata' in s.name) and s['sh_size']}
        funcs={}
        for sym in elf.get_section_by_name('.symtab').iter_symbols():
            name=sym.name;idx=sym['st_shndx'];length=sym['st_size']
            if name not in wanted or sym['st_info']['type']!='STT_FUNC' or not isinstance(idx,int) or not length:continue
            section=elf.get_section(idx);address=sym['st_value'];src.seek(section['sh_offset']+address-section['sh_addr']);body=src.read(length)
            assert len(body)==length
            funcs.setdefault(name,[]).append([section.name,address,length,digest(body)])
        assert 'cs_disasm_iter' in funcs
    return dict(file=digest(path.read_bytes()),sections=secs,functions=funcs)
