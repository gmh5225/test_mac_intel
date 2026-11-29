/* Copyright (C) 2026 NeverD contributors. SPDX-License-Identifier: AGPL-3.0-only
 * Source: https://github.com/NeverSight/NeverD. See LICENSE and NOTICE. */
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

#define _GNU_SOURCE 1
#include <stdint.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */

/* neverd.entry: 0x330 */
int64_t tail_direct_virtual_zero(void* arg0) {
    int64_t t2;

    t2 = *(int64_t *)(arg0 + 8);
    if (t2) {
        return (int64_t)__neverd_aarch64_raw_call(((uint64_t (*)())(**(void ***)(*(int64_t *)(arg0 + 8)))))(t2);
    }
    return t2;
}

#include "first-direct-checks.c"
