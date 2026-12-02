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
int main(int argc,char **argv){
    if(argc!=3)return 2;
    Api old(argv[1]),trial(argv[2]);
    old.next=old.sym<decltype(old.next)>("cs_disasm_iter");
    trial.next=trial.sym<decltype(trial.next)>("cs_disasm_iter");
    long page=sysconf(_SC_PAGESIZE);
    auto mem=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,
                                         MAP_PRIVATE|MAP_ANONYMOUS,-1,0));
    if(mem==MAP_FAILED || mprotect(mem+page,page,PROT_NONE))return 3;
    Checks counts;
    for (auto width : {CS_MODE_16, CS_MODE_32, CS_MODE_64})
    for (bool detail : {false,true}) for (bool text : {false,true})
    for (auto syntax : {CS_OPT_SYNTAX_INTEL,CS_OPT_SYNTAX_ATT}) {
        Session a(old,CS_ARCH_X86,width), b(trial,CS_ARCH_X86,width);
        for (auto *s : { &a, &b }) {
            s->set(CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF);
            s->set(CS_OPT_TEXT, text ? CS_OPT_ON : CS_OPT_OFF);
            s->set(CS_OPT_SYNTAX, syntax);
        }
        auto check_end = [&](const uint8_t *p, unsigned n) {
            auto in = mem + page - n;
            std::memcpy(in,p,n);
            observe(a,b,in,n,detail,counts);
        };
        for (unsigned op=0; op<256; ++op) {
            uint8_t p[15]={uint8_t(op)};
            check_end(p,0);check_end(p,1);
            for (unsigned next=0; next<256; ++next) {
                p[1]=(uint8_t)next;
                for (unsigned i=2; i<15; ++i)p[i]=(uint8_t)(op*17+next*13+i);
                check_end(p,2); check_end(p,15);
            }
        }
    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",counts.attempts,counts.accepted,counts.details);
    return munmap(mem,2*page)!=0;
}
