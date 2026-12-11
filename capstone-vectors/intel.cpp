#include <capstone/capstone.h>
#include <array>
#include <cinttypes>
#include <cstdio>
#include <cstdlib>
#include <cstdarg>
#include <cstring>
#include <dlfcn.h>
#include <stdexcept>
#include <sys/mman.h>
#include <unistd.h>

struct Calls {
    uint64_t formatter{}, allocator{}, hash{};
};

struct Api {
    explicit Api(const char *path) : lib(dlopen(path, RTLD_LOCAL | RTLD_NOW)) {
        if (!lib) throw std::runtime_error(dlerror());
        option = lookup<decltype(option)>("cs_probe_public_option");
        open = lookup<decltype(open)>("cs_open");
        close = lookup<decltype(close)>("cs_close");
        iter = lookup<decltype(iter)>("cs_disasm_iter");
        error = lookup<decltype(error)>("cs_errno");
        access = lookup<decltype(access)>("cs_regs_access");
    }
    ~Api() { dlclose(lib); }

    template<class T> T lookup(const char *name) {
        auto p = reinterpret_cast<T>(dlsym(lib, name));
        if (!p) throw std::runtime_error(name);
        return p;
    }

    void set(cs_opt_type type, size_t value) const {
        if (option(handle, type, value) != CS_ERR_OK) throw std::runtime_error("option");
    }

    void *lib;
    csh handle{};
    decltype(&cs_option) option;
    decltype(&cs_open) open;
    decltype(&cs_close) close;
    decltype(&cs_disasm_iter) iter;
    decltype(&cs_errno) error;
    decltype(&cs_regs_access) access;
};

static Api *active;
static Calls calls;
static bool toggle;

static int CAPSTONE_API format(char *out, size_t size, const char *fmt, va_list args)
{
    ++calls.formatter;
    const int n = std::vsnprintf(out, size, fmt, args);
    for (const char *p = fmt; *p; ++p)
        calls.hash = (calls.hash ^ uint8_t(*p)) * UINT64_C(1099511628211);
    if (toggle) {
        toggle = false;
        active->set(CS_OPT_DETAIL, CS_OPT_ON | CS_OPT_DETAIL_REAL);
    }
    return n;
}

static void *CAPSTONE_API allocate(size_t count, size_t size)
{
    ++calls.allocator;
    calls.hash = (calls.hash ^ count ^ (size << 8)) * UINT64_C(1099511628211);
    return std::calloc(count, size);
}

static void CAPSTONE_API deallocate(void *ptr)
{
    ++calls.allocator;
    calls.hash = (calls.hash ^ (ptr != nullptr)) * UINT64_C(1099511628211);
    std::free(ptr);
}

static void check(bool equal, const char *what, unsigned mode, unsigned state, uint32_t word, size_t n)
{
    if (equal) return;
    std::fprintf(stderr, "%s mode %x state %u word %08" PRIx32 " size %zu\n", what, mode, state, word, n);
    throw std::runtime_error(what);
}

