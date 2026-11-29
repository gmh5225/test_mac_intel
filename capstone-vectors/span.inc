/* Benchmark-only span loop. The selected decoder and the external-call
 * control share this consumer, including text lengths and register access. */
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <capstone/capstone.h>
#ifndef MEASURE_RECORD_TOTAL_DEFINED
#define MEASURE_RECORD_TOTAL_DEFINED
struct measure_record_total {
    uint64_t count, rejected, boundaries, values;
};
#endif
void MEASURE_SPAN(csh handle, const uint8_t *bytes, size_t length, uint64_t ip,
                  cs_insn *insn, unsigned mode, struct measure_record_total *result)
{
    struct measure_record_total r = {0,0,UINT64_C(0xcbf29ce484222325),0};
    const uint8_t *p=bytes;
    while (length) {
        size_t offset=(size_t)(p-bytes);
        bool accepted=MEASURE_NEXT(handle,&p,&length,&ip,insn);
        unsigned n=accepted?insn->size:1;
        r.boundaries=(r.boundaries^(((uint64_t)offset<<5)|((uint64_t)n<<1)|accepted))*UINT64_C(1099511628211);
        if (!accepted) {
            ++r.rejected;++p;--length;++ip;
            continue;
        }
        if (!n) abort();
        ++r.count;r.values+=insn->id;
        size_t mnemonic=strlen(insn->mnemonic),operands=strlen(insn->op_str);
        r.values+=mnemonic+(mnemonic?(unsigned char)insn->mnemonic[mnemonic-1]:0);
        r.values+=operands+(operands?(unsigned char)insn->op_str[operands-1]:0);
        if (mode==2) {
            cs_regs read,written;uint8_t nr=0,nw=0;
            if (cs_regs_access(handle,insn,read,&nr,written,&nw)!=CS_ERR_OK) abort();
            for (unsigned i=0;i<nr;++i) r.values+=read[i];
            for (unsigned i=0;i<nw;++i) r.values+=written[i];
            const cs_x86 *x=&insn->detail->x86;
            r.values+=x->eflags+insn->detail->groups_count;
            for (unsigned i=0;i<x->op_count;++i) {
                const cs_x86_op *op=&x->operands[i];
                r.values+=op->type+op->size+op->access;
                if(op->type==X86_OP_REG)r.values+=op->reg;
                if(op->type==X86_OP_IMM)r.values+=op->imm;
                if(op->type==X86_OP_MEM)r.values+=(uint64_t)op->mem.segment+op->mem.base+op->mem.index+op->mem.scale+op->mem.disp;
            }
        }
    }
    *result=r;
}
#undef MEASURE_SPAN
#undef MEASURE_NEXT
