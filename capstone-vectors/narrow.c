/* Capstone Disassembly Engine */
/* SPDX-License-Identifier: BSD-3-Clause */

#include <capstone/capstone.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
	const cs_mode modes[] = { CS_MODE_16, CS_MODE_32, CS_MODE_64 };
	const uint8_t opcodes[] = { 0xe4, 0xe5, 0xe6, 0xe7, 0xcd, 0xc2, 0xca };
	const uint16_t values[] = { 0, 1, 8, 9, 10, 0x12, 0xab, 0xff, 0xa55a, 0xffff };
	unsigned failures = 0;
	for (size_t m = 0; m < sizeof(modes) / sizeof(modes[0]); ++m) {
		csh handle;
		if (cs_open(CS_ARCH_X86, modes[m], &handle) != CS_ERR_OK ||
		    cs_option(handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT) != CS_ERR_OK ||
		    cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON) != CS_ERR_OK)
			return 1;
		for (size_t i = 0; i < sizeof(opcodes); ++i) {
			const size_t length = i < 5 ? 2 : 3;
			for (size_t j = 0; j < sizeof(values) / sizeof(values[0]); ++j) {
				const unsigned value = values[j];
				if (length == 2 && value > 0xff)
					continue;
				const uint8_t code[] = { opcodes[i], (uint8_t)value,
							 (uint8_t)(value >> 8) };
				cs_insn *insn = NULL;
				const size_t n = cs_disasm(handle, code, length, 0, 1, &insn);
				if (n != 1) {
					fprintf(stderr, "decode failed for %02x in mode %u\n",
						opcodes[i], (unsigned)modes[m]);
					++failures;
					continue;
				}
				char expected[16];
				snprintf(expected, sizeof(expected), value <= 9 ? "$%u" : "$0x%x", value);
				const char *token = strstr(insn->op_str, expected);
				const bool text_ok = token && (token[strlen(expected)] == '\0' ||
								token[strlen(expected)] == ',');
				const cs_x86 *x86 = &insn->detail->x86;
				bool detail_ok = false;
				for (unsigned k = 0; k < x86->op_count; ++k) {
					if (x86->operands[k].type == X86_OP_IMM &&
					    x86->operands[k].imm == value)
						detail_ok = true;
				}
				if (!text_ok || !detail_ok || insn->size != length) {
					fprintf(stderr, "mode %u opcode %02x expected %s, got %s %s (detail %u)\n",
						(unsigned)modes[m], opcodes[i], expected,
						insn->mnemonic, insn->op_str, (unsigned)detail_ok);
					++failures;
				}
				cs_free(insn, n);
			}
		}
		cs_close(&handle);
	}
	return failures != 0;
}
