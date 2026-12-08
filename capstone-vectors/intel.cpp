#include "guard-intel.h"

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    size_t page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *memory = static_cast<uint8_t *>(mmap(nullptr, 2 * page,
        PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (memory == MAP_FAILED || mprotect(memory + page, page, PROT_NONE))
        return 2;
    uint64_t total = 0, valid = 0, registers = 0;
    for (cs_mode mode : {CS_MODE_32, CS_MODE_64})
        for (unsigned state = 0; state != (mode == CS_MODE_64 ? 12u : 6u); ++state) {
            Pair pair(argv[1], argv[2], mode, state % 6, state >= 6);
            for (unsigned rex = 0; rex != 17; ++rex)
                for (unsigned opcode = 0; opcode != 256; ++opcode)
                    for (unsigned mr = 0; mr != 256; ++mr) {
                        const unsigned lead = rex != 0;
                        std::array<uint8_t,15> bytes{0,0,0,0,6,0x24,0xde,0xad,0xbe,0xef,0,0,0,0,0};
                        if (rex)
                            bytes[0] = uint8_t(0x3f + rex);
                        bytes[lead] = uint8_t(opcode);
                        bytes[lead + 1] = uint8_t(mr);
                        const unsigned size = (mr & 1) ? 15 : lead + 2;
                        memcpy(memory + page - size, bytes.data(), size);
                        pair.run(memory + page - size, size, UINT64_C(0x7ffffffffffffffe));
                    }
            total += pair.tests;
            valid += pair.valid;
            registers += pair.register_cases / 8;
        }
    if (munmap(memory, 2 * page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " 0\n", total, valid, registers);
}
