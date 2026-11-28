#include <capstone/capstone.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
	if (argc != 2) return 1;
	const bool fixed = strcmp(argv[1], "fixed") == 0;
	csh h;
	if (cs_open(CS_ARCH_BPF, CS_MODE_BPF_EXTENDED, &h) ||
	    cs_option(h, CS_OPT_DETAIL, CS_OPT_ON)) return 2;
	cs_insn *r = cs_malloc(h);
	if (!r) return 2;
	static const struct { uint8_t opcode, width; } forms[] = {
		{0xb4,0}, {0xb7,0}, {0xbc,0}, {0xbf,0},
		{0xbc,8}, {0xbc,16}, {0xbf,8}, {0xbf,16}, {0xbf,32},
		{0x04,0}, {0x07,0}, {0x0c,0}, {0x0f,0}, {0x84,0}, {0x87,0},
		{0xdc,16}, {0xdc,32}, {0xd7,64}
	};
	unsigned checked = 0, rejected = 0, masks = 0, false_reads = 0;
	for (size_t f = 0; f < sizeof(forms)/sizeof(forms[0]); ++f)
	for (unsigned d = 0; d < 16; ++d)
	for (unsigned s = 0; s < 16; ++s) {
		uint8_t op = forms[f].opcode;
		bool mov = (op & 0xf0) == 0xb0;
		bool unary = (op & 0xf0) == 0xd0 || (op & 0xf0) == 0x80;
		bool reg = !unary && (op & 8);
		uint8_t bytes[8] = {op, (uint8_t)(d | (s << 4)), unary ? 0 : forms[f].width, 0, unary ? forms[f].width : 0};
		const uint8_t *p = bytes;
		size_t left = sizeof(bytes); uint64_t addr = 0x1000;
		bool valid = d < 10 && (!reg || s <= 10);
		bool ok = cs_disasm_iter(h,&p,&left,&addr,r);
		if (ok != valid || (ok ? (p != bytes+8 || left || addr != 0x1008) : (p != bytes || left != 8 || addr != 0x1000))) {
			fprintf(stderr, "decode %x/%u/%u/%u\n", op,forms[f].width,d,s);return 3;
		}
		if (!ok) { ++rejected; continue; }
		const cs_bpf *b = &r->detail->bpf;
		unsigned dst = BPF_REG_R0+d, src = BPF_REG_R0+s;
		unsigned access = CS_AC_WRITE | ((!mov || !fixed) ? CS_AC_READ : 0);
		if (b->op_count != (unary ? 1 : 2) || b->operands[0].type != BPF_OP_REG ||
		    b->operands[0].reg != dst || b->operands[0].access != access ||
		    (reg && (b->operands[1].type != BPF_OP_REG || b->operands[1].reg != src || b->operands[1].access != CS_AC_READ)) ||
		    (!reg && !unary && b->operands[1].type != BPF_OP_IMM)) return 4;
		cs_regs reads, writes;uint8_t nr,nw;
		if (cs_regs_access(h,r,reads,&nr,writes,&nw) || nw!=1 || writes[0]!=dst) return 5;
		unsigned want[2], n=0;
		if (access & CS_AC_READ) want[n++]=dst;
		if (reg && (!(access & CS_AC_READ) || src!=dst)) want[n++]=src;
		if (n==2 && want[0]>want[1]) {unsigned tmp=want[0];want[0]=want[1];want[1]=tmp;}
		if (nr!=n) return 6;
		for (unsigned i=0;i<n;++i) if (reads[i]!=want[i]) return 7;
		masks+=mov; false_reads+=mov && (!reg || s!=d); ++checked;
	}
	cs_free(r,1);cs_close(&h);printf("%u %u %u %u\n",checked,rejected,masks,false_reads);
	return 0;
}
