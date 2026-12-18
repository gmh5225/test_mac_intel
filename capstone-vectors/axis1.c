/* Derived from NeverSight/capstone: 871cf6f1544968e586c6423eced7e562ba234f87 arch/X86/X86Mapping.c, BSD. */
#include <string.h>
#include "arch/X86/X86Mapping.h"
void axis_1(const cs_insn *, cs_regs, uint8_t *, cs_regs, uint8_t *);
static inline void copyImplicitRegisters(uint16_t *dst, const uint16_t *src,
					 uint8_t count)
{
	while (count) {
		if (count == 1) {
			dst[0] = src[0];
			return;
		}
		count -= 2;
		memcpy(dst + count, src + count, 2 * sizeof(*src));
	}
}

static inline bool hasAccessRegister(const uint16_t *regs, unsigned int count,
				     unsigned int id)
{
	while (count) {
		if (regs[--count] == id)
			return true;
	}
	return false;
}

void axis_1(const cs_insn *insn, cs_regs regs_read,
		    uint8_t *regs_read_count, cs_regs regs_write,
		    uint8_t *regs_write_count)
{
	unsigned int i = 0;
	uint8_t read_count, write_count;
	const cs_detail *detail = insn->detail;
	const cs_x86 *x86 = &detail->x86;

	read_count = detail->regs_read_count;
	write_count = detail->regs_write_count;

	// implicit registers
	if ((read_count | write_count) != 0) {
		copyImplicitRegisters(regs_read, detail->regs_read, read_count);
		if (write_count == 2)
			memcpy(regs_write, detail->regs_write,
			       2 * sizeof(*regs_write));
		else if (write_count == 1)
			regs_write[0] = detail->regs_write[0];
		else
			copyImplicitRegisters(regs_write, detail->regs_write,
					      write_count);
	} else if (x86->op_count) {
		/* With no implicit accesses the first register is new. A
		 * memory operand without a segment or index adds at most
		 * one base read; leave complex addresses to the loop. */
		const cs_x86_op *first = x86->operands;
		if (first->type == X86_OP_REG) {
			if (first->access & CS_AC_READ) {
				regs_read[0] = first->reg;
				read_count = 1;
			}
			if (first->access & CS_AC_WRITE) {
				regs_write[0] = first->reg;
				write_count = 1;
			}
			i = 1;
		} else if (first->type == X86_OP_MEM &&
			   first->mem.segment == X86_REG_INVALID &&
			   first->mem.index == X86_REG_INVALID) {
			read_count = first->mem.base != X86_REG_INVALID;
			if (read_count)
				regs_read[0] = first->mem.base;
			i = 1;
		}
	}

	// explicit registers
	const cs_x86_op *op = x86->operands + i;
	for (; i < x86->op_count; ++i, ++op) {
		switch ((int)op->type) {
		case X86_OP_REG:
			if ((op->access & CS_AC_READ) &&
			    !hasAccessRegister(regs_read, read_count,
					       op->reg)) {
				regs_read[read_count] = op->reg;
				read_count++;
			}
			if ((op->access & CS_AC_WRITE) &&
			    !hasAccessRegister(regs_write, write_count,
					       op->reg)) {
				regs_write[write_count] = op->reg;
				write_count++;
			}
			break;
		case X86_OP_MEM:
			// registers appeared in memory references always being read
			if ((op->mem.segment != X86_REG_INVALID)) {
				regs_read[read_count] = op->mem.segment;
				read_count++;
			}
			if ((op->mem.base != X86_REG_INVALID) &&
			    !hasAccessRegister(regs_read, read_count,
					       op->mem.base)) {
				regs_read[read_count] = op->mem.base;
				read_count++;
			}
			if ((op->mem.index != X86_REG_INVALID) &&
			    !hasAccessRegister(regs_read, read_count,
					       op->mem.index)) {
				regs_read[read_count] = op->mem.index;
				read_count++;
			}
		default:
			break;
		}
	}

	*regs_read_count = read_count;
	*regs_write_count = write_count;
}
