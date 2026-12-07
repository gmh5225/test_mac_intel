#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Mapping.h"
#include "arch/RISCV/RISCVMapping.h"

static unsigned long calls[64];
static unsigned long access_overrides;
extern void __real_RISCV_add_cs_detail_0(MCInst *,riscv_op_group,unsigned);
void __wrap_RISCV_add_cs_detail_0(MCInst *mi,riscv_op_group group,unsigned number)
{
    if (detail_is_set(mi)) {
        if ((unsigned)group >= sizeof(calls)/sizeof(calls[0])) abort();
        ++calls[group];
        access_overrides+=mi->tied_op_idx_size!=0;
    }
    __real_RISCV_add_cs_detail_0(mi,group,number);
}


int main(int argc, char **argv)
{
    if (argc!=5) return 2;
    FILE *input=fopen(argv[1],"rb");
    if (!input || fseek(input,0,SEEK_END)) return 2;
    const long extent=ftell(input);
    if (extent<=0 || fseek(input,0,SEEK_SET)) return 2;
    uint8_t *bytes=malloc((size_t)extent);
    if (!bytes || fread(bytes,1,(size_t)extent,input)!=(size_t)extent || fclose(input))
        return 2;

    const char *kind=argv[3];
    const cs_arch arch=!strcmp(kind,"riscv64") ? CS_ARCH_RISCV :
                       !strcmp(kind,"arm64") ? CS_ARCH_AARCH64 : CS_ARCH_ARM;
    cs_mode mode=arch==CS_ARCH_RISCV ? CS_MODE_RISCV64 | CS_MODE_RISCV_C : CS_MODE_LITTLE_ENDIAN;
    if (arch==CS_ARCH_ARM && !strcmp(kind,"thumb")) mode=CS_MODE_THUMB;
    const bool detail=argv[4][0]=='1';
    csh handle;
    if (cs_open(arch,mode,&handle) ||
        cs_option(handle,CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF) ||
        cs_option(handle,CS_OPT_SKIPDATA,CS_OPT_ON))
        return 2;
    cs_insn *record=cs_malloc(handle);
    if (!record) return 2;

    const uint64_t origin=strtoull(argv[2],NULL,10);
    uint64_t count=0, checksum=0, data=0;
    for (unsigned replica=0; replica<3; ++replica) {
        uint64_t address=origin;
        const uint8_t *code=bytes;
        size_t left=(size_t)extent;
        while (left && cs_disasm_iter(handle,&code,&left,&address,record)) {
            ++count;
            data+=record->id==0;
            checksum=checksum*31+record->id+record->size+(unsigned char)record->mnemonic[0];
            if (detail && record->id) {
                const cs_detail *d=record->detail;
                checksum=checksum*17+d->regs_read_count+d->regs_write_count+d->groups_count;
                checksum+=arch==CS_ARCH_RISCV ? d->riscv.op_count :
                          arch==CS_ARCH_AARCH64 ? d->aarch64.op_count : d->arm.op_count;
            }
        }
        if (left) return 3;
    }
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",count,checksum,data);
    printf("%u %lu\n",RISCV_OP_GROUP_Operand,access_overrides);
    for (unsigned k=0;k<sizeof(calls)/sizeof(calls[0]);++k)
        if (calls[k]) printf("%u %lu\n",k,calls[k]);
    cs_free(record,1);
    cs_close(&handle);
    free(bytes);
    return count ? 0 : 3;
}
