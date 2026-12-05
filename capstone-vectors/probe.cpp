#include <capstone/capstone.h>
#include <cinttypes>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
extern "C" uint64_t cs_profile_generic_count(void);
extern "C" bool X86_disasmIter32(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);
int main(int argc,char **argv)
{
    if(argc!=6)return 1;
    std::ifstream f(argv[1],std::ios::binary), index(argv[2]);
    std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(f)),{});
    csh h;
    if(bytes.empty() || !index || cs_open(CS_ARCH_X86,CS_MODE_32,&h)!=CS_ERR_OK)return 2;
    bool att=std::string(argv[3])=="att",fixed=std::string(argv[4])=="private";
    unsigned detail=std::strtoul(argv[5],nullptr,10);
    if(cs_option(h,CS_OPT_SYNTAX,att?CS_OPT_SYNTAX_ATT:CS_OPT_SYNTAX_INTEL)!=CS_ERR_OK ||
       cs_option(h,CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF)!=CS_ERR_OK)return 3;
    auto *insn=cs_malloc(h);
    if(!insn)return 4;
    size_t off,n;uint64_t ip;unsigned symbol=0;
    while(index>>off>>n>>ip){
        if(off>bytes.size() || n>bytes.size()-off)return 5;
        const uint8_t *cursor=bytes.data()+off;size_t left=n;
        while(left){
            const uint8_t *start=cursor;const uint64_t before=cs_profile_generic_count();
            if(!(fixed?X86_disasmIter32:cs_disasm_iter)(h,&cursor,&left,&ip,insn))return 6;
            const uint64_t calls=cs_profile_generic_count()-before;
            if(!insn->size||cursor!=start+insn->size||calls>1)return 7;
            std::printf("%u\t%zu\t%u\t%u\t%" PRIu64 "\t%s\n",symbol,
                       (size_t)(start-bytes.data()),(unsigned)insn->size,insn->id,calls,insn->mnemonic);
        }
        ++symbol;
    }
    cs_free(insn,1);cs_close(&h);
    return !symbol;
}

