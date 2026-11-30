/* Limit Callgrind collection to the timed interval of the unmodified benchmark. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <valgrind/callgrind.h>

clock_t clock(void)
{
	static clock_t (*real_clock)(void);
	static unsigned reads;
	static uintptr_t start;
	if (!real_clock)
		real_clock = (clock_t (*)(void))dlsym(RTLD_NEXT, "clock");
	if (!real_clock)
		abort();
	uintptr_t caller = (uintptr_t)__builtin_extract_return_addr(
		__builtin_return_address(0));
	if (!((caller >= MAIN_LOW && caller < MAIN_HIGH) ||
	      (caller >= CLOCK_LOW && caller < CLOCK_HIGH)))
		return real_clock();
	++reads;
	if (reads == 1) {
		clock_t sample = real_clock();
		start = caller;
		CALLGRIND_ZERO_STATS;
		CALLGRIND_TOGGLE_COLLECT;
		return sample;
	}
	if (reads == 2)
		CALLGRIND_TOGGLE_COLLECT;
	const char *path = getenv("CAPSTONE_INTERVAL_RECEIPT");
	if (path) {
		FILE *file = fopen(path, "w");
		if (!file)
			abort();
		fprintf(file, "%u %" PRIxPTR " %" PRIxPTR "\n", reads, start,
			caller);
		fclose(file);
	}
	return real_clock();
}

