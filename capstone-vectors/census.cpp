#include <capstone/capstone.h>

#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <string>
#include <vector>

extern "C" unsigned full_decoder_calls;
extern "C" bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);

static std::string hex(const uint8_t *bytes, unsigned size)
{
    constexpr char digits[] = "0123456789abcdef";
    std::string result;
    for (unsigned i = 0; i < size; ++i) {
        result += digits[bytes[i] >> 4];
        result += digits[bytes[i] & 15];
    }
    return result;
}

static std::string family(const cs_insn &insn, bool wide)
{
    const unsigned lead = insn.bytes[0];
    if (lead == 0xc5 && insn.size >= 3 && (wide || insn.bytes[1] >= 0xc0))
        return "vex2/" + hex(insn.bytes + 2, 1);
    if (lead == 0xc4 && insn.size >= 4 && (wide || insn.bytes[1] >= 0xc0))
        return "vex3/" + std::to_string(insn.bytes[1] & 31) + "/" + hex(insn.bytes + 3, 1);
    if (lead == 0x62 && insn.size >= 5 && wide)
        return "evex/" + std::to_string(insn.bytes[1] & 7) + "/" + hex(insn.bytes + 4, 1);
    unsigned pos = 0;
    for (; pos < insn.size; ++pos) {
        const unsigned b = insn.bytes[pos];
        if (b != 0x66 && b != 0x67 && b != 0xf2 && b != 0xf3 && b != 0x2e &&
            b != 0x3e && b != 0x26 && b != 0x36 && b != 0x64 && b != 0x65 &&
            b != 0xf0 && (!wide || (b & 0xf0) != 0x40))
            break;
    }
    if (pos < insn.size && insn.bytes[pos] == 0x0f && pos + 1 < insn.size)
        return "legacy/" + hex(insn.bytes, pos + 2);
    return "scalar/" + hex(insn.bytes, pos < insn.size ? pos + 1 : pos);
}

int main(int argc, char **argv)
{
    if (argc != 4) return 1;
    const bool wide = std::string(argv[3]) == "64";
    std::ifstream binary(argv[1], std::ios::binary), extents(argv[2]);
    if (!binary || !extents) return 2;
    std::vector<uint8_t> input{std::istreambuf_iterator<char>(binary), {}};
    csh handle;
    if (cs_open(CS_ARCH_X86, wide ? CS_MODE_64 : CS_MODE_32, &handle) ||
        cs_option(handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT) ||
        cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON)) return 3;
    cs_insn *record = cs_malloc(handle);
    if (!record) return 4;
    size_t offset, size;
    uint64_t address;
    std::map<std::string, std::pair<size_t, size_t>> counts;
    std::map<std::string, size_t> misses;
    size_t invalid = 0;
    while (extents >> offset >> size >> address) {
        if (offset > input.size() || size > input.size() - offset) return 5;
        const uint8_t *code = input.data() + offset;
        while (size) {
            const auto *begin = code;
            const auto remaining = size;
            const auto ip = address;
            full_decoder_calls = 0;
            if (!X86_disasmIterText(handle, &code, &size, &address, record)) {
                ++invalid;
                code = begin + 1;
                size = remaining - 1;
                address = ip + 1;
                continue;
            }
            if (full_decoder_calls > 1 || record->size != code - begin ||
                address != ip + record->size) return 6;
            const bool hit = !full_decoder_calls;
            bool memory = false;
            for (unsigned i = 0; i < record->detail->x86.op_count; ++i)
                memory |= record->detail->x86.operands[i].type == X86_OP_MEM;
            const std::string key = family(*record, wide) + (memory ? "/mem/" : "/reg/") + record->mnemonic;
            auto &row = counts[key];
            ++row.first;
            row.second += hit;
            if (!hit)
                ++misses[key + '\t' + hex(begin, record->size)];
        }
    }
    std::cout << "invalid\t" << invalid << '\n';
    for (const auto &[key, row] : counts)
        std::cout << "count\t" << key << '\t' << row.first << '\t' << row.second << '\n';
    for (const auto &[key, count] : misses)
        std::cout << "miss\t" << key << '\t' << count << '\n';
    cs_free(record, 1);
    cs_close(&handle);
}
