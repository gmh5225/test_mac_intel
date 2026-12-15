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
void case_14_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140005088(...) (native_failure?case_14_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_14_report
#define sub_1400011D0 case_14_verify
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
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_14_verify(delivered))
static int case_14(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m1F0;
        uint32_t var_m1EC;
        uint8_t gap8[8];
        uint32_t var_m1E0;
        uint8_t gap14[556];
    } frame0;
    uint64_t call110761239;
    uint64_t ld108581223;
    uint64_t ld108591224;
    uint64_t ld576;
    uint64_t sub108611225;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 384;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld576 = 0;
    for (unsigned image_byte1345 = 0; image_byte1345 < 8; ++image_byte1345)
        ((uint8_t*)&ld576)[image_byte1345] = ((volatile uint8_t*)(unk_140001000 + 36928))[image_byte1345];
    { uint64_t atomic_store1346 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld576); __atomic_store((uint64_t*)(((char*)&frame0 + 392)), &atomic_store1346, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 392)), &ld108581223, __ATOMIC_RELAXED);
    ld108591224 = 0;
    for (unsigned image_byte1350 = 0; image_byte1350 < 8; ++image_byte1350)
        ((uint8_t*)&ld108591224)[image_byte1350] = ((volatile uint8_t*)(unk_140001000 + 36928))[image_byte1350];
    sub108611225 = (uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld108581223;
    if (((uint8_t)(((uint64_t)(ld108591224) != (uint64_t)(sub108611225))) != (uint8_t)(0))) {
        
        call110761239 = sub_1400011D0((uint64_t)(void*)sub108611225);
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
#define _nd_codeptr_14000A000 (*(uint64_t *)(buffer+0xA000))
void case_15_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140005088(...) (native_failure?case_15_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_15_report
#define sub_1400011D0 case_15_verify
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
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_15_verify(delivered))
static int case_15(unsigned k,uint64_t original) {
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
void case_23_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140002570(...) (native_failure?case_23_stop(__VA_ARGS__):record())
#define sub_140001088 case_23_report
#define sub_140001070 case_23_verify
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
#define sub_140001070(x) (delivered=(x), ++attempts, case_23_verify(delivered))
static int case_23(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m80;
        uint32_t var_m78;
        uint32_t var_m74;
        uint8_t gap10[80];
        uint64_t var_m20;
        uint8_t gap68[104];
    } frame0;
    uint64_t call25411;
    uint64_t ld0;
    uint64_t ld2464;
    uint64_t ld2475;
    uint64_t *cookie = (uint64_t *)(buffer + 0x4040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 80;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte15 = 0; image_byte15 < 8; ++image_byte15)
        ((uint8_t*)&ld0)[image_byte15] = ((volatile uint8_t*)(unk_140001000 + 12352))[image_byte15];
    { uint64_t atomic_store16 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 88)), &atomic_store16, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 88)), &ld2464, __ATOMIC_RELAXED);
    ld2475 = 0;
    for (unsigned image_byte23 = 0; image_byte23 < 8; ++image_byte23)
        ((uint8_t*)&ld2475)[image_byte23] = ((volatile uint8_t*)(unk_140001000 + 12352))[image_byte23];
    if ((uint64_t)(ld2475) != (uint64_t)(((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld2464))) {
        
        call25411 = sub_140001070((uint64_t)(void*)((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld2464));
        return 3;
    } else {
        return 0;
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
void case_38_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_1400071F0(...) (native_failure?case_38_stop(__VA_ARGS__):record())
#define sub_140001098 case_38_report
#define sub_140001080 case_38_verify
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
#define sub_140001080(x) (delivered=(x), ++attempts, case_38_verify(delivered))
static int case_38(unsigned k,uint64_t original) {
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
    uint64_t call12539644;
    uint64_t ld12529641;
    uint64_t ld12530642;
    uint64_t ld156;
    uint64_t sub12532643;
    uint64_t *cookie = (uint64_t *)(buffer + 0xE448);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 480;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld156 = 0;
    for (unsigned image_byte751 = 0; image_byte751 < 8; ++image_byte751)
        ((uint8_t*)&ld156)[image_byte751] = ((volatile uint8_t*)(unk_140001000 + 54344))[image_byte751];
    { uint64_t atomic_store752 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld156); __atomic_store((uint64_t*)(((char*)&frame0 + 488)), &atomic_store752, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 488)), &ld12529641, __ATOMIC_RELAXED);
    ld12530642 = 0;
    for (unsigned image_byte1051 = 0; image_byte1051 < 8; ++image_byte1051)
        ((uint8_t*)&ld12530642)[image_byte1051] = ((volatile uint8_t*)(unk_140001000 + 54344))[image_byte1051];
    sub12532643 = (uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld12529641;
    if (((uint8_t)(((uint64_t)(ld12530642) != (uint64_t)(sub12532643))) != (uint8_t)(0))) {
        
        call12539644 = sub_140001080((uint64_t)(void*)sub12532643);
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
#define unk_14000E448 (*(uint64_t *)(buffer+0xE448))
#define unk_14000E450 (*(uint64_t *)(buffer+0xE450))
void case_39_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_1400071F0(...) (native_failure?case_39_stop(__VA_ARGS__):record())
#define sub_140001098 case_39_report
#define sub_140001080 case_39_verify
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
#define sub_140001080(x) (delivered=(x), ++attempts, case_39_verify(delivered))
static int case_39(unsigned k,uint64_t original) {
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
void case_47_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140001D38(...) (native_failure?case_47_stop(__VA_ARGS__):record())
#define sub_140001088 case_47_report
#define sub_140001070 case_47_verify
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
#define sub_140001070(x) (delivered=(x), ++attempts, case_47_verify(delivered))
static int case_47(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m80;
        uint8_t gap8[16];
        uint64_t var_m68;
        uint8_t gap20[64];
        uint64_t var_m20;
        uint8_t gap68[104];
    } frame0;
    uint64_t call18414;
    uint64_t ld0;
    uint64_t ld1772;
    uint64_t ld1783;
    uint64_t *cookie = (uint64_t *)(buffer + 0x3000);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 80;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld0 = 0;
    for (unsigned image_byte18 = 0; image_byte18 < 8; ++image_byte18)
        ((uint8_t*)&ld0)[image_byte18] = ((volatile uint8_t*)(unk_140001000 + 8192))[image_byte18];
    { uint64_t atomic_store19 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld0); __atomic_store((uint64_t*)(((char*)&frame0 + 88)), &atomic_store19, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 88)), &ld1772, __ATOMIC_RELAXED);
    ld1783 = 0;
    for (unsigned image_byte23 = 0; image_byte23 < 8; ++image_byte23)
        ((uint8_t*)&ld1783)[image_byte23] = ((volatile uint8_t*)(unk_140001000 + 8192))[image_byte23];
    if ((uint64_t)(ld1783) != (uint64_t)(((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld1772))) {
        
        call18414 = sub_140001070((uint64_t)(void*)((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld1772));
        return 3;
    } else {
        return 0;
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
void case_62_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140005050(...) (native_failure?case_62_stop(__VA_ARGS__):record())
#define sub_140001088 case_62_report
#define sub_140001070 case_62_verify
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
#define sub_140001070(x) (delivered=(x), ++attempts, case_62_verify(delivered))
static int case_62(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m1E0;
        uint32_t var_m1DC;
        uint8_t gap8[8];
        uint32_t var_m1D0;
        uint8_t gap14[540];
    } frame0;
    uint64_t call108801108;
    uint64_t ld106631092;
    uint64_t ld106641093;
    uint64_t ld448;
    uint64_t sub106661094;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA008);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 384;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld448 = 0;
    for (unsigned image_byte1214 = 0; image_byte1214 < 8; ++image_byte1214)
        ((uint8_t*)&ld448)[image_byte1214] = ((volatile uint8_t*)(unk_140001000 + 36872))[image_byte1214];
    { uint64_t atomic_store1215 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld448); __atomic_store((uint64_t*)(((char*)&frame0 + 392)), &atomic_store1215, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 392)), &ld106631092, __ATOMIC_RELAXED);
    ld106641093 = 0;
    for (unsigned image_byte1221 = 0; image_byte1221 < 8; ++image_byte1221)
        ((uint8_t*)&ld106641093)[image_byte1221] = ((volatile uint8_t*)(unk_140001000 + 36872))[image_byte1221];
    sub106661094 = (uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld106631092;
    if (((uint8_t)(((uint64_t)(ld106641093) != (uint64_t)(sub106661094))) != (uint8_t)(0))) {
        
        call108801108 = sub_140001070((uint64_t)(void*)sub106661094);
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
#define unk_14000A008 (*(uint64_t *)(buffer+0xA008))
#define unk_14000A010 (*(uint64_t *)(buffer+0xA010))
void case_63_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140005050(...) (native_failure?case_63_stop(__VA_ARGS__):record())
#define sub_140001088 case_63_report
#define sub_140001070 case_63_verify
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
#define sub_140001070(x) (delivered=(x), ++attempts, case_63_verify(delivered))
static int case_63(unsigned k,uint64_t original) {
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
void case_71_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140004D68(...) (native_failure?case_71_stop(__VA_ARGS__):record())
#define sub_140001088 case_71_report
#define sub_140001070 case_71_verify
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
#define sub_140001070(x) (delivered=(x), ++attempts, case_71_verify(delivered))
static int case_71(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m80;
        uint32_t var_m78;
        uint32_t var_m74;
        uint8_t gap10[80];
        uint64_t var_m20;
        uint8_t gap68[104];
    } frame0;
    uint64_t call27713;
    uint64_t ld0;
    uint64_t ld2694;
    uint64_t ld2705;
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
    for (unsigned image_byte29 = 0; image_byte29 < 8; ++image_byte29)
        ((uint8_t*)&ld2705)[image_byte29] = ((volatile uint8_t*)(unk_140001000 + 28736))[image_byte29];
    if ((uint64_t)(ld2705) != (uint64_t)(((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld2694))) {
        
        call27713 = sub_140001070((uint64_t)(void*)((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld2694));
        return 3;
    } else {
        return 0;
    }
}
#undef unk_140001000
#undef unk_140008000
#undef sub_140004D68
#undef sub_140001088
#undef sub_140001070

#define unk_140001000 (buffer+0x1000)
#define _nd_codeptr_140012000 (*(uint64_t *)(buffer+0x12000))
void case_86_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_14000A768(...) (native_failure?case_86_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_86_report
#define sub_140003DE0 case_86_verify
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
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_86_verify(delivered))
static int case_86(unsigned k,uint64_t original) {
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
    uint64_t call12554646;
    uint64_t ld12544643;
    uint64_t ld12545644;
    uint64_t ld156;
    uint64_t sub12547645;
    uint64_t *cookie = (uint64_t *)(buffer + 0x13480);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 480;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld156 = 0;
    for (unsigned image_byte753 = 0; image_byte753 < 8; ++image_byte753)
        ((uint8_t*)&ld156)[image_byte753] = ((volatile uint8_t*)(unk_140001000 + 74880))[image_byte753];
    { uint64_t atomic_store754 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld156); __atomic_store((uint64_t*)(((char*)&frame0 + 488)), &atomic_store754, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 488)), &ld12544643, __ATOMIC_RELAXED);
    ld12545644 = 0;
    for (unsigned image_byte1053 = 0; image_byte1053 < 8; ++image_byte1053)
        ((uint8_t*)&ld12545644)[image_byte1053] = ((volatile uint8_t*)(unk_140001000 + 74880))[image_byte1053];
    sub12547645 = (uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld12544643;
    if (((uint8_t)(((uint64_t)(ld12545644) != (uint64_t)(sub12547645))) != (uint8_t)(0))) {
        
        call12554646 = sub_140003DE0((uint64_t)(void*)sub12547645);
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
#define _nd_codeptr_140012000 (*(uint64_t *)(buffer+0x12000))
void case_87_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_14000A768(...) (native_failure?case_87_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_87_report
#define sub_140003DE0 case_87_verify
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
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_87_verify(delivered))
static int case_87(unsigned k,uint64_t original) {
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
void case_102_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140004F08(...) (native_failure?case_102_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_102_report
#define sub_1400011D0 case_102_verify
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
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_102_verify(delivered))
static int case_102(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint32_t var_m1E0;
        uint32_t var_m1DC;
        uint8_t gap8[8];
        uint32_t var_m1D0;
        uint8_t gap14[540];
    } frame0;
    uint64_t call97731184;
    uint64_t ld560;
    uint64_t ld95591168;
    uint64_t ld95601169;
    uint64_t sub95621170;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 384;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld560 = 0;
    for (unsigned image_byte1289 = 0; image_byte1289 < 8; ++image_byte1289)
        ((uint8_t*)&ld560)[image_byte1289] = ((volatile uint8_t*)(unk_140001000 + 36928))[image_byte1289];
    { uint64_t atomic_store1290 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld560); __atomic_store((uint64_t*)(((char*)&frame0 + 392)), &atomic_store1290, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 392)), &ld95591168, __ATOMIC_RELAXED);
    ld95601169 = 0;
    for (unsigned image_byte1294 = 0; image_byte1294 < 8; ++image_byte1294)
        ((uint8_t*)&ld95601169)[image_byte1294] = ((volatile uint8_t*)(unk_140001000 + 36928))[image_byte1294];
    sub95621170 = (uint64_t)(uintptr_t)(((char*)&frame0 + 384)) - ld95591168;
    if (((uint8_t)(((uint64_t)(ld95601169) != (uint64_t)(sub95621170))) != (uint8_t)(0))) {
        
        call97731184 = sub_1400011D0((uint64_t)(void*)sub95621170);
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
#define _nd_codeptr_14000A000 (*(uint64_t *)(buffer+0xA000))
void case_103_stop() {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140004F08(...) (native_failure?case_103_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_103_report
#define sub_1400011D0 case_103_verify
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
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_103_verify(delivered))
static int case_103(unsigned k,uint64_t original) {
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
void case_111_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_140004C68(...) (native_failure?case_111_stop(__VA_ARGS__):record())
#define sub_140001088 case_111_report
#define sub_140001070 case_111_verify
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
#define sub_140001070(x) (delivered=(x), ++attempts, case_111_verify(delivered))
static int case_111(unsigned k,uint64_t original) {
    _Alignas(16) struct {
        uint64_t var_m80;
        uint32_t var_m78;
        uint32_t var_m74;
        uint8_t gap10[80];
        uint64_t var_m20;
        uint8_t gap68[104];
    } frame0;
    uint64_t call27713;
    uint64_t ld0;
    uint64_t ld2694;
    uint64_t ld2705;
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
    for (unsigned image_byte29 = 0; image_byte29 < 8; ++image_byte29)
        ((uint8_t*)&ld2705)[image_byte29] = ((volatile uint8_t*)(unk_140001000 + 28736))[image_byte29];
    if ((uint64_t)(ld2705) != (uint64_t)(((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld2694))) {
        
        call27713 = sub_140001070((uint64_t)(void*)((uint64_t)(uintptr_t)(((char*)&frame0 + 80)) - ld2694));
        return 3;
    } else {
        return 0;
    }
}
#undef unk_140001000
#undef unk_140008000
#undef sub_140004C68
#undef sub_140001088
#undef sub_140001070

#define unk_140001000 (buffer+0x1000)
#define _nd_codeptr_140011000 (*(uint64_t *)(buffer+0x11000))
void case_126_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_14000A598(...) (native_failure?case_126_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_126_report
#define sub_140003DE0 case_126_verify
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
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_126_verify(delivered))
static int case_126(unsigned k,uint64_t original) {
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
    uint64_t call12530645;
    uint64_t ld12520642;
    uint64_t ld12521643;
    uint64_t ld156;
    uint64_t sub12523644;
    uint64_t *cookie = (uint64_t *)(buffer + 0x12480);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&frame0 + 480;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    ld156 = 0;
    for (unsigned image_byte752 = 0; image_byte752 < 8; ++image_byte752)
        ((uint8_t*)&ld156)[image_byte752] = ((volatile uint8_t*)(unk_140001000 + 70784))[image_byte752];
    { uint64_t atomic_store753 = ((uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld156); __atomic_store((uint64_t*)(((char*)&frame0 + 488)), &atomic_store753, __ATOMIC_RELAXED); }
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    __atomic_load((uint64_t*)(((char*)&frame0 + 488)), &ld12520642, __ATOMIC_RELAXED);
    ld12521643 = 0;
    for (unsigned image_byte1052 = 0; image_byte1052 < 8; ++image_byte1052)
        ((uint8_t*)&ld12521643)[image_byte1052] = ((volatile uint8_t*)(unk_140001000 + 70784))[image_byte1052];
    sub12523644 = (uint64_t)(uintptr_t)(((char*)&frame0 + 480)) - ld12520642;
    if (((uint8_t)(((uint64_t)(ld12521643) != (uint64_t)(sub12523644))) != (uint8_t)(0))) {
        
        call12530645 = sub_140003DE0((uint64_t)(void*)sub12523644);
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

#define unk_140001000 (buffer+0x1000)
#define _nd_codeptr_140011000 (*(uint64_t *)(buffer+0x11000))
void case_127_stop(uint64_t arg0) {
    __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory");
    __builtin_unreachable();
}
#define sub_14000A598(...) (native_failure?case_127_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_127_report
#define sub_140003DE0 case_127_verify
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
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_127_verify(delivered))
static int case_127(unsigned k,uint64_t original) {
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

static int (*cases[])(unsigned, uint64_t)={case_14,case_15,case_23,case_38,case_39,case_47,case_62,case_63,case_71,case_86,case_87,case_102,case_103,case_111,case_126,case_127};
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
