#define _GNU_SOURCE 1
#include <netinet/in.h>
#include <stdint.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */

extern int isc_sockaddr_fromin6();


/* neverd.entry: 0x1000 */
int64_t bind_loopback(void) {
    isc_sockaddr_fromin6((uintptr_t)&((unsigned char *)&in6addr_loopback)[0]);
    return *(int64_t *)(uintptr_t)(&((unsigned char *)&in6addr_loopback)[8]);
}
