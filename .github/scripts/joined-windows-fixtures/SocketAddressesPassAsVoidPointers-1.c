#define _GNU_SOURCE 1
#include <stdint.h>
#include <sys/socket.h>

/* neverd.entry: 0x140001000 */
int32_t bind_to(int32_t fd, int64_t address) {
    return bind(fd, (void*)(uintptr_t)address, 0x10);
}
