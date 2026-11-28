#include <capstone/capstone.h>
#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern unsigned long long bpf_stream_format_calls;
int main(int argc, char **argv)
{
    if (argc != 6) return 2;
    unsigned profile = (unsigned)strtoul(argv[1], NULL, 0);
    unsigned options = (unsigned)strtoul(argv[2], NULL, 0);
    csh h;
    if (cs_open(CS_ARCH_BPF, (cs_mode)((profile & 1 ? CS_MODE_BPF_EXTENDED : CS_MODE_BPF_CLASSIC) |
                                       (profile & 2 ? CS_MODE_BIG_ENDIAN : CS_MODE_LITTLE_ENDIAN)), &h) ||
        cs_option(h, CS_OPT_TEXT, options & 1 ? CS_OPT_ON : CS_OPT_OFF) ||
        cs_option(h, CS_OPT_DETAIL, options & 2 ? CS_OPT_ON : CS_OPT_OFF)) return 3;
    const char *stage = getenv("BPF_MOVE_STAGE");
    if (!stage || (strcmp(stage,"base") && strcmp(stage,"fixed"))) return 12;
    bool fixed = strcmp(stage,"fixed")==0;
    unsigned moves=0, false_reads=0, work_delta=0;
    FILE *input = fopen(argv[3], "rb"), *ranges = fopen(argv[4], "r"), *output = fopen(argv[5], "wb");
    if (!input || !ranges || !output || fseek(input, 0, SEEK_END)) return 4;
    long bytes = ftell(input);
    if (bytes <= 0 || fseek(input, 0, SEEK_SET)) return 5;
    uint8_t *data = malloc((size_t)bytes);
    if (!data || fread(data, 1, (size_t)bytes, input) != (size_t)bytes) return 6;
    size_t off, left;
    uint64_t va;
    unsigned ok = 0, bad = 0;
    while (fscanf(ranges, "%zu %zu %" SCNu64, &off, &left, &va) == 3) {
        if (off > (size_t)bytes || left > (size_t)bytes-off) return 7;
        const uint8_t *p = data+off;
        while (left) {
            cs_insn rec; cs_detail detail; cs_regs reads = {0}, writes = {0};
            memset(&rec, 0, sizeof(rec)); memset(&detail, 0xa5, sizeof(detail));
            rec.detail = options & 2 ? &detail : NULL;
            size_t prior = left; const uint8_t *start = p; uint64_t address = va;
            uint8_t accepted = cs_disasm_iter(h, &p, &left, &va, &rec);
            fwrite(&accepted, 1, 1, output);
            if (!accepted) {
                if (p!=start || left!=prior || va!=address) return 8;
                size_t step = left<8 ? left : 8; p+=step; left-=step; va+=step; ++bad; continue;
            }
            if (!rec.size || prior-left!=rec.size || (size_t)(p-start)!=rec.size ||
                va-address!=rec.size || rec.address!=address) return 9;
            ++ok;
            if (options & 2) {
                uint8_t nr = 0, nw = 0;
                cs_err err = cs_regs_access(h, &rec, reads, &nr, writes, &nw);
                if ((profile & 1) && options==3 && !cs_support(CS_SUPPORT_DIET) &&
                    ((start[0] & 0xf7)==0xb4 || (start[0] & 0xf7)==0xb7)) {
                    cs_bpf_op *ops=detail.bpf.operands;
                    bool reg=(start[0]&8)!=0;
                    if (err!=CS_ERR_OK || detail.bpf.op_count!=2 || ops[0].type!=BPF_OP_REG ||
                        ops[0].access!=(fixed?CS_AC_WRITE:CS_AC_READ|CS_AC_WRITE) ||
                        (reg && (ops[1].type!=BPF_OP_REG || ops[1].access!=CS_AC_READ)) ||
                        (!reg && ops[1].type!=BPF_OP_IMM)) return 13;
                    unsigned dst=ops[0].reg, src=reg?ops[1].reg:0;
                    if (!(profile&2) && (dst!=BPF_REG_R0+(start[1]&15) ||
                        (reg && src!=BPF_REG_R0+(start[1]>>4)))) return 14;
                    unsigned expected[2],n=0;
                    if (!fixed) expected[n++]=dst;
                    if (reg && (fixed || dst!=src)) expected[n++]=src;
                    if (n==2 && expected[0]>expected[1]) {unsigned v=expected[0];expected[0]=expected[1];expected[1]=v;}
                    if (nr!=n || nw!=1 || writes[0]!=dst) return 15;
                    for (unsigned i=0;i<nr;++i) if(reads[i]!=expected[i]) return 16;
                    ++moves;
                    if (!reg || dst!=src) {++false_reads; work_delta+=1+dst;}
                    ops[0].access=CS_AC_WRITE;
                    nr=reg?1:0;if(reg)reads[0]=(uint16_t)src;
                }
                fwrite(&err,sizeof(err),1,output); fwrite(&nr,1,1,output); fwrite(&nw,1,1,output);
                fwrite(reads,sizeof(*reads),nr,output); fwrite(writes,sizeof(*writes),nw,output);
                fwrite(&detail,1,offsetof(cs_detail,bpf)+sizeof(cs_bpf),output);
            }
            rec.detail = NULL; fwrite(&rec,1,sizeof(rec),output);
        }
    }
    if (ferror(output) || fclose(output) || !feof(ranges)) return 10;
    printf("%u %u %llu\n",ok,bad,bpf_stream_format_calls);
    fclose(input);fclose(ranges);free(data);cs_close(&h);
    return ok ? 0 : 11;
}
