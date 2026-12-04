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
	for (unsigned be=0;be<2;++be) for(unsigned flags=0;flags<16;++flags) {
		csh h;
		if(cs_open(CS_ARCH_AARCH64,be?CS_MODE_BIG_ENDIAN:CS_MODE_LITTLE_ENDIAN,&h) ||
		   cs_option(h,CS_OPT_TEXT,flags&1?CS_OPT_ON:CS_OPT_OFF) ||
		   cs_option(h,CS_OPT_DETAIL,flags&2?((flags&8)?CS_OPT_ON|CS_OPT_DETAIL_REAL:CS_OPT_ON):CS_OPT_OFF) ||
		   cs_option(h,CS_OPT_SKIPDATA,flags&4?CS_OPT_ON:CS_OPT_OFF)) return 1;
		for (unsigned imm=0; imm<4096; ++imm) {
			for (unsigned form=0; form<8; ++form) {
				uint32_t word = UINT32_C(0x11000021) | (imm << 10) |
					((form & 1) << 22) | ((form & 2) << 29) | ((form & 4) << 29);
				unsigned id = (form & 2) ? AARCH64_INS_SUB : AARCH64_INS_ADD;
				int result = verify(h, be, flags, word, 4, id);
				if (result) return result;
			}
		}
		static const unsigned loads[] = {
			AARCH64_INS_LDRB, AARCH64_INS_LDRH, AARCH64_INS_LDR, AARCH64_INS_LDR
		};
		for (unsigned scale = 0; scale < 4; ++scale)
			for (unsigned imm = 0; imm < 4096; ++imm) {
				uint32_t word = UINT32_C(0x39400020) | ((uint32_t)scale << 30) | (imm << 10);
				int result = verify(h, be, flags, word, 4, loads[scale]);
				if (result) return result;
			}
		for (unsigned length=0; length<4; ++length)
			if (verify(h, be, flags, UINT32_C(0x11000021), length, 0)) return 5;
		cs_close(&h);
	}
	printf("%u %u %u %" PRIu64 "\n",checked,selected,accepted,digest);
	return selected!=1572864 || checked!=1572992;
}
