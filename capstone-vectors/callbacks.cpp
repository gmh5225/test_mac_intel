#include <capstone/capstone.h>
#include <array>
#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <vector>

extern "C" {
size_t CAPSTONE_API study_final(csh,const uint8_t*,size_t,uint64_t,size_t,cs_insn**);
size_t CAPSTONE_API study_next(csh,const uint8_t*,size_t,uint64_t,size_t,cs_insn**);
size_t CAPSTONE_API study_remain(csh,const uint8_t*,size_t,uint64_t,size_t,cs_insn**);
size_t CAPSTONE_API study_stop(csh,const uint8_t*,size_t,uint64_t,size_t,cs_insn**);
}
using Decode=decltype(&cs_disasm);
static csh active;
static size_t cap,expansions,skips;
static int response;
static bool limit,flip;
static void test(bool ok){if(!ok)std::abort();}
static void *resize(void *p,size_t n){
    if(n>cap*sizeof(cs_insn)){
        ++expansions;
        if(flip && expansions==1)test(cs_option(active,CS_OPT_TEXT,CS_OPT_OFF)==CS_ERR_OK);
        if(limit)return nullptr;
    }
    return std::realloc(p,n);
}
static size_t skip(const uint8_t*,size_t size,size_t offset,void*){
    ++skips;
    return response==1?0:response==2?size-offset+1:size-offset;
}
int main(){
    Decode funcs[]={cs_disasm,study_final,study_next,study_remain,study_stop};
    cs_opt_mem mem{std::malloc,std::calloc,resize,std::free,std::vsnprintf};
    test(cs_option(0,CS_OPT_MEM,reinterpret_cast<size_t>(&mem))==CS_ERR_OK);
    unsigned checks=0;
    for(int isa:{32,64,128}){
        const bool arm=isa==128;
        if(!cs_support(arm?CS_ARCH_AARCH64:CS_ARCH_X86))continue;
        const std::vector<uint8_t> nop=arm?std::vector<uint8_t>{0x1f,0x20,0x03,0xd5}:std::vector<uint8_t>{0x90};
        for(int mode:{0,1})for(int idx=0;idx<5;++idx){
            test(cs_open(arm?CS_ARCH_AARCH64:CS_ARCH_X86,arm?CS_MODE_LITTLE_ENDIAN:isa==64?CS_MODE_64:CS_MODE_32,&active)==CS_ERR_OK);
            test(cs_option(active,CS_OPT_DETAIL,mode?CS_OPT_ON:CS_OPT_OFF)==CS_ERR_OK);
            cs_opt_skipdata setup{".byte",skip,nullptr};test(cs_option(active,CS_OPT_SKIPDATA_SETUP,reinterpret_cast<size_t>(&setup))==CS_ERR_OK);
            test(cs_option(active,CS_OPT_SKIPDATA,CS_OPT_ON)==CS_ERR_OK);
            // At an array boundary the callback consumes more bytes than cs_insn can hold.
            for(size_t n:{32,83,164}){
                std::vector<uint8_t> input;
                for(size_t i=1;i<n;++i)input.insert(input.end(),nop.begin(),nop.end());
                const size_t off=input.size();input.resize(off+40,0xff);
                if(!arm){input[off]=0x0f;input[off+1]=0x04;}
                for(response=0;response<3;++response)for(bool bounded:{false,true}){
                    skips=expansions=0;flip=false;limit=bounded;cap=n;cs_insn *out=nullptr;
                    size_t got=funcs[idx](active,input.data(),input.size(),0x1000,0,&out);
                    const bool oom=bounded && !idx && !response;
                    test(skips==1 && (got==(oom?0:response?n-1:n)));
                    test(cs_errno(active)==(oom?CS_ERR_MEM:CS_ERR_OK));
                    if(oom)test(!out && expansions==1);
                    if(!oom && !response){auto &z=out[n-1];
                        test(z.id==0 && z.address==0x1000+off && z.size==sizeof(z.bytes) && !z.detail && !std::memcmp(z.bytes,input.data()+off,z.size));}
                    cs_free(out,got);++checks;
                }
            }
            // A real growth callback may change formatting for the next instruction.
            std::vector<uint8_t> input;for(int i=0;i<33;++i)input.insert(input.end(),nop.begin(),nop.end());
            limit=false;flip=true;expansions=0;cap=32;cs_insn *out=nullptr;
            test(cs_option(active,CS_OPT_TEXT,CS_OPT_ON)==CS_ERR_OK);
            size_t got=funcs[idx](active,input.data(),input.size(),0x2000,0,&out);
            test(got==33 && expansions>=1 && out[31].mnemonic[0] && !out[32].mnemonic[0] && out[32].address==0x2000+32*nop.size());
            cs_free(out,got);++checks;flip=false;cs_close(&active);
        }
    }
    mem.realloc=std::realloc;test(cs_option(0,CS_OPT_MEM,reinterpret_cast<size_t>(&mem))==CS_ERR_OK);std::cout<<checks<<'\n';
}

