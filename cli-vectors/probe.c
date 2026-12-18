#include "arch/X86/X86Mapping.h"
#include "arch/X86/X86InstPrinterCommon.h"
#include "utils.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

#define GET_INSTRINFO_ENUM
#include "arch/X86/X86GenInstrInfo.inc"

#ifdef CHECK_ATT_QUERY
extern const uint8_t *X86_ATT_lookupOpcodeAccess(cs_struct *, unsigned int, uint64_t *);
#define ACCESS X86_ATT_lookupOpcodeAccess
#else
#define ACCESS X86_get_op_access
#endif

static int emit(cs_struct *h, unsigned int id, uint64_t initial)
{
	uint64_t flags = initial;
	const uint8_t *access = ACCESS(h, id, &flags);
	uint8_t row[1 + sizeof(flags) + CS_X86_MAXIMUM_OPERAND_SIZE] = { 0 };
	row[0] = access != NULL;
	for (unsigned i = 0; i < sizeof(flags); ++i)
		row[1 + i] = (uint8_t)(flags >> (8 * i));
	if (access) {
		unsigned i = 0;
		for (; i < CS_X86_MAXIMUM_OPERAND_SIZE && access[i]; ++i)
			row[1 + sizeof(flags) + i] = access[i];
		if (i == CS_X86_MAXIMUM_OPERAND_SIZE)
			return 1;
	} else if (flags != initial)
		return 2;
	return fwrite(row, 1, sizeof(row), stdout) != sizeof(row);
}

int main(void)
{
	const unsigned bounds[] = { X86_INSTRUCTION_LIST_END, UINT16_MAX, UINT_MAX };
	const cs_mode modes[] = { CS_MODE_16, CS_MODE_32, CS_MODE_64 };
	for (unsigned mode = 0; mode <= ARR_SIZE(modes); ++mode) {
		csh handle = 0;
		if (mode && cs_open(CS_ARCH_X86, modes[mode-1], &handle))
			return 3;
		if (mode) {
			const uint8_t buf[] = { 0x90, 0x0f, 0xc8 };
			cs_insn *insn;
			size_t n = cs_disasm(handle, buf, sizeof(buf), 0, 0, &insn);
			if (!n)
				return 4;
			cs_free(insn, n);
		}
		cs_struct *h = (cs_struct *)(uintptr_t)handle;
		for (unsigned pass = 0; pass < 2; ++pass) {
			uint64_t seed = pass ? UINT64_C(0xfa851204983703ef) : 0;
			for (unsigned i = 0; i < X86_INSTRUCTION_LIST_END; ++i)
				if (emit(h, pass ? X86_INSTRUCTION_LIST_END - 1 - i : i, seed))
					return 5;
			for (unsigned i = 0; i < ARR_SIZE(bounds); ++i)
				if (emit(h, bounds[i], seed))
					return 6;
		}
		if (mode && cs_close(&handle))
			return 7;
	}
	return ferror(stdout) ? 8 : 0;
}

