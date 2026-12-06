#include "cs_disasm_internal.h"
#include "arch/X86/X86SimpleOutput.h"
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

extern bool X86_writeVexRegisterImmediate(cs_struct *handle, const uint8_t *code,
				size_t size, cs_insn *insn, uint16_t *length,
				const struct X86SimpleRegister regs[4][16], bool wide);

struct Counts {
	unsigned exact, names, operands, spelling, encoding, failure;
	uint8_t example[6];
	char name[CS_MNEMONIC_SIZE];
};

CAPSTONE_INTERNAL bool X86_writeATTVexRegisters64(cs_struct *, const uint8_t *, size_t, cs_insn *, uint16_t *);

static void compare(cs_struct *intel, cs_struct *att, const uint8_t code[6],
		    struct Counts *counts)
{
	cs_detail ax, bx;
	cs_insn a = { .detail = &ax, .address = UINT64_C(0x140002000) };
	cs_insn b = { .detail = &bx, .address = a.address };
	uint16_t an = 0, bn = 0;
	memset(&ax, 0x5c, sizeof(ax));
	memset(&bx, 0x5c, sizeof(bx));
	const bool old = X86_writeVexRegisterImmediate(intel, code, 6, &a, &an, NULL, true);
	const bool yes = X86_writeATTVexRegisters64(att, code, 6, &a, &an);
	if (old != yes)
		++counts->failure;
	if (!old || !yes)
		return;
	if (!counts->name[0])
		memcpy(counts->name, a.mnemonic, sizeof(counts->name));
	if (!cs_decode_full_insn(att, code, 6, &b, &bn, false)) {
		++counts->failure;
		return;
	}
	const bool no_name = a.id != b.id || memcmp(a.mnemonic, b.mnemonic, sizeof(a.mnemonic));
	const bool no_operands = memcmp(&ax, &bx, sizeof(ax)) != 0;
	const bool no_spelling = memcmp(a.op_str, b.op_str, sizeof(a.op_str)) != 0;
	const bool no_encoding = an != bn || a.size != b.size || memcmp(a.bytes, b.bytes, sizeof(a.bytes));
	if (no_name || no_operands || no_spelling || no_encoding) {
		if (!counts->example[0])
			memcpy(counts->example, code, 6);
		counts->names += no_name;
		counts->operands += no_operands;
		counts->spelling += no_spelling;
		counts->encoding += no_encoding;
	} else {
		++counts->exact;
	}
}

int main(void)
{
	csh c[2];
	if (cs_open(CS_ARCH_X86, CS_MODE_64, &c[0]) ||
	    cs_open(CS_ARCH_X86, CS_MODE_64, &c[1]) ||
	    cs_option(c[0], CS_OPT_DETAIL, CS_OPT_ON) ||
	    cs_option(c[1], CS_OPT_DETAIL, CS_OPT_ON) ||
	    cs_option(c[1], CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT))
		return 1;
	const unsigned extensions[] = { 0, 1, 2, 3, 4, 5, 6, 7 };
	const unsigned sources[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
	const uint8_t constants[] = { 0, 1, 2, 3, 4, 7, 8, 9, 10, 11, 15, 16, 31, 32, 63,
				      64, 0x7e, 0x7f, 0x80, 0x81, 0xfe, 0xff };
	static const bool covered[4][256] = {
		{ [0x10]=true, [0x11]=true, [0x28]=true, [0x29]=true, [0x50]=true, [0x6e]=true, [0x6f]=true, [0x7e]=true, [0x7f]=true, [0xd7]=true },
		{ [0xf5]=true, [0xf6]=true, [0xf7]=true },
		{ [0x00]=true, [0x01]=true, [0x14]=true, [0x15]=true, [0x16]=true, [0x17]=true, [0x18]=true, [0x19]=true, [0x38]=true, [0x39]=true, [0x4a]=true, [0x4b]=true, [0x4c]=true, [0xf0]=true },
		{ [0x10]=true, [0x11]=true, [0x28]=true, [0x29]=true, [0x50]=true, [0x6e]=true, [0x6f]=true, [0x7e]=true, [0x7f]=true, [0xd7]=true },
	};
	for (unsigned map = 1; map <= 4; ++map) {
		const bool vex2 = map == 4;
		for (unsigned opcode = 0; opcode < 256; ++opcode) {
			if (!covered[map-1][opcode])
				continue;
			struct Counts r = { 0 };
			for (unsigned prefix = 0; prefix < (vex2 ? 8 : 16); ++prefix) {
				for (unsigned e = 0; e < sizeof(extensions) / sizeof(extensions[0]); ++e) {
					for (unsigned v = 0; v < sizeof(sources) / sizeof(sources[0]); ++v) {
						for (unsigned modrm = 0xc0; modrm <= 0xff; ++modrm) {
							for (unsigned i = 0; i < (map == 3 ? sizeof(constants) : 1); ++i) {
								const unsigned rxb = (~extensions[e] & 7) << 5;
								const unsigned flags = ((~sources[v] & 15) << 3) |
										       (prefix & 7) | ((prefix & 8) << 4);
								const uint8_t code[6] = { vex2 ? 0xc5 : 0xc4,
									vex2 ? (rxb & 0x80) | flags : rxb | map,
									vex2 ? opcode : flags, vex2 ? modrm : opcode,
									vex2 ? 0 : modrm, constants[i] };
								compare((cs_struct *)(uintptr_t)c[0], (cs_struct *)(uintptr_t)c[1], code, &r);
							}
						}
					}
				}
			}
			if (!r.name[0] && !r.failure)
				continue;
			if (!r.name[0])
				memcpy(r.name, "unexpected", 11);
			printf("%u\t%02x\t%s\t%u\t%u\t%u\t%u\t%u\t%u\t", map, opcode, r.name,
			       r.exact, r.names, r.operands, r.spelling, r.encoding, r.failure);
			for (unsigned i = 0; i < sizeof(r.example); ++i)
				printf("%02x", r.example[i]);
			putchar('\n');
		}
	}
	cs_close(&c[0]);
	cs_close(&c[1]);
	return 0;
}

