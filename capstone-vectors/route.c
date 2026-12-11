#include "cs_priv.h"
#include "arch/Mips/MipsMapping.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

static uint64_t inspected, hit, valid, escaped;
static uint64_t instruction_classes[64], fast_classes[64];
static Disasm_t canonical;

static bool count_decode(csh handle, const uint8_t *code, size_t len,
			 MCInst *instr, uint16_t *extent, uint64_t addr, void *info)
{
	if (len >= 4) {
		const unsigned major = code[3] >> 2;
		++instruction_classes[major];
		++escaped;
	}
	return canonical(handle, code, len, instr, extent, addr, info);
}
int main(int argc, char **argv)
{
	if (argc != 3) return 2;
	FILE *binary = fopen(argv[1], "rb"), *index = fopen(argv[2], "r");
	if (!binary || !index || fseek(binary, 0, SEEK_END)) return 2;
	const long size = ftell(binary);
	if (size <= 0 || fseek(binary, 0, SEEK_SET)) return 2;
	uint8_t *buf = malloc((size_t)size);
	if (!buf || fread(buf, 1, size, binary) != (size_t)size) return 2;
	fclose(binary);
	csh handle;
	if (cs_open(CS_ARCH_MIPS, CS_MODE_MIPS64, &handle) ||
	    cs_option(handle, CS_OPT_TEXT, CS_OPT_OFF)) return 3;
	cs_struct *internal = (cs_struct *)(uintptr_t)handle;
	canonical = Mips_getInstruction;
	Disasm_t selected = internal->disasm;
	cs_insn *insn = cs_malloc(handle);
	if (!insn) return 3;
	size_t offset, extent;
	uint64_t address;
	while (fscanf(index, "%zu %zu %" SCNu64, &offset, &extent, &address) == 3) {
		if (offset > (size_t)size || extent > (size_t)size - offset) return 4;
		const uint8_t *code = buf + offset;
		while (extent) {
			const size_t previous = extent;
			const uint8_t *start = code;
			++inspected;
			if (selected == canonical)
				internal->disasm = count_decode;
			const bool ok = cs_disasm_iter(handle, &code, &extent, &address, insn);
			internal->disasm = selected;
			if (ok) {
				++valid;
				if (previous >= 4 && (insn->id == MIPS_INS_ADDIU || insn->id == MIPS_INS_DADDIU ||
				    insn->id == MIPS_INS_ANDI || insn->id == MIPS_INS_ORI || insn->id == MIPS_INS_XORI ||
				    insn->id == MIPS_INS_LW || insn->id == MIPS_INS_SW ||
				    insn->id == MIPS_INS_LD || insn->id == MIPS_INS_SD)) {
					++hit;
					++fast_classes[start[3] >> 2];
				}
				if (previous <= extent) return 5;
			} else {
				++code;
				--extent;
				++address;
			}
		}
	}
	printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n", inspected, valid, hit, escaped);
	for (unsigned major = 0; major < 64; ++major)
		if (instruction_classes[major] || fast_classes[major])
			printf("%u %" PRIu64 " %" PRIu64 "\n", major, instruction_classes[major], fast_classes[major]);
	cs_free(insn, 1);
	cs_close(&handle);
	fclose(index);
	free(buf);
}
