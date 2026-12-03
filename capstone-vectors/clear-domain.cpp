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
int main(int argc, char **argv) {
    if (argc != 3) return 2;
    Api before(argv[1]), after(argv[2]);
    const long page = sysconf(_SC_PAGESIZE);
    auto *mem = static_cast<uint8_t *>(mmap(nullptr, 2*page, PROT_READ|PROT_WRITE,
        MAP_PRIVATE|MAP_ANONYMOUS, -1, 0));
    if (mem == MAP_FAILED || mprotect(mem+page, page, PROT_NONE)) return 3;
    Checks counts;
    for (auto width : {CS_MODE_32, CS_MODE_64, CS_MODE_16})
    for (bool amd : {false,true}) for (bool detail : {false,true}) {
        auto mode = static_cast<cs_mode>(width | (amd ? CS_MODE_X86_AMD : 0));
        Session a(before,CS_ARCH_X86,mode), b(after,CS_ARCH_X86,mode);
        auto set = [&](cs_opt_type opt, size_t value) { a.set(opt,value); b.set(opt,value); };
        set(CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF);
        auto guard = [&](const uint8_t *p, unsigned n) {
            uint8_t *end = mem+page-n;
            if(n) std::memcpy(end,p,n);
            observe(a,b,end,n,detail,counts);
        };
        const uint8_t found[]{0xc5,0xf8,0x77}, all[]{0xc5,0xfc,0x77};
        // Baseline public oracle for the exact two records, including their padding.
        auto fn=before.next;
        before.next=before.sym<decltype(fn)>("cs_disasm_iter");
        guard(found,3);guard(all,3);
        before.next=fn;
        for(unsigned flags=0; flags!=256; ++flags) for(unsigned op=0;op!=256;++op) {
            const uint8_t bytes[]{0xc5,uint8_t(flags),uint8_t(op),uint8_t(op^flags),0,0x80,0xff,0xff};
            for (unsigned n : {2u,3u,4u,8u}) guard(bytes,n);
        }
        for (unsigned setting=0; setting<7; ++setting) {
            cs_opt_mnem customize{X86_INS_VZEROUPPER,"clear_vector_state"};
            if(setting==1)set(CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT);
            if(setting==2)set(CS_OPT_SYNTAX,CS_OPT_SYNTAX_MASM);
            if(setting==3){set(CS_OPT_SYNTAX,CS_OPT_SYNTAX_INTEL);set(CS_OPT_UNSIGNED,CS_OPT_ON);}
            if(setting==4){set(CS_OPT_UNSIGNED,CS_OPT_OFF);set(CS_OPT_MNEMONIC,reinterpret_cast<size_t>(&customize));}
            if(setting==5){customize.mnemonic=nullptr;set(CS_OPT_MNEMONIC,reinterpret_cast<size_t>(&customize));set(CS_OPT_TEXT,CS_OPT_OFF);}
            if(setting==6){set(CS_OPT_TEXT,CS_OPT_ON);set(CS_OPT_SKIPDATA,CS_OPT_ON);}
            for(unsigned flags=0;flags<256;++flags) for(unsigned prefix : {0u,0x66u,0x67u,0xf2u,0xf3u,0x48u}){
                const uint8_t bytes[]{uint8_t(prefix),0xc5,uint8_t(flags),0x77,0xcc};
                const uint8_t *p=bytes+(prefix==0);
                for(unsigned n=0;n<=sizeof(bytes)-(prefix==0);++n)guard(p,n);
            }
        }
    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",counts.attempts,counts.accepted,counts.details);
    return munmap(mem,2*page)!=0;
}
