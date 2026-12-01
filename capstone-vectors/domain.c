#include <capstone/capstone.h>
#include <dlfcn.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include "SStream.h"
#ifndef RTLD_FIRST
#define RTLD_FIRST 0
#endif
typedef void (*repair_fn)(cs_x86_op *, const char *, size_t);
static const char *tokens[] = { "", "k3", "{", "}", "{1to", "{1to2}", "{1to4}",
    "{1to8}", "{1to16}", "{1to32}", "{1to016}", "{{1to2}}", "{1to1",
    "{1to6", " {z} ", "{rn-sae}", "{1to{1to16}", "{1to8", "vaddps\t" };
int main(int argc, char **argv)
{
    if (argc != 3) return 2;
    void *a = dlopen(argv[1],RTLD_NOW|RTLD_LOCAL|RTLD_FIRST);
    void *b = dlopen(argv[2],RTLD_NOW|RTLD_LOCAL|RTLD_FIRST);
    repair_fn first = a ? (repair_fn)dlsym(a,"probe_broadcast") : NULL;
    repair_fn second = b ? (repair_fn)dlsym(b,"probe_broadcast") : NULL;
    if (!first || !second) return 2;
    size_t total=0, assigned=0;
    const size_t n = sizeof(tokens)/sizeof(*tokens);
    for (size_t x=0;x<n;++x) for (size_t y=0;y<n;++y) for (size_t z=0;z<n;++z) {
        char text[72];
        int len=snprintf(text,sizeof(text),"%s%s%s",tokens[x],tokens[y],tokens[z]);
        if (len<0 || (size_t)len>=sizeof(text))return 3;
        for (size_t cut=0;cut<=(size_t)len;++cut) for (unsigned variant=0;variant<6;++variant) {
            char raw[SSTREAM_BUF_LEN];memset(raw,'x',sizeof(raw));raw[sizeof(raw)-1]=0;
            size_t offset = variant%3==0 ? 0 : variant%3==1 ? 13 : sizeof(raw)-1-cut;
            memcpy(raw+offset,text,cut);raw[offset+cut]=0;
            if (offset+cut+10<sizeof(raw))memcpy(raw+offset+cut+1,"{1to16}",8);
            cs_x86_op lhs,rhs;memset(&lhs,variant%2 ? 0xa5:0,sizeof(lhs));memcpy(&rhs,&lhs,sizeof(lhs));
            const size_t index=variant%2 ? (size_t)-1:offset+cut;
            first(&lhs,raw,index);second(&rhs,raw,index);
            if (memcmp(&lhs,&rhs,sizeof(lhs))) {
                fprintf(stderr,"tokens=%zu,%zu,%zu cut=%zu variant=%u broadcast=%u/%u\n",x,y,z,cut,variant,(unsigned)lhs.avx_bcast,(unsigned)rhs.avx_bcast);
                return 7;
            }
            ++total;
            assigned += lhs.avx_bcast>=X86_AVX_BCAST_2 && lhs.avx_bcast<=X86_AVX_BCAST_16;
        }
    }
    printf("%zu %zu\n",total,assigned);
    return dlclose(a) || dlclose(b);
}

