#include <capstone/capstone.h>
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <sys/mman.h>
#include <unistd.h>

struct Batch { size_t count, bytes; };
struct Api {
    void *lib;
    template<class T> T sym(const char *name) {
        auto p = dlsym(lib, name);
        if (!p) { std::fprintf(stderr, "%s\n", dlerror()); std::exit(2); }
        return reinterpret_cast<T>(p);
    }
    decltype(&cs_open) open;
    decltype(&cs_close) close;
    decltype(&cs_option) option;
    decltype(&cs_disasm_iter) next;
    decltype(&cs_disasm) bulk;
    decltype(&cs_free) release;
    decltype(&cs_errno) error;
    Batch (*batch)(unsigned, csh, const uint8_t *, size_t, uint64_t, uint32_t *, size_t);
    uint64_t (*hits)();
    explicit Api(const char *file) : lib(dlopen(file, RTLD_NOW | RTLD_LOCAL)) {
        if (!lib) { std::fprintf(stderr, "%s\n", dlerror()); std::exit(1); }
        open = sym<decltype(open)>("cs_open"); close = sym<decltype(close)>("cs_close");
        option = sym<decltype(option)>("cs_option"); next = sym<decltype(next)>("cs_disasm_iter");
        bulk = sym<decltype(bulk)>("cs_disasm"); release = sym<decltype(release)>("cs_free");
        error = sym<decltype(error)>("cs_errno");
        batch = sym<decltype(batch)>("measure_scan_batch");
        hits = sym<decltype(hits)>("measure_vex2_hits");
    }
};
int main(int argc, char **argv) {
    if (argc != 3) return 1;
    Api a(argv[1]), b(argv[2]); Api *api[]{&a,&b};
    const size_t page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto map = static_cast<uint8_t *>(mmap(nullptr, page*2, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS,-1,0));
    if (map == MAP_FAILED || mprotect(map+page, page, PROT_NONE)) return 2;
    uint64_t tests=0, accepted=0, others=0;
    for (cs_mode mode : {CS_MODE_32, CS_MODE_16, CS_MODE_64, cs_mode(CS_MODE_32|CS_MODE_X86_AMD),
                        cs_mode(CS_MODE_64|CS_MODE_X86_AMD)}) {
        csh h[2];
        for (unsigned j=0; j<2; j++) {
            if (api[j]->open(CS_ARCH_X86,mode,&h[j]) || api[j]->option(h[j],CS_OPT_TEXT,CS_OPT_OFF)) return 3;
        }
        const uint64_t before = b.hits();
        for (unsigned payload=0; payload<256; payload+=(mode==CS_MODE_32?1:7)) {
            for (unsigned op=0; op<256; ++op) {
                const unsigned step = mode==CS_MODE_32 && payload>=0xc0 ? 1 : 17;
                for (unsigned mr=0; mr<256; mr+=step) {
                    // Include base-less and indexed SIBs, immediate aliases and signed displacements.
                    const uint8_t input[15] = {0xc5,uint8_t(payload),uint8_t(op),uint8_t(mr),
                        uint8_t((op&1)?0x25:(mr^payload)),0x80,0xff,0x7f,0x1f,0xfe,0x90,0x90,0x90,0x90,0x90};
                    for (size_t size=0; size<=sizeof(input); ++size) {
                        uint8_t *code = map+page-size;
                        std::memcpy(code,input,size);
                        const uint8_t *p[]{code,code}; size_t n[]{size,size};
                        uint64_t addr[]{UINT64_C(0x10000003f),UINT64_C(0x10000003f)};
                        cs_insn out[2]; bool ok[2];
                        for (int j=0; j<2; ++j) {
                            std::memset(&out[j],0xa5,sizeof(out[j]));
                            out[j].detail=nullptr;out[j].usesAliasDetails=out[j].illegal=out[j].is_alias=false;
                            ok[j]=api[j]->next(h[j],&p[j],&n[j],&addr[j],&out[j]);
                        }
                        auto fail = [&](const char *which) {
                            std::fprintf(stderr,"%s mode=%x C5=%02x op=%02x mr=%02x available=%zu id=%u/%u size=%u/%u\n",
                                         which,unsigned(mode),payload,op,mr,size,out[0].id,out[1].id,out[0].size,out[1].size);
                            return 4;
                        };
                        if (ok[0]!=ok[1] || n[0]!=n[1] || p[0]!=p[1] || addr[0]!=addr[1] ||
                            a.error(h[0])!=b.error(h[1]) || std::memcmp(out,out+1,sizeof(cs_insn))) return fail("iter");
                        ++tests; accepted+=ok[0];
                        if ((op==0xc2 || !(mr&7)) && (size==3 || size==4 || size==5 || size==9 || size==15)) {
                            cs_insn *rows[2]{};
                            size_t ns[2];
                            for (int j=0;j<2;++j) ns[j]=api[j]->bulk(h[j],code,size,UINT64_C(0x10000003f),1,&rows[j]);
                            if (ns[0]!=ns[1] || a.error(h[0])!=b.error(h[1]))return fail("bulk-count");
                            if (ns[0]) {
                                const auto &x=*rows[0], &y=*rows[1];
                                if (x.id!=y.id || x.size!=y.size || x.address!=y.address || x.alias_id!=y.alias_id ||
                                    x.usesAliasDetails!=y.usesAliasDetails || x.is_alias!=y.is_alias || x.illegal!=y.illegal ||
                                    x.detail || y.detail || x.size>size || std::memcmp(x.bytes,y.bytes,x.size) ||
                                    std::strcmp(x.mnemonic,y.mnemonic) || std::strcmp(x.op_str,y.op_str))return fail("bulk");
                            }
                            for(int j=0;j<2;++j)if(ns[j])api[j]->release(rows[j],ns[j]);
                            for (unsigned native=0;native<2;++native) {
                                std::array<uint32_t,4> words[2];Batch batch[2];
                                for(int j=0;j<2;++j){
                                    words[j].fill(0x5a5a5a5a);
                                    batch[j]=api[j]->batch(native,h[j],code,size,UINT64_C(0x10000003f),words[j].data(),3);
                                }
                                if (batch[0].count!=batch[1].count || batch[0].bytes!=batch[1].bytes ||
                                    words[0]!=words[1] || a.error(h[0])!=b.error(h[1]))return fail(native?"native batch":"batch");
                            }
                            others+=3;
                        }
                    }
                }
            }
        }
        if ((b.hits()!=before)!=(mode==CS_MODE_32) || a.hits()) return 5;
        for(int j=0;j<2;++j)if(api[j]->close(&h[j]))return 6;
    }
    std::printf("%llu %llu %llu %llu\n",(unsigned long long)tests,(unsigned long long)accepted,
                (unsigned long long)others,(unsigned long long)b.hits());
    return munmap(map,page*2)!=0;
}
