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
    if(argc!=3 && argc!=4)return 2;
    Api old(argv[1]),trial(argv[2]);
    old.next=old.sym<decltype(old.next)>("cs_disasm_iter");
    trial.next=trial.sym<decltype(trial.next)>("cs_disasm_iter");
    bool two=argc==4;
    if(two && std::strcmp(argv[3],"public")==0){
        old.next=old.sym<decltype(old.next)>("cs_disasm_iter");
        trial.next=trial.sym<decltype(trial.next)>("cs_disasm_iter");
    }
    long page=sysconf(_SC_PAGESIZE);
    auto mem=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,
                                         MAP_PRIVATE|MAP_ANONYMOUS,-1,0));
    if(mem==MAP_FAILED || mprotect(mem+page,page,PROT_NONE))return 3;
    Checks counts;
    for(auto detail:{false,true}){
        Session a(old,CS_ARCH_X86,CS_MODE_64),b(trial,CS_ARCH_X86,CS_MODE_64);
        a.set(CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF);
        b.set(CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF);
        for(unsigned prefix=2;prefix<=(two?2u:3u);++prefix)for(unsigned map=1;map<=(prefix==2 ? 1u : 3u);++map)
        for(unsigned flags=0;flags<(prefix==2 ? 8u : 16u);++flags)
        for(unsigned op=0;op<256;++op){
            const bool ifma=prefix==3 && map==2 && (op==0xb4 || op==0xb5);
            for(unsigned addressing=0;addressing<(ifma || two ? 256u : 32u);++addressing){
                unsigned mr=(ifma || two) ? addressing : ((addressing & 24)<<3)
                    | (((op+flags+map)&7)<<3) | (addressing&7);
                unsigned salt=op+flags*5+mr*3+map;
                uint8_t bytes[15];std::memset(bytes,static_cast<uint8_t>(salt*39),sizeof bytes);
                bytes[0]=prefix==2 ? 0xc5 : 0xc4;
                unsigned rx=salt&7,src=(salt>>2)&15;
                bytes[1]=static_cast<uint8_t>(map|((~rx&7)<<5));
                bytes[prefix-1]=static_cast<uint8_t>((flags&7)|((~src&15)<<3)|
                    (prefix==2 ? ((~rx&4)<<5) : ((flags&8)<<4)));
                bytes[prefix]=op;bytes[prefix+1]=static_cast<uint8_t>(mr);
                if(two){
                    const uint32_t displacement[]={0,1,0x7f,0x80,0x7fffffff,0x80000000,0xffffffff,0x12345678};
                    uint32_t bits=displacement[(op+mr+flags)&7];std::memcpy(bytes+4,&bits,sizeof bits);
                }
                for(unsigned len=two ? 3u : prefix-1;len<=prefix+7;++len){
                    uint8_t *ptr=mem+page-len;std::memcpy(ptr,bytes,len);
                    observe(a,b,ptr,len,detail,counts);
                }
            }
        }
    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",counts.attempts,counts.accepted,counts.details);
    return munmap(mem,2*page)!=0;
}
