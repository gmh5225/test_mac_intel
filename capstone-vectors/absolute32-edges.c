#define main existing_iterator_tests
#include "x86_simple_output.c"
#undef main
#include <inttypes.h>
#include <sys/mman.h>
#include <unistd.h>

int main(void)
{
	const unsigned long page = (unsigned long)sysconf(_SC_PAGESIZE);
	uint8_t *map = mmap(NULL, 2 * page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
	if (map == MAP_FAILED || mprotect(map + page, page, PROT_NONE)) return 2;
	const uint8_t prefix[] = { 0, 0x26, 0x2e, 0x36, 0x3e, 0x64, 0x65, 0x66, 0x67, 0xf2, 0xf3, 0x48 };
	const uint8_t opcode[] = { 0xa0,0xa1,0xa2,0xa3,0x8b,0x2b,0x8a,0x8d,0x2a,0x03,0x33 };
	const uint32_t addresses[] = { 0,9,10,0x2c,0x10000,0x7fffffff,0x80000000,0xffffffff };
	const cs_mode modes[] = {CS_MODE_32, CS_MODE_64, CS_MODE_16};
	private_iter = X86_disasmIterText;
	uint64_t checked = 0;
	for (unsigned m = 0; m < 3; ++m) {
		csh h[2];
		for (unsigned j=0;j<2;++j)
			if (cs_open(CS_ARCH_X86,modes[m],&h[j])) return 2;
		cs_opt_mnem ordinary={X86_INS_UD2,"ud2"};
		if (cs_option(h[1],CS_OPT_MNEMONIC,(size_t)&ordinary)) return 2;
		for (unsigned opt=0;opt<7;++opt) {
			for (unsigned j=0;j<2;++j) {
				if (cs_option(h[j],CS_OPT_DETAIL,opt==0?CS_OPT_OFF:opt==2?CS_OPT_ON|CS_OPT_DETAIL_REAL:CS_OPT_ON) ||
				    cs_option(h[j],CS_OPT_SYNTAX,opt==3?CS_OPT_SYNTAX_ATT:CS_OPT_SYNTAX_INTEL) ||
				    cs_option(h[j],CS_OPT_UNSIGNED,opt==4?CS_OPT_ON:CS_OPT_OFF) ||
				    cs_option(h[j],CS_OPT_TEXT,opt==5?CS_OPT_OFF:CS_OPT_ON) ||
				    cs_option(h[j],CS_OPT_SKIPDATA,opt==6?CS_OPT_ON:CS_OPT_OFF)) return 2;
			}
			for (unsigned px=0;px<sizeof(prefix);++px)
			for (unsigned op=0;op<sizeof(opcode);++op)
			for (unsigned mr=0;mr<256;++mr) {
				const bool moffs=(opcode[op]&0xfc)==0xa0;
				const uint32_t addr=addresses[(mr/8+mr+px+opt)%8];
				uint8_t bytes[16];
				unsigned n=0;
				if (prefix[px]) bytes[n++]=prefix[px];
				bytes[n++]=opcode[op];
				if (!moffs) bytes[n++]=(uint8_t)mr;
				for (unsigned k=0;k<4;++k) bytes[n++]=(uint8_t)(addr>>(8*k));
				bytes[n++]=0x80;bytes[n++]=0xff;bytes[n++]=0;bytes[n++]=0x7f;
				for (unsigned k=0;k<=n;++k) {
					uint8_t *input=map+page-k;memcpy(input,bytes,k);
					if (!compare_at(h,input,k,(mr^px^0xa5)&255,UINT64_MAX-(mr*73u+px))) {
						fprintf(stderr,"absolute read mode=%u opt=%u opcode=%02x mr=%02x\n",
							(unsigned)modes[m],opt,opcode[op],mr);return 3;
					}
					++checked;
				}
			}
		}
		cs_close(&h[0]);cs_close(&h[1]);
	}
	munmap(map,page*2);
	printf("%" PRIu64 "\n",checked);
}

