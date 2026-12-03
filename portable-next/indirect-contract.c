#include <capstone/capstone.h>
#include <stdio.h>
#include <stdint.h>

int main(void)
{
    const cs_mode modes[] = { CS_MODE_16, CS_MODE_32, CS_MODE_64 };
    unsigned mismatches = 0, wrong = 0, checked = 0;
    for (unsigned m = 0; m < 3; ++m) {
        csh h;
        if (cs_open(CS_ARCH_X86, modes[m], &h) != CS_ERR_OK ||
            cs_option(h, CS_OPT_DETAIL, CS_OPT_ON) != CS_ERR_OK)
            return 1;
        cs_insn *insn = cs_malloc(h);
        if (!insn) return 1;
        for (unsigned jump = 0; jump < 2; ++jump) {
            for (unsigned mod = 0; mod < 4; ++mod) {
                for (unsigned rm = 0; rm < 8; ++rm) {
                    uint8_t code[8] = { 0xff,
                        (uint8_t)((mod << 6) | (jump ? 0x20 : 0x10) | rm) };
                    const uint8_t *pos = code;
                    size_t left = sizeof(code);
                    uint64_t ip = 0x1000;
                    if (!cs_disasm_iter(h, &pos, &left, &ip, insn) ||
                        insn->id != (jump ? X86_INS_JMP : X86_INS_CALL) ||
                        insn->size < 2 || pos != code + insn->size ||
                        ip != UINT64_C(0x1000) + insn->size ||
                        left != sizeof(code) - insn->size)
                        return 2;
                    unsigned length = insn->size;
                    if (!cs_support(CS_SUPPORT_DIET)) {
                        const cs_x86 *x = &insn->detail->x86;
                        if (x->op_count != 1 || x->modrm != code[1] ||
                            x->encoding.modrm_offset != 1 ||
                            x->operands[0].size != (2u << m) ||
                            x->operands[0].type != (mod == 3 ? X86_OP_REG : X86_OP_MEM)) {
                            fprintf(stderr,"Unexpected indirect form %u/%02x\n", m, code[1]);return 3;
                        }
                        if (x->operands[0].access != CS_AC_READ) {
                            mismatches |= 1u << (m * 4 + jump * 2 + (mod == 3)); ++wrong;
                        } else if (mod == 3) {
                            cs_regs reads, writes;
                            uint8_t nr, nw;
                            if (cs_regs_access(h,insn,reads,&nr,writes,&nw) != CS_ERR_OK) return 4;
                            unsigned n = 0;
                            while (n < nr && reads[n] != x->operands[0].reg) ++n;
                            if (n == nr) return 5;
                        }
                    }
                    pos = code; left = length - 1; ip = 0x1000;
                    if (cs_disasm_iter(h,&pos,&left,&ip,insn) || pos != code ||
                        left != length-1 || ip != 0x1000) return 6;
                    ++checked;
                }
            }
        }
        cs_free(insn,1);cs_close(&h);
    }
    printf("%u %u %u\n",checked,mismatches,wrong);
    return 0;
}
