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
#define unk_140001000 (buffer+0x1000)
#define _nd_codeptr_14000A000 (*(uint64_t *)(buffer+0xA000))
void case_10_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140005088(...) (native_failure?case_10_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_10_report
#define sub_1400011D0 case_10_verify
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
    if (arg0 == (uint64_t)(ld0)) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return arg0;
L_bb_2:
    sub_1400011E8(arg0);
    __builtin_unreachable();
}
#undef sub_1400011D0
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_10_verify(delivered))
static int case_10(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m1F0;
        uint32_t var_m1EC;
        uint8_t gap8[8];
        uint32_t var_m1E0;
        uint8_t gap14[556];
    } frame0;
    uint64_t call11076572;
    uint64_t ld0;
    uint64_t ld10858559;
    uint64_t ld10859560;
    uint64_t sub10861561;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 384;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte683 = 0; image_byte683 < 8; ++image_byte683)
        ((uint8_t*)&ld0)[image_byte683] = ((volatile uint8_t*)(unk_140001000 + 36928))[image_byte683];
    { uint64_t atomic_store684 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 392)), &atomic_store684, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 392)), &ld10858559, __ATOMIC_RELAXED);
    ld10859560 = 0;
    for (unsigned image_byte732 = 0; image_byte732 < 8; ++image_byte732)
        ((uint8_t*)&ld10859560)[image_byte732] = ((volatile uint8_t*)(unk_140001000 + 36928))[image_byte732];
    sub10861561 = (uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld10858559;
    if (((uint64_t)(ld10859560) == (uint64_t)(sub10861561))) {
        return 0;
    } else {
        
        call11076572 = sub_1400011D0(sub10861561);
        return 3;
    }
}
#undef unk_140001000
#undef _nd_codeptr_14000A000
#undef sub_140005088
#undef sub_1400011E8
#undef sub_1400011D0

#define unk_140001000 (buffer+0x1000)
#define _nd_codeptr_14000A000 (*(uint64_t *)(buffer+0xA000))
void case_11_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140005088(...) (native_failure?case_11_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_11_report
#define sub_1400011D0 case_11_verify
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
    if (arg0 == (uint64_t)(ld0)) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return arg0;
L_bb_2:
    sub_1400011E8(arg0);
    __builtin_unreachable();
}
#undef sub_1400011D0
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_11_verify(delivered))
static int case_11(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m100;
        uint64_t var_mF8;
        uint8_t gap10[8];
        uint64_t var_mE8;
        uint8_t gap20[224];
        uint64_t var_0;
        uint8_t gap108[72];
    } frame0;
    uint64_t call10810;
    uint64_t ld0;
    uint64_t ld871;
    uint64_t ld882;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte12 = 0; image_byte12 < 8; ++image_byte12)
        ((uint8_t*)&ld0)[image_byte12] = ((volatile uint8_t*)(unk_140001000 + 36928))[image_byte12];
    { uint64_t atomic_store13 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 216)), &atomic_store13, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
        __atomic_load((uint64_t*)(((char*)&frame0 + 216)), &ld871, __ATOMIC_RELAXED);
        ld882 = 0;
        for (unsigned image_byte14 = 0; image_byte14 < 8; ++image_byte14)
            ((uint8_t*)&ld882)[image_byte14] = ((volatile uint8_t*)(unk_140001000 + 36928))[image_byte14];
    if ((uint64_t)(ld882) != (uint64_t)(((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld871))) {
        
        call10810 = sub_1400011D0((uint64_t)(void*)((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld871));
        return 3;
    } else {
        return 0;
    }
}
#undef unk_140001000
#undef _nd_codeptr_14000A000
#undef sub_140005088
#undef sub_1400011E8
#undef sub_1400011D0

#define unk_140001000 (buffer+0x1000)
#define unk_140004040 (*(uint64_t *)(buffer+0x4040))
#define unk_140004048 (*(uint64_t *)(buffer+0x4048))
void case_21_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140002570(...) (native_failure?case_21_stop(__VA_ARGS__):record())
#define sub_140001088 case_21_report
#define sub_140001070 case_21_verify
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
    if (arg0 == (uint64_t)(ld0)) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return arg0;
L_bb_2:
    sub_140001088(arg0);
    __builtin_unreachable();
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_21_verify(delivered))
static int case_21(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m80;
        uint32_t var_m78;
        uint32_t var_m74;
        uint8_t gap10[8];
        uint64_t var_m68;
        uint8_t gap20[64];
        uint64_t var_m20;
        uint8_t gap68[104];
    } frame0;
    uint64_t call25413;
    uint64_t ld0;
    uint64_t ld2464;
    uint64_t ld2475;
    uint64_t sub2496;
    uint64_t *cookie = (uint64_t *)(buffer + 0x4040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 80;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte17 = 0; image_byte17 < 8; ++image_byte17)
        ((uint8_t*)&ld0)[image_byte17] = ((volatile uint8_t*)(unk_140001000 + 12352))[image_byte17];
    { uint64_t atomic_store18 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 88)), &atomic_store18, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 88)), &ld2464, __ATOMIC_RELAXED);
    ld2475 = 0;
    for (unsigned image_byte23 = 0; image_byte23 < 8; ++image_byte23)
        ((uint8_t*)&ld2475)[image_byte23] = ((volatile uint8_t*)(unk_140001000 + 12352))[image_byte23];
    sub2496 = (uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld2464;
    if ((uint64_t)(ld2475) == (uint64_t)(sub2496)) {
        return 0;
    } else {
        
        call25413 = sub_140001070(sub2496);
        return 3;
    }
}
#undef unk_140001000
#undef unk_140004040
#undef unk_140004048
#undef sub_140002570
#undef sub_140001088
#undef sub_140001070

