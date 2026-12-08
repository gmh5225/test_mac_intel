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
    uint64_t tests = 0, valid = 0, registers = 0;
    for (bool private_entry : {false, true}) {
        for (unsigned state = 0; state < 6; ++state) {
            Pair probe(argv[1], argv[2], CS_MODE_64, state, private_entry);
            for (unsigned rex = 0x3f; rex < 0x50; ++rex) {
                const bool has_rex = rex != 0x3f;
                for (unsigned mr = 0; mr <= 0xff; ++mr) {
                    for (unsigned family = 0; family < 5; ++family) {
                        std::array<uint8_t, 15> bytes{};
                        size_t size = 0;
                        if (family != 0 && family < 3)
                            bytes[size++] = 0x66;
                        if (has_rex)
                            bytes[size++] = uint8_t(rex);
                        if (family == 0) {
                            bytes[size++] = 0xff;
                        } else {
                            if (family >= 3)
                                bytes[size++] = 0x66;
                            bytes[size++] = 0x0f;
                            bytes[size++] = family & 1 ? 0x6e : 0x7e;
                        }
                        bytes[size++] = uint8_t(mr);
                        bytes[size++] = (mr & 0x10) ? 0x24 : 0x8d;
                        bytes[size++] = 0xff;
                        bytes[size++] = 0x80;
                        bytes[size++] = 0x7f;
                        for (size_t len = 0; len < bytes.size(); ++len) {
                            auto *end = pages + page - len;
                            if (len)
                                memcpy(end, bytes.data(), len);
                            probe.run(end, len, UINT64_C(0xfffffffffffffffe));
                        }
                    }
                }
            }
            tests += probe.tests;
            valid += probe.valid;
            registers += probe.register_cases / 8;
        }
    }
    if (munmap(pages, 2 * page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", tests, valid, registers);
}
