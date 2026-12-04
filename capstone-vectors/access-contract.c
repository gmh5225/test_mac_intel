#include <capstone/capstone.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef void Access(const cs_insn *, cs_regs, uint8_t *, cs_regs, uint8_t *);
Access baseline_access, CONTRACT_WALKER;
static Access *variants[]={CONTRACT_WALKER};

struct Result {
	uint16_t registers[129];
	uint8_t counts[2];
};

static uint32_t state = 438069;
static uint32_t draw(void)
{
	state ^= state << 13;
	state ^= state >> 17;
	state ^= state << 5;
	return state;
}

static void observe(Access *access, const cs_detail *input, unsigned offset,
		    unsigned count_slot, struct Result *result)
{
	cs_detail detail;
	memcpy(&detail, input, sizeof(detail));
	cs_insn insn = { 0 };
	insn.detail = &detail;
	memset(result, 0xa5, sizeof(*result));
	access(&insn, result->registers, result->counts,
	       result->registers + offset, result->counts + count_slot);
}

int main(void)
{
	static const unsigned offsets[] = { 0, 1, 2, 64 };
	static const unsigned values[] = { X86_REG_INVALID, X86_REG_RAX,
		X86_REG_RBX, X86_REG_FS, X86_REG_RAX, 65535, 65536, 65537 };
	static const unsigned types[] = { X86_OP_REG, X86_OP_MEM, X86_OP_IMM,
		X86_OP_INVALID };
	unsigned tested = 0;
	for (unsigned n = 0; n < 100000; ++n) {
		cs_detail input = { 0 };
		const unsigned shape = n % 4;
		input.regs_read_count = n % 7 ? 0 : draw() % (MAX_IMPL_R_REGS + 1u);
		input.regs_write_count = n % 6 ? 0 : draw() % (MAX_IMPL_W_REGS + 1u);
		for (unsigned i = 0; i < input.regs_read_count; ++i)
			input.regs_read[i] = (uint16_t)values[draw() % 8];
		for (unsigned i = 0; i < input.regs_write_count; ++i)
			input.regs_write[i] = (uint16_t)values[draw() % 8];
		input.x86.op_count = shape < 2 ? 2 : draw() % 9;
		for (unsigned i = 0; i < input.x86.op_count; ++i) {
			cs_x86_op *op = &input.x86.operands[i];
			op->type = shape < 2 ? (shape == i ? X86_OP_REG : X86_OP_MEM) : types[draw() % 4];
			op->access = shape < 2 ? (shape ? CS_AC_READ : CS_AC_WRITE) : draw() % 8;
			if (op->type == X86_OP_REG) {
				op->reg = values[draw() % 8];
			} else if (op->type == X86_OP_MEM) {
				op->mem.base = values[draw() % 8];
				op->mem.index = values[draw() % 8];
				op->mem.segment = values[draw() % 8];
			}
		}
		if (n % 5 < 2) {
			input.regs_read_count = input.regs_write_count = 0;
			input.x86.op_count = 1 + n % 8;
			input.x86.operands[0].type = X86_OP_REG;
			input.x86.operands[0].access = n % 4;
			input.x86.operands[0].reg = values[draw() % 8];
			if (input.x86.op_count > 1) {
				input.x86.operands[1].type = X86_OP_REG;
				input.x86.operands[1].access = CS_AC_READ;
				input.x86.operands[1].reg = n % 2 ? values[draw() % 8] : input.x86.operands[0].reg;
			}
		}
		for (unsigned i = 0; i < 4; ++i)
			for (unsigned slot = 0; slot < 2; ++slot) {
				struct Result a, b;
                observe(baseline_access, &input, offsets[i], slot, &a);
                for (size_t v=0;v<sizeof(variants)/sizeof(variants[0]);++v) {
                    observe(variants[v], &input, offsets[i], slot, &b);
                    if (memcmp(&a, &b, sizeof a)) {
                        fprintf(stderr,"Mismatch in variant %zu record %u offset %u count slot %u\n",v,n,offsets[i],slot);
                        return 1;
                    }
                }
				++tested;
			}
	}
	printf("%u\n", tested);
	return 0;
}

