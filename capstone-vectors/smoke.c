#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static volatile uint64_t state = 1;

__attribute__((noinline)) static uint64_t burn(uint64_t input)
{
    for (unsigned i = 0; i < 180000000; ++i)
        input = input * UINT64_C(6364136223846793005) + (input >> 29) + i;
    return input;
}

__attribute__((noinline)) static void call_burn(void)
{
    state = burn(state);
}

int main(int argc, char **argv)
{
    if (argc != 2)
        return 1;
    int active = atoi(argv[1]);
    if (!active)
        call_burn();
    clock_t a = clock();
    if (active)
        call_burn();
    clock_t b = clock();
    printf("%lld %llu\n", (long long)(b - a), (unsigned long long)state);
    return 0;
}

