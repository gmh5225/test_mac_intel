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
    std::vector<Encoding> forms;
    for (uint8_t i=0;i<16;++i) {
        forms.push_back({{uint8_t(0x70+i)},true});
        forms.push_back({{0x0f,uint8_t(0x80+i)},true});
    }
    for (uint8_t opcode : {0xe0,0xe1,0xe2,0xe3,0xe8,0xe9,0xeb,0xe4,0xe5,0xe6,0xe7,0xec,0xed,0xee,0xef})
        forms.push_back({{opcode},true});
    forms.push_back({{0x0f,0x01,0xdf},false});
    forms.push_back({{0xc7,0xf8},true});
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
                {
                    const uint32_t immediates[]={0,1,9,10,0x7f,0x80,0xff,0x7fff,0x8000,0xffff,0x7fffffff,0x80000000u,0xffffffffu};
                    for (uint32_t imm: immediates) {
                        std::array<uint8_t,32> data{};
                        auto at=std::copy(prefix.begin(),prefix.end(),data.begin());
                        at=std::copy(form.head.begin(),form.head.end(),at);
                        if (form.has_immediate)
                            for (unsigned j=0;j<4;++j)*at++=uint8_t(imm>>(8*j));
                        size_t extent=std::min(size_t(16),size_t(at-data.begin()));
                        for (size_t n=0; n<=extent; ++n) {
                            uint8_t *start=area+page-n;
                            std::memcpy(start,data.data(),n);
                            for (unsigned route=0;route<2;++route) {
                                const uint8_t *in[2]={start,start};
                                size_t left[2]={n,n}; const uint64_t ip=(imm&1)?UINT64_MAX-3:(imm&2)?0xfffffffe:0xfffd; uint64_t pc[2]={ip,ip};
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
                                        int(bits),flags,route,form.head.back(),unsigned(imm),unsigned(imm>>8),prefix.size(),n);
                                    std::fprintf(stderr,"bytes ");
                                    for (size_t j=0;j<n;++j)std::fprintf(stderr,"%02x",start[j]);
                                    std::fprintf(stderr," text [%s %s][%s %s] imm [%lld,%lld]\\n",records[0].mnemonic,records[0].op_str,records[1].mnemonic,records[1].op_str,(long long)details[0].x86.operands[1].imm,(long long)details[1].x86.operands[1].imm);
                                    return 1;
                                }
                                ++calls;
                                if (ok[0]) {
                                    ++accepted;
                                    shifts+=detail && (records[0].id==X86_INS_IN || records[0].id==X86_INS_OUT || records[0].id==X86_INS_INVLPGA) && details[0].x86.op_count==2;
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
