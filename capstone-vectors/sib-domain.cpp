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
    for(auto width:{CS_MODE_32,CS_MODE_64}) for(auto detail:{false,true}){
        Session a(old,CS_ARCH_X86,width),b(trial,CS_ARCH_X86,width);
        a.set(CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF);
        b.set(CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF);
        auto guard = [&](const uint8_t *bytes, unsigned length) {
            uint8_t *end = mem + page - length;
            std::memcpy(end, bytes, length);
            observe(a, b, end, length, detail, counts);
        };
        const uint8_t observed[]{0xc5,0xe5,0xd4,0x9c,0x24,0x40,0x01,0,0};
        guard(observed, sizeof observed);
        for (unsigned opcode=0; opcode<256; ++opcode)
        for (unsigned flags=0; flags<256; ++flags)
        for (unsigned mod=0; mod<4; ++mod) {
            // All selectors and register extensions, alternating SIB scale and base.
            const unsigned reg=(opcode+flags)&7;
            const uint8_t bytes[]{0xc5,uint8_t(flags),uint8_t(opcode),uint8_t(mod<<6|reg<<3|4),
                uint8_t(((flags&3)<<6)|0x20|((flags+opcode)&7)),0x80,0xff,0xff,0xff};
            for (unsigned n : {3u,4u,5u,6u,8u,9u}) guard(bytes,n);
        }
        for (unsigned opcode : {0xdbu,0xd4u,0xfbu,0xefu})
        for (unsigned flags : {0xe1u,0xe5u,0x61u,0x65u})
        for (unsigned mod=0; mod<4; ++mod)
        for (unsigned reg=0; reg<8; ++reg)
        for (unsigned sib=0; sib<256; ++sib)
        for (uint32_t disp : {0u,1u,9u,10u,0x7fu,0x80u,0x7fffffffU,0x80000000u,0xffffffffu}) {
            const uint8_t bytes[]{0xc5,uint8_t(flags),uint8_t(opcode),uint8_t(mod<<6|reg<<3|4),uint8_t(sib),
                 uint8_t(disp),uint8_t(disp>>8),uint8_t(disp>>16),uint8_t(disp>>24)};
            for (unsigned n=4; n<=sizeof bytes; ++n) guard(bytes,n);
        }

    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",counts.attempts,counts.accepted,counts.details);
    return munmap(mem,2*page)!=0;
}
