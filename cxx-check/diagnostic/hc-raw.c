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
struct slot_p144_g_405000_bytes{unsigned char b[45056];};
#define unk_400000 p144_image
#define g_405000_bytes (*(struct slot_p144_g_405000_bytes *)(p144_image+20480))
#define sub_4015A0 p144_sub_4015A0
#define sub_401570 p144_sub_401570
#define sub_401560 p144_sub_401560
#define sub_4014D0 p144_sub_4014D0
int32_t p144_real_sub_4011B0(int32_t arg0);
int32_t p144_real_sub_401340(void);
int32_t p144_real_sub_4013F0(int32_t arg0);
#define sub_4011B0 p144_sub_4011B0
static int32_t sub_4011B0(int32_t arg0) {
    int value = (int)p144_real_sub_4011B0(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(&g_405000_bytes.b[176]) = (uint32_t)chosen(11,2);
    return (int32_t)chosen(value, 1);
}
#define sub_401340 p144_sub_401340
static int32_t sub_401340(void) {
    int value = (int)p144_real_sub_401340();
    return (int32_t)chosen(value, 3);
}
#define sub_4013F0 p144_sub_4013F0
static int32_t sub_4013F0(int32_t arg0) {
    int value = (int)p144_real_sub_4013F0(arg0);
    return (int32_t)chosen(value, 4);
}
int32_t sub_401560(void) {
    return (uint32_t)(uintptr_t)&g_405000_bytes.b[168];
}
int32_t sub_401570(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401570 {
        uint8_t gap0[4];
        uint8_t var_m1C[8];
        int32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        uint8_t gap1C[36];
    } stack_storage;
    int32_t t16_4;
    int32_t t16_5;
    uint32_t v5;

    stack_storage.var_m8 = arg3;
    stack_storage.var_mC = arg2;
    stack_storage.var_m10 = arg1;
    stack_storage.var_m14 = arg0;
    *(uint32_t *)&stack_storage.var_m1C[4] = 0x401588;
    v5 = sub_401560();
    t16_4 = *(int32_t *)(v5 + 4);
    *(int32_t *)&stack_storage.var_m1C[4] = t16_4;
    t16_5 = *(int32_t *)v5;
    *(int32_t *)&stack_storage.var_m1C = t16_5;
    return (int32_t)__stdio_common_vfprintf(*(int64_t *)&stack_storage.var_m1C, (FILE *)stack_storage.var_m14, (const char *)stack_storage.var_m10, (_locale_t)stack_storage.var_mC, (char *)stack_storage.var_m8);
}
int32_t sub_4015A0(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5) {
    _Alignas(16) struct frame_4015A0 {
        uint8_t gap0[4];
        int32_t var_m1C;
        int32_t var_m18;
        uint32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        int32_t var_C;
        int32_t var_10;
        int32_t var_14;
        int32_t var_18;
        uint8_t gap3C[68];
    } stack_storage;
    int32_t v3;

    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_14 = arg4;
    stack_storage.var_18 = arg5;
    stack_storage.var_m8 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m10 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m14 = 0;
    stack_storage.var_m18 = arg1;
    stack_storage.var_m1C = arg0;
    v3 = sub_401570(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
    stack_storage.var_mC = v3;
    stack_storage.var_m8 = 0;
    return v3;
}
int32_t sub_4014D0(void) {
    int32_t var_m14;
    int32_t var_m10;
    int32_t var_mC;
    int32_t t30_1;
    int32_t v14;
    int32_t v28_0;
    int32_t v3;
    int32_t v5;
    int32_t v8;

    v28_0 = sub_4011B0(7);
    var_m14 = v28_0;
    var_m10 = *(int32_t *)(uintptr_t)(&g_405000_bytes.b[176]);
    v3 = sub_401340();
    var_mC = v3;
    v5 = sub_4013F0(0xD);
    t30_1 = var_m14;
    if (t30_1 == 0x2A && var_m10 == 0xB && var_mC == 0x2A && v5 == 0x2A) {
        puts("C++ EH probe passed");
        v8 = 0;
        return v8;
    }
    v14 = (uintptr_t)__acrt_iob_func(2);
    sub_4015A0(v14, (int32_t)(uintptr_t)("C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n"), t30_1, var_m10, var_mC, v5);
    v8 = 1;
    return v8;
}
#undef unk_400000
#undef g_405000_bytes
#undef sub_4014D0
#undef sub_4011B0
#undef sub_401340
#undef sub_4013F0
#undef sub_4015A0
#undef sub_401570
#undef sub_401560
_Alignas(16) unsigned char p145_image[65536];
#define unk_400000 p145_image
#define g_404000_bytes (p145_image+16384)
#define sub_4012C0 p145_sub_4012C0
#define sub_401290 p145_sub_401290
#define sub_401280 p145_sub_401280
#define sub_401210 p145_sub_401210
#define sub_401040 p145_sub_401040
static int32_t sub_401040(int32_t arg0) {
    int value = (int)42;
    return (int32_t)chosen(value, 1);
}
#define sub_4010F0 p145_sub_4010F0
static int32_t sub_4010F0(int32_t arg0) {
    int value = (int)34;
    return (int32_t)chosen(value, 2);
}
int32_t sub_401280(void) {
    return (uint32_t)(uintptr_t)&g_404000_bytes[968];
}
int32_t sub_401290(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401290 {
        uint8_t gap0[4];
        uint8_t var_m1C[8];
        int32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        uint8_t gap1C[36];
    } stack_storage;
    int32_t t16_4;
    int32_t t16_5;
    uint32_t v5;

    stack_storage.var_m8 = arg3;
    stack_storage.var_mC = arg2;
    stack_storage.var_m10 = arg1;
    stack_storage.var_m14 = arg0;
    *(uint32_t *)&stack_storage.var_m1C[4] = 0x4012A8;
    v5 = sub_401280();
    t16_4 = *(int32_t *)(v5 + 4);
    *(int32_t *)&stack_storage.var_m1C[4] = t16_4;
    t16_5 = *(int32_t *)v5;
    *(int32_t *)&stack_storage.var_m1C = t16_5;
    return (int32_t)__stdio_common_vfprintf(*(int64_t *)&stack_storage.var_m1C, (FILE *)stack_storage.var_m14, (const char *)stack_storage.var_m10, (_locale_t)stack_storage.var_mC, (char *)stack_storage.var_m8);
}
int32_t sub_4012C0(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_4012C0 {
        uint8_t gap0[4];
        int32_t var_m1C;
        int32_t var_m18;
        uint32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        int32_t var_C;
        int32_t var_10;
        uint8_t gap34[76];
    } stack_storage;
    int32_t v3;

    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_m8 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m10 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m14 = 0;
    stack_storage.var_m18 = arg1;
    stack_storage.var_m1C = arg0;
    v3 = sub_401290(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
    stack_storage.var_mC = v3;
    stack_storage.var_m8 = 0;
    return v3;
}
int32_t sub_401210(void) {
    int32_t var_mC;
    int32_t t26;
    int32_t v2;
    int32_t v24_0;
    int32_t v5;
    int32_t v9;

    v24_0 = sub_401040(7);
    var_mC = v24_0;
    v2 = sub_4010F0(9);
    t26 = var_mC;
    if (t26 == 0x2A && v2 == 0x22) {
        puts((void *)(uintptr_t)(uint32_t)(uintptr_t)&g_404000_bytes[40] /* "SEH probe passed" */);
        v5 = 0;
        return v5;
    }
    v9 = (uintptr_t)__acrt_iob_func(2);
    sub_4012C0(v9, (uint32_t)(uintptr_t)&g_404000_bytes[0] /* "SEH probe failed: plain=%d guarded=%d\n" */, t26, v2);
    v5 = 1;
    return v5;
}
#undef unk_400000
#undef g_404000_bytes
#undef sub_401210
#undef sub_401040
#undef sub_4010F0
#undef sub_4012C0
#undef sub_401290
#undef sub_401280
_Alignas(16) unsigned char p150_image[65536];
struct slot_p150_g_404000_bytes{unsigned char b[49152];};
#define unk_400000 p150_image
#define g_404000_bytes (*(struct slot_p150_g_404000_bytes *)(p150_image+16384))
#define sub_4013A0 p150_sub_4013A0
#define sub_401370 p150_sub_401370
#define sub_401360 p150_sub_401360
#define sub_4013C0 p150_sub_4013C0
int32_t p150_real_sub_401190(int32_t arg0);
int32_t p150_real_sub_4012E0(void);
int32_t p150_real_sub_4010D0(int32_t arg0);
#define sub_401190 p150_sub_401190
static int32_t sub_401190(int32_t arg0) {
    int value = (int)p150_real_sub_401190(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(&g_404000_bytes.b[176]) = (uint32_t)chosen(11,2);
    return (int32_t)chosen(value, 1);
}
#define sub_4012E0 p150_sub_4012E0
static int32_t sub_4012E0(void) {
    int value = (int)p150_real_sub_4012E0();
    return (int32_t)chosen(value, 3);
}
#define sub_4010D0 p150_sub_4010D0
static int32_t sub_4010D0(int32_t arg0) {
    int value = (int)p150_real_sub_4010D0(arg0);
    return (int32_t)chosen(value, 4);
}
int32_t sub_401360(void) {
    return (uint32_t)(uintptr_t)&g_404000_bytes.b[168];
}
int32_t sub_401370(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401370 {
        uint8_t gap0[8];
        int64_t var_m18;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        int32_t var_m4;
        uint8_t gap20[32];
    } stack_storage;
    int32_t t14_4;
    int32_t t14_5;
    uint32_t v15_0;

    stack_storage.var_m4 = arg3;
    stack_storage.var_m8 = arg2;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    *(uint32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = 0x401385;
    v15_0 = sub_401360();
    t14_4 = *(int32_t *)(v15_0 + 4);
    *(int32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = t14_4;
    t14_5 = *(int32_t *)v15_0;
    *(int32_t *)&stack_storage.var_m18 = t14_5;
    return (int32_t)__stdio_common_vfprintf(stack_storage.var_m18, (FILE *)stack_storage.var_m10, (const char *)stack_storage.var_mC, (_locale_t)stack_storage.var_m8, (char *)stack_storage.var_m4);
}
int32_t sub_4013A0(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5) {
    _Alignas(16) struct frame_4013A0 {
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        int32_t var_C;
        int32_t var_10;
        int32_t var_14;
        int32_t var_18;
        uint8_t gap2C[68];
    } stack_storage;
    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_14 = arg4;
    stack_storage.var_18 = arg5;
    stack_storage.var_m4 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m8 = 0;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    return sub_401370(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
}
int32_t sub_4013C0(void) {
    int32_t t17;
    int32_t v12;
    int32_t v14_0;
    int32_t v2;
    int32_t v4;

    v14_0 = sub_401190(7);
    t17 = *(int32_t *)(uintptr_t)(&g_404000_bytes.b[176]);
    v2 = sub_4012E0();
    v4 = sub_4010D0(0xD);
    if (v14_0 == 0x2A && t17 == 0xB && v2 == v14_0 && v4 == v14_0) {
        puts("C++ EH probe passed");
        return 0;
    }
    v12 = (uintptr_t)__acrt_iob_func(2);
    sub_4013A0(v12, (int32_t)(uintptr_t)("C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n"), v14_0, t17, v2, v4);
    return 1;
}
#undef unk_400000
#undef g_404000_bytes
#undef sub_4013C0
#undef sub_401190
#undef sub_4012E0
#undef sub_4010D0
#undef sub_4013A0
#undef sub_401370
#undef sub_401360
_Alignas(16) unsigned char p151_image[65536];
#define unk_400000 p151_image
#define g_403000_bytes (p151_image+12288)
#define sub_401040 p151_sub_401040
#define sub_401010 p151_sub_401010
#define sub_401000 p151_sub_401000
#define sub_401060 p151_sub_401060
#define sub_4011E0 p151_sub_4011E0
static int32_t sub_4011E0(int32_t arg0) {
    int value = (int)42;
    return (int32_t)chosen(value, 1);
}
#define sub_4010E0 p151_sub_4010E0
static int32_t sub_4010E0(int32_t arg0) {
    int value = (int)34;
    return (int32_t)chosen(value, 2);
}
int32_t sub_401000(void) {
    return (uint32_t)(uintptr_t)&g_403000_bytes[896];
}
int32_t sub_401010(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401010 {
        uint8_t gap0[8];
        int64_t var_m18;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        int32_t var_m4;
        uint8_t gap20[32];
    } stack_storage;
    int32_t t14_4;
    int32_t t14_5;
    uint32_t v15_0;

    stack_storage.var_m4 = arg3;
    stack_storage.var_m8 = arg2;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    *(uint32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = 0x401025;
    v15_0 = sub_401000();
    t14_4 = *(int32_t *)(v15_0 + 4);
    *(int32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = t14_4;
    t14_5 = *(int32_t *)v15_0;
    *(int32_t *)&stack_storage.var_m18 = t14_5;
    return (int32_t)__stdio_common_vfprintf(stack_storage.var_m18, (FILE *)stack_storage.var_m10, (const char *)stack_storage.var_mC, (_locale_t)stack_storage.var_m8, (char *)stack_storage.var_m4);
}
int32_t sub_401040(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401040 {
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        int32_t var_C;
        int32_t var_10;
        uint8_t gap24[76];
    } stack_storage;
    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_m4 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m8 = 0;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    return sub_401010(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
}
int32_t sub_401060(void) {
    int32_t v2;
    int32_t v8;
    int32_t v8_0;

    v8_0 = sub_4011E0(7);
    v2 = sub_4010E0(9);
    if (v8_0 == 0x2A && v2 == 0x22) {
        puts("SEH probe passed");
        return 0;
    }
    v8 = (uintptr_t)__acrt_iob_func(2);
    sub_401040(v8, (int32_t)(uintptr_t)("SEH probe failed: plain=%d guarded=%d\n"), v8_0, v2);
    return 1;
}
#undef unk_400000
#undef g_403000_bytes
#undef sub_401060
#undef sub_4011E0
#undef sub_4010E0
#undef sub_401040
#undef sub_401010
#undef sub_401000
_Alignas(16) unsigned char p156_image[65536];
struct slot_p156_g_405000_bytes{unsigned char b[45056];};
#define unk_400000 p156_image
#define g_405000_bytes (*(struct slot_p156_g_405000_bytes *)(p156_image+20480))
#define sub_401570 p156_sub_401570
#define sub_401540 p156_sub_401540
#define sub_401530 p156_sub_401530
#define sub_4014A0 p156_sub_4014A0
int32_t p156_real_sub_4011B0(int32_t arg0);
int32_t p156_real_sub_401330(void);
int32_t p156_real_sub_4013E0(int32_t arg0);
#define sub_4011B0 p156_sub_4011B0
static int32_t sub_4011B0(int32_t arg0) {
    int value = (int)p156_real_sub_4011B0(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(&g_405000_bytes.b[184]) = (uint32_t)chosen(11,2);
    return (int32_t)chosen(value, 1);
}
#define sub_401330 p156_sub_401330
static int32_t sub_401330(void) {
    int value = (int)p156_real_sub_401330();
    return (int32_t)chosen(value, 3);
}
#define sub_4013E0 p156_sub_4013E0
static int32_t sub_4013E0(int32_t arg0) {
    int value = (int)p156_real_sub_4013E0(arg0);
    return (int32_t)chosen(value, 4);
}
int32_t sub_401530(void) {
    return (uint32_t)(uintptr_t)&g_405000_bytes.b[176];
}
int32_t sub_401540(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401540 {
        uint8_t gap0[4];
        uint8_t var_m1C[8];
        int32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        uint8_t gap1C[36];
    } stack_storage;
    int32_t t16_4;
    int32_t t16_5;
    uint32_t v5;

    stack_storage.var_m8 = arg3;
    stack_storage.var_mC = arg2;
    stack_storage.var_m10 = arg1;
    stack_storage.var_m14 = arg0;
    *(uint32_t *)&stack_storage.var_m1C[4] = 0x401558;
    v5 = sub_401530();
    t16_4 = *(int32_t *)(v5 + 4);
    *(int32_t *)&stack_storage.var_m1C[4] = t16_4;
    t16_5 = *(int32_t *)v5;
    *(int32_t *)&stack_storage.var_m1C = t16_5;
    return (int32_t)__stdio_common_vfprintf(*(int64_t *)&stack_storage.var_m1C, (FILE *)stack_storage.var_m14, (const char *)stack_storage.var_m10, (_locale_t)stack_storage.var_mC, (char *)stack_storage.var_m8);
}
int32_t sub_401570(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5) {
    _Alignas(16) struct frame_401570 {
        uint8_t gap0[4];
        int32_t var_m1C;
        int32_t var_m18;
        uint32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        int32_t var_C;
        int32_t var_10;
        int32_t var_14;
        int32_t var_18;
        uint8_t gap3C[68];
    } stack_storage;
    int32_t v3;

    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_14 = arg4;
    stack_storage.var_18 = arg5;
    stack_storage.var_m8 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m10 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m14 = 0;
    stack_storage.var_m18 = arg1;
    stack_storage.var_m1C = arg0;
    v3 = sub_401540(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
    stack_storage.var_mC = v3;
    stack_storage.var_m8 = 0;
    return v3;
}
int32_t sub_4014A0(void) {
    int32_t var_m14;
    int32_t var_m10;
    int32_t var_mC;
    int32_t t30_1;
    int32_t v14;
    int32_t v28_0;
    int32_t v3;
    int32_t v5;
    int32_t v8;

    v28_0 = sub_4011B0(7);
    var_m14 = v28_0;
    var_m10 = *(int32_t *)(uintptr_t)(&g_405000_bytes.b[184]);
    v3 = sub_401330();
    var_mC = v3;
    v5 = sub_4013E0(0xD);
    t30_1 = var_m14;
    if (t30_1 == 0x2A && var_m10 == 0xB && var_mC == 0x2A && v5 == 0x2A) {
        puts("C++ EH probe passed");
        v8 = 0;
        return v8;
    }
    v14 = (uintptr_t)__acrt_iob_func(2);
    sub_401570(v14, (int32_t)(uintptr_t)("C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n"), t30_1, var_m10, var_mC, v5);
    v8 = 1;
    return v8;
}
#undef unk_400000
#undef g_405000_bytes
#undef sub_4014A0
#undef sub_4011B0
#undef sub_401330
#undef sub_4013E0
#undef sub_401570
#undef sub_401540
#undef sub_401530
_Alignas(16) unsigned char p157_image[65536];
#define unk_400000 p157_image
#define g_404000_bytes (p157_image+16384)
#define sub_401290 p157_sub_401290
#define sub_401260 p157_sub_401260
#define sub_401250 p157_sub_401250
#define sub_4011E0 p157_sub_4011E0
#define sub_401040 p157_sub_401040
static int32_t sub_401040(int32_t arg0) {
    int value = (int)42;
    return (int32_t)chosen(value, 1);
}
#define sub_4010E0 p157_sub_4010E0
static int32_t sub_4010E0(int32_t arg0) {
    int value = (int)34;
    return (int32_t)chosen(value, 2);
}
int32_t sub_401250(void) {
    return (uint32_t)(uintptr_t)&g_404000_bytes[976];
}
int32_t sub_401260(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401260 {
        uint8_t gap0[4];
        uint8_t var_m1C[8];
        int32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        uint8_t gap1C[36];
    } stack_storage;
    int32_t t16_4;
    int32_t t16_5;
    uint32_t v5;

    stack_storage.var_m8 = arg3;
    stack_storage.var_mC = arg2;
    stack_storage.var_m10 = arg1;
    stack_storage.var_m14 = arg0;
    *(uint32_t *)&stack_storage.var_m1C[4] = 0x401278;
    v5 = sub_401250();
    t16_4 = *(int32_t *)(v5 + 4);
    *(int32_t *)&stack_storage.var_m1C[4] = t16_4;
    t16_5 = *(int32_t *)v5;
    *(int32_t *)&stack_storage.var_m1C = t16_5;
    return (int32_t)__stdio_common_vfprintf(*(int64_t *)&stack_storage.var_m1C, (FILE *)stack_storage.var_m14, (const char *)stack_storage.var_m10, (_locale_t)stack_storage.var_mC, (char *)stack_storage.var_m8);
}
int32_t sub_401290(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401290 {
        uint8_t gap0[4];
        int32_t var_m1C;
        int32_t var_m18;
        uint32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        int32_t var_C;
        int32_t var_10;
        uint8_t gap34[76];
    } stack_storage;
    int32_t v3;

    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_m8 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m10 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m14 = 0;
    stack_storage.var_m18 = arg1;
    stack_storage.var_m1C = arg0;
    v3 = sub_401260(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
    stack_storage.var_mC = v3;
    stack_storage.var_m8 = 0;
    return v3;
}
int32_t sub_4011E0(void) {
    int32_t var_mC;
    int32_t t26;
    int32_t v2;
    int32_t v24_0;
    int32_t v5;
    int32_t v9;

    v24_0 = sub_401040(7);
    var_mC = v24_0;
    v2 = sub_4010E0(9);
    t26 = var_mC;
    if (t26 == 0x2A && v2 == 0x22) {
        puts((void *)(uintptr_t)(uint32_t)(uintptr_t)&g_404000_bytes[40] /* "SEH probe passed" */);
        v5 = 0;
        return v5;
    }
    v9 = (uintptr_t)__acrt_iob_func(2);
    sub_401290(v9, (uint32_t)(uintptr_t)&g_404000_bytes[0] /* "SEH probe failed: plain=%d guarded=%d\n" */, t26, v2);
    v5 = 1;
    return v5;
}
#undef unk_400000
#undef g_404000_bytes
#undef sub_4011E0
#undef sub_401040
#undef sub_4010E0
#undef sub_401290
#undef sub_401260
#undef sub_401250
_Alignas(16) unsigned char p162_image[65536];
struct slot_p162_g_404000_bytes{unsigned char b[49152];};
#define unk_400000 p162_image
#define g_404000_bytes (*(struct slot_p162_g_404000_bytes *)(p162_image+16384))
#define sub_401370 p162_sub_401370
#define sub_401340 p162_sub_401340
#define sub_401330 p162_sub_401330
#define sub_401390 p162_sub_401390
int32_t p162_real_sub_401170(int32_t arg0);
int32_t p162_real_sub_4012B0(void);
int32_t p162_real_sub_4010D0(int32_t arg0);
#define sub_401170 p162_sub_401170
static int32_t sub_401170(int32_t arg0) {
    int value = (int)p162_real_sub_401170(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(&g_404000_bytes.b[184]) = (uint32_t)chosen(11,2);
    return (int32_t)chosen(value, 1);
}
#define sub_4012B0 p162_sub_4012B0
static int32_t sub_4012B0(void) {
    int value = (int)p162_real_sub_4012B0();
    return (int32_t)chosen(value, 3);
}
#define sub_4010D0 p162_sub_4010D0
static int32_t sub_4010D0(int32_t arg0) {
    int value = (int)p162_real_sub_4010D0(arg0);
    return (int32_t)chosen(value, 4);
}
int32_t sub_401330(void) {
    return (uint32_t)(uintptr_t)&g_404000_bytes.b[176];
}
int32_t sub_401340(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401340 {
        uint8_t gap0[8];
        int64_t var_m18;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        int32_t var_m4;
        uint8_t gap20[32];
    } stack_storage;
    int32_t t14_4;
    int32_t t14_5;
    uint32_t v15_0;

    stack_storage.var_m4 = arg3;
    stack_storage.var_m8 = arg2;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    *(uint32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = 0x401355;
    v15_0 = sub_401330();
    t14_4 = *(int32_t *)(v15_0 + 4);
    *(int32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = t14_4;
    t14_5 = *(int32_t *)v15_0;
    *(int32_t *)&stack_storage.var_m18 = t14_5;
    return (int32_t)__stdio_common_vfprintf(stack_storage.var_m18, (FILE *)stack_storage.var_m10, (const char *)stack_storage.var_mC, (_locale_t)stack_storage.var_m8, (char *)stack_storage.var_m4);
}
int32_t sub_401370(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5) {
    _Alignas(16) struct frame_401370 {
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        int32_t var_C;
        int32_t var_10;
        int32_t var_14;
        int32_t var_18;
        uint8_t gap2C[68];
    } stack_storage;
    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_14 = arg4;
    stack_storage.var_18 = arg5;
    stack_storage.var_m4 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m8 = 0;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    return sub_401340(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
}
int32_t sub_401390(void) {
    int32_t t17;
    int32_t v12;
    int32_t v14_0;
    int32_t v2;
    int32_t v4;

    v14_0 = sub_401170(7);
    t17 = *(int32_t *)(uintptr_t)(&g_404000_bytes.b[184]);
    v2 = sub_4012B0();
    v4 = sub_4010D0(0xD);
    if (v14_0 == 0x2A && t17 == 0xB && v2 == v14_0 && v4 == v14_0) {
        puts("C++ EH probe passed");
        return 0;
    }
    v12 = (uintptr_t)__acrt_iob_func(2);
    sub_401370(v12, (int32_t)(uintptr_t)("C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n"), v14_0, t17, v2, v4);
    return 1;
}
#undef unk_400000
#undef g_404000_bytes
#undef sub_401390
#undef sub_401170
#undef sub_4012B0
#undef sub_4010D0
#undef sub_401370
#undef sub_401340
#undef sub_401330
_Alignas(16) unsigned char p163_image[65536];
#define unk_400000 p163_image
#define g_403000_bytes (p163_image+12288)
#define sub_401040 p163_sub_401040
#define sub_401010 p163_sub_401010
#define sub_401000 p163_sub_401000
#define sub_401060 p163_sub_401060
#define sub_4011C0 p163_sub_4011C0
static int32_t sub_4011C0(int32_t arg0) {
    int value = (int)42;
    return (int32_t)chosen(value, 1);
}
#define sub_4010E0 p163_sub_4010E0
static int32_t sub_4010E0(int32_t arg0) {
    int value = (int)34;
    return (int32_t)chosen(value, 2);
}
int32_t sub_401000(void) {
    return (uint32_t)(uintptr_t)&g_403000_bytes[904];
}
int32_t sub_401010(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401010 {
        uint8_t gap0[8];
        int64_t var_m18;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        int32_t var_m4;
        uint8_t gap20[32];
    } stack_storage;
    int32_t t14_4;
    int32_t t14_5;
    uint32_t v15_0;

    stack_storage.var_m4 = arg3;
    stack_storage.var_m8 = arg2;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    *(uint32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = 0x401025;
    v15_0 = sub_401000();
    t14_4 = *(int32_t *)(v15_0 + 4);
    *(int32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = t14_4;
    t14_5 = *(int32_t *)v15_0;
    *(int32_t *)&stack_storage.var_m18 = t14_5;
    return (int32_t)__stdio_common_vfprintf(stack_storage.var_m18, (FILE *)stack_storage.var_m10, (const char *)stack_storage.var_mC, (_locale_t)stack_storage.var_m8, (char *)stack_storage.var_m4);
}
int32_t sub_401040(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401040 {
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        int32_t var_C;
        int32_t var_10;
        uint8_t gap24[76];
    } stack_storage;
    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_m4 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m8 = 0;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    return sub_401010(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
}
int32_t sub_401060(void) {
    int32_t v2;
    int32_t v8;
    int32_t v8_0;

    v8_0 = sub_4011C0(7);
    v2 = sub_4010E0(9);
    if (v8_0 == 0x2A && v2 == 0x22) {
        puts("SEH probe passed");
        return 0;
    }
    v8 = (uintptr_t)__acrt_iob_func(2);
    sub_401040(v8, (int32_t)(uintptr_t)("SEH probe failed: plain=%d guarded=%d\n"), v8_0, v2);
    return 1;
}
#undef unk_400000
#undef g_403000_bytes
#undef sub_401060
#undef sub_4011C0
#undef sub_4010E0
#undef sub_401040
#undef sub_401010
#undef sub_401000
_Alignas(16) unsigned char p240_image[65536];
struct slot_p240_g_405000_bytes{unsigned char b[45056];};
#define unk_400000 p240_image
#define g_405000_bytes (*(struct slot_p240_g_405000_bytes *)(p240_image+20480))
#define sub_4015A0 p240_sub_4015A0
#define sub_401570 p240_sub_401570
#define sub_401560 p240_sub_401560
#define sub_4014D0 p240_sub_4014D0
int32_t p240_real_sub_4011B0(int32_t arg0);
int32_t p240_real_sub_401340(void);
int32_t p240_real_sub_4013F0(int32_t arg0);
#define sub_4011B0 p240_sub_4011B0
static int32_t sub_4011B0(int32_t arg0) {
    int value = (int)p240_real_sub_4011B0(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(&g_405000_bytes.b[256]) = (uint32_t)chosen(11,2);
    return (int32_t)chosen(value, 1);
}
#define sub_401340 p240_sub_401340
static int32_t sub_401340(void) {
    int value = (int)p240_real_sub_401340();
    return (int32_t)chosen(value, 3);
}
#define sub_4013F0 p240_sub_4013F0
static int32_t sub_4013F0(int32_t arg0) {
    int value = (int)p240_real_sub_4013F0(arg0);
    return (int32_t)chosen(value, 4);
}
int32_t sub_401560(void) {
    return (uint32_t)(uintptr_t)&g_405000_bytes.b[248];
}
int32_t sub_401570(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401570 {
        uint8_t gap0[4];
        uint8_t var_m1C[8];
        int32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        uint8_t gap1C[36];
    } stack_storage;
    int32_t t16_4;
    int32_t t16_5;
    uint32_t v5;

    stack_storage.var_m8 = arg3;
    stack_storage.var_mC = arg2;
    stack_storage.var_m10 = arg1;
    stack_storage.var_m14 = arg0;
    *(uint32_t *)&stack_storage.var_m1C[4] = 0x401588;
    v5 = sub_401560();
    t16_4 = *(int32_t *)(v5 + 4);
    *(int32_t *)&stack_storage.var_m1C[4] = t16_4;
    t16_5 = *(int32_t *)v5;
    *(int32_t *)&stack_storage.var_m1C = t16_5;
    return (int32_t)__stdio_common_vfprintf(*(int64_t *)&stack_storage.var_m1C, (FILE *)stack_storage.var_m14, (const char *)stack_storage.var_m10, (_locale_t)stack_storage.var_mC, (char *)stack_storage.var_m8);
}
int32_t sub_4015A0(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5) {
    _Alignas(16) struct frame_4015A0 {
        uint8_t gap0[4];
        int32_t var_m1C;
        int32_t var_m18;
        uint32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        int32_t var_C;
        int32_t var_10;
        int32_t var_14;
        int32_t var_18;
        uint8_t gap3C[68];
    } stack_storage;
    int32_t v3;

    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_14 = arg4;
    stack_storage.var_18 = arg5;
    stack_storage.var_m8 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m10 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m14 = 0;
    stack_storage.var_m18 = arg1;
    stack_storage.var_m1C = arg0;
    v3 = sub_401570(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
    stack_storage.var_mC = v3;
    stack_storage.var_m8 = 0;
    return v3;
}
int32_t sub_4014D0(void) {
    int32_t var_m14;
    int32_t var_m10;
    int32_t var_mC;
    int32_t t30_1;
    int32_t v14;
    int32_t v28_0;
    int32_t v3;
    int32_t v5;
    int32_t v8;

    v28_0 = sub_4011B0(7);
    var_m14 = v28_0;
    var_m10 = *(int32_t *)(uintptr_t)(&g_405000_bytes.b[256]);
    v3 = sub_401340();
    var_mC = v3;
    v5 = sub_4013F0(0xD);
    t30_1 = var_m14;
    if (t30_1 == 0x2A && var_m10 == 0xB && var_mC == 0x2A && v5 == 0x2A) {
        puts("C++ EH probe passed");
        v8 = 0;
        return v8;
    }
    v14 = (uintptr_t)__acrt_iob_func(2);
    sub_4015A0(v14, (int32_t)(uintptr_t)("C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n"), t30_1, var_m10, var_mC, v5);
    v8 = 1;
    return v8;
}
#undef unk_400000
#undef g_405000_bytes
#undef sub_4014D0
#undef sub_4011B0
#undef sub_401340
#undef sub_4013F0
#undef sub_4015A0
#undef sub_401570
#undef sub_401560
_Alignas(16) unsigned char p241_image[65536];
#define unk_400000 p241_image
#define g_404000_bytes (p241_image+16384)
#define sub_4012C0 p241_sub_4012C0
#define sub_401290 p241_sub_401290
#define sub_401280 p241_sub_401280
#define sub_401210 p241_sub_401210
#define sub_401040 p241_sub_401040
static int32_t sub_401040(int32_t arg0) {
    int value = (int)42;
    return (int32_t)chosen(value, 1);
}
#define sub_4010F0 p241_sub_4010F0
static int32_t sub_4010F0(int32_t arg0) {
    int value = (int)34;
    return (int32_t)chosen(value, 2);
}
int32_t sub_401280(void) {
    return (uint32_t)(uintptr_t)&g_404000_bytes[256];
}
int32_t sub_401290(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401290 {
        uint8_t gap0[4];
        uint8_t var_m1C[8];
        int32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        uint8_t gap1C[36];
    } stack_storage;
    int32_t t16_4;
    int32_t t16_5;
    uint32_t v5;

    stack_storage.var_m8 = arg3;
    stack_storage.var_mC = arg2;
    stack_storage.var_m10 = arg1;
    stack_storage.var_m14 = arg0;
    *(uint32_t *)&stack_storage.var_m1C[4] = 0x4012A8;
    v5 = sub_401280();
    t16_4 = *(int32_t *)(v5 + 4);
    *(int32_t *)&stack_storage.var_m1C[4] = t16_4;
    t16_5 = *(int32_t *)v5;
    *(int32_t *)&stack_storage.var_m1C = t16_5;
    return (int32_t)__stdio_common_vfprintf(*(int64_t *)&stack_storage.var_m1C, (FILE *)stack_storage.var_m14, (const char *)stack_storage.var_m10, (_locale_t)stack_storage.var_mC, (char *)stack_storage.var_m8);
}
int32_t sub_4012C0(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_4012C0 {
        uint8_t gap0[4];
        int32_t var_m1C;
        int32_t var_m18;
        uint32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        int32_t var_C;
        int32_t var_10;
        uint8_t gap34[76];
    } stack_storage;
    int32_t v3;

    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_m8 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m10 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m14 = 0;
    stack_storage.var_m18 = arg1;
    stack_storage.var_m1C = arg0;
    v3 = sub_401290(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
    stack_storage.var_mC = v3;
    stack_storage.var_m8 = 0;
    return v3;
}
int32_t sub_401210(void) {
    int32_t var_mC;
    int32_t t26;
    int32_t v2;
    int32_t v24_0;
    int32_t v5;
    int32_t v9;

    v24_0 = sub_401040(7);
    var_mC = v24_0;
    v2 = sub_4010F0(9);
    t26 = var_mC;
    if (t26 == 0x2A && v2 == 0x22) {
        puts((void *)(uintptr_t)(uint32_t)(uintptr_t)&g_404000_bytes[40] /* "SEH probe passed" */);
        v5 = 0;
        return v5;
    }
    v9 = (uintptr_t)__acrt_iob_func(2);
    sub_4012C0(v9, (uint32_t)(uintptr_t)&g_404000_bytes[0] /* "SEH probe failed: plain=%d guarded=%d\n" */, t26, v2);
    v5 = 1;
    return v5;
}
#undef unk_400000
#undef g_404000_bytes
#undef sub_401210
#undef sub_401040
#undef sub_4010F0
#undef sub_4012C0
#undef sub_401290
#undef sub_401280
_Alignas(16) unsigned char p246_image[65536];
struct slot_p246_g_404000_bytes{unsigned char b[49152];};
#define unk_400000 p246_image
#define g_404000_bytes (*(struct slot_p246_g_404000_bytes *)(p246_image+16384))
#define sub_4013A0 p246_sub_4013A0
#define sub_401370 p246_sub_401370
#define sub_401360 p246_sub_401360
#define sub_4013C0 p246_sub_4013C0
int32_t p246_real_sub_401190(int32_t arg0);
int32_t p246_real_sub_4012E0(void);
int32_t p246_real_sub_4010E0(int32_t arg0);
#define sub_401190 p246_sub_401190
static int32_t sub_401190(int32_t arg0) {
    int value = (int)p246_real_sub_401190(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(&g_404000_bytes.b[256]) = (uint32_t)chosen(11,2);
    return (int32_t)chosen(value, 1);
}
#define sub_4012E0 p246_sub_4012E0
static int32_t sub_4012E0(void) {
    int value = (int)p246_real_sub_4012E0();
    return (int32_t)chosen(value, 3);
}
#define sub_4010E0 p246_sub_4010E0
static int32_t sub_4010E0(int32_t arg0) {
    int value = (int)p246_real_sub_4010E0(arg0);
    return (int32_t)chosen(value, 4);
}
int32_t sub_401360(void) {
    return (uint32_t)(uintptr_t)&g_404000_bytes.b[248];
}
int32_t sub_401370(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401370 {
        uint8_t gap0[8];
        int64_t var_m18;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        int32_t var_m4;
        uint8_t gap20[32];
    } stack_storage;
    int32_t t14_4;
    int32_t t14_5;
    uint32_t v15_0;

    stack_storage.var_m4 = arg3;
    stack_storage.var_m8 = arg2;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    *(uint32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = 0x401385;
    v15_0 = sub_401360();
    t14_4 = *(int32_t *)(v15_0 + 4);
    *(int32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = t14_4;
    t14_5 = *(int32_t *)v15_0;
    *(int32_t *)&stack_storage.var_m18 = t14_5;
    return (int32_t)__stdio_common_vfprintf(stack_storage.var_m18, (FILE *)stack_storage.var_m10, (const char *)stack_storage.var_mC, (_locale_t)stack_storage.var_m8, (char *)stack_storage.var_m4);
}
int32_t sub_4013A0(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5) {
    _Alignas(16) struct frame_4013A0 {
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        int32_t var_C;
        int32_t var_10;
        int32_t var_14;
        int32_t var_18;
        uint8_t gap2C[68];
    } stack_storage;
    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_14 = arg4;
    stack_storage.var_18 = arg5;
    stack_storage.var_m4 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m8 = 0;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    return sub_401370(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
}
int32_t sub_4013C0(void) {
    int32_t t17;
    int32_t v12;
    int32_t v14_0;
    int32_t v2;
    int32_t v4;

    v14_0 = sub_401190(7);
    t17 = *(int32_t *)(uintptr_t)(&g_404000_bytes.b[256]);
    v2 = sub_4012E0();
    v4 = sub_4010E0(0xD);
    if (v14_0 == 0x2A && t17 == 0xB && v2 == v14_0 && v4 == v14_0) {
        puts("C++ EH probe passed");
        return 0;
    }
    v12 = (uintptr_t)__acrt_iob_func(2);
    sub_4013A0(v12, (int32_t)(uintptr_t)("C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n"), v14_0, t17, v2, v4);
    return 1;
}
#undef unk_400000
#undef g_404000_bytes
#undef sub_4013C0
#undef sub_401190
#undef sub_4012E0
#undef sub_4010E0
#undef sub_4013A0
#undef sub_401370
#undef sub_401360
_Alignas(16) unsigned char p247_image[65536];
#define unk_400000 p247_image
#define g_403000_bytes (p247_image+12288)
#define sub_401040 p247_sub_401040
#define sub_401010 p247_sub_401010
#define sub_401000 p247_sub_401000
#define sub_401060 p247_sub_401060
#define sub_4011D0 p247_sub_4011D0
static int32_t sub_4011D0(int32_t arg0) {
    int value = (int)42;
    return (int32_t)chosen(value, 1);
}
#define sub_4010E0 p247_sub_4010E0
static int32_t sub_4010E0(int32_t arg0) {
    int value = (int)34;
    return (int32_t)chosen(value, 2);
}
int32_t sub_401000(void) {
    return (uint32_t)(uintptr_t)&g_403000_bytes[176];
}
int32_t sub_401010(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401010 {
        uint8_t gap0[8];
        int64_t var_m18;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        int32_t var_m4;
        uint8_t gap20[32];
    } stack_storage;
    int32_t t14_4;
    int32_t t14_5;
    uint32_t v15_0;

    stack_storage.var_m4 = arg3;
    stack_storage.var_m8 = arg2;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    *(uint32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = 0x401025;
    v15_0 = sub_401000();
    t14_4 = *(int32_t *)(v15_0 + 4);
    *(int32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = t14_4;
    t14_5 = *(int32_t *)v15_0;
    *(int32_t *)&stack_storage.var_m18 = t14_5;
    return (int32_t)__stdio_common_vfprintf(stack_storage.var_m18, (FILE *)stack_storage.var_m10, (const char *)stack_storage.var_mC, (_locale_t)stack_storage.var_m8, (char *)stack_storage.var_m4);
}
int32_t sub_401040(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401040 {
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        int32_t var_C;
        int32_t var_10;
        uint8_t gap24[76];
    } stack_storage;
    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_m4 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m8 = 0;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    return sub_401010(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
}
int32_t sub_401060(void) {
    int32_t v2;
    int32_t v8;
    int32_t v8_0;

    v8_0 = sub_4011D0(7);
    v2 = sub_4010E0(9);
    if (v8_0 == 0x2A && v2 == 0x22) {
        puts("SEH probe passed");
        return 0;
    }
    v8 = (uintptr_t)__acrt_iob_func(2);
    sub_401040(v8, (int32_t)(uintptr_t)("SEH probe failed: plain=%d guarded=%d\n"), v8_0, v2);
    return 1;
}
#undef unk_400000
#undef g_403000_bytes
#undef sub_401060
#undef sub_4011D0
#undef sub_4010E0
#undef sub_401040
#undef sub_401010
#undef sub_401000
_Alignas(16) unsigned char p252_image[65536];
struct slot_p252_g_405000_bytes{unsigned char b[45056];};
#define unk_400000 p252_image
#define g_405000_bytes (*(struct slot_p252_g_405000_bytes *)(p252_image+20480))
#define sub_401570 p252_sub_401570
#define sub_401540 p252_sub_401540
#define sub_401530 p252_sub_401530
#define sub_4014A0 p252_sub_4014A0
int32_t p252_real_sub_4011B0(int32_t arg0);
int32_t p252_real_sub_401330(void);
int32_t p252_real_sub_4013E0(int32_t arg0);
#define sub_4011B0 p252_sub_4011B0
static int32_t sub_4011B0(int32_t arg0) {
    int value = (int)p252_real_sub_4011B0(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(&g_405000_bytes.b[312]) = (uint32_t)chosen(11,2);
    return (int32_t)chosen(value, 1);
}
#define sub_401330 p252_sub_401330
static int32_t sub_401330(void) {
    int value = (int)p252_real_sub_401330();
    return (int32_t)chosen(value, 3);
}
#define sub_4013E0 p252_sub_4013E0
static int32_t sub_4013E0(int32_t arg0) {
    int value = (int)p252_real_sub_4013E0(arg0);
    return (int32_t)chosen(value, 4);
}
int32_t sub_401530(void) {
    return (uint32_t)(uintptr_t)&g_405000_bytes.b[304];
}
int32_t sub_401540(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401540 {
        uint8_t gap0[4];
        uint8_t var_m1C[8];
        int32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        uint8_t gap1C[36];
    } stack_storage;
    int32_t t16_4;
    int32_t t16_5;
    uint32_t v5;

    stack_storage.var_m8 = arg3;
    stack_storage.var_mC = arg2;
    stack_storage.var_m10 = arg1;
    stack_storage.var_m14 = arg0;
    *(uint32_t *)&stack_storage.var_m1C[4] = 0x401558;
    v5 = sub_401530();
    t16_4 = *(int32_t *)(v5 + 4);
    *(int32_t *)&stack_storage.var_m1C[4] = t16_4;
    t16_5 = *(int32_t *)v5;
    *(int32_t *)&stack_storage.var_m1C = t16_5;
    return (int32_t)__stdio_common_vfprintf(*(int64_t *)&stack_storage.var_m1C, (FILE *)stack_storage.var_m14, (const char *)stack_storage.var_m10, (_locale_t)stack_storage.var_mC, (char *)stack_storage.var_m8);
}
int32_t sub_401570(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5) {
    _Alignas(16) struct frame_401570 {
        uint8_t gap0[4];
        int32_t var_m1C;
        int32_t var_m18;
        uint32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        int32_t var_C;
        int32_t var_10;
        int32_t var_14;
        int32_t var_18;
        uint8_t gap3C[68];
    } stack_storage;
    int32_t v3;

    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_14 = arg4;
    stack_storage.var_18 = arg5;
    stack_storage.var_m8 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m10 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m14 = 0;
    stack_storage.var_m18 = arg1;
    stack_storage.var_m1C = arg0;
    v3 = sub_401540(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
    stack_storage.var_mC = v3;
    stack_storage.var_m8 = 0;
    return v3;
}
int32_t sub_4014A0(void) {
    int32_t var_m14;
    int32_t var_m10;
    int32_t var_mC;
    int32_t t30_1;
    int32_t v14;
    int32_t v28_0;
    int32_t v3;
    int32_t v5;
    int32_t v8;

    v28_0 = sub_4011B0(7);
    var_m14 = v28_0;
    var_m10 = *(int32_t *)(uintptr_t)(&g_405000_bytes.b[312]);
    v3 = sub_401330();
    var_mC = v3;
    v5 = sub_4013E0(0xD);
    t30_1 = var_m14;
    if (t30_1 == 0x2A && var_m10 == 0xB && var_mC == 0x2A && v5 == 0x2A) {
        puts("C++ EH probe passed");
        v8 = 0;
        return v8;
    }
    v14 = (uintptr_t)__acrt_iob_func(2);
    sub_401570(v14, (int32_t)(uintptr_t)("C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n"), t30_1, var_m10, var_mC, v5);
    v8 = 1;
    return v8;
}
#undef unk_400000
#undef g_405000_bytes
#undef sub_4014A0
#undef sub_4011B0
#undef sub_401330
#undef sub_4013E0
#undef sub_401570
#undef sub_401540
#undef sub_401530
_Alignas(16) unsigned char p253_image[65536];
#define unk_400000 p253_image
#define g_404000_bytes (p253_image+16384)
#define sub_401290 p253_sub_401290
#define sub_401260 p253_sub_401260
#define sub_401250 p253_sub_401250
#define sub_4011E0 p253_sub_4011E0
#define sub_401040 p253_sub_401040
static int32_t sub_401040(int32_t arg0) {
    int value = (int)42;
    return (int32_t)chosen(value, 1);
}
#define sub_4010E0 p253_sub_4010E0
static int32_t sub_4010E0(int32_t arg0) {
    int value = (int)34;
    return (int32_t)chosen(value, 2);
}
int32_t sub_401250(void) {
    return (uint32_t)(uintptr_t)&g_404000_bytes[312];
}
int32_t sub_401260(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401260 {
        uint8_t gap0[4];
        uint8_t var_m1C[8];
        int32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        uint8_t gap1C[36];
    } stack_storage;
    int32_t t16_4;
    int32_t t16_5;
    uint32_t v5;

    stack_storage.var_m8 = arg3;
    stack_storage.var_mC = arg2;
    stack_storage.var_m10 = arg1;
    stack_storage.var_m14 = arg0;
    *(uint32_t *)&stack_storage.var_m1C[4] = 0x401278;
    v5 = sub_401250();
    t16_4 = *(int32_t *)(v5 + 4);
    *(int32_t *)&stack_storage.var_m1C[4] = t16_4;
    t16_5 = *(int32_t *)v5;
    *(int32_t *)&stack_storage.var_m1C = t16_5;
    return (int32_t)__stdio_common_vfprintf(*(int64_t *)&stack_storage.var_m1C, (FILE *)stack_storage.var_m14, (const char *)stack_storage.var_m10, (_locale_t)stack_storage.var_mC, (char *)stack_storage.var_m8);
}
int32_t sub_401290(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401290 {
        uint8_t gap0[4];
        int32_t var_m1C;
        int32_t var_m18;
        uint32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        int32_t var_C;
        int32_t var_10;
        uint8_t gap34[76];
    } stack_storage;
    int32_t v3;

    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_m8 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m10 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m14 = 0;
    stack_storage.var_m18 = arg1;
    stack_storage.var_m1C = arg0;
    v3 = sub_401260(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
    stack_storage.var_mC = v3;
    stack_storage.var_m8 = 0;
    return v3;
}
int32_t sub_4011E0(void) {
    int32_t var_mC;
    int32_t t26;
    int32_t v2;
    int32_t v24_0;
    int32_t v5;
    int32_t v9;

    v24_0 = sub_401040(7);
    var_mC = v24_0;
    v2 = sub_4010E0(9);
    t26 = var_mC;
    if (t26 == 0x2A && v2 == 0x22) {
        puts((void *)(uintptr_t)(uint32_t)(uintptr_t)&g_404000_bytes[40] /* "SEH probe passed" */);
        v5 = 0;
        return v5;
    }
    v9 = (uintptr_t)__acrt_iob_func(2);
    sub_401290(v9, (uint32_t)(uintptr_t)&g_404000_bytes[0] /* "SEH probe failed: plain=%d guarded=%d\n" */, t26, v2);
    v5 = 1;
    return v5;
}
#undef unk_400000
#undef g_404000_bytes
#undef sub_4011E0
#undef sub_401040
#undef sub_4010E0
#undef sub_401290
#undef sub_401260
#undef sub_401250
_Alignas(16) unsigned char p258_image[65536];
struct slot_p258_g_404000_bytes{unsigned char b[49152];};
#define unk_400000 p258_image
#define g_404000_bytes (*(struct slot_p258_g_404000_bytes *)(p258_image+16384))
#define sub_401380 p258_sub_401380
#define sub_401350 p258_sub_401350
#define sub_401340 p258_sub_401340
#define sub_4013A0 p258_sub_4013A0
int32_t p258_real_sub_401180(int32_t arg0);
int32_t p258_real_sub_4012C0(void);
int32_t p258_real_sub_4010E0(int32_t arg0);
#define sub_401180 p258_sub_401180
static int32_t sub_401180(int32_t arg0) {
    int value = (int)p258_real_sub_401180(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(&g_404000_bytes.b[312]) = (uint32_t)chosen(11,2);
    return (int32_t)chosen(value, 1);
}
#define sub_4012C0 p258_sub_4012C0
static int32_t sub_4012C0(void) {
    int value = (int)p258_real_sub_4012C0();
    return (int32_t)chosen(value, 3);
}
#define sub_4010E0 p258_sub_4010E0
static int32_t sub_4010E0(int32_t arg0) {
    int value = (int)p258_real_sub_4010E0(arg0);
    return (int32_t)chosen(value, 4);
}
int32_t sub_401340(void) {
    return (uint32_t)(uintptr_t)&g_404000_bytes.b[304];
}
int32_t sub_401350(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401350 {
        uint8_t gap0[8];
        int64_t var_m18;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        int32_t var_m4;
        uint8_t gap20[32];
    } stack_storage;
    int32_t t14_4;
    int32_t t14_5;
    uint32_t v15_0;

    stack_storage.var_m4 = arg3;
    stack_storage.var_m8 = arg2;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    *(uint32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = 0x401365;
    v15_0 = sub_401340();
    t14_4 = *(int32_t *)(v15_0 + 4);
    *(int32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = t14_4;
    t14_5 = *(int32_t *)v15_0;
    *(int32_t *)&stack_storage.var_m18 = t14_5;
    return (int32_t)__stdio_common_vfprintf(stack_storage.var_m18, (FILE *)stack_storage.var_m10, (const char *)stack_storage.var_mC, (_locale_t)stack_storage.var_m8, (char *)stack_storage.var_m4);
}
int32_t sub_401380(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5) {
    _Alignas(16) struct frame_401380 {
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        int32_t var_C;
        int32_t var_10;
        int32_t var_14;
        int32_t var_18;
        uint8_t gap2C[68];
    } stack_storage;
    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_14 = arg4;
    stack_storage.var_18 = arg5;
    stack_storage.var_m4 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m8 = 0;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    return sub_401350(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
}
int32_t sub_4013A0(void) {
    int32_t t17;
    int32_t v12;
    int32_t v14_0;
    int32_t v2;
    int32_t v4;

    v14_0 = sub_401180(7);
    t17 = *(int32_t *)(uintptr_t)(&g_404000_bytes.b[312]);
    v2 = sub_4012C0();
    v4 = sub_4010E0(0xD);
    if (v14_0 == 0x2A && t17 == 0xB && v2 == v14_0 && v4 == v14_0) {
        puts("C++ EH probe passed");
        return 0;
    }
    v12 = (uintptr_t)__acrt_iob_func(2);
    sub_401380(v12, (int32_t)(uintptr_t)("C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n"), v14_0, t17, v2, v4);
    return 1;
}
#undef unk_400000
#undef g_404000_bytes
#undef sub_4013A0
#undef sub_401180
#undef sub_4012C0
#undef sub_4010E0
#undef sub_401380
#undef sub_401350
#undef sub_401340
_Alignas(16) unsigned char p259_image[65536];
#define unk_400000 p259_image
#define g_403000_bytes (p259_image+12288)
#define sub_401040 p259_sub_401040
#define sub_401010 p259_sub_401010
#define sub_401000 p259_sub_401000
#define sub_401060 p259_sub_401060
#define sub_4011C0 p259_sub_4011C0
static int32_t sub_4011C0(int32_t arg0) {
    int value = (int)42;
    return (int32_t)chosen(value, 1);
}
#define sub_4010E0 p259_sub_4010E0
static int32_t sub_4010E0(int32_t arg0) {
    int value = (int)34;
    return (int32_t)chosen(value, 2);
}
int32_t sub_401000(void) {
    return (uint32_t)(uintptr_t)&g_403000_bytes[232];
}
int32_t sub_401010(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401010 {
        uint8_t gap0[8];
        int64_t var_m18;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        int32_t var_m4;
        uint8_t gap20[32];
    } stack_storage;
    int32_t t14_4;
    int32_t t14_5;
    uint32_t v15_0;

    stack_storage.var_m4 = arg3;
    stack_storage.var_m8 = arg2;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    *(uint32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = 0x401025;
    v15_0 = sub_401000();
    t14_4 = *(int32_t *)(v15_0 + 4);
    *(int32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = t14_4;
    t14_5 = *(int32_t *)v15_0;
    *(int32_t *)&stack_storage.var_m18 = t14_5;
    return (int32_t)__stdio_common_vfprintf(stack_storage.var_m18, (FILE *)stack_storage.var_m10, (const char *)stack_storage.var_mC, (_locale_t)stack_storage.var_m8, (char *)stack_storage.var_m4);
}
int32_t sub_401040(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401040 {
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        int32_t var_C;
        int32_t var_10;
        uint8_t gap24[76];
    } stack_storage;
    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_m4 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m8 = 0;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    return sub_401010(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
}
int32_t sub_401060(void) {
    int32_t v2;
    int32_t v8;
    int32_t v8_0;

    v8_0 = sub_4011C0(7);
    v2 = sub_4010E0(9);
    if (v8_0 == 0x2A && v2 == 0x22) {
        puts("SEH probe passed");
        return 0;
    }
    v8 = (uintptr_t)__acrt_iob_func(2);
    sub_401040(v8, (int32_t)(uintptr_t)("SEH probe failed: plain=%d guarded=%d\n"), v8_0, v2);
    return 1;
}
#undef unk_400000
#undef g_403000_bytes
#undef sub_401060
#undef sub_4011C0
#undef sub_4010E0
#undef sub_401040
#undef sub_401010
#undef sub_401000
_Alignas(16) unsigned char p312_image[65536];
struct slot_p312_g_405000_bytes{unsigned char b[45056];};
#define unk_400000 p312_image
#define g_405000_bytes (*(struct slot_p312_g_405000_bytes *)(p312_image+20480))
#define sub_4015A0 p312_sub_4015A0
#define sub_401570 p312_sub_401570
#define sub_401560 p312_sub_401560
#define sub_4014D0 p312_sub_4014D0
int32_t p312_real_sub_4011B0(int32_t arg0);
int32_t p312_real_sub_401340(void);
int32_t p312_real_sub_4013F0(int32_t arg0);
#define sub_4011B0 p312_sub_4011B0
static int32_t sub_4011B0(int32_t arg0) {
    int value = (int)p312_real_sub_4011B0(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(&g_405000_bytes.b[248]) = (uint32_t)chosen(11,2);
    return (int32_t)chosen(value, 1);
}
#define sub_401340 p312_sub_401340
static int32_t sub_401340(void) {
    int value = (int)p312_real_sub_401340();
    return (int32_t)chosen(value, 3);
}
#define sub_4013F0 p312_sub_4013F0
static int32_t sub_4013F0(int32_t arg0) {
    int value = (int)p312_real_sub_4013F0(arg0);
    return (int32_t)chosen(value, 4);
}
int32_t sub_401560(void) {
    return (uint32_t)(uintptr_t)&g_405000_bytes.b[240];
}
int32_t sub_401570(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401570 {
        uint8_t gap0[4];
        uint8_t var_m1C[8];
        int32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        uint8_t gap1C[36];
    } stack_storage;
    int32_t t16_4;
    int32_t t16_5;
    uint32_t v5;

    stack_storage.var_m8 = arg3;
    stack_storage.var_mC = arg2;
    stack_storage.var_m10 = arg1;
    stack_storage.var_m14 = arg0;
    *(uint32_t *)&stack_storage.var_m1C[4] = 0x401588;
    v5 = sub_401560();
    t16_4 = *(int32_t *)(v5 + 4);
    *(int32_t *)&stack_storage.var_m1C[4] = t16_4;
    t16_5 = *(int32_t *)v5;
    *(int32_t *)&stack_storage.var_m1C = t16_5;
    return (int32_t)__stdio_common_vfprintf(*(int64_t *)&stack_storage.var_m1C, (FILE *)stack_storage.var_m14, (const char *)stack_storage.var_m10, (_locale_t)stack_storage.var_mC, (char *)stack_storage.var_m8);
}
int32_t sub_4015A0(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5) {
    _Alignas(16) struct frame_4015A0 {
        uint8_t gap0[4];
        int32_t var_m1C;
        int32_t var_m18;
        uint32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        int32_t var_C;
        int32_t var_10;
        int32_t var_14;
        int32_t var_18;
        uint8_t gap3C[68];
    } stack_storage;
    int32_t v3;

    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_14 = arg4;
    stack_storage.var_18 = arg5;
    stack_storage.var_m8 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m10 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m14 = 0;
    stack_storage.var_m18 = arg1;
    stack_storage.var_m1C = arg0;
    v3 = sub_401570(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
    stack_storage.var_mC = v3;
    stack_storage.var_m8 = 0;
    return v3;
}
int32_t sub_4014D0(void) {
    int32_t var_m14;
    int32_t var_m10;
    int32_t var_mC;
    int32_t t30_1;
    int32_t v14;
    int32_t v28_0;
    int32_t v3;
    int32_t v5;
    int32_t v8;

    v28_0 = sub_4011B0(7);
    var_m14 = v28_0;
    var_m10 = *(int32_t *)(uintptr_t)(&g_405000_bytes.b[248]);
    v3 = sub_401340();
    var_mC = v3;
    v5 = sub_4013F0(0xD);
    t30_1 = var_m14;
    if (t30_1 == 0x2A && var_m10 == 0xB && var_mC == 0x2A && v5 == 0x2A) {
        puts("C++ EH probe passed");
        v8 = 0;
        return v8;
    }
    v14 = (uintptr_t)__acrt_iob_func(2);
    sub_4015A0(v14, (int32_t)(uintptr_t)("C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n"), t30_1, var_m10, var_mC, v5);
    v8 = 1;
    return v8;
}
#undef unk_400000
#undef g_405000_bytes
#undef sub_4014D0
#undef sub_4011B0
#undef sub_401340
#undef sub_4013F0
#undef sub_4015A0
#undef sub_401570
#undef sub_401560
_Alignas(16) unsigned char p313_image[65536];
#define unk_400000 p313_image
#define g_404000_bytes (p313_image+16384)
#define sub_4012C0 p313_sub_4012C0
#define sub_401290 p313_sub_401290
#define sub_401280 p313_sub_401280
#define sub_401210 p313_sub_401210
#define sub_401040 p313_sub_401040
static int32_t sub_401040(int32_t arg0) {
    int value = (int)42;
    return (int32_t)chosen(value, 1);
}
#define sub_4010F0 p313_sub_4010F0
static int32_t sub_4010F0(int32_t arg0) {
    int value = (int)34;
    return (int32_t)chosen(value, 2);
}
int32_t sub_401280(void) {
    return (uint32_t)(uintptr_t)&g_404000_bytes[1048];
}
int32_t sub_401290(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401290 {
        uint8_t gap0[4];
        uint8_t var_m1C[8];
        int32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        uint8_t gap1C[36];
    } stack_storage;
    int32_t t16_4;
    int32_t t16_5;
    uint32_t v5;

    stack_storage.var_m8 = arg3;
    stack_storage.var_mC = arg2;
    stack_storage.var_m10 = arg1;
    stack_storage.var_m14 = arg0;
    *(uint32_t *)&stack_storage.var_m1C[4] = 0x4012A8;
    v5 = sub_401280();
    t16_4 = *(int32_t *)(v5 + 4);
    *(int32_t *)&stack_storage.var_m1C[4] = t16_4;
    t16_5 = *(int32_t *)v5;
    *(int32_t *)&stack_storage.var_m1C = t16_5;
    return (int32_t)__stdio_common_vfprintf(*(int64_t *)&stack_storage.var_m1C, (FILE *)stack_storage.var_m14, (const char *)stack_storage.var_m10, (_locale_t)stack_storage.var_mC, (char *)stack_storage.var_m8);
}
int32_t sub_4012C0(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_4012C0 {
        uint8_t gap0[4];
        int32_t var_m1C;
        int32_t var_m18;
        uint32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        int32_t var_C;
        int32_t var_10;
        uint8_t gap34[76];
    } stack_storage;
    int32_t v3;

    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_m8 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m10 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m14 = 0;
    stack_storage.var_m18 = arg1;
    stack_storage.var_m1C = arg0;
    v3 = sub_401290(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
    stack_storage.var_mC = v3;
    stack_storage.var_m8 = 0;
    return v3;
}
int32_t sub_401210(void) {
    int32_t var_mC;
    int32_t t26;
    int32_t v2;
    int32_t v24_0;
    int32_t v5;
    int32_t v9;

    v24_0 = sub_401040(7);
    var_mC = v24_0;
    v2 = sub_4010F0(9);
    t26 = var_mC;
    if (t26 == 0x2A && v2 == 0x22) {
        puts((void *)(uintptr_t)(uint32_t)(uintptr_t)&g_404000_bytes[40] /* "SEH probe passed" */);
        v5 = 0;
        return v5;
    }
    v9 = (uintptr_t)__acrt_iob_func(2);
    sub_4012C0(v9, (uint32_t)(uintptr_t)&g_404000_bytes[0] /* "SEH probe failed: plain=%d guarded=%d\n" */, t26, v2);
    v5 = 1;
    return v5;
}
#undef unk_400000
#undef g_404000_bytes
#undef sub_401210
#undef sub_401040
#undef sub_4010F0
#undef sub_4012C0
#undef sub_401290
#undef sub_401280
_Alignas(16) unsigned char p318_image[65536];
struct slot_p318_g_404000_bytes{unsigned char b[49152];};
#define unk_400000 p318_image
#define g_404000_bytes (*(struct slot_p318_g_404000_bytes *)(p318_image+16384))
#define sub_4013A0 p318_sub_4013A0
#define sub_401370 p318_sub_401370
#define sub_401360 p318_sub_401360
#define sub_4013C0 p318_sub_4013C0
int32_t p318_real_sub_401190(int32_t arg0);
int32_t p318_real_sub_4012E0(void);
int32_t p318_real_sub_4010E0(int32_t arg0);
#define sub_401190 p318_sub_401190
static int32_t sub_401190(int32_t arg0) {
    int value = (int)p318_real_sub_401190(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(&g_404000_bytes.b[248]) = (uint32_t)chosen(11,2);
    return (int32_t)chosen(value, 1);
}
#define sub_4012E0 p318_sub_4012E0
static int32_t sub_4012E0(void) {
    int value = (int)p318_real_sub_4012E0();
    return (int32_t)chosen(value, 3);
}
#define sub_4010E0 p318_sub_4010E0
static int32_t sub_4010E0(int32_t arg0) {
    int value = (int)p318_real_sub_4010E0(arg0);
    return (int32_t)chosen(value, 4);
}
int32_t sub_401360(void) {
    return (uint32_t)(uintptr_t)&g_404000_bytes.b[240];
}
int32_t sub_401370(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401370 {
        uint8_t gap0[8];
        int64_t var_m18;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        int32_t var_m4;
        uint8_t gap20[32];
    } stack_storage;
    int32_t t14_4;
    int32_t t14_5;
    uint32_t v15_0;

    stack_storage.var_m4 = arg3;
    stack_storage.var_m8 = arg2;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    *(uint32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = 0x401385;
    v15_0 = sub_401360();
    t14_4 = *(int32_t *)(v15_0 + 4);
    *(int32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = t14_4;
    t14_5 = *(int32_t *)v15_0;
    *(int32_t *)&stack_storage.var_m18 = t14_5;
    return (int32_t)__stdio_common_vfprintf(stack_storage.var_m18, (FILE *)stack_storage.var_m10, (const char *)stack_storage.var_mC, (_locale_t)stack_storage.var_m8, (char *)stack_storage.var_m4);
}
int32_t sub_4013A0(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5) {
    _Alignas(16) struct frame_4013A0 {
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        int32_t var_C;
        int32_t var_10;
        int32_t var_14;
        int32_t var_18;
        uint8_t gap2C[68];
    } stack_storage;
    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_14 = arg4;
    stack_storage.var_18 = arg5;
    stack_storage.var_m4 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m8 = 0;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    return sub_401370(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
}
int32_t sub_4013C0(void) {
    int32_t t17;
    int32_t v12;
    int32_t v14_0;
    int32_t v2;
    int32_t v4;

    v14_0 = sub_401190(7);
    t17 = *(int32_t *)(uintptr_t)(&g_404000_bytes.b[248]);
    v2 = sub_4012E0();
    v4 = sub_4010E0(0xD);
    if (v14_0 == 0x2A && t17 == 0xB && v2 == v14_0 && v4 == v14_0) {
        puts("C++ EH probe passed");
        return 0;
    }
    v12 = (uintptr_t)__acrt_iob_func(2);
    sub_4013A0(v12, (int32_t)(uintptr_t)("C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n"), v14_0, t17, v2, v4);
    return 1;
}
#undef unk_400000
#undef g_404000_bytes
#undef sub_4013C0
#undef sub_401190
#undef sub_4012E0
#undef sub_4010E0
#undef sub_4013A0
#undef sub_401370
#undef sub_401360
_Alignas(16) unsigned char p319_image[65536];
#define unk_400000 p319_image
#define g_404000_bytes (p319_image+16384)
#define sub_401040 p319_sub_401040
#define sub_401010 p319_sub_401010
#define sub_401000 p319_sub_401000
#define sub_401060 p319_sub_401060
#define sub_4011D0 p319_sub_4011D0
static int32_t sub_4011D0(int32_t arg0) {
    int value = (int)42;
    return (int32_t)chosen(value, 1);
}
#define sub_4010E0 p319_sub_4010E0
static int32_t sub_4010E0(int32_t arg0) {
    int value = (int)34;
    return (int32_t)chosen(value, 2);
}
int32_t sub_401000(void) {
    return (uint32_t)(uintptr_t)&g_404000_bytes[968];
}
int32_t sub_401010(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401010 {
        uint8_t gap0[8];
        int64_t var_m18;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        int32_t var_m4;
        uint8_t gap20[32];
    } stack_storage;
    int32_t t14_4;
    int32_t t14_5;
    uint32_t v15_0;

    stack_storage.var_m4 = arg3;
    stack_storage.var_m8 = arg2;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    *(uint32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = 0x401025;
    v15_0 = sub_401000();
    t14_4 = *(int32_t *)(v15_0 + 4);
    *(int32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = t14_4;
    t14_5 = *(int32_t *)v15_0;
    *(int32_t *)&stack_storage.var_m18 = t14_5;
    return (int32_t)__stdio_common_vfprintf(stack_storage.var_m18, (FILE *)stack_storage.var_m10, (const char *)stack_storage.var_mC, (_locale_t)stack_storage.var_m8, (char *)stack_storage.var_m4);
}
int32_t sub_401040(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401040 {
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        int32_t var_C;
        int32_t var_10;
        uint8_t gap24[76];
    } stack_storage;
    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_m4 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m8 = 0;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    return sub_401010(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
}
int32_t sub_401060(void) {
    int32_t v2;
    int32_t v8;
    int32_t v8_0;

    v8_0 = sub_4011D0(7);
    v2 = sub_4010E0(9);
    if (v8_0 == 0x2A && v2 == 0x22) {
        puts("SEH probe passed");
        return 0;
    }
    v8 = (uintptr_t)__acrt_iob_func(2);
    sub_401040(v8, (int32_t)(uintptr_t)("SEH probe failed: plain=%d guarded=%d\n"), v8_0, v2);
    return 1;
}
#undef unk_400000
#undef g_404000_bytes
#undef sub_401060
#undef sub_4011D0
#undef sub_4010E0
#undef sub_401040
#undef sub_401010
#undef sub_401000
_Alignas(16) unsigned char p324_image[65536];
struct slot_p324_g_405000_bytes{unsigned char b[45056];};
#define unk_400000 p324_image
#define g_405000_bytes (*(struct slot_p324_g_405000_bytes *)(p324_image+20480))
#define sub_401570 p324_sub_401570
#define sub_401540 p324_sub_401540
#define sub_401530 p324_sub_401530
#define sub_4014A0 p324_sub_4014A0
int32_t p324_real_sub_4011B0(int32_t arg0);
int32_t p324_real_sub_401330(void);
int32_t p324_real_sub_4013E0(int32_t arg0);
#define sub_4011B0 p324_sub_4011B0
static int32_t sub_4011B0(int32_t arg0) {
    int value = (int)p324_real_sub_4011B0(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(&g_405000_bytes.b[288]) = (uint32_t)chosen(11,2);
    return (int32_t)chosen(value, 1);
}
#define sub_401330 p324_sub_401330
static int32_t sub_401330(void) {
    int value = (int)p324_real_sub_401330();
    return (int32_t)chosen(value, 3);
}
#define sub_4013E0 p324_sub_4013E0
static int32_t sub_4013E0(int32_t arg0) {
    int value = (int)p324_real_sub_4013E0(arg0);
    return (int32_t)chosen(value, 4);
}
int32_t sub_401530(void) {
    return (uint32_t)(uintptr_t)&g_405000_bytes.b[280];
}
int32_t sub_401540(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401540 {
        uint8_t gap0[4];
        uint8_t var_m1C[8];
        int32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        uint8_t gap1C[36];
    } stack_storage;
    int32_t t16_4;
    int32_t t16_5;
    uint32_t v5;

    stack_storage.var_m8 = arg3;
    stack_storage.var_mC = arg2;
    stack_storage.var_m10 = arg1;
    stack_storage.var_m14 = arg0;
    *(uint32_t *)&stack_storage.var_m1C[4] = 0x401558;
    v5 = sub_401530();
    t16_4 = *(int32_t *)(v5 + 4);
    *(int32_t *)&stack_storage.var_m1C[4] = t16_4;
    t16_5 = *(int32_t *)v5;
    *(int32_t *)&stack_storage.var_m1C = t16_5;
    return (int32_t)__stdio_common_vfprintf(*(int64_t *)&stack_storage.var_m1C, (FILE *)stack_storage.var_m14, (const char *)stack_storage.var_m10, (_locale_t)stack_storage.var_mC, (char *)stack_storage.var_m8);
}
int32_t sub_401570(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5) {
    _Alignas(16) struct frame_401570 {
        uint8_t gap0[4];
        int32_t var_m1C;
        int32_t var_m18;
        uint32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        int32_t var_C;
        int32_t var_10;
        int32_t var_14;
        int32_t var_18;
        uint8_t gap3C[68];
    } stack_storage;
    int32_t v3;

    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_14 = arg4;
    stack_storage.var_18 = arg5;
    stack_storage.var_m8 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m10 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m14 = 0;
    stack_storage.var_m18 = arg1;
    stack_storage.var_m1C = arg0;
    v3 = sub_401540(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
    stack_storage.var_mC = v3;
    stack_storage.var_m8 = 0;
    return v3;
}
int32_t sub_4014A0(void) {
    int32_t var_m14;
    int32_t var_m10;
    int32_t var_mC;
    int32_t t30_1;
    int32_t v14;
    int32_t v28_0;
    int32_t v3;
    int32_t v5;
    int32_t v8;

    v28_0 = sub_4011B0(7);
    var_m14 = v28_0;
    var_m10 = *(int32_t *)(uintptr_t)(&g_405000_bytes.b[288]);
    v3 = sub_401330();
    var_mC = v3;
    v5 = sub_4013E0(0xD);
    t30_1 = var_m14;
    if (t30_1 == 0x2A && var_m10 == 0xB && var_mC == 0x2A && v5 == 0x2A) {
        puts("C++ EH probe passed");
        v8 = 0;
        return v8;
    }
    v14 = (uintptr_t)__acrt_iob_func(2);
    sub_401570(v14, (int32_t)(uintptr_t)("C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n"), t30_1, var_m10, var_mC, v5);
    v8 = 1;
    return v8;
}
#undef unk_400000
#undef g_405000_bytes
#undef sub_4014A0
#undef sub_4011B0
#undef sub_401330
#undef sub_4013E0
#undef sub_401570
#undef sub_401540
#undef sub_401530
_Alignas(16) unsigned char p325_image[65536];
#define unk_400000 p325_image
#define g_404000_bytes (p325_image+16384)
#define sub_401290 p325_sub_401290
#define sub_401260 p325_sub_401260
#define sub_401250 p325_sub_401250
#define sub_4011E0 p325_sub_4011E0
#define sub_401040 p325_sub_401040
static int32_t sub_401040(int32_t arg0) {
    int value = (int)42;
    return (int32_t)chosen(value, 1);
}
#define sub_4010E0 p325_sub_4010E0
static int32_t sub_4010E0(int32_t arg0) {
    int value = (int)34;
    return (int32_t)chosen(value, 2);
}
int32_t sub_401250(void) {
    return (uint32_t)(uintptr_t)&g_404000_bytes[1088];
}
int32_t sub_401260(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401260 {
        uint8_t gap0[4];
        uint8_t var_m1C[8];
        int32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        uint8_t gap1C[36];
    } stack_storage;
    int32_t t16_4;
    int32_t t16_5;
    uint32_t v5;

    stack_storage.var_m8 = arg3;
    stack_storage.var_mC = arg2;
    stack_storage.var_m10 = arg1;
    stack_storage.var_m14 = arg0;
    *(uint32_t *)&stack_storage.var_m1C[4] = 0x401278;
    v5 = sub_401250();
    t16_4 = *(int32_t *)(v5 + 4);
    *(int32_t *)&stack_storage.var_m1C[4] = t16_4;
    t16_5 = *(int32_t *)v5;
    *(int32_t *)&stack_storage.var_m1C = t16_5;
    return (int32_t)__stdio_common_vfprintf(*(int64_t *)&stack_storage.var_m1C, (FILE *)stack_storage.var_m14, (const char *)stack_storage.var_m10, (_locale_t)stack_storage.var_mC, (char *)stack_storage.var_m8);
}
int32_t sub_401290(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401290 {
        uint8_t gap0[4];
        int32_t var_m1C;
        int32_t var_m18;
        uint32_t var_m14;
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[16];
        int32_t var_C;
        int32_t var_10;
        uint8_t gap34[76];
    } stack_storage;
    int32_t v3;

    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_m8 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m10 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m14 = 0;
    stack_storage.var_m18 = arg1;
    stack_storage.var_m1C = arg0;
    v3 = sub_401260(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
    stack_storage.var_mC = v3;
    stack_storage.var_m8 = 0;
    return v3;
}
int32_t sub_4011E0(void) {
    int32_t var_mC;
    int32_t t26;
    int32_t v2;
    int32_t v24_0;
    int32_t v5;
    int32_t v9;

    v24_0 = sub_401040(7);
    var_mC = v24_0;
    v2 = sub_4010E0(9);
    t26 = var_mC;
    if (t26 == 0x2A && v2 == 0x22) {
        puts((void *)(uintptr_t)(uint32_t)(uintptr_t)&g_404000_bytes[40] /* "SEH probe passed" */);
        v5 = 0;
        return v5;
    }
    v9 = (uintptr_t)__acrt_iob_func(2);
    sub_401290(v9, (uint32_t)(uintptr_t)&g_404000_bytes[0] /* "SEH probe failed: plain=%d guarded=%d\n" */, t26, v2);
    v5 = 1;
    return v5;
}
#undef unk_400000
#undef g_404000_bytes
#undef sub_4011E0
#undef sub_401040
#undef sub_4010E0
#undef sub_401290
#undef sub_401260
#undef sub_401250
_Alignas(16) unsigned char p330_image[65536];
struct slot_p330_g_404000_bytes{unsigned char b[49152];};
#define unk_400000 p330_image
#define g_404000_bytes (*(struct slot_p330_g_404000_bytes *)(p330_image+16384))
#define sub_401380 p330_sub_401380
#define sub_401350 p330_sub_401350
#define sub_401340 p330_sub_401340
#define sub_4013A0 p330_sub_4013A0
int32_t p330_real_sub_401180(int32_t arg0);
int32_t p330_real_sub_4012C0(void);
int32_t p330_real_sub_4010E0(int32_t arg0);
#define sub_401180 p330_sub_401180
static int32_t sub_401180(int32_t arg0) {
    int value = (int)p330_real_sub_401180(arg0);
    if (fault==2 || fault==5) *(volatile uint32_t *)(&g_404000_bytes.b[288]) = (uint32_t)chosen(11,2);
    return (int32_t)chosen(value, 1);
}
#define sub_4012C0 p330_sub_4012C0
static int32_t sub_4012C0(void) {
    int value = (int)p330_real_sub_4012C0();
    return (int32_t)chosen(value, 3);
}
#define sub_4010E0 p330_sub_4010E0
static int32_t sub_4010E0(int32_t arg0) {
    int value = (int)p330_real_sub_4010E0(arg0);
    return (int32_t)chosen(value, 4);
}
int32_t sub_401340(void) {
    return (uint32_t)(uintptr_t)&g_404000_bytes.b[280];
}
int32_t sub_401350(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401350 {
        uint8_t gap0[8];
        int64_t var_m18;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        int32_t var_m4;
        uint8_t gap20[32];
    } stack_storage;
    int32_t t14_4;
    int32_t t14_5;
    uint32_t v15_0;

    stack_storage.var_m4 = arg3;
    stack_storage.var_m8 = arg2;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    *(uint32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = 0x401365;
    v15_0 = sub_401340();
    t14_4 = *(int32_t *)(v15_0 + 4);
    *(int32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = t14_4;
    t14_5 = *(int32_t *)v15_0;
    *(int32_t *)&stack_storage.var_m18 = t14_5;
    return (int32_t)__stdio_common_vfprintf(stack_storage.var_m18, (FILE *)stack_storage.var_m10, (const char *)stack_storage.var_mC, (_locale_t)stack_storage.var_m8, (char *)stack_storage.var_m4);
}
int32_t sub_401380(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5) {
    _Alignas(16) struct frame_401380 {
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        int32_t var_C;
        int32_t var_10;
        int32_t var_14;
        int32_t var_18;
        uint8_t gap2C[68];
    } stack_storage;
    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_14 = arg4;
    stack_storage.var_18 = arg5;
    stack_storage.var_m4 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m8 = 0;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    return sub_401350(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
}
int32_t sub_4013A0(void) {
    int32_t t17;
    int32_t v12;
    int32_t v14_0;
    int32_t v2;
    int32_t v4;

    v14_0 = sub_401180(7);
    t17 = *(int32_t *)(uintptr_t)(&g_404000_bytes.b[288]);
    v2 = sub_4012C0();
    v4 = sub_4010E0(0xD);
    if (v14_0 == 0x2A && t17 == 0xB && v2 == v14_0 && v4 == v14_0) {
        puts("C++ EH probe passed");
        return 0;
    }
    v12 = (uintptr_t)__acrt_iob_func(2);
    sub_401380(v12, (int32_t)(uintptr_t)("C++ EH probe failed: nested=%d cleanups=%ld rethrow=%d guarded=%d\n"), v14_0, t17, v2, v4);
    return 1;
}
#undef unk_400000
#undef g_404000_bytes
#undef sub_4013A0
#undef sub_401180
#undef sub_4012C0
#undef sub_4010E0
#undef sub_401380
#undef sub_401350
#undef sub_401340
_Alignas(16) unsigned char p331_image[65536];
#define unk_400000 p331_image
#define g_404000_bytes (p331_image+16384)
#define sub_401040 p331_sub_401040
#define sub_401010 p331_sub_401010
#define sub_401000 p331_sub_401000
#define sub_401060 p331_sub_401060
#define sub_4011C0 p331_sub_4011C0
static int32_t sub_4011C0(int32_t arg0) {
    int value = (int)42;
    return (int32_t)chosen(value, 1);
}
#define sub_4010E0 p331_sub_4010E0
static int32_t sub_4010E0(int32_t arg0) {
    int value = (int)34;
    return (int32_t)chosen(value, 2);
}
int32_t sub_401000(void) {
    return (uint32_t)(uintptr_t)&g_404000_bytes[1008];
}
int32_t sub_401010(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401010 {
        uint8_t gap0[8];
        int64_t var_m18;
        int32_t var_m10;
        int32_t var_mC;
        int32_t var_m8;
        int32_t var_m4;
        uint8_t gap20[32];
    } stack_storage;
    int32_t t14_4;
    int32_t t14_5;
    uint32_t v15_0;

    stack_storage.var_m4 = arg3;
    stack_storage.var_m8 = arg2;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    *(uint32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = 0x401025;
    v15_0 = sub_401000();
    t14_4 = *(int32_t *)(v15_0 + 4);
    *(int32_t *)((uint8_t *)&stack_storage.var_m18 + 4) = t14_4;
    t14_5 = *(int32_t *)v15_0;
    *(int32_t *)&stack_storage.var_m18 = t14_5;
    return (int32_t)__stdio_common_vfprintf(stack_storage.var_m18, (FILE *)stack_storage.var_m10, (const char *)stack_storage.var_mC, (_locale_t)stack_storage.var_m8, (char *)stack_storage.var_m4);
}
int32_t sub_401040(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_401040 {
        int32_t var_m10;
        int32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[12];
        int32_t var_C;
        int32_t var_10;
        uint8_t gap24[76];
    } stack_storage;
    stack_storage.var_C = arg2;
    stack_storage.var_10 = arg3;
    stack_storage.var_m4 = (uintptr_t)&stack_storage.var_C;
    stack_storage.var_m8 = 0;
    stack_storage.var_mC = arg1;
    stack_storage.var_m10 = arg0;
    return sub_401010(arg0, arg1, 0, (uintptr_t)&stack_storage.var_C);
}
int32_t sub_401060(void) {
    int32_t v2;
    int32_t v8;
    int32_t v8_0;

    v8_0 = sub_4011C0(7);
    v2 = sub_4010E0(9);
    if (v8_0 == 0x2A && v2 == 0x22) {
        puts("SEH probe passed");
        return 0;
    }
    v8 = (uintptr_t)__acrt_iob_func(2);
    sub_401040(v8, (int32_t)(uintptr_t)("SEH probe failed: plain=%d guarded=%d\n"), v8_0, v2);
    return 1;
}
#undef unk_400000
#undef g_404000_bytes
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
