#define main old_compare
#include "compare.cpp"
#undef main

int main(int argc,char **argv) {
    if(argc!=3)return 2;
    Api ref(argv[1]),trial(argv[2]);
    const size_t page=sysconf(_SC_PAGESIZE);
    auto *buf=static_cast<uint8_t *>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,MAP_ANON|MAP_PRIVATE,-1,0));
    check(buf!=MAP_FAILED && !mprotect(buf+page,page,PROT_NONE),"protect");
    uint64_t cases=0,valid=0;
    for(auto bits:{CS_MODE_16,CS_MODE_32,CS_MODE_64})for(unsigned custom=0;custom<2;++custom) {
        Session a(ref,CS_ARCH_X86,bits),b(trial,CS_ARCH_X86,bits);
        cs_opt_mnem m{X86_INS_CMP,"comparison.override"};
        if(custom){a.set(CS_OPT_MNEMONIC,reinterpret_cast<uintptr_t>(&m));b.set(CS_OPT_MNEMONIC,reinterpret_cast<uintptr_t>(&m));}
        for(unsigned cfg=0;cfg<16;++cfg){
            for(auto h:{&a,&b}){
                h->set(CS_OPT_DETAIL,(cfg&1)?CS_OPT_ON:CS_OPT_OFF);h->set(CS_OPT_UNSIGNED,(cfg&2)?CS_OPT_ON:CS_OPT_OFF);
                h->set(CS_OPT_TEXT,(cfg&4)?CS_OPT_OFF:CS_OPT_ON);h->set(CS_OPT_SYNTAX,(cfg&8)?CS_OPT_SYNTAX_ATT:CS_OPT_SYNTAX_INTEL);
            }
            for(unsigned pub=0;pub<2;++pub){
                auto left=(pub || std::getenv("ACC_PUBLIC_ONLY"))?ref.next:ref.sym<decltype(ref.next)>("measure_fixed_iterator");
                auto right=(pub || std::getenv("ACC_PUBLIC_ONLY"))?trial.next:trial.sym<decltype(trial.next)>("measure_fixed_iterator");
                for(unsigned op:{0x0,0x1,0x4,0x5,0x6,0x7,0x8,0x9,0xc,0xd,0xe,0xf,0x10,0x11,0x14,0x15,0x16,0x17,0x18,0x19,0x1c,0x1d,0x1e,0x1f,0x20,0x21,0x24,0x25,0x26,0x27,0x28,0x29,0x2c,0x2d,0x2e,0x2f,0x30,0x31,0x34,0x35,0x36,0x37,0x38,0x39,0x3b,0x3c,0x3d,0x3e,0x3f,0x80,0x84,0x85,0xa7,0xa8,0xa9,0xaa,0xf6,0xf7})
                for(unsigned prefix:{0,0x66,0x67,0x2e,0x40,0x48,0xf0,0xf2,0xf3})
                for(uint32_t value:{0u,1u,9u,10u,0x7fu,0x80u,0xffu,0x7fffu,0x8000u,0x7fffffffu,0x80000000u,0xffffffffu,0xc0u,0xf8u}){
                    uint8_t raw[7]={uint8_t(prefix),uint8_t(op),uint8_t(value),uint8_t(value>>8),uint8_t(value>>16),uint8_t(value>>24),0x90};
                    for(unsigned len=0;len<=sizeof(raw)-!prefix;++len){
                        uint8_t *start=buf+page-len;std::memcpy(start,raw+!prefix,len);
                        const uint8_t *p[2]={start,start};size_t rem[2]={len,len};uint64_t ip[2]={UINT64_MAX-2,UINT64_MAX-2};
                        cs_insn insn[2];cs_detail detail[2];bool result[2];
                        for(unsigned i=0;i<2;++i){
                            std::memset(insn+i,0x5a,sizeof(cs_insn));std::memset(detail+i,0x5a,sizeof(cs_detail));
                            insn[i].illegal=insn[i].usesAliasDetails=insn[i].is_alias=false;insn[i].detail=detail+i;
                            result[i]=(i?right:left)(i?b.h:a.h,p+i,rem+i,ip+i,insn+i);
                            check(insn[i].detail==detail+i,"caller detail pointer");insn[i].detail=nullptr;
                        }
                        if(result[0]!=result[1] || p[0]!=p[1] || rem[0]!=rem[1] || ip[0]!=ip[1] || ref.error(a.h)!=trial.error(b.h) ||
                           std::memcmp(insn,insn+1,sizeof(cs_insn)) || std::memcmp(detail,detail+1,sizeof(cs_detail))){
                            std::fprintf(stderr,"delta bits=%d custom=%u config=%u public=%u op=%x prefix=%x value=%x length=%u\n",bits,custom,cfg,pub,op,prefix,value,len);
                            return 1;
                        }
                        ++cases;valid+=result[0];
                    }
                }
            }
        }
    }
    std::printf("%llu %llu\n",(unsigned long long)cases,(unsigned long long)valid);
    return munmap(buf,2*page)!=0;
}
