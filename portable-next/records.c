#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#ifdef FIXED_ITER
extern bool X86_disasmIterText(csh,const uint8_t **,size_t *,uint64_t *,cs_insn *);
#define iterate X86_disasmIterText
#else
#define iterate cs_disasm_iter
#endif
static uint64_t hash=UINT64_C(14695981039346656037);
static void add(uint64_t n){hash=(hash^n)*UINT64_C(1099511628211);}
static void clear_record(cs_insn *i, cs_detail *d)
{
    memset(i,0,sizeof(*i));i->detail=d;
    memset(i->bytes,0x95,sizeof(i->bytes));memset(i->mnemonic,0xa5,sizeof(i->mnemonic));memset(i->op_str,0x6b,sizeof(i->op_str));
    if(d)memset(d,0,sizeof(*d));
}
int main(void)
{
    const cs_mode modes[]={CS_MODE_16,CS_MODE_32,CS_MODE_64};
    const size_t syntax[]={CS_OPT_SYNTAX_DEFAULT,CS_OPT_SYNTAX_INTEL,CS_OPT_SYNTAX_ATT,CS_OPT_SYNTAX_MASM};
    const uint8_t bytes[][10]={{0x8b,0x43,0x10},{0x01,0xd0},{0xc3},{0x48,0x8b,0xc1},{0x0f,0x0b},{0xc5,0xf8,0x77},{0x67,0x8b,0x04,0x24},{0x62,0xf1,0x7d,0x48,0xfe,0xd9},{0xc4,0,0,0xff},{0x66,0x48,0xd9,0x30}};
    const size_t flags[]={CS_OPT_OFF,CS_OPT_ON,CS_OPT_DETAIL_REAL,CS_OPT_ON|CS_OPT_DETAIL_REAL};
    unsigned checked=0,accepted=0,skipped=0,controls=0;
    for(unsigned mode=0;mode<3;++mode){
        csh h=0;if(cs_open(CS_ARCH_X86,modes[mode],&h))return 2;
#ifdef RELEASE_REFERENCE
        if(cs_option(h,CS_OPT_DETAIL,CS_OPT_ON))return 3;
#endif
        cs_insn *cache=cs_malloc(h);
        if(cs_option(h,CS_OPT_DETAIL,CS_OPT_ON))return 3;
        cs_insn *ref=cs_malloc(h);if(!cache||!ref||!ref->detail)return 4;
        cs_detail *cd=cache->detail,*rd=ref->detail;
#ifndef RELEASE_REFERENCE
        if(cd)return 4;
#endif
        for(unsigned syn=0;syn<4;++syn){
            if(cs_option(h,CS_OPT_SYNTAX,syntax[syn])){++skipped;continue;}
            ++controls;
            for(unsigned policy=0;policy<4;++policy)for(unsigned text=0;text<2;++text)for(unsigned skip=0;skip<2;++skip){
                if(cs_option(h,CS_OPT_DETAIL,CS_OPT_OFF)||cs_option(h,CS_OPT_DETAIL,flags[policy])||cs_option(h,CS_OPT_TEXT,text?CS_OPT_ON:CS_OPT_OFF)||cs_option(h,CS_OPT_SKIPDATA,skip?CS_OPT_ON:CS_OPT_OFF))return 5;
                for(unsigned i=0;i<10;++i)for(unsigned n=0;n<=10;++n){
                    const uint8_t *a=bytes[i],*b=a;size_t na=n,nb=n;uint64_t ia=UINT64_MAX-2,ib=ia;
                    clear_record(cache,cd);clear_record(ref,rd);
                    bool va=iterate(h,&a,&na,&ia,cache);cs_err ea=cs_errno(h);
                    bool vb=iterate(h,&b,&nb,&ib,ref);cs_err eb=cs_errno(h);
                    if(cache->detail!=cd||ref->detail!=rd)return 6;
                    cache->detail=ref->detail=NULL;
                    if(va!=vb||a!=b||na!=nb||ia!=ib||ea!=eb||memcmp(cache,ref,sizeof(*cache))){
                        fprintf(stderr,"mode %u syntax %u detail %u text %u skip %u record %u span %u\n",mode,syn,policy,text,skip,i,n);return 7;}
                    cache->detail=cd;ref->detail=rd;
                    add(va);add(ia);add(na);add(ea);
                    if(va){++accepted;add(cache->id);for(unsigned j=0;j<cache->size;++j)add(cache->bytes[j]);for(size_t j=0;j<sizeof(cache->mnemonic);++j)add((uint8_t)cache->mnemonic[j]);for(size_t j=0;j<sizeof(cache->op_str);++j)add((uint8_t)cache->op_str[j]);}
                    ++checked;
                }
            }
        }
        cs_free(ref,1);cs_free(cache,1);cs_close(&h);
    }
    printf("%u %u %u %u %u %" PRIu64 "\n",checked,accepted,controls,skipped,controls,hash);return 0;
}
