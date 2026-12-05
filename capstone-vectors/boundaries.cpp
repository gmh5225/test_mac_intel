#include <capstone/capstone.h>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <vector>

extern "C" size_t iced_trace(unsigned, const uint8_t *, size_t, uint64_t, uint8_t *);

int main(int argc, char **argv) {
    if (argc != 3) return 2;
    std::ifstream file(argv[1],std::ios::binary), index(argv[2]);
    std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(file)), {});
    csh handle = 0;
    if (cs_open(CS_ARCH_X86,CS_MODE_32,&handle) != CS_ERR_OK ||
        cs_option(handle,CS_OPT_TEXT,CS_OPT_OFF) != CS_ERR_OK) return 2;
    cs_insn *insn = cs_malloc(handle);
    if (!insn) return 2;
    size_t offset, span, functions=0, accepted=0, rejected=0, vex=0;
    uint64_t start;
    while (index >> offset >> span >> start) {
        if (offset > bytes.size() || !span || span > bytes.size()-offset) return 3;
        std::vector<uint8_t> wanted(span);
        size_t n = iced_trace(32,bytes.data()+offset,span,start,wanted.data());
        const uint8_t *p = bytes.data()+offset;
        size_t left = span, i = 0;
        uint64_t ip = start;
        while (left) {
            const uint8_t *before = p;
            uint64_t old = ip;
            bool ok = cs_disasm_iter(handle,&p,&left,&ip,insn);
            if (i >= n || wanted[i++] != (ok ? insn->size : 0)) {
                std::fprintf(stderr,"extent at %zu, byte %zu, instruction %zu\n",offset,span-left,i);
                return 4;
            }
            if (ok) {
                if (p != before + insn->size || ip != old+insn->size || !insn->size) return 5;
                vex += *before == 0xc5 || *before == 0xc4;
                ++accepted;
            } else {
                --left; ++p; ++ip; ++rejected;
            }
        }
        if (i != n) return 6;
        ++functions;
    }
    if (!index.eof() || !functions || !accepted) return 7;
    cs_free(insn,1); cs_close(&handle);
    std::printf("%zu %zu %zu %zu\n",functions,accepted,rejected,vex);
}
