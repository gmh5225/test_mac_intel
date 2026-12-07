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
    if (argc != 3)
        return 2;
    const size_t page = size_t(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, 2 * page, PROT_READ | PROT_WRITE,
                                              MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page, page, PROT_NONE))
        return 2;
    using Full = unsigned (*)();
    uint64_t total = 0, valid = 0;
    for (bool private_route : {false, true})
        for (bool intel : {false, true})
            for (unsigned option = 0; option != 3; ++option)
                for (unsigned state = 0; state != 6; ++state) {
                    Pair cmp(argv[1], argv[2], CS_MODE_64, state);
                    for (Api *api : {&cmp.a, &cmp.b}) {
                        if (private_route)
                            api->iter = api->symbol<decltype(api->iter)>("cs_probe_att64");
                        if (intel && api->option(api->handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_INTEL))
                            return 2;
                        if (option == 1 && api->option(api->handle, CS_OPT_UNSIGNED, CS_OPT_ON))
                            return 2;
                        if (option == 2 && api->option(api->handle, CS_OPT_TEXT, CS_OPT_OFF))
                            return 2;
                    }
                    const auto first = cmp.a.symbol<Full>("cs_probe_full_decodes");
                    const auto second = cmp.b.symbol<Full>("cs_probe_full_decodes");
                    for (unsigned p = 0; p < 256; ++p)
                        for (unsigned op = 0; op < 256; ++op) {
                            uint8_t bytes[15] = {uint8_t(p), uint8_t(op)};
                            uint32_t seed = (p << 8) | op;
                            for (unsigned i = 2; i < sizeof(bytes); ++i) {
                                seed = 1664525U * seed + 1013904223U;
                                bytes[i] = uint8_t(seed >> 24);
                            }
                            for (unsigned size : {0u,1u,2u,3u,7u,15u}) {
                                uint8_t *record = pages + page - size;
                                if (size)
                                    memcpy(record, bytes, size);
                                cmp.run(record, size, UINT64_C(0x7ffffffffffe));
                                if (private_route && first() != second()) {
                                    fprintf(stderr, "changed decode route for %02x %02x length %u\n",
                                            p, op, size);
                                    return 1;
                                }
                            }
                        }
                    total += cmp.tests;
                    valid += cmp.valid;
                }
    if (munmap(pages, 2 * page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 "\n", total, valid);
}
