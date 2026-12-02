#include <emmintrin.h>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <vector>
#include "prefix.inc"

using Row = std::array<char,32>;
template<bool Wide> __attribute__((noinline)) unsigned split(Row &dest,const Row &src) {
    std::memset(dest.data(),0,dest.size());
    unsigned i=0;
    if constexpr (Wide) i=copyMnemonicPrefix8(dest.data(),src.data());
    while (i<dest.size()-1 && src[i] && src[i]!=' ' && src[i]!='\t') {
        dest[i]=src[i]=='|'?' ':src[i];++i;
    }
    asm volatile(""::"m"(dest):"memory");
    return i;
}
template<bool Wide> uint64_t once(const std::vector<Row> &rows) {
    uint64_t v=0;
    Row line;
    for(const auto &src:rows) {
        unsigned count=split<Wide>(line,src);
        v+=count+(unsigned char)line[count?count-1:0];
    }
    return v;
}
int main(int argc,char **argv) {
    if(argc!=4) return 2;
    std::ifstream file(argv[1],std::ios::binary|std::ios::ate);
    auto bytes=file.tellg();if(bytes<=0||bytes%32!=0)return 3;
    std::vector<Row> rows(static_cast<size_t>(bytes)/32);
    file.seekg(0);file.read(reinterpret_cast<char*>(rows.data()),bytes);
    if(!file)return 4;
    if(std::strcmp(argv[2],"verify")==0) {
        uint64_t bins[9]={},substituted=0;
        for(const Row &src:rows) {
            Row left,right;
            if(split<false>(left,src)!=split<true>(right,src)||left!=right)return 5;
            unsigned n=0;
            while(n<8&&src[n]&&src[n]!=' '&&src[n]!='\t'&&src[n]!='|')++n;
            ++bins[n];substituted+=n<8&&src[n]=='|';
        }
        std::printf("%llu",(unsigned long long)substituted);
        for(auto x:bins)std::printf(" %llu",(unsigned long long)x);
        std::puts("");return 0;
    }
    bool wide=std::strcmp(argv[2],"vector")==0;
    unsigned reps=std::strtoul(argv[3],nullptr,10);if(!reps)return 6;
    uint64_t warm=wide?once<true>(rows):once<false>(rows),value=0;
    timespec t0,t1;auto start=std::chrono::steady_clock::now();clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t0);
    if(wide)for(unsigned n=0;n<reps;++n)value+=once<true>(rows);
    else for(unsigned n=0;n<reps;++n)value+=once<false>(rows);
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t1);
    auto wall=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-start).count();
    if(value!=warm*reps)return 7;
    std::printf("%lld %lld %llu\n", (long long)(t1.tv_sec-t0.tv_sec)*1000000000+t1.tv_nsec-t0.tv_nsec,(long long)wall,(unsigned long long)value);
}

