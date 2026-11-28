#include <capstone/capstone.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
struct row { unsigned id; const char *name; };
static const struct row group[] = {
    {BPF_GRP_INVALID, NULL},
    {BPF_GRP_LOAD, "load"},
    {BPF_GRP_STORE, "store"},
    {BPF_GRP_ALU, "alu"},
    {BPF_GRP_JUMP, "jump"},
    {BPF_GRP_CALL, "call"},
    {BPF_GRP_RETURN, "return"},
    {BPF_GRP_MISC, "misc"},
};
static const struct row insn[] = {
    {BPF_INS_INVALID, NULL},
    {BPF_INS_ADD, "add"},
    {BPF_INS_SUB, "sub"},
    {BPF_INS_MUL, "mul"},
    {BPF_INS_DIV, "div"},
    {BPF_INS_SDIV, "sdiv"},
    {BPF_INS_OR, "or"},
    {BPF_INS_AND, "and"},
    {BPF_INS_LSH, "lsh"},
    {BPF_INS_RSH, "rsh"},
    {BPF_INS_NEG, "neg"},
    {BPF_INS_MOD, "mod"},
    {BPF_INS_SMOD, "smod"},
    {BPF_INS_XOR, "xor"},
    {BPF_INS_MOV, "mov"},
    {BPF_INS_MOVSB, "movsb"},
    {BPF_INS_MOVSH, "movsh"},
    {BPF_INS_ARSH, "arsh"},
    {BPF_INS_ADD64, "add64"},
    {BPF_INS_SUB64, "sub64"},
    {BPF_INS_MUL64, "mul64"},
    {BPF_INS_DIV64, "div64"},
    {BPF_INS_SDIV64, "sdiv64"},
    {BPF_INS_OR64, "or64"},
    {BPF_INS_AND64, "and64"},
    {BPF_INS_LSH64, "lsh64"},
    {BPF_INS_RSH64, "rsh64"},
    {BPF_INS_NEG64, "neg64"},
    {BPF_INS_MOD64, "mod64"},
    {BPF_INS_SMOD64, "smod64"},
    {BPF_INS_XOR64, "xor64"},
    {BPF_INS_MOV64, "mov64"},
    {BPF_INS_MOVSB64, "movsb64"},
    {BPF_INS_MOVSH64, "movsh64"},
    {BPF_INS_MOVSW64, "movsw64"},
    {BPF_INS_ARSH64, "arsh64"},
    {BPF_INS_LE16, "le16"},
    {BPF_INS_LE32, "le32"},
    {BPF_INS_LE64, "le64"},
    {BPF_INS_BE16, "be16"},
    {BPF_INS_BE32, "be32"},
    {BPF_INS_BE64, "be64"},
    {BPF_INS_BSWAP16, "bswap16"},
    {BPF_INS_BSWAP32, "bswap32"},
    {BPF_INS_BSWAP64, "bswap64"},
    {BPF_INS_LDW, "ldw"},
    {BPF_INS_LDH, "ldh"},
    {BPF_INS_LDB, "ldb"},
    {BPF_INS_LDDW, "lddw"},
    {BPF_INS_LDXW, "ldxw"},
    {BPF_INS_LDXH, "ldxh"},
    {BPF_INS_LDXB, "ldxb"},
    {BPF_INS_LDXDW, "ldxdw"},
    {BPF_INS_LDABSW, "ldabsw"},
    {BPF_INS_LDABSH, "ldabsh"},
    {BPF_INS_LDABSB, "ldabsb"},
    {BPF_INS_LDINDW, "ldindw"},
    {BPF_INS_LDINDH, "ldindh"},
    {BPF_INS_LDINDB, "ldindb"},
    {BPF_INS_STW, "stw"},
    {BPF_INS_STH, "sth"},
    {BPF_INS_STB, "stb"},
    {BPF_INS_STDW, "stdw"},
    {BPF_INS_STXW, "stxw"},
    {BPF_INS_STXH, "stxh"},
    {BPF_INS_STXB, "stxb"},
    {BPF_INS_STXDW, "stxdw"},
    {BPF_INS_XADDW, "xaddw"},
    {BPF_INS_XADDDW, "xadddw"},
    {BPF_INS_JA, "ja"},
    {BPF_INS_JEQ, "jeq"},
    {BPF_INS_JGT, "jgt"},
    {BPF_INS_JGE, "jge"},
    {BPF_INS_JSET, "jset"},
    {BPF_INS_JNE, "jne"},
    {BPF_INS_JSGT, "jsgt"},
    {BPF_INS_JSGE, "jsge"},
    {BPF_INS_CALL, "call"},
    {BPF_INS_CALLX, "callx"},
    {BPF_INS_EXIT, "exit"},
    {BPF_INS_JLT, "jlt"},
    {BPF_INS_JLE, "jle"},
    {BPF_INS_JSLT, "jslt"},
    {BPF_INS_JSLE, "jsle"},
    {BPF_INS_JAL, "jal"},
    {BPF_INS_JEQ32, "jeq32"},
    {BPF_INS_JGT32, "jgt32"},
    {BPF_INS_JGE32, "jge32"},
    {BPF_INS_JSET32, "jset32"},
    {BPF_INS_JNE32, "jne32"},
    {BPF_INS_JSGT32, "jsgt32"},
    {BPF_INS_JSGE32, "jsge32"},
    {BPF_INS_JLT32, "jlt32"},
    {BPF_INS_JLE32, "jle32"},
    {BPF_INS_JSLT32, "jslt32"},
    {BPF_INS_JSLE32, "jsle32"},
    {BPF_INS_RET, "ret"},
    {BPF_INS_AADD, "aadd"},
    {BPF_INS_AOR, "aor"},
    {BPF_INS_AAND, "aand"},
    {BPF_INS_AXOR, "axor"},
    {BPF_INS_AFADD, "afadd"},
    {BPF_INS_AFOR, "afor"},
    {BPF_INS_AFAND, "afand"},
    {BPF_INS_AFXOR, "afxor"},
    {BPF_INS_AXCHG64, "axchg64"},
    {BPF_INS_ACMPXCHG64, "acmpxchg64"},
    {BPF_INS_AADD64, "aadd64"},
    {BPF_INS_AOR64, "aor64"},
    {BPF_INS_AAND64, "aand64"},
    {BPF_INS_AXOR64, "axor64"},
    {BPF_INS_AFADD64, "afadd64"},
    {BPF_INS_AFOR64, "afor64"},
    {BPF_INS_AFAND64, "afand64"},
    {BPF_INS_AFXOR64, "afxor64"},
    {BPF_INS_TAX, "tax"},
    {BPF_INS_TXA, "txa"},
};
static const char *expected(const struct row *table, unsigned count, unsigned id)
{
    for (unsigned i=0;i<count;i++) if(table[i].id==id)return table[i].name;
    return NULL;
}
static int equal(const char *a,const char *b) {return a&&b ? strcmp(a,b)==0 : a==b;}
int main(void)
{
    for(unsigned m=0;m<4;m++){
        csh h;
        if(cs_open(CS_ARCH_BPF,(cs_mode)((m&1?CS_MODE_BPF_EXTENDED:CS_MODE_BPF_CLASSIC) |
                    (m&2?CS_MODE_BIG_ENDIAN:CS_MODE_LITTLE_ENDIAN)),&h))return 1;
        for(unsigned i=0;i<=BPF_INS_ENDING+2u;i++){
            unsigned id=i==BPF_INS_ENDING+2u?UINT_MAX:i;
            const char *name=expected(insn,sizeof(insn)/sizeof(*insn),id);
            if(!(m&1))switch(id){
                case BPF_INS_LD:name="ld";break; case BPF_INS_LDX:name="ldx";break;
                case BPF_INS_ST:name="st";break; case BPF_INS_STX:name="stx";break;
            }
            if(!equal(cs_insn_name(h,id),cs_support(CS_SUPPORT_DIET)?NULL:name))return 2;
        }
        for(unsigned i=0;i<=BPF_GRP_ENDING+2u;i++){
            unsigned id=i==BPF_GRP_ENDING+2u?UINT_MAX:i;
            const char *name=expected(group,sizeof(group)/sizeof(*group),id);
            if(!equal(cs_group_name(h,id),cs_support(CS_SUPPORT_DIET)?NULL:name))return 3;
        }
        cs_close(&h);
    }
    puts("OK");return 0;
}
