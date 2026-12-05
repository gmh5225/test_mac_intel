#include "arch/X86/X86InstPrinterCommon.h"
#include "arch/X86/X86Mapping.h"
#include "cs_priv.h"
#include "utils.h"
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#define GET_INSTRINFO_ENUM
#include "arch/X86/X86GenInstrInfo.inc"

struct ATTFragmentAccess {
	uint64_t flags;
	uint8_t access[CS_X86_MAXIMUM_OPERAND_SIZE];
};
#include "arch/X86/X86GenATTFragmentAccess.inc"

int main(void)
{
	csh handle;
	unsigned int tagged = 0;
	if (cs_open(CS_ARCH_X86, CS_MODE_32, &handle))
		return 1;
	if (sizeof(OpInfo1) / sizeof(OpInfo1[0]) != X86_INSTRUCTION_LIST_END)
		return 2;
	for (unsigned id = 0; id < X86_INSTRUCTION_LIST_END; ++id) {
		const unsigned key = OpInfo1[id] >> 8;
		if (key < X86_ATT_FIRST_ACCESS)
			continue;
		unsigned index = key - X86_ATT_FIRST_ACCESS;
		if (index >= sizeof(att_fragment_access) / sizeof(att_fragment_access[0]))
			return 3;
		const struct ATTFragmentAccess *row = &att_fragment_access[index];
		uint64_t flags = 0x13579;
		const uint8_t *intel = X86_get_op_access((cs_struct *)(uintptr_t)handle, id, &flags);
		uint8_t expected[CS_X86_MAXIMUM_OPERAND_SIZE] = {0};
		if (!intel || flags != row->flags)
			return 4;
		unsigned count = 0;
		while (count < sizeof(expected) && intel[count])
			++count;
		if (count == sizeof(expected))
			return 5;
		for (unsigned i = 0; i < count; ++i) {
			uint8_t v = intel[count - i - 1];
			expected[i] = v == CS_AC_IGNORE ? 0 : v;
		}
		if (memcmp(expected, row->access, sizeof(expected)))
			return 6;
		++tagged;
	}
	if (cs_close(&handle))
		return 7;
	printf("%u\n", tagged);
	return 0;
}
