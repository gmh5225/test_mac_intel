#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

struct cs_struct;
extern bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);
extern __attribute__((preserve_most)) bool __real_cs_decode_full_insn(
    struct cs_struct *, const uint8_t *, size_t, cs_insn *, uint16_t *, bool);

static unsigned misses;

__attribute__((preserve_most)) bool __wrap_cs_decode_full_insn(
    struct cs_struct *handle, const uint8_t *code, size_t size, cs_insn *insn,
    uint16_t *length, bool batch)
{
    ++misses;
    return __real_cs_decode_full_insn(handle, code, size, insn, length, batch);
}

static bool is_prefix(uint8_t opcode)
{
    if (opcode >= 0x40 && opcode <= 0x4f)
        return true;
    switch (opcode) {
    case 0x26: case 0x2e: case 0x36: case 0x3e: case 0x64: case 0x65:
    case 0x66: case 0x67: case 0xf0: case 0xf2: case 0xf3:
        return true;
    default:
        return false;
    }
}

static const char *family(const cs_insn *insn)
{
    const uint8_t *opcode = insn->bytes;
    const uint8_t *end = opcode + insn->size;
    while (opcode != end && is_prefix(*opcode))
        ++opcode;
    if (end - opcode <= 1)
        return "legacy";
    {
        if (*opcode == 0xc5)
            return "vex2";
        if (*opcode == 0xc4)
            return "vex3";
        if (*opcode == 0x62)
            return "evex";
    }
    if (*opcode != 0x0f)
        return "legacy";
    if (opcode[1] == 0x38)
        return "0f38";
    if (opcode[1] == 0x3a)
        return "0f3a";
    return "0f";
}

static void print_encoding(const cs_insn *insn)
{
    const uint8_t *start = insn->bytes;
    const uint8_t *end = start + insn->size;
    while (start != end && is_prefix(*start))
        printf("%02x", *start++);
    const size_t length = end - start;
    if (length >= 3 && start[0] == 0xc5) {
        printf("c5%02x%02x", start[1] & 7, start[2]);
    } else if (length >= 4 && start[0] == 0xc4) {
        printf("c4%02x%02x%02x", start[1] & 31, start[2] & 0x87, start[3]);
    } else if (length >= 5 && start[0] == 0x62) {
        printf("62%02x%02x%02x%02x", start[1]&7, start[2]&0x87, start[3]&0xf0, start[4]);
    } else if (length >= 2 && start[0] == 0x0f) {
        printf("0f%02x", start[1]);
        if (length >= 3 && (start[1] == 0x38 || start[1] == 0x3a))
            printf("%02x", start[2]);
    } else if (length) {
        printf("%02x", start[0]);
    }
}

int main(int argc, char **argv)
{
    if (argc != 4)
        return 2;
    FILE *input = fopen(argv[1], "rb");
    FILE *index = fopen(argv[2], "r");
    if (!input || !index || fseek(input, 0, SEEK_END))
        return 2;
    const long bytes = ftell(input);
    if (bytes <= 0 || fseek(input, 0, SEEK_SET))
        return 2;
    uint8_t *data = malloc((size_t)bytes);
    if (!data || fread(data, 1, (size_t)bytes, input) != (size_t)bytes || fclose(input))
        return 2;

    csh handle;
    if (cs_open(CS_ARCH_X86, CS_MODE_64, &handle) != CS_ERR_OK ||
        cs_option(handle, CS_OPT_SYNTAX, (argv[3][0] == 'a' ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL)) != CS_ERR_OK ||
        cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON) != CS_ERR_OK)
        return 2;
    cs_insn *insn = cs_malloc(handle);
    if (!insn)
        return 2;

    size_t offset, extent;
    uint64_t address;
    while (fscanf(index, "%zu %zu %" SCNu64, &offset, &extent, &address) == 3) {
        if (offset > (size_t)bytes || extent > (size_t)bytes - offset)
            return 2;
        const uint8_t *code = data + offset;
        size_t remaining = extent;
        while (remaining) {
            misses = 0;
            if (!X86_disasmIterText(handle, &code, &remaining, &address, insn)) {
                printf("invalid\t%" PRIu64 "\n", address);
                break;
            }
            bool memory = false;
            const cs_x86 *x86 = &insn->detail->x86;
            for (unsigned i = 0; i < x86->op_count; ++i)
                memory |= x86->operands[i].type == X86_OP_MEM;
            const bool sib = memory && x86->addr_size == 8 && x86->encoding.modrm_offset &&
                             x86->modrm < 0xc0 && (x86->modrm & 7) == 4;
            printf("%s\t%u\t%u\t%s\t%" PRIu64 "\t%u\t", family(insn), memory,
                   misses != 0, insn->mnemonic, insn->address, insn->size);
            print_encoding(insn);
            printf("\t%u\n", sib);
        }
    }

    cs_free(insn, 1);
    cs_close(&handle);
    free(data);
    return fclose(index) != 0;
}
