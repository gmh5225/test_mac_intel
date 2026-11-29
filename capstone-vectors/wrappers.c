#include "arch/X86/X86OutputOptions.h"
extern uint64_t count_secondary;
#define COUNT_FALLBACK(bits) \
CS_PRESERVE_MOST bool __real_X86_decodeOutputMiss##bits(cs_struct *, const uint8_t *, size_t, cs_insn *, uint16_t *, bool); \
CS_PRESERVE_MOST bool __wrap_X86_decodeOutputMiss##bits(cs_struct *h, const uint8_t *p, size_t n, cs_insn *out, uint16_t *len, bool batch) { \
    ++count_secondary;return __real_X86_decodeOutputMiss##bits(h,p,n,out,len,batch); \
}
COUNT_FALLBACK(32)
COUNT_FALLBACK(64)

