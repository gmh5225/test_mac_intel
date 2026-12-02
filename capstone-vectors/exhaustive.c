#include <capstone/capstone.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int check(const cs_insn *insn, unsigned value, size_t length)
{
    char expected[16];
    snprintf(expected, sizeof(expected), value <= 9 ? "$%u" : "$0x%x", value);
    const char *token = strstr(insn->op_str, expected);
    const size_t count = strlen(expected);
    if (!token || (token[count] && token[count] != ',') || insn->size != length)
        return 1;
    const cs_x86 *detail = &insn->detail->x86;
    for (unsigned i = 0; i < detail->op_count; ++i)
        if (detail->operands[i].type == X86_OP_IMM && detail->operands[i].imm == value)
            return 0;
    return 1;
}

int main(void)
{
    const cs_mode modes[] = { CS_MODE_16, CS_MODE_32, CS_MODE_64 };
    const uint8_t opcodes[] = { 0xe4, 0xe5, 0xe6, 0xe7, 0xcd, 0xc2, 0xca };
    unsigned checked = 0;
    for (unsigned m = 0; m < 3; ++m) {
        csh handle;
        if (cs_open(CS_ARCH_X86, modes[m], &handle) != CS_ERR_OK ||
            cs_option(handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT) != CS_ERR_OK ||
            cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON) != CS_ERR_OK)
            return 2;
        cs_insn *insn = cs_malloc(handle);
        if (!insn)
            return 2;
        for (size_t i = 0; i < sizeof(opcodes); ++i) {
            size_t length = i < 5 ? 2 : 3;
            unsigned limit = i < 5 ? 256 : 65536;
            for (unsigned value = 0; value < limit; ++value) {
                uint8_t bytes[] = { opcodes[i], (uint8_t)value, (uint8_t)(value >> 8) };
                const uint8_t *cursor = bytes;
                uint64_t address = 0x1000;
                size_t left = length;
                if (!cs_disasm_iter(handle, &cursor, &left, &address, insn) ||
                    left || cursor != bytes + length || address != 0x1000 + length ||
                    check(insn, value, length)) {
                    fprintf(stderr, "mode %u opcode %02x immediate %x text %s\n",
                            (unsigned)modes[m], (unsigned)opcodes[i], value, insn->op_str);
                    return 1;
                }
                ++checked;
            }
        }
        cs_free(insn, 1);
        cs_close(&handle);
    }
    printf("%u\n", checked);
    return checked != 397056;
}

