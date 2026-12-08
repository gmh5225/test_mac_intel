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

    const uint32_t displacements[] = {0, 127, 128, 0xffff8000u,
                                       0x7fffffffu, 0x80000000u, 0xffffffffu};
    uint64_t total = 0, valid = 0, registers = 0;
    for (unsigned state = 0; state != 12; ++state) {
        Pair pair(argv[1], argv[2], CS_MODE_64, state % 6, state >= 6);
        auto guarded = [&](const auto &bytes, size_t len, uint64_t target) {
            auto *at = pages + page - len;
            memcpy(at, bytes.data(), len);
            return pair.run(at, len, target);
        };
        for (unsigned rex = 0; rex != 17; ++rex)
            for (unsigned opcode : {0x10, 0x11, 0x28, 0x29})
                for (unsigned mod = 0; mod != 4; ++mod)
                    for (unsigned reg = 0; reg != 8; ++reg)
                        for (unsigned sib = 0; sib != 256; ++sib) {
                            std::array<uint8_t, 12> bytes{};
                            if (rex)
                                bytes[0] = uint8_t(0x3f + rex);
                            const unsigned at = rex != 0;
                            bytes[at] = 0x0f;
                            bytes[at + 1] = uint8_t(opcode);
                            bytes[at + 2] = uint8_t((mod << 6) | (reg << 3) | 4);
                            if (mod != 3)
                                bytes[at + 3] = uint8_t(sib);
                            const unsigned head = at + 3 + (mod != 3);
                            const unsigned width = mod == 1 ? 1 :
                                (mod == 2 || (mod == 0 && (sib & 7) == 5)) ? 4 : 0;
                            const uint32_t disp = displacements[(sib + opcode + reg + rex) % 7];
                            for (unsigned i = 0; i < width; ++i)
                                bytes[head + i] = uint8_t(disp >> (8 * i));
                            guarded(bytes, head + width, UINT64_C(0x7ffffffffffffffe));
                            guarded(bytes, head + width - 1, UINT64_C(0xffffffffffffffff));
                        }
        total += pair.tests;
        valid += pair.valid;
        registers += pair.register_cases / 8;
    }
    if (munmap(pages, 2 * page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " 0\n", total, valid, registers);
}
