#include <capstone/capstone.h>
extern bool X86_disasmIter32(csh,const uint8_t **,size_t *,uint64_t *,cs_insn *);
CAPSTONE_EXPORT bool cs_probe_iter(csh h,const uint8_t **b,size_t *n,uint64_t *a,cs_insn *i) { return X86_disasmIter32(h,b,n,a,i); }

extern bool X86_disasmIterText(csh,const uint8_t **,size_t *,uint64_t *,cs_insn *);
CAPSTONE_EXPORT bool cs_probe_att64(csh h,const uint8_t **b,size_t *n,uint64_t *a,cs_insn *i)
{ return X86_disasmIterText(h,b,n,a,i); }

CAPSTONE_EXPORT bool cs_probe_public_att_iter(csh h, const uint8_t **b, size_t *n, uint64_t *a, cs_insn *i)
{ return cs_disasm_iter(h,b,n,a,i); }
