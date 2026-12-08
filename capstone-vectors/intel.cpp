#include "guard-intel.h"

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    const size_t page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, 2 * page, PROT_READ |
        PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page, page, PROT_NONE))
        return 2;

    uint64_t total = 0, valid = 0, registers = 0;
    for (unsigned state = 0; state < 12; ++state) {
        Pair pair(argv[1], argv[2], CS_MODE_64, state % 6, state >= 6);
        auto verify = [&](const auto &bytes, size_t len) {
            auto *at = pages + page - len;
            memcpy(at, bytes.data(), len);
            pair.run(at, len, UINT64_C(0xfffffffffffffffd));
        };
        for (unsigned family = 0; family < 2; ++family)
            for (unsigned ext = 0; ext < 8; ++ext)
                for (unsigned mr = 0; mr < 32; ++mr)
                    for (unsigned sib = 0; sib < 256; ++sib)
                        for (unsigned key = 0; key < 4; ++key) {
                            const unsigned mod = mr >> 3;
                            const unsigned disp_size = mod == 1 ? 1 :
                                (mod == 2 || (mod == 0 && (sib & 7) == 5)) ? 4 : 0;
                            const unsigned length = 7 + disp_size;
                            const unsigned flags[] = {5, 0x85, 1, 6};
                            const uint8_t opcode = family ? 0x38 : 0x18;
                            std::array<uint8_t, 16> bytes{0xc4, uint8_t((ext << 5) | 3),
                                uint8_t(flags[key] | (((sib + mr + ext) & 15) << 3)),
                                opcode, uint8_t((mod << 6) | ((mr & 7) << 3) |
                                                (mod == 3 ? (sib & 7) : 4)),
                                uint8_t(sib)};
                            for (unsigned k = 0; k < disp_size; ++k)
                                bytes[6 + k] = uint8_t(sib + 17 * mr + 31 * ext + 61 * k);
                            bytes[length - 1] = uint8_t(sib ^ (ext << 3) ^ mr);
                            const unsigned extent = mod == 3 ? 6 : length;
                            verify(bytes, extent);
                            verify(bytes, extent - 1);
                        }
        total += pair.tests;
        valid += pair.valid;
        registers += pair.register_cases / 8;
    }
    if (munmap(pages, 2 * page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " 0\n", total, valid, registers);
}
