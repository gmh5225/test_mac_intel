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
    uint64_t v0;

    v0 = (uint64_t)arg0;
    *(uint64_t *)((void*)v0) = (uint64_t)(void*)&off_1400030B0;
    *(uint32_t *)((void*)(v0 + 8)) = 0xB;
    return;
}
void sub_14000133C(void* arg0) {
    uint64_t v0;

    v0 = (uint64_t)arg0;
    sub_140001390((void*)(uintptr_t)((void*)v0));
    *(uint64_t *)((void*)v0) = (uint64_t)(void*)&off_140003008;
    return;
}
void sub_140001324(void* arg0) {
    uint64_t v1;
    uint32_t ld2;
    uint32_t ld150;

    v1 = (uint64_t)arg0;
    ld2 = *(uint32_t *)((void*)v1);
    ld150 = ((const volatile struct __attribute__((packed, may_alias)) { uint32_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140004000) + 0x130ULL)))->value;
    *(uint32_t*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140004000) + 0x130ULL) = (ld150 + ld2);
    return;
}
void sub_14000131C(void* arg0, uint32_t arg1) {
    uint64_t v0;

    v0 = (uint64_t)arg0;
    *(uint32_t *)((void*)v0) = arg1;
    return;
}
#undef sub_14000131C
#undef sub_140001324
#undef sub_14000133C
#undef sub_140001390
#define INIT real_31C
#define DESTROY real_324
#define CONSTRUCT real_33C
#define TOTAL (*(unsigned *)(_nd_codeptr_140004000 + 304))
#define VTABLE (uintptr_t)&off_140003008
