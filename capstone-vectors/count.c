#include "cs_disasm_internal.h"
#include <inttypes.h>
#include <stdio.h>

static uint64_t calls;
extern __typeof__(cs_decode_full_insn) __real_cs_decode_full_insn;

CS_PRESERVE_MOST bool __wrap_cs_decode_full_insn(cs_struct *handle,
    const uint8_t *code, size_t length, cs_insn *insn, uint16_t *size,
    cs_record_request request)
{
    ++calls;
    return __real_cs_decode_full_insn(handle, code, length, insn, size, request);
}
__attribute__((destructor)) static void report(void)
{
    fprintf(stderr, "full_record_calls=%" PRIu64 "\n", calls);
}

