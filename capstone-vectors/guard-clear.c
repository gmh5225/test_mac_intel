#include <capstone/capstone.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

extern void measured_clear_detail(void *);
int main(void)
{
    enum { extent = offsetof(cs_detail, x86) + sizeof(cs_x86) };
    unsigned char buffer[extent + 130];
    for (size_t offset = 1; offset <= 128; ++offset) {
        memset(buffer, 0xab, sizeof(buffer));
        measured_clear_detail(buffer + offset);
        for (size_t i = 0; i < sizeof(buffer); ++i) {
            unsigned char expected = i >= offset && i - offset < extent ? 0 : 0xab;
            if (buffer[i] != expected)
                return 1;
        }
    }
    puts("128");
    return 0;
}
