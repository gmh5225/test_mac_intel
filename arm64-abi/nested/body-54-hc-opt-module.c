#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
static union {uint64_t w[512];unsigned char b[4096];} g_140003000_bytes,g_140004000_bytes;
static unsigned char _nd_codeptr_140004000[4096],off_140003008[16],off_1400030B0[16];
#define sub_140001348 real_348
#define sub_140001350 real_350
#define sub_140001368 real_368
#define sub_1400013BC real_3BC
void sub_1400013BC(void* arg0) {
    *(uint64_t *)arg0 = (uintptr_t)&g_140003000_bytes.b[176];
    *(uint32_t *)(arg0 + 8) = 0xB;
    return;
}
void sub_140001368(void* arg0) {
    sub_1400013BC((void*)(uintptr_t)(arg0));
    *(uint64_t *)arg0 = (uintptr_t)&g_140003000_bytes.b[8];
    return;
}
void sub_140001350(void* arg0) {
    uint32_t t3;

    t3 = *(uint32_t *)arg0;
    *(int32_t *)(uintptr_t)(&g_140004000_bytes.b[312]) = *(uint32_t *)(uintptr_t)(&g_140004000_bytes.b[312]) + t3;
    return;
}
void sub_140001348(void* arg0, int32_t arg1) {
    *(int32_t *)arg0 = arg1;
    return;
}
#undef sub_140001348
#undef sub_140001350
#undef sub_140001368
#undef sub_1400013BC
#define INIT real_348
#define DESTROY real_350
#define CONSTRUCT real_368
#define TOTAL (*(unsigned *)(g_140004000_bytes.b + 312))
#define VTABLE (uintptr_t)&g_140003000_bytes.b[8]
