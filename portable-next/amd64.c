#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#ifdef TEST_PRIVATE
extern bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);
#endif
static uint64_t hash = UINT64_C(14695981039346656037), attempts, accepted;

static void record(const void *data, size_t size)
{
    const uint8_t *bytes = (const uint8_t *)data;
    for (size_t i = 0; i < size; ++i) {
        hash ^= bytes[i];
        hash *= UINT64_C(1099511628211);
    }
}

static int inspect(csh handle, cs_insn *insn, const uint8_t *code, size_t size, uint64_t pc,
                   bool detail, bool fixed)
{
    cs_detail *storage = insn->detail;
    memset(insn, 0xa5, sizeof(*insn));
    insn->detail = storage;
    insn->is_alias = insn->usesAliasDetails = insn->illegal = false;
    if (storage) memset(storage, 0xa5, sizeof(*storage));
    const uint8_t *p = code;
    size_t left = size;
    bool ok;
#ifdef TEST_PRIVATE
    if (fixed) ok = X86_disasmIterText(handle, &p, &left, &pc, insn);
    else
#endif
    ok = cs_disasm_iter(handle, &p, &left, &pc, insn);
    ++attempts;
    accepted += ok;
    if (p < code || p > code + size || left != size - (size_t)(p - code) ||
        (ok ? (p == code || insn->size != (size_t)(p - code)) : p != code)) return 1;
    record(&ok, sizeof(ok));
    record(&left, sizeof(left));
    record(&pc, sizeof(pc));
    if (insn->detail != storage) return 2;
    insn->detail = NULL;
    record(insn, sizeof(*insn));
    insn->detail = storage;
    if (detail && storage) {
        record(storage, sizeof(*storage));
        if (ok && !cs_support(CS_SUPPORT_DIET)) {
            cs_regs read = {0}, write = {0};
            uint8_t nr = 0, nw = 0;
            cs_err err = cs_regs_access(handle, insn, read, &nr, write, &nw);
            record(&err, sizeof(err));
            record(&nr, sizeof(nr));
            record(&nw, sizeof(nw));
            record(read, sizeof(read));
            record(write, sizeof(write));
        }
    }
    return 0;
}
int main(int argc, char **argv)
{
    bool att = argc > 1 && argv[1][0] == '2';
#ifdef TEST_PRIVATE
    bool fixed = argc > 2 && argv[2][0] == '1';
#else
    bool fixed = false;
#endif
    const uint8_t ops[]={0x00,0x01,0x02,0x03,0x20,0x39,0x63,0x69,0x80,0x81,0x83,0x84,0x85,0x86,0x87,0x88,0x89,0x8a,0x8b,0x8d,0xb6,0xbe,0xc1,0xc6,0xc7,0xff};
    const size_t sizes[]={1,2,3,5,8,12};
    for (unsigned syntax=0;syntax<=(unsigned)att;++syntax) for(unsigned detail=0;detail<2;++detail){
        csh handle=0;
        if(cs_open(CS_ARCH_X86,CS_MODE_64,&handle)!=CS_ERR_OK) return 4;
        if(syntax && cs_option(handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT)!=CS_ERR_OK) return 5;
        if(detail && cs_option(handle,CS_OPT_DETAIL,CS_OPT_ON)!=CS_ERR_OK) return 6;
        cs_insn *insn=cs_malloc(handle);
        if(!insn)return 7;
        for(unsigned op=0;op<sizeof(ops);++op)
            for(unsigned prefix=0;prefix<4;++prefix)
                for(unsigned mr=0;mr<256;++mr){
                    uint8_t raw[12]={0,0,0x55,0x80,0xff,0,0x7f,0x35,0xa5,0xff,0x6c,0x20};
                    const uint8_t lead[]={0,0x47,0x4f,0x0f};
                    const unsigned esc=prefix!=0;
                    if(esc) raw[0]=lead[prefix];
                    raw[esc]=ops[op];raw[esc+1]=(uint8_t)mr;
                    for(unsigned k=0;k<sizeof(sizes)/sizeof(sizes[0]);++k)
                        if(inspect(handle,insn,raw,sizes[k],UINT64_C(0xfffffffffffffff0)+mr,detail!=0,fixed))return 8;
                }
        cs_free(insn, 1);
        cs_close(&handle);
    }
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", attempts, accepted, hash);
    return 0;
}
