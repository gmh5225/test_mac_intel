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
#include <dlfcn.h>
struct Library {
    decltype(&cs_disasm) array;
    decltype(&cs_option) option;
    decltype(&cs_open) open;
    decltype(&cs_close) close;
    decltype(&cs_errno) error;
    decltype(&cs_free) release;
    explicit Library(const char *path) {
        void *lib=dlopen(path,RTLD_LOCAL|RTLD_NOW);
        if(!lib){std::cerr<<dlerror()<<"\n";std::abort();}
        array=(decltype(array))dlsym(lib,"cs_disasm");
        option=(decltype(option))dlsym(lib,"cs_option");
        open=(decltype(open))dlsym(lib,"cs_open");
        close=(decltype(close))dlsym(lib,"cs_close");
        error=(decltype(error))dlsym(lib,"cs_errno");
        release=(decltype(release))dlsym(lib,"cs_free");
        if(!array||!option||!open||!close||!error||!release)std::abort();
    }
};
struct Hook { Library* api;csh handle; };
static void need(bool ok) { if (!ok) std::abort(); }
static size_t skip(const uint8_t *,size_t n,size_t off,void *h) {
    auto *hook=static_cast<Hook*>(h);need(!hook->api->option(hook->handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT));
    return std::min(n-off,size_t(1));
}
int main(int argc,char **argv) {
    need(argc==7);const unsigned bits=std::stoi(argv[1]),scene=std::stoi(argv[2]);
    std::ifstream f(argv[3],std::ios::binary),rg(argv[4]);need(f.good() && rg.good());std::vector<uint8_t> input(std::istreambuf_iterator<char>(f),{});
    std::array<Library,2> api{Library(argv[5]),Library(argv[6])};std::array<Hook,2> hooks{};
    unsigned long long count=0,diffs=0,shown=0,attempts=0;std::array<csh,2> hs{};std::array<cs_opt_skipdata,2> skips{};
    for (unsigned k=0;k<2;++k){
        need(!api[k].open(CS_ARCH_X86,bits==32?CS_MODE_32:CS_MODE_64,&hs[k]));
        need(!api[k].option(hs[k],CS_OPT_DETAIL,(scene&1)?CS_OPT_ON:CS_OPT_OFF));
        if(scene&2)need(!api[k].option(hs[k],CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT));
        if(scene&4){hooks[k]={&api[k],hs[k]};skips[k]={"data",skip,&hooks[k]};need(!api[k].option(hs[k],CS_OPT_SKIPDATA_SETUP,reinterpret_cast<size_t>(&skips[k])));need(!api[k].option(hs[k],CS_OPT_SKIPDATA,CS_OPT_ON));}
    }
    auto test=[&](const uint8_t*bytes,size_t len,uint64_t addr,size_t limit){
        std::array<cs_insn*,2> results{};std::array<size_t,2> n{};std::array<cs_err,2> err{};++attempts;
        for(size_t k=0;k<2;++k){n[k]=api[k].array(hs[k],bytes,len,addr,limit,&results[k]);err[k]=api[k].error(hs[k]);}
        for(size_t k=1;k<2;++k){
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
        for(size_t k=0;k<2;++k)api[k].release(results[k],n[k]);count+=n[0];return true;
    };
    size_t off,length;uint64_t addr;while(rg>>off>>length>>addr){
        need(off<=input.size()&&length<=input.size()-off);need(test(input.data()+off,length,addr,0));
    }
    need(rg.eof());std::array<uint8_t,100> probe{};probe.fill(0x90);probe[1]=0xff;probe[2]=0xff;
    for(size_t limit:{0,1,31,32,33,83,84,101})need(test(probe.data(),probe.size(),0xfffffff0,limit));
    for(size_t k=0;k<2;++k)api[k].close(&hs[k]);
    std::cout<<attempts<<' '<<count<<' '<<diffs<<'\n';return diffs?2:0;
}
