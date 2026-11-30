#define _GNU_SOURCE 1
#include <stdbool.h>
#include <stdint.h>
#include <unistd.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */


extern unsigned char neverd_data_syscall[] __asm__("syscall");
uint64_t syscall_caller();
/* __nd_codeptr_403000.0 */
_Alignas(16) static uint64_t _nd_codeptr_403000_0 = (uint64_t)(void*)neverd_data_syscall;

uint64_t syscall_caller() {
    uint64_t call0;

    call0 = syscall(9, (int64_t)(uintptr_t)(0xB), (int64_t)(uintptr_t)(0xC), (int64_t)(uintptr_t)(0xD), (int64_t)(uintptr_t)(0xE), (int64_t)(uintptr_t)(0xF), (int64_t)(uintptr_t)(0x10));
    return call0;
}
