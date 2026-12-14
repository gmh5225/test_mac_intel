#include "cs_disasm_internal.h"
#include <stdio.h>
#include <stdlib.h>
#include "legacy16-read.h"

int main(int argc,char **argv){
    csh h;
    if(argc!=3 || cs_open(CS_ARCH_X86,CS_MODE_16,&h))return 1;
    FILE *in=fopen(argv[1],"rb"), *idx=fopen(argv[2],"r");
    if(!in||!idx)return 1;
    uint8_t *buf=NULL;
    size_t off,n;
    unsigned long long start;
    while(fscanf(idx,"%zu%zu%llu",&off,&n,&start)==3){
        buf=realloc(buf,n);
        if(!buf||fseek(in,(long)off,SEEK_SET)||fread(buf,1,n,in)!=n)return 2;
        const uint8_t *p=buf;
        uint64_t ip=start;
        while(n){
            cs_insn a={0};
            const uint8_t *first=p;
            unsigned plan=legacy16Scan(p,n);bool hit=plan!=0;
            unsigned len=plan&255,id=plan>>8;
            if(!cs_disasm_iter(h,&p,&n,&ip,&a))return 3;
            if(hit && (len!=a.size||id!=a.id))return 4;
            printf("%u %s ",hit,a.mnemonic);
            for(unsigned i=0;i<a.size;i++)printf("%02x",first[i]);
            putchar('\n');
        }
    }
    if(!feof(idx))return 5;
    free(buf);cs_close(&h);fclose(in);fclose(idx);return 0;
}
