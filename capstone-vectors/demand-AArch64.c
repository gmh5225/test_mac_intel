#include "Mapping.h"
#include "arch/AArch64/AArch64Mapping.h"
extern void observe_group(unsigned, int, int);
extern void __real_AArch64_add_cs_detail_0(MCInst *MI, aarch64_op_group op_group, unsigned OpNum);
void __wrap_AArch64_add_cs_detail_0(MCInst *MI, aarch64_op_group op_group, unsigned OpNum)
{
    observe_group(3, (int)op_group, detail_is_set(MI));
    __real_AArch64_add_cs_detail_0(MI, op_group, OpNum);
}
extern void __real_AArch64_add_cs_detail_1(MCInst *MI, aarch64_op_group op_group, unsigned OpNum, uint64_t temp_arg_0);
void __wrap_AArch64_add_cs_detail_1(MCInst *MI, aarch64_op_group op_group, unsigned OpNum, uint64_t temp_arg_0)
{
    observe_group(4, (int)op_group, detail_is_set(MI));
    __real_AArch64_add_cs_detail_1(MI, op_group, OpNum, temp_arg_0);
}
extern void __real_AArch64_add_cs_detail_2(MCInst *MI, aarch64_op_group op_group, unsigned OpNum, uint64_t temp_arg_0, uint64_t temp_arg_1);
void __wrap_AArch64_add_cs_detail_2(MCInst *MI, aarch64_op_group op_group, unsigned OpNum, uint64_t temp_arg_0, uint64_t temp_arg_1)
{
    observe_group(5, (int)op_group, detail_is_set(MI));
    __real_AArch64_add_cs_detail_2(MI, op_group, OpNum, temp_arg_0, temp_arg_1);
}
extern void __real_AArch64_add_cs_detail_4(MCInst *MI, aarch64_op_group op_group, unsigned OpNum, uint64_t temp_arg_0, uint64_t temp_arg_1, uint64_t temp_arg_2, uint64_t temp_arg_3);
void __wrap_AArch64_add_cs_detail_4(MCInst *MI, aarch64_op_group op_group, unsigned OpNum, uint64_t temp_arg_0, uint64_t temp_arg_1, uint64_t temp_arg_2, uint64_t temp_arg_3)
{
    observe_group(6, (int)op_group, detail_is_set(MI));
    __real_AArch64_add_cs_detail_4(MI, op_group, OpNum, temp_arg_0, temp_arg_1, temp_arg_2, temp_arg_3);
}
