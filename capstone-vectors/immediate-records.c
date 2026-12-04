#include "cs_priv.h"
#include "arch/X86/X86SimpleOutput.h"
#include <stdio.h>
#include <string.h>
typedef void Writer(unsigned,cs_insn *,const struct X86SimpleOutput *,const struct X86SimpleRegister *,const uint8_t *,uint8_t,uint8_t,uint8_t,unsigned,unsigned,uint16_t *);
extern Writer writer_base,writer_unsigned,writer_both;
struct Out { uint64_t guard0; cs_detail detail; cs_insn insn; uint16_t size; uint64_t guard1; };
static uint32_t state=5988911;
static uint32_t draw(void) { state^=state<<13;state^=state>>17;state^=state<<5;return state; }
int main(void)
{
    static const uint8_t opcodes[]={0x80,0x81,0x83,0xc1};
    static const uint32_t immediates[]={0,1,9,10,127,128,255,0x7fffffff,0x80000000u,0xffffffffu};
    unsigned tested=0;
    for (unsigned n=0;n<131072;n++) {
        struct X86SimpleOutput row={0}; struct X86SimpleRegister reg={0};uint8_t code[16];
        memset(code,(int)draw(),sizeof(code));memcpy(row.mnemonic,"test",5);strcpy(reg.name,"r8d");reg.length=3;reg.reg=(uint16_t)draw();
        row.id=draw();row.flags=((uint64_t)draw()<<32)|draw();
        for(unsigned i=0;i<4;i++) { row.reads[i]=(uint16_t)draw();row.writes[i]=(uint16_t)draw();row.groups[i]=(uint8_t)draw(); }
        row.read_count=draw()%5;row.write_count=draw()%5;row.group_count=draw()%5;row.operand_count=n%3;
        row.address_size=(n&1)?4:8;row.modrm_offset=draw()%8;row.imm_offset=draw()%8;row.imm_size=draw()%8;
        for (unsigned i=0;i<2;i++){row.ops[i].size=(uint8_t)draw();row.ops[i].access=draw()%4;}
        const uint8_t rex=(n&16)?0x40|(draw()&15):0;const uint8_t modrm=0xc0|(draw()&63);
        const uint32_t imm=immediates[n%10];const unsigned kind=(n/3)%4;uint8_t op=opcodes[(n/12)%4];
        if (kind==1) op=n&1?0xb8:0xf7;
        if (kind==3) op=n&1?0x6a:0x68;
        const unsigned offset=kind==3?1:kind==1?1+(rex!=0)+(n%2):2+(rex!=0);
        const unsigned width=n&32?1:4;
        if(rex&&kind!=3)code[0]=rex;
        code[(kind!=3&&rex!=0)]=op;
        for(unsigned i=0;i<4;i++)code[offset+i]=(uint8_t)(imm>>(8*i));
        struct Out ref,x;
        const unsigned char poison=(unsigned char)(n+193);
        for(unsigned use=0;use<2;use++) {
            memset(&ref,poison,sizeof(ref));ref.insn.detail=use?&ref.detail:NULL;
            writer_base(kind,&ref.insn,&row,&reg,code,rex,modrm,op,offset,width,&ref.size);ref.insn.detail=NULL;
            Writer *items[]={writer_unsigned,writer_both};
            for(unsigned i=0;i<2;i++){
                memset(&x,poison,sizeof(x));x.insn.detail=use?&x.detail:NULL;
                items[i](kind,&x.insn,&row,&reg,code,rex,modrm,op,offset,width,&x.size);x.insn.detail=NULL;
                if(memcmp(&x,&ref,sizeof x)){fprintf(stderr,"immediate record mismatch at %u mode %u variant %u\n",n,use,i);return 2;}
            }
            tested++;
        }
    }
    printf("%u\n",tested);
}

