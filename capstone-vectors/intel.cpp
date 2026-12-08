#include "guard-intel.h"

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    const auto page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, 2 * page, PROT_READ | PROT_WRITE,
                                             MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page, page, PROT_NONE))
        return 2;

    constexpr unsigned mandatory[] = {0, 0x66, 0xf2, 0xf3};
    constexpr uint32_t values[] = {0, 9, 10, 127, 128, 129, 0x80000000, 0x7fffffff, 0xffffffff};
    uint64_t total = 0, valid = 0, registers = 0;
    for (unsigned state = 0; state < 12; ++state) {
        Pair pair(argv[1], argv[2], CS_MODE_64, state % 6, state >= 6);
        for (unsigned prefix : mandatory)
            for (unsigned rex = 0x3f; rex <= 0x4f; ++rex)
                for (unsigned opcode = 0x10; opcode <= 0x11; ++opcode)
                    for (unsigned mr = 0; mr < 256; ++mr) {
                        std::array<uint8_t, 15> bytes{};
                        unsigned header = 0;
                        if (prefix)
                            bytes[header++] = uint8_t(prefix);
                        if (rex != 0x3f)
                            bytes[header++] = uint8_t(rex);
                        bytes[header++] = 0x0f;
                        bytes[header++] = uint8_t(opcode);
                        bytes[header++] = uint8_t(mr);
                        const bool sib = (mr & 0xc7) < 0xc0 && (mr & 7) == 4;
                        for (unsigned s = 0; s < (sib ? 256u : 1u); ++s) {
                            unsigned end = header;
                            if (sib)
                                bytes[end++] = uint8_t(s);
                            const unsigned mode = mr >> 6;
                            const bool bare = mode == 0 && ((mr & 7) == 5 || (sib && (s & 7) == 5));
                            const unsigned disp = mode == 3 ? 0 : mode == 2 || bare ? 4 : mode;
                            const uint32_t v = values[(state + rex + opcode + mr + s) % std::size(values)];
                            for (unsigned i = 0; i < disp; ++i)
                                bytes[end++] = uint8_t(v >> (8 * i));
                            for (unsigned count : {header - 1, end - 1, end, end + 1}) {
                                auto *at = pages + page - count;
                                memcpy(at, bytes.data(), count);
                                pair.run(at, count, mr & 1 ? UINT64_MAX : UINT64_C(0x7ffffffffffffffe));
                            }
                        }
                    }
        total += pair.tests;
        valid += pair.valid;
        registers += pair.register_cases / 8;
    }
    if (munmap(pages, 2 * page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " 0\n", total, valid, registers);
}
