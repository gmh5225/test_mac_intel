#include <capstone/capstone.h>
#include "arch/X86/X86ScanAdapter.h"
#include <array>
#include <cinttypes>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <vector>

extern "C" { unsigned long long path_count[5] = {}; }

struct Window {
    unsigned limit;
    unsigned count = 0, full = 0, invalid = 0;
    uint64_t offset = 0, ip = 0;
    std::array<unsigned,4> classes{};
};

// Classification is outside the benchmark. Decode both ISA and memory operands
// using a public detail record, and use the original bytes for the prefix family.
static unsigned family(const cs_insn &insn, unsigned bits) {
    unsigned i = 0;
    while (i + 1 < insn.size) {
        const unsigned b=insn.bytes[i];
        if (b==0xf0 || b==0xf2 || b==0xf3 || b==0x66 || b==0x67 ||
            b==0x26 || b==0x2e || b==0x36 || b==0x3e || b==0x64 || b==0x65 ||
            (bits==64 && (b & 0xf0)==0x40)) ++i;
        else break;
    }
    unsigned prefix=insn.bytes[i];
    const bool vector_encoding=i+1<insn.size && (bits==64 || (insn.bytes[i+1]&0xc0)==0xc0);
    if (vector_encoding && prefix==0x62) return 3;
    if (vector_encoding && (prefix==0xc4 || prefix==0xc5)) return 2;
    const cs_x86 &x=insn.detail->x86;
    for(unsigned op=0;op<x.op_count;++op) if (x.operands[op].type==X86_OP_MEM) return 0;
    return 1;
}

int main(int argc, char **argv) {
    if (argc != 5) return 2;
    std::ifstream input(argv[1], std::ios::binary), extents(argv[2]);
    std::vector<uint8_t> data{std::istreambuf_iterator<char>(input), {}};
    if (!extents || data.empty()) return 2;
    const auto bits = std::atoi(argv[3]);
    if (bits != 32 && bits != 64) return 2;
    csh h;
    if (cs_open(CS_ARCH_X86, bits == 32 ? CS_MODE_32 : CS_MODE_64, &h)) return 2;
    const auto mode = std::atoi(argv[4]);
    if ((mode != 1 && mode != 2) || cs_option(h, CS_OPT_DETAIL, mode == 2 ? CS_OPT_ON : CS_OPT_OFF) ||
        cs_option(h, CS_OPT_TEXT, CS_OPT_ON)) return 2;
    cs_insn *s = cs_malloc(h);
    csh detail;
    if (cs_open(CS_ARCH_X86,bits==32 ? CS_MODE_32 : CS_MODE_64,&detail) ||
        cs_option(detail,CS_OPT_DETAIL,CS_OPT_ON)) return 2;
    cs_insn *canonical=cs_malloc(detail); if(!s || !canonical) return 2;
    uint64_t offset, length, ip, total = 0, full = 0, invalid = 0;
    while (extents >> offset >> length >> ip) {
        if (offset > data.size() || length > data.size() - offset) return 2;
        std::array<Window,1> window{{{64}}};
        const uint8_t *p = data.data() + offset;
        size_t left = length;
        while (left) {
            const auto *start = p;
            const auto address = ip;
            const size_t available = left;
            path_count[2] = 0;
            const bool ok = X86_disasmIterText(h, &p, &left, &ip, s);
            if (path_count[2] > 1) return 3;
            if (!ok) {
                if (p != start || left != available || ip != address) return 3;
                ++p; --left; ++ip; ++invalid;
            } else if (p != start + s->size || left + s->size != available || ip != address + s->size) {
                return 3;
            }
            const unsigned hit = unsigned(path_count[2]); unsigned kind=0;
            if (hit && ok) {
                const uint8_t *cursor=start;size_t n=available;uint64_t pc=address;
                if (!cs_disasm_iter(detail,&cursor,&n,&pc,canonical) || cursor!=p ||
                    n!=left || pc!=ip || canonical->id!=s->id || canonical->size!=s->size) return 4;
                kind=family(*canonical,bits);
            }
            ++total; full += hit;
            for (auto &w : window) {
                if (!w.count) { w.offset = start - data.data(); w.ip = address; }
                ++w.count; w.invalid += !ok; w.full += hit;
                if (ok && hit) ++w.classes[kind];
                if (w.count != w.limit) continue;
                if (!w.invalid)
                    std::printf("w %u %" PRIu64 " %zu %" PRIu64 " %u %u %u %u %u\n", w.limit, w.offset,
                                size_t(p - data.data() - w.offset), w.ip, w.full, w.classes[0],w.classes[1],w.classes[2],w.classes[3]);
                w.count = w.full = w.invalid = 0;w.classes={};
            }
        }
    }
    std::printf("total %" PRIu64 " %" PRIu64 " %" PRIu64 "\n", total, full, invalid);
    cs_free(canonical,1);cs_close(&detail);cs_free(s,1); cs_close(&h);
}


