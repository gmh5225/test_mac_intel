#define _GNU_SOURCE
#include <inttypes.h>
#include <link.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static uintptr_t sites[1024];
static uint64_t counts[1024];
static size_t site_count;
extern size_t __real_strlen(const char *);

size_t __wrap_strlen(const char *value)
{
    uintptr_t site = (uintptr_t)__builtin_extract_return_addr(__builtin_return_address(0));
    size_t i = 0;
    while (i < site_count && sites[i] != site)
        ++i;
    if (i == site_count) {
        if (i == sizeof(sites) / sizeof(sites[0]))
            abort();
        sites[site_count++] = site;
    }
    ++counts[i];
    return __real_strlen(value);
}

__attribute__((destructor)) static void report_sites(void)
{
    for (size_t i = 0; i < site_count; ++i)
        fprintf(stderr, "strlen-site %jx %" PRIu64 "\n", (uintmax_t)sites[i], counts[i]);
}

