/* SPDX-License-Identifier: BSD-3-Clause */
#include "arch/X86/X86Mapping.h"
#include <stdio.h>
#include <string.h>

CAPSTONE_INTERNAL void __real_X86_get_insn_id(cs_struct *, cs_insn *, unsigned int);

int main(void)
{
	const cs_mode modes[] = {
		CS_MODE_16, CS_MODE_32, CS_MODE_64, CS_MODE_16 | CS_MODE_32,
		CS_MODE_16 | CS_MODE_64, CS_MODE_32 | CS_MODE_64,
		CS_MODE_16 | CS_MODE_32 | CS_MODE_64,
	};
	const cs_opt_value options[] = { CS_OPT_OFF, CS_OPT_ON, CS_OPT_DETAIL_REAL };
	csh h;
	if (cs_open(CS_ARCH_X86, CS_MODE_64, &h))
		return 1;
	cs_struct *handle = (cs_struct *)(uintptr_t)h;
	size_t comparisons = 0;
	for (size_t i = 0; i < sizeof(modes) / sizeof(modes[0]); ++i) {
		if (cs_option(h, CS_OPT_MODE, modes[i]))
			return 2;
		for (size_t j = 0; j < sizeof(options) / sizeof(options[0]); ++j) {
			if (cs_option(h, CS_OPT_DETAIL, options[j]))
				return 3;
			for (unsigned int id = 0; id <= 65535; ++id) {
				cs_detail a, b;
				cs_insn x = { 0 }, y = { 0 };
				x.id = y.id = 0xbeef;
				memset(&a, 0x5a, sizeof(a));
				/* Both mapper entries run after x86 owns a cleared detail record. */
				memset(&a, 0, offsetof(cs_detail, x86) + sizeof(cs_x86));
				a.x86.addr_size = (i & 1) ? 2 : 8;
				a.x86.operands[0].imm = (j & 1) ? -78 : 0;
				memcpy(&b, &a, sizeof(b));
				x.detail = &a;
				y.detail = &b;
				__real_X86_get_insn_id(handle, &x, id);
				X86_get_insn_id(handle, &y, id);
				if (x.id != y.id || memcmp(&a, &b, sizeof(a))) {
					fprintf(stderr, "mapping mismatch at mode %u detail %u opcode %u\n",
						(unsigned)modes[i], (unsigned)options[j], id);
					return 4;
				}
				++comparisons;
			}
		}
	}
	if (cs_close(&h))
		return 5;
	printf("%zu\n", comparisons);
}
