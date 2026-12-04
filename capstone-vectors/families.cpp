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
    if(argc!=4)return 2;
    Api old(argv[1]),trial(argv[2]);
    if (std::atoi(argv[3])) {
        old.next=old.sym<decltype(old.next)>("cs_disasm_iter");
        trial.next=trial.sym<decltype(trial.next)>("cs_disasm_iter");
    }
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
        for (unsigned prefix : {2u,3u})
            for (unsigned op : {0x10u,0x11u,0x6eu,0x7eu,0x90u,0x91u,0x92u,0x28u})
                for (unsigned mr=0;mr<32;++mr) for (unsigned pattern=0;pattern<256;++pattern) {
                    const unsigned mod=mr>>3, reg=mr&7;
                    uint8_t bytes[10]={};
                    bytes[0]=prefix==2?0xc5:0xc4;
                    unsigned pp=op==0x10 || op==0x11 ? 2+(pattern&1) : (op==0x6e || op==0x7e ? 1 : pattern&1);
                    unsigned flags=0x78|pp;
                    if ((pattern&31)==7) flags^=4;
                    if ((pattern&31)==9) flags^=8;
                    if(prefix==2) bytes[1]=uint8_t(flags|((pattern&64)?0:0x80));
                    else {
                        bytes[1]=uint8_t((((pattern+mr)&7)<<5)|((pattern&31)==3?2:1));
                        bytes[2]=uint8_t(flags|((pattern&64)?0x80:0));
                    }
                    bytes[prefix]=uint8_t(op);
                    bytes[prefix+1]=uint8_t((mod<<6)|(reg<<3)|4);
                    bytes[prefix+2]=uint8_t(pattern);
                    const uint32_t disp[]={0,9,10,127,0xffffffe0u,0x80000000u,0x12345678u,0xffffffffu};
                    for (unsigned i=0;i<4;++i) bytes[prefix+3+i]=uint8_t(disp[(mr+pattern)&7]>>(8*i));
                    guard(bytes,prefix+7);guard(bytes,(mr+pattern)%(prefix+7));
                }
        for (unsigned op=0;op<256;++op) for (unsigned shape=0;shape<16;++shape) {
            const unsigned rm=(shape&3)*64+((op+shape)&7)+((shape*9)&0x38);
            for (unsigned lead : {0x62u,0xc5u,0x66u,0xf2u,0xf3u,0x48u}) {
                uint8_t data[12]={uint8_t(lead),0x0f,uint8_t(op),uint8_t(rm),0x24,0x93,0x77,0x08,0xfc,0x11,0x44,0x81};
                if(lead==0x62){
                    data[1]=uint8_t(0xf0|((op+shape)%4+1));data[2]=uint8_t(0x7c|(shape&3));
                    data[3]=uint8_t(shape*17);data[4]=uint8_t(op);data[5]=uint8_t(rm);
                } else if(lead==0xc5) {
                    data[1]=uint8_t(0x80|((op+shape*11)&0x7f));
                }
                for (unsigned n=0;n<=sizeof(data);++n) guard(data,n);
            }
        }
        for (unsigned op : {0x50u, 0xd7u}) for (unsigned flags=0; flags<256; ++flags)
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

        const unsigned opcodes[]{0x00,0x01,0x14,0x15,0x16,0x17,0x18,
                                 0x19,0x38,0x39,0xf0,0x50,0xd7};
        for (auto op : opcodes) for (unsigned map=0; map<32; ++map)
        for (unsigned key=0; key<16; ++key) for (unsigned src : {0u,9u}) {
            const uint8_t flags = uint8_t(((key & 8)<<4) | ((15^src)<<3) | (key&7));
            const uint8_t bytes[]{0xc4, uint8_t(0xe0 | map), flags,
                                  uint8_t(op), 0xd1, 0xb4};
            for (unsigned n=4; n<=sizeof(bytes); ++n) guard(bytes,n);
        }

    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",counts.attempts,counts.accepted,counts.details);
    return munmap(mem,2*page)!=0;
}
