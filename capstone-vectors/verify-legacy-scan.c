#include "arch/X86/X86ScanAdapter.h"
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

extern uint32_t X86_readPackedScanRecord(cs_mode mode, const uint8_t *code, size_t size);

int main(void)
{
	csh handle;
	if (cs_open(CS_ARCH_X86, CS_MODE_32, &handle) ||
	    cs_option(handle, CS_OPT_TEXT, CS_OPT_OFF))
		return 1;
	cs_insn *insn = cs_malloc(handle);
	if (!insn)
		return 2;
	const uint8_t prefixes[] = { 0, 0x66, 0xf2, 0xf3 };
	const uint8_t tails[][8] = {
		{ 0x24, 0x00, 0x00, 0x00, 0x00, 0x09, 0xff, 0x7f },
		{ 0x25, 0xff, 0xff, 0xff, 0xff, 0x0a, 0x90, 0x7f },
		{ 0xed, 0x80, 0xff, 0x37, 0x7f, 0x81, 0x05, 0x00 },
		{ 0x04, 0x80, 0x00, 0x80, 0x80, 0xff, 0x04, 0x38 },
		{ 0xf9, 0x90, 0xff, 0x80, 0x01, 0x80, 0x80, 0xff },
		{ 0x3f, 0x07, 0x05, 0x85, 0x20, 0x7f, 0x80, 0x65 },
	};
	uint64_t counts[4] = { 0 }, failed[4] = { 0 };
	unsigned errors[4][256] = { { 0 } };
	uint32_t first_expected[4][256] = { { 0 } }, first_fast[4][256] = { { 0 } };
	for (unsigned prefix = 0; prefix < sizeof(prefixes); ++prefix) {
		for (unsigned opcode = 0; opcode < 256; ++opcode) {
			for (unsigned mr = 0; mr < 256; ++mr) {
				for (unsigned tail = 0; tail < sizeof(tails) / sizeof(tails[0]); ++tail) {
					uint8_t bytes[12] = { 0 };
					unsigned start = 0;
					if (prefix)
						bytes[start++] = prefixes[prefix];
					bytes[start++] = 0x0f;
					bytes[start++] = opcode;
					bytes[start++] = mr;
					memcpy(bytes + start, tails[tail], sizeof(tails[tail]));
					for (size_t size = 1; size <= sizeof(bytes); ++size) {
						const uint32_t word = X86_readPackedScanRecord(CS_MODE_32, bytes, size);
						if (!word)
							continue;
						const uint8_t *cursor = bytes;
						const uint64_t ip = UINT64_C(0x10200000);
						uint64_t address = ip;
						size_t remaining = size;
						const bool yes = cs_disasm_iter(handle, &cursor, &remaining, &address, insn);
						const uint32_t expected = yes ? (insn->id << 8) | insn->size : 0;
						if (expected != word || cursor != bytes + (word & 255) ||
						    address != ip + (word & 255) || remaining != size - (word & 255)) {
							if (!errors[prefix][opcode]) {
								first_expected[prefix][opcode] = expected;
								first_fast[prefix][opcode] = word;
							}
							++errors[prefix][opcode];
							++failed[prefix];
						}
						++counts[prefix];
					}
				}
			}
			if (errors[prefix][opcode])
				printf("mismatch %02x %02x %u %08x %08x\n", prefixes[prefix], opcode,
				       errors[prefix][opcode], first_expected[prefix][opcode], first_fast[prefix][opcode]);
		}
		printf("sampled %02x %" PRIu64 " %" PRIu64 "\n", prefixes[prefix], counts[prefix], failed[prefix]);
	}
	cs_free(insn, 1);
	return cs_close(&handle);
}

