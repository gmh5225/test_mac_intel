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
        for (unsigned ext = 0; ext < 16; ++ext)
            for (unsigned mr = 0; mr < 256; ++mr)
                for (unsigned pp = 0; pp < 8; ++pp)
                    for (unsigned ll = 0; ll < 4; ++ll) {
                        const unsigned mod = mr >> 6, rm = mr & 7;
                        const bool sib = mod < 3 && rm == 4;
                        const unsigned disp = mod == 1 ? 1 :
                            (mod == 2 || (mod == 0 && rm == 5)) ? 4 : 0;
                        const unsigned n = 7 + sib + disp;
                        const unsigned vvvv = (ext + mr + ll) & 15;
                        std::array<uint8_t,16> bytes{0x62, uint8_t((ext << 4)|3),
                            uint8_t(0x04 | (pp & 3) | ((pp & 4) << 5) | (vvvv << 3)),
                            uint8_t((ll << 5) | (((mr + ll) >> 2) & 8)),
                            0x38, uint8_t(mr), 0x24};
                        for (unsigned i=0; i<disp; ++i)
                            bytes[6+sib+i] = uint8_t(mr + pp * 17 + ext + i * 31);
                        bytes[n-1] = uint8_t(mr ^ (ll << 6) ^ pp);
                        guarded(bytes, n, UINT64_C(0x7ffffffffffffffe));
                        guarded(bytes, n-1, UINT64_C(0xffffffffffffffff));
                        bytes[3] |= 1 + ((ext + mr) % 7);
                        guarded(bytes, n, UINT64_C(0xffffffffffffffff));
                    }
        total += pair.tests;
        valid += pair.valid;
        registers += pair.register_cases / 8;
    }
    if (munmap(pages, 2 * page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " 0\n", total, valid, registers);
}
