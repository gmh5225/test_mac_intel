#if defined(__GNUC__) && !defined(__clang__) && !__has_builtin(__builtin_rotateleft32)
#define __builtin_rotateleft32(V, A) __extension__ ({ \
    __auto_type __neverd_rotate_value = (__UINT32_TYPE__)(V); \
    unsigned int __neverd_rotate_amount = (A) & 31u; \
    (__UINT32_TYPE__)(__neverd_rotate_amount ? ((__neverd_rotate_value << __neverd_rotate_amount) | (__neverd_rotate_value >> (32 - __neverd_rotate_amount))) : __neverd_rotate_value); })
#endif

#define _GNU_SOURCE 1
#include <stdint.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */

/* neverd.image: 0xC0 .. 0xD0 */
unsigned char n4[16] = "4\022\355^";
union n0_words { uintptr_t w[2]; unsigned char b[16]; };
extern union n0_words n0;
union n1_words { uintptr_t w[2]; unsigned char b[16]; };
extern union n1_words n1;
union n2_words { uintptr_t w[2]; unsigned char b[16]; };
extern union n2_words n2;
union n3_words { uintptr_t w[2]; unsigned char b[16]; };
extern union n3_words n3;
/* neverd.image: 0x80 .. 0x90 */
union n0_words n0 = { .w = { 0xAull, (uintptr_t)&n1.b[0] } };
/* neverd.image: 0x90 .. 0xA0 */
union n1_words n1 = { .w = { 0x14ull, (uintptr_t)&n2.b[0] } };
/* neverd.image: 0xA0 .. 0xB0 */
union n2_words n2 = { .w = { 0x1Eull, (uintptr_t)&n3.b[0] } };
/* neverd.image: 0xB0 .. 0xC0 */
union n3_words n3 = { .w = { 0x28ull, (uintptr_t)&n4[0] } };

int64_t gchain(int32_t arg0) {
    uint32_t v0;
    uint32_t v1;
    uint32_t v10;
    uint64_t v2;
    int32_t v5;
    uint32_t v6;
    int64_t v7;
    int64_t v8;

    v0 = arg0 | 1;
    v1 = 0x80;
    v2 = 0;
    while (1) {
        v0 = v0 * 0x41C64E6D + 0x3039;
        v5 = (int32_t)(v0 >> 4) & 7;
        v6 = v5;
        if (v5 == 0) {
            v7 = (uintptr_t)&n0.b[0];
        } else {
            if (v6 == 1) {
                v7 = (uintptr_t)&n1.b[0];
            } else {
                if (v6 < 3) {
                    v7 = (uintptr_t)&n2.b[0];
                } else {
                    v7 = (v6 == 3 ? (int64_t)((uintptr_t)&n3.b[0]) : (int64_t)((uintptr_t)&n4[0]));
                }
            }
        }
        v8 = v2 + (uint64_t)((int64_t)(*(int32_t *)v7));
        v2 = (v8 >> 5) ^ v8;
        v10 = v1 - 1;
        v1 = v10;
        if ((int32_t)v10 == 0) {
            return v2;
        }
    }
}
