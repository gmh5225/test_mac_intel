#define main compare_tool_main
#include "compare.cpp"
#undef main
#include <cinttypes>
int main(int argc,char **argv) {
    if(argc!=3)return 2;
    Api a(argv[1]),b(argv[2]);
    if (std::getenv("TEST_NATIVE_BLEND")) {
        a.next=a.sym<decltype(a.next)>("measure_fixed_iterator");
        b.next=b.sym<decltype(b.next)>("measure_fixed_iterator");
    }
    const long page=sysconf(_SC_PAGESIZE);
    auto guard=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,MAP_ANON|MAP_PRIVATE,-1,0));
    if(guard==MAP_FAILED || mprotect(guard+page,page,PROT_NONE)) return 3;
    uint64_t cases=0,wrong=0,recognised=0;
    for (auto bits:{CS_MODE_16,CS_MODE_32,CS_MODE_64}) {
        Session left(a,CS_ARCH_X86,bits),right(b,CS_ARCH_X86,bits);
        for (unsigned detail:{0u,1u}) {
            for(auto *h:{&left,&right})h->set(CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF);
            auto compare=[&](const uint8_t *input,size_t size) {
                auto p=guard+page-size;memcpy(p,input,size);
                const uint8_t *pc[2]={p,p};size_t remaining[2]={size,size};uint64_t ip[2]={0x12345678,0x12345678};cs_insn insn[2];cs_detail d[2];
                memset(insn,0x5a,sizeof(insn));memset(d,0x5a,sizeof(d));
                for(unsigned i=0;i<2;++i){insn[i].illegal=insn[i].is_alias=insn[i].usesAliasDetails=false;insn[i].detail=detail?d+i:nullptr;}
                const bool x=a.next(left.h,pc,remaining,ip,insn),y=b.next(right.h,pc+1,remaining+1,ip+1,insn+1);
                for(unsigned i=0;i<2;++i){if(insn[i].detail!=(detail?d+i:nullptr))std::abort();insn[i].detail=nullptr;}
                bool equal=x==y && pc[0]==pc[1] && remaining[0]==remaining[1] && ip[0]==ip[1] && a.error(left.h)==b.error(right.h) && !memcmp(insn,insn+1,sizeof(cs_insn)) && !memcmp(d,d+1,sizeof(cs_detail));
                if(!equal && !wrong){
                    std::printf("first\t%u\t%u\t",unsigned(bits),detail);
                    for(unsigned j=0;j<size;++j)std::printf("%02x",p[j]);
                    std::printf("\t%s/%zu\t%s/%zu\n",x?insn[0].mnemonic:"invalid",size-remaining[0],y?insn[1].mnemonic:"invalid",size-remaining[1]);
                }
                ++cases;wrong+=!equal;recognised+=x;
            };
            for (unsigned opcode : {0x4au, 0x4bu, 0x4cu}) {
                for (unsigned rxb = 0; rxb < 8; ++rxb)
                    for (unsigned key = 0; key < 16; ++key)
                        for (unsigned src = 0; src < 16; ++src)
                            for (unsigned mr = 0xc0; mr <= 0xff; ++mr) {
                                const uint8_t b[] = {0xc4, uint8_t((rxb << 5) | 3),
                                    uint8_t(((key & 8) << 4) | ((src ^ 15) << 3) | (key & 7)),
                                    uint8_t(opcode), uint8_t(mr), uint8_t(11 * mr + 7 * src + key)};
                                compare(b, 6);
                            }
                for (unsigned map : {1u,2u,3u}) for (unsigned tail = 0; tail <= 255; ++tail) {
                    const uint8_t b[] = {0xc4, uint8_t(0xe0 | map), 0x65, uint8_t(opcode), 0xd8, uint8_t(tail)};
                    for (unsigned n = 1; n <= 6; ++n) compare(b, n);
                    const uint8_t c[] = {0xc5,0xe5,uint8_t(opcode),0xd8,uint8_t(tail),0};
                    for (unsigned n = 1; n <= 6; ++n) compare(c, n);
                }
            }
        }
    }
    std::printf("total\t%" PRIu64 "\t%" PRIu64 "\t%" PRIu64 "\n",cases,wrong,recognised);
    return munmap(guard,2*page)!=0;
}