#define unk_140001000 (buffer+0x1000)
#define unk_14000E448 (*(uint64_t *)(buffer+0xE448))
#define unk_14000E450 (*(uint64_t *)(buffer+0xE450))
void case_34_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_1400071F0(...) (native_failure?case_34_stop(__VA_ARGS__):record())
#define sub_140001098 case_34_report
#define sub_140001080 case_34_verify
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
    if (arg0 == (uint64_t)(ld0)) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return arg0;
L_bb_2:
    sub_140001098(arg0);
    __builtin_unreachable();
}
#undef sub_140001080
#define sub_140001080(x) (delivered=(x), ++attempts, case_34_verify(delivered))
static int case_34(unsigned k,uint64_t original) {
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
    uint64_t call12539600;
    uint64_t ld0;
    uint64_t ld12529597;
    uint64_t ld12530598;
    uint64_t sub12532599;
    uint64_t *cookie = (uint64_t *)(buffer + 0xE448);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 480;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte711 = 0; image_byte711 < 8; ++image_byte711)
        ((uint8_t*)&ld0)[image_byte711] = ((volatile uint8_t*)(unk_140001000 + 54344))[image_byte711];
    { uint64_t atomic_store712 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 488)), &atomic_store712, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 488)), &ld12529597, __ATOMIC_RELAXED);
    ld12530598 = 0;
    for (unsigned image_byte819 = 0; image_byte819 < 8; ++image_byte819)
        ((uint8_t*)&ld12530598)[image_byte819] = ((volatile uint8_t*)(unk_140001000 + 54344))[image_byte819];
    sub12532599 = (uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld12529597;
    if (((uint64_t)(ld12530598) == (uint64_t)(sub12532599))) {
        return 0;
    } else {
        
        call12539600 = sub_140001080(sub12532599);
        return 3;
    }
}
#undef unk_140001000
#undef unk_14000E448
#undef unk_14000E450
#undef sub_1400071F0
#undef sub_140001098
#undef sub_140001080

#define unk_140001000 (buffer+0x1000)
#define unk_14000E448 (*(uint64_t *)(buffer+0xE448))
#define unk_14000E450 (*(uint64_t *)(buffer+0xE450))
void case_35_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_1400071F0(...) (native_failure?case_35_stop(__VA_ARGS__):record())
#define sub_140001098 case_35_report
#define sub_140001080 case_35_verify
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
    if (arg0 == (uint64_t)(ld0)) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return arg0;
