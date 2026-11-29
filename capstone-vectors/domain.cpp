#include <array>
#include "vex-domain.cpp"

int main(int argc, char **argv) {
    if (argc != 4) return 2;
    Api old(argv[1]), tested(argv[2]);
    if (std::atoi(argv[3])) {
        old.next = old.sym<decltype(old.next)>("cs_disasm_iter");
        tested.next = tested.sym<decltype(tested.next)>("cs_disasm_iter");
    }
    const auto page = sysconf(_SC_PAGESIZE);
    auto *mem = static_cast<uint8_t *>(mmap(nullptr, 2 * page, PROT_READ | PROT_WRITE,
                                             MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (mem == MAP_FAILED || mprotect(mem + page, page, PROT_NONE)) return 3;
    Checks totals;
    for (auto mode : {CS_MODE_16, CS_MODE_32, CS_MODE_64}) {
        Session a(old, CS_ARCH_X86, mode), b(tested, CS_ARCH_X86, mode);
        for (int options = 0; options < 5; ++options) {
            const bool detail = (options & 1) || options == 4;
            for (Session *s : {&a, &b}) {
                s->set(CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF);
                s->set(CS_OPT_SYNTAX, options & 2 ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL);
                s->set(CS_OPT_TEXT, options == 4 ? CS_OPT_OFF : CS_OPT_ON);
            }
            auto visit = [&](const uint8_t *raw, unsigned length) {
                auto *p = mem + page - length;
                if (length) std::memcpy(p, raw, length);
                observe(a, b, p, length, detail, totals);
            };
            for (unsigned map = 1; map <= 3; ++map) for (unsigned op = 0; op < 256; ++op)
            for (unsigned pp = 0; pp < 4; ++pp) for (unsigned ll = 0; ll < 4; ++ll)
            for (unsigned wbit = 0; wbit < 2; ++wbit) {
                const unsigned pick = op + pp + ll + wbit;
                uint8_t raw[] = {0x62, uint8_t(((pick * 0x10) & 0xf0) | map),
                                 uint8_t((wbit << 7) | ((pick & 15) << 3) | 4 | pp),
                                 uint8_t((ll << 5) | (pick & 8)), uint8_t(op),
                                 uint8_t(0xc0 + ((op * 7 + pp) & 63)), 0xff, 0x91};
                visit(raw, sizeof(raw));
                raw[5] &= 0x7f;
                visit(raw, sizeof(raw));
            }
            // Exercise every P2 byte, all 16 high-register combinations, and memory,
            // truncated and normalized forms next to an inaccessible page.
            const uint8_t ops[] = {0x58,0x59,0xdb,0x25,0x54,0x44,0xc2,0x67,0x4d,0xbf,0xb4,0xb5};
            for (unsigned i = 0; i < sizeof(ops); ++i) for (unsigned p2 = 0; p2 <= 255; ++p2)
            for (unsigned extension = 0; extension < 16; ++extension) {
                unsigned map = std::array<unsigned,12>{1,1,1,3,2,3,1,3,2,3,2,2}[i];
                uint8_t raw[] = {0x62, uint8_t((extension << 4) | map),
                                 uint8_t(5 | ((p2 & 15) << 3) | ((extension & 1) << 7)),
                                 uint8_t(p2), ops[i], uint8_t(0xc0 | ((p2 + i) & 63)), 0xe4,
                                 0x81, 0x72, 0x25, 0x39};
                visit(raw, 7);
                visit(raw, (p2 + extension) % 8);
                raw[1] ^= 8;
                visit(raw, 7);
                raw[2] ^= 4;
                raw[5] &= 0x7f;
                visit(raw, sizeof(raw));
                uint8_t prefixed[sizeof(raw) + 2] = {uint8_t(extension & 1 ? 0x67 : 0x64),
                                                       uint8_t(extension & 2 ? 0x66 : 0x67)};
                std::memcpy(prefixed + 2, raw, sizeof(raw));
                visit(prefixed, sizeof(prefixed));
            }
        }
    }
    munmap(mem, 2*page);
    std::printf("%llu %llu %llu\n", (unsigned long long)totals.attempts,
                (unsigned long long)totals.accepted, (unsigned long long)totals.details);
}
