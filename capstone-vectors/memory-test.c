#define main existing_x86_output_test
#include "tests/unit/x86_simple_output.c"
#undef main
#include <inttypes.h>

int main(void)
{
	const uint8_t immediates[] = { 0,1,9,10,0x7f,0x80,0xff };
	const uint8_t sibs[] = { 0,4,5,0x20,0x24,0x25,0x45,0x7c,0x93,0xfd,0xff };
	private_iter = X86_disasmIterText;
	uint64_t checked=0;
	for (unsigned wide=0;wide<2;wide++) {
		csh handles[2];
		for(unsigned side=0;side<2;side++)
			if(cs_open(CS_ARCH_X86,wide?CS_MODE_64:CS_MODE_32,&handles[side]))return 2;
		cs_opt_mnem ordinary={X86_INS_UD2,"ud2"};
		if (cs_option(handles[1],CS_OPT_MNEMONIC,(size_t)&ordinary)) return 3;
		for (unsigned detail=0;detail<2;detail++) {
			for(unsigned side=0;side<2;side++)
				cs_option(handles[side],CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF);
			for(unsigned prefix=0;prefix<(wide?17u:1u);prefix++)
			for(unsigned mr=0;mr<256;mr++)
			for(unsigned sb=0;sb<((mr&7)==4 && mr<192?sizeof(sibs):1);sb++)
			for(unsigned imm=0;imm<sizeof(immediates);imm++) {
				uint8_t bytes[16]={0},*cur=bytes;
				if(prefix)*cur++=0x40+prefix-1;
				*cur++=0xf6;*cur++=(uint8_t)mr;
				if((mr&7)==4 && mr<192)*cur++=sibs[sb];
				const unsigned mod=mr>>6;
				const unsigned disp=(mod==2 || (mod==0 &&
					((mr&7)==5 || ((mr&7)==4 && (sibs[sb]&7)==5))))?4:mod==1?1:0;
				uint32_t val=imm%3==0?0:imm%3==1?0x80000080u:0x7fffff7fu;
				for(unsigned i=0;i<disp;i++){*cur++=(uint8_t)val;val>>=8;}
				*cur++=immediates[imm];
				const unsigned len=(unsigned)(cur-bytes);
				for(unsigned n=0;n<=len;n++) {
					if((mr&0x38) && n!=len)continue;
					if(!compare_at(handles,bytes,n,0x95,(imm&1)?UINT64_MAX-3:0x180000000+mr)) return 4;
					checked++;
				}
			}
		}
		for(unsigned side=0;side<2;side++) cs_close(&handles[side]);
	}
	printf("%" PRIu64 "\n",checked);
	return 0;
}
