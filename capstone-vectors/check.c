#include "MCInst.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    const size_t bytes = sizeof(MCInst) + 256;
    unsigned char *original = NULL, *observed = NULL;
    if (posix_memalign((void **)&original, 128, bytes) || posix_memalign((void **)&observed, 128, bytes)) return 2;
    size_t checked = 0;
    for (unsigned poison = 0; poison < 256; ++poison) {
        for (size_t pos = 0; pos < 128; pos += _Alignof(MCInst)) {
            for (unsigned arch = 0; arch <= CS_ARCH_MAX; ++arch) {
                memset(original, poison, bytes);
                memcpy(observed, original, bytes);
                MCInst *expect = (MCInst *)(void *)(original + 128 + pos);
                MCInst *actual = (MCInst *)(void *)(observed + 128 + pos);
                memset(expect, 0, sizeof *expect);
                memset(expect->tied_op_idx, -1, sizeof expect->tied_op_idx);
                if (arch == CS_ARCH_SYSTEMZ) expect->MAI.assemblerDialect = SYSTEMZASMDIALECT_AD_HLASM;
                MCInst_Init(actual, (cs_arch)arch);
                if (memcmp(original, observed, bytes) != 0) {
                    fprintf(stderr, "mode %u address modulo 128 %zu poison %u\n", arch, pos, poison);
                    return 1;
                }
                ++checked;
            }
        }
    }
    printf("%zu %zu %zu\n", checked, sizeof(MCInst), _Alignof(MCInst));
    free(original);
    free(observed);
    return 0;
}
