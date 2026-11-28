#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv)
{
    unsigned char code[16];
    if (argc != 3) return 1;
    FILE *image = fopen(argv[1], "rb");
    unsigned long offset = strtoul(argv[2], NULL, 0);
    if (!image || fseek(image, (long)offset, SEEK_SET) ||
        fread(code, 1, sizeof(code), image) != sizeof(code)) return 2;
    fclose(image);
    for (unsigned syntax = 0; syntax < 2; ++syntax) {
        csh handle;
        if (cs_open(CS_ARCH_X86, CS_MODE_16, &handle) ||
            cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON) ||
            cs_option(handle, CS_OPT_SYNTAX, syntax ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL)) return 3;
        uint64_t address = 0x100 + offset;
        size_t size = sizeof(code);
        const uint8_t *p = code;
        cs_insn *insn = cs_malloc(handle);
        if (!insn) return 4;
        for (unsigned i = 0; i < 2; ++i) {
            if (!cs_disasm_iter(handle, &p, &size, &address, insn)) return 5;
            if (insn->id != (i == 0 ? X86_INS_LODSB : X86_INS_CMP) || insn->size != 2) return 6;
            cs_regs reads, writes;
            uint8_t nr = 0, nw = 0;
            if (cs_regs_access(handle, insn, reads, &nr, writes, &nw)) return 7;
            printf("%u\t%" PRIu64 "\t%s\t%s\t", syntax, insn->address, insn->mnemonic, insn->op_str);
            for (unsigned j = 0; j < nr; ++j) printf("%s%s", j ? "," : "", cs_reg_name(handle, reads[j]));
            putchar('\t');
            for (unsigned j = 0; j < nw; ++j) printf("%s%s", j ? "," : "", cs_reg_name(handle, writes[j]));
            putchar('\n');
        }
        cs_free(insn, 1);
        cs_close(&handle);
    }
    return 0;
}
