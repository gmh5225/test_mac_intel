#include <capstone/capstone.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void require(int valid)
{
	if (!valid)
		exit(1);
}

int main(void)
{
	const uint8_t bytes[] = { 0x66, 0x0f, 0xfd, 0xc1 };
	const struct {
		cs_opt_type option;
		size_t value;
		cs_err expected;
	} cases[] = {
		{ CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT, CS_ERR_OK },
		{ CS_OPT_MODE, CS_MODE_64, CS_ERR_OK },
		{ CS_OPT_MODE, CS_MODE_16, CS_ERR_OK },
		{ CS_OPT_MODE, CS_MODE_32 | CS_MODE_X86_AMD, CS_ERR_OK },
		{ CS_OPT_MODE, CS_MODE_X86_INTEL | CS_MODE_X86_AMD, CS_ERR_OPTION },
		{ CS_OPT_SYNTAX, CS_OPT_SYNTAX_INTEL, CS_ERR_OK },
		{ CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT, CS_ERR_OK },
		{ CS_OPT_DETAIL, CS_OPT_OFF, CS_ERR_OK },
		{ CS_OPT_DETAIL, CS_OPT_ON, CS_ERR_OK },
		{ CS_OPT_MODE, CS_MODE_64, CS_ERR_OK },
		{ CS_OPT_SYNTAX, CS_OPT_SYNTAX_MASM, CS_ERR_OK },
		{ CS_OPT_MODE, CS_MODE_32, CS_ERR_OK },
		{ CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT, CS_ERR_OK },
	};
	csh handle;
	require(cs_open(CS_ARCH_X86, CS_MODE_32, &handle) == CS_ERR_OK);
	require(cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON) == CS_ERR_OK);
	cs_insn *insn = cs_malloc(handle);
	require(insn && insn->detail);
	cs_detail *detail = insn->detail;
	for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
		require(cs_option(handle, cases[i].option, cases[i].value) ==
			cases[i].expected);
		const uint8_t *cursor = bytes;
		size_t size = sizeof(bytes);
		uint64_t address = 0x401000;
		memset(detail, 0x55, sizeof(*detail));
		memset(insn, 0x55, sizeof(*insn));
		insn->detail = detail;
		insn->illegal = insn->is_alias = insn->usesAliasDetails = false;
		require(cs_disasm_iter(handle, &cursor, &size, &address, insn));
		require(size == 0 && cursor == bytes + sizeof(bytes) && address == 0x401004);
		require(insn->detail == detail);
		insn->detail = NULL;
		require(fwrite(insn, sizeof(*insn), 1, stdout) == 1);
		require(fwrite(detail, sizeof(*detail), 1, stdout) == 1);
		insn->detail = detail;
	}
	cs_free(insn, 1);
	return cs_close(&handle);
}

