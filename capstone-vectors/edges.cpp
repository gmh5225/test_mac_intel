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
        // Scalar transfers and unmasked broadcasts. Cover the extension
        // bits, ModR/M, all SIB, signed disp8 and every short page tail.
        auto memory=[&](unsigned prefix,unsigned op){
            data[prefix]=op;
            for(unsigned mr=0;mr<256;mr++){
                data[prefix+1]=mr;
                data[prefix+2]=0x8b;
                data[prefix+3]=0x80;
                data[prefix+4]=0x77;
                data[prefix+5]=0;
                data[prefix+6]=0x80;
                for (unsigned n=prefix+1;n<=prefix+7;n++)visit(n);
            }
            for(unsigned mr:{0x04,0x7c,0xbc})for(unsigned sib=0;sib<256;sib++){
                data[prefix+1]=mr;data[prefix+2]=sib;data[prefix+3]=0x80;
                for(unsigned n=prefix+2;n<=prefix+7;n++)visit(n);
            }
            for(unsigned value=0;value<256;value++){
                data[prefix+1]=0x7b;data[prefix+2]=value;visit(prefix+3);
                data[prefix+1]=0x7c;data[prefix+2]=0x8b;data[prefix+3]=value;visit(prefix+4);
            }
        };
        for(unsigned ext=0;ext<8;ext++){
            data[0]=0xc4;
            data[1]=2|(ext<<5);
            for(unsigned flags:{0x79,0x7d}){
                data[2]=flags;
                for(unsigned op:{0x18,0x19})memory(3,op);
            }
            data[1]=1|(ext<<5);
            for(unsigned flags:{0x7a,0x7b}){
                data[2]=flags;
                for(unsigned op:{0x10,0x11,0x12})memory(3,op);
            }
        }
        data[0]=0xc5;
        for(unsigned flags:{0x7a,0x7b,0xfa,0xfb}){
            data[1]=flags;
            for(unsigned op:{0x10,0x11,0x12})memory(2,op);
        }
        data[0]=0x62;
        for(unsigned ext=0;ext<16;ext++){
            data[1]=2|(ext<<4);
            for(unsigned ll=0;ll<3;ll++){
                data[3]=8|(ll<<5);
                for(unsigned kind=0;kind<2;kind++){
                    data[2]=0x7d|(kind<<7);
                    memory(4,0x18+kind);
                }
            }
        }
        // Reject mask, rounding, reserved widths and illegal prefix combinations.
        data[0]=0x62;data[1]=0xf2;
        data[5]=0x44;data[6]=0x8b;data[7]=0x81;
        for(unsigned w=0;w<256;w++)for(unsigned ll=0;ll<256;ll++){
            data[2]=w;data[3]=ll;
            for(unsigned op:{0x18,0x19}){
                data[4]=op;
                visit(5);visit(6);visit(8);
            }
        }
        // EVEX duplication and 128-bit broadcast: register bank, compressed
        // displacement, mapped SIB and no-base, reserved P1/P2, masked forms.
        for (unsigned ext=0;ext<16;ext++)for(unsigned ll=0;ll<3;++ll){
            data[1]=(ext<<4)|1;data[3]=8|(ll<<5);
            data[2]=0xff;memory(4,0x12);
            data[2]=0x7e;memory(4,0x12);memory(4,0x16);
            data[1]=(ext<<4)|2;
            data[2]=0x7d;memory(4,0x1a);
            data[2]=0xfd;memory(4,0x1a);
        }
        data[5]=0x44;data[6]=0x8b;data[7]=0x80;
        for(unsigned op:{0x12,0x16,0x1a})for(unsigned p1=0;p1<256;p1++)
            for(unsigned p2=0;p2<256;p2++){
                data[1]=op==0x1a?0xf2:0xf1;
                data[2]=p1;data[3]=p2;data[4]=op;
                visit(5);visit(6);visit(8);
            }
        // Additional visits per public mode: 27009024
        // VEX3.0F3A immediate permutes and insert/extract, and 0F38 indexed alternating FMAs.
        data[0]=0xc4;
        for (unsigned ext=0;ext<8;ext++)for(unsigned op:{4,5,0x18,0x19,0xa6,0xa7}){
            data[1]=(ext<<5)|(op<0xa6?3:2);data[3]=op;
            for(unsigned payload=0;payload<256;payload++){
                data[2]=payload;data[5]=0x8b;data[6]=0x80;data[7]=0xf0;
                data[8]=0x12;data[9]=0x80;data[10]=0xff;
                for(unsigned mr=0;mr<256;mr++){
                    data[4]=mr;
                    for(unsigned n:{4,5,6,7,8,10,11,15})visit(n);
                }
            }
            for(unsigned payload:{0x79,0x7d,0x05,0x81,0xf5,0x75}){
                data[2]=payload;
                for(unsigned m:{4,0x44,0x84}){
                    data[4]=m;
                    for(unsigned sib=0;sib<256;sib++){
                        data[5]=sib;
                        for(unsigned n=5;n<=11;n++)visit(n);
                    }
                }
                // All imm8 display thresholds, zero/negative disp8, RIP and no displacement.
                for(unsigned u=0;u<256;u++){
                    data[4]=0x54;data[5]=0x8b;data[6]=u;data[7]=255-u;visit(8);
                    data[4]=0x45;data[5]=u;data[6]=255-u;visit(7);
                    data[4]=0x05;data[9]=u;visit(10);
                    data[4]=0x0c;data[5]=0x24;data[6]=u;visit(7);
                }
            }
        }
        // Additional visits per public mode: 626688
        // Every REX, ModR/M and imm8, including CL and memory controls.
        for(unsigned r=0;r<=16;r++){
            unsigned p=r==16?0:1;
            data[0]=0x40|r;data[p]=0x0f;
            for(unsigned op:{0xa4,0xa5,0xac,0xad}){
                data[p+1]=op;
                for(unsigned mr=0;mr<256;mr++){
                    data[p+2]=mr;
                    data[p+3]=0x80;
                    visit(p+2);visit(p+3);visit(p+4);visit(15);
                    if(mr>=192 && !(op&1))
                        for(unsigned imm=0;imm<256;imm++){
                            data[p+3]=imm;
                            visit(p+4);
                        }
                }
            }
        }
        // EVEX.0F C6: all 32^3 register tuples at all six lengths/widths,
        // every control value, masked/broadcast and reserved neighbours.
        {
            uint8_t prev[sizeof(data)];
            memcpy(prev, data, sizeof(data));
            data[0]=0x62;data[4]=0xc6;
            for(unsigned w=0;w<2;++w)for(unsigned vl=0;vl<3;++vl)
              for(unsigned ext=0;ext<16;++ext)for(unsigned src=0;src<32;++src)
               for(unsigned mr=192;mr<256;++mr){
                data[1]=1|(ext<<4);
                data[2]=4|(w*0x81)|((~src&15)<<3);
                data[3]=(vl<<5)|((src&16)?0:8);
                data[5]=mr;data[6]=(ext*17+src*11+mr);
                visit(5);visit(6);visit(7);visit(15);
               }
            for(unsigned w=0;w<2;++w)for(unsigned vl=0;vl<4;++vl)
             for(unsigned f:{0,1,7,0x80,0x81,0x87,0x10,0x17}){
                data[1]=0xf1;data[2]=0x6c|w*0x81;data[3]=(vl<<5)|8|f;
                for(unsigned mr:{0xdd,0x01,0x44,0x85}){
                    data[5]=mr;
                    for(unsigned v=0;v<256;++v){
                        data[6]=v;
                        visit(6);visit(7);visit(8);visit(15);
                    }
                }
             }
            memcpy(data, prev, sizeof(data));
        }
        // Include every REX extension combination and the no-REX encodings.
        for(unsigned lead:{0xf2,0xf3})for(unsigned r=0;r<=16;r++){
            data[0]=lead;data[1]=0x40+r;
            const unsigned i=1+(r!=16);data[i]=0x0f;
            for(unsigned op:{0x12,0x58,0x59,0x5a,0x5b,0x5c,0x5d,0x5e,0x5f,0x7e}){
                data[i+1]=op;
                for(unsigned mr=0;mr<256;mr++){
                    data[i+2]=mr;
                    visit(i+1);visit(i+2);visit(i+3);visit(15);
                }
            }
        }
        // VEX register forms, including all merge-source and width fields.
        for(unsigned ext=0;ext<10;ext++)for(unsigned v=0;v<16;v++){
            const unsigned prefix=ext<8?3:2;
            data[0]=prefix==2?0xc5:0xc4;
            data[1]=1|(ext<<5);
            for(unsigned low:{2,3,7}) {
                data[prefix-1]=(prefix==2&&ext==9?128:0)|(v<<3)|low;
                for(unsigned op:{0x58,0x59,0x5c,0x5d,0x5e,0x5f,0xd0,0x7e}){
                    data[prefix]=op;
                    for(unsigned mr=0xc0;mr<256;mr++) {
                        data[prefix+1]=mr;
                        visit(prefix+2);visit(15);
                    }
                }
            }
        }
        data[0]=0xc4;
        for(unsigned ext=0;ext<8;ext++){
            data[1]=3|(ext<<5);
            for(unsigned flags:{0x79,0x7d}){
                data[2]=flags;
                for(unsigned op:{4,5}){
                    data[3]=op;
                    for(unsigned mr=0xc0;mr<256;mr++) {
                        data[4]=mr;visit(5);
                        for(unsigned imm=0;imm<256;imm++){
                            data[5]=imm;visit(6);
                        }
                    }
                }
            }
        }
        // All group selectors, ModR/M and SIB, with and without each REX.
        for(unsigned op:{0x18,0xaf,0x12,0x13,0x16,0x17}) for(unsigned p=0;p<17;++p) {
            const unsigned off=2+(p!=0);
            data[0]=0x3f+p;data[off-2]=0x0f;data[off-1]=op;
            for(unsigned mr=0;mr<=255;++mr) {
                data[off]=mr;
                const unsigned ns=(mr&7)==4 && mr<0xc0 ? 256 : 1;
                for(unsigned sib=0;sib<ns;++sib) {
                    for(unsigned d:{0U,1U,0x7fU,0x80U,0xffU}) {
                        memset(data+off+1,d,15-off-1);
                        if (ns>1)data[off+1]=sib;
                        for(unsigned n=off;n<=off+6;++n)visit(n);
                    }
                }
            }
        }

        for(unsigned ext=0;ext<8;ext++){
            data[0]=0xc4;data[1]=2|(ext<<5);data[2]=0x7d;
            memory(3,0x1a);
            data[1]=1|(ext<<5);
            for(unsigned flags:{0x78,0x79,0x7c,0x7d,0xf8,0xf9,0xfc,0xfd}){
                data[2]=flags;
                for(unsigned op:{0x10,0x11})memory(3,op);
            }
        }
        data[0]=0xc5;
        for(unsigned flags:{0x78,0x79,0x7c,0x7d,0xf8,0xf9,0xfc,0xfd}){
            data[1]=flags;
            for(unsigned op:{0x10,0x11})memory(2,op);
        }
        data[0]=0x62;
        for(unsigned ext=0;ext<16;ext++){
            data[1]=1|(ext<<4);
            for(unsigned p1:{0x7c,0xfd})for(unsigned op:{0x10,0x11}){
                data[2]=p1;
                for(unsigned p2:{0x09,0x2a,0x4f,0x89,0xaf,0xc9}){
                    data[3]=p2;
                    memory(4,op);
                }
            }
        }

        for(unsigned ext=0;ext<8;ext++) {
            data[0]=0xc4;data[1]=(ext<<5)|2;data[3]=0xf7;
            for(unsigned flags=0;flags<256;flags++) {
                data[2]=flags;
                for(unsigned mr=0;mr<256;mr++) {
                    data[4]=mr;data[5]=0x24;data[6]=0x80;
                    for(unsigned n=4;n<=7;n++)visit(n);
                }
            }
            for(unsigned flags:{0x81,0x82,0x83,0xf9,0xfa,0xfb}){
                data[2]=flags;
                for(unsigned sib=0;sib<256;sib++){
                    data[4]=0x44;data[5]=sib;data[6]=0xff;
                    visit(6);visit(7);
                }
                for(unsigned disp=0;disp<256;disp++){
                    data[4]=0x45;data[5]=disp;
                    visit(6);
                    data[4]=0x44;data[5]=0x24;data[6]=disp;
                    visit(7);
                }
            }
        }
        for(unsigned p=0;p<17;++p){
            unsigned off=p!=0;
            data[0]=p+0x3f;data[off]=0x8d;
            for(unsigned mr=4;mr<64;mr+=8){
                data[off+1]=mr;
                for(unsigned sib=0;sib<256;++sib){
                    data[off+2]=sib;
                    for(unsigned v:{0U,1U,9U,10U,127U,128U,0x80000000U,0x7fffffffU,0xfffffff6U,0xffffffffU}){
                        memcpy(data+off+3,&v,4);
                        for(unsigned n=0;n<=off+7;++n)visit(n);
                    }
                }
            }
        }
        data[0]=0xc5;
        for(unsigned flags=0;flags<256;++flags)for(unsigned op:{0x90,0x91,0x92,0x93}){
            data[1]=flags;data[2]=op;
            for(unsigned mr=0xc0;mr<=255;mr++){data[3]=mr;visit(3);visit(4);}
        }
        for(unsigned ext=0;ext<8;ext++){
            data[0]=0xc4;data[1]=1|(ext<<5);
            for(unsigned flags:{0x7a,0x7b,0x7e,0x7f}){
                data[2]=flags;memory(3,0x12);memory(3,0x16);
            }
        }
        data[0]=0xc5;
        for(unsigned flags:{0x7a,0x7b,0x7e,0x7f,0xfa,0xfb,0xfe,0xff}){
            data[1]=flags;memory(2,0x12);memory(2,0x16);
        }
        data[0]=0x62;
        for(unsigned ext=0;ext<16;ext++){
            data[1]=2|(ext<<4);
            for(unsigned p1:{0x05,0x85})for(unsigned op:{0xa6,0xa7,0xa8,0xb8}){
                data[2]=p1|(ext<<3);
                for(unsigned p2:{0x40,0x48,0x50,0x58}){
                    data[3]=p2;
                    memory(4,op);
                }
            }
        }
        for(unsigned p1=0;p1<256;++p1)for(unsigned p2=0;p2<256;++p2)
            for(unsigned op:{0xa6,0xa7,0xa8,0xb8}){
                data[1]=0xf2;data[2]=p1;data[3]=p2;data[4]=op;
                data[5]=0x44;data[6]=0x8b;data[7]=0x80;
                visit(6);visit(7);visit(8);
            }

        // W, LL, b, vvvv, zeroing, K0..K7 including reserved forms.
        for(unsigned ext=0;ext<16;ext++)
            for(unsigned p1:{0x7c,0xfd,0xfc,0x7d,0x78,0x74})
                for(unsigned p2=0;p2<256;++p2)
                    for(unsigned op:{0x10,0x11}){
                        data[1]=1|(ext<<4);data[2]=p1;data[3]=p2;data[4]=op;
                        data[5]=0x44;data[6]=0x8b;data[7]=0x80;
                        visit(5);visit(6);visit(7);visit(8);
                        data[5]=0x05;visit(10);
                        data[5]=0xc0;visit(6);
                    }
        total+=t.tests;ok+=t.valid;accesses+=t.register_cases;
    }
    // Scan-only: the ordinary text guard above does not go through the packed reader.
    // Check the public iterator against the parent at a protected page boundary.
    for (unsigned state : {0U,4U}) {
        Pair t(argv[1],argv[2],CS_MODE_64,state,false);
        for (auto *api : {&t.a,&t.b}) {
            api->iter=api->symbol<decltype(api->iter)>("cs_probe_linked_iter");
            if (api->option(api->handle,CS_OPT_TEXT,CS_OPT_OFF)) throw std::runtime_error("scan");
        }
        uint8_t x[15]={0x62,0xf2,0x7d,0x48,0xb8,0xc1,0x8d,0x80,0x11,0xff,0x7f,0x28,0,0,0};
        auto test = [&](unsigned n) {
            uint8_t *at=page+size-n;
            memcpy(at,x,n);
            t.run(at,n,0xfffffffffffffff9ULL);
        };
        // Both complete groups, every ModR/M, every applicable SIB and all
        // cuts before/at/after the end with no room to read the next byte.
        {
            uint8_t original[sizeof(x)];
            memcpy(original, x, sizeof(x));
            for(unsigned op:{0xfe,0xff})for(unsigned mr=0;mr<256;mr++){
                x[0]=op;x[1]=mr;
                const unsigned count=(mr<0xc0&&(mr&7)==4)?256:1;
                for(unsigned sib=0;sib<count;sib++){
                    x[2]=sib;
                    for(unsigned n=1;n<=8;n++)test(n);
                    test(15);
                }
            }
            memcpy(x, original, sizeof(x));
        }
        // Every VEX2 payload and ModR/M. VEX3 map 1 shares its plan reader,
        // but R and W are in different bytes. Never treat a reserved form as 4 bytes.
        for(unsigned ext=0;ext<=8;ext++)for(unsigned flags=0;flags<256;flags++)
            for(unsigned op:{0x90,0x91,0x92,0x93}){
                unsigned p=ext==8?2:3;
                x[0]=ext==8?0xc5:0xc4;x[1]=1|(ext<<5);x[p-1]=flags;x[p]=op;
                for(unsigned mr=0;mr<256;mr++){
                    x[p+1]=mr;x[p+2]=0x25;x[p+3]=0x80;
                    test(p+1);test(p+2);test(15);
                }
            }
        // ENDBR, adjacent F3 escapes, NOP extent and segment/size overrides.
        for (unsigned f:{0x66,0xf3}){
            x[0]=f;
            for(unsigned b=0;b<256;b++){
                x[1]=b;x[2]=0x1e;
                for(unsigned v=0;v<256;v++){
                    x[3]=v;test(1);test(2);test(3);test(4);test(15);
                }
            }
        }
        for(unsigned cs:{1,2}){
            x[0]=x[1]=0x66;x[cs]=0x2e;x[cs+1]=0x0f;x[cs+2]=0x1f;
            for(unsigned mr=0;mr<256;mr++)for(unsigned sib=0;sib<256;sib++){
                x[cs+3]=mr;x[cs+4]=sib;
                for(unsigned n=1;n<=12;n++)test(n);
            }
        }
        // Register masks, full pp and source domain and memory truncation.
        x[0]=0x62;
        for(unsigned op:{0xc6,0x7f,0xa6,0xa7,0xb8}){
            x[4]=op;x[1]=op==0xc6?0xf1:0xf2;
            for(unsigned a=0;a<256;a++)for(unsigned b=0;b<256;b++){
                x[2]=a;x[3]=b;
                for(unsigned mr:{0x04,0x44,0x85,0xc0}){
                    x[5]=mr;x[6]=0xad;
                    test(5);test(6);test(7);test(8);test(11);
                }
            }
        }
        for(unsigned ext=0;ext<16;++ext)for(unsigned op:{0xa6,0xa7,0xb8})
            for(unsigned a:{5,0xfd})for(unsigned b:{0x40,0x58}){
                x[1]=(ext<<4)|2;x[2]=a;x[3]=b;x[4]=op;
                for(unsigned mr=0;mr<256;mr++){
                    x[5]=mr;
                    const unsigned count=(mr<0xc0&&(mr&7)==4)?256:1;
                    for(unsigned sib=0;sib<count;++sib){
                        x[6]=sib;
                        for(unsigned n=6;n<=11;n++)test(n);
                    }
                }
            }
        // Every P0, pp/W, LL and opcode. Include short register and indexed tails.
        for(unsigned p0=0;p0<256;++p0)for(unsigned op=0;op<256;++op)
            for(unsigned key=0;key<24;key++){
                x[1]=p0;x[2]=0x7c|((key/3)&3)|((key/12)<<7);
                x[3]=8|((key%3)<<5);x[4]=op;x[5]=0xc1;
                test(6);test(7);
                x[5]=0x84;test(10);test(11);test(12);
            }
        x[1]=0xf2;
        // Source extensions, reserved encodings, rounding, masks, zeroing.
        for(unsigned op:{0x98,0xaa,0xb8,0xba,0xbc,0xbe,0xb9,0x18,0x19,0x1a,0x49,0x4a,0x75,0x90,0xff})
            for(unsigned p1=0;p1<256;++p1)for(unsigned p2=0;p2<256;++p2) {
                x[2]=p1;x[3]=p2;x[4]=op;x[5]=0xef;
                test(5);test(6);test(15);
                x[5]=0x44;test(7);test(8);
            }
        x[1]=0xf1;
        for(unsigned op:{0x12,0x16})for(unsigned p1=0;p1<256;++p1)
            for(unsigned p2=0;p2<256;++p2){
                x[2]=p1;x[3]=p2;x[4]=op;x[5]=0x44;x[6]=0x8b;
                test(5);test(6);test(7);test(8);test(15);
            }
        x[1]=0xf2;
        // Every ModR/M and SIB in canonical FMA forms, both W, every LL.
        for(unsigned order:{0x90,0xa0,0xb0})for(unsigned kind:{8,10,12,14})
            for(unsigned p1:{0x05,0x85})for(unsigned p2:{0,0x20,0x40}){
                x[2]=p1;x[3]=p2;x[4]=order+kind;
                for(unsigned mr=0;mr<256;mr++){
                    x[5]=mr;
                    const unsigned count=(mr<0xc0&&(mr&7)==4)?256:1;
                    for(unsigned sib=0;sib<count;++sib){
                        x[6]=sib;
                        for(unsigned n=6;n<=11;n++)test(n);
                    }
                }
            }

        // W, LL, b, vvvv, zeroing, K0..K7 including reserved forms.
        for(unsigned ext=0;ext<16;ext++)
            for(unsigned p1:{0x7c,0xfd,0xfc,0x7d,0x78,0x74})
                for(unsigned p2=0;p2<256;++p2)
                    for(unsigned op:{0x10,0x11}){
                        x[1]=1|(ext<<4);x[2]=p1;x[3]=p2;x[4]=op;
                        x[5]=0x44;x[6]=0x8b;x[7]=0x80;
                        test(5);test(6);test(7);test(8);
                        x[5]=0x05;test(10);
                        x[5]=0xc0;test(6);
                    }
        total+=t.tests;ok+=t.valid;accesses+=t.register_cases;
    }
    std::cout<<total<<" "<<ok<<" "<<accesses<<std::endl;
    return munmap(page,size*2);
}
