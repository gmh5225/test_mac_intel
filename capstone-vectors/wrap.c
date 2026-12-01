#include "cs_priv.h"
#include "arch/X86/X86SimpleOutput.h"
#include "arch/X86/X86VexBaseMemory.h"
bool NAME(const uint8_t *code, size_t size, cs_insn *insn, uint16_t *length)
{
    static const struct X86SimpleRegister regs[16] = {
        {X86_REG_RAX,3,"rax"},{X86_REG_RCX,3,"rcx"},{X86_REG_RDX,3,"rdx"},{X86_REG_RBX,3,"rbx"},
        {X86_REG_RSP,3,"rsp"},{X86_REG_RBP,3,"rbp"},{X86_REG_RSI,3,"rsi"},{X86_REG_RDI,3,"rdi"},
        {X86_REG_R8,2,"r8"},{X86_REG_R9,2,"r9"},{X86_REG_R10,3,"r10"},{X86_REG_R11,3,"r11"},
        {X86_REG_R12,3,"r12"},{X86_REG_R13,3,"r13"},{X86_REG_R14,3,"r14"},{X86_REG_R15,3,"r15"}
    };
    return size>=5 && code[0]==0xc4 && code[4]<0xc0 && writeVexBaseMemory(code,size,3,insn,length,regs);
}
char *NAME_disp(char *out, int32_t n){return X86_writeDisplacement(out,n);}