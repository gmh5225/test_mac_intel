#include "arch/X86/X86ScanAdapter.h"
#include <capstone/capstone.h>
#include <cstddef>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>
/* STEP_DECLARATIONS */
struct Range {size_t offset, size; uint64_t ip;};
static void req(bool b){if(!b) std::abort();}
struct Change {csh h;int scenario,bits,calls;};
static size_t alter(const uint8_t*,size_t,size_t,void *opaque){
    auto &s=*static_cast<Change *>(opaque);++s.calls;
    if(s.calls==1){
        req(cs_option(s.h,CS_OPT_SYNTAX,s.scenario==1?CS_OPT_SYNTAX_INTEL:CS_OPT_SYNTAX_ATT)==CS_ERR_OK);
        req(cs_option(s.h,CS_OPT_MODE,s.bits==32?CS_MODE_64:CS_MODE_32)==CS_ERR_OK);
        cs_opt_mnem opt{X86_INS_NOP,"custom-nop"};req(cs_option(s.h,CS_OPT_MNEMONIC,reinterpret_cast<size_t>(&opt))==CS_ERR_OK);
    }
    return 1;
}
static int custom_print(char *p,size_t n,const char *fmt,va_list args){return std::vsnprintf(p,n,fmt,args);}
int main(int argc,char **argv){
    req(argc==7);std::string kind=argv[1];int bits=std::stoi(argv[2]),detail=std::stoi(argv[3]),scenario=std::stoi(argv[4]);
    std::vector<uint8_t> bytes;std::vector<Range> ranges;
    if(scenario){
        for(int i=0;i<3;++i){const uint8_t seq[]={0x90,0x89,0xc1,0x0f,0x04,0x90,0x48,0x89,0xc1,0xc5,0xf8,0x77,0x90};
            bytes.insert(bytes.end(),seq,seq+sizeof(seq));}
        ranges.push_back({0,bytes.size(),0x1234567});
    } else {
        std::ifstream f(argv[5],std::ios::binary),t(argv[6]);req(f.good()&&t.good());
        bytes.assign(std::istreambuf_iterator<char>(f),{});Range s;while(t>>s.offset>>s.size>>s.ip)ranges.push_back(s);
        req(!ranges.empty()&&t.eof());
    }
    csh h;req(cs_open(CS_ARCH_X86,bits==32?CS_MODE_32:CS_MODE_64,&h)==CS_ERR_OK);
    req(cs_option(h,CS_OPT_DETAIL,CS_OPT_ON)==CS_ERR_OK);
    cs_insn *ins=cs_malloc(h);req(ins&&ins->detail);auto *stored=ins->detail;
    std::memset(ins,0,sizeof(*ins));ins->detail=stored;std::memset(stored,0,sizeof(*stored));
    req(cs_option(h,CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF)==CS_ERR_OK);
    Change state{h,scenario,bits,0};
    cs_opt_skipdata skip{".byte",alter,&state};
    cs_opt_mem mem{std::malloc,std::calloc,std::realloc,std::free,custom_print};
    if(scenario){
        req(cs_option(h,CS_OPT_SKIPDATA_SETUP,reinterpret_cast<size_t>(&skip))==CS_ERR_OK);
        req(cs_option(h,CS_OPT_SKIPDATA,CS_OPT_ON)==CS_ERR_OK);
        if(scenario==1)req(cs_option(h,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT)==CS_ERR_OK);
        if(scenario==3)req(cs_option(0,CS_OPT_MEM,reinterpret_cast<size_t>(&mem))==CS_ERR_OK);
    }
    uint64_t hash=14695981039346656037ULL,accepted=0,failed=0,checks=0,hits=0;
    auto add=[&](const void *v,size_t n){auto p=static_cast<const uint8_t*>(v);for(size_t i=0;i<n;++i)hash=(hash^p[i])*1099511628211ULL;};
    auto step=bits==32?(kind=="checked"?step_checked32:step_hoisted32):(kind=="checked"?step_checked64:step_hoisted64);
    if(kind=="extent")step=bits==32?step_extent32:step_extent64;
    for(auto s:ranges){
        req(s.offset+s.size<=bytes.size());const auto *p=bytes.data()+s.offset;size_t left=s.size;auto ip=s.ip;bool eligible=kind=="extent" && (bits==32?enter_extent32(h):enter_extent64(h));
        if(kind=="extent")++checks;
        while(left){
            auto before=left;checks+=kind!="extent" && !eligible;
            bool ok=kind=="stock"?X86_disasmIterText(h,&p,&left,&ip,ins):step(h,&p,&left,&ip,ins,&eligible);
            hits+=eligible;
            add(&ok,sizeof(ok));add(&ip,sizeof(ip));add(&left,sizeof(left));auto err=cs_errno(h);add(&err,sizeof(err));
            req(ins->detail==stored);add(ins,offsetof(cs_insn,detail));add(stored,sizeof(*stored));
            if(ok){req(before>left);++accepted;}else{req(before==left);++failed;++p;--left;++ip;}
        }
    }
    req(!scenario||state.calls>0);std::cout<<accepted<<' '<<failed<<' '<<hash<<' '<<state.calls<<' '<<checks<<' '<<hits<<'\n';
    cs_free(ins,1);cs_close(&h);mem.vsnprintf=std::vsnprintf;req(cs_option(0,CS_OPT_MEM,reinterpret_cast<size_t>(&mem))==CS_ERR_OK);
}

