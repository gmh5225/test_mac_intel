#include "arch/RISCV/RISCVInstPrinter.c"

#include "published-registers.h"

int main(void)
{
    uint64_t matches=0;
    cs_struct handle={0};
    cs_struct other={0};
    RISCV_selectRegisterNames(&other);
    MCInst mi={0};
    mi.csh=&handle;
    for (unsigned numeric=0;numeric<2;++numeric) {
        handle.syntax=numeric ? CS_OPT_SYNTAX_NOREGNAME : CS_OPT_SYNTAX_DEFAULT;
        RISCV_selectRegisterNames(&handle);
        if (strcmp(other.reg_name((csh)(uintptr_t)&other,RISCV_X10),"a0") ||
            strcmp(handle.reg_name((csh)(uintptr_t)&handle,RISCV_X10),numeric?"x10":"a0")) return 4;
        const unsigned alt=numeric ? RISCV_NoRegAltName : RISCV_ABIRegAltName;
        for (unsigned reg=1;reg<459;++reg) {
            const char *name=originalRegisterName(reg,alt);
            if (!name || !name[0] || strcmp(name,RISCV_reg_name((csh)(uintptr_t)&handle,reg))) return 2;
            for(unsigned flags=0;flags<16;++flags) for(unsigned n=0;n<SSTREAM_BUF_LEN+3;++n) {
                SStream ref,now;
                memset(&ref,0xa5,sizeof(ref));
                ref.is_closed=(flags&1)!=0;ref.markup_stream=(flags&2)!=0;
                ref.prefixed_by_markup=(flags&4)!=0;ref.unsigned_num=(flags&8)!=0;
                ref.index=n==SSTREAM_BUF_LEN+2?SIZE_MAX:n;
                if(ref.index<SSTREAM_BUF_LEN)ref.buffer[ref.index]='\0';
                now=ref;
                (SStream_concat0)(markup_OS(&ref,Markup_Register),name);
                printRegName(&mi,&now,reg);
                if(memcmp(&ref,&now,sizeof(now))!=0){
                    fprintf(stderr,"reg=%u flags=%u cursor=%u numeric=%u\n",reg,flags,n,numeric);return 3;
                }
                ++matches;
            }
        }
    }
    printf("%llu\n",(unsigned long long)matches);
    return 0;
}
