#define main unit_main
#include "tests/unit/aarch64_scan.c"
#undef main
#include <stdlib.h>
#include <inttypes.h>
static uint64_t callbacks;
static bool count_ref(csh h, const uint8_t *code, size_t len, MCInst *m, uint16_t *size, uint64_t pc, void *info)
{
    callbacks++;
    return ordinary(h, code, len, m, size, pc, info);
}
static int oracle(bool be, uint32_t step) {
    csh h[2] = {0};
    cs_insn *out[2] = {0};
    for (int i=0;i<2;i++) {
        if (cs_open(CS_ARCH_AARCH64,be ? CS_MODE_BIG_ENDIAN : CS_MODE_LITTLE_ENDIAN,&h[i])) return 2;
        if(i==1) {
            cs_struct *ref=(cs_struct *)(uintptr_t)h[1];
            ordinary=ref->disasm;
            ref->disasm=count_ref;
        }
        if (
            cs_option(h[i], CS_OPT_DETAIL, CS_OPT_OFF) || cs_option(h[i], CS_OPT_TEXT, CS_OPT_OFF)) return 2;
        out[i]=cs_malloc(h[i]);
        if(!out[i]||out[i]->detail) return 3;
        memset(out[i],0,sizeof(*out[i]));
    }
    if ((((cs_struct *)(uintptr_t)h[0])->disasm==ordinary)!=be ||
        ((cs_struct *)(uintptr_t)h[1])->disasm!=count_ref) return 6;
    uint8_t tops[]={0x36,0x37,0xb6,0xb7,0x54};
    uint64_t n=0, valid=0;
    callbacks=0;
    for (size_t k=0;k<sizeof(tops);k++) {
        for(uint32_t low=0;low<(1U<<24);low+=step) {
            const uint32_t word=((uint32_t)tops[k]<<24)|low;
            uint8_t raw[4];
            for(unsigned i=0;i<4;i++) raw[be ? 3-i : i]=(uint8_t)(word>>(8*i));
            const uint8_t *p=raw, *q=raw;
            size_t a=4,b=4;
            uint64_t x=UINT64_MAX-2+word,y=x;
            bool l=cs_disasm_iter(h[0],&p,&a,&x,out[0]);
            bool r=cs_disasm_iter(h[1],&q,&b,&y,out[1]);
            ++n; valid+=l;
            if(l!=r || p!=q || a!=b || x!=y || cs_errno(h[0])!=cs_errno(h[1]) ||
               memcmp(out[0],out[1],sizeof(*out[0])) ||
               (l && (a || p!=raw+4 || !out[0]->id || out[0]->size!=4))) {
               fprintf(stderr,"mismatch be=%d word=%08x status=%d,%d ids=%u,%u n=%" PRIu64 "\n",be,word,l,r,out[0]->id,out[1]->id,n);
               return 1;
            }
        }
    }
    for(int i=0;i<2;i++) {cs_free(out[i],1);cs_close(h+i);}
    printf("be=%d step=%u compared=%" PRIu64 " accepted=%" PRIu64 " callbacks=%" PRIu64 "\n",be,step,n,valid,callbacks);
    fflush(stdout);
    return callbacks!=n || n!=5*((UINT64_C(0x1000000)+step-1)/step);
}
int main(int argc,char **argv) {
   uint32_t stride=argc==2?(uint32_t)strtoul(argv[1],NULL,10):0;
   return !stride || oracle(false,stride) || oracle(true,stride);
}
