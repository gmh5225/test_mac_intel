#include <capstone/capstone.h>
#include <stdio.h>
int main(void)
{
    const cs_mode modes[] = {CS_MODE_16, CS_MODE_32, CS_MODE_64};
    static const struct { unsigned size; uint8_t bytes[3]; } cases[] = {
        {3,{0xc2,0xcd,0xab}}, {3,{0xca,0xcd,0xab}},
        {2,{0xcd,0xab}}, {2,{0xe4,0xab}}, {2,{0xe6,0xab}},
    };
    for (unsigned m=0; m<3; ++m) {
        csh h;
        if (cs_open(CS_ARCH_X86,modes[m],&h)!=CS_ERR_OK ||
            cs_option(h,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT)!=CS_ERR_OK) return 2;
        cs_insn *insn=cs_malloc(h);
        if (!insn) return 3;
        for (unsigned k=0;k<sizeof(cases)/sizeof(cases[0]);++k) {
            const uint8_t *cursor=cases[k].bytes;
            size_t n=cases[k].size;
            uint64_t ip=0x1000;
            if (!cs_disasm_iter(h,&cursor,&n,&ip,insn) || n) return 4;
            printf("%u %u %s|%s\n",m,k,insn->mnemonic,insn->op_str);
        }
        cs_free(insn,1); cs_close(&h);
    }
    return 0;
}

