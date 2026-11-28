#include "arch/X86/X86Mapping.h"

void inspect_pair(unsigned id, unsigned options, unsigned result[5])
{
    x86_reg left = X86_REG_FS, right = X86_REG_GS;
    enum cs_ac_type al = CS_AC_WRITE, ar = CS_AC_READ;
    x86_reg *other = options & 1 ? &left : &right;
    enum cs_ac_type *first = options & 2 ? NULL : &al;
    enum cs_ac_type *second = options & 4 ? NULL : options & 8 ? &al : &ar;
    result[0] = options & 16
        ? X86_insn_reg_att2(id, &left, first, other, second)
        : X86_insn_reg_intel2(id, &left, first, other, second);
    result[1] = left;
    result[2] = right;
    result[3] = al;
    result[4] = ar;
}
