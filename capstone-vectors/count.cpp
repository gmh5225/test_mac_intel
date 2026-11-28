#include <capstone/capstone.h>
#include "arch/X86/X86ScanAdapter.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <vector>

extern "C" { unsigned long long misses_by_prefix[256] = {}; }

int main(int argc,char **argv) {
    if(argc!=4)return 1;
    csh h;
    if(cs_open(CS_ARCH_X86,std::atoi(argv[1])==32?CS_MODE_32:CS_MODE_64,&h) || cs_option(h,CS_OPT_DETAIL,CS_OPT_ON))return 2;
    std::ifstream data(argv[2],std::ios::binary),spans(argv[3]);if(!data||!spans)return 3;
    std::vector<uint8_t> code{std::istreambuf_iterator<char>(data),{}};
    uint64_t accepted=0,rejected=0,hits=0; size_t off,left; uint64_t addr;
    while(spans>>off>>left>>addr) {
        if(off>code.size()||left>code.size()-off)return 4;
        const uint8_t *p=code.data()+off;
        cs_insn rec{}; cs_detail detail{};rec.detail=&detail;
        while(left) {
            
            bool ok=X86_disasmIterText(h,&p,&left,&addr,&rec);
            if(rec.detail!=&detail)return 5;
            if(ok) { ++accepted;  }
            else { ++p;--left;++addr;++rejected; }
        }
    }
    if(!spans.eof()||!accepted)return 6;
    std::printf("%llu %llu",(unsigned long long)accepted,(unsigned long long)rejected);
    for(auto v:misses_by_prefix)std::printf(" %llu",v);
    std::putchar('\n');
    cs_close(&h);
}
