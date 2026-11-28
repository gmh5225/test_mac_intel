#include <capstone/capstone.h>
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <vector>

int main() {
    csh h;
    if(cs_open(CS_ARCH_X86,CS_MODE_32,&h)||cs_option(h,CS_OPT_DETAIL,CS_OPT_ON))return 1;
    cs_detail detail{};cs_insn insn{};insn.id=X86_INS_MOV;insn.detail=&detail;
    cs_x86 &x=detail.x86;uint64_t cases=0;
    for(unsigned r=0;r<=std::size(detail.regs_read);++r)
    for(unsigned w=0;w<=std::size(detail.regs_write);++w)
    for(unsigned shape=0;shape<144;++shape)
    for(unsigned overlap : {0u,1u,2u}) {
        detail.regs_read_count=r;detail.regs_write_count=w;
        for(unsigned i=0;i<r;++i)detail.regs_read[i]=1+((i*5+shape)%13);
        for(unsigned i=0;i<w;++i)detail.regs_write[i]=1+((i*7+shape)%11);
        x.op_count=shape<48 ? shape%9 : 2;
        for(unsigned i=0;i<x.op_count;++i) {
            auto &op=x.operands[i];unsigned encoded=shape-48; auto type=shape<48 ? (shape+i)%3 : (i ? encoded/3 : encoded)%3;
            op.type=type==0?X86_OP_REG:type==1?X86_OP_IMM:X86_OP_MEM;
            op.access=static_cast<cs_ac_type>(shape<48 ? (shape+i)%4 : (i ? encoded/36 : encoded/9)%4);
            if(op.type==X86_OP_REG) op.reg=static_cast<x86_reg>(1+(shape+i)%16);
            if(op.type==X86_OP_MEM){
                op.mem.segment=static_cast<x86_reg>((shape&1)?X86_REG_FS:0);
                op.mem.base=static_cast<x86_reg>(shape%2?0:1+i%9);
                op.mem.index=static_cast<x86_reg>((shape+i)%3?1+i%9:0);
            }
        }
        if (shape>=132) {
            auto &dst=x.operands[0];dst.type=X86_OP_REG;dst.reg=X86_REG_EDX;dst.access=CS_AC_WRITE;
            auto &src=x.operands[1];src.access=CS_AC_READ;
            if ((shape&3)==0) {src.type=X86_OP_REG;src.reg=X86_REG_EAX;}
            else {
                src.type=X86_OP_MEM;src.mem.base=(shape&2)?X86_REG_INVALID:X86_REG_EBX;
                src.mem.index=X86_REG_INVALID;src.mem.segment=X86_REG_INVALID;
            }
        }
        std::array<uint16_t,128> actual,expect;actual.fill(0x5ac3);expect=actual;
        auto shift=overlap==0?64u:overlap==1?0u:2u;
        uint16_t *pr=expect.data(),*pw=expect.data()+shift;
        // Visibility of an earlier read-list write matters to overlapping output views.
        std::copy_n(detail.regs_read,r,pr);std::copy_n(detail.regs_write,w,pw);
        unsigned nr=r,nw=w;
        auto add=[](uint16_t *array,unsigned &n,unsigned reg){if(std::find(array,array+n,reg)==array+n)array[n++]=reg;};
        for(unsigned i=0;i<x.op_count;++i) {
            auto &op=x.operands[i];
            if(op.type==X86_OP_REG){
                if(op.access&CS_AC_READ)add(pr,nr,op.reg);
                if(op.access&CS_AC_WRITE)add(pw,nw,op.reg);
            }
            if(op.type==X86_OP_MEM){
                if(op.mem.segment)pr[nr++]=op.mem.segment;
                if(op.mem.base)add(pr,nr,op.mem.base);
                if(op.mem.index)add(pr,nr,op.mem.index);
            }
        }
        uint8_t nread=0xff,nwrite=0xff;
        if(cs_regs_access(h,&insn,actual.data(),&nread,actual.data()+shift,&nwrite)||nread!=nr||nwrite!=nw||actual!=expect)return 2;
        ++cases;
    }
    cs_close(&h);std::printf("%llu\n",(unsigned long long)cases);
}

