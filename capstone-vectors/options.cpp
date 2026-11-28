#include <capstone/capstone.h>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <utility>

using Next = decltype(&cs_disasm_iter);
struct API {
    void *lib;
    decltype(&cs_open) open;
    decltype(&cs_close) close;
    decltype(&cs_option) opt;
    decltype(&cs_errno) error;
    decltype(&cs_malloc) alloc;
    decltype(&cs_free) release;
    std::array<Next,3> next;
    template<class T> T load(const char *n) {
        void *p=dlsym(lib,n); if(!p){std::fprintf(stderr,"%s\n",dlerror());std::exit(2);}return reinterpret_cast<T>(p);
    }
    explicit API(const char *p):lib(dlopen(p,RTLD_LOCAL|RTLD_NOW)) {
        if(!lib){std::fprintf(stderr,"%s\n",dlerror());std::exit(3);}
        open=load<decltype(open)>("cs_open");close=load<decltype(close)>("cs_close");
        opt=load<decltype(opt)>("cs_option");error=load<decltype(error)>("cs_errno");
        alloc=load<decltype(alloc)>("cs_malloc");release=load<decltype(release)>("cs_free");
        next={load<Next>("cs_disasm_iter"),load<Next>("measure_fixed_iterator"),load<Next>("measure_i386_iterator")};
    }
};
static const uint8_t corpus[][12]={{0xeb,0xfe},{0x0f,0x8f,0xfe,0xff,0xff,0x7f},{0x66,0x67,0x6d},
    {0xf3,0xa4},{0x48,0x8b,0x44,0x24,0x18},{0xc5,0xf8,0x58,0xc1},{0x62,0xf1,0x7c,0x48,0x58,0xc0},
    {0x0f},{0xd5,0x09},{0x67,0x90},{0xf3,0x0f,0x1e,0xfa},{0xbf,0xff,0xff,0xff,0xff},{0,0,0,0}};
