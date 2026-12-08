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
            const uint8_t sse[] = {0x10, 0x11, 0x28, 0x29, 0x54, 0x55, 0x56, 0x57};
            const uint8_t vex[] = {0x10, 0x11, 0x28, 0x29, 0x54, 0x55, 0x56, 0x57,
                                   0x58, 0x59, 0x5c, 0x5d, 0x5e, 0x5f, 0x6f, 0x7f,
                                   0x12, 0x13, 0x16, 0x17, 0x6e, 0x7e};
            for (bool vex2 : {false, true}) {
                for (unsigned prefix = 0; prefix < (vex2 ? 4u : 17u); ++prefix) {
                    for (uint8_t opcode : (vex2 ? std::vector<uint8_t>(vex, vex + sizeof(vex)) :
                                                 std::vector<uint8_t>(sse, sse + sizeof(sse)))) {
                        std::array<uint8_t, 10> bytes{};
                        size_t head = 0;
                        if (vex2) {
                            bytes[head++] = 0xc5;
                            bytes[head++] = uint8_t(0x78 | ((prefix & 2) << 6) | (prefix & 1));
                        } else {
                            if (prefix)
                                bytes[head++] = uint8_t(0x3f + prefix);
                            bytes[head++] = 0x0f;
                        }
                        bytes[head++] = opcode;
                        for (unsigned mod = 0; mod < 3; ++mod) {
                            for (unsigned reg : {0u, 7u}) {
                                bytes[head] = uint8_t((mod << 6) | (reg << 3) | 4);
                                for (unsigned sib = 0; sib < 256; ++sib) {
                                    bytes[head + 1] = uint8_t(sib);
                                    bytes[head + 2] = (sib & 1) ? 0x80 : 0x7f;
                                    bytes[head + 3] = (sib & 2) ? 0xff : 0;
                                    bytes[head + 4] = (sib & 4) ? 0x55 : 0;
                                    bytes[head + 5] = (sib & 8) ? 0x80 : 0x7f;
                                    for (size_t len = 1; len <= bytes.size(); ++len) {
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
            tests += probe.tests;
            valid += probe.valid;
            registers += probe.register_cases / 8;
        }
    }
    if (munmap(pages, page * 2))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", tests, valid, registers);
}
