#include "arch/X86/X86ScanAdapter.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <vector>
extern "C" unsigned long long observed_width, observed_pairs;
int main(int argc,char **argv) {
    if(argc!=4) return 1;
    unsigned bits=std::strtoul(argv[1],nullptr,10);
    std::ifstream image(argv[2],std::ios::binary),spans(argv[3]);
    const std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(image),{}};
    if(bytes.empty()||!spans)return 2;
    unsigned long long width[4]{},pairs[4]{},good[4]{},bad[4]{};
    for (unsigned i=0;i<4;++i) {
        csh h;
        if(cs_open(CS_ARCH_X86,bits==32?CS_MODE_32:CS_MODE_64,&h) ||
           cs_option(h,CS_OPT_DETAIL,(i&2)?CS_OPT_ON:CS_OPT_OFF))return 3;
        auto *record=cs_malloc(h);
        if(!record)return 4;
        spans.clear();spans.seekg(0);size_t off,len;uint64_t ip;
        while(spans>>off>>len>>ip) {
            if(!len||off>bytes.size()||len>bytes.size()-off)return 5;
            auto *p=bytes.data()+off;
            while(len) {
                const auto bw=observed_width, bp=observed_pairs;
                if((i&1?X86_disasmIterText:cs_disasm_iter)(h,&p,&len,&ip,record)) {
                    if(observed_width-bw>1 || observed_pairs-bp>1)return 6;
                    width[i]+=observed_width-bw;pairs[i]+=observed_pairs-bp;++good[i];
                } else {++p;--len;++ip;++bad[i];}
            }
        }
        if(!spans.eof()||good[i]!=good[0]||bad[i]!=bad[0])return 7;
        cs_free(record,1);cs_close(&h);
    }
    std::printf("%llu %llu",good[0],bad[0]);
    for (auto v:width) std::printf(" %llu",v);
    for (auto v:pairs) std::printf(" %llu",v);
    std::puts("");
}
