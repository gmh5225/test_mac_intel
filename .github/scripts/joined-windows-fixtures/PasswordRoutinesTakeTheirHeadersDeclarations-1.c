#define _GNU_SOURCE 1
#include <pwd.h>
#include <stdint.h>

#include <pwd.h>

typedef struct passwd passwd;

/* neverd.entry: 0x1000 */
int64_t find_user(int64_t name) {
    return (int64_t)(uintptr_t)getpwnam((char*)(uintptr_t)name);
}
