#include <capstone/capstone.h>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>

int main(int argc, char **argv)
{
    if (argc != 4) return 2;
    std::ifstream binary(argv[1], std::ios::binary);
    std::ifstream ranges(argv[2]);
    std::ofstream subset(argv[3]);
    std::vector<uint8_t> data{std::istreambuf_iterator<char>(binary), {}};
    csh handle;
    if (!ranges || !subset || cs_open(CS_ARCH_X86, CS_MODE_64, &handle)) return 3;
    cs_insn *record = cs_malloc(handle);
    if (!record) return 4;
    size_t begin, size, all = 0, memory = 0, reg = 0;
    uint64_t addr;
    while (ranges >> begin >> size >> addr) {
        if (begin > data.size() || size > data.size()-begin) return 5;
        const uint8_t *p = data.data()+begin;
        while (size) {
            uint64_t ip = addr;
            const uint8_t *at = p;
            if (!cs_disasm_iter(handle, &p, &size, &addr, record)) return 6;
            ++all;
            if (record->id != X86_INS_VPMADD52LUQ && record->id != X86_INS_VPMADD52HUQ) continue;
            if (record->size < 5 || at[0] != 0xc4) return 7;
            if (at[4] >= 0xc0) { ++reg; continue; }
            subset << at-data.data() << ' ' << record->size << ' ' << ip << '\n';
            ++memory;
        }
    }
    cs_free(record, 1);
    cs_close(&handle);
    std::printf("%zu %zu %zu\n", all, memory, reg);
}
