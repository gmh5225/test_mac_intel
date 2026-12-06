#include "cs_disasm_internal.h"
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

extern bool X86_writeATTLegacyPackedMemory64(const uint8_t *code, size_t size,
				      cs_insn *insn, uint16_t *length);

struct Counts {
	unsigned exact, names, operands, spelling, encoding, failure;
	uint8_t example[10];
};

static void compare(csh handle, const uint8_t code[10], struct Counts *counts)
{
	cs_detail first, second;
	cs_insn a = { .detail = &first, .address = UINT64_C(0x7f0123456789) };
	cs_insn b = { .detail = &second, .address = a.address };
	uint16_t an = 0, bn = 0;
	memset(&first, 0x56, sizeof(first));
	memset(&second, 0x56, sizeof(second));
	if (!X86_writeATTLegacyPackedMemory64(code, 10, &a, &an))
		return;
	if (!cs_decode_full_insn((cs_struct *)(uintptr_t)handle, code, 10, &b, &bn, false)) {
		++counts->failure;
		return;
	}
	const bool name = b.id != a.id || memcmp(a.mnemonic, b.mnemonic, sizeof(a.mnemonic));
	const bool operands = memcmp(&first, &second, sizeof(first)) != 0;
	const bool spelling = memcmp(a.op_str, b.op_str, sizeof(b.op_str)) != 0;
	const bool encoding = an != bn || a.size != b.size || memcmp(a.bytes, b.bytes, sizeof(a.bytes));
	counts->names += name;
	counts->operands += operands;
	counts->spelling += spelling;
	counts->encoding += encoding;
	if (!name && !operands && !spelling && !encoding)
		++counts->exact;
	else if (!counts->example[0])
		memcpy(counts->example, code, 10);
}

int main(void)
{
	csh handle;
	if (cs_open(CS_ARCH_X86, CS_MODE_64, &handle) ||
	    cs_option(handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT) ||
	    cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON))
		return 1;
	const uint8_t prefixes[] = { 0x66, 0xf2, 0xf3 };
	const uint32_t displacements[] = { 0, 1, 9, 10, 0x7f, 0x80, 0x80000000, 0x7fffffff, 0xffffff80, 0xffffffff };
	for (unsigned bank = 0; bank < sizeof(prefixes); ++bank) {
		for (unsigned op = 0; op < 256; ++op) {
			struct Counts count = { 0 };
			for (unsigned ext = 0; ext <= 16; ++ext) {
				const uint8_t rex = ext ? 0x40 + ext - 1 : 0;
				for (unsigned modrm = 0; modrm < 0xc0; ++modrm) {
					for (unsigned i = 0; i < (modrm < 0x40 && (modrm & 7) != 5 ? 1 : ARR_SIZE(displacements)); ++i) {
						uint8_t code[10] = { prefixes[bank] };
						unsigned off = 1;
						if (rex)
							code[off++] = rex;
						code[off++] = 0x0f;
						code[off++] = op;
						code[off++] = modrm;
						unsigned payload = off;
						if ((modrm & 7) == 4)
							code[payload++] = 0x24;
						memcpy(code + payload, &displacements[i], sizeof(displacements[0]));
						compare(handle, code, &count);
					}
				}
			}
			if (!count.exact && !count.names && !count.operands &&
			    !count.spelling && !count.encoding && !count.failure)
				continue;
			printf("%02x\t%02x\t%s\t%u\t%u\t%u\t%u\t%u\t%u\t",
			       prefixes[bank], op, "legacy",
			       count.exact, count.names, count.operands, count.spelling, count.encoding, count.failure);
			for (unsigned i = 0; i < sizeof(count.example); ++i)
				printf("%02x", count.example[i]);
			putchar('\n');
		}
	}
	cs_close(&handle);
	return 0;
}

