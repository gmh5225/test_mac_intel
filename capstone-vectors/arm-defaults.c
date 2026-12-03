#include "Mapping.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

void ARM_init_cs_detail(MCInst *);
void ARM_setup_op(cs_arm_op *);

struct guarded_detail {
	uint8_t before[16];
	cs_detail detail;
	uint8_t after[16];
};

int main(void)
{
	unsigned long count = 0;
	for (unsigned seed = 0; seed <= 255; seed++) {
		cs_arm_op operand, expected_operand;
		memset(&operand, seed, sizeof(operand));
		memset(&expected_operand, 0, sizeof(expected_operand));
		expected_operand.type = ARM_OP_INVALID;
		expected_operand.vector_index = -1;
		expected_operand.neon_lane = -1;
		ARM_setup_op(&operand);
		if (memcmp(&operand, &expected_operand, sizeof(operand))) return 2;
		count++;
		for (unsigned opts = 0; opts < 16; opts++)
			for (unsigned present = 0; present <= 1; present++) {
				struct guarded_detail data, expected;
				cs_struct handle = { 0 };
				cs_insn insn = { 0 };
				MCInst mi = { 0 };

				memset(&data, seed, sizeof(data));
				memcpy(&expected, &data, sizeof(data));
				handle.arch = CS_ARCH_ARM;
				handle.detail_opt = opts;
				insn.detail = present ? &data.detail : NULL;
				mi.csh = &handle;
				mi.flat_insn = &insn;
				if (present && (opts & CS_OPT_ON)) {
					memset(&expected.detail, 0,
					       offsetof(cs_detail, arm) + sizeof(cs_arm));
					expected.detail.arm.cc = ARMCC_UNDEF;
					expected.detail.arm.vcc = ARMVCC_None;
					for (unsigned i = 0; i < NUM_ARM_OPS; i++)
						memcpy(&expected.detail.arm.operands[i],
						       &expected_operand, sizeof(expected_operand));
				}
				ARM_init_cs_detail(&mi);
				if (memcmp(&data, &expected, sizeof(data))) {
					fprintf(stderr, "seed %u options %u detail %u\n", seed, opts, present);
					return 3;
				}
				count++;
			}
	}
	printf("%lu %zu %zu %zu\n", count, sizeof(cs_arm_op),
	       offsetof(cs_detail, arm)+sizeof(cs_arm), sizeof(cs_detail));
	return 0;
}

