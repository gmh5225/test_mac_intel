#include <capstone/capstone.h>
#include <stdint.h>

struct cs_struct;
static uint64_t counts[2];
#define DEFINE_PROBE(bits, slot) \
    extern bool __attribute__((preserve_most)) __real_X86_decodeATTRecord##bits( \
        struct cs_struct *, const uint8_t *, size_t, cs_insn *, uint16_t *, bool); \
    bool __attribute__((preserve_most)) __wrap_X86_decodeATTRecord##bits( \
        struct cs_struct *h, const uint8_t *bytes, size_t size, cs_insn *insn, uint16_t *length, bool batch) \
    { \
        ++counts[slot]; \
        return __real_X86_decodeATTRecord##bits(h, bytes, size, insn, length, batch); \
    }

DEFINE_PROBE(32, 0)
DEFINE_PROBE(64, 1)

CAPSTONE_EXPORT uint64_t cs_probe_public_att_routes(unsigned bits)
{
    return counts[bits == 64];
}
