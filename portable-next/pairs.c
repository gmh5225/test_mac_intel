#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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
    if (ok && getenv("SHOW_REDUCED_REGISTERS")) {
        for (size_t i = 0; i < size; ++i) fprintf(stderr, "%02x", code[i]);
        fprintf(stderr, " %u %u %s %s\n", (unsigned)insn->id, (unsigned)insn->size, insn->mnemonic, insn->op_str);
    }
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
    static const uint8_t keys[][4] = {
        {2, 1, 0, 16},
        {2, 1, 0, 17},
        {2, 1, 0, 40},
        {2, 1, 0, 41},
        {2, 1, 0, 80},
        {2, 1, 0, 81},
        {2, 1, 0, 82},
        {2, 1, 0, 83},
        {2, 1, 0, 90},
        {2, 1, 0, 91},
        {2, 1, 1, 16},
        {2, 1, 1, 17},
        {2, 1, 1, 40},
        {2, 1, 1, 41},
        {2, 1, 1, 80},
        {2, 1, 1, 81},
        {2, 1, 1, 90},
        {2, 1, 1, 91},
        {2, 1, 1, 110},
        {2, 1, 1, 111},
        {2, 1, 1, 126},
        {2, 1, 1, 127},
        {2, 1, 1, 214},
        {2, 1, 1, 215},
        {2, 1, 1, 230},
        {2, 1, 2, 18},
        {2, 1, 2, 22},
        {2, 1, 2, 44},
        {2, 1, 2, 45},
        {2, 1, 2, 91},
        {2, 1, 2, 111},
        {2, 1, 2, 126},
        {2, 1, 2, 127},
        {2, 1, 2, 230},
        {2, 1, 3, 18},
        {2, 1, 3, 44},
        {2, 1, 3, 45},
        {2, 1, 3, 230},
        {2, 1, 4, 16},
        {2, 1, 4, 17},
        {2, 1, 4, 40},
        {2, 1, 4, 41},
        {2, 1, 4, 80},
        {2, 1, 4, 81},
        {2, 1, 4, 82},
        {2, 1, 4, 83},
        {2, 1, 4, 90},
        {2, 1, 4, 91},
        {2, 1, 5, 16},
        {2, 1, 5, 17},
        {2, 1, 5, 40},
        {2, 1, 5, 41},
        {2, 1, 5, 80},
        {2, 1, 5, 81},
        {2, 1, 5, 90},
        {2, 1, 5, 91},
        {2, 1, 5, 111},
        {2, 1, 5, 127},
        {2, 1, 5, 215},
        {2, 1, 5, 230},
        {2, 1, 6, 18},
        {2, 1, 6, 22},
        {2, 1, 6, 44},
        {2, 1, 6, 45},
        {2, 1, 6, 91},
        {2, 1, 6, 111},
        {2, 1, 6, 127},
        {2, 1, 6, 230},
        {2, 1, 7, 18},
        {2, 1, 7, 44},
        {2, 1, 7, 45},
        {2, 1, 7, 230},
        {3, 1, 0, 16},
        {3, 1, 0, 17},
        {3, 1, 0, 40},
        {3, 1, 0, 41},
        {3, 1, 0, 80},
        {3, 1, 0, 81},
        {3, 1, 0, 82},
        {3, 1, 0, 83},
        {3, 1, 0, 90},
        {3, 1, 0, 91},
        {3, 1, 1, 16},
        {3, 1, 1, 17},
        {3, 1, 1, 40},
        {3, 1, 1, 41},
        {3, 1, 1, 80},
        {3, 1, 1, 81},
        {3, 1, 1, 90},
        {3, 1, 1, 91},
        {3, 1, 1, 110},
        {3, 1, 1, 111},
        {3, 1, 1, 126},
        {3, 1, 1, 127},
        {3, 1, 1, 214},
        {3, 1, 1, 215},
        {3, 1, 1, 230},
        {3, 1, 2, 18},
        {3, 1, 2, 22},
        {3, 1, 2, 44},
        {3, 1, 2, 45},
        {3, 1, 2, 91},
        {3, 1, 2, 111},
        {3, 1, 2, 126},
        {3, 1, 2, 127},
        {3, 1, 2, 230},
        {3, 1, 3, 18},
        {3, 1, 3, 44},
        {3, 1, 3, 45},
        {3, 1, 3, 230},
        {3, 1, 4, 16},
        {3, 1, 4, 17},
        {3, 1, 4, 40},
        {3, 1, 4, 41},
        {3, 1, 4, 80},
        {3, 1, 4, 81},
        {3, 1, 4, 82},
        {3, 1, 4, 83},
        {3, 1, 4, 90},
        {3, 1, 4, 91},
        {3, 1, 5, 16},
        {3, 1, 5, 17},
        {3, 1, 5, 40},
        {3, 1, 5, 41},
        {3, 1, 5, 80},
        {3, 1, 5, 81},
        {3, 1, 5, 90},
        {3, 1, 5, 91},
        {3, 1, 5, 111},
        {3, 1, 5, 127},
        {3, 1, 5, 215},
        {3, 1, 5, 230},
        {3, 1, 6, 18},
        {3, 1, 6, 22},
        {3, 1, 6, 44},
        {3, 1, 6, 45},
        {3, 1, 6, 91},
        {3, 1, 6, 111},
        {3, 1, 6, 127},
        {3, 1, 6, 230},
        {3, 1, 7, 18},
        {3, 1, 7, 44},
        {3, 1, 7, 45},
        {3, 1, 7, 230},
        {3, 1, 8, 16},
        {3, 1, 8, 17},
        {3, 1, 8, 40},
        {3, 1, 8, 41},
        {3, 1, 8, 80},
        {3, 1, 8, 81},
        {3, 1, 8, 82},
        {3, 1, 8, 83},
        {3, 1, 8, 90},
        {3, 1, 8, 91},
        {3, 1, 9, 16},
        {3, 1, 9, 17},
        {3, 1, 9, 40},
        {3, 1, 9, 41},
        {3, 1, 9, 80},
        {3, 1, 9, 81},
        {3, 1, 9, 90},
        {3, 1, 9, 91},
        {3, 1, 9, 110},
        {3, 1, 9, 111},
        {3, 1, 9, 126},
        {3, 1, 9, 127},
        {3, 1, 9, 214},
        {3, 1, 9, 215},
        {3, 1, 9, 230},
        {3, 1, 10, 18},
        {3, 1, 10, 22},
        {3, 1, 10, 44},
        {3, 1, 10, 45},
        {3, 1, 10, 91},
        {3, 1, 10, 111},
        {3, 1, 10, 126},
        {3, 1, 10, 127},
        {3, 1, 10, 230},
        {3, 1, 11, 18},
        {3, 1, 11, 44},
        {3, 1, 11, 45},
        {3, 1, 11, 230},
        {3, 1, 12, 16},
        {3, 1, 12, 17},
        {3, 1, 12, 40},
        {3, 1, 12, 41},
        {3, 1, 12, 80},
        {3, 1, 12, 81},
        {3, 1, 12, 82},
        {3, 1, 12, 83},
        {3, 1, 12, 90},
        {3, 1, 12, 91},
        {3, 1, 13, 16},
        {3, 1, 13, 17},
        {3, 1, 13, 40},
        {3, 1, 13, 41},
        {3, 1, 13, 80},
        {3, 1, 13, 81},
        {3, 1, 13, 90},
        {3, 1, 13, 91},
        {3, 1, 13, 111},
        {3, 1, 13, 127},
        {3, 1, 13, 215},
        {3, 1, 13, 230},
        {3, 1, 14, 18},
        {3, 1, 14, 22},
        {3, 1, 14, 44},
        {3, 1, 14, 45},
        {3, 1, 14, 91},
        {3, 1, 14, 111},
        {3, 1, 14, 127},
        {3, 1, 14, 230},
        {3, 1, 15, 18},
        {3, 1, 15, 44},
        {3, 1, 15, 45},
        {3, 1, 15, 230},
        {3, 2, 1, 19},
        {3, 2, 1, 24},
        {3, 2, 1, 28},
        {3, 2, 1, 29},
        {3, 2, 1, 30},
        {3, 2, 1, 32},
        {3, 2, 1, 33},
        {3, 2, 1, 34},
        {3, 2, 1, 35},
        {3, 2, 1, 36},
        {3, 2, 1, 37},
        {3, 2, 1, 48},
        {3, 2, 1, 49},
        {3, 2, 1, 50},
        {3, 2, 1, 51},
        {3, 2, 1, 52},
        {3, 2, 1, 53},
        {3, 2, 1, 65},
        {3, 2, 1, 88},
        {3, 2, 1, 89},
        {3, 2, 1, 120},
        {3, 2, 1, 121},
        {3, 2, 1, 219},
        {3, 2, 5, 19},
        {3, 2, 5, 24},
        {3, 2, 5, 25},
        {3, 2, 5, 28},
        {3, 2, 5, 29},
        {3, 2, 5, 30},
        {3, 2, 5, 32},
        {3, 2, 5, 33},
        {3, 2, 5, 34},
        {3, 2, 5, 35},
        {3, 2, 5, 36},
        {3, 2, 5, 37},
        {3, 2, 5, 48},
        {3, 2, 5, 49},
        {3, 2, 5, 50},
        {3, 2, 5, 51},
        {3, 2, 5, 52},
        {3, 2, 5, 53},
        {3, 2, 5, 88},
        {3, 2, 5, 89},
        {3, 2, 5, 120},
        {3, 2, 5, 121},
        {3, 2, 7, 204},
        {3, 2, 7, 205},
        {3, 2, 9, 28},
        {3, 2, 9, 29},
        {3, 2, 9, 30},
        {3, 2, 9, 32},
        {3, 2, 9, 33},
        {3, 2, 9, 34},
        {3, 2, 9, 35},
        {3, 2, 9, 36},
        {3, 2, 9, 37},
        {3, 2, 9, 48},
        {3, 2, 9, 49},
        {3, 2, 9, 50},
        {3, 2, 9, 51},
        {3, 2, 9, 52},
        {3, 2, 9, 53},
        {3, 2, 9, 65},
        {3, 2, 9, 219},
        {3, 2, 13, 28},
        {3, 2, 13, 29},
        {3, 2, 13, 30},
        {3, 2, 13, 32},
        {3, 2, 13, 33},
        {3, 2, 13, 34},
        {3, 2, 13, 35},
        {3, 2, 13, 36},
        {3, 2, 13, 37},
        {3, 2, 13, 48},
        {3, 2, 13, 49},
        {3, 2, 13, 50},
        {3, 2, 13, 51},
        {3, 2, 13, 52},
        {3, 2, 13, 53},
    };
    for (unsigned syntax=0;syntax<=(unsigned)att;++syntax) for(unsigned detail=0;detail<2;++detail){
        csh handle=0;
        if(cs_open(CS_ARCH_X86,CS_MODE_64,&handle)!=CS_ERR_OK) return 4;
        if(syntax && cs_option(handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT)!=CS_ERR_OK) return 5;
        if(detail && cs_option(handle,CS_OPT_DETAIL,CS_OPT_ON)!=CS_ERR_OK) return 6;
        cs_insn *insn=cs_malloc(handle);
        if(!insn)return 7;
        for (unsigned i = 0; i < sizeof(keys) / sizeof(keys[0]); ++i) {
            unsigned p = keys[i][0], map = keys[i][1], key = keys[i][2];
            for (unsigned reg = 0; reg < 16; reg += 5)
                for (unsigned rm = 0; rm < (p == 2 ? 8u : 16u); rm += 7) {
                    unsigned ext = (reg / 8) * 4 + rm / 8;
                    uint8_t bytes[8] = {0};
                    bytes[0] = p == 2 ? 0xc5 : 0xc4;
                    bytes[1] = (uint8_t)(map | ((~ext & 7u) << 5));
                    bytes[p - 1] = (uint8_t)(0x78 | (key & 7) |
                        (p == 2 ? ((~ext & 4u) << 5) : ((key & 8) << 4)));
                    bytes[p] = keys[i][3];
                    bytes[p + 1] = (uint8_t)(0xc0 | ((reg & 7) << 3) | (rm & 7));
                    for (unsigned n = p + 1; n <= p + 2; ++n)
                        if (inspect(handle, insn, bytes, n, UINT64_C(0xfffffffffffffff0), detail != 0, fixed)) return 8;
                }
        }
        cs_free(insn, 1);
        cs_close(&handle);
    }
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", attempts, accepted, hash);
    return 0;
}