int main(int argc, char **argv)
{
    if (argc != 3) return 2;
    const auto page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, 2 * page, PROT_READ | PROT_WRITE,
                                             MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page, page, PROT_NONE)) return 2;
    Api apis[] = {Api(argv[1]), Api(argv[2])};
    constexpr uint32_t examples[] = {
        0xaa0103e0, 0xeb02003f, 0xd503201f, 0xd10003ff, 0xb24003e0,
        0xd3407c20, 0xd503233f, 0xd53b4200, 0xd50b7420, 0x4c407020,
    };
    uint64_t attempted = 0, accepted = 0, access_count = 0, formatter_count = 0, allocator_count = 0;
    for (unsigned hooks = 0; hooks < 4; ++hooks) {
        const cs_opt_mem mem = {std::malloc, hooks & 2 ? allocate : std::calloc,
            std::realloc, hooks & 2 ? deallocate : std::free,
            hooks & 1 ? format : std::vsnprintf};
        for (auto &api : apis)
            if (api.option(0, CS_OPT_MEM, reinterpret_cast<size_t>(&mem))) return 3;
        for (unsigned isa : {unsigned(CS_MODE_LITTLE_ENDIAN), unsigned(CS_MODE_APPLE_PROPRIETARY)})
            for (bool big : {false, true}) {
                const auto mode = static_cast<cs_mode>(isa | (big ? CS_MODE_BIG_ENDIAN : 0));
                for (auto &api : apis)
                    if (api.open(CS_ARCH_AARCH64, mode, &api.handle)) return 4;
                for (unsigned state = 0; state < 16; ++state) {
                    const size_t detail_state = std::array<size_t, 4>{CS_OPT_OFF, CS_OPT_ON,
                        CS_OPT_DETAIL_REAL, CS_OPT_ON | CS_OPT_DETAIL_REAL}[state % 4];
                    for (auto &api : apis) {
                        api.set(CS_OPT_TEXT, (state & 4) ? CS_OPT_OFF : CS_OPT_ON);
                        api.set(CS_OPT_UNSIGNED, (state & 8) ? CS_OPT_ON : CS_OPT_OFF);
                    }
                    uint32_t rand = 0x29eb6f97u;
                    for (unsigned i = 0; i < (1U << 15); ++i) {
                        rand ^= rand << 13;
                        rand ^= rand >> 17;
                        rand ^= rand << 5;
                        const uint32_t word = i % 16 < 8 ? rand : examples[(i / 4) % std::size(examples)];
                        const size_t n = (i % 8 == 0) ? (i >> 3) % 8 : 4;
                        uint8_t *bytes = pages + page - n;
                        for (size_t j = 0; j < n; ++j)
                            bytes[j] = uint8_t(word >> (8 * (big ? 3 - (j & 3) : (j & 3))));
                        cs_insn insn[2]{};
                        cs_detail details[2]{};
                        cs_regs read[2]{}, write[2]{};
                        uint8_t nr[2]{}, nw[2]{};
                        size_t remaining[2] = {n, n};
                        const uint8_t *cursor[2] = {bytes, bytes};
                        const auto address = i & 1 ? UINT64_C(0x80008000) : UINT64_MAX - 3;
                        uint64_t pc[2] = {address, address};
                        Calls seen[2]{};
                        cs_err error[2]{};
                        bool ok[2]{};
                        const bool storage = i % 8 != 1;
                        for (unsigned k = 0; k < 2; ++k) {
                            std::memset(&insn[k], 0x5a, sizeof(cs_insn));
                            std::memset(&details[k], 0x5a, sizeof(cs_detail));
                            auto &api = apis[k];
                            api.set(CS_OPT_DETAIL, detail_state);
                            insn[k].detail = storage ? &details[k] : nullptr;
                            calls = {};
                            active = &api;
                            toggle = (hooks & 1) && !(state & 4) && i % 32 == 2;
                            ok[k] = api.iter(api.handle, &cursor[k], &remaining[k], &pc[k], &insn[k]);
                            seen[k] = calls;
                            error[k] = api.error(api.handle);
                            check(insn[k].detail == (storage ? &details[k] : nullptr), "detail pointer", mode, state, word, n);
                            if (ok[k] && storage && detail_state & CS_OPT_ON && i % 7 == 0 &&
                                api.access(api.handle, &insn[k], read[k], &nr[k], write[k], &nw[k]))
                                throw std::runtime_error("register access error");
                            insn[k].detail = nullptr;
                        }
                        check(ok[0] == ok[1] && error[0] == error[1] && cursor[0] == cursor[1] &&
                              pc[0] == pc[1] && remaining[0] == remaining[1] &&
                              !std::memcmp(insn, insn + 1, sizeof(cs_insn)) &&
                              !std::memcmp(details, details + 1, sizeof(cs_detail)), "record", mode, state, word, n);
                        check(nr[0] == nr[1] && nw[0] == nw[1] && !std::memcmp(read, read + 1, sizeof(cs_regs)) &&
                              !std::memcmp(write, write + 1, sizeof(cs_regs)), "register access", mode, state, word, n);
                        check(seen[0].formatter == seen[1].formatter && seen[0].allocator == seen[1].allocator &&
                              seen[0].hash == seen[1].hash, "callback", mode, state, word, n);
                        accepted += ok[0];
                        ++attempted;
                        access_count += nr[0] > 0 || nw[0] > 0;
                        formatter_count += seen[0].formatter;
                        allocator_count += seen[0].allocator;
                    }
                }
                for (auto &api : apis)
                    if (api.close(&api.handle)) return 5;
            }
    }
    munmap(pages, 2 * page);
    if (!accepted || !access_count || !formatter_count) return 6;
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n", attempted,
                accepted, access_count, formatter_count, allocator_count);
}
