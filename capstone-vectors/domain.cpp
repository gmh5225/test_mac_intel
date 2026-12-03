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
int main(int argc,char **argv)
{
    if (argc!=4) return 2;
    Api left(argv[1]),right(argv[2]);
    if (std::string(argv[3])=="public") {
        left.next=left.sym<decltype(left.next)>("cs_disasm_iter");
        right.next=right.sym<decltype(right.next)>("cs_disasm_iter");
    }
    const long page=sysconf(_SC_PAGESIZE);
    auto region=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0));
    if (region==MAP_FAILED || mprotect(region+page,page,PROT_NONE)) return 3;
    Checks count;
    for (auto detail : {false,true}) {
        Session a(left,CS_ARCH_X86,CS_MODE_64),b(right,CS_ARCH_X86,CS_MODE_64);
        a.set(CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF);
        b.set(CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF);
        for (unsigned opcode=0;opcode<256;++opcode)
        for (unsigned map=1;map<=3;++map)
        for (unsigned rc=0;rc<4;++rc)
        for (unsigned control=0;control<2;++control)
        for (unsigned pp=0;pp<4;++pp)
        for (unsigned w=0;w<2;++w)
        for (unsigned modrm : {0xc1u,0x11u}) {
            uint8_t data[]={0x62,static_cast<uint8_t>(0xf0|map),
                static_cast<uint8_t>((w<<7)|0x74|pp),
                static_cast<uint8_t>((rc<<5)|(control<<4)|8),
                static_cast<uint8_t>(opcode),static_cast<uint8_t>(modrm),0x33};
            for (unsigned n : {5u,6u,7u}) {
                auto at=region+page-n;memcpy(at,data,n);
                observe(a,b,at,n,detail,count);
            }
        }
    }
    std::printf("%llu %llu %llu\n",(unsigned long long)count.attempts,
        (unsigned long long)count.accepted,(unsigned long long)count.details);
    return munmap(region,2*page)!=0;
}

