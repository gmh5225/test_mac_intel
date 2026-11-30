#include <stdio.h>
#include <string.h>
static int fixture_printf(const char *, ...);
#undef printf
#define printf fixture_printf
#define _GNU_SOURCE 1
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */


uint64_t opaque_vector_call(uint64_t arg0, void* arg1);

uint64_t opaque_vector_call(uint64_t arg0, void* arg1) {
    uint64_t ld3_i00;
    uint64_t ld3_i11;
    uint32_t call2;

    ld3_i00 = *(uint64_t *)arg1;
    ld3_i11 = *(uint64_t *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(arg1) + 0x8ULL));
    call2 = printf((void*)arg0, (uint64_t)arg1, (uint64_t __attribute__((vector_size(16)))){ld3_i00, ld3_i11});
    return (uint64_t)((uint32_t)(call2));
}

typedef uint64_t expected_carrier;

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
