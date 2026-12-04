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
};

int main(int argc, char **argv) {
    if (argc != 4) return 2;
    std::ifstream input(argv[1], std::ios::binary), extents(argv[2]);
    std::vector<uint8_t> data{std::istreambuf_iterator<char>(input), {}};
    if (!extents || data.empty()) return 2;
    const auto bits = std::atoi(argv[3]);
    if (bits != 32 && bits != 64) return 2;
    csh h;
    if (cs_open(CS_ARCH_X86, bits == 32 ? CS_MODE_32 : CS_MODE_64, &h)) return 2;
    cs_insn *s = cs_malloc(h);
    uint64_t offset, length, ip, total = 0, full = 0, invalid = 0;
    while (extents >> offset >> length >> ip) {
        if (offset > data.size() || length > data.size() - offset) return 2;
        std::array<Window,2> window{{{64},{256}}};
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
            ++total; full += path_count[2];
            for (auto &w : window) {
                if (!w.count) { w.offset = start - data.data(); w.ip = address; }
                ++w.count; w.invalid += !ok; w.full += path_count[2];
                if (w.count != w.limit) continue;
                if (!w.invalid)
                    std::printf("w %u %" PRIu64 " %zu %" PRIu64 " %u\n", w.limit, w.offset,
                                size_t(p - data.data() - w.offset), w.ip, w.full);
                w.count = w.full = w.invalid = 0;
            }
        }
    }
    std::printf("total %" PRIu64 " %" PRIu64 " %" PRIu64 "\n", total, full, invalid);
    cs_free(s,1); cs_close(&h);
}

