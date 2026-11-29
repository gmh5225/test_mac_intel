#include "cs_priv.h"
#include "arch/X86/X86Mapping.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint64_t hash = UINT64_C(14695981039346656037);
static unsigned cases;
static unsigned differing_reg, differing_access, absent_access;
static void mix(uint64_t value)
{
    hash = (hash ^ value) * UINT64_C(1099511628211);
}
static void inspect(cs_struct *h, unsigned id)
{
    cs_insn record;
    cs_detail detail;
    memset(&record,0,sizeof(record));
    memset(&detail,0,sizeof(detail));
    record.id=UINT32_MAX;
    record.detail=h->detail_opt?&detail:NULL;
    X86_get_insn_id(h,&record,id);
    mix(record.id);
    if (record.detail) {
        const unsigned char *p=(const unsigned char *)&detail;
        for(size_t i=0;i<offsetof(cs_detail,x86)+sizeof(cs_x86);++i) mix(p[i]);
    }
    mix(find_insn(id));
    enum cs_ac_type a=CS_AC_READ_WRITE,b=a;
    x86_reg reg=X86_insn_reg_intel_h(h,id,&a),reg2=X86_insn_reg_intel(id,&b);
    if (reg!=reg2 || a!=b) {
        if (!differing_reg && !differing_access && !absent_access)
            fprintf(stderr,"first lookup difference at id %u: register %u/%u access %u/%u\n",id,(unsigned)reg,(unsigned)reg2,(unsigned)a,(unsigned)b);
        differing_reg+=reg!=reg2;
        differing_access+=(reg || reg2) && a!=b;
        absent_access+=!reg && !reg2 && a!=b;
    }
    mix(reg2);mix(b);
    mix(reg);mix(a);
    a=b=CS_AC_READ_WRITE;
    reg=X86_insn_reg_att_h(h,id,&a);reg2=X86_insn_reg_att(id,&b);
    if (reg!=reg2 || a!=b) {
        if (!differing_reg && !differing_access && !absent_access)
            fprintf(stderr,"first lookup difference at id %u: register %u/%u access %u/%u\n",id,(unsigned)reg,(unsigned)reg2,(unsigned)a,(unsigned)b);
        differing_reg+=reg!=reg2;
        differing_access+=(reg || reg2) && a!=b;
        absent_access+=!reg && !reg2 && a!=b;
    }
    mix(reg2);mix(b);
    mix(reg);mix(a);
    uint64_t flags=UINT64_MAX;
    const uint8_t *access=X86_get_op_access(h,id,&flags);
    mix(access!=NULL);mix(flags);
    /* Read the first access, including zero/unused, shared by all tables. */
    if (access) mix(access[0]);
    ++cases;
}
int main(void)
{
    unsigned slots=0;
    const cs_mode modes[]={CS_MODE_16,CS_MODE_32,CS_MODE_64};
    for (unsigned m=0;m<3;++m) {
        csh handle;
        if(cs_open(CS_ARCH_X86,modes[m],&handle))return 1;
        cs_struct *h=(cs_struct *)(uintptr_t)handle;
        if(!h->x86_insn_lut || !h->x86_insn_reg_lut)return 2;
        slots=h->x86_insn_lut_max+1;
        uint32_t *mapping=h->x86_insn_lut,*registers=h->x86_insn_reg_lut;
        for(unsigned cached=0;cached<4;++cached) {
            h->x86_insn_lut=(cached&1)?mapping:NULL;
            h->x86_insn_reg_lut=(cached&2)?registers:NULL;
            for(unsigned detail=0;detail<2;++detail) {
                if(cs_option(handle,CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF))return 3;
                for(unsigned id=0;id<=16384;++id) inspect(h,id);
                inspect(h,UINT32_MAX);
            }
        }
        h->x86_insn_lut=mapping;h->x86_insn_reg_lut=registers;
        if(cs_close(&handle))return 4;
    }
    printf("%u %u %" PRIu64 " %u %u %u\n",slots,cases,hash,differing_reg,differing_access,absent_access);
    return 0;
}
