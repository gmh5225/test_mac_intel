#define _GNU_SOURCE 1
#include <stdint.h>
#include <unistd.h>

/* neverd.entry: 0x10000 */
int64_t conditional_syscall(int64_t arg0) {
    int64_t v0;

    uint8_t v0_known = 0;
    if (arg0 == 0) {
        v0 = 0x17;
        v0_known = 1;
    } else {
        getpid();
        v0_known = 0;
    }
    return (int64_t)syscall((uint64_t)0xDE, (uint64_t)0xB, (uint64_t)0xC, (uint64_t)0xD, (uint64_t)0xE, (uint64_t)0xF, (v0_known ? v0 : (__builtin_trap(), 0 /* no recovered semantics at 0x10034 */)));
}
