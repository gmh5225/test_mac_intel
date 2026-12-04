#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <valgrind/callgrind.h>

static unsigned edges;
static clock_t (*libc_clock)(void);
clock_t clock(void)
{
	if (!libc_clock) {
		libc_clock = (clock_t (*)(void))dlsym(RTLD_NEXT, "clock");
		if (!libc_clock) _exit(82);
	}
	clock_t value = libc_clock();
	if (RUNNING_ON_VALGRIND) {
		++edges;
		if (edges == 1) {
			CALLGRIND_START_INSTRUMENTATION;
			CALLGRIND_ZERO_STATS;
		} else if (edges == 2) {
			CALLGRIND_DUMP_STATS_AT("Timed decoder traversal");
			CALLGRIND_STOP_INSTRUMENTATION;
		} else _exit(83);
	}
	return value;
}
__attribute__((destructor)) static void check_edges(void)
{
	if (RUNNING_ON_VALGRIND) {
		if (edges != 2) _exit(84);
		fputs("decoder-profile-edges=2\n", stderr);
	}
}


#include <link.h>
#include <inttypes.h>
static int locate_main(struct dl_phdr_info *info, size_t size, void *data)
{
    (void)size;
    (void)data;
    if (!info->dlpi_name || !*info->dlpi_name)
        fprintf(stderr, "main-load-bias=%jx\n", (uintmax_t)info->dlpi_addr);
    return 0;
}
__attribute__((constructor)) static void record_elf_bias(void)
{
    dl_iterate_phdr(locate_main, NULL);
}
