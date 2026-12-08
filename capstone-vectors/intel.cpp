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
            auto check=[&](const uint8_t *header, unsigned h, unsigned begin=0, unsigned end=256) {
                std::array<uint8_t, 15> bytes{};
                if (h) memcpy(bytes.data(),header,h);
                for (unsigned opcode=begin; opcode<end; ++opcode)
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
            if (mode==CS_MODE_64) {
                for (unsigned prefix : {0x02,0x12,0x42,0x72,0x82,0xe2,0xf2})
                    for (unsigned w : {0,1})
                        for (unsigned v2 : {0,8})
                            for (unsigned ll : {0,1,2,3}) {
                                const uint8_t header[4]={0x62,uint8_t(prefix),uint8_t(0x7d|(w<<7)),
                                                         uint8_t((ll<<5)|v2)};
                                check(header,4,0x90,0xc0);
                            }
            }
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
    if (munmap(pages,2*page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " 0\n",attempted,accepted,callback);
}
