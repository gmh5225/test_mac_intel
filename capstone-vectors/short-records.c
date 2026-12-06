/* Capstone Disassembly Engine */
/* SPDX-License-Identifier: BSD-3-Clause */
#include "cs_disasm_internal.h"
#include "arch/X86/X86ScanAdapter.h"
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

extern void X86_ATT_printInst(MCInst *, SStream *, void *);
extern CS_PRESERVE_MOST bool X86_decodeATT32Record(
	cs_struct *, const uint8_t *, size_t, cs_insn *, uint16_t *, cs_record_request);

int main(void)
{
	csh original, accelerated;
	if (cs_open(CS_ARCH_X86, CS_MODE_32, &original) ||
	    cs_open(CS_ARCH_X86, CS_MODE_32, &accelerated) ||
	    cs_option(original, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT) ||
	    cs_option(accelerated, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT))
		return 1;
	cs_struct *a = (cs_struct *)(uintptr_t)original;
	cs_struct *b = (cs_struct *)(uintptr_t)accelerated;
	a->printer = X86_ATT_printInst;
	uint64_t checks = 0;
	for (unsigned config = 0; config < 8; ++config) {
		cs_opt_mnem name = { X86_INS_PUSH, config == 4 ? "push-extra" : NULL };
		const cs_opt_value detail = config < 2 ? CS_OPT_OFF :
					    config == 7 ? CS_OPT_DETAIL_UNCOMPRESSED_REAL : CS_OPT_ON;
		const cs_opt_value text = config == 5 ? CS_OPT_OFF : CS_OPT_ON;
		for (unsigned target = 0; target < 2; ++target) {
			const csh h = target ? accelerated : original;
			if (cs_option(h, CS_OPT_DETAIL, CS_OPT_OFF) ||
			    cs_option(h, CS_OPT_DETAIL, detail) ||
			    cs_option(h, CS_OPT_TEXT, text) ||
			    cs_option(h, CS_OPT_MNEMONIC, (size_t)&name))
				return 2;
		}
		const uint8_t next[] = { 0, 0x0f, 0x62, 0x90, 0xcc, 0xff };
		for (unsigned opcode = 0; opcode < 256; ++opcode)
			for (unsigned suffix = 0; suffix < ARR_SIZE(next); ++suffix)
				for (size_t size = 0; size <= 4; ++size) {
					const uint8_t bytes[] = { opcode, next[suffix], 0xc1, 0x90 };
					cs_insn left, right;
					cs_detail ld, rd;
					memset(&left, 0x71, sizeof(left));
					memset(&right, 0x71, sizeof(right));
					memset(&ld, 0x71, sizeof(ld));
					memset(&rd, 0x71, sizeof(rd));
					left.address = right.address = 0x401000;
					left.detail = config == 0 ? NULL : &ld;
					right.detail = config == 0 ? NULL : &rd;
					uint16_t lsize = 0, rsize = 0;
					const bool request = config == 6;
					const bool x = cs_decode_full_insn(a, bytes, size, &left, &lsize, request);
					const bool y = X86_decodeATT32Record(b, bytes, size, &right, &rsize, request);
					if (x != y || (x && (lsize != rsize ||
					    memcmp(&left, &right, offsetof(cs_insn, detail)) ||
					    memcmp(&ld, &rd, sizeof(ld))))) {
						fprintf(stderr, "Opcode %02x cfg=%u remaining=%zu length=%u/%u %s %s | %s %s\n",
							opcode, config, size, lsize, rsize,
							x ? left.mnemonic : "", x ? left.op_str : "",
							y ? right.mnemonic : "", y ? right.op_str : "");
						return 3;
					}

					/* The production entry owns detail visibility and iterator advancement. */
					const uint8_t *lcode = bytes, *rcode = bytes;
					size_t lremaining = size, rremaining = size;
					uint64_t laddr = 0x401000, raddr = 0x401000;
					memset(&left, 0x71, sizeof(left));
					memset(&right, 0x71, sizeof(right));
					memset(&ld, 0x71, sizeof(ld));
					memset(&rd, 0x71, sizeof(rd));
					left.detail = config == 0 ? NULL : &ld;
					right.detail = config == 0 ? NULL : &rd;
					const bool li = cs_disasm_iter(original, &lcode, &lremaining, &laddr, &left);
					const bool ri = X86_disasmIter32(accelerated, &rcode, &rremaining, &raddr, &right);
					if (li != ri || (li && (lcode != rcode || lremaining != rremaining ||
					                        laddr != raddr || left.detail != (config ? &ld : NULL) ||
					                        right.detail != (config ? &rd : NULL) ||
					                        memcmp(&left, &right, offsetof(cs_insn, detail)) ||
					                        memcmp(&ld, &rd, sizeof(ld))))) {
						fprintf(stderr, "Iterator %02x cfg=%u remaining=%zu\n", opcode, config, size);
						return 4;
					}
					++checks;
				}
	}
	printf("%" PRIu64 " first-byte records agree\n", checks);
	printf("%" PRIu64 " iterator records agree\n", checks);
	cs_close(&original);
	cs_close(&accelerated);
	return 0;
}

