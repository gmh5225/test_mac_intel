#include "arch/Mips/MipsMapping.c"

int main(void)
{
    const unsigned opcodes[] = { Mips_ADD, Mips_LW, Mips_SW };
    MCInst inst;
    cs_struct handle = { 0 };
    cs_insn pub = { 0 };
    unsigned trials = 0, changes = 0;
    handle.mode = CS_MODE_MIPS32;
    for (unsigned k = 0; k < sizeof(opcodes) / sizeof(opcodes[0]); ++k) {
        for (int src = -1; src < 4; ++src) {
            for (unsigned dst = 0; dst < 4; ++dst) {
                MCOperandInfo ops[4] = { 0 };
                MCInstrDesc desc = { 0 };
                MCInst_Init(&inst, CS_ARCH_MIPS);
                inst.flat_insn = &pub;
                inst.csh = &handle;
                if (src >= 0)
                    ops[src].Constraints = CONSTRAINT_MCOI_TIED_TO(dst);
                desc.NumOperands = 4;
                desc.OpInfo = ops;
                MCInst_handleWriteback(&inst, &desc, 1);
                inst.Opcode = opcodes[k];
                for (unsigned i = 0; i < 3; ++i) {
                    const cs_ac_type original = map_get_op_access(&inst, i);
                    const cs_ac_type declared = (cs_ac_type)map_indexed_operand(&inst, i)->access;
                    if (Mips_map_op_access(&inst, i) != original)
                        return 1;
                    ++trials;
                    changes += original != declared;
                }
            }
        }
    }
    printf("%u %u\n", trials, changes);
    return 0;
}

