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

int main(int argc, char **argv) {
    if (argc!=4) return 1;
    std::ifstream bin(argv[1],std::ios::binary), spans(argv[2]);
    std::vector<uint8_t> data{std::istreambuf_iterator<char>(bin),{}};
    csh h=0;
    if (data.empty() || !spans || cs_open(CS_ARCH_X86,std::stoi(argv[3])==64?CS_MODE_64:CS_MODE_32,&h) ||
        cs_option(h,CS_OPT_DETAIL,CS_OPT_ON)) return 2;
    cs_insn *out=cs_malloc(h);
    if (!out) return 3;
    uint64_t ok=0, reject=0, coverage=0, tests=0, comparisons=0, duplicates=0, matched=0, fallback=0, hash=0;
    std::map<std::string,uint64_t> shapes;
    size_t begin,length; uint64_t ip;
    while (spans>>begin>>length>>ip) {
        if (!length || begin>data.size() || length>data.size()-begin) return 4;
        const auto *p=data.data()+begin; size_t remaining=length; coverage+=length;
        while (remaining) {
            if (!X86_disasmIterText(h,&p,&remaining,&ip,out)) {++p;--remaining;++ip;++reject;continue;}
            ++ok;hash=hash*131+out->address+out->id+out->size;
            auto &d=*out->detail; auto &x=d.x86;
            std::string shape=std::to_string(d.regs_read_count)+","+std::to_string(d.regs_write_count)+"/";
            std::vector<uint16_t> rr(d.regs_read,d.regs_read+d.regs_read_count),ww(d.regs_write,d.regs_write+d.regs_write_count);
            auto append=[&](auto &dst,auto reg) {
                ++tests;
                for (auto r:dst) {++comparisons;if(r==reg) {++duplicates;return;}}
                dst.push_back(reg);
            };
            for (unsigned i=0;i<x.op_count;++i) {
                const auto &op=x.operands[i];
                if (op.type==X86_OP_REG) {
                    shape+='R';shape+=char('0'+(op.access&3));
                    if (op.access&CS_AC_READ) append(rr,op.reg);
                    if (op.access&CS_AC_WRITE) append(ww,op.reg);
                } else if (op.type==X86_OP_MEM) {
                    shape+='M';shape+=char('0'+(op.access&3));
                    if (op.mem.segment) rr.push_back(op.mem.segment);
                    if (op.mem.base) append(rr,op.mem.base);
                    if (op.mem.index) append(rr,op.mem.index);
                } else shape+=op.type==X86_OP_IMM?'I':'?';
            }
            ++shapes[shape];
            cs_regs r,w;uint8_t nr=255,nw=255;
            std::memset(r,0xa5,sizeof r);std::memset(w,0x5a,sizeof w);
            if (cs_regs_access(h,out,r,&nr,w,&nw) || nr!=rr.size() || nw!=ww.size() ||
                !std::equal(rr.begin(),rr.end(),r) || !std::equal(ww.begin(),ww.end(),w)) return 5;
            for(size_t i=nr;i<sizeof(r)/sizeof(*r);++i) if(r[i]!=0xa5a5)return 6;
            for(size_t i=nw;i<sizeof(w)/sizeof(*w);++i) if(w[i]!=0x5a5a)return 7;
            // Check the exact two-register result including duplicate reads.
            if (x.op_count==2 && !d.regs_read_count && !d.regs_write_count &&
                x.operands[0].type==X86_OP_REG && x.operands[1].type==X86_OP_REG &&
                (x.operands[0].access&CS_AC_WRITE) && (x.operands[1].access&3)==CS_AC_READ) {
                ++matched;
                const auto &a=x.operands[0],&b=x.operands[1];
                bool read_first=a.access&CS_AC_READ;
                if (nw!=1 || w[0]!=a.reg || r[0]!=(read_first?a.reg:b.reg) ||
                    nr!=1+(read_first && a.reg!=b.reg) || (nr==2 && r[1]!=b.reg))return 8;
            } else ++fallback;
        }
    }
    std::cout<<ok<<' '<<reject<<' '<<coverage<<' '<<hash<<' '<<tests<<' '<<comparisons<<' '<<duplicates<<' '<<matched<<' '<<fallback<<'\n';
    for (const auto &[key,count]:shapes) std::cout<<key<<' '<<count<<'\n';
    cs_free(out,1);cs_close(&h);
}
