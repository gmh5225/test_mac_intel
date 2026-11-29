#include <capstone/capstone.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <vector>

extern "C" { unsigned long long observed_x86_full; }
struct Row {
    uint64_t seen = 0, full = 0;
    std::string example;
};

int main(int argc,char **argv)
{
    if (argc != 5) return 2;
    std::ifstream in(argv[1],std::ios::binary), ranges(argv[2]);
    std::vector<uint8_t> data{std::istreambuf_iterator<char>(in),{}};
    csh h;
    if (!ranges || cs_open(CS_ARCH_X86,std::atoi(argv[3]) == 64 ? CS_MODE_64 : CS_MODE_32,&h)) return 3;
    const bool detail = std::atoi(argv[4]) != 0;
    if (cs_option(h,CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF)) return 4;
    cs_insn *s=cs_malloc(h);
    if (!s) return 5;
    size_t off,len;uint64_t addr,accepted=0,invalid=0,hash=1469598103934665603ULL;
    std::map<std::string,Row> rows;
    auto mix=[&](uint64_t v){hash=(hash^v)*1099511628211ULL;};
    while(ranges>>off>>len>>addr) {
        if (off > data.size() || len > data.size()-off) return 6;
        const uint8_t *p=data.data()+off;
        while(len) {
            const uint8_t *at=p;const uint64_t start=addr, before=observed_x86_full;
            if (!cs_disasm_iter(h,&p,&len,&addr,s)) {++invalid;++p;--len;++addr;continue;}
            ++accepted;mix(start);mix(s->id);mix(s->size);
            for(const char *v=s->mnemonic;*v;++v)mix(uint8_t(*v));
            for(const char *v=s->op_str;*v;++v)mix(uint8_t(*v));
            if(detail) {
                cs_regs rr,ww;uint8_t nr,nw;
                if(cs_regs_access(h,s,rr,&nr,ww,&nw))return 7;
                mix(nr);mix(nw);
                for(unsigned i=0;i<nr;i++)mix(rr[i]);
                for(unsigned i=0;i<nw;i++)mix(ww[i]);
            }
            std::string key=s->mnemonic;
            if((at[0]==0xc4 && s->size>=5)||(at[0]==0xc5 && s->size>=4)) {
                const unsigned n=at[0]==0xc4?3:2;
                key+=n==3?"/vex3":"/vex2";
                key+=at[n+1]>=0xc0?"/reg":"/mem";
            } else key+="/other";
            auto &row=rows[key];++row.seen;
            if(observed_x86_full-before>1)return 8;
            if(observed_x86_full!=before) {
                ++row.full;
                if(row.example.empty())for(unsigned i=0;i<s->size;i++){
                    char hex[3];std::snprintf(hex,sizeof(hex),"%02x",at[i]);row.example+=hex;
                }
            }
        }
    }
    std::printf("%llu %llu %llu\n",(unsigned long long)accepted,(unsigned long long)invalid,(unsigned long long)hash);
    for(auto &[k,v]:rows)std::printf("%s\t%llu\t%llu\t%s\n",k.c_str(),(unsigned long long)v.seen,(unsigned long long)v.full,v.example.c_str());
    cs_free(s,1);cs_close(&h);
}
