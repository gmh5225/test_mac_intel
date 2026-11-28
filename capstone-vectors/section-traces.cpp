#include <capstone/capstone.h>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

extern "C" size_t iced_trace(unsigned, const uint8_t *, size_t, uint64_t, uint8_t *);
static void save(const std::string &path, const std::vector<uint8_t> &trace) {
    std::ofstream out(path, std::ios::binary);
    out.write(reinterpret_cast<const char *>(trace.data()), trace.size());
    if (!out) throw std::runtime_error("trace write failed");
}
int main(int argc, char **argv) {
    if (argc != 5) return 1;
    const unsigned bits = std::stoul(argv[1]);
    const uint64_t base = std::stoull(argv[2]);
    std::ifstream f(argv[3], std::ios::binary);
    const std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(f), {}};
    if (!f || bytes.empty() || (bits != 32 && bits != 64)) return 2;
    std::vector<uint8_t> iced(bytes.size());
    iced.resize(iced_trace(bits, bytes.data(), bytes.size(), base, iced.data()));
    save(std::string(argv[4]) + ".iced", iced);
    for (unsigned mode = 0; mode < 3; ++mode) {
        csh handle = 0;
        if (cs_open(CS_ARCH_X86, bits == 32 ? CS_MODE_32 : CS_MODE_64, &handle) ||
            cs_option(handle, CS_OPT_TEXT, mode ? CS_OPT_ON : CS_OPT_OFF) ||
            cs_option(handle, CS_OPT_DETAIL, mode == 2 ? CS_OPT_ON : CS_OPT_OFF)) return 3;
        cs_insn *insn = cs_malloc(handle);
        if (!insn) return 4;
        std::vector<uint8_t> capstone;
        const uint8_t *cursor = bytes.data();
        size_t left = bytes.size();
        uint64_t address = base;
        while (left != 0) {
            if (cs_disasm_iter(handle, &cursor, &left, &address, insn)) {
                if (!insn->size || insn->size > 15) return 5;
                capstone.push_back(static_cast<uint8_t>(insn->size));
            } else {
                capstone.push_back(0);
                ++cursor;
                --left;
                ++address;
            }
        }
        cs_free(insn, 1);
        cs_close(&handle);
        save(std::string(argv[4]) + ".cs" + std::to_string(mode), capstone);
    }
}

