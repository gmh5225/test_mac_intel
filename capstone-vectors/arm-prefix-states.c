#include "cs_priv.h"
#include "SStream.h"
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void ARM_formatImm12Prefix(SStream *, const char *, const char *, const char *, ...);
static const char pattern[] = "%s%s";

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
    if (fmt != pattern) abort();
    for (const char *p = fmt; *p; ++p) trace = 257 * trace + (unsigned char)*p;
    for (int i = 0; i < len; ++i) trace = 257 * trace + (unsigned char)expected[i];
    if (policy == 2) return -1;
    if (policy == 3) { if (cap) out[0] = 0; return (int)cap + 5; }
    if (policy == 4) cs_vsnprintf = cs_default_vsnprintf;
    return vsnprintf(out, cap, fmt, args);
}

int main(void)
{
    const char *tags[] = {"", "<imm:"};
    size_t n = sizeof(tags)/sizeof(tags[0]);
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
            for (policy = 0; policy < 5; ++policy) {
                SStream a,b;
                memset(&a, 0x9d, sizeof(a));
                a.index = indices[ix]; a.is_closed = (flags & 1) != 0; a.markup_stream = (flags & 2) != 0;
                a.prefixed_by_markup = (flags & 4) != 0; a.unsigned_num = (flags & 8) != 0;
                memcpy(&b, &a, sizeof(b));
                calls=0; trace=11; cs_vsnprintf=policy?observe:def;
                SStream_concat(&a,pattern,", ",tags[i]);
                unsigned hits=calls; uint64_t signature=trace; int builtin=cs_vsnprintf==def;
                calls=0; trace=11; cs_vsnprintf=policy?observe:def;
                ARM_formatImm12Prefix(&b,pattern,", ",tags[i]);
                if (memcmp(&a,&b,sizeof(a)) || hits!=calls || trace!=signature || builtin!=(cs_vsnprintf==def)) {
                    fprintf(stderr,"tag=%s index=%zu flags=%u callback=%u\n",tags[i],indices[ix],flags,policy);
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
