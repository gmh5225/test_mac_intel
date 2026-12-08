
#include "guard-intel.h"

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    const size_t page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, page * 2, PROT_READ | PROT_WRITE,
                                              MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page, page, PROT_NONE))
        return 2;

    const uint8_t forms[][3] = {
        {2, 0xf8}, {2, 0x70}, {2, 0x69}, {2, 0x61},
        {2, 0xec}, {2, 0x45}, {2, 0xda}, {2, 0xcb},
        {3, 0xe1, 0x78}, {3, 0xc1, 0xfd}, {3, 0x41, 0x2d}, {3, 0x21, 0xa8},
        {3, 0x01, 0x04}, {3, 0xa1, 0x87}, {3, 0xe2, 0x78}, {3, 0xe3, 0x78},
    };
    uint64_t tests = 0, valid = 0, registers = 0;
    for (bool private_entry : {false, true}) {
        for (unsigned state = 0; state < 6; ++state) {
            Pair probe(argv[1], argv[2], CS_MODE_64, state, private_entry);
            auto check = [&](const auto &bytes, size_t len) {
                auto *at = pages + page - len;
                memcpy(at, bytes.data(), len);
                probe.run(at, len, UINT64_C(0x7ffffffffffffffe));
            };
            for (const auto &form : forms) {
                const unsigned prefix = form[0];
                auto sample = [&](uint8_t modrm, uint8_t predicate, bool lengths) {
                    std::array<uint8_t, 15> bytes{};
                    bytes[0] = prefix == 2 ? 0xc5 : 0xc4;
                    memcpy(bytes.data() + 1, form + 1, prefix - 1);
                    bytes[prefix] = 0xc2;
                    bytes[prefix + 1] = modrm;
                    const unsigned mod = modrm >> 6, rm = modrm & 7;
                    const bool sib = mod < 3 && rm == 4;
                    const bool rip = mod == 0 && rm == 5;
                    unsigned offset = prefix + 2;
                    if (sib)
                        bytes[offset++] = 0x24;
                    const unsigned disp_size = mod == 2 || rip ? 4 : mod < 3 ? mod : 0;
                    const uint32_t disp = (modrm & 0x20) ? 0xffee5af0 : 0x00123456;
                    for (unsigned k = 0; k < disp_size; ++k)
                        bytes[offset++] = uint8_t(disp >> (8 * k));
                    bytes[offset++] = predicate;
                    if (lengths) {
                        for (size_t len = 1; len <= 14; ++len)
                            check(bytes, len);
                    } else {
                        check(bytes, offset - 1);
                        check(bytes, offset);
                    }
                };
                for (unsigned mr = 0; mr < 256; ++mr) {
                    sample(uint8_t(mr), uint8_t(mr & 31), true);
                    sample(uint8_t(mr), uint8_t(32 + (mr & 31)), true);
                }
                for (uint8_t mr : {0x05, 0x48, 0x84, 0xb7, 0xc3, 0xf4})
                    for (unsigned imm = 0; imm < 256; ++imm)
                        sample(mr, uint8_t(imm), false);
            }
            tests += probe.tests;
            valid += probe.valid;
            registers += probe.register_cases / 8;
        }
    }
    if (munmap(pages, page * 2))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", tests, valid, registers);
}
