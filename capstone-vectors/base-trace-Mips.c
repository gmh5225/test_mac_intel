#include "Mapping.h"
#include "arch/Mips/MipsMapping.h"
extern void observe_group(unsigned, int, int);
extern void __real_Mips_add_cs_detail_0(MCInst *MI, mips_op_group op_group, size_t op_num);
void __wrap_Mips_add_cs_detail_0(MCInst *MI, mips_op_group op_group, size_t op_num)
{
    observe_group(7, (int)op_group, (detail_is_set(MI) && map_fill_detail_ops(MI)));
    __real_Mips_add_cs_detail_0(MI, op_group, op_num);
}
