#include "cs_priv.h"
#include "SStream.h"
#include "arch/X86/X86InstPrinterCommon.h"
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

static unsigned callbacks;
static int callback(char *dst, size_t size, const char *fmt, va_list args)
{
    ++callbacks;
    return vsnprintf(dst, size, fmt, args);
}

int main(void)
{
    const char *names[] = {"al", "r15", "st(0)", "zmm31", "bnd0", "abcdefg"};
    const uint64_t values[] = {0, 1, 8, 9, 10, 15, 255, 256, UINT32_MAX,
                               (uint64_t)UINT32_MAX + 1, UINT64_MAX};
    unsigned checked = 0;
    for (unsigned custom = 0; custom < 2; ++custom) {
        cs_vsnprintf = custom ? callback : cs_default_vsnprintf;
        for (size_t index = 0; index < SSTREAM_BUF_LEN; ++index) {
            for (unsigned state = 0; state < 8; ++state) {
                for (unsigned input = 0; input < 28; ++input) {
                    SStream before, actual, expected;
                    memset(&before, 0, sizeof(before));
                    memset(before.buffer, '.', sizeof(before.buffer));
                    before.buffer[index] = '\0';
                    before.index = index;
                    before.is_closed = (state & 1) != 0;
                    before.markup_stream = (state & 2) != 0;
                    before.prefixed_by_markup = (state & 4) != 0;
                    memcpy(&actual, &before, sizeof(before));
                    memcpy(&expected, &before, sizeof(before));
                    callbacks = 0;
                    unsigned n;
                    if (input < 6) {
                        SStream_concat(&expected, "%%%s", names[input]);
                        n = callbacks;
                        callbacks = 0;
                        X86_ATT_appendRegister(&actual, "%%%s", names[input]);
                    } else {
#ifdef X86_ATT_UNSIGNED_OUTPUT
                        unsigned id = input - 6;
                        uint64_t v = values[id / 2];
                        const char *fmt = (id & 1) ?
                            (v > 9 ? "$0x%" PRIx64 : "$%" PRIu64) :
                            (v > 9 ? "0x%" PRIx64 : "%" PRIu64);
                        SStream_concat(&expected, fmt, v);
                        n = callbacks;
                        callbacks = 0;
                        X86_ATT_appendUnsigned(&actual, fmt, v);
#else
                        continue;
#endif
                    }
                    if (callbacks != n || memcmp(&actual, &expected, sizeof(actual))) {
                        fprintf(stderr, "stream mismatch %u %zu %u %u\n", custom, index, state, input);
                        return 1;
                    }
                    ++checked;
                }
            }
        }
    }
    cs_vsnprintf = cs_default_vsnprintf;
    printf("%u\n", checked);
    return 0;
}
