#include "SStream.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdint.h>
static uint64_t calls;
void __real_SStream_extract_mnem_opstr(const SStream *, char *, size_t, char *, size_t);
void __wrap_SStream_extract_mnem_opstr(const SStream *s, char *m, size_t ml, char *o, size_t ol)
{
    ++calls;
    __real_SStream_extract_mnem_opstr(s,m,ml,o,ol);
}
__attribute__((destructor)) static void finish(void) { fprintf(stderr,"extracts=%" PRIu64,calls); }

