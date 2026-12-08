#include "guard-intel.h"

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    const size_t page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, 2 * page, PROT_READ | PROT_WRITE,
                                             MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page, page, PROT_NONE))
        return 2;

    constexpr struct { unsigned map, opcode; bool immediate; } forms[] = {
        {1, 0x54, false}, {1, 0x58, false}, {1, 0x59, false}, {1, 0x5c, false},
        {1, 0xd4, false}, {1, 0xdb, false}, {1, 0xef, false}, {1, 0xfe, false},
        {2, 0x5a, false}, {2, 0x7f, false}, {2, 0xb4, false}, {2, 0xb5, false},
        {3, 0x25, true}, {3, 0x38, true},
    };
    constexpr unsigned flags[] = {0, 1, 0x10, 0x81};
    constexpr uint32_t disp_values[] = {
        0, 9, 10, 127, 128, UINT32_C(0x80000000), UINT32_C(0x7fffffff), UINT32_MAX};
    uint64_t total = 0, valid = 0, registers = 0;
    for (unsigned state = 0; state < 6; ++state) {
        Pair pair(argv[1], argv[2], CS_MODE_64, state % 2 ? 4 : 0, false);
        for (auto *api : {&pair.a, &pair.b})
            if (api->option(api->handle, CS_OPT_TEXT, CS_OPT_OFF) ||
                api->option(api->handle, CS_OPT_SYNTAX, state % 3 ? CS_OPT_SYNTAX_INTEL : CS_OPT_SYNTAX_ATT))
                return 3;
        for (unsigned ext = 0; ext < 16; ++ext)
            for (unsigned wpp = 0; wpp < 8; ++wpp)
                for (unsigned ll = 0; ll < 4; ++ll)
                    for (unsigned options : flags)
                        for (const auto &form : forms)
                            for (unsigned mr = 0; mr < 256; ++mr) {
                                const unsigned mod = mr >> 6, rm = mr & 7;
                                const unsigned source = state % 3 == 2 ? (mr + ext) & 31 : 0;
                                const bool sib = mod != 3 && rm == 4;
                                const uint8_t sib_byte = (mr & 8) ? 0x9d : 0x24;
                                const bool bare = !mod && (rm == 5 || (sib && (sib_byte & 7) == 5));
                                const unsigned disp = mod == 3 ? 0 : mod == 2 || bare ? 4 : mod;
                                const unsigned full = 6 + sib + disp + unsigned(form.immediate);
                                const uint64_t address = mr & 1 ? UINT64_MAX : UINT64_C(0x7ffffffffffffffe);
                                std::array<uint8_t, 15> bytes{
                                    0x62, uint8_t((0xf0 | form.map) ^ (ext << 4)),
                                    uint8_t(((wpp & 4) << 5) | ((~source & 15) << 3) | 4 | (wpp & 3)),
                                    uint8_t((ll << 5) | ((~source & 16) >> 1) | options),
                                    uint8_t(form.opcode), uint8_t(mr),
                                };
                                if (sib)
                                    bytes[6] = sib_byte;
                                if (form.immediate)
                                    bytes[full - 1] = uint8_t(mr + ext + state);
                                const auto value = disp_values[(mr + ext + ll + state) % std::size(disp_values)];
                                for (unsigned j = 0; j < disp; ++j)
                                    bytes[6 + sib + j] = uint8_t(value >> (8 * j));
                                for (unsigned len : {5u, full - 1, full}) {
                                    auto *at = pages + page - len;
                                    memcpy(at, bytes.data(), len);
                                    pair.run(at, len, address);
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
