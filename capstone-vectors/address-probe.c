#define X86_decodeOutputMiss32 observed_memory32
#define X86_decodeRegisterFallback32 observed_end32
#include "arch/X86/X86MemoryFallback32.c"

CAPSTONE_INTERNAL CS_PRESERVE_MOST bool
observed_end32(cs_struct *handle, const uint8_t *code, size_t size,
               cs_insn *insn, uint16_t *length, bool batch)
{
	(void)handle; (void)code; (void)size; (void)insn; (void)length; (void)batch;
	return false;
}
bool observed_plain(csh h, bool wide, const uint8_t *code, size_t size,
		    cs_insn *insn, uint16_t *length)
{
	if (wide || !size)
		return false;
	const uint8_t bit = code[0];
	if (bit != 0xa1) {
		if (size < 2 || (bit != 0x26 && bit != 0x2e && bit != 0x36 &&
		    bit != 0x3e && bit != 0x64 && bit != 0x65))
			return false;
		if (code[1] != 0xa1 && code[1] != 0x8b && code[1] != 0x2b)
			return false;
	}
	return observed_memory32((cs_struct *)(uintptr_t)h, code, size, insn, length, false);
}

