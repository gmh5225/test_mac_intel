#include <algorithm>
#define main previous_public_records_main
#include "public-records.cpp"
#undef main
#include <array>
#include <map>
#include <cinttypes>
#include <sys/mman.h>
#include <unistd.h>

struct Pair {
    Api a,b;
    uint64_t tests=0,valid=0;
    bool backed=false;
    Pair(const char *left,const char *right,cs_mode mode,unsigned state):a(left,mode),b(right,mode),backed(state==1 || state==3 || state==4) {
        for (Api *s : {&a,&b}) {
            if (s->option(s->handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT) ||
                s->option(s->handle,CS_OPT_DETAIL,(state==0 || state==4) ? CS_OPT_OFF : (state==3 || state==5) ? CS_OPT_DETAIL_REAL : CS_OPT_ON))
                throw std::runtime_error("option");
        }
    }
    size_t run(const uint8_t *code,size_t size,uint64_t ip,std::string *kind=nullptr) {
        cs_insn ins[2];cs_detail det[2];const uint8_t *p[]={code,code};size_t n[]={size,size};uint64_t addr[]={ip,ip};bool ok[2];
        int seed=0x5a;
        for (unsigned i=0;i<2;i++) {
            Api &s=i?b:a;
            memset(&ins[i],seed,sizeof(cs_insn));memset(&det[i],seed,sizeof(cs_detail));
            ins[i].illegal=ins[i].is_alias=ins[i].usesAliasDetails=false;
            ins[i].detail=backed ? &det[i] : nullptr;
            ok[i]=s.iter(s.handle,&p[i],&n[i],&addr[i],&ins[i]);
            if(ins[i].detail!=(backed ? &det[i] : nullptr))throw std::runtime_error("storage ownership");
            ins[i].detail=nullptr;
        }
        if(ok[0]!=ok[1] || p[0]!=p[1] || n[0]!=n[1] || addr[0]!=addr[1] || a.error(a.handle)!=b.error(b.handle) ||
           memcmp(&ins[0],&ins[1],sizeof(cs_insn)) || memcmp(&det[0],&det[1],sizeof(cs_detail))) {
            fprintf(stderr,"mismatch ip 0x%" PRIx64 " size %zu storage %d bytes",ip,size,backed);
            for(size_t i=0;i<std::min<size_t>(size,15);++i) fprintf(stderr," %02x",code[i]);
            fprintf(stderr,"\nold %u %.31s %.159s / new %u %.31s %.159s\n",ins[0].id,ins[0].mnemonic,ins[0].op_str,ins[1].id,ins[1].mnemonic,ins[1].op_str);
            auto diff=[](const void *l,const void *r,size_t len){auto x=(const uint8_t*)l;auto y=(const uint8_t*)r;for(size_t i=0;i<len;++i)if(x[i]!=y[i]){fprintf(stderr,"byte %zu: %02x %02x\n",i,x[i],y[i]);break;}};
            diff(ins,ins+1,sizeof(cs_insn));diff(det,det+1,sizeof(cs_detail));throw std::runtime_error("public record mismatch");
        }
        if(kind && ok[0]) {
            *kind=ins[0].mnemonic;
            *kind += "/";
            for(unsigned i=0;i<det[0].x86.op_count;++i){
                auto t=det[0].x86.operands[i].type;
                *kind += t==X86_OP_MEM?'m':t==X86_OP_REG?'r':t==X86_OP_IMM?'i':'?';
            }
            *kind += code[0]==0xc4?"/vex3":code[0]==0xc5?"/vex2":code[0]==0x62?"/evex":"/legacy";
            if(code[0]==0x62 && ins[0].size>=6) {
                *kind+="/k"+std::to_string(code[3]&7);
                *kind+="/z"+std::to_string(code[3]>>7);
                *kind+="/ll"+std::to_string((code[3]>>5)&3);
                *kind+="/b"+std::to_string((code[3]>>4)&1);
            }
        }
        ++tests;valid+=ok[0];
        if(ok[0] && (!ins[0].size || size-n[0]!=ins[0].size))throw std::runtime_error("length");
        return ok[0] ? ins[0].size : 1;
    }
};
int main(int argc, char **argv)
{
    if (argc != 3) return 2;
    const size_t page = size_t(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, 2 * page, PROT_READ | PROT_WRITE,
                                               MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page, page, PROT_NONE)) return 2;
    uint64_t total=0, valid=0;
    constexpr unsigned selected[]{0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x28,0x29,0x2e,0x2f,
        0x51,0x52,0x53,0x54,0x55,0x56,0x57,0x58,0x59,0x5a,0x5b,0x5c,0x5d,0x5e,0x5f,
        0x60,0x61,0x62,0x63,0x64,0x65,0x66,0x67,0x6f,0x7f,0xd4,0xdb,0xeb,0xef,0xfd,0xfe};
    for (unsigned state=0;state!=6;++state) {
        Pair q(argv[1],argv[2],CS_MODE_64,state);
        for (Api *s : {&q.a,&q.b})
            s->iter = s->symbol<decltype(s->iter)>("cs_probe_att64");
        for (unsigned pp : {0u,0x66u,0xf2u,0xf3u})
            for (unsigned rex=0;rex<17;++rex)
                for (unsigned op=0;op<256;++op) {
                    const bool primary = std::find(std::begin(selected),std::end(selected),op) != std::end(selected);
                    for (unsigned mr=0;mr<256;mr+=(primary ? 1 : 51)) {
                        uint8_t b[10]{};
                        unsigned off=0;
                        if (pp) b[off++]=uint8_t(pp);
                        if (rex) b[off++]=uint8_t(0x3f+rex);
                        b[off++]=0x0f;
                        b[off++]=uint8_t(op);
                        b[off++]=uint8_t(mr);
                        const unsigned mod=mr>>6, rm=mr&7;
                        if (mod!=3 && rm==4) b[off++]=0x24;
                        const unsigned displ=mod==2 || (mod==0 && rm==5) ? 4 : mod==1;
                        const unsigned extent=off+displ;
                        auto run=[&](unsigned n) {
                            auto *at=pages+page-n;
                            if(n) memcpy(at,b,n);
                            q.run(at,n,UINT64_C(0xfffffffffffffffe));
                        };
                        for(uint32_t disp : {0u,0x80u,0x7fffffffu,0x80000000u}) {
                            for(unsigned i=0;i<displ;++i) b[off+i]=uint8_t(disp>>(8*i));
                            run(extent);
                            if (pp==0 && rex==0 && (mr&7)==5 && disp==0)
                                for(unsigned n=0;n<extent;++n) run(n);
                        }
                        if(mod!=3 && rm==4) {
                            b[off-1]=0x8f;
                            run(extent);
                        }
                    }
                }
        for (unsigned lead : {0xc4u, 0xc5u})
            for (unsigned map : {0xe1u, 0xe2u, 0x63u, 0xffu})
                for (unsigned flags = 0; flags < 256; flags += 3)
                    for (unsigned opcode : {0x04u, 0x05u, 0x12u, 0x16u, 0x59u, 0x77u, 0x7eu})
                        for (unsigned modrm : {0x04u, 0x44u, 0x85u, 0xc1u, 0xf8u}) {
                            uint8_t b[10] = {uint8_t(lead), uint8_t(map), uint8_t(flags),
                                             uint8_t(opcode), uint8_t(modrm), 0xa5, 0, 0, 0, 0xff};
                            if (lead == 0xc5) {
                                b[1] = uint8_t(flags);
                                b[2] = uint8_t(opcode);
                                b[3] = uint8_t(modrm);
                            }
                            for (unsigned n : {1u, 3u, 4u, 5u, 6u, 10u}) {
                                auto *at = pages + page - n;
                                memcpy(at, b, n);
                                q.run(at, n, UINT64_C(0xfffffffffffffffe));
                            }
                        }
        total+=q.tests;
        valid+=q.valid;
    }
    if(munmap(pages,2*page))return 3;
    printf("%" PRIu64 " %" PRIu64 "\n",total,valid);
}
