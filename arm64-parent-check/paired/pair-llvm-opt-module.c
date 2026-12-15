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
void case_8_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140005088(...) (native_failure?case_8_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_8_report
#define sub_1400011D0 case_8_verify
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
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_8_verify(delivered))
static int case_8(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m1F0;
        uint32_t var_m1EC;
        uint8_t gap8[8];
        uint32_t var_m1E0;
        uint8_t gap14[556];
    } frame0;
    uint64_t call10819571;
    uint64_t ld0;
    uint64_t ld10643558;
    uint64_t ld10644559;
    uint64_t sub10646560;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 384;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    { uint64_t atomic_store677 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 392)), &atomic_store677, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 392)), &ld10643558, __ATOMIC_RELAXED);
    ld10644559 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    sub10646560 = (uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld10643558;
    if (((uint64_t)(ld10644559) == (uint64_t)(sub10646560))) {
        return 0;
    } else {
        
        call10819571 = sub_1400011D0(sub10646560);
        return 3;
    }
}
#undef _nd_codeptr_14000A000
#undef sub_140005088
#undef sub_1400011E8
#undef sub_1400011D0

#define _nd_codeptr_14000A000 (*(uint64_t *)(buffer+0xA000))
void case_9_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140005088(...) (native_failure?case_9_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_9_report
#define sub_1400011D0 case_9_verify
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
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_9_verify(delivered))
static int case_9(unsigned k,uint64_t original) {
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
void case_20_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140002570(...) (native_failure?case_20_stop(__VA_ARGS__):record())
#define sub_140001088 case_20_report
#define sub_140001070 case_20_verify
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
#define sub_140001070(x) (delivered=(x), ++attempts, case_20_verify(delivered))
static int case_20(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m80;
        uint32_t var_m78;
        uint32_t var_m74;
        uint8_t gap10[80];
        uint64_t var_m20;
        uint8_t gap68[104];
    } frame0;
    uint64_t call24313;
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
    { uint64_t atomic_store17 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 88)), &atomic_store17, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 88)), &ld2364, __ATOMIC_RELAXED);
    ld2375 = *((uint64_t volatile*)(&unk_140004040));
    sub2396 = (uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld2364;
    if ((uint64_t)(ld2375) == (uint64_t)(sub2396)) {
        return 0;
    } else {
        
        call24313 = sub_140001070(sub2396);
        return 3;
    }
}
#undef unk_140004040
#undef unk_140004048
#undef sub_140002570
#undef sub_140001088
#undef sub_140001070

#define unk_14000E448 (*(uint64_t *)(buffer+0xE448))
#define unk_14000E450 (*(uint64_t *)(buffer+0xE450))
void case_32_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_1400071F0(...) (native_failure?case_32_stop(__VA_ARGS__):record())
#define sub_140001098 case_32_report
#define sub_140001080 case_32_verify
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
#define sub_140001080(x) (delivered=(x), ++attempts, case_32_verify(delivered))
static int case_32(unsigned k,uint64_t original) {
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
    uint64_t call12029578;
    uint64_t ld0;
    uint64_t ld12021575;
    uint64_t ld12022576;
    uint64_t sub12024577;
    uint64_t *cookie = (uint64_t *)(buffer + 0xE448);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 480;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = *((uint64_t volatile*)(&unk_14000E448));
    { uint64_t atomic_store685 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 488)), &atomic_store685, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 488)), &ld12021575, __ATOMIC_RELAXED);
    ld12022576 = *((uint64_t volatile*)(&unk_14000E448));
    sub12024577 = (uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld12021575;
    if (((uint64_t)(ld12022576) == (uint64_t)(sub12024577))) {
        return 0;
    } else {
        
        call12029578 = sub_140001080(sub12024577);
        return 3;
    }
}
#undef unk_14000E448
#undef unk_14000E450
#undef sub_1400071F0
#undef sub_140001098
#undef sub_140001080

