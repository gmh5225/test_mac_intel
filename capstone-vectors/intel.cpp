#include <capstone/capstone.h>
#include <array>
#include <cinttypes>
#include <cstdio>
#include <cstring>
#include <dlfcn.h>
#include <stdexcept>
#include <sys/mman.h>
#include <unistd.h>

struct Api {
    void *library;
    csh handle = 0;
    decltype(&cs_option) option;
    decltype(&cs_disasm_iter) iter;
    decltype(&cs_errno) error;
    decltype(&cs_regs_access) access;

    template<class F> F symbol(const char *name) {
        auto result = reinterpret_cast<F>(dlsym(library, name));
        if (!result)
            throw std::runtime_error(name);
        return result;
    }
    explicit Api(const char *path) : library(dlopen(path, RTLD_NOW | RTLD_LOCAL)) {
        if (!library)
            throw std::runtime_error(dlerror());
        option = symbol<decltype(option)>("cs_probe_public_option");
        iter = symbol<decltype(iter)>("cs_disasm_iter");
        error = symbol<decltype(error)>("cs_errno");
        access = symbol<decltype(access)>("cs_regs_access");
    }
    void open(cs_mode mode) {
        if (symbol<decltype(&cs_open)>("cs_open")(CS_ARCH_MIPS, mode, &handle)) {
            std::fprintf(stderr, "cs_open MIPS mode 0x%x failed\n", unsigned(mode));
            throw std::runtime_error("cs_open");
        }
    }
    void close() { symbol<decltype(&cs_close)>("cs_close")(&handle); }
    ~Api() { dlclose(library); }
};

