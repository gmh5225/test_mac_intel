#include <capstone/capstone.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
static uint64_t cases, valid, sum = UINT64_C(1469598103934665603), hits, probes;
#ifdef TRACK_PACKED
extern uint32_t X86_testReadVex32(const uint8_t *, size_t);
uint32_t X86_readVex2Scan32(const uint8_t *code, size_t size)
{
	uint32_t result = X86_testReadVex32(code, size);
	++probes;
	hits += result != 0;
	return result;
}
#endif
static void mix(uint64_t v) { sum = (sum ^ v) * UINT64_C(1099511628211); }
static void record(csh h, cs_insn *insn, uint8_t *edge, const uint8_t *src,
		   size_t n, int bulk)
{
	uint8_t *at = edge - n;
	memcpy(at, src, n);
	const uint8_t *ptr = at;
	const uint64_t ip = UINT64_C(0x1fffffff8);
	uint64_t address = ip;
	size_t left = n;
	int ok;
	if (bulk) {
		cs_insn *out = NULL;
		ok = cs_disasm(h, at, n, address, 1, &out) == 1;
		if (ok) {
			mix(out->id); mix(out->size); mix(out->address);
			mix(out->detail != NULL);
			if (memcmp(out->bytes,at,out->size)) abort();
			cs_free(out, 1);
		}
	} else {
		ok = cs_disasm_iter(h, &ptr, &left, &address, insn);
		mix((uintptr_t)ptr - (uintptr_t)at); mix(left); mix(address);
		mix(insn->id); mix(insn->size); mix(insn->address); mix(insn->detail != NULL);
		if (ok && (left+insn->size != n || memcmp(insn->bytes,at,insn->size))) abort();
	}
	mix(cs_errno(h)); mix(ok); valid += ok; ++cases;
}
int main(void)
{
	size_t size = (size_t)sysconf(_SC_PAGESIZE);
	uint8_t *page = mmap(NULL, size*2, PROT_READ|PROT_WRITE, MAP_ANON|MAP_PRIVATE, -1, 0);
	if (page == MAP_FAILED || mprotect(page+size, size, PROT_NONE)) return 2;
	uint8_t *edge = page + size;
	for (unsigned width=0; width<3; ++width) {
		csh h=0;
		cs_mode modes[]={CS_MODE_16,CS_MODE_32,CS_MODE_64};
		if (cs_open(CS_ARCH_X86,modes[width],&h) || cs_option(h,CS_OPT_TEXT,CS_OPT_OFF)) return 3;
		cs_insn *insn=cs_malloc(h);
		if(!insn) return 4;
		memset(insn,0,sizeof(*insn));
		for (unsigned payload=0;payload<256;++payload) for(unsigned op=0;op<256;++op) {
			uint8_t b[16]={0xc5,(uint8_t)payload,(uint8_t)op,0,0x25,0x80,0xff,0,0x7f,0x82,0x11,0x49};
			unsigned stride=width==1 && payload>=192 ? 1 : 31;
			for(unsigned mod=0;mod<256;mod+=stride) {
				b[3]=(uint8_t)mod;
				record(h,insn,edge,b,12,0);
				if(width==1 && payload>=192) record(h,insn,edge,b,12,1);
			}
			if (width==1 && payload>=192) {
				const uint8_t forms[]={0x01,0x04,0x05,0x40,0x44,0x80,0x84,0xc0,0xff};
				for(size_t k=0;k<sizeof(forms);++k) {
					b[3]=forms[k]; b[4]=k%2?0x2d:0x24;
					for(size_t n=0;n<=11;++n) record(h,insn,edge,b,n,n%2);
				}
			}
			if(op==0xc2 && width==1) for(unsigned pred=0;pred<256;++pred) {
				b[3]=0xc1;b[4]=(uint8_t)pred;
				record(h,insn,edge,b,5,0);record(h,insn,edge,b,5,1);
			}
		}
		cs_free(insn,1);cs_close(&h);
	}
	if(munmap(page,2*size)) return 5;
	printf("%llu %llu %016llx %llu %llu\n",(unsigned long long)cases,(unsigned long long)valid,
	       (unsigned long long)sum,(unsigned long long)probes,(unsigned long long)hits);
}

