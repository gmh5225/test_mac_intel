#include <capstone/capstone.h>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>

struct Observation {
    unsigned long count = 0;
    std::string bytes, mnemonic, operands;
};
struct Forms {
    std::map<std::string, Observation> rows;
    ~Forms() {
        for (const auto &[key, row] : rows)
            std::fprintf(stderr, "FORM\t%lu\t%s\t%s\t%s\t%s\n", row.count,
                key.c_str(), row.bytes.c_str(), row.mnemonic.c_str(), row.operands.c_str());
    }
};
extern "C" void observe_full_record(const uint8_t *code, size_t available,
                                     const cs_insn *insn, bool decoded, uint16_t length)
{
    static Forms forms;
    if (!available || (decoded && (!length || length > 15 || length > available))) std::abort();
    std::string key("invalid/"); key += std::to_string(code[0]);
    if (decoded && insn->detail) {
        const auto &x = insn->detail->x86;
        unsigned family=0, map=0, opcode=0, flags=0;
        if (code[0]==0xc5 && insn->id!=X86_INS_LDS && length>=3) {
            family=2;map=1;opcode=code[2];flags=code[1]&7;
        } else if (code[0]==0xc4 && insn->id!=X86_INS_LES && length>=4) {
            family=3;map=code[1]&31;opcode=code[3];flags=(code[2]&7)|((code[2]>>4)&8);
        } else if (code[0]==0x62 && insn->id!=X86_INS_BOUND && length>=5) {
            family=4;map=code[1]&7;opcode=code[4];flags=(code[2]&3)|((code[2]>>4)&8)|(code[3]&0xf0);
        } else {
            opcode=x.opcode[0];map=(unsigned(x.opcode[1])<<8)|x.opcode[2];
        }
        const unsigned mod=x.encoding.modrm_offset ? x.modrm>>6 : 4;
        const bool sib=x.encoding.modrm_offset && mod!=3 && x.addr_size!=2 && (x.modrm&7)==4;
        char buf[240];
        std::snprintf(buf,sizeof(buf),"%u/%u/%u/%u/%u/%u/%u/%u/%u/%u/%u/%u",
            insn->id,family,map,opcode,flags,mod,sib, sib?x.sib:0,x.encoding.disp_size,x.encoding.imm_size,x.addr_size,x.op_count);
        key=buf;
        for (unsigned i=0;i<x.op_count;++i) {
            key+='/';key+=std::to_string(x.operands[i].type);key+='.';key+=std::to_string(x.operands[i].size);
        }
    } else if (decoded) {
        key="without-detail/"+std::to_string(insn->id);
    }
    auto &row=forms.rows[key]; ++row.count;
    if (row.count==1) {
        static const char digits[]="0123456789abcdef";
        const size_t n=decoded?length:(available<15?available:15);
        for (size_t i=0;i<n;++i) {row.bytes+=digits[code[i]>>4];row.bytes+=digits[code[i]&15];}
        if (decoded) {row.mnemonic=insn->mnemonic;row.operands=insn->op_str;}
    }
}

