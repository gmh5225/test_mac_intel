from pathlib import Path
import re
def instrument(base):
    decl='extern void measured_operand_set(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);'
    observe=lambda site,shape:decl+'\n\t\tmeasured_operand_set('+str(site)+', insn->spec->operands, insn->vectorExtensionType,\n\t\t\tinsn->consumedModRM ? 1u + (insn->modRM >> 6) : 0u, '+shape+');'
    dec=base/'arch/X86/X86DisassemblerDecoder.c';s=dec.read_text()
    key='if (mcInst)\n\t\treturn readOperandsScan(insn, mcInst, size);';assert s.count(key)==1
    s=s.replace(key,key+'\n\tif (fullMCInst) {\n\t\t'+observe(1,'0')+'\n\t}')
    key='hasVVVV = !readVVVV(insn);';assert s.count(key)==1
    s=s.replace(key,'if (insn->vectorExtensionType == TYPE_EVEX) {\n\t\t'+observe(2,'0')+'\n\t}\n\t'+key);dec.write_text(s)
    inc=base/'arch/X86/X86GenLegacyTerminal.inc';s=inc.read_text()
    key='if (mcInst)\n\t\treturn x86LegacyFullHandlers[terminal >> X86_TERMINAL_HANDLER_SHIFT](insn, mcInst, size);'
    assert s.count(key)==2
    inc.write_text(s.replace(key,'if (mcInst) {\n\t\t'+observe(0,'terminal >> X86_TERMINAL_HANDLER_SHIFT')+'\n\t\t'+key.split('\n\t\t')[1]+'\n\t}'))
