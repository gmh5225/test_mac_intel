#define _GNU_SOURCE 1
#include <stdbool.h>
#include <stdint.h>
#include <unistd.h>


uint64_t syscall_caller();

uint64_t syscall_caller() {
    uint32_t call0;

    call0 = syscall(9, (int64_t)(uintptr_t)(0xB), (int64_t)(uintptr_t)(0xC), (int64_t)(uintptr_t)(0xD), (int64_t)(uintptr_t)(0xE), (int64_t)(uintptr_t)(0xF), (int64_t)(uintptr_t)(0x10));
    return (uint64_t)((uint32_t)(call0));
}
