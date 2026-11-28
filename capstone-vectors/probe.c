#include "arch/X86/X86DisassemblerDecoder.c"
__attribute__((visibility("default"))) bool study_address(MCInst *mc, InternalInstruction *insn, OperandType type, bool emit) { return translateRMMemoryImpl(mc,insn,type,emit); }
__attribute__((visibility("default"))) size_t study_size(unsigned which) { return which ? sizeof(InternalInstruction) : sizeof(MCInst); }

