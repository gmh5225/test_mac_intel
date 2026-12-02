#include <capstone/capstone.h>
#include <dlfcn.h>
#include <sys/mman.h>
#include <unistd.h>
#include <algorithm>
#include <array>
#include <cinttypes>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iterator>
#include <random>
#include <string>
#include <vector>

[[noreturn]] static void fail(const char *why) {
  std::fprintf(stderr, "%s\n", why);
  std::exit(1);
}
static void check(bool condition, const char *why) { if (!condition) fail(why); }
struct Api {
  void *so;
  template<class T> T sym(const char *n) { void *fp = dlsym(so, n); check(fp, n); return reinterpret_cast<T>(fp); }
  decltype(&cs_open) open;
  decltype(&cs_close) close;
  decltype(&cs_option) option;
  decltype(&cs_disasm) disasm;
  decltype(&cs_disasm_iter) next;
  decltype(&cs_malloc) alloc;
  decltype(&cs_free) free;
  decltype(&cs_errno) error;
  decltype(&cs_regs_access) regs;
  explicit Api(const char *file) : so(dlopen(file, RTLD_NOW | RTLD_LOCAL)),
      open(sym<decltype(open)>("cs_open")), close(sym<decltype(close)>("cs_close")),
      option(sym<decltype(option)>("cs_option")),disasm(sym<decltype(disasm)>("cs_disasm")),
      next(sym<decltype(next)>("cs_disasm_iter")),alloc(sym<decltype(alloc)>("cs_malloc")),
      free(sym<decltype(free)>("cs_free")),error(sym<decltype(error)>("cs_errno")),
      regs(sym<decltype(regs)>("cs_regs_access")) { check(so, file); }
};
struct Session {
  Api &api;
  csh h{};
  Session(Api &a, cs_arch arch, cs_mode mode) : api(a) { check(!api.open(arch,mode,&h),"open"); }
  void set(cs_opt_type opt, size_t v) { check(!api.option(h,opt,v),"option"); }
  ~Session() { if (h) api.close(&h); }
};
struct Checks {
    uint64_t attempts{}, accepted{}, details{};
};
static void observe(Session &a, Session &b, const uint8_t *p, unsigned n,
                    bool detail, Checks &counts) {
    const uint8_t *left=p,*right=p;
    size_t nl=n,nr=n;
    uint64_t al=UINT64_MAX-5,ar=al;
    cs_insn x{},y{};
    cs_detail dx,dy;
    std::memset(&x,0x5a,sizeof x);
    x.is_alias=x.usesAliasDetails=x.illegal=false;
    std::memcpy(&y,&x,sizeof x);
    std::memset(&dx,0x5a,sizeof dx);
    std::memcpy(&dy,&dx,sizeof dx);
    x.detail=detail ? &dx : nullptr;
    y.detail=detail ? &dy : nullptr;
    bool ok=a.api.next(a.h,&left,&nl,&al,&x),next=b.api.next(b.h,&right,&nr,&ar,&y);
    check(x.detail==(detail ? &dx : nullptr) && y.detail==(detail ? &dy : nullptr),"detail owner");
    cs_regs read[2]{},written[2]{};uint8_t rc[2]{},wc[2]{};
    cs_err err[2]{};
    if(ok && next && detail){
        err[0]=a.api.regs(a.h,&x,read[0],rc,written[0],wc);
        err[1]=b.api.regs(b.h,&y,read[1],rc+1,written[1],wc+1);
        ++counts.details;
    }
    x.detail=y.detail=nullptr;
    if (ok!=next || left!=right || nl!=nr || al!=ar || a.api.error(a.h)!=b.api.error(b.h) ||
        std::memcmp(&x,&y,sizeof x) || std::memcmp(&dx,&dy,sizeof dx) || err[0]!=err[1] ||
        rc[0]!=rc[1] || wc[0]!=wc[1] || std::memcmp(read,read+1,sizeof read[0]) ||
        std::memcmp(written,written+1,sizeof written[0])) {
        std::fprintf(stderr,"differential detail=%d length=%u",detail,n);
        for(unsigned i=0;i<n;++i)std::fprintf(stderr," %02x",p[i]);
        if(ok && next)std::fprintf(stderr," |%s %s|%s %s|",x.mnemonic,x.op_str,y.mnemonic,y.op_str);
        std::fputc('\n',stderr);
        std::exit(6);
    }
    ++counts.attempts;counts.accepted+=ok;
}
