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
    auto *memory = static_cast<uint8_t *>(mmap(nullptr, 2 * page, PROT_READ | PROT_WRITE,
                                               MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (memory == MAP_FAILED || mprotect(memory + page, page, PROT_NONE)) return 2;
    using Count = unsigned (*)();
    uint64_t attempted = 0, accepted = 0, direct = 0;
    for (unsigned state=0;state<6;++state) {
        Pair q(argv[1],argv[2],CS_MODE_64,state);
        for (Api *api : {&q.a,&q.b})
            api->iter = api->symbol<decltype(api->iter)>("cs_probe_att64");
        const auto old_full = q.a.symbol<Count>("cs_probe_full_decodes");
        const auto new_full = q.b.symbol<Count>("cs_probe_full_decodes");
        for (unsigned map : {1u, 2u, 3u})
            for (unsigned extension = 0; extension < 8; ++extension)
                for (unsigned flags : {0x79u, 0x7du, 0xf9u, 0x01u, 0x7bu})
                    for (unsigned opcode : {4u, 5u, 6u})
                        for (unsigned modrm = 0; modrm < 256; ++modrm) {
                            const uint8_t code[] = {
                                0xc4, uint8_t((0xe0 ^ (extension << 5)) | map),
                                uint8_t(flags), uint8_t(opcode), uint8_t(modrm),
                                uint8_t(modrm * 37), 0xff, 0x80, 0, 0xff
                            };
                            const bool form = map == 3 && (flags & 0xfb) == 0x79 &&
                                              modrm >= 0xc0 && opcode <= 5;
                            for (unsigned n : {0u, 3u, 4u, 5u, 6u, 10u}) {
                                auto *start = memory + page - n;
                                if (n) memcpy(start, code, n);
                                const uint64_t good = q.valid;
                                q.run(start,n,UINT64_C(0xfffffffffffffffe));
                                const bool added = old_full() && !new_full();
                                if (old_full() != new_full() && (!added || !form || n < 6)) {
                                    fprintf(stderr,"unexpected VPERMIL route for %02x %02x %02x %02x (length %u)\n",
                                            code[1], code[2], code[3], code[4], n);
                                    return 1;
                                }
                                direct += added && q.valid > good;
                            }
                        }
        attempted += q.tests;
        accepted += q.valid;
    }
    if (munmap(memory, 2 * page)) return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",attempted,accepted,direct);
}
