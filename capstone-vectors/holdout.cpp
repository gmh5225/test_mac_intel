#include <capstone/capstone.h>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <vector>

extern "C" size_t iced_trace(unsigned bits, const uint8_t *data, size_t size,
                             uint64_t ip, uint8_t *lengths);

int main(int argc, char **argv) {
    if (argc != 3) return 2;
    std::ifstream image(argv[1], std::ios::binary);
    std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(image), {}};
    const uint64_t address = std::strtoull(argv[2], nullptr, 10);
    if (bytes.empty()) return 3;
    std::vector<uint8_t> iced(bytes.size()), capstone;
    iced.resize(iced_trace(32, bytes.data(), bytes.size(), address, iced.data()));
    csh handle = 0;
    if (cs_open(CS_ARCH_X86, CS_MODE_32, &handle) != CS_ERR_OK ||
        cs_option(handle, CS_OPT_TEXT, CS_OPT_OFF) != CS_ERR_OK) return 4;
    cs_insn *insn = cs_malloc(handle);
    if (!insn) return 5;
    const uint8_t *cursor = bytes.data();
    size_t size = bytes.size();
    uint64_t ip = address;
    while (size) {
        if (cs_disasm_iter(handle, &cursor, &size, &ip, insn)) {
            if (!insn->size) return 6;
            capstone.push_back(static_cast<uint8_t>(insn->size));
        } else {
            capstone.push_back(0);
            ++cursor;
            --size;
            ++ip;
        }
    }
    cs_free(insn, 1);
    cs_close(&handle);
    size_t a = 0, b = 0, x = 0, y = 0, start = bytes.size();
    const auto flush = [&]() {
        if (start < x) std::printf("%zu %zu %llu\n", start, x - start,
                                    static_cast<unsigned long long>(address + start));
        start = bytes.size();
    };
    while (a < iced.size() && b < capstone.size()) {
        if (x == y && iced[a] == capstone[b]) {
            start = std::min(start, x);
            x += std::max<unsigned>(1, iced[a++]);
            y += std::max<unsigned>(1, capstone[b++]);
        } else {
            flush();
            const bool advance_a = x <= y;
            const bool advance_b = y <= x;
            if (advance_a) x += std::max<unsigned>(1, iced[a++]);
            if (advance_b) y += std::max<unsigned>(1, capstone[b++]);
        }
    }
    flush();
    while (a < iced.size()) x += std::max<unsigned>(1, iced[a++]);
    while (b < capstone.size()) y += std::max<unsigned>(1, capstone[b++]);
    return x == bytes.size() && y == bytes.size() ? 0 : 7;
}
