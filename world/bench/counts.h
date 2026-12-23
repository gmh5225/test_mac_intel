#ifndef WORLD_COUNTS_H
#define WORLD_COUNTS_H
#include <stdint.h>
struct counts {
	uint64_t ok, bad, sum;
};
enum { SCAN = 0, OPERANDS = 1, FORMAT = 2, DETAIL = 3 };
#endif
