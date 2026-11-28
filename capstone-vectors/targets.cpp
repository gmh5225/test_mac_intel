#include <capstone/capstone.h>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <dlfcn.h>
#include <sys/mman.h>
#include <unistd.h>
struct API {
    void *library;
    template<class T> T get(const char *name) {
        auto p = dlsym(library, name);
        if (!p) { std::fprintf(stderr, "%s\n", dlerror()); std::exit(2); }
        return reinterpret_cast<T>(p);
    }
    decltype(&cs_open) open;
    decltype(&cs_close) close;
    decltype(&cs_option) option;
    decltype(&cs_disasm_iter) next;
    decltype(&cs_errno) error;
    decltype(&cs_regs_access) access;
    API(const char *path): library(dlopen(path, RTLD_NOW|RTLD_LOCAL)) {
        if (!library) { std::fprintf(stderr, "%s\n", dlerror()); std::exit(2); }
        open=get<decltype(open)>("cs_open"); close=get<decltype(close)>("cs_close");
        option=get<decltype(option)>("cs_option"); next=get<decltype(next)>("measure_fixed_iterator");
        error=get<decltype(error)>("cs_errno"); access=get<decltype(access)>("cs_regs_access");
    }
};
int main(int argc, char **argv) {
    if (argc!=3) return 1;
    API baseline(argv[1]),candidate(argv[2]); API *api[]={&baseline,&candidate};
    const long page=sysconf(_SC_PAGESIZE);
    auto mem=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0));
    if (mem==MAP_FAILED || mprotect(mem+page,page,PROT_NONE)) return 3;
    unsigned long long checks=0,accepted=0,targets=0,accesses=0;
    for (auto mode:{CS_MODE_16,CS_MODE_32,CS_MODE_64}) {
        csh h[2]; for(unsigned i=0;i<2;++i)if(api[i]->open(CS_ARCH_X86,mode,&h[i]))return 4;
        for(unsigned detail=0;detail<2;++detail) {
            for(unsigned i=0;i<2;++i)if(api[i]->option(h[i],CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF))return 5;
            for(unsigned pf=0;pf<4;++pf)for(unsigned op=0;op<39;++op) {
                for(uint32_t raw:{0u,1u,9u,10u,127u,128u,0x7fffffffu,0x80000000u,0xffffff80u,0xffffffffu}) {
                    unsigned n=0;uint8_t data[8]={};
                    if(pf)data[n++]=pf==1?0x66:pf==2?0x67:0x48;
                    const bool near=op>=21;
                    if(op<16)data[n++]=0x70+op;
                    else if(op==16)data[n++]=0xeb;
                    else if(op<21)data[n++]=0xe0+(op-17);
                    else if(op<23)data[n++]=0xe8+(op-21);
                    else {data[n++]=0x0f;data[n++]=0x80+(op-23);}
                    const unsigned off=n;
                    const unsigned disp_size=near?4:1;
                    for(unsigned i=0;i<disp_size;++i)data[n++]=uint8_t(raw>>(i*8));
                    for(uint64_t pc:{UINT64_C(0),UINT64_C(7),UINT64_C(9),UINT64_C(15),UINT64_C(0x7fffffff),UINT64_C(0xffffffff),UINT64_C(0x100000002),UINT64_MAX-5,UINT64_MAX})
                    for(unsigned size=0;size<=n;++size) {
                        auto code=mem+page-size;std::memcpy(code,data,size);
                        const uint8_t *cursor[]={code,code};size_t left[]={size,size};
                        uint64_t address[]={pc,pc};
                        cs_insn rec[2];cs_detail dt[2];bool ok[2];
                        cs_regs reads[2]{},writes[2]{};uint8_t nr[2]{},nw[2]{};cs_err ar[2]{};
                        for(unsigned i=0;i<2;++i) {
                            std::memset(rec+i,0x5a,sizeof(*rec));std::memset(dt+i,0x5a,sizeof(*dt));
                            rec[i].usesAliasDetails=rec[i].is_alias=rec[i].illegal=false;
                            rec[i].detail=detail?dt+i:nullptr;
                            ok[i]=api[i]->next(h[i],cursor+i,left+i,address+i,rec+i);
                            if(rec[i].detail!=(detail?dt+i:nullptr))return 6;
                            if(detail&&ok[i])ar[i]=api[i]->access(h[i],rec+i,reads[i],nr+i,writes[i],nw+i);
                            rec[i].detail=nullptr;
                        }
                        if(ok[0]!=ok[1]||cursor[0]!=cursor[1]||left[0]!=left[1]||address[0]!=address[1]||
                           api[0]->error(h[0])!=api[1]->error(h[1])||std::memcmp(rec,rec+1,sizeof(*rec))||
                           std::memcmp(dt,dt+1,sizeof(*dt))||std::memcmp(reads,reads+1,sizeof(*reads))||
                           std::memcmp(writes,writes+1,sizeof(*writes))||nr[0]!=nr[1]||nw[0]!=nw[1]||ar[0]!=ar[1]){
                            std::fprintf(stderr,"mode %u pref %u opcode %x modrm %x detail %u length %u\n",
                                         unsigned(mode),pf,op,raw,detail,size);return 7;
                        }
                        if(pf==0 && mode!=CS_MODE_16 && size==n) {
                            uint64_t expected=pc+n+(near?(int32_t)raw:(int8_t)raw);
                            if(mode==CS_MODE_32)expected=(uint32_t)expected;
                            if(!ok[1] || rec[1].size!=n) return 8;
                            if(detail) {
                                const cs_x86 &x=dt[1].x86;
                                if(x.op_count!=1 || x.operands[0].type!=X86_OP_IMM ||
                                   (uint64_t)x.operands[0].imm!=expected ||
                                   x.encoding.imm_offset!=off || x.encoding.imm_size!=disp_size) {
                                    std::fprintf(stderr,"target mismatch: mode %u op %u pc %llx raw %x n %u got %lld offset %u size %u\\n",unsigned(mode),op,(unsigned long long)pc,raw,n,(long long)x.operands[0].imm,x.encoding.imm_offset,x.encoding.imm_size);return 8;
                                }
                            }
                            ++targets;
                        }
                        ++checks;accepted+=ok[1];accesses+=detail&&ok[1];
                    }
                }
            }
        }
        for(unsigned i=0;i<2;++i)if(api[i]->close(&h[i]))return 9;
    }
    std::printf("%llu %llu %llu %llu\n",checks,accepted,targets,accesses);
    return munmap(mem,2*page)!=0;
}
