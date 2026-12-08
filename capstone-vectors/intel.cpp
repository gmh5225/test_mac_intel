#include "guard-intel.h"

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    const size_t page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, 2 * page,
        PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page, page, PROT_NONE))
        return 2;
    uint64_t total = 0, valid = 0, registers = 0;
    for (unsigned state = 0; state != 12; ++state) {
        Pair pair(argv[1], argv[2], CS_MODE_64, state % 6, state >= 6);
        auto guarded = [&](const auto &bytes, size_t len, uint64_t target) {
            auto *at = pages + page - len;
            memcpy(at, bytes.data(), len);
            pair.run(at, len, target);
        };
        for (unsigned opcode : {0x1a, 0x5a})
            for (unsigned w : {0u, 1u})
                for (unsigned ext = 0; ext < 16; ++ext)
                    for (unsigned mr = 0; mr < 256; ++mr)
                        for (unsigned ll = 0; ll < 4; ++ll) {
                            const unsigned mod = mr >> 6, rm = mr & 7;
                            const bool sib = mod != 3 && rm == 4;
                            const unsigned width = (mod == 0 && (rm == 5 || sib)) ?
                                4 : mod == 1 ? 1 : mod == 2 ? 4 : 0;
                            const unsigned len = 6 + sib + width;
                            std::array<uint8_t,16> bytes{0x62, uint8_t((ext << 4) | 2),
                                uint8_t((w << 7) | 0x7d), uint8_t((ll << 5) | 8),
                                uint8_t(opcode), uint8_t(mr), 0x24};
                            bytes[6 + sib] = uint8_t((mr << 2) ^ (ext << 4) ^ (ll << 6));
                            // Exercise a full tuple and every prefix truncation, including
                            // the shortest ordinary address.
                            guarded(bytes, len, UINT64_C(0x7ffffffffffffffe));
                            guarded(bytes, len - 1, UINT64_C(0xffffffffffffffff));
                            if (sib) {
                                bytes[6] = uint8_t((ll << 6) | ((mr >> 3) & 0x38) | ext);
                                guarded(bytes, len, UINT64_C(0x7ffffffffffffffe));
                            }
                        }
        for (unsigned opcode : {0x1a, 0x5a})
            for (unsigned flags = 0; flags != 256; ++flags)
                for (unsigned header = 0; header != 256; ++header) {
                    std::array<uint8_t, 12> bytes{0x62, 0xf2, uint8_t(flags),
                        uint8_t(header), uint8_t(opcode), 0x44, 0x24, 0x80};
                    guarded(bytes, 8, UINT64_C(0x100000001));
                }
        total += pair.tests;
        valid += pair.valid;
        registers += pair.register_cases / 8;
    }
    if (munmap(pages, 2 * page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " 0\n", total, valid, registers);
}
