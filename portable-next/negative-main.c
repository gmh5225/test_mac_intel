
int main(int argc, char **argv)
{
    if (argc>1) return full_suite();
    (void)argv;
    csh h[2] = {0}; private_iter = X86_disasmIter32;
    for (unsigned i=0;i<2;++i) {
        if (cs_open(CS_ARCH_X86,CS_MODE_32,&h[i]) || cs_option(h[i],CS_OPT_DETAIL,CS_OPT_ON)) return 2;
    }
    cs_opt_mnem custom = {X86_INS_UD2, "ud2"};
    if (cs_option(h[1],CS_OPT_MNEMONIC,(size_t)&custom)) return 3;
    bool ok=check_pe32_simd(h); cs_close(&h[1]); cs_close(&h[0]); return ok ? 0 : 1;
}
