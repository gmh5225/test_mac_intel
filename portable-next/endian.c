#include <capstone/capstone.h>
#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct stats { unsigned long long cases, accepted, errors, acceptance, text, detail; };

/* Inputs are big endian. Convert one complete eBPF slot to the equivalent
 * little-endian RFC 9669 encoding, including the upper half of LDDW. */
static void le_slot(uint8_t *p,const uint8_t *q)
{
	p[0]=q[0];p[1]=(uint8_t)((q[1]<<4)|(q[1]>>4));
	p[2]=q[3];p[3]=q[2];
	for(unsigned i=0;i<4;++i)p[4+i]=q[7-i];
}
static csh h[2];
static unsigned compare(const uint8_t *be,size_t available,uint64_t address,unsigned options,struct stats *s)
{
	uint8_t little[16]={0};
	for(size_t k=0;k+8<=available && k<16;k+=8)le_slot(little+k,be+k);
	cs_insn out[2];cs_detail detail[2];cs_regs reads[2]={{0}},writes[2]={{0}};
	uint8_t nr[2]={0},nw[2]={0};cs_err err[2]={CS_ERR_OK,CS_ERR_OK};
	bool ok[2];
	const size_t size=available<16?available:16;
	for(unsigned k=0;k<2;++k){
		const uint8_t *start=k?be:little,*p=start;size_t left=size;uint64_t pc=address;
		memset(&out[k],0x5a,sizeof(out[k]));memset(&detail[k],0x5a,sizeof(detail[k]));
		out[k].usesAliasDetails=out[k].is_alias=out[k].illegal=false;
		out[k].detail=options&2?&detail[k]:NULL;
		ok[k]=cs_disasm_iter(h[k],&p,&left,&pc,&out[k]);
		if (p!=start+(size-left) || pc!=address+(size-left) ||
		    (ok[k]?(left==size || out[k].size!=size-left || memcmp(out[k].bytes,start,out[k].size)) : left!=size))abort();
		if(ok[k]&&(options&2))err[k]=cs_regs_access(h[k],&out[k],reads[k],&nr[k],writes[k],&nw[k]);
		if(ok[k])memset(out[k].bytes,0,out[k].size);
		out[k].detail=NULL;
	}
	bool ac=ok[0]!=ok[1],tx=false,dt=false,diff=ac;
	if(ok[0]&&ok[1]){
		tx=strcmp(out[0].op_str,out[1].op_str)||strcmp(out[0].mnemonic,out[1].mnemonic);
		dt=memcmp(&detail[0],&detail[1],sizeof(cs_detail)) || nr[0]!=nr[1] || nw[0]!=nw[1] ||
		   err[0]!=err[1] || memcmp(reads[0],reads[1],sizeof(cs_regs)) || memcmp(writes[0],writes[1],sizeof(cs_regs));
		diff=dt||memcmp(&out[0],&out[1],sizeof(cs_insn));
	}
	s->cases++;s->accepted+=ok[0];s->errors+=diff;s->acceptance+=ac;s->text+=tx;s->detail+=dt;
	return ok[0]?out[0].size:(unsigned)(size<8?size:8);
}
int main(int argc,char **argv)
{
	if(argc!=3&&argc!=5)return 1;
	unsigned options=(unsigned)strtoul(argv[2],NULL,0);
	for(unsigned k=0;k<2;++k)if(cs_open(CS_ARCH_BPF,
	    (cs_mode)(CS_MODE_BPF_EXTENDED|(k?CS_MODE_BIG_ENDIAN:CS_MODE_LITTLE_ENDIAN)),h+k)||
	    cs_option(h[k],CS_OPT_DETAIL,options&2?CS_OPT_ON:CS_OPT_OFF)||
	    cs_option(h[k],CS_OPT_TEXT,options&1?CS_OPT_ON:CS_OPT_OFF))return 2;
	struct stats s={0};
	if(argc==3) {
		for(unsigned op=0;op<256;++op)for(unsigned regs=0;regs<256;++regs){
			uint8_t code[16]={(uint8_t)op,(uint8_t)regs,0,0,0,0,0,16,0,0,0,0,0x12,0,0,0x34};
			for(size_t n=7;n<=9;++n)compare(code,n,UINT64_C(0x100000000),options,&s);
			if(op==0x18)for(size_t n=10;n<=16;++n)compare(code,n,0,options,&s);
		}
	} else {
		FILE *f=fopen(argv[3],"rb"),*ext=fopen(argv[4],"r");if(!f||!ext||fseek(f,0,SEEK_END))return 3;
		long n=ftell(f);if(n<=0 || fseek(f,0,SEEK_SET))return 3;
		uint8_t *data=malloc((size_t)n);if(!data||fread(data,1,(size_t)n,f)!=(size_t)n)return 3;
		size_t at,len;uint64_t ip;
		while(fscanf(ext,"%zu %zu %" SCNu64,&at,&len,&ip)==3){
			if(at>(size_t)n || len>(size_t)n-at)return 3;
			while(len){unsigned step=compare(data+at,len,ip,options,&s);at+=step;len-=step;ip+=step;}
		}
		if(!feof(ext))return 3;free(data);fclose(f);fclose(ext);
	}
	for(unsigned k=0;k<2;++k)cs_close(h+k);
	printf("%llu %llu %llu %llu %llu %llu\n",s.cases,s.accepted,s.errors,s.acceptance,s.text,s.detail);
	return strcmp(argv[1],"fixed")==0 && s.errors?4:0;
}
