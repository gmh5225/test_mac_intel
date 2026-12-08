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
    const uint8_t prefixes[][3] = {
        {0}, {1, 0x0f}, {1, 0x66}, {1, 0xf2}, {1, 0xf3}, {1, 0x40},
        {1, 0x4f}, {2, 0x66, 0x0f}, {2, 0x4f, 0x0f}, {2, 0x0f, 0x38},
    };
    uint64_t total = 0, valid = 0, registers = 0;
    for (cs_mode mode : {CS_MODE_16, CS_MODE_32, CS_MODE_64}) {
        for (unsigned state = 0; state != 6; ++state) {
            Pair pair(argv[1], argv[2], mode, state);
            auto guarded = [&](const auto &bytes, size_t len, uint64_t target) {
                auto *at = pages + page - len;
                if (len)
                    memcpy(at, bytes.data(), len);
                pair.run(at, len, target);
            };
            for (auto &prefix : prefixes) {
                for (unsigned opcode = 0; opcode != 256; ++opcode) {
                    for (unsigned mr = 0; mr != 256; ++mr) {
                        std::array<uint8_t, 15> bytes{0, 0, 0, 0, 0x80, 0x7f,
                                                      0x44, 0x24, 0, 0x66, 0xc9, 0, 0, 0, 0};
                        const unsigned start = prefix[0];
                        memcpy(bytes.data(), prefix + 1, start);
                        bytes[start] = uint8_t(opcode);
                        bytes[start + 1] = uint8_t(mr);
                        guarded(bytes, bytes.size(), UINT64_C(0xfffffffe));
                        if ((mr & 31) == 4)
                            guarded(bytes, start + 1 + (mr >> 5), UINT64_C(0xfffffffffffffffe));
                    }
                }
            }
            uint32_t rng = 0xe867b51du;
            auto next_byte = [&]() {
                rng ^= rng << 13;
                rng ^= rng >> 17;
                rng ^= rng << 5;
                return uint8_t(rng);
            };
            const uint8_t vector_prefixes[] = {0xc5, 0xc4, 0x62, 0x8f};
            for (unsigned i = 0; i != (1u << 18); ++i) {
                std::array<uint8_t, 15> bytes;
                for (auto &byte : bytes)
                    byte = next_byte();
                bytes[0] = vector_prefixes[i & 3];
                guarded(bytes, bytes.size(), UINT64_C(0x7ffffffffffffffe));
                guarded(bytes, next_byte() & 15, UINT64_C(0xfffffffe));
            }
            total += pair.tests;
            valid += pair.valid;
            registers += pair.register_cases / 8;
        }
    }
    if (munmap(pages, 2 * page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", total, valid, registers);
}
