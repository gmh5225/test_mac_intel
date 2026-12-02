#include "cs_priv.h"
#include "SStream.h"
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "immediate.inc"

static unsigned policy, calls;
static uint64_t trace;
static int observe(char *out, size_t cap, const char *fmt, va_list args)
{
    char expected[64];
    va_list copy;
    va_copy(copy, args);
    int len = vsnprintf(expected, sizeof(expected), fmt, copy);
    va_end(copy);
    if (len < 0 || (size_t)len >= sizeof(expected)) return -1;
    ++calls;
    for (const char *p = fmt; *p; ++p) trace = 257 * trace + (unsigned char)*p;
    for (int i = 0; i < len; ++i) trace = 257 * trace + (unsigned char)expected[i];
    if (policy == 2) return -1;
    if (policy == 3) { if (cap) out[0] = 0; return (int)cap + 5; }
    if (policy == 4) cs_vsnprintf = cs_default_vsnprintf;
    return vsnprintf(out, cap, fmt, args);
}

int main(void)
{
    uint32_t values[768];
    size_t n = 0;
    for (int i = -96; i <= 96; ++i) values[n++] = (uint32_t)i;
    for (unsigned bit = 0; bit < 32; ++bit) {
        uint32_t v = UINT32_C(1) << bit;
        for (int off = -1; off <= 1; ++off) {
            values[n++] = v + off;
            values[n++] = 0U - v + off;
        }
    }
    uint32_t seed = 10;
    for (unsigned i = 0; i < 320; ++i) {
        seed = seed * UINT32_C(1664525) + UINT32_C(1013904223);
        values[n++] = seed;
    }
    unsigned long long states = 0, callbacks = 0;
    const cs_vsnprintf_t def = cs_default_vsnprintf;
    size_t indices[48] = {0,1,2,15,31,63,127,255}; size_t ni = 8;
    for (size_t i = SSTREAM_BUF_LEN - 24; i < SSTREAM_BUF_LEN; ++i)
        indices[ni++] = i;
#ifndef CAPSTONE_DIET
    indices[ni++] = SSTREAM_BUF_LEN;
    indices[ni++] = SSTREAM_BUF_LEN + 17;
    indices[ni++] = SIZE_MAX;
#endif
    for (size_t i = 0; i < n; ++i) {
        for (size_t ix = 0; ix < ni; ++ix) for (unsigned flags = 0; flags < 16; ++flags) {
            for (unsigned type = 0; type < 5; ++type) for (policy = 0; policy < 5; ++policy) {
                SStream a,b;
                memset(&a, 0x9d, sizeof(a));
                a.index = indices[ix]; a.is_closed = (flags & 1) != 0; a.markup_stream = (flags & 2) != 0;
                a.prefixed_by_markup = (flags & 4) != 0; a.unsigned_num = (flags & 8) != 0;
                memcpy(&b, &a, sizeof(b));
                calls=0; trace=11; cs_vsnprintf=policy?observe:def;
                uint64_t value = i & 1 ? values[i] : ((uint64_t)~values[i] << 32) | values[i];
                if (type == ATTImmediateNarrowHex) value = (uint16_t)value;
                static const char *const refs[] = { "$%" PRIu64, "$-%" PRIu64, "$0x%" PRIx64, "$-0x%" PRIx64, "$0x%x" };
                if (type == ATTImmediateNarrowHex) SStream_concat(&a,refs[type],(unsigned int)value);
                else SStream_concat(&a,refs[type],value);
                unsigned hits=calls; uint64_t signature=trace; int builtin=cs_vsnprintf==def;
                calls=0; trace=11; cs_vsnprintf=policy?observe:def;
                printImmediateMagnitude(&b,(ATTImmediateFormat)type,value);
                if (memcmp(&a,&b,sizeof(a)) || hits!=calls || trace!=signature || builtin!=(cs_vsnprintf==def)) {
                    fprintf(stderr,"value=%" PRIu32 " index=%zu flags=%u signed=%u callback=%u\n",values[i],indices[ix],flags,type,policy);
                    return 3;
                }
                ++states; callbacks+=calls;
            }
        }
    }
    cs_vsnprintf=def;
    printf("%llu %llu\n",states,callbacks);
    return 0;
}
