#define _GNU_SOURCE 1
#include <stdbool.h>
#include <stdint.h>

#ifndef NEVERD_UNALIGNED_SCALARS
#define NEVERD_UNALIGNED_SCALARS
#if !defined(__clang__) && !defined(__GNUC__)
#error "unaligned pointer output requires Clang or GCC"
#endif
typedef uint8_t _BYTE __attribute__((aligned(1), may_alias));
_Static_assert(sizeof(_BYTE) == 1 && _Alignof(_BYTE) == 1, "unaligned scalar layout");
typedef int8_t _SBYTE __attribute__((aligned(1), may_alias));
_Static_assert(sizeof(_SBYTE) == 1 && _Alignof(_SBYTE) == 1, "unaligned scalar layout");
typedef uint16_t _WORD __attribute__((aligned(1), may_alias));
_Static_assert(sizeof(_WORD) == 2 && _Alignof(_WORD) == 1, "unaligned scalar layout");
typedef int16_t _SWORD __attribute__((aligned(1), may_alias));
_Static_assert(sizeof(_SWORD) == 2 && _Alignof(_SWORD) == 1, "unaligned scalar layout");
typedef uint32_t _DWORD __attribute__((aligned(1), may_alias));
_Static_assert(sizeof(_DWORD) == 4 && _Alignof(_DWORD) == 1, "unaligned scalar layout");
typedef int32_t _SDWORD __attribute__((aligned(1), may_alias));
_Static_assert(sizeof(_SDWORD) == 4 && _Alignof(_SDWORD) == 1, "unaligned scalar layout");
typedef uint64_t _QWORD __attribute__((aligned(1), may_alias));
_Static_assert(sizeof(_QWORD) == 8 && _Alignof(_QWORD) == 1, "unaligned scalar layout");
typedef int64_t _SQWORD __attribute__((aligned(1), may_alias));
_Static_assert(sizeof(_SQWORD) == 8 && _Alignof(_SQWORD) == 1, "unaligned scalar layout");
#if defined(__SIZEOF_INT128__)
typedef unsigned __int128 _OWORD __attribute__((aligned(1), may_alias));
_Static_assert(sizeof(_OWORD) == 16 && _Alignof(_OWORD) == 1, "unaligned scalar layout");
#endif
#if defined(__SIZEOF_INT128__)
typedef __int128 _SOWORD __attribute__((aligned(1), may_alias));
_Static_assert(sizeof(_SOWORD) == 16 && _Alignof(_SOWORD) == 1, "unaligned scalar layout");
#endif
typedef float _FLOAT __attribute__((aligned(1), may_alias));
_Static_assert(sizeof(_FLOAT) == 4 && _Alignof(_FLOAT) == 1, "unaligned scalar layout");
typedef double _DOUBLE __attribute__((aligned(1), may_alias));
_Static_assert(sizeof(_DOUBLE) == 8 && _Alignof(_DOUBLE) == 1, "unaligned scalar layout");
#endif


uint64_t observe_bank(void*, void*);
void observe_guest(void*, uint64_t);
uint64_t after(void* state, void* context);
uint64_t after_patch(void* state, void* context);

uint64_t after(void* state, void* context) {
    uint8_t n1;
    uint64_t result_pre2;
    uint64_t old_off0_input3;
    uint8_t i24;
    uint32_t state_value75;
    uint64_t wide0;
    uint64_t status6;
    uint64_t adjusted7;
    uint8_t next8;

    n1 = *(_BYTE *)context;
    result_pre2 = *(_QWORD *)state;
    if ((uint8_t)(((n1 & 0xF))) == (uint8_t)(0)) {
        return result_pre2;
    } else {
        old_off0_input3 = result_pre2;
        i24 = 0;
        goto L_body;
    }
L_body:
    *(_WORD *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(state) + 0x3ULL)) = ((uint16_t)(old_off0_input3) ^ 0x76F);
    state_value75 = *(_DWORD *)state;
    wide0 = *(_QWORD *)state;
    *(_DWORD *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(state) + 0x3AULL)) = state_value75;
    observe_guest(context, wide0);
    status6 = observe_bank(state, context);
    if (status6) {
        return status6;
    }
    adjusted7 = (*(_QWORD *)state += 1);
    next8 = i24 + 1;
    if ((uint8_t)(next8) < (uint8_t)(((n1 & 0xF)))) {
        old_off0_input3 = adjusted7;
        i24 = next8;
        goto L_body;
    }
    return adjusted7;
}

uint64_t after_patch(void* state, void* context) {
    uint64_t bank_value0;
    uint32_t input1;
    uint64_t local_bank_sroa_31_8_insert_insert2;

    bank_value0 = *(_QWORD *)state;
    input1 = *(_DWORD *)context;
    local_bank_sroa_31_8_insert_insert2 = (bank_value0 + 19ull & 18374967950353367040ull | bank_value0 << 48ull & 71776119061217280ull) | ((uint32_t)(bank_value0 >> 21ull) & 4294901760u | input1 & 65535u);
    *(_QWORD *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(state) + 0x8ULL)) = local_bank_sroa_31_8_insert_insert2;
    return local_bank_sroa_31_8_insert_insert2;
}
