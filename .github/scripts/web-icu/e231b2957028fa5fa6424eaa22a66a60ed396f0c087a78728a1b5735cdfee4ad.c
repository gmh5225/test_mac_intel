#include <stdint.h>

#if !defined(__SIZEOF_INT128__) && defined(__BITINT_MAXWIDTH__) && __BITINT_MAXWIDTH__ >= 128
typedef unsigned _BitInt(128) __uint128_t;
typedef _BitInt(128) __int128_t;
#endif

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


float wrap();
float fixture_scalar_fp(float left, float right);

float wrap() {
    float x87_narrow0;
    long double x87_extend1;

    x87_narrow0 = neverd_x87_narrow32((long double)fixture_scalar_fp((float)(2.5E+0f), (float)(-6.5E+0f)));
    x87_extend1 = neverd_x87_extend32(x87_narrow0);
    return (float)x87_extend1;
}


float fixture_scalar_fp(float left, float right) {
  if (left != 2.5 || right != -6.5) __builtin_trap();
  return 42.25;
}
int main(void) { return wrap() != 42.25; }
