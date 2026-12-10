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
            constexpr uint8_t lead[][4] = {
                {0}, {1,0x66}, {1,0x0f}, {2,0x66,0x0f},
                {2,0x40,0x0f}, {2,0xc5,0xfd}, {3,0xc4,0xe1,0xf9},
            };
            for (const auto &prefix : lead) {
                const unsigned h = prefix[0];
                std::array<uint8_t, 15> bytes{};
                memcpy(bytes.data(), prefix+1, h);
                for (unsigned opcode : {0x01,0x21,0x81,0x83,0x8b,0x6f,0xa4,0xc7,0xf7}) {
                    bytes[h] = static_cast<uint8_t>(opcode);
                    for (unsigned mr=0; mr<=255; ++mr) {
                        bytes[h+1] = static_cast<uint8_t>(mr);
                        const unsigned variants = mode!=CS_MODE_16 && !h && mr < 0xc0 && (mr & 7)==4 ? 256 : 1;
                        for (unsigned sib=0; sib<variants; ++sib) {
                            bytes[h+2] = static_cast<uint8_t>(sib);
                            const auto tail=primary_tails[(mr+sib)%std::size(primary_tails)];
                            memcpy(bytes.data()+h+3,tail,6);
                            for (unsigned len=0; len<=h+9; ++len) {
                                memcpy(pages+page-len,bytes.data(),len);
                                pair.run(pages+page-len,len,(opcode&1)?UINT64_MAX:UINT64_C(0xfffffffc));
                            }
                        }
                    }
                }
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
