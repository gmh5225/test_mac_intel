#include <capstone/capstone.h>

#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>

struct cs_struct;
extern "C" bool __real_X86_writeAttPackedMemory32(cs_struct *,const uint8_t *,size_t,cs_insn *,uint16_t *);
static uint64_t calls, hits, absolute, base_only, stack;
extern "C" bool __wrap_X86_writeAttPackedMemory32(cs_struct *handle,const uint8_t *code,size_t size,cs_insn *insn,uint16_t *length) {
    ++calls;
    if (!__real_X86_writeAttPackedMemory32(handle,code,size,insn,length)) return false;
    ++hits;
    unsigned mr = code[3];
    if ((mr & 0xc7) == 5) ++absolute;
    else if ((mr & 7) == 4) ++stack;
    else ++base_only;
    return true;
}
int main(int argc,char **argv) {
    if (argc!=4) return 2;
    std::ifstream f(argv[1],std::ios::binary),idx(argv[2]);
    std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(f),{}};
    csh h=0;
    if (cs_open(CS_ARCH_X86,CS_MODE_32,&h)!=CS_ERR_OK ||
        cs_option(h,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT)!=CS_ERR_OK ||
        cs_option(h,CS_OPT_DETAIL,argv[3][0]=='1'?CS_OPT_ON:CS_OPT_OFF)!=CS_ERR_OK) return 3;
    auto *insn=cs_malloc(h);
    if (!insn) return 3;
    size_t from,n,count=0;uint64_t ip;
    while (idx>>from>>n>>ip) {
        if (from>bytes.size() || n>bytes.size()-from) return 4;
        const auto *cursor=bytes.data()+from;
        while (n) {
            if (!cs_disasm_iter(h,&cursor,&n,&ip,insn)) return 4;
            ++count;
        }
    }
    if (!idx.eof()) return 5;
    std::printf("%zu %llu %llu %llu %llu %llu\n",count,(unsigned long long)calls,(unsigned long long)hits,
                (unsigned long long)absolute,(unsigned long long)base_only,(unsigned long long)stack);
    cs_free(insn,1);cs_close(&h);
}
