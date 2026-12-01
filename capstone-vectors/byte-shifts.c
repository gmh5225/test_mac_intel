/* Use the full decoder as oracle for all counts and for short input ending at a guard page. */
#include "cs_priv.h"
#include "arch/X86/X86ScanAdapter.h"
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
typedef bool (*shift_reader_t)(csh,const uint8_t **,size_t *,uint64_t *,cs_insn *);
static unsigned long long comparisons;
static bool compare(const uint8_t *code, size_t bytes, csh handles[2], shift_reader_t read,
                    unsigned seed, bool attached)
{
    cs_insn instructions[2];
    cs_detail detail[2];
    const uint8_t *next[2] = {code,code};
    size_t remaining[2] = {bytes,bytes};
    uint64_t ip[2] = {UINT64_C(0xfffffff0),UINT64_C(0xfffffff0)};
    bool ok[2];
    ++comparisons;
    for (unsigned k=0; k<2; ++k) {
        memset(&instructions[k],seed,sizeof(instructions[k]));
        memset(&detail[k],seed,sizeof(detail[k]));
        instructions[k].is_alias=false;
        instructions[k].usesAliasDetails=false;
        instructions[k].illegal=false;
        instructions[k].detail=attached ? &detail[k] : NULL;
        ok[k]=(k ? cs_disasm_iter : read)(handles[k],&next[k],&remaining[k],&ip[k],&instructions[k]);
        if (instructions[k].detail!=(attached ? &detail[k] : NULL)) return false;
        instructions[k].detail=NULL;
    }
    if (ok[0]==ok[1] && next[0]==next[1] && remaining[0]==remaining[1] && ip[0]==ip[1] &&
        cs_errno(handles[0])==cs_errno(handles[1]) &&
        memcmp(instructions,instructions+1,sizeof(*instructions))==0 &&
        memcmp(detail,detail+1,sizeof(*detail))==0) return true;
    fprintf(stderr,"shift differs at"); for (size_t j=0;j<bytes;++j) fprintf(stderr," %02x",code[j]);
    fprintf(stderr," (%.31s %.159s, %.31s %.159s)\n",instructions[0].mnemonic,instructions[0].op_str,
            instructions[1].mnemonic,instructions[1].op_str);
    return false;
}
int main(void)
{
    const size_t page=(size_t)sysconf(_SC_PAGESIZE);
    uint8_t *mem=mmap(NULL,page*2,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANON,-1,0);
    if (mem==MAP_FAILED || mprotect(mem+page,page,PROT_NONE)!=0) return 2;
    for (unsigned wide=0;wide<2;++wide) {
        csh handles[2]={0,0};
        for (unsigned k=0;k<2;++k) if (cs_open(CS_ARCH_X86,wide ? CS_MODE_64 : CS_MODE_32,&handles[k])!=CS_ERR_OK) return 3;
        cs_opt_mnem ordinary={X86_INS_UD2,"ud2"};
        if (cs_option(handles[1],CS_OPT_MNEMONIC,(size_t)&ordinary)!=CS_ERR_OK) return 4;
        const shift_reader_t paths[2]={X86_disasmIter,wide ? X86_disasmIterText : X86_disasmIter32};
        for (unsigned route=0;route<2;++route) for (unsigned state=0;state<3;++state) {
            for(unsigned k=0;k<2;++k) if (cs_option(handles[k],CS_OPT_DETAIL,state==2?CS_OPT_ON:CS_OPT_OFF)!=CS_ERR_OK) return 5;
            for(unsigned p=0;p<(wide?17:1);++p) for(unsigned op=0xc0;op<=0xc1;++op) for(unsigned mr=0;mr<256;++mr) {
                const unsigned rex=p ? 0x3f+p : 0;
                uint8_t bytes[]={rex,op,mr,0x80,0x88,0x78,0x56,0x34,0x12};
                const uint8_t *start=bytes+!rex;
                const size_t n=sizeof(bytes)-!rex;
                for(size_t end=0;end<=n;++end) {
                    uint8_t *tail=mem+page-end;
                    memcpy(tail,start,end);
                    if (!compare(tail,end,handles,paths[route],0x99,state!=0)) return 1;
                }
                if (mr<0xc0) continue;
                for(unsigned count=0;count<256;++count) {
                    bytes[3]=(uint8_t)count;
                    if (!compare(start,3+!!rex,handles,paths[route],count,state!=0)) return 1;
                }
            }
        }
        for(unsigned k=0;k<2;++k) cs_close(&handles[k]);
    }
    munmap(mem,page*2);
    printf("%llu\n",comparisons);
    return 0;
}
