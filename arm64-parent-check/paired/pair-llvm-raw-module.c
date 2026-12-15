#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <setjmp.h>
struct block { uint8_t b[32768]; };
_Alignas(16) static uint8_t buffer[0x40000];
static volatile uint64_t expected, delivered;
static volatile unsigned attempts, reports;
static jmp_buf stop;
static volatile unsigned native_failure;

static _Noreturn void record(void){++reports;longjmp(stop,1);}
static inline int64_t neverd_mem_load_relaxed_i64(uintptr_t address) {
    return __atomic_load_n((const int64_t *)(uintptr_t)(address), __ATOMIC_RELAXED);
}
static inline int64_t neverd_mem_store_relaxed_i64(uintptr_t address, int64_t value) {
    __atomic_store_n((int64_t *)(uintptr_t)(address), value, __ATOMIC_RELAXED);
    return value;
}
#define _nd_codeptr_14000A000 (*(uint64_t *)(buffer+0xA000))
void case_12_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140005088(...) (native_failure?case_12_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_12_report
#define sub_1400011D0 case_12_verify
void sub_1400011E8(uint64_t arg0) {
    uint64_t ld0;
    uint64_t ld91;

    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    ld91 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x80ULL)))->value;
    sub_140005088(arg0);
    __builtin_unreachable();
}
uint64_t sub_1400011D0(uint64_t arg0) {
    uint64_t ld0;

    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    if (arg0 != (uint64_t)(ld0)) {
        sub_1400011E8(arg0);
        __builtin_unreachable();
    }
    return arg0;
}
#undef sub_1400011D0
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_12_verify(delivered))
static int case_12(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m1F0;
        uint32_t var_m1EC;
        uint8_t gap8[8];
        uint32_t var_m1E0;
        uint8_t gap14[556];
    } frame0;
    uint64_t call108191239;
    uint64_t ld106431223;
    uint64_t ld106441224;
    uint64_t ld576;
    uint64_t sub106461225;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 384;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld576 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    { uint64_t atomic_store1345 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld576); __atomic_store((uint64_t*)(((char*)&frame0 + 392)), &atomic_store1345, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 392)), &ld106431223, __ATOMIC_RELAXED);
    ld106441224 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    sub106461225 = (uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld106431223;
    if (((uint8_t)(((uint64_t)(ld106441224) != (uint64_t)(sub106461225))) != (uint8_t)(0))) {
        
        call108191239 = sub_1400011D0(sub106461225);
        return 3;
    } else {
        return 0;
    }
}
#undef _nd_codeptr_14000A000
#undef sub_140005088
#undef sub_1400011E8
#undef sub_1400011D0

#define _nd_codeptr_14000A000 (*(uint64_t *)(buffer+0xA000))
void case_13_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140005088(...) (native_failure?case_13_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_13_report
#define sub_1400011D0 case_13_verify
void sub_1400011E8(uint64_t arg0) {
    uint64_t ld0;
    uint64_t ld91;

    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    ld91 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x80ULL)))->value;
    sub_140005088(arg0);
    __builtin_unreachable();
}
uint64_t sub_1400011D0(uint64_t arg0) {
    uint64_t ld0;

    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    if (arg0 != (uint64_t)(ld0)) {
        sub_1400011E8(arg0);
        __builtin_unreachable();
    }
    return arg0;
}
#undef sub_1400011D0
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_13_verify(delivered))
static int case_13(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m100;
        uint64_t var_mF8;
        uint8_t gap10[8];
        uint64_t var_mE8;
        uint8_t gap20[224];
        uint64_t var_0;
        uint8_t gap108[72];
    } frame0;
    uint64_t call8811;
    uint64_t ld0;
    uint64_t ld731;
    uint64_t ld742;
    uint64_t sub763;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    { uint64_t atomic_store13 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 216)), &atomic_store13, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
        __atomic_load((uint64_t*)(((char*)&frame0 + 216)), &ld731, __ATOMIC_RELAXED);
        ld742 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
        sub763 = (uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld731;
    if ((uint64_t)(ld742) != (uint64_t)(sub763)) {
        
        call8811 = sub_1400011D0(sub763);
        return 3;
    } else {
        return 0;
    }
}
#undef _nd_codeptr_14000A000
#undef sub_140005088
#undef sub_1400011E8
#undef sub_1400011D0

