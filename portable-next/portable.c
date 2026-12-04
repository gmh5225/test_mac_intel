#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

static const uint8_t words[][4] = {
#include "words.inc"
};
static uint64_t checked, valid, named, hash = UINT64_C(1469598103934665603);
static void add(const void *data, size_t size)
{
	const uint8_t *p = (const uint8_t *)data;
	for (size_t i = 0; i < size; ++i)
		hash = (hash ^ p[i]) * UINT64_C(1099511628211);
}
static int records(unsigned width, unsigned endian, unsigned ext)
{
	const unsigned syntax[] = { 0, CS_OPT_SYNTAX_PERCENT, CS_OPT_SYNTAX_NOREGNAME,
				    CS_OPT_SYNTAX_PERCENT | CS_OPT_SYNTAX_NOREGNAME };
	csh h;
	if (cs_open(CS_ARCH_PPC, (cs_mode)(width | endian | ext), &h) != CS_ERR_OK) return 2;
	for (unsigned s=0;s<4;++s) for(unsigned detail=0;detail<2;++detail) {
		if (cs_option(h, CS_OPT_SYNTAX, syntax[s]) ||
		    cs_option(h, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF)) return 3;
		for(size_t i=0;i<sizeof(words)/sizeof(words[0]);++i) {
			uint8_t code[4];
			for(unsigned j=0;j<4;++j) code[j]=words[i][endian ? j : 3-j];
			for(unsigned step=0;step<2;++step) {
				const uint8_t *at=code;
				size_t left=step ? (i+s)%4 : 4;
				uint64_t ip=UINT64_MAX-i;
				cs_insn insn;
				cs_detail d;
				memset(&insn,0,sizeof(insn));memset(&d,0x5a,sizeof(d));
				insn.detail=detail ? &d : NULL;
				bool ok=cs_disasm_iter(h,&at,&left,&ip,&insn);
				if(insn.detail!=(detail?&d:NULL))return 4;
				if(ok) {
					if (!insn.size || insn.size>4 || at!=code+insn.size) return 5;
					++valid;named+=insn.mnemonic[0]!=0;
				}
				if(step && ok) return 6;
				cs_err e=cs_errno(h);
				add(&e,sizeof(e));add(&left,sizeof(left));add(&ip,sizeof(ip));
				insn.detail=NULL;add(&insn,sizeof(insn));if(detail)add(&d,sizeof(d));
				++checked;
			}
		}
	}
	cs_close(&h);return 0;
}
int main(void)
{
	const unsigned modes[]={0,CS_MODE_QPX,CS_MODE_SPE,CS_MODE_PS,CS_MODE_BOOKE};
	for(unsigned w=0;w<2;++w) for(unsigned e=0;e<2;++e) for(unsigned m=0;m<5;++m) {
		int result=records(w?CS_MODE_64:CS_MODE_32,e?(unsigned)CS_MODE_BIG_ENDIAN:0,modes[m]);
		if(result){ fprintf(stderr,"PPC record check %d width=%u endian=%u feature=%u\n",result,w,e,modes[m]);return result; }
	}
	printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",checked,valid,named,hash);
	return checked && valid ? 0 : 7;
}
