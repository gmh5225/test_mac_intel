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
    uint64_t attempted = 0, accepted = 0, register_checks = 0;
    for (unsigned state = 0; state < 12; ++state) {
        Pair pair(argv[1], argv[2], CS_MODE_64, state % 6, state >= 6);
        for (unsigned ext = 0; ext < 16; ++ext)
            for (unsigned modifiers = 0; modifiers < 256; ++modifiers)
                for (unsigned variant = 0; variant < 21; ++variant)
                    for (unsigned rm = 0; rm < (variant < 2 ? 64u : 8u); ++rm) {
                        const unsigned mandatory = variant < 2 ?
                             (0x7d | (variant << 7)) :
                             ((0x7d ^ (1 << ((variant - 2) % 7))) | ((variant & 1) << 7));
                        const unsigned map = variant < 16 ? 2 : variant - 15;
                        const uint8_t bytes[] = {0x62, uint8_t((ext << 4) | map),
                            uint8_t(mandatory), uint8_t(modifiers), 0x42,
                            uint8_t((variant < 20 ? 0xc0 : 0x80) | rm)};
                        memcpy(pages + page - 6, bytes, 6);
                        pair.run(pages + page - 6, 6, UINT64_C(0x7ffffffffffffffe));
                        if (variant < 2 && rm == 0)
                            for (unsigned n = 0; n < 6; ++n) {
                                memcpy(pages + page - n, bytes, n);
                                pair.run(pages + page - n, n, UINT64_C(0xffffffffffffffff));
                            }
                    }
        attempted += pair.tests;
        accepted += pair.valid;
        register_checks += pair.register_cases / 8;
    }
    if (munmap(pages, 2 * page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " 0\n", attempted, accepted, register_checks);
}
