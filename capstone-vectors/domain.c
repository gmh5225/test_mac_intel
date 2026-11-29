#include <capstone/capstone.h>
#include <dlfcn.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct decoder {
    __typeof__(cs_open) *open;
    __typeof__(cs_close) *close;
    __typeof__(cs_option) *option;
    __typeof__(cs_disasm_iter) *next;
    __typeof__(cs_errno) *error;
    __typeof__(cs_malloc) *alloc;
    __typeof__(cs_free) *release;
};

static struct decoder load(const char *path)
{
    void *library = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (!library) {
        fprintf(stderr, "%s\n", dlerror());
        exit(2);
    }
    struct decoder d = {dlsym(library, "cs_open"), dlsym(library, "cs_close"),
        dlsym(library, "cs_option"), dlsym(library, "cs_disasm_iter"),
        dlsym(library, "cs_errno"), dlsym(library, "cs_malloc"), dlsym(library, "cs_free")};
    if (!d.open || !d.close || !d.option || !d.next || !d.error || !d.alloc || !d.release)
        exit(2);
    return d;
}

int main(int argc, char **argv)
{
    if (argc != 3) return 2;
    struct decoder d[2] = {load(argv[1]), load(argv[2])};
    unsigned cases = 0, valid = 0;
    const unsigned syntax[] = {CS_OPT_SYNTAX_DEFAULT, CS_OPT_SYNTAX_REAL,
                               CS_OPT_SYNTAX_UNCOMPRESSED_REAL};
    const unsigned ext_modes[] = {0, CS_MODE_RISCV_ZICFISS,
        CS_MODE_RISCV_ZCMP_ZCMT_ZCE, CS_MODE_RISCV_ZICFISS | CS_MODE_RISCV_ZCMP_ZCMT_ZCE};
    for (unsigned ext = 0; ext < sizeof(ext_modes)/sizeof(ext_modes[0]); ++ext)
    for (unsigned bits = 32; bits <= 64; bits += 32)
        for (unsigned style = 0; style < 3; ++style)
            for (unsigned detail = 0; detail <= 1; ++detail) {
                csh h[2]; cs_insn *rec[2]; cs_detail *info[2];
                cs_mode mode = (cs_mode)((bits == 32 ? CS_MODE_RISCV32 : CS_MODE_RISCV64) |
                                         ext_modes[ext] | CS_MODE_RISCV_C | CS_MODE_RISCV_A | CS_MODE_RISCV_FD);
                for (unsigned i = 0; i < 2; ++i) {
                    if (d[i].open(CS_ARCH_RISCV, mode, &h[i]) ||
                        d[i].option(h[i], CS_OPT_SYNTAX, syntax[style]) ||
                        d[i].option(h[i], CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF))
                        return 3;
                    rec[i] = d[i].alloc(h[i]);
                    if (!rec[i]) return 3;
                    info[i] = rec[i]->detail;
                }
                for (unsigned word = 0; word < 65536; ++word) {
                    uint8_t bytes[2] = {(uint8_t)word, (uint8_t)(word >> 8)};
                    uint64_t ip[2] = {0x1000, 0x1000};
                    const uint8_t *p[2] = {bytes, bytes};
                    size_t n[2] = {sizeof bytes, sizeof bytes};
                    bool ok[2];
                    for (unsigned i = 0; i < 2; ++i) {
                        memset(rec[i], 0xa5, sizeof(*rec[i]));
                        rec[i]->detail = info[i];
                        if (info[i]) memset(info[i], 0xa5, sizeof(*info[i]));
                        ok[i] = d[i].next(h[i], &p[i], &n[i], &ip[i], rec[i]);
                        if (rec[i]->detail != info[i]) return 4;
                        rec[i]->detail = NULL;
                    }
                    if (ip[0] != ip[1] || n[0] != n[1] || p[0] != p[1] || ok[0] != ok[1] ||
                        d[0].error(h[0]) != d[1].error(h[1]) ||
                        memcmp(rec[0], rec[1], sizeof(*rec[0])) ||
                        (detail && memcmp(info[0], info[1], sizeof(*info[0])))) {
                        fprintf(stderr, "RV%u syntax=%u detail=%u word=%04x\n",
                                bits, style, detail, word);
                        return 1;
                    }
                    ++cases;
                    valid += ok[0];
                }
                for (unsigned i = 0; i < 2; ++i) {
                    rec[i]->detail = info[i]; d[i].release(rec[i], 1); d[i].close(&h[i]);
                }
            }
    printf("%u %u\n", cases, valid);
    return 0;
}
