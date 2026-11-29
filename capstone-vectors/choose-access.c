#include "cs_priv.h"
#include "arch/X86/X86Mapping.h"
#include <stdlib.h>
#include <stdio.h>
extern void observed_vector_access(const cs_insn *, cs_regs, uint8_t *, cs_regs, uint8_t *);
extern cs_insn *__real_cs_malloc(csh);
cs_insn *__wrap_cs_malloc(csh h)
{
    cs_struct *handle = (cs_struct *)(uintptr_t)h;
    const char *pick = getenv("CAPSTONE_MEASURE_ACCESS");
    if (handle->arch != CS_ARCH_X86 || handle->reg_access != X86_reg_access) abort();
    handle->reg_access = pick && *pick == '1' ? observed_vector_access : X86_reg_access;
    if (getenv("CAPSTONE_TRACE_ACCESS"))
        fprintf(stderr, "%d\n", handle->reg_access == observed_vector_access);
    return __real_cs_malloc(h);
}
