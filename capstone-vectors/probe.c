#include "arch/X86/X86DisassemblerDecoder.c"
__attribute__((visibility("default"))) int study_read_modrm(InternalInstruction *s, bool record) { return readModRMImpl(s, record); }
