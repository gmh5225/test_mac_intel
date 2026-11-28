#include <stdlib.h>
#include "cs_priv.h"
#include "arch/X86/X86SimpleOutput.h"

extern __typeof__(X86_writeVex3Record64) __real_X86_writeVex3Record64;
static bool include_memory;

__attribute__((constructor)) static void choose_record(void)
{
	const char *choice = getenv("CS_MEASURE_MEMORY_RECORD");
	if (!choice || (choice[0] != '0' && choice[0] != '1') || choice[1])
		abort();
	include_memory = choice[0] == '1';
}

bool __wrap_X86_writeVex3Record64(cs_struct *handle, const uint8_t *code,
				  size_t size, cs_insn *insn, uint16_t *length,
				  const struct X86SimpleRegister regs[4][16])
{
	if (include_memory)
		return __real_X86_writeVex3Record64(handle, code, size, insn, length, regs);
	return X86_writeVexRegisterImmediate(handle, code, size, insn, length, regs, true);
}
