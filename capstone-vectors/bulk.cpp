#include <capstone/capstone.h>
#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iostream>
#include <iterator>
#include <limits>
#include <string>
#include <vector>

struct Span { size_t offset, length; uint64_t address; int expected; };
static constexpr std::array<int, 9> lengths{31,32,33,82,83,84,163,164,165};
static size_t ceiling = std::numeric_limits<size_t>::max(), requests;
static bool recording;
static void *resize_array(void *p, size_t bytes) {
    if (recording) {
        ++requests;
        if (bytes > ceiling) return nullptr;
    }
    return std::realloc(p, bytes);
}
static void require(bool ok) { if (!ok) { std::cerr << "bulk contract failed\n"; std::exit(9); } }
static csh open_handle(const std::string &target, bool detail) {
    cs_arch arch; cs_mode mode;
    if (target=="32" || target=="64") { arch=CS_ARCH_X86; mode=target=="32" ? CS_MODE_32 : CS_MODE_64; }
    else if (target=="arm64") { arch=CS_ARCH_AARCH64; mode=CS_MODE_LITTLE_ENDIAN; }
    else if (target=="arm") { arch=CS_ARCH_ARM; mode=CS_MODE_ARM; }
    else if (target=="mips64el") { arch=CS_ARCH_MIPS; mode=CS_MODE_MIPS64R2; }
    else if (target=="ppc64el") { arch=CS_ARCH_PPC; mode=CS_MODE_64; }
    else { require(target=="riscv64"); arch=CS_ARCH_RISCV; mode=cs_mode(CS_MODE_RISCV64|CS_MODE_RISCV_A|CS_MODE_RISCV_C); }
    csh h; require(cs_open(arch,mode,&h)==CS_ERR_OK);
    require(cs_option(h,CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF)==CS_ERR_OK); return h;
}
static void plan(csh h, const std::string &target, const std::vector<uint8_t> &bytes, const std::vector<Span> &spans) {
    cs_insn *rec=cs_malloc(h); require(rec);
    const size_t stride=target=="32" || target=="64" ? 1 : target=="riscv64" ? 2 : 4;
    std::array<unsigned,lengths.size()> made{};
    for (auto s:spans) {
        const uint8_t *p=bytes.data()+s.offset;
        uint64_t ip=s.address;
        size_t remaining=s.length;
        std::vector<size_t> start;
        while (remaining) {
            const size_t idx=p-bytes.data();
            if (!cs_disasm_iter(h,&p,&remaining,&ip,rec)) {
                const size_t drop=std::min(stride,remaining); p+=drop; remaining-=drop; ip+=drop;
                start.clear(); continue;
            }
            start.push_back(idx);
            for (size_t i=0;i<lengths.size();++i) {
                const size_t n=lengths[i];
                if (made[i]>=20 || start.size()<n || (start.size()-n)%n) continue;
                size_t off=start[start.size()-n];
                std::cout << off << ' ' << size_t(p-bytes.data())-off << ' ' << s.address+(off-s.offset) << ' ' << n << '\n';
                ++made[i];
            }
            if (*std::min_element(made.begin(),made.end())==20) { cs_free(rec,1); return; }
        }
    }
    cs_free(rec,1);
}
static uint64_t digest=14695981039346656037ULL;
static void hash(const void *data,size_t bytes) {
    auto p=static_cast<const unsigned char *>(data);
    for (size_t i=0;i<bytes;++i) digest=(digest^p[i])*1099511628211ULL;
}
extern "C" size_t CAPSTONE_API study_final(csh,const uint8_t*,size_t,uint64_t,size_t,cs_insn **);
extern "C" size_t CAPSTONE_API study_next(csh,const uint8_t*,size_t,uint64_t,size_t,cs_insn **);
extern "C" size_t CAPSTONE_API study_remain(csh,const uint8_t*,size_t,uint64_t,size_t,cs_insn **);
extern "C" size_t CAPSTONE_API study_stop(csh,const uint8_t*,size_t,uint64_t,size_t,cs_insn **);
int main(int argc,char **argv) {
    require(argc==9);
    const int index=std::stoi(argv[8]);require(index>=0 && index<5);
    const decltype(&cs_disasm) choices[]={cs_disasm,study_final,study_next,study_remain,study_stop};
    const auto decode=choices[index];
    const std::string action=argv[1],target=argv[2];
    const bool detail=std::stoi(argv[5])!=0; const int reps=std::stoi(argv[6]), limit=std::stoi(argv[7]);
    std::ifstream bin(argv[3],std::ios::binary), ranges(argv[4]); require(bin.good()&&ranges.good()&&reps>0);
    std::vector<uint8_t> bytes(std::istreambuf_iterator<char>(bin),{});
    std::vector<Span> spans; Span span{};
    while (ranges>>span.offset>>span.length>>span.address>>span.expected) {
        require(span.length && span.offset<=bytes.size() && span.length<=bytes.size()-span.offset);
        spans.push_back(span);
    }
    require(!spans.empty() && ranges.eof());
    csh h=open_handle(target,detail);
    if (action=="plan") { plan(h,target,bytes,spans); cs_close(&h); return 0; }
    const bool trace=action=="trace"; require(trace || action=="time");
    if (trace) {
        cs_opt_mem mem{std::malloc,std::calloc,resize_array,std::free,std::vsnprintf};
        require(cs_option(0,CS_OPT_MEM,reinterpret_cast<size_t>(&mem))==CS_ERR_OK);
        if (limit>=0) ceiling=size_t(limit)*sizeof(cs_insn);
    }
    uint64_t total=0,sum=0,failed=0,exact=0;
    auto wall=std::chrono::steady_clock::now(); const auto cpu=std::clock();
    for (int rep=0;rep<reps;++rep) for (const auto s:spans) {
        cs_insn *out=nullptr;
        recording=trace;
        const size_t n=decode(h,bytes.data()+s.offset,s.length,s.address,0,&out);
        recording=false;
        const auto error=cs_errno(h);
        if (error!=CS_ERR_OK) { require(trace && limit>=0 && error==CS_ERR_MEM && !n && !out); ++failed; continue; }
        require(s.expected<0 || n==size_t(s.expected));
        total+=n;
        if (n) sum+=out[n-1].id+out[n-1].address+out[n-1].size;
        if (trace) {
            size_t used=0; hash(&n,sizeof(n));
            for (size_t j=0;j<n;++j) {
                const cs_insn &z=out[j]; require(z.size && z.size<=sizeof(z.bytes) && z.address==s.address+used && z.size<=s.length-used);
                require(!std::memcmp(z.bytes,bytes.data()+s.offset+used,z.size) && bool(z.detail)==detail);
                require(std::memchr(z.mnemonic,0,sizeof(z.mnemonic)) && std::memchr(z.op_str,0,sizeof(z.op_str)));
                hash(&z,offsetof(cs_insn,detail)); if (detail) hash(z.detail,sizeof(cs_detail));
                used+=z.size;
            }
            require(s.expected<0 || used==s.length);
            if (used==s.length) {
                for (size_t cap=32,block=32;cap<=n;block=block*8/5,cap+=block)
                    if (n==cap) { ++exact; break; }
            }
        }
        cs_free(out,n);
    }
    auto cpu_ns=uint64_t(std::clock()-cpu)*1000000000ULL/CLOCKS_PER_SEC;
    auto wall_ns=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-wall).count();
    std::cout<<cpu_ns<<' '<<wall_ns<<' '<<total<<' '<<sum<<' '<<digest<<' '<<requests<<' '<<failed<<' '<<exact<<'\n';
    cs_close(&h);
}

