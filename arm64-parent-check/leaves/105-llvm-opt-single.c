// Windows ARM64 native replay of an extracted register callback.
#include <windows.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#if !defined(__clang__) || !defined(_WIN32) || !defined(__aarch64__)
#error "register leaf requires Clang for Windows ARM64"
#endif
__attribute__((naked)) void sub_140005AB4(void) {
    __asm__ volatile (
        ".seh_proc sub_140005AB4\n"
        "stp x29, x30, [sp, #-16]!\n"
        ".seh_save_fplr_x 16\n"
        ".seh_endprologue\n"
        "ldr w8, [x27]\n"
        "add w8, w8, #2\n"
        "str w8, [x27]\n"
        ".seh_startepilogue\n"
        "ldp x29, x30, [sp], #16\n"
        ".seh_save_fplr_x 16\n"
        ".seh_endepilogue\n"
        "ret\n"
        "svc #3\n"
        ".seh_endproc\n");
}
__attribute__((naked)) static void invoke_leaf(uint32_t *a, uint32_t *b) {
    __asm__ volatile (
        "stp x29, x30, [sp, #-32]!\n"
        "stp x25, x27, [sp, #16]\n"
        "mov x25, x0\nmov x27, x1\n"
        "bl sub_140005AB4\n"
        "ldp x25, x27, [sp, #16]\n"
        "ldp x29, x30, [sp], #32\nret\n");
}
int main(void) {
    const uint32_t inputs[] = {0u, 1u, 2u, 0x7fffffffu, 0x80000000u, 0xfffffffeu, 0xffffffffu, 0xabc0de19u};
    for (int i=0; i<8; ++i) {
        uint32_t a=inputs[i], b=inputs[7-i];
        invoke_leaf(&a,&b);
        if(a!=inputs[i]+0u || b!=inputs[7-i]+2u) return 10+i;
    }
    const unsigned char bytes[] = {253,123,191,169,104,3,64,185,8,9,0,17,104,3,0,185,253,123,193,168,192,3,95,214,97,0,0,212};
    const unsigned char unwind[] = {7,0,0x40,8,4,0,0,0,0x81,0xe4,0xe3,0xe3};
    DWORD64 entry=(DWORD64)(uintptr_t)&sub_140005AB4;
    if(memcmp((const void*)entry,bytes,sizeof(bytes))) return 21;
    for (unsigned offset=0; offset<=20; offset+=4) {
        DWORD64 base=0, frame=0;
        PVOID data=NULL;
        PRUNTIME_FUNCTION record=RtlLookupFunctionEntry(entry+offset,&base,NULL);
        if(!record || base+record->BeginAddress!=entry || record->Flag!=0 ||
           memcmp((const void*)(base+record->UnwindData),unwind,sizeof(unwind))) return 30+offset;
        __declspec(align(16)) DWORD64 area[64]={0};
        DWORD64 top=(DWORD64)(uintptr_t)&area[32];
        const DWORD64 link=(DWORD64)(uintptr_t)&main;
        const DWORD64 fp=top+64;
        area[30]=fp; area[31]=link;
        CONTEXT c={0}; c.ContextFlags=CONTEXT_FULL;
        c.Pc=entry+offset;c.Fp=fp;c.Lr=link;c.Sp=offset && offset<=16 ? top-16:top;
        c.X25=0x257; c.X27=0x27b;
        RtlVirtualUnwind(UNW_FLAG_NHANDLER,base,entry+offset,record,&c,&data,&frame,NULL);
        if (c.Sp!=top || c.Pc!=link || c.Fp!=fp || c.X25!=0x257 || c.X27!=0x27b) {
            printf("offset=%u delta=%lld pc=%lld fp=%lld\n",offset,c.Sp-top,c.Pc-link,c.Fp-fp);return 60+offset;
        }
    }
    puts("ARM64 LEAF OK 8 values 6 unwind locations");
    return 0;
}
