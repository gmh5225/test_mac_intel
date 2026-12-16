#include <iostream>
#include "guard-intel.h"
int main(int argc,char**argv){
    if (argc!=3) return 2;
    auto size=size_t(sysconf(_SC_PAGESIZE));
    auto *page=(uint8_t*)mmap(nullptr,size*2,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
    if (page==MAP_FAILED||mprotect(page+size,size,PROT_NONE))return 3;
    uint64_t total=0,ok=0,accesses=0;
    for (unsigned state: {0U,1U,3U,4U,2U,5U}) {
        Pair t(argv[1],argv[2],CS_MODE_32,state,false);
        for(auto *api:{&t.a,&t.b})api->iter=api->symbol<decltype(api->iter)>("cs_probe_linked_iter");
        for (unsigned op=0;op<256;op++)for(unsigned mr=0;mr<256;mr++){
            const bool changed= op==0x10 || op==0x11 || op==0x14 || op==0x15 || op==0x28 || op==0x29 || op==0x54 || op==0x55 || op==0x56 || op==0x57 || op==0x58 || op==0x59 || op==0x5c || op==0x5d || op==0x5e || op==0x5f || op==0xc6;
            const bool address=(mr<192 && (mr&7)==4);
            unsigned limit=(changed && address) ? 256:1;
            for(unsigned i=0;i<limit;i++){
                uint8_t data[]={0x0f,(uint8_t)op,(uint8_t)mr,(uint8_t)(limit>1?i:0x95),0x80,0xff,0x01,0x80,0xff};
                for(size_t n=1;n<=sizeof(data);n++){
                    auto *at=page+size-n;
                    memcpy(at,data,n);
                    t.run(at,n,0xfffffffc);
                }
            }
        }
        // Sweep every 66 0F ModR/M, even when the 66 opcode does not select SSE.
        // Test 1-, 2- and 3-byte inputs without mapping space for ModR/M.
        for (unsigned pfx: {0x66U,0xf3U}) {
            for (unsigned op=0;op<256;++op) for(unsigned mr=0;mr<256;++mr) {
                uint8_t data[]={(uint8_t)pfx,0x0f,(uint8_t)op,(uint8_t)mr,0x24,0x80,0xff,0x01,0x80,0xff};
                for(size_t n=1;n<=sizeof(data);++n) {
                    auto *at=page+size-n;
                    memcpy(at,data,n);
                    t.run(at,n,0xfffffffc);
                }
            }
            for (unsigned next=0;next<256;++next){
                uint8_t data[]={(uint8_t)pfx,(uint8_t)next,0x90,0xc0,0xff,0xff};
                for(size_t n=1;n<=sizeof(data);++n) {
                    auto *at=page+size-n;
                    memcpy(at,data,n);
                    t.run(at,n,0x1002);
                }
            }
        }
        // All SHUFPS immediates with a register and with a stack source.
        for(unsigned i=0;i<256;i++)for(unsigned mr:{0x44,0xc1}){
            uint8_t data[]={0x0f,0xc6,(uint8_t)mr,0x24,0x80,(uint8_t)i};
            size_t n=mr==0xc1 ? 4:6;
            data[n-1]=(uint8_t)i;
            auto *at=page+size-n;memcpy(at,data,n);t.run(at,n,0x1002);
        }
        total+=t.tests;ok+=t.valid;accesses+=t.register_cases;
    }
    std::cout<<total<<" "<<ok<<" "<<accesses<<std::endl;
    return munmap(page,size*2);
}
