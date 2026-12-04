"""Compare the 24 x87 aliases with canonical opcodes and independently predicted FPU states."""
from pathlib import Path
import json,os,platform,shutil,subprocess as sp,tempfile
out=Path('evidence');out.mkdir(exist_ok=True)
prg=r'''
#include <cpuid.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef struct { uint64_t st[8]; uint16_t sw; } result;
static void probe(unsigned encoding, const uint64_t *values, result *got) {
    switch(encoding) {
$CASES
    default: __builtin_trap();
    }
}
int main(void) {
    unsigned a,b,c,d; char vendor[13]={0},brand[49]={0};
    __cpuid(0,a,b,c,d);
    memcpy(vendor,&b,4);memcpy(vendor+4,&d,4);memcpy(vendor+8,&c,4);
    if (__get_cpuid_max(0x80000000,0)>=0x80000004)
        for(unsigned i=0;i<3;i++){
            unsigned v[4];__cpuid(0x80000002+i,v[0],v[1],v[2],v[3]);
            memcpy(brand+i*16,v,16);
        }
    const uint64_t one=UINT64_C(0x3ff0000000000000),inf=UINT64_C(0x7ff0000000000000),nan=UINT64_C(0x7ff8000000001234);
    unsigned checked=0;
    for(unsigned pattern=0;pattern<6;pattern++) {
        uint64_t v[8];
        for(unsigned i=0;i<8;i++)
            v[i]=pattern==0?one+((uint64_t)i<<49):pattern==1?one+((uint64_t)(7-i)<<49):pattern==2?one:pattern==3?(i%2?0:UINT64_C(1)<<63):pattern==4?(i==0?inf:one):(i==0?nan:one);
        for(unsigned form=0;form<3;form++)for(unsigned reg=0;reg<8;reg++){
            unsigned pop=form!=0;
            unsigned cc=(pattern==5?0x4500:!reg||pattern==2||pattern==3?0x4000:pattern==0?0x0100:0);
            unsigned expected=cc+(pop<<11)+(pattern==5);
            unsigned canonical=(0xd8<<8)+(pop?0xd8:0xd0)+reg,alias=((form==2?0xde:0xdc)<<8)+(form==1?0xd8:0xd0)+reg;
            result x,y;
            probe(canonical,v,&x);probe(alias,v,&y);
            if(x.sw!=expected||y.sw!=expected||memcmp(x.st,v+pop,(8-pop)*8)||memcmp(y.st,v+pop,(8-pop)*8)){
                fprintf(stderr,"pattern %u reg %u: %04x sw=%04x, %04x sw=%04x, expected %04x\n",pattern,reg,canonical,x.sw,alias,y.sw,expected);return 1;
            }
            checked++;
        }
    }
    printf("{\"bits\":%u,\"cases\":%u,\"vendor\":\"%s\",\"model\":\"%s\"}\n",(unsigned)(sizeof(void*)*8),checked,vendor,brand);
}
'''
def generate():
    cases=[]
    for op,mod in [(0xd8,0xd0),(0xd8,0xd8),(0xdc,0xd0),(0xdc,0xd8),(0xde,0xd0)]:
        for i in range(8):
            lines=['fninit',*[f'fldl {n*8}(%[in])' for n in reversed(range(8))],f'.byte {op}, {mod+i}','fnstsw %[status]',*[f'fstpl {n*8}(%[out])' for n in range(8)],'fninit']
            asm='"'+'\\n\\t'.join(lines)+'"'
            cases.append(f'    case {op*256+mod+i}: __asm__ volatile({asm} : [status] "=m"(got->sw) : [in] "r"(values), [out] "r"(got->st) : "memory"); break;')
    return prg.replace('$CASES','\n'.join(cases))
bits=int(os.environ['PROBE_BITS'])
with tempfile.TemporaryDirectory() as tmp:
    src=Path(tmp)/'probe.c';exe=Path(tmp)/'probe';src.write_text(generate())
    sp.run(['cc','-std=c11','-Wall','-Werror','-O2','-m'+str(bits),str(src),'-o',str(exe)],check=True)
    res=json.loads(sp.check_output([exe]));assert res['bits']==bits and res['cases']==144,res
    res.update(system=platform.system(),machine=platform.machine());print(res,flush=True)
(out/'hardware.json').write_text(json.dumps(res,indent=2)+'\n')

