#include "cs_priv.h"
#include "SStream.h"
#include "arch/X86/X86InstPrinterCommon.h"
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

static unsigned calls,behavior,seen;
static const char *received;
static int callback(char *dst,size_t len,const char *fmt,va_list args)
{
    va_list copy;
    va_copy(copy,args);
    received=fmt;
    seen=va_arg(copy,unsigned);
    va_end(copy);
    ++calls;
    if(behavior==2) {
        if(len) dst[0]='?';
        return -1;
    }
    return vsnprintf(dst,len,fmt,args);
}
int main(void)
{
    uint64_t tests=0;
    for(behavior=0;behavior<=2;++behavior) {
        cs_vsnprintf=behavior ? callback : cs_default_vsnprintf;
        for(size_t index=0;index<=SSTREAM_BUF_LEN+1;++index)
            for(unsigned flags=0;flags<8;++flags)
                for(unsigned v=0;v<=255;++v) {
                    const char *fmt=v>9 ? "$0x%x" : "$%" PRIu8;
                    SStream expected,actual;
                    memset(&expected,0,sizeof(expected));
                    memset(expected.buffer,'.',sizeof(expected.buffer));
                    if(index<SSTREAM_BUF_LEN) expected.buffer[index]=0;
                    expected.index=index;
                    expected.is_closed=(flags&1)!=0;
                    expected.markup_stream=(flags&2)!=0;
                    expected.prefixed_by_markup=(flags&4)!=0;
                    memcpy(&actual,&expected,sizeof(actual));
                    calls=0;seen=~0u;received=NULL;
                    SStream_concat(&expected,fmt,v);
                    unsigned n=calls,value=seen;const char *format=received;
                    calls=0;seen=~0u;received=NULL;
                    X86_ATT_appendU8(&actual,fmt,v);
                    if(memcmp(&actual,&expected,sizeof(actual)) || calls!=n || value!=seen || format!=received) {
                        fprintf(stderr,"value %u index %zu flags %u callback %u\n",v,index,flags,behavior);
                        return 1;
                    }
                    ++tests;
                }
    }
    cs_vsnprintf=cs_default_vsnprintf;
    printf("%" PRIu64 "\n",tests);
}
