/* Benchmark control for the mixed static library's public record call. */
#include <stdlib.h>
#include "cs_disasm_internal.h"

CAPSTONE_INTERNAL bool X86_decodeFixedRecord32(cs_struct *, const uint8_t *,
                                               size_t, cs_insn *, uint16_t *);
CAPSTONE_INTERNAL bool X86_decodeFixedRecord64(cs_struct *, const uint8_t *,
                                               size_t, cs_insn *, uint16_t *);
static bool fixed_records;

__attribute__((constructor)) static void select_records(void)
{
    const char *value = getenv("CAPSTONE_BENCH_FIXED_RECORD");
    fixed_records = value && value[0] == '1';
}

__attribute__((section(".cs_x86_public_output_text")))
CS_PRESERVE_MOST bool X86_measurePublicRecord(cs_struct *handle, const uint8_t *code, size_t size,
                                              cs_insn *insn, uint16_t *length, bool batch)
{
    if (handle->arch == CS_ARCH_X86 && fixed_records && !batch &&
        !handle->skipdata && !handle->no_text) {
        if (handle->mode == CS_MODE_32)
            return X86_decodeFixedRecord32(handle, code, size, insn, length);
        if (handle->mode == CS_MODE_64)
            return X86_decodeFixedRecord64(handle, code, size, insn, length);
    }
    return cs_decode_full_insn(handle, code, size, insn, length, batch);
}
