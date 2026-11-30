#define _GNU_SOURCE 1
#include <stdint.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */

/* neverd.entry: 0x10000 */
void keep_frame(void* arg0) {
    *(int64_t *)arg0 = (uintptr_t)__builtin_frame_address(1);
    return;
}

int main(void) {
  uint64_t kept = 0;
  /* A real call: inlined, the function would have no caller of its own. */
  __typeof__(keep_frame) *volatile call = keep_frame;
  call((void *)&kept);
  return kept != (uintptr_t)__builtin_frame_address(0);
}
