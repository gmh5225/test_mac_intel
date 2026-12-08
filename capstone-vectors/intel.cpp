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
    for (bool att : {false, true}) {
      for (unsigned state = 0; state != 12; ++state) {
        const auto syntax = att ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL;
        Pair pair(argv[1], argv[2], CS_MODE_32, state % 6, state >= 6);
        for (Api *s : {&pair.a, &pair.b})
            if (s->option(s->handle, CS_OPT_SYNTAX, syntax))
                throw std::runtime_error("syntax");
        for (unsigned operation = 0; operation < 5; ++operation)
            for (unsigned mr = 0; mr < 256; ++mr)
                for (unsigned sib = 0; sib < 256; ++sib) {
                    const unsigned mod = mr >> 6, rm = mr & 7;
                    const bool indexed = mod < 3 && rm == 4;
                    const bool absolute = !mod && (indexed ? (sib & 7) == 5 : rm == 5);
                    const unsigned header = operation ? 4 : 3;
                    const unsigned n = header + indexed + (mod == 2 || absolute ? 4 : mod == 1);
                    std::array<uint8_t,16> bytes{};
                    unsigned j = 0;
                    if (operation)
                        bytes[j++] = uint8_t(0xf2 | ((operation - 1) >> 1));
                    bytes[j++] = 0x0f;
                    bytes[j++] = operation ? uint8_t(0x10 | ((operation - 1) & 1)) : 0x18;
                    bytes[j++] = uint8_t(mr);
                    if (indexed)
                        bytes[j++] = uint8_t(sib);
                    for (; j < n; ++j)
                        bytes[j] = uint8_t(sib ^ (j * 121 + mr));
                    memcpy(pages + page - n, bytes.data(), n);
                    pair.run(pages + page - n, n, UINT64_C(0x7ffffffffffffffe));
                    if (indexed || sib == 0) {
                        memcpy(pages + page - n + 1, bytes.data(), n - 1);
                        pair.run(pages + page - n + 1, n - 1, UINT64_C(0xffffffffffffffff));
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