L_bb_2:
    sub_140001098(arg0);
    __builtin_unreachable();
}
#undef sub_140001080
#define sub_140001080(x) (delivered=(x), ++attempts, case_35_verify(delivered))
static int case_35(unsigned k,uint64_t original) {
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
    uint64_t call14310;
    uint64_t ld0;
    uint64_t ld1331;
    uint64_t ld1342;
    uint64_t *cookie = (uint64_t *)(buffer + 0xE448);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte12 = 0; image_byte12 < 8; ++image_byte12)
        ((uint8_t*)&ld0)[image_byte12] = ((volatile uint8_t*)(unk_140001000 + 54344))[image_byte12];
    { uint64_t atomic_store13 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 216)), &atomic_store13, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 216)), &ld1331, __ATOMIC_RELAXED);
    ld1342 = 0;
    for (unsigned image_byte16 = 0; image_byte16 < 8; ++image_byte16)
        ((uint8_t*)&ld1342)[image_byte16] = ((volatile uint8_t*)(unk_140001000 + 54344))[image_byte16];
    if ((uint64_t)(ld1342) != (uint64_t)(((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld1331))) {
        
        call14310 = sub_140001080((uint64_t)(void*)((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld1331));
        return 3;
    } else {
        return 0;
    }
}
#undef unk_140001000
#undef unk_14000E448
#undef unk_14000E450
#undef sub_1400071F0
#undef sub_140001098
#undef sub_140001080

#define unk_140001000 (buffer+0x1000)
#define unk_140003000 (*(uint64_t *)(buffer+0x3000))
#define unk_140003008 (*(uint64_t *)(buffer+0x3008))
void case_45_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140001D38(...) (native_failure?case_45_stop(__VA_ARGS__):record())
#define sub_140001088 case_45_report
#define sub_140001070 case_45_verify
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
    if (arg0 == (uint64_t)(ld0)) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return arg0;
L_bb_2:
    sub_140001088(arg0);
    __builtin_unreachable();
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_45_verify(delivered))
static int case_45(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m80;
        uint8_t gap8[16];
        uint64_t var_m68;
        uint8_t gap20[64];
        uint64_t var_m20;
        uint8_t gap68[104];
    } frame0;
    uint64_t call18415;
    uint64_t ld0;
    uint64_t ld1772;
    uint64_t ld1783;
    uint64_t sub1805;
    uint64_t *cookie = (uint64_t *)(buffer + 0x3000);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 80;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte19 = 0; image_byte19 < 8; ++image_byte19)
        ((uint8_t*)&ld0)[image_byte19] = ((volatile uint8_t*)(unk_140001000 + 8192))[image_byte19];
    { uint64_t atomic_store20 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 88)), &atomic_store20, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 88)), &ld1772, __ATOMIC_RELAXED);
    ld1783 = 0;
    for (unsigned image_byte24 = 0; image_byte24 < 8; ++image_byte24)
        ((uint8_t*)&ld1783)[image_byte24] = ((volatile uint8_t*)(unk_140001000 + 8192))[image_byte24];
    sub1805 = (uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld1772;
    if ((uint64_t)(ld1783) == (uint64_t)(sub1805)) {
        return 0;
    } else {
        
        call18415 = sub_140001070(sub1805);
        return 3;
    }
}
#undef unk_140001000
#undef unk_140003000
#undef unk_140003008
#undef sub_140001D38
#undef sub_140001088
#undef sub_140001070

#define unk_140001000 (buffer+0x1000)
#define unk_14000A008 (*(uint64_t *)(buffer+0xA008))
#define unk_14000A010 (*(uint64_t *)(buffer+0xA010))
void case_58_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140005050(...) (native_failure?case_58_stop(__VA_ARGS__):record())
#define sub_140001088 case_58_report
#define sub_140001070 case_58_verify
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
    if (arg0 == (uint64_t)(ld0)) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return arg0;
L_bb_2:
    sub_140001088(arg0);
    __builtin_unreachable();
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_58_verify(delivered))
static int case_58(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m1E0;
        uint32_t var_m1DC;
        uint8_t gap8[8];
        uint32_t var_m1D0;
        uint8_t gap14[540];
    } frame0;
    uint64_t call10880563;
    uint64_t ld0;
    uint64_t ld10663550;
    uint64_t ld10664551;
    uint64_t sub10666552;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA008);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 384;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte674 = 0; image_byte674 < 8; ++image_byte674)
        ((uint8_t*)&ld0)[image_byte674] = ((volatile uint8_t*)(unk_140001000 + 36872))[image_byte674];
    { uint64_t atomic_store675 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 392)), &atomic_store675, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 392)), &ld10663550, __ATOMIC_RELAXED);
    ld10664551 = 0;
    for (unsigned image_byte725 = 0; image_byte725 < 8; ++image_byte725)
        ((uint8_t*)&ld10664551)[image_byte725] = ((volatile uint8_t*)(unk_140001000 + 36872))[image_byte725];
    sub10666552 = (uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld10663550;
    if (((uint64_t)(ld10664551) == (uint64_t)(sub10666552))) {
        return 0;
    } else {
        
        call10880563 = sub_140001070(sub10666552);
        return 3;
    }
}
#undef unk_140001000
#undef unk_14000A008
#undef unk_14000A010
#undef sub_140005050
#undef sub_140001088
#undef sub_140001070

