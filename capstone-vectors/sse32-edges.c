#define main existing_iterator_tests
#include "x86_simple_output.c"
#undef main
#include <inttypes.h>
#include <sys/mman.h>
#include <unistd.h>

int main(void)
{
	const long page = sysconf(_SC_PAGESIZE);
	uint8_t *mapping = mmap(NULL, 2 * (size_t)page, PROT_READ | PROT_WRITE,
				MAP_PRIVATE | MAP_ANON, -1, 0);
	if (mapping == MAP_FAILED || mprotect(mapping + page, (size_t)page, PROT_NONE))
		return 2;
	uint64_t count = 0;
	private_iter = X86_disasmIterText;
	const cs_mode modes[] = { CS_MODE_32, CS_MODE_64, CS_MODE_16 };
	const uint8_t opcodes[] = { 0x10, 0x11, 0x28, 0x29 };
	const uint8_t prefixes[] = { 0, 0xf2, 0xf3, 0x66, 0x67, 0x64 };
	for (unsigned m = 0; m < sizeof(modes) / sizeof(*modes); ++m) {
		csh handles[2];
		for (unsigned side = 0; side < 2; ++side)
			if (cs_open(CS_ARCH_X86, modes[m], &handles[side])) return 2;
		cs_opt_mnem ordinary = { X86_INS_UD2, "ud2" };
		if (cs_option(handles[1], CS_OPT_MNEMONIC, (size_t)&ordinary)) return 2;
		for (unsigned option = 0; option < 7; ++option) {
			for (unsigned side = 0; side < 2; ++side) {
				csh h = handles[side];
				if (cs_option(h, CS_OPT_DETAIL, option == 0 ? CS_OPT_OFF :
					      option == 2 ? CS_OPT_ON | CS_OPT_DETAIL_REAL : CS_OPT_ON) ||
				    cs_option(h, CS_OPT_SYNTAX, option == 3 ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL) ||
				    cs_option(h, CS_OPT_UNSIGNED, option == 4 ? CS_OPT_ON : CS_OPT_OFF) ||
				    cs_option(h, CS_OPT_TEXT, option == 5 ? CS_OPT_OFF : CS_OPT_ON) ||
				    cs_option(h, CS_OPT_SKIPDATA, option == 6 ? CS_OPT_ON : CS_OPT_OFF))
					return 2;
			}
			for (unsigned p = 0; p < sizeof(prefixes); ++p)
			for (unsigned op = 0; op < sizeof(opcodes); ++op)
			for (unsigned mr = 0; mr < 256; ++mr) {
				const bool sib = mr < 0xc0 && (mr & 7) == 4;
				const unsigned limit = sib && m == 0 && p < 2 && option < 3 ? 256 : 3;
				for (unsigned s = 0; s < limit; ++s) {
					const uint8_t sib_byte = limit == 256 ? (uint8_t)s :
						(uint8_t[]){ 0x24, 0x25, (uint8_t)(mr ^ 0x93) }[s];
					uint8_t bytes[10];
					unsigned n = 0;
					if (prefixes[p]) bytes[n++] = prefixes[p];
					bytes[n++] = 0x0f; bytes[n++] = opcodes[op]; bytes[n++] = (uint8_t)mr;
					if (sib) bytes[n++] = sib_byte;
					const uint32_t disps[] = { 0, 9, 10, 127, 128, 0x80000000,
							  0x7fffffff, 0xffffff80, 0xfffffff6, 0xfffffff7 };
					const uint32_t disp = disps[(mr + s + p * 3 + op + option) % 10];
					for (unsigned k = 0; k < 4; ++k) bytes[n++] = (uint8_t)(disp >> (8 * k));
					for (unsigned length = 0; length <= n; ++length) {
						uint8_t *input = mapping + page - length;
						memcpy(input, bytes, length);
						if (!compare_at(handles, input, length, (mr * 13 + s + 0xa5) & 255,
								UINT64_MAX - (mr * 73 + s))) {
							fprintf(stderr, "mode=%u option=%u field=%u sib=%u\n",
								(unsigned)modes[m], option, mr, sib_byte);
							return 3;
						}
						++count;
					}
				}
			}
		}
		cs_close(&handles[0]); cs_close(&handles[1]);
	}
	if (munmap(mapping, 2 * (size_t)page)) return 2;
	printf("%" PRIu64 "\n", count);
	return 0;
}
