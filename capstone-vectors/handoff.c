#include <capstone/capstone.h>
#include <stddef.h>
#include <stdint.h>

static unsigned calls[2];
#ifdef RECORD_ROUTE
struct cs_struct;
#define TRACE_RECORD(BITS,SLOT) \
extern bool __real_X86_decodeFixedRecord##BITS(struct cs_struct *, const uint8_t *, size_t, cs_insn *, uint16_t *); \
bool __wrap_X86_decodeFixedRecord##BITS(struct cs_struct *h,const uint8_t *p,size_t n,cs_insn *i,uint16_t *l) \
{ ++calls[SLOT];return __real_X86_decodeFixedRecord##BITS(h,p,n,i,l); }
TRACE_RECORD(32,0)
TRACE_RECORD(64,1)
#else
#define TRACE_ITER(NAME,SLOT) \
extern bool __real_##NAME(csh,const uint8_t **,size_t *,uint64_t *,cs_insn *); \
bool __wrap_##NAME(csh h,const uint8_t **p,size_t *n,uint64_t *ip,cs_insn *i) \
{ ++calls[SLOT];return __real_##NAME(h,p,n,ip,i); }
TRACE_ITER(X86_disasmIter32,0)
TRACE_ITER(X86_disasmIterText,1)
#endif

static int step(csh h, cs_mode mode, bool text, cs_insn *insn)
{
    unsigned before[2] = { calls[0], calls[1] };
    const uint8_t code[] = { 0x90 };
    const uint8_t *p = code;
    size_t n = 0;
    uint64_t ip = UINT64_MAX;
    if (cs_disasm_iter(h, &p, &n, &ip, insn) || n || p != code ||
        calls[0] != before[0] || calls[1] != before[1])
        return -1;
    n = 1;
    if (!cs_disasm_iter(h, &p, &n, &ip, insn) || n || ip || p != code + 1)
        return -2;
#ifdef PUBLIC_HANDOFF
    if (text && (mode == CS_MODE_32 || mode == CS_MODE_64)) {
#ifdef SPLIT_ROUTE
        ++before[mode == CS_MODE_64];
#else
        ++before[0];
#endif
    }
#endif
    return calls[0] == before[0] && calls[1] == before[1] ? 0 : -3;
}

int public_reader_handoffs(void)
{
    csh h;
    if (cs_open(CS_ARCH_X86, CS_MODE_64, &h) ||
        cs_option(h, CS_OPT_DETAIL, CS_OPT_ON))
        return -4;
    cs_insn *insn = cs_malloc(h);
    if (!insn || step(h, CS_MODE_64, true, insn))
        return -5;
    const cs_mode modes[] = { CS_MODE_32, CS_MODE_64, CS_MODE_16,
        CS_MODE_32 | CS_MODE_X86_AMD, CS_MODE_64, CS_MODE_32 };
    for (unsigned i = 0; i < sizeof(modes) / sizeof(*modes); ++i) {
        for (unsigned text = 0; text != 2; ++text) {
            for (unsigned detail = 0; detail != 2; ++detail) {
                if (cs_option(h, CS_OPT_TEXT, text ? CS_OPT_ON : CS_OPT_OFF) ||
                    cs_option(h, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF) ||
                    cs_option(h, CS_OPT_MODE, modes[i]) != CS_ERR_OK ||
                    step(h, modes[i], text, insn))
                    return -6;
                if (cs_option(h, CS_OPT_MODE, CS_MODE_X86_INTEL | CS_MODE_X86_AMD) == CS_ERR_OK ||
                    step(h, modes[i], text, insn))
                    return -7;
            }
        }
    }
    cs_free(insn, 1);
    if (cs_close(&h))
        return -8;
    return calls[0] + calls[1];
}
