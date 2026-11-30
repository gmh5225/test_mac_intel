#define _GNU_SOURCE 1
#include <stdint.h>
#include <unistd.h>

/* neverd.entry: 0x10000 */
int64_t conditional_syscall(int64_t arg0) {
    if (arg0) {
        getpid();
    }
    return (int64_t)syscall((uint64_t)0x38, (uint64_t)0xB, (uint64_t)0xC, (uint64_t)0xD, (uint64_t)0xE);
}
