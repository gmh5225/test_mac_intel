#include "cs_disasm_internal.h"
#include <stdio.h>
#include <string.h>

CAPSTONE_INTERNAL CS_PRESERVE_MOST bool X86_decodeATT32Record(
	cs_struct *handle, const uint8_t *code, size_t size, cs_insn *insn,
	uint16_t *length, cs_record_request request);
extern void X86_ATT_printInst(MCInst *, SStream *, void *);

static int configure(csh handle, unsigned configuration)
{
	const size_t detail = configuration > 1 ? CS_OPT_ON : CS_OPT_OFF;
	const size_t text = configuration == 5 ? CS_OPT_OFF : CS_OPT_ON;
	const size_t imm = configuration == 7 ? CS_OPT_ON : CS_OPT_OFF;
	const cs_opt_mnem sse = { X86_INS_PSRLD, configuration == 4 ? "packed shift" : NULL };
	const cs_opt_mnem vex = { X86_INS_VPSRLD, configuration == 4 ? "vector shift" : NULL };
	return cs_option(handle, CS_OPT_DETAIL, detail) ||
	       cs_option(handle, CS_OPT_TEXT, text) ||
	       cs_option(handle, CS_OPT_UNSIGNED, imm) ||
	       cs_option(handle, CS_OPT_MNEMONIC, (size_t)&sse) ||
	       cs_option(handle, CS_OPT_MNEMONIC, (size_t)&vex);
}

int main(void)
{
	csh a, b;
	if (cs_open(CS_ARCH_X86, CS_MODE_32, &a) ||
	    cs_open(CS_ARCH_X86, CS_MODE_32, &b) ||
	    cs_option(a, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT) ||
	    cs_option(b, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT))
		return 1;
	cs_struct *base = (cs_struct *)(uintptr_t)a;
	cs_struct *entry = (cs_struct *)(uintptr_t)b;
	base->printer = X86_ATT_printInst;
	unsigned checked = 0;
	for (unsigned config = 0; config < 8; ++config) {
		if (configure(a, config) || configure(b, config))
			return 2;
		for (unsigned shape = 0; shape <= 32; ++shape) {
			const unsigned key = shape - 1;
			const uint8_t leader = shape ? 0xc5 : 0x66;
			const uint8_t bits = shape ? 0xc0 | ((key >> 2) << 3) |
									   ((key & 2) ? 4 : 0) | (1 + (key & 1)) : 0x0f;
			for (unsigned op = 0x71; op <= 0x73; ++op) {
				for (unsigned modrm = 0; modrm < 256; ++modrm) {
					const uint8_t counts[] = { 0, 1, 9, 10, 127, 128, 255 };
					for (unsigned point = 0; point < sizeof(counts); ++point) {
						const uint8_t code[10] = { leader, bits, op, modrm, counts[point] };
						const size_t size = config == 6 ? point : sizeof(code);
						cs_detail before_detail, after_detail;
						cs_insn before, after;
						memset(&before, 0x71, sizeof(before));
						memset(&after, 0x71, sizeof(after));
						memset(&before_detail, 0x71, sizeof(before_detail));
						memset(&after_detail, 0x71, sizeof(after_detail));
						before.address = after.address = 0x1004000;
						before.detail = config ? &before_detail : NULL;
						after.detail = config ? &after_detail : NULL;
						uint16_t before_size = 0, after_size = 0;
						const bool batch = config == 3;
						const bool one = cs_decode_full_insn(base, code, size, &before, &before_size, batch);
						const bool two = X86_decodeATT32Record(entry, code, size, &after, &after_size, batch);
						if (one != two || (one && (before_size != after_size ||
						    memcmp(&before, &after, offsetof(cs_insn, detail)) ||
						    memcmp(&before_detail, &after_detail, sizeof(before_detail))))) {
							fprintf(stderr, "shift %02x %02x %02x %02x %02x config=%u len=%zu\n",
							        code[0], code[1], code[2], code[3], code[4], config, size);
							return 3;
						}
						++checked;
					}
				}
			}
		}
	}
	cs_close(&a);
	cs_close(&b);
	printf("%u shift records agree\n", checked);
	return 0;
}

