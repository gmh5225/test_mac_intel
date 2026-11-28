#include "cs_disasm_internal.h"
/* Both declarations use the same calling convention as the released object. */
extern __typeof__(cs_decode_full_insn) __real_cs_decode_full_insn;
extern unsigned long long census_calls;
CS_PRESERVE_MOST bool __wrap_cs_decode_full_insn(cs_struct *h,const uint8_t *code,size_t size,cs_insn *out,uint16_t *n,cs_record_request request)
{
    ++census_calls;
    return __real_cs_decode_full_insn(h,code,size,out,n,request);
}

