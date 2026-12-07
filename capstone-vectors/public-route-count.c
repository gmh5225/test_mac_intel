#include <capstone/capstone.h>
#include <stdint.h>

struct cs_struct;
static uint64_t counts[2];

#define DEFINE_PROBE(symbol, slot) \
    extern bool __attribute__((preserve_most)) __real_##symbol( \
        struct cs_struct *, const uint8_t *, size_t, cs_insn *, uint16_t *, bool); \
    bool __attribute__((preserve_most)) __wrap_##symbol( \
        struct cs_struct *h, const uint8_t *bytes, size_t size, cs_insn *insn, uint16_t *length, bool batch) \
    { \
        const bool accepted = __real_##symbol(h, bytes, size, insn, length, batch); \
        counts[slot] += accepted; \
        return accepted; \
    }

DEFINE_PROBE(X86_decodePublicATTRecord32, 0)
DEFINE_PROBE(X86_decodePublicATTRecord64, 1)

CAPSTONE_EXPORT uint64_t cs_probe_public_att_routes(unsigned bits)
{
    const unsigned slot = bits == 64;
    const uint64_t result = counts[slot];
    counts[slot] = 0;
    return result;
}
