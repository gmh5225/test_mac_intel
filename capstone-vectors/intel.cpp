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

    const uint8_t prefixes[][5] = {
        {2, 0xc5, 0xf9}, {2, 0xc5, 0x7d}, {2, 0xc5, 0xa9},
        {3, 0xc4, 0xe1, 0xf9}, {3, 0xc4, 0x41, 0xd5},
        {3, 0xc4, 0xe2, 0xfd}, {3, 0xc4, 0x42, 0x85},
        {3, 0xc4, 0xe3, 0x75}, {3, 0xc4, 0x43, 0x81},
        {4, 0x62, 0xf1, 0x7d, 0x08}, {4, 0x62, 0x51, 0x55, 0x20},
        {4, 0x62, 0xf1, 0xf5, 0x48}, {4, 0x62, 0xf2, 0x7d, 0x48},
        {4, 0x62, 0xf3, 0xfd, 0x48}, {4, 0x62, 0x53, 0xd5, 0x40},
    };
    uint64_t tests = 0, valid = 0, registers = 0;
    for (bool private_entry : {false, true}) {
        for (unsigned state : {0u, 1u, 3u}) {
            Pair probe(argv[1], argv[2], CS_MODE_64, state, private_entry);
            for (const auto &prefix : prefixes) {
                const size_t width = prefix[0];
                std::array<uint8_t, 7> bytes{};
                memcpy(bytes.data(), prefix + 1, width);
                for (unsigned opcode = 0; opcode < 256; ++opcode) {
                    bytes[width] = uint8_t(opcode);
                    for (unsigned modrm = 0xc0; modrm < 256; ++modrm) {
                        bytes[width + 1] = uint8_t(modrm);
                        bytes[width + 2] = (modrm & 1) ? 0xff : 3;
                        for (size_t len = 1; len <= width + 3; ++len) {
                            auto *at = pages + page - len;
                            memcpy(at, bytes.data(), len);
                            probe.run(at, len, UINT64_C(0x7ffffffffffffffe));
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