#define unk_140004040 (*(uint64_t *)(buffer+0x4040))
#define unk_140004048 (*(uint64_t *)(buffer+0x4048))
void case_22_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140002570(...) (native_failure?case_22_stop(__VA_ARGS__):record())
#define sub_140001088 case_22_report
#define sub_140001070 case_22_verify
void sub_140001088(uint64_t arg0) {
    uint64_t ld0;
    uint64_t ld91;

    ld0 = *((uint64_t volatile*)(&unk_140004040));
    ld91 = *((uint64_t volatile*)(&unk_140004048));
    sub_140002570(arg0);
    __builtin_unreachable();
}
uint64_t sub_140001070(uint64_t arg0) {
    uint64_t ld0;

    ld0 = *((uint64_t volatile*)(&unk_140004040));
    if (arg0 != (uint64_t)(ld0)) {
        sub_140001088(arg0);
        __builtin_unreachable();
    }
    return arg0;
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_22_verify(delivered))
static int case_22(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m80;
        uint32_t var_m78;
        uint32_t var_m74;
        uint8_t gap10[80];
        uint64_t var_m20;
        uint8_t gap68[104];
    } frame0;
    uint64_t call24312;
    uint64_t ld0;
    uint64_t ld2364;
    uint64_t ld2375;
    uint64_t sub2396;
    uint64_t *cookie = (uint64_t *)(buffer + 0x4040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 80;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = *((uint64_t volatile*)(&unk_140004040));
    { uint64_t atomic_store16 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 88)), &atomic_store16, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 88)), &ld2364, __ATOMIC_RELAXED);
    ld2375 = *((uint64_t volatile*)(&unk_140004040));
    sub2396 = (uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld2364;
    if ((uint64_t)(ld2375) != (uint64_t)(sub2396)) {
        
        call24312 = sub_140001070(sub2396);
        return 3;
    } else {
        return 0;
    }
}
#undef unk_140004040
#undef unk_140004048
#undef sub_140002570
#undef sub_140001088
#undef sub_140001070

#define unk_14000E448 (*(uint64_t *)(buffer+0xE448))
#define unk_14000E450 (*(uint64_t *)(buffer+0xE450))
void case_36_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_1400071F0(...) (native_failure?case_36_stop(__VA_ARGS__):record())
#define sub_140001098 case_36_report
#define sub_140001080 case_36_verify
void sub_140001098(uint64_t arg0) {
    uint64_t ld0;
    uint64_t ld91;

    ld0 = *((uint64_t volatile*)(&unk_14000E448));
    ld91 = *((uint64_t volatile*)(&unk_14000E450));
    sub_1400071F0(arg0);
    __builtin_unreachable();
}
uint64_t sub_140001080(uint64_t arg0) {
    uint64_t ld0;

    ld0 = *((uint64_t volatile*)(&unk_14000E448));
    if (arg0 != (uint64_t)(ld0)) {
        sub_140001098(arg0);
        __builtin_unreachable();
    }
    return arg0;
}
#undef sub_140001080
#define sub_140001080(x) (delivered=(x), ++attempts, case_36_verify(delivered))
static int case_36(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m210;
        uint32_t var_m20C;
        uint8_t gap8[16];
        uint32_t var_m1F8;
        uint8_t gap1C[60];
        uint32_t var_m1B8;
        uint32_t var_m1B4;
        uint32_t var_m1B0;
        uint32_t var_m1AC;
        uint32_t var_m1A8;
        uint32_t var_m1A4;
        uint32_t var_m1A0;
        uint8_t gap74[44];
        uint32_t var_m170;
        uint8_t gapA4[20];
        uint32_t var_m158;
        uint8_t gapBC[420];
    } frame0;
    uint64_t call12029644;
    uint64_t ld12021641;
    uint64_t ld12022642;
    uint64_t ld156;
    uint64_t sub12024643;
    uint64_t *cookie = (uint64_t *)(buffer + 0xE448);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 480;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld156 = *((uint64_t volatile*)(&unk_14000E448));
    { uint64_t atomic_store751 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld156); __atomic_store((uint64_t*)(((char*)&frame0 + 488)), &atomic_store751, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 488)), &ld12021641, __ATOMIC_RELAXED);
    ld12022642 = *((uint64_t volatile*)(&unk_14000E448));
    sub12024643 = (uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld12021641;
    if (((uint8_t)(((uint64_t)(ld12022642) != (uint64_t)(sub12024643))) != (uint8_t)(0))) {
        
        call12029644 = sub_140001080(sub12024643);
        return 3;
    } else {
        return 0;
    }
}
#undef unk_14000E448
#undef unk_14000E450
#undef sub_1400071F0
#undef sub_140001098
#undef sub_140001080

