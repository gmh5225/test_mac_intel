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

CAPSTONE_EXPORT bool cs_probe_amd64(csh h,const uint8_t **b,size_t *n,uint64_t *a,cs_insn *i)
{ return X86_disasmIterText(h,b,n,a,i); }

extern bool X86_disasmOneText(csh h,const uint8_t *b,size_t n,uint64_t a,cs_insn *i) __attribute__((weak));
CAPSTONE_EXPORT bool cs_probe_one_text(csh h,const uint8_t **b,size_t *n,uint64_t *a,cs_insn *i)
{
    if (!X86_disasmOneText || !*n)
        return X86_disasmIterText(h,b,n,a,i);
    if (!X86_disasmOneText(h,*b,*n,*a,i))
        return false;
    *b+=i->size;
    *n-=i->size;
    *a+=i->size;
    return true;
}
