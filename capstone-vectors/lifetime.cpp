#include <capstone/capstone.h>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

extern "C" bool X86_disasmIterText(csh,const uint8_t **,size_t *,uint64_t *,cs_insn *);
struct Extent { size_t offset, size; uint64_t ip; };
int main(int argc,char **argv)
{
    if (argc!=6) return 2;
    const size_t chunk=std::stoul(argv[1]);
    const unsigned bits=std::stoul(argv[2]);
    const size_t repeats=std::stoul(argv[3]);
    std::ifstream input(argv[4],std::ios::binary), table(argv[5]);
    std::vector<char> bytes{std::istreambuf_iterator<char>(input),{}};
    std::vector<Extent> spans;
    Extent span{};
    while(table>>span.offset>>span.size>>span.ip) {
        if(span.offset>bytes.size() || span.size>bytes.size()-span.offset) return 3;
        spans.push_back(span);
    }
    if(!table.eof() || spans.empty() || !chunk || !repeats) return 4;
    csh h=0;
    if(cs_open(CS_ARCH_X86,bits==32?CS_MODE_32:CS_MODE_64,&h) || cs_option(h,CS_OPT_DETAIL,CS_OPT_ON)) return 5;
    uint64_t accepted=0,bad=0,value=0,allocated=0;
    const auto wall=std::chrono::steady_clock::now();const auto cpu=std::clock();
    cs_insn *op=nullptr;
    size_t remaining=0;
    for(size_t rep=0;rep<repeats;++rep) {
        for(auto range:spans) {
            const auto *p=reinterpret_cast<const uint8_t *>(bytes.data()+range.offset);
            size_t count=range.size;uint64_t ip=range.ip;
            while(count) {
                if(!remaining) {
                    if(op) cs_free(op,1);
                    op=cs_malloc(h);
                    if(!op || !op->detail) return 6;
                    remaining=chunk;++allocated;
                }
                --remaining;
                if (X86_disasmIterText(h,&p,&count,&ip,op)) {
                    ++accepted;
                    value=value*1099511628211ULL+op->id+op->size+op->detail->x86.op_count;
                } else { ++bad;++p;--count;++ip; }
            }
        }
    }
    if(op) cs_free(op,1);
    auto cpu_ns=(uint64_t)(std::clock()-cpu)*1000000000/CLOCKS_PER_SEC;
    auto wall_ns=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-wall).count();
    if(cs_close(&h)) return 7;
    std::printf("%llu %llu %llu %llu %llu %llu\n",(unsigned long long)cpu_ns,(unsigned long long)wall_ns,
        (unsigned long long)accepted,(unsigned long long)bad,(unsigned long long)value,(unsigned long long)allocated);
}
