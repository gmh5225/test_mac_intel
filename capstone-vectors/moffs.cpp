#include <iostream>
#include "guard-intel.h"

int main(int argc, char **argv) {
    if (argc != 3) return 2;
    const size_t page = size_t(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, 2 * page,
        PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages+page,page,PROT_NONE)) return 2;
    uint64_t count=0,valid=0;
    for (unsigned state : {0,1,3,4}) {
        Pair pair(argv[1],argv[2],CS_MODE_32,state,false);
        for (unsigned prefix : {0,0x26,0x36,0x64,0x65,0x66,0x67,0xf0,0xf2,0xf3}) {
            for(unsigned op=0xa0;op<0xc0;++op) {
                const bool changed=(op&0xfc)==0xa0 || (op&0xfe)==0xa8 || (op&0xf8)==0xb0;
                auto test=[&](uint32_t v,bool full){
                    uint8_t buf[7]={uint8_t(prefix),uint8_t(op)};
                    memcpy(buf+2,&v,4);
                    buf[6]=0x90;
                    unsigned len=7-!prefix;
                    for(unsigned n=full?1:len;n<=len;++n){
                        uint8_t *at=pages+page-n;
                        memcpy(at,buf+!prefix,n);
                        pair.run(at,n,UINT64_MAX-1);
                    }
                };
                for(uint32_t v:{0u,1u,9u,10u,11u,0x80u,0x7fffu,0x8000u,0xffffu,0x7fffffu,
                                0x502dc4u,0x7fffffffu,0x80000000u,0xf0000001u,0xfffffff6u,0xffffffffu})test(v,true);
                if(!changed)continue;
                if(op==0xa8 || (op&0xf8)==0xb0){
                    for(unsigned v=0;v<256;v++)test(v,true);
                } else if(!prefix) {
                    for(unsigned v=0;v<65536;v++){
                        test(v*UINT32_C(2654435761),false);
                        test(v<<16,false);
                    }
                }
            }
        }
        count+=pair.tests;valid+=pair.valid;
    }
    std::cout << count << " " << valid << std::endl;
    return munmap(pages,page*2);
}
