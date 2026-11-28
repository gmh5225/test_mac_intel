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
    const cs_mode modes[] = {CS_MODE_16, CS_MODE_32, CS_MODE_64};
    const uint64_t targets[] = {0,1,9,10,15,16,255,256,0xfff,0x1000,0xffff,
        0x10000,0xfffff,0x100000,0xffffff,0x1000000,0xfffffff,0x10000000,
        0x7fffffff,0x80000000,UINT32_MAX,UINT64_C(0x100000000),UINT64_MAX};
    for (int mode = 0; mode < 3; ++mode) for (int syntax = 0; syntax <= (int)att; ++syntax)
    for (int detail = 0; detail <= 1; ++detail) {
        csh handle;
        if (cs_open(CS_ARCH_X86, modes[mode], &handle)) return 3;
        if (syntax && cs_option(handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT)) return 4;
        if (cs_option(handle, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF)) return 5;
        cs_insn *insn = cs_malloc(handle);
        if (!insn) return 6;
        for (unsigned j = 0; j < 35; ++j) {
            unsigned off = j >= 19 ? 2 : 1;
            unsigned width = j >= 17 ? (mode == 0 ? 2 : 4) : 1;
            uint8_t raw[6] = {0};
            if (j >= 19) { raw[0] = 0x0f; raw[1] = (uint8_t)(0x80 + j - 19); }
            else if (j >= 17) raw[0] = (uint8_t)(0xe8 + j - 17);
            else raw[0] = j == 0 ? 0xeb : (uint8_t)(0x70 + j - 1);
            int64_t top = INT64_C(1) << (8 * width - 1);
            const int64_t offsets[] = {-top,-1,0,1,top-1};
            for (unsigned a = 0; a < sizeof(offsets)/sizeof(*offsets); ++a) {
                uint64_t delta = (uint64_t)offsets[a];
                for (unsigned i = 0; i < width; ++i) raw[off + i] = (uint8_t)(delta >> (8*i));
                for (size_t k = 0; k < sizeof(targets)/sizeof(*targets); ++k) {
                    uint64_t pc = targets[k] - (off + width) - delta;
                    if (inspect(handle, insn, raw, off + width, pc, detail != 0, fixed)) return 7;
                }
                for (size_t n = 1; n < off + width; ++n)
                    if (inspect(handle, insn, raw, n, UINT64_MAX - n, detail != 0, fixed)) return 8;
            }
        }
        cs_free(insn, 1);
        cs_close(&handle);
    }
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", attempts, accepted, hash);
    return 0;
}
