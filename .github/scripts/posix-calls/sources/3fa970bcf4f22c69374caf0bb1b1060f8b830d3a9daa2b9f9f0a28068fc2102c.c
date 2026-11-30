#define _GNU_SOURCE 1
#include <stdbool.h>
#include <stdint.h>
#include <unistd.h>


uint64_t conditional_syscall(uint64_t arg0);

uint64_t conditional_syscall(uint64_t arg0) {
    uint8_t X6_2_00_known1 = 0;
    uint64_t call2;
    uint64_t X6_2_00;
    uint32_t call284;

    if (!(arg0)) {
        X6_2_00 = 0x17;
        X6_2_00_known1 = 1;
        goto L_bb_2;
    }
    call2 = getpid();
    X6_2_00 = 0;
    X6_2_00_known1 = 0;
L_bb_2:
    call284 = syscall(0xDE, (int64_t)(uintptr_t)(0xB), (int64_t)(uintptr_t)(0xC), (int64_t)(uintptr_t)(0xD), (int64_t)(uintptr_t)(0xE), (int64_t)(uintptr_t)(0xF), (int64_t)(uintptr_t)((X6_2_00_known1 ? X6_2_00 : (__builtin_trap(), 0 /* no recovered machine state (source address unavailable) */))));
    return (uint64_t)((uint32_t)(call284));
}
