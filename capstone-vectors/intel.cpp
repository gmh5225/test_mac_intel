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
            for (uint8_t mandatory : {0x66}) {
                for (uint8_t opcode : {0x12, 0x13, 0x16, 0x17, 0x6e, 0x7e}) {
                    for (unsigned rex = 0x3f; rex < 0x50; ++rex) {
                        std::array<uint8_t, 11> bytes{};
                        size_t head = 0;
                        bytes[head++] = mandatory;
                        if (rex != 0x3f)
                            bytes[head++] = uint8_t(rex);
                        bytes[head++] = 0x0f;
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
