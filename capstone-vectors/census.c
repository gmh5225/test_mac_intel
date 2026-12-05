#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern uint32_t X86_readPackedScanRecord(cs_mode, const uint8_t *, size_t);

int main(int argc, char **argv)
{
    if (argc != 4) return 1;
    const cs_mode mode = atoi(argv[1]) == 32 ? CS_MODE_32 : CS_MODE_64;
    const uint64_t start_ip = strtoull(argv[3], NULL, 10);
    FILE *file = fopen(argv[2], "rb");
    if (!file || fseek(file, 0, SEEK_END) || ftell(file) <= 0) return 2;
    size_t bytes = (size_t)ftell(file);
    rewind(file);
    uint8_t *input = malloc(bytes);
    if (!input || fread(input, 1, bytes, file) != bytes) return 3;
    fclose(file);
    csh handle;
    if (cs_open(CS_ARCH_X86, mode, &handle)) return 4;
    cs_insn *insn = cs_malloc(handle);
    if (!insn) return 5;
    uint64_t ip = start_ip, hash = UINT64_C(0xcbf29ce484222325);
    size_t left = bytes, hits = 0, valid = 0, rejected = 0;
    const uint8_t *pc = input;
    while (left) {
        const uint8_t *old = pc;
        size_t previous_left = left;
        uint32_t word = X86_readPackedScanRecord(mode, pc, left);
        bool ok = cs_disasm_iter(handle, &pc, &left, &ip, insn);
        if (word && (!ok || (word >> 8) != insn->id || (uint8_t)word != insn->size)) return 6;
        if (ok) {
            if (!insn->size || pc != old + insn->size || left + insn->size != previous_left) return 7;
            ++valid;
        } else {
            if (pc != old || left != previous_left) return 8;
            ++rejected; ++ip; ++pc; --left;
        }
        size_t n = (size_t)(pc - old), offset = (size_t)(old - input);
        hash = (hash ^ ((offset << 5) | (n << 1) | ok)) * UINT64_C(1099511628211);
        if (word) { ++hits; continue; }
        printf("%s\t", ok ? insn->mnemonic : "<rejected>");
        for (size_t i = 0; i < n; ++i) printf("%02x", old[i]);
        putchar('\n');
    }
    hash = ((UINT64_C(0xcbf29ce484222325) ^ start_ip) * UINT64_C(1099511628211) ^ hash) * UINT64_C(1099511628211);
    printf("TOTAL\t%zu %zu %zu %" PRIu64 "\n", valid, rejected, hits, hash);
    cs_free(insn, 1);
    cs_close(&handle);
    free(input);
    return 0;
}

