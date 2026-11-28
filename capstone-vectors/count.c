#include <capstone/capstone.h>
#include "cs_priv.h"
#include "arch/X86/X86ScanAdapter.h"
#include "arch/X86/X86SimpleOutput.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

extern __typeof__(X86_writeVectorOutput) __real_X86_writeVectorOutput;
static uint64_t calls, rip, other;
bool __wrap_X86_writeVectorOutput(const uint8_t *p, size_t n, cs_insn *out,
				  uint16_t *length, const struct X86SimpleRegister *regs, bool wide)
{
	bool ok = __real_X86_writeVectorOutput(p, n, out, length, regs, wide);
	++calls;
	if (ok && wide && n >= 5 && p[0] == 0xc4 && (p[1] & 31) == 2 &&
	    (p[2] & 3) == 1 && p[3] >= 0x98 && p[3] <= 0xbe && (p[3] & 9) == 8 &&
	    p[4] < 0xc0 && (p[4] & 7) != 4) {
		if ((p[4] & 0xc7) == 5) ++rip;
		else ++other;
	}
	return ok;
}
int main(int argc, char **argv)
{
	if (argc != 4) return 1;
	csh handle;
	if (cs_open(CS_ARCH_X86, atoi(argv[1])==32?CS_MODE_32:CS_MODE_64, &handle) ||
	    cs_option(handle,CS_OPT_DETAIL,CS_OPT_ON))return 2;
	cs_insn *out=cs_malloc(handle);
	FILE *f=fopen(argv[2],"rb"), *extents=fopen(argv[3],"r");
	if(!out||!f||!extents||fseek(f,0,SEEK_END))return 3;
	long len=ftell(f);
	if(len<=0||fseek(f,0,SEEK_SET))return 4;
	uint8_t *buf=malloc((size_t)len);
	if(!buf||fread(buf,1,(size_t)len,f)!=(size_t)len)return 5;
	size_t offset,left,valid=0,invalid=0;
	uint64_t address;
	while(fscanf(extents,"%zu%zu%" SCNu64,&offset,&left,&address)==3) {
		if(offset>(size_t)len||left>(size_t)len-offset)return 6;
		const uint8_t *p=buf+offset;
		while(left) {
			if(X86_disasmIterText(handle,&p,&left,&address,out))++valid;
			else { ++invalid;++p;--left;++address; }
		}
	}
	if(!feof(extents)||!valid)return 7;
	printf("%zu %zu %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",valid,invalid,calls,rip,other);
	free(buf);fclose(f);fclose(extents);cs_free(out,1);cs_close(&handle);
	return 0;
}

