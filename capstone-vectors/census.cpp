#include <capstone/capstone.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <map>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

static unsigned print_calls, format_calls;
static std::map<std::string, unsigned> formats;
extern "C" void count_canonical_print(void) { ++print_calls; }
extern "C" void count_stream_format(const char *format) {
    ++format_calls;
    ++formats[format];
}
static std::string encoding(const uint8_t *p, size_t n) {
    size_t i = 0;
    while (i < n) {
        unsigned b = p[i];
        if (b != 0x66 && b != 0x67 && b != 0xf2 && b != 0xf3 && b != 0x2e &&
            b != 0x26 && b != 0x36 && b != 0x3e && b != 0x64 && b != 0x65 &&
            b != 0xf0) break;
        ++i;
    }
    if (i == n) std::abort();
    unsigned opcode = p[i++];
    if (opcode == 0x0f && i < n) {
        opcode = p[i++];
        if ((opcode == 0x38 || opcode == 0x3a) && i < n) ++i;
    } else if (opcode == 0xc5 || opcode == 0xc4) {
        unsigned extra = opcode == 0xc5 ? 2 : 3;
        if (n-i >= extra) i += extra;
    }
    std::ostringstream out;
    for (size_t k = 0; k != i; ++k)
        out << std::hex << std::setfill('0') << std::setw(2) << static_cast<unsigned>(p[k]);
    return out.str();
}
int main(int argc, char **argv) {
    if (argc != 5) return 2;
    std::ifstream file(argv[1],std::ios::binary), index(argv[2]);
    std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(file), {}};
    bool detail = std::string(argv[4]) == "detail";
    csh h = 0;
    bool gas = std::string(argv[3]) == "att";
    if (cs_open(CS_ARCH_X86,CS_MODE_32,&h) != CS_ERR_OK ||
        cs_option(h,CS_OPT_SYNTAX,gas ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL) != CS_ERR_OK ||
        cs_option(h,CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF) != CS_ERR_OK) return 2;
    cs_insn *insn = cs_malloc(h);
    if (!insn) return 3;
    size_t start, n, count = 0, fallbacks = 0, calls = 0;
    uint64_t address, hash = 0;
    using Key = std::tuple<std::string,std::string,std::string,unsigned>;
    std::map<Key,unsigned> rows;
    while (index >> start >> n >> address) {
        if (!n || start > bytes.size() || n > bytes.size()-start) return 3;
        const uint8_t *p = bytes.data()+start;
        while (n) {
            auto begin = p;
            size_t available = n;
            print_calls = format_calls = 0;
            if (!cs_disasm_iter(h,&p,&n,&address,insn) ||
                !insn->size || n+insn->size != available || p != begin+insn->size) return 4;
            if (print_calls > 1) return 4;
            ++count; fallbacks += print_calls; calls += format_calls;
            hash = hash*131 + insn->id + insn->address + insn->size;
            for (const char *s : {insn->mnemonic,insn->op_str})
                for (; *s; ++s) hash = hash*131 + static_cast<unsigned char>(*s);
            std::string shape;
            if (detail) {
                auto &x = insn->detail->x86;
                for (unsigned k=0; k < x.op_count; ++k) {
                    const auto &op = x.operands[k];
                    shape += op.type == X86_OP_REG ? 'r' : op.type == X86_OP_MEM ? 'm' : op.type == X86_OP_IMM ? 'i' : '?';
                    hash = hash*131 + op.type + 31u*op.size + 61u*op.access;
                }
            }
            ++rows[{encoding(begin,insn->size),insn->mnemonic,shape,print_calls}];
        }
    }
    if (!index.eof() || !count) return 5;
    std::cout << count << '\t' << fallbacks << '\t' << calls << '\t' << hash << '\n';
    for (const auto &[key,v] : rows) {
        const auto &[op,name,shape,fallback] = key;
        std::cout << "op\t" << op << '\t' << name << '\t' << shape << '\t' << fallback << '\t' << v << '\n';
    }
    for (const auto &[format,total] : formats) {
        std::ostringstream escaped;
        for (unsigned char c : format)
            escaped << std::hex << std::setfill('0') << std::setw(2) << static_cast<unsigned>(c);
        std::cout << "format\t" << escaped.str() << '\t' << total << '\n';
    }
    cs_free(insn,1); cs_close(&h);
}
