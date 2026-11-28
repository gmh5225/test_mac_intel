#include <capstone/capstone.h>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <dlfcn.h>
#include <fstream>
#include <iterator>
#include <vector>

int main(int argc, char **argv)
{
    if (argc != 5) return 2;
    void *lib=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);
    if (!lib) return 3;
    auto open=(decltype(&cs_open))dlsym(lib,"cs_open");
    auto close=(decltype(&cs_close))dlsym(lib,"cs_close");
    auto opt=(decltype(&cs_option))dlsym(lib,"cs_option");
    auto alloc=(decltype(&cs_malloc))dlsym(lib,"cs_malloc");
    auto release=(decltype(&cs_free))dlsym(lib,"cs_free");
    auto next=(decltype(&cs_disasm_iter))dlsym(lib,"measure_fixed_iterator");
    auto counters=(const uint64_t *(*)())dlsym(lib,"measure_address_counters");
    if (!open || !close || !opt || !alloc || !release || !next || !counters) return 4;
    std::ifstream binary(argv[2],std::ios::binary),ranges(argv[3]);
    if (!binary || !ranges) return 5;
    std::vector<uint8_t> data((std::istreambuf_iterator<char>(binary)),{});
    csh h{};
    if (open(CS_ARCH_X86,CS_MODE_32,&h) || opt(h,CS_OPT_DETAIL,std::atoi(argv[4])?CS_OPT_ON:CS_OPT_OFF)) return 6;
    cs_insn *insn=alloc(h);if(!insn)return 7;
    size_t off,size,good=0,miss=0;uint64_t va;
    while(ranges>>off>>size>>va) {
        if(off>data.size() || size>data.size()-off)return 8;
        const uint8_t *p=data.data()+off;
        while(size) {
            if(next(h,&p,&size,&va,insn))++good;
            else {++p;--size;++va;++miss;}
        }
    }
    if(!ranges.eof())return 9;
    std::printf("%zu %zu",good,miss);
    for(unsigned i=0;i<6;++i)std::printf(" %llu",(unsigned long long)counters()[i]);
    std::puts("");
    release(insn,1);return close(&h)!=CS_ERR_OK;
}

