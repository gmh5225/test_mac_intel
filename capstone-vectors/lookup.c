/* Verify the sizes of the real handle lookup tables before timing. */
#include "cs_priv.h"
#include <stdint.h>
#include <stdio.h>
int main(void)
{
    csh handle;
    if (cs_open(CS_ARCH_X86, CS_MODE_64, &handle) != CS_ERR_OK)
        return 1;
    const cs_struct *h = (const cs_struct *)(uintptr_t)handle;
    if (!h->x86_insn_lut || !h->x86_insn_reg_lut)
        return 2;
    printf("%u\n", h->x86_insn_lut_max + 1);
    cs_close(&handle);
    return 0;
}
