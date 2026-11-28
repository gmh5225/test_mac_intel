#define X86_decodeOutputMiss64 observed_miss64
#define cs_decode_full_insn observed_end
#define cs_decode_full_insn_body observed_end_body
#include "arch/X86/X86VectorFallback64.c"

CAPSTONE_INTERNAL CS_PRESERVE_MOST bool
observed_end(cs_struct *handle, const uint8_t *code, size_t size, cs_insn *insn,
	     uint16_t *insn_size, cs_record_request request)
{
	(void)handle; (void)code; (void)size; (void)insn; (void)insn_size; (void)request;
	return false;
}
#if defined(CAPSTONE_X86_DEDICATED_OUTPUT) && defined(__clang__) && defined(__x86_64__)
CAPSTONE_INTERNAL CS_PRESERVE_MOST bool
observed_end_body(cs_struct *handle, const uint8_t *code, size_t size,
		  cs_insn *insn, uint16_t *insn_size, bool batch)
{
	return observed_end(handle, code, size, insn, insn_size, batch);
}
#endif
bool observed_plain(csh handle, bool wide, const uint8_t *code, size_t size,
		    cs_insn *insn, uint16_t *length)
{
	if (!wide || size < 2 || code[0] != 0x66 ||
	    (code[1] != 0x66 && code[1] != 0x2e))
		return false;
	return observed_miss64((cs_struct *)(uintptr_t)handle, code, size, insn, length, false);
}

