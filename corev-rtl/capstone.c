#include <capstone/capstone.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    if (argc != 2)
        return 1;
    csh handle;
    cs_mode mode = (cs_mode)(CS_MODE_RISCV32 | (atoi(argv[1]) ? CS_MODE_RISCV_COREV : 0));
    if (cs_open(CS_ARCH_RISCV, mode, &handle) != CS_ERR_OK ||
        cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON) != CS_ERR_OK)
        return 2;
    cs_insn *insn = cs_malloc(handle);
    if (!insn)
        return 3;
    unsigned word;
    while (scanf("%x", &word) == 1) {
        uint8_t bytes[] = {(uint8_t)word, (uint8_t)(word >> 8), (uint8_t)(word >> 16), (uint8_t)(word >> 24)};
        const uint8_t *cursor = bytes;
        uint64_t address = 0x1000;
        size_t size = sizeof(bytes);
        bool ok = cs_disasm_iter(handle, &cursor, &size, &address, insn);
        if (size != (ok ? 0 : 4) || address != (ok ? 0x1004 : 0x1000) || cursor != bytes + (ok ? 4 : 0))
            return 4;
        printf("%08x %u\n", word, (unsigned)ok);
    }
    cs_free(insn, 1);
    cs_close(&handle);
    return 0;
}

