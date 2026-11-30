#include <stdio.h>
#include <string.h>
static int fixture_printf(const char *, ...);
#undef printf
#define printf fixture_printf
#define _GNU_SOURCE 1
#include <stdint.h>
#include <stdio.h>

/* neverd.entry: 0x10000 */
int64_t opaque_vector_call(int64_t arg0, void* arg1) {
    __int128 memory_value_2;
    return (int64_t)printf((void *)(uintptr_t)arg0, (uintptr_t)arg1, __builtin_bit_cast(uint8_t __attribute__((vector_size(16))), (__int128)((__builtin_memcpy(&memory_value_2, (const void *)(uintptr_t)(arg1), sizeof(memory_value_2)), memory_value_2))));
}
typedef uintptr_t expected_carrier;

  #include <stdarg.h>
  typedef uint8_t payload __attribute__((vector_size(16)));
  static int fixture_printf(const char *format, ...) {
    va_list args;
    va_start(args, format);
    const void *expected = (const void *)(uintptr_t)va_arg(args, expected_carrier);
    payload value = va_arg(args, payload);
    va_end(args);
    return strcmp(format, "opaque") == 0 &&
                   memcmp(&value, expected, sizeof(value)) == 0 ? 123 : -1;
  }
  int main(void) {
    payload value = {0x80, 0x13, 0x42, 0xff, 0x7a, 0, 0xb1, 0x26,
                     0x31, 0x73, 0x29, 0xcd, 0xee, 0x54, 0x17, 0x99};
    return opaque_vector_call((uintptr_t)"opaque", &value) == 123 ? 0 : 1;
  }
