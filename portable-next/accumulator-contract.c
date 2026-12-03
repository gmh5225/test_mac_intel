#include <capstone/capstone.h>
#include <stdio.h>

int main(void)
{
	static const unsigned int ids[] = { X86_INS_ADD, X86_INS_OR, X86_INS_ADC,
		X86_INS_SBB, X86_INS_AND, X86_INS_SUB, X86_INS_XOR, X86_INS_CMP };
	csh handle;
	if (cs_open(CS_ARCH_X86, CS_MODE_32, &handle) != CS_ERR_OK ||
	    cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON) != CS_ERR_OK)
		return 1;
	cs_insn *record = cs_malloc(handle);
	if (!record)
		return 1;
	for (unsigned int group = 0; group < 8; ++group) {
		for (unsigned int wide = 0; wide <= 1; ++wide) {
			const unsigned int width = wide ? 4 : 1;
			const uint8_t code[] = { (uint8_t)(4 + group * 8 + wide), 0x7f, 0, 0, 0 };
			for (unsigned int size = 0; size <= 1 + width; ++size) {
				const uint8_t *cursor = code;
				uint64_t address = 0x1000;
				size_t left = size;
				const bool decoded = cs_disasm_iter(handle, &cursor, &left, &address, record);
				const bool complete = size == 1 + width;
				if (decoded != complete || cursor != code + (decoded ? size : 0) ||
				    left != (decoded ? 0 : size) || address != 0x1000u + (decoded ? size : 0))
					return 2;
				if (!decoded)
					continue;
				if (record->id != ids[group] || record->size != size)
					return 3;
				if (cs_support(CS_SUPPORT_DIET))
					continue;
				const cs_x86 *x86 = &record->detail->x86;
				if (x86->encoding.imm_offset != 1 || x86->encoding.imm_size != width ||
				    x86->op_count != 2 || x86->operands[0].type != X86_OP_REG ||
				    x86->operands[0].reg != (wide ? X86_REG_EAX : X86_REG_AL) ||
				    x86->operands[1].type != X86_OP_IMM || x86->operands[1].imm != 0x7f) {
					fprintf(stderr, "unexpected accumulator detail for opcode %02x\n", code[0]);
					return 4;
				}
			}
		}
	}
	cs_free(record, 1);
	cs_close(&handle);
	return 0;
}

