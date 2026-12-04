#include <capstone/capstone.h>
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iterator>
#include <random>
#include <vector>

using Access = void(const cs_insn *, cs_regs, uint8_t *, cs_regs, uint8_t *);
extern "C" {
Access X86_reg_access, base_access, cursor_access, count_access;
}
static constexpr std::array<Access *, 4> methods = {
    X86_reg_access, base_access, cursor_access, count_access
};
struct Answer {
    cs_regs reads, writes;
    uint8_t nr, nw;
};
static void require(bool ok) { if (!ok) std::abort(); }

int main(int argc, char **argv) {
    require(argc == 5);
    std::ifstream text(argv[1], std::ios::binary), ranges(argv[2]);
    std::vector<uint8_t> bytes(std::istreambuf_iterator<char>(text), {});
    require(text.good() && ranges.good() && !bytes.empty());
    csh h;
    require(cs_open(CS_ARCH_X86, std::atoi(argv[3]) == 32 ? CS_MODE_32 : CS_MODE_64, &h) == CS_ERR_OK);
    require(cs_option(h, CS_OPT_DETAIL, CS_OPT_ON) == CS_ERR_OK);
    cs_insn *insn = cs_malloc(h);
    require(insn != nullptr);
    constexpr size_t capacity = 4096;
    std::vector<cs_detail> samples;
    samples.reserve(capacity);
    std::vector<size_t> ordinal(capacity);
    std::mt19937_64 picker(233879);
    size_t accepted = 0, rejected = 0, offset, extent;
    uint64_t origin;
    while (ranges >> offset >> extent >> origin) {
        require(offset <= bytes.size() && extent <= bytes.size() - offset);
        const uint8_t *code = bytes.data() + offset;
        size_t left = extent;
        while (left) {
            if (!cs_disasm_iter(h, &code, &left, &origin, insn)) {
                ++rejected; ++code; --left; ++origin;
                continue;
            }
            ++accepted;
            const size_t slot = accepted <= capacity ? accepted - 1 :
                std::uniform_int_distribution<size_t>(0, accepted-1)(picker);
            if (slot >= capacity) continue;
            if (slot == samples.size()) samples.emplace_back();
            ordinal[slot]=accepted;
            std::memcpy(&samples[slot], insn->detail, sizeof(cs_detail));
        }
    }
    require(accepted && !samples.empty() && ranges.eof());
    for (auto &detail : samples) {
        cs_insn record{}; record.detail = &detail; record.id = 1;
        Answer expected, actual;
        std::memset(&expected, 0xa5, sizeof expected);
        require(cs_regs_access(h, &record, expected.reads, &expected.nr, expected.writes, &expected.nw) == CS_ERR_OK);
        for (Access *method : methods) {
            std::memset(&actual, 0xa5, sizeof actual);
            method(&record,actual.reads,&actual.nr,actual.writes,&actual.nw);
            require(std::memcmp(&actual,&expected,sizeof expected)==0);
        }
    }
    cs_free(insn, 1); cs_close(&h);
    std::printf("records %zu %zu %zu\n",accepted,rejected,samples.size());
    const size_t repeats = std::max<size_t>(1, (360000 + samples.size()-1)/samples.size());
    auto measure = [&](unsigned which, bool hot) {
        Answer result{};
        cs_insn r{};
        Access *method = methods[which];
        uint64_t sum=0;
        size_t width=hot ? 32 : samples.size();
        const auto wall=std::chrono::steady_clock::now();
        const auto cpu=std::clock();
        for(size_t off=0;off<samples.size();off+=width)
            for(size_t n=0;n<repeats;++n)
                for(size_t i=off;i<std::min(off+width,samples.size());++i) {
                    r.detail=&samples[i];
                    method(&r,result.reads,&result.nr,result.writes,&result.nw);
                    sum+=result.nr+result.nw;
                    if(result.nr) sum+=result.reads[result.nr-1];
                    if(result.nw) sum+=result.writes[result.nw-1];
                }
        const auto ct=std::clock()-cpu;
        const auto wt=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-wall).count();
        return std::array<uint64_t,3>{uint64_t(ct)*1000000000ull/CLOCKS_PER_SEC,uint64_t(wt),sum};
    };
    std::mt19937_64 rng(std::strtoull(argv[4],nullptr,10));
    for(unsigned experiment=0;experiment<4;++experiment) {
        if(experiment==2) {
            std::vector<size_t> order(samples.size());
            for(size_t j=0;j<order.size();++j) order[j]=j;
            std::sort(order.begin(),order.end(),[&](size_t a,size_t b){return ordinal[a]<ordinal[b];});
            std::vector<cs_detail> sorted(samples.size());
            for(size_t j=0;j<order.size();++j) std::memcpy(&sorted[j],&samples[order[j]],sizeof(cs_detail));
            std::memcpy(samples.data(),sorted.data(),samples.size()*sizeof(cs_detail));
        }
        unsigned hot=experiment%2;
        const auto check=measure(0,hot)[2];
        for(unsigned b=0;b<19;++b) {
            std::array<unsigned,4> order={0,1,2,3};
            std::shuffle(order.begin(),order.end(),rng);
            std::array<std::array<uint64_t,2>,4> totals{};
            for(unsigned mirror=0;mirror<2;++mirror) {
                for(unsigned which : order) {
                    const auto v=measure(which,hot);
                    require(v[0] && v[1] && v[2]==check);
                    totals[which][0]+=v[0];totals[which][1]+=v[1];
                }
                std::reverse(order.begin(),order.end());
            }
            for(unsigned which=0;which<methods.size();++which)
                std::printf("%u %u %u %llu %llu %llu\n",experiment,b,which,
                    (unsigned long long)totals[which][0],(unsigned long long)totals[which][1],(unsigned long long)check);
        }
    }
}
