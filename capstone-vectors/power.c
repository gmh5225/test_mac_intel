/* Enumerate maps directly including valid partially populated records, a stale
 * detail allocation, and NULL detail. Keep outputs for CMP only in tmp. */
#include "Mapping.h"
#include "arch/PowerPC/PPCMapping.h"
#include <stdio.h>
#include <stdint.h>
#define GET_INSTRINFO_ENUM
#include "arch/PowerPC/PPCGenInstrInfo.inc"
extern const insn_map ppc_insns[];
int main(int argc, char **argv)
{
    if (argc != 2) return 1;
    FILE *out = fopen(argv[1], "wb");
    if (!out) return 2;
    static const uint8_t bytes[][4] = {{0x41,0x82,0,8},{0x4e,0x80,0,0x20},{0x4e,0x80,0x16,0x20}};
    unsigned n=0, empty=0;
    for (int be=0;be<2;be++) {
        csh handle=0;
        if (cs_open(CS_ARCH_PPC, CS_MODE_64 | (be ? CS_MODE_BIG_ENDIAN : CS_MODE_LITTLE_ENDIAN), &handle)!=CS_ERR_OK) return 3;
        cs_struct *state=(cs_struct *)(uintptr_t)handle;
        for (unsigned fill=0;fill<8;++fill) {
            int on=fill!=5 && fill!=6;
            if (cs_option(handle, CS_OPT_DETAIL, on ? CS_OPT_ON : CS_OPT_OFF)!=CS_ERR_OK) return 4;
            for (unsigned op=0;op<INSTRUCTION_LIST_END;op++) {
                const insn_map *row=&ppc_insns[op];
                if (row->id!=op) return 5;
                if (!fill && !be) empty+=!(row->regs_use[0]|row->regs_mod[0]|row->groups[0]);
                MCInst mi={0};
                cs_insn insn={0};
                cs_detail detail;
                memset(&detail, (fill==0 || fill==7) ? 0 : 0xa5, sizeof(detail));
                detail.regs_read_count=fill==2?3:0;
                detail.regs_write_count=(fill==3 || fill==4 || fill==5)?2:0;
                detail.groups_count=fill==4?2:0;
                if (detail.regs_write_count) {
                    detail.regs_write[0]=fill==4?0:PPC_REG_XER;
                    detail.regs_write[1]=PPC_REG_CR0;
                }
                detail.ppc.update_cr0=false;
                mi.csh=state;mi.flat_insn=&insn;
                MCInst_setOpcode(&mi,op);
                insn.id=UINT32_MAX;insn.detail=fill==6?NULL:&detail;
                PPC_set_instr_map_data(&mi,bytes[fill%3],fill==7?3:4);
                if (insn.id!=row->mapid || insn.detail!=(fill==6?NULL:&detail)) return 6;
                if (insn.detail && detail.ppc.format!=row->suppl_info.ppc.form) return 7;
                if ((fill==5 || fill==4) && detail.ppc.update_cr0) return 8;
                if (fill==3 && !detail.ppc.update_cr0) return 9;
                if (fwrite(&insn.id,sizeof(insn.id),1,out)!=1 || fwrite(&detail,sizeof(detail),1,out)!=1) return 10;
                n++;
            }
        }
        if (cs_close(&handle)!=CS_ERR_OK) return 11;
    }
    if(fclose(out)!=0) return 12;
    printf("%u %u %u\n",INSTRUCTION_LIST_END,empty,n);
    return 0;
}
