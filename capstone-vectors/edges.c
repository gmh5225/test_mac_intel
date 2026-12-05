#define main existing_iterator_tests
#include "x86_simple_output.c"
#undef main
#include <sys/mman.h>
#include <unistd.h>
int main(void)
{
	const long page = sysconf(_SC_PAGESIZE);
	uint8_t *region = mmap(NULL, 2*page, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
	if (region == MAP_FAILED || mprotect(region + page, page, PROT_NONE)) return 2;
	const uint8_t prefix[] = {0,0x26,0x2e,0x36,0x3e,0x64,0x65,0x66,0x67,0xf0,0xf2,0xf3,0x48};
	const cs_mode modes[] = {CS_MODE_32,CS_MODE_64,CS_MODE_16};
	const uint32_t boundary[] = {0,1,8,9,10,11,15,16,0x7f,0x80,0xff,0x100,0xffff,0x10000,0x7fffffff,0x80000000u,0xffffffffu};
	unsigned long long count = 0;
	private_iter=X86_disasmIterText;
	for (unsigned m=0;m<3;++m) {
		csh handles[2];
		for (unsigned i=0;i<2;++i) if (cs_open(CS_ARCH_X86,modes[m],handles+i)) return 2;
		cs_opt_mnem ordinary={X86_INS_UD2,"ud2"};
		if (cs_option(handles[1],CS_OPT_MNEMONIC,(size_t)&ordinary)) return 2;
		for (unsigned option=0;option<7;++option) {
			for (unsigned side=0;side<2;++side)
				if (cs_option(handles[side],CS_OPT_DETAIL,option==1?CS_OPT_OFF:option==2?(CS_OPT_ON|CS_OPT_DETAIL_REAL):CS_OPT_ON) ||
				    cs_option(handles[side],CS_OPT_TEXT,option!=4) ||
				    cs_option(handles[side],CS_OPT_SYNTAX,option==3?CS_OPT_SYNTAX_ATT:CS_OPT_SYNTAX_INTEL) ||
				    cs_option(handles[side],CS_OPT_UNSIGNED,option==5) ||
				    cs_option(handles[side],CS_OPT_SKIPDATA,option==6)) return 2;
			for (unsigned op=0xa0;op<=0xa3;++op)
			for (unsigned pf=0;pf<sizeof(prefix);++pf)
			for (unsigned extra=0;extra<(pf?4u:1u);++extra)
			for (unsigned a=0;a<sizeof(boundary)/sizeof(*boundary);++a) {
				uint8_t buf[15]={0};unsigned pos=0;uint32_t address=boundary[a];
				if (extra) buf[pos++]=extra==1?0x66:extra==2?0x67:0x65;
				if (pf) buf[pos++]=prefix[pf];
				buf[pos++]=op;
				for (unsigned k=0;k<4;++k) buf[pos++]=(uint8_t)(address>>(8*k));
				for (unsigned n=1;n<=pos+2;++n) {
					uint8_t *at=region+page-n;memcpy(at,buf,n);
					if (!compare_at(handles,at,n,(n*7+pf+op)&255,UINT64_MAX-a)) return 3;
					++count;
				}
			}
		}
		for (unsigned i=0;i<2;++i) if (cs_close(handles+i)) return 2;
	}
	if (munmap(region,2*page)) return 2;
	printf("%llu\n",count);
	return 0;
}
