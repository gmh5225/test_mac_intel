
#include <capstone/capstone.h>
CAPSTONE_EXPORT bool probe_public_iterator(csh h, const uint8_t **b, size_t *n, uint64_t *a, cs_insn *i)
{ return cs_disasm_iter(h,b,n,a,i); }