#define unk_14000E448 (*(uint64_t *)(buffer+0xE448))
#define unk_14000E450 (*(uint64_t *)(buffer+0xE450))
void case_33_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_1400071F0(...) (native_failure?case_33_stop(__VA_ARGS__):record())
#define sub_140001098 case_33_report
#define sub_140001080 case_33_verify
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
#define sub_140001080(x) (delivered=(x), ++attempts, case_33_verify(delivered))
static int case_33(unsigned k,uint64_t original) {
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
void case_44_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140001D38(...) (native_failure?case_44_stop(__VA_ARGS__):record())
#define sub_140001088 case_44_report
#define sub_140001070 case_44_verify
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
#define sub_140001070(x) (delivered=(x), ++attempts, case_44_verify(delivered))
static int case_44(unsigned k,uint64_t original) {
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
    if ((uint64_t)(ld1713) == (uint64_t)(sub1735)) {
        return 0;
    } else {
        
        call17615 = sub_140001070(sub1735);
        return 3;
    }
}
#undef unk_140003000
#undef unk_140003008
#undef sub_140001D38
#undef sub_140001088
#undef sub_140001070

#define unk_14000A008 (*(uint64_t *)(buffer+0xA008))
#define unk_14000A010 (*(uint64_t *)(buffer+0xA010))
void case_56_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140005050(...) (native_failure?case_56_stop(__VA_ARGS__):record())
#define sub_140001088 case_56_report
#define sub_140001070 case_56_verify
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
#define sub_140001070(x) (delivered=(x), ++attempts, case_56_verify(delivered))
static int case_56(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m1E0;
        uint32_t var_m1DC;
        uint8_t gap8[8];
        uint32_t var_m1D0;
        uint8_t gap14[540];
    } frame0;
    uint64_t call10630559;
    uint64_t ld0;
    uint64_t ld10455546;
    uint64_t ld10456547;
    uint64_t sub10458548;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA008);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 384;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = *((uint64_t volatile*)(&unk_14000A008));
    { uint64_t atomic_store665 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 392)), &atomic_store665, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 392)), &ld10455546, __ATOMIC_RELAXED);
    ld10456547 = *((uint64_t volatile*)(&unk_14000A008));
    sub10458548 = (uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld10455546;
    if (((uint64_t)(ld10456547) == (uint64_t)(sub10458548))) {
        return 0;
    } else {
        
        call10630559 = sub_140001070(sub10458548);
        return 3;
    }
}
#undef unk_14000A008
#undef unk_14000A010
#undef sub_140005050
#undef sub_140001088
#undef sub_140001070

#define unk_14000A008 (*(uint64_t *)(buffer+0xA008))
#define unk_14000A010 (*(uint64_t *)(buffer+0xA010))
void case_57_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140005050(...) (native_failure?case_57_stop(__VA_ARGS__):record())
#define sub_140001088 case_57_report
#define sub_140001070 case_57_verify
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
#define sub_140001070(x) (delivered=(x), ++attempts, case_57_verify(delivered))
static int case_57(unsigned k,uint64_t original) {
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
void case_68_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140004D68(...) (native_failure?case_68_stop(__VA_ARGS__):record())
#define sub_140001088 case_68_report
#define sub_140001070 case_68_verify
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
#define sub_140001070(x) (delivered=(x), ++attempts, case_68_verify(delivered))
static int case_68(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m80;
        uint32_t var_m78;
        uint32_t var_m74;
        uint8_t gap10[80];
        uint64_t var_m20;
        uint8_t gap68[104];
    } frame0;
    uint64_t call26213;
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
    for (unsigned image_byte17 = 0; image_byte17 < 8; ++image_byte17)
        ((uint8_t*)&ld0)[image_byte17] = ((volatile uint8_t*)(unk_140008000 + 64))[image_byte17];
    { uint64_t atomic_store18 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 88)), &atomic_store18, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 88)), &ld2554, __ATOMIC_RELAXED);
    ld2565 = 0;
    for (unsigned image_byte27 = 0; image_byte27 < 8; ++image_byte27)
        ((uint8_t*)&ld2565)[image_byte27] = ((volatile uint8_t*)(unk_140008000 + 64))[image_byte27];
    sub2586 = (uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld2554;
    if ((uint64_t)(ld2565) == (uint64_t)(sub2586)) {
        return 0;
    } else {
        
        call26213 = sub_140001070(sub2586);
        return 3;
    }
}
#undef unk_140008000
#undef sub_140004D68
#undef sub_140001088
#undef sub_140001070

#define _nd_codeptr_140012000 (*(uint64_t *)(buffer+0x12000))
void case_80_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_14000A768(...) (native_failure?case_80_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_80_report
#define sub_140003DE0 case_80_verify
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
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_80_verify(delivered))
static int case_80(unsigned k,uint64_t original) {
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
    uint64_t call12044581;
    uint64_t ld0;
    uint64_t ld12036578;
    uint64_t ld12037579;
    uint64_t sub12039580;
    uint64_t *cookie = (uint64_t *)(buffer + 0x13480);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 480;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140012000) + 0x1480ULL)))->value;
    { uint64_t atomic_store688 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 488)), &atomic_store688, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 488)), &ld12036578, __ATOMIC_RELAXED);
    ld12037579 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140012000) + 0x1480ULL)))->value;
    sub12039580 = (uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld12036578;
    if (((uint64_t)(ld12037579) == (uint64_t)(sub12039580))) {
        return 0;
    } else {
        
        call12044581 = sub_140003DE0(sub12039580);
        return 3;
    }
}
#undef _nd_codeptr_140012000
#undef sub_14000A768
#undef sub_140003DF8
#undef sub_140003DE0

