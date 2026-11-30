#define _GNU_SOURCE 1
#include <stdint.h>

static inline uint32_t neverd_fp_to_i32_f16(float value) {
    if (__builtin_isnan(value)) return 0;
    if (value >= 0x1p31f) return ((uint32_t)~(uint32_t)0 >> 1);
    if (value < -0x1p31f) return ((uint32_t)1 << 31);
    return (uint32_t)(int32_t)value;
}

int32_t halfint(int32_t arg0) {
    return __builtin_bit_cast(int32_t, neverd_fp_to_i32_f16(__builtin_bit_cast(_Float16, (uint16_t)((uint16_t)arg0))));
}
