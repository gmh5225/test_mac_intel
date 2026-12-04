#define main compare_tool_main
#include "compare.cpp"
#undef main
#include <cinttypes>
#include <map>

static std::string encoding(const uint8_t *p, unsigned n, bool wide) {
    unsigned i=0;
    while(i<n && (p[i]==0xf0 || p[i]==0xf2 || p[i]==0xf3 || p[i]==0x66 || p[i]==0x67 ||
          p[i]==0x26 || p[i]==0x2e || p[i]==0x36 || p[i]==0x3e || p[i]==0x64 || p[i]==0x65 ||
          (wide && (p[i]&0xf0)==0x40))) ++i;
    char buf[32];
    if(i+2<n && p[i]==0xc5 && (wide || (p[i+1]&0xc0)==0xc0))
        std::snprintf(buf,sizeof(buf),"VEX2.1.%u.%02x",p[i+1]&7,p[i+2]);
    else if(i+3<n && p[i]==0xc4 && (wide || (p[i+1]&0xc0)==0xc0))
        std::snprintf(buf,sizeof(buf),"VEX3.%u.%u.%02x",p[i+1]&31,(p[i+2]&7)|((p[i+2]>>4)&8),p[i+3]);
    else if(i+4<n && p[i]==0x62 && (wide || (p[i+1]&0xc0)==0xc0))
        std::snprintf(buf,sizeof(buf),"EVEX.%u.%02x",p[i+1]&7,p[i+4]);
    else if(i+1<n && p[i]==0x0f)
        std::snprintf(buf,sizeof(buf),"0F.%02x",p[i+1]);
    else std::snprintf(buf,sizeof(buf),"legacy.%02x",i<n?p[i]:p[0]);
    return buf;
}

struct Form { uint64_t n=0, full=0; std::string first_miss; };

int main(int argc, char **argv) {
    if(argc!=10) return 2;
    Api ref(argv[1]), counted(argv[2]);
    if(std::strcmp(argv[7],"private")==0){
        ref.next=ref.sym<decltype(ref.next)>("measure_fixed_iterator");
        counted.next=counted.sym<decltype(counted.next)>("measure_fixed_iterator");
    }else if(std::strcmp(argv[7],"public")==0){
        ref.next=ref.sym<decltype(ref.next)>("cs_disasm_iter");counted.next=counted.sym<decltype(counted.next)>("cs_disasm_iter");
    }else return 2;
    auto entries=counted.sym<uint64_t(*)()>(argv[9]);
    const unsigned bits=unsigned(std::atoi(argv[5])), detail=unsigned(std::atoi(argv[6]));
    Session a(ref,CS_ARCH_X86,bits==16?CS_MODE_16:(bits==32?CS_MODE_32:CS_MODE_64)), b(counted,CS_ARCH_X86,bits==16?CS_MODE_16:(bits==32?CS_MODE_32:CS_MODE_64));
    for(auto *s : {&a, &b})
        s->set(CS_OPT_SYNTAX, std::strcmp(argv[8], "att")==0 ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL);
    a.set(CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF);b.set(CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF);
    std::ifstream input(argv[3],std::ios::binary), idx(argv[4]); std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(input),{}};
    if(bytes.empty() || !idx) return 3;
    std::map<std::string,Form> forms;
    uint64_t ok=0,bad=0,miss=0,rejected_full=0,address;
    size_t offset,length;
    while(idx>>offset>>length>>address) {
        if(!length || offset>bytes.size() || length>bytes.size()-offset) return 4;
        const uint8_t *p=bytes.data()+offset;size_t left=length;
        while(left) {
            const uint8_t *cursors[2]={p,p};size_t sizes[2]={left,left};uint64_t pcs[2]={address,address};cs_insn insns[2];cs_detail extra[2];
            std::memset(insns,0x5a,sizeof(insns));std::memset(extra,0x5a,sizeof(extra));
            for(unsigned k=0;k<2;++k){insns[k].illegal=insns[k].is_alias=insns[k].usesAliasDetails=false;insns[k].detail=detail?extra+k:nullptr;}
            bool good=ref.next(a.h,cursors,sizes,pcs,insns);auto start=entries();
            bool measured=counted.next(b.h,cursors+1,sizes+1,pcs+1,insns+1);auto calls=entries()-start;
            if(good!=measured || calls>1 || sizes[0]!=sizes[1] || cursors[0]!=cursors[1] || pcs[0]!=pcs[1] || ref.error(a.h)!=counted.error(b.h)) return 5;
            for(unsigned k=0;k<2;++k){if(insns[k].detail!=(detail?extra+k:nullptr)) return 6;insns[k].detail=nullptr;}
            if(std::memcmp(insns,insns+1,sizeof(cs_insn)) || std::memcmp(extra,extra+1,sizeof(cs_detail))) return 7;
            if(!good){++bad;rejected_full+=calls;++p;--left;++address;continue;}
            if(!insns[0].size || insns[0].size>left) return 8;
            auto name=std::string(insns[0].mnemonic)+"|"+encoding(p,insns[0].size,bits==64)+"|"+(std::strchr(insns[0].op_str,'[')?"mem":"other");
            if(detail) {
                const cs_x86 &x=extra[0].x86;
                if (x.encoding.modrm_offset) name+="|mod"+std::to_string(unsigned(x.modrm>>6));
                for(unsigned j=0;j<x.op_count;++j) {
                    const cs_x86_op &o=x.operands[j];
                    if(o.type==X86_OP_MEM) {
                        name+=o.mem.index!=X86_REG_INVALID?"/idx":(o.mem.base==X86_REG_RIP || o.mem.base==X86_REG_EIP)?"/ip":o.mem.base!=X86_REG_INVALID?"/base":"/absolute";
                    }else if(o.type==X86_OP_REG) name+="/reg";
                    else if(o.type==X86_OP_IMM) name+="/imm";
                    else name+="/other";
                    name+=std::to_string(unsigned(o.size));
                }
            }
            auto &v=forms[name];++v.n;v.full+=calls;if(calls && v.first_miss.empty()) for(unsigned j=0;j<insns[0].size;++j){char h[3];std::snprintf(h,sizeof(h),"%02x",p[j]);v.first_miss+=h;}
            ++ok;miss+=calls;p=cursors[0];left=sizes[0];address=pcs[0];
        }
    }
    if(!idx.eof() || !ok) return 9;
    std::printf("TOTAL\t%" PRIu64 "\t%" PRIu64 "\t%" PRIu64 "\t%" PRIu64 "\n",ok,bad,miss,rejected_full);
    for(const auto &kv:forms)std::printf("%s\t%" PRIu64 "\t%" PRIu64 "\t%s\n",kv.first.c_str(),kv.second.n,kv.second.full,kv.second.first_miss.empty()?"-":kv.second.first_miss.c_str());
    return 0;
}
