#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint64_t hash, records, accepted, details, synthetic;
} totals;

static void digest(totals *t, const void *data, size_t len)
{
    const unsigned char *p = (const unsigned char *)data;
    uint64_t h = t->hash;
    while (len >= 8) {
        uint64_t word;
        memcpy(&word, p, 8);
        h = (h ^ word) * UINT64_C(0x9e3779b185ebca87);
        h = (h << 29) | (h >> 35);
        p += 8;
        len -= 8;
    }
    while (len--) h = (h ^ *p++) * UINT64_C(0x100000001b3);
    t->hash = h;
}

static size_t record(csh handle, const uint8_t *input, size_t length,
                     uint64_t address, unsigned seed, int detail, totals *t)
{
    cs_insn insn;
    cs_detail info;
    const uint8_t *cursor = input;
    uint64_t ip = address;
    size_t left = length;
    memset(&insn, seed & 255, sizeof(insn));
    memset(&info, seed & 255, sizeof(info));
    insn.detail = &info;
    bool ok = cs_disasm_iter(handle, &cursor, &left, &ip, &insn);
    cs_err error = cs_errno(handle);
    if (insn.detail != &info || left > length || cursor != input + (length - left) ||
        (ok && length == left)) exit(4);
    uint64_t meta[] = {address, length, length - left, ip, ok, error};
    digest(t, meta, sizeof(meta));
    insn.detail = NULL;
    digest(t, &insn, sizeof(insn));
    digest(t, &info, sizeof(info));
    if (ok && detail) {
        cs_regs reads = {0}, writes = {0};
        uint8_t nr = 0, nw = 0;
        insn.detail = &info;
        error = cs_regs_access(handle, &insn, reads, &nr, writes, &nw);
        digest(t, &error, sizeof(error));
        digest(t, &nr, 1);
        digest(t, &nw, 1);
        digest(t, reads, sizeof(reads));
        digest(t, writes, sizeof(writes));
        ++t->details;
    }
    ++t->records;
    t->accepted += ok;
    return ok ? length - left : 0;
}

int main(int argc, char **argv)
{
    if (argc != 2) return 2;
    FILE *f = fopen(argv[1], "rb");
    if (!f || fseek(f, 0, SEEK_END)) return 2;
    long count = ftell(f);
    if (count != 16896 || fseek(f, 0, SEEK_SET)) return 2;
    uint8_t *data = (uint8_t *)malloc((size_t)count);
    if (!data || fread(data, 1, (size_t)count, f) != (size_t)count) return 2;
    fclose(f);
    const unsigned ext = CS_MODE_RISCV_C | CS_MODE_RISCV_A | CS_MODE_RISCV_FD;
    const unsigned modes[] = { CS_MODE_RISCV32 | ext, CS_MODE_RISCV64 | ext };
    const unsigned details[] = { CS_OPT_OFF, CS_OPT_ON, CS_OPT_ON | CS_OPT_DETAIL_REAL,
                                 CS_OPT_ON | CS_OPT_DETAIL_UNCOMPRESSED_REAL };
    const unsigned syntaxes[] = { CS_OPT_SYNTAX_DEFAULT, CS_OPT_SYNTAX_REAL,
                                  CS_OPT_SYNTAX_UNCOMPRESSED_REAL, CS_OPT_SYNTAX_NOREGNAME };
    totals t = {UINT64_C(0xcbf29ce484222325), 0, 0, 0, 0};
    for (unsigned m = 0; m < 2; ++m)
    for (unsigned s = 0; s < 4; ++s)
    for (unsigned dt = 0; dt < 4; ++dt)
    for (unsigned text = 0; text < 2; ++text) {
        const unsigned detail = details[dt];
        csh h = 0;
        if (cs_open(CS_ARCH_RISCV, (cs_mode)modes[m], &h) != CS_ERR_OK ||
            cs_option(h, CS_OPT_SYNTAX, syntaxes[s]) != CS_ERR_OK ||
            cs_option(h, CS_OPT_DETAIL, detail) != CS_ERR_OK ||
            cs_option(h, CS_OPT_TEXT, text ? CS_OPT_ON : CS_OPT_OFF) != CS_ERR_OK) return 3;
        for (size_t off = 0; off < (size_t)count;) {
            size_t used = record(h, data + off, (size_t)count - off, 7952 + off,
                                 (unsigned)off, detail, &t);
            off += used ? used : 2;
        }
        for (unsigned i = 0; i < 257; ++i) {
            uint32_t v = UINT32_C(0x9e3779b9) * (i + 1);
            uint8_t bytes[] = {(uint8_t)v, (uint8_t)(v >> 8), (uint8_t)(v >> 16), (uint8_t)(v >> 24)};
            for (size_t n = 0; n <= 4; ++n) {
                record(h, bytes, n, UINT64_C(0xfffffff0) + i, i, detail, &t);
                ++t.synthetic;
            }
        }
        if (cs_close(&h) != CS_ERR_OK) return 3;
    }
    free(data);
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",
           t.records, t.accepted, t.details, t.synthetic, t.hash);
    return t.synthetic != 64 * 257 * 5 || t.records <= t.synthetic || !t.details;
}