#define unk_140001000 (buffer+0x1000)
#define unk_14000A008 (*(uint64_t *)(buffer+0xA008))
#define unk_14000A010 (*(uint64_t *)(buffer+0xA010))
void case_59_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140005050(...) (native_failure?case_59_stop(__VA_ARGS__):record())
#define sub_140001088 case_59_report
#define sub_140001070 case_59_verify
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
    if (arg0 == (uint64_t)(ld0)) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return arg0;
L_bb_2:
    sub_140001088(arg0);
    __builtin_unreachable();
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_59_verify(delivered))
static int case_59(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m100;
        uint64_t var_mF8;
        uint8_t gap10[8];
        uint64_t var_mE8;
        uint8_t gap20[224];
        uint64_t var_0;
        uint8_t gap108[72];
    } frame0;
    uint64_t call10810;
    uint64_t ld0;
    uint64_t ld871;
    uint64_t ld882;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA008);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte12 = 0; image_byte12 < 8; ++image_byte12)
        ((uint8_t*)&ld0)[image_byte12] = ((volatile uint8_t*)(unk_140001000 + 36872))[image_byte12];
    { uint64_t atomic_store13 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 216)), &atomic_store13, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
        __atomic_load((uint64_t*)(((char*)&frame0 + 216)), &ld871, __ATOMIC_RELAXED);
        ld882 = 0;
        for (unsigned image_byte14 = 0; image_byte14 < 8; ++image_byte14)
            ((uint8_t*)&ld882)[image_byte14] = ((volatile uint8_t*)(unk_140001000 + 36872))[image_byte14];
    if ((uint64_t)(ld882) != (uint64_t)(((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld871))) {
        
        call10810 = sub_140001070((uint64_t)(void*)((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld871));
        return 3;
    } else {
        return 0;
    }
}
#undef unk_140001000
#undef unk_14000A008
#undef unk_14000A010
#undef sub_140005050
#undef sub_140001088
#undef sub_140001070

#define unk_140001000 (buffer+0x1000)
#define unk_140008000 (buffer+0x8000)
void case_69_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140004D68(...) (native_failure?case_69_stop(__VA_ARGS__):record())
#define sub_140001088 case_69_report
#define sub_140001070 case_69_verify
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
    if (arg0 == (uint64_t)(ld0)) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return arg0;
L_bb_2:
    sub_140001088();
    __builtin_unreachable();
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_69_verify(delivered))
static int case_69(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m80;
        uint32_t var_m78;
        uint32_t var_m74;
        uint8_t gap10[8];
        uint64_t var_m68;
        uint8_t gap20[64];
        uint64_t var_m20;
        uint8_t gap68[104];
    } frame0;
    uint64_t call27713;
    uint64_t ld0;
    uint64_t ld2694;
    uint64_t ld2705;
    uint64_t sub2726;
    uint64_t *cookie = (uint64_t *)(buffer + 0x8040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 80;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte17 = 0; image_byte17 < 8; ++image_byte17)
        ((uint8_t*)&ld0)[image_byte17] = ((volatile uint8_t*)(unk_140001000 + 28736))[image_byte17];
    { uint64_t atomic_store18 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 88)), &atomic_store18, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 88)), &ld2694, __ATOMIC_RELAXED);
    ld2705 = 0;
    for (unsigned image_byte23 = 0; image_byte23 < 8; ++image_byte23)
        ((uint8_t*)&ld2705)[image_byte23] = ((volatile uint8_t*)(unk_140001000 + 28736))[image_byte23];
    sub2726 = (uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld2694;
    if ((uint64_t)(ld2705) == (uint64_t)(sub2726)) {
        return 0;
    } else {
        
        call27713 = sub_140001070(sub2726);
        return 3;
    }
}
#undef unk_140001000
#undef unk_140008000
#undef sub_140004D68
#undef sub_140001088
#undef sub_140001070

