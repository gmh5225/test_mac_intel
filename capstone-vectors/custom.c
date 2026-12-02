#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned expected;
static unsigned observed;
static int wrong;

static int record_format(char *out, size_t n, const char *format, va_list args)
{
	if (format[0] == '$') {
		va_list copy;
		va_copy(copy, args);
		if (expected <= 9) {
			if (strcmp(format, "$%" PRIu64) || va_arg(copy, uint64_t) != expected)
				wrong = 1;
		} else if (strcmp(format, "$0x%x") || va_arg(copy, unsigned int) != expected) {
			wrong = 1;
		}
		va_end(copy);
		++observed;
	}
	return vsnprintf(out, n, format, args);
}

int main(void)
{
	cs_opt_mem mem = { malloc, calloc, realloc, free, record_format };
	if (cs_option(0, CS_OPT_MEM, (size_t)&mem) != CS_ERR_OK) return 2;
	const cs_mode modes[] = { CS_MODE_16, CS_MODE_32, CS_MODE_64 };
	const unsigned values[] = { 0, 1, 8, 9, 10, 18, 171, 255, 42330, 65535 };
	for (unsigned m = 0; m != 3; ++m) {
		csh handle;
		if (cs_open(CS_ARCH_X86, modes[m], &handle) ||
		    cs_option(handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT) ||
		    cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON))
			return 2;
		for (unsigned op = 0; op != 2; ++op) {
			for (unsigned i = 0; i != sizeof(values)/sizeof(values[0]); ++i) {
				expected = values[i];
				uint8_t bytes[] = { op ? 0xca : 0xc2, (uint8_t)expected, (uint8_t)(expected >> 8) };
				cs_insn *insn = NULL;
				unsigned before = observed;
				if (cs_disasm(handle, bytes, sizeof(bytes), 0, 1, &insn) != 1) return 3;
				if (before + 1 != observed || wrong) {
					fprintf(stderr, "mode %u opcode %02x value %u format observed %u wrong %d\n", (unsigned)modes[m], bytes[0], expected, observed - before, wrong);
					return 4;
				}
				cs_free(insn, 1);
			}
		}
		cs_close(&handle);
	}
	return observed == 60 ? 0 : 5;
}

