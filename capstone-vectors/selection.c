#include <stdio.h>
#include <stdint.h>
#include "cs_priv.h"

static uint32_t state = 0x23d8a1ef;
static unsigned transitions, paths[4];

static uint32_t draw(void)
{
	state ^= state << 13;
	state ^= state >> 17;
	state ^= state << 5;
	return state;
}

static int check(csh handle)
{
	const cs_struct *h = (const cs_struct *)(uintptr_t)handle;
	unsigned expected = CS_ITER_FULL;
	if (!h->skipdata && h->arch == CS_ARCH_X86) {
		if (h->no_text && !h->detail_opt)
			expected = CS_ITER_SCAN;
		else if (!h->no_text && h->syntax == CS_OPT_SYNTAX_INTEL) {
			if (h->mode == CS_MODE_32)
				expected = CS_ITER_INTEL32;
			else if (h->mode == CS_MODE_64)
				expected = CS_ITER_INTEL64;
		}
	}
	if (expected != h->iter_record) {
		fprintf(stderr, "routing mismatch %u actual %u expected %u\n",
			transitions, (unsigned)h->iter_record, expected);
		return 0;
	}
	++paths[expected];
	++transitions;
	return 1;
}

int main(void)
{
	const struct { cs_arch arch; cs_mode mode; } shapes[] = {
		{ CS_ARCH_X86, CS_MODE_16 }, { CS_ARCH_X86, CS_MODE_32 },
		{ CS_ARCH_X86, CS_MODE_64 }, { CS_ARCH_AARCH64, 0 },
		{ CS_ARCH_ARM, CS_MODE_ARM }, { CS_ARCH_RISCV, CS_MODE_RISCV64 },
	};
	const cs_mode modes[] = { CS_MODE_16, CS_MODE_32, CS_MODE_64,
		CS_MODE_32 | CS_MODE_X86_AMD, CS_MODE_64 | CS_MODE_X86_INTEL,
		CS_MODE_64 | CS_MODE_X86_AMD | CS_MODE_X86_INTEL };
	const size_t syntaxes[] = { CS_OPT_SYNTAX_DEFAULT, CS_OPT_SYNTAX_INTEL,
		CS_OPT_SYNTAX_ATT, CS_OPT_SYNTAX_MASM, 0x137 };
	unsigned rejected = 0;
	for (unsigned n = 0; n < sizeof(shapes)/sizeof(*shapes); ++n) {
		csh handle = 0;
		if (cs_open(shapes[n].arch, shapes[n].mode, &handle) || !check(handle))
			return 2;
		for (unsigned i = 0; i < 32768; ++i) {
			uint32_t value = draw();
			cs_opt_type opt;
			size_t argument;
			switch (value % 6) {
			case 0: opt = CS_OPT_MODE; argument = shapes[n].arch == CS_ARCH_X86 ?
					modes[draw() % 6] : shapes[n].mode; break;
			case 1: opt = CS_OPT_SYNTAX; argument = syntaxes[draw() % 5]; break;
			case 2: opt = CS_OPT_SKIPDATA; argument = (draw() & 1) ? CS_OPT_ON : CS_OPT_OFF; break;
			case 3: opt = CS_OPT_DETAIL; argument = (draw() & 1) ? CS_OPT_ON : CS_OPT_OFF; break;
			case 4: opt = CS_OPT_TEXT; argument = (draw() & 1) ? CS_OPT_ON : CS_OPT_OFF; break;
			default: opt = CS_OPT_UNSIGNED; argument = (draw() & 1) ? CS_OPT_ON : CS_OPT_OFF; break;
			}
			rejected += cs_option(handle, opt, argument) != CS_ERR_OK;
			if (!check(handle)) return 3;
		}
		cs_close(&handle);
	}
	for (unsigned i = 0; i < 4; ++i) if (!paths[i]) return 4;
	if (!rejected) return 5;
	printf("%u %u %u %u %u %u\n", transitions, rejected,
		paths[0], paths[1], paths[2], paths[3]);
	return 0;
}
