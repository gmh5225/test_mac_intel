#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
extern char *baseline_disp(char *, int32_t);
extern char *candidate_disp(char *, int32_t);
static unsigned long measured;
static int compare(int32_t value)
{
    char old[64], new[64];
    memset(old, (measured&1) ? 0x5a : 0xa5, sizeof(old));
    memcpy(new,old,sizeof(old));
    char *a=baseline_disp(old+16,value), *b=candidate_disp(new+16,value);
    if (a-old != b-new || memcmp(old,new,sizeof(old))) {
        fprintf(stderr,"Displacement %d differs\n",value);
        return 1;
    }
    ++measured;
    return 0;
}
int main(void)
{
    for (int32_t i=0;i<=65535;++i) if(compare(i)||compare(-i)) return 1;
    for (unsigned width=0;width<32;width+=4) {
        uint32_t v=1u<<width;
        for (int delta=-2;delta<=2;++delta) if(compare((int32_t)(v+(uint32_t)delta))||compare((int32_t)(0u-v-(uint32_t)delta))) return 1;
    }
    uint32_t seed=0xb2c02856;
    for (unsigned i=0;i<2000000;++i) {
        seed=seed*1664525u+1013904223u;
        if(compare((int32_t)seed)) return 1;
    }
    if(compare(INT32_MIN)||compare(INT32_MAX)) return 1;
    printf("%lu\n",measured); return 0;
}

