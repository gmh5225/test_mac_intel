#include <capstone/capstone.h>
#include "arch/X86/X86ScanAdapter.h"
#include <cinttypes>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <vector>
extern "C" unsigned long long evex_register_headers, evex_register_tuples;
int main(int argc, char **argv) {
    if (argc != 7) return 2;
    csh handle;
    if (cs_open(CS_ARCH_X86, std::atoi(argv[3]) == 64 ? CS_MODE_64 : CS_MODE_32, &handle)) return 3;
    bool detail = std::atoi(argv[6]) != 0;
    if (cs_option(handle, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF) ||
        cs_option(handle, CS_OPT_SYNTAX, std::atoi(argv[5]) ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL)) return 4;
    auto next = std::atoi(argv[4]) ? cs_disasm_iter : X86_disasmIterText;
    std::ifstream input(argv[1], std::ios::binary), ranges(argv[2]);
    std::vector<uint8_t> raw{std::istreambuf_iterator<char>(input), {}};
    cs_insn record{}; cs_detail storage{}; record.detail=detail ? &storage : nullptr;
    size_t off, n; uint64_t ip, accepted=0, rejected=0;
    while (ranges >> off >> n >> ip) {
        if (off > raw.size() || n > raw.size()-off) return 5;
        const auto *p=raw.data()+off;
        while (n) {
            if (next(handle,&p,&n,&ip,&record)) { ++accepted; continue; }
            ++p; --n; ++ip; ++rejected;
        }
    }
    if (!ranges.eof()) return 6;
    std::printf("%" PRIu64 " %" PRIu64 " %llu %llu\n", accepted, rejected, evex_register_headers, evex_register_tuples);
    cs_close(&handle); return 0;
}
