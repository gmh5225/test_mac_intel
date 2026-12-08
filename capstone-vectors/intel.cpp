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
    for (unsigned state = 0; state != 12; ++state) {
        Pair pair(argv[1], argv[2], CS_MODE_64, state % 6, state >= 6);
        auto guarded = [&](const auto &bytes, size_t len, uint64_t target) {
            auto *at = pages + page - len;
            memcpy(at, bytes.data(), len);
            pair.run(at, len, target);
        };
        for (unsigned ext = 0; ext != 9; ++ext)
            for (unsigned opcode : {0x14, 0x15, 0x52, 0x53, 0x5a, 0x5b, 0xc6, 0xe6})
                for (unsigned flags = 0; flags < 256; ++flags)
                    for (unsigned mr = 0xc0; mr < 0x100; ++mr) {
                        const unsigned prefix = ext ? 3 : 2;
                        std::array<uint8_t,12> bytes{};
                        bytes[0] = ext ? 0xc4 : 0xc5;
                        if (ext)
                            bytes[1] = uint8_t(((ext - 1) << 5) | 1);
                        bytes[prefix-1] = uint8_t(flags);
                        bytes[prefix] = uint8_t(opcode);
                        bytes[prefix+1] = uint8_t(mr);
                        bytes[prefix+2] = uint8_t((flags ^ mr) + ext);
                        const unsigned n = prefix + 2 + (opcode == 0xc6);
                        guarded(bytes, n, UINT64_C(0x7ffffffffffffffe));
                        guarded(bytes, n-1, UINT64_C(0xffffffffffffffff));
                    }
        total += pair.tests;
        valid += pair.valid;
        registers += pair.register_cases / 8;
    }
    if (munmap(pages, 2 * page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " 0\n", total, valid, registers);
}
