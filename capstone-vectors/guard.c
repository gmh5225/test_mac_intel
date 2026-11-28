#include "arch/X86/X86DisassemblerDecoder.h"
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

typedef int (*reader)(InternalInstruction *, bool);
int main(int argc, char **argv) {
    if (argc != 3) return 2;
    reader f[2];
    for (unsigned i=0;i<2;++i) {
        void *d=dlopen(argv[i+1],RTLD_NOW|RTLD_LOCAL);
        if (!d || !(f[i]=(reader)dlsym(d,"study_read_modrm"))) return 3;
    }
    size_t page=(size_t)sysconf(_SC_PAGESIZE);
    uint8_t *mem=mmap(0,2*page,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANON,-1,0);
    if (mem==MAP_FAILED || mprotect(mem+page,page,PROT_NONE)) return 4;
    uint8_t bytes[6]={0,0,0x80,0x37,0xff,0xa2};
    unsigned long long count=0, failed=0;
    for (unsigned mr=0;mr<256;++mr)
    for (unsigned index=0;index<((mr&7)==4 && (mr>>6)!=3 ? 256u : 1u);++index)
    for (unsigned mode=0;mode<3;++mode)
    for (unsigned n=0;n<=sizeof(bytes);++n) {
        bytes[0]=(uint8_t)mr; bytes[1]=(uint8_t)index;
        uint8_t *data=mem+page-n;
        memcpy(data,bytes,n);
        for (unsigned v=0;v<16;++v)
        for (unsigned full=0;full<2;++full) {
            InternalInstruction a,b;
            memset(&a,0,sizeof(a));
            a.code=data; a.codeSize=n;
            a.mode=mode==0?MODE_16BIT:(mode==1?MODE_32BIT:MODE_64BIT);
            a.addressSize=2u<<mode; a.registerSize=2u<<((mode+v)%3);
            a.rexPrefix=(uint8_t)(0x40|v);
            a.vectorExtensionType=(v&8)?TYPE_EVEX:TYPE_NO_VEX_XOP;
            a.vectorExtensionPrefix[1]=(uint8_t)(index^0x8b);
            a.firstByte=0x0f; a.opcodeType=TWOBYTE; a.opcode=(uint8_t)((v&2)?0x22:0x48);
            a.consumedModRM=(v==15); a.consumedSIB=!!(v&2); a.consumedDisplacement=!!(v&4);
            a.eaDisplacement=EA_DISP_16; a.displacement=-73; a.displacementOffset=9;
            a.eaBase=EA_BASE_NONE; a.displacementSize=3; a.sibScale=4;
            memcpy(&b,&a,sizeof(b));
            int x=f[0](&a,full), y=f[1](&b,full);
            if (x!=y || memcmp(&a,&b,sizeof(a))) {
                fprintf(stderr,"ModRM=%x SIB=%x mode=%u size=%u flags=%u return=%d/%d\n",mr,index,mode,n,v,x,y);
                return 1;
            }
            ++count; failed+=x!=0;
        }
    }
    if (munmap(mem,2*page)) return 5;
    printf("%llu exact ModR/M reader states including %llu rejected or truncated inputs\n",count,failed);
}
