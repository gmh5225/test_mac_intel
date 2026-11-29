#define main other_compare_main
#include "compare.cpp"
#undef main

int main(int argc, char **argv) {
    if (argc != 3) return 2;
    Api a(argv[1]), b(argv[2]);
    Session l(a, CS_ARCH_X86, CS_MODE_64), r(b, CS_ARCH_X86, CS_MODE_64);
    l.set(CS_OPT_DETAIL, CS_OPT_ON);
    r.set(CS_OPT_DETAIL, CS_OPT_ON);
    uint64_t cases = 0, eligible = 0, equal_reads = 0;
    for (unsigned count = 0; count <= 8; ++count) {
        for (unsigned implicit = 0; implicit < 8; ++implicit) {
            for (unsigned shape = 0; shape < 64; ++shape) {
                for (unsigned pair = 0; pair < 64; ++pair) {
                    cs_detail detail{};
                    cs_insn insn{}; insn.id = X86_INS_VPADDD; insn.detail = &detail;
                    detail.regs_read_count = implicit & 3;
                    detail.regs_write_count = implicit >> 2;
                    for (unsigned n = 0; n < detail.regs_read_count; ++n)
                        detail.regs_read[n] = X86_REG_XMM0 + n;
                    if (detail.regs_write_count) detail.regs_write[0] = X86_REG_XMM1;
                    auto &x = detail.x86; x.op_count = uint8_t(count);
                    for (unsigned i = 0; i < count; ++i) {
                        auto &op = x.operands[i];
                        op.type = X86_OP_REG;
                        op.access = i ? CS_AC_READ : CS_AC_WRITE;
                        op.reg = x86_reg(X86_REG_XMM0 + (i == 1 ? pair & 7 : i == 2 ? pair >> 3 : i & 3));
                        unsigned code = i < 3 ? (shape >> (2*i)) & 3 : (i+shape) & 3;
                        if (code == 1) op.access = CS_AC_READ_WRITE;
                        if (code == 2) {op.type = X86_OP_IMM; op.imm = i;}
                        if (code == 3) {
                            op.type = X86_OP_MEM;
                            op.mem = {};
                            op.mem.segment = (shape & 1) ? X86_REG_FS : X86_REG_INVALID;
                            op.mem.base = X86_REG_RSI;
                            op.mem.index = (pair & 1) ? X86_REG_RSI : X86_REG_RDI;
                        }
                    }
                    cs_regs xr, xw, yr, yw;
                    std::memset(xr, 0xa5, sizeof(xr)); std::memset(xw, 0x53, sizeof(xw));
                    std::memcpy(yr, xr, sizeof(yr)); std::memcpy(yw, xw, sizeof(yw));
                    uint8_t nr=0xcd,nw=0xcd,mr=0xcd,mw=0xcd;
                    const auto e = a.regs(l.h,&insn,xr,&nr,xw,&nw);
                    check(e == CS_ERR_OK && b.regs(r.h,&insn,yr,&mr,yw,&mw)==e &&
                          nr==mr && nw==mw && !std::memcmp(xr,yr,sizeof(xr)) && !std::memcmp(xw,yw,sizeof(xw)), "ordered register lists and tails");
                    ++cases;
                    if (count>=3 && !implicit && !shape) {
                        check(nw>=1 && nr>=1 && xr[0]==x.operands[1].reg && xw[0]==x.operands[0].reg,"register prefix order");
                        ++eligible; equal_reads += x.operands[1].reg==x.operands[2].reg;
                    }
                }
            }
        }
    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",cases,eligible,equal_reads);
}

