#include "cs_priv.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Both lookup allocations happen inside cs_open, before the measured loop. */
static cs_malloc_t prior_malloc;
static cs_calloc_t prior_calloc;
static size_t rows, extra;
static unsigned allocated, zeroed;
static void *mapping, *regs;

static void *observed_malloc(size_t size)
{
    if (size != rows * sizeof(uint32_t)) return prior_malloc(size);
    ++allocated;
    return mapping = prior_malloc(size + extra * sizeof(uint32_t));
}

static void *observed_calloc(size_t n, size_t size)
{
    if (n != rows || size != sizeof(uint32_t)) return prior_calloc(n, size);
    ++zeroed;
    return regs = prior_calloc(n + extra, size);
}

extern cs_err __real_cs_open(cs_arch, cs_mode, csh *);
extern cs_insn *__real_cs_malloc(csh);

cs_err __wrap_cs_open(cs_arch arch, cs_mode mode, csh *out)
{
    const char *setting = getenv("CS_LOOKUP_ROWS");
    const char *padding = getenv("CS_LOOKUP_PADDING");
    if (!setting || !padding || arch != CS_ARCH_X86) abort();
    rows = (size_t)strtoul(setting, NULL, 10);
    extra = *padding == '8' ? 8 : 0;
    prior_malloc = cs_mem_malloc; prior_calloc = cs_mem_calloc;
    cs_mem_malloc = observed_malloc; cs_mem_calloc = observed_calloc;
    cs_err result = __real_cs_open(arch, mode, out);
    cs_mem_malloc = prior_malloc; cs_mem_calloc = prior_calloc;
    if (result != CS_ERR_OK) return result;
    cs_struct *handle = (cs_struct *)(uintptr_t)*out;
    if (allocated != 1 || zeroed != 1 || rows != handle->x86_insn_lut_max + 1u ||
        mapping != handle->x86_insn_lut || regs != handle->x86_insn_reg_lut) abort();
    return result;
}

cs_insn *__wrap_cs_malloc(csh handle)
{
    cs_insn *insn = __real_cs_malloc(handle);
    const char *trace = getenv("CS_LOOKUP_TRACE");
    if (insn && trace && *trace == '1')
        fprintf(stderr,"%zu %zu %" PRIuPTR " %" PRIuPTR " %" PRIuPTR " %" PRIuPTR " %" PRIuPTR "\n",
                rows,extra,(uintptr_t)handle,(uintptr_t)mapping,(uintptr_t)regs,
                (uintptr_t)insn,(uintptr_t)insn->detail);
    return insn;
}

