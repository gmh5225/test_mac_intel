#include <map>
#include <string>
#include <capstone/capstone.h>
#include "arch/X86/X86ScanAdapter.h"
#include <array>
#include <cinttypes>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <vector>

extern "C" { uint64_t path_counts[8]{}; }
struct Family { uint64_t count = 0; std::string example; };
static std::map<std::string, Family> families;
static void record_family(const cs_insn &record, bool general) {
    const uint8_t *code = record.bytes;
    unsigned lead = code[0], map = 0, pp = 0, w = 0, ll = 0, opcode = 0;
    const unsigned length = record.size;
    if (lead == 0xc5 && length >= 3) {
        map = 1; pp = code[1] & 3; ll = (code[1] >> 2) & 1; opcode = code[2];
    } else if (lead == 0xc4 && length >= 4) {
        map = code[1] & 31; pp = code[2] & 3; ll = (code[2] >> 2) & 1; w = code[2] >> 7; opcode = code[3];
    } else if (lead == 0x62 && length >= 5) {
        map = code[1] & 7; pp = code[2] & 3; w = code[2] >> 7; ll = (code[3] >> 5) & 3; opcode = code[4];
    }
    char shape[192];
    const auto &x = record.detail->x86;
    const char *address = !x.encoding.modrm_offset ? "implicit" : x.modrm >= 0xc0 ? "reg" :
            (x.modrm & 7) == 4 ? "sib" : (x.modrm & 0xc7) == 5 ? (x.addr_size == 8 ? "rip" : "absolute") : "base";
    // For legacy encodings the public opcode array and REX.W distinguish forms.
    if (!map) { opcode = x.opcode[0] | unsigned(x.opcode[1]) << 8 | unsigned(x.opcode[2]) << 16; w = (x.rex >> 3) & 1; }
    std::snprintf(shape,sizeof(shape),"%u/%s/%02x/m%u/p%u/w%u/l%u/op%x/%s/d%ui%u",unsigned(general),
        record.mnemonic,lead,map,pp,w,ll,opcode,address,x.encoding.disp_size,x.encoding.imm_size);
    auto &item = families[shape];
    if (!item.count++) {
        char bytes[2*sizeof(record.bytes)+1] = {};
        for (unsigned i=0;i<length;++i) std::snprintf(bytes+2*i,3,"%02x",code[i]);
        item.example=bytes;
    }
}
static uint64_t mix(uint64_t x, const void *data, size_t size) {
    auto p=static_cast<const uint8_t*>(data);
    for (size_t i=0;i<size;++i) x=(x^p[i])*UINT64_C(1099511628211);
    return x;
}
int main(int argc,char **argv) {
    if(argc!=5) return 1;
    int bits=std::atoi(argv[1]),mode=std::atoi(argv[4]);
    std::ifstream file(argv[2],std::ios::binary),spans(argv[3]);
    if(!file||!spans) return 2;
    std::vector<uint8_t> data{std::istreambuf_iterator<char>(file),{}};
    csh h[2];cs_insn *rec[2];cs_detail *det[2];
    for(unsigned i=0;i<2;++i){
        if(cs_open(CS_ARCH_X86,bits==32?CS_MODE_32:CS_MODE_64,h+i)||cs_option(h[i],CS_OPT_DETAIL,mode==2?CS_OPT_ON:CS_OPT_OFF))return 3;
        rec[i]=cs_malloc(h[i]);if(!rec[i])return 4;det[i]=rec[i]->detail;
    }
    uint64_t sums[2][8]{},groups[3][3]{},hash[2]{},disagree[3]{},seen=0,accepted=0,off,len,addr;
    while(spans>>off>>len>>addr){
        if(off>data.size()||len>data.size()-off)return 5;
        size_t left[2]={size_t(len),size_t(len)};uint64_t ip[2]={addr,addr};const uint8_t *p[2]={data.data()+off,data.data()+off};
        while(left[0]){
            bool ok[2];unsigned which[2];++seen;
            for(unsigned i=0;i<2;++i){
                auto x=rec[i];std::memset(x,0,sizeof(*x));x->detail=det[i];if(det[i])std::memset(det[i],0,sizeof(*det[i]));
                std::memset(path_counts,0,sizeof(path_counts));
                ok[i]=i?X86_disasmIterText(h[i],&p[i],&left[i],&ip[i],x):cs_disasm_iter(h[i],&p[i],&left[i],&ip[i],x);
                if(path_counts[1]>1)return 6;
                if (i && ok[i] && det[i]) record_family(*x, path_counts[1]!=0);
                which[i]=ok[i]?1+(path_counts[1]!=0):0;
                for(unsigned k=0;k<8;++k)sums[i][k]+=path_counts[k];
                if(ok[i]){
                    hash[i]=mix(hash[i],&x->id,sizeof(x->id));hash[i]=mix(hash[i],&x->address,sizeof(x->address));hash[i]=mix(hash[i],&x->size,sizeof(x->size));hash[i]=mix(hash[i],x->bytes,x->size);
                    hash[i]=mix(hash[i],x->mnemonic,std::strlen(x->mnemonic)+1);hash[i]=mix(hash[i],x->op_str,std::strlen(x->op_str)+1);
                    if(det[i]) hash[i]=mix(hash[i],det[i],sizeof(*det[i]));
                }else{++p[i];--left[i];++ip[i];}
            }
            if(ok[0]!=ok[1]||left[0]!=left[1]||ip[0]!=ip[1]||p[0]!=p[1])return 7;
            ++groups[which[0]][which[1]];if(!ok[0])continue;++accepted;
            auto a=rec[0],b=rec[1];disagree[0]+=(a->id!=b->id||a->size!=b->size||a->address!=b->address||std::memcmp(a->bytes,b->bytes,a->size)!=0);
            disagree[1]+=(std::strcmp(a->mnemonic,b->mnemonic)||std::strcmp(a->op_str,b->op_str));
            if(det[0])disagree[2]+=std::memcmp(det[0],det[1],sizeof(*det[0]))!=0;
        }
    }
    if(!spans.eof())return 8;
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64,seen,accepted,hash[0],hash[1]);
    for(auto n:disagree)std::printf(" %" PRIu64,n);
    for(auto &row:sums)for(auto v:row)std::printf(" %" PRIu64,v);
    for(auto &row:groups)for(auto v:row)std::printf(" %" PRIu64,v);
    std::puts("");
    for(auto &kv:families)std::printf("%s\t%" PRIu64 "\t%s\n",kv.first.c_str(),kv.second.count,kv.second.example.c_str());
    for(unsigned i=0;i<2;++i){cs_free(rec[i],1);cs_close(h+i);}return 0;
}
