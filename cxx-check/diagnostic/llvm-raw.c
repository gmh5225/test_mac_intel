// Extracted from the public MIT-licensed NeverSight/testbins ABI probes.
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <locale.h>
#if defined(_MSC_VER) && !defined(__clang__)
#define __builtin_memcpy memcpy
#endif
static unsigned fault;
static int chosen(int original, int pos) {
    if (fault != pos && fault != 5) return original;
    switch(pos) {
        case 1:return -117;
        case 2:return 2000003;
        case 3:return -2147483647-1;
        default:return 2147483647;
    }
}
_Alignas(16) unsigned char p144_image[65536];
#define unk_400000 p144_image
#define sub_4015A0 p144_sub_4015A0
#define sub_401570 p144_sub_401570
#define sub_401560 p144_sub_401560
#define sub_4014D0 p144_sub_4014D0
uint32_t p144_real_sub_4011B0(uint32_t arg0);
uint32_t p144_real_sub_401340();
uint32_t p144_real_sub_4013F0(uint32_t arg0);
#define sub_4011B0 p144_sub_4011B0
static uint32_t sub_4011B0(uint32_t arg0) {
    int value = (int)p144_real_sub_4011B0(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(unk_400000 + 20656) = (uint32_t)chosen(11,2);
    return (uint32_t)chosen(value, 1);
}
#define sub_401340 p144_sub_401340
static uint32_t sub_401340(void) {
    int value = (int)p144_real_sub_401340();
    return (uint32_t)chosen(value, 3);
}
#define sub_4013F0 p144_sub_4013F0
static uint32_t sub_4013F0(uint32_t arg0) {
    int value = (int)p144_real_sub_4013F0(arg0);
    return (uint32_t)chosen(value, 4);
}
uint32_t sub_401560() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x50A8U);
}
uint32_t sub_401570(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld447;
    uint64_t ld530;
    uint32_t ld581;
    uint32_t ld632;
    uint32_t ld683;
    uint32_t ld734;
    uint32_t call818;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[100];
    } frame0;

    frame0.var_m8 = arg3;
    frame0.var_mC = arg2;
    frame0.var_m10 = arg1;
    frame0.var_m14 = arg0;
    *(uint32_t *)((char*)&frame0 + 8) = 0x401588;
    call5 = sub_401560();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 8) = ld6;
    ld447 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 4) = ld447;
    ld530 = *(uint64_t *)((char*)&frame0 + 4);
    ld581 = frame0.var_m14;
    ld632 = frame0.var_m10;
    ld683 = frame0.var_mC;
    ld734 = frame0.var_m8;
    call818 = __stdio_common_vfprintf(ld530, (FILE *)(uintptr_t)((uint32_t)(void*)ld581), (const char *)(uintptr_t)((uint32_t)(void*)ld632), (_locale_t)(uintptr_t)((uint32_t)(void*)ld683), (char *)(uintptr_t)((uint32_t)(void*)ld734));
    return call818;
}
uint32_t sub_4015A0(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, ...) {
    uint32_t ld0;
    uint32_t call1;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        uint32_t var_C;
        uint32_t var_10;
        uint32_t var_14;
        uint32_t var_18;
        uint8_t gap3C[68];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_14 = arg4;
    frame0.var_18 = arg5;
    frame0.var_m8 = (uint32_t)(uintptr_t)(&frame0.var_C);
    ld0 = frame0.var_m8;
    frame0.var_m10 = ld0;
    frame0.var_m14 = 0;
    frame0.var_m18 = arg1;
    frame0.var_m1C = arg0;
    call1 = sub_401570((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(void*)ld0);
    frame0.var_mC = call1;
    frame0.var_m8 = 0;
    return frame0.var_mC;
}
uint32_t sub_4014D0() {
    uint32_t call6;
    uint32_t ld0;
    uint32_t call847;
    uint32_t call998;
    uint32_t ld1475;
    uint32_t ld1564;
    uint32_t ld1673;
    uint32_t ld1772;
    uint32_t call1891;
    uint32_t sub1959;
    uint32_t call21210;
    uint32_t call22511;
    uint32_t EAX_10_012;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m2C;
        uint32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap2C[84];
    } frame0;

    frame0.var_m18 = 7;
    frame0.var_m1C = 0x4014DD;
    call6 = sub_4011B0(7);
    frame0.var_m14 = call6;
    ld0 = 0;
    for (unsigned image_byte13 = 0; image_byte13 < 4; ++image_byte13)
        ((uint8_t*)&ld0)[image_byte13] = ((volatile uint8_t*)(unk_400000 + 20656))[image_byte13];
    frame0.var_m10 = ld0;
    frame0.var_m18 = 0x4014F0;
    call847 = sub_401340();
    frame0.var_mC = call847;
    frame0.var_m18 = 0xD;
    frame0.var_m1C = 0x4014FA;
    call998 = sub_4013F0(0xD);
    frame0.var_m8 = call998;
    if ((unsigned)frame0.var_m14 != 0x2A) {
        goto L_bb_4;
    }
    if ((unsigned)frame0.var_m10 != 0xB) {
        goto L_bb_4;
    }
    if ((unsigned)frame0.var_mC == 0x2A && (unsigned)frame0.var_m8 == 0x2A) {
        frame0.var_m18 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3164U);
        frame0.var_m1C = 0x401553;
        call22511 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3164U)) /* "C++ EH probe passed" */);
        EAX_10_012 = 0;
        goto L_bb_6;
    }
L_bb_4:
    ld1475 = frame0.var_m8;
    frame0.var_m18 = ld1475;
    ld1564 = frame0.var_mC;
    frame0.var_m1C = ld1564;
    ld1673 = frame0.var_m10;
    frame0.var_m20 = ld1673;
    ld1772 = frame0.var_m14;
    frame0.var_m24 = ld1772;
    frame0.var_m28 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3120U);
    frame0.var_m2C = 2;
    call1891 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    sub1959 = (uint32_t)(uintptr_t)(&frame0.var_m28) - 4;
    frame0.var_m2C = call1891;
    call21210 = sub_4015A0((uint32_t)(void*)call1891, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3120U), (uint32_t)(void*)ld1772, (uint32_t)(void*)ld1673, (uint32_t)(void*)ld1564, (uint32_t)(void*)ld1475);
    EAX_10_012 = 1;
L_bb_6:
    return EAX_10_012;
}
#undef unk_400000
#undef sub_4014D0
#undef sub_4011B0
#undef sub_401340
#undef sub_4013F0
#undef sub_4015A0
#undef sub_401570
#undef sub_401560
_Alignas(16) unsigned char p145_image[65536];
#define unk_400000 p145_image
#define sub_4012C0 p145_sub_4012C0
#define sub_401290 p145_sub_401290
#define sub_401280 p145_sub_401280
#define sub_401210 p145_sub_401210
#define sub_401040 p145_sub_401040
static uint32_t sub_401040(uint32_t arg0) {
    int value = (int)42;
    return (uint32_t)chosen(value, 1);
}
#define sub_4010F0 p145_sub_4010F0
static uint32_t sub_4010F0(uint32_t arg0) {
    int value = (int)34;
    return (uint32_t)chosen(value, 2);
}
uint32_t sub_401280() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x43C8U);
}
uint32_t sub_401290(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld447;
    uint64_t ld530;
    uint32_t ld581;
    uint32_t ld632;
    uint32_t ld683;
    uint32_t ld734;
    uint32_t call818;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[100];
    } frame0;

    frame0.var_m8 = arg3;
    frame0.var_mC = arg2;
    frame0.var_m10 = arg1;
    frame0.var_m14 = arg0;
    *(uint32_t *)((char*)&frame0 + 8) = 0x4012A8;
    call5 = sub_401280();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 8) = ld6;
    ld447 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 4) = ld447;
    ld530 = *(uint64_t *)((char*)&frame0 + 4);
    ld581 = frame0.var_m14;
    ld632 = frame0.var_m10;
    ld683 = frame0.var_mC;
    ld734 = frame0.var_m8;
    call818 = __stdio_common_vfprintf(ld530, (FILE *)(uintptr_t)((uint32_t)(void*)ld581), (const char *)(uintptr_t)((uint32_t)(void*)ld632), (_locale_t)(uintptr_t)((uint32_t)(void*)ld683), (char *)(uintptr_t)((uint32_t)(void*)ld734));
    return call818;
}
uint32_t sub_4012C0(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, ...) {
    uint32_t ld0;
    uint32_t call1;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        uint32_t var_C;
        uint32_t var_10;
        uint8_t gap34[76];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_m8 = (uint32_t)(uintptr_t)(&frame0.var_C);
    ld0 = frame0.var_m8;
    frame0.var_m10 = ld0;
    frame0.var_m14 = 0;
    frame0.var_m18 = arg1;
    frame0.var_m1C = arg0;
    call1 = sub_401290((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(void*)ld0);
    frame0.var_mC = call1;
    frame0.var_m8 = 0;
    return frame0.var_mC;
}
uint32_t sub_401210() {
    uint32_t call3;
    uint32_t call564;
    uint32_t ld862;
    uint32_t ld951;
    uint32_t call1070;
    uint32_t call1235;
    uint32_t call1356;
    uint32_t EAX_8_07;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[84];
    } frame0;

    frame0.var_m10 = 7;
    frame0.var_m14 = 0x40121D;
    call3 = sub_401040(7);
    frame0.var_mC = call3;
    frame0.var_m10 = 9;
    frame0.var_m14 = 0x40122A;
    call564 = sub_4010F0(9);
    frame0.var_m8 = call564;
    if ((unsigned)frame0.var_mC == 0x2A && (unsigned)frame0.var_m8 == 0x22) {
        frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4028U);
        frame0.var_m14 = 0x40126F;
        call1356 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4028U)) /* "SEH probe passed" */);
        EAX_8_07 = 0;
        goto L_bb_4;
    }
    ld862 = frame0.var_m8;
    frame0.var_m10 = ld862;
    ld951 = frame0.var_mC;
    frame0.var_m14 = ld951;
    frame0.var_m18 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4000U);
    frame0.var_m1C = 2;
    call1070 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    frame0.var_m1C = call1070;
    call1235 = sub_4012C0((uint32_t)(void*)call1070, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4000U), (uint32_t)(void*)ld951, (uint32_t)(void*)ld862);
    EAX_8_07 = 1;
