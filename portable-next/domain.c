#include <capstone/capstone.h>
#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#ifdef FIXED
extern bool X86_disasmIterText(csh,const uint8_t **,size_t *,uint64_t *,cs_insn *);
#define ITER X86_disasmIterText
#else
#define ITER cs_disasm_iter
#endif
static uint64_t digest=UINT64_C(14695981039346656037);
static void mix(const void *ptr,size_t n){
    const uint8_t *p=ptr;
    for(size_t i=0;i<n;i++)digest=(digest^p[i])*UINT64_C(1099511628211);
}
int main(int argc,char **argv){
    if(argc!=2)return 2;
    int canonical=!strcmp(argv[1],"canonical");
    const cs_mode modes[]={CS_MODE_16,CS_MODE_32,CS_MODE_64};
    const uint8_t prefix[]={0,0x66,0x67,0x2e,0x64,0x65,0xf0,0xf2,0xf3,0x40,0x48,0x49,0x4f};
    unsigned long total=0,targets=0,accepted=0;
    for(unsigned m=0;m<3;m++) for(unsigned detail=0;detail<3;detail++)
    for(unsigned syntax=0;syntax<3;syntax++)for(unsigned text=0;text<2;text++){
        const unsigned kinds[]={CS_OPT_SYNTAX_INTEL,CS_OPT_SYNTAX_ATT,CS_OPT_SYNTAX_MASM};
        csh h;
        if(cs_open(CS_ARCH_X86,modes[m],&h))return 3;
        cs_err err=cs_option(h,CS_OPT_SYNTAX,kinds[syntax]);
        mix(&err,sizeof(err));
        if(err){cs_close(&h);continue;}
        if(cs_option(h,CS_OPT_DETAIL,detail==2?CS_OPT_ON|CS_OPT_DETAIL_REAL:detail)||
           cs_option(h,CS_OPT_TEXT,text))return 3;
        for(unsigned pi=0;pi<sizeof(prefix);pi++){
            if(pi>=9 && m!=2)continue;
            for(unsigned op=0xd8;op<=0xdf;op++)for(unsigned mr=0;mr<256;mr++){
                unsigned pre=pi!=0;
                bool target=(op==0xdc&&(mr&0xf0)==0xd0)||(op==0xde&&(mr&0xf8)==0xd0);
                uint8_t input[12]={0};if(pre)input[0]=prefix[pi];
                input[pre]=(canonical&&target)?0xd8:(uint8_t)op;
                input[pre+1]=(canonical&&target&&op==0xde)?(uint8_t)(mr|8):(uint8_t)mr;
                input[pre+2]=0x65;input[pre+3]=0x81;input[pre+4]=0x93;input[pre+5]=0xf8;
                for(unsigned trunc=0;trunc<3;trunc++){
                    const uint8_t *pc=input;size_t left=trunc==0?sizeof(input):trunc==1?pre+1:pre+2;
                    uint64_t ip=UINT64_MAX-mr;cs_insn i;cs_detail d;
                    memset(&i,0,sizeof(i));memset(&d,0,sizeof(d));i.detail=detail?&d:NULL;
                    bool ok=ITER(h,&pc,&left,&ip,&i);ptrdiff_t advance=pc-input;err=cs_errno(h);
                    mix(&advance,sizeof(advance));mix(&left,sizeof(left));mix(&ip,sizeof(ip));mix(&err,sizeof(err));mix(&ok,sizeof(ok));
                    ++total;if(!ok)continue;
                    ++accepted;
                    if(target){
                        ++targets;
                        if(i.size!=pre+2 || memcmp(i.bytes,input,i.size))return 4;
                        i.bytes[pre]=op;i.bytes[pre+1]=mr;
                        if(detail){
                            if(d.x86.opcode[0]!=input[pre]||d.x86.modrm!=input[pre+1])return 5;
                            d.x86.opcode[0]=op;d.x86.modrm=mr;
                        }
                    }
                    mix(&i,offsetof(cs_insn,detail));if(detail)mix(&d,offsetof(cs_detail,x86)+sizeof(cs_x86));
                }
            }
        }
        cs_close(&h);
    }
    printf("%lu %lu %lu %" PRIu64 "\n",total,accepted,targets,digest);return 0;
}