#define unk_14000E448 (*(uint64_t *)(buffer+0xE448))
#define unk_14000E450 (*(uint64_t *)(buffer+0xE450))
void case_37_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_1400071F0(...) (native_failure?case_37_stop(__VA_ARGS__):record())
#define sub_140001098 case_37_report
#define sub_140001080 case_37_verify
void sub_140001098(uint64_t arg0) {
    uint64_t ld0;
    uint64_t ld91;

    ld0 = *((uint64_t volatile*)(&unk_14000E448));
    ld91 = *((uint64_t volatile*)(&unk_14000E450));
    sub_1400071F0(arg0);
    __builtin_unreachable();
}
uint64_t sub_140001080(uint64_t arg0) {
    uint64_t ld0;

    ld0 = *((uint64_t volatile*)(&unk_14000E448));
    if (arg0 != (uint64_t)(ld0)) {
        sub_140001098(arg0);
        __builtin_unreachable();
    }
    return arg0;
}
#undef sub_140001080
#define sub_140001080(x) (delivered=(x), ++attempts, case_37_verify(delivered))
static int case_37(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m100;
        uint8_t gap4[4];
        uint64_t var_mF8;
        uint8_t gap10[8];
        uint64_t var_mE8;
        uint8_t gap20[224];
        uint64_t var_0;
        uint8_t gap108[72];
    } frame0;
    uint64_t call12311;
    uint64_t ld0;
    uint64_t ld1151;
    uint64_t ld1162;
    uint64_t sub1183;
    uint64_t *cookie = (uint64_t *)(buffer + 0xE448);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = *((uint64_t volatile*)(&unk_14000E448));
    { uint64_t atomic_store13 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 216)), &atomic_store13, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 216)), &ld1151, __ATOMIC_RELAXED);
    ld1162 = *((uint64_t volatile*)(&unk_14000E448));
    sub1183 = (uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld1151;
    if ((uint64_t)(ld1162) != (uint64_t)(sub1183)) {
        
        call12311 = sub_140001080(sub1183);
        return 3;
    } else {
        return 0;
    }
}
#undef unk_14000E448
#undef unk_14000E450
#undef sub_1400071F0
#undef sub_140001098
#undef sub_140001080

#define unk_140003000 (*(uint64_t *)(buffer+0x3000))
#define unk_140003008 (*(uint64_t *)(buffer+0x3008))
void case_46_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140001D38(...) (native_failure?case_46_stop(__VA_ARGS__):record())
#define sub_140001088 case_46_report
#define sub_140001070 case_46_verify
void sub_140001088(uint64_t arg0) {
    uint64_t ld0;
    uint64_t ld91;

    ld0 = *((uint64_t volatile*)(&unk_140003000));
    ld91 = *((uint64_t volatile*)(&unk_140003008));
    sub_140001D38(arg0);
    __builtin_unreachable();
}
uint64_t sub_140001070(uint64_t arg0) {
    uint64_t ld0;

    ld0 = *((uint64_t volatile*)(&unk_140003000));
    if (arg0 != (uint64_t)(ld0)) {
        sub_140001088(arg0);
        __builtin_unreachable();
    }
    return arg0;
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_46_verify(delivered))
static int case_46(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m80;
        uint8_t gap8[16];
        uint64_t var_m68;
        uint8_t gap20[64];
        uint64_t var_m20;
        uint8_t gap68[104];
    } frame0;
    uint64_t call17615;
    uint64_t ld0;
    uint64_t ld1702;
    uint64_t ld1713;
    uint64_t sub1735;
    uint64_t *cookie = (uint64_t *)(buffer + 0x3000);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 80;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = *((uint64_t volatile*)(&unk_140003000));
    { uint64_t atomic_store19 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 88)), &atomic_store19, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 88)), &ld1702, __ATOMIC_RELAXED);
    ld1713 = *((uint64_t volatile*)(&unk_140003000));
    sub1735 = (uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld1702;
    if ((uint64_t)(ld1713) != (uint64_t)(sub1735)) {
        
        call17615 = sub_140001070(sub1735);
        return 3;
    } else {
        return 0;
    }
}
#undef unk_140003000
#undef unk_140003008
#undef sub_140001D38
#undef sub_140001088
#undef sub_140001070

