#include <capstone/capstone.h>
#include <stdio.h>
struct cs_struct;
static unsigned long long probes, accepted;
bool __real_X86_trySimpleOutput(struct cs_struct *, const uint8_t *, size_t,
                                cs_insn *, uint16_t *);
bool __wrap_X86_trySimpleOutput(struct cs_struct *handle, const uint8_t *code,
                                size_t size, cs_insn *insn, uint16_t *length)
{
    ++probes;
    bool ok = __real_X86_trySimpleOutput(handle, code, size, insn, length);
    accepted += ok;
    return ok;
}
__attribute__((destructor)) static void report(void)
{
    fprintf(stderr, "observed probes %llu hits %llu\n", probes, accepted);
}
