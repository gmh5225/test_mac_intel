#include "Mapping.h"
#include "arch/RISCV/RISCVMapping.h"
extern void observe_group(unsigned, int, int);
extern void __real_RISCV_add_cs_detail_0(MCInst *MI, riscv_op_group opgroup, unsigned OpNum);
void __wrap_RISCV_add_cs_detail_0(MCInst *MI, riscv_op_group opgroup, unsigned OpNum)
{
    observe_group(10, (int)opgroup, detail_is_set(MI));
    __real_RISCV_add_cs_detail_0(MI, opgroup, OpNum);
}
