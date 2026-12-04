#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

static uint64_t fold(uint64_t h, const void *address, size_t length)
{
    const uint8_t *p = address;
    for (size_t i = 0; i < length; ++i)
        h = (h ^ p[i]) * UINT64_C(1099511628211);
    return h;
}

int main(void)
{
    uint64_t checksum = 1;
    unsigned trials = 0, decoded = 0;
    for (unsigned bits = 0; bits < 2; ++bits) {
        csh h;
        if (cs_open(CS_ARCH_X86, bits ? CS_MODE_64 : CS_MODE_32, &h))
            return 1;
        for (unsigned detail = 0; detail < 2; ++detail) {
            if (cs_option(h, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF))
                return 2;
            for (unsigned triple = 0; triple < 2; ++triple)
                for (unsigned l = 0; l < 2; ++l)
                    for (unsigned mode = 0; mode < 4; ++mode) {
                        uint8_t code[12] = {0};
                        size_t i = 0;
                        code[i++] = triple ? 0xc4 : 0xc5;
                        if (triple) code[i++] = 0xe1;
                        code[i++] = (triple ? 0x78 : 0xf8) | (l << 2);
                        code[i++] = 0x58;
                        code[i++] = (mode << 6) | 0x08;
                        code[i++] = 0xe3;
                        code[i++] = 0xcd;
                        code[i++] = 0xab;
                        code[i++] = 0x55;
                        for (size_t size = 1; size <= i; ++size) {
                            cs_insn record;
                            cs_detail operands;
                            memset(&record, 0xa5, sizeof(record));
                            memset(&operands, 0x5a, sizeof(operands));
                            record.detail = &operands;
                            const uint8_t *cursor = code;
                            uint64_t address = UINT64_C(0x12345678);
                            size_t left = size;
                            bool ok = cs_disasm_iter(h, &cursor, &left, &address, &record);
                            if (record.detail != &operands || (size_t)(cursor-code) != size-left) return 3;
                            record.detail = NULL;
                            checksum = fold(checksum, &record, sizeof(record));
                            checksum = fold(checksum, &operands, sizeof(operands));
                            checksum = fold(checksum, &address, sizeof(address));
                            ++trials;
                            decoded += ok;
                        }
                    }
        }
        cs_close(&h);
    }
    printf("%u %u %" PRIu64 "\n", trials, decoded, checksum);
    return 0;
}
