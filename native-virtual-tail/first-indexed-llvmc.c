/* Copyright (C) 2026 NeverD contributors. SPDX-License-Identifier: AGPL-3.0-only
 * Source: https://github.com/NeverSight/NeverD. See LICENSE and NOTICE. */
#define _GNU_SOURCE 1
#include <stdbool.h>
#include <stdint.h>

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

static inline __attribute__((always_inline, unused)) uint64_t neverd_aarch64_load_u64_lsl3(uint64_t base, uint64_t index) {
    return ({ const uint64_t __memory_base_input = (uint64_t)(base); const uint64_t __memory_index_input = (uint64_t)(index); register uint64_t __memory_value __asm__("x17"); register uint64_t __memory_base __asm__("x16") = __memory_base_input; register uint64_t __memory_index __asm__("x15") = __memory_index_input; __asm__ volatile(".inst %c3" : "=&r"(__memory_value) : "r"(__memory_base), "r"(__memory_index), "i"(4168055313) : "memory"); __memory_value; });
}


uint64_t tail_indexed_virtual_zero(void* arg0, uint64_t arg1) {
    uint64_t ld1;
    uint64_t address_load0;
    uint64_t call2;

    ld1 = *(uint64_t *)((void*)((uint64_t)arg0 + 8));
    address_load0 = neverd_aarch64_load_u64_lsl3((uint64_t)(ld1), (uint64_t)(arg1));
    if (!(address_load0)) {
        return 0;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    call2 = __neverd_aarch64_raw_call(((uint64_t (*)(uint64_t))(**(void ***)(address_load0))))(address_load0);
    return call2;
}


#include "first-indexed-checks.c"
