#include <capstone/capstone.h>
#include <array>
#include <initializer_list>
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
    for (unsigned cfg=0;cfg<5;++cfg) {
        csh handles[2]{};
        const bool detail = cfg < 2;
        if(a.open(CS_ARCH_X86,CS_MODE_16,handles)||b.open(CS_ARCH_X86,CS_MODE_16,handles+1))return 3;
        for(int i=0;i<2;++i) {
            API &lib=i?b:a;
            if(lib.opt(handles[i],CS_OPT_SYNTAX,(cfg&1)?CS_OPT_SYNTAX_ATT:CS_OPT_SYNTAX_INTEL) ||
               lib.opt(handles[i],CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF) ||
               lib.opt(handles[i],CS_OPT_TEXT,cfg==4?CS_OPT_OFF:CS_OPT_ON))return 3;
        }
        auto test=[&](const uint8_t *data, unsigned len, uint64_t address) -> void {
                uint8_t *bytes=region+page-len;memcpy(bytes,data,len);
                const uint8_t *left=bytes,*right=bytes;size_t nl=len,nr=len;
                uint64_t il=address,ir=il;cs_insn x,y;cs_detail dx,dy;memset(&dx,0xa5,sizeof dx);memcpy(&dy,&dx,sizeof dx);
                memset(&x,0x5a,sizeof x);x.is_alias=x.illegal=x.usesAliasDetails=false;
                x.detail=(detail || (checked&1))?&dx:nullptr;memcpy(&y,&x,sizeof x);y.detail=(detail || (checked&1))?&dy:nullptr;
                bool l=a.next(handles[0],&left,&nl,&il,&x),r=b.next(handles[1],&right,&nr,&ir,&y);
                if(x.detail!=((detail || (checked&1))?&dx:nullptr) || y.detail!=((detail || (checked&1))?&dy:nullptr)) std::exit(6);
                x.detail=y.detail=nullptr;
                if(l!=r || left!=right || il!=ir || nl!=nr || a.error(handles[0])!=b.error(handles[1]) ||
                   memcmp(&x,&y,sizeof x) || memcmp(&dx,&dy,sizeof dx)) {
                    std::fprintf(stderr,"case %zu flags %u length %u id %u/%u size %u/%u ip %llx: ",checked,cfg,len,x.id,y.id,x.size,y.size,(unsigned long long)address);
                    for (unsigned j=0;j<len;++j) std::fprintf(stderr,"%02x",data[j]);
                    std::fprintf(stderr,"\n");
                    std::fprintf(stderr, "ok %d/%d output %.31s %.159s / %.31s %.159s left %zu/%zu\n",l,r,x.mnemonic,x.op_str,y.mnemonic,y.op_str,nl,nr);
                    for(unsigned i=0;i<sizeof(x);i++)if(reinterpret_cast<unsigned char*>(&x)[i]!=reinterpret_cast<unsigned char*>(&y)[i]){std::fprintf(stderr,"insn %u\n",i);break;}
                    for(unsigned i=0;i<sizeof(dx);i++)if(reinterpret_cast<unsigned char*>(&dx)[i]!=reinterpret_cast<unsigned char*>(&dy)[i]){std::fprintf(stderr,"detail %u\n",i);break;}
                    std::exit(4);
                }
                ++checked;accepted+=l;
        };
        uint8_t data[15]{};
        auto set=[&](unsigned at, uint32_t n){ for(unsigned j=0;j<4;++j)data[at+j]=n>>(8*j); };
        for(unsigned n=0;n<65536;n++) {
            for(unsigned op : {0x68,0xb8,0x05,0x25,0x3d,0xa9,0xe8,0xe9,0xea,0x9a,0x8b,0x83}) {
                data[0]=op; unsigned i=1;
                if(op==0x8b || op==0x83)data[i++]=0x06;
                set(i,n|((~n&65535)<<16));
                test(data, i+(op==0xea||op==0x9a?4:op==0x83?3:2), UINT64_C(0xfffffff0)+(n&31));
            }
        }
        for(uint32_t value : {0u,1u,9u,10u,15u,16u,127u,128u,255u,256u,0x7fffu,0x8000u,
                               0xffffu,0x10000u,0x7fffffffu,0x80000000u,0xffffff80u,0xffffffffu}) {
            for(unsigned group=0;group<8;++group)for(unsigned op:{0x80,0x81,0x83,0xc6,0xc7,0xf6,0xf7,0xc1,0xd1})
            for(unsigned pref=0;pref<2;++pref)for(unsigned rm=0;rm<32;++rm) {
                unsigned i=0;
                if(pref)data[i++]=0x66;
                data[i++]=op;data[i++]=((rm&24)<<3)|(group<<3)|(rm&7);
                set(i,value);set(i+4,value);test(data,i+8,~uint64_t(value));
            }
        }
        for(unsigned pref=0;pref<4;++pref)
        for(unsigned op:{0x03,0x8b,0x8d,0x8e,0x80,0x83,0xc7,0xf6,0xf7,0xb6,0xbf})
        for(unsigned mod=0;mod<3;mod++)for(unsigned r=0;r<8;r++)
        for(unsigned sib=0;sib<256;++sib) {
            unsigned i=0;
            if(pref&2)data[i++]=(sib&1)?0x64:0x36;
            if(pref&1)data[i++]=0x66;
            data[i++]=0x67;
            if(op==0xb6||op==0xbf)data[i++]=0x0f;
            data[i++]=op;data[i++]=(mod<<6)|(r<<3)|4;data[i++]=sib;
            const unsigned disp=mod==1?1:mod==2||(sib&7)==5?4:0;
            set(i,(sib&1)?0x80000000u:0xffffffffu);set(i+4,0x7fffff80);
            for(unsigned n : {i-1,i,i+disp,i+disp+1,15u})test(data,n,0x7fff0000u);
        }
        for (unsigned seg: {0,0x26,0x2e,0x36,0x3e,0x64,0x65})
            for (unsigned sizes: {0,0x66,0x67,0x6667,0x6766})
                for (unsigned op=0xa0;op<=0xa3;++op)
                    for (unsigned n=0;n<65536;++n) {
                        unsigned i=0;
                        if (seg) data[i++]=seg;
                        if (sizes>255) data[i++]=sizes>>8;
                        if (sizes) data[i++]=sizes;
                        data[i++]=op;
                        set(i,n|((~n&65535)<<16));
                        unsigned length=i+((sizes==0 || sizes==0x66)?2:4);
                        test(data,length,UINT64_MAX-n);
                        if(n<16)for(unsigned rem=0;rem<length;++rem)
                            test(data,rem,UINT64_MAX-rem);
                    }
        if(a.close(handles) || b.close(handles+1)) return 5;
    }
    printf("%zu %zu\n",checked,accepted);
    return munmap(region,2*page)!=0;
}

