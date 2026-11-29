#include <capstone/capstone.h>
#include <inttypes.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>

extern void *__real_calloc(size_t count, size_t width);
extern cs_err __real_cs_open(cs_arch arch, cs_mode mode, csh *handle);
extern cs_insn *__real_cs_malloc(csh handle);

/* The native driver has one handle and one instruction record. Observe its
 * first calloc during cs_open and vary only the capacity of that allocation. */
static int opening, trace;
static size_t requested, take;
static void *allocation;
void *__wrap_calloc(size_t count, size_t width)
{
	if (!opening || allocation)
		return __real_calloc(count, width);
	if (count != 1 || (take && take < width))
		abort();
	requested = width;
	allocation = __real_calloc(1, take ? take : width);
	return allocation;
}
cs_err __wrap_cs_open(cs_arch arch, cs_mode mode, csh *handle)
{
	const char *bytes = getenv("HANDLE_BYTES"), *log = getenv("HANDLE_LOG");
	if (!bytes || !log || opening || allocation)
		abort();
	take = (size_t)strtoul(bytes, NULL, 10);
	trace = *log == '1';
	opening = 1;
	cs_err err = __real_cs_open(arch, mode, handle);
	opening = 0;
	if (err || !allocation || (uintptr_t)allocation != (uintptr_t)*handle)
		abort();
	return err;
}
cs_insn *__wrap_cs_malloc(csh handle)
{
	cs_insn *record = __real_cs_malloc(handle);
	if (!record || (uintptr_t)handle != (uintptr_t)allocation)
		abort();
	if (trace)
		fprintf(stderr, "%zu %zu %" PRIuPTR " %" PRIuPTR " %" PRIuPTR "\n",
			requested, malloc_usable_size(allocation), (uintptr_t)handle,
			(uintptr_t)record, (uintptr_t)record->detail);
	return record;
}
