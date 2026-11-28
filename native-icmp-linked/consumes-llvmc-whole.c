#include <stdbool.h>
#include <stdint.h>


uint64_t UseIcmpHandle(void* arg0);
int32_t IcmpCloseHandle(void *IcmpHandle);

uint64_t UseIcmpHandle(void* arg0) {
    uint64_t call0;

    call0 = ((uint64_t)(uint32_t)(IcmpCloseHandle((void *)(uintptr_t)((uint64_t)arg0))));
    return (uint64_t)(((uint8_t)(((uint64_t)(((uint64_t)((uint32_t)(call0)))) == 0)) & 0x1));
}

