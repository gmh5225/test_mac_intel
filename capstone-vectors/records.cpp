#include <capstone/capstone.h>
#include "arch/X86/X86ScanAdapter.h"
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>

static uint64_t fold(uint64_t h, const void *ptr, size_t bytes)
{
    auto p = static_cast<const uint8_t *>(ptr);
    for (size_t i=0; i<bytes; ++i) h=(h ^ p[i]) * UINT64_C(1099511628211);
    return h;
}

int main(int argc, char **argv)
{
    if (argc != 3) return 1;
    const bool bulk=std::strcmp(argv[1],"bulk")==0, normalize=std::strcmp(argv[2],"effective")==0;
    csh handles[3]; cs_insn *insns[3];
    for (unsigned i=0; i<3; ++i) {
        if (cs_open(CS_ARCH_X86,static_cast<cs_mode>(CS_MODE_16<<i),handles+i) || cs_option(handles[i],CS_OPT_DETAIL,CS_OPT_ON)) return 2;
        insns[i]=cs_malloc(handles[i]); if (!insns[i]) return 2;
    }
    unsigned bits; int index; char hex[64];
    while (std::scanf("%u %d %63s",&bits,&index,hex)==3) {
        const size_t n=std::strlen(hex)/2; if (!n || n>15) return 2;
        uint8_t bytes[16]; for (size_t i=0;i<n;++i){const char pair[]={hex[i*2],hex[i*2+1],0};bytes[i]=uint8_t(std::strtoul(pair,nullptr,16));}
        const uint8_t orig=bytes[n-1]; if (normalize && index>=0 && bits!=64) bytes[n-1]&=127;
        unsigned mode=bits==16?0:bits==32?1:2; csh h=handles[mode];
        cs_insn *p=insns[mode]; cs_detail *storage=p->detail; std::memset(p,0,sizeof(*p)); p->detail=storage; std::memset(storage,0,sizeof(*storage));
        size_t left=n; const uint8_t *cursor=bytes; uint64_t ip=0x1000;
        const bool native=std::strcmp(argv[1],"native")==0;
        auto reader = !native ? cs_disasm_iter : bits==32 ? X86_disasmIter32 : bits==64 ? X86_disasmIterText : X86_disasmIter;
        bool valid=bulk?cs_disasm(h,bytes,n,ip,1,&p)!=0:reader(h,&cursor,&left,&ip,p);
        if(!valid){std::puts("-");continue;}
        if (!p->size || p->size>n || std::memcmp(bytes,p->bytes,p->size)) return 3;
        if (!bulk && (left!=n-p->size||cursor!=bytes+p->size||ip!=0x1000+p->size)) return 3;
        // The architecture defines one destination and three read sources for both
        // vector widths, with the low-nibble immediate outside register access.
        if (normalize && index>=0 &&
            (!std::strcmp(p->mnemonic,"vpermil2pd") || !std::strcmp(p->mnemonic,"vpermil2ps"))) {
            p->id=!std::strcmp(p->mnemonic,"vpermil2pd") ? X86_INS_VPERMIL2PD : X86_INS_VPERMIL2PS;
            auto &d=*p->detail;
            d.groups[0]=X86_GRP_XOP; d.groups_count=1;
            if (d.x86.op_count!=5) return 4;
            for(unsigned j=0;j<4;++j) d.x86.operands[j].access=j==0 ? CS_AC_WRITE : CS_AC_READ;
        }
        uint64_t hash=UINT64_C(14695981039346656037);
        hash=fold(hash,&p->id,sizeof(p->id)); hash=fold(hash,&p->address,sizeof(p->address));hash=fold(hash,&p->size,sizeof(p->size));
        if (p->size==n) p->bytes[n-1]=orig;
        hash=fold(hash,p->bytes,p->size);hash=fold(hash,p->mnemonic,std::strlen(p->mnemonic)+1);hash=fold(hash,p->op_str,std::strlen(p->op_str)+1);
        hash=fold(hash,&p->alias_id,sizeof(p->alias_id));hash=fold(hash,&p->is_alias,sizeof(p->is_alias));hash=fold(hash,&p->usesAliasDetails,sizeof(p->usesAliasDetails));hash=fold(hash,&p->illegal,sizeof(p->illegal));
        auto &d=*p->detail;hash=fold(hash,&d,offsetof(cs_detail,x86)+sizeof(cs_x86));
        auto &x=d.x86;const char *reg="-";
        if (index>=0 && unsigned(index)<x.op_count && x.operands[index].type==X86_OP_REG) reg=cs_reg_name(h,x.operands[index].reg);
        std::printf("%u %s %s %016llx\n",p->size,cs_insn_name(h,p->id),reg,static_cast<unsigned long long>(hash));
        if(bulk)cs_free(p,1);
    }
    for(unsigned i=0;i!=3;++i){cs_free(insns[i],1);cs_close(handles+i);}
}
