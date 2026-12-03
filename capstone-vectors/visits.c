#include <inttypes.h>
#include <stdio.h>
#include "cs_priv.h"
#include "arch/X86/X86SimpleOutput.h"

static uint64_t calls;
extern bool __real_X86_writeVexRegisterImmediate(cs_struct *, const uint8_t *,
        size_t, cs_insn *, uint16_t *, const struct X86SimpleRegister [4][16], bool);

bool __wrap_X86_writeVexRegisterImmediate(cs_struct *handle, const uint8_t *code,
        size_t size, cs_insn *insn, uint16_t *length,
        const struct X86SimpleRegister regs[4][16], bool wide)
{
    ++calls;
    return __real_X86_writeVexRegisterImmediate(handle, code, size, insn, length, regs, wide);
}
__attribute__((destructor)) static void report_calls(void)
{
    fprintf(stderr, "vex_register_calls=%" PRIu64 "\n", calls);
}

