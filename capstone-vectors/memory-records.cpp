#include "address-probe.hpp"

int main(int argc,char **argv){
    if(argc!=3)return 2;
    Api old(argv[1]),trial(argv[2]);
    long page=sysconf(_SC_PAGESIZE);
    auto mem=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,
                                         MAP_PRIVATE|MAP_ANONYMOUS,-1,0));
    if(mem==MAP_FAILED || mprotect(mem+page,page,PROT_NONE))return 3;
    Checks counts;
    for(auto width:{CS_MODE_16,CS_MODE_32,CS_MODE_64}) for(auto detail:{false,true}){
        Session a(old,CS_ARCH_X86,width),b(trial,CS_ARCH_X86,width);
        a.set(CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF);
        b.set(CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF);
        auto guard = [&](const uint8_t *bytes, unsigned length) {
            uint8_t *end = mem + page - length;
            std::memcpy(end, bytes, length);
            observe(a, b, end, length, detail, counts);
        };
        for (auto syntax : {CS_OPT_SYNTAX_INTEL, CS_OPT_SYNTAX_ATT, CS_OPT_SYNTAX_MASM}) {
            a.set(CS_OPT_SYNTAX,syntax); b.set(CS_OPT_SYNTAX,syntax);
            for (unsigned prefix : {0u,0x66u,0x67u,0x2eu,0x64u,0x65u,0x48u,0x49u,0x4bu}) {
                for (unsigned mod=0;mod<3;++mod) for (unsigned base=0;base<8;++base)
                for (unsigned sib : {0x24u,0x25u,0x64u,0xa4u,0xe4u,0x04u,0x8du,0xffu})
                for (unsigned off : {0u,1u,8u,9u,10u,15u,16u,127u,128u,129u,255u,256u,0x80000000u,0x7fffffffu,0xfffffff0u,0xffffffffu}) {
                    uint8_t data[16]; unsigned n=0;
                    if (prefix) data[n++]=uint8_t(prefix);
                    data[n++]=0x8b; data[n++]=uint8_t((mod<<6)|0x18|base);
                    if(base==4) data[n++]=uint8_t(sib);
                    for(unsigned t=0;t<4;++t) data[n++]=uint8_t(off>>(8*t));
                    guard(data,n);
                    guard(data,(base+mod+off)%(n+1));
                }
            }
        }
    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",counts.attempts,counts.accepted,counts.details);
    return munmap(mem,2*page)!=0;
}
