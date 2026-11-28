#include <capstone/capstone.h>
#include <array>
#include <cstdio>
#include <cstring>
#include <string>
#include <sys/mman.h>
#include <unistd.h>

extern "C" bool observed_plain(csh,bool,const uint8_t *,size_t,cs_insn *,uint16_t *);

int main(int argc, char **argv) {
    if (argc!=2)return 1;
    bool candidate=std::string(argv[1])!="base", bare=std::string(argv[1])=="word";
    const size_t pagesize=sysconf(_SC_PAGESIZE);
    auto page=(uint8_t*)mmap(nullptr,2*pagesize,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANON,-1,0);
    if (page==MAP_FAILED || mprotect(page+pagesize,pagesize,PROT_NONE))return 2;
    unsigned long long cases=0, flat=0, segmented=0;
    for (unsigned bits : {32u,64u}) for (unsigned opt=0;opt<6;++opt) for (unsigned detail : {0u,1u}) {
        csh h=0,ref=0;cs_opt_mnem marker{X86_INS_UD2,"unchanged-ud2"};
        for(auto handle:{&h,&ref}) {
            if (cs_open(CS_ARCH_X86,bits==32?CS_MODE_32:CS_MODE_64,handle) ||
                cs_option(*handle,CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF))return 3;
            if (opt==1 && cs_option(*handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_INTEL))return 4;
            if (opt==2 && cs_option(*handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT))return 4;
            if (opt==3 && cs_option(*handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_MASM))return 4;
            if (opt==4 && cs_option(*handle,CS_OPT_UNSIGNED,CS_OPT_ON))return 4;
            if ((opt==5 || handle==&ref) && cs_option(*handle,CS_OPT_MNEMONIC,(uintptr_t)&marker))return 4;
        }
        const uint8_t prefixes[]={0,0x26,0x2e,0x36,0x3e,0x64,0x65,0x66,0x67,0xf3};
        const uint32_t values[]={0,1,9,10,15,16,0x7f,0x80,0xff,0x100,0x7fffffff,0x80000000,0xffffffff,0x007ffff0};
        for(unsigned pi=0;pi<sizeof(prefixes);++pi) for(unsigned op : {0x8bu,0x2bu,0x89u,0xa0u,0xa1u,0xa2u}) {
            bool moffs=(op&0xfc)==0xa0;
            for(unsigned mr=0;mr<(moffs?1u:256u);++mr) for(auto value:values) {
                if (!moffs && (mr & 0xc7) != 5 && value != 0xffffffff)continue;
                unsigned offset=0;uint8_t bytes[10]={};
                if(pi)bytes[offset++]=prefixes[pi];bytes[offset++]=op;
                if(!moffs)bytes[offset++]=mr;
                for(unsigned i=0;i<4;++i)bytes[offset+i]=value>>(8*i);
                unsigned full=offset+4;bytes[full]=0x90;
                for(unsigned size=0;size<=full+1;++size) {
                    uint8_t *start=page+pagesize-size;memcpy(start,bytes,size);
                    cs_insn a,b;cs_detail x,y;
                    memset(&a,0xa5,sizeof(a));memset(&b,0xa5,sizeof(b));memset(&x,0xb6,sizeof(x));memset(&y,0xb6,sizeof(y));
                    a.address=b.address=0x10000000f;a.detail=detail?&x:nullptr;b.detail=detail?&y:nullptr;
                    uint16_t length=0xf0f0;
                    bool hit=observed_plain(h,bits==64,start,size,&a,&length);
                    bool should=candidate && bits==32 && opt<2 && size>=full &&
                        ((pi>=1 && pi<=6 && (op==0xa1 || ((op==0x2b || op==0x8b) && (mr&0xc7)==5))) ||
                         (!pi && bare && op==0xa1));
                    if(hit!=should){std::fprintf(stderr,"hit mismatch %s %u %u %02x %02x %02x %u\n",argv[1],bits,opt,prefixes[pi],op,mr,size);return 5;}
                    if(hit) {
                        const auto *pc=(const uint8_t*)start;size_t left=size;uint64_t ip=b.address;
                        if(!cs_disasm_iter(ref,&pc,&left,&ip,&b)||length!=full||pc!=start+full||left!=size-full||ip!=a.address+full)return 6;
                        pi?++segmented:++flat;
                    } else if(length!=0xf0f0)return 7;
                    a.detail=b.detail;
                    if(memcmp(&a,&b,sizeof(a)) || memcmp(&x,&y,sizeof(x))){
                        std::fprintf(stderr,"record mismatch %u %u %02x %02x %02x %08x %u %s %s\n",bits,opt,prefixes[pi],op,mr,value,size,hit?a.op_str:"",hit?b.op_str:"");return 8;
                    }
                    ++cases;
                }
            }
        }
        cs_close(&ref);cs_close(&h);
    }
    munmap(page,2*pagesize);std::printf("%llu %llu %llu\n",cases,flat,segmented);
}

