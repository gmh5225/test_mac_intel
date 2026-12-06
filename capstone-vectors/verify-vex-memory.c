#include "cs_disasm_internal.h"
#include "arch/X86/X86VexBaseMemory.h"
#include "arch/X86/X86GenSimpleOutput.inc"
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

CAPSTONE_INTERNAL CS_PRESERVE_MOST bool X86_decodeATT64VectorRecord(
	cs_struct *, const uint8_t *, size_t, cs_insn *, uint16_t *, cs_record_request);

struct result {
	uint64_t exact, mismatch, operands, names, text, length, unhandled;
	uint8_t example[8];
};

static void classify(csh h, const uint8_t *code, unsigned prefix, struct result *r)
{
	cs_detail a, b;
	cs_insn intel, att;
	memset(&a, 0x4a, sizeof(a));
	memset(&b, 0x4a, sizeof(b));
	memset(&intel, 0x4a, sizeof(intel));
	memset(&att, 0x4a, sizeof(att));
	intel.detail = &a;
	att.detail = &b;
	intel.address = att.address = UINT64_C(0x140001010);
	uint16_t ai = 0, bi = 0;
	if (!writeVexBaseMemory(code, 9, prefix, &intel, &ai, x86_simple_registers[3]))
		return;
	memset(&a, 0x4a, sizeof(a));
	memset(&intel, 0x4a, sizeof(intel));
	intel.detail = &a;
	intel.address = att.address;
	cs_struct *hnd = (cs_struct *)(uintptr_t)h;
	if (!cs_decode_full_insn(hnd, code, 9, &att, &bi, false) ||
	    !X86_decodeATT64VectorRecord(hnd, code, 9, &intel, &ai, false)) {
		++r->unhandled;
		goto mismatch;
	}
	const bool lengths = ai == bi && intel.size == att.size &&
			     !memcmp(intel.bytes, att.bytes, sizeof(att.bytes));
	const bool names = intel.id == att.id &&
			   !memcmp(intel.mnemonic, att.mnemonic, sizeof(att.mnemonic));
	const bool detail = !memcmp(&a, &b, sizeof(a));
	const bool text = !memcmp(intel.op_str, att.op_str, sizeof(att.op_str));
	if (lengths && names && detail && text) {
		++r->exact;
		return;
	}
	r->length += !lengths;
	r->names += !names;
	r->operands += !detail;
	r->text += !text;
mismatch:
	if (!r->mismatch)
		memcpy(r->example, code, sizeof(r->example));
	++r->mismatch;
}

int main(void)
{
	csh handle;
	if (cs_open(CS_ARCH_X86, CS_MODE_64, &handle) ||
	    cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON) ||
	    cs_option(handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT))
		return 1;
	for (unsigned map = 1; map <= 4; ++map) {
		const bool vex2 = map == 4;
		for (unsigned opcode = 0; opcode < 256; ++opcode) {
			struct result count = { 0 };
			for (unsigned wl = 0; wl < (vex2 ? 2 : 4); ++wl) {
				const uint8_t width = ((wl & 2) << 6) | ((wl & 1) << 2) | 1;
				const unsigned bits[] = { 0, 1, 3, 4, 6, 7 };
				for (unsigned ext = 0; ext < sizeof(bits)/sizeof(bits[0]); ++ext) {
					const uint8_t rxb = bits[ext];
					for (unsigned modrm = 0; modrm < 0xc0; ++modrm) {
						const uint8_t vvvv = (~(ext * 3) & 15) << 3;
						const uint8_t code[] = {
							vex2 ? 0xc5 : 0xc4,
							vex2 ? ((~rxb & 4) << 5) | vvvv | width : ((~rxb & 7) << 5) | map,
							vex2 ? opcode : width | vvvv,
							vex2 ? modrm : opcode,
							vex2 ? (modrm & 1 ? 0xf9 : 0x71) : modrm,
							modrm & 1 ? 0xff : 0x71, 0xff, 0xff, 0xff
						};
						classify(handle, code, vex2 ? 2 : 3, &count);
					}
				}
			}
			if (count.exact || count.mismatch) {
				printf("%u\t%02x\t%" PRIu64 "\t%" PRIu64 "\t%" PRIu64 "\t%" PRIu64
				       "\t%" PRIu64 "\t%" PRIu64 "\t%" PRIu64 "\t",
				       map, opcode, count.exact, count.mismatch, count.operands,
				       count.names, count.text, count.length, count.unhandled);
				for (unsigned i = 0; i < 8; ++i)
					printf("%02x", count.example[i]);
				printf("\n");
			}
		}
	}
	cs_close(&handle);
	return 0;
}