#define unk_140001000 (buffer+0x1000)
#define _nd_codeptr_140012000 (*(uint64_t *)(buffer+0x12000))
void case_82_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_14000A768(...) (native_failure?case_82_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_82_report
#define sub_140003DE0 case_82_verify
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
    if (arg0 == (uint64_t)(ld0)) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return arg0;
L_bb_2:
    sub_140003DF8();
    __builtin_unreachable();
}
#undef sub_140003DE0
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_82_verify(delivered))
static int case_82(unsigned k,uint64_t original) {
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
    uint64_t call12554603;
    uint64_t ld0;
    uint64_t ld12544600;
    uint64_t ld12545601;
    uint64_t sub12547602;
    uint64_t *cookie = (uint64_t *)(buffer + 0x13480);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 480;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte714 = 0; image_byte714 < 8; ++image_byte714)
        ((uint8_t*)&ld0)[image_byte714] = ((volatile uint8_t*)(unk_140001000 + 74880))[image_byte714];
    { uint64_t atomic_store715 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 488)), &atomic_store715, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 488)), &ld12544600, __ATOMIC_RELAXED);
    ld12545601 = 0;
    for (unsigned image_byte822 = 0; image_byte822 < 8; ++image_byte822)
        ((uint8_t*)&ld12545601)[image_byte822] = ((volatile uint8_t*)(unk_140001000 + 74880))[image_byte822];
    sub12547602 = (uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld12544600;
    if (((uint64_t)(ld12545601) == (uint64_t)(sub12547602))) {
        return 0;
    } else {
        
        call12554603 = sub_140003DE0(sub12547602);
        return 3;
    }
}
#undef unk_140001000
#undef _nd_codeptr_140012000
#undef sub_14000A768
#undef sub_140003DF8
#undef sub_140003DE0

#define unk_140001000 (buffer+0x1000)
#define _nd_codeptr_140012000 (*(uint64_t *)(buffer+0x12000))
void case_83_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_14000A768(...) (native_failure?case_83_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_83_report
#define sub_140003DE0 case_83_verify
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
    if (arg0 == (uint64_t)(ld0)) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return arg0;
L_bb_2:
    sub_140003DF8();
    __builtin_unreachable();
}
#undef sub_140003DE0
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_83_verify(delivered))
static int case_83(unsigned k,uint64_t original) {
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
    uint64_t call14310;
    uint64_t ld0;
    uint64_t ld1331;
    uint64_t ld1342;
    uint64_t *cookie = (uint64_t *)(buffer + 0x13480);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte12 = 0; image_byte12 < 8; ++image_byte12)
        ((uint8_t*)&ld0)[image_byte12] = ((volatile uint8_t*)(unk_140001000 + 74880))[image_byte12];
    { uint64_t atomic_store13 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 216)), &atomic_store13, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 216)), &ld1331, __ATOMIC_RELAXED);
    ld1342 = 0;
    for (unsigned image_byte16 = 0; image_byte16 < 8; ++image_byte16)
        ((uint8_t*)&ld1342)[image_byte16] = ((volatile uint8_t*)(unk_140001000 + 74880))[image_byte16];
    if ((uint64_t)(ld1342) != (uint64_t)(((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld1331))) {
        
        call14310 = sub_140003DE0((uint64_t)(void*)((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld1331));
        return 3;
    } else {
        return 0;
    }
}
#undef unk_140001000
#undef _nd_codeptr_140012000
#undef sub_14000A768
#undef sub_140003DF8
#undef sub_140003DE0

#define unk_140001000 (buffer+0x1000)
#define _nd_codeptr_14000A000 (*(uint64_t *)(buffer+0xA000))
void case_98_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140004F08(...) (native_failure?case_98_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_98_report
#define sub_1400011D0 case_98_verify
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
    if (arg0 == (uint64_t)(ld0)) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return arg0;
L_bb_2:
    sub_1400011E8();
    __builtin_unreachable();
}
#undef sub_1400011D0
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_98_verify(delivered))
static int case_98(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m1E0;
        uint32_t var_m1DC;
        uint8_t gap8[8];
        uint32_t var_m1D0;
        uint8_t gap14[540];
    } frame0;
    uint64_t call9773587;
    uint64_t ld0;
    uint64_t ld9559574;
    uint64_t ld9560575;
    uint64_t sub9562576;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 384;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte695 = 0; image_byte695 < 8; ++image_byte695)
        ((uint8_t*)&ld0)[image_byte695] = ((volatile uint8_t*)(unk_140001000 + 36928))[image_byte695];
    { uint64_t atomic_store696 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 392)), &atomic_store696, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 392)), &ld9559574, __ATOMIC_RELAXED);
    ld9560575 = 0;
    for (unsigned image_byte746 = 0; image_byte746 < 8; ++image_byte746)
        ((uint8_t*)&ld9560575)[image_byte746] = ((volatile uint8_t*)(unk_140001000 + 36928))[image_byte746];
    sub9562576 = (uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld9559574;
    if (((uint64_t)(ld9560575) == (uint64_t)(sub9562576))) {
        return 0;
    } else {
        
        call9773587 = sub_1400011D0(sub9562576);
        return 3;
    }
}
#undef unk_140001000
#undef _nd_codeptr_14000A000
#undef sub_140004F08
#undef sub_1400011E8
#undef sub_1400011D0

