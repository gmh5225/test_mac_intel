#include <capstone/capstone.h>
#include <algorithm>
#include <array>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <stdexcept>
#include <utility>
#include <vector>

struct Input { const char *label; cs_arch arch; cs_mode mode; uint64_t address;
    std::vector<std::pair<cs_opt_type,size_t>> options; std::vector<uint8_t> bytes; };
#include "inputs.inc"

using Snapshot = std::array<uint64_t,6>;
static cs_insn *watched;
static std::vector<Snapshot> events;
static int observe(char *out, size_t size, const char *fmt, va_list args) {
    if (watched) events.push_back({watched->id,watched->size,watched->address,watched->alias_id,watched->is_alias,watched->usesAliasDetails});
    return std::vsnprintf(out,size,fmt,args);
}
struct Api {
    void *lib;
    template<typename T> T sym(const char *name) { auto p=reinterpret_cast<T>(dlsym(lib,name)); if(!p)throw std::runtime_error(name);return p; }
    explicit Api(const char *path):lib(dlopen(path,RTLD_LOCAL|RTLD_NOW)){if(!lib)throw std::runtime_error(dlerror());}
    decltype(&cs_open) open=sym<decltype(open)>("cs_open");
    decltype(&cs_option) option=sym<decltype(option)>("cs_option");
    decltype(&cs_malloc) allocate=sym<decltype(allocate)>("cs_malloc");
    decltype(&cs_disasm_iter) iter=sym<decltype(iter)>("cs_disasm_iter");
    decltype(&cs_errno) status=sym<decltype(status)>("cs_errno");
    decltype(&cs_free) release=sym<decltype(release)>("cs_free");
    decltype(&cs_close) close=sym<decltype(close)>("cs_close");
    ~Api(){dlclose(lib);}
};
struct View {
    Api &api; csh h{}; cs_insn *r{}; cs_detail *storage{}; const uint8_t *cursor; size_t left; uint64_t ip;
    View(Api &api,const Input &s,bool provided,bool text,size_t limit):api(api),cursor(s.bytes.data()),left(limit),ip(s.address) {
        if(api.open(s.arch,s.mode,&h)||api.option(h,CS_OPT_DETAIL,provided?CS_OPT_ON:CS_OPT_OFF)) throw std::runtime_error(s.label);
        r=api.allocate(h);if(!r||bool(r->detail)!=provided)throw std::runtime_error("allocation");
        storage=r->detail;std::memset(r,0,sizeof(*r));r->detail=storage;if(storage)std::memset(storage,0,sizeof(*storage));
        if(api.option(h,CS_OPT_DETAIL,CS_OPT_ON)||api.option(h,CS_OPT_TEXT,text?CS_OPT_ON:CS_OPT_OFF))throw std::runtime_error("output options");
        for(auto [kind,value]:s.options)if(api.option(h,kind,value))throw std::runtime_error(s.label);
    }
    bool next(){return api.iter(h,&cursor,&left,&ip,r);}
    ~View(){api.release(r,1);api.close(&h);}
};
static bool equal(const cs_insn &x,const cs_insn &y) {
    return x.id==y.id && x.alias_id==y.alias_id && x.address==y.address && x.size==y.size &&
           x.illegal==y.illegal && x.is_alias==y.is_alias && x.usesAliasDetails==y.usesAliasDetails &&
           !std::memcmp(x.bytes,y.bytes,sizeof(x.bytes)) && !std::memcmp(x.mnemonic,y.mnemonic,sizeof(x.mnemonic)) &&
           !std::memcmp(x.op_str,y.op_str,sizeof(x.op_str));
}
int main(int argc,char **argv) {
    if(argc!=5)return 2;Api before(argv[1]), after(argv[2]);
    int arch=std::atoi(argv[3]);bool hooked=argv[4][0]=='1';
    if(hooked) {
        cs_opt_mem hooks={std::malloc,std::calloc,std::realloc,std::free,observe};
        if(before.option(0,CS_OPT_MEM,reinterpret_cast<uintptr_t>(&hooks))||after.option(0,CS_OPT_MEM,reinterpret_cast<uintptr_t>(&hooks)))return 7;
    }
    uint64_t checks=0,good=0,bad=0,by_arch[CS_ARCH_MAX]={};
    for(const Input &s:inputs)if(int(s.arch)==arch)for(bool text:{false,true})for(bool truncated:{false,true}){
        size_t length=s.bytes.size()-size_t(truncated);View ref(before,s,true,text,length), full(after,s,true,text,length), old(after,s,false,text,length);
        do {
            size_t prior=ref.left;
            watched=ref.r;events.clear();bool ok=ref.next();auto observed=events;watched=nullptr;cs_err status=before.status(ref.h);
            for(View *v:{&full,&old}) {
                events.clear();watched=v->r;bool candidate=v->next();watched=nullptr;
                if(hooked && events!=observed) {
                    size_t event=0;while(event<events.size() && event<observed.size() && events[event]==observed[event])++event;
                    std::fprintf(stderr,"%s callback %zu/%zu/%zu old=%u text=%u offset=%zu",s.label,event,observed.size(),events.size(),v==&old,text,length-prior);
                    if(event<observed.size() && event<events.size())for(size_t field=0;field<6;++field)std::fprintf(stderr," f%zu=%llu/%llu",field,(unsigned long long)observed[event][field],(unsigned long long)events[event][field]);
                    std::fputc('\n',stderr);return 8;
                }
                if(ok!=candidate || status!=after.status(v->h) || ref.cursor!=v->cursor || ref.ip!=v->ip || ref.left!=v->left ||
                    v->r->detail!=v->storage || !equal(*ref.r,*v->r) || (v==&full && std::memcmp(ref.storage,full.storage,sizeof(cs_detail)))){
                    std::fprintf(stderr,"%s text=%u truncated=%u old=%u offset=%zu status=%d/%d ok=%d/%d mnemonic=%s/%s operands=%s/%s\n",
                       s.label,text,truncated,v==&old,length-prior,status,after.status(v->h),ok,candidate,ref.r->mnemonic,v->r->mnemonic,ref.r->op_str,v->r->op_str);
                    std::fprintf(stderr,"id=%u/%u alias=%llu/%llu is_alias=%u/%u usesAliasDetails=%u/%u illegal=%u/%u\n",ref.r->id,v->r->id,(unsigned long long)ref.r->alias_id,(unsigned long long)v->r->alias_id,ref.r->is_alias,v->r->is_alias,ref.r->usesAliasDetails,v->r->usesAliasDetails,ref.r->illegal,v->r->illegal);
                    return 5;
                }
                ++checks;++by_arch[s.arch];
            }
            if(ok){if(prior<=ref.left)return 6;++good;}
            else {++bad;if(!prior)break;for(View *v:{&ref,&full,&old}){++v->cursor;--v->left;++v->ip;}}
        }while(ref.left);
    }
    for(unsigned n=0;n<CS_ARCH_MAX;++n) if(by_arch[n])std::printf("%u %llu\n",n,(unsigned long long)by_arch[n]);
    std::printf("total %zu %llu %llu %llu\n",sizeof(inputs)/sizeof(inputs[0]),(unsigned long long)checks,(unsigned long long)good,(unsigned long long)bad);
}


