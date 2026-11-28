#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* Both stages must match the independent address for every retained component.
 * The old decoder demonstrably lost k. Other output, including rejection, remains exact. */
int main(int argc,char **argv)
{
    if (argc!=2) return 1;
    const bool fixed=strcmp(argv[1],"fixed")==0,diet=cs_support(CS_SUPPORT_DIET);
    const uint32_t offsets[]={0,1,15,31,0x12345678,0x7fffffff,0x80000000,0xffffff80,0xffffffff};
    const unsigned codes[]={0x40,0x48,0x50},ids[]={BPF_INS_LDINDW,BPF_INS_LDINDH,BPF_INS_LDINDB};
    unsigned cases=0, fields=0, text=0, nonzero=0;
    for(unsigned be=0;be<=1;++be) {
        csh h;
        if (cs_open(CS_ARCH_BPF,(cs_mode)(CS_MODE_BPF_EXTENDED|(be?CS_MODE_BIG_ENDIAN:0)),&h)) return 2;
        for(unsigned flags=0;flags<8;++flags) {
            if (cs_option(h,CS_OPT_DETAIL,flags&2?CS_OPT_ON:CS_OPT_OFF) ||
                cs_option(h,CS_OPT_TEXT,flags&1?CS_OPT_ON:CS_OPT_OFF) ||
                cs_option(h,CS_OPT_UNSIGNED,flags&4?CS_OPT_ON:CS_OPT_OFF)) return 3;
            for(unsigned op=0;op<3;++op)for(unsigned reg=0;reg<16;++reg)
            for(unsigned j=0;j<sizeof(offsets)/sizeof(offsets[0]);++j) {
                uint32_t k=offsets[j],base_value=fixed?k:0;
                uint8_t raw[8]={(uint8_t)codes[op],(uint8_t)(be?reg:reg<<4),0,0};
                for(unsigned b=0;b<4;++b)raw[be?7-b:4+b]=(uint8_t)(k>>(8*b));
                for(size_t n=0;n<=8;++n){
                    cs_insn insn;cs_detail detail;memset(&insn,0x5a,sizeof(insn));memset(&detail,0x5a,sizeof(detail));
                    insn.is_alias=insn.illegal=insn.usesAliasDetails=false;insn.detail=flags&2?&detail:NULL;
                    const uint8_t *p=raw;size_t left=n;uint64_t pc=UINT64_MAX-4;
                    const bool ok=cs_disasm_iter(h,&p,&left,&pc,&insn);
                    ++cases;
                    if(ok!=(n==8&&reg<=10) || p!=raw+(ok?8:0) || left!=n-(ok?8:0) ||
                       pc!=(uint64_t)(UINT64_MAX-4+(ok?8u:0u)))return 4;
                    if(!ok)continue;
                    if(insn.size!=8 || memcmp(raw,insn.bytes,8)||insn.id!=ids[op])return 5;
                    if(!diet && (flags&1)){
                        char expected[96],sep[32]="";
                        if(base_value)snprintf(sep,sizeof(sep),"%c0x%" PRIx32,
                            base_value>>31?'-':'+',base_value>>31?0u-base_value:base_value);
                        snprintf(expected,sizeof(expected),"[skb+r%u%s]",reg,sep);
                        if(strcmp(insn.op_str,expected)){
                            fprintf(stderr,"text expected %s got %.90s\n",expected,insn.op_str);return 6;
                        }
                        ++text;
                    }
                    if(!diet && (flags&2) && !(flags&1) && detail.bpf.op_count!=0)return 8;
                    if(!diet && (flags&3)==3){
                        const cs_bpf_op *v=&detail.bpf.operands[0];++fields;
                        if(detail.bpf.op_count!=1 || v->type!=BPF_OP_MEM || v->mem.base!=BPF_REG_R0+reg ||
                            v->mem.disp!=base_value || !v->is_signed || !v->is_pkt){
                            fprintf(stderr,"detail flags=%u be=%u reg=%u disp=%" PRIu32 "\n",flags,be,reg,v->mem.disp);return 7;
                        }
                    }
                    nonzero+=k!=0;
                }
            }
        }
        for (unsigned op=0x38;op<=0x58;op+=0x20)for(unsigned reg=0;reg<16;++reg)
        for(size_t n=0;n<=8;++n){
            uint8_t raw[8]={(uint8_t)op,(uint8_t)(be?reg:reg<<4),0,0,0,0,0,0};
            const uint8_t *p=raw;size_t left=n;uint64_t pc=42;
            cs_insn rec={0};cs_detail detail={0};rec.detail=&detail;
            bool ok=cs_disasm_iter(h,&p,&left,&pc,&rec);
            bool old=n==8&&(op==0x38||reg<=10);
            if(ok!=(old&&!fixed)||p!=raw+(ok?8:0)||left!=n-(ok?8:0)||pc!=42+(ok?8:0))return 11;
            ++cases;
        }
        cs_close(&h);
    }
    printf("%u %u %u %u\n",cases,text,fields,nonzero);return 0;
}

