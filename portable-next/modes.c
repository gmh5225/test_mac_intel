#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static uint64_t digest = UINT64_C(14695981039346656037);
static void mix(const void *value, size_t n)
{
	const uint8_t *bytes = (const uint8_t *)value;
	for (size_t i = 0; i < n; ++i)
		digest = (digest ^ bytes[i]) * UINT64_C(1099511628211);
}
int main(int argc, char **argv)
{
	const cs_mode modes[] = {
		CS_MODE_32, CS_MODE_64, CS_MODE_PWR7, CS_MODE_PWR8, CS_MODE_PWR9, CS_MODE_PWR10,
		CS_MODE_PPC_ISA_FUTURE, CS_MODE_QPX, CS_MODE_SPE, CS_MODE_PS, CS_MODE_BOOKE,
		CS_MODE_MSYNC, CS_MODE_MODERN_AIX_AS, CS_MODE_AIX_OS, CS_MODE_SPE | CS_MODE_PS,
		CS_MODE_QPX | CS_MODE_SPE | CS_MODE_PS, CS_MODE_PWR7 | CS_MODE_PWR10
	};
	uint64_t accepted = 0, rejected = 0;
	if (argc != 2 || !cs_support(CS_ARCH_PPC)) return 1;
	FILE *input = fopen(argv[1], "rb");
	if (!input) return 2;
	for (size_t m = 0; m < sizeof(modes) / sizeof(modes[0]); ++m) {
		for (unsigned be = 0; be < 2; ++be) {
			csh h;
			if (cs_open(CS_ARCH_PPC, (cs_mode)(modes[m] | (be ? CS_MODE_BIG_ENDIAN : 0)), &h)) return 3;
			for (unsigned out = 0; out < 4; ++out) {
				if (cs_option(h, CS_OPT_TEXT, out & 1 ? CS_OPT_ON : CS_OPT_OFF) ||
				    cs_option(h, CS_OPT_DETAIL, out & 2 ? CS_OPT_ON : CS_OPT_OFF)) return 4;
				rewind(input);
				uint8_t row[9];
				while (fread(row, sizeof(row), 1, input) == 1) {
					const uint8_t *p = row + 1;
					size_t left = row[0];
					uint64_t pc = UINT64_C(0x12344000);
					cs_insn i;
					cs_detail detail;
					memset(&i, 0x5a, sizeof(i));
					memset(&detail, 0x5a, sizeof(detail));
					i.is_alias = i.usesAliasDetails = i.illegal = false;
					i.detail = out & 2 ? &detail : NULL;
					bool ok = cs_disasm_iter(h, &p, &left, &pc, &i);
					if (i.detail != (out & 2 ? &detail : NULL)) return 5;
					cs_err error = cs_errno(h);
					if (p < row + 1 || p > row + 1 + row[0]) return 6;
					size_t consumed = (size_t)(p - (row + 1));
					i.detail = NULL;
					mix(&ok,sizeof(ok)); mix(&error,sizeof(error));
					mix(&consumed,sizeof(consumed)); mix(&left,sizeof(left)); mix(&pc,sizeof(pc));
					mix(&i,sizeof(i));
					if (out & 2) mix(&detail, sizeof(detail));
					if (ok) ++accepted; else ++rejected;
				}
				if (!feof(input)) return 7;
			}
			if (cs_close(&h)) return 8;
		}
	}
	if (fclose(input)) return 9;
	printf("%" PRIu64 " %" PRIu64 " %016" PRIx64 "\n", accepted, rejected, digest);
	return !accepted || !rejected;
}

