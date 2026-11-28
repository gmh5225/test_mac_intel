#include "Mapping.h"
#include "arch/RISCV/RISCVMapping.h"
#include <inttypes.h>
#include <stdio.h>
static uint64_t requested, unused;
#ifdef TRACE_FIXED
#define REAL __real_RISCV_record_operand_detail
#define WRAP __wrap_RISCV_record_operand_detail
#else
#define REAL __real_RISCV_add_cs_detail_0
#define WRAP __wrap_RISCV_add_cs_detail_0
#endif
extern void REAL(MCInst *, riscv_op_group, unsigned);
void WRAP(MCInst *mi, riscv_op_group group, unsigned op)
{
    if (detail_is_set(mi)) ++requested;
    else ++unused;
    REAL(mi,group,op);
}
__attribute__((destructor)) static void report_calls(void)
{
    fprintf(stderr,"%" PRIu64 " %" PRIu64 "\n",requested,unused);
}
