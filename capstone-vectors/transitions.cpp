#include "guard-intel.h"
#include <cstdlib>

static unsigned formatter_calls;

static int observed_format(char *buffer, size_t size, const char *format,
                           va_list args)
{
    ++formatter_calls;
    // A custom printf can observe an intermediate printer state. Keep the
    // real conversion so differences in complete output stay detectable.
    return vsnprintf(buffer, size, format, args);
}

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    const cs_opt_mem stock = {malloc, calloc, realloc, free, vsnprintf};
    const cs_opt_mem custom = {malloc, calloc, realloc, free, observed_format};
    Pair clients(argv[1], argv[2], CS_MODE_64, 1, false, &stock);
    auto &a = clients.a;
    auto &b = clients.b;
    for (Api *api : {&a, &b})
        api->iter = api->symbol<decltype(api->iter)>("cs_probe_linked_iter");
    const uint8_t data[][15] = {
        {0xc5,0xf8,0x90,0x44,0x24,0x80}, {0xc5,0xf8,0x91,0x1c,0x24},
        {0xc5,0xf8,0x54,0x4b,0xff}, {0xc5,0xfd,0xdb,0x05,0,0,0,0x80},
        {0xc5,0xfc,0x28,0x44,0x8b,0x80}, {0xc5,0xfd,0x6f,0x05,0,0,0,0x80},
        {0xc5,0x7a,0x10,0x44,0x82,0xff}, {0xc5,0xf9,0x6e,0x04,0x24},
        {0xc4,0xa1,0x7b,0x10,0x44,0x24,0x80}, {0xc4,0xa1,0x7a,0x11,0x0c,0x24},
        {0xc4,0xe1,0x79,0x16,0x04,0x8b}, {0xc4,0x01,0xfd,0x28,0x44,0x8b,0x80},
        {0xc4,0xe2,0x75,0xa8,0x44,0x8b,0x80}, {0xc4,0xe2,0xf5,0xa8,0x44,0x8b,0x80},
        {0xc4,0xe2,0x75,0xa8,0x4b,0x80}, {0xc4,0xe2,0xf5,0xa8,0x05,0,0,0,0x80},
        {0xc4,0xe3,0x75,0x18,0xd1,0x01}, {0xc5,0xf8,0x93,0xc1},
        {0xc5,0xfc,0x5a,0xd0}, {0xc5,0xf8,0x77},
        {0xc4,0x02,0x7d,0x19,0x44,0x8b,0x80},{0xc4,0xe2,0x79,0x18,0x05,1,2,3,4},
        {0x62,0x02,0xfd,0x48,0x19,0x44,0x8b,0xff},{0x62,0xf2,0x7d,0x28,0x18,0x7b,0x7f},
        {0xc5,0xfb,0x12,0x44,0x8b,2},{0xc5,0xfa,0x10,0x84,0x24,0,0,0,0x80},
        {0xc4,0x01,0x7b,0x11,0x45,8},{0xc4,0x01,0x7a,0x10,0x04,0x24},
        {0x0f,0x10,0xc1,0xff}, {0x0f,0x10,0x84,0x24,0x80,0x01,0xff,0xff,0xff},
        {0x0f,0x11,0xc1,0xff}, {0x0f,0x11,0x84,0x24,0x80,0x01,0xff,0xff,0xff},
        {0x0f,0x14,0xc1,0xff}, {0x0f,0x14,0x84,0x24,0x80,0x01,0xff,0xff,0xff},
        {0x0f,0x15,0xc1,0xff}, {0x0f,0x15,0x84,0x24,0x80,0x01,0xff,0xff,0xff},
        {0x0f,0x28,0xc1,0xff}, {0x0f,0x28,0x84,0x24,0x80,0x01,0xff,0xff,0xff},
        {0x0f,0x29,0xc1,0xff}, {0x0f,0x29,0x84,0x24,0x80,0x01,0xff,0xff,0xff},
        {0x0f,0x54,0xc1,0xff}, {0x0f,0x54,0x84,0x24,0x80,0x01,0xff,0xff,0xff},
        {0x0f,0x55,0xc1,0xff}, {0x0f,0x55,0x84,0x24,0x80,0x01,0xff,0xff,0xff},
        {0x0f,0x56,0xc1,0xff}, {0x0f,0x56,0x84,0x24,0x80,0x01,0xff,0xff,0xff},
        {0x0f,0x57,0xc1,0xff}, {0x0f,0x57,0x84,0x24,0x80,0x01,0xff,0xff,0xff},
        {0x0f,0x58,0xc1,0xff}, {0x0f,0x58,0x84,0x24,0x80,0x01,0xff,0xff,0xff},
        {0x0f,0x59,0xc1,0xff}, {0x0f,0x59,0x84,0x24,0x80,0x01,0xff,0xff,0xff},
        {0x0f,0x5c,0xc1,0xff}, {0x0f,0x5c,0x84,0x24,0x80,0x01,0xff,0xff,0xff},
        {0x0f,0x5d,0xc1,0xff}, {0x0f,0x5d,0x84,0x24,0x80,0x01,0xff,0xff,0xff},
        {0x0f,0x5e,0xc1,0xff}, {0x0f,0x5e,0x84,0x24,0x80,0x01,0xff,0xff,0xff},
        {0x0f,0x5f,0xc1,0xff}, {0x0f,0x5f,0x84,0x24,0x80,0x01,0xff,0xff,0xff},
        {0x0f,0xc6,0xc1,0xff}, {0x0f,0xc6,0x84,0x24,0x80,0x01,0xff,0xff,0xff},
        {0x8b,0x06,0x82,0xff}, {0x8e,0xd8}, {0x8e,0xc8},
        {0x66,0xf6,0xf5}, {0xf6,0xd0}, {0xf7,0x36,0,0x10},
        {0x64,0x66,0x67,0x83,0x44,0xb0,0x80,0xff},
        {0x66,0x0f,0xaf,0xc1}, {0x66,0x0f,0x84,0xff,0xff,0,0},
        {0x9a,1,0,2,0}, {0x66,0xea,1,2,3,4,0x21,0},
        {0xf3,0xa5}, {0xa4}, {0xf2,0xa5},
        {0x8d,0x44,4}, {0x66,0xc1,0xd1,1},
        {0x66,0x67,0x8b,0x44,0x24,4}, {0x67,0x8b,0x04,0x25,0,0,0,0},
        {0x8b,0x03}, {0x75,0xfd}, {0xb8,4,0}, {0xa1,0x84,0xff},
        {0x48, 0x8b, 0x44, 0x8c, 0x08},
        {0x66, 0x0f, 0xef, 0xc1}, {0xf3, 0x0f, 0x10, 0x02},
        {0xc5, 0xfd, 0x70, 0x45, 0x08, 0x01},
        {0x62, 0xf1, 0x7c, 0x48, 0x58, 0x04, 0x24},
        {0x62, 0xf2, 0xed, 0x18, 0xa8, 0xd9},
        {0x62, 0xf2, 0x7d, 0x42, 0x93, 0x3c, 0x21},
        {0x0f, 0x1f, 0x84, 0x0, 0xf0, 0xff, 0, 0},
        {0x48, 0x83, 0xc0, 0x7f}, {0x48, 0xe9, 0xce, 0xff, 0xff, 0xff},
        {0xd9, 0x20}, {0x66, 0x48, 0xd9, 0x20}, {0x0f, 0x0b},
        {0xf3, 0x66, 0x67, 0xc4, 0xe3, 0xfd, 0x66, 0x08, 0x12},
    };
    struct Config { size_t mode, syntax, text, detail, data, imm; bool rename, fmt; };
    const Config steps[] = {
        {CS_MODE_32,CS_OPT_SYNTAX_INTEL,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_32,CS_OPT_SYNTAX_INTEL,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_32,CS_OPT_SYNTAX_INTEL,CS_OPT_ON,CS_OPT_DETAIL_REAL,CS_OPT_ON,CS_OPT_OFF,false,false},
        {CS_MODE_32,CS_OPT_SYNTAX_INTEL,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_ON,false,false},
        {CS_MODE_32,CS_OPT_SYNTAX_INTEL,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,true},
        {CS_MODE_32,CS_OPT_SYNTAX_INTEL,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,true,false},
        {CS_MODE_32,CS_OPT_SYNTAX_MASM,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_32,CS_OPT_SYNTAX_ATT,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_32,CS_OPT_SYNTAX_DEFAULT,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_32,CS_OPT_SYNTAX_DEFAULT,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_16,CS_OPT_SYNTAX_DEFAULT,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_16,CS_OPT_SYNTAX_INTEL,CS_OPT_OFF,CS_OPT_OFF,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_16,CS_OPT_SYNTAX_INTEL,CS_OPT_OFF,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_16,CS_OPT_SYNTAX_INTEL,CS_OPT_ON,CS_OPT_DETAIL_REAL,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_16,CS_OPT_SYNTAX_INTEL,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_ON,false,false},
        {CS_MODE_16,CS_OPT_SYNTAX_INTEL,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,true},
        {CS_MODE_16,CS_OPT_SYNTAX_ATT,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,true},
        {CS_MODE_16,CS_OPT_SYNTAX_ATT,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,true,false},
        {CS_MODE_16,CS_OPT_SYNTAX_ATT,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_16,CS_OPT_SYNTAX_ATT,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_16,CS_OPT_SYNTAX_ATT,CS_OPT_OFF,CS_OPT_OFF,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_16,CS_OPT_SYNTAX_MASM,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_16|CS_MODE_X86_INTEL,CS_OPT_SYNTAX_INTEL,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_64,CS_OPT_SYNTAX_INTEL,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_64,CS_OPT_SYNTAX_INTEL,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_64,CS_OPT_SYNTAX_INTEL,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,true},
        {CS_MODE_64,CS_OPT_SYNTAX_INTEL,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,true,false},
        {CS_MODE_64,CS_OPT_SYNTAX_ATT,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_64,CS_OPT_SYNTAX_MASM,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_ON,false,false},
        {CS_MODE_32,CS_OPT_SYNTAX_ATT,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_32,CS_OPT_SYNTAX_INTEL,CS_OPT_OFF,CS_OPT_OFF,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_32,CS_OPT_SYNTAX_INTEL,CS_OPT_OFF,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_16,CS_OPT_SYNTAX_INTEL,CS_OPT_ON,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,false,false},
        {CS_MODE_64,CS_OPT_SYNTAX_DEFAULT,CS_OPT_ON,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,false,true},
        {CS_MODE_64|CS_MODE_X86_AMD,CS_OPT_SYNTAX_INTEL,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,false},
        {CS_MODE_64,CS_OPT_SYNTAX_INTEL,CS_OPT_ON,CS_OPT_ON,CS_OPT_OFF,CS_OPT_OFF,false,false},
    };
    cs_insn ins[2]{};
    cs_detail detail[2]{};
    for (auto &i : ins)
        std::memset(&i, 0x5a, sizeof(i));
    for (auto &d : detail)
        std::memset(&d, 0x5a, sizeof(d));
    for (auto &i : ins)
        i.usesAliasDetails=i.is_alias=i.illegal=false;
    uint64_t pairs=0;
    unsigned observed=0;
    for (auto config : steps) {
        const cs_opt_mem *allocator = config.fmt ? &custom : &stock;
        const cs_opt_mnem rename = {X86_INS_VBROADCASTSD, config.rename ? "observed_broadcast" : nullptr};
        for (Api *api : {&a,&b}) {
            if (api->option(0, CS_OPT_MEM, reinterpret_cast<size_t>(allocator)))
                return 3;
            for (auto [type,value] : {std::pair{CS_OPT_MODE, config.mode},
                    {CS_OPT_SYNTAX,config.syntax}, {CS_OPT_TEXT,config.text},
                    {CS_OPT_DETAIL,config.detail}, {CS_OPT_SKIPDATA,config.data},
                    {CS_OPT_UNSIGNED,config.imm}, {CS_OPT_MNEMONIC,reinterpret_cast<size_t>(&rename)}})
                if (api->option(api->handle,type,value))
                    return 4;
        }
        for (bool backed : {false,true})
        for (const auto &code : data)
            for (size_t length = 0; length <= sizeof(code); ++length) {
                bool status[2];
                cs_err err[2];
                const uint8_t *cursor[2]={code,code};
                size_t left[2]={length,length};
                uint64_t ip[2]={UINT64_C(0xfffffffc),UINT64_C(0xfffffffc)};
                Api *apis[]={&a,&b};
                unsigned calls[2]={0,0};
                for (unsigned i=0;i<2;++i) {
                    ins[i].detail=backed ? &detail[i] : nullptr;
                    formatter_calls=0;
                    status[i]=apis[i]->iter(apis[i]->handle,&cursor[i],&left[i],&ip[i],&ins[i]);
                    calls[i]=formatter_calls;
                    if (ins[i].detail!=(backed ? &detail[i] : nullptr))
                        return 5;
                    ins[i].detail=nullptr;
                    err[i]=apis[i]->error(apis[i]->handle);
                }
                if (status[0]!=status[1] || cursor[0]!=cursor[1] ||
                    left[0]!=left[1] || ip[0]!=ip[1] || err[0]!=err[1] ||
                    calls[0]!=calls[1] ||
                    memcmp(ins,ins+1,sizeof(cs_insn)) ||
                    memcmp(detail,detail+1,sizeof(cs_detail))) {
                    fprintf(stderr,"configuration %zu, length %zu first bytes %02x %02x\n",
                            config.syntax,length,code[0],code[1]);
                    return 6;
                }
                observed+=calls[0];
                ++pairs;
            }
    }
    if (!observed)
        return 7;
    std::printf("%" PRIu64 " %u\n", pairs,observed);
}
