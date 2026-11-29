static unsigned observed_plan;
#define OBSERVE_FIXED_PLAN(value) (observed_plan = (value))
#define X86_decodeFixedRecord32 observed_fixed_32
#define X86_disasmIter32 observed_iter_32
#include "arch/X86/X86Vex32Output.c"
bool probe32(csh h, const uint8_t *p,size_t n,cs_insn *i,uint16_t *z, unsigned *kind) {observed_plan = ~0u; bool ok=tryOutput32((cs_struct *)(uintptr_t)h,p,n,i,z); *kind=observed_plan==~0u?3:!observed_plan?0:observed_plan==X86_PLAN_VECTOR?2:1; return ok;}
