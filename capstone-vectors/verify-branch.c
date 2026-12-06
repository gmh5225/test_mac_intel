#include "arch/X86/X86ScanAdapter.h"
#include <stdio.h>
#include <string.h>

static bool match(csh base, csh fast, const uint8_t *code, size_t size, uint64_t address)
{
	const uint8_t *a = code, *b = code;
	size_t an = size, bn = size;
	uint64_t ap = address, bp = address;
	cs_insn ai, bi;
	cs_detail ax, bx;
	memset(&ai, 0x73, sizeof(ai));
	memset(&bi, 0x73, sizeof(bi));
	memset(&ax, 0x73, sizeof(ax));
	memset(&bx, 0x73, sizeof(bx));
	ai.detail = &ax;
	bi.detail = &bx;
	const bool first = cs_disasm_iter(base, &a, &an, &ap, &ai);
	const bool second = X86_disasmIterText(fast, &b, &bn, &bp, &bi);
	ai.detail = bi.detail = NULL;
	return first == second && a == b && an == bn && ap == bp &&
	       !memcmp(&ai, &bi, sizeof(ai)) && !memcmp(&ax, &bx, sizeof(ax));
}

int main(void)
{
	const uint64_t addresses[] = { 0, 1, 9, 10, 0x1000, 0x80000000,
				      0xffffffff, 0x100000000, UINT64_MAX };
	const uint32_t displacements[] = { 0, 1, 8, 9, 10, 127, 128, 252,
					   0xffffff80, 0xffffffff, 0x7fffffff, 0x80000000 };
	csh h[2];
	for (unsigned i = 0; i < 2; ++i) {
		if (cs_open(CS_ARCH_X86, CS_MODE_32, &h[i]) ||
		    cs_option(h[i], CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT))
			return 1;
	}
	unsigned records = 0;
	for (unsigned phase = 0; phase < 4; ++phase) {
		const cs_opt_mnem custom = { X86_INS_CALL, phase == 3 ? "custom call" : NULL };
		for (unsigned i = 0; i < 2; ++i) {
			if (cs_option(h[i], CS_OPT_DETAIL, phase == 1 ? CS_OPT_OFF : CS_OPT_ON) ||
			    cs_option(h[i], CS_OPT_ONLY_OFFSET_BRANCH, phase & 1 ? CS_OPT_ON : CS_OPT_OFF) ||
			    cs_option(h[i], CS_OPT_UNSIGNED, phase == 2 ? CS_OPT_ON : CS_OPT_OFF) ||
			    cs_option(h[i], CS_OPT_MNEMONIC, (size_t)&custom))
				return 2;
		}
		for (unsigned form = 0; form < 5; ++form) {
			const uint8_t first[] = { 0x70, 0x0f, 0xeb, 0xe9, 0xe8 };
			const unsigned count = !form || form == 2 ? 2 : form == 1 ? 6 : 5;
			for (unsigned condition = 0; condition < (form < 2 ? 16 : 1); ++condition) {
				for (unsigned n = 0; n < sizeof(addresses)/sizeof(addresses[0]); ++n) {
					for (unsigned imm = 0; imm < sizeof(displacements)/sizeof(displacements[0]); ++imm) {
						uint8_t code[6] = { first[form] };
						unsigned offset = 1;
						if (form == 0)
							code[0] |= condition;
						else if (form == 1)
							code[offset++] = 0x80 | condition;
						memcpy(code + offset, &displacements[imm], count - offset);
						for (unsigned length = 0; length <= count; ++length) {
							if (!match(h[0],h[1],code,length,addresses[n])) {
								fprintf(stderr, "branch form=%u condition=%u delta=%08x phase=%u len=%u\n",
								        form,condition,displacements[imm],phase,length);
								return 3;
							}
							++records;
						}
					}
				}
			}
		}
	}
	unsigned stack_records = 0;
	const uint8_t stack_opcodes[] = { 0x6a, 0x68, 0xc3, 0xc2 };
	const unsigned stack_sizes[] = { 2, 5, 1, 3 };
	const unsigned stack_values[] = { 256, 65536, 1, 65536 };
	for (unsigned phase = 0; phase < 4; ++phase) {
		const cs_opt_mnem custom = { X86_INS_PUSH, phase == 3 ? "personal push" : NULL };
		for (unsigned i = 0; i < 2; ++i) {
			const cs_opt_mnem reset_call = { X86_INS_CALL, NULL };
			if (cs_option(h[i], CS_OPT_DETAIL, phase == 1 ? CS_OPT_OFF : CS_OPT_ON) ||
			    cs_option(h[i], CS_OPT_ONLY_OFFSET_BRANCH, CS_OPT_OFF) ||
			    cs_option(h[i], CS_OPT_UNSIGNED, phase == 2 ? CS_OPT_ON : CS_OPT_OFF) ||
			    cs_option(h[i], CS_OPT_MNEMONIC, (size_t)&reset_call) ||
			    cs_option(h[i], CS_OPT_MNEMONIC, (size_t)&custom))
				return 4;
		}
		for (unsigned op = 0; op < sizeof(stack_opcodes); ++op) {
			const unsigned edges = op == 1 ? sizeof(displacements)/sizeof(displacements[0]) : 0;
			for (unsigned i = 0; i < stack_values[op] + edges; ++i) {
				const uint32_t value = i >= stack_values[op] ? displacements[i - stack_values[op]] :
						       op == 1 ? i * UINT32_C(2654435761) : i;
				uint8_t bytes[5] = { stack_opcodes[op] };
				const unsigned count = stack_sizes[op];
				memcpy(bytes + 1, &value, count - 1);
				for (unsigned length = 0; length <= count; ++length) {
					if (!match(h[0], h[1], bytes, length, 0xc0000000)) {
						fprintf(stderr, "stack op=%02x value=%08x phase=%u len=%u\n",
						        bytes[0], value, phase, length);
						return 5;
					}
					++stack_records;
				}
			}
		}
	}
	cs_close(&h[0]);
	cs_close(&h[1]);
	printf("%u branch and %u stack records agree\n", records, stack_records);
	return 0;
}