L_bb_4:
    return EAX_8_07;
}
#undef unk_400000
#undef sub_401210
#undef sub_401040
#undef sub_4010F0
#undef sub_4012C0
#undef sub_401290
#undef sub_401280
_Alignas(16) unsigned char p150_image[65536];
#define unk_400000 p150_image
#define sub_4013A0 p150_sub_4013A0
#define sub_401370 p150_sub_401370
#define sub_401360 p150_sub_401360
#define sub_4013C0 p150_sub_4013C0
uint32_t p150_real_sub_401190(uint32_t arg0);
uint32_t p150_real_sub_4012E0();
uint32_t p150_real_sub_4010D0(uint32_t arg0);
#define sub_401190 p150_sub_401190
static uint32_t sub_401190(uint32_t arg0) {
    int value = (int)p150_real_sub_401190(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(unk_400000 + 16560) = (uint32_t)chosen(11,2);
    return (uint32_t)chosen(value, 1);
}
#define sub_4012E0 p150_sub_4012E0
static uint32_t sub_4012E0(void) {
    int value = (int)p150_real_sub_4012E0();
    return (uint32_t)chosen(value, 3);
}
#define sub_4010D0 p150_sub_4010D0
static uint32_t sub_4010D0(uint32_t arg0) {
    int value = (int)p150_real_sub_4010D0(arg0);
    return (uint32_t)chosen(value, 4);
}
uint32_t sub_401360() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x40A8U);
}
uint32_t sub_401370(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld357;
    uint64_t ld430;
    uint32_t ld481;
    uint32_t ld532;
    uint32_t ld583;
    uint32_t ld634;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap20[96];
    } frame0;

    frame0.var_m4 = arg3;
    frame0.var_m8 = arg2;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    *(uint32_t *)((char*)&frame0 + 12) = 0x401385;
    call5 = sub_401360();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 12) = ld6;
    ld357 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 8) = ld357;
    ld430 = *(uint64_t *)((char*)&frame0 + 8);
    ld481 = frame0.var_m10;
    ld532 = frame0.var_mC;
    ld583 = frame0.var_m8;
    ld634 = frame0.var_m4;
    return __stdio_common_vfprintf(ld430, (FILE *)(uintptr_t)((uint32_t)(void*)ld481), (const char *)(uintptr_t)((uint32_t)(void*)ld532), (_locale_t)(uintptr_t)((uint32_t)(void*)ld583), (char *)(uintptr_t)((uint32_t)(void*)ld634));
}
uint32_t sub_4013A0(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, ...) {
    _Alignas(16) struct {
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        uint32_t var_C;
        uint32_t var_10;
        uint32_t var_14;
        uint32_t var_18;
        uint8_t gap2C[68];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_14 = arg4;
    frame0.var_18 = arg5;
    frame0.var_m4 = (uint32_t)(uintptr_t)(&frame0.var_C);
    frame0.var_m8 = 0;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    return sub_401370((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(uintptr_t)(&frame0.var_C));
}
uint32_t sub_4013C0() {
    uint32_t call2;
    uint32_t ld0;
    uint32_t call623;
    uint32_t call704;
    uint32_t call895;
    uint32_t call1351;
    uint32_t sub1396;
    uint32_t call1567;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint8_t gap24[92];
    } frame0;

    frame0.var_m10 = 7;
    frame0.var_m14 = 0x4013CA;
    call2 = sub_401190(7);
    ld0 = 0;
    for (unsigned image_byte8 = 0; image_byte8 < 4; ++image_byte8)
        ((uint8_t*)&ld0)[image_byte8] = ((volatile uint8_t*)(unk_400000 + 16560))[image_byte8];
    frame0.var_m14 = 0x4013D7;
    call623 = sub_4012E0();
    frame0.var_m14 = 0xD;
    frame0.var_m18 = 0x4013E0;
    call704 = sub_4010D0(0xD);
    if ((unsigned)call2 == 0x2A) {
        if ((unsigned)ld0 == 0xB) {
            if ((unsigned)call623 == (unsigned)call2) {
                if ((unsigned)call704 == (unsigned)call2) {
                    frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x315CU);
                    frame0.var_m14 = 0x401400;
                    call895 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x315CU)) /* "C++ EH probe passed" */);
                    return 0;
                }
            }
        }
    }
    frame0.var_m10 = call704;
    frame0.var_m14 = call623;
    frame0.var_m18 = ld0;
    frame0.var_m1C = call2;
    frame0.var_m20 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3118U);
    frame0.var_m24 = 2;
    call1351 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    sub1396 = (uint32_t)(uintptr_t)(&frame0.var_m20) - 4;
    frame0.var_m24 = call1351;
    call1567 = sub_4013A0((uint32_t)(void*)call1351, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3118U), (uint32_t)(void*)call2, (uint32_t)((void*)(ld0)), (uint32_t)(void*)call623, (uint32_t)(void*)call704);
    return 1;
}
#undef unk_400000
#undef sub_4013C0
#undef sub_401190
#undef sub_4012E0
#undef sub_4010D0
#undef sub_4013A0
#undef sub_401370
#undef sub_401360
_Alignas(16) unsigned char p151_image[65536];
#define unk_400000 p151_image
#define sub_401040 p151_sub_401040
#define sub_401010 p151_sub_401010
#define sub_401000 p151_sub_401000
#define sub_401060 p151_sub_401060
#define sub_4011E0 p151_sub_4011E0
static uint32_t sub_4011E0(uint32_t arg0) {
    int value = (int)42;
    return (uint32_t)chosen(value, 1);
}
#define sub_4010E0 p151_sub_4010E0
static uint32_t sub_4010E0(uint32_t arg0) {
    int value = (int)34;
    return (uint32_t)chosen(value, 2);
}
uint32_t sub_401000() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3380U);
}
uint32_t sub_401010(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld357;
    uint64_t ld430;
    uint32_t ld481;
    uint32_t ld532;
    uint32_t ld583;
    uint32_t ld634;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap20[96];
    } frame0;

    frame0.var_m4 = arg3;
    frame0.var_m8 = arg2;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    *(uint32_t *)((char*)&frame0 + 12) = 0x401025;
    call5 = sub_401000();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 12) = ld6;
    ld357 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 8) = ld357;
    ld430 = *(uint64_t *)((char*)&frame0 + 8);
    ld481 = frame0.var_m10;
    ld532 = frame0.var_mC;
    ld583 = frame0.var_m8;
    ld634 = frame0.var_m4;
    return __stdio_common_vfprintf(ld430, (FILE *)(uintptr_t)((uint32_t)(void*)ld481), (const char *)(uintptr_t)((uint32_t)(void*)ld532), (_locale_t)(uintptr_t)((uint32_t)(void*)ld583), (char *)(uintptr_t)((uint32_t)(void*)ld634));
}
uint32_t sub_401040(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, ...) {
    _Alignas(16) struct {
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        uint32_t var_C;
        uint32_t var_10;
        uint8_t gap24[76];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_m4 = (uint32_t)(uintptr_t)(&frame0.var_C);
    frame0.var_m8 = 0;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    return sub_401010((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(uintptr_t)(&frame0.var_C));
}
uint32_t sub_401060() {
    uint32_t call1;
    uint32_t call372;
    uint32_t call483;
    uint32_t call730;
    uint32_t call884;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[84];
    } frame0;

    frame0.var_m8 = 7;
    frame0.var_mC = 0x401068;
    call1 = sub_4011E0(7);
    frame0.var_mC = 9;
    call372 = sub_4010E0(9);
    if ((unsigned)call1 == 0x2A) {
        if ((unsigned)call372 == 0x22) {
            frame0.var_m8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x212CU);
            frame0.var_mC = 0x401089;
            call483 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x212CU)) /* "SEH probe passed" */);
            return 0;
        }
    }
    frame0.var_m8 = call372;
    frame0.var_mC = call1;
    frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x2104U);
    frame0.var_m14 = 2;
    call730 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    frame0.var_m14 = call730;
    call884 = sub_401040((uint32_t)(void*)call730, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x2104U), (uint32_t)(void*)call1, (uint32_t)(void*)call372);
    return 1;
}
#undef unk_400000
#undef sub_401060
#undef sub_4011E0
#undef sub_4010E0
#undef sub_401040
#undef sub_401010
#undef sub_401000
_Alignas(16) unsigned char p156_image[65536];
#define unk_400000 p156_image
#define sub_401570 p156_sub_401570
#define sub_401540 p156_sub_401540
#define sub_401530 p156_sub_401530
#define sub_4014A0 p156_sub_4014A0
uint32_t p156_real_sub_4011B0(uint32_t arg0);
uint32_t p156_real_sub_401330();
uint32_t p156_real_sub_4013E0(uint32_t arg0);
#define sub_4011B0 p156_sub_4011B0
static uint32_t sub_4011B0(uint32_t arg0) {
    int value = (int)p156_real_sub_4011B0(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(unk_400000 + 20664) = (uint32_t)chosen(11,2);
    return (uint32_t)chosen(value, 1);
}
#define sub_401330 p156_sub_401330
static uint32_t sub_401330(void) {
    int value = (int)p156_real_sub_401330();
    return (uint32_t)chosen(value, 3);
}
#define sub_4013E0 p156_sub_4013E0
static uint32_t sub_4013E0(uint32_t arg0) {
    int value = (int)p156_real_sub_4013E0(arg0);
    return (uint32_t)chosen(value, 4);
}
uint32_t sub_401530() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x50B0U);
}
uint32_t sub_401540(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld447;
    uint64_t ld530;
    uint32_t ld581;
    uint32_t ld632;
    uint32_t ld683;
    uint32_t ld734;
    uint32_t call818;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[100];
    } frame0;

    frame0.var_m8 = arg3;
    frame0.var_mC = arg2;
    frame0.var_m10 = arg1;
    frame0.var_m14 = arg0;
    *(uint32_t *)((char*)&frame0 + 8) = 0x401558;
    call5 = sub_401530();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 8) = ld6;
    ld447 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 4) = ld447;
    ld530 = *(uint64_t *)((char*)&frame0 + 4);
    ld581 = frame0.var_m14;
    ld632 = frame0.var_m10;
    ld683 = frame0.var_mC;
    ld734 = frame0.var_m8;
    call818 = __stdio_common_vfprintf(ld530, (FILE *)(uintptr_t)((uint32_t)(void*)ld581), (const char *)(uintptr_t)((uint32_t)(void*)ld632), (_locale_t)(uintptr_t)((uint32_t)(void*)ld683), (char *)(uintptr_t)((uint32_t)(void*)ld734));
    return call818;
}
uint32_t sub_401570(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, ...) {
    uint32_t ld0;
    uint32_t call1;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        uint32_t var_C;
        uint32_t var_10;
        uint32_t var_14;
        uint32_t var_18;
        uint8_t gap3C[68];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_14 = arg4;
    frame0.var_18 = arg5;
    frame0.var_m8 = (uint32_t)(uintptr_t)(&frame0.var_C);
    ld0 = frame0.var_m8;
    frame0.var_m10 = ld0;
    frame0.var_m14 = 0;
    frame0.var_m18 = arg1;
    frame0.var_m1C = arg0;
    call1 = sub_401540((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(void*)ld0);
    frame0.var_mC = call1;
    frame0.var_m8 = 0;
    return frame0.var_mC;
}
uint32_t sub_4014A0() {
    uint32_t call6;
    uint32_t ld0;
    uint32_t call847;
    uint32_t call998;
    uint32_t ld1475;
    uint32_t ld1564;
    uint32_t ld1673;
    uint32_t ld1772;
    uint32_t call1891;
    uint32_t sub1959;
    uint32_t call21210;
    uint32_t call22511;
    uint32_t EAX_10_012;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m2C;
        uint32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap2C[84];
    } frame0;

    frame0.var_m18 = 7;
    frame0.var_m1C = 0x4014AD;
    call6 = sub_4011B0(7);
    frame0.var_m14 = call6;
    ld0 = 0;
    for (unsigned image_byte13 = 0; image_byte13 < 4; ++image_byte13)
        ((uint8_t*)&ld0)[image_byte13] = ((volatile uint8_t*)(unk_400000 + 20664))[image_byte13];
    frame0.var_m10 = ld0;
    frame0.var_m18 = 0x4014C0;
    call847 = sub_401330();
    frame0.var_mC = call847;
    frame0.var_m18 = 0xD;
    frame0.var_m1C = 0x4014CA;
    call998 = sub_4013E0(0xD);
    frame0.var_m8 = call998;
    if ((unsigned)frame0.var_m14 != 0x2A) {
        goto L_bb_4;
    }
    if ((unsigned)frame0.var_m10 != 0xB) {
        goto L_bb_4;
    }
    if ((unsigned)frame0.var_mC == 0x2A && (unsigned)frame0.var_m8 == 0x2A) {
        frame0.var_m18 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3164U);
        frame0.var_m1C = 0x401523;
        call22511 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3164U)) /* "C++ EH probe passed" */);
        EAX_10_012 = 0;
        goto L_bb_6;
    }
L_bb_4:
    ld1475 = frame0.var_m8;
    frame0.var_m18 = ld1475;
    ld1564 = frame0.var_mC;
    frame0.var_m1C = ld1564;
    ld1673 = frame0.var_m10;
    frame0.var_m20 = ld1673;
    ld1772 = frame0.var_m14;
    frame0.var_m24 = ld1772;
    frame0.var_m28 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3120U);
    frame0.var_m2C = 2;
    call1891 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    sub1959 = (uint32_t)(uintptr_t)(&frame0.var_m28) - 4;
    frame0.var_m2C = call1891;
    call21210 = sub_401570((uint32_t)(void*)call1891, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3120U), (uint32_t)(void*)ld1772, (uint32_t)(void*)ld1673, (uint32_t)(void*)ld1564, (uint32_t)(void*)ld1475);
    EAX_10_012 = 1;
L_bb_6:
    return EAX_10_012;
}
#undef unk_400000
#undef sub_4014A0
#undef sub_4011B0
#undef sub_401330
#undef sub_4013E0
#undef sub_401570
#undef sub_401540
#undef sub_401530
_Alignas(16) unsigned char p157_image[65536];
#define unk_400000 p157_image
#define sub_401290 p157_sub_401290
#define sub_401260 p157_sub_401260
#define sub_401250 p157_sub_401250
#define sub_4011E0 p157_sub_4011E0
#define sub_401040 p157_sub_401040
static uint32_t sub_401040(uint32_t arg0) {
    int value = (int)42;
    return (uint32_t)chosen(value, 1);
}
#define sub_4010E0 p157_sub_4010E0
static uint32_t sub_4010E0(uint32_t arg0) {
    int value = (int)34;
    return (uint32_t)chosen(value, 2);
}
uint32_t sub_401250() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x43D0U);
}
uint32_t sub_401260(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld447;
    uint64_t ld530;
    uint32_t ld581;
    uint32_t ld632;
    uint32_t ld683;
    uint32_t ld734;
    uint32_t call818;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[100];
    } frame0;

    frame0.var_m8 = arg3;
    frame0.var_mC = arg2;
    frame0.var_m10 = arg1;
    frame0.var_m14 = arg0;
    *(uint32_t *)((char*)&frame0 + 8) = 0x401278;
    call5 = sub_401250();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 8) = ld6;
    ld447 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 4) = ld447;
    ld530 = *(uint64_t *)((char*)&frame0 + 4);
    ld581 = frame0.var_m14;
    ld632 = frame0.var_m10;
    ld683 = frame0.var_mC;
    ld734 = frame0.var_m8;
    call818 = __stdio_common_vfprintf(ld530, (FILE *)(uintptr_t)((uint32_t)(void*)ld581), (const char *)(uintptr_t)((uint32_t)(void*)ld632), (_locale_t)(uintptr_t)((uint32_t)(void*)ld683), (char *)(uintptr_t)((uint32_t)(void*)ld734));
    return call818;
}
uint32_t sub_401290(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, ...) {
    uint32_t ld0;
    uint32_t call1;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        uint32_t var_C;
        uint32_t var_10;
        uint8_t gap34[76];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_m8 = (uint32_t)(uintptr_t)(&frame0.var_C);
    ld0 = frame0.var_m8;
    frame0.var_m10 = ld0;
    frame0.var_m14 = 0;
    frame0.var_m18 = arg1;
    frame0.var_m1C = arg0;
    call1 = sub_401260((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(void*)ld0);
    frame0.var_mC = call1;
    frame0.var_m8 = 0;
    return frame0.var_mC;
}
uint32_t sub_4011E0() {
    uint32_t call3;
    uint32_t call564;
    uint32_t ld862;
    uint32_t ld951;
    uint32_t call1070;
    uint32_t call1235;
    uint32_t call1356;
    uint32_t EAX_8_07;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[84];
    } frame0;

    frame0.var_m10 = 7;
    frame0.var_m14 = 0x4011ED;
    call3 = sub_401040(7);
    frame0.var_mC = call3;
    frame0.var_m10 = 9;
    frame0.var_m14 = 0x4011FA;
    call564 = sub_4010E0(9);
    frame0.var_m8 = call564;
    if ((unsigned)frame0.var_mC == 0x2A && (unsigned)frame0.var_m8 == 0x22) {
        frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4028U);
        frame0.var_m14 = 0x40123F;
        call1356 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4028U)) /* "SEH probe passed" */);
        EAX_8_07 = 0;
        goto L_bb_4;
    }
    ld862 = frame0.var_m8;
    frame0.var_m10 = ld862;
    ld951 = frame0.var_mC;
    frame0.var_m14 = ld951;
    frame0.var_m18 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4000U);
    frame0.var_m1C = 2;
    call1070 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    frame0.var_m1C = call1070;
    call1235 = sub_401290((uint32_t)(void*)call1070, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4000U), (uint32_t)(void*)ld951, (uint32_t)(void*)ld862);
    EAX_8_07 = 1;
