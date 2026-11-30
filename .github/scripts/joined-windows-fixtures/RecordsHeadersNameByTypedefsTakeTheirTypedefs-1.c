#include <pthread.h>

#define _GNU_SOURCE 1
#include <stdint.h>

/* neverd.entry: 0x140001000 */
int32_t probe_lock(pthread_mutex_t* lock) {
    return 0;
}
