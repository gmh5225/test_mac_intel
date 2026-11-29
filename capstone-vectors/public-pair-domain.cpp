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
    old.next=old.sym<decltype(old.next)>("cs_disasm_iter");
    trial.next=trial.sym<decltype(trial.next)>("cs_disasm_iter");
    long page=sysconf(_SC_PAGESIZE);
    auto mem=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,
                                         MAP_PRIVATE|MAP_ANONYMOUS,-1,0));
    if(mem==MAP_FAILED || mprotect(mem+page,page,PROT_NONE))return 3;
    Checks counts;
    struct Key {unsigned p,map,wlpp,op;};
    std::vector<Key> keys;
    {
        std::ifstream f(argv[3]);std::string line;
        while(std::getline(f,line)){
            Key k;check(std::sscanf(line.c_str(),"%u %u %u %u",&k.p,&k.map,&k.wlpp,&k.op)==4,"pair key");
            keys.push_back(k);
        }
        check(keys.size()==295,"all canonical pair keys");
    }
    for(auto detail:{false,true}){
        Session a(old,CS_ARCH_X86,CS_MODE_64),b(trial,CS_ARCH_X86,CS_MODE_64);
        a.set(CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF);b.set(CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF);
        for(const auto k:keys) for(unsigned reg=0;reg<16;++reg) for(unsigned rm=0;rm<(k.p==2?8u:16u);++rm)
        for(unsigned xb=0;xb<(k.p==2?1u:3u);xb+=2){
            const unsigned ext=(reg>>3)*4+xb+(rm>>3);uint8_t bytes[8]={};
            bytes[0]=k.p==2 ? 0xc5:0xc4;bytes[1]=uint8_t(k.map|((~ext&7)<<5));
            bytes[k.p-1]=uint8_t(0x78|(k.wlpp&7)|(k.p==2?((~ext&4)<<5):((k.wlpp&8)<<4)));
            bytes[k.p]=k.op;bytes[k.p+1]=uint8_t(0xc0|((reg&7)<<3)|(rm&7));
            auto step=[&](unsigned len){uint8_t *edge=mem+page-len;std::memcpy(edge,bytes,len);observe(a,b,edge,len,detail,counts);};
            step(k.p+2);
            if((reg&7)==0 && (rm&7)==0) {
                for(unsigned len=0;len<k.p+2;++len)step(len);
                for(unsigned src=1;src<16;++src){bytes[k.p-1]^=uint8_t(src<<3);step(k.p+2);bytes[k.p-1]^=uint8_t(src<<3);}
                for(unsigned mod=0;mod<3;++mod){bytes[k.p+1]=uint8_t((mod<<6)|((reg&7)<<3)|(rm&7));step(k.p+2);step(k.p+3);}
            }
        }
    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",counts.attempts,counts.accepted,counts.details);
    return munmap(mem,2*page)!=0;
}
