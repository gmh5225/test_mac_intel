#include <stdint.h>

_Static_assert(__LDBL_MANT_DIG__ == 64,
               "x87 values need the 80-bit extended long double");

static inline long double neverd_x87_extend32(float value) {
    long double result;
    __asm__ volatile("flds %1" : "=t"(result) : "m"(value));
    return result;
}

static inline float neverd_x87_narrow32(long double value) {
    float result;
    __asm__ volatile("fstps %0" : "=m"(result) : "t"(value) : "st");
    return result;
}

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */

extern float fixture_scalar_fp(float left, float right);

/* neverd.entry: 0x401000 */
float wrap(void) {
    uint32_t var_m4;
    float v4_0;

    var_m4 = 0xC0D00000;
    v4_0 = fixture_scalar_fp(2.5f, -6.5f);
    var_m4 = __builtin_bit_cast(uint32_t, (float)(neverd_x87_narrow32(neverd_x87_extend32(v4_0))));
    return neverd_x87_narrow32(__builtin_bit_cast(long double, (unsigned _BitInt(80))(__builtin_bit_cast(unsigned _BitInt(80), (long double)(neverd_x87_extend32(__builtin_bit_cast(float, (int32_t)(var_m4))))))));
}

float fixture_scalar_fp(float left, float right) {
  if (left != 2.5 || right != -6.5) __builtin_trap();
  return 42.25;
}
int main(void) { return wrap() != 42.25; }
