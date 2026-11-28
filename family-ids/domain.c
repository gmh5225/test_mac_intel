#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
	uint8_t jump[] = { 0x15, 0, 0, 0, 0, 0, 0, 0 };
	uint8_t store[] = { 0x63, 0x77, 0, 0, 0, 0, 0, 0 };
	uint8_t *forms[] = { jump, store };
	csh handle;
	if (cs_open(CS_ARCH_BPF, CS_MODE_BPF_EXTENDED, &handle) ||
	    cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON))
		return 1;
	cs_insn *insn = cs_malloc(handle);
	if (!insn)
		return 2;
	if (argc != 2) return 5;
	const bool fixed = strcmp(argv[1], "fixed") == 0;
	unsigned checked = 0, corrected = 0;
	for (unsigned mode = 0; mode < 2; ++mode) {
		if (cs_option(handle, CS_OPT_UNSIGNED, mode ? CS_OPT_ON : CS_OPT_OFF))
			return 3;
		for (unsigned raw = 0; raw <= UINT16_MAX; ++raw) {
			int value = (int16_t)raw;
			char number[20];
			if (mode)
				snprintf(number, sizeof(number), raw > 9 ? "0x%x" : "%u", raw);
			else
				snprintf(number, sizeof(number), value < 0 ? "-0x%x" : "+0x%x",
					 (unsigned)(value < 0 ? -value : value));
			for (unsigned f = 0; f < 2; ++f) {
				char expected[80];
				uint8_t *input = forms[f];
				input[2] = (uint8_t)raw;
				input[3] = (uint8_t)(raw >> 8);
				if (f) {
					char disp[20];
					snprintf(disp, sizeof(disp), value < 0 ? "-0x%x" : "+0x%x",
						 (unsigned)(value < 0 ? -value : value));
					snprintf(expected, sizeof(expected), "[r7%s], r7", raw ? (fixed ? disp : number) : "");
					corrected += mode && raw && strcmp(number, disp) != 0;
				}
				else
					snprintf(expected, sizeof(expected), "r0, 0x0, %s", number);
				const uint8_t *pos = input;
				uint64_t address = 0x1000;
				size_t left = 8;
				if (!cs_disasm_iter(handle, &pos, &left, &address, insn) ||
				    left || pos != input + 8 || address != 0x1008 ||
				    strcmp(insn->op_str, expected)) {
					fprintf(stderr, "mode=%u offset=%u form=%u expected=%s actual=%s\n",
						mode, raw, f, expected, insn->op_str);
					return 4;
				}
				++checked;
			}
		}
	}
	cs_free(insn, 1);
	cs_close(&handle);
	printf("%u %u\n", checked, corrected);
	return 0;
}