#define unk_14000A008 (*(uint64_t *)(buffer+0xA008))
#define unk_14000A010 (*(uint64_t *)(buffer+0xA010))
void case_60_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140005050(...) (native_failure?case_60_stop(__VA_ARGS__):record())
#define sub_140001088 case_60_report
#define sub_140001070 case_60_verify
void sub_140001088(uint64_t arg0) {
    uint64_t ld0;
    uint64_t ld91;

    ld0 = *((uint64_t volatile*)(&unk_14000A008));
    ld91 = *((uint64_t volatile*)(&unk_14000A010));
    sub_140005050(arg0);
    __builtin_unreachable();
}
uint64_t sub_140001070(uint64_t arg0) {
    uint64_t ld0;

    ld0 = *((uint64_t volatile*)(&unk_14000A008));
    if (arg0 != (uint64_t)(ld0)) {
        sub_140001088(arg0);
        __builtin_unreachable();
    }
    return arg0;
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_60_verify(delivered))
static int case_60(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m1E0;
        uint32_t var_m1DC;
        uint8_t gap8[8];
        uint32_t var_m1D0;
        uint8_t gap14[540];
    } frame0;
    uint64_t call106301108;
    uint64_t ld104551092;
    uint64_t ld104561093;
    uint64_t ld448;
    uint64_t sub104581094;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA008);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 384;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld448 = *((uint64_t volatile*)(&unk_14000A008));
    { uint64_t atomic_store1214 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld448); __atomic_store((uint64_t*)(((char*)&frame0 + 392)), &atomic_store1214, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 392)), &ld104551092, __ATOMIC_RELAXED);
    ld104561093 = *((uint64_t volatile*)(&unk_14000A008));
    sub104581094 = (uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld104551092;
    if (((uint8_t)(((uint64_t)(ld104561093) != (uint64_t)(sub104581094))) != (uint8_t)(0))) {
        
        call106301108 = sub_140001070(sub104581094);
        return 3;
    } else {
        return 0;
    }
}
#undef unk_14000A008
#undef unk_14000A010
#undef sub_140005050
#undef sub_140001088
#undef sub_140001070

#define unk_14000A008 (*(uint64_t *)(buffer+0xA008))
#define unk_14000A010 (*(uint64_t *)(buffer+0xA010))
void case_61_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140005050(...) (native_failure?case_61_stop(__VA_ARGS__):record())
#define sub_140001088 case_61_report
#define sub_140001070 case_61_verify
void sub_140001088(uint64_t arg0) {
    uint64_t ld0;
    uint64_t ld91;

    ld0 = *((uint64_t volatile*)(&unk_14000A008));
    ld91 = *((uint64_t volatile*)(&unk_14000A010));
    sub_140005050(arg0);
    __builtin_unreachable();
}
uint64_t sub_140001070(uint64_t arg0) {
    uint64_t ld0;

    ld0 = *((uint64_t volatile*)(&unk_14000A008));
    if (arg0 != (uint64_t)(ld0)) {
        sub_140001088(arg0);
        __builtin_unreachable();
    }
    return arg0;
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_61_verify(delivered))
static int case_61(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m100;
        uint64_t var_mF8;
        uint8_t gap10[8];
        uint64_t var_mE8;
        uint8_t gap20[224];
        uint64_t var_0;
        uint8_t gap108[72];
    } frame0;
    uint64_t call8811;
    uint64_t ld0;
    uint64_t ld731;
    uint64_t ld742;
    uint64_t sub763;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA008);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = *((uint64_t volatile*)(&unk_14000A008));
    { uint64_t atomic_store13 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 216)), &atomic_store13, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
        __atomic_load((uint64_t*)(((char*)&frame0 + 216)), &ld731, __ATOMIC_RELAXED);
        ld742 = *((uint64_t volatile*)(&unk_14000A008));
        sub763 = (uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld731;
    if ((uint64_t)(ld742) != (uint64_t)(sub763)) {
        
        call8811 = sub_140001070(sub763);
        return 3;
    } else {
        return 0;
    }
}
#undef unk_14000A008
#undef unk_14000A010
#undef sub_140005050
#undef sub_140001088
#undef sub_140001070

