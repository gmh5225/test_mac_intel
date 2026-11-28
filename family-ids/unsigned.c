#include <capstone/capstone.h>
#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    csh signed_handle;
    if(options!=3 || cs_option(h,CS_OPT_UNSIGNED,CS_OPT_ON) ||
       cs_open(CS_ARCH_BPF,(cs_mode)((profile&1?CS_MODE_BPF_EXTENDED:CS_MODE_BPF_CLASSIC)|
                                     (profile&2?CS_MODE_BIG_ENDIAN:CS_MODE_LITTLE_ENDIAN)),&signed_handle) ||
       cs_option(signed_handle,CS_OPT_DETAIL,CS_OPT_ON))return 12;
    unsigned differs=0, memory=0;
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
                fwrite(&err,sizeof(err),1,output); fwrite(&nr,1,1,output); fwrite(&nw,1,1,output);
                fwrite(reads,sizeof(*reads),nr,output); fwrite(writes,sizeof(*writes),nw,output);
                fwrite(&detail,1,offsetof(cs_detail,bpf)+sizeof(cs_bpf),output);
            }
            bool has_memory=false;
            for(unsigned i=0;i<detail.bpf.op_count;++i)
                if(detail.bpf.operands[i].type==BPF_OP_MEM)has_memory=true;
            if(has_memory) {
                cs_insn ref; cs_detail fields;
                memset(&ref,0,sizeof(ref));memset(&fields,0xa5,sizeof(fields));ref.detail=&fields;
                const uint8_t *sp=start;size_t sl=prior;uint64_t si=address;
                if(!cs_disasm_iter(signed_handle,&sp,&sl,&si,&ref)||sp!=p||sl!=left||si!=va||ref.id!=rec.id||
                   memcmp(ref.mnemonic,rec.mnemonic,sizeof(ref.mnemonic))||memcmp(&fields.bpf,&detail.bpf,sizeof(cs_bpf)))return 13;
                ++memory;differs+=strcmp(ref.op_str,rec.op_str)!=0;
                memcpy(rec.op_str,ref.op_str,sizeof(rec.op_str));
            }
            rec.detail = NULL; fwrite(&rec,1,sizeof(rec),output);
        }
    }
    if (ferror(output) || fclose(output) || !feof(ranges)) return 10;
    printf("%u %u %u %u\n",ok,bad,memory,differs);cs_close(&signed_handle);
    fclose(input);fclose(ranges);free(data);cs_close(&h);
    return ok ? 0 : 11;
}
