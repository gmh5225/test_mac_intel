/* Capstone Disassembly Engine */
/* SPDX-License-Identifier: BSD-3-Clause */

#include <capstone/capstone.h>
#include <stdio.h>
#include <string.h>

struct form {
	uint8_t prefix[4];
	unsigned id, reg_operand, operands;
	bool imm4;
};

static bool check_form(csh handle, cs_mode mode, const struct form *form,
		       bool memory, bool att, uint8_t imm)
{
	uint8_t bytes[6];
	memcpy(bytes, form->prefix, sizeof(form->prefix));
	bytes[4] = memory ? 0x10 : 0xd3;
	bytes[5] = imm;
	cs_insn *insn;
	if (cs_disasm(handle, bytes, sizeof(bytes), 0x1000, 1, &insn) != 1)
		return false;
	bool ok = insn->size == sizeof(bytes) && insn->id == form->id &&
		  !memcmp(insn->bytes, bytes, sizeof(bytes));
	if (ok && !cs_support(CS_SUPPORT_DIET)) {
		const unsigned number = (imm >> 4) &
					(mode == CS_MODE_64 ? 15 : 7);
		const bool ymm = (bytes[2] & 4) != 0;
		const x86_reg reg =
			(x86_reg)((ymm ? X86_REG_YMM0 : X86_REG_XMM0) + number);
		const cs_x86 *x = &insn->detail->x86;
		const unsigned index =
			att ? form->operands - 1 - form->reg_operand :
			      form->reg_operand;
		const cs_x86_op *operand = &x->operands[index];
		ok = x->op_count == form->operands &&
		     operand->type == X86_OP_REG && operand->reg == reg &&
		     operand->size == (ymm ? 32 : 16) &&
		     x->encoding.imm_offset == 5 && x->encoding.imm_size == 1;
		if (form->imm4) {
			ok = ok && cs_insn_group(handle, insn, X86_GRP_XOP);
			const unsigned dst = att ? 4 : 0;
			for (unsigned i = 0; i < 5; ++i) {
				if (x->operands[i].type != X86_OP_IMM)
					ok = ok &&
					     x->operands[i].access ==
						     (i == dst ? CS_AC_WRITE :
								 CS_AC_READ);
			}
			const cs_x86_op *low =
				&x->operands[att ? 0 : x->op_count - 1];
			ok = ok && low->type == X86_OP_IMM &&
			     low->imm == (imm & 15);
		}
		/* Choose a source distinct from the other three registers when
		 * checking the printed spelling. */
		if (number >= 4) {
			const char *name = cs_reg_name(handle, reg);
			ok = ok && name && strstr(insn->op_str, name) != NULL;
		}
	}
	if (!ok)
		fprintf(stderr,
			"mode=%u opcode=%02x W/L/pp=%02x mem=%u att=%u byte=%02x %s %s\n",
			(unsigned)mode, bytes[3], bytes[2], memory, att, imm,
			insn->mnemonic, insn->op_str);
	cs_free(insn, 1);
	return ok;
}

int main(void)
{
	static const struct form forms[] = {
		{ { 0xc4, 0xe3, 0x49, 0x4a }, X86_INS_VBLENDVPS, 3, 4, false },
		{ { 0xc4, 0xe3, 0x4d, 0x4b }, X86_INS_VBLENDVPD, 3, 4, false },
		{ { 0xc4, 0xe3, 0x4d, 0x4c }, X86_INS_VPBLENDVB, 3, 4, false },
		{ { 0xc4, 0xe3, 0x49, 0x68 }, X86_INS_VFMADDPS, 3, 4, false },
		{ { 0xc4, 0xe3, 0xc9, 0x68 }, X86_INS_VFMADDPS, 2, 4, false },
		{ { 0x8f, 0xe8, 0x48, 0xa2 }, X86_INS_VPCMOV, 3, 4, false },
		{ { 0xc4, 0xe3, 0x49, 0x48 }, X86_INS_VPERMIL2PS, 3, 5, true },
		{ { 0xc4, 0xe3, 0xc9, 0x48 }, X86_INS_VPERMIL2PS, 2, 5, true },
		{ { 0xc4, 0xe3, 0x4d, 0x48 }, X86_INS_VPERMIL2PS, 3, 5, true },
		{ { 0xc4, 0xe3, 0xcd, 0x48 }, X86_INS_VPERMIL2PS, 2, 5, true },
		{ { 0xc4, 0xe3, 0x49, 0x49 }, X86_INS_VPERMIL2PD, 3, 5, true },
		{ { 0xc4, 0xe3, 0xc9, 0x49 }, X86_INS_VPERMIL2PD, 2, 5, true },
		{ { 0xc4, 0xe3, 0x4d, 0x49 }, X86_INS_VPERMIL2PD, 3, 5, true },
		{ { 0xc4, 0xe3, 0xcd, 0x49 }, X86_INS_VPERMIL2PD, 2, 5, true },
	};
	const cs_mode modes[] = { CS_MODE_16, CS_MODE_32, CS_MODE_64 };
	for (unsigned m = 0; m < sizeof(modes) / sizeof(modes[0]); ++m) {
		csh handle;
		if (cs_open(CS_ARCH_X86, modes[m], &handle) ||
		    cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON))
			return 1;
		for (unsigned syntax = 0; syntax < 2; ++syntax) {
			cs_err err = cs_option(handle, CS_OPT_SYNTAX,
					       syntax ? CS_OPT_SYNTAX_ATT :
							CS_OPT_SYNTAX_INTEL);
			if (syntax &&
			    (err == CS_ERR_X86_ATT || err == CS_ERR_DIET))
				continue;
			if (err)
				return 1;
			for (unsigned f = 0;
			     f < sizeof(forms) / sizeof(forms[0]); ++f)
				for (unsigned memory = 0; memory < 2; ++memory)
					for (unsigned imm = 0; imm < 256; ++imm)
						if (!check_form(handle,
								modes[m],
								&forms[f],
								memory, syntax,
								(uint8_t)imm))
							return 1;
		}
		if (cs_option(handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_INTEL))
			return 1;
		const cs_mode changes[] = { CS_MODE_64, CS_MODE_32, CS_MODE_16,
					   CS_MODE_64 };
		for (unsigned i = 0; i < sizeof(changes) / sizeof(changes[0]); ++i) {
			if (cs_option(handle, CS_OPT_MODE, changes[i]) ||
			    !check_form(handle, changes[i], &forms[0], false, false, 0xf2))
				return 1;
			if (cs_option(handle, CS_OPT_MODE,
				      CS_MODE_X86_INTEL | CS_MODE_X86_AMD) != CS_ERR_OPTION ||
			    !check_form(handle, changes[i], &forms[0], false, false, 0xf2))
				return 1;
		}
		cs_close(&handle);
	}
	return 0;
}
