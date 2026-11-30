#include <capstone/capstone.h>
#include "arch/X86/X86ScanAdapter.h"
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

extern "C" unsigned long long full_record_calls;

int main(int argc, char **argv)
{
    if (argc != 6) return 1;
    const cs_mode width = std::stoi(argv[1]) == 32 ? CS_MODE_32 : CS_MODE_64;
    std::ifstream raw(argv[3], std::ios::binary), spans(argv[4]);
    std::ofstream labels(argv[5]);
    if (!raw || !spans || !labels) return 2;
    std::vector<uint8_t> data{std::istreambuf_iterator<char>(raw), {}};
    csh handles[2];
    cs_insn *records[2] = {};
    for (unsigned i = 0; i != 2; ++i) {
        if (cs_open(CS_ARCH_X86, width, &handles[i]) != CS_ERR_OK ||
            cs_option(handles[i], CS_OPT_DETAIL, std::stoi(argv[2]) == 2 ? CS_OPT_ON : CS_OPT_OFF) != CS_ERR_OK)
            return 3;
        records[i] = cs_malloc(handles[i]);
        if (!records[i]) return 4;
    }
    size_t offset, length;
    uint64_t address;
    while (spans >> offset >> length >> address) {
        if (offset > data.size() || length > data.size() - offset) return 5;
        const uint8_t *p = data.data() + offset;
        while (length) {
            const uint8_t *pub = p;
            size_t pub_length = length;
            uint64_t pub_address = address, start = address;
            auto before = full_record_calls;
            bool valid = X86_disasmIterText(handles[0], &p, &length, &address, records[0]);
            auto middle = full_record_calls;
            bool pub_valid = cs_disasm_iter(handles[1], &pub, &pub_length, &pub_address, records[1]);
            auto end = full_record_calls;
            if (middle - before > 1 || end - middle > 1 || valid != pub_valid ||
                p != pub || length != pub_length || address != pub_address) return 6;
            if (!valid) {
                labels << start << " 0 0 I\n";
                ++p;
                --length;
                ++address;
                continue;
            }
            auto &a = *records[0], &b = *records[1];
            if (!a.size || a.size != b.size || a.id != b.id || a.address != b.address ||
                std::memcmp(a.bytes, b.bytes, a.size) || std::strcmp(a.mnemonic, b.mnemonic) ||
                std::strcmp(a.op_str, b.op_str)) return 7;
            const char route = middle != before ? (end != middle ? 'G' : 'R') : (end != middle ? 'B' : 'D');
            labels << start << ' ' << a.size << ' ' << a.id << ' ' << route << '\n';
        }
    }
    for (unsigned i = 0; i != 2; ++i) {
        cs_free(records[i], 1);
        cs_close(&handles[i]);
    }
    return !(spans.eof() && labels.good());
}
