#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

extern size_t __real_strlen(const char *);
extern size_t __real_strnlen(const char *, size_t);
extern cs_insn *__real_cs_malloc(csh);
extern clock_t __real_clock(void);

enum { capacity = 4096 };
struct record {
	uintptr_t site;
	unsigned op, field;
	uint64_t calls, bytes, short_names;
};
static struct record entries[capacity];
static unsigned clocks;
static const char *mnemonic, *operands;

cs_insn *__wrap_cs_malloc(csh h)
{
	cs_insn *record = __real_cs_malloc(h);
	if (record) {
		mnemonic = record->mnemonic;
		operands = record->op_str;
	}
	return record;
}

clock_t __wrap_clock(void)
{
	++clocks;
	return __real_clock();
}

static void count(uintptr_t site, unsigned op, const char *s, size_t length)
{
	if (clocks != 1)
		return;
	unsigned field = s == mnemonic ? 1 : s == operands ? 2 : 0;
	unsigned slot = (unsigned)((site >> 2) ^ (site >> 10) ^ op ^ field) % capacity;
	for (unsigned n = 0; n < capacity; ++n, slot = (slot + 1) % capacity) {
		struct record *e = &entries[slot];
		if (e->calls && (e->site != site || e->op != op || e->field != field))
			continue;
		e->site = site;
		e->op = op;
		e->field = field;
		++e->calls;
		e->bytes += length;
		e->short_names += length > 0 && length <= 4;
		return;
	}
	_Exit(91);
}

size_t __wrap_strlen(const char *s)
{
	const size_t n = __real_strlen(s);
	count((uintptr_t)__builtin_extract_return_addr(__builtin_return_address(0)), 0, s, n);
	return n;
}

size_t __wrap_strnlen(const char *s, size_t max)
{
	const size_t n = __real_strnlen(s, max);
	count((uintptr_t)__builtin_extract_return_addr(__builtin_return_address(0)), 1, s, n);
	return n;
}

__attribute__((destructor)) static void save(void)
{
	if (clocks != 2)
		_Exit(92);
	FILE *f = fopen(getenv("CS_LENGTH_REPORT"), "w");
	if (!f)
		_Exit(93);
	for (unsigned i = 0; i < capacity; ++i) {
		const struct record *e = &entries[i];
		if (e->calls)
			fprintf(f, "%" PRIxPTR " %u %u %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",
				e->site, e->op, e->field, e->calls, e->bytes, e->short_names);
	}
	if (fclose(f))
		_Exit(94);
}

