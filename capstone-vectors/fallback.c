#include "cs_disasm_internal.h"

unsigned full_decoder_calls;

CS_PRESERVE_MOST bool __real_cs_decode_full_insn(
	cs_struct *, const uint8_t *, size_t, cs_insn *, uint16_t *, cs_record_request);

CS_PRESERVE_MOST bool __wrap_cs_decode_full_insn(
	cs_struct *handle, const uint8_t *code, size_t size, cs_insn *insn,
	uint16_t *length, cs_record_request request)
{
	++full_decoder_calls;
	return __real_cs_decode_full_insn(handle, code, size, insn, length, request);
}
