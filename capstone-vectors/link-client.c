#include <capstone/capstone.h>
#include <stdint.h>
#include <stdio.h>

#ifdef LINK_PRIVATE
extern bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);
#endif

int main(int argc, char **argv)
{
    (void)argv;
    static const uint8_t pe32[] = {0x66, 0x0f, 0xf6, 0xc1};
    static const uint8_t amd64[] = {0x48, 0x83, 0xc4, 0x80};
    static const uint8_t rv[] = {0x13, 0x05, 0x00, 0x00};
    static const cs_arch chosen[] = {CS_ARCH_X86,CS_ARCH_X86,CS_ARCH_RISCV};
    static const cs_mode modes[] = {CS_MODE_32,CS_MODE_64,CS_MODE_RISCV64};
    static const uint8_t *const corpus[] = {pe32,amd64,rv};
    for (unsigned i=0; i<3; ++i) {
        csh h;
        if (cs_open(chosen[i],modes[i],&h) || cs_option(h,CS_OPT_DETAIL,CS_OPT_ON))
            return 1;
        if (i<2 && cs_option(h,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT))
            return 2;
        cs_insn *record=cs_malloc(h);
        if (!record) return 3;
        const uint8_t *p=corpus[i];
        size_t size=4;
        uint64_t address=UINT64_C(0x1000);
        bool consumed;
#ifdef LINK_PRIVATE
        if (argc > 1 && i < 2)
            consumed=X86_disasmIterText(h,&p,&size,&address,record);
        else
#else
        (void)argc;
#endif
            consumed=cs_disasm_iter(h,&p,&size,&address,record);
        if (!consumed || size || address!=UINT64_C(0x1004)) return 4;
        printf("%u %s %s\n",record->id,record->mnemonic,record->op_str);
        cs_free(record,1);
        if (cs_close(&h)) return 5;
    }
    return 0;
}
