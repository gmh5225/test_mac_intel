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
        for (auto syntax : {CS_OPT_SYNTAX_INTEL, CS_OPT_SYNTAX_ATT, CS_OPT_SYNTAX_MASM}) {
            a.set(CS_OPT_SYNTAX,syntax); b.set(CS_OPT_SYNTAX,syntax);
            for (unsigned op : {0x80u,0xf6u,0xf7u})
            for (unsigned mr=0;mr<256;++mr)
            for (unsigned imm=0;imm<(mr>=0xc0 ? 256u:8u);++imm) {
                const uint8_t bytes[]{uint8_t(op),uint8_t(mr),uint8_t(imm),uint8_t(~imm),0x81,0x7f,0xff,0x24};
                for (unsigned n=0;n<=sizeof(bytes);++n) guard(bytes,n);
                for (uint8_t prefix : {uint8_t(0x66),uint8_t(0xf0)}) {
                    const uint8_t p[]{prefix,bytes[0],bytes[1],bytes[2],bytes[3],bytes[4],bytes[5],bytes[6],bytes[7]};
                    guard(p,sizeof(p));
                }
            }
        }
    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",counts.attempts,counts.accepted,counts.details);
    return munmap(mem,2*page)!=0;
}
