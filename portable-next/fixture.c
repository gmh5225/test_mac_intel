#include <capstone/capstone.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc,char **argv)
{
	if(argc!=4)return 2;
	const size_t size=strlen(argv[1])/2;uint8_t code[16];
	if(size>sizeof(code)||strlen(argv[1])!=2*size)return 2;
	for(size_t i=0;i<size;++i){char hex[3]={argv[1][2*i],argv[1][2*i+1],0};code[i]=(uint8_t)strtoul(hex,NULL,16);}
	csh h;
	if(cs_open(CS_ARCH_BPF,(cs_mode)(CS_MODE_BPF_EXTENDED|(atoi(argv[3])?CS_MODE_BIG_ENDIAN:0)),&h))return 2;
	cs_insn *rec=NULL;size_t n=cs_disasm(h,code,size,0,1,&rec);
	if(n!=1)return 1;
	char result[256];snprintf(result,sizeof(result),"%s%s%s",rec->mnemonic,rec->op_str[0]?" ":"",rec->op_str);
	bool ok=rec->size==size && !strcmp(result,argv[2]);cs_free(rec,n);cs_close(&h);
	if(!ok)fprintf(stderr,"%s: %s != %s\n",argv[1],result,argv[2]);return ok?0:1;
}
