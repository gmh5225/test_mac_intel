#include <capstone/capstone.h>
#include "arch/X86/X86SimpleOutput.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>
#include <string>
struct X86SseRegisterOutput { X86SimpleOutput output; bool reverse, base_memory; };
#include "arch/X86/X86GenLegacyPackedMemory.inc"

struct Decoder {
    csh handle = 0;
    cs_insn *insn = nullptr;
    explicit Decoder(int syntax) {
        cs_opt_mnem ordinary = {X86_INS_UD2,"ud2"};
        if (cs_open(CS_ARCH_X86,CS_MODE_32,&handle) ||
            cs_option(handle,CS_OPT_SYNTAX,syntax) ||
            cs_option(handle,CS_OPT_DETAIL,CS_OPT_ON) ||
            cs_option(handle,CS_OPT_MNEMONIC,reinterpret_cast<size_t>(&ordinary)) ||
            !(insn=cs_malloc(handle))) std::abort();
    }
    void decode(const uint8_t *code,size_t n) {
        cs_detail *detail=insn->detail;
        std::memset(insn,0,sizeof(*insn));insn->detail=detail;std::memset(detail,0x5a,sizeof(*detail));
        uint64_t addr=0xfffffff9;
        if (!cs_disasm_iter(handle,&code,&n,&addr,insn) || n) std::abort();
    }
    ~Decoder(){cs_free(insn,1);cs_close(&handle);}
};
int main() {
    Decoder intel(CS_OPT_SYNTAX_INTEL),att(CS_OPT_SYNTAX_ATT);
    const uint8_t prefix[]={0x66,0xf2,0xf3};
    for (unsigned bank=0;bank<3;++bank) for (unsigned op=0;op<256;++op) {
        auto row=legacy_packed_plans[bank][op];if (!row) continue;
        bool mnemonic=true,order=true,details=true;std::string old,new_name;unsigned count=0;
        for (unsigned mod=0;mod<3;++mod) for (unsigned mr=0;mr<64;++mr) {
            uint8_t data[10]={prefix[bank],0x0f,uint8_t(op),uint8_t(mod*64+mr)};
            bool sib=(mr&7)==4;
            unsigned width=(mod==2 || (!mod && (mr&7)==5)) ? 4 : mod;
            unsigned n=4;if (sib) data[n++]=0x24;
            for (unsigned i=0;i<width;++i) data[n++]=uint8_t(0x91+i*31);
            intel.decode(data,n);att.decode(data,n);
            auto &i=*intel.insn;auto &a=*att.insn;
            if (i.id!=a.id || i.size!=a.size || a.detail->x86.op_count!=2) return 2;
            old=i.mnemonic;new_name=a.mnemonic;mnemonic&=old==new_name;
            cs_detail expected=*i.detail;
            std::swap(expected.x86.operands[0],expected.x86.operands[1]);
            details&=std::memcmp(&expected,a.detail,sizeof(expected))==0;
            std::string observed=a.op_str;
            unsigned mem=legacy_packed_rows[row].reverse ? 1 : 0;
            if (a.detail->x86.operands[mem].type!=X86_OP_MEM || a.detail->x86.operands[1-mem].type!=X86_OP_REG) return 3;
            std::string reg="%"+std::string(cs_reg_name(att.handle,a.detail->x86.operands[1-mem].reg));
            uint8_t addr[8]={0x8b,data[3]};
            std::memcpy(addr+2,data+4,n-4);att.decode(addr,n-2);
            std::string memory=att.insn->op_str;
            auto sep=memory.rfind(", %");if(sep==std::string::npos)return 4;
            memory.resize(sep);
            order&=observed==(mem ? reg+", "+memory : memory+", "+reg);
            ++count;
        }
        std::printf("%u %u %u %u %d %d %d %s %s\n",bank,op,unsigned(row),count,mnemonic,order,details,old.c_str(),new_name.c_str());
    }
}
