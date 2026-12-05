#include "cs_priv.h"
#include "cs_disasm_internal.h"
int measured_route(csh h, int force_generic)
{
#ifdef CAPSTONE_X86_PUBLIC_RECORD_SELECT
	cs_struct *handle = (cs_struct *)(uintptr_t)h;
	if (force_generic)
		handle->public_record = cs_decode_full_insn;
	if (handle->public_record == cs_decode_full_insn)
		return 0;
	if (handle->public_record == X86_decodePublic32)
		return 32;
	if (handle->public_record == X86_decodePublic64)
		return 64;
	return -1;
#else
	(void)h;
	(void)force_generic;
	return 0;
#endif
}
