#include <capstone/capstone.h>
#include "arch/X86/X86ScanAdapter.h"
#include <cinttypes>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <vector>

extern "C" { uint64_t sib_counts[2][3][4] = {}; uint64_t full_entries = 0; }

int main(int argc, char **argv)
{
    if (argc != 6) return 2;
    std::ifstream file(argv[1], std::ios::binary), ranges(argv[2]);
    std::vector<uint8_t> data{std::istreambuf_iterator<char>(file), {}};
    const int bits = std::atoi(argv[3]), route = std::atoi(argv[4]), detail = std::atoi(argv[5]);
    csh handle;
    if (!ranges || data.empty() || cs_open(CS_ARCH_X86, bits==64?CS_MODE_64:bits==32?CS_MODE_32:CS_MODE_16, &handle)) return 2;
    if (detail && cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON)) return 2;
    if (route==2 && cs_option(handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT)) return 2;
    auto next = route==1?X86_disasmIterText:cs_disasm_iter;
    uint64_t count=0, invalid=0, x=1469598103934665603ULL;
    auto mix=[&](const void *p, size_t n){ auto b=static_cast<const uint8_t*>(p);for(size_t i=0;i<n;++i)x=(x^b[i])*1099511628211ULL; };
    uint64_t off,n,ip;
    while(ranges>>off>>n>>ip) {
        if(off>data.size() || n>data.size()-off) return 2;
        const uint8_t *cur=data.data()+off;
        size_t left=n;
        while(left) {
            const auto *start=cur;size_t avail=left;uint64_t before=ip;
            cs_detail d{};cs_insn ins{};if(detail)ins.detail=&d;
            if(!next(handle,&cur,&left,&ip,&ins)) {
                if(start!=cur || avail!=left || before!=ip)return 3;
                ++cur;--left;++ip;++invalid;
            } else {
                if(!ins.size || cur!=start+ins.size || left+ins.size!=avail || ip!=before+ins.size || ins.detail!=(detail?&d:nullptr))return 3;
                ins.detail=nullptr;mix(&ins,sizeof(ins));if(detail)mix(&d,sizeof(d));++count;
            }
        }
    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64,count,invalid,x,full_entries);
    for(auto &mode:sib_counts)for(auto &mod:mode)for(auto v:mod)std::printf(" %" PRIu64,v);
    std::puts("");cs_close(&handle);
}
