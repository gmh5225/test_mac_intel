#include <capstone/capstone.h>
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <vector>
static FILE *out;
static uint64_t samples, decoded;
extern "C" void capture_mnemonic(const char *source, size_t length) {
    std::array<char,32> bytes{};
    std::memcpy(bytes.data(),source,std::min(length+1,bytes.size()));
    if (std::fwrite(bytes.data(),1,bytes.size(),out)!=bytes.size()) std::abort();
    ++samples;
}
int main(int argc,char **argv) {
    if (argc!=6) return 2;
    std::ifstream in(argv[1],std::ios::binary), ranges(argv[2]);
    if (!in||!ranges) return 3;
    std::vector<uint8_t> binary((std::istreambuf_iterator<char>(in)),{});
    csh handle=0;
    if (cs_open(CS_ARCH_X86,std::atoi(argv[3])==32 ? CS_MODE_32 : CS_MODE_64,&handle)!=CS_ERR_OK) return 4;
    if (cs_option(handle,CS_OPT_DETAIL,std::atoi(argv[4])==2 ? CS_OPT_ON : CS_OPT_OFF)!=CS_ERR_OK) return 5;
    out=std::fopen(argv[5],"wb"); if (!out) return 6;
    cs_insn *insn=cs_malloc(handle);if (!insn) return 7;
    size_t off,n;uint64_t ip;
    while (ranges>>off>>n>>ip) {
        if (off>binary.size()||n>binary.size()-off) return 8;
        const uint8_t *p=binary.data()+off;
        while (n) {
            if (cs_disasm_iter(handle,&p,&n,&ip,insn)) ++decoded;
            else { ++p; --n; ++ip; }
        }
    }
    cs_free(insn,1);cs_close(&handle);
    if (std::fclose(out)) return 9;
    std::printf("%llu %llu\n",(unsigned long long)decoded,(unsigned long long)samples);
}

