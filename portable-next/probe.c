#include <capstone/capstone.h>

extern bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);

int main(int argc, char **argv)
{
    csh handle;
    if (cs_open(CS_ARCH_X86, CS_MODE_32, &handle))
        return 1;
    if (cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON)) {
        cs_close(&handle);
        return 2;
    }
    cs_insn *insn = cs_malloc(handle);
    if (!insn) {
        cs_close(&handle);
        return 3;
    }
    const uint8_t bytes[] = {0x0f, 0x01, 0xf9};
    const uint8_t *cursor = bytes;
    uint64_t pc = 0;
    size_t left = sizeof(bytes);
    bool ok = X86_disasmIterText(handle, &cursor, &left, &pc, insn);
    ok = ok && !left && insn->id == X86_INS_RDTSCP && insn->detail->regs_write_count == 3 &&
         insn->detail->regs_write[0] == X86_REG_EAX && insn->detail->regs_write[1] == X86_REG_ECX &&
         insn->detail->regs_write[2] == X86_REG_EDX;
    const uint8_t vector[] = {0xc5, 0xf8, 0x77};
    cursor=vector;
    left=sizeof(vector);
    if (ok && X86_disasmIterText(handle, &cursor, &left, &pc, insn)) {
        const unsigned expected = argc > 1 ? 16 : 8;
        ok = !left && insn->id == X86_INS_VZEROUPPER && insn->detail->regs_write_count == expected;
    } else {
        ok = false;
    }
    cs_free(insn, 1);
    cs_close(&handle);
    return ok ? 0 : 4;
}
