#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#ifdef FIXED_ITER
extern bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);
#endif
static uint64_t digest = UINT64_C(14695981039346656037);
static void add(uint64_t value)
{
	digest = (digest ^ value) * UINT64_C(1099511628211);
}
static void bytes(const void *start, size_t n)
{
	const unsigned char *s = (const unsigned char *)start;
	for (size_t i = 0; i < n; ++i) add(s[i]);
}
static void operands(const cs_detail *d)
{
	const cs_x86 *x = &d->x86;
	add(d->regs_read_count); add(d->regs_write_count); add(d->groups_count);
	for (unsigned i = 0; i < d->regs_read_count; ++i) add(d->regs_read[i]);
	for (unsigned i = 0; i < d->regs_write_count; ++i) add(d->regs_write[i]);
	bytes(d->groups, d->groups_count);
	bytes(x->prefix, sizeof(x->prefix)); bytes(x->opcode, sizeof(x->opcode));
	add(x->rex); add(x->rex2); add(x->addr_size); add(x->modrm); add(x->sib); add(x->disp);
	add(x->sib_index); add(x->sib_scale); add(x->sib_base); add(x->eflags);
	add(x->avx_cc); add(x->xop_cc); add(x->sse_cc); add(x->avx_sae); add(x->avx_rm);
	bytes(&x->encoding, sizeof(x->encoding)); add(x->op_count);
	for (unsigned i = 0; i < x->op_count; ++i) {
		const cs_x86_op *op = &x->operands[i];
		add(op->type); add(op->size); add(op->access);
		add(op->avx_bcast); add(op->avx_zero_opmask);
		switch (op->type) {
		case X86_OP_MEM:
			add(op->mem.segment); add(op->mem.base); add(op->mem.index);
			add(op->mem.scale); add(op->mem.disp); break;
		case X86_OP_REG: add(op->reg); break;
		case X86_OP_IMM: add(op->imm); break;
		default: break;
		}
	}
}
int main(void)
{
	static const cs_mode modes[] = { CS_MODE_16, CS_MODE_32, CS_MODE_64 };
	static const uint8_t disp[] = {0, 1, 9, 0x7f, 0x80, 0xf0, 0xff};
	unsigned checked = 0, accepted = 0, memory = 0, skipped = 0, controls = 0;
	for (unsigned m = 0; m < 3; ++m) for (unsigned option = 0; option < 7; ++option) {
		csh h;
		if (cs_open(CS_ARCH_X86, modes[m], &h) != CS_ERR_OK) return 2;
		bool detail_on = option != 0 && option != 5;
		cs_err res = cs_option(h, CS_OPT_DETAIL, detail_on ? CS_OPT_ON : CS_OPT_OFF);
		if (res == CS_ERR_OK && (option == 2 || option == 6)) res = cs_option(h, CS_OPT_DETAIL, CS_OPT_ON | CS_OPT_DETAIL_REAL);
		if (res == CS_ERR_OK && (option == 3 || option >= 5)) res = cs_option(h, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT);
		if (res == CS_ERR_OK && option == 4) res = cs_option(h, CS_OPT_TEXT, CS_OPT_OFF);
		add(res);
		if (res != CS_ERR_OK) { ++skipped; cs_close(&h); continue; }
		const uint8_t nop = 0x90;
		const uint8_t *cur = &nop;
		size_t left = 1;
		uint64_t pc = 0x2000;
		cs_insn control = { 0 };
		cs_detail control_detail = { 0 };
		control.detail = detail_on ? &control_detail : NULL;
#ifdef FIXED_ITER
		bool valid = X86_disasmIterText(h, &cur, &left, &pc, &control);
#else
		bool valid = cs_disasm_iter(h, &cur, &left, &pc, &control);
#endif
		if (!valid || left || pc != 0x2001 || cur != &nop + 1 || control.id != X86_INS_NOP || control.size != 1) return 4;
		++controls;
		for (unsigned ll=0; ll<3; ++ll) for (unsigned rm=0; rm<8; ++rm)
		for (unsigned mod=0; mod<4; ++mod) for (unsigned field=0; field<8; ++field)
		for (unsigned w=0; w<2; ++w) for (unsigned d=0; d<sizeof(disp); ++d) {
			const unsigned mr=(mod<<6)|(field<<3)|rm;
			uint8_t raw[15]={0x62,(uint8_t)(0xf2 ^ (field<<5)),(uint8_t)(0x7d|(w<<7)),
					 (uint8_t)(8|(ll<<5)),0xa8,(uint8_t)mr};
			const unsigned sib=rm==4 && mod!=3;
			if (sib) raw[6]=0x24;
			const unsigned off=6+sib;
			raw[off]=disp[d];raw[off+1]=raw[off+2]=raw[off+3]=disp[d];
			const unsigned n=off+(mod==3 ? 0 : mod==2 || (!mod && rm==5) ? 4 : mod);
			for (unsigned span=0; span<3; ++span) {
				const uint8_t *cursor=raw;
				size_t size=span==0 ? n : span==1 ? n-1 : sizeof(raw);
				uint64_t address = UINT64_MAX - (m * 53u + mr);
				cs_insn i; cs_detail detail;
				memset(&i, 0, sizeof(i)); memset(&detail, 0, sizeof(detail));
				i.detail = detail_on ? &detail : NULL;
#ifdef FIXED_ITER
				bool ok = X86_disasmIterText(h, &cursor, &size, &address, &i);
#else
				bool ok = cs_disasm_iter(h, &cursor, &size, &address, &i);
#endif
				++checked; add(ok); add((uint64_t)(cursor - raw)); add(size); add(address); add(cs_errno(h));
				if (!ok) continue;
				++accepted; add(i.address); add(i.id); add(i.size); add(i.illegal);
				add(i.alias_id); add(i.is_alias); add(i.usesAliasDetails);
				bytes(i.bytes, i.size); bytes(i.mnemonic, sizeof(i.mnemonic)); bytes(i.op_str, sizeof(i.op_str));
				if (i.detail) {
					operands(i.detail);
					for (unsigned j = 0; j < i.detail->x86.op_count; ++j)
						memory += i.detail->x86.operands[j].type == X86_OP_MEM;
				}
			}
		}
		cs_close(&h);
	}
	printf("%u %u %u %u %u %" PRIu64 "\n", checked, accepted, memory, skipped, controls, digest);
	return checked && controls ? 0 : 3;
}