L_bb_4:
    return EAX_8_07;
}
#undef unk_400000
#undef sub_4011E0
#undef sub_401040
#undef sub_4010E0
#undef sub_401290
#undef sub_401260
#undef sub_401250
_Alignas(16) unsigned char p162_image[65536];
#define unk_400000 p162_image
#define sub_401370 p162_sub_401370
#define sub_401340 p162_sub_401340
#define sub_401330 p162_sub_401330
#define sub_401390 p162_sub_401390
uint32_t p162_real_sub_401170(uint32_t arg0);
uint32_t p162_real_sub_4012B0();
uint32_t p162_real_sub_4010D0(uint32_t arg0);
#define sub_401170 p162_sub_401170
static uint32_t sub_401170(uint32_t arg0) {
    int value = (int)p162_real_sub_401170(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(unk_400000 + 16568) = (uint32_t)chosen(11,2);
    return (uint32_t)chosen(value, 1);
}
#define sub_4012B0 p162_sub_4012B0
static uint32_t sub_4012B0(void) {
    int value = (int)p162_real_sub_4012B0();
    return (uint32_t)chosen(value, 3);
}
#define sub_4010D0 p162_sub_4010D0
static uint32_t sub_4010D0(uint32_t arg0) {
    int value = (int)p162_real_sub_4010D0(arg0);
    return (uint32_t)chosen(value, 4);
}
uint32_t sub_401330() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x40B0U);
}
uint32_t sub_401340(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld357;
    uint64_t ld430;
    uint32_t ld481;
    uint32_t ld532;
    uint32_t ld583;
    uint32_t ld634;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap20[96];
    } frame0;

    frame0.var_m4 = arg3;
    frame0.var_m8 = arg2;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    *(uint32_t *)((char*)&frame0 + 12) = 0x401355;
    call5 = sub_401330();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 12) = ld6;
    ld357 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 8) = ld357;
    ld430 = *(uint64_t *)((char*)&frame0 + 8);
    ld481 = frame0.var_m10;
    ld532 = frame0.var_mC;
    ld583 = frame0.var_m8;
    ld634 = frame0.var_m4;
    return __stdio_common_vfprintf(ld430, (FILE *)(uintptr_t)((uint32_t)(void*)ld481), (const char *)(uintptr_t)((uint32_t)(void*)ld532), (_locale_t)(uintptr_t)((uint32_t)(void*)ld583), (char *)(uintptr_t)((uint32_t)(void*)ld634));
}
uint32_t sub_401370(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, ...) {
    _Alignas(16) struct {
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        uint32_t var_C;
        uint32_t var_10;
        uint32_t var_14;
        uint32_t var_18;
        uint8_t gap2C[68];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_14 = arg4;
    frame0.var_18 = arg5;
    frame0.var_m4 = (uint32_t)(uintptr_t)(&frame0.var_C);
    frame0.var_m8 = 0;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    return sub_401340((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(uintptr_t)(&frame0.var_C));
}
uint32_t sub_401390() {
    uint32_t call2;
    uint32_t ld0;
    uint32_t call623;
    uint32_t call704;
    uint32_t call895;
    uint32_t call1351;
    uint32_t sub1396;
    uint32_t call1567;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint8_t gap24[92];
    } frame0;

    frame0.var_m10 = 7;
    frame0.var_m14 = 0x40139A;
    call2 = sub_401170(7);
    ld0 = 0;
    for (unsigned image_byte8 = 0; image_byte8 < 4; ++image_byte8)
        ((uint8_t*)&ld0)[image_byte8] = ((volatile uint8_t*)(unk_400000 + 16568))[image_byte8];
    frame0.var_m14 = 0x4013A7;
    call623 = sub_4012B0();
    frame0.var_m14 = 0xD;
    frame0.var_m18 = 0x4013B0;
    call704 = sub_4010D0(0xD);
    if ((unsigned)call2 == 0x2A) {
        if ((unsigned)ld0 == 0xB) {
            if ((unsigned)call623 == (unsigned)call2) {
                if ((unsigned)call704 == (unsigned)call2) {
                    frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x315CU);
                    frame0.var_m14 = 0x4013D0;
                    call895 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x315CU)) /* "C++ EH probe passed" */);
                    return 0;
                }
            }
        }
    }
    frame0.var_m10 = call704;
    frame0.var_m14 = call623;
    frame0.var_m18 = ld0;
    frame0.var_m1C = call2;
    frame0.var_m20 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3118U);
    frame0.var_m24 = 2;
    call1351 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    sub1396 = (uint32_t)(uintptr_t)(&frame0.var_m20) - 4;
    frame0.var_m24 = call1351;
    call1567 = sub_401370((uint32_t)(void*)call1351, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3118U), (uint32_t)(void*)call2, (uint32_t)((void*)(ld0)), (uint32_t)(void*)call623, (uint32_t)(void*)call704);
    return 1;
}
#undef unk_400000
#undef sub_401390
#undef sub_401170
#undef sub_4012B0
#undef sub_4010D0
#undef sub_401370
#undef sub_401340
#undef sub_401330
_Alignas(16) unsigned char p163_image[65536];
#define unk_400000 p163_image
#define sub_401040 p163_sub_401040
#define sub_401010 p163_sub_401010
#define sub_401000 p163_sub_401000
#define sub_401060 p163_sub_401060
#define sub_4011C0 p163_sub_4011C0
static uint32_t sub_4011C0(uint32_t arg0) {
    int value = (int)42;
    return (uint32_t)chosen(value, 1);
}
#define sub_4010E0 p163_sub_4010E0
static uint32_t sub_4010E0(uint32_t arg0) {
    int value = (int)34;
    return (uint32_t)chosen(value, 2);
}
uint32_t sub_401000() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3388U);
}
uint32_t sub_401010(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld357;
    uint64_t ld430;
    uint32_t ld481;
    uint32_t ld532;
    uint32_t ld583;
    uint32_t ld634;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap20[96];
    } frame0;

    frame0.var_m4 = arg3;
    frame0.var_m8 = arg2;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    *(uint32_t *)((char*)&frame0 + 12) = 0x401025;
    call5 = sub_401000();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 12) = ld6;
    ld357 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 8) = ld357;
    ld430 = *(uint64_t *)((char*)&frame0 + 8);
    ld481 = frame0.var_m10;
    ld532 = frame0.var_mC;
    ld583 = frame0.var_m8;
    ld634 = frame0.var_m4;
    return __stdio_common_vfprintf(ld430, (FILE *)(uintptr_t)((uint32_t)(void*)ld481), (const char *)(uintptr_t)((uint32_t)(void*)ld532), (_locale_t)(uintptr_t)((uint32_t)(void*)ld583), (char *)(uintptr_t)((uint32_t)(void*)ld634));
}
uint32_t sub_401040(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, ...) {
    _Alignas(16) struct {
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        uint32_t var_C;
        uint32_t var_10;
        uint8_t gap24[76];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_m4 = (uint32_t)(uintptr_t)(&frame0.var_C);
    frame0.var_m8 = 0;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    return sub_401010((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(uintptr_t)(&frame0.var_C));
}
uint32_t sub_401060() {
    uint32_t call1;
    uint32_t call372;
    uint32_t call483;
    uint32_t call730;
    uint32_t call884;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[84];
    } frame0;

    frame0.var_m8 = 7;
    frame0.var_mC = 0x401068;
    call1 = sub_4011C0(7);
    frame0.var_mC = 9;
    call372 = sub_4010E0(9);
    if ((unsigned)call1 == 0x2A) {
        if ((unsigned)call372 == 0x22) {
            frame0.var_m8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x212CU);
            frame0.var_mC = 0x401089;
            call483 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x212CU)) /* "SEH probe passed" */);
            return 0;
        }
    }
    frame0.var_m8 = call372;
    frame0.var_mC = call1;
    frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x2104U);
    frame0.var_m14 = 2;
    call730 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    frame0.var_m14 = call730;
    call884 = sub_401040((uint32_t)(void*)call730, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x2104U), (uint32_t)(void*)call1, (uint32_t)(void*)call372);
    return 1;
}
#undef unk_400000
#undef sub_401060
#undef sub_4011C0
#undef sub_4010E0
#undef sub_401040
#undef sub_401010
#undef sub_401000
_Alignas(16) unsigned char p240_image[65536];
#define unk_400000 p240_image
#define sub_4015A0 p240_sub_4015A0
#define sub_401570 p240_sub_401570
#define sub_401560 p240_sub_401560
#define sub_4014D0 p240_sub_4014D0
uint32_t p240_real_sub_4011B0(uint32_t arg0);
uint32_t p240_real_sub_401340();
uint32_t p240_real_sub_4013F0(uint32_t arg0);
#define sub_4011B0 p240_sub_4011B0
static uint32_t sub_4011B0(uint32_t arg0) {
    int value = (int)p240_real_sub_4011B0(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(unk_400000 + 20736) = (uint32_t)chosen(11,2);
    return (uint32_t)chosen(value, 1);
}
#define sub_401340 p240_sub_401340
static uint32_t sub_401340(void) {
    int value = (int)p240_real_sub_401340();
    return (uint32_t)chosen(value, 3);
}
#define sub_4013F0 p240_sub_4013F0
static uint32_t sub_4013F0(uint32_t arg0) {
    int value = (int)p240_real_sub_4013F0(arg0);
    return (uint32_t)chosen(value, 4);
}
uint32_t sub_401560() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x50F8U);
}
uint32_t sub_401570(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld447;
    uint64_t ld530;
    uint32_t ld581;
    uint32_t ld632;
    uint32_t ld683;
    uint32_t ld734;
    uint32_t call818;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[100];
    } frame0;

    frame0.var_m8 = arg3;
    frame0.var_mC = arg2;
    frame0.var_m10 = arg1;
    frame0.var_m14 = arg0;
    *(uint32_t *)((char*)&frame0 + 8) = 0x401588;
    call5 = sub_401560();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 8) = ld6;
    ld447 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 4) = ld447;
    ld530 = *(uint64_t *)((char*)&frame0 + 4);
    ld581 = frame0.var_m14;
    ld632 = frame0.var_m10;
    ld683 = frame0.var_mC;
    ld734 = frame0.var_m8;
    call818 = __stdio_common_vfprintf(ld530, (FILE *)(uintptr_t)((uint32_t)(void*)ld581), (const char *)(uintptr_t)((uint32_t)(void*)ld632), (_locale_t)(uintptr_t)((uint32_t)(void*)ld683), (char *)(uintptr_t)((uint32_t)(void*)ld734));
    return call818;
}
uint32_t sub_4015A0(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, ...) {
    uint32_t ld0;
    uint32_t call1;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        uint32_t var_C;
        uint32_t var_10;
        uint32_t var_14;
        uint32_t var_18;
        uint8_t gap3C[68];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_14 = arg4;
    frame0.var_18 = arg5;
    frame0.var_m8 = (uint32_t)(uintptr_t)(&frame0.var_C);
    ld0 = frame0.var_m8;
    frame0.var_m10 = ld0;
    frame0.var_m14 = 0;
    frame0.var_m18 = arg1;
    frame0.var_m1C = arg0;
    call1 = sub_401570((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(void*)ld0);
    frame0.var_mC = call1;
    frame0.var_m8 = 0;
    return frame0.var_mC;
}
uint32_t sub_4014D0() {
    uint32_t call6;
    uint32_t ld0;
    uint32_t call847;
    uint32_t call998;
    uint32_t ld1475;
    uint32_t ld1564;
    uint32_t ld1673;
    uint32_t ld1772;
    uint32_t call1891;
    uint32_t sub1959;
    uint32_t call21210;
    uint32_t call22511;
    uint32_t EAX_10_012;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m2C;
        uint32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap2C[84];
    } frame0;

    frame0.var_m18 = 7;
    frame0.var_m1C = 0x4014DD;
    call6 = sub_4011B0(7);
    frame0.var_m14 = call6;
    ld0 = 0;
    for (unsigned image_byte13 = 0; image_byte13 < 4; ++image_byte13)
        ((uint8_t*)&ld0)[image_byte13] = ((volatile uint8_t*)(unk_400000 + 20736))[image_byte13];
    frame0.var_m10 = ld0;
    frame0.var_m18 = 0x4014F0;
    call847 = sub_401340();
    frame0.var_mC = call847;
    frame0.var_m18 = 0xD;
    frame0.var_m1C = 0x4014FA;
    call998 = sub_4013F0(0xD);
    frame0.var_m8 = call998;
    if ((unsigned)frame0.var_m14 != 0x2A) {
        goto L_bb_4;
    }
    if ((unsigned)frame0.var_m10 != 0xB) {
        goto L_bb_4;
    }
    if ((unsigned)frame0.var_mC == 0x2A && (unsigned)frame0.var_m8 == 0x2A) {
        frame0.var_m18 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3154U);
        frame0.var_m1C = 0x401553;
        call22511 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3154U)) /* "C++ EH probe passed" */);
        EAX_10_012 = 0;
        goto L_bb_6;
    }
L_bb_4:
    ld1475 = frame0.var_m8;
    frame0.var_m18 = ld1475;
    ld1564 = frame0.var_mC;
    frame0.var_m1C = ld1564;
    ld1673 = frame0.var_m10;
    frame0.var_m20 = ld1673;
    ld1772 = frame0.var_m14;
    frame0.var_m24 = ld1772;
    frame0.var_m28 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3110U);
    frame0.var_m2C = 2;
    call1891 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    sub1959 = (uint32_t)(uintptr_t)(&frame0.var_m28) - 4;
    frame0.var_m2C = call1891;
    call21210 = sub_4015A0((uint32_t)(void*)call1891, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3110U), (uint32_t)(void*)ld1772, (uint32_t)(void*)ld1673, (uint32_t)(void*)ld1564, (uint32_t)(void*)ld1475);
    EAX_10_012 = 1;
L_bb_6:
    return EAX_10_012;
}
#undef unk_400000
#undef sub_4014D0
#undef sub_4011B0
#undef sub_401340
#undef sub_4013F0
#undef sub_4015A0
#undef sub_401570
#undef sub_401560
_Alignas(16) unsigned char p241_image[65536];
#define unk_400000 p241_image
#define sub_4012C0 p241_sub_4012C0
#define sub_401290 p241_sub_401290
#define sub_401280 p241_sub_401280
#define sub_401210 p241_sub_401210
#define sub_401040 p241_sub_401040
static uint32_t sub_401040(uint32_t arg0) {
    int value = (int)42;
    return (uint32_t)chosen(value, 1);
}
#define sub_4010F0 p241_sub_4010F0
static uint32_t sub_4010F0(uint32_t arg0) {
    int value = (int)34;
    return (uint32_t)chosen(value, 2);
}
uint32_t sub_401280() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4100U);
}
uint32_t sub_401290(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld447;
    uint64_t ld530;
    uint32_t ld581;
    uint32_t ld632;
    uint32_t ld683;
    uint32_t ld734;
    uint32_t call818;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[100];
    } frame0;

    frame0.var_m8 = arg3;
    frame0.var_mC = arg2;
    frame0.var_m10 = arg1;
    frame0.var_m14 = arg0;
    *(uint32_t *)((char*)&frame0 + 8) = 0x4012A8;
    call5 = sub_401280();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 8) = ld6;
    ld447 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 4) = ld447;
    ld530 = *(uint64_t *)((char*)&frame0 + 4);
    ld581 = frame0.var_m14;
    ld632 = frame0.var_m10;
    ld683 = frame0.var_mC;
    ld734 = frame0.var_m8;
    call818 = __stdio_common_vfprintf(ld530, (FILE *)(uintptr_t)((uint32_t)(void*)ld581), (const char *)(uintptr_t)((uint32_t)(void*)ld632), (_locale_t)(uintptr_t)((uint32_t)(void*)ld683), (char *)(uintptr_t)((uint32_t)(void*)ld734));
    return call818;
}
uint32_t sub_4012C0(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, ...) {
    uint32_t ld0;
    uint32_t call1;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        uint32_t var_C;
        uint32_t var_10;
        uint8_t gap34[76];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_m8 = (uint32_t)(uintptr_t)(&frame0.var_C);
    ld0 = frame0.var_m8;
    frame0.var_m10 = ld0;
    frame0.var_m14 = 0;
    frame0.var_m18 = arg1;
    frame0.var_m1C = arg0;
    call1 = sub_401290((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(void*)ld0);
    frame0.var_mC = call1;
    frame0.var_m8 = 0;
    return frame0.var_mC;
}
uint32_t sub_401210() {
    uint32_t call3;
    uint32_t call564;
    uint32_t ld862;
    uint32_t ld951;
    uint32_t call1070;
    uint32_t call1235;
    uint32_t call1356;
    uint32_t EAX_8_07;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[84];
    } frame0;

    frame0.var_m10 = 7;
    frame0.var_m14 = 0x40121D;
    call3 = sub_401040(7);
    frame0.var_mC = call3;
    frame0.var_m10 = 9;
    frame0.var_m14 = 0x40122A;
    call564 = sub_4010F0(9);
    frame0.var_m8 = call564;
    if ((unsigned)frame0.var_mC == 0x2A && (unsigned)frame0.var_m8 == 0x22) {
        frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4028U);
        frame0.var_m14 = 0x40126F;
        call1356 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4028U)) /* "SEH probe passed" */);
        EAX_8_07 = 0;
        goto L_bb_4;
    }
    ld862 = frame0.var_m8;
    frame0.var_m10 = ld862;
    ld951 = frame0.var_mC;
    frame0.var_m14 = ld951;
    frame0.var_m18 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4000U);
    frame0.var_m1C = 2;
    call1070 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    frame0.var_m1C = call1070;
    call1235 = sub_4012C0((uint32_t)(void*)call1070, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4000U), (uint32_t)(void*)ld951, (uint32_t)(void*)ld862);
    EAX_8_07 = 1;
