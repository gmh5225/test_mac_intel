#include "arch/X86/X86ImmediateOutput.c"
void METHOD(unsigned kind, cs_insn *insn, const struct X86SimpleOutput *row,
            const struct X86SimpleRegister *reg, const uint8_t *code, uint8_t rex,
            uint8_t modrm, uint8_t op, unsigned offset, unsigned width, uint16_t *size)
{
    switch(kind){
    case 0:
        if(insn->detail)X86_writeSimpleDetail(insn->detail,row,op,rex,modrm,reg->reg,(uint16_t)(reg->reg+1));
        break;
    case 1:writeUnsignedRegisterImmediate(insn,row,reg,code,rex,modrm,offset,width,size);break;
    case 2:writeRegisterImmediate(insn,row,reg,code,rex,modrm,op,size);break;
    case 3:writePushImmediate(insn,code,row,row->address_size==8,size);break;
    }
}

