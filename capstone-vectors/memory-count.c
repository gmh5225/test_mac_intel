#include <stdio.h>
#include <stdlib.h>
unsigned long long memory_tests[2];
__attribute__((destructor)) static void write_counts(void)
{
    const char *path = getenv("CAPSTONE_MEMORY_TEST_COUNTS");
    if (path) {
        FILE *f = fopen(path,"w"); if (!f) abort();
        fprintf(f,"%llu %llu\n",memory_tests[0],memory_tests[1]); fclose(f);
    }
}
