#include <capstone/capstone.h>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <vector>

int main(int argc, char **argv)
{
    if (argc != 3) return 1;
    std::ifstream input(argv[1], std::ios::binary), spans(argv[2]);
    if (!input || !spans) return 2;
    std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(input)), {});
    csh handle;
    if (cs_open(CS_ARCH_X86, CS_MODE_32, &handle)) return 3;
    cs_insn *insn = cs_malloc(handle);
    if (!insn) return 4;
    std::array<size_t, 16> conditions{};
    size_t total = 0, admitted = 0, begin, length;
    uint64_t address;
    while (spans >> begin >> length >> address) {
        if (begin > bytes.size() || length > bytes.size() - begin) return 5;
        const uint8_t *code = bytes.data() + begin;
        while (length) {
            const uint8_t *start = code;
            if (!cs_disasm_iter(handle, &code, &length, &address, insn)) {
                ++code; --length; ++address;
                continue;
            }
            ++total;
            if (insn->size != 3 || start[0] != 0x0f || (start[1]&0xf0) != 0x90 || start[2] < 0xc0) continue;
            ++conditions[start[1]&15]; ++admitted;
        }
    }
    if (!spans.eof()) return 6;
    std::cout << total << ' ' << admitted;
    for (auto n : conditions) std::cout << ' ' << n;
    std::cout << '\n';
    cs_free(insn, 1);
    return cs_close(&handle) != CS_ERR_OK;
}

