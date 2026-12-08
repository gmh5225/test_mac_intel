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
            for (unsigned opcode : {0x34u, 0x35u, 0x36u, 0x38u, 0x39u, 0x3au, 0x3bu}) {
                for (unsigned modrm = 0; modrm < 256; ++modrm) {
                    for (unsigned ext = 0; ext < 16; ++ext) {
                        for (unsigned ll = 0; ll < 4; ++ll) {
                            for (unsigned extra = 0; extra < 8; ++extra) {
                                const unsigned w = extra & 1, v = (extra & 2) ? 15 : 0;
                                const unsigned map = opcode < 0x38 ? 2 : 3;
                                const unsigned mandatory = opcode < 0x38 ? 2 : 1;
                                const unsigned mask = (extra & 4) ? (modrm & 7) : 0;
                                const unsigned invalid = (ext & 1) && (modrm & 1) ? 0x80 : 0;
                                const std::array<uint8_t, 9> bytes{
                                    0x62, uint8_t((0xf0 ^ (ext << 4)) | map),
                                    uint8_t((w << 7) | (v << 3) | 4 | mandatory),
                                    uint8_t((ll << 5) | ((modrm & 1) ? 8 : 0) | mask | invalid),
                                    uint8_t(opcode), uint8_t(modrm), uint8_t(ext * 17), 0x87, 0x65
                                };
                                for (size_t len : {5u, 6u, 9u}) {
                                    auto *at = pages + page - len;
                                    memcpy(at, bytes.data(), len);
                                    probe.run(at, len, UINT64_C(0xfffffffffffffffe));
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
