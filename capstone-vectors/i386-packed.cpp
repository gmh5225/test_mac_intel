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
    constexpr unsigned forms[][3] = {{0xe2, 0x00, false}, {0xe2, 0x3a, false},
                                     {0xe3, 0x0f, true}, {0xe3, 0x38, true}};
    for (unsigned state = 0; state < 6; ++state) {
        Pair q(argv[1], argv[2], CS_MODE_32, state);
        for (Api *api : {&q.a, &q.b})
            api->iter = api->symbol<decltype(api->iter)>("cs_probe_att64");
        const auto old_full = q.a.symbol<Count>("cs_probe_full_decodes");
        const auto new_full = q.b.symbol<Count>("cs_probe_full_decodes");
        for (const auto &form : forms)
            for (unsigned flags = 0; flags < 256; ++flags)
                for (unsigned modrm = 0; modrm < 256; ++modrm) {
                    const unsigned mod = modrm >> 6, rm = modrm & 7;
                    const bool sib = mod != 3 && rm == 4;
                    const bool imm = form[2] != 0;
                    const unsigned offset = 5 + sib;
                    for (uint8_t sib_byte : {uint8_t(0x24), uint8_t(0x8b), uint8_t(0x8d), uint8_t(0xe4)}) {
                        const unsigned base = sib ? sib_byte & 7 : rm;
                        const unsigned width = mod == 3 ? 0 : mod == 2 || (mod == 0 && base == 5) ? 4 : mod;
                        const unsigned length = offset + width + imm;
                        uint8_t bytes[11] = {0xc4, uint8_t(form[0]), uint8_t(flags),
                                             uint8_t(form[1]), uint8_t(modrm)};
                        if (sib) bytes[5] = sib_byte;
                        auto verify = [&](unsigned n) {
                            auto *start = pages + page - n;
                            if (n) memcpy(start, bytes, n);
                            q.run(start, n, UINT64_C(0xfffffffe));
                            direct += old_full() && !new_full() && n == length;
                        };
                        for (uint32_t disp : {0u, 0x7fu, 0x80u, 0xffu, 0x80000000u}) {
                            for (unsigned i = 0; i < width; ++i)
                                bytes[offset + i] = uint8_t(disp >> (8 * i));
                            if (imm) bytes[offset + width] = uint8_t(disp >> 24) ^ uint8_t(disp);
                            verify(length);
                        }
                        if ((flags & 0xc3) == 0x41 && (modrm & 0x38) == 0)
                            for (unsigned n = 0; n < length; ++n) verify(n);
                        if (!sib) break;
                    }
                }
        const uint8_t witnesses[][6] = {{0xc4,0xe2,0x75,0x00,0xc2,0},
                                          {0xc4,0xe2,0x75,0x3a,0x02,0},
                                          {0xc4,0xe3,0x71,0x0f,0xc2,0x7f}};
        for (auto option : {CS_OPT_DETAIL, CS_OPT_SYNTAX, CS_OPT_UNSIGNED, CS_OPT_MODE, CS_OPT_SKIPDATA}) {
            size_t value = CS_OPT_OFF;
            if (option == CS_OPT_MODE) value = CS_MODE_64;
            if (option == CS_OPT_SYNTAX) value = CS_OPT_SYNTAX_INTEL;
            if (option == CS_OPT_SKIPDATA || option == CS_OPT_UNSIGNED) value = CS_OPT_ON;
            for (Api *api : {&q.a, &q.b})
                if (api->option(api->handle, option, value)) throw std::runtime_error("setup option");
            for (unsigned i = 0; i < 3; ++i) q.run(witnesses[i], 5 + (i == 2), 0x5a5a);
            if (option == CS_OPT_MODE) value = CS_MODE_32;
            if (option == CS_OPT_SYNTAX) value = CS_OPT_SYNTAX_ATT;
            if (option == CS_OPT_DETAIL) value = CS_OPT_ON;
            if (option == CS_OPT_SKIPDATA || option == CS_OPT_UNSIGNED) value = CS_OPT_OFF;
            for (Api *api : {&q.a, &q.b})
                if (api->option(api->handle, option, value)) throw std::runtime_error("restore option");
            for (unsigned i = 0; i < 3; ++i) q.run(witnesses[i], 5 + (i == 2), 0x5a5a);
        }
        total += q.tests;
        valid += q.valid;
    }
    if (munmap(pages, 2 * page)) return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", total, valid, direct);
}
