#include "arch/X86/X86ScanAdapter.h"
#include <capstone/capstone.h>
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <string>
#include <vector>
extern "C" { uint64_t count_secondary=0, count_full=0; }
static void require(bool b){ if(!b) std::abort(); }
static void mix(uint64_t &hash,const void* data,size_t len){
    auto p=static_cast<const unsigned char *>(data);for(size_t i=0;i<len;++i)hash=(hash^p[i])*1099511628211ULL;
}
int main(int argc,char **argv){
    require(argc==7);int bits=std::stoi(argv[1]),detail=std::stoi(argv[2]);size_t window=std::stoul(argv[3]);
    std::ifstream input(argv[4],std::ios::binary),spans(argv[5]);std::ofstream families(argv[6]);require(input.good()&&spans.good()&&families.good()&&window);
    std::vector<uint8_t> bytes(std::istreambuf_iterator<char>(input),{});std::map<std::string,size_t> names;
    csh h;require(!cs_open(CS_ARCH_X86,bits==64?CS_MODE_64:CS_MODE_32,&h) && !cs_option(h,CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF));
    cs_insn *out=cs_malloc(h);require(out);auto *d=out->detail;size_t off,len;uint64_t addr;
    while(spans>>off>>len>>addr){
        require(len && off<=bytes.size()&&len<=bytes.size()-off);
        const uint8_t *p=bytes.data()+off;size_t left=len;uint64_t ip=addr;
        while(left){
            uint64_t hash=14695981039346656037ULL,begin=ip;size_t start=p-bytes.data(),n=0,full=0,secondary=0,invalid=0;
            while(left && n<window){
                ++n;uint64_t a=count_secondary,b=count_full;
                std::memset(out,0,sizeof(*out));out->detail=d;if(d)std::memset(d,0,sizeof(*d));
                auto ok=X86_disasmIterText(h,&p,&left,&ip,out);require(count_full-b<=1 && count_secondary-a<=1);
                full+=count_full-b;secondary+=count_secondary-a;mix(hash,&ok,sizeof(ok));
                if(!ok){++p;--left;++ip;++invalid;continue;}
                mix(hash,out,offsetof(cs_insn,detail));if(d)mix(hash,d,sizeof(*d));
                if(d && count_full!=b){
                    const auto &x=d->x86;const char *mem=!x.encoding.modrm_offset?"implicit":x.modrm>=0xc0?"reg":(x.modrm&7)==4?"sib":(x.modrm&0xc7)==5?(x.addr_size==8?"rip":"absolute"):"base";
                    const auto lead=out->bytes[0];const char *prefix=lead==0x62?"62":lead==0xc4?"C4":lead==0xc5?"C5":"other";
                    ++names[std::string(out->mnemonic)+"/"+prefix+"/"+mem];
                }
            }
            std::cout<<start<<' '<<(p-bytes.data())-start<<' '<<begin<<' '<<n<<' '<<full<<' '<<secondary<<' '<<invalid<<' '<<hash<<'\n';
        }
    }
    require(spans.eof());for(const auto &x:names)families<<x.second<<'\t'<<x.first<<'\n';
    cs_free(out,1);cs_close(&h);
}

