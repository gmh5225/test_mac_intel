#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <valgrind/callgrind.h>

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
    static const struct {
        const char *kind;
        cs_arch arch;
        cs_mode mode;
    } architectures[] = {
        {"arm", CS_ARCH_ARM, CS_MODE_ARM},
        {"thumb", CS_ARCH_ARM, CS_MODE_THUMB},
        {"arm64", CS_ARCH_AARCH64, CS_MODE_LITTLE_ENDIAN},
        {"riscv64", CS_ARCH_RISCV, CS_MODE_RISCV64 | CS_MODE_RISCV_C},
        {"mips64el", CS_ARCH_MIPS, CS_MODE_MIPS64},
        {"ppc64el", CS_ARCH_PPC, CS_MODE_64},
    };
    size_t index = 0;
    const size_t architecture_count = sizeof(architectures) / sizeof(architectures[0]);
    while (index < architecture_count && strcmp(kind, architectures[index].kind))
        ++index;
    if (index == architecture_count)
        return 2;
    const cs_arch arch = architectures[index].arch;
    const cs_mode mode = architectures[index].mode;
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
    CALLGRIND_START_INSTRUMENTATION;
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
                switch (arch) {
                case CS_ARCH_ARM: checksum += d->arm.op_count; break;
                case CS_ARCH_AARCH64: checksum += d->aarch64.op_count; break;
                case CS_ARCH_RISCV: checksum += d->riscv.op_count; break;
                case CS_ARCH_MIPS: checksum += d->mips.op_count; break;
                case CS_ARCH_PPC: checksum += d->ppc.op_count; break;
                default: return 2;
                }
            }
        }
        if (left) return 3;
    }
    CALLGRIND_STOP_INSTRUMENTATION;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",count,checksum,data);
    cs_free(record,1);
    cs_close(&handle);
    free(bytes);
    return count ? 0 : 3;
}
