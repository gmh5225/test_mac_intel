#include <inttypes.h>
#include <stdio.h>
#include "arch/RISCV/RISCVLinkage.h"

static uint64_t printed;
static uint64_t queried;

void __real_RISCV_LLVM_printInstruction(MCInst *, SStream *, void *);
void __wrap_RISCV_LLVM_printInstruction(MCInst *mi, SStream *out, void *info)
{
    ++printed;
    __real_RISCV_LLVM_printInstruction(mi, out, info);
}

const char *__real_RISCV_reg_name(csh, unsigned);
const char *__wrap_RISCV_reg_name(csh handle, unsigned reg)
{
    ++queried;
    return __real_RISCV_reg_name(handle, reg);
}

__attribute__((destructor)) static void report(void)
{
    fprintf(stderr, "visits %" PRIu64 " %" PRIu64 "\n", printed, queried);
}
