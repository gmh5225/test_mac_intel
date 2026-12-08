#include "guard-intel.h"

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    const size_t page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, 2 * page,
                    PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page, page, PROT_NONE))
        return 2;

    uint64_t tests = 0, valid = 0, registers = 0;
    for (bool private_entry : {false, true}) {
        for (unsigned state = 0; state < 6; ++state) {
            Pair probe(argv[1], argv[2], CS_MODE_64, state, private_entry);
            const auto check = [&](const std::array<uint8_t, 15> &bytes, unsigned len) {
                auto *at = pages + page - len;
                memcpy(at, bytes.data(), len);
                probe.run(at, len, UINT64_C(0xfffffffffffffffe));
            };
            for (unsigned packed : {0x04u, 0x85u, 0x06u, 0x87u}) {
                for (unsigned p0 : {0xf1u, 0xd1u, 0xb1u, 0x91u, 0xe1u,
                                    0x71u, 0xf2u, 0xf9u, 0x81u}) {
                    for (unsigned p2 : {0u, 8u, 16u, 24u, 32u, 56u, 64u, 72u,
                                        80u, 88u, 96u, 120u, 136u, 73u, 89u, 95u}) {
                        for (unsigned mr = 0xc0; mr <= 0xff; mr += 3) {
                            std::array<uint8_t,15> bytes = {
                                0x62, uint8_t(p0), uint8_t(packed | ((mr & 15) << 3)),
                                uint8_t(p2), 0xc2, uint8_t(mr), uint8_t((mr + p0) & 31),
                            };
                            check(bytes, 6);
                            check(bytes, 7);
                            bytes[6] |= 32;
                            check(bytes, 7);
                        }
                    }
                }
            }
            for (unsigned w : {0x04u, 0x85u}) {
                for (unsigned p0 : {0xf1u, 0xb1u, 0xd1u, 0x91u}) {
                    for (unsigned p2 : {0x40u, 0x48u, 0x10u, 0x18u, 0x59u}) {
                        for (unsigned mr : {0x10u, 0x70u, 0x05u, 0x84u, 0x80u,
                                            0xc0u, 0xc7u, 0xebu, 0xffu}) {
                            for (unsigned pred = 0; pred < 256; ++pred) {
                                std::array<uint8_t,15> bytes = {
                                    0x62, uint8_t(p0), uint8_t(w | 0x28),
                                    uint8_t(p2), 0xc2, uint8_t(mr), uint8_t(pred),
                                };
                                if (mr < 0xc0) {
                                    bytes[6] = 0x24;
                                    bytes[7] = 0xd0;
                                    bytes[8] = 0xef;
                                    bytes[9] = 0xff;
                                    bytes[10] = 0xff;
                                    bytes[11] = uint8_t(pred);
                                }
                                check(bytes, pred < 32 ? 1 + (pred % 7) : 7);
                                check(bytes, 7 + (pred % 8));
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
    if (munmap(pages, 2 * page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", tests, valid, registers);
}
