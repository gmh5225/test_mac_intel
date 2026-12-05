#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#ifdef FIXED_ITER
extern bool X86_disasmIter32(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);
#define iterate X86_disasmIter32
#else
#define iterate cs_disasm_iter
#endif

static uint64_t digest = UINT64_C(14695981039346656037);
static void add(const void *data, size_t count)
{
    const unsigned char *p = data;
    while (count--)
        digest = (digest ^ *p++) * UINT64_C(1099511628211);
}

int main(void)
{
    static const struct {
        uint8_t length;
        uint8_t bytes[9];
    } forms[] = {
        {8, {0x66,0x0f,0xf5,0x05,0xfe,0xff,0xff,0xff}},
        {4, {0x66,0x0f,0x6f,0x03}},
        {6, {0x66,0x0f,0x7f,0x44,0x24,0x80}},
        {8, {0xf3,0x0f,0x6f,0x85,0x80,0xff,0xff,0xff}},
        {6, {0x66,0x0f,0xf5,0x44,0x58,0x7f}},
        {5, {0x66,0x0f,0x70,0xc8,0xff}},
        {5, {0x66,0x0f,0x71,0xf0,0x10}},
        {5, {0x66,0x0f,0x72,0xd2,0x01}},
        {5, {0x66,0x0f,0x73,0xfb,0x04}},
        {5, {0x66,0x0f,0x71,0xc0,0x02}},
        {5, {0xf3,0x0f,0x70,0xc8,0xff}},
        {5, {0xc5,0xf9,0x72,0xd1,0x08}}
    };
    csh handle;
    if (cs_open(CS_ARCH_X86, CS_MODE_32, &handle) != CS_ERR_OK)
        return 1;
    cs_insn *text = cs_malloc(handle);
    if (!text || text->detail || cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON) != CS_ERR_OK)
        return 2;
    cs_insn *full = cs_malloc(handle);
    if (!full || !full->detail)
        return 3;
    unsigned count = 0, accepted = 0, supported = 0;
    for (unsigned syntax = 0; syntax < 2; ++syntax) {
        cs_err err = cs_option(handle, CS_OPT_SYNTAX, syntax ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL);
        if (syntax && (err == CS_ERR_X86_ATT ||
                       (err == CS_ERR_DIET && cs_support(CS_SUPPORT_DIET))))
            continue;
        if (err != CS_ERR_OK)
            return 4;
        ++supported;
        for (unsigned state = 0; state < 4; ++state) {
            cs_insn *out = state & 1 ? text : full;
            cs_detail *storage = out->detail;
            if (cs_option(handle, CS_OPT_DETAIL, state >= 2 ? CS_OPT_ON : CS_OPT_OFF) != CS_ERR_OK)
                return 5;
            for (size_t i = 0; i < sizeof(forms) / sizeof(forms[0]); ++i)
                for (size_t n = 0; n <= forms[i].length; ++n) {
                    const uint8_t *code = forms[i].bytes;
                    const uint8_t *begin = code;
                    size_t left = n;
                    uint64_t ip = UINT64_C(0xfffffffe);
                    memset(out, 0xa5, sizeof(*out));
                    out->detail = storage;
                    if (storage)
                        memset(storage, 0x5a, sizeof(*storage));
                    const bool ok = iterate(handle, &code, &left, &ip, out);
                    if (out->detail != storage || code != begin + (n - left) ||
                        ip != UINT64_C(0xfffffffe) + n - left ||
                        (ok && (!out->size || out->size != n-left)))
                        return 6;
                    ++count;
                    accepted += ok;
                    add(&ok, sizeof(ok));
                    add(&left, sizeof(left));
                    add(&ip, sizeof(ip));
                    out->detail = NULL;
                    add(out, sizeof(*out));
                    out->detail = storage;
                    if (storage) {
                        if (state < 2) {
                            const unsigned char *bytes = (const unsigned char *)storage;
                            for (size_t j = 0; j < sizeof(*storage); ++j)
                                if (bytes[j] != 0x5a)
                                    return 7;
                        }
                        add(storage, sizeof(*storage));
                    }
                }
        }
    }
    cs_free(text, 1);
    cs_free(full, 1);
    cs_close(&handle);
    printf("%u %u %u %" PRIu64 "\n", count, accepted, supported, digest);
    return supported && count ? 0 : 8;
}
