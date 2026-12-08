#include "text-size.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>

int main(void)
{
    const size_t page = (size_t)sysconf(_SC_PAGESIZE);
    unsigned char *map = mmap(NULL, 2 * page, PROT_READ | PROT_WRITE,
                              MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (map == MAP_FAILED || mprotect(map + page, page, PROT_NONE))
        return 2;
    for (size_t capacity = 32; capacity <= 160; capacity += 128) {
        for (size_t offset = 0; offset < 64; ++offset) {
            char *field = (char *)(map + page - capacity - offset);
            for (size_t n = 0; n <= capacity; ++n) {
                memset(field, 0xa5, capacity);
                if (n < capacity)
                    field[n] = 0;
                if (x86TextSize(field, capacity) != n)
                    return 3;
                if (n + 4 < capacity) {
                    field[n + 1] = 0x7f;
                    field[n + 2] = 0;
                    if (x86TextSize(field, capacity) != n)
                        return 4;
                }
            }
        }
    }
    if (munmap(map, 2 * page))
        return 5;
    puts("Verified first zero at all 194 positions across 64 alignments");
}
