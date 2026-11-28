#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arch/X86/X86OutputOptions.h"

extern __typeof__(X86_decodeOutputMiss32) address_writer_base, address_writer_lane, address_writer_word;
static __typeof__(&X86_decodeOutputMiss32) selected = address_writer_base;
#ifdef COUNT_DISPATCH
static unsigned long long calls;
__attribute__((destructor)) static void report_calls(void)
{
	fprintf(stderr, "i386-reader-calls %llu\n", calls);
}
#endif

__attribute__((constructor)) static void select_reader(void)
{
	const char *name = getenv("TEST_I386_ADDRESS_READER");
	if (name && strcmp(name, "word") == 0)
		selected = address_writer_word;
	else if (name && strcmp(name, "lane") == 0)
		selected = address_writer_lane;
	else if (name && strcmp(name, "base") != 0)
		abort();
}

CS_PRESERVE_MOST bool __wrap_X86_decodeOutputMiss32(cs_struct *handle,
	const uint8_t *code, size_t size, cs_insn *record, uint16_t *length, bool batch)
{
#ifdef COUNT_DISPATCH
	calls++;
#endif
	return selected(handle, code, size, record, length, batch);
}

