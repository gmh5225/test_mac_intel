#include <capstone/capstone.h>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <tuple>
#include <vector>

int main(int argc, char **argv)
{
    if (argc != 3) return 1;
    std::ifstream raw(argv[1], std::ios::binary), extents(argv[2]);
    if (!raw || !extents) return 2;
    std::vector<uint8_t> data((std::istreambuf_iterator<char>(raw)), {});
    csh handle;
    if (cs_open(CS_ARCH_X86, CS_MODE_16, &handle) != CS_ERR_OK ||
        cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON) != CS_ERR_OK) return 3;
    cs_insn *insn = cs_malloc(handle);
    if (!insn) return 4;
    using Shape = std::tuple<std::string, unsigned, unsigned, unsigned, unsigned,
                             unsigned, unsigned, unsigned, unsigned, unsigned>;
    std::map<Shape, unsigned> shapes;
    size_t off, length;
    uint64_t address;
    while (extents >> off >> length >> address) {
        if (off > data.size() || length > data.size() - off) return 5;
        const uint8_t *code = data.data() + off;
        while (length) {
            const uint8_t *start = code;
            if (!cs_disasm_iter(handle, &code, &length, &address, insn) ||
                !insn->detail || code - start != insn->size) return 6;
            const cs_x86 &x = insn->detail->x86;
            unsigned regs = 0, mem = 0, imm = 0;
            for (int i = 0; i < x.op_count; ++i) {
                regs += x.operands[i].type == X86_OP_REG;
                mem += x.operands[i].type == X86_OP_MEM;
                imm += x.operands[i].type == X86_OP_IMM;
            }
            const unsigned prefixes = (x.prefix[0] != 0) | ((x.prefix[1] != 0) << 1) |
                                      ((x.prefix[2] != 0) << 2) | ((x.prefix[3] != 0) << 3);
            const unsigned mod = x.encoding.modrm_offset ? x.modrm >> 6 : 4;
            ++shapes[{insn->mnemonic, start[0], prefixes, mod, regs, mem, imm,
                      x.encoding.imm_size, x.encoding.disp_size, insn->size}];
        }
    }
    if (!extents.eof() || shapes.empty()) return 7;
    for (const auto &[shape, count] : shapes) {
        const auto &[mnemonic, lead, prefixes, mod, regs, mem, imm, iw, dw, len] = shape;
        std::printf("%s\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\n",
                    mnemonic.c_str(), lead, prefixes, mod, regs, mem, imm, iw, dw, len, count);
    }
    cs_free(insn, 1);
    return cs_close(&handle) != CS_ERR_OK;
}
