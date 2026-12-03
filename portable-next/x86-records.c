#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void append(uint64_t *h,const void *p,size_t n) {
	const unsigned char *src=(const unsigned char *)p;
	while(n--) { *h^=*src++; *h*=UINT64_C(1099511628211); }
}
static uint64_t little(const uint8_t *p,unsigned bytes) {
	uint64_t value=0;
	for(unsigned i=0;i<bytes;i++)value|=(uint64_t)p[i]<<(8*i);
	return value;
}
int main(int argc,char**argv) {
	if(argc!=2 && (argc!=3 || strcmp(argv[2],"expected-access")))return 2;
    const int model_access=argc==3; uint64_t corrected=0;
	FILE*f=fopen(argv[1],"rb");if(!f)return 2;
	if(fseek(f,0,SEEK_END))return 3;
	long fsize=ftell(f);if(fsize<16||fsize>1000000L||fseek(f,0,SEEK_SET))return 3;
	uint8_t *raw=malloc((size_t)fsize);if(!raw||fread(raw,1,(size_t)fsize,f)!=(size_t)fsize)return 3;
	fclose(f);
	uint64_t hash=UINT64_C(14695981039346656037),n=0,accepted=0,reads=0;
	const cs_opt_value syntax[]={CS_OPT_SYNTAX_INTEL,CS_OPT_SYNTAX_ATT,CS_OPT_SYNTAX_MASM};
	for(unsigned syn=0;syn<3;syn++) for(unsigned text=0;text<2;text++) for(unsigned detail=0;detail<2;detail++) {
		csh handles[2]={0};int supported=1;
		for(unsigned i=0;i<2;i++){
			if(cs_open(CS_ARCH_X86,i?CS_MODE_64:CS_MODE_32,handles+i))return 4;
			cs_err e=cs_option(handles[i],CS_OPT_SYNTAX,syntax[syn]);
			append(&hash,&e,sizeof e);
			if(e!=CS_ERR_OK && !(syntax[syn]==CS_OPT_SYNTAX_ATT&&(e==CS_ERR_DIET||e==CS_ERR_X86_ATT)))return 4;
			if(e) supported=0;
			if(cs_option(handles[i],CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF)||
			   cs_option(handles[i],CS_OPT_TEXT,text?CS_OPT_ON:CS_OPT_OFF))return 4;
		}
		if(supported) for(size_t pos=0;pos<(size_t)fsize;) {
			if((size_t)fsize-pos<13)return 5;
			unsigned bits=raw[pos++];uint64_t addr=little(raw+pos,8);pos+=8;size_t size=(size_t)little(raw+pos,4);pos+=4;
			if((bits!=32&&bits!=64)||!size||size>(size_t)fsize-pos)return 5;
			csh handle=handles[bits==64];const uint8_t *ip=raw+pos;pos+=size;
			while(size) {
				size_t before=size;uint64_t pc=addr;const uint8_t *p=ip;
				cs_insn a;cs_detail d;memset(&a,0x5a,sizeof a);memset(&d,0x5a,sizeof d);
				a.illegal=a.is_alias=a.usesAliasDetails=false;a.detail=&d;
				bool ok=cs_disasm_iter(handle,&ip,&size,&addr,&a);cs_err err=cs_errno(handle);
				if(a.detail!=&d)return 6;
				++n;accepted+=ok;append(&hash,&ok,sizeof ok);append(&hash,&err,sizeof err);
				append(&hash,&addr,sizeof addr);append(&hash,&size,sizeof size);
				if(ok && detail) {
                    if (model_access && (a.id == X86_INS_CALL || a.id == X86_INS_JMP)) {
                        cs_x86 *x = &d.x86;
                        cs_x86_op *op = &x->operands[0];
                        unsigned modrm = x->encoding.modrm_offset;
                        if (modrm && modrm < a.size && a.bytes[modrm-1] == 0xff &&
                            x->op_count == 1 && x->modrm == a.bytes[modrm] &&
                            (x->modrm & 0x38) == (a.id == X86_INS_CALL ? 0x10 : 0x20) &&
                            op->access == 0 &&
                            ((op->type == X86_OP_REG && (a.id == X86_INS_JMP ||
                              op->size == 4 || op->size == 8)) ||
                             (op->type == X86_OP_MEM && a.id == X86_INS_CALL && op->size == 8))) {
                            op->access = CS_AC_READ;
                            ++corrected;
                        }
                    }
					cs_regs r={0},w={0};uint8_t nr=0,nw=0;
					cs_err e=cs_regs_access(handle,&a,r,&nr,w,&nw);append(&hash,&e,sizeof e);
					append(&hash,&nr,1);append(&hash,&nw,1);append(&hash,r,sizeof r);append(&hash,w,sizeof w);
					reads++;
				}
				a.detail=NULL;append(&hash,&a,sizeof a);append(&hash,&d,sizeof d);
				if(ok) { if(!a.size || before-size!=a.size || addr-pc!=a.size||ip-p!=a.size) return 6; }
				else { if(before!=size||addr!=pc||p!=ip)return 7;ip++;size--;addr++; }
			}
		}
		for(unsigned i=0;i<2;i++)cs_close(handles+i);
	}
	if (model_access) {
        if (!corrected) return 8;
        fprintf(stderr,"expected access updates=%" PRIu64 "\n",corrected);
    }
    free(raw);printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",n,accepted,reads,hash);return 0;
}

