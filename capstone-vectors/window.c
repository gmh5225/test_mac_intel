#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

static uint64_t edges[2];
static unsigned calls;

clock_t clock(void)
{
    static clock_t (*original)(void);
    if (!original)
        original = (clock_t (*)(void))dlsym(RTLD_NEXT, "clock");
    struct timespec ts;
    if (!original || calls >= 2 || clock_gettime(CLOCK_MONOTONIC, &ts))
        _exit(71);
    edges[calls++] = (uint64_t)ts.tv_sec * 1000000000 + ts.tv_nsec;
    return original();
}

__attribute__((destructor)) static void write_window(void)
{
    if (calls != 2 || edges[0] >= edges[1])
        _exit(72);
    FILE *file = fopen(getenv("BENCH_CLOCK_WINDOW"), "w");
    if (!file)
        _exit(73);
    fprintf(file, "%llu %llu\n", (unsigned long long)edges[0], (unsigned long long)edges[1]);
    if (fclose(file))
        _exit(74);
}
