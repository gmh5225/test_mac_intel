/* Compare observable allocation requests, failure behavior and frees while opening x86. */
#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned request, fail_at;
static struct allocation { void *ptr; unsigned slot; } allocated[12];
static unsigned count;
static void *remember(void *p)
{
	if (p) {
		if (count == sizeof(allocated) / sizeof(allocated[0]))
			abort();
		allocated[count++] = (struct allocation){ p, request };
	}
	return p;
}
static void *CAPSTONE_API hook_malloc(size_t size)
{
	printf(" m%zu", size);
	return ++request == fail_at ? NULL : remember(malloc(size));
}
static void *CAPSTONE_API hook_calloc(size_t n, size_t size)
{
	printf(" c%zux%zu", n, size);
	return ++request == fail_at ? NULL : remember(calloc(n, size));
}
static void *CAPSTONE_API hook_realloc(void *ptr, size_t size)
{
	printf(" r%zu", size);
	return ++request == fail_at ? NULL : realloc(ptr, size);
}
static void CAPSTONE_API hook_free(void *p)
{
	unsigned slot = 0;
	for (unsigned i = 0; i < count; i++) {
		if (allocated[i].ptr == p && p) {
			slot = allocated[i].slot;
			allocated[i].ptr = NULL;
			break;
		}
	}
	printf(" f%d", p ? (int)slot : -1);
	free(p);
}
int main(void)
{
	const cs_mode modes[] = { CS_MODE_16, CS_MODE_32, CS_MODE_64 };
	for (unsigned mask = 1; mask < 16; mask++) {
		cs_opt_mem hooks = { (mask & 1) ? hook_malloc : malloc,
			(mask & 2) ? hook_calloc : calloc,
			(mask & 4) ? hook_realloc : realloc, (mask & 8) ? hook_free : free,
			vsnprintf };
		if (cs_option(0, CS_OPT_MEM, (size_t)&hooks) != CS_ERR_OK)
			return 1;
		for (unsigned k = 0; k < sizeof(modes)/sizeof(modes[0]); k++) {
			for (fail_at = 0; fail_at <= 5; fail_at++) {
				request = count = 0;
				csh handle = 0;
				printf("%u %u %u", mask, (unsigned)modes[k], fail_at);
				cs_err rc = cs_open(CS_ARCH_X86, modes[k], &handle);
				printf(" o%d/%d", (int)rc, handle != 0);
				if (!rc && cs_close(&handle) != CS_ERR_OK)
					return 2;
				putchar('\n');
			}
		}
	}
	return 0;
}

