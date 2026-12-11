#include "guard-intel.h"

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    const size_t page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, page * 2,
        PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page, page, PROT_NONE))
        return 2;
    uint64_t tested = 0, accepted = 0, registers = 0;
    for (unsigned text : {CS_OPT_ON, CS_OPT_OFF}) {
        for (cs_opt_value syntax : {CS_OPT_SYNTAX_INTEL, CS_OPT_SYNTAX_ATT}) {
            for (unsigned state = 0; state != 6; ++state) {
                Pair pair(argv[1], argv[2], CS_MODE_64, state, syntax);
                for (Api *api : {&pair.a, &pair.b}) {
                    if (api->option(api->handle, CS_OPT_TEXT, text))
                        return 2;
                }
                auto check = [&](const auto &bytes, size_t size, uint64_t ip) {
                    auto *at = pages + page - size;
                    memcpy(at, bytes.data(), size);
                    pair.run(at, size, ip);
                };
                for (unsigned opcode = 0; opcode != 256; ++opcode) {
                    for (unsigned param = 0; param != 256; ++param) {
                        const unsigned modrm = (param + opcode * 17) & 255;
                        const uint8_t op = static_cast<uint8_t>(opcode);
                        const uint8_t mr = static_cast<uint8_t>(modrm);
                        const uint8_t aux = static_cast<uint8_t>(param);
                        std::array<uint8_t, 15> vex2{0xc5, aux, op, mr, 0x24, 0x81, 0, 0, 0, 0xff};
                        check(vex2, vex2.size(), UINT64_C(0xfffffffe));
                        check(vex2, 3 + (modrm & 3), UINT64_C(0xfffffffffffffffe));
                        for (unsigned map = 1; map <= 3; ++map) {
                            const uint8_t vex = static_cast<uint8_t>((modrm & 0xe0) | map);
                            std::array<uint8_t, 15> vex3{0xc4, vex, aux, op, mr, 0x24, 0x81, 0, 0, 0, 0xff};
                            check(vex3, vex3.size(), UINT64_C(0xfffffffe));
                            check(vex3, 4 + (modrm & 7), UINT64_C(0xfffffffffffffffe));
                            for (unsigned sample = 0; sample != 4; ++sample) {
                                const uint8_t p0 = static_cast<uint8_t>((modrm & 0xf0) | map);
                                const uint8_t p1 = static_cast<uint8_t>(((modrm * 19) & 0xf8) | 4 | sample);
                                const uint8_t p2 = static_cast<uint8_t>((param * 29 + map * 3 + sample * 61) & 255);
                                std::array<uint8_t, 15> evex{0x62, p0, p1, p2, op, mr, 0x24, 0x81, 0, 0, 0, 0xff};
                                check(evex, evex.size(), UINT64_C(0xfffffffe));
                                check(evex, 5 + (modrm & 7), UINT64_C(0xfffffffffffffffe));
                            }
                        }
                    }
                }
                tested += pair.tests;
                accepted += pair.valid;
                registers += pair.register_cases / 8;
            }
        }
    }
    munmap(pages, page * 2);
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", tested, accepted, registers);
}
