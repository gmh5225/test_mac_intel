#define main compare_driver_main
#include "trial-compare.cpp"
#undef main

struct Checks {
    uint64_t attempts{}, accepted{}, details{};
};
static void observe(Session &a, Session &b, const uint8_t *p, unsigned n,
                    bool detail, Checks &counts) {
    const uint8_t *left=p,*right=p;
    size_t nl=n,nr=n;
    uint64_t al=UINT64_MAX-5,ar=al;
    cs_insn x{},y{};
    cs_detail dx,dy;
    std::memset(&x,0x5a,sizeof x);
    x.is_alias=x.usesAliasDetails=x.illegal=false;
    std::memcpy(&y,&x,sizeof x);
    std::memset(&dx,0x5a,sizeof dx);
    std::memcpy(&dy,&dx,sizeof dx);
    x.detail=detail ? &dx : nullptr;
    y.detail=detail ? &dy : nullptr;
    bool ok=a.api.next(a.h,&left,&nl,&al,&x),next=b.api.next(b.h,&right,&nr,&ar,&y);
    check(x.detail==(detail ? &dx : nullptr) && y.detail==(detail ? &dy : nullptr),"detail owner");
    cs_regs read[2]{},written[2]{};uint8_t rc[2]{},wc[2]{};
    cs_err err[2]{};
    if(ok && next && detail){
        err[0]=a.api.regs(a.h,&x,read[0],rc,written[0],wc);
        err[1]=b.api.regs(b.h,&y,read[1],rc+1,written[1],wc+1);
        ++counts.details;
    }
    x.detail=y.detail=nullptr;
    if (ok!=next || left!=right || nl!=nr || al!=ar || a.api.error(a.h)!=b.api.error(b.h) ||
        std::memcmp(&x,&y,sizeof x) || std::memcmp(&dx,&dy,sizeof dx) || err[0]!=err[1] ||
        rc[0]!=rc[1] || wc[0]!=wc[1] || std::memcmp(read,read+1,sizeof read[0]) ||
        std::memcmp(written,written+1,sizeof written[0])) {
        std::fprintf(stderr,"differential detail=%d length=%u",detail,n);
        for(unsigned i=0;i<n;++i)std::fprintf(stderr," %02x",p[i]);
        if(ok && next)std::fprintf(stderr," |%s %s|%s %s|",x.mnemonic,x.op_str,y.mnemonic,y.op_str);
        std::fputc('\n',stderr);
        std::exit(6);
    }
    ++counts.attempts;counts.accepted+=ok;
}
int main(int argc, char **argv)
{
    if (argc != 4) return 2;
    Api base(argv[1]), candidate(argv[2]);
    if (std::string(argv[3]) == "public") {
        base.next = base.sym<decltype(base.next)>("cs_disasm_iter");
        candidate.next = candidate.sym<decltype(candidate.next)>("cs_disasm_iter");
    }
    const long pagesize = sysconf(_SC_PAGESIZE);
    auto page = static_cast<uint8_t *>(mmap(nullptr, 2 * pagesize,
        PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (page == MAP_FAILED || mprotect(page + pagesize, pagesize, PROT_NONE)) return 3;
    Checks checks;
    for (auto detail : {false, true}) {
        Session a(base, CS_ARCH_X86, CS_MODE_64), b(candidate, CS_ARCH_X86, CS_MODE_64);
        a.set(CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF);
        b.set(CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF);
        for (unsigned ll = 0; ll < 2; ++ll)
        for (unsigned dst = 0; dst < 16; ++dst)
        for (unsigned src = 0; src < 16; ++src)
        for (unsigned vlen : {2u, 3u})
        for (unsigned mod = 0; mod < 4; ++mod)
        for (unsigned base_reg = 0; base_reg < (vlen == 2 ? 8u : 16u); ++base_reg) {
            uint8_t code[15] = {};
            unsigned i=0;
            if (vlen == 3) {
                code[i++] = 0xc4;
                code[i++] = static_cast<uint8_t>(0xe1 ^ ((dst >> 3) << 7) ^ ((base_reg >> 3) << 5));
                code[i++] = static_cast<uint8_t>(((src ^ 15) << 3) | (ll << 2) | 1);
            } else {
                code[i++] = 0xc5;
                code[i++] = static_cast<uint8_t>((((dst >> 3) ^ 1) << 7) | ((src ^ 15) << 3) | (ll << 2) | 1);
            }
            code[i++] = 0x58; // VADDPD, with two vector registers and a memory or register source
            const unsigned rm = base_reg & 7;
            code[i++] = static_cast<uint8_t>((mod << 6) | ((dst & 7) << 3) | rm);
            if (mod != 3 && rm == 4) code[i++]=0x24;
            const unsigned displacement = (mod == 0 && rm == 5) || mod == 2 ? 4 : mod == 1 ? 1 : 0;
            const uint32_t vals[] = {0, 9, 10, 0x7f, 0x80, 0xff, 0x7fffffff, 0x80000000};
            const auto value = vals[(dst + 2 * src + base_reg) & 7];
            for (unsigned j = 0; j < displacement; ++j) code[i++] = static_cast<uint8_t>(value >> (8*j));
            for (unsigned length : {i, i-1}) {
                uint8_t *input = page + pagesize - length;
                memcpy(input, code, length);
                observe(a,b,input,length,detail,checks);
            }
        }
    }
    std::printf("%llu %llu %llu\n",(unsigned long long)checks.attempts,(unsigned long long)checks.accepted,(unsigned long long)checks.details);
    return munmap(page,2*pagesize) != 0;
}

