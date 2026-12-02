#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

extern bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);
int main(void)
{
	uint64_t checked = 0, valid = 0, details = 0;
	const unsigned opcodes[] = { 0x6e, 0x7e, 0x10, 0x11, 0x28, 0x29, 0x6f, 0x7f, 0x50, 0xd7, 0x51, 0xf0 };
	const uint8_t addressing[] = { 0xc0, 0xfd, 0x05, 0x84 };
	for (unsigned bit = 0; bit < 2; ++bit) {
		csh fast, canonical;
		cs_mode mode = bit ? CS_MODE_64 : CS_MODE_32;
		if (cs_open(CS_ARCH_X86, mode, &fast) ||
		    cs_open(CS_ARCH_X86, mode, &canonical))
			return 2;
		cs_opt_mnem other = { X86_INS_UD2, "unused-ud2" };
		if (cs_option(canonical, CS_OPT_MNEMONIC, (size_t)&other))
			return 2;
		for (unsigned with = 0; with < 2; ++with) {
			if (cs_option(fast, CS_OPT_DETAIL, with ? CS_OPT_ON : CS_OPT_OFF) ||
			    cs_option(canonical, CS_OPT_DETAIL, with ? CS_OPT_ON : CS_OPT_OFF))
				return 2;
			for (unsigned prefix = 2; prefix <= 3; ++prefix)
			for (unsigned f = 0; f < 256; f += 2)
			for (unsigned op = 0; op < sizeof(opcodes) / sizeof(*opcodes); ++op)
			for (unsigned a = 0; a < 4; ++a) {
				uint8_t bytes[11] = {0};
				bytes[0] = prefix == 2 ? 0xc5 : 0xc4;
				if (prefix == 3)
					bytes[1] = (uint8_t)((~(f >> 2) & 7) << 5) |
						   (opcodes[op] == 0xf0 ? 3 : 1);
				bytes[prefix - 1] = (uint8_t)(f | (a & 1));
				bytes[prefix] = (uint8_t)opcodes[op];
				bytes[prefix + 1] = addressing[a];
				bytes[prefix + 2] = 0x24;
				for (unsigned size = prefix + 1; size <= sizeof(bytes); ++size) {
					cs_insn x, y;
					cs_detail dx, dy;
					memset(&x, 0x5a, sizeof(x));
					x.is_alias = x.usesAliasDetails = x.illegal = false;
					memcpy(&y, &x, sizeof(y));
					memset(&dx, 0x5a, sizeof(dx));
					memcpy(&dy, &dx, sizeof(dy));
					x.detail = with ? &dx : NULL;
					y.detail = with ? &dy : NULL;
					const uint8_t *px = bytes, *py = bytes;
					size_t nx = size, ny = size;
					uint64_t ax = UINT64_MAX - 5, ay = ax;
					bool left = X86_disasmIterText(fast, &px, &nx, &ax, &x);
					bool right = cs_disasm_iter(canonical, &py, &ny, &ay, &y);
					x.detail = y.detail = NULL;
					if (left != right || px != py || nx != ny || ax != ay ||
					    cs_errno(fast) != cs_errno(canonical) ||
					    memcmp(&x, &y, sizeof(x)) || memcmp(&dx, &dy, sizeof(dx))) {
						fprintf(stderr, "mode=%d detail=%u prefix=%u flags=%u op=%x length=%u\n",
							mode, with, prefix, f, opcodes[op], size);
						return 3;
					}
					++checked;
					valid += left;
					details += left && with;
				}
			}
		}
		cs_close(&fast);
		cs_close(&canonical);
	}
	printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", checked, valid, details);
	return 0;
}

