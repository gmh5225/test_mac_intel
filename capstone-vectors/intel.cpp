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
            Pair probe(argv[1], argv[2], CS_MODE_32, state, private_entry);
            for (uint8_t opcode : {0x00, 0x01, 0x02, 0x03, 0x81, 0x83, 0x85, 0x89}) {
                for (unsigned modrm = 0; modrm < 256; ++modrm) {
                    const std::array<uint8_t, 8> bytes{opcode, uint8_t(modrm),
                        uint8_t(0x25 ^ modrm), 0x00, 0x81, 0x7f, 0x80, 0xff};
                    for (size_t len : {1u, 2u, 3u, 4u, 8u}) {
                        auto *at = pages + page - len;
                        memcpy(at, bytes.data(), len);
                        probe.run(at, len, UINT32_C(0xfffffffe));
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
