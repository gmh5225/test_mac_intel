#include <capstone/capstone.h>
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iterator>
#include <vector>

struct Region {
    size_t offset, size;
    csh handle;
    cs_insn *instruction;
};

int main(int argc, char **argv) {
    if (argc != 6) return 1;
    std::ifstream input(argv[1], std::ios::binary), extents(argv[2]);
    std::vector<uint8_t> bytes(std::istreambuf_iterator<char>(input), {});
    const unsigned mode = std::strtoul(argv[3], nullptr, 10);
    const unsigned output = std::strtoul(argv[4], nullptr, 10);
    const unsigned repetitions = std::strtoul(argv[5], nullptr, 10);
    if (bytes.empty() || output > 2 || !repetitions) return 2;
    std::vector<Region> regions;
    size_t offset, size, covered = 0;
    while (extents >> offset >> size) {
        if (offset != covered || !size || size > bytes.size() - offset) return 3;
        Region region{offset, size, 0, nullptr};
        if (cs_open(CS_ARCH_ARM, cs_mode(CS_MODE_THUMB | mode), &region.handle) != CS_ERR_OK ||
            cs_option(region.handle, CS_OPT_DETAIL, output == 2 ? CS_OPT_ON : CS_OPT_OFF) != CS_ERR_OK ||
            cs_option(region.handle, CS_OPT_TEXT, output ? CS_OPT_ON : CS_OPT_OFF) != CS_ERR_OK) return 4;
        region.instruction = cs_malloc(region.handle);
        if (!region.instruction) return 5;
        regions.push_back(region);
        covered += size;
    }
    if (!extents.eof() || covered != bytes.size()) return 6;
    uint64_t valid = 0, invalid = 0, boundaries = 14695981039346656037ull, result = 0;
    auto wall_start = std::chrono::steady_clock::now();
    auto cpu_start = std::clock();
    for (unsigned rep = 0; rep < repetitions; ++rep) {
        for (const auto &region : regions) {
            auto cursor = bytes.data() + region.offset;
            const uint8_t *code = cursor;
            size_t left = region.size;
            uint64_t address = 0x100000 + region.offset;
            while (left) {
                cs_insn *insn = region.instruction;
                if (!cs_disasm_iter(region.handle, &code, &left, &address, insn)) {
                    size_t step = std::min(left, size_t(2));
                    code += step; address += step; left -= step; ++invalid;
                } else {
                    ++valid; result += insn->id;
                    if (output) result += std::strlen(insn->mnemonic) + std::strlen(insn->op_str);
                    if (output == 2) {
                        cs_regs reads, writes; uint8_t nr, nw;
                        if (cs_regs_access(region.handle, insn, reads, &nr, writes, &nw) != CS_ERR_OK) return 7;
                        for (unsigned i = 0; i < nr; ++i) result += reads[i];
                        for (unsigned i = 0; i < nw; ++i) result += writes[i];
                    }
                }
                boundaries = (boundaries ^ address ^ (uint64_t(insn->id) << 32)) * 1099511628211ull;
            }
        }
    }
    uint64_t cpu = uint64_t(std::clock() - cpu_start) * 1000000000u / CLOCKS_PER_SEC;
    auto wall = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - wall_start).count();
    std::printf("%llu %lld %llu %llu %llu %llu\n", (unsigned long long)cpu,(long long)wall,
                (unsigned long long)valid,(unsigned long long)invalid,
                (unsigned long long)boundaries,(unsigned long long)result);
    for (auto &region : regions) { cs_free(region.instruction, 1); cs_close(&region.handle); }
}

