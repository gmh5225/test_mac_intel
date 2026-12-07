#include <capstone/capstone.h>
#include <stdint.h>

static uint64_t counts[2];
#define DEFINE_PROBE(symbol, slot) \
    extern bool __real_##symbol(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *); \
    bool __wrap_##symbol(csh h, const uint8_t **bytes, size_t *size, uint64_t *address, cs_insn *insn) \
    { \
        ++counts[slot]; \
        return __real_##symbol(h, bytes, size, address, insn); \
    }

DEFINE_PROBE(X86_disasmIter32, 0)
DEFINE_PROBE(X86_disasmIterATT64, 1)

CAPSTONE_EXPORT uint64_t cs_probe_public_att_routes(unsigned bits)
{
    return counts[bits == 64];
}
