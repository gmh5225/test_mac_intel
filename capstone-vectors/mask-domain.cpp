#define main existing_domain
#include "public-verify.cpp"
#undef main
int main(int argc, char **argv) {
    if (argc != 3) return 2;
    API before(argv[1]), candidate(argv[2]);
    const size_t page = (size_t)sysconf(_SC_PAGESIZE);
    auto *memory = (uint8_t *)mmap(nullptr, page * 2, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0);
    if (memory == MAP_FAILED || mprotect(memory + page, page, PROT_NONE)) return 3;
    for (auto mode : {CS_MODE_32, CS_MODE_64}) {
        Machine a(before, mode, false, false, false), b(candidate, mode, false, false, false);
        for (unsigned opcode : {0x41, 0x42, 0x44, 0x45, 0x46, 0x47, 0x4a, 0x4b, 0x90, 0x91, 0x92, 0x98, 0x99}) for (unsigned prefix = 0; prefix < 256; ++prefix) {
            for (unsigned mr = 0; mr < 256; ++mr) {
                uint8_t bytes[15] = {0xc5, (uint8_t)prefix, (uint8_t)opcode, (uint8_t)mr};
                for (unsigned j = 4; j < sizeof(bytes); ++j) bytes[j] = (uint8_t)random_word();
                for (unsigned length = 0; length <= sizeof(bytes); ++length) {
                    auto *code = memory + page - length;
                    std::memcpy(code, bytes, length);
                    compare(a, b, code, length, false);
                }
            }
        }
    }
    munmap(memory, page * 2);
    std::printf("%llu\n", (unsigned long long)verified);
}

