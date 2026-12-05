#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static int active;
static struct slot {uintptr_t pc;size_t size;unsigned align;uint64_t calls;} rows[4096];
static unsigned used;
extern bool __real_cs_disasm_iter(csh,const uint8_t **,size_t *,uint64_t *,cs_insn *);
bool __wrap_cs_disasm_iter(csh h,const uint8_t **p,size_t *n,uint64_t *ip,cs_insn *insn)
{
    int saved=active;active=1;
    bool ok=__real_cs_disasm_iter(h,p,n,ip,insn);
    active=saved;return ok;
}
extern void *__real_memset(void *,int,size_t);
void *__wrap_memset(void *dest,int byte,size_t length)
{
    if(active && byte==0){
        const uintptr_t pc=(uintptr_t)__builtin_return_address(0)-1;
        const unsigned align=(uintptr_t)dest&63;
        unsigned i=0;while(i<used && (rows[i].pc!=pc||rows[i].align!=align||rows[i].size!=length))i++;
        if(i==used){if(used==sizeof(rows)/sizeof(rows[0]))abort();rows[used++]=(struct slot){pc,length,align,0};}
        rows[i].calls++;
    }
    return __real_memset(dest,byte,length);
}
__attribute__((destructor)) static void record(void)
{
    const char *path=getenv("RV_CLEAR_COUNTS");if(!path)return;
    FILE *f=fopen(path,"w");if(!f)abort();
    for(unsigned i=0;i<used;i++)fprintf(f,"%" PRIxPTR " %zu %u %" PRIu64 "\n",rows[i].pc,rows[i].size,rows[i].align,rows[i].calls);
    if(fclose(f))abort();
}

