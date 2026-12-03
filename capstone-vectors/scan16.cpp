#include <capstone/capstone.h>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <sys/mman.h>
#include <unistd.h>

struct API {
    void *lib;
    decltype(&cs_open) open;
    decltype(&cs_close) close;
    decltype(&cs_option) opt;
    decltype(&cs_disasm_iter) next;
    decltype(&cs_errno) error;
    template<class T> T load(const char *name) {
        void *p=dlsym(lib,name);
        if(!p){std::fprintf(stderr,"%s\n",dlerror());std::exit(2);}
        return reinterpret_cast<T>(p);
    }
    explicit API(const char *name):lib(dlopen(name,RTLD_NOW|RTLD_LOCAL)) {
        if(!lib){std::fprintf(stderr,"%s\n",dlerror());std::exit(2);}
        open=load<decltype(open)>("cs_open");close=load<decltype(close)>("cs_close");opt=load<decltype(opt)>("cs_option");
        next=load<decltype(next)>("cs_disasm_iter");error=load<decltype(error)>("cs_errno");
    }
};
int main(int argc,char **argv)
{
    if (argc!=3) return 1;
    API a(argv[1]),b(argv[2]);
    const long page=sysconf(_SC_PAGESIZE);
    auto region=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0));
    if (region==MAP_FAILED || mprotect(region+page,page,PROT_NONE)) return 2;
    size_t checked=0,accepted=0;
    for (cs_mode mode : {CS_MODE_16,cs_mode(CS_MODE_16|CS_MODE_X86_AMD)}) {
        csh handles[2]{};
        if (a.open(CS_ARCH_X86,mode,handles) || b.open(CS_ARCH_X86,mode,handles+1) ||
            a.opt(handles[0],CS_OPT_TEXT,CS_OPT_OFF) || b.opt(handles[1],CS_OPT_TEXT,CS_OPT_OFF)) return 3;
        for (unsigned header=0;header<8;++header)
        for (unsigned op=0;op<256;++op)
        for (unsigned mr=0;mr<256;++mr) {
            uint8_t data[15]={};unsigned end=0;
            if (header&2) data[end++]=0x66;
            if (header&4) data[end++]=0x67;
            if (header&1) data[end++]=0x0f;
            data[end++]=static_cast<uint8_t>(op);
            data[end++]=static_cast<uint8_t>(mr);
            for (unsigned j=end;j<sizeof(data);++j) data[j]=static_cast<uint8_t>(0x81+mr*11+j*19);
            for (unsigned len : {end-1,end,end+1,end+2,15u}) {
                uint8_t *bytes=region+page-len;memcpy(bytes,data,len);
                const uint8_t *left=bytes,*right=bytes;size_t nl=len,nr=len;
                uint64_t il=UINT64_MAX-7,ir=il;cs_insn x,y;cs_detail dx,dy;memset(&dx,0xa5,sizeof dx);memcpy(&dy,&dx,sizeof dx);
                memset(&x,0x5a,sizeof x);x.is_alias=x.illegal=x.usesAliasDetails=false;
                x.detail=(mr&1)?&dx:nullptr;memcpy(&y,&x,sizeof x);y.detail=(mr&1)?&dy:nullptr;
                bool l=a.next(handles[0],&left,&nl,&il,&x),r=b.next(handles[1],&right,&nr,&ir,&y);
                if(x.detail!=((mr&1)?&dx:nullptr) || y.detail!=((mr&1)?&dy:nullptr)) return 6;
                x.detail=y.detail=nullptr;
                if(l!=r || left!=right || il!=ir || nl!=nr || a.error(handles[0])!=b.error(handles[1]) ||
                   memcmp(&x,&y,sizeof x) || memcmp(&dx,&dy,sizeof dx)) {
                    fprintf(stderr,"mode %u header %u opcode %02x ModRM %02x length %u id %u/%u size %u/%u\n",
                        unsigned(mode),header,op,mr,len,x.id,y.id,x.size,y.size);
                    return 4;
                }
                ++checked;accepted+=l;
            }
        }
        if(a.close(handles) || b.close(handles+1)) return 5;
    }
    printf("%zu %zu\n",checked,accepted);
    return munmap(region,2*page)!=0;
}

