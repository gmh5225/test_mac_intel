#include <capstone/capstone.h>
struct X86SimpleRegister;
extern "C" bool X86_writeVectorOutput(const uint8_t *, size_t, cs_insn *,
                                       uint16_t *, const X86SimpleRegister *, bool);
extern "C" bool observed_plain(csh handle, bool wide, const uint8_t *code, size_t size,
                               cs_insn *record, uint16_t *length) {
    (void)handle;
    if (size < 2 || code[0] != 0x66 || (code[1] != 0x66 && code[1] != 0x2e))
        return false;
    return X86_writeVectorOutput(code, size, record, length, nullptr, wide);
}
