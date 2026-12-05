#include <capstone/capstone.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <vector>
extern "C" bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);
extern "C" { unsigned long long full_records; }

struct Row { unsigned admitted = 0, fallback = 0; std::string sample; };
static void field(std::string &s, const char *label, unsigned value)
{
	s += label; s += std::to_string(value);
}

int main(int argc, char **argv)
{
	if (argc != 4) return 2;
	std::ifstream file(argv[1], std::ios::binary);
	std::vector<uint8_t> data((std::istreambuf_iterator<char>(file)), {});
	if (data.empty() || file.bad()) return 2;
	std::ifstream spans(argv[2]); const int mode = std::atoi(argv[3]);
	csh h, reference;
	if (cs_open(CS_ARCH_X86, CS_MODE_64, &h) || cs_open(CS_ARCH_X86, CS_MODE_64, &reference)) return 2;
	cs_opt_mnem canonical = {X86_INS_UD2, "ud2"};
	if (cs_option(reference, CS_OPT_MNEMONIC, reinterpret_cast<size_t>(&canonical)) ||
	    cs_option(reference, CS_OPT_DETAIL, CS_OPT_ON) ||
	    cs_option(h, CS_OPT_DETAIL, mode == 2 ? CS_OPT_ON : CS_OPT_OFF)) return 2;
	cs_insn *insn = cs_malloc(h), *ref = cs_malloc(reference);
	if (!insn || !ref) return 2;
	std::map<std::string, Row> hist;
	size_t total=0,valid=0,invalid=0,off,left;
	uint64_t start;
	while (spans>>off>>left>>start) {
		if(off>data.size() || left>data.size()-off) return 3;
		const size_t width=left;total+=left;
		size_t begin=off;
		unsigned n=0,misses=0,mem=0,flow=0;
		const uint8_t *cur=data.data()+off;uint64_t pc=start;
	while (left) {
		const uint8_t *before=cur, *refcur=cur; size_t refl=left; uint64_t refpc=pc;
		const auto initial=full_records;
		const bool ok=X86_disasmIterText(h,&cur,&left,&pc,insn);
		const auto delta=full_records-initial;
		const bool rok=cs_disasm_iter(reference,&refcur,&refl,&refpc,ref);
		if (ok!=rok || cur!=refcur || left!=refl || pc!=refpc || delta>1) return 3;
		if (!ok) { ++cur; --left; ++pc; ++invalid; n=0; continue; }
		if (insn->id!=ref->id || strcmp(insn->op_str,ref->op_str) || strcmp(insn->mnemonic,ref->mnemonic)) return 3;
		if (!n) { begin=before-data.data(); misses=mem=flow=0; }
		++valid; ++n; misses+=unsigned(delta);
		const cs_x86 &x=ref->detail->x86;
		std::string shape=insn->mnemonic; shape+="|";
		if (before[0]==0x62 && ref->size>=6) {
			field(shape,"evex/m",before[1]&15);field(shape,"/op",before[4]);field(shape,"/w",before[2]>>7);field(shape,"/pp",before[2]&3);field(shape,"/ll",before[3]>>5&3);
			field(shape,"/k",!!(before[3]&7));field(shape,"/z",before[3]>>7);field(shape,"/b",before[3]>>4&1);
		} else if ((before[0]==0xc4 || before[0]==0xc5) && ref->size>=4) {
			const bool wide=before[0]==0xc4;field(shape,"vex/m",wide?before[1]&31:1);
			field(shape,"/op",before[2+wide]);field(shape,"/w",wide?before[2]>>7:0);field(shape,"/pp",before[1+wide]&3);field(shape,"/l",before[1+wide]>>2&1);
		} else
		for (auto b:x.opcode) { char hex[3]; std::snprintf(hex,sizeof(hex),"%02x",unsigned(b)); shape+=hex; }
		for (auto b:x.prefix) if (b) field(shape,"p",b);
		bool has_memory=false;
		for (unsigned i=0;i<x.op_count;++i) {
			const auto &op=x.operands[i];
			if (op.type==X86_OP_MEM) {
				has_memory=true; field(shape,"/m",op.size);
				shape+=op.mem.base!=X86_REG_INVALID?"b":"a";
				if (op.mem.index!=X86_REG_INVALID) field(shape,"i",op.mem.scale);
				field(shape,"d",x.encoding.disp_size);
			} else if (op.type==X86_OP_REG) field(shape,"/r",op.size);
			else if (op.type==X86_OP_IMM) field(shape,"/i",x.encoding.imm_size);
			else field(shape,"/t",unsigned(op.type));
		}
		mem+=has_memory;
		for (unsigned i=0;i<ref->detail->groups_count;++i) {
			const auto g=ref->detail->groups[i];
			if (g==CS_GRP_JUMP || g==CS_GRP_CALL || g==CS_GRP_RET) { ++flow; break; }
		}
		auto &row=hist[shape]; if (delta) ++row.fallback; else ++row.admitted;
		if (row.sample.empty() && delta) for (const uint8_t *v=before;v!=cur;++v) {
			char tmp[3]; std::snprintf(tmp,sizeof(tmp),"%02x",unsigned(*v)); row.sample+=tmp;
		}
		if (n==128) {
			std::printf("W %zu %zu %u %u %u\n",begin,size_t(cur-data.data())-begin,misses,mem,flow);n=0;
		}
	}
		if(pc!=start+width) return 3;
	}
	if (!spans.eof() || !valid) return 3;
	for (const auto &kv:hist)
		std::printf("R %u %u %s %s\n",kv.second.admitted,kv.second.fallback,
			    kv.second.sample.empty()?"-":kv.second.sample.c_str(),kv.first.c_str());
	std::printf("T %zu %zu %zu\n",total,valid,invalid);
	cs_free(insn,1);cs_free(ref,1);
	return cs_close(&h) || cs_close(&reference);
}
