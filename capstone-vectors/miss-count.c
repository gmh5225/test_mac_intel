#include "arch/X86/X86OutputOptions.h"
#include <inttypes.h>
#include <stdio.h>
static uint64_t misses;
CS_PRESERVE_MOST bool __real_X86_decodeOutputMiss32(cs_struct *, const uint8_t *, size_t, cs_insn *, uint16_t *, bool);
CS_PRESERVE_MOST bool __wrap_X86_decodeOutputMiss32(cs_struct *h, const uint8_t *p, size_t n, cs_insn *out, uint16_t *length, bool batch)
{
    ++misses;
    return __real_X86_decodeOutputMiss32(h, p, n, out, length, batch);
}
__attribute__((destructor)) static void report(void)
{
    fprintf(stderr, "%" PRIu64 "\n", misses);
}

