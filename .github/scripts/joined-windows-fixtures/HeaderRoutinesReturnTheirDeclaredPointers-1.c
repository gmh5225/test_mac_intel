#define _GNU_SOURCE 1
#include <semaphore.h>
#include <stdint.h>

/* neverd.entry: 0x140001000 */
int64_t open_semaphore(int64_t name) {
    return (int64_t)(uintptr_t)sem_open((void *)(uintptr_t)name, (uint64_t)0);
}
