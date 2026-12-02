#include "Mapping.h"
#include "MCInstrDesc.h"
#include <stdio.h>

int main(void)
{
    unsigned long checks = 0, tied_checks = 0;
    for (int source = -1; source < MAX_MC_OPS; ++source) {
        for (int second = -1; second < MAX_MC_OPS; ++second) {
            for (int target = 0; target < 16; ++target) {
                MCOperandInfo operands[MAX_MC_OPS] = { 0 };
                MCInstrDesc descriptor = { 0 };
                cs_insn insn = { 0 };
                cs_detail detail = { 0 };
                MCInst inst;
                MCInst_Init(&inst, CS_ARCH_ARM);
                insn.detail = &detail;
                inst.flat_insn = &insn;
                if (source >= 0) operands[source].Constraints = CONSTRAINT_MCOI_TIED_TO(target);
                if (second >= 0) operands[second].Constraints = CONSTRAINT_MCOI_TIED_TO(15-target);
                descriptor.NumOperands = MAX_MC_OPS;
                descriptor.OpInfo = operands;
                MCInst_handleWriteback(&inst, &descriptor, 1);
                if (detail.writeback != (source >= 0 || second >= 0))
                    return 2;
                for (unsigned op = 0; op < MAX_NO_INSN_MAP_OPS; ++op) {
                    const bool tied = MCInst_opIsTied(&inst, op) || MCInst_opIsTying(&inst, op);
                    for (unsigned access = 0; access < 4; ++access) {
                        const cs_ac_type expected = tied ? access | (access == CS_AC_READ ? CS_AC_WRITE : CS_AC_READ) : access;
                        if (expected != mapping_operand_access(&inst, op, (cs_ac_type)access)) {
                            fprintf(stderr, "access difference at %d %d %d, operand %u, access %u\n",
                                    source, second, target, op, access);
                            return 3;
                        }
                        ++checks;
                        tied_checks += tied;
                    }
                }
            }
        }
    }
    printf("%lu %lu\n", checks, tied_checks);
    return 0;
}