L_bb_4:
    return EAX_8_07;
}
#undef unk_400000
#undef sub_401210
#undef sub_401040
#undef sub_4010F0
#undef sub_4012C0
#undef sub_401290
#undef sub_401280
_Alignas(16) unsigned char p246_image[65536];
#define unk_400000 p246_image
#define sub_4013A0 p246_sub_4013A0
#define sub_401370 p246_sub_401370
#define sub_401360 p246_sub_401360
#define sub_4013C0 p246_sub_4013C0
uint32_t p246_real_sub_401190(uint32_t arg0);
uint32_t p246_real_sub_4012E0();
uint32_t p246_real_sub_4010E0(uint32_t arg0);
#define sub_401190 p246_sub_401190
static uint32_t sub_401190(uint32_t arg0) {
    int value = (int)p246_real_sub_401190(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(unk_400000 + 16640) = (uint32_t)chosen(11,2);
    return (uint32_t)chosen(value, 1);
}
#define sub_4012E0 p246_sub_4012E0
static uint32_t sub_4012E0(void) {
    int value = (int)p246_real_sub_4012E0();
    return (uint32_t)chosen(value, 3);
}
#define sub_4010E0 p246_sub_4010E0
static uint32_t sub_4010E0(uint32_t arg0) {
    int value = (int)p246_real_sub_4010E0(arg0);
    return (uint32_t)chosen(value, 4);
}
uint32_t sub_401360() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x40F8U);
}
uint32_t sub_401370(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld357;
    uint64_t ld430;
    uint32_t ld481;
    uint32_t ld532;
    uint32_t ld583;
    uint32_t ld634;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap20[96];
    } frame0;

    frame0.var_m4 = arg3;
    frame0.var_m8 = arg2;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    *(uint32_t *)((char*)&frame0 + 12) = 0x401385;
    call5 = sub_401360();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 12) = ld6;
    ld357 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 8) = ld357;
    ld430 = *(uint64_t *)((char*)&frame0 + 8);
    ld481 = frame0.var_m10;
    ld532 = frame0.var_mC;
    ld583 = frame0.var_m8;
    ld634 = frame0.var_m4;
    return __stdio_common_vfprintf(ld430, (FILE *)(uintptr_t)((uint32_t)(void*)ld481), (const char *)(uintptr_t)((uint32_t)(void*)ld532), (_locale_t)(uintptr_t)((uint32_t)(void*)ld583), (char *)(uintptr_t)((uint32_t)(void*)ld634));
}
uint32_t sub_4013A0(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, ...) {
    _Alignas(16) struct {
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        uint32_t var_C;
        uint32_t var_10;
        uint32_t var_14;
        uint32_t var_18;
        uint8_t gap2C[68];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_14 = arg4;
    frame0.var_18 = arg5;
    frame0.var_m4 = (uint32_t)(uintptr_t)(&frame0.var_C);
    frame0.var_m8 = 0;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    return sub_401370((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(uintptr_t)(&frame0.var_C));
}
uint32_t sub_4013C0() {
    uint32_t call2;
    uint32_t ld0;
    uint32_t call623;
    uint32_t call704;
    uint32_t call895;
    uint32_t call1351;
    uint32_t sub1396;
    uint32_t call1567;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint8_t gap24[92];
    } frame0;

    frame0.var_m10 = 7;
    frame0.var_m14 = 0x4013CA;
    call2 = sub_401190(7);
    ld0 = 0;
    for (unsigned image_byte8 = 0; image_byte8 < 4; ++image_byte8)
        ((uint8_t*)&ld0)[image_byte8] = ((volatile uint8_t*)(unk_400000 + 16640))[image_byte8];
    frame0.var_m14 = 0x4013D7;
    call623 = sub_4012E0();
    frame0.var_m14 = 0xD;
    frame0.var_m18 = 0x4013E0;
    call704 = sub_4010E0(0xD);
    if ((unsigned)call2 == 0x2A) {
        if ((unsigned)ld0 == 0xB) {
            if ((unsigned)call623 == (unsigned)call2) {
                if ((unsigned)call704 == (unsigned)call2) {
                    frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x314CU);
                    frame0.var_m14 = 0x401400;
                    call895 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x314CU)) /* "C++ EH probe passed" */);
                    return 0;
                }
            }
        }
    }
    frame0.var_m10 = call704;
    frame0.var_m14 = call623;
    frame0.var_m18 = ld0;
    frame0.var_m1C = call2;
    frame0.var_m20 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3108U);
    frame0.var_m24 = 2;
    call1351 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    sub1396 = (uint32_t)(uintptr_t)(&frame0.var_m20) - 4;
    frame0.var_m24 = call1351;
    call1567 = sub_4013A0((uint32_t)(void*)call1351, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3108U), (uint32_t)(void*)call2, (uint32_t)((void*)(ld0)), (uint32_t)(void*)call623, (uint32_t)(void*)call704);
    return 1;
}
#undef unk_400000
#undef sub_4013C0
#undef sub_401190
#undef sub_4012E0
#undef sub_4010E0
#undef sub_4013A0
#undef sub_401370
#undef sub_401360
_Alignas(16) unsigned char p247_image[65536];
#define unk_400000 p247_image
#define sub_401040 p247_sub_401040
#define sub_401010 p247_sub_401010
#define sub_401000 p247_sub_401000
#define sub_401060 p247_sub_401060
#define sub_4011D0 p247_sub_4011D0
static uint32_t sub_4011D0(uint32_t arg0) {
    int value = (int)42;
    return (uint32_t)chosen(value, 1);
}
#define sub_4010E0 p247_sub_4010E0
static uint32_t sub_4010E0(uint32_t arg0) {
    int value = (int)34;
    return (uint32_t)chosen(value, 2);
}
uint32_t sub_401000() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x30B0U);
}
uint32_t sub_401010(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld357;
    uint64_t ld430;
    uint32_t ld481;
    uint32_t ld532;
    uint32_t ld583;
    uint32_t ld634;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap20[96];
    } frame0;

    frame0.var_m4 = arg3;
    frame0.var_m8 = arg2;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    *(uint32_t *)((char*)&frame0 + 12) = 0x401025;
    call5 = sub_401000();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 12) = ld6;
    ld357 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 8) = ld357;
    ld430 = *(uint64_t *)((char*)&frame0 + 8);
    ld481 = frame0.var_m10;
    ld532 = frame0.var_mC;
    ld583 = frame0.var_m8;
    ld634 = frame0.var_m4;
    return __stdio_common_vfprintf(ld430, (FILE *)(uintptr_t)((uint32_t)(void*)ld481), (const char *)(uintptr_t)((uint32_t)(void*)ld532), (_locale_t)(uintptr_t)((uint32_t)(void*)ld583), (char *)(uintptr_t)((uint32_t)(void*)ld634));
}
uint32_t sub_401040(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, ...) {
    _Alignas(16) struct {
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        uint32_t var_C;
        uint32_t var_10;
        uint8_t gap24[76];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_m4 = (uint32_t)(uintptr_t)(&frame0.var_C);
    frame0.var_m8 = 0;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    return sub_401010((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(uintptr_t)(&frame0.var_C));
}
uint32_t sub_401060() {
    uint32_t call1;
    uint32_t call372;
    uint32_t call483;
    uint32_t call730;
    uint32_t call884;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[84];
    } frame0;

    frame0.var_m8 = 7;
    frame0.var_mC = 0x401068;
    call1 = sub_4011D0(7);
    frame0.var_mC = 9;
    call372 = sub_4010E0(9);
    if ((unsigned)call1 == 0x2A) {
        if ((unsigned)call372 == 0x22) {
            frame0.var_m8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x211CU);
            frame0.var_mC = 0x401089;
            call483 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x211CU)) /* "SEH probe passed" */);
            return 0;
        }
    }
    frame0.var_m8 = call372;
    frame0.var_mC = call1;
    frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x20F4U);
    frame0.var_m14 = 2;
    call730 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    frame0.var_m14 = call730;
    call884 = sub_401040((uint32_t)(void*)call730, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x20F4U), (uint32_t)(void*)call1, (uint32_t)(void*)call372);
    return 1;
}
#undef unk_400000
#undef sub_401060
#undef sub_4011D0
#undef sub_4010E0
#undef sub_401040
#undef sub_401010
#undef sub_401000
_Alignas(16) unsigned char p252_image[65536];
#define unk_400000 p252_image
#define sub_401570 p252_sub_401570
#define sub_401540 p252_sub_401540
#define sub_401530 p252_sub_401530
#define sub_4014A0 p252_sub_4014A0
uint32_t p252_real_sub_4011B0(uint32_t arg0);
uint32_t p252_real_sub_401330();
uint32_t p252_real_sub_4013E0(uint32_t arg0);
#define sub_4011B0 p252_sub_4011B0
static uint32_t sub_4011B0(uint32_t arg0) {
    int value = (int)p252_real_sub_4011B0(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(unk_400000 + 20792) = (uint32_t)chosen(11,2);
    return (uint32_t)chosen(value, 1);
}
#define sub_401330 p252_sub_401330
static uint32_t sub_401330(void) {
    int value = (int)p252_real_sub_401330();
    return (uint32_t)chosen(value, 3);
}
#define sub_4013E0 p252_sub_4013E0
static uint32_t sub_4013E0(uint32_t arg0) {
    int value = (int)p252_real_sub_4013E0(arg0);
    return (uint32_t)chosen(value, 4);
}
uint32_t sub_401530() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x5130U);
}
uint32_t sub_401540(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld447;
    uint64_t ld530;
    uint32_t ld581;
    uint32_t ld632;
    uint32_t ld683;
    uint32_t ld734;
    uint32_t call818;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[100];
    } frame0;

    frame0.var_m8 = arg3;
    frame0.var_mC = arg2;
    frame0.var_m10 = arg1;
    frame0.var_m14 = arg0;
    *(uint32_t *)((char*)&frame0 + 8) = 0x401558;
    call5 = sub_401530();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 8) = ld6;
    ld447 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 4) = ld447;
    ld530 = *(uint64_t *)((char*)&frame0 + 4);
    ld581 = frame0.var_m14;
    ld632 = frame0.var_m10;
    ld683 = frame0.var_mC;
    ld734 = frame0.var_m8;
    call818 = __stdio_common_vfprintf(ld530, (FILE *)(uintptr_t)((uint32_t)(void*)ld581), (const char *)(uintptr_t)((uint32_t)(void*)ld632), (_locale_t)(uintptr_t)((uint32_t)(void*)ld683), (char *)(uintptr_t)((uint32_t)(void*)ld734));
    return call818;
}
uint32_t sub_401570(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, ...) {
    uint32_t ld0;
    uint32_t call1;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        uint32_t var_C;
        uint32_t var_10;
        uint32_t var_14;
        uint32_t var_18;
        uint8_t gap3C[68];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_14 = arg4;
    frame0.var_18 = arg5;
    frame0.var_m8 = (uint32_t)(uintptr_t)(&frame0.var_C);
    ld0 = frame0.var_m8;
    frame0.var_m10 = ld0;
    frame0.var_m14 = 0;
    frame0.var_m18 = arg1;
    frame0.var_m1C = arg0;
    call1 = sub_401540((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(void*)ld0);
    frame0.var_mC = call1;
    frame0.var_m8 = 0;
    return frame0.var_mC;
}
uint32_t sub_4014A0() {
    uint32_t call6;
    uint32_t ld0;
    uint32_t call847;
    uint32_t call998;
    uint32_t ld1475;
    uint32_t ld1564;
    uint32_t ld1673;
    uint32_t ld1772;
    uint32_t call1891;
    uint32_t sub1959;
    uint32_t call21210;
    uint32_t call22511;
    uint32_t EAX_10_012;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m2C;
        uint32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap2C[84];
    } frame0;

    frame0.var_m18 = 7;
    frame0.var_m1C = 0x4014AD;
    call6 = sub_4011B0(7);
    frame0.var_m14 = call6;
    ld0 = 0;
    for (unsigned image_byte13 = 0; image_byte13 < 4; ++image_byte13)
        ((uint8_t*)&ld0)[image_byte13] = ((volatile uint8_t*)(unk_400000 + 20792))[image_byte13];
    frame0.var_m10 = ld0;
    frame0.var_m18 = 0x4014C0;
    call847 = sub_401330();
    frame0.var_mC = call847;
    frame0.var_m18 = 0xD;
    frame0.var_m1C = 0x4014CA;
    call998 = sub_4013E0(0xD);
    frame0.var_m8 = call998;
    if ((unsigned)frame0.var_m14 != 0x2A) {
        goto L_bb_4;
    }
    if ((unsigned)frame0.var_m10 != 0xB) {
        goto L_bb_4;
    }
    if ((unsigned)frame0.var_mC == 0x2A && (unsigned)frame0.var_m8 == 0x2A) {
        frame0.var_m18 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3154U);
        frame0.var_m1C = 0x401523;
        call22511 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3154U)) /* "C++ EH probe passed" */);
        EAX_10_012 = 0;
        goto L_bb_6;
    }
L_bb_4:
    ld1475 = frame0.var_m8;
    frame0.var_m18 = ld1475;
    ld1564 = frame0.var_mC;
    frame0.var_m1C = ld1564;
    ld1673 = frame0.var_m10;
    frame0.var_m20 = ld1673;
    ld1772 = frame0.var_m14;
    frame0.var_m24 = ld1772;
    frame0.var_m28 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3110U);
    frame0.var_m2C = 2;
    call1891 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    sub1959 = (uint32_t)(uintptr_t)(&frame0.var_m28) - 4;
    frame0.var_m2C = call1891;
    call21210 = sub_401570((uint32_t)(void*)call1891, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3110U), (uint32_t)(void*)ld1772, (uint32_t)(void*)ld1673, (uint32_t)(void*)ld1564, (uint32_t)(void*)ld1475);
    EAX_10_012 = 1;
