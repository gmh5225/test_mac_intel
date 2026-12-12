#include "cs_priv.h"
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>

static unsigned reallocations;
static void *count_realloc(void *p, size_t n) {
    ++reallocations;
    return realloc(p,n);
}
int test_count(void) {return reallocations != 0;}
#ifdef X86_MIXED_PUBLIC_ITER_ROUTE
CAPSTONE_INTERNAL bool cs_disasm_iter_default(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);
_Static_assert(offsetof(cs_struct,public_iter)==248, "handle layout");
#endif
int test_select(csh ud) {
    cs_struct *h = (cs_struct *)(uintptr_t)ud;
    const char *mode = getenv("READER_CONTROL");
    if (!mode || (h->arch!=CS_ARCH_PPC && h->arch!=CS_ARCH_AARCH64)) return 1;
    if (mode[0]=='1') {
#ifdef X86_MIXED_PUBLIC_ITER_ROUTE
        if (!h->public_iter || h->public_iter==cs_disasm_iter_default) return 2;
        h->public_iter=cs_disasm_iter_default;
#endif
    }
    if (mode[1]=='1') {
        cs_opt_mem memory={malloc,calloc,count_realloc,free,vsnprintf};
        if(cs_option(0,CS_OPT_MEM,(size_t)&memory)!=CS_ERR_OK) return 3;
    }
    return 0;
}
