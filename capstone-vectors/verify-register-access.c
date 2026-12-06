#include <capstone/capstone.h>
#include "arch/X86/X86Mapping.h"
#include "cs_priv.h"
#include <stdio.h>
#include <string.h>

static int compare(csh handle, const cs_insn *insn)
{
	cs_regs expect_read, expect_write, got_read, got_write;
	const unsigned char sentinel = 0x7f;
	memset(expect_read, sentinel, sizeof(expect_read));
	memset(expect_write, sentinel, sizeof(expect_write));
	memset(got_read, sentinel, sizeof(got_read));
	memset(got_write, sentinel, sizeof(got_write));
	uint8_t nr = 255, nw = 255, gr = 255, gw = 255;
	X86_reg_access(insn, expect_read, &nr, expect_write, &nw);
	return cs_regs_access(handle, insn, got_read, &gr, got_write, &gw) == CS_ERR_OK &&
	       gr == nr && gw == nw && memcmp(expect_read, got_read, sizeof(got_read)) == 0 &&
	       memcmp(expect_write, got_write, sizeof(got_write)) == 0;
}

int main(void)
{
	const x86_reg regs[] = { X86_REG_XMM0, X86_REG_XMM1, X86_REG_YMM2,
				X86_REG_EAX, X86_REG_ESP, X86_REG_EFLAGS, X86_REG_K1, X86_REG_R9D };
	csh h;
	if (cs_open(CS_ARCH_X86, CS_MODE_32, &h) != CS_ERR_OK)
		return 1;
	cs_struct *handle = (cs_struct *)(uintptr_t)h;
	if (handle->reg_access != X86_reg_access ||
	    cs_option(h, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT) != CS_ERR_OK ||
	    handle->reg_access == X86_reg_access ||
	    cs_option(h, CS_OPT_DETAIL, CS_OPT_ON) != CS_ERR_OK)
		return 2;
	const GetRegisterAccess_t att = handle->reg_access;
	unsigned checked = 0;
	for (unsigned count = 2; count <= 3; ++count) {
		for (unsigned access = 0; access < 64; ++access) {
			for (unsigned selection = 0; selection < 512; ++selection) {
				for (unsigned form = 0; form < 4; ++form) {
					cs_detail detail = { 0 };
					cs_insn insn = { .id = X86_INS_MOVDQA,
							 .detail = &detail };
					detail.x86.op_count = count;
					for (unsigned i = 0; i < count; ++i) {
						cs_x86_op *operand = &detail.x86.operands[i];
						operand->type = X86_OP_REG;
						operand->access = (access >> (2 * i)) & 3;
						operand->reg = regs[(selection >> (3 * i)) & 7];
					}
					if (form == 1) {
						detail.x86.operands[0].type = X86_OP_MEM;
						detail.x86.operands[0].mem.base = X86_REG_ESP;
						detail.x86.operands[0].mem.index = X86_REG_EAX;
					} else if (form == 2) {
						detail.regs_read_count = 1;
						detail.regs_read[0] = X86_REG_EAX;
					} else if (form == 3) {
						detail.regs_write_count = 1;
						detail.regs_write[0] = X86_REG_EAX;
					}
					if (!compare(h, &insn))
						return 3;
					++checked;
				}
			}
		}
	}
	if (cs_option(h, CS_OPT_MODE, CS_MODE_64) != CS_ERR_OK ||
	    handle->reg_access != X86_reg_access ||
	    cs_option(h, CS_OPT_MODE, CS_MODE_32) != CS_ERR_OK ||
	    handle->reg_access != att ||
	    cs_option(h, CS_OPT_SYNTAX, CS_OPT_SYNTAX_INTEL) != CS_ERR_OK ||
	    handle->reg_access != X86_reg_access ||
	    cs_option(h, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT) != CS_ERR_OK ||
	    handle->reg_access != att)
		return 4;
	cs_close(&h);
	printf("%u register-access records agree\n", checked);
	return 0;
}

