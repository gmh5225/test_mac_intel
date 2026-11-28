#define main comparison_driver_main
#include "trial-compare.cpp"
#undef main

struct Encoding {
    std::vector<uint8_t> head;
    bool has_immediate;
};

int main(int argc, char **argv) {
    if (argc != 3) return 2;
    Api base(argv[1]), candidate(argv[2]);
    using Iterator = decltype(&cs_disasm_iter);
    Iterator public_iter[2] = {base.sym<Iterator>("cs_disasm_iter"), candidate.sym<Iterator>("cs_disasm_iter")};
    const size_t page = sysconf(_SC_PAGESIZE);
    auto *area = static_cast<uint8_t *>(mmap(nullptr, 2 * page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0));
    check(area != MAP_FAILED && !mprotect(area + page, page, PROT_NONE), "guard page");
    const std::vector<Encoding> forms = {
        {{0x00},false},{{0x03},false},{{0x29},false},{{0x33},false},{{0x39},false},{{0x3b},false},
        {{0x84},false},{{0x85},false},{{0x88},false},{{0x89},false},{{0x8a},false},{{0x8b},false},
        {{0x8d},false},{{0xff},false},{{0xf7},true},{{0x81},true}
    };
    const std::vector<std::vector<uint8_t>> prefixes = {
        {},{0x66},{0x67},{0x65},{0x2e,0x66},{0xf0},{0xf2},{0xf3},{0x48},
        {0x66,0x48},{0x67,0x66},{0x66,0x66,0x2e},
        {0x66,0x66,0x66,0x66,0x66,0x66,0x66,0x66,0x66,0x66,0x66}
    };
    uint64_t calls=0, accepted=0, shifts=0, non_default=0;
    for (auto bits : {CS_MODE_16, CS_MODE_32, CS_MODE_64}) {
        Session a(base, CS_ARCH_X86, bits), b(candidate, CS_ARCH_X86, bits);
        for (unsigned flags=0; flags<6; ++flags) {
            const bool detail = (flags & 1) || flags >= 4;
            for (auto *s : {&a,&b}) {
                s->set(CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF);
                s->set(CS_OPT_TEXT, flags >= 2 && flags <= 3 ? CS_OPT_OFF : CS_OPT_ON);
                s->set(CS_OPT_SYNTAX, flags == 4 ? CS_OPT_SYNTAX_ATT : flags == 5 ? CS_OPT_SYNTAX_MASM : CS_OPT_SYNTAX_INTEL);
            }
            for (const auto &form : forms) for (const auto &prefix : prefixes) {
                for (uint8_t mr : {0x00,0x04,0x05,0x08,0x14,0x28,0x38,0x40,0x44,0x45,0x64,0x80,0x84,0x85,0xb4,0xc0,0xd8,0xff}) {
                    const unsigned count = bits==CS_MODE_32 && flags==1 && prefix.empty() && form.head[0]==0x8b && (mr&7)==4 && mr<0xc0 ? 256 : 3;
                    for (unsigned choice=0;choice<count;++choice) {
                        const uint8_t sib = count==256 ? uint8_t(choice) : choice==0 ? 0x25 : choice==1 ? 0x98 : 0x24;
                        std::array<uint8_t,32> data{};
                        auto at=std::copy(prefix.begin(),prefix.end(),data.begin());
                        at=std::copy(form.head.begin(),form.head.end(),at);
                        *at++=mr;
                        if ((mr&7)==4 && (mr>>6)!=3) *at++=sib;
                        const unsigned excess=(mr >> 6)==2 || ((mr >> 6)==0 && ((mr&7)==5 || ((mr&7)==4 && (sib&7)==5))) ? 4 : (mr >> 6)==1 ? 1 : 0;
                        const uint32_t data_word=choice%3==0?0x80000000u:choice%3==1?0xffffffffu:0x127ffe80u;
                        for (unsigned j=0;j<excess;++j) *at++=uint8_t(data_word>>(8*j));
                        if (form.has_immediate) {
                            const uint32_t masks[]={0,1,9,10,0x7f,0x80,0xff,0x7fffffff,0x80000000u,0xffffffffu};
                            const uint32_t imm=masks[(mr+choice+prefix.size())%10];
                            for (unsigned j=0;j<4;++j)*at++=uint8_t(imm>>(8*j));
                        }
                        size_t extent=std::min(size_t(16),size_t(at-data.begin()));
                        for (size_t n=0; n<=extent; ++n) {
                            uint8_t *start=area+page-n;
                            std::memcpy(start,data.data(),n);
                            for (unsigned route=0;route<2;++route) {
                                const uint8_t *in[2]={start,start};
                                size_t left[2]={n,n}; uint64_t pc[2]={UINT64_MAX-3,UINT64_MAX-3};
                                cs_insn records[2]; cs_detail details[2]; bool ok[2];
                                for (unsigned k=0;k<2;++k) {
                                    auto &s=k?b:a;
                                    std::memset(records+k,0x5a,sizeof(cs_insn));
                                    std::memset(details+k,0x5a,sizeof(cs_detail));
                                    auto &rec=records[k]; rec.is_alias=rec.usesAliasDetails=rec.illegal=false;
                                    rec.detail=detail?details+k:nullptr;
                                    auto iter=route?s.api.next:public_iter[k];
                                    ok[k]=iter(s.h,in+k,left+k,pc+k,&rec);
                                    check(rec.detail==(detail?details+k:nullptr),"detail ownership");
                                    rec.detail=nullptr;
                                }
                                if (ok[0]!=ok[1] || left[0]!=left[1] || in[0]!=in[1] || pc[0]!=pc[1] ||
                                    base.error(a.h)!=candidate.error(b.h) ||
                                    std::memcmp(records,records+1,sizeof(cs_insn)) ||
                                    std::memcmp(details,details+1,sizeof(cs_detail))) {
                                    std::fprintf(stderr,"different bits=%d options=%u route=%u op=%02x mr=%02x sib=%02x prefix=%zu n=%zu\n",
                                        int(bits),flags,route,form.head.back(),mr,sib,prefix.size(),n);
                                    std::fprintf(stderr,"bytes ");
                                    for (size_t j=0;j<n;++j)std::fprintf(stderr,"%02x",start[j]);
                                    std::fprintf(stderr," text [%s %s][%s %s] imm [%lld,%lld]\\n",records[0].mnemonic,records[0].op_str,records[1].mnemonic,records[1].op_str,(long long)details[0].x86.operands[1].imm,(long long)details[1].x86.operands[1].imm);
                                    return 1;
                                }
                                ++calls;
                                if (ok[0]) {
                                    ++accepted;
                                    shifts+=bits==CS_MODE_32 && detail && records[0].id==X86_INS_MOV && details[0].x86.op_count==2 && (details[0].x86.operands[0].type==X86_OP_MEM || details[0].x86.operands[1].type==X86_OP_MEM);
                                    non_default+=flags>=4;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    std::printf("%llu %llu %llu %llu\n",(unsigned long long)calls,(unsigned long long)accepted,
                (unsigned long long)shifts,(unsigned long long)non_default);
    return munmap(area,2*page)!=0;
}
