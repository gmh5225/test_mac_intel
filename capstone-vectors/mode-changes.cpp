#define main other_main
#include "compare.cpp"
#undef main

int main(int argc, char **argv) {
    if (argc != 3) return 2;
    Api baseline(argv[1]), candidate(argv[2]);
    Session before(baseline, CS_ARCH_X86, CS_MODE_32), after(candidate, CS_ARCH_X86, CS_MODE_32);
    auto left = baseline.sym<decltype(baseline.next)>("measure_fixed32");
    auto right = candidate.sym<decltype(candidate.next)>("measure_fixed32");
    uint64_t attempts = 0, decoded = 0;
    for (auto mode : {CS_MODE_64, CS_MODE_16, CS_MODE_32, CS_MODE_16, CS_MODE_64, CS_MODE_32}) {
        for (auto *s : {&before, &after}) s->set(CS_OPT_MODE, mode);
        for (int config = 0; config < 8; ++config) {
            for (auto *s : {&before, &after}) {
                s->set(CS_OPT_TEXT, (config & 1) ? CS_OPT_OFF : CS_OPT_ON);
                s->set(CS_OPT_DETAIL, (config & 2) ? CS_OPT_ON : CS_OPT_OFF);
                s->set(CS_OPT_SYNTAX, (config & 4) ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL);
            }
            for (unsigned op = 0; op < 256; ++op) for (unsigned extra : {0U, 0x24U, 0x45U, 0x80U, 0xc1U, 0xffU}) {
                uint8_t bytes[15] = {uint8_t(op), uint8_t(extra), 0x44, 0x24, 0x80, 0xa5, 0x11, 0x66};
                for (size_t n : {size_t(0), size_t(1), size_t(2), sizeof bytes}) {
                    cs_insn x{}, y{};
                    cs_detail dx{}, dy{};
                    std::memset(&x, 0xa5, sizeof(x));
                    x.illegal = x.is_alias = x.usesAliasDetails = false;
                    std::memcpy(&y, &x, sizeof(y));
                    std::memset(&dx, 0x69, sizeof(dx));
                    std::memcpy(&dy, &dx, sizeof(dy));
                    x.detail = config & 2 ? &dx : nullptr;
                    y.detail = config & 2 ? &dy : nullptr;
                    const uint8_t *p = bytes, *q = bytes;
                    size_t m = n, l = n;
                    uint64_t ip = UINT64_MAX - 3, pc = ip;
                    bool a = left(before.h, &p, &m, &ip, &x);
                    bool b = right(after.h, &q, &l, &pc, &y);
                    check(a == b && p == q && m == l && ip == pc && baseline.error(before.h) == candidate.error(after.h), "live mode and cursor");
                    check(x.detail == (config & 2 ? &dx : nullptr) && y.detail == (config & 2 ? &dy : nullptr), "detail ownership");
                    x.detail = y.detail = nullptr;
                    check(!std::memcmp(&x,&y,sizeof(x)) && !std::memcmp(&dx,&dy,sizeof(dx)), "live mode full record");
                    ++attempts; decoded += a;
                }
            }
        }
    }
    std::printf("%" PRIu64 " %" PRIu64 "\n", attempts, decoded);
}

