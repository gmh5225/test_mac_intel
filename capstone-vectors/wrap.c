#include "cs_disasm_internal.h"

extern __typeof__(cs_decode_full_insn) __real_cs_decode_full_insn;
void observe_full_record(const uint8_t *, size_t, const cs_insn *, bool, uint16_t);

CS_PRESERVE_MOST bool __wrap_cs_decode_full_insn(cs_struct *handle, const uint8_t *code,
    size_t length, cs_insn *insn, uint16_t *size, cs_record_request request)
{
    bool decoded = __real_cs_decode_full_insn(handle, code, length, insn, size, request);
    observe_full_record(code, length, insn, decoded, decoded ? *size : 0);
    return decoded;
}

