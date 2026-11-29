/* The enclosing span calls no user code on a recognized record. Its built-in
 * detail consumer and allocation functions are part of the admission check. */
static inline bool run_next(csh ud, const uint8_t **code, size_t *size,
                            uint64_t *ip, cs_insn *insn, bool *eligible)
{
    cs_struct *h=(cs_struct *)(uintptr_t)ud;
    if (!*size || !h) return false;
    if (!*eligible) {
        if (!admit_run(h))
            return X86_disasmIterText(ud,code,size,ip,insn);
        *eligible=true;
    }
    h->errnum=CS_ERR_OK;
    cs_detail *saved=insn->detail;
    if (!h->detail_opt) insn->detail=NULL;
    insn->address=*ip;
    uint16_t length;
    bool ok=RUN_TRY(h,*code,*size,insn,&length);
    if (!ok) {
        *eligible=false;
        ok=RUN_MISS(h,*code,*size,insn,&length,false);
    }
    if (ok) { *code+=length; *size-=length; *ip+=length; }
    else ok=cs_disasm_iter_skipdata(h,code,size,ip,insn);
    insn->detail=saved;
    return ok;
}
bool RUN_PUBLIC_NEXT(csh ud,const uint8_t **code,size_t *size,uint64_t *ip,
                     cs_insn *insn,bool *eligible)
{
    return run_next(ud,code,size,ip,insn,eligible);
}

