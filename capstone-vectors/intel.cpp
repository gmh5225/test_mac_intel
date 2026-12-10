#include "guard-intel.h"

static size_t skip(const uint8_t *buffer, size_t n, size_t offset, void *count)
{
    ++*static_cast<unsigned *>(count);
    return offset < n && (buffer[offset] & 1) ? 1 : 0;
}

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    const size_t page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, 2 * page,
        PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page, page, PROT_NONE))
        return 2;
    constexpr uint8_t prefixes[][4] = {
        {0}, {1,0x0f}, {1,0x66}, {1,0xf2}, {1,0xf3}, {1,0x67},
        {1,0x40}, {1,0x48}, {1,0x4f}, {2,0x66,0x0f}, {2,0xf2,0x0f},
        {2,0xf3,0x0f}, {2,0x48,0x0f}, {2,0x4e,0x0f},
        {2,0x8f,0xe9}, {2,0xc5,0xfd}, {2,0xc5,0xbe},
        {2,0xc5,0xc1}, {3,0xc4,0xe2,0x79}, {3,0xc4,0x82,0x7d},
        {3,0xc4,0xe3,0xfd}
    };
    constexpr uint8_t evex[][3] = {
        {0xf1,0x7c,0x48}, {0xf1,0xfd,0x18}, {0xf2,0xfd,0x49},
        {0x82,0x7d,0x21}, {0xa3,0x7d,0x18}, {0xf1,0x7c,0x08},
        {0xf1,0x7c,0xc8}, {0xf5,0x7c,0x48}, {0xf2,0x7d,0xc1},
        {0xf2,0xfd,0x08}, {0x05,0x7c,0x08}, {0xff,0xff,0xff}
    };
    constexpr uint8_t operands[] = {
        0x00,0x04,0x05,0x3f,0x44,0x45,0x7d,0x84,0x85,0xbf,0xc0,0xc1,0xc4,
        0xc5,0xc7,0xc8,0xcd,0xd0,0xd5,0xd8,0xe0,0xe4,0xe5,0xe6,0xe8,
        0xed,0xf0,0xf5,0xf8,0xfd,0xfe,0xff
    };
    constexpr uint8_t primary_tails[][6] = {
        {0x0f,0x01,0x08,0x0e,0x01,0x05}, {0xc0,0x00,0x10,0x3e,0x00,0x05},
        {0xd5,0xa0,0x91,0x01,0x40,0x80}, {0xc5,0xee,0x7f,0xc0,0xa0,0x80},
        {0x54,0x13,0xea,0xc0,0x51,0x01}
    };
    uint64_t attempted=0, accepted=0, callback=0;
    for (unsigned state=0; state<6; ++state) {
        for (auto mode : {CS_MODE_16, CS_MODE_32, CS_MODE_64}) {
            Pair pair(argv[1],argv[2],mode,state % 2 ? 4 : 0,false);
            pair.a.iter = pair.a.symbol<decltype(pair.a.iter)>("cs_probe_linked_iter");
            pair.b.iter = pair.b.symbol<decltype(pair.b.iter)>("cs_probe_linked_iter");
            unsigned calls[2] = {};
            cs_opt_skipdata options[2] = {{"db",skip,calls},{"db",skip,calls+1}};
            Api *api[] = {&pair.a,&pair.b};
            for (unsigned i=0; i<2; ++i) {
                auto h=api[i]->handle;
                if (api[i]->option(h,CS_OPT_TEXT,CS_OPT_OFF) ||
                    api[i]->option(h,CS_OPT_SYNTAX,(state/2)%2 ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL))
                    return 3;
                if (state>=2 && api[i]->option(h,CS_OPT_SKIPDATA,CS_OPT_ON))
                    return 3;
                if (state>=4 && api[i]->option(h,CS_OPT_SKIPDATA_SETUP,(size_t)&options[i]))
                    return 3;
            }
            auto check=[&](const uint8_t *header, unsigned h) {
                std::array<uint8_t, 15> bytes{};
                if (h) memcpy(bytes.data(),header,h);
                for (unsigned opcode=0; opcode<256; ++opcode)
                    for (unsigned mr : operands) {
                        bytes[h]=static_cast<uint8_t>(opcode);
                        bytes[h+1]=static_cast<uint8_t>(mr);
                        const auto tail=primary_tails[(opcode+mr)%std::size(primary_tails)];
                        memcpy(bytes.data()+h+2,tail,6);
                        for (unsigned len=0; len<=h+8; ++len) {
                           memcpy(pages+page-len,bytes.data(),len);
                           pair.run(pages+page-len,len,opcode & 1 ? UINT64_MAX : UINT64_C(0xfffffffc));
                        }
                    }
            };
            for (auto x:prefixes) check(x+1,x[0]);
            for (auto x:evex) {
                const uint8_t header[4]={0x62,x[0],x[1],x[2]};
                check(header,4);
            }
            if (calls[0]!=calls[1])
                throw std::runtime_error("skipdata callback counts");
            callback+=calls[0];
            attempted+=pair.tests;
            accepted+=pair.valid;
        }
    }
    // Resolve every VEX payload in both relevant opcode maps. Use one
    // representative for each addressing extent, plus the reg/rm fields
    // most likely to select a different legal or invalid terminal.
    Pair pure(argv[1],argv[2],CS_MODE_32,0,false);
    for (Api *api : {&pure.a, &pure.b}) {
        api->iter = api->symbol<decltype(api->iter)>("cs_probe_linked_iter");
        if (api->option(api->handle,CS_OPT_TEXT,CS_OPT_OFF))
            return 3;
    }
    auto guarded = [&](const std::array<uint8_t,15> &bytes, unsigned n) {
        memcpy(pages+page-n,bytes.data(),n);
        pure.run(pages+page-n,n,UINT64_C(0xffffffff));
    };
    constexpr uint8_t modrm_samples[] = {
        0x00,0x04,0x05,0x38,0x44,0x45,0x84,0x85,0xc0,0xdf,0xff,
    };
    std::array<uint8_t,15> bytes = {};
    for (unsigned lead : {0xc2,0xe2,0xc3,0xe3}) {
        for (unsigned payload=0; payload<256; ++payload) {
            for (unsigned opcode=0; opcode<256; ++opcode) {
                for (uint8_t mr : modrm_samples) {
                    bytes = {0xc4,uint8_t(lead),uint8_t(payload),uint8_t(opcode),mr,
                             uint8_t(0x20 | (opcode & 7)),0x85,0xea,0x31,0xd0,0x08};
                    guarded(bytes,11);
                    guarded(bytes,5 + (payload & 3));
                }
            }
        }
    }
    // All ModR/M values, including each /digit group, for the projected
    // legacy maps and the VEX2 pp/L combinations.
    for (unsigned lead : {0x66,0xf2,0xf3,0xc5}) {
        for (unsigned opcode=0; opcode<256; ++opcode) {
            for (unsigned mr=0; mr<256; ++mr) {
                bytes = {uint8_t(lead),uint8_t(lead==0xc5 ? 0xf8 | (mr & 7) : 0x0f),
                         uint8_t(opcode),uint8_t(mr),0x25,0x81,0x54,0x0d,0xf1,0x08};
                guarded(bytes,10);
                guarded(bytes,4 + (opcode & 3));
            }
        }
    }
    attempted += pure.tests;
    accepted += pure.valid;
    if (munmap(pages,2*page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " 0\n",attempted,accepted,callback);
}
