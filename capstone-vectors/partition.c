#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arch/X86/X86FeatureExtension.h"
extern unsigned int primary_completed;

int main(int argc, char **argv)
{
    if (argc != 5 || (strcmp(argv[3], "1") && strcmp(argv[3], "2"))) return 1;
    FILE *input = fopen(argv[1], "rb");
    FILE *index = fopen(argv[2], "r");
    if (!input || !index || fseek(input, 0, SEEK_END)) return 2;
    const long length = ftell(input);
    if (length <= 0 || fseek(input, 0, SEEK_SET)) return 2;
    uint8_t *data = malloc((size_t)length);
    if (!data || fread(data, 1, (size_t)length, input) != (size_t)length) return 2;
    csh h;
    if (cs_open(CS_ARCH_X86, !strcmp(argv[4], "32") ? CS_MODE_32 : CS_MODE_64, &h) ||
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
            primary_completed=0;
            const size_t old_size=left;
            const bool accepted=cs_disasm_iter(h,&cursor,&left,&ip,insn);
            if (!accepted) {
                if (cursor!=before || left!=old_size || ip!=start || primary_completed) return 5;
                ++cursor; --left; ++ip;
            }
            const unsigned width=(unsigned)(cursor-before);
            if (primary_completed>1 || ip-start!=width || !width || width>15 || (accepted && insn->size!=width)) return 5;
            const unsigned mask=FEATURE_LEGACY_PREFIX|FEATURE_ESCAPE|FEATURE_0F_ESCAPE|FEATURE_VEX2_XOP|
                                (!strcmp(argv[4],"64") ? FEATURE_REX_PREFIX : 0);
            const unsigned group=primary_completed ? 0 : feature_prefix_flags[*before]&mask ? 2 : 1;
            printf("%u %td %u %" PRIu64 " %u\n",group,before-data,width,start,(unsigned)accepted);
        }
    }
    free(data);cs_free(insn,1);cs_close(&h);
    return fclose(index) || fclose(input);
}

