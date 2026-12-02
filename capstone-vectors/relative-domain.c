/* Compare a descriptor-bound relative result with the complete raw backend state. */
#include "arch/X86/X86Disassembler.h"
#include <inttypes.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <sys/mman.h>
#include <unistd.h>
#include "relative-oracle.inc"

int main(void)
{
    const size_t page = (size_t)sysconf(_SC_PAGESIZE);
    uint8_t *memory = mmap(NULL, 2 * page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (memory == MAP_FAILED || mprotect(memory + page, page, PROT_NONE)) return 2;
    uint64_t checks = 0, truncated = 0;
    for (unsigned mode = 0; mode < 2; ++mode) {
        csh h;
        if (cs_open(CS_ARCH_X86, mode ? CS_MODE_64 : CS_MODE_32, &h)) return 3;
        const unsigned address_size = mode ? 8 : 4;
        for (unsigned detail = 0; detail < 2; ++detail) {
            if (cs_option(h, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF)) return 4;
            for (unsigned op = 0; op < 256; ++op) {
                const unsigned width = relative_width[mode][op], uid = relative_uid[mode][op];
                if (!width) continue;
                for (unsigned t = 0; t < (width == 1 ? 256u : 1024u); ++t) {
                    static const uint32_t edge[] = {0, 1, UINT32_C(0x7fffffff), UINT32_C(0x80000000),
                        UINT32_MAX - 1, UINT32_MAX, UINT32_C(0x80000080), UINT32_C(0x0080ff00)};
                    const uint32_t raw = width == 1 ? t : t < 8 ? edge[t] : t * UINT32_C(2654435761);
                    const int64_t expected_offset = width == 1 ? (int8_t)raw : (int32_t)raw;
                    for (unsigned length = 0; length <= 1 + width + 1; ++length) {
                        uint8_t *code = memory + page - length;
                        if (length) code[0] = (uint8_t)op;
                        for (unsigned i = 1; i < length; ++i)
                            code[i] = i <= width ? (uint8_t)(raw >> (8 * (i - 1))) : 0x9b;
                        for (unsigned seed = 0; seed < 2; ++seed) {
                            const uint8_t poison = seed ? 0xa5 : 0;
                            cs_insn flat;
                            cs_detail actual, expected;
                            MCInst inst, want;
                            memset(&inst, poison, sizeof(inst));
                            MCInst_InitX86(&inst);
                            memset(&flat, poison, sizeof(flat));
                            flat.is_alias = flat.usesAliasDetails = flat.illegal = false;
                            memset(&actual, poison, sizeof(actual));
                            flat.detail = detail ? &actual : NULL;
                            inst.address = flat.address = seed ? UINT64_MAX - 3 : UINT64_C(0x8000ffff0000);
                            inst.csh = (cs_struct *)(uintptr_t)h;
                            inst.flat_insn = &flat;
                            if (seed) {
                                inst.size = 2; inst.Opcode = 77; inst.flags = 125; inst.imm_size = 7;
                                inst.xAcquireRelease = 2; inst.x86Lock = 1;
                                memset(inst.x86_prefix, 0xf3, sizeof(inst.x86_prefix));
                            }
                            memcpy(&want, &inst, sizeof(want));
                            uint16_t used = UINT16_MAX;
                            bool ok = X86_getInstruction(h, code, length, &inst, &used, flat.address, NULL);
                            if (ok != (length > width)) return 5;
                            if (!ok) { ++truncated; continue; }
                            MCInst_clear(&want);
                            MCInst_setOpcode(&want, uid);
                            MCOperand_CreateImm0(&want, expected_offset);
                            want.flags = 0;
                            want.imm_size = (uint8_t)address_size;
                            want.xAcquireRelease = want.x86Lock = 0;
                            memset(want.x86_prefix, 0, sizeof(want.x86_prefix));
                            if (used != width + 1 || memcmp(&want, &inst, sizeof(inst))) {
                                size_t at = 0;
                                while (at < sizeof(inst) && ((uint8_t *)&inst)[at] == ((uint8_t *)&want)[at]) ++at;
                                fprintf(stderr,"relative backend mismatch width=%u opcode=%02x bytes=%u value=%08x offset=%zu imm=%u/%u uid=%u/%u\n",
                                        address_size * 8, op, width, raw, at, want.imm_size, inst.imm_size, want.Opcode, inst.Opcode);
                                return 6;
                            }
                            if (detail) {
                                memset(&expected, poison, sizeof(expected));
                                memset(&expected, 0, offsetof(cs_detail,x86) + sizeof(cs_x86));
                                expected.x86.opcode[0] = (uint8_t)op;
                                expected.x86.addr_size = (uint8_t)address_size;
                                expected.x86.encoding.imm_offset = 1;
                                expected.x86.encoding.imm_size = (uint8_t)width;
                                if (memcmp(&expected, &actual, sizeof(actual))) {
                                    fprintf(stderr,"relative encoding mismatch mode=%u opcode=%02x imm_off=%u imm_sz=%u\n",
                                            address_size*8, op, actual.x86.encoding.imm_offset, actual.x86.encoding.imm_size);
                                    return 7;
                                }
                            }
                            ++checks;
                        }
                    }
                }
            }
        }
        if (cs_close(&h)) return 8;
    }
    printf("%" PRIu64 " %" PRIu64 "\n", checks, truncated);
    return munmap(memory,2*page) != 0;
}
