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
            auto compare = [&](const auto &bytes, size_t length) {
                auto *at = pages + page - length;
                memcpy(at, bytes.data(), length);
                probe.run(at, length, UINT64_C(0xfffffffffffffffe));
            };

            // Exercise every legacy opcode with representative registers and
            // each memory addressing class, including a truncated operand.
            for (uint8_t mandatory : {0x00, 0x66, 0xf2, 0xf3}) {
                for (unsigned rex = 0x3f; rex < 0x50; ++rex) {
                    for (unsigned opcode = 0; opcode < 256; ++opcode) {
                        std::array<uint8_t, 14> bytes{};
                        size_t head = 0;
                        if (mandatory)
                            bytes[head++] = mandatory;
                        if (rex != 0x3f)
                            bytes[head++] = uint8_t(rex);
                        bytes[head++] = 0x0f;
                        bytes[head++] = uint8_t(opcode);
                        bytes[head + 2] = 0x7f;
                        bytes[head + 4] = 0xff;
                        bytes[head + 5] = 0x80;
                        for (unsigned mod = 0; mod < 3; ++mod) {
                            for (unsigned rm : {0u, 4u, 5u, 7u}) {
                                bytes[head] = uint8_t(mod << 6 | ((opcode & 7) << 3) | rm);
                                bytes[head + 1] = (opcode & 8) ? 0x24 : 0x65;
                                for (size_t len : {head, head + 1, bytes.size()})
                                    compare(bytes, len);
                            }
                        }
                    }
                }
            }

            for (unsigned flags = 0; flags < 8; ++flags) {
                for (unsigned opcode = 0; opcode < 256; ++opcode) {
                    for (unsigned modrm = 0; modrm < 256; ++modrm) {
                        std::array<uint8_t, 10> bytes{
                            0xc5, uint8_t((modrm & 1 ? 0x78 : 0xf8) | flags),
                            uint8_t(opcode), uint8_t(modrm),
                            uint8_t((opcode & 1) ? 0x24 : 0x78), 0x7f, 0xff, 0x80, 0x80
                        };
                        compare(bytes, (modrm & 1) ? 10 : 4);
                    }
                }
            }

            for (unsigned opcode : {0x12u, 0x13u, 0x16u, 0x17u, 0x6eu, 0x7eu}) {
                for (unsigned rex = 0x3f; rex < 0x50; ++rex) {
                    for (unsigned mod = 0; mod < 3; ++mod) {
                        std::array<uint8_t, 11> bytes{};
                        size_t head = 0;
                        bytes[head++] = 0x66;
                        if (rex != 0x3f)
                            bytes[head++] = uint8_t(rex);
                        bytes[head++] = 0x0f;
                        bytes[head++] = uint8_t(opcode);
                        bytes[head] = uint8_t(mod << 6 | 0x3c);
                        for (unsigned sib = 0; sib < 256; ++sib) {
                            bytes[head + 1] = uint8_t(sib);
                            bytes[head + 2] = (sib & 1) ? 0x80 : 0x7f;
                            bytes[head + 3] = (sib & 2) ? 0xff : 0;
                            bytes[head + 4] = (sib & 4) ? 0x55 : 0;
                            bytes[head + 5] = (sib & 8) ? 0x80 : 0x7f;
                            for (size_t len = 1; len <= bytes.size(); ++len)
                                compare(bytes, len);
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
