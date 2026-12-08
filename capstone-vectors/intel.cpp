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
            const uint8_t forms[][2] = {
                {0x7a, 0x7e}, {0x79, 0xd6},
                {0x78, 0x10}, {0x78, 0x11},
                {0x79, 0x10}, {0x79, 0x11},
            };
            for (const auto &form : forms) {
                for (unsigned encoding = 0; encoding < 16; ++encoding) {
                    for (bool vex2 : {false, true}) {
                        std::array<uint8_t, 10> bytes{};
                        size_t head = 0;
                        const unsigned ext = encoding & 7;
                        const unsigned high = encoding & 8;
                        bytes[head++] = vex2 ? 0xc5 : 0xc4;
                        if (!vex2)
                            bytes[head++] = uint8_t(0xe1 ^ (ext << 5));
                        bytes[head++] = uint8_t(form[0] ^
                            (vex2 ? (0x80 ^ ((ext & 4) << 5)) | high : (high << 4)));
                        bytes[head++] = form[1];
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
