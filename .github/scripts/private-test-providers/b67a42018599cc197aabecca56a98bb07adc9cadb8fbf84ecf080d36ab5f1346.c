#include <stdio.h>
#include <string.h>
static int fixture_printf(const char *, ...);
#undef printf
#define printf fixture_printf
#define _GNU_SOURCE 1
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#ifndef __neverd_aarch64_code_address
#if defined(__clang__)
#if __has_feature(ptrauth_calls)
#define __neverd_aarch64_code_address(fn) __builtin_ptrauth_strip((void *)(fn), 0)
#endif
#endif
#ifndef __neverd_aarch64_code_address
#define __neverd_aarch64_code_address(fn) (fn)
#endif
#endif
#ifndef __neverd_aarch64_raw_call
#if defined(__clang__)
#if __has_feature(ptrauth_calls)
#define __neverd_aarch64_raw_call(fn) __builtin_ptrauth_sign_unauthenticated((fn), 0, 0)
#endif
#endif
#ifndef __neverd_aarch64_raw_call
#define __neverd_aarch64_raw_call(fn) (fn)
#endif
#endif

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */


#ifndef NEVERD_C_AGGREGATE_3a54f870ae1cc0ac9299ecaafbbd2a74
#define NEVERD_C_AGGREGATE_3a54f870ae1cc0ac9299ecaafbbd2a74
struct neverd_aggregate_3a54f870ae1cc0ac9299ecaafbbd2a74 {
    uint64_t field_0;
} __attribute__((packed));
#endif
_Static_assert(sizeof(struct neverd_aggregate_3a54f870ae1cc0ac9299ecaafbbd2a74) == 8, "LLVM aggregate size");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_3a54f870ae1cc0ac9299ecaafbbd2a74, field_0) == 0, "LLVM aggregate field offset");

extern unsigned char neverd_data_printf[] __asm__("printf");
uint64_t opaque_vector_call(uint64_t arg0, void* arg1);
/* __nd_codeptr_20000 */
_Alignas(16) static struct neverd_aggregate_3a54f870ae1cc0ac9299ecaafbbd2a74 _nd_codeptr_20000 = (struct neverd_aggregate_3a54f870ae1cc0ac9299ecaafbbd2a74){(uint64_t)(void*)neverd_data_printf};

uint64_t opaque_vector_call(uint64_t arg0, void* arg1) {
    uint64_t ld3_i01;
    uint64_t ld3_i12;
    uint64_t call3;

    ld3_i01 = *(uint64_t *)arg1;
    ld3_i12 = *(uint64_t *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(arg1) + 0x8ULL));
    call3 = printf((void *)(uintptr_t)(arg0), (uint64_t)arg1, (uint64_t __attribute__((vector_size(16)))){ld3_i01, ld3_i12});
    return call3;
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
