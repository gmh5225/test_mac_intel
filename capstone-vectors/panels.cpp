#include <capstone/capstone.h>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>

int main(int argc, char **argv) {
    if (argc != 6) return 1;
    std::ifstream binary(argv[1],std::ios::binary), extents(argv[2]);
    std::ofstream selected(argv[3]), other(argv[4]);
    if (!binary||!extents||!selected||!other) return 2;
    std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(binary),{}};
    std::ifstream opcodes(argv[5]);
    bool empty_op[256]={}; unsigned op,rows=0;
    while(opcodes>>op){if(op>255||empty_op[op])return 3;empty_op[op]=true;++rows;}
    if(!opcodes.eof()||rows!=21)return 4;
    csh h; if(cs_open(CS_ARCH_X86,CS_MODE_32,&h)!=CS_ERR_OK||
               cs_option(h,CS_OPT_DETAIL,CS_OPT_ON)!=CS_ERR_OK)return 5;
    auto *insn=cs_malloc(h); if(!insn)return 6;
    size_t offset,size;uint64_t ip;
    uint64_t counts[2]={},runs[2]={},rejected=0;
    while(extents>>offset>>size>>ip) {
        if(offset>bytes.size()||size>bytes.size()-offset)return 7;
        auto *p=static_cast<const uint8_t *>(bytes.data()+offset);
        size_t left=size,begin=offset,n=0;uint64_t start=ip;bool group=false;
        auto flush=[&] {
            if(!n)return;
            auto &out=group?selected:other;
            out<<begin<<' '<<n<<' '<<start<<'\n';++runs[group];
        };
        while(left) {
            const auto *orig=p; uint64_t address=ip;
            bool ok=cs_disasm_iter(h,&p,&left,&ip,insn);
            if(!ok){++p;--left;++ip;++rejected;}
            bool hit=ok&&insn->size==1&&empty_op[*orig]&&
                     insn->op_str[0]==0&&insn->detail->x86.op_count==0;
            if(!n||group!=hit){flush();begin=orig-bytes.data();start=address;n=0;group=hit;}
            n+=p-orig;++counts[hit];
        }
        flush();
    }
    cs_free(insn,1);cs_close(&h);
    if(!extents.eof()||!selected||!other)return 8;
    std::printf("%llu %llu %llu %llu %llu\n",(unsigned long long)counts[0],
                (unsigned long long)counts[1],(unsigned long long)runs[0],
                (unsigned long long)runs[1],(unsigned long long)rejected);
}

