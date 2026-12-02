"""Compile the actual fused wrapper and the shipping feature selector independently, including the full and reduced tables."""
from pathlib import Path
import hashlib,json,subprocess as sp
def measure(r,src,w,ref,flags,config):
    origin=sp.check_output(['git','-C',src,'show',ref+':arch/X86/X86FeatureExtension.h'])
    header=src/'arch/X86/X86FeatureOriginalTest.h'
    try:
        header.write_bytes(origin)
        (w/'ref-feature.c').write_text('''#include "arch/X86/X86FeatureOriginalTest.h"
unsigned reference(const uint8_t *p, size_t n, cs_mode mode) {
    uint8_t opcode=0xa5;
    bool extension=X86_mayDecodeFeatureExtension(p,n,(mode&CS_MODE_64)!=0,&opcode);
    return opcode | ((unsigned)extension<<8);
}
''')
        body=(src/'arch/X86/X86Disassembler.c').read_text().split('bool X86_getInstruction(csh ud,',1)[1]
        begin=body.index('\tuint8_t opcode = 0;');end=body.index('\n}',begin)
        decision=body[begin:end]
        harness='''#include "arch/X86/X86FeatureExtension.h"
#include "arch/X86/X86GenFixedPrimary.inc"
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
unsigned reference(const uint8_t *,size_t,cs_mode);
static unsigned result,hit;
static bool tryFixedPrimary(cs_struct *handle, bool wide,unsigned record,const uint8_t *code,size_t n,MCInst *instr,uint16_t *size) {
    result=code[0];++hit;return true;
}
static bool decodeFullRecord(csh u,const uint8_t *p,size_t n,MCInst *i,uint16_t *s,uint8_t op,bool may) {
    result=op|((unsigned)may<<8);return true;
}
static bool decision(cs_struct *handle,const uint8_t *code,size_t code_len) {
    csh ud=0;MCInst *instr=NULL;uint16_t *size=NULL;
'''+decision+'''
}
int main(void) {
    size_t page=(size_t)sysconf(_SC_PAGESIZE);
    uint8_t *mem=mmap(NULL,2*page,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
    if(mem==MAP_FAILED || mprotect(mem+page,page,PROT_NONE))return 2;
    uint64_t count=0; cs_struct h={0};
    const cs_mode modes[]={CS_MODE_16,CS_MODE_32,CS_MODE_64,(cs_mode)(CS_MODE_64|CS_MODE_BIG_ENDIAN)};
    const unsigned lengths[]={0,1,2,7,14};const uint8_t prefixes[]={0x66,0x48,0x67,0xf3,0x2e,0xf0,0x40};
    for(unsigned m=0;m<4;++m) for(unsigned l=0;l<5;++l)
    for(unsigned a=0;a<256;++a)for(unsigned b=0;b<256;++b) {
        h.mode=modes[m];uint8_t bytes[20];
        const unsigned length=lengths[l];
        for(unsigned i=0;i<length;++i)bytes[i]=prefixes[(i+a+b)%7];
        bytes[length]=(uint8_t)a;bytes[length+1]=(uint8_t)b;bytes[length+2]=(uint8_t)(a^b);
        bytes[length+3]=(uint8_t)(7*a+b);bytes[length+4]=(uint8_t)(a+17*b);
        for(unsigned k=0;k<6;++k) {
            const size_t size=length+k;uint8_t *p=mem+page-size;memcpy(p,bytes,size);
            unsigned oracle=reference(p,size,h.mode);result=0xdead;
            decision(&h,p,size);
            if(result!=oracle){fprintf(stderr,"m=%u n=%zu op=%02x tail=%02x got=%u expected=%u\\n",m,size,a,b,result,oracle);return 7;}
            ++count;
        }
    }
    printf("%llu %u\\n",(unsigned long long)count,hit);return munmap(mem,page*2)!=0;
}
'''
        cmd=['clang','-O2','-std=gnu11',*flags,'-I',src,'-I',src/'include',w/'ref-feature.c',w/'current-feature.c','-o',w/'feature-check']
        def build(s):
            (w/'current-feature.c').write_text(s);sp.run(cmd,check=True,capture_output=True)
            return sp.run([w/'feature-check'],capture_output=True,text=True)
        p=build(harness);assert p.returncode==0,p.stderr
        checks=list(map(int,p.stdout.split()));assert checks[0]==7864320 and checks[1]>10000,checks
        # A one-byte cursor error must be distinguished even for prefix-heavy records.
        marker='code + 1, code_len - 1, wide, &opcode';assert harness.count(marker)==1
        bad=build(harness.replace(marker,'code, code_len - 1, wide, &opcode'))
        assert bad.returncode==7 and 'expected=' in bad.stderr,bad
        return dict(config=config,attempts=checks[0],fixed_hits=checks[1],mutant=bad.stderr.strip(),original_header=hashlib.sha256(origin).hexdigest(),tested_body=hashlib.sha256(decision.encode()).hexdigest())
    finally:
        header.unlink(missing_ok=True)

