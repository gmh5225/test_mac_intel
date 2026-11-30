typedef struct in_addr in_addr;

#define _GNU_SOURCE 1
#include <arpa/inet.h>
#include <stdint.h>

#include <netinet/in.h>

/* neverd.entry: 0x1000 */
int64_t show_peer(int32_t peer, in_addr* spare) {
    return (int64_t)(uintptr_t)inet_ntoa(({ struct in_addr __neverd_record; uint32_t __neverd_piece0 = (uint32_t)(uintptr_t)(peer); __builtin_memcpy((unsigned char *)&__neverd_record + 0, &__neverd_piece0, 4); __neverd_record; }));
}
