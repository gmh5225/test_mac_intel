#include <assert.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <capstone/capstone.h>

extern bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);

enum { COUNT = 9, SIGS = 1 << 13 };
static uint64_t signatures[SIGS], read_probes[COUNT + 24], write_probes[COUNT + 24];
static uint64_t totals[5];

static uint8_t append(uint16_t *list, uint8_t count, unsigned reg,
                      uint64_t *histogram, bool search)
{
    if (search) {
        assert(count < COUNT + 24);
        ++histogram[count];
        for (unsigned i = 0; i < count; ++i)
            if (list[i] == reg)
                return count;
    }
    assert(count < sizeof(cs_regs) / sizeof(list[0]));
    list[count] = (uint16_t)reg;
    return count + 1;
}

static void count_access(const cs_detail *d)
{
    cs_regs r, w;
    uint8_t nr=d->regs_read_count, nw=d->regs_write_count;
    for (unsigned i=0; i<nr; ++i) r[i]=d->regs_read[i];
    for (unsigned i=0; i<nw; ++i) w[i]=d->regs_write[i];
    const cs_x86 *x=&d->x86;
    assert(x->op_count < COUNT);
    unsigned signature = ((nr != 0) | ((nw != 0) << 1)) << 4 | x->op_count;
    unsigned presented[3]={0,0,0};
    for (unsigned i=0; i<x->op_count; ++i) {
        const cs_x86_op *o=&x->operands[i];
        switch (o->type) {
        case X86_OP_REG:
            if (i<3) presented[i]=1;
            if (o->access & CS_AC_READ)
                nr=append(r,nr,(unsigned)o->reg,read_probes,true);
            if (o->access & CS_AC_WRITE)
                nw=append(w,nw,(unsigned)o->reg,write_probes,true);
            break;
        case X86_OP_MEM:
            if (i<3) presented[i]=2;
            if (o->mem.segment != X86_REG_INVALID) {
                nr=append(r,nr,(unsigned)o->mem.segment,read_probes,false);
                ++totals[0];
            }
            if (o->mem.base != X86_REG_INVALID) {
                nr=append(r,nr,(unsigned)o->mem.base,read_probes,true);
                ++totals[1];
            }
            if (o->mem.index != X86_REG_INVALID) {
                nr=append(r,nr,(unsigned)o->mem.index,read_probes,true);
                ++totals[2];
            }
            break;
        default:
            if (i<3) presented[i]=3;
            break;
        }
    }
    for (unsigned i=0; i<3; ++i) signature|=presented[i]<<(6+i*2);
    ++signatures[signature];
    totals[3]+=nr;
    totals[4]+=nw;
}

int main(int argc, char **argv)
{
    assert(argc==4);
    FILE *input=fopen(argv[1],"rb"), *index=fopen(argv[2],"r");
    assert(input && index && fseek(input,0,SEEK_END)==0);
    const long length=ftell(input);
    assert(length>0 && fseek(input,0,SEEK_SET)==0);
    uint8_t *bytes=malloc(length);
    assert(bytes && fread(bytes,1,length,input)==(size_t)length);
    assert(!fclose(input));
    const cs_mode mode=atoi(argv[3])==32 ? CS_MODE_32 : CS_MODE_64;
    csh handle;
    assert(cs_open(CS_ARCH_X86,mode,&handle)==CS_ERR_OK);
    assert(cs_option(handle,CS_OPT_DETAIL,CS_OPT_ON)==CS_ERR_OK);
    cs_insn *insn=cs_malloc(handle);
    assert(insn);
    size_t offset, size;
    uint64_t address, decoded=0, rejected=0;
    while (fscanf(index,"%zu %zu %" SCNu64,&offset,&size,&address)==3) {
        assert(offset<=(size_t)length && size<=(size_t)length-offset);
        const uint8_t *at=bytes+offset;
        while (size) {
            if (X86_disasmIterText(handle,&at,&size,&address,insn)) {
                ++decoded;
                count_access(insn->detail);
            } else {
                ++rejected;
                ++at;
                ++address;
                --size;
            }
        }
    }
    cs_free(insn,1);
    assert(cs_close(&handle)==CS_ERR_OK);
    assert(feof(index) && !fclose(index));
    free(bytes);
    printf("decoded %" PRIu64 " rejected %" PRIu64 "\n",decoded,rejected);
    for (unsigned s=0; s<SIGS; ++s)
        if(signatures[s]) printf("shape %u %" PRIu64 "\n",s,signatures[s]);
    for (unsigned i=0; i<COUNT+24; ++i)
        if (read_probes[i] || write_probes[i])
            printf("search %u %" PRIu64 " %" PRIu64 "\n",i,read_probes[i],write_probes[i]);
    for (unsigned i=0; i<5; ++i) printf("summary %u %" PRIu64 "\n",i,totals[i]);
}
