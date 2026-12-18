/* Test driver only. Use the same handle layout as cs.c; install outside timers. */
#include "arch/X86/X86Mapping.h"
#define DECLARE(k) extern void axis_##k(const cs_insn *, cs_regs, uint8_t *, cs_regs, uint8_t *)
DECLARE(0);
DECLARE(1);
DECLARE(2);
DECLARE(3);
static const GetRegisterAccess_t accessors[] = {
	axis_0, axis_1, axis_2, axis_3, X86_reg_access, axis_3
};
int choose_access(csh h, unsigned which);
int choose_access(csh h, unsigned which)
{
	cs_struct *s = (cs_struct *)(uintptr_t)h;
	if (which >= 6 || s->arch != CS_ARCH_X86 || s->reg_access != X86_reg_access)
		return -1;
	s->reg_access = accessors[which];
	return 0;
}
int verify_access(const cs_insn *insn);
int verify_access(const cs_insn *insn)
{
	cs_regs rd, wr, ref_rd, ref_wr;
	uint8_t nr, nw, r0, w0;
	X86_reg_access(insn, ref_rd, &r0, ref_wr, &w0);
	for (unsigned k=0;k<4;++k) {
		accessors[k](insn, rd, &nr, wr, &nw);
		if (nr != r0 || nw != w0)
			return -1;
		for (unsigned j=0;j<nr;++j)
			if (rd[j]!=ref_rd[j])
				return -1;
		for (unsigned j=0;j<nw;++j)
			if (wr[j]!=ref_wr[j])
				return -1;
	}
	return 0;
}
