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
    if (ok && size >= 6 && code[0] == 0x62 && code[4] == 0xc2) {
        cs_insn *bulk = NULL;
        size_t count = cs_disasm(handle, code, size, pc - insn->size, 1, &bulk);
        if (count != 1 || bulk->size != insn->size) return 10;
        if (insn->id != bulk->id) {
#ifdef TEST_OLD_COMPARE
            if (bulk->id != X86_INS_VCMP ||
                insn->id != bulk->id + 1 + (code[insn->size - 1] & 31)) return 11;
            insn->id = bulk->id;
#else
            return 12;
#endif
        }
        cs_free(bulk, count);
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
    const uint8_t vector_opcodes[][2] = {
        {1, 0x58}, {1, 0x59}, {1, 0xdb}, {1, 0xc2}, {3, 0x25},
        {3, 0x44}, {2, 0x4d}, {2, 0xb4}, {2, 0xb5}, {3, 0xbf}
    };
    const uint8_t lengths[] = {1, 4, 5, 6, 7, 12};
    const cs_mode modes[] = {CS_MODE_16, CS_MODE_32, CS_MODE_64};
    for (unsigned mode = 0; mode < 3; ++mode)
        for (unsigned syntax = 0; syntax <= (unsigned)att; ++syntax)
            for (unsigned detail = 0; detail < 2; ++detail) {
                csh handle;
                if (cs_open(CS_ARCH_X86, modes[mode], &handle)) return 4;
                if (syntax && cs_option(handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT)) return 5;
                if (detail && cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON)) return 6;
                cs_insn *insn = cs_malloc(handle);
                if (!insn) return 7;
                for (unsigned op = 0; op < sizeof(vector_opcodes) / sizeof(vector_opcodes[0]); ++op)
                    for (unsigned ext = 0; ext < 16; ++ext)
                        for (unsigned sel = 0; sel < 16; ++sel) {
                            uint8_t raw[] = {
                                0x62, (uint8_t)((ext << 4) | vector_opcodes[op][0]),
                                (uint8_t)(4 | (sel & 3) | (ext << 3) | ((sel & 4) << 5)),
                                (uint8_t)((sel << 4) | (ext & 15)), vector_opcodes[op][1],
                                (uint8_t)(0x80 | ((sel & 1) << 6) | (ext * 7 % 64)),
                                0x80, 0xff, 0x7f, 0x90, 0x31, 0xe8
                            };
                            for (unsigned k = 0; k < sizeof(lengths); ++k)
                                if (inspect(handle, insn, raw, lengths[k],
                                            UINT64_C(0xfffffffffffffff0) + ext, detail != 0, fixed)) return 8;
                        }
                /* This accepted legacy encoding also exercises reduced configurations. */
                const uint8_t legacy[] = {0x31, 0xc0};
                if (inspect(handle, insn, legacy, sizeof(legacy), 0x1000, detail != 0, fixed)) return 9;
                cs_free(insn, 1);
                cs_close(&handle);
            }

    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", attempts, accepted, hash);
    return 0;
}