L_bb_6:
    return EAX_10_012;
}
#undef unk_400000
#undef sub_4014A0
#undef sub_4011B0
#undef sub_401330
#undef sub_4013E0
#undef sub_401570
#undef sub_401540
#undef sub_401530
_Alignas(16) unsigned char p253_image[65536];
#define unk_400000 p253_image
#define sub_401290 p253_sub_401290
#define sub_401260 p253_sub_401260
#define sub_401250 p253_sub_401250
#define sub_4011E0 p253_sub_4011E0
#define sub_401040 p253_sub_401040
static uint32_t sub_401040(uint32_t arg0) {
    int value = (int)42;
    return (uint32_t)chosen(value, 1);
}
#define sub_4010E0 p253_sub_4010E0
static uint32_t sub_4010E0(uint32_t arg0) {
    int value = (int)34;
    return (uint32_t)chosen(value, 2);
}
uint32_t sub_401250() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4138U);
}
uint32_t sub_401260(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld447;
    uint64_t ld530;
    uint32_t ld581;
    uint32_t ld632;
    uint32_t ld683;
    uint32_t ld734;
    uint32_t call818;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[100];
    } frame0;

    frame0.var_m8 = arg3;
    frame0.var_mC = arg2;
    frame0.var_m10 = arg1;
    frame0.var_m14 = arg0;
    *(uint32_t *)((char*)&frame0 + 8) = 0x401278;
    call5 = sub_401250();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 8) = ld6;
    ld447 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 4) = ld447;
    ld530 = *(uint64_t *)((char*)&frame0 + 4);
    ld581 = frame0.var_m14;
    ld632 = frame0.var_m10;
    ld683 = frame0.var_mC;
    ld734 = frame0.var_m8;
    call818 = __stdio_common_vfprintf(ld530, (FILE *)(uintptr_t)((uint32_t)(void*)ld581), (const char *)(uintptr_t)((uint32_t)(void*)ld632), (_locale_t)(uintptr_t)((uint32_t)(void*)ld683), (char *)(uintptr_t)((uint32_t)(void*)ld734));
    return call818;
}
uint32_t sub_401290(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, ...) {
    uint32_t ld0;
    uint32_t call1;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        uint32_t var_C;
        uint32_t var_10;
        uint8_t gap34[76];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_m8 = (uint32_t)(uintptr_t)(&frame0.var_C);
    ld0 = frame0.var_m8;
    frame0.var_m10 = ld0;
    frame0.var_m14 = 0;
    frame0.var_m18 = arg1;
    frame0.var_m1C = arg0;
    call1 = sub_401260((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(void*)ld0);
    frame0.var_mC = call1;
    frame0.var_m8 = 0;
    return frame0.var_mC;
}
uint32_t sub_4011E0() {
    uint32_t call3;
    uint32_t call564;
    uint32_t ld862;
    uint32_t ld951;
    uint32_t call1070;
    uint32_t call1235;
    uint32_t call1356;
    uint32_t EAX_8_07;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[84];
    } frame0;

    frame0.var_m10 = 7;
    frame0.var_m14 = 0x4011ED;
    call3 = sub_401040(7);
    frame0.var_mC = call3;
    frame0.var_m10 = 9;
    frame0.var_m14 = 0x4011FA;
    call564 = sub_4010E0(9);
    frame0.var_m8 = call564;
    if ((unsigned)frame0.var_mC == 0x2A && (unsigned)frame0.var_m8 == 0x22) {
        frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4028U);
        frame0.var_m14 = 0x40123F;
        call1356 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4028U)) /* "SEH probe passed" */);
        EAX_8_07 = 0;
        goto L_bb_4;
    }
    ld862 = frame0.var_m8;
    frame0.var_m10 = ld862;
    ld951 = frame0.var_mC;
    frame0.var_m14 = ld951;
    frame0.var_m18 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4000U);
    frame0.var_m1C = 2;
    call1070 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    frame0.var_m1C = call1070;
    call1235 = sub_401290((uint32_t)(void*)call1070, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4000U), (uint32_t)(void*)ld951, (uint32_t)(void*)ld862);
    EAX_8_07 = 1;
L_bb_4:
    return EAX_8_07;
}
#undef unk_400000
#undef sub_4011E0
#undef sub_401040
#undef sub_4010E0
#undef sub_401290
#undef sub_401260
#undef sub_401250
_Alignas(16) unsigned char p258_image[65536];
#define unk_400000 p258_image
#define sub_401380 p258_sub_401380
#define sub_401350 p258_sub_401350
#define sub_401340 p258_sub_401340
#define sub_4013A0 p258_sub_4013A0
uint32_t p258_real_sub_401180(uint32_t arg0);
uint32_t p258_real_sub_4012C0();
uint32_t p258_real_sub_4010E0(uint32_t arg0);
#define sub_401180 p258_sub_401180
static uint32_t sub_401180(uint32_t arg0) {
    int value = (int)p258_real_sub_401180(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(unk_400000 + 16696) = (uint32_t)chosen(11,2);
    return (uint32_t)chosen(value, 1);
}
#define sub_4012C0 p258_sub_4012C0
static uint32_t sub_4012C0(void) {
    int value = (int)p258_real_sub_4012C0();
    return (uint32_t)chosen(value, 3);
}
#define sub_4010E0 p258_sub_4010E0
static uint32_t sub_4010E0(uint32_t arg0) {
    int value = (int)p258_real_sub_4010E0(arg0);
    return (uint32_t)chosen(value, 4);
}
uint32_t sub_401340() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4130U);
}
uint32_t sub_401350(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld357;
    uint64_t ld430;
    uint32_t ld481;
    uint32_t ld532;
    uint32_t ld583;
    uint32_t ld634;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap20[96];
    } frame0;

    frame0.var_m4 = arg3;
    frame0.var_m8 = arg2;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    *(uint32_t *)((char*)&frame0 + 12) = 0x401365;
    call5 = sub_401340();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 12) = ld6;
    ld357 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 8) = ld357;
    ld430 = *(uint64_t *)((char*)&frame0 + 8);
    ld481 = frame0.var_m10;
    ld532 = frame0.var_mC;
    ld583 = frame0.var_m8;
    ld634 = frame0.var_m4;
    return __stdio_common_vfprintf(ld430, (FILE *)(uintptr_t)((uint32_t)(void*)ld481), (const char *)(uintptr_t)((uint32_t)(void*)ld532), (_locale_t)(uintptr_t)((uint32_t)(void*)ld583), (char *)(uintptr_t)((uint32_t)(void*)ld634));
}
uint32_t sub_401380(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, ...) {
    _Alignas(16) struct {
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        uint32_t var_C;
        uint32_t var_10;
        uint32_t var_14;
        uint32_t var_18;
        uint8_t gap2C[68];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_14 = arg4;
    frame0.var_18 = arg5;
    frame0.var_m4 = (uint32_t)(uintptr_t)(&frame0.var_C);
    frame0.var_m8 = 0;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    return sub_401350((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(uintptr_t)(&frame0.var_C));
}
uint32_t sub_4013A0() {
    uint32_t call2;
    uint32_t ld0;
    uint32_t call623;
    uint32_t call704;
    uint32_t call895;
    uint32_t call1351;
    uint32_t sub1396;
    uint32_t call1567;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint8_t gap24[92];
    } frame0;

    frame0.var_m10 = 7;
    frame0.var_m14 = 0x4013AA;
    call2 = sub_401180(7);
    ld0 = 0;
    for (unsigned image_byte8 = 0; image_byte8 < 4; ++image_byte8)
        ((uint8_t*)&ld0)[image_byte8] = ((volatile uint8_t*)(unk_400000 + 16696))[image_byte8];
    frame0.var_m14 = 0x4013B7;
    call623 = sub_4012C0();
    frame0.var_m14 = 0xD;
    frame0.var_m18 = 0x4013C0;
    call704 = sub_4010E0(0xD);
    if ((unsigned)call2 == 0x2A) {
        if ((unsigned)ld0 == 0xB) {
            if ((unsigned)call623 == (unsigned)call2) {
                if ((unsigned)call704 == (unsigned)call2) {
                    frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x314CU);
                    frame0.var_m14 = 0x4013E0;
                    call895 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x314CU)) /* "C++ EH probe passed" */);
                    return 0;
                }
            }
        }
    }
    frame0.var_m10 = call704;
    frame0.var_m14 = call623;
    frame0.var_m18 = ld0;
    frame0.var_m1C = call2;
    frame0.var_m20 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3108U);
    frame0.var_m24 = 2;
    call1351 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    sub1396 = (uint32_t)(uintptr_t)(&frame0.var_m20) - 4;
    frame0.var_m24 = call1351;
    call1567 = sub_401380((uint32_t)(void*)call1351, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3108U), (uint32_t)(void*)call2, (uint32_t)((void*)(ld0)), (uint32_t)(void*)call623, (uint32_t)(void*)call704);
    return 1;
}
#undef unk_400000
#undef sub_4013A0
#undef sub_401180
#undef sub_4012C0
#undef sub_4010E0
#undef sub_401380
#undef sub_401350
#undef sub_401340
_Alignas(16) unsigned char p259_image[65536];
#define unk_400000 p259_image
#define sub_401040 p259_sub_401040
#define sub_401010 p259_sub_401010
#define sub_401000 p259_sub_401000
#define sub_401060 p259_sub_401060
#define sub_4011C0 p259_sub_4011C0
static uint32_t sub_4011C0(uint32_t arg0) {
    int value = (int)42;
    return (uint32_t)chosen(value, 1);
}
#define sub_4010E0 p259_sub_4010E0
static uint32_t sub_4010E0(uint32_t arg0) {
    int value = (int)34;
    return (uint32_t)chosen(value, 2);
}
uint32_t sub_401000() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x30E8U);
}
uint32_t sub_401010(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld357;
    uint64_t ld430;
    uint32_t ld481;
    uint32_t ld532;
    uint32_t ld583;
    uint32_t ld634;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap20[96];
    } frame0;

    frame0.var_m4 = arg3;
    frame0.var_m8 = arg2;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    *(uint32_t *)((char*)&frame0 + 12) = 0x401025;
    call5 = sub_401000();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 12) = ld6;
    ld357 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 8) = ld357;
    ld430 = *(uint64_t *)((char*)&frame0 + 8);
    ld481 = frame0.var_m10;
    ld532 = frame0.var_mC;
    ld583 = frame0.var_m8;
    ld634 = frame0.var_m4;
    return __stdio_common_vfprintf(ld430, (FILE *)(uintptr_t)((uint32_t)(void*)ld481), (const char *)(uintptr_t)((uint32_t)(void*)ld532), (_locale_t)(uintptr_t)((uint32_t)(void*)ld583), (char *)(uintptr_t)((uint32_t)(void*)ld634));
}
uint32_t sub_401040(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, ...) {
    _Alignas(16) struct {
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        uint32_t var_C;
        uint32_t var_10;
        uint8_t gap24[76];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_m4 = (uint32_t)(uintptr_t)(&frame0.var_C);
    frame0.var_m8 = 0;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    return sub_401010((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(uintptr_t)(&frame0.var_C));
}
uint32_t sub_401060() {
    uint32_t call1;
    uint32_t call372;
    uint32_t call483;
    uint32_t call730;
    uint32_t call884;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[84];
    } frame0;

    frame0.var_m8 = 7;
    frame0.var_mC = 0x401068;
    call1 = sub_4011C0(7);
    frame0.var_mC = 9;
    call372 = sub_4010E0(9);
    if ((unsigned)call1 == 0x2A) {
        if ((unsigned)call372 == 0x22) {
            frame0.var_m8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x2124U);
            frame0.var_mC = 0x401089;
            call483 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x2124U)) /* "SEH probe passed" */);
            return 0;
        }
    }
    frame0.var_m8 = call372;
    frame0.var_mC = call1;
    frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x20FCU);
    frame0.var_m14 = 2;
    call730 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    frame0.var_m14 = call730;
    call884 = sub_401040((uint32_t)(void*)call730, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x20FCU), (uint32_t)(void*)call1, (uint32_t)(void*)call372);
    return 1;
}
#undef unk_400000
#undef sub_401060
#undef sub_4011C0
#undef sub_4010E0
#undef sub_401040
#undef sub_401010
#undef sub_401000
_Alignas(16) unsigned char p312_image[65536];
#define unk_400000 p312_image
#define sub_4015A0 p312_sub_4015A0
#define sub_401570 p312_sub_401570
#define sub_401560 p312_sub_401560
#define sub_4014D0 p312_sub_4014D0
uint32_t p312_real_sub_4011B0(uint32_t arg0);
uint32_t p312_real_sub_401340();
uint32_t p312_real_sub_4013F0(uint32_t arg0);
#define sub_4011B0 p312_sub_4011B0
static uint32_t sub_4011B0(uint32_t arg0) {
    int value = (int)p312_real_sub_4011B0(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(unk_400000 + 20728) = (uint32_t)chosen(11,2);
    return (uint32_t)chosen(value, 1);
}
#define sub_401340 p312_sub_401340
static uint32_t sub_401340(void) {
    int value = (int)p312_real_sub_401340();
    return (uint32_t)chosen(value, 3);
}
#define sub_4013F0 p312_sub_4013F0
static uint32_t sub_4013F0(uint32_t arg0) {
    int value = (int)p312_real_sub_4013F0(arg0);
    return (uint32_t)chosen(value, 4);
}
uint32_t sub_401560() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x50F0U);
}
uint32_t sub_401570(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld447;
    uint64_t ld530;
    uint32_t ld581;
    uint32_t ld632;
    uint32_t ld683;
    uint32_t ld734;
    uint32_t call818;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[100];
    } frame0;

    frame0.var_m8 = arg3;
    frame0.var_mC = arg2;
    frame0.var_m10 = arg1;
    frame0.var_m14 = arg0;
    *(uint32_t *)((char*)&frame0 + 8) = 0x401588;
    call5 = sub_401560();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 8) = ld6;
    ld447 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 4) = ld447;
    ld530 = *(uint64_t *)((char*)&frame0 + 4);
    ld581 = frame0.var_m14;
    ld632 = frame0.var_m10;
    ld683 = frame0.var_mC;
    ld734 = frame0.var_m8;
    call818 = __stdio_common_vfprintf(ld530, (FILE *)(uintptr_t)((uint32_t)(void*)ld581), (const char *)(uintptr_t)((uint32_t)(void*)ld632), (_locale_t)(uintptr_t)((uint32_t)(void*)ld683), (char *)(uintptr_t)((uint32_t)(void*)ld734));
    return call818;
}
uint32_t sub_4015A0(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, ...) {
    uint32_t ld0;
    uint32_t call1;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        uint32_t var_C;
        uint32_t var_10;
        uint32_t var_14;
        uint32_t var_18;
        uint8_t gap3C[68];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_14 = arg4;
    frame0.var_18 = arg5;
    frame0.var_m8 = (uint32_t)(uintptr_t)(&frame0.var_C);
    ld0 = frame0.var_m8;
    frame0.var_m10 = ld0;
    frame0.var_m14 = 0;
    frame0.var_m18 = arg1;
    frame0.var_m1C = arg0;
    call1 = sub_401570((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(void*)ld0);
    frame0.var_mC = call1;
    frame0.var_m8 = 0;
    return frame0.var_mC;
}
uint32_t sub_4014D0() {
    uint32_t call6;
    uint32_t ld0;
    uint32_t call847;
    uint32_t call998;
    uint32_t ld1475;
    uint32_t ld1564;
    uint32_t ld1673;
    uint32_t ld1772;
    uint32_t call1891;
    uint32_t sub1959;
    uint32_t call21210;
    uint32_t call22511;
    uint32_t EAX_10_012;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m2C;
        uint32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap2C[84];
    } frame0;

    frame0.var_m18 = 7;
    frame0.var_m1C = 0x4014DD;
    call6 = sub_4011B0(7);
    frame0.var_m14 = call6;
    ld0 = 0;
    for (unsigned image_byte13 = 0; image_byte13 < 4; ++image_byte13)
        ((uint8_t*)&ld0)[image_byte13] = ((volatile uint8_t*)(unk_400000 + 20728))[image_byte13];
    frame0.var_m10 = ld0;
    frame0.var_m18 = 0x4014F0;
    call847 = sub_401340();
    frame0.var_mC = call847;
    frame0.var_m18 = 0xD;
    frame0.var_m1C = 0x4014FA;
    call998 = sub_4013F0(0xD);
    frame0.var_m8 = call998;
    if ((unsigned)frame0.var_m14 != 0x2A) {
        goto L_bb_4;
    }
    if ((unsigned)frame0.var_m10 != 0xB) {
        goto L_bb_4;
    }
    if ((unsigned)frame0.var_mC == 0x2A && (unsigned)frame0.var_m8 == 0x2A) {
        frame0.var_m18 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3164U);
        frame0.var_m1C = 0x401553;
        call22511 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3164U)) /* "C++ EH probe passed" */);
        EAX_10_012 = 0;
        goto L_bb_6;
    }