static uint64_t callback_log[2][2];
static size_t skip(const uint8_t *,size_t bytes,size_t off,void *p){
    auto log=static_cast<uint64_t*>(p);++log[0];log[1]=log[1]*131+(bytes<<8)+off;return bytes>1?2:bytes;
}
static uint64_t checked=0,decoded=0;
int main(int argc,char **argv){
    if(argc!=3)return 1;API a(argv[1]),b(argv[2]);API *pair[]={&a,&b};
    using Profile=std::pair<cs_arch,cs_mode>;
    const Profile profiles[]={{CS_ARCH_X86,CS_MODE_16},{CS_ARCH_X86,CS_MODE_32},{CS_ARCH_X86,CS_MODE_64},
        {CS_ARCH_X86,cs_mode(CS_MODE_32|CS_MODE_X86_AMD)},{CS_ARCH_X86,cs_mode(CS_MODE_64|CS_MODE_X86_AMD)},
        {CS_ARCH_ARM,CS_MODE_ARM},{CS_ARCH_ARM,CS_MODE_THUMB},{CS_ARCH_AARCH64,CS_MODE_LITTLE_ENDIAN},
        {CS_ARCH_MIPS,CS_MODE_MIPS32},{CS_ARCH_PPC,cs_mode(CS_MODE_64|CS_MODE_BIG_ENDIAN)},{CS_ARCH_RISCV,CS_MODE_RISCV64}};
    for(auto prof:profiles)for(bool allocated_detail:{false,true}){
        csh h[2]{};cs_insn *x[2]{};cs_detail *storage[2]{};cs_opt_skipdata sk[2]{};
        for(unsigned i=0;i<2;++i){
            if(pair[i]->open(prof.first,prof.second,h+i)!=CS_ERR_OK)return 4;
            if(pair[i]->opt(h[i],CS_OPT_DETAIL,allocated_detail?CS_OPT_ON:CS_OPT_OFF)!=CS_ERR_OK)return 5;
            x[i]=pair[i]->alloc(h[i]);if(!x[i])return 6;storage[i]=x[i]->detail;
            sk[i].mnemonic=".input";sk[i].callback=skip;sk[i].user_data=callback_log[i];
            if(pair[i]->opt(h[i],CS_OPT_SKIPDATA_SETUP,reinterpret_cast<size_t>(sk+i))!=CS_ERR_OK)return 7;
        }
        auto option=[&](cs_opt_type opt,size_t value){return a.opt(h[0],opt,value)==b.opt(h[1],opt,value);};
        for(unsigned config=0;config<48;++config){
            if(!option(CS_OPT_TEXT,config&1?CS_OPT_OFF:CS_OPT_ON)||
               !option(CS_OPT_DETAIL,allocated_detail&&(config&2)?CS_OPT_ON:CS_OPT_OFF)||
               !option(CS_OPT_SKIPDATA,config&4?CS_OPT_ON:CS_OPT_OFF))return 8;
            if(prof.first==CS_ARCH_X86){
                const size_t syntax[]={CS_OPT_SYNTAX_INTEL,CS_OPT_SYNTAX_ATT,CS_OPT_SYNTAX_MASM};
                if(!option(CS_OPT_SYNTAX,syntax[(config/8)%3])||!option(CS_OPT_UNSIGNED,config&8?CS_OPT_ON:CS_OPT_OFF))return 9;
                cs_opt_mnem m{X86_INS_JMP,config&16?"branch":nullptr};if(!option(CS_OPT_MNEMONIC,reinterpret_cast<size_t>(&m)))return 10;
            }
            if(prof.first==CS_ARCH_X86) {
                // Reuse the same handle through changes to mode, text, and syntax. A
                // rejected mode must leave its previous decoder and semantics in force.
                const cs_mode modes[]={CS_MODE_16,CS_MODE_32,CS_MODE_64,prof.second};
                size_t mode=modes[(config/3)%4];
                if(!option(CS_OPT_MODE,mode))return 14;
                if(config%3==0){
                    size_t bad=CS_MODE_32|CS_MODE_X86_AMD|CS_MODE_X86_INTEL;
                    if(a.opt(h[0],CS_OPT_MODE,bad)==CS_ERR_OK||b.opt(h[1],CS_OPT_MODE,bad)==CS_ERR_OK)return 15;
                }
            }
            for(unsigned route=0;route<3;++route)for(const auto &input:corpus)for(unsigned len=0;len<=sizeof(input);++len){
                const uint8_t *p[]={input,input};size_t n[]={len,len};uint64_t pc[]={UINT64_C(0x100000005),UINT64_C(0x100000005)};
                bool ok[2]{};
                for(unsigned i=0;i<2;++i){
                    std::memset(x[i],0xa5,sizeof(*x[i]));x[i]->usesAliasDetails=x[i]->is_alias=x[i]->illegal=false;
                    x[i]->detail=storage[i];if(storage[i])std::memset(storage[i],0xa5,sizeof(*storage[i]));
                    ok[i]=pair[i]->next[route](h[i],p+i,n+i,pc+i,x[i]);
                    if(x[i]->detail!=storage[i])return 11;x[i]->detail=nullptr;
                }
                if(ok[0]!=ok[1]||p[0]!=p[1]||pc[0]!=pc[1]||n[0]!=n[1]||a.error(h[0])!=b.error(h[1])||
                   std::memcmp(x[0],x[1],sizeof(*x[0]))||std::memcmp(callback_log[0],callback_log[1],sizeof(callback_log[0]))||
                   (storage[0]&&std::memcmp(storage[0],storage[1],sizeof(*storage[0])))){
                    std::fprintf(stderr,"difference arch=%d mode=%u opts=%u route=%u length=%u code=%02x/%02x ok=%d/%d size=%u/%u\n",
                        int(prof.first),unsigned(prof.second),config,route,len,input[0],input[1],ok[0],ok[1],x[0]->size,x[1]->size);
                    auto offsets=[](const void *a,const void *b,size_t n){
                        auto p=static_cast<const uint8_t*>(a),q=static_cast<const uint8_t*>(b);
                        for(size_t i=0;i<n;++i)if(p[i]!=q[i])std::fprintf(stderr," %zu=%02x/%02x",i,p[i],q[i]); std::fputc('\n',stderr);
                    };
                    offsets(x[0],x[1],sizeof(*x[0]));if(storage[0])offsets(storage[0],storage[1],sizeof(*storage[0]));return 12;
                }
                ++checked;decoded+=ok[0];
            }
        }
        for(unsigned i=0;i<2;++i){x[i]->detail=storage[i];pair[i]->release(x[i],1);pair[i]->close(h+i);}
    }
    for(unsigned i=0;i<2;++i)for(Next next:pair[i]->next){
        const uint8_t *p=corpus[0];size_t n=1;uint64_t addr=1;cs_insn result{};
        if(next(0,&p,&n,&addr,&result)||n!=1||addr!=1||p!=corpus[0])return 13;
    }
    std::printf("%llu %llu %llu\n",(unsigned long long)checked,(unsigned long long)decoded,(unsigned long long)callback_log[0][0]);
}
