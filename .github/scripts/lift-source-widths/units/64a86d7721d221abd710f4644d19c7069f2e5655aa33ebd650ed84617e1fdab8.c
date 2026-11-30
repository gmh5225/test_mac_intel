#define _GNU_SOURCE 1
#include <immintrin.h>
#include <stdint.h>

static inline uint32_t neverd_x86_read_mxcsr(void) {
    uint32_t state;
    __asm__ volatile("stmxcsr %0" : "=m"(state) :: "memory");
    return state;
}

static inline void neverd_x86_write_mxcsr(uint32_t state) {
    __asm__ volatile("ldmxcsr %0" :: "m"(state) : "memory");
}

/* a - b under incoming MXCSR; result bits and outgoing state. */
static inline unsigned _BitInt(96) neverd_x86_fp_sub_state_f64(uint64_t a_bits, uint64_t b_bits, uint32_t state) {
    double a, b;
    uint64_t result;
    __builtin_memcpy(&a, &a_bits, 8);
    __builtin_memcpy(&b, &b_bits, 8);
    __asm__ volatile("ldmxcsr %1\n\tsubsd %2,%0\n\tstmxcsr %1"
        : "+x"(a), "+m"(state) : "x"(b) : "memory");
    __builtin_memcpy(&result, &a, 8);
    return (unsigned _BitInt(96))result | ((unsigned _BitInt(96))state << 64);
}

/* a * b under incoming MXCSR; result bits and outgoing state. */
static inline unsigned _BitInt(96) neverd_x86_fp_mul_state_f64(uint64_t a_bits, uint64_t b_bits, uint32_t state) {
    double a, b;
    uint64_t result;
    __builtin_memcpy(&a, &a_bits, 8);
    __builtin_memcpy(&b, &b_bits, 8);
    __asm__ volatile("ldmxcsr %1\n\tmulsd %2,%0\n\tstmxcsr %1"
        : "+x"(a), "+m"(state) : "x"(b) : "memory");
    __builtin_memcpy(&result, &a, 8);
    return (unsigned _BitInt(96))result | ((unsigned _BitInt(96))state << 64);
}

/* Scalar conversion bits and MXCSR complete together. */
static inline unsigned _BitInt(96) neverd_x86_cvtsi2sd_source32(uint32_t bits, uint32_t state) {
    double converted = 0;
    uint64_t result;
    int32_t value;
    __builtin_memcpy(&value, &bits, 4);
    __asm__ volatile("ldmxcsr %1\n\tcvtsi2sdl %2,%0\n\tstmxcsr %1"
        : "+x"(converted), "+m"(state) : "r"(value) : "memory");
    __builtin_memcpy(&result, &converted, 8);
    return (unsigned _BitInt(96))result | ((unsigned _BitInt(96))state << 64);
}

/* Scalar conversion bits and MXCSR complete together. */
static inline unsigned _BitInt(96) neverd_x86_cvtsi2sd_source64(uint64_t bits, uint32_t state) {
    double converted = 0;
    uint64_t result;
    int64_t value;
    __builtin_memcpy(&value, &bits, 8);
    __asm__ volatile("ldmxcsr %1\n\tcvtsi2sdq %2,%0\n\tstmxcsr %1"
        : "+x"(converted), "+m"(state) : "r"(value) : "memory");
    __builtin_memcpy(&result, &converted, 8);
    return (unsigned _BitInt(96))result | ((unsigned _BitInt(96))state << 64);
}

int32_t chain(int32_t arg0) {
    uint64_t t0;
    uint64_t t11_5;
    int32_t t17;
    int32_t t17_1;
    _BitInt(96) t18;
    _BitInt(96) t18_1;
    int64_t t20;
    int32_t t24;
    int32_t t24_1;
    _BitInt(96) t25;
    _BitInt(96) t25_1;

    t0 = arg0;
    t17 = neverd_x86_read_mxcsr();
    t18 = neverd_x86_cvtsi2sd_source32((int32_t)t0, t17);
    t20 = (int64_t)t18;
    neverd_x86_write_mxcsr((int32_t)((unsigned _BitInt(96))t18 >> 64));
    t17_1 = neverd_x86_read_mxcsr();
    t18_1 = neverd_x86_cvtsi2sd_source64(__builtin_bit_cast(int64_t, (t0 * 8 - t0) + 3), t17_1);
    neverd_x86_write_mxcsr((int32_t)((unsigned _BitInt(96))t18_1 >> 64));
    t24 = neverd_x86_read_mxcsr();
    t25 = neverd_x86_fp_mul_state_f64((int64_t)t18_1, t20, t24);
    neverd_x86_write_mxcsr((int32_t)((unsigned _BitInt(96))t25 >> 64));
    t24_1 = neverd_x86_read_mxcsr();
    t25_1 = neverd_x86_fp_sub_state_f64((int64_t)t25, t20, t24_1);
    t11_5 = (int64_t)t25_1;
    neverd_x86_write_mxcsr((int32_t)((unsigned _BitInt(96))t25_1 >> 64));
    return (int32_t)(t11_5 >> 32) ^ (int32_t)t11_5;
}
