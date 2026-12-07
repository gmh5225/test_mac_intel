#include <capstone/capstone.h>

#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <string>
#include <vector>

extern "C" bool X86_probeATT64Output(csh, const uint8_t *, size_t, cs_insn *, uint16_t *);

static bool operand_is_memory(const cs_x86 &x86)
{
    for (unsigned i = 0; i < x86.op_count; ++i)
        if (x86.operands[i].type == X86_OP_MEM)
            return true;
    return false;
}

static std::string encoding(const cs_insn &instruction)
{
    const auto *b = instruction.bytes;
    const unsigned n = instruction.size;
    std::string result = b[0] == 0x62 && n >= 6 ? "evex" :
                         b[0] == 0xc5 && n >= 4 ? "vex2" :
                         b[0] == 0xc4 && n >= 5 ? "vex3" : "legacy";
    result += operand_is_memory(instruction.detail->x86) ? "/mem" : "/other";
    if (b[0] == 0x62 && n >= 6) {
        result += (b[3] & 7) ? "/masked" : "/unmasked";
        if (b[3] & 16)
            result += b[5] < 0xc0 ? "/broadcast" : "/round";
    }
    return result;
}

int main(int argc, char **argv)
{
    if (argc != 3) return 1;
    std::ifstream binary(argv[1], std::ios::binary), spans(argv[2]);
    if (!binary || !spans) return 2;
    std::vector<uint8_t> input{std::istreambuf_iterator<char>(binary),{}};
    csh handle;
    if (cs_open(CS_ARCH_X86, CS_MODE_64, &handle) ||
        cs_option(handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT) ||
        cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON))
        return 3;
    cs_insn *ordinary = cs_malloc(handle), *probe = cs_malloc(handle);
    if (!ordinary || !probe) return 4;
    size_t offset, size;
    uint64_t address;
    std::map<std::string, std::map<std::string, std::pair<size_t,size_t>>> counts;
    size_t failures = 0;
    std::map<std::string, std::map<std::string,size_t>> misses;
    while (spans >> offset >> size >> address) {
        if (offset > input.size() || size > input.size() - offset) return 5;
        const uint8_t *code = input.data() + offset;
        while (size) {
            const auto *begin = code;
            const auto remaining = size;
            const auto ip = address;
            uint16_t length = 0;
            probe->address = ip;
            const bool specialized = X86_probeATT64Output(handle, begin, remaining, probe, &length);
            if (!cs_disasm_iter(handle, &code, &size, &address, ordinary)) {
                if (specialized) return 6;
                ++failures;
                code = begin + 1;
                size = remaining - 1;
                address = ip + 1;
                continue;
            }
            if (specialized && (length != ordinary->size || probe->size != ordinary->size ||
                probe->id != ordinary->id || std::string(probe->mnemonic) != ordinary->mnemonic ||
                std::string(probe->op_str) != ordinary->op_str)) {
                std::cerr << std::hex << ip << ' ' << ordinary->mnemonic << ' ' << ordinary->op_str
                          << " / " << probe->mnemonic << ' ' << probe->op_str << '\n';
                return 7;
            }
            auto &row = counts[encoding(*ordinary)][ordinary->mnemonic];
            ++row.first;
            row.second += specialized;
            if (!specialized) {
                const std::string name=ordinary->mnemonic;
                if (name=="nopl" || name=="nopw" || name=="callq" || name=="testb" ||
                    name=="movss" || name=="movsd" || name=="vmovss" || name=="vmovsd" ||
                    name=="vinsertf128" || name=="vpextrd" || name=="kmovw" ||
                    name=="andq" || name=="subq") {
                    std::string encoded;
                    for(unsigned i=0;i<ordinary->size;++i) {
                        const char digits[]="0123456789abcdef";
                        encoded += digits[ordinary->bytes[i]>>4];
                        encoded += digits[ordinary->bytes[i]&15];
                    }
                    ++misses[name][encoded];
                }
            }
        }
    }
    std::cout << "invalid\t" << failures << '\n';
    for (const auto &family : counts)
        for (const auto &entry : family.second)
            std::cout << family.first << '\t' << entry.first << '\t' << entry.second.first
                      << '\t' << entry.second.second << '\n';
    for(const auto &operation:misses)
        for (const auto &entry:operation.second)
            std::cout << "miss-bytes/" << operation.first << '\t' << entry.first
                      << '\t' << entry.second << "\t0\n";
    cs_free(probe,1);
    cs_free(ordinary,1);
    cs_close(&handle);
}
