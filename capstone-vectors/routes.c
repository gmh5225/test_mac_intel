#include <assert.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <capstone/capstone.h>

extern uint32_t X86_readPublicScanRecord32(const uint8_t *, size_t);
uint32_t X86_readPublicScanRecord64(const uint8_t *, size_t);

int main(int argc, char **argv)
{
    assert(argc==4);
    FILE *input=fopen(argv[1],"rb"), *index=fopen(argv[2],"r");
    assert(input && index && fseek(input,0,SEEK_END)==0);
    const long length=ftell(input);
    assert(length>0 && fseek(input,0,SEEK_SET)==0);
    uint8_t *bytes=malloc(length);
    assert(bytes && fread(bytes,1,length,input)==(size_t)length);
    assert(!fclose(input));
    const cs_mode mode=atoi(argv[3])==32 ? CS_MODE_32 : CS_MODE_64;
    csh h;
    assert(cs_open(CS_ARCH_X86,mode,&h)==CS_ERR_OK);
    cs_insn *insn=cs_malloc(h);
    assert(insn);
    size_t offset, size;
    uint64_t address, decoded=0, rejected=0, missed=0;
    FILE *report=tmpfile();
    assert(report);
    while (fscanf(index,"%zu %zu %" SCNu64,&offset,&size,&address)==3) {
        assert(offset<=(size_t)length && size<=(size_t)length-offset);
        const uint8_t *at=bytes+offset;
        while (size) {
            const uint8_t *origin=at;
            const uint32_t packed=mode == CS_MODE_32 ? X86_readPublicScanRecord32(at,size) : X86_readPublicScanRecord64(at,size);
            if (cs_disasm_iter(h,&at,&size,&address,insn)) {
                ++decoded;
                if (packed) {
                    assert((packed>>8)==insn->id && (packed&255)==insn->size);
                    continue;
                }
                ++missed;
                fprintf(report,"%u %s ",insn->id,insn->mnemonic);
                for (unsigned i=0;i<insn->size;++i) fprintf(report,"%02x",origin[i]);
                fputc('\n',report);
            } else {
                assert(!packed);
                ++rejected;
                ++at;
                ++address;
                --size;
            }
        }
    }
    cs_free(insn,1);
    assert(cs_close(&h)==CS_ERR_OK);
    assert(feof(index) && !fclose(index));
    free(bytes);
    printf("decoded %" PRIu64 " rejected %" PRIu64 " missed %" PRIu64 "\n",
           decoded,rejected,missed);
    rewind(report);
    int ch;
    while ((ch=fgetc(report))!=EOF) putchar(ch);
    assert(!fclose(report));
}
