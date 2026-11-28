#include "Mapping.h"
#include "arch/Mips/MipsMapping.h"
extern void observe_group(unsigned, int, int);
extern void __real_Mips_recordOperandDetail(MCInst *MI, mips_op_group op_group, size_t op_num);
void __wrap_Mips_recordOperandDetail(MCInst *MI, mips_op_group op_group, size_t op_num)
{
    observe_group(7, (int)op_group, (detail_is_set(MI) && map_fill_detail_ops(MI)));
    __real_Mips_recordOperandDetail(MI, op_group, op_num);
}
