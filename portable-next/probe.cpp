#include <capstone/capstone.h>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <initializer_list>

struct Probe {
    csh handle;
    cs_insn *cache;
    cs_detail *visible;
    decltype(&cs_option) option;
    cs_opt_value requested;
    bool armed, seen, valid;
    cs_detail *alternate;
    uint64_t *digest;
};
static Probe probe;
static int formatting(char *text, size_t size, const char *format, va_list args) {
    if (probe.armed) {
        probe.armed = false;
        probe.seen = true;
        for (uint64_t value : {uint64_t(probe.cache->id), uint64_t(probe.cache->size), probe.cache->address})
            *probe.digest = (*probe.digest ^ value) * UINT64_C(1099511628211);
        probe.valid = probe.cache->id == X86_INS_ADD &&
                      probe.cache->size == 3 && probe.cache->address == 0xffef &&
                      probe.cache->detail == probe.visible &&
                      probe.option(probe.handle, CS_OPT_DETAIL, probe.requested) == CS_ERR_OK;
        if (probe.alternate) probe.cache->detail = probe.alternate;
    }
    return std::vsnprintf(text, size, format, args);
}
template<typename T> T symbol(void *library, const char *name) {
    auto result = reinterpret_cast<T>(dlsym(library, name));
    if (!result) { std::fprintf(stderr, "%s\n", dlerror()); std::exit(2); }
    return result;
}
int main(int argc, char **argv) {
    if (argc != 3) return 2;
    const bool replace = argv[2][0] == '1';
    uint64_t digest = 0;
    void *library = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
    if (!library) { std::fprintf(stderr, "%s\n", dlerror()); return 2; }
    auto open = symbol<decltype(&cs_open)>(library, "cs_open");
    auto close = symbol<decltype(&cs_close)>(library, "cs_close");
    auto allocate = symbol<decltype(&cs_malloc)>(library, "cs_malloc");
    auto release = symbol<decltype(&cs_free)>(library, "cs_free");
    auto iterate = symbol<decltype(&cs_disasm_iter)>(library, "cs_disasm_iter");
    auto error = symbol<decltype(&cs_errno)>(library, "cs_errno");
    auto option = symbol<decltype(&cs_option)>(library, "cs_option");
    cs_opt_mem hooks = {std::malloc,std::calloc,std::realloc,std::free,formatting};
    if (option(0, CS_OPT_MEM, reinterpret_cast<uintptr_t>(&hooks))) return 2;
    const uint8_t add[] = {0x83,0xc0,1};
    unsigned tested = 0;
    for (auto mode : {CS_MODE_16, CS_MODE_32, CS_MODE_64}) {
        for (auto syntax : {CS_OPT_SYNTAX_INTEL,CS_OPT_SYNTAX_ATT,CS_OPT_SYNTAX_MASM}) {
            for (unsigned allocated=0; allocated!=2; ++allocated) {
                for (unsigned initial=0; initial!=2; ++initial) {
                    csh handle = 0;
                    if (open(CS_ARCH_X86,mode,&handle) || option(handle,CS_OPT_SYNTAX,syntax) ||
                        option(handle,CS_OPT_DETAIL,allocated?CS_OPT_ON:CS_OPT_OFF)) return 3;
                    cs_insn *cache = allocate(handle);
                    if (!cache || bool(cache->detail)!=bool(allocated)) return 3;
                    cs_detail *original = cache->detail, snapshot;
                    if (original) { std::memset(original,0x5a,sizeof(*original)); std::memcpy(&snapshot,original,sizeof(snapshot)); }
                    if (option(handle,CS_OPT_DETAIL,initial?CS_OPT_ON:CS_OPT_OFF)) return 3;
                    cs_detail alternate{};
                    cache->id = 0x12345678;
                    cache->size = 0;
                    probe={handle,cache,initial?original:nullptr,option,initial?CS_OPT_OFF:CS_OPT_ON,true,false,false,replace?&alternate:nullptr,&digest};
                    for (unsigned pass=0; pass!=2; ++pass) {
                        const uint8_t *cursor=add;size_t n=sizeof(add);uint64_t ip=0xffef;
                        bool att=syntax==CS_OPT_SYNTAX_ATT, narrow=mode==CS_MODE_16;
                        const char *mnemonic=att?(narrow?"addw":"addl"):"add";
                        const char *operands=att?(narrow?"$1, %ax":"$1, %eax"):(narrow?"ax, 1":"eax, 1");
                        if (!iterate(handle,&cursor,&n,&ip,cache) || !probe.seen || !probe.valid ||
                            error(handle)!=CS_ERR_OK || cursor!=add+3 || n || ip!=0xfff2 ||
                            cache->detail!=original || cache->id!=X86_INS_ADD || cache->size!=3 ||
                            std::memcmp(cache->bytes,add,3) || std::strcmp(cache->mnemonic,mnemonic) ||
                            std::strcmp(cache->op_str,operands)) { std::fprintf(stderr,"callback mismatch at mode %u, syntax %u, storage %u, initial %u, pass %u (visible id %u, size %u)\n", unsigned(mode),unsigned(syntax),allocated,initial,pass,unsigned(cache->id),unsigned(cache->size)); return 4; }
                        if (!initial && original && pass==0 && std::memcmp(&snapshot,original,sizeof(snapshot))) return 5;
                        if (!initial && original && pass==1 && original->x86.op_count!=2) return 5;
                        for (const auto byte : reinterpret_cast<const unsigned char(&)[sizeof(alternate)]>(alternate))
                            digest = (digest ^ byte) * UINT64_C(1099511628211);
                        ++tested;
                    }
                    release(cache,1);close(&handle);
                }
            }
        }
    }
    std::printf("%u %llu\n",tested,(unsigned long long)digest);
    dlclose(library);
    return 0;
}


