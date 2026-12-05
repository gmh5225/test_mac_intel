#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int compare(csh h, cs_insn *old, cs_insn *backed, const uint8_t *bytes,
                   size_t length, size_t *valid)
{
    const uint8_t *x=bytes,*y=bytes;
    size_t nx=length,ny=length;
    uint64_t ix=0x1000,iy=ix;
    cs_detail *attached=backed->detail;
    old->alias_id=backed->alias_id=0;
    old->is_alias=backed->is_alias=old->usesAliasDetails=backed->usesAliasDetails=false;
    old->illegal=backed->illegal=false;
    bool b=cs_disasm_iter(h,&y,&ny,&iy,backed);cs_err e=cs_errno(h);
    bool a=cs_disasm_iter(h,&x,&nx,&ix,old);
    if (a!=b || x!=y || nx!=ny || ix!=iy || e!=cs_errno(h) || old->detail ||
        backed->detail!=attached || (a && (old->id!=backed->id || old->alias_id!=backed->alias_id ||
        old->is_alias!=backed->is_alias || old->usesAliasDetails!=backed->usesAliasDetails ||
        old->illegal!=backed->illegal || old->size!=backed->size || old->address!=backed->address ||
        memcmp(old->bytes,backed->bytes,old->size) || strcmp(old->mnemonic,backed->mnemonic) ||
        strcmp(old->op_str,backed->op_str)))) {
        fputs("inconsistent record",stderr);for(size_t i=0;i<length;++i)fprintf(stderr," %02x",bytes[i]);
        fprintf(stderr," (%zu): %d %s %s / %d %s %s\n",length,a,a?old->mnemonic:"",a?old->op_str:"",b,b?backed->mnemonic:"",b?backed->op_str:"");return 0;
    }
    *valid+=a;
    return 1;
}
int main(int argc,char **argv)
{
    if(argc!=3)return 3;
    const char *name=argv[1];bool x86=strncmp(name,"x86",3)==0;
    bool be=strstr(name,"-be")!=NULL;bool compressed=strstr(name,"-noc")==NULL;cs_arch arch=x86?CS_ARCH_X86:CS_ARCH_RISCV;
    unsigned mode=x86?(strstr(name,"64")?CS_MODE_64:CS_MODE_32):
        ((strstr(name,"64")?CS_MODE_RISCV64:CS_MODE_RISCV32)|(compressed?CS_MODE_RISCV_C:0)|(be?CS_MODE_BIG_ENDIAN:0));
    csh h;cs_err open_err=cs_open(arch,(cs_mode)mode,&h);
    if(be){if(open_err==CS_ERR_MODE){puts("unsupported-mode");return 0;}return 11;}
    if(open_err)return 5;
    if(x86){
        cs_err e=cs_option(h,CS_OPT_SYNTAX,strstr(name,"att")?CS_OPT_SYNTAX_ATT:CS_OPT_SYNTAX_INTEL);
        if(e==CS_ERR_DIET || e==CS_ERR_X86_ATT){cs_close(&h);puts("unsupported-syntax");return 0;}
        if(e)return 5;
    }
    cs_insn *old=cs_malloc(h);
    unsigned option=strstr(name,"-real")?CS_OPT_DETAIL_REAL:strstr(name,"-uncomp")?CS_OPT_DETAIL_UNCOMPRESSED_REAL:CS_OPT_ON;
    if(cs_option(h,CS_OPT_DETAIL,option))return 6;
    cs_insn *backed=cs_malloc(h);if(!old||old->detail||!backed||!backed->detail)return 7;
    const uint8_t rvle[]={0x33,0x85,0xc5,0x00},rvbe[]={0x85,0x33,0x00,0xc5},x[]={0x8b,0x43,0x10};
    size_t valid=0,total=0;
    if(!compare(h,old,backed,x86?x:be?rvbe:rvle,x86?sizeof(x):sizeof(rvle),&valid))return 8;
    if(!be && valid!=1)return 8;
    ++total;
    if (!strcmp(argv[2],"domain")) {
        uint32_t state=0x2f613c8d;
        uint8_t data[33]={0};
        for (unsigned n=0;n<65536;++n) {
            for(unsigned j=0;j<sizeof(data);j+=4){
                state=state*1664525u+1013904223u;
                for(unsigned k=0;k<4&&j+k<sizeof(data);++k)data[j+k]=(uint8_t)(state>>(8*k));
            }
            data[0]=(uint8_t)n;data[1]=(uint8_t)(n>>8);
            size_t extent=x86?15:4;
            if(!compare(h,old,backed,data,extent,&valid) || !compare(h,old,backed,data,n%(extent+1),&valid))return 9;
            total+=2;
        }
    }
    cs_free(old,1);cs_free(backed,1);cs_close(&h);
    printf("%zu %zu\n",total,valid);return 0;
}
