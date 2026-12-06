#include <capstone/capstone.h>
#include <stdint.h>

int main(void)
{
    const uint8_t code[] = { 0x66, 0x0f, 0xfd, 0xc1, 0xc5, 0xfd, 0xfd, 0xc1 };
    csh handle;
    if (cs_open(CS_ARCH_X86, CS_MODE_32, &handle) ||
        cs_option(handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT) ||
        cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON))
        return 1;
    cs_insn *insn = cs_malloc(handle);
    const uint8_t *next = code;
    size_t left = sizeof(code);
    uint64_t address = 0;
    unsigned count = 0;
    while (cs_disasm_iter(handle, &next, &left, &address, insn))
        ++count;
    cs_free(insn, 1);
    return cs_close(&handle) || count != 2;
}

