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
    const size_t page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, 2 * page, PROT_READ | PROT_WRITE,
                                               MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page, page, PROT_NONE)) return 2;

    const std::vector<std::vector<uint8_t>> opcodes{
        {0x8b}, {0x89}, {0x66,0x0f,0x6f}, {0x66,0x0f,0x7f},
        {0xf3,0x0f,0x6f}, {0xf3,0x0f,0x7f}, {0x66,0x0f,0xfe},
        {0x66,0x0f,0xfd}, {0x66,0x0f,0xf5}, {0x66,0x0f,0xe5},
        {0x66,0x0f,0xd5}, {0x66,0x0f,0xeb},
        {0xc5,0xfd,0x6f}, {0xc5,0xfd,0x7f}, {0xc5,0xfe,0x6f},
        {0xc5,0xfe,0x7f}, {0xc5,0xfa,0x6f}, {0xc5,0xfa,0x7f},
        {0xc5,0xd5,0xfe}, {0xc5,0xd5,0xfd}, {0xc5,0xd5,0xf5}, {0xc5,0xd5,0xe5},
        {0xc4,0xe1,0xfe,0x6f}, {0xc4,0xe1,0xd5,0xfe},
    };
    uint64_t total=0, valid=0;
    for (unsigned state=0;state!=6;++state) {
        Pair q(argv[1],argv[2],CS_MODE_32,state);
        for (unsigned extra : {0u,0x64u,0x67u}) {
            for (Api *api : {&q.a,&q.b})
                if (api->option(api->handle,CS_OPT_UNSIGNED,extra==0x67?CS_OPT_ON:CS_OPT_OFF)) return 4;
            for (const auto &opcode : opcodes)
                for (unsigned mod=0;mod<3;++mod)
                    for (unsigned reg : {0u,3u,7u})
                        for (unsigned sib=0;sib<256;++sib) {
                            uint8_t bytes[11]{};
                            size_t n=0;
                            if(extra) bytes[n++]=uint8_t(extra);
                            for(auto b:opcode) bytes[n++]=b;
                            bytes[n++]=uint8_t(mod*64+reg*8+4);
                            bytes[n++]=uint8_t(sib);
                            const auto displacement=[](unsigned mod,unsigned sib) {
                                if(mod==2 || (!mod && (sib&7)==5)) return unsigned(4);
                                return mod;
                            }(mod,sib);
                            for (uint32_t value : {0u,1u,9u,10u,0x80u,0x7fffffffu,0x80000000u,0xffffffffu}) {
                                for(unsigned i=0;i<displacement;++i)
                                    bytes[n+i]=uint8_t(value>>(8*i));
                                auto length=n+displacement;
                                auto at=pages+page-length;
                                memcpy(at,bytes,length);
                                q.run(at,length,UINT64_C(0xfffffffe));
                                if (!value && reg==0) {
                                    for (size_t trunc=0;trunc<length;++trunc) {
                                        auto t=pages+page-trunc;
                                        memcpy(t,bytes,trunc);
                                        q.run(t,trunc,UINT64_C(0xfffffffe));
                                    }
                                }
                            }
                        }
        }
        total+=q.tests;
        valid+=q.valid;
    }
    if(munmap(pages,2*page)) return 3;
    printf("%" PRIu64 " %" PRIu64 "\n",total,valid);
}
