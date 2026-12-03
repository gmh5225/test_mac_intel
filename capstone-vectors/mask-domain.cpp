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
        if (width==CS_MODE_64) {
            const uint8_t first[]{0xc4,0x41,0x7d,0x50,0xdd};
            guard(first,sizeof first);
        }
        // Every extension bit, all maps and reserved vvvv values at the register-only boundary.
        for (unsigned map=0;map<256;++map) for (unsigned flags=0;flags<256;++flags)
        for (unsigned op : {0x50u,0xd7u,0x28u,0x29u}) {
            const uint8_t bytes[]{0xc4,uint8_t(map),uint8_t(flags),uint8_t(op),
                uint8_t((map&1?0xc0:0x80)|((map+flags)&63)),0x80};
            for (unsigned n : {3u,4u,5u,6u}) guard(bytes,n);
        }
        for (unsigned flags=0; flags<256; ++flags)
        for (unsigned op : {0x10u,0x11u,0x28u,0x29u,0x6fu,0x7fu,0x50u,0xd7u,0x6eu,0x7eu}) for (unsigned mr=0; mr<256; ++mr) {
            const uint8_t bytes[]{0xc5,uint8_t(flags),uint8_t(op),uint8_t(mr),0x80,0x45};
            for (unsigned n=0;n<=sizeof(bytes);++n) guard(bytes,n);
        }
        for(unsigned op=0;op<256;++op) for(unsigned flags=0;flags<256;++flags) {
            const uint8_t bytes[]{0xc5,uint8_t(flags),uint8_t(op),uint8_t(0xc0|((op*19+flags)&63)),0x4d};
            for(unsigned n:{3u,4u,5u}) guard(bytes,n);
        }
        for (unsigned op : {0x10u,0x11u,0x28u,0x29u,0x6fu,0x7fu,0x50u,0xd7u,0x6eu,0x7eu}) for (unsigned flags=0; flags<256; ++flags)
        for (unsigned rxb=0; rxb<8; ++rxb) for (unsigned rm=0; rm<68; ++rm) {
            const uint8_t mem_forms[]{0x05,0x04,0x45,0x84};
            const unsigned mr = rm < 64 ? 0xc0 + rm : mem_forms[rm-64];
            const uint8_t bytes[]{0xc4, uint8_t(((~rxb & 7)<<5)|1), uint8_t(flags),
                                  uint8_t(op), uint8_t(mr), uint8_t(0xa5)};
            for (unsigned n=0; n<=sizeof(bytes); ++n) guard(bytes,n);
        }
        for (unsigned op=0; op<256; ++op) for (unsigned wlpp=0; wlpp<16; ++wlpp)
        for (unsigned rxb=0; rxb<8; ++rxb) for (unsigned shape=0; shape<4; ++shape) {
            const unsigned salt=op*11+wlpp*3+rxb+shape;
            const unsigned flags=(wlpp&7)|((wlpp&8)<<4)|((salt&15)<<3);
            const unsigned mr=(shape==0 ? 0x40 : 0xc0)|((salt>>2)&0x38)|(salt&7);
            const uint8_t bytes[]{0xc4,uint8_t(((~rxb&7)<<5)|3),uint8_t(flags),
                                  uint8_t(op),uint8_t(mr),uint8_t(salt*23)};
            for (unsigned n=4; n<=sizeof(bytes); ++n) guard(bytes,n);
        }

    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",counts.attempts,counts.accepted,counts.details);
    return munmap(mem,2*page)!=0;
}
