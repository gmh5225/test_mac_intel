#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

extern bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);

struct change {
	cs_opt_type option;
	size_t value;
};

static void digest(uint64_t *hash, const void *data, size_t size)
{
	const uint8_t *bytes = data;
	for (size_t i = 0; i < size; ++i)
		*hash = (*hash ^ bytes[i]) * UINT64_C(1099511628211);
}

int main(void)
{
	static const struct change options[] = {
		{ CS_OPT_TEXT, CS_OPT_ON }, { CS_OPT_TEXT, CS_OPT_OFF },
		{ CS_OPT_MODE, CS_MODE_16 }, { CS_OPT_MODE, CS_MODE_32 },
		{ CS_OPT_MODE, CS_MODE_64 },
		{ CS_OPT_MODE, CS_MODE_32 | CS_MODE_X86_AMD },
		{ CS_OPT_MODE, CS_MODE_64 | CS_MODE_X86_INTEL },
		{ CS_OPT_MODE, CS_MODE_64 | CS_MODE_X86_INTEL | CS_MODE_X86_AMD },
		{ CS_OPT_SYNTAX, CS_OPT_SYNTAX_DEFAULT },
		{ CS_OPT_SYNTAX, CS_OPT_SYNTAX_INTEL },
		{ CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT }, { CS_OPT_SYNTAX, CS_OPT_SYNTAX_MASM },
		{ CS_OPT_SYNTAX, 0x7fffffff }, { CS_OPT_DETAIL, CS_OPT_OFF },
		{ CS_OPT_DETAIL, CS_OPT_ON }, { CS_OPT_DETAIL, CS_OPT_ON | CS_OPT_DETAIL_REAL },
		{ CS_OPT_SKIPDATA, CS_OPT_OFF }, { CS_OPT_SKIPDATA, CS_OPT_ON },
		{ CS_OPT_UNSIGNED, CS_OPT_OFF }, { CS_OPT_UNSIGNED, CS_OPT_ON },
	};
	static const cs_mode modes[] = { CS_MODE_16, CS_MODE_32, CS_MODE_64 };
	static const struct { uint8_t bytes[12], size; } samples[] = {
		{ { 0x8b, 0x05, 0x78, 0x56, 0x34, 0x12 }, 6 },
		{ { 0xf3, 0x0f, 0x10, 0x44, 0x24, 0x10 }, 6 },
		{ { 0xc5, 0xf9, 0x6f, 0x0c, 0x24 }, 5 },
		{ { 0xff, 0x4d, 0xfc }, 3 }, { { 0x66,0x89,0xd8 }, 3 },
		{ { 0x40,0x83,0xc0,0x01 }, 4 }, { { 0x90 }, 1 },
	};
	for (unsigned fixed = 0; fixed < 2; ++fixed) {
		uint64_t h = UINT64_C(14695981039346656037), count = 0, failures = 0, changes = 0;
		for (unsigned m = 0; m < 3; ++m) {
			csh handle;
			if (cs_open(CS_ARCH_X86, modes[m], &handle) != CS_ERR_OK) return 2;
			const unsigned n = sizeof(options) / sizeof(options[0]);
			for (unsigned i = 0; i < n; ++i) for (unsigned j = 0; j < n; ++j) {
				const struct change pair[] = { options[i], options[j] };
				for (unsigned k = 0; k < 2; ++k) {
					const cs_err err = cs_option(handle, pair[k].option, pair[k].value);
					digest(&h, &err, sizeof(err)); failures += err != CS_ERR_OK; ++changes;
				}
				for (unsigned s = 0; s < sizeof(samples) / sizeof(samples[0]); ++s) {
					for (unsigned span = 0; span < 3; ++span) {
						const uint8_t *first = samples[s].bytes, *cursor = first;
						size_t size = span == 2 ? samples[s].size : span;
						uint64_t addr = UINT64_MAX - 9;
						cs_insn insn; cs_detail detail;
						memset(&insn, 0, sizeof(insn));
						memset(insn.bytes, (uint8_t)(i+j+s), sizeof(insn.bytes));
						memset(&detail, 0, sizeof(detail));
						insn.detail = fixed ? &detail : NULL;
						bool ok = cs_disasm_iter(handle, &cursor, &size, &addr, &insn);
						uint64_t state[] = { ok, (uint64_t)(cursor-first), size, addr,
								     cs_errno(handle), insn.detail != NULL };
						insn.detail = NULL;
						digest(&h, state, sizeof(state)); digest(&h, &insn, sizeof(insn));
						digest(&h, &detail, sizeof(detail)); ++count;
					}
				}
			}
			if (cs_close(&handle) != CS_ERR_OK) return 3;
		}
		printf("%u %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n", fixed, changes, failures, count, h);
	}
	return 0;
}

