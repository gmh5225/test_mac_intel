#include "arch/X86/X86Mapping.h"
#include "arch/X86/X86InstPrinterCommon.h"
#include "utils.h"
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#define GET_INSTRINFO_ENUM
#include "arch/X86/X86GenInstrInfo.inc"

static int compare(unsigned opcode, uint64_t sentinel)
{
	uint8_t expected[CS_X86_MAXIMUM_OPERAND_SIZE] = { 0 };
	uint64_t intel_flags = sentinel, att_flags = sentinel;
	const uint8_t *intel = X86_get_op_access(NULL, opcode, &intel_flags);
	const uint8_t *att = X86_get_att_op_access(opcode, &att_flags);
	unsigned n = 0;
	if (intel) {
		while (n < sizeof(expected) && intel[n])
			++n;
		for (unsigned i = 0; i < n; ++i) {
			uint8_t access = intel[i];
			if (access != CS_AC_IGNORE)
				expected[n - i - 1] = access;
		}
	}
	if (intel_flags != att_flags || memcmp(expected, att, sizeof(expected))) {
		fprintf(stderr, "Wrong AT&T operand permissions for opcode %u\n", opcode);
		return 1;
	}
	return 0;
}

int main(void)
{
	const unsigned extra[] = { X86_INSTRUCTION_LIST_END, UINT16_MAX, UINT32_MAX };
	for (unsigned pass = 0; pass != 2; ++pass) {
		uint64_t sentinel = pass ? UINT64_MAX : UINT64_C(0xa572e1c36840fe19);
		for (unsigned i = 0; i != X86_INSTRUCTION_LIST_END; ++i) {
			unsigned opcode = pass ? X86_INSTRUCTION_LIST_END - 1 - i : i;
			if (compare(opcode, sentinel))
				return 1;
		}
		for (unsigned i = 0; i != sizeof(extra) / sizeof(extra[0]); ++i)
			if (compare(extra[i], sentinel))
				return 1;
	}
	printf("%u\n", 2 * (X86_INSTRUCTION_LIST_END + 3));
	return 0;
}
