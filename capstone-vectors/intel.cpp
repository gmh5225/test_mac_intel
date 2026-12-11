#include "guard-intel.h"

static size_t skip(const uint8_t *code, size_t length, size_t offset, void *data)
{
    ++*static_cast<unsigned *>(data);
    return offset < length && (code[offset] & 1) ? 1 : 0;
}

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    const size_t page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, 2 * page, PROT_READ | PROT_WRITE,
                                             MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page, page, PROT_NONE))
        return 2;

    constexpr uint8_t heads[][5] = {
        {0}, {1,0x0f}, {1,0x40}, {1,0x48}, {1,0x49}, {1,0x66}, {1,0x67},
        {1,0xf2}, {1,0xf3}, {1,0xf0}, {2,0x48,0x0f}, {2,0x66,0x0f}, {2,0x67,0x0f},
        {2,0x66,0x48}, {2,0x0f,0x38}, {2,0x0f,0x3a}, {2,0x0f,0x0f},
        {3,0x66,0x48,0x0f}, {3,0x48,0x66,0x0f}, {3,0xf3,0x0f,0x38},
    };
    constexpr uint8_t tails[][10] = {
        {0x04,0x25,0x88,0x01,0x40,0x80,0xfe,0xf1,0x22,0x19},
        {0x05,0xc0,0x7f,0xfe,0x01,0x05,0x54,0x13,0x01,0x71},
        {0x24,0x65,0xea,0xc0,0x51,0x01,0x08,0x0e,0x91,0x09},
        {0xe5,0x0f,0x01,0xec,0xfd,0x98,0xde,0x56,0x12,0x00},
    };
    uint64_t attempted = 0, accepted = 0, callbacks = 0;
    for (const auto mode : {CS_MODE_16, CS_MODE_32, CS_MODE_64}) {
        for (unsigned state = 0; state < 3; ++state) {
            Pair pair(argv[1], argv[2], mode, state ? 4 : 0, false);
            unsigned calls[2] = {};
            cs_opt_skipdata options[2] = {{"db",skip,calls},{"db",skip,calls+1}};
            Api *api[] = {&pair.a, &pair.b};
            for (unsigned i = 0; i < 2; ++i) {
                auto h = api[i]->handle;
                if (api[i]->option(h, CS_OPT_TEXT, CS_OPT_OFF) ||
                    (state == 2 && (api[i]->option(h, CS_OPT_SKIPDATA, CS_OPT_ON) ||
                                    api[i]->option(h, CS_OPT_SKIPDATA_SETUP,
                                                   reinterpret_cast<size_t>(&options[i])))))
                    return 3;
            }
            for (const auto &head : heads) {
                const unsigned prefixes = head[0];
                std::array<uint8_t, 15> bytes{};
                memcpy(bytes.data(), head + 1, prefixes);
                for (unsigned opcode = 0; opcode < 256; ++opcode) {
                    bytes[prefixes] = uint8_t(opcode);
                    for (unsigned modrm = 0; modrm < 256; ++modrm) {
                        bytes[prefixes + 1] = uint8_t(modrm);
                        const auto &tail = tails[(opcode + modrm) % std::size(tails)];
                        memcpy(bytes.data() + prefixes + 2, tail, sizeof(tail));
                        const unsigned short_length = prefixes + (modrm & 3);
                        for (unsigned length : {short_length, 3u + prefixes + ((opcode + modrm) & 7), prefixes + 12}) {
                            auto *start = pages + page - length;
                            memcpy(start, bytes.data(), length);
                            pair.run(start, length, opcode & 1 ? UINT64_MAX : UINT64_C(0xfffffffc));
                        }
                    }
                }
            }
            if (mode == CS_MODE_64) {
                for (const uint8_t rep : {0x66u, 0x67u, 0xf2u, 0xf3u}) {
                    for (unsigned rex = 0; rex <= 16; ++rex) {
                        const unsigned offset = rex ? 3 : 2;
                        std::array<uint8_t, 15> bytes{};
                        bytes[0] = rep;
                        if (rex)
                            bytes[1] = 0x40 + rex - 1;
                        bytes[offset - 1] = 0x0f;
                        for (unsigned opcode = 0; opcode < 256; ++opcode) {
                            bytes[offset] = uint8_t(opcode);
                            for (unsigned mr = 0; mr < 256; ++mr) {
                                bytes[offset + 1] = uint8_t(mr);
                                const auto &tail = tails[(opcode + mr) % std::size(tails)];
                                memcpy(bytes.data() + offset + 2, tail, sizeof(tail));
                                for (unsigned length : {offset, offset + 1, offset + 2,
                                                        offset + 3, offset + 4,
                                                        offset + 5 + (mr & 3), 15u}) {
                                    auto *start = pages + page - length;
                                    memcpy(start, bytes.data(), length);
                                    pair.run(start, length, mr & 1 ? UINT64_MAX : UINT64_C(0xfffffffc));
                                }
                            }
                        }
                    }
                }
            }
            if (calls[0] != calls[1])
                throw std::runtime_error("skipdata callback counts");
            callbacks += calls[0];
            attempted += pair.tests;
            accepted += pair.valid;
        }
    }
    if (munmap(pages, 2 * page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " 0\n", attempted, accepted, callbacks);
}