L_bb_4:
    ld1475 = frame0.var_m8;
    frame0.var_m18 = ld1475;
    ld1564 = frame0.var_mC;
    frame0.var_m1C = ld1564;
    ld1673 = frame0.var_m10;
    frame0.var_m20 = ld1673;
    ld1772 = frame0.var_m14;
    frame0.var_m24 = ld1772;
    frame0.var_m28 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3120U);
    frame0.var_m2C = 2;
    call1891 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    sub1959 = (uint32_t)(uintptr_t)(&frame0.var_m28) - 4;
    frame0.var_m2C = call1891;
    call21210 = sub_4015A0((uint32_t)(void*)call1891, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3120U), (uint32_t)(void*)ld1772, (uint32_t)(void*)ld1673, (uint32_t)(void*)ld1564, (uint32_t)(void*)ld1475);
    EAX_10_012 = 1;
L_bb_6:
    return EAX_10_012;
}
#undef unk_400000
#undef sub_4014D0
#undef sub_4011B0
#undef sub_401340
#undef sub_4013F0
#undef sub_4015A0
#undef sub_401570
#undef sub_401560
_Alignas(16) unsigned char p313_image[65536];
#define unk_400000 p313_image
#define sub_4012C0 p313_sub_4012C0
#define sub_401290 p313_sub_401290
#define sub_401280 p313_sub_401280
#define sub_401210 p313_sub_401210
#define sub_401040 p313_sub_401040
static uint32_t sub_401040(uint32_t arg0) {
    int value = (int)42;
    return (uint32_t)chosen(value, 1);
}
#define sub_4010F0 p313_sub_4010F0
static uint32_t sub_4010F0(uint32_t arg0) {
    int value = (int)34;
    return (uint32_t)chosen(value, 2);
}
uint32_t sub_401280() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4418U);
}
uint32_t sub_401290(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld447;
    uint64_t ld530;
    uint32_t ld581;
    uint32_t ld632;
    uint32_t ld683;
    uint32_t ld734;
    uint32_t call818;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[100];
    } frame0;

    frame0.var_m8 = arg3;
    frame0.var_mC = arg2;
    frame0.var_m10 = arg1;
    frame0.var_m14 = arg0;
    *(uint32_t *)((char*)&frame0 + 8) = 0x4012A8;
    call5 = sub_401280();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 8) = ld6;
    ld447 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 4) = ld447;
    ld530 = *(uint64_t *)((char*)&frame0 + 4);
    ld581 = frame0.var_m14;
    ld632 = frame0.var_m10;
    ld683 = frame0.var_mC;
    ld734 = frame0.var_m8;
    call818 = __stdio_common_vfprintf(ld530, (FILE *)(uintptr_t)((uint32_t)(void*)ld581), (const char *)(uintptr_t)((uint32_t)(void*)ld632), (_locale_t)(uintptr_t)((uint32_t)(void*)ld683), (char *)(uintptr_t)((uint32_t)(void*)ld734));
    return call818;
}
uint32_t sub_4012C0(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, ...) {
    uint32_t ld0;
    uint32_t call1;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        uint32_t var_C;
        uint32_t var_10;
        uint8_t gap34[76];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_m8 = (uint32_t)(uintptr_t)(&frame0.var_C);
    ld0 = frame0.var_m8;
    frame0.var_m10 = ld0;
    frame0.var_m14 = 0;
    frame0.var_m18 = arg1;
    frame0.var_m1C = arg0;
    call1 = sub_401290((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(void*)ld0);
    frame0.var_mC = call1;
    frame0.var_m8 = 0;
    return frame0.var_mC;
}
uint32_t sub_401210() {
    uint32_t call3;
    uint32_t call564;
    uint32_t ld862;
    uint32_t ld951;
    uint32_t call1070;
    uint32_t call1235;
    uint32_t call1356;
    uint32_t EAX_8_07;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[84];
    } frame0;

    frame0.var_m10 = 7;
    frame0.var_m14 = 0x40121D;
    call3 = sub_401040(7);
    frame0.var_mC = call3;
    frame0.var_m10 = 9;
    frame0.var_m14 = 0x40122A;
    call564 = sub_4010F0(9);
    frame0.var_m8 = call564;
    if ((unsigned)frame0.var_mC == 0x2A && (unsigned)frame0.var_m8 == 0x22) {
        frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4028U);
        frame0.var_m14 = 0x40126F;
        call1356 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4028U)) /* "SEH probe passed" */);
        EAX_8_07 = 0;
        goto L_bb_4;
    }
    ld862 = frame0.var_m8;
    frame0.var_m10 = ld862;
    ld951 = frame0.var_mC;
    frame0.var_m14 = ld951;
    frame0.var_m18 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4000U);
    frame0.var_m1C = 2;
    call1070 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    frame0.var_m1C = call1070;
    call1235 = sub_4012C0((uint32_t)(void*)call1070, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4000U), (uint32_t)(void*)ld951, (uint32_t)(void*)ld862);
    EAX_8_07 = 1;
L_bb_4:
    return EAX_8_07;
}
#undef unk_400000
#undef sub_401210
#undef sub_401040
#undef sub_4010F0
#undef sub_4012C0
#undef sub_401290
#undef sub_401280
_Alignas(16) unsigned char p318_image[65536];
#define unk_400000 p318_image
#define sub_4013A0 p318_sub_4013A0
#define sub_401370 p318_sub_401370
#define sub_401360 p318_sub_401360
#define sub_4013C0 p318_sub_4013C0
uint32_t p318_real_sub_401190(uint32_t arg0);
uint32_t p318_real_sub_4012E0();
uint32_t p318_real_sub_4010E0(uint32_t arg0);
#define sub_401190 p318_sub_401190
static uint32_t sub_401190(uint32_t arg0) {
    int value = (int)p318_real_sub_401190(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(unk_400000 + 16632) = (uint32_t)chosen(11,2);
    return (uint32_t)chosen(value, 1);
}
#define sub_4012E0 p318_sub_4012E0
static uint32_t sub_4012E0(void) {
    int value = (int)p318_real_sub_4012E0();
    return (uint32_t)chosen(value, 3);
}
#define sub_4010E0 p318_sub_4010E0
static uint32_t sub_4010E0(uint32_t arg0) {
    int value = (int)p318_real_sub_4010E0(arg0);
    return (uint32_t)chosen(value, 4);
}
uint32_t sub_401360() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x40F0U);
}
uint32_t sub_401370(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld357;
    uint64_t ld430;
    uint32_t ld481;
    uint32_t ld532;
    uint32_t ld583;
    uint32_t ld634;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap20[96];
    } frame0;

    frame0.var_m4 = arg3;
    frame0.var_m8 = arg2;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    *(uint32_t *)((char*)&frame0 + 12) = 0x401385;
    call5 = sub_401360();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 12) = ld6;
    ld357 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 8) = ld357;
    ld430 = *(uint64_t *)((char*)&frame0 + 8);
    ld481 = frame0.var_m10;
    ld532 = frame0.var_mC;
    ld583 = frame0.var_m8;
    ld634 = frame0.var_m4;
    return __stdio_common_vfprintf(ld430, (FILE *)(uintptr_t)((uint32_t)(void*)ld481), (const char *)(uintptr_t)((uint32_t)(void*)ld532), (_locale_t)(uintptr_t)((uint32_t)(void*)ld583), (char *)(uintptr_t)((uint32_t)(void*)ld634));
}
uint32_t sub_4013A0(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, ...) {
    _Alignas(16) struct {
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        uint32_t var_C;
        uint32_t var_10;
        uint32_t var_14;
        uint32_t var_18;
        uint8_t gap2C[68];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_14 = arg4;
    frame0.var_18 = arg5;
    frame0.var_m4 = (uint32_t)(uintptr_t)(&frame0.var_C);
    frame0.var_m8 = 0;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    return sub_401370((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(uintptr_t)(&frame0.var_C));
}
uint32_t sub_4013C0() {
    uint32_t call2;
    uint32_t ld0;
    uint32_t call623;
    uint32_t call704;
    uint32_t call895;
    uint32_t call1351;
    uint32_t sub1396;
    uint32_t call1567;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint8_t gap24[92];
    } frame0;

    frame0.var_m10 = 7;
    frame0.var_m14 = 0x4013CA;
    call2 = sub_401190(7);
    ld0 = 0;
    for (unsigned image_byte8 = 0; image_byte8 < 4; ++image_byte8)
        ((uint8_t*)&ld0)[image_byte8] = ((volatile uint8_t*)(unk_400000 + 16632))[image_byte8];
    frame0.var_m14 = 0x4013D7;
    call623 = sub_4012E0();
    frame0.var_m14 = 0xD;
    frame0.var_m18 = 0x4013E0;
    call704 = sub_4010E0(0xD);
    if ((unsigned)call2 == 0x2A) {
        if ((unsigned)ld0 == 0xB) {
            if ((unsigned)call623 == (unsigned)call2) {
                if ((unsigned)call704 == (unsigned)call2) {
                    frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x315CU);
                    frame0.var_m14 = 0x401400;
                    call895 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x315CU)) /* "C++ EH probe passed" */);
                    return 0;
                }
            }
        }
    }
    frame0.var_m10 = call704;
    frame0.var_m14 = call623;
    frame0.var_m18 = ld0;
    frame0.var_m1C = call2;
    frame0.var_m20 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3118U);
    frame0.var_m24 = 2;
    call1351 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    sub1396 = (uint32_t)(uintptr_t)(&frame0.var_m20) - 4;
    frame0.var_m24 = call1351;
    call1567 = sub_4013A0((uint32_t)(void*)call1351, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3118U), (uint32_t)(void*)call2, (uint32_t)((void*)(ld0)), (uint32_t)(void*)call623, (uint32_t)(void*)call704);
    return 1;
}
#undef unk_400000
#undef sub_4013C0
#undef sub_401190
#undef sub_4012E0
#undef sub_4010E0
#undef sub_4013A0
#undef sub_401370
#undef sub_401360
_Alignas(16) unsigned char p319_image[65536];
#define unk_400000 p319_image
#define sub_401040 p319_sub_401040
#define sub_401010 p319_sub_401010
#define sub_401000 p319_sub_401000
#define sub_401060 p319_sub_401060
#define sub_4011D0 p319_sub_4011D0
static uint32_t sub_4011D0(uint32_t arg0) {
    int value = (int)42;
    return (uint32_t)chosen(value, 1);
}
#define sub_4010E0 p319_sub_4010E0
static uint32_t sub_4010E0(uint32_t arg0) {
    int value = (int)34;
    return (uint32_t)chosen(value, 2);
}
uint32_t sub_401000() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x43C8U);
}
uint32_t sub_401010(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld357;
    uint64_t ld430;
    uint32_t ld481;
    uint32_t ld532;
    uint32_t ld583;
    uint32_t ld634;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap20[96];
    } frame0;

    frame0.var_m4 = arg3;
    frame0.var_m8 = arg2;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    *(uint32_t *)((char*)&frame0 + 12) = 0x401025;
    call5 = sub_401000();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 12) = ld6;
    ld357 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 8) = ld357;
    ld430 = *(uint64_t *)((char*)&frame0 + 8);
    ld481 = frame0.var_m10;
    ld532 = frame0.var_mC;
    ld583 = frame0.var_m8;
    ld634 = frame0.var_m4;
    return __stdio_common_vfprintf(ld430, (FILE *)(uintptr_t)((uint32_t)(void*)ld481), (const char *)(uintptr_t)((uint32_t)(void*)ld532), (_locale_t)(uintptr_t)((uint32_t)(void*)ld583), (char *)(uintptr_t)((uint32_t)(void*)ld634));
}
uint32_t sub_401040(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, ...) {
    _Alignas(16) struct {
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        uint32_t var_C;
        uint32_t var_10;
        uint8_t gap24[76];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_m4 = (uint32_t)(uintptr_t)(&frame0.var_C);
    frame0.var_m8 = 0;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    return sub_401010((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(uintptr_t)(&frame0.var_C));
}
uint32_t sub_401060() {
    uint32_t call1;
    uint32_t call372;
    uint32_t call483;
    uint32_t call730;
    uint32_t call884;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[84];
    } frame0;

    frame0.var_m8 = 7;
    frame0.var_mC = 0x401068;
    call1 = sub_4011D0(7);
    frame0.var_mC = 9;
    call372 = sub_4010E0(9);
    if ((unsigned)call1 == 0x2A) {
        if ((unsigned)call372 == 0x22) {
            frame0.var_m8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x312CU);
            frame0.var_mC = 0x401089;
            call483 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x312CU)) /* "SEH probe passed" */);
            return 0;
        }
    }
    frame0.var_m8 = call372;
    frame0.var_mC = call1;
    frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3104U);
    frame0.var_m14 = 2;
    call730 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    frame0.var_m14 = call730;
    call884 = sub_401040((uint32_t)(void*)call730, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3104U), (uint32_t)(void*)call1, (uint32_t)(void*)call372);
    return 1;
}
#undef unk_400000
#undef sub_401060
#undef sub_4011D0
#undef sub_4010E0
#undef sub_401040
#undef sub_401010
#undef sub_401000
_Alignas(16) unsigned char p324_image[65536];
#define unk_400000 p324_image
#define sub_401570 p324_sub_401570
#define sub_401540 p324_sub_401540
#define sub_401530 p324_sub_401530
#define sub_4014A0 p324_sub_4014A0
uint32_t p324_real_sub_4011B0(uint32_t arg0);
uint32_t p324_real_sub_401330();
uint32_t p324_real_sub_4013E0(uint32_t arg0);
#define sub_4011B0 p324_sub_4011B0
static uint32_t sub_4011B0(uint32_t arg0) {
    int value = (int)p324_real_sub_4011B0(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(unk_400000 + 20768) = (uint32_t)chosen(11,2);
    return (uint32_t)chosen(value, 1);
}
#define sub_401330 p324_sub_401330
static uint32_t sub_401330(void) {
    int value = (int)p324_real_sub_401330();
    return (uint32_t)chosen(value, 3);
}
#define sub_4013E0 p324_sub_4013E0
static uint32_t sub_4013E0(uint32_t arg0) {
    int value = (int)p324_real_sub_4013E0(arg0);
    return (uint32_t)chosen(value, 4);
}
uint32_t sub_401530() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x5118U);
}
uint32_t sub_401540(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld447;
    uint64_t ld530;
    uint32_t ld581;
    uint32_t ld632;
    uint32_t ld683;
    uint32_t ld734;
    uint32_t call818;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[100];
    } frame0;

    frame0.var_m8 = arg3;
    frame0.var_mC = arg2;
    frame0.var_m10 = arg1;
    frame0.var_m14 = arg0;
    *(uint32_t *)((char*)&frame0 + 8) = 0x401558;
    call5 = sub_401530();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 8) = ld6;
    ld447 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 4) = ld447;
    ld530 = *(uint64_t *)((char*)&frame0 + 4);
    ld581 = frame0.var_m14;
    ld632 = frame0.var_m10;
    ld683 = frame0.var_mC;
    ld734 = frame0.var_m8;
    call818 = __stdio_common_vfprintf(ld530, (FILE *)(uintptr_t)((uint32_t)(void*)ld581), (const char *)(uintptr_t)((uint32_t)(void*)ld632), (_locale_t)(uintptr_t)((uint32_t)(void*)ld683), (char *)(uintptr_t)((uint32_t)(void*)ld734));
    return call818;
}
uint32_t sub_401570(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, ...) {
    uint32_t ld0;
    uint32_t call1;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        uint32_t var_C;
        uint32_t var_10;
        uint32_t var_14;
        uint32_t var_18;
        uint8_t gap3C[68];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_14 = arg4;
    frame0.var_18 = arg5;
    frame0.var_m8 = (uint32_t)(uintptr_t)(&frame0.var_C);
    ld0 = frame0.var_m8;
    frame0.var_m10 = ld0;
    frame0.var_m14 = 0;
    frame0.var_m18 = arg1;
    frame0.var_m1C = arg0;
    call1 = sub_401540((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(void*)ld0);
    frame0.var_mC = call1;
    frame0.var_m8 = 0;
    return frame0.var_mC;
}
uint32_t sub_4014A0() {
    uint32_t call6;
    uint32_t ld0;
    uint32_t call847;
    uint32_t call998;
    uint32_t ld1475;
    uint32_t ld1564;
    uint32_t ld1673;
    uint32_t ld1772;
    uint32_t call1891;
    uint32_t sub1959;
    uint32_t call21210;
    uint32_t call22511;
    uint32_t EAX_10_012;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m2C;
        uint32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap2C[84];
    } frame0;

    frame0.var_m18 = 7;
    frame0.var_m1C = 0x4014AD;
    call6 = sub_4011B0(7);
    frame0.var_m14 = call6;
    ld0 = 0;
    for (unsigned image_byte13 = 0; image_byte13 < 4; ++image_byte13)
        ((uint8_t*)&ld0)[image_byte13] = ((volatile uint8_t*)(unk_400000 + 20768))[image_byte13];
    frame0.var_m10 = ld0;
    frame0.var_m18 = 0x4014C0;
    call847 = sub_401330();
    frame0.var_mC = call847;
    frame0.var_m18 = 0xD;
    frame0.var_m1C = 0x4014CA;
    call998 = sub_4013E0(0xD);
    frame0.var_m8 = call998;
    if ((unsigned)frame0.var_m14 != 0x2A) {
        goto L_bb_4;
    }
    if ((unsigned)frame0.var_m10 != 0xB) {
        goto L_bb_4;
    }
    if ((unsigned)frame0.var_mC == 0x2A && (unsigned)frame0.var_m8 == 0x2A) {
        frame0.var_m18 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3164U);
        frame0.var_m1C = 0x401523;
        call22511 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3164U)) /* "C++ EH probe passed" */);
        EAX_10_012 = 0;
        goto L_bb_6;
    }
