#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
static union {uint64_t w[512];unsigned char b[4096];} g_140003000_bytes,g_140004000_bytes;
static unsigned char _nd_codeptr_140004000[4096],off_140003008[16],off_1400030B0[16];
#define sub_14000131C real_31C
#define sub_140001324 real_324
#define sub_14000133C real_33C
#define sub_140001390 real_390
void sub_140001390(void* arg0) {
    *(uint64_t *)arg0 = (uintptr_t)&g_140003000_bytes.b[176];
    *(uint32_t *)(arg0 + 8) = 0xB;
    return;
}
void sub_14000133C(void* arg0) {
    sub_140001390((void*)(uintptr_t)(arg0));
    *(uint64_t *)arg0 = (uintptr_t)&g_140003000_bytes.b[8];
    return;
}
void sub_140001324(void* arg0) {
    uint32_t t3;

    t3 = *(uint32_t *)arg0;
    *(int32_t *)(uintptr_t)(&g_140004000_bytes.b[304]) = *(uint32_t *)(uintptr_t)(&g_140004000_bytes.b[304]) + t3;
    return;
}
void sub_14000131C(void* arg0, int32_t arg1) {
    *(int32_t *)arg0 = arg1;
    return;
}
#undef sub_14000131C
#undef sub_140001324
#undef sub_14000133C
#undef sub_140001390
#define INIT real_31C
#define DESTROY real_324
#define CONSTRUCT real_33C
#define TOTAL (*(unsigned *)(g_140004000_bytes.b + 304))
#define VTABLE (uintptr_t)&g_140003000_bytes.b[8]
