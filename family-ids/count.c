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
            if ((profile&1) && prior>=8 && (start[0]==0x38 || start[0]==0x58)) {
                unsigned reg=profile&2?start[1]&15:start[1]>>4;
                bool old=!strcmp(getenv("BPF_MOVE_STAGE"),"base") && (start[0]==0x38 || reg<=10);
                if(accepted!=old || p!=start+(old?8:0) || left!=prior-(old?8:0) || va!=address+(old?8:0))return 17;
                /* Compare the complete surrounding stream with reserved slots rejected. */
                accepted=false;p=start;left=prior;va=address;
            }
            if (accepted && (profile & 1) && (start[0]==0x40 || start[0]==0x48 || start[0]==0x50)) {
                unsigned reg=profile&2?start[1]&15:start[1]>>4;
                uint32_t k=0;
                for(unsigned i=0;i<4;++i)k|=(uint32_t)start[profile&2?7-i:4+i]<<(8*i);
                uint32_t disp=strcmp(getenv("BPF_MOVE_STAGE"),"fixed")==0?k:0;
                if ((options&1) && !cs_support(CS_SUPPORT_DIET)) {
                    char stripped[64],want[96],suffix[24]="";
                    snprintf(stripped,sizeof(stripped),"[skb+r%u]",reg);
                    if(disp)snprintf(suffix,sizeof(suffix),"%c0x%" PRIx32,disp>>31?'-':'+',disp>>31?0u-disp:disp);
                    snprintf(want,sizeof(want),"[skb+r%u%s]",reg,suffix);
                    if(strcmp(want,rec.op_str))return 15;
                    memset(rec.op_str,0,sizeof(rec.op_str));memcpy(rec.op_str,stripped,strlen(stripped));
                }
                if ((options&3)==3 && !cs_support(CS_SUPPORT_DIET)) {
                    cs_bpf_op *v=&detail.bpf.operands[0];
                    if (detail.bpf.op_count!=1||v->type!=BPF_OP_MEM||v->mem.base!=BPF_REG_R0+reg||
                        !v->is_pkt||!v->is_signed||v->mem.disp!=disp)return 16;
                    v->mem.disp=0;
                }
            }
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
