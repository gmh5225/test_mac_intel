#define main existing_iterator_tests
#include "x86_simple_output.c"
#undef main
#include <inttypes.h>
#include <sys/mman.h>
#include <unistd.h>

/* Exercise the full register bank and compare both sides of every routing
 * boundary, including extra trailing bytes and protected truncated inputs. */
int main(void)
{
	const long page = sysconf(_SC_PAGESIZE);
	uint8_t *arena = mmap(NULL, page * 2, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if (arena == MAP_FAILED || mprotect(arena + page, page, PROT_NONE))
		return 2;
	unsigned long long checked = 0;
	const cs_mode modes[] = { CS_MODE_32, CS_MODE_64, CS_MODE_16 };
	const uint8_t prefixes[] = {0,0x40,0x41,0x42,0x43,0x44,0x45,0x46,0x47,0x48,0x49,0x4a,0x4b,0x4c,0x4d,0x4e,0x4f,0x66,0x67,0xf2,0xf3,0xf0,0x2e};
	private_iter = X86_disasmIterText;
	for (unsigned mode = 0; mode < 3; ++mode) {
		csh handles[2];
		if (cs_open(CS_ARCH_X86,modes[mode],handles) || cs_open(CS_ARCH_X86,modes[mode],handles+1))
			return 2;
		cs_opt_mnem ordinary = {X86_INS_UD2,"ud2"};
		if (cs_option(handles[1],CS_OPT_MNEMONIC,(size_t)&ordinary)) return 2;
		for (unsigned option=0; option<7; ++option) {
			for (unsigned i=0; i<2; ++i) {
				if (cs_option(handles[i],CS_OPT_DETAIL,option==1 ? CS_OPT_OFF : option==2 ? (CS_OPT_ON|CS_OPT_DETAIL_REAL) : CS_OPT_ON) ||
				    cs_option(handles[i],CS_OPT_TEXT,option!=4) ||
				    cs_option(handles[i],CS_OPT_SYNTAX,option==3 ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL) ||
				    cs_option(handles[i],CS_OPT_UNSIGNED,option==5) ||
				    cs_option(handles[i],CS_OPT_SKIPDATA,option==6)) return 2;
			}
			for (unsigned op=0; op<256; ++op) {
				for (unsigned pf=0; pf<sizeof(prefixes); ++pf) {
					if (pf>0 && pf<17 && mode!=1) continue;
					for (unsigned mr=0; mr<256; ++mr) {
						const bool exhaustive = option<=2 && mode!=2 && pf<17 && mr>=0xc0;
						if (!exhaustive && mr!=0 && mr!=4 && mr!=0x45 && mr!=0x84 && mr!=0xbf && mr!=0xc0 && mr!=0xd9 && mr!=0xff) continue;
						uint8_t buf[16] = {0};unsigned n=0;
						if (pf) buf[n++]=prefixes[pf];
						buf[n++]=0x0f;buf[n++]=(uint8_t)op;buf[n++]=(uint8_t)mr;
						unsigned len[3]={n,15,n-1};
						for (unsigned q=0; q<(exhaustive ? (mr==0xd9 ? 3u : 1u) : 3u); ++q) {
							uint8_t *at=arena+page-len[q];memcpy(at,buf,len[q]);
							if (!compare_at(handles,at,len[q],(op+mr+pf)&255,UINT64_MAX-op*5)) {
								fprintf(stderr,"mode %u option %u prefix %02x opcode %02x modrm %02x len %u\n",modes[mode],option,prefixes[pf],op,mr,len[q]);
								return 3;
							}
							++checked;
						}
					}
				}
			}
		}
		for (unsigned i=0;i<2;i++) if (cs_close(handles+i)) return 2;
	}
	if (munmap(arena,page*2)) return 2;
	printf("%llu\n",checked);
	return 0;
}
