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

/* a + b under incoming MXCSR; result bits and outgoing state. */
static inline unsigned _BitInt(96) neverd_x86_fp_add_state_f64(uint64_t a_bits, uint64_t b_bits, uint32_t state) {
    double a, b;
    uint64_t result;
    __builtin_memcpy(&a, &a_bits, 8);
    __builtin_memcpy(&b, &b_bits, 8);
    __asm__ volatile("ldmxcsr %1\n\taddsd %2,%0\n\tstmxcsr %1"
        : "+x"(a), "+m"(state) : "x"(b) : "memory");
    __builtin_memcpy(&result, &a, 8);
    return (unsigned _BitInt(96))result | ((unsigned _BitInt(96))state << 64);
}

/* signed integer conversion under MXCSR; integer bits and outgoing state. */
static inline unsigned _BitInt(96) neverd_x86_fp_trunc_to_int_state_f64_i64(uint64_t bits, uint32_t state) {
    double value;
    uint64_t result;
    __builtin_memcpy(&value, &bits, 8);
    __asm__ volatile("ldmxcsr %1\n\tcvttsd2si %2,%0\n\tstmxcsr %1"
        : "=&r"(result), "+m"(state) : "x"(value) : "memory");
    return (unsigned _BitInt(96))result | ((unsigned _BitInt(96))state << 64);
}

/* SIMD numerical bits and MXCSR complete in one instruction. */
static inline unsigned _BitInt(96) neverd_x86_addsd_bits64_state_memory(void *address, uint64_t left_bits, uint32_t state) {
    double value;
    __builtin_memcpy(&value, &left_bits, 8);
    __asm__ volatile("ldmxcsr %1\n\taddsd (%2),%0\n\tstmxcsr %1"
        : "+x"(value), "+m"(state) : "r"(address) : "memory");
    uint64_t result;
    __builtin_memcpy(&result, &value, 8);
    return (unsigned _BitInt(96))result | ((unsigned _BitInt(96))state << 64);
}

/* Scalar conversion bits and MXCSR complete together. */
static inline unsigned _BitInt(96) neverd_x86_cvtsi2sd_source64_memory(void *address, uint32_t state) {
    double converted = 0;
    uint64_t result;
    __asm__ volatile("ldmxcsr %1\n\tcvtsi2sdq (%2),%0\n\tstmxcsr %1"
        : "+x"(converted), "+m"(state) : "r"(address) : "memory");
    __builtin_memcpy(&result, &converted, 8);
    return (unsigned _BitInt(96))result | ((unsigned _BitInt(96))state << 64);
}

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */

double step(void*, double);
int64_t twice(void*);
/* neverd.entry: 0x401000 */
double step(void* arg0, double arg1) {
    int32_t t4;
    _BitInt(96) t5;

    t4 = neverd_x86_read_mxcsr();
    t5 = neverd_x86_addsd_bits64_state_memory((void *)(uintptr_t)((uintptr_t)arg0), __builtin_bit_cast(uint64_t, (double)(arg1)), t4);
    neverd_x86_write_mxcsr((int32_t)((unsigned _BitInt(96))t5 >> 64));
    *(int64_t *)arg0 = (int64_t)t5;
    return __builtin_bit_cast(double, (uint64_t)((uint64_t)t5));
}

/* neverd.entry: 0x401010 */
int64_t twice(void* arg0) {
    _BitInt(96) t10;
    int32_t t2;
    int32_t t2_1;
    _BitInt(96) t3;
    _BitInt(96) t3_1;
    int64_t t4;
    int64_t t4_1;
    int32_t t9;

    t2 = neverd_x86_read_mxcsr();
    t3 = neverd_x86_cvtsi2sd_source64_memory((void *)(uintptr_t)((uintptr_t)arg0), t2);
    t4 = (int64_t)t3;
    neverd_x86_write_mxcsr((int32_t)((unsigned _BitInt(96))t3 >> 64));
    t9 = neverd_x86_read_mxcsr();
    t10 = neverd_x86_fp_add_state_f64(t4, t4, t9);
    neverd_x86_write_mxcsr((int32_t)((unsigned _BitInt(96))t10 >> 64));
    t2_1 = neverd_x86_read_mxcsr();
    t3_1 = neverd_x86_fp_trunc_to_int_state_f64_i64((int64_t)t10, t2_1);
    t4_1 = (int64_t)t3_1;
    neverd_x86_write_mxcsr((int32_t)((unsigned _BitInt(96))t3_1 >> 64));
    *(int64_t *)arg0 = t4_1;
    return t4_1;
}

/* neverd.entry: 0x401030 */
void either(int64_t arg0, int64_t arg1, int64_t arg2, double arg3) {
    if (arg2) {
        step((void*)(uintptr_t)(arg0), arg3);
        return;
    }
    twice((void*)(uintptr_t)(arg1));
    return;
}
