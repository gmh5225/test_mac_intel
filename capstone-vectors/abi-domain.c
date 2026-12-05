#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    const cs_mode modes[] = { CS_MODE_16, CS_MODE_32, CS_MODE_64 };
    const char *mnemonics[][5] = {
        {"retw","lretw","int","inb","outb"}, {"retl","lretl","int","inb","outb"},
        {"retq","lretl","int","inb","outb"}
    };
    const uint8_t opcodes[] = {0xc2,0xca,0xcd,0xe4,0xe6};
    unsigned total=0, mismatches=0,printed=0;
    for(unsigned m=0;m<3;m++){
        csh h;
        if(cs_open(CS_ARCH_X86,modes[m],&h)!=CS_ERR_OK ||
           cs_option(h,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT)!=CS_ERR_OK ||
           cs_option(h,CS_OPT_DETAIL,CS_OPT_ON)!=CS_ERR_OK)return 2;
        cs_insn *insn=cs_malloc(h);
        if(!insn||!insn->detail)return 3;
        for(unsigned k=0;k<5;k++)for(unsigned v=0;v<(k<2?65536u:256u);v++){
            uint8_t input[]={opcodes[k],(uint8_t)v,(uint8_t)(v>>8)};
            const uint8_t *code=input;size_t length=k<2?3:2,remaining=length;uint64_t pc=0x1000;
            if(!cs_disasm_iter(h,&code,&remaining,&pc,insn) || remaining ||
               code!=input+length || pc!=0x1000+length || insn->size!=length)return 4;
            char value[16],expected[32];
            snprintf(value,sizeof(value),v<10?"$%u":"$0x%x",v);
            if(k==3)snprintf(expected,sizeof(expected),"%s, %%al",value);
            else if(k==4)snprintf(expected,sizeof(expected),"%%al, %s",value);
            else snprintf(expected,sizeof(expected),"%s",value);
            total++;
            if(strcmp(insn->mnemonic,mnemonics[m][k])||strcmp(insn->op_str,expected)) {
                if(printed++<4)fprintf(stderr,"mode %u opcode %02x value %u expected %s %s got %s %s\n",
                      m,opcodes[k],v,mnemonics[m][k],expected,insn->mnemonic,insn->op_str);
                mismatches++;
            }
        }
        cs_free(insn,1);cs_close(&h);
    }
    printf("%u %u\n",total,mismatches);
    return 0;
}

