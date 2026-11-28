#include "arch/X86/X86OutputOptions.h"
extern unsigned long long misses_by_prefix[256];
extern CS_PRESERVE_MOST bool __real_X86_decodeOutputMiss64(cs_struct *,const uint8_t *,size_t,cs_insn *,uint16_t *,bool);
CS_PRESERVE_MOST bool __wrap_X86_decodeOutputMiss64(cs_struct *h,const uint8_t *bytes,size_t n,cs_insn *out,uint16_t *len,bool batch)
{
    if (n) ++misses_by_prefix[bytes[0]];
    return __real_X86_decodeOutputMiss64(h,bytes,n,out,len,batch);
}
