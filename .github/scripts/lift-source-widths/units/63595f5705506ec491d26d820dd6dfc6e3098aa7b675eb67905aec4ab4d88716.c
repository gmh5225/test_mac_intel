#if defined(__GNUC__) && !defined(__clang__) && !__has_builtin(__builtin_rotateleft64)
#define __builtin_rotateleft64(V, A) __extension__ ({ \
    __auto_type __neverd_rotate_value = (__UINT64_TYPE__)(V); \
    unsigned int __neverd_rotate_amount = (A) & 63u; \
    (__UINT64_TYPE__)(__neverd_rotate_amount ? ((__neverd_rotate_value << __neverd_rotate_amount) | (__neverd_rotate_value >> (64 - __neverd_rotate_amount))) : __neverd_rotate_value); })
#endif

#define _GNU_SOURCE 1
#include <stdint.h>

int64_t udivide(int64_t, int64_t);
int64_t quotient(int64_t arg0) {
    return udivide(0xFFFFFFFF00000000 | arg0, (int64_t)((uint32_t)(uint8_t)arg0 + 1));
}

/* neverd.entry: 0x20 */
int64_t udivide(int64_t arg0, int64_t arg1) {
    __int128 t28;
    uint64_t t36;

    if (arg1) {
        if ((int64_t)((uint64_t)(arg0 | arg1) >> 32)) {
            t28 = (unsigned __int128)((__int128)(uint64_t)0) << 0x40 | (__int128)(uint64_t)arg0;
            do {
                unsigned __int128 neverd_dividend = (unsigned __int128)(t28);
                uint64_t neverd_divisor = (uint64_t)(arg1);
                uint64_t neverd_dividend_high = (uint64_t)(neverd_dividend >> 64);
                if (neverd_divisor == 0 || neverd_dividend_high >= neverd_divisor)
                    __builtin_trap();
            } while (0);
            return (int64_t)((unsigned __int128)t28 / (unsigned __int128)(__int128)(uint64_t)arg1);
        }
        t36 = (uint64_t)0 << 0x20 | (int64_t)(uint32_t)arg0;
        do {
            uint64_t neverd_dividend = t36;
            uint32_t neverd_divisor = (uint32_t)(arg1);
            uint32_t neverd_dividend_high = (uint32_t)(neverd_dividend >> 32);
            if (neverd_divisor == 0 || neverd_dividend_high >= neverd_divisor)
                __builtin_trap();
        } while (0);
        return (int64_t)(uint32_t)((int32_t)(t36 / (uint64_t)(int64_t)(uint32_t)arg1));
    }
    return 0;
}
