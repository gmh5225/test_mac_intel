#include "Mapping.h"
#include "arch/Mips/MipsMapping.h"
#include <inttypes.h>
#include <stdio.h>
static uint64_t requested, unused;
#ifdef TRACE_FIXED
#define REAL __real_Mips_recordOperandDetail
#define WRAP __wrap_Mips_recordOperandDetail
#else
#define REAL __real_Mips_add_cs_detail_0
#define WRAP __wrap_Mips_add_cs_detail_0
#endif
extern void REAL(MCInst *, mips_op_group, size_t);
void WRAP(MCInst *mi, mips_op_group group, size_t op)
{
    if ((detail_is_set(mi) && map_fill_detail_ops(mi))) ++requested;
    else ++unused;
    REAL(mi,group,op);
}
__attribute__((destructor)) static void report_calls(void)
{
    fprintf(stderr,"%" PRIu64 " %" PRIu64 "\n",requested,unused);
}