#define unk_140001000 (buffer+0x1000)
#define _nd_codeptr_14000A000 (*(uint64_t *)(buffer+0xA000))
void case_99_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140004F08(...) (native_failure?case_99_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_99_report
#define sub_1400011D0 case_99_verify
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
    if (arg0 == (uint64_t)(ld0)) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return arg0;
L_bb_2:
    sub_1400011E8();
    __builtin_unreachable();
}
#undef sub_1400011D0
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_99_verify(delivered))
static int case_99(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m100;
        uint64_t var_mF8;
        uint8_t gap10[8];
        uint64_t var_mE8;
        uint8_t gap20[224];
        uint64_t var_0;
        uint8_t gap108[72];
    } frame0;
    uint64_t call10810;
    uint64_t ld0;
    uint64_t ld871;
    uint64_t ld882;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte12 = 0; image_byte12 < 8; ++image_byte12)
        ((uint8_t*)&ld0)[image_byte12] = ((volatile uint8_t*)(unk_140001000 + 36928))[image_byte12];
    { uint64_t atomic_store13 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 216)), &atomic_store13, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
        __atomic_load((uint64_t*)(((char*)&frame0 + 216)), &ld871, __ATOMIC_RELAXED);
        ld882 = 0;
        for (unsigned image_byte14 = 0; image_byte14 < 8; ++image_byte14)
            ((uint8_t*)&ld882)[image_byte14] = ((volatile uint8_t*)(unk_140001000 + 36928))[image_byte14];
    if ((uint64_t)(ld882) != (uint64_t)(((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld871))) {
        
        call10810 = sub_1400011D0((uint64_t)(void*)((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld871));
        return 3;
    } else {
        return 0;
    }
}
#undef unk_140001000
#undef _nd_codeptr_14000A000
#undef sub_140004F08
#undef sub_1400011E8
#undef sub_1400011D0

#define unk_140001000 (buffer+0x1000)
#define unk_140008000 (buffer+0x8000)
void case_109_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140004C68(...) (native_failure?case_109_stop(__VA_ARGS__):record())
#define sub_140001088 case_109_report
#define sub_140001070 case_109_verify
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
    if (arg0 == (uint64_t)(ld0)) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return arg0;
L_bb_2:
    sub_140001088(arg0);
    __builtin_unreachable();
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_109_verify(delivered))
static int case_109(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m80;
        uint32_t var_m78;
        uint32_t var_m74;
        uint8_t gap10[8];
        uint64_t var_m68;
        uint8_t gap20[64];
        uint64_t var_m20;
        uint8_t gap68[104];
    } frame0;
    uint64_t call27713;
    uint64_t ld0;
    uint64_t ld2694;
    uint64_t ld2705;
    uint64_t sub2726;
    uint64_t *cookie = (uint64_t *)(buffer + 0x8040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 80;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte17 = 0; image_byte17 < 8; ++image_byte17)
        ((uint8_t*)&ld0)[image_byte17] = ((volatile uint8_t*)(unk_140001000 + 28736))[image_byte17];
    { uint64_t atomic_store18 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 88)), &atomic_store18, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 88)), &ld2694, __ATOMIC_RELAXED);
    ld2705 = 0;
    for (unsigned image_byte23 = 0; image_byte23 < 8; ++image_byte23)
        ((uint8_t*)&ld2705)[image_byte23] = ((volatile uint8_t*)(unk_140001000 + 28736))[image_byte23];
    sub2726 = (uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld2694;
    if ((uint64_t)(ld2705) == (uint64_t)(sub2726)) {
        return 0;
    } else {
        
        call27713 = sub_140001070(sub2726);
        return 3;
    }
}
#undef unk_140001000
#undef unk_140008000
#undef sub_140004C68
#undef sub_140001088
#undef sub_140001070

