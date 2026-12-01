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
        // Exhaust SIB scale/index/base, ModR/M.reg and mod. Sweep the R/X/B
        // extensions, pp/W/L, reserved vvvv and adjacent maps in each block.
        for (unsigned prefix : {2u,3u})
        for (unsigned op : {0x10u,0x11u,0x6eu,0x7eu,0x90u,0x91u,0x28u,0xdbu})
        for (unsigned mod=0;mod<4;++mod) for (unsigned reg=0;reg<8;++reg)
        for (unsigned sib=0;sib<256;++sib) for (unsigned variant=0;variant<5;++variant) {
            const unsigned salt=sib+reg*7+mod*11+variant*3;
            const unsigned rxb=(salt>>2)&7;
            const unsigned pp=variant==0?(op<0x20?2:op<0x80?1:0):salt&3;
            const unsigned flags=pp | (variant==2?4:0) |
                ((variant==3?((salt>>3)&15):15)<<3) | (((salt>>4)&1)<<7);
            const unsigned maps[]={0,2,3,31,1};
            const unsigned map=variant==4?maps[salt%5]:1;
            uint8_t code[12]={uint8_t(prefix==2?0xc5:0xc4)};
            if(prefix==2)code[1]=uint8_t((flags&0x7f)|((~rxb&4)<<5));
            else {code[1]=uint8_t(map|((~rxb&7)<<5));code[2]=uint8_t(flags);}
            code[prefix]=uint8_t(op);
            code[prefix+1]=uint8_t((mod<<6)|(reg<<3)|4);
            code[prefix+2]=uint8_t(sib);
            const uint32_t disps[]={0,9,10,0x7f,0x80,0xfffffff6,0x80000000,0x12345678};
            uint32_t disp=disps[salt&7];
            for(unsigned i=0;i<4;++i)code[prefix+3+i]=uint8_t(disp>>(i*8));
            const unsigned full=prefix+3+(mod==2||(mod==0&&(sib&7)==5)?4:mod==1?1:0);
            for(unsigned n:{prefix+1,prefix+2,prefix+3,full-1,full,full+1})guard(code,n);
        }
        // Neighboring opcodes and non-SIB forms must keep the original route.
        for(unsigned op=0;op<256;++op)for(unsigned mr=0;mr<256;++mr) {
            const uint8_t a[]{0xc5,uint8_t((mr&0x87)|0x78),uint8_t(op),uint8_t(mr),0x24,0x80,1,2,3};
            const uint8_t b[]{0xc4,uint8_t(1|((op<<3)&0xe0)),uint8_t(0x78|(mr&0x87)),uint8_t(op),uint8_t(mr),0x25,0x80,1,2,3};
            for(unsigned n:{0u,1u,2u,4u,8u,9u})guard(a,n);
            for(unsigned n:{0u,2u,3u,5u,9u,10u})guard(b,n);
        }


    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",counts.attempts,counts.accepted,counts.details);
    return munmap(mem,2*page)!=0;
}
