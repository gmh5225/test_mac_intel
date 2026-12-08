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
    uint64_t total = 0, valid = 0, registers = 0;
    static const uint8_t opcodes[] = {0x10, 0x11, 0x28, 0x29, 0x70, 0xc2, 0xc6};
    for (bool att : {false, true}) {
      for (unsigned state = 0; state != 12; ++state) {
        const auto syntax = att ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL;
        Pair pair(argv[1], argv[2], CS_MODE_32, state % 6, state >= 6);
        for (Api *s : {&pair.a, &pair.b})
            if (s->option(s->handle, CS_OPT_SYNTAX, syntax))
                throw std::runtime_error("syntax");
        for (unsigned prefix : {0, 0x66, 0xf2, 0xf3})
            for (unsigned opcode : opcodes)
                for (unsigned mr = 0; mr < 256; ++mr)
                    for (unsigned value = 0; value != 256; ++value) {
                        const unsigned mod = mr >> 6, rm = mr & 7;
                        const bool indexed = mod != 3 && rm == 4;
                        const unsigned sib = (value * 13 + opcode) & 255;
                        const bool absolute = !mod && (indexed ? (sib & 7) == 5 : rm == 5);
                        const unsigned disp = mod == 2 || absolute ? 4 : mod == 1;
                        const bool imm = opcode == 0x70 || opcode == 0xc2 || opcode == 0xc6;
                        std::array<uint8_t,16> bytes{};
                        unsigned j = 0;
                        if (prefix)
                            bytes[j++] = uint8_t(prefix);
                        bytes[j++] = 0x0f;
                        bytes[j++] = uint8_t(opcode);
                        bytes[j++] = uint8_t(mr);
                        if (indexed)
                            bytes[j++] = uint8_t(sib);
                        for (unsigned i = 0; i < disp; ++i)
                            bytes[j++] = uint8_t((value + i * 113) ^ mr);
                        if (imm)
                            bytes[j++] = uint8_t(value);

                        memcpy(pages + page - j, bytes.data(), j);
                        pair.run(pages + page - j, j, UINT64_C(0x7ffffffffffffffe));
                        if (value % 16 == 0) {
                            memcpy(pages + page - j + 1, bytes.data(), j - 1);
                            pair.run(pages + page - j + 1, j - 1, UINT64_C(0xffffffffffffffff));
                        }
                    }
        total += pair.tests;
        valid += pair.valid;
        registers += pair.register_cases / 8;
      }
    }
    if (munmap(pages, 2 * page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " 0\n", total, valid, registers);
}