#define unk_140008000 (buffer+0x8000)
void case_70_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140004D68(...) (native_failure?case_70_stop(__VA_ARGS__):record())
#define sub_140001088 case_70_report
#define sub_140001070 case_70_verify
void sub_140001088() {
    uint64_t ld0;
    uint64_t ld91;

    ld0 = 0;
    for (unsigned image_byte2 = 0; image_byte2 < 8; ++image_byte2)
        ((uint8_t*)&ld0)[image_byte2] = ((volatile uint8_t*)(unk_140008000 + 64))[image_byte2];
    ld91 = 0;
    for (unsigned image_byte3 = 0; image_byte3 < 8; ++image_byte3)
        ((uint8_t*)&ld91)[image_byte3] = ((volatile uint8_t*)(unk_140008000 + 128))[image_byte3];
    sub_140004D68();
    __builtin_unreachable();
}
uint64_t sub_140001070(uint64_t arg0) {
    uint64_t ld0;

    ld0 = 0;
    for (unsigned image_byte1 = 0; image_byte1 < 8; ++image_byte1)
        ((uint8_t*)&ld0)[image_byte1] = ((volatile uint8_t*)(unk_140008000 + 64))[image_byte1];
    if (arg0 != (uint64_t)(ld0)) {
        sub_140001088();
        __builtin_unreachable();
    }
    return arg0;
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_70_verify(delivered))
static int case_70(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m80;
        uint32_t var_m78;
        uint32_t var_m74;
        uint8_t gap10[80];
        uint64_t var_m20;
        uint8_t gap68[104];
    } frame0;
    uint64_t call26214;
    uint64_t ld0;
    uint64_t ld2554;
    uint64_t ld2565;
    uint64_t sub2586;
    uint64_t *cookie = (uint64_t *)(buffer + 0x8040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 80;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte18 = 0; image_byte18 < 8; ++image_byte18)
        ((uint8_t*)&ld0)[image_byte18] = ((volatile uint8_t*)(unk_140008000 + 64))[image_byte18];
    { uint64_t atomic_store19 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 88)), &atomic_store19, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 88)), &ld2554, __ATOMIC_RELAXED);
    ld2565 = 0;
    for (unsigned image_byte30 = 0; image_byte30 < 8; ++image_byte30)
        ((uint8_t*)&ld2565)[image_byte30] = ((volatile uint8_t*)(unk_140008000 + 64))[image_byte30];
    sub2586 = (uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld2554;
    if ((uint64_t)(ld2565) != (uint64_t)(sub2586)) {
        
        call26214 = sub_140001070(sub2586);
        return 3;
    } else {
        return 0;
    }
}
#undef unk_140008000
#undef sub_140004D68
#undef sub_140001088
#undef sub_140001070

#define _nd_codeptr_140012000 (*(uint64_t *)(buffer+0x12000))
void case_84_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_14000A768(...) (native_failure?case_84_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_84_report
#define sub_140003DE0 case_84_verify
void sub_140003DF8() {
    uint64_t ld0;
    uint64_t ld91;

    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140012000) + 0x1480ULL)))->value;
    ld91 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140012000) + 0x14C0ULL)))->value;
    sub_14000A768();
    __builtin_unreachable();
}
uint64_t sub_140003DE0(uint64_t arg0) {
    uint64_t ld0;

    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140012000) + 0x1480ULL)))->value;
    if (arg0 != (uint64_t)(ld0)) {
        sub_140003DF8();
        __builtin_unreachable();
    }
    return arg0;
}
#undef sub_140003DE0
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_84_verify(delivered))
static int case_84(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m210;
        uint32_t var_m20C;
        uint8_t gap8[16];
        uint32_t var_m1F8;
        uint8_t gap1C[60];
        uint32_t var_m1B8;
        uint32_t var_m1B4;
        uint32_t var_m1B0;
        uint32_t var_m1AC;
        uint32_t var_m1A8;
        uint32_t var_m1A4;
        uint32_t var_m1A0;
        uint32_t var_m19C;
        uint8_t gap78[64];
        uint32_t var_m158;
        uint8_t gapBC[420];
    } frame0;
    uint64_t call12044646;
    uint64_t ld12036643;
    uint64_t ld12037644;
    uint64_t ld156;
    uint64_t sub12039645;
    uint64_t *cookie = (uint64_t *)(buffer + 0x13480);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 480;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld156 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140012000) + 0x1480ULL)))->value;
    { uint64_t atomic_store753 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld156); __atomic_store((uint64_t*)(((char*)&frame0 + 488)), &atomic_store753, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 488)), &ld12036643, __ATOMIC_RELAXED);
    ld12037644 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140012000) + 0x1480ULL)))->value;
    sub12039645 = (uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld12036643;
    if (((uint8_t)(((uint64_t)(ld12037644) != (uint64_t)(sub12039645))) != (uint8_t)(0))) {
        
        call12044646 = sub_140003DE0(sub12039645);
        return 3;
    } else {
        return 0;
    }
}
#undef _nd_codeptr_140012000
#undef sub_14000A768
#undef sub_140003DF8
#undef sub_140003DE0

