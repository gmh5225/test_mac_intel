
#include <capstone/capstone.h>
static unsigned entries;
extern bool __real_X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);
bool __wrap_X86_disasmIterText(csh ud, const uint8_t **code, size_t *size, uint64_t *address, cs_insn *insn)
{
    ++entries;
    return __real_X86_disasmIterText(ud, code, size, address, insn);
}
int public_reader_handoffs(void)
{
    const cs_mode modes[] = {CS_MODE_16,CS_MODE_32,CS_MODE_64,CS_MODE_32|CS_MODE_X86_AMD};
    for(unsigned i=0;i<4;++i){
        csh handle;
        if(cs_open(CS_ARCH_X86,modes[i],&handle))return -1;
        for(unsigned text=0;text<2;++text)for(unsigned detail=0;detail<2;++detail){
            if(cs_option(handle,CS_OPT_TEXT,text?CS_OPT_ON:CS_OPT_OFF)||
               cs_option(handle,CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF))return -2;
            uint8_t code=0x90;const uint8_t *p=&code;size_t size=1;uint64_t ip=13;
            cs_insn *insn=cs_malloc(handle);unsigned before=entries;
            if(!insn||!cs_disasm_iter(handle,&p,&size,&ip,insn)||size||ip!=14)return -3;
            cs_free(insn,1);
#ifdef PUBLIC_HANDOFF
            unsigned wanted=text&&(i==1||i==2);
#else
            unsigned wanted=0;
#endif
            if(entries-before!=wanted)return -4;
        }
        if(cs_close(&handle))return -5;
    }
    return entries;
}
