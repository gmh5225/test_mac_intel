#include "cs_priv.h"
#include <stdio.h>
#include <stdlib.h>

/* This hook belongs only to the measurement executable. Both labels execute
 * the same initialization, with one cache-byte store before the timed loop. */
extern cs_insn *__real_cs_malloc(csh);
cs_insn *__wrap_cs_malloc(csh ud)
{
    cs_struct *handle = (cs_struct *)(uintptr_t)ud;
    const char *selection = getenv("CAPSTONE_MEASURE_ROUTE");
    unsigned original=0, current=0;
#ifdef CS_X86_ITERATOR_ROUTES
    original = current = handle->iter_route;
    if (selection && *selection=='0' && (original==CS_ITER_X86_TEXT32 || original==CS_ITER_X86_TEXT64))
        current=CS_ITER_GENERIC;
    handle->iter_route=(uint8_t)current;
#else
    (void)selection;
#endif
    if (getenv("CAPSTONE_MEASURE_TRACE"))
        fprintf(stderr,"%u %u %u %u %u\n",(unsigned)handle->arch,
                (unsigned)handle->mode,handle->no_text,original,current);
    return __real_cs_malloc(ud);
}
