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
    using Count = unsigned (*)();
    uint64_t total = 0, valid = 0, direct = 0;
    for (bool intel : {false, true}) {
        for (unsigned state = 0; state < 6; ++state) {
            Pair q(argv[1], argv[2], CS_MODE_64, state);
            for (Api *api : {&q.a, &q.b}) {
                api->iter = api->symbol<decltype(api->iter)>("cs_probe_att64");
                if (intel && api->option(api->handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_INTEL))
                    return 2;
            }
            const auto old_full = q.a.symbol<Count>("cs_probe_full_decodes");
            const auto new_full = q.b.symbol<Count>("cs_probe_full_decodes");
            auto check = [&](const uint8_t *code, unsigned n, bool admitted) {
                auto *start = pages + page - n;
                if (n) memcpy(start, code, n);
                const uint64_t before = q.valid;
                q.run(start, n, UINT64_C(0x7fffffff8000));
                const bool added = old_full() && !new_full();
                if (old_full() != new_full() && (!admitted || !added)) {
                    fprintf(stderr, "unexpected VEX route for %02x %02x %02x %02x %02x length %u\n",
                            code[0], code[1], code[2], code[3], code[4], n);
                    exit(1);
                }
                direct += added && q.valid > before;
            };
            for (unsigned prefix : {2u, 3u}) {
                for (unsigned rxb = 0; rxb < (prefix == 2 ? 1 : 8); ++rxb) {
                    for (unsigned map = 1; map <= (prefix == 2 ? 1 : 3); ++map) {
                        for (unsigned flags = 0; flags < 256; ++flags) {
                            if (prefix == 3 && (flags & 3) &&
                                (map != 1 || (flags & 3) > 1) && (flags & 0x38) != 0x38)
                                continue;
                            if (map != 1 && (flags & 0x38) != 0x38)
                                continue;
                            for (unsigned opcode = 0x53; opcode <= 0x60; ++opcode) {
                                const bool enabled = intel && map == 1 && (flags & 3) < 2 &&
                                    ((opcode >= 0x54 && opcode <= 0x59) ||
                                     (opcode >= 0x5c && opcode <= 0x5f));
                                for (unsigned mr = 0xc0; mr < 0x100; ++mr) {
                                    uint8_t raw[12] = {uint8_t(prefix == 2 ? 0xc5 : 0xc4),
                                                       uint8_t((~rxb & 7) << 5 | map)};
                                    raw[prefix-1] = uint8_t(flags);
                                    raw[prefix] = uint8_t(opcode);
                                    raw[prefix+1] = uint8_t(mr);
                                    check(raw, prefix+2, enabled);
                                    if ((mr & 7) == 0 && (flags & 0x38) == 0x38) {
                                        check(raw, prefix+1, false);
                                        raw[prefix+1] = uint8_t(mr & 0x38);
                                        check(raw, prefix+2, false);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            total += q.tests;
            valid += q.valid;
        }
    }
    if (munmap(pages,2 * page)) return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", total, valid, direct);
}
