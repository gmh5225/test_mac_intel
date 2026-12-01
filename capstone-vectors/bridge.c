
__attribute__((visibility("default"))) void probe_detail_mapping(csh handle, cs_insn *insn, unsigned id, unsigned kind)
{
    cs_struct *h = (cs_struct *)(uintptr_t)handle;
    uint32_t *lut = h->x86_insn_lut;
    unsigned limit = h->x86_insn_lut_max;
    if (kind == 1) h->x86_insn_lut_max = limit/2;
    if (kind == 2) h->x86_insn_lut = NULL;
    X86_get_insn_id(h, insn, id);
    h->x86_insn_lut = lut;
    h->x86_insn_lut_max = limit;
}