#define _nd_codeptr_140012000 (*(uint64_t *)(buffer+0x12000))
void case_85_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_14000A768(...) (native_failure?case_85_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_85_report
#define sub_140003DE0 case_85_verify
void sub_140003DF8() {
    uint64_t ld0;
    uint64_t ld91;

    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140012000) + 0x1480ULL)))->value;
    ld91 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140012000) + 0x14C0ULL)))->value;
    sub_14000A768();
    __builtin_unreachable();
}
uint64_t sub_140003DE0(uint64_t arg0) {
    uint64_t ld0;

    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140012000) + 0x1480ULL)))->value;
    if (arg0 != (uint64_t)(ld0)) {
        sub_140003DF8();
        __builtin_unreachable();
    }
    return arg0;
}
#undef sub_140003DE0
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_85_verify(delivered))
static int case_85(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m100;
        uint8_t gap4[4];
        uint64_t var_mF8;
        uint8_t gap10[8];
        uint64_t var_mE8;
        uint8_t gap20[224];
        uint64_t var_0;
        uint8_t gap108[72];
    } frame0;
    uint64_t call12311;
    uint64_t ld0;
    uint64_t ld1151;
    uint64_t ld1162;
    uint64_t sub1183;
    uint64_t *cookie = (uint64_t *)(buffer + 0x13480);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140012000) + 0x1480ULL)))->value;
    { uint64_t atomic_store13 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 216)), &atomic_store13, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 216)), &ld1151, __ATOMIC_RELAXED);
    ld1162 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140012000) + 0x1480ULL)))->value;
    sub1183 = (uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld1151;
    if ((uint64_t)(ld1162) != (uint64_t)(sub1183)) {
        
        call12311 = sub_140003DE0(sub1183);
        return 3;
    } else {
        return 0;
    }
}
#undef _nd_codeptr_140012000
#undef sub_14000A768
#undef sub_140003DF8
#undef sub_140003DE0

#define _nd_codeptr_14000A000 (*(uint64_t *)(buffer+0xA000))
void case_100_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140004F08(...) (native_failure?case_100_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_100_report
#define sub_1400011D0 case_100_verify
void sub_1400011E8() {
    uint64_t ld0;
    uint64_t ld91;

    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    ld91 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x80ULL)))->value;
    sub_140004F08();
    __builtin_unreachable();
}
uint64_t sub_1400011D0(uint64_t arg0) {
    uint64_t ld0;

    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    if (arg0 != (uint64_t)(ld0)) {
        sub_1400011E8();
        __builtin_unreachable();
    }
    return arg0;
}
#undef sub_1400011D0
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_100_verify(delivered))
static int case_100(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m1E0;
        uint32_t var_m1DC;
        uint8_t gap8[8];
        uint32_t var_m1D0;
        uint8_t gap14[540];
    } frame0;
    uint64_t call94351184;
    uint64_t ld560;
    uint64_t ld92631168;
    uint64_t ld92641169;
    uint64_t sub92661170;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 384;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld560 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    { uint64_t atomic_store1289 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld560); __atomic_store((uint64_t*)(((char*)&frame0 + 392)), &atomic_store1289, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 392)), &ld92631168, __ATOMIC_RELAXED);
    ld92641169 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    sub92661170 = (uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld92631168;
    if (((uint8_t)(((uint64_t)(ld92641169) != (uint64_t)(sub92661170))) != (uint8_t)(0))) {
        
        call94351184 = sub_1400011D0(sub92661170);
        return 3;
    } else {
        return 0;
    }
}
#undef _nd_codeptr_14000A000
#undef sub_140004F08
#undef sub_1400011E8
#undef sub_1400011D0

#define _nd_codeptr_14000A000 (*(uint64_t *)(buffer+0xA000))
void case_101_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140004F08(...) (native_failure?case_101_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_101_report
#define sub_1400011D0 case_101_verify
void sub_1400011E8() {
    uint64_t ld0;
    uint64_t ld91;

    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    ld91 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x80ULL)))->value;
    sub_140004F08();
    __builtin_unreachable();
}
uint64_t sub_1400011D0(uint64_t arg0) {
    uint64_t ld0;

    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    if (arg0 != (uint64_t)(ld0)) {
        sub_1400011E8();
        __builtin_unreachable();
    }
    return arg0;
}
#undef sub_1400011D0
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_101_verify(delivered))
static int case_101(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m100;
        uint64_t var_mF8;
        uint8_t gap10[8];
        uint64_t var_mE8;
        uint8_t gap20[224];
        uint64_t var_0;
        uint8_t gap108[72];
    } frame0;
    uint64_t call8811;
    uint64_t ld0;
    uint64_t ld731;
    uint64_t ld742;
    uint64_t sub763;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    { uint64_t atomic_store13 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 216)), &atomic_store13, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
        __atomic_load((uint64_t*)(((char*)&frame0 + 216)), &ld731, __ATOMIC_RELAXED);
        ld742 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
        sub763 = (uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld731;
    if ((uint64_t)(ld742) != (uint64_t)(sub763)) {
        
        call8811 = sub_1400011D0(sub763);
        return 3;
    } else {
        return 0;
    }
}
#undef _nd_codeptr_14000A000
#undef sub_140004F08
#undef sub_1400011E8
#undef sub_1400011D0

