#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static uint64_t digest = UINT64_C(14695981039346656037);
static unsigned checked, accepted, selected;
static void record(const void *buffer, size_t size) {
	const uint8_t *bytes = buffer;
	for (size_t i = 0; i < size; ++i)
		digest = (digest ^ bytes[i]) * UINT64_C(1099511628211);
}

static int verify(csh handle, unsigned be, unsigned flags, uint32_t word,
		  unsigned length, unsigned wanted) {
	uint8_t code[4];
	for (unsigned i=0; i<4; ++i) code[i]=(uint8_t)(word >> (8*(be?3-i:i)));
	const uint8_t *cursor=code;
	size_t left=length;
	uint64_t pc=UINT64_C(0x100000000)+(uint64_t)word;
	cs_insn insn;
	cs_detail extra;
	memset(&insn,(int)(word&255),sizeof(insn));
	memset(&extra,(int)(word&255),sizeof(extra));
	insn.is_alias=insn.illegal=insn.usesAliasDetails=false;
	insn.detail=(flags&2) ? &extra : NULL;
	bool ok=cs_disasm_iter(handle,&cursor,&left,&pc,&insn);
	cs_err err=cs_errno(handle);
	if (insn.detail!=((flags&2) ? &extra : NULL)) return 2;
	if (wanted) {
		if (!ok || insn.id!=wanted || insn.size!=4 || left!=0 || cursor!=code+4) return 3;
		++selected;
	}
	insn.detail=NULL;
	unsigned advanced=(unsigned)(cursor-code);
	record(&ok,sizeof(ok));record(&err,sizeof(err));record(&left,sizeof(left));
	record(&pc,sizeof(pc));record(&advanced,sizeof(advanced));record(&insn,sizeof(insn));
	if (flags&2) record(&extra,sizeof(extra));
	++checked;accepted+=ok;
	return 0;
}

int main(void) {
	uint32_t random=0x92754165;
	for (unsigned be=0;be<2;++be) for(unsigned flags=0;flags<16;++flags) {
		csh h;
		if(cs_open(CS_ARCH_AARCH64,be?CS_MODE_BIG_ENDIAN:CS_MODE_LITTLE_ENDIAN,&h) ||
		   cs_option(h,CS_OPT_TEXT,flags&1?CS_OPT_ON:CS_OPT_OFF) ||
		   cs_option(h,CS_OPT_DETAIL,flags&2?((flags&8)?CS_OPT_ON|CS_OPT_DETAIL_REAL:CS_OPT_ON):CS_OPT_OFF) ||
		   cs_option(h,CS_OPT_SKIPDATA,flags&4?CS_OPT_ON:CS_OPT_OFF)) return 1;
		for(unsigned st=0;st<2;++st) for(unsigned sel=0;sel<4;++sel)
		for(unsigned reg=0;reg<32;++reg) for(unsigned imm=0;imm<16;++imm) {
			uint32_t w=UINT32_C(0xe1000000)|(st<<21)|(sel<<13)|(reg<<5)|imm;
			int ret=verify(h,be,flags,w,4,st?AARCH64_INS_STR:AARCH64_INS_LDR);
			if(ret) return ret;
		}
		for(unsigned i=0;i<2048;++i){
			random^=random<<13;random^=random>>17;random^=random<<5;
			int ret=verify(h,be,flags,random,i%5,0);if(ret)return ret;
		}
		cs_close(&h);
	}
	printf("%u %u %u %" PRIu64 "\n",checked,selected,accepted,digest);
	return selected!=131072 || checked!=196608;
}
