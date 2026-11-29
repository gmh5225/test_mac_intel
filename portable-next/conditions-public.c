#include <capstone/capstone.h>
#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
static uint64_t hash_bytes(uint64_t h,const void *v,size_t length)
{
	const uint8_t *p=v;
	for(size_t i=0;i<length;i++) h=(h^p[i])*UINT64_C(1099511628211);
	return h;
}
int main(void)
{
	uint64_t digest=UINT64_C(1469598103934665603);
	unsigned total=0,accepted=0;
	for(unsigned thumb=0;thumb<2;thumb++)
	for(unsigned big=0;big<2;big++)
	for(unsigned detail=0;detail<2;detail++) {
		csh h;
		cs_mode mode=(cs_mode)((thumb?CS_MODE_THUMB:CS_MODE_ARM)|(big?CS_MODE_BIG_ENDIAN:0));
		if(cs_open(CS_ARCH_ARM,mode,&h) || cs_option(h,CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF))return 1;
		for(unsigned k=0;k<65536;k++) {
			const uint32_t word=thumb?(UINT32_C(0x4600)<<16)|k:((uint32_t)(k>>12)<<28)|UINT32_C(0x00801000)|(k&4095);
			uint8_t buf[4];
			for(unsigned n=0;n<4;n++){
				const unsigned shift=big?(thumb?(n^1):(3-n)):n;
				buf[n]=(uint8_t)(word>>(8*shift));
			}
			const uint8_t *p=buf;size_t size=sizeof(buf);uint64_t addr=0x1000+(uint64_t)k*4;
			cs_insn insn;cs_detail d;memset(&insn,0,sizeof(insn));memset(&d,0,sizeof(d));insn.detail=detail?&d:NULL;
			if(cs_disasm_iter(h,&p,&size,&addr,&insn)) {
				if(!insn.size || p!=buf+insn.size || size+insn.size!=sizeof(buf))return 2;
				++accepted;
				insn.detail=NULL;
				digest=hash_bytes(digest,&insn,sizeof(insn));
				if(detail)digest=hash_bytes(digest,&d,offsetof(cs_detail,arm)+sizeof(d.arm));
			}
			total++;digest=hash_bytes(digest,&size,sizeof(size));
		}
		cs_close(&h);
	}
	printf("%u %u %" PRIu64 "\n",total,accepted,digest);
	return total!=524288 || !accepted || !digest;
}