#define unk_140008000 (buffer+0x8000)
void case_110_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140004C68(...) (native_failure?case_110_stop(__VA_ARGS__):record())
#define sub_140001088 case_110_report
#define sub_140001070 case_110_verify
void sub_140001088(uint64_t arg0) {
    uint64_t ld0;
    uint64_t ld91;

    ld0 = 0;
    for (unsigned image_byte2 = 0; image_byte2 < 8; ++image_byte2)
        ((uint8_t*)&ld0)[image_byte2] = ((volatile uint8_t*)(unk_140008000 + 64))[image_byte2];
    ld91 = 0;
    for (unsigned image_byte3 = 0; image_byte3 < 8; ++image_byte3)
        ((uint8_t*)&ld91)[image_byte3] = ((volatile uint8_t*)(unk_140008000 + 128))[image_byte3];
    sub_140004C68(arg0);
    __builtin_unreachable();
}
uint64_t sub_140001070(uint64_t arg0) {
    uint64_t ld0;

    ld0 = 0;
    for (unsigned image_byte1 = 0; image_byte1 < 8; ++image_byte1)
        ((uint8_t*)&ld0)[image_byte1] = ((volatile uint8_t*)(unk_140008000 + 64))[image_byte1];
    if (arg0 != (uint64_t)(ld0)) {
        sub_140001088(arg0);
        __builtin_unreachable();
    }
    return arg0;
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_110_verify(delivered))
static int case_110(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m80;
        uint32_t var_m78;
        uint32_t var_m74;
        uint8_t gap10[80];
        uint64_t var_m20;
        uint8_t gap68[104];
    } frame0;
    uint64_t call26214;
    uint64_t ld0;
    uint64_t ld2554;
    uint64_t ld2565;
    uint64_t sub2586;
    uint64_t *cookie = (uint64_t *)(buffer + 0x8040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 80;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte18 = 0; image_byte18 < 8; ++image_byte18)
        ((uint8_t*)&ld0)[image_byte18] = ((volatile uint8_t*)(unk_140008000 + 64))[image_byte18];
    { uint64_t atomic_store19 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 88)), &atomic_store19, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 88)), &ld2554, __ATOMIC_RELAXED);
    ld2565 = 0;
    for (unsigned image_byte30 = 0; image_byte30 < 8; ++image_byte30)
        ((uint8_t*)&ld2565)[image_byte30] = ((volatile uint8_t*)(unk_140008000 + 64))[image_byte30];
    sub2586 = (uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld2554;
    if ((uint64_t)(ld2565) != (uint64_t)(sub2586)) {
        
        call26214 = sub_140001070(sub2586);
        return 3;
    } else {
        return 0;
    }
}
#undef unk_140008000
#undef sub_140004C68
#undef sub_140001088
#undef sub_140001070

