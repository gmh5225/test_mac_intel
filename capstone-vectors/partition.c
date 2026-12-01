#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <capstone/capstone.h>

extern uint32_t X86_readPublicVex2Scan32(const uint8_t *code, size_t size);

int main(int argc, char **argv)
{
    if (argc != 3) return 2;
    FILE *input = fopen(argv[1], "rb"), *index = fopen(argv[2], "r");
    if (!input || !index || fseek(input, 0, SEEK_END)) return 3;
    const long length = ftell(input);
    if (length <= 0 || fseek(input, 0, SEEK_SET)) return 3;
    uint8_t *bytes = malloc((size_t)length);
    if (!bytes || fread(bytes, 1, (size_t)length, input) != (size_t)length) return 3;
    csh handle;
    if (cs_open(CS_ARCH_X86, CS_MODE_32, &handle) ||
        cs_option(handle, CS_OPT_TEXT, CS_OPT_OFF)) return 4;
    cs_insn *insn = cs_malloc(handle);
    if (!insn) return 4;
    uint64_t off, size, ip;
    while (fscanf(index, "%"SCNu64" %"SCNu64" %"SCNu64, &off, &size, &ip) == 3) {
        if (off > (uint64_t)length || size > (uint64_t)length - off || size == 0) return 5;
        const uint8_t *cursor = bytes + off;
        size_t left = (size_t)size;
        printf("extent %"PRIu64" %"PRIu64" %"PRIu64"\n", off,size,ip);
        while (left) {
            const uint8_t *start = cursor;
            const uint64_t address = ip;
            uint32_t plan = *start == 0xc5 ? X86_readPublicVex2Scan32(start, left) : 0;
            if (!cs_disasm_iter(handle, &cursor, &left, &ip, insn) ||
                (plan && (insn->size != (plan & 255) || insn->id != (plan >> 8)))) return 6;
            printf("%u %td %u %"PRIu64"\n", plan != 0, start-bytes, insn->size, address);
        }
    }
    cs_free(insn,1);
    cs_close(&handle);
    free(bytes);
    return fclose(input) || fclose(index);
}

