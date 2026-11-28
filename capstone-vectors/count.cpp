#include <capstone/capstone.h>
#include "arch/X86/X86ScanAdapter.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <vector>

extern "C" { unsigned long long operand_dispatch_hits = 0; }

static bool selected(uint8_t opcode) {
    switch (opcode) {
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 74:
    case 75:
    case 76:
    case 77:
    case 78:
    case 79:
    case 80:
    case 81:
    case 82:
    case 83:
    case 84:
    case 85:
    case 86:
    case 87:
    case 88:
    case 89:
    case 90:
    case 91:
    case 92:
    case 93:
    case 94:
    case 95:
    case 144:
    case 145:
    case 146:
    case 147:
    case 148:
    case 149:
    case 150:
    case 151:
    case 152:
    case 153:
    case 156:
    case 157:
    case 158:
    case 159:
    case 195:
    case 201:
    case 203:
    case 204:
    case 207:
    case 215:
    case 236:
    case 237:
    case 238:
    case 239:
    case 244:
    case 245:
    case 248:
    case 249:
    case 250:
    case 251:
    case 252:
    case 253:
        return true;
    default: return false;
    }
}
int main(int argc,char **argv) {
    if(argc!=4)return 1;
    csh h;
    if(cs_open(CS_ARCH_X86,std::atoi(argv[1])==32?CS_MODE_32:CS_MODE_64,&h) || cs_option(h,CS_OPT_DETAIL,CS_OPT_ON))return 2;
    std::ifstream data(argv[2],std::ios::binary),spans(argv[3]);if(!data||!spans)return 3;
    std::vector<uint8_t> code{std::istreambuf_iterator<char>(data),{}};
    uint64_t accepted=0,rejected=0,hits=0, expected=0; size_t off,left; uint64_t addr;
    while(spans>>off>>left>>addr) {
        if(off>code.size()||left>code.size()-off)return 4;
        const uint8_t *p=code.data()+off;
        cs_insn rec{}; cs_detail detail{};rec.detail=&detail;
        while(left) {
            auto prev=operand_dispatch_hits;
            bool ok=X86_disasmIterText(h,&p,&left,&addr,&rec);
            if(operand_dispatch_hits-prev>1 || rec.detail!=&detail)return 5;
            if(ok) { ++accepted;
                if(std::atoi(argv[1])==32 && rec.size==1 && selected(rec.bytes[0])) ++expected; hits+=operand_dispatch_hits-prev; }
            else { ++p;--left;++addr;++rejected; }
        }
    }
    if(!spans.eof()||!accepted)return 6;
    std::printf("%llu %llu %llu %llu\n",(unsigned long long)accepted,(unsigned long long)rejected,(unsigned long long)hits,(unsigned long long)expected);
    cs_close(&h);
}
