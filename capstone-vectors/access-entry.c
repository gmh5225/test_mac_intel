#include "cs_priv.h"
#include "arch/X86/X86Mapping.h"
int main(void) {
    csh h; if(cs_open(CS_ARCH_X86,CS_MODE_64,&h))return 1;
    cs_struct *s=(cs_struct *)(uintptr_t)h;
#ifdef X86_EXPLICIT_REGISTER_ACCESS
    int ok=s->reg_access==X86_reg_access_explicit;
#else
    int ok=s->reg_access==X86_reg_access;
#endif
    cs_close(&h);return !ok;
}
