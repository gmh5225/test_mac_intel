#include "guard-intel.h"
#include <algorithm>
#include <limits>

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    uint64_t total = 0, valid = 0, checks = 0;
    for (cs_mode mode : {CS_MODE_32, CS_MODE_64}) {
        Pair pair(argv[1], argv[2], mode, 1, false);
        uint32_t state = 0x99f36fecu;
        auto next = [&]() {
            state ^= state << 13;
            state ^= state >> 17;
            state ^= state << 5;
            return state;
        };
        for (unsigned sample = 0; sample < (1u << 18); ++sample) {
            cs_insn insn{};
            cs_detail detail{};
            insn.id = X86_INS_MOV;
            insn.detail = &detail;
            insn.size = 2;
            detail.regs_read_count = next() % 21;
            detail.regs_write_count = next() % 17;
            auto reg = [&]() {
                return static_cast<x86_reg>((sample % 5 == 0)
                    ? next() & 0xffffu : next() % 300);
            };
            for (auto &id : detail.regs_read)
                id = uint16_t(reg());
            for (auto &id : detail.regs_write)
                id = uint16_t(reg());
            detail.x86.op_count = next() % 9;
            for (unsigned i = 0; i < detail.x86.op_count; ++i) {
                auto &op = detail.x86.operands[i];
                switch (next() % 5) {
                case 0:
                case 1:
                    op.type = X86_OP_REG;
                    op.reg = (i && (next() & 7) == 0) ? detail.x86.operands[0].reg : reg();
                    op.access = static_cast<cs_ac_type>(1 + next() % 3);
                    break;
                case 2:
                case 3:
                    op.type = X86_OP_MEM;
                    op.mem.segment = (next() & 3) ? X86_REG_INVALID : X86_REG_FS;
                    op.mem.base = reg();
                    op.mem.index = reg();
                    break;
                default:
                    op.type = X86_OP_IMM;
                    op.imm = next();
                    break;
                }
            }
            // Compare both disjoint lists and two legitimate overlaps.
            const unsigned displacement = next() & 127;
            for (unsigned shift : {0u, 11u, 64u}) {
                uint16_t buffers[2][128];
                uint8_t nr[2], nw[2];
                memset(buffers, 0x89, sizeof(buffers));
                for (unsigned image = 0; image < 2; ++image) {
                    const auto h = image == 0 ? pair.a.handle : pair.b.handle;
                    if (pair.accesses[image](h, &insn, buffers[image] + (displacement & 1),
                                              &nr[image], buffers[image] + shift, &nw[image]) != CS_ERR_OK)
                        return 3;
                }
                if (nr[0] != nr[1] || nw[0] != nw[1] ||
                    memcmp(buffers[0], buffers[1], sizeof(buffers[0])))
                    return 4;
                ++checks;
            }
            std::array<uint8_t,15> code{};
            for (auto &byte : code)
                byte = uint8_t(next());
            pair.run(code.data(), code.size(), UINT64_C(0x100000000));
        }
        total += pair.tests;
        valid += pair.valid;
    }
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " 0\n", total, valid, checks);
}
