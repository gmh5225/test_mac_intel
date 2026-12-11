#include "arch/X86/X86Mapping.h"
#include <stdio.h>
#include <string.h>

#define GET_INSTRINFO_ENUM
#include "arch/X86/X86GenInstrInfo.inc"

extern void __real_X86_get_insn_id(cs_struct *, cs_insn *, unsigned int);

int main(void)
{
	const cs_mode modes[] = { CS_MODE_16, CS_MODE_32, CS_MODE_64, CS_MODE_64 | CS_MODE_X86_AMD,
				  CS_MODE_64 | CS_MODE_X86_INTEL };
	const size_t option[] = { CS_OPT_OFF, CS_OPT_ON, CS_OPT_DETAIL_REAL, CS_OPT_ON | CS_OPT_DETAIL_REAL };
	const unsigned samples = X86_INSTRUCTION_LIST_END + 3;
	unsigned long records = 0;
	for (unsigned m = 0; m < 5; ++m) {
		csh handle;
		if (cs_open(CS_ARCH_X86, modes[m], &handle))
			return 1;
		cs_struct *arch = (cs_struct *)(uintptr_t)handle;
		for (unsigned o = 0; o < 4; ++o) {
			if (cs_option(handle, CS_OPT_DETAIL, option[o]))
				return 2;
			for (unsigned state = 0; state < 12; ++state) {
				for (unsigned i = 0; i < samples; ++i) {
					const unsigned id = i == samples - 1 ? UINT32_MAX : i;
					cs_detail before[2];
					cs_insn pair[2];
					memset(pair, 0, sizeof(pair));
					memset(before, state & 1 ? 0xa5 : 0, sizeof(before));
					for (unsigned copy = 0; copy < 2; ++copy) {
						before[copy].x86.addr_size = 2u << (state % 3);
						before[copy].x86.operands[0].imm = state % 2 ? 42 : -78;
						pair[copy].id = UINT32_C(0x12345678);
						if (state < 8)
							pair[copy].detail = &before[copy];
					}
					__real_X86_get_insn_id(arch, &pair[0], id);
					X86_get_insn_id(arch, &pair[1], id);
					pair[0].detail = pair[1].detail = NULL;
					if (memcmp(&pair[0], &pair[1], sizeof(pair[0])) ||
					    memcmp(&before[0], &before[1], sizeof(before[0]))) {
						fprintf(stderr, "Detail mapping mismatch on opcode %u in mode %u\n", id, modes[m]);
						return 3;
					}
					++records;
				}
			}
		}
		cs_close(&handle);
	}
	printf("%lu\n", records);
	return 0;
}

