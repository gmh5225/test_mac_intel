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
            auto check=[&](const uint8_t *header, unsigned h) {
                std::array<uint8_t, 15> bytes{};
                if (h) memcpy(bytes.data(),header,h);
                for (unsigned opcode : {0x37,0x38,0x3a,0xa3,0xa4,0xa5,0xac,0xad,0xdb,0xdc,0xdd,0xde,0xdf,0xe0})
                    for (unsigned mr = 0; mr < 256; ++mr) {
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
            constexpr uint8_t prefixes[][5] = {
                {1,0x0f}, {2,0x66,0x0f}, {2,0x40,0x0f}, {2,0x48,0x0f},
                {3,0x66,0x0f,0x38}, {3,0x66,0x48,0x0f},
                {4,0x66,0x4f,0x0f,0x38}, {4,0x66,0x40,0x0f,0x38},
            };
            for (const auto &row : prefixes)
                check(row+1,row[0]);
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
