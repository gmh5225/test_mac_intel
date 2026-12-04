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
	static const uint8_t prefixes[] = { 0, 0xf2, 0xf3, 0x66, 0x67, 0x40, 0x41, 0xf0, 0x2e, 0x48, 0x4d };
	static const uint8_t opcodes[] = { 0x2, 0x3, 0x19, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x78, 0x79, 0xa3, 0xab, 0xaf, 0xb1, 0xb3, 0xb9, 0xbb, 0xbc, 0xbd, 0xc1, 0xb, 0xfe };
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
		for (unsigned pref = 0; pref < sizeof(prefixes); ++pref) for (unsigned op = 0; op < sizeof(opcodes); ++op)
		for (unsigned mr = 0; mr < 256; mr += 4) {
			const uint8_t modrm = (uint8_t)(mr + (op & 3));
			uint8_t raw[10]; unsigned n = 0;
			if (pref) raw[n++] = prefixes[pref];
            raw[n++] = 0x0f;
            raw[n++] = opcodes[op];
            raw[n++] = modrm;
            if (modrm < 0xc0 && (modrm & 7) == 4) raw[n++] = 0x24;
            raw[n++] = (uint8_t)(modrm ^ 0x80); raw[n++] = 0xff;
            raw[n++] = 0; raw[n++] = (uint8_t)(modrm ^ 0x80);
			for (unsigned span = 0; span < 3; ++span) {
				const uint8_t *cursor = raw;
				size_t size = span == 0 ? n : span == 1 ? (pref ? 4u : 3u) : modrm % n;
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
