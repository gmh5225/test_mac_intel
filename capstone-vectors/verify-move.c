/* Capstone Disassembly Engine */
/* SPDX-License-Identifier: BSD-3-Clause */

#include "cs_disasm_internal.h"
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

extern void X86_ATT_printInst(MCInst *, SStream *, void *);
extern cs_err __wrap_X86_option(cs_struct *, cs_opt_type, size_t);
extern CS_PRESERVE_MOST bool X86_decodeATT32Move(cs_struct *, const uint8_t *, size_t,
						       cs_insn *, uint16_t *, cs_record_request);

int main(void)
{
	csh original, accelerated;
	if (cs_open(CS_ARCH_X86, CS_MODE_32, &original) ||
	    cs_open(CS_ARCH_X86, CS_MODE_32, &accelerated) ||
	    cs_option(original, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT) ||
	    __wrap_X86_option((cs_struct *)(uintptr_t)accelerated, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT))
		return 1;
	cs_struct *const base = (cs_struct *)(uintptr_t)original;
	base->printer = X86_ATT_printInst;
	cs_struct *const fast = (cs_struct *)(uintptr_t)accelerated;
	uint64_t cases = 0, valid = 0;
	const size_t head = offsetof(cs_insn, detail);
	for (unsigned configuration = 0; configuration < 7; ++configuration) {
		const bool has_storage = configuration != 0;
		const bool plain = configuration < 4;
		const cs_opt_value detail = configuration > 1 ? CS_OPT_ON : CS_OPT_OFF;
		const cs_opt_value show_text = configuration == 5 ? CS_OPT_OFF : CS_OPT_ON;
		cs_opt_mnem mnem = { X86_INS_MOV, configuration == 4 ? "copy" : NULL };
		if (cs_option(original, CS_OPT_DETAIL, detail) || cs_option(accelerated, CS_OPT_DETAIL, detail) ||
		    cs_option(original, CS_OPT_TEXT, show_text) || cs_option(accelerated, CS_OPT_TEXT, show_text) ||
		    cs_option(original, CS_OPT_MNEMONIC, (size_t)&mnem) ||
		    cs_option(accelerated, CS_OPT_MNEMONIC, (size_t)&mnem))
			return 2;

		for (unsigned op = 0x89; op <= 0x8b; op += 2) {
			for (unsigned modrm = 0; modrm < 256; ++modrm) {
				const bool sib = modrm < 0xc0 && (modrm & 7) == 4;
				const unsigned slot = sib ? 3 : 2;
				for (unsigned index = 0; index < (sib ? 256 : 1); ++index) {
					const uint32_t samples[] = {
						0, 1, -1, 9, 10, -9, -10, 0x7f, 0x80, 0x80000000, 0x7fffffff,
						0xfffffc00, 0xff00ff00
					};
					for (unsigned point = 0; point < sizeof(samples) / sizeof(samples[0]); ++point) {
					uint8_t input[9] = { op, modrm, index };
					memcpy(input + slot, &samples[point], sizeof(samples[0]));
					const size_t size = configuration == 6 ? point % 8 : sizeof(input);
					cs_insn a, b;
					cs_detail da, db;
					memset(&a, 0x71, sizeof(a)); memset(&b, 0x71, sizeof(b));
					memset(&da, 0x71, sizeof(da)); memset(&db, 0x71, sizeof(db));
					a.address = b.address = 0x1004000;
					a.detail = has_storage ? &da : NULL;
					b.detail = has_storage ? &db : NULL;
					uint16_t al = 0, bl = 0;
					bool x = cs_decode_full_insn(base, input, size, &a, &al, configuration == 3);
					bool y = X86_decodeATT32Move(fast, input, size, &b, &bl, configuration == 3);
					if (x != y || (x && (al != bl || memcmp(&a, &b, head) ||
					    memcmp(&da, &db, sizeof(da))))) {
						fprintf(stderr, "MOV %02x %02x %02x disp=%08x cfg=%u index=%" PRIu64
						        " valid=%u/%u size=%u/%u %s %s | %s %s\n",
						        op, modrm, index, samples[point], configuration, cases, x, y, al, bl,
						        x ? a.mnemonic : "", x ? a.op_str : "", y ? b.mnemonic : "", y ? b.op_str : "");
						return 3;
					}
					++cases;
					valid += x;
					}
				}
			}
		}
	}
	printf("%" PRIu64 " records, %" PRIu64 " successful decodes\n", cases, valid);
	cs_close(&original);
	cs_close(&accelerated);
	return 0;
}

