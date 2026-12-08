#include "guard-intel.h"

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    const auto page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, page * 2, PROT_READ | PROT_WRITE,
                                              MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page, page, PROT_NONE))
        return 2;

    uint64_t tests = 0, valid = 0, registers = 0;
    for (bool private_entry : {false, true}) {
        for (unsigned state : {0u, 1u, 3u}) {
            Pair probe(argv[1], argv[2], CS_MODE_64, state, private_entry);
            for (unsigned opcode = 0x50; opcode <= 0x60; ++opcode) {
                for (bool vex2 : {false, true}) {
                    for (unsigned modrm = 0; modrm < 256; ++modrm) {
                        for (unsigned rxb = 0; rxb < (vex2 ? 2u : 8u); ++rxb) {
                            for (unsigned ll = 0; ll < 2; ++ll) {
                                for (unsigned w = 0; w < (vex2 ? 1u : 2u); ++w) {
                                    for (unsigned pp = 0; pp < 4; ++pp) {
                                        for (unsigned src : {0u, 7u, 8u, 15u}) {
                                            std::array<uint8_t, 10> bytes{};
                                            unsigned n = 0;
                                            bytes[n++] = vex2 ? 0xc5 : 0xc4;
                                            const unsigned r = vex2 ? rxb : rxb >> 2;
                                            if (!vex2)
                                                bytes[n++] = uint8_t(0xe1 ^ (rxb << 5));
                                            bytes[n++] = uint8_t((vex2 ? ((r ^ 1) << 7) : w << 7) |
                                                               ((src ^ 15) << 3) | (ll << 2) | pp);
                                            bytes[n++] = uint8_t(opcode);
                                            bytes[n++] = uint8_t(modrm);
                                            bytes[n++] = uint8_t(0x80 ^ modrm);
                                            bytes[n++] = uint8_t(0x7f ^ src);
                                            bytes[n++] = uint8_t(0xfe ^ w);
                                            for (size_t len : {size_t(n - 4), size_t(n - 2), size_t(10)}) {
                                                auto *at = pages + page - len;
                                                memcpy(at, bytes.data(), len);
                                                probe.run(at, len, UINT64_C(0xfffffffffffffffe));
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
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
