#include <capstone/capstone.h>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>

int main(int argc, char **argv) {
    if (argc != 2) return 1;
    std::ifstream file(argv[1], std::ios::binary);
    std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(file)), {});
    if (bytes.empty()) return 2;
    csh handle;
    auto mode = cs_mode(CS_MODE_RISCV64 | CS_MODE_RISCV_C | CS_MODE_RISCV_A | CS_MODE_RISCV_FD);
    if (cs_open(CS_ARCH_RISCV, mode, &handle) != CS_ERR_OK) return 3;
    if (cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON) != CS_ERR_OK) return 4;
    cs_insn *record = cs_malloc(handle);
    if (!record) return 5;
    const uint8_t *p = bytes.data();
    size_t left = bytes.size();
    uint64_t address = 0x100000;
    unsigned upper = 0, stack = 0, decoded = 0;
    while (left) {
        const uint8_t *start = p;
        if (!cs_disasm_iter(handle, &p, &left, &address, record)) {
            size_t skip = left >= 2 ? 2 : 1;
            p += skip;
            left -= skip;
            address += skip;
            continue;
        }
        ++decoded;
        if (record->size != 2) continue;
        const unsigned word = start[0] | (unsigned(start[1]) << 8);
        const unsigned rd = (word >> 7) & 31;
        if ((word & 0xe003) != 0x6001 || !rd || !(word & 0x107c)) continue;
        if (record->id != (rd == 2 ? RISCV_INS_C_ADDI16SP : RISCV_INS_C_LUI)) return 6;
        if (rd == 2) ++stack; else ++upper;
    }
    cs_free(record, 1);
    cs_close(&handle);
    std::printf("%u %u %u\n", decoded, stack, upper);
    return decoded && stack + upper ? 0 : 7;
}

