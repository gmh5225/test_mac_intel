#include <capstone/capstone.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <fstream>
#include <iterator>
#include <vector>

struct Reader {
    void *lib;
    csh handle{};
    decltype(&cs_disasm_iter) next;
    decltype(&cs_errno) error;
    decltype(&cs_close) close;
    uint64_t *counts;
    cs_insn insn{};
    cs_detail detail{};
    Reader(const char *path, cs_arch arch, cs_mode mode, bool full) : lib(dlopen(path, RTLD_NOW | RTLD_LOCAL)) {
        if (!lib) { std::fprintf(stderr,"%s\n",dlerror()); std::exit(2); }
        auto open = reinterpret_cast<decltype(&cs_open)>(dlsym(lib,"cs_open"));
        auto option = reinterpret_cast<decltype(&cs_option)>(dlsym(lib,"cs_option"));
        next = reinterpret_cast<decltype(next)>(dlsym(lib,"cs_disasm_iter"));
        error = reinterpret_cast<decltype(error)>(dlsym(lib,"cs_errno"));
        close = reinterpret_cast<decltype(close)>(dlsym(lib,"cs_close"));
        counts = static_cast<uint64_t *>(dlsym(lib,"stream_census"));
        if (!open || !option || !next || !error || !close || !counts ||
            open(arch,mode,&handle) || option(handle,CS_OPT_DETAIL,full ? CS_OPT_ON : CS_OPT_OFF)) std::exit(3);
        std::memset(&insn,0,sizeof(insn));
        std::memset(&detail,0xa5,sizeof(detail));
        insn.detail = full ? &detail : nullptr;
    }
    ~Reader() { close(&handle); dlclose(lib); }
};

int main(int argc,char **argv) {
    if (argc != 8) return 1;
    struct Mode { const char *name; cs_arch arch; cs_mode mode; unsigned skip; };
    const Mode modes[]={{"aarch64",CS_ARCH_AARCH64,CS_MODE_LITTLE_ENDIAN,4},
        {"arm",CS_ARCH_ARM,CS_MODE_ARM,4},{"mips64el",CS_ARCH_MIPS,CS_MODE_MIPS64,4},
        {"ppc64el",CS_ARCH_PPC,CS_MODE_64,4},
        {"riscv64",CS_ARCH_RISCV,cs_mode(CS_MODE_RISCV64|CS_MODE_RISCV_C|CS_MODE_RISCV_FD|CS_MODE_RISCV_A),2},
        {"x86-32",CS_ARCH_X86,CS_MODE_32,1},{"x86-64",CS_ARCH_X86,CS_MODE_64,1}};
    const Mode *mode = nullptr; for (const auto &spec : modes) if (!std::strcmp(spec.name, argv[4])) mode = &spec;
    if (!mode) return 2;
    std::ifstream input(argv[3],std::ios::binary); std::vector<uint8_t> bytes(std::istreambuf_iterator<char>(input),{});
    if (bytes.empty()) return 3;
    const bool full=std::atoi(argv[6])!=0;
    const auto selected=cs_mode(unsigned(mode->mode) | std::stoul(argv[7]));
    Reader a(argv[1],mode->arch,selected,full),b(argv[2],mode->arch,selected,full);
    FILE *rejects=nullptr;
    if (const char *out=std::getenv("PPC_REJECTS")) { rejects=std::fopen(out,"wb"); if(!rejects)return 9; }
    const uint8_t *p=bytes.data(); size_t left=bytes.size(),good=0,bad=0;
    uint64_t ip=std::strtoull(argv[5],nullptr,0);
    while(left) {
        const uint8_t *pa=p,*pb=p; size_t la=left,lb=left;uint64_t ia=ip,ib=ip;
        const bool ok=a.next(a.handle,&pa,&la,&ia,&a.insn),other=b.next(b.handle,&pb,&lb,&ib,&b.insn);
        if (ok!=other || pa!=pb || la!=lb || ia!=ib || a.error(a.handle)!=b.error(b.handle)) return 4;
        auto *da=a.insn.detail,*db=b.insn.detail;
        if (da!=(full?&a.detail:nullptr) || db!=(full?&b.detail:nullptr)) return 5;
        a.insn.detail=b.insn.detail=nullptr;
        if (std::memcmp(&a.insn,&b.insn,sizeof(cs_insn)) || std::memcmp(&a.detail,&b.detail,sizeof(cs_detail))) {
            std::fprintf(stderr,"record differs at offset %zu, %s / %s, %s / %s, detail %d\n",bytes.size()-left,a.insn.mnemonic,b.insn.mnemonic,a.insn.op_str,b.insn.op_str,full);
            auto show=[](const char *name,const void *l,const void *r,size_t n) {
                auto *x=static_cast<const unsigned char *>(l),*y=static_cast<const unsigned char *>(r);
                unsigned diffs=0;for(size_t i=0;i<n && diffs<16;++i)if(x[i]!=y[i]) {
                    std::fprintf(stderr,"%s[%zu]=%02x/%02x\n",name,i,x[i],y[i]);++diffs;
                }
            };
            show("insn",&a.insn,&b.insn,sizeof(cs_insn));show("detail",&a.detail,&b.detail,sizeof(cs_detail));return 6;
        }
        a.insn.detail=da;b.insn.detail=db;
        if(ok) { if(la>=left || pa-p!=a.insn.size) return 7; p=pa;left=la;ip=ia;++good; }
        else { size_t n=left<mode->skip?left:mode->skip;
            if(rejects) { std::fprintf(rejects,"%zu ",bytes.size()-left);for(size_t j=0;j<n;++j)std::fprintf(rejects,"%02x",p[j]);std::fputc('\n',rejects); }
            p+=n;left-=n;ip+=n;++bad; }
    }
    if(rejects && std::fclose(rejects))return 10;
    std::printf("%zu %zu",good,bad);
    for (unsigned i=0;i<9;++i) { if(a.counts[i]) return 8; std::printf(" %llu",(unsigned long long)b.counts[i]); }
    std::puts("");
}