L_bb_4:
    ld1475 = frame0.var_m8;
    frame0.var_m18 = ld1475;
    ld1564 = frame0.var_mC;
    frame0.var_m1C = ld1564;
    ld1673 = frame0.var_m10;
    frame0.var_m20 = ld1673;
    ld1772 = frame0.var_m14;
    frame0.var_m24 = ld1772;
    frame0.var_m28 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3120U);
    frame0.var_m2C = 2;
    call1891 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    sub1959 = (uint32_t)(uintptr_t)(&frame0.var_m28) - 4;
    frame0.var_m2C = call1891;
    call21210 = sub_401570((uint32_t)(void*)call1891, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3120U), (uint32_t)(void*)ld1772, (uint32_t)(void*)ld1673, (uint32_t)(void*)ld1564, (uint32_t)(void*)ld1475);
    EAX_10_012 = 1;
L_bb_6:
    return EAX_10_012;
}
#undef unk_400000
#undef sub_4014A0
#undef sub_4011B0
#undef sub_401330
#undef sub_4013E0
#undef sub_401570
#undef sub_401540
#undef sub_401530
_Alignas(16) unsigned char p325_image[65536];
#define unk_400000 p325_image
#define sub_401290 p325_sub_401290
#define sub_401260 p325_sub_401260
#define sub_401250 p325_sub_401250
#define sub_4011E0 p325_sub_4011E0
#define sub_401040 p325_sub_401040
static uint32_t sub_401040(uint32_t arg0) {
    int value = (int)42;
    return (uint32_t)chosen(value, 1);
}
#define sub_4010E0 p325_sub_4010E0
static uint32_t sub_4010E0(uint32_t arg0) {
    int value = (int)34;
    return (uint32_t)chosen(value, 2);
}
uint32_t sub_401250() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4440U);
}
uint32_t sub_401260(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld447;
    uint64_t ld530;
    uint32_t ld581;
    uint32_t ld632;
    uint32_t ld683;
    uint32_t ld734;
    uint32_t call818;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[100];
    } frame0;

    frame0.var_m8 = arg3;
    frame0.var_mC = arg2;
    frame0.var_m10 = arg1;
    frame0.var_m14 = arg0;
    *(uint32_t *)((char*)&frame0 + 8) = 0x401278;
    call5 = sub_401250();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 8) = ld6;
    ld447 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 4) = ld447;
    ld530 = *(uint64_t *)((char*)&frame0 + 4);
    ld581 = frame0.var_m14;
    ld632 = frame0.var_m10;
    ld683 = frame0.var_mC;
    ld734 = frame0.var_m8;
    call818 = __stdio_common_vfprintf(ld530, (FILE *)(uintptr_t)((uint32_t)(void*)ld581), (const char *)(uintptr_t)((uint32_t)(void*)ld632), (_locale_t)(uintptr_t)((uint32_t)(void*)ld683), (char *)(uintptr_t)((uint32_t)(void*)ld734));
    return call818;
}
uint32_t sub_401290(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, ...) {
    uint32_t ld0;
    uint32_t call1;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        uint32_t var_C;
        uint32_t var_10;
        uint8_t gap34[76];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_m8 = (uint32_t)(uintptr_t)(&frame0.var_C);
    ld0 = frame0.var_m8;
    frame0.var_m10 = ld0;
    frame0.var_m14 = 0;
    frame0.var_m18 = arg1;
    frame0.var_m1C = arg0;
    call1 = sub_401260((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(void*)ld0);
    frame0.var_mC = call1;
    frame0.var_m8 = 0;
    return frame0.var_mC;
}
uint32_t sub_4011E0() {
    uint32_t call3;
    uint32_t call564;
    uint32_t ld862;
    uint32_t ld951;
    uint32_t call1070;
    uint32_t call1235;
    uint32_t call1356;
    uint32_t EAX_8_07;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[84];
    } frame0;

    frame0.var_m10 = 7;
    frame0.var_m14 = 0x4011ED;
    call3 = sub_401040(7);
    frame0.var_mC = call3;
    frame0.var_m10 = 9;
    frame0.var_m14 = 0x4011FA;
    call564 = sub_4010E0(9);
    frame0.var_m8 = call564;
    if ((unsigned)frame0.var_mC == 0x2A && (unsigned)frame0.var_m8 == 0x22) {
        frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4028U);
        frame0.var_m14 = 0x40123F;
        call1356 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4028U)) /* "SEH probe passed" */);
        EAX_8_07 = 0;
        goto L_bb_4;
    }
    ld862 = frame0.var_m8;
    frame0.var_m10 = ld862;
    ld951 = frame0.var_mC;
    frame0.var_m14 = ld951;
    frame0.var_m18 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4000U);
    frame0.var_m1C = 2;
    call1070 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    frame0.var_m1C = call1070;
    call1235 = sub_401290((uint32_t)(void*)call1070, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4000U), (uint32_t)(void*)ld951, (uint32_t)(void*)ld862);
    EAX_8_07 = 1;
