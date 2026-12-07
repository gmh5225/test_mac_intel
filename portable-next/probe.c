#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <valgrind/callgrind.h>

int main(int argc, char **argv)
{
    if (argc != 4)
        return 2;
    FILE *input = fopen(argv[1], "rb");
    if (!input || fseek(input, 0, SEEK_END))
        return 2;
    long extent = ftell(input);
    if (extent <= 0 || fseek(input, 0, SEEK_SET))
        return 2;
    uint8_t *bytes = malloc((size_t)extent);
    if (!bytes || fread(bytes, 1, (size_t)extent, input) != (size_t)extent || fclose(input))
        return 2;

    csh handle;
    const bool detail = argv[3][0] == '1';
    if (cs_open(CS_ARCH_PPC, CS_MODE_64 | CS_MODE_LITTLE_ENDIAN, &handle) ||
        cs_option(handle, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF) ||
        cs_option(handle, CS_OPT_SKIPDATA, CS_OPT_ON))
        return 2;
    cs_insn *record = cs_malloc(handle);
    if (!record)
        return 2;
    uint64_t count = 0, checksum = 0;
    const uint64_t origin = strtoull(argv[2], NULL, 10);
    CALLGRIND_START_INSTRUMENTATION;
    for (unsigned replica = 0; replica < 3; ++replica) {
        uint64_t address = origin;
        const uint8_t *code = bytes;
        size_t left = (size_t)extent;
        while (left && cs_disasm_iter(handle, &code, &left, &address, record)) {
            ++count;
            checksum = checksum * 31 + record->id + (unsigned char)record->mnemonic[0];
            if (detail && record->id) {
                const cs_ppc *ppc = &record->detail->ppc;
                checksum += ppc->bc.bi + ppc->op_count;
                for (unsigned i = 0; i < ppc->op_count; ++i)
                    checksum = checksum * 17 + ppc->operands[i].type + ppc->operands[i].access;
            }
        }
        if (left)
            return 3;
    }
    CALLGRIND_STOP_INSTRUMENTATION;
    printf("%" PRIu64 " %" PRIu64 "\n", count, checksum);
    cs_free(record, 1);
    cs_close(&handle);
    free(bytes);
    return count ? 0 : 3;
}
