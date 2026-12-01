#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static char dst[8192], src[8192];
static volatile size_t sink;
static uint64_t now(void)
{
    struct timespec t;
    if (clock_gettime(CLOCK_MONOTONIC, &t)) abort();
    return (uint64_t)t.tv_sec * 1000000000 + t.tv_nsec;
}
__attribute__((noinline)) static void measure_clear(void)
{
    for (unsigned i=0;i<512;++i) {
        __asm__ volatile ("" ::: "memory");
        memset(dst, 91, sizeof dst);
    }
}
__attribute__((noinline)) static void measure_copy(void)
{
    for (unsigned i=0;i<512;++i) {
        __asm__ volatile ("" ::: "memory");
        memcpy(dst, src, sizeof dst);
    }
}
__attribute__((noinline)) static void measure_len(void)
{
    for (unsigned i=0;i<512;++i) {
        __asm__ volatile ("" ::: "memory");
        sink += strlen(src);
    }
}
int main(int argc, char **argv)
{
    if (argc!=2) return 2;
    memset(src,91,sizeof src-1);
    uint64_t end=now()+650000000;
    (void)clock();
    do {
        if (argv[1][0]=='m') measure_clear();
        else if (argv[1][0]=='c') measure_copy();
        else measure_len();
    } while (now()<end);
    (void)clock();
    if (argv[1][0]=='l') return sink==0;
    return dst[0]!=91;
}

