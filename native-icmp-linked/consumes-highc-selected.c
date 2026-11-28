#include <stdint.h>

extern int32_t IcmpCloseHandle(void *IcmpHandle);

/* neverd.entry: 0x180001000 */
int32_t UseIcmpHandle(void* arg0) {
    int32_t v0;

    v0 = (uint32_t)((uint64_t)((uint32_t)IcmpCloseHandle(arg0)));
    return (uint8_t)(v0 == 0);
}
