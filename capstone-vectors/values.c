/* Check the register and immediate writers against the uncompressed TableGen
 * map, not the indexed view that the writers use. Exercise valid MCInst state. */
#include "cs_simple_types.h"
#include "Mapping.h"
#include "arch/PowerPC/PPCMapping.h"
#include <stdio.h>
static const map_insn_ops orig[] = {
#include "arch/PowerPC/PPCGenCSMappingInsnOp.inc"
};
static int one(cs_struct *state, unsigned opcode, unsigned i, unsigned ties,
               unsigned fill, unsigned active, unsigned diet)
{
    MCInst mi;
    cs_insn insn = {0};
    cs_detail detail;
    memset(&detail, fill ? 0x5a : 0, sizeof(detail));
    detail.ppc.op_count = fill;
    detail.writeback = false;
    MCInst_InitStorage(&mi, CS_ARCH_PPC, !fill);
    mi.csh = state;
    mi.flat_insn = &insn;
    insn.detail = active == 2 ? NULL : &detail;
    mi.Opcode = opcode;
    const unsigned j = (i + 1) % MAX_NO_INSN_MAP_OPS;
    const unsigned k = MAX_MC_OPS - 1;
    switch (ties) {
    case 1: MCInst_recordTiedOperand(&mi, i, j); break;
    case 2: MCInst_recordTiedOperand(&mi, k, i); break;
    case 3: MCInst_recordTiedOperand(&mi, k, j); break;
    case 4: MCInst_recordTiedOperand(&mi, k, i);
            MCInst_recordTiedOperand(&mi, i, j); break;
    case 5: MCInst_recordTiedOperand(&mi, k, i);
            MCInst_recordTiedOperand(&mi, k, j); break;
    }
    const mapping_op *src = &orig[opcode].ops[i];
    const bool reg = src->type == CS_OP_REG;
    cs_detail expected;
    memcpy(&expected, &detail, sizeof(detail));
    const int64_t imm = -INT64_C(0x12345678abcdef0) + opcode + i;
    if (active == 1) {
        cs_ppc_op *op = &expected.ppc.operands[expected.ppc.op_count++];
        op->type = reg ? PPC_OP_REG : PPC_OP_IMM;
        if (reg) op->reg = PPC_REG_R31;
        else op->imm = imm;
        const bool tied = ties == 1 || ties == 2 || ties == 4;
        op->access = diet ? CS_AC_INVALID :
                 tied ? (CS_AC_READ | CS_AC_WRITE) : src->access;
    }
    if (reg) PPC_set_detail_op_reg(&mi, i, PPC_REG_R31);
    else PPC_set_detail_op_imm(&mi, i, imm);
    if (memcmp(&expected, &detail, sizeof(detail)) ||
        insn.detail != (active == 2 ? NULL : &detail)) {
        fprintf(stderr, "detail mismatch: opcode=%u operand=%u ties=%u fill=%u active=%u diet=%u\n",
                opcode, i, ties, fill, active, diet);
        return 1;
    }
    return 0;
}
int main(void)
{
    unsigned n = 0, reg = 0, imm = 0;
    const unsigned diet = cs_support(CS_SUPPORT_DIET);
    for (unsigned be = 0; be < 2; ++be) {
        csh h = 0;
        if (cs_open(CS_ARCH_PPC, CS_MODE_64 | (be ? CS_MODE_BIG_ENDIAN : CS_MODE_LITTLE_ENDIAN), &h)) return 2;
        for (unsigned active = 0; active < 3; ++active) {
            if (cs_option(h, CS_OPT_DETAIL, active ? CS_OPT_ON : CS_OPT_OFF)) return 3;
            for (unsigned code = 0; code < (sizeof(orig) / sizeof(orig[0])); ++code)
                for (unsigned i = 0; i < MAX_NO_INSN_MAP_OPS; ++i) {
                    unsigned type = orig[code].ops[i].type;
                    if (type != CS_OP_REG && type != CS_OP_IMM) continue;
                    if (!be && !active) {
                        reg += type == CS_OP_REG;
                        imm += type == CS_OP_IMM;
                    }
                    for (unsigned ties = 0; ties < 6; ++ties)
                        for (unsigned fill = 0; fill <= 3; fill += 3) {
                            if (one((cs_struct *)(uintptr_t)h, code, i, ties, fill, active, diet)) return 1;
                            ++n;
                        }
                }
        }
        if (cs_close(&h)) return 4;
    }
    printf("%u %u %u %u %u\n", (unsigned)(sizeof(orig) / sizeof(orig[0])), reg, imm, n, diet);
    return (sizeof(orig) / sizeof(orig[0])) != 3025 || reg != 4683 || imm != 529 || n != 375264;
}
