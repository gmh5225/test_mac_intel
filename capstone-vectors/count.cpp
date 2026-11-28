#include <capstone/capstone.h>
#include "arch/X86/X86ScanAdapter.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <vector>

extern "C" { unsigned long long operand_dispatch_hits = 0; }

int main(int argc,char **argv) {
    if(argc!=4)return 1;
    csh h;
    if(cs_open(CS_ARCH_X86,std::atoi(argv[1])==32?CS_MODE_32:CS_MODE_64,&h) || cs_option(h,CS_OPT_DETAIL,CS_OPT_ON))return 2;
    std::ifstream data(argv[2],std::ios::binary),spans(argv[3]);if(!data||!spans)return 3;
    std::vector<uint8_t> code{std::istreambuf_iterator<char>(data),{}};
    uint64_t accepted=0,rejected=0,hits=0,possible=0,mask_memory=0,mask_sib=0,base_only_sib=0; size_t off,left; uint64_t addr;
    while(spans>>off>>left>>addr) {
        if(off>code.size()||left>code.size()-off)return 4;
        const uint8_t *p=code.data()+off;
        cs_insn rec{}; cs_detail detail{};rec.detail=&detail;
        while(left) {
            auto prev=operand_dispatch_hits;
            bool ok=X86_disasmIterText(h,&p,&left,&addr,&rec);
            if(operand_dispatch_hits-prev>1 || rec.detail!=&detail)return 5;
            if(ok) {
                ++accepted;
                bool mask=rec.id==X86_INS_KMOVW || rec.id==X86_INS_KMOVB || rec.id==X86_INS_KMOVD || rec.id==X86_INS_KMOVQ;
                bool move=rec.id==X86_INS_VMOVSS || rec.id==X86_INS_VMOVSD || rec.id==X86_INS_VMOVD;
                bool selected=std::atoi(argv[1])==64 && (mask||move) && detail.x86.op_count==2 &&
                    (detail.x86.operands[0].type==X86_OP_MEM || detail.x86.operands[1].type==X86_OP_MEM) &&
                    (rec.bytes[0]==0xc4 || rec.bytes[0]==0xc5);
                if(!selected && operand_dispatch_hits!=prev)return 7;
                if(selected && (rec.id==X86_INS_KMOVW || rec.id==X86_INS_KMOVB) && rec.bytes[0]==0xc5) {
                    ++mask_memory;
                    if((detail.x86.modrm&7)==4) {
                        ++mask_sib;
                        const auto &mem=detail.x86.operands[detail.x86.operands[0].type==X86_OP_MEM?0:1].mem;
                        if(!mem.index)++base_only_sib;
                    }
                }
                possible+=selected;hits+=operand_dispatch_hits-prev;
            }
            else { ++p;--left;++addr;++rejected; }
        }
    }
    if(!spans.eof()||!accepted)return 6;
    std::printf("%llu %llu %llu %llu %llu %llu %llu\n",(unsigned long long)accepted,(unsigned long long)rejected,(unsigned long long)hits,(unsigned long long)possible,(unsigned long long)mask_memory,(unsigned long long)mask_sib,(unsigned long long)base_only_sib);
    cs_close(&h);
}
