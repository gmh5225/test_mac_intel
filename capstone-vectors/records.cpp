#include <capstone/capstone.h>
#include "arch/X86/X86ScanAdapter.h"
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <vector>

extern "C" {
unsigned long long path_count[3] = {};
}
using Counts = std::array<unsigned long long, 4>;
struct Frequency {
    Counts counts{};
    std::string example;
};

static std::string form(const cs_insn &insn)
{
    const uint8_t *p = insn.bytes;
    unsigned prefix = 0;
    const char *family = "legacy";
    if (p[0] == 0x62 && insn.size >= 6 && insn.id != X86_INS_BOUND) {
        family = "evex"; prefix = 4;
    } else if (p[0] == 0xc4 && insn.size >= 5 && insn.id != X86_INS_LES) {
        family = "vex3"; prefix = 3;
    } else if (p[0] == 0xc5 && insn.size >= 4 && insn.id != X86_INS_LDS) {
        family = "vex2"; prefix = 2;
    }
    std::string result = insn.mnemonic;
    result += '/';
    result += family;
    if (prefix && insn.id != X86_INS_VZEROUPPER && insn.id != X86_INS_VZEROALL)
        result += p[prefix + 1] >= 0xc0 ? "/reg" : "/mem";
    return result;
}

int main(int argc, char **argv)
{
    if (argc != 6) return 2;
    std::ifstream data_file(argv[1], std::ios::binary), ranges(argv[2]);
    std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(data_file), {}};
    if (!ranges || bytes.empty()) return 3;
    csh h;
    if (cs_open(CS_ARCH_X86, std::atoi(argv[3]) == 64 ? CS_MODE_64 : CS_MODE_32, &h)) return 4;
    bool detail = std::atoi(argv[4]) != 0;
    if (cs_option(h, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF)) return 5;
    if (std::atoi(argv[5]) == 2 && cs_option(h, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT)) return 5;
    auto next = std::atoi(argv[5]) ? X86_disasmIterText : cs_disasm_iter;
    cs_insn *s = cs_malloc(h);
    if (!s) return 6;
    std::map<std::string, Frequency> rows;
    uint64_t valid = 0, invalid = 0, off, len, ip, hash = 1469598103934665603ULL;
    auto mix = [&](uint64_t x) { hash = (hash ^ x) * 1099511628211ULL; };
    while (ranges >> off >> len >> ip) {
        if (off > bytes.size() || len > bytes.size() - off) return 7;
        const uint8_t *p = bytes.data() + off;
        size_t left = len;
        while (left) {
            const uint8_t *start = p;
            const size_t available = left;
            const uint64_t addr = ip;
            for (auto &v : path_count) v = 0;
            std::string key;
            if (!next(h, &p, &left, &ip, s)) {
                if (p != start || left != available || ip != addr) return 8;
                ++invalid; ++p; --left; ++ip; mix(addr); mix(0);
                key = "(invalid)";
            } else {
                if (!s->size || p != start + s->size || ip != addr + s->size || left != available - s->size) return 9;
                ++valid; mix(addr); mix(s->size); mix(s->id);
                for (const char *str : {s->mnemonic, s->op_str}) {
                    for (; *str; ++str) mix(static_cast<uint8_t>(*str));
                    mix(0);
                }
                if (detail) {
                    cs_regs reads, writes;
                    uint8_t nr, nw;
                    if (cs_regs_access(h, s, reads, &nr, writes, &nw)) return 10;
                    mix(nr); mix(nw);
                    for (unsigned i = 0; i < nr; ++i) mix(reads[i]);
                    for (unsigned i = 0; i < nw; ++i) mix(writes[i]);
                    mix(s->detail->groups_count);
                    for (unsigned i = 0; i < s->detail->groups_count; ++i) mix(s->detail->groups[i]);
                    const cs_x86 &x = s->detail->x86;
                    mix(x.eflags); mix(x.op_count);
                    for (unsigned i = 0; i < x.op_count; ++i) {
                        const cs_x86_op &op = x.operands[i];
                        mix(op.type); mix(op.size); mix(op.access); mix(op.avx_zero_opmask);
                        if (op.type == X86_OP_REG) mix(op.reg);
                        if (op.type == X86_OP_IMM) mix(op.imm);
                        if (op.type == X86_OP_MEM) {
                            mix(op.mem.segment); mix(op.mem.base); mix(op.mem.index); mix(op.mem.scale); mix(op.mem.disp);
                        }
                    }
                }
                key = form(*s);
            }
            auto &row = rows[key];
            ++row.counts[0];
            unsigned expected[3] = {};
            if (detail && key != "(invalid)") {
                for (unsigned count : { s->detail->regs_read_count, s->detail->regs_write_count })
                    if (count > 1) ++expected[count == 2 ? 0 : count <= 4 ? 1 : 2];
            }
            for (unsigned i = 0; i < 3; ++i) {
                if (path_count[i] != expected[i]) return 11;
                row.counts[i + 1] += path_count[i];
            }
            if (path_count[2] && row.example.empty()) {
                for (unsigned i = 0; i < (key == "(invalid)" ? 1 : s->size); ++i) {
                    char hex[3];
                    std::snprintf(hex, sizeof(hex), "%02x", start[i]);
                    row.example += hex;
                }
            }
        }
    }
    std::printf("%llu %llu %llu\n", (unsigned long long)valid, (unsigned long long)invalid, (unsigned long long)hash);
    for (const auto &[k, v] : rows)
        std::printf("%s\t%llu\t%llu\t%llu\t%llu\t%s\n", k.c_str(), v.counts[0], v.counts[1], v.counts[2], v.counts[3], v.example.c_str());
    cs_free(s, 1); cs_close(&h);
}
