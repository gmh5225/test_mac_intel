#include <capstone/capstone.h>
#include "arch/X86/X86ScanAdapter.h"
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <vector>

extern "C" {
unsigned long long path_count[5] = {};
unsigned char path_recipe[12] = {};
}
#include <cstring>
#include <tuple>
using Site = std::tuple<const char *, const char *, unsigned>;
static unsigned visits, rejected;
static std::vector<Site> sequence;
using Chain = std::tuple<std::vector<Site>, unsigned, unsigned>;
static std::map<Chain, uint64_t> counts;
static std::map<Site, std::array<uint64_t, 2>> sites;
static std::map<std::array<unsigned, 4>, uint64_t> distribution;
extern "C" bool record_output_check(const char *unit, const char *file, unsigned line, bool denied) {
    sequence.emplace_back(unit, file, line);
    ++visits;
    rejected += denied;
    ++sites[{unit,file,line}][denied];
    return denied;
}
static const char *short_name(const char *path) {
    auto p = std::strrchr(path, '/');
    return p ? p + 1 : path;
}
int main(int argc, char **argv)
{
    if (argc != 6) return 2;
    std::ifstream data_file(argv[1], std::ios::binary), ranges(argv[2]);
    std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(data_file), {}};
    if (!ranges || bytes.empty()) return 3;
    csh h;
    if (cs_open(CS_ARCH_X86, std::atoi(argv[3]) == 64 ? CS_MODE_64 : (std::atoi(argv[3]) == 16 ? CS_MODE_16 : CS_MODE_32), &h)) return 4;
    bool detail = std::atoi(argv[4]) != 0;
    if (cs_option(h, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF)) return 5;
    const unsigned route = std::atoi(argv[5]);
    if (route >= 2 && cs_option(h, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT)) return 7;
    auto next = (route & 1) ? X86_disasmIterText : cs_disasm_iter;
    cs_insn *s = cs_malloc(h);
    if (!s) return 6;
    uint64_t valid = 0, invalid = 0, off, len, ip, hash = 1469598103934665603ULL;
    auto mix = [&](uint64_t x) { hash = (hash ^ x) * 1099511628211ULL; };
    while (ranges >> off >> len >> ip) {
        if (off > bytes.size() || len > bytes.size() - off) return 7;
        const uint8_t *p = bytes.data() + off;
        size_t left = len;
        while (left) {
            const uint8_t *start = p;
            const size_t available = left;
            const uint64_t addr = ip;
            for (auto &v : path_count) v = 0;
            for (auto &v : path_recipe) v = 0;
            sequence.clear(); visits = rejected = 0; bool decoded = true;
            if (!next(h, &p, &left, &ip, s)) {
                if (p != start || left != available || ip != addr) return 8;
                ++invalid; ++p; --left; ++ip; mix(addr); mix(0);
                decoded = false;
            } else {
                if (!s->size || p != start + s->size || ip != addr + s->size || left != available - s->size) return 9;
                ++valid; mix(addr); mix(s->size); mix(s->id);
                for (const char *str : {s->mnemonic, s->op_str}) {
                    for (; *str; ++str) mix(static_cast<uint8_t>(*str));
                    mix(0);
                }
                if (detail) {
                    cs_regs reads, writes;
                    uint8_t nr, nw;
                    if (cs_regs_access(h, s, reads, &nr, writes, &nw)) return 10;
                    mix(nr); mix(nw);
                    for (unsigned i = 0; i < nr; ++i) mix(reads[i]);
                    for (unsigned i = 0; i < nw; ++i) mix(writes[i]);
                    mix(s->detail->groups_count);
                    for (unsigned i = 0; i < s->detail->groups_count; ++i) mix(s->detail->groups[i]);
                    const cs_x86 &x = s->detail->x86;
                    mix(x.eflags); mix(x.op_count);
                    for (unsigned i = 0; i < x.op_count; ++i) {
                        const cs_x86_op &op = x.operands[i];
                        mix(op.type); mix(op.size); mix(op.access); mix(op.avx_zero_opmask);
                        if (op.type == X86_OP_REG) mix(op.reg);
                        if (op.type == X86_OP_IMM) mix(op.imm);
                        if (op.type == X86_OP_MEM) {
                            mix(op.mem.segment); mix(op.mem.base); mix(op.mem.index); mix(op.mem.scale); mix(op.mem.disp);
                        }
                    }
                }
            }
            if (visits > 1 || path_count[2]) {
                ++counts[{sequence, static_cast<unsigned>(path_count[2]), decoded ? s->id : 0u}];
            }
            ++distribution[{visits, rejected, static_cast<unsigned>(path_count[2]), decoded}];
        }
    }
    std::printf("%llu %llu %llu\n", (unsigned long long)valid, (unsigned long long)invalid, (unsigned long long)hash);
    for (const auto &[k,v] : distribution)
        std::printf("hist %u %u %u %u %llu\n", k[0],k[1],k[2],k[3],(unsigned long long)v);
    for (const auto &[k,v] : sites)
        std::printf("site %s/%s:%u %llu %llu\n",short_name(std::get<0>(k)),short_name(std::get<1>(k)),std::get<2>(k),(unsigned long long)v[0],(unsigned long long)v[1]);
    for (const auto &[k,v] : counts) {
        const auto &[chain,full,id] = k;
        const char *name = id ? cs_insn_name(h,id) : "INVALID";
        if (!name) return 11;
        std::printf("path %u %s ",full,name);
        if (chain.empty()) std::putchar('-');
        for (size_t i=0;i<chain.size();++i) {
            auto [unit,file,line] = chain[i];
            if (i) std::putchar(',');
            std::printf("%s/%s:%u",short_name(unit),short_name(file),line);
        }
        std::printf(" %llu\n",(unsigned long long)v);
    }
    cs_free(s, 1); cs_close(&h);
}
