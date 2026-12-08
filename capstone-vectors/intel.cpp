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
            for (uint8_t opcode : {0x80, 0x83}) {
                for (unsigned rex = 0x3f; rex < 0x50; ++rex) {
                    for (unsigned modrm = 0; modrm < 256; ++modrm) {
                        const unsigned rm = modrm & 7, mod = modrm >> 6;
                        unsigned sib_cases = mod != 3 && rm == 4 && (modrm & 0x38) == 0x38 ? 256 : 1;
                        for (unsigned sib = 0; sib < sib_cases; ++sib) {
                            std::array<uint8_t, 9> bytes{};
                            size_t head = 0;
                            if (rex != 0x3f)
                                bytes[head++] = uint8_t(rex);
                            bytes[head++] = opcode;
                            bytes[head++] = uint8_t(modrm);
                            if (mod != 3 && rm == 4)
                                bytes[head++] = uint8_t(sib);
                            const unsigned disp = mod == 2 || (!mod && (rm == 5 || (rm == 4 && (sib & 7) == 5))) ?
                                                  4 : mod == 1 ? 1 : 0;
                            for (unsigned i = 0; i < disp; ++i)
                                bytes[head++] = ((sib & (1 << i)) ? 0x80 : 0x7f);
                            constexpr uint8_t Immediates[] = {0, 7, 10, 15, 0x7f, 0x80, 0xef, 0xff};
                            for (const auto immediate : Immediates) {
                                bytes[head] = immediate;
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
            tests += probe.tests;
            valid += probe.valid;
            registers += probe.register_cases / 8;
        }
    }
    if (munmap(pages, page * 2))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", tests, valid, registers);
}
