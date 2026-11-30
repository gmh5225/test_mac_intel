#define _GNU_SOURCE 1
#include <stdint.h>
#include <unistd.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */

/* neverd.entry: 0x401000 */
int64_t syscall_caller(void) {
    return (int64_t)syscall((uint64_t)9, (uint64_t)0xB, (uint64_t)0xC, (uint64_t)0xD, (uint64_t)0xE, (uint64_t)0xF, (uint64_t)0x10);
}
