#include <capstone/capstone.h>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <vector>

extern "C" bool X86_disasmIterText(csh,const uint8_t **,size_t *,uint64_t *,cs_insn *);
extern "C" unsigned long long measured_memory_immediates[256];
int main(int argc, char **argv)
{
    if (argc != 3) return 1;
    std::ifstream input(argv[1], std::ios::binary), spans(argv[2]);
    if (!input || !spans) return 2;
    std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(input)), {});
    csh handle;
    if (cs_open(CS_ARCH_X86, CS_MODE_64, &handle)) return 3;
    cs_insn *insn = cs_malloc(handle);
    if (!insn) return 4;
    size_t total = 0, begin, length;
    uint64_t address;
    while (spans >> begin >> length >> address) {
        if (begin > bytes.size() || length > bytes.size() - begin) return 5;
        const uint8_t *code = bytes.data() + begin;
        while (length) {
            const uint8_t *start = code;
            if (!X86_disasmIterText(handle, &code, &length, &address, insn)) {
                ++code; --length; ++address;
                continue;
            }
            ++total;

        }
    }
    if (!spans.eof()) return 6;
    std::cout << total;
    for (unsigned op : {0xc6u,0xc7u,0xf6u,0xf7u}) std::cout << ' ' << measured_memory_immediates[op];
    std::cout << '\n';
    cs_free(insn, 1);
    return cs_close(&handle) != CS_ERR_OK;
}

