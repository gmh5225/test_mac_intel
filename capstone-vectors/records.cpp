#include <capstone/capstone.h>
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <iterator>
#include <vector>
extern "C" size_t CAPSTONE_API study_checked(csh,const uint8_t*,size_t,uint64_t,size_t,cs_insn**);
extern "C" size_t CAPSTONE_API study_closed(csh,const uint8_t*,size_t,uint64_t,size_t,cs_insn**);
extern "C" bool study_array_eligible(csh);
static void need(bool ok) { if (!ok) std::abort(); }
static size_t skip(const uint8_t *,size_t n,size_t off,void *h) {
    need(!cs_option(*static_cast<csh*>(h),CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT));
    return std::min(n-off,size_t(1));
}
int main(int argc,char **argv) {
    need(argc==5);const unsigned bits=std::stoi(argv[1]),scene=std::stoi(argv[2]);
    std::ifstream f(argv[3],std::ios::binary),rg(argv[4]);need(f.good() && rg.good());std::vector<uint8_t> input(std::istreambuf_iterator<char>(f),{});
    using Fn=decltype(&cs_disasm);const std::array<Fn,3> functions{cs_disasm,study_checked,study_closed};
    unsigned long long count=0,diffs=0,shown=0,attempts=0;std::array<csh,3> hs{};std::array<cs_opt_skipdata,3> skips{};
    for (unsigned k=0;k<3;++k){
        need(!cs_open(CS_ARCH_X86,bits==32?CS_MODE_32:CS_MODE_64,&hs[k]));
        need(!cs_option(hs[k],CS_OPT_DETAIL,(scene&1)?CS_OPT_ON:CS_OPT_OFF));
        if(scene&2)need(!cs_option(hs[k],CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT));
        if(scene&4){skips[k]={"data",skip,&hs[k]};need(!cs_option(hs[k],CS_OPT_SKIPDATA_SETUP,reinterpret_cast<size_t>(&skips[k])));need(!cs_option(hs[k],CS_OPT_SKIPDATA,CS_OPT_ON));}
    }
    for(auto h:hs) need(study_array_eligible(h)==(scene<2));
    auto test=[&](const uint8_t*bytes,size_t len,uint64_t addr,size_t limit){
        std::array<cs_insn*,3> results{};std::array<size_t,3> n{};std::array<cs_err,3> err{};++attempts;
        for(size_t k=0;k<3;++k){n[k]=functions[k](hs[k],bytes,len,addr,limit,&results[k]);err[k]=cs_errno(hs[k]);}
        for(size_t k=1;k<3;++k){
            if(n[0]!=n[k] || err[0]!=err[k]){std::cerr<<"length/error "<<std::hex<<addr<<" "<<n[0]<<" "<<n[k]<<"\n";return false;}
            for(size_t i=0;i<n[0];++i){
                const auto &a=results[0][i],&b=results[k][i];need(bool(a.detail)==bool(b.detail));
                const auto*ap=reinterpret_cast<const unsigned char*>(&a);const auto*bp=reinterpret_cast<const unsigned char*>(&b);
                const unsigned char *at=std::mismatch(ap,ap+offsetof(cs_insn,detail),bp).first;
                size_t rec=at-ap;
                size_t detailIndex=sizeof(cs_detail);
                if(a.detail){const auto *ad=reinterpret_cast<const unsigned char*>(a.detail),*bd=reinterpret_cast<const unsigned char*>(b.detail);detailIndex=std::mismatch(ad,ad+sizeof(cs_detail),bd).first-ad;}
                if(rec!=offsetof(cs_insn,detail)||detailIndex!=sizeof(cs_detail)){
                    if(shown++<14){std::cerr<<std::hex<<a.address<<' '<<a.mnemonic<<' '<<a.op_str<<" vs "<<b.mnemonic<<' '<<b.op_str<<std::dec<<" field "<<rec<<'/'<<offsetof(cs_insn,detail)<<" detail "<<detailIndex<<'/'<<sizeof(cs_detail)<<" values "<<(rec<offsetof(cs_insn,detail)?unsigned(ap[rec]):0)<<'/'<<(rec<offsetof(cs_insn,detail)?unsigned(bp[rec]):0)<<" variant "<<k<<"\n";}
                    ++diffs;
                }
            }
        }
        for(size_t k=0;k<3;++k)cs_free(results[k],n[k]);count+=n[0];return true;
    };
    size_t off,length;uint64_t addr;while(rg>>off>>length>>addr){
        need(off<=input.size()&&length<=input.size()-off);need(test(input.data()+off,length,addr,0));
    }
    need(rg.eof());std::array<uint8_t,100> probe{};probe.fill(0x90);probe[1]=0xff;probe[2]=0xff;
    for(size_t limit:{0,1,31,32,33,83,84,101})need(test(probe.data(),probe.size(),0xfffffff0,limit));
    for(auto &h:hs)cs_close(&h);
    std::cout<<attempts<<' '<<count<<' '<<diffs<<'\n';return diffs?2:0;
}
