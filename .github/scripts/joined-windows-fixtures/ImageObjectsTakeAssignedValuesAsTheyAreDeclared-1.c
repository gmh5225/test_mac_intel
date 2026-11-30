#define _GNU_SOURCE 1
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */

/* neverd.image: 0x6020 .. 0x6028 */
unsigned char flags[8];
/* neverd.image: 0x6008 */
int64_t counter;
/* neverd.image: 0x6010 */
int32_t* cursor;

/* neverd.entry: 0x1200 */
int64_t count_value(void) {
    return counter;
}

/* neverd.entry: 0x1100 */
int32_t* cursor_value(void) {
    return cursor;
}

/* neverd.entry: 0x1000 */
int64_t configure(int64_t text, void* where) {
    optarg = (void*)(uintptr_t)text;
    counter = (uintptr_t)where;
    counter = (int64_t)(uintptr_t)stdin;
    cursor = (int32_t*)(uintptr_t)text;
    cursor = 0;
    *(uint32_t *)(uintptr_t)(&flags[0]) = 5;
    return (uint64_t)counter + (uint64_t)(*(int64_t *)(uintptr_t)(&flags[0]));
}
