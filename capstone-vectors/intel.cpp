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
        for (unsigned state : {0u, 1u, 2u, 3u, 4u, 5u}) {
            Pair probe(argv[1], argv[2], CS_MODE_64, state, private_entry);
            for (unsigned form = 0; form < 35; ++form) {
                const bool escaped = form >= 19;
                const bool small = form < 17;
                const unsigned length = escaped ? 6 : small ? 2 : 5;
                for (uint32_t i = 0; i < 256; ++i) {
                    uint32_t delta = small ? i : i * UINT32_C(0x01010101);
                    std::array<uint8_t, 7> bytes{};
                    size_t at = 0;
                    if (escaped) {
                        bytes[at++] = 0x0f;
                        bytes[at++] = uint8_t(0x80 + form - 19);
                    } else {
                        bytes[at++] = uint8_t(form < 16 ? 0x70 + form :
                                              form == 16 ? 0xeb : 0xe8 + form - 17);
                    }
                    for (size_t j = 0; j < (small ? 1u : 4u); ++j)
                        bytes[at + j] = uint8_t(delta >> (8u * j));
                    for (unsigned n = 0; n < 16; ++n) {
                        const uint64_t pivot = UINT64_C(1) << (4 * n);
                        const int64_t signed_delta = small ? int8_t(delta) : int32_t(delta);
                        const uint64_t address = pivot + i % 3 - 1 - uint64_t(signed_delta) - length;
                        for (size_t len = 1; len <= bytes.size(); ++len) {
                            auto *code = pages + page - len;
                            memcpy(code, bytes.data(), len);
                            probe.run(code, len, address);
                        }
                    }
                }
            }
            for (unsigned lead = 0; lead < 17; ++lead)
                for (unsigned opcode = 0x10; opcode <= 0x76; ++opcode)
                    for (unsigned mr = 0xc0; mr < 0x100; ++mr) {
                        std::array<uint8_t, 6> bytes{};
                        unsigned count = 0;
                        if (lead)
                            bytes[count++] = (uint8_t)(0x40 + lead - 1);
                        bytes[count++] = 0x0f;
                        bytes[count++] = (uint8_t)opcode;
                        bytes[count++] = (uint8_t)mr;
                        for (unsigned len = 1; len <= count + 1; ++len) {
                            auto *code = pages + page - len;
                            memcpy(code, bytes.data(), len);
                            probe.run(code, len, UINT64_C(0x12028f));
                        }
                    }
            tests += probe.tests;
            valid += probe.valid;
            registers += probe.register_cases / 8;
        }
    }
    if (munmap(pages, page * 2))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " 0\n", tests, valid, registers);
}
