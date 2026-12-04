#include <capstone/capstone.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
extern bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);
static uint64_t hits, disp_bytes[5];
void capstoneTestDwordHit(unsigned disp_size)
{
	++hits;
	if (disp_size <= 4) ++disp_bytes[disp_size];
}
int main(int argc,char **argv)
{
	if(argc!=4)return 2;
	FILE *f=fopen(argv[1],"rb");
	if(!f || fseek(f,0,SEEK_END))return 2;
	long n=ftell(f);rewind(f);
	uint8_t *bytes=malloc(n);
	if(n<=0 || !bytes || fread(bytes,1,n,f)!=(size_t)n)return 2;
	fclose(f);
	uint64_t addr=strtoull(argv[2],NULL,10);
	csh handle;
	if(cs_open(CS_ARCH_X86,CS_MODE_32,&handle) || cs_option(handle,CS_OPT_DETAIL,atoi(argv[3])?CS_OPT_ON:CS_OPT_OFF))return 2;
	cs_insn *inst=cs_malloc(handle);if(!inst)return 2;
	const uint8_t *begin=bytes;size_t left=(size_t)n;uint64_t accepted=0,rejected=0;
	while(left) {
		if(X86_disasmIterText(handle,&begin,&left,&addr,inst))++accepted;
		else {++rejected;++begin;--left;++addr;}
	}
	printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",accepted,rejected,hits,disp_bytes[0],disp_bytes[1],disp_bytes[4]);
	cs_free(inst,1);cs_close(&handle);free(bytes);
	return 0;
}

