#include <iostream>
#include "guard-intel.h"
int main(int argc,char**argv) {
    if(argc!=3) return 2;
    auto page=size_t(sysconf(_SC_PAGESIZE));
    auto *p=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0));
    if(p==MAP_FAILED||mprotect(p+page,page,PROT_NONE))return 3;
    uint64_t total=0, valid=0;
    for(unsigned state:{0,1,3,4}){
        Pair t(argv[1],argv[2],CS_MODE_32,state,false);
        for(unsigned pref : {0,0x66,0xf2,0xf3}) {
            for (unsigned op : {0x12,0x13,0x16,0x17})
                for (unsigned mr=0; mr<=255; mr++)
                    for (unsigned sib=0; sib<((mr<192&&(mr&7)==4)?256:1); sib++){
                        uint8_t raw[]={uint8_t(pref),15,uint8_t(op),uint8_t(mr),uint8_t(sib),0x80,0x81,0x7f,0xf0};
                        for (size_t n=1; n<=sizeof(raw)-!pref;n++){
                            auto*at=p+page-n;memcpy(at,raw+!pref,n);t.run(at,n,0xfffffffc);
                        }
                    }
        }
        total+=t.tests;valid+=t.valid;
    }
    std::cout << total << " " << valid << std::endl;
    return munmap(p,page*2);
}
