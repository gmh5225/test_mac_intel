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
#include <cstring>
#include <tuple>
using Site = std::tuple<const char *, const char *, unsigned>;
static unsigned visits, rejected;
static std::vector<Site> sequence;
using Chain = std::tuple<std::vector<Site>, unsigned, unsigned>;
static std::map<Chain, uint64_t> counts;
static std::map<Site, std::array<uint64_t, 2>> sites;
static std::map<std::array<unsigned, 4>, uint64_t> distribution;
extern "C" bool record_output_check(const char *unit, const char *file, unsigned line, bool denied) {
    sequence.emplace_back(unit, file, line);
    ++visits;
    rejected += denied;
    ++sites[{unit,file,line}][denied];
    return denied;
}
static const char *short_name(const char *path) {
    auto p = std::strrchr(path, '/');
    return p ? p + 1 : path;
}
struct SeenForm {
    uint64_t count = 0;
    uint64_t first_offset = 0;
    uint64_t first_ip = 0;
    std::string bytes;
};
static std::map<std::string, SeenForm> forms;
static void note_form(csh handle, unsigned bits, const cs_insn *insn,
                      bool valid, const uint8_t *start, uint64_t file_offset, uint64_t ip) {
    char key[192];
    unsigned size = 1;
    if (!valid) {
        std::snprintf(key, sizeof(key), "INVALID/%02x", *start);
    } else {
        size = insn->size;
        const cs_x86 &x = insn->detail->x86;
        unsigned i = 0, legacy = 0, rexw = 0;
        while (i < size) {
            const auto b = start[i];
            if (b == 0x66) legacy |= 1;
            else if (b == 0x67) legacy |= 2;
            else if (b == 0xf2) legacy |= 4;
            else if (b == 0xf3) legacy |= 8;
            else if (b == 0xf0) legacy |= 16;
            else if (b == 0x26 || b == 0x2e || b == 0x36 || b == 0x3e || b == 0x64 || b == 0x65) legacy |= 32;
            else if (bits == 64 && (b & 0xf0) == 0x40) rexw = (b >> 3) & 1;
            else break;
            ++i;
        }
        char opcode[44] = {};
        const unsigned a = i < size ? start[i] : 0;
        if ((a == 0xc4 || a == 0xc5 || a == 0x62) && i + 1 < size &&
            (bits == 64 || (start[i+1] & 0xc0) == 0xc0)) {
            const unsigned n = a == 0xc5 ? 2 : a == 0xc4 ? 3 : 4;
            if (i + n < size) {
                const unsigned map = n == 2 ? 1 : start[i+1] & (n == 3 ? 31 : 7);
                std::snprintf(opcode, sizeof(opcode), "%02x.%x.%02x", a, map, start[i+n]);
            }
        }
        if (!opcode[0] && a == 0x0f && i + 1 < size) {
            const unsigned b = start[i+1];
            if ((b == 0x38 || b == 0x3a) && i + 2 < size)
                std::snprintf(opcode, sizeof(opcode), "0f.%02x.%02x", b, start[i+2]);
            else std::snprintf(opcode, sizeof(opcode), "0f.%02x", b);
        }
        if (!opcode[0]) std::snprintf(opcode, sizeof(opcode), "%02x", a);
        std::string operands;
        for (unsigned k = 0; k < x.op_count; ++k) {
            const auto &op = x.operands[k];
            operands += op.type == X86_OP_REG ? "r" : op.type == X86_OP_MEM ? "m" : op.type == X86_OP_IMM ? "i" : "o";
            operands += std::to_string(op.size);
        }
        const char *address = "none";
        for (unsigned k = 0; k < x.op_count; ++k) {
            const auto &op = x.operands[k];
            if (op.type != X86_OP_MEM) continue;
            address = op.mem.base == X86_REG_RIP || op.mem.base == X86_REG_EIP ? "ip" :
                      op.mem.index ? "index" : !op.mem.base ? "absolute" :
                      x.encoding.modrm_offset && x.addr_size != 2 && (x.modrm & 7) == 4 ? "sib-base" : "base";
            break;
        }
        std::snprintf(key, sizeof(key), "%s/%02x.w%u/%s/%s/%s/d%u.i%u",
                      cs_insn_name(handle, insn->id), legacy, rexw, opcode, operands.c_str(), address,
                      x.encoding.disp_size, x.encoding.imm_size);
    }
    auto &group = forms[key];
    if (group.count++ == 0) {
        group.first_offset = file_offset;
        group.first_ip = ip;
        for (unsigned i=0; i<size; ++i) {
            char hex[3];
            std::snprintf(hex, sizeof(hex), "%02x", start[i]);
            group.bytes += hex;
        }
    }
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
    const unsigned route = std::atoi(argv[5]);
    if (route >= 2 && cs_option(h, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT)) return 7;
    auto next = (route & 1) ? X86_disasmIterText : cs_disasm_iter;
    cs_insn *s = cs_malloc(h);
    if (!s) return 6;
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
            sequence.clear(); visits = rejected = 0; bool decoded = true;
            if (!next(h, &p, &left, &ip, s)) {
                if (p != start || left != available || ip != addr) return 8;
                ++invalid; ++p; --left; ++ip; mix(addr); mix(0);
                decoded = false;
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
            }
            if (visits > 1 || path_count[2]) {
                ++counts[{sequence, static_cast<unsigned>(path_count[2]), decoded ? s->id : 0u}];
            }
            if (path_count[2]) note_form(h, unsigned(std::atoi(argv[3])), s, decoded, start, start-bytes.data(), addr);
            ++distribution[{visits, rejected, static_cast<unsigned>(path_count[2]), decoded}];
        }
    }
    std::printf("%llu %llu %llu\n", (unsigned long long)valid, (unsigned long long)invalid, (unsigned long long)hash);
    for (const auto &[k,v] : distribution)
        std::printf("hist %u %u %u %u %llu\n", k[0],k[1],k[2],k[3],(unsigned long long)v);
    for (const auto &[k,v] : sites)
        std::printf("site %s/%s:%u %llu %llu\n",short_name(std::get<0>(k)),short_name(std::get<1>(k)),std::get<2>(k),(unsigned long long)v[0],(unsigned long long)v[1]);
    for (const auto &[k,v] : forms)
        std::printf("form %s %llu %llu %llu %s\n", k.c_str(), (unsigned long long)v.count,
                    (unsigned long long)v.first_offset, (unsigned long long)v.first_ip, v.bytes.c_str());
    for (const auto &[k,v] : counts) {
        const auto &[chain,full,id] = k;
        const char *name = id ? cs_insn_name(h,id) : "INVALID";
        if (!name) return 11;
        std::printf("path %u %s ",full,name);
        if (chain.empty()) std::putchar('-');
        for (size_t i=0;i<chain.size();++i) {
            auto [unit,file,line] = chain[i];
            if (i) std::putchar(',');
            std::printf("%s/%s:%u",short_name(unit),short_name(file),line);
        }
        std::printf(" %llu\n",(unsigned long long)v);
    }
    cs_free(s, 1); cs_close(&h);
}
