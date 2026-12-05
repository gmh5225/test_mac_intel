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
int main(int argc,char **argv) {
    if(argc!=3)return 1;
    const size_t page=static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *pages=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0));
    if(pages==MAP_FAILED || mprotect(pages+page,page,PROT_NONE))return 2;
    uint64_t tests=0,valid=0;
    for(unsigned state=0;state<6;++state){
        Pair pair(argv[1],argv[2],CS_MODE_32,state);
        for(unsigned prefix:{0x66u,0xf2u,0xf3u})for(unsigned op:{0xc4u,0xe7u}){
            for(unsigned mr=0;mr<256;++mr){
                const unsigned mod=mr>>6,rm=mr&7;
                const bool sib=mod<3 && rm==4;
                for(unsigned sx=0;sx<(sib?256u:1u);++sx){
                    uint8_t bytes[15]={uint8_t(prefix),0x0f,uint8_t(op),uint8_t(mr)};
                    size_t start=4;
                    if(sib)bytes[start++]=uint8_t(sx);
                    const unsigned width=mod==1?1:mod==2||(!mod&&(rm==5||(sib&&(sx&7)==5)))?4:0;
                    auto run=[&](size_t size){
                        auto *end=pages+page-size;
                        if(size)memcpy(end,bytes,size);
                        pair.run(end,size,UINT64_C(0xfffffffe));
                    };
                    const auto pos=start+width;
                    for(uint32_t disp:{0u,0x80u,0x7fffffffu,0x80000000u,0xffffffffu}){
                        if(!width && disp)continue;
                        for(unsigned j=0;j<width;++j)bytes[start+j]=uint8_t(disp>>(8*j));
                        const auto length=pos+(op==0xc4);
                        if(!disp)for(size_t n=0;n<length;++n)run(n);
                        if(op!=0xc4) {run(length);continue;}
                        const bool all=!disp && (!sib || sx==0x24 || sx==0x4b);
                        for(unsigned imm=0;imm<256;++imm){
                            if(!all && imm!=0 && imm!=9 && imm!=10 && imm!=15 && imm!=16 && imm!=127 && imm!=128 && imm!=255)continue;
                            bytes[pos]=uint8_t(imm);run(length);
                        }
                    }
                }
            }
        }
        tests+=pair.tests;valid+=pair.valid;
    }
    if(munmap(pages,2*page))return 3;
    std::printf("%" PRIu64 " %" PRIu64 "\n",tests,valid);
    return valid?0:4;
}
