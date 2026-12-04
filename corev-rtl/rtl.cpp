#include "Vcv32e40p_decoder.h"
#include <cstdint>
#include <cstdio>
int main() {
    Vcv32e40p_decoder decoder;
    decoder.current_priv_lvl_i = 3;
    decoder.deassert_we_i = 0;
    decoder.illegal_c_insn_i = 0;
    decoder.fs_off_i = 0;
    decoder.frm_i = 0;
    decoder.debug_mode_i = 0;
    decoder.debug_wfi_no_sleep_i = 0;
    decoder.mcounteren_i = 0;
    unsigned word;
    while (std::scanf("%x", &word) == 1) {
        decoder.instr_rdata_i = word;
        decoder.eval();
        std::printf("%08x %u\n", word, unsigned(!decoder.illegal_insn_o));
    }
    decoder.final();
}