#define _nd_codeptr_140011000 (*(uint64_t *)(buffer+0x11000))
void case_124_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_14000A598(...) (native_failure?case_124_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_124_report
#define sub_140003DE0 case_124_verify
void sub_140003DF8(uint64_t arg0) {
    uint64_t ld0;
    uint64_t ld91;

    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140011000) + 0x1480ULL)))->value;
    ld91 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140011000) + 0x14C0ULL)))->value;
    sub_14000A598(arg0);
    __builtin_unreachable();
}
uint64_t sub_140003DE0(uint64_t arg0) {
    uint64_t ld0;

    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140011000) + 0x1480ULL)))->value;
    if (arg0 != (uint64_t)(ld0)) {
        sub_140003DF8(arg0);
        __builtin_unreachable();
    }
    return arg0;
}
#undef sub_140003DE0
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_124_verify(delivered))
static int case_124(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m210;
        uint32_t var_m20C;
        uint8_t gap8[16];
        uint32_t var_m1F8;
        uint8_t gap1C[60];
        uint32_t var_m1B8;
        uint32_t var_m1B4;
        uint32_t var_m1B0;
        uint32_t var_m1AC;
        uint32_t var_m1A8;
        uint32_t var_m1A4;
        uint32_t var_m1A0;
        uint8_t gap74[44];
        uint32_t var_m170;
        uint8_t gapA4[20];
        uint32_t var_m158;
        uint8_t gapBC[420];
    } frame0;
    uint64_t call12020645;
    uint64_t ld12012642;
    uint64_t ld12013643;
    uint64_t ld156;
    uint64_t sub12015644;
    uint64_t *cookie = (uint64_t *)(buffer + 0x12480);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 480;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld156 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140011000) + 0x1480ULL)))->value;
    { uint64_t atomic_store752 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld156); __atomic_store((uint64_t*)(((char*)&frame0 + 488)), &atomic_store752, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 488)), &ld12012642, __ATOMIC_RELAXED);
    ld12013643 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140011000) + 0x1480ULL)))->value;
    sub12015644 = (uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld12012642;
    if (((uint8_t)(((uint64_t)(ld12013643) != (uint64_t)(sub12015644))) != (uint8_t)(0))) {
        
        call12020645 = sub_140003DE0(sub12015644);
        return 3;
    } else {
        return 0;
    }
}
#undef _nd_codeptr_140011000
#undef sub_14000A598
#undef sub_140003DF8
#undef sub_140003DE0

#define _nd_codeptr_140011000 (*(uint64_t *)(buffer+0x11000))
void case_125_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_14000A598(...) (native_failure?case_125_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_125_report
#define sub_140003DE0 case_125_verify
void sub_140003DF8(uint64_t arg0) {
    uint64_t ld0;
    uint64_t ld91;

    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140011000) + 0x1480ULL)))->value;
    ld91 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140011000) + 0x14C0ULL)))->value;
    sub_14000A598(arg0);
    __builtin_unreachable();
}
uint64_t sub_140003DE0(uint64_t arg0) {
    uint64_t ld0;

    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140011000) + 0x1480ULL)))->value;
    if (arg0 != (uint64_t)(ld0)) {
        sub_140003DF8(arg0);
        __builtin_unreachable();
    }
    return arg0;
}
#undef sub_140003DE0
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_125_verify(delivered))
static int case_125(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m100;
        uint8_t gap4[4];
        uint64_t var_mF8;
        uint8_t gap10[8];
        uint64_t var_mE8;
        uint8_t gap20[224];
        uint64_t var_0;
        uint8_t gap108[72];
    } frame0;
    uint64_t call12311;
    uint64_t ld0;
    uint64_t ld1151;
    uint64_t ld1162;
    uint64_t sub1183;
    uint64_t *cookie = (uint64_t *)(buffer + 0x12480);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140011000) + 0x1480ULL)))->value;
    { uint64_t atomic_store13 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 216)), &atomic_store13, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 216)), &ld1151, __ATOMIC_RELAXED);
    ld1162 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140011000) + 0x1480ULL)))->value;
    sub1183 = (uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld1151;
    if ((uint64_t)(ld1162) != (uint64_t)(sub1183)) {
        
        call12311 = sub_140003DE0(sub1183);
        return 3;
    } else {
        return 0;
    }
}
#undef _nd_codeptr_140011000
#undef sub_14000A598
#undef sub_140003DF8
#undef sub_140003DE0

static int (*cases[])(unsigned, uint64_t)={case_12,case_13,case_22,case_36,case_37,case_46,case_60,case_61,case_70,case_84,case_85,case_100,case_101,case_110,case_124,case_125};
static const uint64_t input[]={0,1,42,UINT64_C(1)<<31,0xffffffff,UINT64_MAX};
static int check(unsigned i,unsigned k,uint64_t value) {
  attempts=reports=expected=delivered=0;
  if(setjmp(stop)==0) {
    int ret=cases[i](k, value+UINT64_C(0x34c040d5f257));
    if(ret||k||attempts||reports)return ret+10;
  } else if(!k||attempts!=1||reports!=1||delivered!=expected)return 20;
  return 0;
}
int main(int argc,char **argv) {
  if(argc==2){
    unsigned i=argv[1][0]-'A';
    if(i>=16)return 61;
    native_failure=1;
    cases[i](32,UINT64_C(0x34c040d5f257));
    return 62;
  }
  unsigned total=0;
  for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);++i)
    for (unsigned j=0;j<6;++j) for(unsigned k=0;k<66;++k){
       int result=check(i,k,input[j]);
       if(result){printf("BAD case %u input %u bit %u result %d\n",i,j,k,result);return result;}
       ++total;
    }
  printf("PAIR OK %u checks\n",total);
  return total==6336?0:1;
}
