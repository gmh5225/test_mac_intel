#include "MCInst.h"
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

struct site {
    uintptr_t address;
    uint64_t empty[2], populated[2], matched[2], empty_match[2];
};
static struct site sites[1024];
static unsigned count;
extern bool __real_MCInst_opIsTied(const MCInst *,unsigned);
extern bool __real_MCInst_opIsTying(const MCInst *,unsigned);
static void add(const MCInst *mi, unsigned kind, bool result, const void *pc)
{
    const uintptr_t address=(uintptr_t)pc;
    unsigned i=0;
    while (i<count && sites[i].address!=address) ++i;
    if (i==count) {
        if (count==sizeof(sites)/sizeof(sites[0])) abort();
        sites[count++].address=address;
    }
    if (mi->tied_op_idx_size) ++sites[i].populated[kind];
    else {
        ++sites[i].empty[kind];
        sites[i].empty_match[kind]+=result;
    }
    sites[i].matched[kind]+=result;
}
bool __wrap_MCInst_opIsTied(const MCInst *mi,unsigned op)
{
    bool result=__real_MCInst_opIsTied(mi,op);
    add(mi,0,result,__builtin_extract_return_addr(__builtin_return_address(0)));
    return result;
}
bool __wrap_MCInst_opIsTying(const MCInst *mi,unsigned op)
{
    bool result=__real_MCInst_opIsTying(mi,op);
    add(mi,1,result,__builtin_extract_return_addr(__builtin_return_address(0)));
    return result;
}
__attribute__((destructor)) static void report(void)
{
    for (unsigned i=0;i<count;++i)
        for (unsigned k=0;k<2;++k)
            if (sites[i].empty[k] || sites[i].populated[k])
                fprintf(stderr,"TIE %" PRIxPTR " %u %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",
                        sites[i].address,k,sites[i].empty[k],sites[i].populated[k],sites[i].matched[k],sites[i].empty_match[k]);
}

