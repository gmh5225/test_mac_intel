#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

static uint64_t counts[16];
void observe_packed_shape(unsigned kind)
{
    ++counts[kind];
}
__attribute__((destructor)) static void record_counts(void)
{
    const char *name = getenv("PACKED_ROW_COUNTS");
    if (!name) return;
    FILE *f = fopen(name, "w");
    if (!f) abort();
    for (unsigned i = 0; i < 16; ++i)
        fprintf(f, "%" PRIu64 "\n", counts[i]);
    if (fclose(f)) abort();
}

