#include <iostream>
#include "guard-intel.h"

int main(int argc, char **argv) {
    if (argc != 3) return 2;
    const size_t page = size_t(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, 2 * page,
        PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page, page, PROT_NONE)) return 2;
    uint64_t count=0,valid=0;
    for (unsigned state : {0,1,3,4}) {
        Pair pair(argv[1],argv[2],CS_MODE_64,state,false);
        for (unsigned pp=0; pp<=16; ++pp) {
            uint8_t raw[16]={};
            const size_t lead=pp!=0;
            if(lead)raw[0]=0x3f+pp;
            auto test = [&](unsigned op,int modrm,uint32_t v,unsigned size,bool truncate) {
                uint8_t *out=raw+lead;
                *out++=op;
                if(modrm>=0)*out++=modrm;
                memcpy(out,&v,size);out+=size;
                for(size_t len=truncate ? 1 : size_t(out-raw);len<=size_t(out-raw);++len) {
                    auto *at=pages+page-len;
                    memcpy(at,raw,len);
                    pair.run(at,len,UINT64_MAX-2);
                }
            };
            for(unsigned op=0;op<256;op++) {
                if((op&0xf8)==0xb0 || (op&0xc6)==4 || (op&0xfe)==0xa8) {
                    if ((op&0xf8)==0xb0 || !(op&1)) {
                        for(unsigned v=0;v<=255;v++) test(op,-1,v,1,v==0);
                    } else {
                        for (uint32_t v : {0u,1u,9u,10u,11u,0x7fu,0x80u,0xffu,0xffffu,
                                           0x7fffffffu,0x80000000u,0xffffffffu})
                            test(op,-1,v,4,true);
                    }
                }
            }
            for(unsigned op:{0x80,0xf6})
                for (unsigned mr=0;mr<=255;mr++) {
                    if(mr>=192 && (op==0x80 || (mr&0x38)==0)) {
                        for(unsigned v=0;v<=255;v++) test(op,mr,v,1,v==0);
                    } else test(op,mr,0x80,1,true);
                }
        }
        count+=pair.tests;valid+=pair.valid;
    }
    std::cout << count << " " << valid << std::endl;
    return munmap(pages,page*2);
}
