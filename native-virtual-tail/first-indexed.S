/* Copyright (C) 2026 NeverD contributors. SPDX-License-Identifier: AGPL-3.0-only
 * Source: https://github.com/NeverSight/NeverD. See LICENSE and NOTICE. */

#ifdef __APPLE__
#define original_first_slot _original_first_slot
#endif
.text
.p2align 2
.globl original_first_slot
original_first_slot:
  ldr x9,[x0,#8]
  ldr x0,[x9,x1,lsl #3]

  cbz x0,1f
  ldr x10,[x0]
  ldr x16,[x10]
  br x16
1:
  ret
