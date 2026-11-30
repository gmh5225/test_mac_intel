#define _GNU_SOURCE 1
#include <stdint.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */

/* neverd.entry: 0x401000 */
void save_all(void* arg0, int64_t arg1, int64_t arg2, int64_t arg3, int64_t arg4) {
    *(int64_t *)arg0 = ({ uint64_t __entry; __asm__ volatile("mov{q %%rax, %0| %0, rax}" : "=r"(__entry)); __entry; });
    *(int64_t *)(arg0 + 8) = arg3;
    *(int64_t *)(arg0 + 0x10) = arg2;
    *(int64_t *)(arg0 + 0x18) = ({ uint64_t __entry; __asm__ volatile("mov{q %%rbx, %0| %0, rbx}" : "=r"(__entry)); __entry; });
    *(int64_t *)(arg0 + 0x20) = (uintptr_t)__builtin_frame_address(1);
    *(int64_t *)(arg0 + 0x28) = arg1;
    *(int64_t *)(arg0 + 0x30) = arg4;
    *(int64_t *)(arg0 + 0x38) = ({ uint64_t __entry; __asm__ volatile("mov{q %%r10, %0| %0, r10}" : "=r"(__entry)); __entry; });
    *(int64_t *)(arg0 + 0x40) = ({ uint64_t __entry; __asm__ volatile("mov{q %%r11, %0| %0, r11}" : "=r"(__entry)); __entry; });
    *(int64_t *)(arg0 + 0x48) = ({ uint64_t __entry; __asm__ volatile("mov{q %%r12, %0| %0, r12}" : "=r"(__entry)); __entry; });
    {
        uintptr_t memory_address = (uintptr_t)(arg0 + 0x50);
        __int128 memory_value = ({ unsigned __int128 __entry; __asm__ volatile("movdqu {%%xmm8, %0|%0, xmm8}" : "=m"(__entry)); __entry; });
        __builtin_memcpy((void *)(uintptr_t)(memory_address), &memory_value, sizeof(memory_value));
    }
    return;
}

int main(void) {
  _Alignas(16) uint64_t kept[12] = {0};
  __typeof__(save_all) *volatile call = save_all;
  call((void *)kept, 1, 2, 3, 4);
  return kept[1] == 3 && kept[2] == 2 && kept[5] == 1 && kept[6] == 4 &&
                 kept[4] == (uintptr_t)__builtin_frame_address(0)
             ? 0
             : 1;
}
