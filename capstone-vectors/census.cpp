#include <capstone/capstone.h>
#include <array>
#include <cinttypes>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>

extern "C" int censusEVEX(const uint8_t *code, size_t size, uint32_t *record);

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    std::ifstream input(argv[1], std::ios::binary), spans(argv[2]);
    std::vector<uint8_t> bytes(std::istreambuf_iterator<char>(input), {});
    csh handle;
    if (bytes.empty() || !spans || cs_open(CS_ARCH_X86, CS_MODE_64, &handle) ||
        cs_option(handle, CS_OPT_TEXT, CS_OPT_OFF))
        return 2;
    cs_insn *insn = cs_malloc(handle);
    if (!insn)
        return 2;

    constexpr unsigned routes = 9;
    std::array<uint64_t, routes> counts{};
    std::array<uint64_t, routes> rejected{};
    std::array<uint64_t, 3 * 256> register_misses{}, memory_misses{};
    uint64_t accepted = 0, invalid = 0;
    size_t start, size;
    uint64_t address;
    while (spans >> start >> size >> address) {
        if (start > bytes.size() || size > bytes.size() - start)
            return 2;
        const uint8_t *cursor = bytes.data() + start;
        while (size != 0) {
            const uint8_t *const original = cursor;
            const size_t remaining = size;
            int route = -1;
            uint32_t record = 0;
            if (size >= 6 && cursor[0] == 0x62) {
                route = censusEVEX(cursor, size, &record);
                if (route < 0 || static_cast<unsigned>(route) >= routes)
                    return 3;
                ++counts[route];
            }
            if (cs_disasm_iter(handle, &cursor, &size, &address, insn)) {
                ++accepted;
                if (route > 0 && route < 8 &&
                    (record >> 8 != insn->id || (record & 255) != insn->size))
                    return 3;
                if (route == 8) {
                    const unsigned map = (original[1] & 15) - 1;
                    auto &misses = original[5] >= 0xc0 ? register_misses : memory_misses;
                    ++misses[map * 256 + original[4]];
                }
                if (size + insn->size != remaining)
                    return 3;
            } else {
                ++invalid;
                if (route >= 0)
                    ++rejected[route];
                ++cursor;
                --size;
                ++address;
            }
        }
    }
    if (!spans.eof())
        return 2;
    printf("%" PRIu64 " %" PRIu64 "\n", accepted, invalid);
    for (unsigned route = 0; route != routes; ++route)
        printf("%u %" PRIu64 " %" PRIu64 "\n", route, counts[route], rejected[route]);
    for (unsigned key = 0; key != register_misses.size(); ++key)
        if (register_misses[key] || memory_misses[key])
            printf("%u %u %" PRIu64 " %" PRIu64 "\n", key / 256 + 1, key % 256,
                   register_misses[key], memory_misses[key]);
    cs_free(insn, 1);
    cs_close(&handle);
}
