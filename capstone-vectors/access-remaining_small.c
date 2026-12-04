#include "utils.h"
#include <capstone/capstone.h>
#include <string.h>
static inline void getExplicitRegisters(const cs_x86 *x86, cs_regs regs_read,
					uint8_t *regs_read_count, cs_regs regs_write,
					uint8_t *regs_write_count, uint8_t read_count,
					uint8_t write_count)
{
	// explicit registers
	const cs_x86_op *op = x86->operands;
	for (unsigned remaining = x86->op_count; remaining; --remaining, ++op) {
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
			// registers appeared in memory references always being read
			if ((op->mem.segment != X86_REG_INVALID)) {
				regs_read[read_count] = op->mem.segment;
				read_count++;
			}
			if ((op->mem.base != X86_REG_INVALID) &&
			    !arr_exist_inline(regs_read, read_count,
					      op->mem.base)) {
				regs_read[read_count] = op->mem.base;
				read_count++;
			}
			if ((op->mem.index != X86_REG_INVALID) &&
			    !arr_exist_inline(regs_read, read_count,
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

#if defined(_MSC_VER)
__declspec(noinline)
#elif defined(__GNUC__)
__attribute__((noinline))
#endif
static void getMultipleImplicitRegisters(const cs_insn *insn, cs_regs regs_read,
		    uint8_t *regs_read_count, cs_regs regs_write,
		    uint8_t *regs_write_count)
{
	uint8_t read_count, write_count;
	cs_x86 *x86 = &(insn->detail->x86);

	read_count = insn->detail->regs_read_count;
	write_count = insn->detail->regs_write_count;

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
	getExplicitRegisters(x86, regs_read, regs_read_count, regs_write,
			     regs_write_count, read_count, write_count);
}

void remaining_small_access(const cs_insn *insn, cs_regs regs_read,
		    uint8_t *regs_read_count, cs_regs regs_write,
		    uint8_t *regs_write_count)
{
	uint8_t read_count, write_count;
	cs_x86 *x86 = &(insn->detail->x86);

	read_count = insn->detail->regs_read_count;
	write_count = insn->detail->regs_write_count;

	if ((read_count | write_count) > 1) {
		getMultipleImplicitRegisters(insn, regs_read, regs_read_count,
					     regs_write, regs_write_count);
		return;
	}
	if (read_count)
		regs_read[0] = insn->detail->regs_read[0];
	if (write_count)
		regs_write[0] = insn->detail->regs_write[0];
	getExplicitRegisters(x86, regs_read, regs_read_count, regs_write,
			     regs_write_count, read_count, write_count);
}
