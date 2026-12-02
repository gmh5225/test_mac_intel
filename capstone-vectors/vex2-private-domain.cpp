#define main compare_driver_main
#include "fixed-compare.cpp"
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
    for(auto detail:{false,true}){
        Session a(old,CS_ARCH_X86,CS_MODE_64),b(trial,CS_ARCH_X86,CS_MODE_64);
        a.set(CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF);
        b.set(CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF);
        const uint8_t addressing[]{0x05,0x00,0x03,0x04,0x45,0x40,0x84,0x82,0x87,0xc5};
        const uint32_t displacements[]{0,1,9,10,0x7f,0x80,0x7fffffff,0x80000000,0xffffffff};
        for(unsigned flags=0;flags<256;++flags) for(unsigned op=0;op<256;++op) {
            for(unsigned i=0;i<sizeof addressing;++i) {
                const unsigned dst=(flags+op+i)&7;
                const unsigned mr=addressing[i]|(dst<<3);
                const uint32_t disp=displacements[(flags+op+i)%9];
                uint8_t bytes[9]{0xc5,static_cast<uint8_t>(flags),static_cast<uint8_t>(op),static_cast<uint8_t>(mr)};
                unsigned start=4;
                if ((mr&7)==4) bytes[start++]=static_cast<uint8_t>(flags+op);
                for(unsigned k=0;k<4;++k) bytes[start+k]=static_cast<uint8_t>(disp>>(k*8));
                for(unsigned len=0;len<=sizeof bytes;++len) {
                    uint8_t *ptr=mem+page-len;std::memcpy(ptr,bytes,len);
                    observe(a,b,ptr,len,detail,counts);
                }
            }
        }
    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",counts.attempts,counts.accepted,counts.details);
    return munmap(mem,2*page)!=0;
}
