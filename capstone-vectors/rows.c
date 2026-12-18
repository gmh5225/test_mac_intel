/* Compare the compiled generated map in full to the existing appenders. */
#include "Mapping.h"
#include "arch/AArch64/AArch64BaseInfo.h"
#include "arch/AArch64/AArch64DecodeMapped.h"
#include <stdio.h>
#include <stdint.h>

extern const insn_map aarch64_insns[];
int main(void) {
    csh handle = 0;
    if (cs_open(CS_ARCH_AARCH64, CS_MODE_LITTLE_ENDIAN, &handle) != CS_ERR_OK)
        return 1;
    cs_struct *state = (cs_struct *)(uintptr_t)handle;
    if (state->reg_access != AArch64_reg_access || state->disasm != AArch64_getInstruction)
        return 2;
    if (cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON) != CS_ERR_OK ||
        cs_option(handle, CS_OPT_TEXT, CS_OPT_ON) != CS_ERR_OK ||
        state->disasm != AArch64_getInstructionDetail)
        return 3;
    unsigned empty = 0, n = 0;
    for (unsigned op = 0; op < INSTRUCTION_LIST_END; ++op) {
        const insn_map *row = &aarch64_insns[op];
        if (row->id != op) return 4;
        empty += !(row->regs_use[0] | row->regs_mod[0] | row->groups[0]);
        for (unsigned fill = 0; fill < 6; ++fill) {
            MCInst mi = {0};
            cs_insn insn = {0};
            cs_detail detail, reference;
            memset(&detail, fill ? 0xa5 : 0, sizeof(detail));
            detail.regs_read_count = fill == 1 ? 0 : fill;
            detail.regs_write_count = fill == 1 ? 0 : fill * 2;
            detail.groups_count = fill == 1 ? 0 : fill;
            memcpy(&reference, &detail, sizeof(detail));
            insn.id = UINT32_MAX;
            mi.csh = state;
            mi.flat_insn = &insn;
            MCInst_setOpcode(&mi, op);
            insn.detail = fill == 5 ? NULL : &reference;
            map_cs_id(&mi, aarch64_insns, INSTRUCTION_LIST_END);
            map_implicit_reads(&mi, aarch64_insns);
            map_implicit_writes(&mi, aarch64_insns);
            map_groups(&mi, aarch64_insns);
            if (insn.id != row->mapid) return 5;
            insn.id = UINT32_MAX;
            insn.detail = fill == 5 ? NULL : &detail;
            AArch64_set_instr_map_data(&mi);
            if (insn.id != row->mapid || memcmp(&detail,&reference,sizeof(detail)) != 0 ||
                insn.detail != (fill == 5 ? NULL : &detail)) return 6;
            ++n;
        }
    }
    if (cs_option(handle, CS_OPT_DETAIL, CS_OPT_OFF) != CS_ERR_OK ||
        state->disasm != AArch64_getInstruction ||
        cs_option(handle, CS_OPT_TEXT, CS_OPT_OFF) != CS_ERR_OK ||
        state->disasm == AArch64_getInstruction ||
        cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON) != CS_ERR_OK ||
        state->disasm != AArch64_getInstructionDetail)
        return 7;
    if (cs_close(&handle) != CS_ERR_OK) return 8;
    printf("%u %u %u\n", INSTRUCTION_LIST_END, empty, n);
    return 0;
}
