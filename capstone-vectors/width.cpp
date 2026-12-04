#define main compare_driver_main
#include "compare.cpp"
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
int main(int argc, char **argv) {
    if (argc != 4) return 2;
    Api old(argv[1]), trial(argv[2]);
    const char *symbol=argv[3];
    old.next=old.sym<decltype(old.next)>(symbol);
    trial.next=trial.sym<decltype(trial.next)>(symbol);
    options(old,trial);
    const auto page=size_t(sysconf(_SC_PAGESIZE));
    auto *mem=static_cast<uint8_t *>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0));
    check(mem!=MAP_FAILED && mprotect(mem+page,page,PROT_NONE)==0,"guard page");
    Checks counts;
    for(unsigned bits : {unsigned(CS_MODE_16),unsigned(CS_MODE_32),unsigned(CS_MODE_64)}) {
        for(unsigned vendor : {0u,unsigned(CS_MODE_X86_AMD),unsigned(CS_MODE_X86_INTEL)}) {
            Session a(old,CS_ARCH_X86,cs_mode(bits|vendor)),b(trial,CS_ARCH_X86,cs_mode(bits|vendor));
            for(unsigned detail=0;detail<2;++detail) {
                a.set(CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF);
                b.set(CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF);
                for(unsigned pair=0;pair<65536;++pair) {
                    uint8_t code[15];
                    uint32_t state=pair*UINT32_C(2654435761);
                    code[0]=uint8_t(pair);code[1]=uint8_t(pair>>8);
                    for(unsigned j=2;j<sizeof code;++j){state=1664525*state+1013904223;code[j]=uint8_t(state>>24);}
                    unsigned n=(pair^(pair>>8))&15;
                    uint8_t *end=mem+page-n;
                    if(n) std::memcpy(end,code,n);
                    observe(a,b,end,n,detail,counts);
                }
            }
        }
    }
    munmap(mem,2*page);
    std::printf("%llu %llu %llu\n",(unsigned long long)counts.attempts,(unsigned long long)counts.accepted,(unsigned long long)counts.details);
}
