#define main existing_iterator_tests
#include "x86_simple_output.c"
#undef main
#include <inttypes.h>
#include <sys/mman.h>
#include <unistd.h>

int main(void)
{
	const cs_mode modes[] = { CS_MODE_32, CS_MODE_16, CS_MODE_64 };
	const uint8_t prefixes[] = { 0, 0x66, 0x67, 0xf0, 0xf2, 0xf3, 0x40, 0x48, 0x4f };
	const long page = sysconf(_SC_PAGESIZE);
	uint8_t *arena = mmap(NULL, (size_t)page*2, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
	if (arena == MAP_FAILED || mprotect(arena+page,page,PROT_NONE)) return 2;
	private_iter = X86_disasmIterText;
	unsigned long long checked=0;
	for (unsigned m=0; m<3; ++m) {
		csh h[2];
		if(cs_open(CS_ARCH_X86,modes[m],&h[0]) || cs_open(CS_ARCH_X86,modes[m],&h[1])) return 2;
		cs_opt_mnem force = { X86_INS_UD2,"ud2" };
		if(cs_option(h[1],CS_OPT_MNEMONIC,(size_t)&force)) return 2;
		for(unsigned opt=0;opt<7;opt++) {
			for(unsigned k=0;k<2;k++)
				if(cs_option(h[k],CS_OPT_DETAIL,opt==0?CS_OPT_OFF:opt==2?(CS_OPT_ON|CS_OPT_DETAIL_REAL):CS_OPT_ON)||
				   cs_option(h[k],CS_OPT_SYNTAX,opt==3?CS_OPT_SYNTAX_ATT:CS_OPT_SYNTAX_INTEL)||
				   cs_option(h[k],CS_OPT_SKIPDATA,opt==6)||
				   cs_option(h[k],CS_OPT_TEXT,opt!=5)||cs_option(h[k],CS_OPT_UNSIGNED,opt==4))return 2;
			for(unsigned op=0;op<256;op++){
				if(!((op<0x40&&(op&7)<4)||(op>=0x84&&op<=0x8b)))continue;
				for(unsigned mr=0xc0;mr<256;mr++)for(unsigned pi=0;pi<sizeof(prefixes);pi++){
					if(pi>=6 && m!=2)continue;
					uint8_t ins[3];unsigned n=0;
					if(pi)ins[n++]=prefixes[pi];
					ins[n++]=(uint8_t)op;ins[n++]=(uint8_t)mr;
					for(unsigned len=0;len<=n;len++){
						uint8_t *at=arena+page-len;memcpy(at,ins,len);
						if(!compare_at(h,at,len,(mr+13*op)&255,UINT64_MAX-7*mr)){
							fprintf(stderr,"mode %u opt %u prefix %02x opcode %02x modrm %02x len %u\n",modes[m],opt,prefixes[pi],op,mr,len);return 3;
						}
						++checked;
					}
				}
			}
		}
		for(unsigned k=0;k<2;k++)if(cs_close(&h[k]))return 2;
	}
	if(munmap(arena,2*(size_t)page))return 2;
	printf("%llu\n",checked);return 0;
}

