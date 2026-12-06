/* Capstone Disassembly Engine */
/* SPDX-License-Identifier: BSD-3-Clause */
#include <capstone/capstone.h>
#include <stdio.h>

static bool check_mode(csh handle, cs_insn *insn, bool corev)
{
	/* Cover all seven CORE-V families and CV_INSERTR in DecoderTable32. */
	static const struct {
		uint8_t bytes[4];
		unsigned id;
	} cases[] = {
		{ { 0xab, 0x32, 0x73, 0x86 }, RISCV_INS_CV_ADDURNR },
		{ { 0x0b, 0xe0, 0x02, 0x00 }, RISCV_INS_CV_BEQIMM },
		{ { 0xdb, 0x02, 0x13, 0x00 }, RISCV_INS_CV_EXTRACT },
		{ { 0x0b, 0x35, 0x05, 0x40 }, RISCV_INS_CV_ELW },
		{ { 0xab, 0x32, 0x73, 0x90 }, RISCV_INS_CV_MAC },
		{ { 0x8b, 0x02, 0x03, 0x00 }, RISCV_INS_CV_LB },
		{ { 0xfb, 0x02, 0x73, 0x00 }, RISCV_INS_CV_ADD_H },
		{ { 0xab, 0x32, 0x73, 0x34 }, RISCV_INS_CV_INSERTR },
	};
	for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
		const uint8_t *cursor = cases[i].bytes;
		size_t size = sizeof(cases[i].bytes);
		uint64_t address = 0x1000;
		bool decoded = cs_disasm_iter(handle, &cursor, &size, &address,
					     insn);
		if ((decoded && insn->id == cases[i].id) != corev ||
		    cursor != cases[i].bytes + (decoded ? 4 : 0) ||
		    size != (decoded ? 0 : 4) ||
		    address != (decoded ? 0x1004u : 0x1000u)) {
			fprintf(stderr, "CORE-V mode %u, instruction ID %u, observed %u\n",
				(unsigned)corev, cases[i].id,
				decoded ? insn->id : 0);
			return false;
		}
	}
	return true;
}

int main(void)
{
	const cs_mode enabled = (cs_mode)(CS_MODE_RISCV32 | CS_MODE_RISCV_COREV);
	csh handle;
	if (cs_open(CS_ARCH_RISCV, CS_MODE_RISCV32, &handle) != CS_ERR_OK)
		return 1;
	cs_insn *insn = cs_malloc(handle);
	bool ok = insn != NULL;
	for (unsigned text = 0; ok && text <= 1; ++text) {
		ok = cs_option(handle, CS_OPT_TEXT, text ? CS_OPT_ON : CS_OPT_OFF) ==
			     CS_ERR_OK &&
		     check_mode(handle, insn, false) &&
		     cs_option(handle, CS_OPT_MODE, enabled) == CS_ERR_OK &&
		     check_mode(handle, insn, true) &&
		     cs_option(handle, CS_OPT_MODE, CS_MODE_RISCV32) == CS_ERR_OK &&
		     check_mode(handle, insn, false);
	}
	if (insn)
		cs_free(insn, 1);
	cs_close(&handle);
	return ok ? 0 : 1;
}
