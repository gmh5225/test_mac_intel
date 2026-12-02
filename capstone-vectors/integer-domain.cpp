#define main original_compare_main
#include "fixed-compare.cpp"
#undef main

struct Totals {
    uint64_t attempts{}, decoded{}, mulx{}, implicit{};
};

static void check_record(Session &a, Session &b, uint8_t *end,
                         const uint8_t *bytes, size_t length, unsigned config, Totals &totals) {
    uint8_t *buffer = end - length;
    std::memcpy(buffer, bytes, length);
    const uint8_t *input[2] = {buffer, buffer};
    size_t left[2] = {length, length};
    uint64_t pc[2] = {UINT64_MAX - 3, UINT64_MAX - 3};
    bool ok[2];
    cs_insn out[2];
    cs_detail detail[2];
    for (unsigned k = 0; k != 2; ++k) {
        auto &s = k ? b : a;
        std::memset(&out[k], 0x5a, sizeof(out[k]));
        std::memset(&detail[k], 0x5a, sizeof(detail[k]));
        out[k].illegal = out[k].is_alias = out[k].usesAliasDetails = false;
        out[k].detail = (config & 1) ? &detail[k] : nullptr;
        ok[k] = s.api.next(s.h, &input[k], &left[k], &pc[k], &out[k]);
        check(out[k].detail == ((config & 1) ? &detail[k] : nullptr), "detail owner");
        out[k].detail = nullptr;
    }
    if (ok[0] != ok[1] || input[0] != input[1] || left[0] != left[1] || pc[0] != pc[1] ||
        a.api.error(a.h) != b.api.error(b.h) || std::memcmp(out, out + 1, sizeof(cs_insn)) ||
        std::memcmp(detail, detail + 1, sizeof(cs_detail))) {
        std::fprintf(stderr, "difference config=%u bytes=%02x %02x %02x %02x %02x length=%zu |%s %s|%s %s|\n",
                     config, bytes[0], bytes[1], bytes[2], bytes[3], bytes[4], length,
                     out[0].mnemonic, out[0].op_str, out[1].mnemonic, out[1].op_str);
        std::exit(6);
    }
    ++totals.attempts;
    totals.decoded += ok[0];
    if (ok[0] && out[0].id == X86_INS_MULX) {
        ++totals.mulx;
        if (config & 1) {
            check(detail[0].regs_read_count == 1, "MULX implicit input");
            check(detail[0].regs_read[0] == X86_REG_EDX || detail[0].regs_read[0] == X86_REG_RDX,
                  "MULX implicit input width");
            ++totals.implicit;
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 3 && argc != 4)
        return 2;
    Api ref(argv[1]), trial(argv[2]);
    size_t page = sysconf(_SC_PAGESIZE);
    auto *p = static_cast<uint8_t *>(mmap(nullptr, 2 * page, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0));
    check(p != MAP_FAILED && !mprotect(p + page, page, PROT_NONE), "guard");
    Totals totals;
    if (argc == 4) {
        Session a(ref, CS_ARCH_X86, CS_MODE_64), b(trial, CS_ARCH_X86, CS_MODE_64);
        a.set(CS_OPT_DETAIL, CS_OPT_ON);
        b.set(CS_OPT_DETAIL, CS_OPT_ON);
        const uint8_t mulx[] = {0xc4, 0xe2, 0xcb, 0xf6, 0xd3};
        check_record(a, b, p + page, mulx, sizeof(mulx), 1, totals);
        return 0;
    }
    for (auto bits : {CS_MODE_64, CS_MODE_32, CS_MODE_16}) {
        const char *symbol = bits == CS_MODE_64 ? "measure_fixed_iterator" :
                             bits == CS_MODE_32 ? "measure_fixed32" : "cs_disasm_iter";
        ref.next = ref.sym<decltype(ref.next)>(symbol);
        trial.next = trial.sym<decltype(trial.next)>(symbol);
        for (unsigned config = 0; config < 8; ++config) {
            Session a(ref, CS_ARCH_X86, bits), b(trial, CS_ARCH_X86, bits);
            cs_opt_mnem name{X86_INS_MULX, "unsigned_product"};
            for (auto *s : {&a, &b}) {
                s->set(CS_OPT_DETAIL, (config & 1) ? CS_OPT_ON : CS_OPT_OFF);
                if (config == 2 || config == 3)
                    s->set(CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT);
                if (config == 4 || config == 5)
                    s->set(CS_OPT_MNEMONIC, reinterpret_cast<size_t>(&name));
                if (config == 6)
                    s->set(CS_OPT_TEXT, CS_OPT_OFF);
                if (config == 7)
                    s->set(CS_OPT_UNSIGNED, CS_OPT_ON);
            }
            for (unsigned opcode : {0xf5u, 0xf6u, 0xf7u}) {
                if (bits != CS_MODE_16 && config < 2) {
                    for (unsigned flags = 0; flags != 256; ++flags)
                        for (unsigned ext = 0; ext != 8; ++ext)
                            for (unsigned mr = 0xc0; mr != 256; ++mr) {
                                uint8_t bytes[] = {0xc4, uint8_t(ext * 32 + 2), uint8_t(flags), uint8_t(opcode), uint8_t(mr)};
                                check_record(a, b, p + page, bytes, sizeof(bytes), config, totals);
                            }
                }
                for (unsigned map = 0; map < 32; ++map)
                    for (unsigned key = 0; key < 16; ++key)
                        for (unsigned mr : {0u, 4u, 5u, 0x44u, 0x84u, 0xc0u, 0xd3u, 0xffu}) {
                            uint8_t bytes[] = {0xc4, uint8_t((((mr ^ key) & 7) << 5) | map),
                                              uint8_t(((key & 8) << 4) | ((mr & 15) << 3) | (key & 7)),
                                              uint8_t(opcode), uint8_t(mr), 0x25, 0x11, 0x22, 0x33, 0x44};
                            for (size_t length = 0; length <= sizeof(bytes); ++length)
                                check_record(a, b, p + page, bytes, length, config, totals);
                        }
            }
        }
    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",
                totals.attempts, totals.decoded, totals.mulx, totals.implicit);
    return munmap(p, 2 * page) != 0;
}
