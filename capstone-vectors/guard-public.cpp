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
            if (s->option(s->handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_INTEL) ||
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
int main(int argc, char **argv) {
    if (argc != 3) return 1;
    const size_t page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0));
    if (pages==MAP_FAILED || mprotect(pages+page,page,PROT_NONE)) return 2;
    uint64_t tests=0, good=0;
    for (unsigned state=0; state<6; ++state) {
        Pair pair(argv[1],argv[2],CS_MODE_32,state);
        for (unsigned prefix : {0u,0x66u,0xf2u,0xf3u}) for (unsigned op=0; op<256; ++op) {
            const bool sweep=op==0x10 || op==0x28 || op==0x58 || op==0x6e || op==0x6f || op==0x7e || op==0xd6 || op==0xc4 || op==0xe7;
            for (unsigned mod=0;mod<3;++mod) for (unsigned reg : {0u,7u}) for (unsigned sib=0;sib<256;++sib) {
                if (!sweep && (sib%13)!=0 && sib!=0x24 && sib!=0x25 && sib!=0xff) continue;
                uint8_t bytes[15]={};
                size_t pos=0;
                if (prefix) bytes[pos++]=uint8_t(prefix);
                bytes[pos++]=0x0f; bytes[pos++]=uint8_t(op);
                bytes[pos++]=uint8_t((mod<<6)|(reg<<3)|4); bytes[pos++]=uint8_t(sib);
                const unsigned disp=mod==1?1:mod==2 || (!mod && (sib&7)==5)?4:0;
                auto verify=[&](size_t n) {
                    auto *end=pages+page-n;
                    if (n) memcpy(end,bytes,n);
                    pair.run(end,n,UINT64_C(0xfffffff0));
                };
                for (uint32_t v : {0u,9u,10u,0x80u,0x7fffffffu,0x80000000u,0xffffffffu}) {
                    if (!disp && v) continue;
                    for(unsigned j=0;j<disp;++j) bytes[pos+j]=uint8_t(v>>(8*j));
                    const size_t size=pos+disp;
                    if (!v) for (size_t n=0;n<size;++n) verify(n);
                    verify(size);
                    bytes[size]=0xf1;
                    verify(size+1);
                }
            }
        }
        tests+=pair.tests;good+=pair.valid;
    }
    if (munmap(pages,2*page)) return 3;
    std::printf("%" PRIu64 " %" PRIu64 "\n",tests,good);return good?0:4;
}
