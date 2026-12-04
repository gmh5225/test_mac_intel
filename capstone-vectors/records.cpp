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
unsigned long long path_count[5] = {};
unsigned char path_recipe[12] = {};
}
using Counts = std::array<unsigned long long, 6>;
struct Frequency {
    Counts counts{};
    std::string example;
};

static std::string form(const cs_insn &insn, bool wide)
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
    unsigned at = prefix;
    auto append_byte = [&](uint8_t value) {
        char hex[3];
        std::snprintf(hex, sizeof(hex), "%02x", value);
        result.append(hex, 2);
    };
    result += '/';
    if (!prefix) {
        while (at + 1 < insn.size) {
            const uint8_t b = p[at];
            if (!(b == 0x66 || b == 0x67 || b == 0xf0 || b == 0xf2 || b == 0xf3 ||
                  b == 0x26 || b == 0x2e || b == 0x36 || b == 0x3e || b == 0x64 || b == 0x65 ||
                  (wide && (b & 0xf0) == 0x40))) break;
            if (wide && (b & 0xf0) == 0x40) result += b & 8 ? "rexw-" : "rex-";
            else {append_byte(b); result += '-';}
            ++at;
        }
        if (at + 1 < insn.size && p[at] == 0x0f) {
            result += "0f"; ++at;
            if (at + 1 < insn.size && (p[at] == 0x38 || p[at] == 0x3a)) append_byte(p[at++]);
        }
    }
    if (at < insn.size) append_byte(p[at]);
    if (insn.detail) {
        const cs_x86 &x = insn.detail->x86;
        for (unsigned i = 0; i < x.op_count; ++i) {
            const auto &op = x.operands[i];
            result += '/';
            if (op.type == X86_OP_MEM) {
                if (op.mem.base == X86_REG_RIP || op.mem.base == X86_REG_EIP) result += "ip";
                else if (op.mem.index != X86_REG_INVALID) result += "idx";
                else if (op.mem.base != X86_REG_INVALID) result += "base";
                else result += "absolute";
                result += std::to_string(x.encoding.disp_size);
            } else if (op.type == X86_OP_IMM) {
                result += "imm";
                result += std::to_string(x.encoding.imm_size);
            } else if (op.type == X86_OP_REG) result += "reg";
            else result += std::to_string(op.type);
            result += ':' + std::to_string(op.size);
        }
    }
    return result;
}

int main(int argc, char **argv)
{
    if (argc != 6) return 2;
    std::ifstream data_file(argv[1], std::ios::binary), ranges(argv[2]);
    std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(data_file), {}};
    if (!ranges || bytes.empty()) return 3;
    csh h;
    if (cs_open(CS_ARCH_X86, std::atoi(argv[3]) == 64 ? CS_MODE_64 : (std::atoi(argv[3]) == 16 ? CS_MODE_16 : CS_MODE_32), &h)) return 4;
    bool detail = std::atoi(argv[4]) != 0;
    if (cs_option(h, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF)) return 5;
    auto next = std::atoi(argv[5]) ? (std::atoi(argv[3]) == 16 ? X86_disasmIter : X86_disasmIterText) : cs_disasm_iter;
    cs_insn *s = cs_malloc(h);
    if (!s) return 6;
    std::map<std::string, Frequency> rows, recipes;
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
            for (auto &v : path_recipe) v = 0;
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
                key = form(*s, std::atoi(argv[3]) == 64);
                if (path_count[4]) {
                    std::string desc;
                    for (unsigned j = 0; j < 12; j += 2) {
                        if (!path_recipe[j] && !path_recipe[j+1]) continue;
                        if (!desc.empty()) desc += ',';
                        desc += std::to_string(path_recipe[j]) + "." + std::to_string(path_recipe[j+1]);
                    }
                    if (desc.empty()) desc = "empty";
                    auto &r = recipes[desc];
                    ++r.counts[0];
                    if (r.example.empty()) r.example = key;
                }
            }
            auto &row = rows[key];
            ++row.counts[0];
            for (unsigned i = 0; i < 5; ++i) {
                if (path_count[i] > 1) return 11;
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
        std::printf("%s\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%s\n", k.c_str(), v.counts[0], v.counts[1], v.counts[2], v.counts[3], v.counts[4], v.counts[5], v.example.c_str());
    for (const auto &[name, row] : recipes)
        std::printf("recipe\t%s\t%llu\t%s\n",name.c_str(),row.counts[0],row.example.c_str());
    cs_free(s, 1); cs_close(&h);
}
