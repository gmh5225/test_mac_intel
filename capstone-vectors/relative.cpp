#define main compare_tool_main
#include "compare.cpp"
#undef main
#include <cinttypes>
#include <array>
int main(int argc,char **argv) {
    if(argc!=4)return 2;
    Api a(argv[1]),b(argv[2]);
    if(atoi(argv[3])){a.next=a.sym<decltype(a.next)>("measure_fixed_iterator");b.next=b.sym<decltype(b.next)>("measure_fixed_iterator");}
    const long page=sysconf(_SC_PAGESIZE);
    auto *buf=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANON,-1,0));
    if(buf==MAP_FAILED || mprotect(buf+page,page,PROT_NONE))return 3;
    uint64_t cases=0,diffs=0,valid=0;
    for(auto bits:{CS_MODE_16,CS_MODE_32,CS_MODE_64}) {
        Session left(a,CS_ARCH_X86,bits),right(b,CS_ARCH_X86,bits);
        for(auto syntax:{CS_OPT_SYNTAX_INTEL,CS_OPT_SYNTAX_ATT})
        for(unsigned detail:{0u,1u})for(unsigned text:{0u,1u}) {
            for(auto *s:{&left,&right}) {
                s->set(CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF);
                s->set(CS_OPT_TEXT,text?CS_OPT_ON:CS_OPT_OFF);
                s->set(CS_OPT_SYNTAX,syntax);
            }
            for(uint64_t ip:std::array<uint64_t,6>{0,9,0xfffa,0xfffffffcULL,0x100000000ULL,UINT64_MAX-4})
            for(unsigned op=0;op<42;++op)
            for(unsigned prefix:{0u,0x66u,0x67u,0x40u,0x48u,0xf3u})
            for(uint32_t disp:std::array<uint32_t,13>{0,1,8,9,10,15,16,0x7f,0x80,0xff,0x7fffffffU,0x80000000U,UINT32_MAX}) {
                uint8_t code[12]={};size_t len=0;
                if(prefix)code[len++]=prefix;
                if(op<16) code[len++]=uint8_t(0x70+op);
                else if(op<32){code[len++]=0x0f;code[len++]=uint8_t(0x80+op-16);}
                else {static const uint8_t other[]={0xe8,0xe9,0xeb,0xe0,0xe1,0xe2,0xe3,0x89,0xff,0xc1};code[len++]=other[op-32];}
                for(unsigned j=0;j<4;++j)code[len++]=uint8_t(disp>>(8*j));
                for(size_t size=1;size<=len;++size) {
                    auto *start=buf+page-size;memcpy(start,code,size);
                    const uint8_t *pos[]={start,start};size_t n[]={size,size};uint64_t address[]={ip,ip};
                    cs_insn insn[2];cs_detail d[2];memset(insn,0x5a,sizeof(insn));memset(d,0xa5,sizeof(d));
                    for(size_t j=0;j<2;++j){insn[j].illegal=insn[j].is_alias=insn[j].usesAliasDetails=false;insn[j].detail=detail?&d[j]:nullptr;}
                    bool x=a.next(left.h,pos,n,address,insn),y=b.next(right.h,pos+1,n+1,address+1,insn+1);
                    for(size_t j=0;j<2;++j){if(insn[j].detail!=(detail?&d[j]:nullptr))return 4;insn[j].detail=nullptr;}
                    bool same=x==y && pos[0]==pos[1] && n[0]==n[1] && address[0]==address[1] && a.error(left.h)==b.error(right.h) && !memcmp(insn,insn+1,sizeof(cs_insn)) && !memcmp(d,d+1,sizeof(cs_detail));
                    if(!same && !diffs)std::printf("first mode %u syntax %u text %u detail %u prefix %02x opcode %u displacement %x address %" PRIx64 " length %zu\n",unsigned(bits),unsigned(syntax),text,detail,prefix,op,disp,ip,size);
                    ++cases;diffs+=!same;valid+=x;
                }
            }
        }
    }
    std::printf("total\t%" PRIu64 "\t%" PRIu64 "\t%" PRIu64 "\n",cases,diffs,valid);
    return munmap(buf,2*page)!=0;
}

