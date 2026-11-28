#include "Mapping.h"
#include "arch/ARM/ARMMapping.h"
extern void observe_group(unsigned, int, int);
extern void __real_ARM_add_cs_detail_0(MCInst *MI, int op_group, size_t op_num);
void __wrap_ARM_add_cs_detail_0(MCInst *MI, int op_group, size_t op_num)
{
    observe_group(0, (int)op_group, detail_is_set(MI));
    __real_ARM_add_cs_detail_0(MI, op_group, op_num);
}
extern void __real_ARM_add_cs_detail_1(MCInst *MI, int op_group, size_t op_num, uint64_t templ_arg_0);
void __wrap_ARM_add_cs_detail_1(MCInst *MI, int op_group, size_t op_num, uint64_t templ_arg_0)
{
    observe_group(1, (int)op_group, detail_is_set(MI));
    __real_ARM_add_cs_detail_1(MI, op_group, op_num, templ_arg_0);
}
extern void __real_ARM_add_cs_detail_2(MCInst *MI, int op_group, size_t op_num, uint64_t templ_arg_0, uint64_t templ_arg_1);
void __wrap_ARM_add_cs_detail_2(MCInst *MI, int op_group, size_t op_num, uint64_t templ_arg_0, uint64_t templ_arg_1)
{
    observe_group(2, (int)op_group, detail_is_set(MI));
    __real_ARM_add_cs_detail_2(MI, op_group, op_num, templ_arg_0, templ_arg_1);
}
