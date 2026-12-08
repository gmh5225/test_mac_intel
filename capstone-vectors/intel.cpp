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

    const unsigned immediates[]{0, 9, 10, 15, 16, 127, 128, 165, 248, 255, 1, 191};
    uint64_t total = 0, valid = 0, registers = 0;
    for (unsigned state = 0; state < 12; ++state) {
        Pair pair(argv[1], argv[2], CS_MODE_64, state % 6, state >= 6);
        for (unsigned high = 0; high < 16; ++high)
            for (unsigned w = 0; w < 2; ++w)
                for (unsigned s = 0; s < 4; ++s)
                    for (unsigned mr = 0; mr < 256; ++mr)
                        for (unsigned imm : immediates) {
                            const unsigned mod = mr >> 6, rm = mr & 7;
                            const bool sib = mod != 3 && rm == 4;
                            const unsigned disps = mod == 3 ? 0 : mod == 2 || (!mod && (rm == 5 || sib)) ? 4 : mod;
                            const unsigned imm_offset = 6 + sib + disps;
                            const uint64_t address = UINT64_C(0x7ffffffffffffffe);
                            const unsigned src = (mr + imm) & 31;
                            std::array<uint8_t, 15> bytes{
                                0x62, uint8_t((high << 4) | 3),
                                uint8_t((w << 7) | ((~src & 15) << 3) | 5),
                                uint8_t((s << 5) | ((~src & 16) >> 1)), 0x25, uint8_t(mr),
                            };
                            if (sib)
                                bytes[6] = 0x9d;
                            const uint32_t disp = imm & 1 ? UINT32_C(0x80000000) : UINT32_C(0x7ffffffd);
                            for (unsigned j = 0; j < disps; ++j)
                                bytes[6 + sib + j] = uint8_t(disp >> (8 * j));
                            bytes[imm_offset] = uint8_t(imm);
                            for (const unsigned len : {imm_offset, imm_offset + 1}) {
                                auto *at = pages + page - len;
                                memcpy(at, bytes.data(), len);
                                pair.run(at, len, address);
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
