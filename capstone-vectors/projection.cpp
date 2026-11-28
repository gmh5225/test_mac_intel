#include <capstone/capstone.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <dlfcn.h>
#include <fstream>
#include <iterator>
#include <vector>

int main(int argc,char **argv) {
    if(argc!=5)return 1;
    void *lib=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);if(!lib)return 2;
    auto open=reinterpret_cast<decltype(&cs_open)>(dlsym(lib,"cs_open"));
    auto opt=reinterpret_cast<decltype(&cs_option)>(dlsym(lib,"cs_option"));
    auto next=reinterpret_cast<decltype(&cs_disasm_iter)>(dlsym(lib,"cs_disasm_iter"));
    auto alloc=reinterpret_cast<decltype(&cs_malloc)>(dlsym(lib,"cs_malloc"));
    auto release=reinterpret_cast<decltype(&cs_free)>(dlsym(lib,"cs_free"));
    auto close=reinterpret_cast<decltype(&cs_close)>(dlsym(lib,"cs_close"));
    auto count=reinterpret_cast<uint64_t(*)(bool)>(dlsym(lib,"count_vex2"));
    auto probe=reinterpret_cast<uint32_t(*)(cs_mode,const uint8_t*,size_t)>(dlsym(lib,"probe_scan_word"));
    if(!open||!opt||!next||!alloc||!release||!close||!count||!probe)return 3;
    std::ifstream file(argv[2],std::ios::binary),ext(argv[3]);std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(file)),{});
    if(bytes.empty()||!ext)return 4;
    cs_mode mode=std::atoi(argv[4])==32?CS_MODE_32:CS_MODE_64;csh h;
    if(open(CS_ARCH_X86,mode,&h)||opt(h,CS_OPT_TEXT,CS_OPT_OFF))return 5;
    cs_insn *record=alloc(h);if(!record)return 6;
    unsigned long long bins[4][5]={};size_t offset,left;uint64_t ip;
    while(ext>>offset>>left>>ip){
        if(offset>bytes.size()||left>bytes.size()-offset)return 7;
        const auto *p=bytes.data()+offset;
        while(left){
            const auto *before=p;const size_t available=left;
            const auto c=count(false),s=count(true);
            const bool ok=next(h,&p,&left,&ip,record);
            const auto calls=count(false)-c,hits=count(true)-s;
            if(calls>1||hits>calls)return 8;
            const uint32_t potential=probe(mode,before,available);
            if(potential && (!ok || potential!=((record->id<<8)|record->size)))return 9;
            if(hits&&!potential)return 10;
            const unsigned kind=*before==0xc4?1:*before==0xc5?2:*before==0x62?3:0;
            auto &row=bins[kind];
            ++row[0];row[1]+=ok;row[2]+=calls;row[3]+=hits;row[4]+=(potential!=0);
            if(!ok){++p;--left;++ip;}
        }
    }
    if(!ext.eof())return 11;
    release(record,1);if(close(&h))return 12;
    for(auto &row:bins)std::printf("%llu %llu %llu %llu %llu\n",row[0],row[1],row[2],row[3],row[4]);
}
