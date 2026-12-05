#include <capstone/capstone.h>
struct cs_struct;
extern bool __real_X86_tryAttScalarOutput(struct cs_struct *,const uint8_t *,size_t,cs_insn *,uint16_t *);
static uint64_t calls,hits;
bool __wrap_X86_tryAttScalarOutput(struct cs_struct *h,const uint8_t *p,size_t n,cs_insn *s,uint16_t *len)
{
    ++calls;
    bool ok=__real_X86_tryAttScalarOutput(h,p,n,s,len);
    hits+=ok;
    return ok;
}
extern bool __real_X86_tryAttVexOutput(struct cs_struct *,const uint8_t *,size_t,cs_insn *,uint16_t *);
static uint64_t vector_calls,vector_hits;
bool __wrap_X86_tryAttVexOutput(struct cs_struct *h,const uint8_t *p,size_t n,cs_insn *s,uint16_t *len)
{
    ++vector_calls;
    bool ok=__real_X86_tryAttVexOutput(h,p,n,s,len);
    vector_hits+=ok;
    return ok;
}
uint64_t att_test_count(unsigned slot)
{
    switch(slot){case 0:return calls+vector_calls;case 1:return hits+vector_hits;case 2:return vector_calls;default:return vector_hits;}
}

extern bool X86_disasmIterText(csh,const uint8_t **,size_t *,uint64_t *,cs_insn *);
bool att_private_iter(csh h,const uint8_t **p,size_t *size,uint64_t *addr,cs_insn *out)
{
    return X86_disasmIterText(h,p,size,addr,out);
}
