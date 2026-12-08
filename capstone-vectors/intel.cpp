#include "guard-intel.h"
#include <cstdarg>
#include <cstdlib>

static unsigned callback_calls;
static int format_with_callback(char *out, size_t size, const char *format, va_list args)
{
    ++callback_calls;
    return std::vsnprintf(out, size, format, args);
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
    const uint8_t prefixes[][3] = {
        {0}, {1, 0x0f}, {1, 0x66}, {1, 0xf2}, {1, 0xf3}, {1, 0x40},
        {1, 0x4f}, {2, 0x66, 0x0f}, {2, 0x4f, 0x0f}, {2, 0x0f, 0x38},
    };
    uint64_t total = 0, valid = 0, registers = 0;
    for (cs_mode mode : {CS_MODE_16, CS_MODE_32, CS_MODE_64}) {
        for (unsigned state = 0; state != (mode == CS_MODE_64 ? 12 : 6); ++state) {
            Pair pair(argv[1], argv[2], mode, state % 6, state >= 6);
            auto guarded = [&](const auto &bytes, size_t len, uint64_t target) {
                auto *at = pages + page - len;
                if (len)
                    memcpy(at, bytes.data(), len);
                pair.run(at, len, target);
            };
            for (auto &prefix : prefixes) {
                for (unsigned opcode = 0; opcode != 256; ++opcode) {
                    for (unsigned mr = 0; mr != 256; ++mr) {
                        std::array<uint8_t, 15> bytes{0, 0, 0, 0, 0x80, 0x7f,
                                                      0x44, 0x24, 0, 0x66, 0xc9, 0, 0, 0, 0};
                        const unsigned start = prefix[0];
                        memcpy(bytes.data(), prefix + 1, start);
                        bytes[start] = uint8_t(opcode);
                        bytes[start + 1] = uint8_t(mr);
                        guarded(bytes, bytes.size(), UINT64_C(0xfffffffe));
                        if ((mr & 31) == 4)
                            guarded(bytes, start + 1 + (mr >> 5), UINT64_C(0xfffffffffffffffe));
                    }
                }
            }
            uint32_t rng = 0xe867b51du;
            auto next_byte = [&]() {
                rng ^= rng << 13;
                rng ^= rng >> 17;
                rng ^= rng << 5;
                return uint8_t(rng);
            };
            const uint8_t vector_prefixes[] = {0xc5, 0xc4, 0x62, 0x8f};
            for (unsigned i = 0; i != (1u << 18); ++i) {
                std::array<uint8_t, 15> bytes;
                for (auto &byte : bytes)
                    byte = next_byte();
                bytes[0] = vector_prefixes[i & 3];
                guarded(bytes, bytes.size(), UINT64_C(0x7ffffffffffffffe));
                guarded(bytes, next_byte() & 15, UINT64_C(0xfffffffe));
            }
            if (mode == CS_MODE_64) {
                const uint8_t transfers[][6] = {
                    {2, 0x0f, 0x28}, {3, 0x44, 0x0f, 0x29},
                    {3, 0x66, 0x0f, 0x6f}, {3, 0xf3, 0x0f, 0x7f},
                    {3, 0xc5, 0xfd, 0x6f}, {3, 0xc5, 0xfe, 0x7f},
                    {3, 0xc5, 0xfc, 0x28}, {3, 0xc5, 0xf8, 0x29},
                    {5, 0x62, 0xf1, 0xfd, 0x48, 0x6f}, {5, 0x62, 0xf1, 0x7e, 0x48, 0x7f},
                    {5, 0x62, 0xf1, 0x7c, 0x48, 0x28}, {5, 0x62, 0xf1, 0x7c, 0x48, 0x29},
                };
                const uint32_t displacements[] = {0, 1, 9, 10, 127, 128, 255, 256,
                    0x7fffffffu, 0x80000000u, 0xffffff80u, 0xffffff7fu, 0xffffffffu};
                for (const auto &transfer : transfers)
                    for (unsigned mr = 0; mr < 256; ++mr)
                        for (uint32_t disp : displacements) {
                            std::array<uint8_t, 15> bytes{};
                            const size_t start = transfer[0];
                            memcpy(bytes.data(), transfer + 1, start);
                            bytes[start] = uint8_t(mr);
                            const bool sib = (mr & 7) == 4;
                            if (sib)
                                bytes[start + 1] = (mr & 0x10) ? 0x24 : 0x8d;
                            for (unsigned i = 0; i < 4; ++i)
                                bytes[start + 1 + sib + i] = uint8_t(disp >> (8 * i));
                            guarded(bytes, bytes.size(), UINT64_C(0x7ffffffffffffffe));
                            guarded(bytes, start + 1 + sib, UINT64_C(0xffffffffffffffff));
                        }
            }
            if (mode == CS_MODE_64) {
                // Exercise all register pairs and memory shapes, including the
                // SIB and explicit immediate forms that the fast path leaves
                // to the established decoder. The last byte ends at a guard.
                for (bool packed_double : {false, true})
                    for (unsigned rex = 0x3f; rex <= 0x4f; ++rex)
                        for (unsigned modrm = 0; modrm < 256; ++modrm)
                            for (unsigned predicate = 0; predicate < 256; ++predicate) {
                                std::array<uint8_t, 15> bytes{};
                                unsigned offset = 0;
                                if (packed_double)
                                    bytes[offset++] = 0x66;
                                if (rex >= 0x40)
                                    bytes[offset++] = uint8_t(rex);
                                bytes[offset++] = 0x0f;
                                bytes[offset++] = 0xc2;
                                bytes[offset++] = uint8_t(modrm);
                                const bool memory = modrm < 0xc0;
                                const unsigned mod = modrm >> 6;
                                const unsigned rm = modrm & 7;
                                const bool sib = memory && rm == 4;
                                const unsigned sib_code = predicate & 1 ? 0x8d : 0x24;
                                if (sib)
                                    bytes[offset++] = uint8_t(sib_code);
                                if (memory) {
                                    const bool no_base = !mod && (rm == 5 || (sib && (sib_code & 7) == 5));
                                    const unsigned disp = (mod == 2 || no_base) ? 4 : mod;
                                    for (unsigned j = 0; j < disp; ++j)
                                        bytes[offset++] = uint8_t(predicate + j * 23);
                                }
                                bytes[offset++] = uint8_t(predicate);
                                guarded(bytes, offset, UINT64_C(0x77fffc0010));
                                guarded(bytes, offset - 1, UINT64_C(0x77fffc0010));
                            }
            }
            total += pair.tests;
            valid += pair.valid;
            registers += pair.register_cases / 8;
        }
    }
    unsigned transitions=0;
    const cs_opt_mem allocator={std::malloc,std::calloc,std::realloc,std::free,format_with_callback};
    const uint8_t sequences[][10]={
        {0x48,0x8b,0x80,0x12,0x34,0x56,0x78},
        {0xc5,0xfd,0x6f,0x85,0x00,0x01,0x00,0x00},
        {0x62,0xf1,0xfd,0x48,0x6f,0x94,0x8d,0x10,0x32,0x54},
        {0xc7,0x40,0xf0,0x01,0x23,0x45,0x87},
        {0x83,0xe8,0xfc},
        {0x66,0x0f,0xfd,0xc1},
    };
    for (bool custom : {false,true}) {
        Pair pair(argv[1],argv[2],CS_MODE_64,1,true,custom?&allocator:nullptr);
        auto set=[&](cs_opt_type key,size_t value) {
            if(pair.a.option(pair.a.handle,key,value) || pair.b.option(pair.b.handle,key,value))
                throw std::runtime_error("live option");
        };
        for(cs_mode mode : {CS_MODE_64,CS_MODE_32,CS_MODE_16,
                static_cast<cs_mode>(CS_MODE_64 | CS_MODE_X86_AMD),CS_MODE_64}) {
            set(CS_OPT_MODE,mode);
            for(size_t syntax : {CS_OPT_SYNTAX_DEFAULT, CS_OPT_SYNTAX_ATT,
                                  CS_OPT_SYNTAX_MASM, CS_OPT_SYNTAX_INTEL}) {
                set(CS_OPT_SYNTAX,syntax);
                for(size_t detail : {CS_OPT_OFF,CS_OPT_ON,CS_OPT_DETAIL_REAL,CS_OPT_OFF}) {
                    set(CS_OPT_DETAIL,detail);
                    pair.detail=detail!=CS_OPT_OFF;
                    for(size_t text : {CS_OPT_OFF,CS_OPT_ON}) {
                        set(CS_OPT_TEXT,text);
                        for(size_t numeric : {CS_OPT_UNSIGNED,CS_OPT_MNEMONIC}) {
                            if(numeric==CS_OPT_UNSIGNED)
                                set(CS_OPT_UNSIGNED,CS_OPT_ON);
                            else
                                set(CS_OPT_UNSIGNED,CS_OPT_OFF);
                            cs_opt_mnem mnemonic={X86_INS_MOV,numeric==CS_OPT_MNEMONIC?"probe_mov":nullptr};
                            set(CS_OPT_MNEMONIC,reinterpret_cast<size_t>(&mnemonic));
                            for(const auto &code : sequences) {
                                pair.run(code,sizeof(code),UINT64_C(0xfffffffe));
                                ++transitions;
                            }
                        }
                    }
                }
            }
        }
    }
    if (callback_calls == 0)
        return 4;
    if (munmap(pages, 2 * page))
        return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %u\n", total, valid, registers, transitions);
}
