#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <capstone/capstone.h>

#define MIN(a,b) ((a) < (b) ? (a) : (b))
#define CS_SPLIT_TEXT text
struct cursor { size_t index; };
#include "splits.inc"

static uint64_t comparisons;
static int check(const unsigned char *p, size_t capacity)
{
    size_t visible = strlen((const char *)p);
    size_t indices[] = {visible, capacity-1};
    for (unsigned j=0;j<3;j++) {
        bool known=j!=0;
        struct cursor stream={indices[j==2]};
        cs_insn old, test, pos;
        memset(&old,0xa5,sizeof(old));
        memcpy(&test,&old,sizeof(old)); memcpy(&pos,&old,sizeof(old));
        base((const char *)p,&stream,known,&old);
        tab((const char *)p,&stream,known,&test);
        cursor((const char *)p,&stream,known,&pos);
        if (memcmp(&old,&test,sizeof(old)) || memcmp(&old,&pos,sizeof(old))) {
            fprintf(stderr,"split mismatch length=%zu capacity=%zu known=%d\n",visible,capacity,(int)known);
            return 0;
        }
        comparisons++;
    }
    return 1;
}

int main(void)
{
    size_t page=(size_t)sysconf(_SC_PAGESIZE);
    unsigned char *map=mmap(NULL,2*page,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANON,-1,0);
    if (map==MAP_FAILED || mprotect(map+page,page,PROT_NONE)) return 2;
    const unsigned int positions[]={0,1,7,15,29,30,31,32,63,127,159,510};
    for (unsigned i=0;i<sizeof(positions)/sizeof(*positions);i++) {
        size_t pos=positions[i], capacity=pos+3;
        if (capacity>512) capacity=512;
        unsigned char *p=map+page-capacity;
        memset(p,'m',capacity-1); p[capacity-1]=0;
        for (unsigned a=0;a<=255;a++)
            for (unsigned b=0;b<=255;b++) {
                p[pos]=(unsigned char)a;
                if (pos+1<capacity-1) p[pos+1]=(unsigned char)b;
                if (!check(p,capacity)) return 3;
            }
    }
    uint32_t state=1;
    for (size_t capacity=1;capacity<=512;capacity++) {
        unsigned char *p=map+page-capacity;
        for (unsigned variant=0;variant<64;variant++) {
            for (size_t i=0;i<capacity-1;i++) {
                state=1664525*state+1013904223;
                unsigned char controls[]={0,' ','\t','|','\n',1,127,255};
                p[i]=(state&7)==0?controls[(state>>8)&7]:(unsigned char)('a'+(state>>16)%26);
            }
            p[capacity-1]=0;
            if (!check(p,capacity)) return 3;
        }
    }
    if (munmap(map,2*page)) return 4;
    printf("%" PRIu64 "\n",comparisons);
}
