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
        {0x0f,0x01,0x08,0x0e,0x01,0x05}, {0x25,0x00,0x10,0x3e,0x00,0x05},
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
                    for (unsigned mr=0; mr<256; mr+=1) {
                        bytes[h]=static_cast<uint8_t>(opcode);
                        bytes[h+1]=static_cast<uint8_t>(mr);
                        const auto tail=primary_tails[(opcode+mr)%std::size(primary_tails)];
                        memcpy(bytes.data()+h+2,tail,6);
                        for (unsigned len : {h, h+1, h+2, h+3, h+8}) {
                           memcpy(pages+page-len,bytes.data(),len);
                           pair.run(pages+page-len,len,opcode & 1 ? UINT64_MAX : UINT64_C(0xfffffffc));
                        }
                    }
            };
            if (mode == CS_MODE_64 && state == 0) {
                // All VEX3 selectors plus reserved and extension maps.
                for (unsigned map = 0; map < 32; ++map) {
                    for (unsigned selector = 0; selector < 16; ++selector) {
                        const uint8_t payload = (selector & 7) | ((selector & 8) << 4) |
                                                ((map & 1) ? 0x78 : 0x38);
                        const uint8_t header[3] = {0xc4, static_cast<uint8_t>(0xe0 | map), payload};
                        check(header, 3);
                    }
                }
            } else {
                for (unsigned map : {1u, 2u, 3u, 5u, 7u, 31u}) {
                    const uint8_t header[3] = {0xc4, static_cast<uint8_t>(0xe0 | map),
                                               static_cast<uint8_t>((map & 1) ? 0x7d : 0x84)};
                    check(header, 3);
                }
            }
            if (mode == CS_MODE_64 && state == 0) {
                // Exercise all inverted register-extension bit combinations.
                for (uint8_t map : {1, 2, 3})
                    for (unsigned regs = 0; regs < 8; ++regs)
                        for (unsigned mod : {0x04, 0x05, 0x44, 0x84, 0xc0, 0xff})
                            for (unsigned opcode = 0; opcode < 256; ++opcode) {
                                uint8_t bytes[12] = {0xc4, static_cast<uint8_t>((regs << 5) | map),
                                    static_cast<uint8_t>(0x78 | (regs & 7)),
                                    static_cast<uint8_t>(opcode), static_cast<uint8_t>(mod), 0x25};
                                for (unsigned len : {5u, 6u, 9u, 10u, 12u}) {
                                    memcpy(pages + page - len, bytes, len);
                                    pair.run(pages + page - len, len, UINT64_C(0x1020304050607080));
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
