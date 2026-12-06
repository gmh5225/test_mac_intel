/* Capstone Disassembly Engine */
/* SPDX-License-Identifier: BSD-3-Clause */

#include "arch/X86/X86Disassembler.h"
#include "cs_priv.h"
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

extern bool X86_getATTRegister32(csh, const uint8_t *, size_t, MCInst *,
				 uint16_t *, uint64_t, void *);

struct Observation {
	cs_insn insn;
	cs_detail detail;
	MCInst internal;
	uint16_t bytes;
};

static void observe(csh ud, struct Observation *result, bool storage)
{
	cs_struct *const h = (cs_struct *)(uintptr_t)ud;
	memset(&result->insn, 0x55, sizeof(result->insn));
	memset(&result->detail, 0x55, sizeof(result->detail));
	MCInst_Init(&result->internal, CS_ARCH_X86);
	result->insn.detail = storage ? &result->detail : NULL;
	result->internal.flat_insn = &result->insn;
	result->internal.csh = h;
	result->bytes = 0;
}

static bool equal_decode(const struct Observation *a, const struct Observation *b)
{
	const MCInst *x = &a->internal, *y = &b->internal;
	if (a->bytes != b->bytes ||
	    x->flags != y->flags || x->imm_size != y->imm_size ||
	    x->xAcquireRelease != y->xAcquireRelease || x->x86Lock != y->x86Lock ||
	    x->has_imm != y->has_imm || x->Opcode != y->Opcode ||
	    x->OpcodePub != y->OpcodePub || x->size != y->size ||
	    memcmp(x->x86_prefix, y->x86_prefix, sizeof(x->x86_prefix)) ||
	    memcmp(x->assembly, y->assembly, sizeof(x->assembly)) ||
	    memcmp(&a->detail, &b->detail, sizeof(cs_detail)))
		return false;
	for (unsigned i = 0; i < x->size; ++i) {
		const MCOperand *m = &x->Operands[i], *n = &y->Operands[i];
		if (m->Kind != n->Kind || m->MachineOperandType != n->MachineOperandType)
			return false;
		if (MCOperand_isReg(m) && MCOperand_getReg(m) != MCOperand_getReg(n))
			return false;
		if (MCOperand_isImm(m) && MCOperand_getImm(m) != MCOperand_getImm(n))
			return false;
	}
	return true;
}

int main(void)
{
	csh h;
	if (cs_open(CS_ARCH_X86, CS_MODE_32, &h) ||
	    cs_option(h, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT))
		return 1;
	cs_struct *const handle = (cs_struct *)(uintptr_t)h;
	uint64_t observed = 0, valid = 0;
	for (unsigned configuration = 0; configuration < 6; ++configuration) {
		const bool storage = configuration != 0;
		if (cs_option(h, CS_OPT_DETAIL, configuration < 2 || configuration == 5 ? CS_OPT_OFF : CS_OPT_ON) ||
		    cs_option(h, CS_OPT_TEXT, configuration >= 4 ? CS_OPT_OFF : CS_OPT_ON))
			return 2;
		for (unsigned payload = 0; payload < 256; ++payload) {
			for (unsigned opcode = 0; opcode < 256; ++opcode) {
				for (unsigned modrm = 0; modrm < 256; ++modrm) {
					if (modrm < 0xc0 && (modrm & 0x17))
						continue;
					if ((payload & 0xc3) != 0xc1 && (modrm & 7))
						continue;
					const uint8_t bytes[] = { 0xc5, payload, opcode, modrm, 0x84, 0x59, 0x11, 0 };
					const size_t available = configuration == 3 ? 3 : sizeof(bytes);
					struct Observation a, b;
					observe(h, &a, storage);
					observe(h, &b, storage);
					bool x = handle->disasm(h, bytes, available, &a.internal, &a.bytes, 0x401000, handle->getinsn_info);
					bool y = X86_getATTRegister32(h, bytes, available, &b.internal, &b.bytes, 0x401000, handle->getinsn_info);
					if (x != y || (x && !equal_decode(&a, &b))) {
						fprintf(stderr, "%02x %02x %02x config=%u valid=%u/%u flags=%u/%u imm=%u/%u bytes=%u/%u ops=%u/%u\n",
						        payload, opcode, modrm, configuration, x, y,
						        a.internal.flags, b.internal.flags, a.internal.imm_size, b.internal.imm_size,
						        a.bytes, b.bytes, a.internal.size, b.internal.size);
						return 3;
					}
					++observed;
					valid += x;
				}
			}
		}
	}
	printf("%" PRIu64 " headers, %" PRIu64 " valid records\n", observed, valid);
	cs_close(&h);
	return 0;
}

