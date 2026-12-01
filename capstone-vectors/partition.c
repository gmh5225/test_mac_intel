#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);
extern unsigned int entered_full_decoder;

int main(int argc, char **argv)
{
    if (argc != 4 || (strcmp(argv[3], "1") && strcmp(argv[3], "2"))) return 1;
    FILE *input = fopen(argv[1], "rb");
    FILE *index = fopen(argv[2], "r");
    if (!input || !index || fseek(input, 0, SEEK_END)) return 2;
    const long length = ftell(input);
    if (length <= 0 || fseek(input, 0, SEEK_SET)) return 2;
    uint8_t *data = malloc((size_t)length);
    if (!data || fread(data, 1, (size_t)length, input) != (size_t)length) return 2;
    csh h;
    if (cs_open(CS_ARCH_X86, CS_MODE_64, &h) ||
        cs_option(h, CS_OPT_DETAIL, argv[3][0] == '2' ? CS_OPT_ON : CS_OPT_OFF) ||
        cs_option(h, CS_OPT_TEXT, CS_OPT_ON)) return 3;
    cs_insn *insn=cs_malloc(h);
    if (!insn) return 3;
    uint64_t offset, size, ip;
    while (fscanf(index,"%" SCNu64 " %" SCNu64 " %" SCNu64, &offset,&size,&ip)==3) {
        if (!size || offset>(uint64_t)length || size>(uint64_t)length-offset) return 4;
        const uint8_t *cursor=data+offset;
        size_t left=(size_t)size;
        printf("extent %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",offset,size,ip);
        while (left) {
            const uint8_t *before=cursor;
            uint64_t start=ip;
            entered_full_decoder=0;
            if (!X86_disasmIterText(h,&cursor,&left,&ip,insn) || entered_full_decoder>1 ||
                ip-start!=insn->size || cursor-before!=insn->size || !insn->size) return 5;
            printf("%u %td %u %" PRIu64 "\n",entered_full_decoder,before-data,insn->size,start);
        }
    }
    free(data);cs_free(insn,1);cs_close(&h);
    return fclose(index) || fclose(input);
}

