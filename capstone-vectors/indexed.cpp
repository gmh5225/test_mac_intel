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
    constexpr uint32_t displacements[] = {
        0u, 9u, 10u, 15u, 16u, 127u, 128u, 255u, 256u, 0xfffu, 0x1000u,
        0xffffu, 0x10000u, 0xfffffu, 0x100000u, 0xffffffu, 0x1000000u,
        0xfffffffu, 0x10000000u, 0x7fffffffu, 0x80000000u, 0x80000001u,
        0xffffff80u, 0xffffff7fu, 0xfffffff6u, 0xfffffff7u, 0xffffffffu
    };
    for (auto syntax : {CS_OPT_SYNTAX_INTEL, CS_OPT_SYNTAX_ATT}) {
        for (unsigned state = 0; state < 12; ++state) {
            Pair pair(argv[1], argv[2], CS_MODE_32, state % 6, state >= 6);
            for (Api *api : {&pair.a, &pair.b})
                if (api->option(api->handle, CS_OPT_SYNTAX, syntax))
                    throw std::runtime_error("syntax");
            for (unsigned opcode = 0; opcode < 256; ++opcode)
                    for (unsigned modrm = 0; modrm < 256; ++modrm) {
                        const unsigned mod = modrm >> 6, rm = modrm & 7;
                        const bool sib = mod != 3 && rm == 4;
                        for (unsigned sample = 0; sample < std::size(displacements); sample += 3) {
                            const uint8_t index = uint8_t(sample * 13 + modrm + opcode);
                            const bool absolute = !mod && (sib ? (index & 7) == 5 : rm == 5);
                            const unsigned width = mod == 3 ? 0 : mod == 2 || absolute ? 4 : mod == 1;
                            uint8_t bytes[15] = {0x66, 0x0f, uint8_t(opcode), uint8_t(modrm), index};
                            const unsigned offset = 4 + sib;
                            const unsigned length = offset + width + 1;
                            bytes[length-1] = uint8_t(sample * 29 + modrm);
                            const uint32_t value = displacements[sample];
                            for (unsigned i = 0; i < width; ++i)
                                bytes[offset + i] = uint8_t(value >> (i * 8));
                            memcpy(pages + page - length, bytes, length);
                            pair.run(pages + page - length, length, UINT64_MAX - sample);
                            if (sample == 0) {
                                for (unsigned left=0; left<length-1; ++left) {
                                    memcpy(pages + page - left, bytes, left);
                                    pair.run(pages + page - left, left, UINT64_MAX);
                                }
                                memcpy(pages + page - length + 1, bytes, length - 1);
                                pair.run(pages + page - length + 1, length - 1, UINT64_MAX);
                            }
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
