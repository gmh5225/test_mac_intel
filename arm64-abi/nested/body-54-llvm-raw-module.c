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
    uint64_t v0;

    v0 = (uint64_t)arg0;
    *(uint64_t *)((void*)v0) = (uint64_t)(void*)&off_1400030B0;
    *(uint32_t *)((void*)(v0 + 8)) = 0xB;
    return;
}
void sub_140001368(void* arg0) {
    uint64_t v0;

    v0 = (uint64_t)arg0;
    sub_1400013BC((void*)(uintptr_t)((void*)v0));
    *(uint64_t *)((void*)v0) = (uint64_t)(void*)&off_140003008;
    return;
}
void sub_140001350(void* arg0) {
    uint64_t v1;
    uint32_t ld2;
    uint32_t ld150;

    v1 = (uint64_t)arg0;
    ld2 = *(uint32_t *)((void*)v1);
    ld150 = ((const volatile struct __attribute__((packed, may_alias)) { uint32_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140004000) + 0x138ULL)))->value;
    *(uint32_t*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140004000) + 0x138ULL) = (ld150 + ld2);
    return;
}
void sub_140001348(void* arg0, uint32_t arg1) {
    uint64_t v0;

    v0 = (uint64_t)arg0;
    *(uint32_t *)((void*)v0) = arg1;
    return;
}
#undef sub_140001348
#undef sub_140001350
#undef sub_140001368
#undef sub_1400013BC
#define INIT real_348
#define DESTROY real_350
#define CONSTRUCT real_368
#define TOTAL (*(unsigned *)(_nd_codeptr_140004000 + 312))
#define VTABLE (uintptr_t)&off_140003008
