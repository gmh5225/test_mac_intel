#include "MCInst.h"
#include "Mapping.h"
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
	MCOperandInfo ops[MAX_MC_OPS] = { 0 };
	MCInst inst;
	cs_insn insn = { 0 };
	cs_detail detail = { 0 };
	MCInstrDesc desc = { .OpInfo = ops };
	uint32_t rng = 0x9e3779b9;
	uint64_t checked = 0;
	for (unsigned trial = 0; trial < 128; ++trial) {
		uint8_t targets[MAX_MC_OPS];
		memset(targets, 0xff, sizeof(targets));
		MCInst_Init(&inst, CS_ARCH_RISCV);
		insn.detail = trial & 1 ? &detail : NULL;
		inst.flat_insn = &insn;
		detail.writeback = false;
		bool has_writeback = false;
		for (unsigned update = 0; update < 200; ++update) {
			rng = rng * UINT32_C(1664525) + UINT32_C(1013904223);
			desc.NumOperands = (rng >> 20) % (MAX_MC_OPS + 1);
			memset(ops, 0, sizeof(ops));
			for (unsigned src = 0; src < desc.NumOperands; ++src) {
				rng = rng * UINT32_C(1664525) + UINT32_C(1013904223);
				if (rng >> 30) continue;
				unsigned dest = (rng >> 19) & 15;
				targets[src] = (uint8_t)dest;
				ops[src].Constraints = CONSTRAINT_MCOI_TIED_TO(dest);
				has_writeback = true;
			}
			MCInst_handleWriteback(&inst, &desc, 1);
			if (detail.writeback != (has_writeback && insn.detail != NULL)) return 2;
			for (unsigned op = 0; op < MAX_MC_OPS; ++op) {
				bool target = memchr(targets, op, sizeof(targets)) != NULL;
				bool source = targets[op] != 0xff;
				if (MCInst_opIsTied(&inst, op) != target || MCInst_opIsTying(&inst, op) != source) return 3;
				for (unsigned access = 0; access < 4; ++access) {
					unsigned expected = access;
					if (target || source) expected |= access == CS_AC_READ ? CS_AC_WRITE : CS_AC_READ;
					if (mapping_operand_access(&inst, op, (cs_ac_type)access) != expected) return 4;
					++checked;
				}
			}
			if (!(update % 11)) MCInst_clear(&inst);
		}
	}
	printf("%" PRIu64 "\n", checked);
	return 0;
}

