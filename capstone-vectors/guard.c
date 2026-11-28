#include "MCInst.h"
#include "arch/X86/X86DisassemblerDecoder.h"
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef bool (*translate)(MCInst *, InternalInstruction *, OperandType, bool);
typedef size_t (*extent)(unsigned);
static translate visitor[2];
static unsigned long long states, rejects, partial;

static int check(int base, int sib, int index, unsigned flags, unsigned mode)
{
    InternalInstruction a = { 0 }, b;
    MCInst left, right;
    memset(&left,0xa5,sizeof(left));
    left.size=(uint8_t)(flags%4);
    memcpy(&right,&left,sizeof(right));
    a.mode=mode==0 ? MODE_16BIT : mode==1 ? MODE_32BIT : MODE_64BIT;
    a.eaBase=(EABase)base;
    a.sibBase=(SIBBase)sib;
    a.sibIndex=(SIBIndex)index;
    a.eaDisplacement=(EADisplacement)(flags%4);
    a.displacement=(flags & 1) ? INT32_MIN : 0x7fffffff;
    a.addressSize=(uint8_t)((flags & 8) && mode==0 ? 0 : 2u<<mode);
    a.segmentOverride=(SegmentOverride)(flags%SEG_OVERRIDE_max);
    a.sib=(uint8_t)(sib*7+index+flags);
    a.orgModRM=(uint8_t)(flags*13+base);
    a.sibScale=(uint8_t)(1u<<(flags%4));
    a.prefix3=(flags & 2) ? 0x67 : 0;
    a.hasRex2=(flags & 4)!=0;
    a.rex2Prefix=(uint8_t)(0x10*(flags%4)+(flags/4));
    a.apxEvexB4=(flags & 2)!=0;
    a.apxEvexX4=(flags & 8)!=0;
    a.vectorExtensionPrefix[1]=(uint8_t)(index^flags);
    memcpy(&b,&a,sizeof(b));
    OperandType type=(flags & 4) ? TYPE_MVSIBZ : TYPE_M;
    bool emit=(flags & 1)!=0;
    bool x=visitor[0](&left,&a,type,emit);
    bool y=visitor[1](&right,&b,type,emit);
    if(x!=y || memcmp(&left,&right,sizeof(left)) || memcmp(&a,&b,sizeof(a))) {
        fprintf(stderr,"base=%d sib=%d index=%d flags=%u mode=%u reject=%d/%d ops=%u/%u\n",base,sib,index,flags,mode,x,y,left.size,right.size);
        return 0;
    }
    states++;
    rejects+=(unsigned)x;
    partial+=x && left.size!=flags%4;
    return 1;
}
int main(int argc,char **argv)
{
    if(argc!=3)return 2;
    for(unsigned n=0;n<2;++n) {
        void *h=dlopen(argv[n+1],RTLD_NOW|RTLD_LOCAL);
        if(!h){fprintf(stderr,"%s\n",dlerror());return 3;}
        visitor[n]=(translate)dlsym(h,"study_address");
        extent size=(extent)dlsym(h,"study_size");
        if(!visitor[n] || !size || size(0)!=sizeof(MCInst) || size(1)!=sizeof(InternalInstruction))return 4;
    }
    for(unsigned mode=0;mode<3;++mode) for(unsigned flags=0;flags<16;++flags) {
        for(int base=-2;base<=EA_max+1;++base)
            if(!check(base,SIB_BASE_NONE,SIB_INDEX_NONE,flags,mode))return 5;
        for(int sib=-2;sib<=SIB_BASE_max+1;++sib)for(int index=-2;index<=SIB_INDEX_max+1;++index) {
            if(!check(EA_BASE_sib,sib,index,flags,mode) || !check(EA_BASE_sib64,sib,index,flags,mode))return 6;
        }
    }
    printf("%llu %llu %llu\n",states,rejects,partial);
    return !rejects || !partial;
}

