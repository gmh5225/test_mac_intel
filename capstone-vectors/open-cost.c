#define _POSIX_C_SOURCE 200809L
#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static uint64_t ns(clockid_t id)
{
	struct timespec now;
	if (clock_gettime(id, &now))
		exit(3);
	return (uint64_t)now.tv_sec * UINT64_C(1000000000) + now.tv_nsec;
}
int main(int argc, char **argv)
{
	unsigned cycles = argc == 2 ? (unsigned)strtoul(argv[1], NULL, 10) : 0;
	if (!cycles)
		return 2;
	unsigned count = 0;
	const cs_mode modes[] = { CS_MODE_16, CS_MODE_32, CS_MODE_64 };
	uint64_t cpu = ns(CLOCK_PROCESS_CPUTIME_ID), wall = ns(CLOCK_MONOTONIC);
	for (unsigned i = 0; i < cycles; ++i)
		for (unsigned j = 0; j < sizeof(modes) / sizeof(modes[0]); ++j) {
			csh handle;
			if (cs_open(CS_ARCH_X86, modes[j], &handle) ||
			    cs_close(&handle) || handle)
				return 4;
			++count;
		}
	cpu = ns(CLOCK_PROCESS_CPUTIME_ID) - cpu;
	wall = ns(CLOCK_MONOTONIC) - wall;
	printf("%"PRIu64" %"PRIu64" %u\n", cpu, wall, count);
	return 0;
}
