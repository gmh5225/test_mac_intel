#include <capstone/capstone.h>
#include <stdbool.h>
#include <limits.h>
#include <stdio.h>

#define GET_SUBTARGETINFO_ENUM
#include "arch/PowerPC/PPCGenSubtargetInfo.inc"
extern bool PPC_getFeatureBits(unsigned mode, unsigned feature);

int main(void)
{
    unsigned char packed = 0;
    unsigned int bit = 0;
    for (unsigned int endian = 0; endian < 2; ++endian) {
        for (unsigned int low = 0; low <= 0xffff; ++low) {
            unsigned int mode = low | (endian ? (unsigned)CS_MODE_BIG_ENDIAN : 0);
            for (unsigned int i = 0; i <= PPC_NumSubtargetFeatures + 1; ++i) {
                const unsigned int feature = i == PPC_NumSubtargetFeatures + 1 ? UINT_MAX : i;
                if (PPC_getFeatureBits(mode, feature))
                    packed |= 1u << bit;
                if (++bit == 8) {
                    if (putchar(packed) == EOF) return 1;
                    bit = 0;
                    packed = 0;
                }
            }
        }
    }
    return bit || fflush(stdout) == EOF;
}
