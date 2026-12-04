/* Capstone Disassembly Engine */
/* SPDX-License-Identifier: BSD-3-Clause */
#include <capstone/capstone.h>
#include <stdio.h>

static bool check_immediates(csh handle, cs_insn *insn, bool detail)
{
	/* Encodings for rd=t0 and rs1=t1. The last immediate of BITREV is 1. */
	static const struct {
		unsigned id;
		uint32_t word;
		unsigned bits;
	} cases[] = {
		{ RISCV_INS_CV_SRL_SCI_B, 0x400372fb, 3 },
		{ RISCV_INS_CV_SRL_SCI_H, 0x400362fb, 4 },
		{ RISCV_INS_CV_SRA_SCI_B, 0x480372fb, 3 },
		{ RISCV_INS_CV_SRA_SCI_H, 0x480362fb, 4 },
		{ RISCV_INS_CV_SLL_SCI_B, 0x500372fb, 3 },
		{ RISCV_INS_CV_SLL_SCI_H, 0x500362fb, 4 },
		{ RISCV_INS_CV_BITREV, 0xc01312db, 2 },
	};

	for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
		bool bitrev = cases[i].id == RISCV_INS_CV_BITREV;
		for (unsigned imm = 0; imm < (bitrev ? 32u : 64u); ++imm) {
			/* The shifts encode bit zero above bits five to one. */
			uint32_t field = bitrev ? imm << 25 :
						  (imm & 1) << 25 |
							  (imm >> 1) << 20;
			uint32_t word = cases[i].word | field;
			uint8_t bytes[] = { (uint8_t)word, (uint8_t)(word >> 8),
					    (uint8_t)(word >> 16),
					    (uint8_t)(word >> 24) };
			const uint8_t *cursor = bytes;
			size_t size = sizeof(bytes);
			uint64_t address = 0x1000;
			bool valid = imm < (1u << cases[i].bits);
			bool decoded = cs_disasm_iter(handle, &cursor, &size,
						      &address, insn);
			if (decoded != valid ||
			    (valid && insn->id != cases[i].id) ||
			    cursor != bytes + (valid ? 4 : 0) ||
			    size != (valid ? 0 : 4) ||
			    address != (valid ? 0x1004u : 0x1000u)) {
				fprintf(stderr,
					"Unexpected decode for %08x, immediate %u\n",
					word, imm);
				return false;
			}
			if (valid && detail) {
				const cs_riscv *rv = &insn->detail->riscv;
				if (rv->op_count != (bitrev ? 4 : 3) ||
				    rv->operands[2].type != RISCV_OP_IMM ||
				    rv->operands[2].imm != imm ||
				    (bitrev &&
				     (rv->operands[3].type != RISCV_OP_IMM ||
				      rv->operands[3].imm != 1)))
					return false;
			}
		}
	}
	return true;
}

int main(void)
{
	csh handle;
	if (cs_open(CS_ARCH_RISCV, (cs_mode)(CS_MODE_RISCV32 | CS_MODE_RISCV_COREV), &handle) != CS_ERR_OK)
		return 1;
	bool detail = !cs_support(CS_SUPPORT_DIET);
	cs_option(handle, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF);
	cs_insn *insn = cs_malloc(handle);
	bool ok = insn && check_immediates(handle, insn, detail);
	if (insn)
		cs_free(insn, 1);
	cs_close(&handle);
	return ok ? 0 : 1;
}
