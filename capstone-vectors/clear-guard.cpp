#define main prior_main
#include "compare.cpp"
#undef main
#include <new>
int main(int argc,char **argv)
{
    if(argc!=3) return 2;
    Api l(argv[1]), r(argv[2]);
    using Bytes=std::array<uint8_t,15>;
    const Bytes codes[]={{0x90},{0xc3},{0x62},{0x0f,0x0b},{0x48,0x89,0xc3},{0x66,0x48,0xd9,0x20},
        {0xc4,0xe2,0xd5,0xb4,0x4c,0x24,0xfe},{0x62,0xf2,0xd5,0x28,0xb4,0x4c,0x24,0xfe},
        {0x8b,0x84,0x85,0xf0,0xff,0xff,0xff},{0xf2,0x0f,0x10,0x03},
        {0x66,0x0f,0x38,0x00,0xe7},{0x67,0xff,0x24,0x85,0xaf,0xe1,0x7f,0xfe},
        {0xe8,0x32,0xfe,0xff,0xff},{0xf0,0x0f,0xc1,0x18},{0xf3,0x90},{0x0f,0xff,0xc1}};
    size_t page=sysconf(_SC_PAGESIZE);
    auto *mem=(uint8_t *)mmap(nullptr,2*page,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANON,-1,0);
    check(mem!=MAP_FAILED && !mprotect(mem+page,page,PROT_NONE),"guard input");
    uint64_t checks=0,good=0,bad=0;
    for(auto mode:{CS_MODE_16,CS_MODE_32,CS_MODE_64}) {
        Session left(l,CS_ARCH_X86,mode),right(r,CS_ARCH_X86,mode);
        for(unsigned cfg=0;cfg<5;++cfg) {
            for(auto *s:{&left,&right}) {
                s->set(CS_OPT_DETAIL,cfg?CS_OPT_ON:CS_OPT_OFF);
                s->set(CS_OPT_TEXT,cfg==4?CS_OPT_OFF:CS_OPT_ON);
                s->set(CS_OPT_SYNTAX,cfg==2?CS_OPT_SYNTAX_ATT:CS_OPT_SYNTAX_INTEL);
                s->set(CS_OPT_UNSIGNED,cfg==3?CS_OPT_ON:CS_OPT_OFF);
            }
            for(unsigned api=0;api<2;++api) {
                auto ref=api?l.next:l.sym<decltype(l.next)>("cs_disasm_iter");
                auto tst=api?r.next:r.sym<decltype(r.next)>("cs_disasm_iter");
                for(size_t off=0;off<128;off+=alignof(cs_detail)) {
                    alignas(128) std::array<unsigned char,sizeof(cs_detail)+256> bl,br;
                    auto *dl=new(bl.data()+128+off)cs_detail;
                    auto *dr=new(br.data()+128+off)cs_detail;
                    for(auto &code:codes) for(size_t len=0;len<=code.size();++len) {
                        std::memcpy(mem+page-len,code.data(),len);
                        bl.fill(0xa7);br.fill(0xa7);
                        cs_insn a,b;
                        std::memset(&a,0xb1,sizeof(a));a.illegal=a.is_alias=a.usesAliasDetails=false;
                        std::memcpy(&b,&a,sizeof(b));a.detail=cfg?dl:nullptr;b.detail=cfg?dr:nullptr;
                        const uint8_t *p=mem+page-len,*q=p;
                        size_t n=len,m=n;uint64_t ip=UINT64_MAX-8,pc=ip;
                        const bool u=ref(left.h,&p,&n,&ip,&a),v=tst(right.h,&q,&m,&pc,&b);
                        check(u==v && p==q && n==m && ip==pc && l.error(left.h)==r.error(right.h),"iterator result");
                        check(a.detail==(cfg?dl:nullptr) && b.detail==(cfg?dr:nullptr),"record ownership");
                        a.detail=b.detail=nullptr;
                        check(!std::memcmp(&a,&b,sizeof(a)) && bl==br,"full detail storage");
                        if(u)++good;else ++bad;
                        ++checks;
                    }
                }
            }
        }
    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",checks,good,bad);
    munmap(mem,2*page);
}
