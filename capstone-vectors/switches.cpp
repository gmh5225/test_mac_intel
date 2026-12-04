#include "switch-observe.cpp"
#include <capstone/x86.h>

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    Api stock(argv[1]), candidate(argv[2]);
    stock.next = stock.sym<decltype(stock.next)>("cs_disasm_iter");
    candidate.next = candidate.sym<decltype(candidate.next)>("cs_disasm_iter");
    Session left(stock, CS_ARCH_X86, CS_MODE_16);
    Session right(candidate, CS_ARCH_X86, CS_MODE_16);
    const std::vector<std::vector<uint8_t>> words{
        {0x90}, {0x48,0x89,0xe5}, {0x8b,0x44,0x88,0x7f},
        {0xc4,0xe3,0x69,0x4b,0xda,0x9f}, {0xc5,0xf8,0x77},
        {0x62,0xf1,0x7c,0x48,0x58,0xc1}, {0xe9,0x80,0,0,0},
        {0x66,0x48,0xd9,0x30}, {0xf0,0x90}, {0x0f}
    };
    Checks counts;
    cs_opt_mnem rename{X86_INS_NOP, "custom-nop"};
    cs_opt_mnem reset{X86_INS_NOP, nullptr};
    auto both = [&](cs_opt_type type, size_t val) {
        left.set(type, val);
        right.set(type, val);
    };
    for (unsigned bit = 0; bit != 9; ++bit) {
        const cs_mode modes[]{CS_MODE_16, CS_MODE_32, CS_MODE_64,
            cs_mode(CS_MODE_64 | CS_MODE_X86_AMD), CS_MODE_32, CS_MODE_16, CS_MODE_64,
            cs_mode(CS_MODE_32 | CS_MODE_X86_INTEL), CS_MODE_64};
        both(CS_OPT_MODE, modes[bit]);
        for (unsigned state = 0; state < 64; ++state) {
            const unsigned options = state ^ (state >> 1);
            both(CS_OPT_SKIPDATA, options & 1 ? CS_OPT_ON : CS_OPT_OFF);
            both(CS_OPT_TEXT, options & 2 ? CS_OPT_ON : CS_OPT_OFF);
            both(CS_OPT_DETAIL, options & 4 ? CS_OPT_ON : CS_OPT_OFF);
            const cs_opt_value syntaxes[]{CS_OPT_SYNTAX_INTEL, CS_OPT_SYNTAX_ATT, CS_OPT_SYNTAX_MASM, CS_OPT_SYNTAX_DEFAULT};
            both(CS_OPT_SYNTAX, syntaxes[((options >> 3) & 1) | ((options >> 4) & 2)]);
            both(CS_OPT_MNEMONIC, reinterpret_cast<size_t>(options & 16 ? &rename : &reset));
            const size_t invalid = CS_MODE_32 | CS_MODE_X86_AMD | CS_MODE_X86_INTEL;
            check(stock.option(left.h, CS_OPT_MODE, invalid) == CS_ERR_OPTION &&
                  candidate.option(right.h, CS_OPT_MODE, invalid) == CS_ERR_OPTION, "failed mode");
            check(stock.option(left.h, CS_OPT_SYNTAX, 0xffff) == CS_ERR_OPTION &&
                  candidate.option(right.h, CS_OPT_SYNTAX, 0xffff) == CS_ERR_OPTION, "failed syntax");
            for (const auto &word : words)
                for (unsigned n = 0; n <= word.size(); ++n)
                    for (bool storage : {false, true}) {
                        // A detailed handle requires allocated storage. A non-detailed
                        // handle can retain storage allocated before an option change.
                        if (options & 4 && !storage)
                            continue;
                        observe(left, right, word.data(), n, storage, counts);
                    }
        }
    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",
                counts.attempts, counts.accepted, counts.details);
}
