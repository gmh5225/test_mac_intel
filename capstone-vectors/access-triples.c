#include <capstone/capstone.h>
void X86_reg_access(const cs_insn *insn, cs_regs regs_read,
		    uint8_t *regs_read_count, cs_regs regs_write,
		    uint8_t *regs_write_count);
/* With no implicit registers, these short explicit lists need at most
 * two prior reads for deduplication. Keep the ordinary walker for the
 * remaining forms. Use the live output so overlapping lists retain order. */
void triples_access(const cs_insn *insn, cs_regs regs_read,
		    uint8_t *regs_read_count, cs_regs regs_write,
		    uint8_t *regs_write_count)
{
	const cs_detail *detail = insn->detail;
	const cs_x86 *x86 = &detail->x86;
	const cs_x86_op *op = x86->operands;
	if (detail->regs_read_count || detail->regs_write_count ||
	    (x86->op_count != 2 && x86->op_count != 3) || op[0].type != X86_OP_REG)
		goto generic;

	const bool read_reg = op[1].type == X86_OP_REG &&
			      op[1].access == CS_AC_READ;
	const bool memory = op[1].type == X86_OP_MEM &&
			    op[0].access == CS_AC_WRITE &&
			    op[1].mem.segment == X86_REG_INVALID;
	if (!read_reg && !memory && op[1].type != X86_OP_IMM)
		goto generic;
	if (x86->op_count == 3 &&
	    (!read_reg || op[2].type != X86_OP_REG || op[2].access != CS_AC_READ))
		goto generic;

	uint8_t reads = 0, writes = 0;
	if (op[0].access & CS_AC_READ)
		regs_read[reads++] = op[0].reg;
	if (op[0].access & CS_AC_WRITE)
		regs_write[writes++] = op[0].reg;
	if (read_reg) {
		if (!reads || regs_read[0] != op[1].reg)
			regs_read[reads++] = op[1].reg;
		if (x86->op_count == 3 && regs_read[0] != op[2].reg &&
		    (reads == 1 || regs_read[1] != op[2].reg))
			regs_read[reads++] = op[2].reg;
	} else if (memory) {
		if (op[1].mem.base != X86_REG_INVALID)
			regs_read[reads++] = op[1].mem.base;
		if (op[1].mem.index != X86_REG_INVALID &&
		    (!reads || regs_read[0] != op[1].mem.index))
			regs_read[reads++] = op[1].mem.index;
	}
	*regs_read_count = reads;
	*regs_write_count = writes;
	return;

generic:
	X86_reg_access(insn, regs_read, regs_read_count, regs_write, regs_write_count);
}
