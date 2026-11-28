#include "Mapping.h"
#include "arch/PowerPC/PPCMapping.h"
extern void observe_group(unsigned, int, int);
extern void __real_PPC_recordOperandDetail(MCInst *MI, ppc_op_group op_group, unsigned OpNo);
void __wrap_PPC_recordOperandDetail(MCInst *MI, ppc_op_group op_group, unsigned OpNo)
{
    observe_group(8, (int)op_group, (detail_is_set(MI) && map_fill_detail_ops(MI)));
    __real_PPC_recordOperandDetail(MI, op_group, OpNo);
}
extern void __real_PPC_recordPredicateDetail(MCInst *MI, ppc_op_group op_group, unsigned OpNo, const char *Modifier);
void __wrap_PPC_recordPredicateDetail(MCInst *MI, ppc_op_group op_group, unsigned OpNo, const char *Modifier)
{
    observe_group(9, (int)op_group, (detail_is_set(MI) && map_fill_detail_ops(MI)));
    __real_PPC_recordPredicateDetail(MI, op_group, OpNo, Modifier);
}
