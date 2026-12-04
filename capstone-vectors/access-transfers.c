#include "utils.h"
#include <capstone/capstone.h>
#include <string.h>
static inline uint8_t appendMemoryRegisters(const x86_op_mem *mem,
					    cs_regs regs, uint8_t count)
{
	if (mem->segment != X86_REG_INVALID)
		regs[count++] = mem->segment;
	if (mem->base != X86_REG_INVALID &&
	    !arr_exist_inline(regs, count, mem->base))
		regs[count++] = mem->base;
	if (mem->index != X86_REG_INVALID &&
	    !arr_exist_inline(regs, count, mem->index))
		regs[count++] = mem->index;
	return count;
}

void transfer_access(const cs_insn *insn, cs_regs regs_read,
		    uint8_t *regs_read_count, cs_regs regs_write,
		    uint8_t *regs_write_count)
{
	uint8_t i;
	uint8_t read_count, write_count;
	cs_x86 *x86 = &(insn->detail->x86);

	read_count = insn->detail->regs_read_count;
	write_count = insn->detail->regs_write_count;

	/* A write-only destination followed by memory has no register-list
	 * search before its address. Preserve operand order if the caller's
	 * read and write arrays overlap. */
	if (!read_count && !write_count && x86->op_count == 2) {
		const cs_x86_op *first = &x86->operands[0];
		const cs_x86_op *second = &x86->operands[1];
		if (first->type == X86_OP_REG && first->access == CS_AC_WRITE &&
		    second->type == X86_OP_MEM) {
			regs_write[0] = first->reg;
			write_count = 1;
			read_count = appendMemoryRegisters(&second->mem,
							   regs_read, 0);
			goto done;
		}
		if (first->type == X86_OP_MEM && second->type == X86_OP_REG &&
		    second->access == CS_AC_READ) {
			read_count = appendMemoryRegisters(&first->mem, regs_read, 0);
			if (!arr_exist_inline(regs_read, read_count, second->reg))
				regs_read[read_count++] = second->reg;
			goto done;
		}
	}

	// implicit registers
	if (read_count == 1)
		regs_read[0] = insn->detail->regs_read[0];
	else if (read_count != 0)
		memcpy(regs_read, insn->detail->regs_read,
		       read_count * sizeof(insn->detail->regs_read[0]));
	if (write_count == 1)
		regs_write[0] = insn->detail->regs_write[0];
	else if (write_count != 0)
		memcpy(regs_write, insn->detail->regs_write,
		       write_count * sizeof(insn->detail->regs_write[0]));

	// explicit registers
	for (i = 0; i < x86->op_count; i++) {
		cs_x86_op *op = &(x86->operands[i]);
		switch ((int)op->type) {
		case X86_OP_REG:
			if ((op->access & CS_AC_READ) &&
			    !arr_exist_inline(regs_read, read_count, op->reg)) {
				regs_read[read_count] = op->reg;
				read_count++;
			}
			if ((op->access & CS_AC_WRITE) &&
			    !arr_exist_inline(regs_write, write_count,
					      op->reg)) {
				regs_write[write_count] = op->reg;
				write_count++;
			}
			break;
		case X86_OP_MEM:
			read_count = appendMemoryRegisters(&op->mem, regs_read,
							   read_count);
			break;
		default:
			break;
		}
	}

done:
	*regs_read_count = read_count;
	*regs_write_count = write_count;
}
