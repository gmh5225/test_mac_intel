#include <capstone/capstone.h>
#include <stddef.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#ifdef TEST_PRIVATE
extern bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);
#endif

static uint64_t digest(uint64_t h, const void *bytes, size_t size)
{
    const unsigned char *p = bytes;
    while (size--) {
        h ^= *p++;
        h *= UINT64_C(1099511628211);
    }
    return h;
}

int main(int argc, char **argv)
{
    const uint8_t forms[][16] = {
        {0x8b,0x00}, {0x89,0x19}, {0x01,0x42,0x80}, {0x33,0x04,0x24},
        {0x8a,0x44,0x8d,0xff}, {0x8d,0x85,0x81,0x7e,0,0x80},
        {0x3b,0x84,0x93,0xfe,0xff,0xff,0xff}, {0xff,0x14,0x24},
        {0x84,0x05,0x09,0xfe,0x07,0x80}, {0x88,0x4c,0x25,0x80},
        {0x65,0xa1,0,0,0,0x80}, {0x65,0x2b,0x15,0x14,0,0,0},
        {0x64,0x8b,0x0d,0xfc,0xff,0xff,0xff}, {0xa1,0xff,0xff,0xff,0xff},
        {0x26,0xa1,1,2,3,0x80}, {0x36,0xa1,1,2,3,4},
        {0x3e,0x2b,0x3d,0,0,0,0x80}, {0x64,0x8b,0x35,0,0,0,0x80},
        {0x65,0x8d,0x34,0xcd,0,0,0,0x80}, {0xa1,0xff,0xff,0xff,0x7f},
        {0x2e,0xa1,0xff,0xff,0xff,0xff}, {0x64,0x8d,0x6d,0x80},
        {0xf6,0x44,0x93,0x80,0xff}, {0xf7,0x44,0x93,0x80,0,0,0,0x80},
        {0xf6,0x05,0,0,0,0x80,0x80}, {0xf7,0x04,0x25,0,0,0,0x80,0xff,0xff,0xff,0xff},
        {0xf7,0x0a,0xff,0xff,0xff,0xff}, {0x66,0xf7,0x47,0x80,0,0x80},
        {0x67,0xf6,0x42,0xff,0x80}, {0x65,0xf7,0x05,0,0,0,0,0x80,0,0,0},
        {0x66,0x2e,0x0f,0x1f,0x84,0,0,0,0,0},
        {0x66,0x66,0x2e,0x0f,0x1f,0x84,0,0,0,0,0},
        {0x66,0x66,0x66,0x66,0x66,0x66,0x2e,0x0f,0x1f,0x84,0,0,0,0,0},
        {0x66,0x66,0x66,0x66,0x66,0x66,0x66,0x2e,0x0f,0x1f,0x84,0,0,0,0,0},
    };
    if (argc!=3) return 1;
    const unsigned syntaxes = argv[1][0]=='2' ? 2 : 1;
    const bool private_path = argv[2][0]=='1';
    uint64_t h=UINT64_C(14695981039346656037), count=0, good=0;
    for (unsigned wide=0;wide<2;++wide)
    for (unsigned syntax=0;syntax<syntaxes;++syntax)
    for (unsigned details=0;details<2;++details) {
        csh handle;
        if (cs_open(CS_ARCH_X86,wide?CS_MODE_64:CS_MODE_32,&handle)!=CS_ERR_OK) return 2;
        if (syntax && cs_option(handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT)!=CS_ERR_OK) return 3;
        if (details && cs_option(handle,CS_OPT_DETAIL,CS_OPT_ON)!=CS_ERR_OK) return 4;
        for (unsigned f=0;f<sizeof(forms)/sizeof(forms[0]);++f)
        for (size_t n=0;n<=sizeof(forms[0]);++n)
        for (unsigned variant=0;variant<3;++variant) {
            uint8_t bytes[16]; memcpy(bytes,forms[f],sizeof(bytes));
            if (variant==1) bytes[0]^=1;
            if (variant==2) bytes[2]^=0xc0;
            uint64_t ip=wide?UINT64_C(0x1234ffff1000):UINT64_C(0xfff00000);
            const uint8_t *code=bytes;size_t remaining=n;
            cs_detail detail; cs_insn insn;
            memset(&insn,0,sizeof(insn)); memset(&detail,0,sizeof(detail));
            insn.detail=details?&detail:NULL;
            bool decoded;
#ifdef TEST_PRIVATE
            if (private_path) decoded=X86_disasmIterText(handle,&code,&remaining,&ip,&insn);
            else
#endif
            decoded=cs_disasm_iter(handle,&code,&remaining,&ip,&insn);
            const uint64_t row[]={decoded,(uint64_t)(code-bytes),remaining,ip};
            insn.detail=NULL;
            h=digest(h,row,sizeof(row));
            h=digest(h,&insn,sizeof(insn));
            h=digest(h,&detail,sizeof(detail));
            ++count;good+=decoded;
        }
        cs_close(&handle);
    }
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",count,good,h);
    return 0;
}

