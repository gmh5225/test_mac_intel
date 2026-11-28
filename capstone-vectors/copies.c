#include <capstone/capstone.h>
#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

extern cs_insn *__real_cs_malloc(csh);
extern clock_t __real_clock(void);
extern size_t __real_strlen(const char *);
extern void *__real_memcpy(void *,const void *,size_t);
extern void *__real_memmove(void *,const void *,size_t);
extern void *__real_memset(void *,int,size_t);

enum routine { STRLEN, MEMCPY, MEMMOVE, MEMSET };
enum field { OTHER, INSN, BYTES, MNEMONIC, OP_STR, DETAIL };
enum { SLOTS=8192, BINS=23 };
struct Entry { uintptr_t pc; unsigned fn,field; uint64_t n,bytes,min,max,bins[BINS]; };
static struct Entry entries[SLOTS];
static uintptr_t rec,detail;
static unsigned clocks,active,allocated;
cs_insn *__wrap_cs_malloc(csh handle) {
    cs_insn *p=__real_cs_malloc(handle);
    if (p) { rec=(uintptr_t)p;detail=(uintptr_t)p->detail;++allocated; }
    return p;
}
static enum field locate(const void *p) {
    uintptr_t pos=(uintptr_t)p;
    if (pos-rec<sizeof(cs_insn)) {
        if (pos-rec-(uintptr_t)offsetof(cs_insn,bytes)<sizeof(((cs_insn *)0)->bytes)) return BYTES;
        if (pos-rec-(uintptr_t)offsetof(cs_insn,mnemonic)<sizeof(((cs_insn *)0)->mnemonic)) return MNEMONIC;
        if (pos-rec-(uintptr_t)offsetof(cs_insn,op_str)<sizeof(((cs_insn *)0)->op_str)) return OP_STR;
        return INSN;
    }
    return detail && pos-detail<sizeof(cs_detail) ? DETAIL : OTHER;
}
static void add(uintptr_t pc,unsigned fn,const void *p,size_t n) {
    const unsigned field=locate(p);
    size_t slot=(pc/4+fn*131u+field*7u)&(SLOTS-1);
    for(unsigned probe=0;probe<SLOTS;++probe) {
        struct Entry *e=entries+slot;
        if(!e->n) {e->pc=pc;e->fn=fn;e->field=field;e->min=n;}
        if(e->pc==pc && e->fn==fn && e->field==field) {
            ++e->n;e->bytes+=n;if(n<e->min)e->min=n;if(n>e->max)e->max=n;
            unsigned bin=n<=16?(unsigned)n:n<32?17:n<64?18:n<128?19:n<256?20:n<512?21:22;
            ++e->bins[bin];return;
        }
        slot=(slot+1)&(SLOTS-1);
    }
    _exit(92);
}
#define CALL_SITE ((uintptr_t)__builtin_extract_return_addr(__builtin_return_address(0)))
size_t __wrap_strlen(const char *p) {
    size_t n=__real_strlen(p);if(active)add(CALL_SITE,STRLEN,p,n);return n;
}
void *__wrap_memcpy(void *p,const void *s,size_t n) {
    if(active)add(CALL_SITE,MEMCPY,p,n);return __real_memcpy(p,s,n);
}
void *__wrap_memmove(void *p,const void *s,size_t n) {
    if(active)add(CALL_SITE,MEMMOVE,p,n);return __real_memmove(p,s,n);
}
void *__wrap_memset(void *p,int c,size_t n) {
    if(active)add(CALL_SITE,MEMSET,p,n);return __real_memset(p,c,n);
}
clock_t __wrap_clock(void) {
    if(++clocks==1)active=1;
    else if(clocks==2)active=0;
    else _exit(93);
    return __real_clock();
}
__attribute__((destructor)) static void finish(void) {
    if(clocks!=2 || !allocated) _exit(94);
    FILE *f=fopen(getenv("CAPSTONE_TRANSFER_LOG"),"w");
    if(!f)_exit(95);
    for(unsigned i=0;i<SLOTS;++i) {
        struct Entry *e=entries+i;
        if(!e->n)continue;
        fprintf(f,"%" PRIxPTR " %u %u %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64,
                e->pc,e->fn,e->field,e->n,e->bytes,e->min,e->max);
        for(unsigned j=0;j<BINS;++j)fprintf(f," %" PRIu64,e->bins[j]);
        fputc('\n',f);
    }
    if(fclose(f))_exit(96);
}
