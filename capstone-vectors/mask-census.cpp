#include <capstone/capstone.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <vector>
extern "C" uint32_t X86_readPackedScanRecord(cs_mode, const uint8_t *, size_t);
int main(int argc, char **argv) {
    if (argc != 4) return 2;
    const cs_mode mode = std::atoi(argv[1]) == 64 ? CS_MODE_64 : CS_MODE_32;
    std::ifstream text(argv[2], std::ios::binary), spans(argv[3]);
    std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(text)), {});
    csh h;
    cs_opt_mnem normal = {X86_INS_UD2, "ud2"};
    if (cs_open(CS_ARCH_X86, mode, &h) || cs_option(h, CS_OPT_MNEMONIC, (uintptr_t)&normal)) return 3;
    cs_insn *x = cs_malloc(h);
    if (!x) return 4;
    size_t off, left;
    uint64_t ip, accepted = 0, rejected = 0, hits = 0, hash = 14695981039346656037ULL;
    while (spans >> off >> left >> ip) {
        if (off > bytes.size() || left > bytes.size() - off) return 5;
        const uint8_t *pc = bytes.data() + off;
        while (left) {
            uint32_t word = X86_readPackedScanRecord(mode, pc, left);
            bool ok = cs_disasm_iter(h, &pc, &left, &ip, x);
            if (word && (!ok || x->id != (word >> 8) || x->size != (uint8_t)word)) return 6;
            if (ok) {
                hits += !!word;
                ++accepted;
                hash = (hash ^ x->id) * 1099511628211ULL;
                hash = (hash ^ x->size) * 1099511628211ULL;
            } else {
                ++rejected; ++ip; ++pc; --left;
                hash = (hash ^ UINT32_MAX) * 1099511628211ULL;
            }
        }
    }
    cs_free(x, 1); cs_close(&h);
    std::printf("%llu %llu %llu %llu\n", (unsigned long long)accepted, (unsigned long long)rejected,
                (unsigned long long)hash, (unsigned long long)hits);
}

