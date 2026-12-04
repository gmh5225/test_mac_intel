#include "arch/X86/X86SimpleOutput.h"

struct ScalarDetailInput {
    struct X86SimpleOutput row;
    uint16_t first, second;
    uint8_t opcode, rex, modrm;
};

