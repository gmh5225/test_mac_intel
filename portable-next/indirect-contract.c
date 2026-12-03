#include <capstone/capstone.h>
#include <stdio.h>

int main(void)
{
    static const x86_reg regs[] = { X86_REG_EAX, X86_REG_ECX, X86_REG_EDX,
        X86_REG_EBX, X86_REG_ESP, X86_REG_EBP, X86_REG_ESI, X86_REG_EDI };
    csh handle;
    if (cs_open(CS_ARCH_X86, CS_MODE_32, &handle) != CS_ERR_OK ||
        cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON) != CS_ERR_OK)
        return 1;
    cs_insn *insn = cs_malloc(handle);
    if (!insn)
        return 2;
    for (unsigned jump = 0; jump < 2; ++jump) {
        for (unsigned reg = 0; reg < 8; ++reg) {
            const uint8_t code[] = {0xff, (uint8_t)((jump ? 0xe0 : 0xd0) | reg)};
            for (size_t size = 0; size <= sizeof(code); ++size) {
                const uint8_t *cursor = code;
                uint64_t ip = 0x1000;
                size_t left = size;
                bool decoded = cs_disasm_iter(handle, &cursor, &left, &ip, insn);
                if (decoded != (size == sizeof(code)) || left != (decoded ? 0 : size) ||
                    cursor != code + (decoded ? size : 0) || ip != 0x1000 + (decoded ? size : 0))
                    return 3;
                if (!decoded)
                    continue;
                if (insn->id != (jump ? X86_INS_JMP : X86_INS_CALL) || insn->size != 2)
                    return 4;
                if (cs_support(CS_SUPPORT_DIET))
                    continue;
                const cs_x86 *x = &insn->detail->x86;
                if (x->encoding.modrm_offset != 1 || x->modrm != code[1] ||
                    x->addr_size != 4 || x->op_count != 1 ||
                    x->operands[0].type != X86_OP_REG || x->operands[0].reg != regs[reg] ||
                    x->operands[0].size != 4 || x->operands[0].access != CS_AC_READ) {
                    fprintf(stderr, "Unexpected indirect target for ModR/M %02x\n", code[1]);
                    return 5;
                }
            }
        }
    }
    cs_free(insn, 1);
    cs_close(&handle);
    return 0;
}
