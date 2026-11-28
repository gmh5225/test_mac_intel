#define X86_decodeFixedRecord64 observed_fixed_64
#define X86_disasmIterText observed_iter_64
#include "arch/X86/X86Sse64Output.c"
bool probe64(csh h, const uint8_t *p,size_t n,cs_insn *i,uint16_t *z) {return tryOutput64((cs_struct *)(uintptr_t)h,p,n,i,z);}
