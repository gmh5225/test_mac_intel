#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static char a[8192], b[8192];
static uint64_t now(void) {
    struct timespec time;
    if (clock_gettime(CLOCK_MONOTONIC,&time)) abort();
    return (uint64_t)time.tv_sec * 1000000000 + time.tv_nsec;
}
int main(int argc,char **argv) {
    if (argc!=2) return 2;
    memset(b,91,sizeof b);
    const int copy=argv[1][0]=='c';
    const uint64_t end=now()+650000000;
    (void)clock();
    do {
        for (int i=0;i<512;++i) {
            if (copy) memcpy(a,b,sizeof a);
            else memset(a,91,sizeof a);
        }
    } while (now()<end);
    (void)clock();
    return a[0]!=91 || a[sizeof a-1]!=91;
}
