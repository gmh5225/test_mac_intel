#define _GNU_SOURCE 1
#include <stdint.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */

/* neverd.entry: 0x401000 */
int64_t keep_frame(void* arg0) {
    _Alignas(16) struct frame_401000 {
        uint8_t gap0[16];
        uint8_t var_8[8];
    } stack_storage;
    *(int64_t *)arg0 = (uintptr_t)__builtin_frame_address(1);
    *(uint64_t *)(arg0 + 8) = (uintptr_t)&stack_storage.var_8;
    return (uintptr_t)&stack_storage.var_8;
}

int main(void) {
  uint64_t kept[2] = {0, 0};
  /* A real call: inlined, the function would have no caller of its own. */
  __typeof__(keep_frame) *volatile call = keep_frame;
  call((void *)kept);
  return kept[0] == (uintptr_t)__builtin_frame_address(0) ? 0 : 1;
}
