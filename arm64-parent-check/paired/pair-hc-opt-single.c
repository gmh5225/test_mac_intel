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
#define g_14000A000_bytes (*(struct block *)(buffer+0xA000))
#define unk_14000A040 (*(uint64_t *)(buffer+0xA040))
_Noreturn void case_2_stop(int64_t arg0) {
    ({ __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory"); __builtin_unreachable(); });
}
#define sub_140005088(...) (native_failure?case_2_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_2_report
#define sub_1400011D0 case_2_verify
_Noreturn void sub_1400011E8(int64_t arg0) {
    sub_140005088(arg0);
}
int64_t sub_1400011D0(int64_t arg0) {
    if (arg0 == *(int64_t *)(uintptr_t)(&g_14000A000_bytes.b[64])) {
        return arg0;
    }
    sub_1400011E8(arg0);
}
#undef sub_1400011D0
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_2_verify(delivered))
static int case_2(unsigned k,uint64_t original) {
    _Alignas(16) struct frame_140001620 {
        uint32_t var_m1F0;
        uint32_t var_m1EC;
        int64_t var_m1E8;
        int32_t var_m1E0;
        uint8_t gap14[4];
        int64_t var_m1D8;
        int8_t var_m1D0;
        int8_t var_m1CF;
        int8_t var_m1CE;
        uint8_t gap23[5];
        int64_t var_m1C8;
        int32_t var_m1C0;
        int32_t var_m1BC;
        int32_t var_m1B8;
        int32_t var_m1B4;
        int32_t var_m1B0;
        int32_t var_m1AC;
        int32_t var_m1A8;
        int32_t var_m1A4;
        int32_t var_m1A0;
        int32_t var_m19C;
        int32_t var_m198;
        uint8_t gap5C[4];
        int64_t var_m190;
        uint64_t var_m188;
        uint64_t var_m180;
        uint64_t var_m178;
        uint64_t var_m170;
        uint64_t var_m168;
        uint64_t var_m160;
        uint64_t var_m158;
        uint64_t var_m150;
        uint64_t var_m148;
        uint64_t var_m140;
        uint64_t var_m138;
        uint64_t var_m130;
        uint8_t var_m128[184];
        uint8_t var_m70[8];
        uint64_t var_m68;
        uint8_t var_m60[96];
        uint8_t gap1F0[16];
    } stack_storage;
    int64_t v1004;
    uint64_t v976;
    uint64_t v978;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&stack_storage + 384;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    neverd_mem_store_relaxed_i64((uintptr_t)&stack_storage.var_m68, __builtin_bit_cast(int64_t, (uintptr_t)&stack_storage.var_m70 - (uint64_t)unk_14000A040));
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
            v976 = neverd_mem_load_relaxed_i64((uintptr_t)&stack_storage.var_m68);
            v978 = (uintptr_t)&stack_storage.var_m70 - v976;
    if (unk_14000A040 == v978) {
        return 0;
    } else {
        
        v1004 = sub_1400011D0(v978);
        return 3;
    }
}
#undef g_14000A000_bytes
#undef unk_14000A040
#undef sub_140005088
#undef sub_1400011E8
#undef sub_1400011D0

#define g_14000A000_bytes (*(struct block *)(buffer+0xA000))
#define unk_14000A040 (*(uint64_t *)(buffer+0xA040))
_Noreturn void case_3_stop(int64_t arg0) {
    ({ __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory"); __builtin_unreachable(); });
}
#define sub_140005088(...) (native_failure?case_3_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_3_report
#define sub_1400011D0 case_3_verify
_Noreturn void sub_1400011E8(int64_t arg0) {
    sub_140005088(arg0);
}
int64_t sub_1400011D0(int64_t arg0) {
    if (arg0 == *(int64_t *)(uintptr_t)(&g_14000A000_bytes.b[64])) {
        return arg0;
    }
    sub_1400011E8(arg0);
}
#undef sub_1400011D0
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_3_verify(delivered))
static int case_3(unsigned k,uint64_t original) {
    _Alignas(16) struct frame_140004438 {
        uint8_t var_m100[4];
        uint8_t var_mFC[4];
        uint8_t var_mF8[8];
        uint64_t var_mF0;
        uint8_t var_mE8[184];
        uint8_t var_m30[8];
        uint64_t var_m28;
        uint8_t gapE0[48];
    } stack_storage;
    int64_t v10;
    uint64_t v5;
    uint64_t v7;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&stack_storage + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    neverd_mem_store_relaxed_i64((uintptr_t)&stack_storage.var_m28, __builtin_bit_cast(int64_t, (uintptr_t)&stack_storage.var_m30 - (uint64_t)unk_14000A040));
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
            v5 = neverd_mem_load_relaxed_i64((uintptr_t)&stack_storage.var_m28);
            v7 = (uintptr_t)&stack_storage.var_m30 - v5;
    if (unk_14000A040 == v7) {
        return 0;
    } else {
        
        v10 = sub_1400011D0(v7);
        return 3;
    }
}
#undef g_14000A000_bytes
#undef unk_14000A040
#undef sub_140005088
#undef sub_1400011E8
#undef sub_1400011D0

#define g_140004000_bytes (buffer+0x4000)
#define unk_140004040 (*(uint64_t *)(buffer+0x4040))
_Noreturn void case_17_stop(int64_t arg0) {
    ({ __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory"); __builtin_unreachable(); });
}
#define sub_140002570(...) (native_failure?case_17_stop(__VA_ARGS__):record())
#define sub_140001088 case_17_report
#define sub_140001070 case_17_verify
_Noreturn void sub_140001088(int64_t arg0) {
    sub_140002570(arg0);
}
int64_t sub_140001070(int64_t arg0) {
    if (arg0 == *(int64_t *)(uintptr_t)(&g_140004000_bytes[64])) {
        return arg0;
    }
    sub_140001088(arg0);
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_17_verify(delivered))
static int case_17(unsigned k,uint64_t original) {
    _Alignas(16) struct frame_140001198 {
        uint32_t var_m80;
        int8_t var_m7C;
        uint8_t gap5[3];
        uint32_t var_m78;
        uint32_t var_m74;
        uint8_t gap10[8];
        uint64_t var_m68;
        uint64_t var_m60;
        uint64_t var_m58;
        uint64_t var_m50;
        uint64_t var_m48;
        uint64_t var_m40;
        uint64_t var_m38;
        uint64_t var_m30;
        uint64_t var_m28;
        uint8_t gap60[48];
    } stack_storage;
    int64_t v11;
    uint64_t v7;
    uint64_t v9;
    uint64_t *cookie = (uint64_t *)(buffer + 0x4040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&stack_storage + 80;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    neverd_mem_store_relaxed_i64((uintptr_t)&stack_storage.var_m28, __builtin_bit_cast(int64_t, (uintptr_t)&stack_storage.var_m30 - (uint64_t)unk_140004040));
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    v7 = neverd_mem_load_relaxed_i64((uintptr_t)&stack_storage.var_m28);
    v9 = (uintptr_t)&stack_storage.var_m30 - v7;
    if (unk_140004040 == v9) {
        return 0;
    } else {
        
        v11 = sub_140001070(v9);
        return 3;
    }
}
#undef g_140004000_bytes
#undef unk_140004040
#undef sub_140002570
#undef sub_140001088
#undef sub_140001070

#define g_14000D000_bytes (*(struct block *)(buffer+0xD000))
_Noreturn void case_26_stop(int64_t arg0) {
    ({ __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory"); __builtin_unreachable(); });
}
#define sub_1400071F0(...) (native_failure?case_26_stop(__VA_ARGS__):record())
#define sub_140001098 case_26_report
#define sub_140001080 case_26_verify
_Noreturn void sub_140001098(int64_t arg0) {
    sub_1400071F0(arg0);
}
int64_t sub_140001080(int64_t arg0) {
    if (arg0 == *(int64_t *)(uintptr_t)(&g_14000D000_bytes.b[5192])) {
        return arg0;
    }
    sub_140001098(arg0);
}
#undef sub_140001080
#define sub_140001080(x) (delivered=(x), ++attempts, case_26_verify(delivered))
static int case_26(unsigned k,uint64_t original) {
    _Alignas(16) struct frame_1400015F8 {
        uint32_t var_m210;
        uint32_t var_m20C;
        int64_t var_m208;
        int64_t var_m200;
        uint32_t var_m1F8;
        int8_t var_m1F4;
        int8_t var_m1F3;
        int8_t var_m1F2;
        int8_t var_m1F1;
        int8_t var_m1F0;
        int8_t var_m1EF;
        int8_t var_m1EE;
        int8_t var_m1ED;
        int8_t var_m1EC;
        int8_t var_m1EB;
        int8_t var_m1EA;
        int8_t var_m1E9;
        int8_t var_m1E8;
        int8_t var_m1E7;
        uint8_t gap2A[6];
        int64_t var_m1E0;
        uint8_t gap38[120];
        uint64_t var_m160;
        int32_t var_m158;
        uint8_t gapBC[100];
        int64_t var_mF0;
        uint8_t var_mE8[184];
        uint8_t var_m30[8];
        uint64_t var_m28;
        uint8_t var_m20[32];
        uint8_t gap210[16];
    } stack_storage;
    int64_t v266;
    int64_t v270;
    int64_t v273;
    int64_t v288;
    int64_t v292;
    int64_t v296;
    int64_t v300;
    int64_t v330;
    int64_t v334;
    int64_t v348;
    int64_t v352;
    int64_t v355;
    int64_t v394;
    int64_t v397;
    int64_t v412;
    int64_t v415;
    int64_t v418;
    uint64_t v42_0;
    int64_t v488;
    int64_t v490;
    int64_t v503;
    int64_t v510;
    int64_t v513;
    int64_t v524;
    int64_t v532;
    int64_t v538;
    int64_t v544;
    int64_t v551;
    uint64_t v560;
    uint64_t v568;
    uint64_t v569;
    int64_t v570;
    uint64_t v571;
    int64_t v573;
    uint64_t *cookie = (uint64_t *)(buffer + 0xE448);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&stack_storage + 480;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    v42_0 = *(uint64_t *)(uintptr_t)(&g_14000D000_bytes.b[5192]);
    neverd_mem_store_relaxed_i64((uintptr_t)&stack_storage.var_m28, __builtin_bit_cast(int64_t, (uintptr_t)&stack_storage.var_m30 - v42_0));
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
v266 = (uintptr_t)&stack_storage.var_m210;
v270 = v266;
v273 = v266;
v288 = v266;
v292 = v288;
v300 = v288;
v296 = v288;
v330 = v288;
v334 = v330;
v348 = v330;
v352 = v348;
v355 = v348;
v397 = v348;
v394 = v348;
v412 = v394;
v418 = v394;
v415 = v394;
v490 = v412;
v488 = v412;
v503 = v488;
v513 = v503;
v510 = v503;
v524 = v513;
v532 = v524;
v538 = v532;
v544 = v538;
v551 = v544;
v560 = v551;
v568 = v560 + 0x1E0;
    v569 = neverd_mem_load_relaxed_i64((uintptr_t)(v568 + 8));
    v570 = *(int64_t *)(uintptr_t)(&g_14000D000_bytes.b[5192]);
    v571 = v568 - v569;
    if (v570 == v571) {
        return 0;
    } else {
        
        v573 = sub_140001080(v571);
        return 3;
    }
}
#undef g_14000D000_bytes
#undef sub_1400071F0
#undef sub_140001098
#undef sub_140001080

#define g_14000D000_bytes (*(struct block *)(buffer+0xD000))
#define unk_14000E448 (*(uint64_t *)(buffer+0xE448))
_Noreturn void case_27_stop(int64_t arg0) {
    ({ __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory"); __builtin_unreachable(); });
}
#define sub_1400071F0(...) (native_failure?case_27_stop(__VA_ARGS__):record())
#define sub_140001098 case_27_report
#define sub_140001080 case_27_verify
_Noreturn void sub_140001098(int64_t arg0) {
    sub_1400071F0(arg0);
}
int64_t sub_140001080(int64_t arg0) {
    if (arg0 == *(int64_t *)(uintptr_t)(&g_14000D000_bytes.b[5192])) {
        return arg0;
    }
    sub_140001098(arg0);
}
#undef sub_140001080
#define sub_140001080(x) (delivered=(x), ++attempts, case_27_verify(delivered))
static int case_27(unsigned k,uint64_t original) {
    _Alignas(16) struct frame_1400058E0 {
        int32_t var_m100;
        uint8_t var_mFC[4];
        uint8_t var_mF8[4];
        uint8_t var_mF4[4];
        uint64_t var_mF0;
        uint8_t var_mE8[184];
        uint8_t var_m30[8];
        uint64_t var_m28;
        uint8_t gapE0[48];
    } stack_storage;
    uint64_t v11;
    int64_t v13;
    uint64_t v9;
    uint64_t *cookie = (uint64_t *)(buffer + 0xE448);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&stack_storage + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    neverd_mem_store_relaxed_i64((uintptr_t)&stack_storage.var_m28, __builtin_bit_cast(int64_t, (uintptr_t)&stack_storage.var_m30 - (uint64_t)unk_14000E448));
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    v9 = neverd_mem_load_relaxed_i64((uintptr_t)&stack_storage.var_m28);
    v11 = (uintptr_t)&stack_storage.var_m30 - v9;
    if (unk_14000E448 == v11) {
        return 0;
    } else {
        
        v13 = sub_140001080(v11);
        return 3;
    }
}
#undef g_14000D000_bytes
#undef unk_14000E448
#undef sub_1400071F0
#undef sub_140001098
#undef sub_140001080

#define g_140003000_bytes (buffer+0x3000)
#define unk_140003000 (*(uint64_t *)(buffer+0x3000))
_Noreturn void case_41_stop(int64_t arg0) {
    ({ __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory"); __builtin_unreachable(); });
}
#define sub_140001D38(...) (native_failure?case_41_stop(__VA_ARGS__):record())
#define sub_140001088 case_41_report
#define sub_140001070 case_41_verify
_Noreturn void sub_140001088(int64_t arg0) {
    sub_140001D38(arg0);
}
int64_t sub_140001070(int64_t arg0) {
    if (arg0 == *(int64_t *)(uintptr_t)(&g_140003000_bytes[0])) {
        return arg0;
    }
    sub_140001088(arg0);
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_41_verify(delivered))
static int case_41(unsigned k,uint64_t original) {
    _Alignas(16) struct frame_1400011F8 {
        uint32_t var_m80;
        int8_t var_m7C;
        uint8_t gap5[3];
        int64_t var_m78;
        uint8_t gap10[8];
        uint64_t var_m68;
        uint64_t var_m60;
        uint64_t var_m58;
        uint64_t var_m50;
        uint64_t var_m48;
        uint64_t var_m40;
        uint64_t var_m38;
        uint64_t var_m30;
        uint64_t var_m28;
        uint8_t gap60[48];
    } stack_storage;
    uint64_t v10;
    uint64_t v12;
    int64_t v14;
    uint64_t *cookie = (uint64_t *)(buffer + 0x3000);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&stack_storage + 80;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    neverd_mem_store_relaxed_i64((uintptr_t)&stack_storage.var_m28, __builtin_bit_cast(int64_t, (uintptr_t)&stack_storage.var_m30 - (uint64_t)unk_140003000));
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    v10 = neverd_mem_load_relaxed_i64((uintptr_t)&stack_storage.var_m28);
    v12 = (uintptr_t)&stack_storage.var_m30 - v10;
    if (unk_140003000 == v12) {
        return 0;
    } else {
        
        v14 = sub_140001070(v12);
        return 3;
    }
}
#undef g_140003000_bytes
#undef unk_140003000
#undef sub_140001D38
#undef sub_140001088
#undef sub_140001070

#define g_14000A000_bytes (*(struct block *)(buffer+0xA000))
#define unk_14000A008 (*(uint64_t *)(buffer+0xA008))
_Noreturn void case_50_stop(int64_t arg0) {
    ({ __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory"); __builtin_unreachable(); });
}
#define sub_140005050(...) (native_failure?case_50_stop(__VA_ARGS__):record())
#define sub_140001088 case_50_report
#define sub_140001070 case_50_verify
_Noreturn void sub_140001088(int64_t arg0) {
    sub_140005050(arg0);
}
int64_t sub_140001070(int64_t arg0) {
    if (arg0 == *(int64_t *)(uintptr_t)(&g_14000A000_bytes.b[8])) {
        return arg0;
    }
    sub_140001088(arg0);
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_50_verify(delivered))
static int case_50(unsigned k,uint64_t original) {
    _Alignas(16) struct frame_1400014C0 {
        uint32_t var_m1E0;
        uint32_t var_m1DC;
        int64_t var_m1D8;
        int32_t var_m1D0;
        uint8_t gap14[4];
        int64_t var_m1C8;
        int8_t var_m1C0;
        int8_t var_m1BF;
        int8_t var_m1BE;
        uint8_t gap23[5];
        int64_t var_m1B8;
        int32_t var_m1B0;
        int32_t var_m1AC;
        int32_t var_m1A8;
        int32_t var_m1A4;
        int32_t var_m1A0;
        int32_t var_m19C;
        int32_t var_m198;
        int32_t var_m194;
        int32_t var_m190;
        int32_t var_m18C;
        int32_t var_m188;
        uint8_t gap5C[4];
        int64_t var_m180;
        uint64_t var_m178;
        uint64_t var_m170;
        uint64_t var_m168;
        uint64_t var_m160;
        uint64_t var_m158;
        uint64_t var_m150;
        uint64_t var_m148;
        uint64_t var_m140;
        uint64_t var_m138;
        uint64_t var_m130;
        uint64_t var_m128;
        uint64_t var_m120;
        uint8_t var_m118[184];
        uint8_t var_m60[8];
        uint64_t var_m58;
        uint8_t var_m50[80];
        uint8_t gap1E0[16];
    } stack_storage;
    int64_t v1014;
    uint64_t v987;
    uint64_t v989;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA008);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&stack_storage + 384;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    neverd_mem_store_relaxed_i64((uintptr_t)&stack_storage.var_m58, __builtin_bit_cast(int64_t, (uintptr_t)&stack_storage.var_m60 - (uint64_t)unk_14000A008));
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
            v987 = neverd_mem_load_relaxed_i64((uintptr_t)&stack_storage.var_m58);
            v989 = (uintptr_t)&stack_storage.var_m60 - v987;
    if (unk_14000A008 == v989) {
        return 0;
    } else {
        
        v1014 = sub_140001070(v989);
        return 3;
    }
}
#undef g_14000A000_bytes
#undef unk_14000A008
#undef sub_140005050
#undef sub_140001088
#undef sub_140001070

#define g_14000A000_bytes (*(struct block *)(buffer+0xA000))
#define unk_14000A008 (*(uint64_t *)(buffer+0xA008))
_Noreturn void case_51_stop(int64_t arg0) {
    ({ __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory"); __builtin_unreachable(); });
}
#define sub_140005050(...) (native_failure?case_51_stop(__VA_ARGS__):record())
#define sub_140001088 case_51_report
#define sub_140001070 case_51_verify
_Noreturn void sub_140001088(int64_t arg0) {
    sub_140005050(arg0);
}
int64_t sub_140001070(int64_t arg0) {
    if (arg0 == *(int64_t *)(uintptr_t)(&g_14000A000_bytes.b[8])) {
        return arg0;
    }
    sub_140001088(arg0);
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_51_verify(delivered))
static int case_51(unsigned k,uint64_t original) {
    _Alignas(16) struct frame_140004450 {
        uint8_t var_m100[4];
        uint8_t var_mFC[4];
        uint8_t var_mF8[8];
        uint64_t var_mF0;
        uint8_t var_mE8[184];
        uint8_t var_m30[8];
        uint64_t var_m28;
        uint8_t gapE0[48];
    } stack_storage;
    int64_t v10;
    uint64_t v5;
    uint64_t v7;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA008);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&stack_storage + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    neverd_mem_store_relaxed_i64((uintptr_t)&stack_storage.var_m28, __builtin_bit_cast(int64_t, (uintptr_t)&stack_storage.var_m30 - (uint64_t)unk_14000A008));
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
            v5 = neverd_mem_load_relaxed_i64((uintptr_t)&stack_storage.var_m28);
            v7 = (uintptr_t)&stack_storage.var_m30 - v5;
    if (unk_14000A008 == v7) {
        return 0;
    } else {
        
        v10 = sub_140001070(v7);
        return 3;
    }
}
#undef g_14000A000_bytes
#undef unk_14000A008
#undef sub_140005050
#undef sub_140001088
#undef sub_140001070

#define g_140008000_bytes (buffer+0x8000)
#define unk_140008040 (*(uint64_t *)(buffer+0x8040))
_Noreturn void case_65_stop(void) {
    ({ __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory"); __builtin_unreachable(); });
}
#define sub_140004D68(...) (native_failure?case_65_stop(__VA_ARGS__):record())
#define sub_140001088 case_65_report
#define sub_140001070 case_65_verify
_Noreturn void sub_140001088(void) {
    sub_140004D68();
}
int64_t sub_140001070(int64_t arg0) {
    if (arg0 != *(int64_t *)(uintptr_t)(&g_140008000_bytes[64])) {
        sub_140001088();
    }
    return arg0;
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_65_verify(delivered))
static int case_65(unsigned k,uint64_t original) {
    _Alignas(16) struct frame_140003760 {
        uint32_t var_m80;
        int8_t var_m7C;
        uint8_t gap5[3];
        uint32_t var_m78;
        uint32_t var_m74;
        uint8_t gap10[8];
        uint8_t var_m68[16];
        uint8_t var_m58[16];
        uint8_t var_m48[16];
        uint8_t var_m38[16];
        uint64_t var_m28;
        uint8_t gap60[48];
    } stack_storage;
    int64_t v11;
    uint64_t v7;
    uint64_t v9;
    uint64_t *cookie = (uint64_t *)(buffer + 0x8040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&stack_storage + 80;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    neverd_mem_store_relaxed_i64((uintptr_t)&stack_storage.var_m28, __builtin_bit_cast(int64_t, (uintptr_t)&stack_storage.var_m38[8] - (uint64_t)unk_140008040));
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    v7 = neverd_mem_load_relaxed_i64((uintptr_t)&stack_storage.var_m28);
    v9 = (uintptr_t)&stack_storage.var_m38[8] - v7;
    if (unk_140008040 == v9) {
        return 0;
    } else {
        
        v11 = sub_140001070(v9);
        return 3;
    }
}
#undef g_140008000_bytes
#undef unk_140008040
#undef sub_140004D68
#undef sub_140001088
#undef sub_140001070

#define g_140012000_bytes (*(struct block *)(buffer+0x12000))
_Noreturn void case_74_stop(void) {
    ({ __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory"); __builtin_unreachable(); });
}
#define sub_14000A768(...) (native_failure?case_74_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_74_report
#define sub_140003DE0 case_74_verify
_Noreturn void sub_140003DF8(void) {
    sub_14000A768();
}
int64_t sub_140003DE0(int64_t arg0) {
    if (arg0 != *(int64_t *)(uintptr_t)(&g_140012000_bytes.b[5248])) {
        sub_140003DF8();
    }
    return arg0;
}
#undef sub_140003DE0
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_74_verify(delivered))
static int case_74(unsigned k,uint64_t original) {
    _Alignas(16) struct frame_1400043B0 {
        uint32_t var_m210;
        uint32_t var_m20C;
        int64_t var_m208;
        int64_t var_m200;
        uint32_t var_m1F8;
        int8_t var_m1F4;
        int8_t var_m1F3;
        int8_t var_m1F2;
        int8_t var_m1F1;
        int8_t var_m1F0;
        int8_t var_m1EF;
        int8_t var_m1EE;
        int8_t var_m1ED;
        int8_t var_m1EC;
        int8_t var_m1EB;
        int8_t var_m1EA;
        int8_t var_m1E9;
        int8_t var_m1E8;
        int8_t var_m1E7;
        uint8_t gap2A[6];
        int64_t var_m1E0;
        uint8_t gap38[120];
        uint64_t var_m160;
        int32_t var_m158;
        uint8_t gapBC[100];
        int64_t var_mF0;
        uint8_t var_mE8[184];
        uint8_t var_m30[8];
        uint64_t var_m28;
        uint8_t var_m20[32];
        uint8_t gap210[16];
    } stack_storage;
    int64_t v273;
    int64_t v278;
    int64_t v283;
    int64_t v298;
    int64_t v302;
    int64_t v305;
    int64_t v309;
    int64_t v342;
    int64_t v346;
    int64_t v358;
    int64_t v362;
    int64_t v365;
    int64_t v405;
    int64_t v408;
    int64_t v423;
    int64_t v426;
    int64_t v429;
    uint64_t v42_0;
    int64_t v493;
    int64_t v495;
    int64_t v508;
    int64_t v515;
    int64_t v518;
    int64_t v529;
    int64_t v537;
    int64_t v543;
    int64_t v549;
    int64_t v556;
    uint64_t v565;
    uint64_t v573;
    uint64_t v574;
    int64_t v575;
    uint64_t v576;
    int64_t v578;
    uint64_t *cookie = (uint64_t *)(buffer + 0x13480);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&stack_storage + 480;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    v42_0 = *(uint64_t *)(uintptr_t)(&g_140012000_bytes.b[5248]);
    neverd_mem_store_relaxed_i64((uintptr_t)&stack_storage.var_m28, __builtin_bit_cast(int64_t, (uintptr_t)&stack_storage.var_m30 - v42_0));
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
v273 = (uintptr_t)&stack_storage.var_m210;
v278 = v273;
v283 = v273;
v298 = v273;
v302 = v298;
v309 = v298;
v305 = v298;
v342 = v298;
v346 = v342;
v358 = v342;
v362 = v358;
v365 = v358;
v405 = v358;
v408 = v358;
v429 = v405;
v426 = v405;
v423 = v405;
v493 = v423;
v495 = v423;
v508 = v493;
v518 = v508;
v515 = v508;
v529 = v518;
v537 = v529;
v543 = v537;
v549 = v543;
v556 = v549;
v565 = v556;
v573 = v565 + 0x1E0;
    v574 = neverd_mem_load_relaxed_i64((uintptr_t)(v573 + 8));
    v575 = *(int64_t *)(uintptr_t)(&g_140012000_bytes.b[5248]);
    v576 = v573 - v574;
    if (v575 == v576) {
        return 0;
    } else {
        
        v578 = sub_140003DE0(v576);
        return 3;
    }
}
#undef g_140012000_bytes
#undef sub_14000A768
#undef sub_140003DF8
#undef sub_140003DE0

#define g_140012000_bytes (*(struct block *)(buffer+0x12000))
#define unk_140013480 (*(uint64_t *)(buffer+0x13480))
_Noreturn void case_75_stop(void) {
    ({ __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory"); __builtin_unreachable(); });
}
#define sub_14000A768(...) (native_failure?case_75_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_75_report
#define sub_140003DE0 case_75_verify
_Noreturn void sub_140003DF8(void) {
    sub_14000A768();
}
int64_t sub_140003DE0(int64_t arg0) {
    if (arg0 != *(int64_t *)(uintptr_t)(&g_140012000_bytes.b[5248])) {
        sub_140003DF8();
    }
    return arg0;
}
#undef sub_140003DE0
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_75_verify(delivered))
static int case_75(unsigned k,uint64_t original) {
    _Alignas(16) struct frame_140008BB0 {
        int32_t var_m100;
        uint8_t var_mFC[4];
        uint8_t var_mF8[4];
        uint8_t var_mF4[4];
        uint64_t var_mF0;
        uint8_t var_mE8[184];
        uint8_t var_m30[8];
        uint64_t var_m28;
        uint8_t gapE0[48];
    } stack_storage;
    uint64_t v11;
    int64_t v13;
    uint64_t v9;
    uint64_t *cookie = (uint64_t *)(buffer + 0x13480);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&stack_storage + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    neverd_mem_store_relaxed_i64((uintptr_t)&stack_storage.var_m28, __builtin_bit_cast(int64_t, (uintptr_t)&stack_storage.var_m30 - (uint64_t)unk_140013480));
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    v9 = neverd_mem_load_relaxed_i64((uintptr_t)&stack_storage.var_m28);
    v11 = (uintptr_t)&stack_storage.var_m30 - v9;
    if (unk_140013480 == v11) {
        return 0;
    } else {
        
        v13 = sub_140003DE0(v11);
        return 3;
    }
}
#undef g_140012000_bytes
#undef unk_140013480
#undef sub_14000A768
#undef sub_140003DF8
#undef sub_140003DE0

#define g_14000A000_bytes (*(struct block *)(buffer+0xA000))
#define unk_14000A040 (*(uint64_t *)(buffer+0xA040))
_Noreturn void case_90_stop(void) {
    ({ __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory"); __builtin_unreachable(); });
}
#define sub_140004F08(...) (native_failure?case_90_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_90_report
#define sub_1400011D0 case_90_verify
_Noreturn void sub_1400011E8(void) {
    sub_140004F08();
}
int64_t sub_1400011D0(int64_t arg0) {
    if (arg0 != *(int64_t *)(uintptr_t)(&g_14000A000_bytes.b[64])) {
        sub_1400011E8();
    }
    return arg0;
}
#undef sub_1400011D0
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_90_verify(delivered))
static int case_90(unsigned k,uint64_t original) {
    _Alignas(16) struct frame_140001650 {
        uint32_t var_m1E0;
        uint32_t var_m1DC;
        int64_t var_m1D8;
        int32_t var_m1D0;
        uint8_t gap14[4];
        int64_t var_m1C8;
        int8_t var_m1C0;
        int8_t var_m1BF;
        int8_t var_m1BE;
        uint8_t gap23[5];
        int64_t var_m1B8;
        int32_t var_m1B0;
        int32_t var_m1AC;
        int32_t var_m1A8;
        int32_t var_m1A4;
        int32_t var_m1A0;
        int32_t var_m19C;
        int32_t var_m198;
        int32_t var_m194;
        int32_t var_m190;
        int32_t var_m18C;
        int32_t var_m188;
        uint8_t gap5C[4];
        int64_t var_m180;
        uint64_t var_m178;
        uint64_t var_m170;
        uint64_t var_m168;
        uint64_t var_m160;
        uint64_t var_m158;
        uint64_t var_m150;
        uint64_t var_m148;
        uint64_t var_m140;
        uint64_t var_m138;
        uint64_t var_m130;
        uint64_t var_m128;
        uint64_t var_m120;
        uint8_t var_m118[184];
        uint8_t var_m60[8];
        uint64_t var_m58;
        uint8_t var_m50[80];
        uint8_t gap1E0[16];
    } stack_storage;
    uint64_t v885;
    uint64_t v887;
    int64_t v921;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&stack_storage + 384;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    neverd_mem_store_relaxed_i64((uintptr_t)&stack_storage.var_m58, __builtin_bit_cast(int64_t, (uintptr_t)&stack_storage.var_m60 - (uint64_t)unk_14000A040));
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
            v885 = neverd_mem_load_relaxed_i64((uintptr_t)&stack_storage.var_m58);
            v887 = (uintptr_t)&stack_storage.var_m60 - v885;
    if (unk_14000A040 == v887) {
        return 0;
    } else {
        
        v921 = sub_1400011D0(v887);
        return 3;
    }
}
#undef g_14000A000_bytes
#undef unk_14000A040
#undef sub_140004F08
#undef sub_1400011E8
#undef sub_1400011D0

#define g_14000A000_bytes (*(struct block *)(buffer+0xA000))
#define unk_14000A040 (*(uint64_t *)(buffer+0xA040))
_Noreturn void case_91_stop(void) {
    ({ __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory"); __builtin_unreachable(); });
}
#define sub_140004F08(...) (native_failure?case_91_stop(__VA_ARGS__):record())
#define sub_1400011E8 case_91_report
#define sub_1400011D0 case_91_verify
_Noreturn void sub_1400011E8(void) {
    sub_140004F08();
}
int64_t sub_1400011D0(int64_t arg0) {
    if (arg0 != *(int64_t *)(uintptr_t)(&g_14000A000_bytes.b[64])) {
        sub_1400011E8();
    }
    return arg0;
}
#undef sub_1400011D0
#define sub_1400011D0(x) (delivered=(x), ++attempts, case_91_verify(delivered))
static int case_91(unsigned k,uint64_t original) {
    _Alignas(16) struct frame_140004290 {
        uint8_t var_m100[4];
        uint8_t var_mFC[4];
        uint8_t var_mF8[8];
        uint64_t var_mF0;
        uint8_t var_mE8[184];
        uint8_t var_m30[8];
        uint64_t var_m28;
        uint8_t gapE0[48];
    } stack_storage;
    int64_t v10;
    uint64_t v5;
    uint64_t v7;
    uint64_t *cookie = (uint64_t *)(buffer + 0xA040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&stack_storage + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    neverd_mem_store_relaxed_i64((uintptr_t)&stack_storage.var_m28, __builtin_bit_cast(int64_t, (uintptr_t)&stack_storage.var_m30 - (uint64_t)unk_14000A040));
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
            v5 = neverd_mem_load_relaxed_i64((uintptr_t)&stack_storage.var_m28);
            v7 = (uintptr_t)&stack_storage.var_m30 - v5;
    if (unk_14000A040 == v7) {
        return 0;
    } else {
        
        v10 = sub_1400011D0(v7);
        return 3;
    }
}
#undef g_14000A000_bytes
#undef unk_14000A040
#undef sub_140004F08
#undef sub_1400011E8
#undef sub_1400011D0

#define g_140008000_bytes (buffer+0x8000)
#define unk_140008040 (*(uint64_t *)(buffer+0x8040))
_Noreturn void case_105_stop(int64_t arg0) {
    ({ __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory"); __builtin_unreachable(); });
}
#define sub_140004C68(...) (native_failure?case_105_stop(__VA_ARGS__):record())
#define sub_140001088 case_105_report
#define sub_140001070 case_105_verify
_Noreturn void sub_140001088(int64_t arg0) {
    sub_140004C68(arg0);
}
int64_t sub_140001070(int64_t arg0) {
    if (arg0 == *(int64_t *)(uintptr_t)(&g_140008000_bytes[64])) {
        return arg0;
    }
    sub_140001088(arg0);
}
#undef sub_140001070
#define sub_140001070(x) (delivered=(x), ++attempts, case_105_verify(delivered))
static int case_105(unsigned k,uint64_t original) {
    _Alignas(16) struct frame_140003748 {
        uint32_t var_m80;
        int8_t var_m7C;
        uint8_t gap5[3];
        uint32_t var_m78;
        uint32_t var_m74;
        uint8_t gap10[8];
        uint8_t var_m68[16];
        uint8_t var_m58[16];
        uint8_t var_m48[16];
        uint8_t var_m38[16];
        uint64_t var_m28;
        uint8_t gap60[48];
    } stack_storage;
    int64_t v11;
    uint64_t v7;
    uint64_t v9;
    uint64_t *cookie = (uint64_t *)(buffer + 0x8040);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&stack_storage + 80;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    neverd_mem_store_relaxed_i64((uintptr_t)&stack_storage.var_m28, __builtin_bit_cast(int64_t, (uintptr_t)&stack_storage.var_m38[8] - (uint64_t)unk_140008040));
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    v7 = neverd_mem_load_relaxed_i64((uintptr_t)&stack_storage.var_m28);
    v9 = (uintptr_t)&stack_storage.var_m38[8] - v7;
    if (unk_140008040 == v9) {
        return 0;
    } else {
        
        v11 = sub_140001070(v9);
        return 3;
    }
}
#undef g_140008000_bytes
#undef unk_140008040
#undef sub_140004C68
#undef sub_140001088
#undef sub_140001070

#define g_140011000_bytes (*(struct block *)(buffer+0x11000))
_Noreturn void case_114_stop(int64_t arg0) {
    ({ __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory"); __builtin_unreachable(); });
}
#define sub_14000A598(...) (native_failure?case_114_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_114_report
#define sub_140003DE0 case_114_verify
_Noreturn void sub_140003DF8(int64_t arg0) {
    sub_14000A598(arg0);
}
int64_t sub_140003DE0(int64_t arg0) {
    if (arg0 == *(int64_t *)(uintptr_t)(&g_140011000_bytes.b[5248])) {
        return arg0;
    }
    sub_140003DF8(arg0);
}
#undef sub_140003DE0
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_114_verify(delivered))
static int case_114(unsigned k,uint64_t original) {
    _Alignas(16) struct frame_140004380 {
        uint32_t var_m210;
        uint32_t var_m20C;
        int64_t var_m208;
        int64_t var_m200;
        uint32_t var_m1F8;
        int8_t var_m1F4;
        int8_t var_m1F3;
        int8_t var_m1F2;
        int8_t var_m1F1;
        int8_t var_m1F0;
        int8_t var_m1EF;
        int8_t var_m1EE;
        int8_t var_m1ED;
        int8_t var_m1EC;
        int8_t var_m1EB;
        int8_t var_m1EA;
        int8_t var_m1E9;
        int8_t var_m1E8;
        int8_t var_m1E7;
        uint8_t gap2A[6];
        int64_t var_m1E0;
        uint8_t gap38[120];
        uint64_t var_m160;
        int32_t var_m158;
        uint8_t gapBC[100];
        int64_t var_mF0;
        uint8_t var_mE8[184];
        uint8_t var_m30[8];
        uint64_t var_m28;
        uint8_t var_m20[32];
        uint8_t gap210[16];
    } stack_storage;
    int64_t v273;
    int64_t v278;
    int64_t v283;
    int64_t v298;
    int64_t v302;
    int64_t v305;
    int64_t v309;
    int64_t v342;
    int64_t v347;
    int64_t v361;
    int64_t v365;
    int64_t v369;
    int64_t v405;
    int64_t v408;
    int64_t v423;
    int64_t v426;
    int64_t v429;
    uint64_t v42_0;
    int64_t v492;
    int64_t v494;
    int64_t v507;
    int64_t v514;
    int64_t v517;
    int64_t v528;
    int64_t v536;
    int64_t v542;
    int64_t v548;
    int64_t v555;
    uint64_t v564;
    uint64_t v572;
    uint64_t v573;
    int64_t v574;
    uint64_t v575;
    int64_t v577;
    uint64_t *cookie = (uint64_t *)(buffer + 0x12480);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&stack_storage + 480;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    v42_0 = *(uint64_t *)(uintptr_t)(&g_140011000_bytes.b[5248]);
    neverd_mem_store_relaxed_i64((uintptr_t)&stack_storage.var_m28, __builtin_bit_cast(int64_t, (uintptr_t)&stack_storage.var_m30 - v42_0));
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
v273 = (uintptr_t)&stack_storage.var_m210;
v278 = v273;
v283 = v273;
v298 = v273;
v302 = v298;
v309 = v298;
v305 = v298;
v342 = v298;
v347 = v342;
v361 = v342;
v365 = v361;
v369 = v361;
v405 = v361;
v408 = v361;
v429 = v405;
v426 = v405;
v423 = v405;
v492 = v423;
v494 = v423;
v507 = v492;
v517 = v507;
v514 = v507;
v528 = v517;
v536 = v528;
v542 = v536;
v548 = v542;
v555 = v548;
v564 = v555;
v572 = v564 + 0x1E0;
    v573 = neverd_mem_load_relaxed_i64((uintptr_t)(v572 + 8));
    v574 = *(int64_t *)(uintptr_t)(&g_140011000_bytes.b[5248]);
    v575 = v572 - v573;
    if (v574 == v575) {
        return 0;
    } else {
        
        v577 = sub_140003DE0(v575);
        return 3;
    }
}
#undef g_140011000_bytes
#undef sub_14000A598
#undef sub_140003DF8
#undef sub_140003DE0

#define g_140011000_bytes (*(struct block *)(buffer+0x11000))
#define unk_140012480 (*(uint64_t *)(buffer+0x12480))
_Noreturn void case_115_stop(int64_t arg0) {
    ({ __asm__ volatile("mov w0, #2\n\tbrk #0xF003" ::: "x0", "memory"); __builtin_unreachable(); });
}
#define sub_14000A598(...) (native_failure?case_115_stop(__VA_ARGS__):record())
#define sub_140003DF8 case_115_report
#define sub_140003DE0 case_115_verify
_Noreturn void sub_140003DF8(int64_t arg0) {
    sub_14000A598(arg0);
}
int64_t sub_140003DE0(int64_t arg0) {
    if (arg0 == *(int64_t *)(uintptr_t)(&g_140011000_bytes.b[5248])) {
        return arg0;
    }
    sub_140003DF8(arg0);
}
#undef sub_140003DE0
#define sub_140003DE0(x) (delivered=(x), ++attempts, case_115_verify(delivered))
static int case_115(unsigned k,uint64_t original) {
    _Alignas(16) struct frame_140008B00 {
        int32_t var_m100;
        uint8_t var_mFC[4];
        uint8_t var_mF8[4];
        uint8_t var_mF4[4];
        uint64_t var_mF0;
        uint8_t var_mE8[184];
        uint8_t var_m30[8];
        uint64_t var_m28;
        uint8_t gapE0[48];
    } stack_storage;
    uint64_t v11;
    int64_t v13;
    uint64_t v9;
    uint64_t *cookie = (uint64_t *)(buffer + 0x12480);
    *cookie = original;
    uintptr_t frame = (uintptr_t)&stack_storage + 208;
    uint64_t *slot = (uint64_t *)(frame + 8);
    *slot=0;
    neverd_mem_store_relaxed_i64((uintptr_t)&stack_storage.var_m28, __builtin_bit_cast(int64_t, (uintptr_t)&stack_storage.var_m30 - (uint64_t)unk_140012480));
    if (*slot != frame - original) return 2;
    if (k==65) *cookie=~original;
    else if(k) *slot ^= UINT64_C(1)<<(k-1);
    expected=frame-*slot;
    v9 = neverd_mem_load_relaxed_i64((uintptr_t)&stack_storage.var_m28);
    v11 = (uintptr_t)&stack_storage.var_m30 - v9;
    if (unk_140012480 == v11) {
        return 0;
    } else {
        
        v13 = sub_140003DE0(v11);
        return 3;
    }
}
#undef g_140011000_bytes
#undef unk_140012480
#undef sub_14000A598
#undef sub_140003DF8
#undef sub_140003DE0

static int (*cases[])(unsigned, uint64_t)={case_2,case_3,case_17,case_26,case_27,case_41,case_50,case_51,case_65,case_74,case_75,case_90,case_91,case_105,case_114,case_115};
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
