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
    if (argc!=4) return 1;
    API a(argv[1]),b(argv[2]);
    a.next=a.load<decltype(a.next)>(argv[3]);
    b.next=b.load<decltype(b.next)>(argv[3]);
    const long page=sysconf(_SC_PAGESIZE);
    auto region=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0));
    if (region==MAP_FAILED || mprotect(region+page,page,PROT_NONE)) return 2;
    size_t checked=0,accepted=0;
    for (cs_mode mode : {CS_MODE_16, CS_MODE_32, CS_MODE_64, cs_mode(CS_MODE_16|CS_MODE_X86_AMD), cs_mode(CS_MODE_32|CS_MODE_X86_AMD), cs_mode(CS_MODE_64|CS_MODE_X86_AMD)})
    for (unsigned cfg=0;cfg<6;++cfg) {
        csh handles[2]{};
        const bool detail=cfg!=0;
        if (a.open(CS_ARCH_X86,mode,handles) || b.open(CS_ARCH_X86,mode,handles+1)) return 3;
        cs_opt_mnem mnem={X86_INS_MOVSD,"custom-movsd"};
        for (int i=0;i<2;++i) {
            API &lib=i ? b : a; auto handle=handles[i];
            if (lib.opt(handle,CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF)) return 3;
            if (cfg==2 && lib.opt(handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT)) return 3;
            if (cfg==3 && lib.opt(handle,CS_OPT_UNSIGNED,CS_OPT_ON)) return 3;
            if (cfg==4 && lib.opt(handle,CS_OPT_MNEMONIC,reinterpret_cast<size_t>(&mnem))) return 3;
            if (cfg==5 && lib.opt(handle,CS_OPT_TEXT,CS_OPT_OFF)) return 3;
        }
        for (unsigned header = 0; header < 48; ++header)
        for (unsigned op : {0x10u,0x11u,0x12u,0x14u,0x15u,0x16u,
                            0x28u,0x29u,0x54u,0x58u,0x5cu,0x7eu})
        for (unsigned choice=0; choice < (header<4 ? 256u : 16u); ++choice) {
            static constexpr uint8_t modrms[] = {0,4,5,0x35,0x44,0x47,0x7c,0x84,0x85,0xbf,0xc0,0xc1,0xc4,0xef,0xf0,0xff};
            const unsigned mr = header<4 ? choice : modrms[choice];
            uint8_t data[15]={};unsigned end=0;
            unsigned style=header/4,mandatory=header&3;
            if (style==2 || style==3) data[end++]=0x67;
            if (style==3) data[end++]=0x64;
            if (style==4) data[end++]=0x66;
            if (style==5) data[end++]=0x4c;
            if (style==6) data[end++]=0xf0;
            if (style==7) data[end++]=0x2e;
            if (style==11) for (unsigned j=0;j<9;++j) data[end++]=0x66;
            static constexpr uint8_t prefixes[]={0,0x66,0xf2,0xf3};
            if (mandatory) data[end++]=prefixes[mandatory];
            if (style==1) data[end++]=static_cast<uint8_t>(0x40|((mr^(mr>>4))&15));
            if (style==8) {
                data[end++]=0xd5;
                data[end++]=static_cast<uint8_t>(0x80 | (mr&0x7f));
            } else if (style==9) {
                data[end++]=0xc5;
                data[end++]=static_cast<uint8_t>(0xf8|mandatory);
            } else if (style==10) {
                data[end++]=0x62;data[end++]=0xf1;
                data[end++]=static_cast<uint8_t>(0x7c|mandatory);
                data[end++]=0x48;
            } else {
                data[end++]=0x0f;
            }
            data[end++]=static_cast<uint8_t>(op);
            data[end++]=static_cast<uint8_t>(mr);
            for (unsigned j=end;j<sizeof(data);++j) data[j]=static_cast<uint8_t>(0x81+mr*11+j*19);
            for (unsigned len=0;len<=15;++len) {
                uint8_t *bytes=region+page-len;memcpy(bytes,data,len);
                const uint8_t *left=bytes,*right=bytes;size_t nl=len,nr=len;
                uint64_t il=UINT64_MAX-7,ir=il;cs_insn x,y;cs_detail dx,dy;memset(&dx,0xa5,sizeof dx);memcpy(&dy,&dx,sizeof dx);
                memset(&x,0x5a,sizeof x);x.is_alias=x.illegal=x.usesAliasDetails=false;
                x.detail=(detail||(mr&1))?&dx:nullptr;memcpy(&y,&x,sizeof x);y.detail=(detail||(mr&1))?&dy:nullptr;
                bool l=a.next(handles[0],&left,&nl,&il,&x),r=b.next(handles[1],&right,&nr,&ir,&y);
                if(x.detail!=((detail||(mr&1))?&dx:nullptr) || y.detail!=((detail||(mr&1))?&dy:nullptr)) return 6;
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

