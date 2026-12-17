#include <iostream>
#include "guard-intel.h"
int main(int argc,char**argv){
    if (argc!=3) return 2;
    auto size=size_t(sysconf(_SC_PAGESIZE));
    auto *page=(uint8_t*)mmap(nullptr,size*2,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
    if (page==MAP_FAILED||mprotect(page+size,size,PROT_NONE))return 3;
    uint64_t total=0,ok=0,accesses=0;
    for (const char *route : {"cs_probe_linked_iter","cs_probe_att64"})
    for (unsigned state: {0U,1U,3U,4U,2U,5U}) {
        Pair t(argv[1],argv[2],CS_MODE_64,state,false);
        for(auto *api:{&t.a,&t.b}){
            api->iter=api->symbol<decltype(api->iter)>(route);
            if (api->option(api->handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT)) return 4;
        }
        uint8_t data[15]={};
        auto visit=[&](size_t n){
            auto *at=page+size-n;
            memcpy(at,data,n);
            t.run(at,n,0xfffffffffffffffcULL);
        };
        // Every REX and stack register, both adjacent opcode groups, all lengths.
        for(unsigned rex=0x40;rex<0x50;++rex)
        for(unsigned op=0x40;op<0x70;++op){
            data[0]=rex;data[1]=op;data[2]=0xaa;data[3]=0x55;
            for(unsigned n=0;n<=4;++n)visit(n);
        }
        // Every VPERMIL control and register, both LL and all R/X/B bits.
        for(unsigned ext=0;ext<8;++ext)
        for(unsigned ll=0;ll<2;++ll)
        for(unsigned op:{4U,5U})
        for(unsigned mr=0xc0;mr<=0xff;++mr)
        for(unsigned imm=0;imm<256;++imm){
            data[0]=0xc4;data[1]=0xe3^(ext<<5);data[2]=0x79|(ll<<2);
            data[3]=op;data[4]=mr;data[5]=imm;
            visit(5);visit(6);
        }
        // Exercise vvvv, R/X/B, W/L, group, all immediates, all byte extents.
        for(unsigned p:{2U,3U,4U}){
            for(unsigned op=0x71;op<=0x73;++op)
            for(unsigned group=0;group<8;++group)
            for(unsigned wl=0;wl<(p==4?8U:p==3?4U:2U);++wl)
            for(unsigned j=0;j<(p==4?1024U:256U);++j) {
                unsigned dst=j&(p==4?31:15),src=j>>(p==4?5:4);
                data[0]=p==4?0x62:p==3?0xc4:0xc5;
                if(p==4){
                    data[1]=0xf1^((src&24)<<2);
                    data[2]=((wl>>2)<<7)|((~dst&15)<<3)|5;
                    data[3]=((wl&3)<<5)|((~dst&16)>>1);
                }else{
                    data[1]=1|((~(src>>3)&1)<<5)|((j&3)<<6);
                    data[p-1]=((p==2?(j>>7):(wl>>1))<<7)|((~dst&15)<<3)|((wl&1)<<2)|1;
                }
                data[p]=op;
                data[p+1]=0xc0|(group<<3)|(src&7);
                data[p+2]=j*37;
                for(unsigned n=0;n<=p+3;n++) visit(n);
                visit(15);
            }
            // Sweep every ModR/M and corrupt prefix byte in turn, including wrong maps,
            // reserved groups, zeroing, writemask, rounding, and memory forms.
            for(unsigned op=0x70;op<=0x74;++op)
            for(unsigned field=1;field<p;++field)
            for(unsigned b=0;b<256;++b)
            for(unsigned mr=0;mr<256;++mr){
                data[0]=p==4?0x62:p==3?0xc4:0xc5;
                data[1]=p==4?0xf1:p==3?0xe1:0xfd;
                data[2]=p==4?0x6d:0x7d;
                data[3]=0x48;
                data[field]=b;data[p]=op;data[p+1]=mr;data[p+2]=0xff;
                visit(p+2);visit(p+3);
            }
        }
        total+=t.tests;ok+=t.valid;accesses+=t.register_cases;
    }
    std::cout<<total<<" "<<ok<<" "<<accesses<<std::endl;
    return munmap(page,size*2);
}
