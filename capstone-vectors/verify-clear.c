#define _GNU_SOURCE
#include <capstone/capstone.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

extern void X86_clearScalarDetail(cs_detail *detail);

int main(void)
{
	const size_t page = sysconf(_SC_PAGESIZE);
	const size_t len = offsetof(cs_detail, x86) + sizeof(cs_x86);
	unsigned char *buf = mmap(NULL, page * 4, PROT_NONE,
				  MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
	if (page != 4096 || len != 624 || page < sizeof(cs_detail) ||
	    buf == MAP_FAILED || mprotect(buf + page, page * 2, PROT_READ | PROT_WRITE))
		return 1;
	unsigned char *data = buf + page;
	size_t tested = 0;
	for (size_t off = 0; off <= 2 * page - sizeof(cs_detail); off += _Alignof(cs_detail)) {
		memset(data, 0xa5, page * 2);
		X86_clearScalarDetail((cs_detail *)(data + off));
		for (size_t i = 0; i < page * 2; ++i) {
			unsigned char expect = (i >= off && i < off + len) ? 0 : 0xa5;
			if (data[i] != expect)
				return 2;
		}
		++tested;
	}
	if (munmap(buf, 4 * page))
		return 3;
	printf("%zu %zu %zu %zu %d\n", tested, len, sizeof(cs_detail),
	       (size_t)_Alignof(cs_detail), !!__builtin_cpu_supports("avx2"));
	return 0;
}