#define unk_140001000 (buffer+0x1000)
#define _nd_codeptr_140011000 (*(uint64_t *)(buffer+0x11000))
void case_122_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_14000A598(...) (native_failure?case_122_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_122_report
#define sub_140003DE0 case_122_verify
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
    if (arg0 == (uint64_t)(ld0)) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return arg0;
L_bb_2:
    sub_140003DF8(arg0);
    __builtin_unreachable();
}
#undef sub_140003DE0
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_122_verify(delivered))
static int case_122(unsigned k,uint64_t original) {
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
    uint64_t call12530601;
    uint64_t ld0;
    uint64_t ld12520598;
    uint64_t ld12521599;
    uint64_t sub12523600;
    uint64_t *cookie = (uint64_t *)(buffer + 0x12480);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 480;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte712 = 0; image_byte712 < 8; ++image_byte712)
        ((uint8_t*)&ld0)[image_byte712] = ((volatile uint8_t*)(unk_140001000 + 70784))[image_byte712];
    { uint64_t atomic_store713 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 488)), &atomic_store713, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 488)), &ld12520598, __ATOMIC_RELAXED);
    ld12521599 = 0;
    for (unsigned image_byte820 = 0; image_byte820 < 8; ++image_byte820)
        ((uint8_t*)&ld12521599)[image_byte820] = ((volatile uint8_t*)(unk_140001000 + 70784))[image_byte820];
    sub12523600 = (uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld12520598;
    if (((uint64_t)(ld12521599) == (uint64_t)(sub12523600))) {
        return 0;
    } else {
        
        call12530601 = sub_140003DE0(sub12523600);
        return 3;
    }
}
#undef unk_140001000
#undef _nd_codeptr_140011000
#undef sub_14000A598
#undef sub_140003DF8
#undef sub_140003DE0

#define unk_140001000 (buffer+0x1000)
#define _nd_codeptr_140011000 (*(uint64_t *)(buffer+0x11000))
void case_123_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_14000A598(...) (native_failure?case_123_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_123_report
#define sub_140003DE0 case_123_verify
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
    if (arg0 == (uint64_t)(ld0)) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return arg0;
L_bb_2:
    sub_140003DF8(arg0);
    __builtin_unreachable();
}
#undef sub_140003DE0
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_123_verify(delivered))
static int case_123(unsigned k,uint64_t original) {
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
    uint64_t call14310;
    uint64_t ld0;
    uint64_t ld1331;
    uint64_t ld1342;
    uint64_t *cookie = (uint64_t *)(buffer + 0x12480);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte12 = 0; image_byte12 < 8; ++image_byte12)
        ((uint8_t*)&ld0)[image_byte12] = ((volatile uint8_t*)(unk_140001000 + 70784))[image_byte12];
    { uint64_t atomic_store13 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 216)), &atomic_store13, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 216)), &ld1331, __ATOMIC_RELAXED);
    ld1342 = 0;
    for (unsigned image_byte16 = 0; image_byte16 < 8; ++image_byte16)
        ((uint8_t*)&ld1342)[image_byte16] = ((volatile uint8_t*)(unk_140001000 + 70784))[image_byte16];
    if ((uint64_t)(ld1342) != (uint64_t)(((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld1331))) {
        
        call14310 = sub_140003DE0((uint64_t)(void*)((uint64_t)(uintptr_t)(((char*)&frame0 + 208)) - ld1331));
        return 3;
    } else {
        return 0;
    }
}
#undef unk_140001000
#undef _nd_codeptr_140011000
#undef sub_14000A598
#undef sub_140003DF8
#undef sub_140003DE0

static int (*cases[])(unsigned, uint64_t)={case_10,case_11,case_21,case_34,case_35,case_45,case_58,case_59,case_69,case_82,case_83,case_98,case_99,case_109,case_122,case_123};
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
