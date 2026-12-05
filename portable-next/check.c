#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct case_input {
    cs_arch arch;
    cs_mode mode;
    unsigned count;
    struct { cs_opt_type type; size_t value; } options[7];
    uint64_t address;
    const uint8_t *bytes;
    size_t size, expected;
};
static const struct case_input cases[] = {
#include "fixtures.inc"
};

static bool same_record(const cs_insn *a, const cs_insn *b)
{
    return a->id == b->id && a->alias_id == b->alias_id && a->address == b->address &&
           a->size == b->size && a->size <= sizeof(a->bytes) && a->illegal == b->illegal &&
           a->is_alias == b->is_alias && a->usesAliasDetails == b->usesAliasDetails &&
           !memcmp(a->bytes,b->bytes,a->size) && !strcmp(a->mnemonic,b->mnemonic) &&
           !strcmp(a->op_str,b->op_str);
}
int main(int argc,char **argv)
{
    if(argc!=2)return 2;
    size_t id=strtoul(argv[1],NULL,10);
    if(id>=sizeof(cases)/sizeof(cases[0]))return 2;
    const struct case_input *t=&cases[id];
    csh h[2];
    for(int k=0;k<2;++k)if(cs_open(t->arch,t->mode,&h[k])!=CS_ERR_OK)return 3;
    cs_insn *old=cs_malloc(h[0]);
    if(!old||old->detail)return 4;
    for(int k=0;k<2;++k){
        if(cs_option(h[k],CS_OPT_DETAIL,CS_OPT_ON)!=CS_ERR_OK)return 5;
        for(unsigned i=0;i<t->count;++i)
            if(cs_option(h[k],t->options[i].type,t->options[i].value)!=CS_ERR_OK)return 6;
    }
    cs_insn *full=cs_malloc(h[1]);
    if(!full||!full->detail)return 7;
    cs_detail *storage=full->detail;
    memset(old,0,sizeof(*old));memset(full,0,sizeof(*full));full->detail=storage;
    memset(storage,0,sizeof(*storage));
    const uint8_t *a=t->bytes,*b=t->bytes;
    size_t x=t->size,y=t->size,count=0;uint64_t ia=t->address,ib=ia;
    while(y) {
        bool right=cs_disasm_iter(h[1],&b,&y,&ib,full);
        bool left=cs_disasm_iter(h[0],&a,&x,&ia,old);
        if(old->detail || full->detail!=storage || right!=left || a!=b || x!=y || ia!=ib ||
           cs_errno(h[0])!=cs_errno(h[1]) || (right && !same_record(old,full))) {
            fprintf(stderr,"record %zu: old %u/%u/%" PRIu64 "/%u/%u/%u (%s %s), fresh %u/%u/%" PRIu64 "/%u/%u/%u (%s %s)\n",
                count,old->size,old->id,old->alias_id,old->is_alias,old->usesAliasDetails,old->illegal,old->mnemonic,old->op_str,
                full->size,full->id,full->alias_id,full->is_alias,full->usesAliasDetails,full->illegal,full->mnemonic,full->op_str);
            return 8;
        }
        if(!right)break;
        if(!full->size)return 9;
        ++count;
    }
    printf("%zu %zu %zu\n",count,t->expected,y);
    cs_free(old,1);cs_free(full,1);cs_close(&h[0]);cs_close(&h[1]);
    return 0;
}

