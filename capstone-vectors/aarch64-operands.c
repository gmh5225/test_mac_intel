#include <capstone/capstone.h>
#include <dlfcn.h>
#include <inttypes.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct api {
    void *lib;
    cs_err (*open)(cs_arch,cs_mode,csh *);
    cs_err (*close)(csh *);
    cs_err (*option)(csh,cs_opt_type,size_t);
    cs_err (*error)(csh);
    bool (*next)(csh,const uint8_t **,size_t *,uint64_t *,cs_insn *);
    cs_err (*regs)(csh,const cs_insn *,cs_regs,uint8_t *,cs_regs,uint8_t *);
};
static void load(struct api *a,const char *file) {
    a->lib=dlopen(file,RTLD_NOW|RTLD_LOCAL);
    if (!a->lib) {fprintf(stderr,"%s\n",dlerror());exit(2);}
#define LOAD(member,name) do {*(void **)(&a->member)=dlsym(a->lib,name);if (!a->member) exit(2);} while (0)
    LOAD(open,"cs_open");LOAD(close,"cs_close");LOAD(option,"cs_option");LOAD(error,"cs_errno");
    LOAD(next,"cs_disasm_iter");LOAD(regs,"cs_regs_access");
#undef LOAD
}
struct trace {uint64_t hash,calls,modified;};
static struct trace observed;
static struct api *active;
static csh handle;
static int custom;
static int logging(char *dst,size_t size,const char *fmt,va_list args) {
    for (const unsigned char *p=(const unsigned char *)fmt;*p;p++) observed.hash=(observed.hash^*p)*UINT64_C(1099511628211);
    ++observed.calls;
    int n=vsnprintf(dst,size,fmt,args);
    if (custom==2 && !strcmp(fmt,"%s%s") && size>1) {
        dst[0]='|';dst[1]='\0';++observed.modified;
        return 4;
    }
    if (custom==2 && !strcmp(fmt,"%d")) {
        ++observed.modified;
        if (active->option(handle,CS_OPT_UNSIGNED,CS_OPT_ON)!=CS_ERR_OK) abort();
        return -1;
    }
    return n;
}
struct image {cs_insn insn;cs_detail detail;cs_regs read,write;uint8_t nr,nw;};
struct result {bool ok;unsigned cursor;size_t left;uint64_t address;cs_err err,regerr;struct trace callback;};
static struct result emit(struct api *a,csh h,const uint8_t *code,unsigned size,bool detail,struct image *v) {
    memset(v,0x5a,sizeof(*v));v->insn.is_alias=false;v->insn.usesAliasDetails=false;v->insn.illegal=false;
    v->insn.detail=detail?&v->detail:NULL;
    const uint8_t *pc=code;size_t remain=size;uint64_t addr=UINT64_MAX-7;
    active=a;handle=h;observed=(struct trace){UINT64_C(1469598103934665603),0,0};
    bool ok=a->next(h,&pc,&remain,&addr,&v->insn);
    cs_err err=a->error(h),regerr=CS_ERR_OK;
    if (detail && ok) regerr=a->regs(h,&v->insn,v->read,&v->nr,v->write,&v->nw);
    if (v->insn.detail!=(detail?&v->detail:NULL)) abort();
    v->insn.detail=NULL;
    return (struct result){ok,(unsigned)(pc-code),remain,addr,err,regerr,observed};
}
int main(int argc,char **argv) {
    if (argc!=3)return 2;
    struct api left={0},right={0};load(&left,argv[1]);load(&right,argv[2]);
    const uint32_t patterns[]={0x11000021,0x11400021,0x91000000,0x91400042,0xd1000821&~0x3ffc00U,
        0x7100001f,0xf140003f,0x39000020,0x79400020,0xb9400020,0xf9400020,0x3dc00020,0xf9800020,0x910003ff};
    uint64_t attempts=0,accepted=0,details=0,calls=0,changed=0;
    struct image x,y;
    for (custom=0;custom<=2;custom++) {
        cs_opt_mem memory={malloc,calloc,realloc,free,custom?logging:vsnprintf};
        if(left.option(0,CS_OPT_MEM,(size_t)&memory)||right.option(0,CS_OPT_MEM,(size_t)&memory))return 2;
        for(unsigned big=0;big<2;big++)for(unsigned detail=0;detail<2;detail++)for(unsigned u=0;u<2;u++) {
            csh a,b;cs_mode mode=big?CS_MODE_BIG_ENDIAN:CS_MODE_LITTLE_ENDIAN;
            if(left.open(CS_ARCH_AARCH64,mode,&a)||right.open(CS_ARCH_AARCH64,mode,&b))return 2;
            if(left.option(a,CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF)||right.option(b,CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF))return 2;
            if(left.option(a,CS_OPT_UNSIGNED,u?CS_OPT_ON:CS_OPT_OFF)||right.option(b,CS_OPT_UNSIGNED,u?CS_OPT_ON:CS_OPT_OFF))return 2;
            for(unsigned op=0;op<sizeof(patterns)/sizeof(patterns[0]);op++)for(unsigned imm=0;imm<4096;imm++) {
                uint32_t word=patterns[op]|(imm<<10);uint8_t code[4];
                for(unsigned j=0;j<4;j++)code[big?3-j:j]=(uint8_t)(word>>(8*j));
                unsigned size=(imm%127==73)?(imm&3):4;
                struct result l=emit(&left,a,code,size,detail,&x),r=emit(&right,b,code,size,detail,&y);
                if(l.ok!=r.ok || l.cursor!=r.cursor || l.left!=r.left || l.address!=r.address || l.err!=r.err
                   || l.regerr!=r.regerr || l.callback.hash!=r.callback.hash || l.callback.calls!=r.callback.calls
                   || l.callback.modified!=r.callback.modified || memcmp(&x,&y,sizeof(x))) {
                    fprintf(stderr,"AArch64 record mismatch word=%08x size=%u endian=%u detail=%u unsigned=%u formatter=%d\n",word,size,big,detail,u,custom);
                    return 3;
                }
                ++attempts;accepted+=l.ok;details+=l.ok&&detail;calls+=l.callback.calls;changed+=l.callback.modified;
            }
            left.close(&a);right.close(&b);
        }
    }
    printf("%"PRIu64" %"PRIu64" %"PRIu64" %"PRIu64" %"PRIu64"\n",attempts,accepted,details,calls,changed);
#ifdef CAPSTONE_DIET
    return !(attempts && accepted && details && !calls && !changed);
#else
    return !calls || !changed || !details;
#endif
}
