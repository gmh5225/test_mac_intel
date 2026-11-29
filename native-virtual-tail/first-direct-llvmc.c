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


uint64_t tail_direct_virtual_zero(void* arg0) {
    uint64_t ld0;
    uint64_t call1;

    ld0 = *(uint64_t *)((void*)((uint64_t)arg0 + 8));
    if (!(ld0)) {
        return 0;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    call1 = __neverd_aarch64_raw_call(((uint64_t (*)(uint64_t))(**(void ***)(ld0))))(ld0);
    return call1;
}


#include "first-direct-checks.c"