int main(int argc, char **argv)
{
    if (argc != 4)
        return 2;
    const auto page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, 2 * page, PROT_READ | PROT_WRITE,
                                             MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages + page, page, PROT_NONE))
        return 2;
    constexpr unsigned modes[] = {
        CS_MODE_MIPS16, CS_MODE_MIPS32, CS_MODE_MIPS64, CS_MODE_MIPS32R2,
        CS_MODE_MIPS32R6, CS_MODE_MIPS64R2, CS_MODE_MIPS64R6, CS_MODE_MICRO,
        CS_MODE_MICRO32R3, CS_MODE_MICRO32R6, CS_MODE_NMS1, CS_MODE_I7200,
    };
    Api peers[] = {Api(argv[1]), Api(argv[2])};
    uint64_t total = 0, accepted = 0, accesses = 0;
    unsigned changed_route = 0;
    for (unsigned isa : modes)
        for (bool be : {false, true}) {
            const auto mode = static_cast<cs_mode>(isa | (be ? CS_MODE_BIG_ENDIAN : 0));
            for (auto &api : peers)
                api.open(mode);
            using Route = const void *(*)(csh);
            const auto entry_route = peers[1].symbol<Route>("cs_probe_decoder");
            const void *default_decoder = entry_route(peers[1].handle);
            for (unsigned state = 0; state < 6; ++state) {
                for (auto &api : peers)
                    if (api.option(api.handle, CS_OPT_MODE, mode) ||
                        api.option(api.handle, CS_OPT_DETAIL,
                                   state == 0 || state == 4 ? CS_OPT_ON :
                                   state == 2 || state == 5 ? (CS_OPT_ON | CS_OPT_DETAIL_REAL) : CS_OPT_OFF) ||
                        api.option(api.handle, CS_OPT_TEXT, state >= 3 ? CS_OPT_OFF : CS_OPT_ON))
                        return 3;
                const bool active = entry_route(peers[1].handle) != default_decoder;
                const bool eligible = isa == CS_MODE_MIPS32 || isa == CS_MODE_MIPS64 ||
                                      isa == CS_MODE_MIPS32R2 || isa == CS_MODE_MIPS64R2;
                const bool expected = strcmp(argv[3],"mixed") == 0 && eligible && state == 3;
                if (active != expected) {
                    std::fprintf(stderr, "%s mode %x state %u active %d expected %d\n",
                                 argv[3], unsigned(mode), state, active, expected);
                    throw std::runtime_error("MIPS option selected the wrong decoder");
                }
                changed_route += active;
                auto check = [&](uint32_t word, unsigned len) {
                    uint8_t encoding[6];
                    for (unsigned i = 0; i < 4; ++i)
                        encoding[i] = uint8_t(word >> (8 * (be ? 3 - i : i)));
                    encoding[4] = uint8_t(word >> 8);
                    encoding[5] = uint8_t(word >> 16);
                    auto *start = pages + page - len;
                    memcpy(start, encoding, len);
                    cs_insn insn[2];
                    cs_detail detail[2];
                    const uint8_t *cur[] = {start, start};
                    size_t left[] = {len, len};
                    uint64_t address = (word & 1) ? UINT64_MAX - 3 : UINT64_C(0x8000080);
                    uint64_t pc[] = {address, address};
                    bool ok[2];
                    cs_err errors[2];
                    for (unsigned i = 0; i < 2; ++i) {
                        memset(&insn[i], 0x5a, sizeof(cs_insn));
                        memset(&detail[i], 0x5a, sizeof(cs_detail));
                        insn[i].is_alias = insn[i].usesAliasDetails = true;
                        insn[i].illegal = false;
                        insn[i].detail = &detail[i];
                        ok[i] = peers[i].iter(peers[i].handle, &cur[i], &left[i], &pc[i], &insn[i]);
                        errors[i] = peers[i].error(peers[i].handle);
                        if (insn[i].detail != &detail[i])
                            throw std::runtime_error("detail ownership");
                        insn[i].detail = nullptr;
                    }
                    if (ok[0] != ok[1] || cur[0] != cur[1] || left[0] != left[1] ||
                        pc[0] != pc[1] || errors[0] != errors[1] ||
                        memcmp(insn, insn+1, sizeof(cs_insn)) ||
                        memcmp(detail, detail+1, sizeof(cs_detail))) {
                        fprintf(stderr, "MIPS mismatch mode 0x%x word 0x%08" PRIx32 " len %u state %u\n",
                                unsigned(mode), word, len, state);
                        fprintf(stderr, "id %u/%u alias %" PRIu64 "/%" PRIu64
                                        " is_alias %d/%d alias_details %d/%d illegal %d/%d\n",
                                insn[0].id, insn[1].id, insn[0].alias_id, insn[1].alias_id,
                                insn[0].is_alias, insn[1].is_alias, insn[0].usesAliasDetails,
                                insn[1].usesAliasDetails, insn[0].illegal, insn[1].illegal);
                        const auto first_difference = [](const void *a, const void *b, size_t size) {
                            const auto *left = static_cast<const uint8_t *>(a);
                            const auto *right = static_cast<const uint8_t *>(b);
                            size_t i = 0;
                            while (i < size && left[i] == right[i]) ++i;
                            return i;
                        };
                        fprintf(stderr, "first differing byte insn %zu/%zu, detail %zu/%zu\n",
                                first_difference(insn, insn+1, sizeof(cs_insn)), sizeof(cs_insn),
                                first_difference(detail, detail+1, sizeof(cs_detail)), sizeof(cs_detail));
                        throw std::runtime_error("record mismatch");
                    }
                    if (ok[0] && (++accepted & 7) == 0) {
                        cs_regs reads[2] = {}, writes[2] = {};
                        uint8_t nr[2] = {}, nw[2] = {};
                        for (unsigned i = 0; i < 2; ++i) {
                            insn[i].detail = &detail[i];
                            errors[i] = peers[i].access(peers[i].handle, &insn[i], reads[i], &nr[i],
                                                         writes[i], &nw[i]);
                        }
                        if (errors[0] != errors[1] || nr[0] != nr[1] || nw[0] != nw[1] ||
                            memcmp(reads, reads+1, sizeof(cs_regs)) ||
                            memcmp(writes, writes+1, sizeof(cs_regs)))
                            throw std::runtime_error("ordered register access");
                        ++accesses;
                    }
                    ++total;
                };
                constexpr unsigned low[] = {0, 1, 0x1f, 0x3ff, 0x7fff, 0x8000, 0xffff};
                for (unsigned major = 0; major < 64; ++major)
                    for (unsigned fn = 0; fn < 64; ++fn)
                        for (unsigned sub = 0; sub < std::size(low); ++sub) {
                            const uint32_t fields = ((fn + sub) & 31) << 21 |
                                                    ((major + sub) & 31) << 16;
                            const uint32_t base = major << 26 | fields;
                            check(base | (low[sub] & 0xffc0) | fn, 4);
                            check(base | low[sub], (major + fn + sub) % 7);
                        }
                for (uint32_t half = 0; half < 65536; ++half) {
                    check(half | (uint32_t(0x035f) << 16), 2);
                    check((half << 16) | 0x035f, 4);
                    check((half << 16) | 0x027e, 6);
                }
            }
            for (auto &api : peers)
                api.close();
        }
    if (munmap(pages, 2 * page))
        return 2;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %u\n", total, accepted, accesses, changed_route);
}
