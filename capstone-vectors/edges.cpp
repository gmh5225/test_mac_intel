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
        uint8_t data[15]={};
        auto visit=[&](size_t n){
            auto *at=page+size-n;
            memcpy(at,data,n);
            t.run(at,n,0xfffffffffffffffcULL);
        };
        auto sweep=[&](unsigned lead,unsigned map,unsigned flags){
            const unsigned p=lead==0xc5?2:3;
            data[0]=lead;data[1]=map;data[p-1]=flags;
            for(unsigned n=0;n<=p;++n)visit(n);
            for(unsigned op=0;op<256;++op){
                data[p]=op;
                visit(p+1);
                for(unsigned mr=0;mr<256;++mr){
                    data[p+1]=mr;data[p+2]=0x24;data[p+3]=0x80;
                    data[p+4]=0xff;data[p+5]=0x07;data[p+6]=0x80;
                    visit(p+2);visit(15);
                    if(mr==0x05||mr==0x45||mr==0x84||mr==0xc0)
                        for(unsigned n=p+3;n<=p+7;++n)visit(n);
                }
            }
        };
        for(unsigned flags:{0xf8,0xf9,0xfa,0xfb,0xfc,0xfd,0xfe,0xff,0x55,0x00})
            sweep(0xc5,0,flags);
        for(unsigned map:{0xe1,0x01,0xa1,0xe2,0x02,0xe3})
            for(unsigned flags:{0x78,0x79,0x7a,0x7b,0x7c,0x7d,0xed,0x01})sweep(0xc4,map,flags);
        // Cover every SIB and every short displacement at a protected page.
        for(unsigned prefix:{2,3}){
            data[0]=prefix==2?0xc5:0xc4;
            for(unsigned op : {0x10,0x11,0x12,0x13,0x16,0x17,0x28,0x54,0x6e,0x6f,0x7e,0x90,0x91,0xa8,0xd6}){
                data[prefix]=op;
                for(unsigned mr:{0x04,0x4c,0xbc}){
                    data[prefix+1]=mr;
                    for(unsigned flags:{0xf8,0xf9,0xfa,0xfb,0x7d,0x01}){
                        data[1]=op==0xa8?0xe2:0xe1;data[prefix-1]=flags;
                        for(unsigned sib=0;sib<256;++sib){
                            data[prefix+2]=sib;
                            for(unsigned n=prefix+2;n<=prefix+7;++n)visit(n);
                        }
                    }
                }
            }
        }
        // Every map selector and all combinations of W, vvvv, L and pp.
        data[0]=0xc4;
        for(unsigned map=0;map<256;++map)for(unsigned flags=0;flags<256;++flags){
            data[1]=map;data[2]=flags;
            for(unsigned op:{0x10,0x28,0x54,0x6e,0x90,0xa8}){
                data[3]=op;data[4]=0x04;data[5]=0x8b;visit(6);
                data[4]=0x05;visit(9);
            }
        }
        total+=t.tests;ok+=t.valid;accesses+=t.register_cases;
    }
    std::cout<<total<<" "<<ok<<" "<<accesses<<std::endl;
    return munmap(page,size*2);
}
