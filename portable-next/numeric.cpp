#include <capstone/capstone.h>
#include <dlfcn.h>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

struct Api {
    void *lib;
    decltype(&cs_open) open;
    decltype(&cs_close) close;
    decltype(&cs_option) option;
    decltype(&cs_disasm_iter) next;
    decltype(&cs_errno) error;
    Api(const char *path) : lib(dlopen(path, RTLD_NOW | RTLD_LOCAL)) {
        if (!lib) std::abort();
        open = reinterpret_cast<decltype(open)>(dlsym(lib,"cs_open"));
        close = reinterpret_cast<decltype(close)>(dlsym(lib,"cs_close"));
        option = reinterpret_cast<decltype(option)>(dlsym(lib,"cs_option"));
        next = reinterpret_cast<decltype(next)>(dlsym(lib,"cs_disasm_iter"));
        error = reinterpret_cast<decltype(error)>(dlsym(lib,"cs_errno"));
        if (!open || !close || !option || !next || !error) std::abort();
    }
};
int main(int argc,char **argv) {
    if(argc!=5) return 2;
    Api api[]={Api(argv[1]),Api(argv[2])};
    bool mips=std::string(argv[3])=="mips64el";
    if(!mips && std::string(argv[3])!="ppc64el") return 2;
    std::ifstream f(argv[4],std::ios::binary);
    std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(f),{}};
    if(bytes.empty()) return 2;
    uint64_t calls=0,good=0,invalid=0;
    for(unsigned opt=0;opt<12;++opt) {
        csh h[2]={};
        unsigned detail=opt%3==0?CS_OPT_OFF:opt%3==1?CS_OPT_ON:CS_OPT_ON|((opt&4)?CS_OPT_DETAIL_ALIAS:CS_OPT_DETAIL_REAL);
        for(unsigned k=0;k<2;++k) {
            if(api[k].open(mips?CS_ARCH_MIPS:CS_ARCH_PPC,mips?CS_MODE_MIPS64R2:CS_MODE_64,h+k))return 3;
            if(api[k].option(h[k],CS_OPT_DETAIL,detail)||api[k].option(h[k],CS_OPT_TEXT,(opt&1)?CS_OPT_OFF:CS_OPT_ON))return 4;
        }
        auto syntax=(opt&2)?CS_OPT_SYNTAX_NOREGNAME:CS_OPT_SYNTAX_DEFAULT;
        if(api[0].option(h[0],CS_OPT_SYNTAX,syntax)!=api[1].option(h[1],CS_OPT_SYNTAX,syntax))return 5;
        for(unsigned poison: {0u,0x5au}) {
            cs_detail d[2];cs_insn ins[2];
            std::memset(d,poison,sizeof(d));std::memset(ins,poison,sizeof(ins));
            for(auto &record: ins) record.is_alias=record.usesAliasDetails=record.illegal=false;
            const uint8_t *cur[]={bytes.data(),bytes.data()};
            size_t n[]={bytes.size(),bytes.size()};uint64_t pc[]={0x100000,0x100000};
            while(n[0]) {
                bool ok[2];
                for(unsigned k=0;k<2;++k) {
                    ins[k].detail=(detail || poison)?d+k:nullptr;
                    ok[k]=api[k].next(h[k],cur+k,n+k,pc+k,ins+k);
                    if(ins[k].detail!=((detail || poison)?d+k:nullptr))return 6;
                    ins[k].detail=nullptr;
                }
                if(ok[0]!=ok[1] || n[0]!=n[1] || cur[0]!=cur[1] || pc[0]!=pc[1] || api[0].error(h[0])!=api[1].error(h[1]) || std::memcmp(ins,ins+1,sizeof(cs_insn)) || std::memcmp(d,d+1,sizeof(cs_detail))) {
                    std::fprintf(stderr,"option %u at %zu\n",opt,bytes.size()-n[0]);return 7;
                }
                ++calls;
                if(ok[0]) ++good;
                else {
                    ++invalid;
                    size_t skip=std::min(n[0],size_t(4));
                    for(unsigned k=0;k<2;++k){cur[k]+=skip;pc[k]+=skip;n[k]-=skip;}
                }
            }
        }
        for(unsigned k=0;k<2;++k) if(api[k].close(h+k))return 8;
    }
    std::printf("%llu %llu %llu\n",(unsigned long long)calls,(unsigned long long)good,(unsigned long long)invalid);
}

