#define _GNU_SOURCE 1
#include <stdbool.h>
#include <stdint.h>
#include <unistd.h>


uint64_t conditional_syscall(uint64_t arg0);

uint64_t conditional_syscall(uint64_t arg0) {
    uint64_t call0;
    uint32_t call281;

    if (arg0) {
        call0 = getpid();
    }
    call281 = syscall(0x38, (int64_t)(uintptr_t)(0xB), (int64_t)(uintptr_t)(0xC), (int64_t)(uintptr_t)(0xD), (int64_t)(uintptr_t)(0xE));
    return (uint64_t)((uint32_t)(call281));
}
