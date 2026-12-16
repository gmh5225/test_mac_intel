#include <iostream>
#include "guard-intel.h"
int main(int argc,char**argv){
    if (argc!=3) return 2;
    auto size=size_t(sysconf(_SC_PAGESIZE));
    auto *page=(uint8_t*)mmap(nullptr,size*2,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
    if (page==MAP_FAILED||mprotect(page+size,size,PROT_NONE))return 3;
    uint64_t total=0,ok=0,accesses=0;
    for (unsigned state: {0U,1U,3U,4U,2U,5U}) {
        Pair t(argv[1],argv[2],CS_MODE_64,state,false);
        for(auto *api:{&t.a,&t.b})api->iter=api->symbol<decltype(api->iter)>("cs_probe_linked_iter");
        // Every ModR/M and opcode with and without REX. The 0F
        // escape and REX, if present, each get an independent guard.
        for(unsigned rex=0;rex<=16;++rex)for(unsigned map=0;map<2;++map){
            uint8_t data[15]={};
            size_t prefix=0;
            if(rex)data[prefix++]=(uint8_t)(0x3f+rex);
            if(map)data[prefix++]=0x0f;
            auto visit=[&](size_t n,uint64_t ip) {
                auto *at=page+size-n;
                memcpy(at,data,n);
                t.run(at,n,ip);
            };
            for(size_t n=0;n<=prefix;n++)visit(n,0x7ffffffffffffffeULL);
            for (unsigned op=0; op<256; ++op) {
                data[prefix]=(uint8_t)op;
                visit(prefix+1,0xffffffffffffffffULL);
                for(unsigned mr=0;mr<256;++mr) {
                    data[prefix+1]=(uint8_t)mr;
                    data[prefix+2]=0x24;
                    data[prefix+3]=0x80;
                    data[prefix+4]=0xff;
                    data[prefix+5]=0x01;
                    data[prefix+6]=0x80;
                    data[prefix+7]=0xff;
                    visit(prefix+2,0xfffffffffffffffcULL);
                    visit(sizeof(data),0x7ffffffffffffffeULL);
                    if(mr==0xc0 || mr==0xff || mr==0x84 || mr==0x05)
                        for(size_t n=prefix+3; n<=prefix+8;++n)
                            visit(n,0x1002);
                }
            }
        }
        total+=t.tests;ok+=t.valid;accesses+=t.register_cases;
    }
    std::cout<<total<<" "<<ok<<" "<<accesses<<std::endl;
    return munmap(page,size*2);
}
