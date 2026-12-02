#include "Mapping.h"
#include "MCInstrDesc.h"
#include "arch/RISCV/RISCVMapping.h"
#define GET_INSTRINFO_ENUM
#include "arch/RISCV/RISCVGenInstrInfo.inc"
#include <stdio.h>

static void setup(MCInst *mi, cs_struct *handle, cs_insn *insn, cs_detail *detail)
{
    MCInst_Init(mi, CS_ARCH_RISCV);
    mi->csh = handle;
    mi->flat_insn = insn;
    insn->detail = detail;
    mi->Opcode = RISCV_ADDI;
    MCOperand_CreateReg0(mi, RISCV_REG_X2);
    MCOperand_CreateReg0(mi, RISCV_REG_X3);
    MCOperand_CreateImm0(mi, 0x17);
}

int main(void)
{
    cs_struct handle = { 0 };
    handle.detail_opt = CS_OPT_ON;
    cs_insn insn = { 0 };
    cs_detail detail = { 0 };
    MCInst inst;
    setup(&inst, &handle, &insn, &detail);
    cs_ac_type declared[3];
    for (unsigned op = 0; op < 3; ++op) {
        RISCV_add_cs_detail_0(&inst, RISCV_OP_GROUP_Operand, op);
        declared[op] = detail.riscv.operands[op].access;
    }
    unsigned tested = 0, matches = 0;
    for (int first = -1; first < MAX_MC_OPS; ++first) {
        for (int second = -1; second < MAX_MC_OPS; ++second) {
            for (unsigned target = 0; target < 16; ++target) {
                MCOperandInfo ops[MAX_MC_OPS] = { 0 };
                MCInstrDesc desc = { 0 };
                setup(&inst, &handle, &insn, &detail);
                detail.riscv.op_count = 0;
                if (first >= 0) ops[first].Constraints = CONSTRAINT_MCOI_TIED_TO(target);
                if (second >= 0) ops[second].Constraints = CONSTRAINT_MCOI_TIED_TO(15-target);
                desc.OpInfo = ops;
                desc.NumOperands = MAX_MC_OPS;
                inst.Opcode = 0; /* The synthetic descriptor table has one entry. */
                MCInst_handleWriteback(&inst, &desc, 1);
                inst.Opcode = RISCV_ADDI;
                for (unsigned op = 0; op < 3; ++op) {
                    const bool tied = MCInst_opIsTied(&inst, op) || MCInst_opIsTying(&inst, op);
                    unsigned expected = declared[op];
#ifndef CAPSTONE_DIET
                    if (tied) expected |= expected == CS_AC_READ ? CS_AC_WRITE : CS_AC_READ;
#endif
                    RISCV_add_cs_detail_0(&inst, RISCV_OP_GROUP_Operand, op);
                    if (detail.riscv.operands[op].access != expected) {
                        fprintf(stderr, "RISC-V access difference at %d %d %u op %u\n", first, second, target, op);
                        return 3;
                    }
                    ++tested;
                    matches += tied;
                }
            }
        }
    }
    printf("%u %u\n", tested, matches);
    return 0;
}

