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
uint64_t att_test_count(unsigned successful){return successful ? hits : calls;}

