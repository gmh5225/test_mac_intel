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
    decltype(&cs_regs_access) access;
    uint64_t *counts;
    cs_insn insn{};
    cs_detail detail{};
    Reader(const char *path, cs_arch arch, cs_mode mode, int view) : lib(dlopen(path, RTLD_NOW | RTLD_LOCAL)) {
        if (!lib) { std::fprintf(stderr,"%s\n",dlerror()); std::exit(2); }
        auto open = reinterpret_cast<decltype(&cs_open)>(dlsym(lib,"cs_open"));
        auto option = reinterpret_cast<decltype(&cs_option)>(dlsym(lib,"cs_option"));
        next = reinterpret_cast<decltype(next)>(dlsym(lib,"cs_disasm_iter"));
        error = reinterpret_cast<decltype(error)>(dlsym(lib,"cs_errno"));
        close = reinterpret_cast<decltype(close)>(dlsym(lib,"cs_close"));
        counts = static_cast<uint64_t *>(dlsym(lib,"stream_census"));
        access = reinterpret_cast<decltype(access)>(dlsym(lib,"cs_regs_access"));
        const bool full = view != 0;
        if (!access || !open || !option || !next || !error || !close || !counts ||
            open(arch,mode,&handle) || option(handle,CS_OPT_DETAIL,view == 2 ? CS_OPT_DETAIL_REAL : view == 3 ? CS_OPT_DETAIL_ALIAS : full ? CS_OPT_ON : CS_OPT_OFF)) std::exit(3);
        std::memset(&insn,0,sizeof(insn));
        std::memset(&detail,0xa5,sizeof(detail));
        insn.detail = full ? &detail : nullptr;
    }
    ~Reader() { close(&handle); dlclose(lib); }
};

int main(int argc,char **argv) {
    if (argc != 7) return 1;
    struct Mode { const char *name; cs_arch arch; cs_mode mode; unsigned skip; };
    const Mode modes[]={{"aarch64",CS_ARCH_AARCH64,CS_MODE_LITTLE_ENDIAN,4},
        {"arm",CS_ARCH_ARM,CS_MODE_ARM,4},{"mips64el",CS_ARCH_MIPS,CS_MODE_MIPS64,4},
        {"ppc64el",CS_ARCH_PPC,CS_MODE_64,4},
        {"ppc32el",CS_ARCH_PPC,CS_MODE_32,4},
        {"ppc32be",CS_ARCH_PPC,cs_mode(CS_MODE_32|CS_MODE_BIG_ENDIAN),4},
        {"ppc64be",CS_ARCH_PPC,cs_mode(CS_MODE_64|CS_MODE_BIG_ENDIAN),4},
        {"riscv64",CS_ARCH_RISCV,cs_mode(CS_MODE_RISCV64|CS_MODE_RISCV_C|CS_MODE_RISCV_FD|CS_MODE_RISCV_A),2},
        {"x86-32",CS_ARCH_X86,CS_MODE_32,1},{"x86-64",CS_ARCH_X86,CS_MODE_64,1}};
    const Mode *mode = nullptr; for (const auto &spec : modes) if (!std::strcmp(spec.name, argv[4])) mode = &spec;
    if (!mode) return 2;
    std::ifstream input(argv[3],std::ios::binary); std::vector<uint8_t> bytes(std::istreambuf_iterator<char>(input),{});
    if (bytes.empty()) return 3;
    const int view=std::atoi(argv[6]);
    const bool full=view!=0;
    Reader a(argv[1],mode->arch,mode->mode,view),b(argv[2],mode->arch,mode->mode,view);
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
        if (full && ok) {
            cs_regs reads[2]{}, writes[2]{};
            uint8_t nr[2]{}, nw[2]{};
            auto x=a.access(a.handle,&a.insn,reads[0],nr,writes[0],nw);
            auto y=b.access(b.handle,&b.insn,reads[1],nr+1,writes[1],nw+1);
            if(x!=y || nr[0]!=nr[1] || nw[0]!=nw[1] || std::memcmp(reads[0],reads[1],sizeof(cs_regs)) || std::memcmp(writes[0],writes[1],sizeof(cs_regs))) return 9;
        }
        if(ok) { if(la>=left || pa-p!=a.insn.size) return 7; p=pa;left=la;ip=ia;++good; }
        else { size_t n=left<mode->skip?left:mode->skip;p+=n;left-=n;ip+=n;++bad; }
    }
    std::printf("%zu %zu",good,bad);
    for (unsigned i=0;i<9;++i) { if(a.counts[i]) return 8; std::printf(" %llu",(unsigned long long)b.counts[i]); }
    std::puts("");
}

