/* Copyright (C) 2026 NeverD contributors. SPDX-License-Identifier: AGPL-3.0-only
 * Source: https://github.com/NeverSight/NeverD. See LICENSE and NOTICE. */

#ifdef __APPLE__
#define original_indexed_tail _original_indexed_tail
#endif
.text
.p2align 2
.globl original_indexed_tail
original_indexed_tail:
  ldr x9,[x0,#8]
  ldr x0,[x9,x1,lsl #3]
  ldr x10,[x0]
  ldr x16,[x10,#40]
  br x16
