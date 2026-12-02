#include "arch/X86/X86FeatureExtension.h"
#include <inttypes.h>
#include <stdio.h>

static uint64_t feature_calls;
extern __typeof__(X86_printFeatureExtension) __real_X86_printFeatureExtension;
bool __wrap_X86_printFeatureExtension(MCInst *instr, SStream *stream, bool att)
{
    ++feature_calls;
    return __real_X86_printFeatureExtension(instr, stream, att);
}

__attribute__((destructor)) static void report(void)
{
    fprintf(stderr, "feature_printer_calls=%" PRIu64 "\n", feature_calls);
}
