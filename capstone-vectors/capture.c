#include "trace.h"
#include <stdio.h>
#include <stdlib.h>
static FILE *output;
void observe_scalar_detail(const struct X86SimpleOutput *row, uint8_t opcode,
                           uint8_t rex, uint8_t modrm, uint16_t first, uint16_t second)
{
    if (!output) {
        output=fopen(getenv("SCALAR_DETAIL_TRACE"),"wb");
        if (!output) abort();
    }
    struct ScalarDetailInput sample={0};
    sample.row=*row;
    sample.opcode=opcode; sample.rex=rex; sample.modrm=modrm;
    sample.first=first; sample.second=second;
    if (fwrite(&sample,sizeof(sample),1,output)!=1) abort();
}
__attribute__((destructor)) static void finish(void)
{
    if (output && fclose(output)) abort();
}

