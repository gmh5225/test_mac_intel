static unsigned observed_plan;
#define OBSERVE_FIXED_PLAN(value) (observed_plan = (value))
#define X86_decodeFixedRecord64 observed_fixed_64
#define X86_disasmIterText observed_iter_64
#include "arch/X86/X86Sse64Output.c"
bool probe64(csh h, const uint8_t *p,size_t n,cs_insn *i,uint16_t *z, unsigned *kind) {observed_plan = ~0u; bool ok=tryOutput64((cs_struct *)(uintptr_t)h,p,n,i,z); *kind=observed_plan==~0u?3:!observed_plan?0:observed_plan==X86_PLAN_VECTOR?2:1; return ok;}
