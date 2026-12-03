#define main compare_tool_main
#include "compare.cpp"
#undef main
#include <cinttypes>
int main(int argc,char **argv) {
    if(argc!=3)return 2;
    Api a(argv[1]),b(argv[2]);
    const long page=sysconf(_SC_PAGESIZE);
    auto guard=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,MAP_ANON|MAP_PRIVATE,-1,0));
    if(guard==MAP_FAILED || mprotect(guard+page,page,PROT_NONE)) return 3;
    uint64_t cases=0,wrong=0,recognised=0;
    for (auto bits:{CS_MODE_32,CS_MODE_64}) {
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
            // The last two bytes are independent bytes following a four-byte VEX2 register form.
            // At the corresponding offsets they are ModR/M and imm8 in a valid VEX3 RORX.
            for(unsigned second=3;second<256;second+=32)
                for(unsigned op:{0x7bu,0xfbu})for(unsigned mr=0xc0;mr<=0xff;++mr)
                    for(unsigned next:{0xc0u,0xdbu,0xffu})for(unsigned imm:{0u,4u,0xffu}){
                        const uint8_t bytes[]={0xc5,uint8_t(second),uint8_t(op),uint8_t(mr),uint8_t(next),uint8_t(imm)};
                        for(unsigned n=1;n<=sizeof(bytes);++n)compare(bytes,n);
                    }
            const uint8_t rows[][8]={{0xc4,0xe3,0x7b,0xf0,0xc0,4,0x90,0x90},{0xc4,0xe3,0xfb,0xf0,0xd1,0xff,0x90,0x90},{0xc5,0xfd,0x28,0xd8,0xc0,4,0x90,0x90},{0xc4,0x41,0x7d,0x50,0xdd,0x90,0x90,0x90},{0xc4,0xe2,0xf5,0xb4,0x1e,0x90,0x90,0x90}};
            for(const auto &row:rows)for(unsigned n=1;n<=sizeof(row);++n)compare(row,n);
        }
    }
    std::printf("total\t%" PRIu64 "\t%" PRIu64 "\t%" PRIu64 "\n",cases,wrong,recognised);
    return munmap(guard,2*page)!=0;
}
