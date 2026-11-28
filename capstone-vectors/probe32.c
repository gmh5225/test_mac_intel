#define X86_decodeFixedRecord32 observed_fixed_32
#define X86_disasmIter32 observed_iter_32
#include "arch/X86/X86Vex32Output.c"
bool probe32(csh h, const uint8_t *p,size_t n,cs_insn *i,uint16_t *z) {return tryOutput32((cs_struct *)(uintptr_t)h,p,n,i,z);}
