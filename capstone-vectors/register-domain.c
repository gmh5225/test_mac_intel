/* Check the complete prefixless opcode-register MCInst without using the candidate's register map. */
#include "arch/X86/X86Disassembler.h"
#define GET_REGINFO_ENUM
#include "arch/X86/X86GenRegisterInfo.inc"
#include <inttypes.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include "register-oracle.inc"

int main(void)
{
    static const unsigned names[2][8] = {
        { X86_EAX, X86_ECX, X86_EDX, X86_EBX, X86_ESP, X86_EBP, X86_ESI, X86_EDI },
        { X86_RAX, X86_RCX, X86_RDX, X86_RBX, X86_RSP, X86_RBP, X86_RSI, X86_RDI }
    };
    const size_t page = (size_t)sysconf(_SC_PAGESIZE);
    uint8_t *mem = mmap(NULL, page * 2, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (mem == MAP_FAILED || mprotect(mem + page, page, PROT_NONE)) return 2;
    unsigned checks = 0, truncated = 0;
    for (unsigned mode = 0; mode != 2; ++mode) {
        csh h;
        if (cs_open(CS_ARCH_X86, mode ? CS_MODE_64 : CS_MODE_32, &h)) return 3;
        const unsigned address_size = mode ? 8 : 4;
        for (unsigned detail = 0; detail != 2; ++detail) {
            if (cs_option(h, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF)) return 4;
            for (unsigned slot = 0; slot < 16; ++slot) {
                unsigned opcode = 0x50 + slot;
                for (unsigned tail = 0; tail < 256; ++tail) {
                    const unsigned lengths[] = {0, 1, 2, 15};
                    for (unsigned j = 0; j < 4; ++j) {
                        const unsigned length = lengths[j];
                        uint8_t *input = mem + page - length;
                        if (length) input[0] = (uint8_t)opcode;
                        for (unsigned i = 1; i < length; ++i) input[i] = (uint8_t)(tail + i - 1);
                        for (unsigned seed = 0; seed < 2; ++seed) {
                            uint8_t poison = seed ? 0xa5 : 0;
                            cs_insn flat;
                            cs_detail actual, expected;
                            MCInst inst, want;
                            memset(&inst, poison, sizeof(inst)); MCInst_InitX86(&inst);
                            memset(&flat, poison, sizeof(flat));
                            flat.is_alias = flat.usesAliasDetails = flat.illegal = false;
                            memset(&actual, poison, sizeof(actual));
                            flat.detail = detail ? &actual : NULL;
                            inst.address = flat.address = seed ? UINT64_MAX : UINT64_C(0x80000007);
                            inst.csh = (cs_struct *)(uintptr_t)h;
                            inst.flat_insn = &flat;
                            if (seed) {
                                inst.size = 3; inst.Opcode = 77; inst.flags = 123; inst.imm_size = 2;
                                inst.xAcquireRelease = 2; inst.x86Lock = 1;
                                memset(inst.x86_prefix, 0xf3, sizeof(inst.x86_prefix));
                            }
                            memcpy(&want, &inst, sizeof(want));
                            uint16_t used = UINT16_MAX;
                            bool ok = X86_getInstruction(h, input, length, &inst, &used, flat.address, NULL);
                            if (ok != (length != 0)) return 5;
                            if (!ok) { ++truncated; continue; }
                            MCInst_clear(&want);
                            MCInst_setOpcode(&want, register_uids[mode][slot]);
                            MCOperand_CreateReg0(&want, names[mode][slot & 7]);
                            want.imm_size = (uint8_t)address_size;
                            want.flags = 0; /* No prefix bits are present. */
                            memset(want.x86_prefix, 0, sizeof(want.x86_prefix));
                            want.xAcquireRelease = 0; want.x86Lock = 0;
                            if (used != 1 || memcmp(&inst, &want, sizeof(inst))) {
                                fprintf(stderr, "opcode register MCInst mode=%u opcode=%02x used=%u imm_size=%u register=%u\n",
                                        address_size * 8, opcode, used, inst.imm_size, names[mode][slot & 7]);
                                return 6;
                            }
                            if (detail) {
                                memset(&expected, poison, sizeof(expected));
                                memset(&expected, 0, offsetof(cs_detail,x86) + sizeof(cs_x86));
                                expected.x86.opcode[0] = (uint8_t)opcode;
                                expected.x86.addr_size = (uint8_t)address_size;
                                if (memcmp(&expected,&actual,sizeof(actual))) return 7;
                            }
                            ++checks;
                        }
                    }
                }
            }
        }
        if (cs_close(&h)) return 8;
    }
    printf("%u %u\n",checks,truncated);
    return munmap(mem,2*page) != 0;
}

