#include <capstone/capstone.h>
#include <dlfcn.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>

struct API {
    void *lib;
    csh handle{};
    cs_insn *record{};
    decltype(&cs_open) open;
    decltype(&cs_close) close;
    decltype(&cs_option) option;
    decltype(&cs_malloc) alloc;
    decltype(&cs_disasm_iter) iter;
    decltype(&cs_free) free_record;

    template<class Function>
    Function symbol(const char *name)
    {
        auto ptr = dlsym(lib,name);
        if (!ptr) throw std::runtime_error(name);
        return reinterpret_cast<Function>(ptr);
    }

    explicit API(const char *path) : lib(dlopen(path,RTLD_NOW|RTLD_LOCAL))
    {
        if (!lib) throw std::runtime_error(dlerror());
        open = symbol<decltype(open)>("cs_open");
        close = symbol<decltype(close)>("cs_close");
        option = symbol<decltype(option)>("probe_option");
        alloc = symbol<decltype(alloc)>("cs_malloc");
        iter = symbol<decltype(iter)>("cs_disasm_iter");
        free_record = symbol<decltype(free_record)>("cs_free");
    }

    void begin(cs_mode mode)
    {
        if (open(CS_ARCH_AARCH64,mode,&handle) != CS_ERR_OK ||
            option(handle,CS_OPT_DETAIL,CS_OPT_ON) != CS_ERR_OK ||
            !(record = alloc(handle)) || !record->detail)
            throw std::runtime_error("AArch64 detail setup");
        // cs_malloc() allocates the record; a zero-length decode does not initialize it.
        std::memset(record,0x5a,offsetof(cs_insn,detail));
        std::memset(record->detail,0x5a,sizeof(cs_detail));
    }

    void end()
    {
        free_record(record,1);
        if (close(&handle) != CS_ERR_OK) throw std::runtime_error("AArch64 close");
    }

    ~API() { dlclose(lib); }
};

struct Input {
    std::array<uint8_t,8> bytes{};
    unsigned size{};
};

static bool pair(API &a, API &b, const Input &entry, unsigned length, uint64_t address)
{
    const uint8_t *left = entry.bytes.data(), *right = left;
    size_t a_left = length, b_left = length;
    uint64_t a_pc = address, b_pc = address;
    const bool x = a.iter(a.handle,&left,&a_left,&a_pc,a.record);
    const bool y = b.iter(b.handle,&right,&b_left,&b_pc,b.record);
    if (x != y || left != right || a_left != b_left || a_pc != b_pc ||
        std::memcmp(a.record,b.record,offsetof(cs_insn,detail)) ||
        std::memcmp(a.record->detail,b.record->detail,sizeof(cs_detail))) {
        std::cerr << "AArch64 record mismatch at " << std::hex << address << " bytes";
        for (unsigned j = 0; j < length; ++j) std::cerr << ' ' << unsigned(entry.bytes[j]);
        const uint8_t *a_detail = reinterpret_cast<const uint8_t *>(a.record->detail);
        const uint8_t *b_detail = reinterpret_cast<const uint8_t *>(b.record->detail);
        for (size_t n = 0; n != sizeof(cs_detail); ++n)
            if (a_detail[n] != b_detail[n]) {
                std::cerr << " detail @" << n << ' ' << unsigned(a_detail[n])
                          << " versus " << unsigned(b_detail[n]);
                break;
            }
        std::cerr << '\n';
        std::exit(1);
    }
    return x;
}

int main(int argc,char **argv)
{
    if (argc != 4) return 2;
    API a(argv[1]),b(argv[2]);
    std::ifstream input(argv[3]);
    std::vector<Input> fixtures;
    for (std::string text; std::getline(input,text);) {
        Input value;
        if (text.size() < 4 || text.size() > 16 || (text.size() & 3)) return 2;
        value.size = unsigned(text.size()/2);
        for (unsigned byte = 0; byte < value.size; ++byte)
            value.bytes[byte] = uint8_t(std::stoul(text.substr(byte*2,2),nullptr,16));
        fixtures.push_back(value);
    }
    if (fixtures.empty()) return 2;
    constexpr uint32_t little = CS_MODE_LITTLE_ENDIAN;
    constexpr uint32_t big = static_cast<uint32_t>(CS_MODE_BIG_ENDIAN);
    constexpr uint32_t apple = CS_MODE_APPLE_PROPRIETARY;
    constexpr uint32_t modes[] = { little, apple, big, big | apple };
    for (const uint32_t bits : modes) {
        const auto mode = cs_mode(bits);
        a.begin(mode);
        b.begin(mode);
        uint64_t attempted = 0, accepted = 0;
        for (unsigned phase = 0; phase != 7; ++phase) {
            for (API *api : {&a, &b}) {
                const size_t detail = phase == 0 || phase == 3 || phase == 6 ? CS_OPT_ON : CS_OPT_OFF;
                const size_t requested_mode = phase >= 5 ? bits | big : bits;
                if (api->option(api->handle, CS_OPT_MODE, requested_mode) ||
                    api->option(api->handle, CS_OPT_DETAIL, detail) ||
                    api->option(api->handle, CS_OPT_TEXT, phase == 2 ? CS_OPT_ON : CS_OPT_OFF) ||
                    api->option(api->handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_DEFAULT))
                    return 2;
            }
            uint64_t address = UINT64_C(0x100000000);
            for (auto entry : fixtures) {
                if ((bits & big) || phase >= 5)
                    std::reverse(entry.bytes.begin(), entry.bytes.begin()+entry.size);
                for (unsigned length : {0u, 1u, 2u, 3u, 4u}) {
                    ++attempted;
                    accepted += pair(a, b, entry, length, address);
                }
                address += 8;
            }
        }
        std::cout << uint32_t(mode) << ' ' << attempted << ' ' << accepted << '\n';
        a.end();
        b.end();
    }
}