#define _nd_codeptr_140012000 (*(uint64_t *)(buffer+0x12000))
void case_81_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_14000A768(...) (native_failure?case_81_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_81_report
#define sub_140003DE0 case_81_verify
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
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_81_verify(delivered))
static int case_81(unsigned k,uint64_t original) {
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
void case_96_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140004F08(...) (native_failure?case_96_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_96_report
#define sub_1400011D0 case_96_verify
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
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_96_verify(delivered))
static int case_96(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m1E0;
        uint32_t var_m1DC;
        uint8_t gap8[8];
        uint32_t var_m1D0;
        uint8_t gap14[540];
    } frame0;
    uint64_t call9435588;
    uint64_t ld0;
    uint64_t ld9263575;
    uint64_t ld9264576;
    uint64_t sub9266577;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 384;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    { uint64_t atomic_store693 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 392)), &atomic_store693, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 392)), &ld9263575, __ATOMIC_RELAXED);
    ld9264576 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_14000A000) + 0x40ULL)))->value;
    sub9266577 = (uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld9263575;
    if (((uint64_t)(ld9264576) == (uint64_t)(sub9266577))) {
        return 0;
    } else {
        
        call9435588 = sub_1400011D0(sub9266577);
        return 3;
    }
}
#undef _nd_codeptr_14000A000
#undef sub_140004F08
#undef sub_1400011E8
#undef sub_1400011D0

#define _nd_codeptr_14000A000 (*(uint64_t *)(buffer+0xA000))
void case_97_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140004F08(...) (native_failure?case_97_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_97_report
#define sub_1400011D0 case_97_verify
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
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_97_verify(delivered))
static int case_97(unsigned k,uint64_t original) {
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
void case_108_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140004C68(...) (native_failure?case_108_stop(__VA_ARGS__):record())
#define sub_140001088 case_108_report
#define sub_140001070 case_108_verify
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
#define sub_140001070(x) (delivered=(x), ++attempts, case_108_verify(delivered))
static int case_108(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m80;
        uint32_t var_m78;
        uint32_t var_m74;
        uint8_t gap10[80];
        uint64_t var_m20;
        uint8_t gap68[104];
    } frame0;
    uint64_t call26213;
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
    for (unsigned image_byte17 = 0; image_byte17 < 8; ++image_byte17)
        ((uint8_t*)&ld0)[image_byte17] = ((volatile uint8_t*)(unk_140008000 + 64))[image_byte17];
    { uint64_t atomic_store18 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 88)), &atomic_store18, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 88)), &ld2554, __ATOMIC_RELAXED);
    ld2565 = 0;
    for (unsigned image_byte27 = 0; image_byte27 < 8; ++image_byte27)
        ((uint8_t*)&ld2565)[image_byte27] = ((volatile uint8_t*)(unk_140008000 + 64))[image_byte27];
    sub2586 = (uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld2554;
    if ((uint64_t)(ld2565) == (uint64_t)(sub2586)) {
        return 0;
    } else {
        
        call26213 = sub_140001070(sub2586);
        return 3;
    }
}
#undef unk_140008000
#undef sub_140004C68
#undef sub_140001088
#undef sub_140001070

#define _nd_codeptr_140011000 (*(uint64_t *)(buffer+0x11000))
void case_120_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_14000A598(...) (native_failure?case_120_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_120_report
#define sub_140003DE0 case_120_verify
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
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_120_verify(delivered))
static int case_120(unsigned k,uint64_t original) {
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
    uint64_t call12020579;
    uint64_t ld0;
    uint64_t ld12012576;
    uint64_t ld12013577;
    uint64_t sub12015578;
    uint64_t *cookie = (uint64_t *)(buffer + 0x12480);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 480;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140011000) + 0x1480ULL)))->value;
    { uint64_t atomic_store686 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 488)), &atomic_store686, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 488)), &ld12012576, __ATOMIC_RELAXED);
    ld12013577 = ((const volatile struct __attribute__((packed, may_alias)) { uint64_t value; } *)((void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140011000) + 0x1480ULL)))->value;
    sub12015578 = (uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld12012576;
    if (((uint64_t)(ld12013577) == (uint64_t)(sub12015578))) {
        return 0;
    } else {
        
        call12020579 = sub_140003DE0(sub12015578);
        return 3;
    }
}
#undef _nd_codeptr_140011000
#undef sub_14000A598
#undef sub_140003DF8
#undef sub_140003DE0

#define _nd_codeptr_140011000 (*(uint64_t *)(buffer+0x11000))
void case_121_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_14000A598(...) (native_failure?case_121_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_121_report
#define sub_140003DE0 case_121_verify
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
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_121_verify(delivered))
static int case_121(unsigned k,uint64_t original) {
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

static int (*cases[])(unsigned, uint64_t)={case_8,case_9,case_20,case_32,case_33,case_44,case_56,case_57,case_68,case_80,case_81,case_96,case_97,case_108,case_120,case_121};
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
