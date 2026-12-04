#include "arch/X86/X86OutputOptions.h"
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>

static int CAPSTONE_API custom_format(char *dst, size_t size, const char *format, va_list args)
{
    return vsnprintf(dst, size, format, args);
}

int main(void)
{
    csh handle;
    if (cs_open(CS_ARCH_X86, CS_MODE_32, &handle) != CS_ERR_OK)
        return 1;
    const cs_struct *original = (const cs_struct *)(uintptr_t)handle;
    cs_vsnprintf_t initial = cs_vsnprintf;
    unsigned checks = 0;
    for (unsigned mode = 0; mode < 2; ++mode) {
        for (unsigned syntax = 0; syntax < 2; ++syntax) {
            for (unsigned mask = 0; mask < 1024; ++mask) {
                cs_struct current = *original;
                current.no_text = (mask & 1) != 0;
                current.imm_unsigned = mask & 2 ? CS_OPT_ON : CS_OPT_OFF;
                current.mnem_list = mask & 4 ? (struct insn_mnem *)(void *)&current : NULL;
                current.doing_mem = (mask & 8) != 0;
                current.syntax = mask & 16 ? CS_OPT_SYNTAX_ATT : syntax ? CS_OPT_SYNTAX_DEFAULT : CS_OPT_SYNTAX_INTEL;
                if (mask & 32) current.disasm = NULL;
                if (mask & 64) current.insn_id = NULL;
                if (mask & 128) current.printer = NULL;
                if (mask & 256) current.post_printer = NULL;
                cs_vsnprintf = mask & 512 ? custom_format : initial;
                if (!!X86_OUTPUT_UNSUPPORTED(&current, mode != 0) != !!(mask || mode)) {
                    fprintf(stderr, "mode %u syntax %u mask %u\n", mode, syntax, mask);
                    return 2;
                }
                ++checks;
            }
        }
    }
    cs_vsnprintf = initial;
    for (int syntax=-256;syntax<=256;++syntax) {
        const unsigned values[]={0,1,2,4,0x10000,0x40000000,0xffffffffu};
        for(unsigned i=0;i<sizeof(values)/sizeof(values[0]);++i) {
            cs_struct current = *original;
            current.imm_unsigned = (cs_opt_value)values[i];
            current.syntax = syntax;
            bool custom = values[i] != 0 || (syntax != CS_OPT_SYNTAX_DEFAULT && syntax != CS_OPT_SYNTAX_INTEL);
            if (!!X86_OUTPUT_UNSUPPORTED(&current,false) != custom) return 6;
            ++checks;
        }
    }
    cs_close(&handle);
    printf("%u\n", checks);
    return 0;
}

