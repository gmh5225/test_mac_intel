#define _GNU_SOURCE 1
#include <stdint.h>
#include <stdio.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */


/* neverd.entry: 0x1000 */
uint8_t stream_byte(int64_t index) {
    void* memory_value_2;
    fflush((__builtin_memcpy(&memory_value_2, (const void *)(uintptr_t)(&((unsigned char *)&stderr)[0]), sizeof(memory_value_2)), memory_value_2));
    return *(uint8_t *)((uintptr_t)&((unsigned char *)&stderr)[0] + (uint64_t)index);
}
