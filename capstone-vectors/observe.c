#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
/* None of the generated operand-group enums reaches 2048. */
static uint64_t counts[11][2048][2];
void observe_group(unsigned slot, int group, int requested)
{
    if(slot>=11 || (unsigned)group>=2048) abort();
    ++counts[slot][group][!!requested];
}
__attribute__((destructor)) static void write_observations(void)
{
    for(unsigned i=0;i<11;++i)
        for(unsigned g=0;g<2048;++g)
            if(counts[i][g][0] || counts[i][g][1])
                fprintf(stderr,"%u %u %" PRIu64 " %" PRIu64 "\n",i,g,counts[i][g][0],counts[i][g][1]);
}
