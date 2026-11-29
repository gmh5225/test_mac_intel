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
        option=get<decltype(option)>("cs_option"); next=get<decltype(next)>(std::getenv("MODRM_PUBLIC") ? "cs_disasm_iter" : "measure_fixed_iterator");
        error=get<decltype(error)>("cs_errno"); access=get<decltype(access)>("cs_regs_access");
    }
};
int main(int argc, char **argv) {
    if (argc!=3) return 1;
    API baseline(argv[1]),candidate(argv[2]); API *api[]={&baseline,&candidate};
    const long page=sysconf(_SC_PAGESIZE);
    auto mem=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0));
    if (mem==MAP_FAILED || mprotect(mem+page,page,PROT_NONE)) return 3;
    const std::array<std::array<uint8_t,2>,21> prefixes={{{},{0x66},{0x40},{0x45},{0x48},{0x4f},{0x0f},{0x66,0x0f},{0x67},{0x41},{0x42},{0x43},{0x44},{0x46},{0x47},{0x49},{0x4a},{0x4b},{0x4c},{0x4d},{0x4e}}};
    const unsigned prelen[]={0,1,1,1,1,1,1,2,1,1,1,1,1,1,1,1,1,1,1,1,1};
    const char *names[][8]={{"al","cl","dl","bl","ah","ch","dh","bh"},{"eax","ecx","edx","ebx","esp","ebp","esi","edi"}};
    unsigned long long checks=0,accepted=0,spellings=0,accesses=0;
    for (auto mode:{CS_MODE_16,CS_MODE_32,CS_MODE_64}) {
        csh h[2]; for(unsigned i=0;i<2;++i)if(api[i]->open(CS_ARCH_X86,mode,&h[i]))return 4;
        for(unsigned detail=0;detail<2;++detail) {
            for(unsigned i=0;i<2;++i)if(api[i]->option(h[i],CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF))return 5;
            for(unsigned pf=0;pf<prefixes.size();++pf)for(unsigned op=0;op<256;++op) {
                if (pf >= 9 && mode != CS_MODE_64) continue;
                for(unsigned mr=0;mr<256;++mr) {
                    unsigned n=prelen[pf];uint8_t data[12]={};
                    std::memcpy(data,prefixes[pf].data(),n);data[n++]=op;data[n++]=mr;
                    for(unsigned at=n;at<sizeof(data);++at)data[at]=uint8_t(at*41+mr);
                    for(unsigned size:{n-1,n,static_cast<unsigned>(sizeof(data))}) {
                        auto code=mem+page-size;std::memcpy(code,data,size);
                        const uint8_t *cursor[]={code,code};size_t left[]={size,size};
                        uint64_t address[]={UINT64_MAX-1,UINT64_MAX-1};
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
                                         unsigned(mode),pf,op,mr,detail,size);return 7;
                        }
                        if(mode==CS_MODE_32 && pf==0 && mr>=0xc0 && size>=n &&
                           ((op<0x40 && (op&7)<4) || (op&0xfc)==0x88)) {
                            unsigned a=mr&7,b=(mr>>3)&7;
                            if(op&2){auto t=a;a=b;b=t;}
                            char expected[16];
                            std::snprintf(expected,sizeof(expected),"%s, %s",names[op&1][a],names[op&1][b]);
                            if(!ok[1]||std::strcmp(rec[1].op_str,expected))return 8;
                            ++spellings;
                        }
                        ++checks;accepted+=ok[1];accesses+=detail&&ok[1];
                    }
                }
            }
        }
        for(unsigned i=0;i<2;++i)if(api[i]->close(&h[i]))return 9;
    }
    std::printf("%llu %llu %llu %llu\n",checks,accepted,spellings,accesses);
    return munmap(mem,2*page)!=0;
}
