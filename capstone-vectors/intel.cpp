#include "guard-intel.h"

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    const size_t page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, 2 * page, PROT_READ | PROT_WRITE,
                                              MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page, page, PROT_NONE))
        return 2;

    uint64_t total = 0, valid = 0, registers = 0;
    for (unsigned state = 0; state < 12; ++state) {
        Pair pair(argv[1], argv[2], CS_MODE_64, state % 6, state >= 6);
        for (unsigned high = 0; high < 16; ++high)
            for (unsigned op = 0; op < 8; ++op)
                for (unsigned l = 0; l < 4; ++l)
                    for (unsigned mr = 0; mr < 32; ++mr)
                        for (unsigned sib = 0; sib < 96; ++sib) {
                            const unsigned mod = mr >> 3;
                            const uint8_t s = uint8_t(sib ^ (sib * 11 + high * 25 + 31 * l));
                            const unsigned disps = mod == 2 || (!mod && (s & 7) == 5) ? 4 : mod != 3 ? mod : 0;
                            const unsigned full = 7 + disps;
                            const unsigned writemask = (sib + l) & 7;
                            std::array<uint8_t, 15> bytes{
                                0x62, uint8_t((high << 4) | 2),
                                uint8_t(0x7d | ((op & 1) << 7)),
                                uint8_t((l << 5) | ((sib & 1) << 3) | writemask),
                                uint8_t(0x90 + (op >> 1)), uint8_t((mod << 6) | ((mr & 7) << 3) | 4), s,
                                uint8_t(0x80 + (sib % 23)), 0x00, 0x00, uint8_t(sib & 1 ? 0x7f : 0x80),
                            };
                            for (const unsigned len : {full, full - 1}) {
                                auto *at = pages + page - len;
                                memcpy(at, bytes.data(), len);
                                pair.run(at, len, UINT64_C(0x7ffffffffffffffe));
                            }
                        }
        total += pair.tests;
        valid += pair.valid;
        registers += pair.register_cases / 8;
    }
    if (munmap(pages, 2 * page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " 0\n", total, valid, registers);
}
