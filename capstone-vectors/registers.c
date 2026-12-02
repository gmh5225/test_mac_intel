#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include "arch/X86/X86FeatureExtension.h"

#define GET_REGINFO_ENUM
#include "arch/X86/X86GenRegisterInfo.inc"

extern unsigned short X86_register_map(unsigned short);

int main(void)
{
	static const struct {
		unsigned mc, public_id;
	} ordinary[] = {
		{ 0, 0 },
#include "arch/X86/X86MappingReg.inc"
	};
	const unsigned short first[] = {
		X86_REG_R16B, X86_REG_R16W, X86_REG_R16D, X86_REG_R16,
	};
	uint64_t digest = 0;
	unsigned nonzero = 0;
	for (unsigned i = 0; i <= UINT16_MAX; ++i) {
		unsigned expected = 0;
		if (i < sizeof(ordinary) / sizeof(ordinary[0])) {
			if (ordinary[i].mc != i)
				return 2;
			expected = ordinary[i].public_id;
		} else if (i >= X86_FEATURE_MC_GPR_BASE &&
			   i - X86_FEATURE_MC_GPR_BASE < 64) {
			unsigned offset = i - X86_FEATURE_MC_GPR_BASE;
			expected = first[offset / 16] + offset % 16;
		}
		unsigned result = X86_register_map((unsigned short)i);
		if (result != expected) {
			fprintf(stderr, "%04x expected %u received %u\n", i, expected, result);
			return 3;
		}
		nonzero += result != 0;
		digest = (digest ^ result) * UINT64_C(1099511628211);
	}
	printf("65536 %u %" PRIu64 "\n", nonzero, digest);
	return 0;
}

