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
    if (pages == MAP_FAILED || mprotect(pages+page,page,PROT_NONE)) return 2;
    using Count = unsigned (*)();
    const std::initializer_list<uint8_t> prefixes[] = {
        {}, {0x66}, {0x66,0x2e}, {0x66,0x66,0x2e}, {0x2e}, {0x66,0x66},
        {0x48}, {0x66,0x48}, {0x67}, {0xf3}, {0x2e,0x66}, {0x65}, {0x66,0x66,0x66}
    };
    uint64_t total=0, valid=0, direct=0;
    for (auto mode : {CS_MODE_16,CS_MODE_32,CS_MODE_64})
        for (bool intel : {false,true})
            for (unsigned state=0;state<6;++state) {
                Pair q(argv[1],argv[2],mode,state);
                for (Api *a : {&q.a,&q.b}) {
                    a->iter=a->symbol<decltype(a->iter)>("cs_probe_att64");
                    if (intel && a->option(a->handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_INTEL))
                        return 2;
                }
                const auto old_full=q.a.symbol<Count>("cs_probe_full_decodes");
                const auto new_full=q.b.symbol<Count>("cs_probe_full_decodes");
                for (const auto &prefix : prefixes)
                    for (unsigned mr=0;mr<256;++mr) {
                        uint8_t bytes[14]{};
                        std::copy(prefix.begin(),prefix.end(),bytes);
                        const unsigned op=prefix.size();
                        bytes[op]=0x0f; bytes[op+1]=0x1f; bytes[op+2]=uint8_t(mr);
                        const unsigned header=op+3, mod=mr>>6, rm=mr&7;
                        const bool sib=mod!=3 && rm==4;
                        const unsigned cases=sib && (mr&0x38)==0 ? 256 : 1;
                        for (unsigned s=0;s<cases;++s) {
                            if (sib) bytes[header]=uint8_t(s);
                            const bool absolute=mod==0 && (sib ? (s&7)==5 : rm==5);
                            const unsigned disp_size=mod==3 ? 0 : mod==2 || absolute ? 4 : mod;
                            const unsigned offset=header+sib, extent=offset+disp_size;
                            for (uint32_t d : {0u,0x7fu,0xffu,UINT32_C(0x80000000),UINT32_MAX}) {
                                for (unsigned i=0;i<disp_size;++i) bytes[offset+i]=uint8_t(d>>(8*i));
                                auto check=[&](unsigned n) {
                                    uint8_t *start=pages+page-n;
                                    if (n) memcpy(start,bytes,n);
                                    const uint64_t before=q.valid;
                                    q.run(start,n,UINT64_C(0xfffffffe));
                                    const bool added=old_full() && !new_full();
                                    const bool allowed=mode==CS_MODE_64 && mod!=3 && !(mr&0x38)
                                        && (!op || bytes[0]==0x66) && n>=extent;
                                    if (old_full()!=new_full() && (!added || !allowed || q.valid==before)) {
                                        fprintf(stderr,"unexpected NOP route in mode %u len %u prefix %u modrm %02x sib %02x\n",
                                                mode,n,op,mr,s);
                                        exit(1);
                                    }
                                    direct+=added;
                                };
                                check(extent);
                                if ((mr&0x38)==0 && d==0 && (s%7)==0)
                                    for (unsigned n=0;n<extent;++n) check(n);
                            }
                        }
                    }
                total+=q.tests;
                valid+=q.valid;
            }
    if (munmap(pages,2*page)) return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",total,valid,direct);
}
