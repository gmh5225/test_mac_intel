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
    const auto page = size_t(sysconf(_SC_PAGESIZE));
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
            auto check = [&](const uint8_t *raw, unsigned n, bool admitted) {
                auto *code = pages + page - n;
                if (n) memcpy(code, raw, n);
                const uint64_t before = q.valid;
                q.run(code,n,UINT64_C(0x7fffffff8000));
                const bool added = old_full() && !new_full();
                if (old_full() != new_full() && (!admitted || !added)) {
                    fprintf(stderr, "unexpected EVEX route for %02x %02x %02x %02x %02x length %u\n",
                            raw[0],raw[1],raw[2],raw[3],raw[4],n);
                    exit(1);
                }
                direct += added && q.valid > before;
            };
            for (unsigned order = 0; order < 3; ++order) {
                for (unsigned op = 0; op < 4; ++op) {
                    for (unsigned w = 0; w < 2; ++w) {
                        for (unsigned ll = 0; ll < 3; ++ll) {
                            for (unsigned ext = 0; ext < 16; ++ext) {
                                for (unsigned src = 0; src < 32; ++src) {
                                    for (unsigned mod = 0; mod < 3; ++mod) {
                                        for (unsigned rm = 0; rm < 8; ++rm) {
                                            if (rm == 4) continue;
                                            const unsigned disp = mod == 2 || (!mod && rm == 5) ? 4 : mod;
                                            const uint8_t byte = uint8_t((src * 31 + rm) & 255);
                                            const uint8_t high = byte & 128 ? 0xff : 0;
                                            uint8_t raw[] = {
                                                0x62, uint8_t(0xf2 ^ (ext << 4)),
                                                uint8_t(w << 7 | (~src & 15) << 3 | 5),
                                                uint8_t(ll << 5 | ((~src & 16) >> 1)),
                                                uint8_t(0x98 + 16 * order + 2 * op),
                                                uint8_t(mod << 6 | (((src + rm) & 7) << 3) | rm),
                                                byte, high, high, high,
                                            };
                                            check(raw,6 + disp,intel);
                                            if (!ext && !(src & 7) && rm == 3) {
                                                for (unsigned n = 0; n < 6 + disp; ++n)
                                                    check(raw,n,false);
                                                raw[3] ^= 1;
                                                check(raw,6 + disp,false);
                                                raw[3] ^= 0x11;
                                                check(raw,6 + disp,false);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            for (unsigned map : {1u,2u,3u}) {
                for (unsigned opcode : {0x18u,0x1au,0x28u,0x6fu,0x97u,0x99u,0xa9u,0xbfu,0xc8u}) {
                    for (unsigned w = 0; w < 2; ++w) {
                        for (unsigned lead = 0; lead < 16; ++lead) {
                            for (unsigned p2 : {0x08u,0x28u,0x48u,0x68u,0x18u,0x88u,0x09u}) {
                                for (unsigned modrm = 0; modrm < 256; ++modrm) {
                                    const uint8_t raw[] = {0x62,uint8_t((0xf0 ^ (lead << 4)) | map),
                                        uint8_t(w << 7 | 0x7d),uint8_t(p2),uint8_t(opcode),
                                        uint8_t(modrm),0x24,0x80,0,0,0,0};
                                    check(raw,sizeof(raw),false);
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
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",total,valid,direct);
}
