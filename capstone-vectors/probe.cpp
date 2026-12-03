#define main compare_driver_main
#include "compare.cpp"
#undef main
int main(int argc,char **argv) {
    if(argc!=3)return 2;
    Api api(argv[1]);
    const bool corrected=std::atoi(argv[2])!=0;
    unsigned cases=0, legacy16=0, legacy32=0, wide=0;
    const long page=sysconf(_SC_PAGESIZE);
    auto *mem=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,MAP_ANON|MAP_PRIVATE,-1,0));
    if(mem==MAP_FAILED || mprotect(mem+page,page,PROT_NONE))return 3;
    for(auto syntax:{CS_OPT_SYNTAX_INTEL,CS_OPT_SYNTAX_ATT,CS_OPT_SYNTAX_MASM})
    for (bool amd:{false,true}) {
        Session session(api,CS_ARCH_X86,CS_MODE_64);
        session.set(CS_OPT_SYNTAX,syntax);session.set(CS_OPT_DETAIL,CS_OPT_ON);
        for(auto width:{CS_MODE_64,CS_MODE_16,CS_MODE_32,CS_MODE_64}) {
            const auto mode=static_cast<cs_mode>(width|(amd?CS_MODE_X86_AMD:0));
            session.set(CS_OPT_MODE,mode);
            unsigned expected=(corrected && width!=CS_MODE_64) ? 8 : 16;
            for(unsigned upper:{0u,1u}) for(unsigned encoding=0;encoding<3;++encoding) {
                const uint8_t flags=upper?0xf8:0xfc;
                const uint8_t short_form[]{0xc5,flags,0x77};
                const uint8_t long_form[]{0xc4,0xe1,uint8_t(encoding==1?flags&0x7f:flags),0x77};
                const unsigned length=encoding?4:3;
                uint8_t *start=mem+page-length;
                std::memcpy(start,encoding?long_form:short_form,length);
                for(unsigned entry=0;entry<4;++entry) {
                    cs_insn seeded{};cs_detail detail{};cs_insn *insn=&seeded;
                    if(entry==0) {
                        insn=nullptr;
                        check(api.disasm(session.h,start,length,0x2001,1,&insn)==1,"bulk success");
                    } else {
                        std::memset(&seeded,0x5a,sizeof seeded);
                        seeded.illegal=seeded.is_alias=seeded.usesAliasDetails=false;
                        std::memset(&detail,0x5a,sizeof detail);seeded.detail=&detail;
                        const uint8_t *p=start;size_t n=length;uint64_t ip=0x2001;
                        const auto iter=api.sym<decltype(api.next)>(entry==1?"cs_disasm_iter":entry==2?"measure_fixed_iterator":"measure_fixed32");
                        check(iter(session.h,&p,&n,&ip,insn)&&n==0&&p==mem+page&&ip==0x2001+length&&insn->detail==&detail,"iteration");
                    }
                    check(insn->id==(upper?X86_INS_VZEROUPPER:X86_INS_VZEROALL) && insn->size==length && insn->detail->x86.op_count==0,"record");
                    cs_regs reads{},writes{};uint8_t nr=0,nw=0;
                    check(api.regs(session.h,insn,reads,&nr,writes,&nw)==CS_ERR_OK,"regs_access");
                    if(insn->detail->regs_write_count!=expected || nw!=expected) {
                        std::fprintf(stderr,"unexpected width=%u amd=%u %s mode=%u writes=%u/%u expected=%u\n",unsigned(width),amd,insn->mnemonic,entry,nw,insn->detail->regs_write_count,expected);return 5;
                    }
                    for(unsigned i=0;i<16;++i) {
                        auto reg=X86_REG_YMM0+i;
                        auto written=api.sym<decltype(&cs_reg_write)>("cs_reg_write");
                        check(written(session.h,insn,reg)==(i<expected),"implicit write");
                        if(i<expected)check(insn->detail->regs_write[i]==reg&&writes[i]==reg,"register index");
                        else check(insn->detail->regs_write[i]==X86_REG_INVALID,"inactive register slot");
                    }
                    ++cases;if(width==CS_MODE_16)++legacy16;else if(width==CS_MODE_32)++legacy32;else ++wide;
                    if(entry==0)api.free(insn,1);
                }
            }
        }
    }
    std::printf("%u %u %u %u\n",cases,legacy16,legacy32,wide);
    return munmap(mem,2*page)!=0;
}
