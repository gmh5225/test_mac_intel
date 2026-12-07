#include <capstone/capstone.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

void __real_X86_reg_access(const cs_insn *, cs_regs, uint8_t *, cs_regs, uint8_t *);
void __wrap_X86_reg_access(const cs_insn *, cs_regs, uint8_t *, cs_regs, uint8_t *);

int main(void)
{
	const x86_reg names[] = {X86_REG_INVALID,X86_REG_RAX,X86_REG_R15,
		X86_REG_EIP,X86_REG_RIP,X86_REG_XMM0,X86_REG_YMM31,X86_REG_ZMM31};
	cs_detail d = {0};
	cs_insn insn = {.id = X86_INS_VFMADD213PD, .detail = &d};
	d.x86.op_count = 3;
	unsigned verified = 0;
	for (unsigned types = 0; types < 8; types++) {
		for (unsigned access = 0; access < 64; access++) {
			for (unsigned selection = 0; selection < 512; selection++) {
				for (unsigned i = 0; i < 3; i++) {
					cs_x86_op *op = &d.x86.operands[i];
					const x86_reg reg = names[(selection >> (3*i)) & 7];
					op->access = (cs_ac_type)(((access >> (2*i)) & 3) |
						((selection & 0x80) ? 0x80 : 0));
					if ((types >> i) & 1) {
						op->type = X86_OP_MEM;
						op->mem.segment = names[(selection >> 5) & 7];
						op->mem.base = reg;
						op->mem.index = names[(selection >> i) & 7];
					} else {
						op->type = X86_OP_REG;
						op->reg = reg;
					}
				}
				const unsigned counts[] = {0,1,3};
				for (unsigned implicit = 0; implicit < 3; implicit++) {
					d.regs_read_count = counts[implicit];
					d.regs_write_count = counts[implicit];
					for (unsigned i = 0; i < counts[implicit]; i++) {
						d.regs_read[i] = names[i+1];
						d.regs_write[i] = names[7-i];
					}
					cs_regs a[2], b[2];
					uint8_t ac[2], bc[2];
					memset(a,0xa5,sizeof(a));
					memcpy(b,a,sizeof(b));
					__real_X86_reg_access(&insn,a[0],&ac[0],a[1],&ac[1]);
					__wrap_X86_reg_access(&insn,b[0],&bc[0],b[1],&bc[1]);
					if (memcmp(a,b,sizeof(a)) || memcmp(ac,bc,sizeof(ac)))
						return 2;
					verified++;
				}
			}
		}
	}
	printf("%u\n",verified);
}
