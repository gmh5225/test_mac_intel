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
            for (unsigned opcode : {0x45u, 0x46u, 0x47u, 0x90u, 0x91u, 0x92u, 0x93u, 0x94u}) {
                for (unsigned prefix = 0; prefix < 256; ++prefix) {
                    for (unsigned modrm = 0; modrm < 256; ++modrm) {
                        std::array<uint8_t, 9> bytes{0xc5, uint8_t(prefix), uint8_t(opcode),
                                                     uint8_t(modrm), 0x7f, 0x80, 0x88, 0x55, 0x01};
                        for (size_t len : {1u, 2u, 3u, 4u, 9u}) {
                            auto *at = pages + page - len;
                            memcpy(at, bytes.data(), len);
                            probe.run(at, len, UINT64_C(0xfffffffffffffffe));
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
