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
    const char *names[]={"eax","ecx","edx","ebx","esp","ebp","esi","edi"};
    unsigned long long checks=0,accepted=0,addresses=0,accesses=0;
    for (auto mode:{CS_MODE_16,CS_MODE_32,CS_MODE_64}) {
        csh h[2]; for(unsigned i=0;i<2;++i)if(api[i]->open(CS_ARCH_X86,mode,&h[i]))return 4;
        for(unsigned detail=0;detail<2;++detail) {
            for(unsigned i=0;i<2;++i)if(api[i]->option(h[i],CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF))return 5;
            for(unsigned pf=0;pf<4;++pf)for(unsigned op:{0x8b,0x89,0x88,0x8a,0x8d,0xff,0x03,0x39}) {
                for(unsigned mr=0;mr<192;++mr) {
                    const bool sib=(mr&7)==4;
                    const bool independent=mode==CS_MODE_32 && !pf && (op==0x89||op==0x8b) && (mr&0xf8)==0x40 && !sib;
                    for(unsigned sb=0;sb<(sib?256:1);++sb)for(unsigned raw=0;raw<(independent?256:1);++raw) {
                    unsigned n=0;uint8_t data[12]={};
                    if(pf)data[n++]=pf==1?0x66:pf==2?0x67:0x48;
                    data[n++]=uint8_t(op);data[n++]=uint8_t(mr);if(sib)data[n++]=uint8_t(sb);
                    unsigned mod=mr>>6, ds=mod==2 || (mod==0 && ((mr&7)==5 || (sib&&(sb&7)==5)))?4:mod;
                    unsigned value=independent?raw:(mr*123439u+sb*6789u);
                    for(unsigned i=0;i<ds;++i)data[n++]=uint8_t(value>>(8*i));
                    for(unsigned size:{0u,n-1,n}) {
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
                        if(independent && size==n) {
                            const int disp=static_cast<int8_t>(raw);unsigned mag=disp<0?-disp:disp;
                            char suffix[16]="",expected[64];
                            if(disp)std::snprintf(suffix,sizeof(suffix),mag<10?" %c %u":" %c 0x%x",disp<0?'-':'+',mag);
                            std::snprintf(expected,sizeof(expected),op==0x8b?"eax, dword ptr [%s%s]":"dword ptr [%s%s], eax",names[mr&7],suffix);
                            if(!ok[1] || std::strcmp(rec[1].op_str,expected) || rec[1].size!=3) return 8;
                            if(detail){const auto &x=dt[1].x86;const auto &operand=x.operands[op==0x8b];
                                if(x.op_count!=2 || operand.type!=X86_OP_MEM || operand.mem.disp!=disp || x.disp!=disp ||
                                   x.encoding.disp_size!=1 || x.encoding.disp_offset!=2)return 8;}
                            ++addresses;
                        }
                        ++checks;accepted+=ok[1];accesses+=detail&&ok[1];
                    }
                    }
                }
            }
        }
        for(unsigned i=0;i<2;++i)if(api[i]->close(&h[i]))return 9;
    }
    std::printf("%llu %llu %llu %llu\n",checks,accepted,addresses,accesses);
    return munmap(mem,2*page)!=0;
}
