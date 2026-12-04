#define main existing_iterator_tests
#include "x86_simple_output.c"
#undef main
#include <inttypes.h>
#include <sys/mman.h>
#include <unistd.h>

static void little_endian(uint8_t *out, uint32_t value, unsigned n)
{
	for (unsigned i = 0; i < n; ++i)
		out[i] = (uint8_t)(value >> (8 * i));
}

int main(void)
{
	static const uint32_t values[] = {
		0, 1, 9, 10, 0x7f, 0x80, 0xff, 0x100, 0x7fffffff,
		0x80000000, 0x80000001, 0xfffffff6, 0xfffffff7, UINT32_MAX,
	};
	static const cs_mode modes[] = { CS_MODE_32, CS_MODE_16, CS_MODE_64 };
	static const uint8_t prefix[] = { 0, 0x66, 0x67, 0x64, 0xf0, 0xf2, 0xf3 };
	static const uint8_t ops[] = { 0xf7, 0xf6, 0x81, 0x83, 0xc7 };
	const long page = sysconf(_SC_PAGESIZE);
	uint8_t *data = mmap(NULL, 2*(size_t)page, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANON, -1, 0);
	if (data == MAP_FAILED || mprotect(data+page,(size_t)page, PROT_NONE)) return 2;
	uint64_t comparisons = 0;
	private_iter = X86_disasmIterText;
	for (unsigned b = 0; b < 3; ++b) {
		csh h[2];
		if (cs_open(CS_ARCH_X86,modes[b],&h[0]) || cs_open(CS_ARCH_X86,modes[b],&h[1])) return 2;
		cs_opt_mnem ordinary = { X86_INS_UD2, "ud2" };
		if (cs_option(h[1],CS_OPT_MNEMONIC,(size_t)&ordinary)) return 2;
		for (unsigned opt = 0; opt < 7; ++opt) {
			for (unsigned side = 0; side < 2; ++side) {
				if (cs_option(h[side],CS_OPT_DETAIL,opt==0?CS_OPT_OFF:opt==2?(CS_OPT_ON|CS_OPT_DETAIL_REAL):CS_OPT_ON) ||
				    cs_option(h[side],CS_OPT_SYNTAX,opt==3?CS_OPT_SYNTAX_ATT:CS_OPT_SYNTAX_INTEL) ||
				    cs_option(h[side],CS_OPT_UNSIGNED,opt==4?CS_OPT_ON:CS_OPT_OFF) ||
				    cs_option(h[side],CS_OPT_TEXT,opt==5?CS_OPT_OFF:CS_OPT_ON) ||
				    cs_option(h[side],CS_OPT_SKIPDATA,opt==6?CS_OPT_ON:CS_OPT_OFF)) return 2;
			}
			for (unsigned op = 0; op < sizeof(ops); ++op)
			for (unsigned pr = 0; pr < sizeof(prefix); ++pr)
			for (unsigned mr = 0; mr < 256; ++mr) {
				const unsigned mod=mr>>6, rm=mr&7, group=(mr>>3)&7;
				const bool addr16=(modes[b]==CS_MODE_16 && prefix[pr]!=0x67) ||
					(modes[b]==CS_MODE_32 && prefix[pr]==0x67);
				const bool sib=!addr16 && mod!=3 && rm==4;
				const bool full=ops[op]==0xf7 && b==0 && !pr && !group && mod!=3;
				const unsigned sibs=sib && full && opt<3?256:sib?3:1;
				for (unsigned si=0; si<sibs; ++si) {
					const uint8_t sb=sibs==256?(uint8_t)si:(uint8_t[]){0x24,0x25,(uint8_t)(mr^0x91)}[si];
					const unsigned disp=mod==3?0:mod==1?1:mod==2?(addr16?2:4):
						addr16?(rm==6?2:0):((!sib && rm==5)||(sib && (sb&7)==5))?4:0;
					const unsigned narrow=(modes[b]==CS_MODE_16)^(prefix[pr]==0x66);
					const unsigned immediate=ops[op]==0xf6 || ops[op]==0x83?1:narrow?2:4;
					const unsigned variants=full && (sibs!=256 || !(si%64))?sizeof(values)/sizeof(values[0]):1;
					for (unsigned n=0; n<variants; ++n) {
						const uint32_t val=values[variants>1?n:(mr+si+pr+opt)%14];
						uint8_t code[16];unsigned len=0;
						if(pr)code[len++]=prefix[pr];
						code[len++]=ops[op];code[len++]=(uint8_t)mr;
						if(sib)code[len++]=sb;
						little_endian(code+len,values[(mr+pr+n+op)%14],disp);len+=disp;
						little_endian(code+len,val,immediate);len+=immediate;
						for(unsigned k=0;k<=(full?len:2);++k) {
							const unsigned span=full?k:k==0?len:k==1?len-1:(mr+si+n)%len;
							uint8_t *at=data+page-span;
							memcpy(at,code,span);
							if(!compare_at(h,at,span,(mr+si+n+17)&255,UINT64_MAX-(mr*53+n))) {
								fprintf(stderr,"mode=%u option=%u op=%02x group=%u sib=%02x imm=%08x\n",modes[b],opt,ops[op],group,sb,val);
								return 3;
							}
							++comparisons;
						}
					}
				}
			}
		}
		if (cs_close(&h[0]) || cs_close(&h[1])) return 2;
	}
	if (munmap(data,2*(size_t)page)) return 2;
	printf("%" PRIu64 "\n",comparisons);
	return 0;
}

