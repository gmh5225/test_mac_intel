#include <capstone/capstone.h>
extern bool X86_disasmIter32(csh,const uint8_t **,size_t *,uint64_t *,cs_insn *);
CAPSTONE_EXPORT bool cs_probe_iter(csh h,const uint8_t **b,size_t *n,uint64_t *a,cs_insn *i) { return X86_disasmIter32(h,b,n,a,i); }

struct cs_struct;
static unsigned full_decodes;
extern bool __attribute__((preserve_most)) __real_cs_decode_full_insn(
    struct cs_struct *,const uint8_t *,size_t,cs_insn *,uint16_t *,bool);
bool __attribute__((preserve_most)) __wrap_cs_decode_full_insn(
    struct cs_struct *h,const uint8_t *b,size_t n,cs_insn *i,uint16_t *l,bool batch)
{ ++full_decodes; return __real_cs_decode_full_insn(h,b,n,i,l,batch); }
CAPSTONE_EXPORT unsigned cs_probe_full_decodes(void)
{ return full_decodes; }
extern bool X86_disasmIterText(csh,const uint8_t **,size_t *,uint64_t *,cs_insn *);
CAPSTONE_EXPORT bool cs_probe_att64(csh h,const uint8_t **b,size_t *n,uint64_t *a,cs_insn *i)
{ full_decodes=0; return X86_disasmIterText(h,b,n,a,i); }

#include "cs_priv.h"
#ifdef PROBE_LINKED_OPTIONS
extern cs_err __wrap_cs_option(csh, cs_opt_type, size_t);
#endif
CAPSTONE_EXPORT cs_err cs_probe_public_option(csh h, cs_opt_type t, size_t v)
{
#ifdef PROBE_LINKED_OPTIONS
    return __wrap_cs_option(h,t,v);
#else
    return cs_option(h,t,v);
#endif
}
CAPSTONE_EXPORT const void *cs_probe_decoder(csh h)
{ return (const void *)((cs_struct *)(uintptr_t)h)->disasm; }
