#include <capstone/capstone.h>
#include "arch/X86/X86ScanAdapter.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <string>
#include <vector>

extern "C" bool observed_plain(csh,bool,const uint8_t *,size_t,cs_insn *,uint16_t *);
int main(int argc, char **argv) {
    if (argc!=4) return 1;
    std::ifstream bin(argv[1],std::ios::binary), spans(argv[2]);
    std::vector<uint8_t> data{std::istreambuf_iterator<char>(bin),{}};
    csh h=0;
    if (data.empty() || !spans || cs_open(CS_ARCH_X86,std::stoi(argv[3])==64?CS_MODE_64:CS_MODE_32,&h) ||
        cs_option(h,CS_OPT_DETAIL,CS_OPT_ON)) return 2;
    bool wide=std::stoi(argv[3])==64;
    cs_insn *out=cs_malloc(h);
    if (!out) return 3;
    uint64_t ok=0, reject=0, coverage=0, tests=0, comparisons=0, duplicates=0, matched=0, fallback=0, hash=0;
    std::map<std::string,uint64_t> shapes;
    size_t begin,length; uint64_t ip;
    while (spans>>begin>>length>>ip) {
        if (!length || begin>data.size() || length>data.size()-begin) return 4;
        const auto *p=data.data()+begin; size_t remaining=length; coverage+=length;
        while (remaining) {
            const auto *start=p;size_t available=remaining;
            if (!X86_disasmIterText(h,&p,&remaining,&ip,out)) {++p;--remaining;++ip;++reject;continue;}
            ++ok;hash=hash*131+out->address+out->id+out->size;
            if (out->id!=X86_INS_MOV && out->id!=X86_INS_SUB)continue;
            cs_insn scratch{};cs_detail temp{};scratch.detail=&temp;scratch.address=out->address;uint16_t size=0;
            if(observed_plain(h,wide,start,available,&scratch,&size)){
                if(scratch.id!=out->id || size!=out->size || std::strcmp(out->mnemonic,scratch.mnemonic) ||
                   std::strcmp(out->op_str,scratch.op_str) || memcmp(out->bytes,scratch.bytes,size) ||
                   memcmp(out->detail,&temp,offsetof(cs_detail,x86)+sizeof(cs_x86)))return 6;
                ++matched;
            }
        }
    }
    std::cout<<ok<<' '<<reject<<' '<<coverage<<' '<<hash<<' '<<tests<<' '<<comparisons<<' '<<duplicates<<' '<<matched<<' '<<fallback<<'\n';
    for (const auto &[key,count]:shapes) std::cout<<key<<' '<<count<<'\n';
    cs_free(out,1);cs_close(&h);
}
