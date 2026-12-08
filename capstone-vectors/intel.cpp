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
    static const unsigned opcodes[] = {0xdb, 0xdf, 0xeb, 0xef, 0x26, 0x27};
    uint64_t total = 0, valid = 0, registers = 0;
    for (unsigned state = 0; state != 12; ++state) {
        Pair pair(argv[1], argv[2], CS_MODE_64, state % 6, state >= 6);
        for (unsigned op : opcodes)
            for (unsigned extensions = 0; extensions < 16; ++extensions)
                for (unsigned modifiers = 0; modifiers < 256; ++modifiers)
                    for (unsigned flags = 0; flags < 16; ++flags)
                        for (unsigned rm = 0; rm < 8; ++rm) {
                            const unsigned map = op < 0x28 ? 2 : 1;
                            const uint8_t p1 = (flags & 7) | ((flags & 8) << 4) |
                                (((rm * 3 + modifiers) & 15) << 3);
                            const uint8_t modrm = 0xc0 | ((modifiers & 7) << 3) | rm;
                            const uint8_t bytes[] = {0x62, uint8_t((extensions << 4) | map),
                                                    p1, uint8_t(modifiers), uint8_t(op), modrm};
                            memcpy(pages + page - 6, bytes, 6);
                            pair.run(pages + page - 6, 6, UINT64_C(0x7ffffffffffffffe));
                            if (!flags && !rm) {
                                memcpy(pages + page - 5, bytes, 5);
                                pair.run(pages + page - 5, 5, UINT64_C(0xffffffffffffffff));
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
