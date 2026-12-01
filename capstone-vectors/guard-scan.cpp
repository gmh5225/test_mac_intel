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
    uint64_t (*count)(bool);
    template<class T> T load(const char *name) {
        void *p=dlsym(lib,name);
        if(!p){std::fprintf(stderr,"%s\n",dlerror());std::exit(2);}
        return reinterpret_cast<T>(p);
    }
    explicit API(const char *name):lib(dlopen(name,RTLD_NOW|RTLD_LOCAL)) {
        if(!lib){std::fprintf(stderr,"%s\n",dlerror());std::exit(2);}
        open=load<decltype(open)>("cs_open");close=load<decltype(close)>("cs_close");opt=load<decltype(opt)>("cs_option");
        next=load<decltype(next)>("cs_disasm_iter");error=load<decltype(error)>("cs_errno");count=load<decltype(count)>("count_vex2");
    }
};
int main(int argc,char **argv) {
    if(argc!=3)return 1;
    API a(argv[1]),b(argv[2]);API *libs[]={&a,&b};
    long ps=sysconf(_SC_PAGESIZE);auto mem=static_cast<uint8_t*>(mmap(nullptr,2*ps,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0));
    if(mem==MAP_FAILED||mprotect(mem+ps,ps,PROT_NONE))return 3;
    size_t checked=0,okcount=0;
    for(cs_mode mode:{CS_MODE_16,CS_MODE_32,CS_MODE_64,cs_mode(CS_MODE_32|CS_MODE_X86_AMD)}){
        csh handles[2];
        for(int i=0;i<2;++i)if(libs[i]->open(CS_ARCH_X86,mode,&handles[i])||libs[i]->opt(handles[i],CS_OPT_TEXT,CS_OPT_OFF))return 4;
        uint64_t before=b.count(true);
        for(unsigned pp=0;pp<256;pp+=(mode==CS_MODE_32?1:17))for(unsigned op=0;op<256;++op){
            const uint8_t modrms[]={0x00,0x05,0x04,0x1c,0x44,0x65,0x80,0xa4,0xb5,0xc0,0xc8,0xd0,0xd8,0xe0,0xe8,0xf0,0xf8};
            for(uint8_t mr:modrms) for (uint8_t prefix : {uint8_t(0xc5),uint8_t(0xc4)}) {
                uint8_t input[]={0xc5,uint8_t(pp),uint8_t(op),mr,uint8_t((pp&1)?0x25:0x1b),0x80,0xfe,0,0xc1,0x7f};
                if (prefix==0xc4) {
                    static const uint8_t maps[]={0xe3,0x03,0xc3,0xe2,0xe1,0xff,0xa3,0x63};
                    // Include both unextended map 3 and alternate maps / legacy LES.
                    input[0]=0xc4;input[1]=(mr&8)?maps[(op+pp+mr)%8]:0xe3;
                    input[2]=uint8_t(pp);input[3]=uint8_t(op);input[4]=mr;
                    input[5]=uint8_t(pp+op);
                }
                for(unsigned length=0;length<=sizeof(input);++length){
                    uint8_t *code=mem+ps-length;
                    std::memcpy(code,input,length);
                    const uint8_t *p[]={code,code};size_t left[]={length,length};uint64_t ip[]={UINT64_C(0x100003001),UINT64_C(0x100003001)};
                    cs_insn out[2];bool result[2];
                    for(int i=0;i<2;++i){
                        std::memset(&out[i],0xa5,sizeof(out[i]));out[i].detail=nullptr;
                        out[i].usesAliasDetails=out[i].is_alias=out[i].illegal=false;
                        result[i]=libs[i]->next(handles[i],p+i,left+i,ip+i,out+i);
                    }
                    if(result[0]!=result[1]||p[0]!=p[1]||left[0]!=left[1]||ip[0]!=ip[1]||
                       a.error(handles[0])!=b.error(handles[1])||std::memcmp(out,out+1,sizeof(cs_insn))){
                        std::fprintf(stderr,"mode=%u lead=%x pp=%x op=%x mr=%x length=%u ok=%d/%d id=%u/%u\n",
                                     unsigned(mode),prefix,pp,op,mr,length,result[0],result[1],out[0].id,out[1].id);
                        return 5;
                    }
                    ++checked;okcount+=result[0];
                }
            }
        }
        if((b.count(true)>before)!=(mode==CS_MODE_32))return 6;
        for(int i=0;i<2;++i)if(libs[i]->close(&handles[i]))return 7;
    }
    if(checked<10000000||!b.count(false)||!b.count(true)||a.count(false)||a.count(true))return 8;
    std::printf("%zu %zu %llu %llu\n",checked,okcount,(unsigned long long)b.count(false),(unsigned long long)b.count(true));
    return munmap(mem,2*ps)!=0;
}

