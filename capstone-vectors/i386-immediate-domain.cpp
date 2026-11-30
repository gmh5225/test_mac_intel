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
    long page=sysconf(_SC_PAGESIZE);
    auto mem=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,
                                         MAP_PRIVATE|MAP_ANONYMOUS,-1,0));
    if(mem==MAP_FAILED || mprotect(mem+page,page,PROT_NONE))return 3;
    Checks counts;
    auto compare = [&](Session &a, Session &b, const uint8_t *bytes, unsigned length, bool detail) {
        for (unsigned n=0; n<=length; ++n) {
            uint8_t *at=mem+page-n;
            std::memcpy(at,bytes,n);
            observe(a,b,at,n,detail,counts);
        }
    };
    for (auto detail : {false,true}) {
        Session a(old,CS_ARCH_X86,CS_MODE_32),b(trial,CS_ARCH_X86,CS_MODE_32);
        a.set(CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF);
        b.set(CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF);
        for (unsigned value=0; value<256; ++value) {
            for (unsigned mr=0; mr<256; ++mr) {
                uint8_t bytes[]{0x80,static_cast<uint8_t>(mr),static_cast<uint8_t>(value)};
                compare(a,b,bytes,sizeof bytes,detail);
            }
            for (unsigned op=0xb0; op<=0xb7; ++op) {
                uint8_t bytes[]{static_cast<uint8_t>(op),static_cast<uint8_t>(value)};
                compare(a,b,bytes,sizeof bytes,detail);
            }
        }
    }
    for (auto mode : {CS_MODE_16,CS_MODE_32,CS_MODE_64}) for (auto detail : {false,true}) {
        Session a(old,CS_ARCH_X86,mode),b(trial,CS_ARCH_X86,mode);
        a.set(CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF);
        b.set(CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF);
        for (auto syntax : {CS_OPT_SYNTAX_INTEL,CS_OPT_SYNTAX_ATT,CS_OPT_SYNTAX_MASM}) {
            a.set(CS_OPT_SYNTAX,syntax);b.set(CS_OPT_SYNTAX,syntax);
            for(auto imm : {CS_OPT_OFF,CS_OPT_ON}) {
                a.set(CS_OPT_UNSIGNED,imm);b.set(CS_OPT_UNSIGNED,imm);
                for (unsigned op : {0x7fu,0x80u,0x81u,0x82u,0x83u,0xafu,0xb0u,0xb4u,0xb7u,0xb8u}) {
                    for(unsigned mr : {0u,5u,0x40u,0x80u,0xbfu,0xc0u,0xdbu,0xffu}) {
                        for(unsigned lead : {0u,0x40u,0x4fu,0x66u,0x67u,0xf0u}) {
                            uint8_t bytes[]{static_cast<uint8_t>(lead),static_cast<uint8_t>(op),static_cast<uint8_t>(mr),0xfe,0,0x80,0xff,0x12};
                            const auto offset=unsigned(lead==0);
                            compare(a,b,bytes+offset,sizeof bytes-offset,detail);
                        }
                    }
                }
            }
        }
    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",counts.attempts,counts.accepted,counts.details);
    return munmap(mem,2*page)!=0;
}
