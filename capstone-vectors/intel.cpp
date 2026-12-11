#include "guard-intel.h"
#include <cstdlib>

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    const size_t page_size = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, page_size * 2,
        PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page_size, page_size, PROT_NONE))
        return 2;

    const uint8_t prefixes[][5] = {
        {0}, {1, 0xf2}, {1, 0xf3}, {1, 0x3e}, {2, 0xf2, 0x3e}, {2, 0x3e, 0xf3},
        {2, 0xf2, 0xf0}, {2, 0xf3, 0xf0}, {2, 0xf0, 0xf2}, {2, 0xf0, 0xf3},
        {2, 0x66, 0xf2}, {2, 0x66, 0xf3}, {2, 0x67, 0xf2}, {2, 0x67, 0xf3},
        {2, 0xf2, 0xf3}, {2, 0xf3, 0xf2}, {2, 0x3e, 0x64}, {2, 0x64, 0x3e},
        {2, 0xf2, 0x48}, {2, 0xf3, 0x48}, {3, 0x3e, 0xf2, 0x41},
        {3, 0xf3, 0x66, 0x0f}, {3, 0xf2, 0x66, 0x0f},
        {2, 0xf3, 0x0f}, {2, 0xf2, 0x0f}, {2, 0x3e, 0x0f},
        {3, 0xf2, 0x0f, 0x38}, {3, 0xf3, 0x0f, 0x3a},
        {3, 0xf2, 0x66, 0x67}, {3, 0xf3, 0x66, 0x67}, {4, 0x3e, 0xf3, 0xf0, 0x48},
        {4, 0x62, 0xf1, 0x7c, 0x18}, {4, 0x62, 0xf1, 0xfd, 0x69},
        {4, 0x62, 0xf2, 0x7d, 0x48}, {4, 0x62, 0xf3, 0xfd, 0x68},
        {2, 0xc5, 0xfc}, {3, 0xc4, 0xe2, 0x7d}, {2, 0xd5, 0x00},
    };
    uint64_t tested = 0, accepted = 0, access_checks = 0;
    for (cs_mode mode : {CS_MODE_16, CS_MODE_32, CS_MODE_64}) {
        for (cs_opt_value syntax : {CS_OPT_SYNTAX_INTEL, CS_OPT_SYNTAX_ATT, CS_OPT_SYNTAX_MASM}) {
            for (unsigned state = 0; state != 6; ++state) {
                Pair pair(argv[1], argv[2], mode, state, syntax);
                for (auto &prefix : prefixes) {
                    const unsigned start = prefix[0];
                    for (unsigned opcode = 0; opcode != 256; ++opcode) {
                        for (unsigned modrm = 0; modrm != 64; ++modrm) {
                            const std::array<uint8_t, 15> tail{0, 0, 0, 0, 0x80, 0x7f,
                                                               0x44, 0x24, 0, 0x66, 0xc9, 0, 0, 0, 0};
                            auto bytes = tail;
                            memcpy(bytes.data(), prefix + 1, start);
                            bytes[start] = static_cast<uint8_t>(opcode);
                            bytes[start + 1] = static_cast<uint8_t>(((modrm & 3) << 6) |
                                                                    (modrm & 60) | (opcode & 3));
                            auto check = [&](size_t length, uint64_t address) {
                                auto *at = pages + page_size - length;
                                memcpy(at, bytes.data(), length);
                                pair.run(at, length, address);
                            };
                            check(bytes.size(), UINT64_C(0xfffffffe));
                            if ((modrm & 7) == 0)
                                check(start + 1 + (modrm >> 3) % 4, UINT64_C(0xfffffffffffffffe));
                        }
                    }
                }
                tested += pair.tests;
                accepted += pair.valid;
                access_checks += pair.register_cases / 8;
            }
        }
    }
    munmap(pages, page_size * 2);
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", tested, accepted, access_checks);
}
