#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint64_t total, rejected, pure, single, two, three, top[4096], lengths[66], duplicates[66];
static uint64_t digest = UINT64_C(1469598103934665603);
static void add(uint64_t value) { digest = (digest ^ value) * UINT64_C(1099511628211); }
static void append(cs_regs regs, unsigned *n, uint16_t id, int unique) {
    unsigned count = *n;
    if (count >= 64) abort();
    if (unique) {
        ++lengths[count];
        for (unsigned i = 0; i < count; ++i) if (regs[i] == id) {
            ++duplicates[count]; return;
        }
    }
    regs[(*n)++] = id;
}
static void classify(csh h, const cs_insn *insn) {
    const cs_detail *d = insn->detail;
    const cs_x86 *x = &d->x86;
    cs_regs reg_read, reg_write, want_read, want_write;
    uint8_t nr, nw;
    if (cs_regs_access(h, insn, want_read, &nr, want_write, &nw)) abort();
    unsigned reads=d->regs_read_count, writes=d->regs_write_count;
    memcpy(reg_read,d->regs_read,reads*sizeof(*reg_read));
    memcpy(reg_write,d->regs_write,writes*sizeof(*reg_write));
    int only = !reads && !writes;
    unsigned shape=0;
    for (unsigned i=0;i<x->op_count;++i) {
        const cs_x86_op *op=&x->operands[i];
        switch ((int)op->type) {
        case X86_OP_REG:
            if (op->access & CS_AC_READ) append(reg_read,&reads,op->reg,1);
            if (op->access & CS_AC_WRITE) append(reg_write,&writes,op->reg,1);
            if (i<4) shape |= (op->access&3) << (2*i);
            break;
        case X86_OP_MEM:
            only=0;
            if (op->mem.segment) append(reg_read,&reads,op->mem.segment,0);
            if (op->mem.base) append(reg_read,&reads,op->mem.base,1);
            if (op->mem.index) append(reg_read,&reads,op->mem.index,1);
            break;
        default: only=0; break;
        }
    }
    if (nr!=reads || nw!=writes || memcmp(want_read,reg_read,nr*sizeof(*reg_read)) ||
        memcmp(want_write,reg_write,nw*sizeof(*reg_write))) abort();
    if (only) {
        ++pure;
        if(x->op_count==1)++single;
        if(x->op_count==2)++two;
        if(x->op_count==3)++three;
        if(x->op_count<5)++top[shape+256*x->op_count];
    }
    add(insn->id); add(insn->size);add(nr);add(nw);
    for(unsigned i=0;i<nr;++i)add(want_read[i]);
    for(unsigned i=0;i<nw;++i)add(want_write[i]);
    ++total;
}
int main(int argc,char **argv) {
    if(argc!=5)return 2;
    FILE *data=fopen(argv[1],"rb"), *ranges=fopen(argv[2],"r");
    if(!data||!ranges||fseek(data,0,SEEK_END))return 3;
    long size=ftell(data);if(size<0 || fseek(data,0,SEEK_SET))return 3;
    uint8_t *buf=malloc((size_t)size);if(!buf || fread(buf,1,(size_t)size,data)!=(size_t)size)return 3;
    csh h; if(cs_open(CS_ARCH_X86,atoi(argv[3])==32?CS_MODE_32:CS_MODE_64,&h))return 4;
    if(cs_option(h,CS_OPT_SYNTAX,atoi(argv[4])?CS_OPT_SYNTAX_ATT:CS_OPT_SYNTAX_INTEL) || cs_option(h,CS_OPT_DETAIL,CS_OPT_ON))return 5;
    cs_insn *insn=cs_malloc(h);if(!insn)return 6;
    size_t at,n;uint64_t ip;
    while(fscanf(ranges,"%zu %zu %" SCNu64,&at,&n,&ip)==3) {
        if(at>(size_t)size || n>(size_t)size-at)abort();
        const uint8_t *code=buf+at;
        while(n) {
            if(cs_disasm_iter(h,&code,&n,&ip,insn))classify(h,insn);
            else {++code;--n;++ip;++rejected;}
        }
    }
    printf("%" PRIu64 " %" PRIu64 " %016" PRIx64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",total,rejected,digest,pure,single,two,three);
    for(unsigned i=0;i<65;++i)if(lengths[i])printf("count %u %" PRIu64 " %" PRIu64 "\n",i,lengths[i],duplicates[i]);
    for(unsigned i=0;i<4096;++i)if(top[i])printf("shape %u %u %" PRIu64 "\n",i/256,i%256,top[i]);
    cs_free(insn,1);cs_close(&h);free(buf);fclose(data);fclose(ranges);
}