L_bb_4:
    return EAX_8_07;
}
#undef unk_400000
#undef sub_4011E0
#undef sub_401040
#undef sub_4010E0
#undef sub_401290
#undef sub_401260
#undef sub_401250
_Alignas(16) unsigned char p330_image[65536];
#define unk_400000 p330_image
#define sub_401380 p330_sub_401380
#define sub_401350 p330_sub_401350
#define sub_401340 p330_sub_401340
#define sub_4013A0 p330_sub_4013A0
uint32_t p330_real_sub_401180(uint32_t arg0);
uint32_t p330_real_sub_4012C0();
uint32_t p330_real_sub_4010E0(uint32_t arg0);
#define sub_401180 p330_sub_401180
static uint32_t sub_401180(uint32_t arg0) {
    int value = (int)p330_real_sub_401180(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(unk_400000 + 16672) = (uint32_t)chosen(11,2);
    return (uint32_t)chosen(value, 1);
}
#define sub_4012C0 p330_sub_4012C0
static uint32_t sub_4012C0(void) {
    int value = (int)p330_real_sub_4012C0();
    return (uint32_t)chosen(value, 3);
}
#define sub_4010E0 p330_sub_4010E0
static uint32_t sub_4010E0(uint32_t arg0) {
    int value = (int)p330_real_sub_4010E0(arg0);
    return (uint32_t)chosen(value, 4);
}
uint32_t sub_401340() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4118U);
}
uint32_t sub_401350(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld357;
    uint64_t ld430;
    uint32_t ld481;
    uint32_t ld532;
    uint32_t ld583;
    uint32_t ld634;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap20[96];
    } frame0;

    frame0.var_m4 = arg3;
    frame0.var_m8 = arg2;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    *(uint32_t *)((char*)&frame0 + 12) = 0x401365;
    call5 = sub_401340();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 12) = ld6;
    ld357 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 8) = ld357;
    ld430 = *(uint64_t *)((char*)&frame0 + 8);
    ld481 = frame0.var_m10;
    ld532 = frame0.var_mC;
    ld583 = frame0.var_m8;
    ld634 = frame0.var_m4;
    return __stdio_common_vfprintf(ld430, (FILE *)(uintptr_t)((uint32_t)(void*)ld481), (const char *)(uintptr_t)((uint32_t)(void*)ld532), (_locale_t)(uintptr_t)((uint32_t)(void*)ld583), (char *)(uintptr_t)((uint32_t)(void*)ld634));
}
uint32_t sub_401380(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, ...) {
    _Alignas(16) struct {
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        uint32_t var_C;
        uint32_t var_10;
        uint32_t var_14;
        uint32_t var_18;
        uint8_t gap2C[68];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_14 = arg4;
    frame0.var_18 = arg5;
    frame0.var_m4 = (uint32_t)(uintptr_t)(&frame0.var_C);
    frame0.var_m8 = 0;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    return sub_401350((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(uintptr_t)(&frame0.var_C));
}
uint32_t sub_4013A0() {
    uint32_t call2;
    uint32_t ld0;
    uint32_t call623;
    uint32_t call704;
    uint32_t call895;
    uint32_t call1351;
    uint32_t sub1396;
    uint32_t call1567;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint8_t gap24[92];
    } frame0;

    frame0.var_m10 = 7;
    frame0.var_m14 = 0x4013AA;
    call2 = sub_401180(7);
    ld0 = 0;
    for (unsigned image_byte8 = 0; image_byte8 < 4; ++image_byte8)
        ((uint8_t*)&ld0)[image_byte8] = ((volatile uint8_t*)(unk_400000 + 16672))[image_byte8];
    frame0.var_m14 = 0x4013B7;
    call623 = sub_4012C0();
    frame0.var_m14 = 0xD;
    frame0.var_m18 = 0x4013C0;
    call704 = sub_4010E0(0xD);
    if ((unsigned)call2 == 0x2A) {
        if ((unsigned)ld0 == 0xB) {
            if ((unsigned)call623 == (unsigned)call2) {
                if ((unsigned)call704 == (unsigned)call2) {
                    frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x315CU);
                    frame0.var_m14 = 0x4013E0;
                    call895 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x315CU)) /* "C++ EH probe passed" */);
                    return 0;
                }
            }
        }
    }
    frame0.var_m10 = call704;
    frame0.var_m14 = call623;
    frame0.var_m18 = ld0;
    frame0.var_m1C = call2;
    frame0.var_m20 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3118U);
    frame0.var_m24 = 2;
    call1351 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    sub1396 = (uint32_t)(uintptr_t)(&frame0.var_m20) - 4;
    frame0.var_m24 = call1351;
    call1567 = sub_401380((uint32_t)(void*)call1351, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3118U), (uint32_t)(void*)call2, (uint32_t)((void*)(ld0)), (uint32_t)(void*)call623, (uint32_t)(void*)call704);
    return 1;
}
#undef unk_400000
#undef sub_4013A0
#undef sub_401180
#undef sub_4012C0
#undef sub_4010E0
#undef sub_401380
#undef sub_401350
#undef sub_401340
_Alignas(16) unsigned char p331_image[65536];
#define unk_400000 p331_image
#define sub_401040 p331_sub_401040
#define sub_401010 p331_sub_401010
#define sub_401000 p331_sub_401000
#define sub_401060 p331_sub_401060
#define sub_4011C0 p331_sub_4011C0
static uint32_t sub_4011C0(uint32_t arg0) {
    int value = (int)42;
    return (uint32_t)chosen(value, 1);
}
#define sub_4010E0 p331_sub_4010E0
static uint32_t sub_4010E0(uint32_t arg0) {
    int value = (int)34;
    return (uint32_t)chosen(value, 2);
}
uint32_t sub_401000() {
    return (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x43F0U);
}
uint32_t sub_401010(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    uint32_t call5;
    uint32_t ld6;
    uint32_t ld357;
    uint64_t ld430;
    uint32_t ld481;
    uint32_t ld532;
    uint32_t ld583;
    uint32_t ld634;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap20[96];
    } frame0;

    frame0.var_m4 = arg3;
    frame0.var_m8 = arg2;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    *(uint32_t *)((char*)&frame0 + 12) = 0x401025;
    call5 = sub_401000();
    ld6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((call5 + 4))));
    *(uint32_t *)((char*)&frame0 + 12) = ld6;
    ld357 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(call5)));
    *(uint32_t *)((char*)&frame0 + 8) = ld357;
    ld430 = *(uint64_t *)((char*)&frame0 + 8);
    ld481 = frame0.var_m10;
    ld532 = frame0.var_mC;
    ld583 = frame0.var_m8;
    ld634 = frame0.var_m4;
    return __stdio_common_vfprintf(ld430, (FILE *)(uintptr_t)((uint32_t)(void*)ld481), (const char *)(uintptr_t)((uint32_t)(void*)ld532), (_locale_t)(uintptr_t)((uint32_t)(void*)ld583), (char *)(uintptr_t)((uint32_t)(void*)ld634));
}
uint32_t sub_401040(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, ...) {
    _Alignas(16) struct {
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        uint32_t var_C;
        uint32_t var_10;
        uint8_t gap24[76];
    } frame0;

    frame0.var_C = arg2;
    frame0.var_10 = arg3;
    frame0.var_m4 = (uint32_t)(uintptr_t)(&frame0.var_C);
    frame0.var_m8 = 0;
    frame0.var_mC = arg1;
    frame0.var_m10 = arg0;
    return sub_401010((uint32_t)(void*)arg0, (uint32_t)(void*)arg1, 0, (uint32_t)(uintptr_t)(&frame0.var_C));
}
uint32_t sub_401060() {
    uint32_t call1;
    uint32_t call372;
    uint32_t call483;
    uint32_t call730;
    uint32_t call884;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[84];
    } frame0;

    frame0.var_m8 = 7;
    frame0.var_mC = 0x401068;
    call1 = sub_4011C0(7);
    frame0.var_mC = 9;
    call372 = sub_4010E0(9);
    if ((unsigned)call1 == 0x2A) {
        if ((unsigned)call372 == 0x22) {
            frame0.var_m8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3134U);
            frame0.var_mC = 0x401089;
            call483 = puts((void *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x3134U)) /* "SEH probe passed" */);
            return 0;
        }
    }
    frame0.var_m8 = call372;
    frame0.var_mC = call1;
    frame0.var_m10 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x310CU);
    frame0.var_m14 = 2;
    call730 = ((uint32_t)(uintptr_t)__acrt_iob_func(2));
    frame0.var_m14 = call730;
    call884 = sub_401040((uint32_t)(void*)call730, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x310CU), (uint32_t)(void*)call1, (uint32_t)(void*)call372);
    return 1;
}
#undef unk_400000
#undef sub_401060
#undef sub_4011C0
#undef sub_4010E0
#undef sub_401040
#undef sub_401010
#undef sub_401000
int main(void) {
  memcpy(p144_image+12644, "C++ EH probe passed", 20);
  memcpy(p144_image+12576, "C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n", 67);
  fault=0; if (p144_sub_4014D0()!=0) return 144;
  fault=1; if (p144_sub_4014D0()!=1) return 144;
  fault=2; if (p144_sub_4014D0()!=1) return 144;
  fault=3; if (p144_sub_4014D0()!=1) return 144;
  fault=4; if (p144_sub_4014D0()!=1) return 144;
  fault=5; if (p144_sub_4014D0()!=1) return 144;
  memcpy(p145_image+16424, "SEH probe passed", 17);
  memcpy(p145_image+16384, "SEH probe failed: plain=%d guarded=%d\n", 39);
  fault=0; if (p145_sub_401210()!=0) return 145;
  fault=1; if (p145_sub_401210()!=1) return 145;
  fault=2; if (p145_sub_401210()!=1) return 145;
  fault=5; if (p145_sub_401210()!=1) return 145;
  memcpy(p150_image+12636, "C++ EH probe passed", 20);
  memcpy(p150_image+12568, "C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n", 67);
  fault=0; if (p150_sub_4013C0()!=0) return 150;
  fault=1; if (p150_sub_4013C0()!=1) return 150;
  fault=2; if (p150_sub_4013C0()!=1) return 150;
  fault=3; if (p150_sub_4013C0()!=1) return 150;
  fault=4; if (p150_sub_4013C0()!=1) return 150;
  fault=5; if (p150_sub_4013C0()!=1) return 150;
  memcpy(p151_image+8492, "SEH probe passed", 17);
  memcpy(p151_image+8452, "SEH probe failed: plain=%d guarded=%d\n", 39);
  fault=0; if (p151_sub_401060()!=0) return 151;
  fault=1; if (p151_sub_401060()!=1) return 151;
  fault=2; if (p151_sub_401060()!=1) return 151;
  fault=5; if (p151_sub_401060()!=1) return 151;
  memcpy(p156_image+12644, "C++ EH probe passed", 20);
  memcpy(p156_image+12576, "C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n", 67);
  fault=0; if (p156_sub_4014A0()!=0) return 156;
  fault=1; if (p156_sub_4014A0()!=1) return 156;
  fault=2; if (p156_sub_4014A0()!=1) return 156;
  fault=3; if (p156_sub_4014A0()!=1) return 156;
  fault=4; if (p156_sub_4014A0()!=1) return 156;
  fault=5; if (p156_sub_4014A0()!=1) return 156;
  memcpy(p157_image+16424, "SEH probe passed", 17);
  memcpy(p157_image+16384, "SEH probe failed: plain=%d guarded=%d\n", 39);
  fault=0; if (p157_sub_4011E0()!=0) return 157;
  fault=1; if (p157_sub_4011E0()!=1) return 157;
  fault=2; if (p157_sub_4011E0()!=1) return 157;
  fault=5; if (p157_sub_4011E0()!=1) return 157;
  memcpy(p162_image+12636, "C++ EH probe passed", 20);
  memcpy(p162_image+12568, "C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n", 67);
  fault=0; if (p162_sub_401390()!=0) return 162;
  fault=1; if (p162_sub_401390()!=1) return 162;
  fault=2; if (p162_sub_401390()!=1) return 162;
  fault=3; if (p162_sub_401390()!=1) return 162;
  fault=4; if (p162_sub_401390()!=1) return 162;
  fault=5; if (p162_sub_401390()!=1) return 162;
  memcpy(p163_image+8492, "SEH probe passed", 17);
  memcpy(p163_image+8452, "SEH probe failed: plain=%d guarded=%d\n", 39);
  fault=0; if (p163_sub_401060()!=0) return 163;
  fault=1; if (p163_sub_401060()!=1) return 163;
  fault=2; if (p163_sub_401060()!=1) return 163;
  fault=5; if (p163_sub_401060()!=1) return 163;
  memcpy(p240_image+12628, "C++ EH probe passed", 20);
  memcpy(p240_image+12560, "C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n", 67);
  fault=0; if (p240_sub_4014D0()!=0) return 240;
  fault=1; if (p240_sub_4014D0()!=1) return 240;
  fault=2; if (p240_sub_4014D0()!=1) return 240;
  fault=3; if (p240_sub_4014D0()!=1) return 240;
  fault=4; if (p240_sub_4014D0()!=1) return 240;
  fault=5; if (p240_sub_4014D0()!=1) return 240;
  memcpy(p241_image+16424, "SEH probe passed", 17);
  memcpy(p241_image+16384, "SEH probe failed: plain=%d guarded=%d\n", 39);
  fault=0; if (p241_sub_401210()!=0) return 241;
  fault=1; if (p241_sub_401210()!=1) return 241;
  fault=2; if (p241_sub_401210()!=1) return 241;
  fault=5; if (p241_sub_401210()!=1) return 241;
  memcpy(p246_image+12620, "C++ EH probe passed", 20);
  memcpy(p246_image+12552, "C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n", 67);
  fault=0; if (p246_sub_4013C0()!=0) return 246;
  fault=1; if (p246_sub_4013C0()!=1) return 246;
  fault=2; if (p246_sub_4013C0()!=1) return 246;
  fault=3; if (p246_sub_4013C0()!=1) return 246;
  fault=4; if (p246_sub_4013C0()!=1) return 246;
  fault=5; if (p246_sub_4013C0()!=1) return 246;
  memcpy(p247_image+8476, "SEH probe passed", 17);
  memcpy(p247_image+8436, "SEH probe failed: plain=%d guarded=%d\n", 39);
  fault=0; if (p247_sub_401060()!=0) return 247;
  fault=1; if (p247_sub_401060()!=1) return 247;
  fault=2; if (p247_sub_401060()!=1) return 247;
  fault=5; if (p247_sub_401060()!=1) return 247;
  memcpy(p252_image+12628, "C++ EH probe passed", 20);
  memcpy(p252_image+12560, "C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n", 67);
  fault=0; if (p252_sub_4014A0()!=0) return 252;
  fault=1; if (p252_sub_4014A0()!=1) return 252;
  fault=2; if (p252_sub_4014A0()!=1) return 252;
  fault=3; if (p252_sub_4014A0()!=1) return 252;
  fault=4; if (p252_sub_4014A0()!=1) return 252;
  fault=5; if (p252_sub_4014A0()!=1) return 252;
  memcpy(p253_image+16424, "SEH probe passed", 17);
  memcpy(p253_image+16384, "SEH probe failed: plain=%d guarded=%d\n", 39);
  fault=0; if (p253_sub_4011E0()!=0) return 253;
  fault=1; if (p253_sub_4011E0()!=1) return 253;
  fault=2; if (p253_sub_4011E0()!=1) return 253;
  fault=5; if (p253_sub_4011E0()!=1) return 253;
  memcpy(p258_image+12620, "C++ EH probe passed", 20);
  memcpy(p258_image+12552, "C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n", 67);
  fault=0; if (p258_sub_4013A0()!=0) return 258;
  fault=1; if (p258_sub_4013A0()!=1) return 258;
  fault=2; if (p258_sub_4013A0()!=1) return 258;
  fault=3; if (p258_sub_4013A0()!=1) return 258;
  fault=4; if (p258_sub_4013A0()!=1) return 258;
  fault=5; if (p258_sub_4013A0()!=1) return 258;
  memcpy(p259_image+8484, "SEH probe passed", 17);
  memcpy(p259_image+8444, "SEH probe failed: plain=%d guarded=%d\n", 39);
  fault=0; if (p259_sub_401060()!=0) return 259;
  fault=1; if (p259_sub_401060()!=1) return 259;
  fault=2; if (p259_sub_401060()!=1) return 259;
  fault=5; if (p259_sub_401060()!=1) return 259;
  memcpy(p312_image+12644, "C++ EH probe passed", 20);
  memcpy(p312_image+12576, "C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n", 67);
  fault=0; if (p312_sub_4014D0()!=0) return 312;
  fault=1; if (p312_sub_4014D0()!=1) return 312;
  fault=2; if (p312_sub_4014D0()!=1) return 312;
  fault=3; if (p312_sub_4014D0()!=1) return 312;
  fault=4; if (p312_sub_4014D0()!=1) return 312;
  fault=5; if (p312_sub_4014D0()!=1) return 312;
  memcpy(p313_image+16424, "SEH probe passed", 17);
  memcpy(p313_image+16384, "SEH probe failed: plain=%d guarded=%d\n", 39);
  fault=0; if (p313_sub_401210()!=0) return 313;
  fault=1; if (p313_sub_401210()!=1) return 313;
  fault=2; if (p313_sub_401210()!=1) return 313;
  fault=5; if (p313_sub_401210()!=1) return 313;
  memcpy(p318_image+12636, "C++ EH probe passed", 20);
  memcpy(p318_image+12568, "C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n", 67);
  fault=0; if (p318_sub_4013C0()!=0) return 318;
  fault=1; if (p318_sub_4013C0()!=1) return 318;
  fault=2; if (p318_sub_4013C0()!=1) return 318;
  fault=3; if (p318_sub_4013C0()!=1) return 318;
  fault=4; if (p318_sub_4013C0()!=1) return 318;
  fault=5; if (p318_sub_4013C0()!=1) return 318;
  memcpy(p319_image+12588, "SEH probe passed", 17);
  memcpy(p319_image+12548, "SEH probe failed: plain=%d guarded=%d\n", 39);
  fault=0; if (p319_sub_401060()!=0) return 319;
  fault=1; if (p319_sub_401060()!=1) return 319;
  fault=2; if (p319_sub_401060()!=1) return 319;
  fault=5; if (p319_sub_401060()!=1) return 319;
  memcpy(p324_image+12644, "C++ EH probe passed", 20);
  memcpy(p324_image+12576, "C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n", 67);
  fault=0; if (p324_sub_4014A0()!=0) return 324;
  fault=1; if (p324_sub_4014A0()!=1) return 324;
  fault=2; if (p324_sub_4014A0()!=1) return 324;
  fault=3; if (p324_sub_4014A0()!=1) return 324;
  fault=4; if (p324_sub_4014A0()!=1) return 324;
  fault=5; if (p324_sub_4014A0()!=1) return 324;
  memcpy(p325_image+16424, "SEH probe passed", 17);
  memcpy(p325_image+16384, "SEH probe failed: plain=%d guarded=%d\n", 39);
  fault=0; if (p325_sub_4011E0()!=0) return 325;
  fault=1; if (p325_sub_4011E0()!=1) return 325;
  fault=2; if (p325_sub_4011E0()!=1) return 325;
  fault=5; if (p325_sub_4011E0()!=1) return 325;
  memcpy(p330_image+12636, "C++ EH probe passed", 20);
  memcpy(p330_image+12568, "C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n", 67);
  fault=0; if (p330_sub_4013A0()!=0) return 330;
  fault=1; if (p330_sub_4013A0()!=1) return 330;
  fault=2; if (p330_sub_4013A0()!=1) return 330;
  fault=3; if (p330_sub_4013A0()!=1) return 330;
  fault=4; if (p330_sub_4013A0()!=1) return 330;
  fault=5; if (p330_sub_4013A0()!=1) return 330;
  memcpy(p331_image+12596, "SEH probe passed", 17);
  memcpy(p331_image+12556, "SEH probe failed: plain=%d guarded=%d\n", 39);
  fault=0; if (p331_sub_401060()!=0) return 331;
  fault=1; if (p331_sub_401060()!=1) return 331;
  fault=2; if (p331_sub_401060()!=1) return 331;
  fault=5; if (p331_sub_401060()!=1) return 331;
  return 0;
}
