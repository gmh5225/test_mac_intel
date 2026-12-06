#include <capstone/capstone.h>
#include "arch/X86/X86ScanAdapter.h"
#include <stdint.h>
#include <stdio.h>

extern bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);

int main(void)
{
	static const uint8_t bytes[] = {
		0x66, 0x0f, 0xfd, 0xc1, 0xc5, 0xfd, 0x72, 0xe4, 0xff,
		0x83, 0xf8, 0x01, 0x75, 0x01, 0x6a, 0x80, 0xc2, 0xfe, 0xff
	};
	csh handle;
	if (cs_open(CS_ARCH_X86, CS_MODE_32, &handle) ||
	    cs_option(handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT) ||
	    cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON))
		return 1;
	cs_insn *insn = cs_malloc(handle);
	if (!insn)
		return 2;
	const uint8_t *code = bytes;
	size_t size = sizeof(bytes);
	uint64_t address = UINT64_C(0xfffffff0);
	unsigned count = 0;
	while (X86_disasmIterText(handle, &code, &size, &address, insn)) {
		printf("%u %s %s %u\n", insn->id, insn->mnemonic, insn->op_str, insn->detail->x86.op_count);
		++count;
	}
	cs_free(insn, 1);
	if (size || count != 6)
		return 3;
	uint32_t records[8];
	if (cs_option(handle, CS_OPT_DETAIL, CS_OPT_OFF) ||
	    cs_option(handle, CS_OPT_TEXT, CS_OPT_OFF))
		return 4;
	const X86ScanBatchResult scan = X86_scanNativeBatch(
		handle, bytes, sizeof(bytes), UINT64_C(0xfffffff0), records, 8);
	if (scan.count != 6 || scan.bytes != sizeof(bytes))
		return 5;
	for (size_t i = 0; i < scan.count; ++i)
		printf("%u\n", records[i]);
	return cs_close(&handle);
}

