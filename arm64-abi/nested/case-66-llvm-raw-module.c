#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#ifndef __neverd_aarch64_raw_call
#if defined(__clang__)
#if __has_feature(ptrauth_calls)
#define __neverd_aarch64_raw_call(fn) __builtin_ptrauth_sign_unauthenticated((fn), 0, 0)
#endif
#endif
#ifndef __neverd_aarch64_raw_call
#define __neverd_aarch64_raw_call(fn) (fn)
#endif
#endif
static union {uint64_t w[512];unsigned char b[4096];} g_140003000_bytes,g_140004000_bytes;
static unsigned char _nd_codeptr_140004000[4096],off_140003008[16],off_1400030B0[16];
struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b {
    uint32_t field_0;
    void* field_1;
    uint32_t field_2;
    uint32_t field_3;
    uint32_t field_4;
    uint32_t field_5;
    void* field_6;
};
struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24 {
    uint32_t field_0;
    void* field_1;
    void* field_2;
    uint64_t field_3;
    void* field_4;
};
struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134 {
    uint64_t field_0;
    uint64_t field_1;
    void* field_2;
    uint64_t field_3;
};
struct neverd_array_2_i64 {
    uint64_t elements[2];
};
struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 {
    uint64_t field_0;
    void* field_1;
    uint64_t field_2;
    void* field_3;
    struct neverd_array_2_i64 field_4;
    uint64_t field_5;
};
struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3 {
    uint64_t field_0;
    uint64_t field_1;
    uint64_t field_2;
    void* field_3;
    uint64_t field_4;
};
struct neverd_aggregate_a05f74ddb5eca304e2dc435786a04c3c {
    void* field_0;
    uint64_t field_1;
    void* field_2;
    uint64_t field_3;
};
uint64_t sub_1400010A8();
void sub_140001114(uint64_t arg0, uint64_t arg1);
uint64_t sub_140001128(uint64_t arg0, uint64_t arg1);
void sub_14000116C(uint64_t arg0, uint64_t arg1);
uint64_t sub_140001180(uint64_t arg0, uint64_t arg1);
uint64_t sub_14000119C(uint64_t arg0, uint64_t arg1);
void sub_14000131C(void* arg0, uint32_t arg1);
void sub_140001324(void* arg0);
void sub_14000133C(void* arg0);
void sub_140001358(void* arg0, uint64_t arg1);
void sub_140001374(void* arg0, void* arg1);
void sub_14000138C();
void sub_140001390(void* arg0);
uint64_t _CxxThrowException(uint64_t, uint64_t);
void* neverd_eh_msvc_throw_info(void*);
uint32_t neverd_eh_msvc_invoke(void*, void*, void*, uint64_t, uint64_t, void*, void*);
static void sub_1400010A8_eh_call_1(void* context);
static void sub_140001128_eh_call_1(void* context);
static void sub_140001128_eh_call_2(void* context);
static const char neverd_eh_type[30] = ".\?AUProbeError@\?A0xC08A1B2F@@";
static const struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b neverd_eh_throw_140003B48_types[1] = {(struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b){0, neverd_eh_type, 0, -1, 0, 4, ((void*)0)}};
static struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24 neverd_eh_throw_140003B48 = (struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24){0, ((void*)0), neverd_eh_throw_140003B48_types, 1, ((void*)0)};
static const struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134 sub_1400010A8_eh_unwind[8] = {(struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){-1, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){0, 1, sub_14000116C, 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){1, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){2, 1, sub_140001114, 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){1, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){4, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){4, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){-1, 0, ((void*)0), 0}};
/* neverd_eh_type.67 */
static const char neverd_eh_type_67[30] = ".\?AUProbeError@\?A0xC08A1B2F@@";
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_1400010A8_eh_try_0[1] = {(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7){8, neverd_eh_type_67, -56, sub_140001128, (struct neverd_array_2_i64){{0}}, 0}};
/* neverd_eh_type.68 */
static const char neverd_eh_type_68[29] = ".\?AUProbeBase@\?A0xC08A1B2F@@";
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_1400010A8_eh_try_1[1] = {(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7){8, neverd_eh_type_68, -80, sub_14000119C, (struct neverd_array_2_i64){{0}}, 0}};
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_1400010A8_eh_try_2[1] = {(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7){0, ((void*)0), 0, sub_140001180, (struct neverd_array_2_i64){{0}}, 0}};
static const struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3 sub_1400010A8_eh_tries[3] = {(struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3){2, 3, 6, sub_1400010A8_eh_try_0, 1}, (struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3){5, 5, 6, sub_1400010A8_eh_try_1, 1}, (struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3){0, 6, 7, sub_1400010A8_eh_try_2, 1}};
static const struct neverd_aggregate_a05f74ddb5eca304e2dc435786a04c3c sub_1400010A8_eh = (struct neverd_aggregate_a05f74ddb5eca304e2dc435786a04c3c){sub_1400010A8_eh_unwind, 8, sub_1400010A8_eh_tries, 3};
/* neverd_eh_type.94 */
static const char neverd_eh_type_94[32] = ".\?AUProbeDerived@\?A0xC08A1B2F@@";
/* neverd_eh_type.95 */
static const char neverd_eh_type_95[29] = ".\?AUProbeBase@\?A0xC08A1B2F@@";
static const struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b neverd_eh_throw_140003BB0_types[2] = {(struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b){0, neverd_eh_type_94, 0, -1, 0, 0x10, sub_140001358}, (struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b){0, neverd_eh_type_95, 0, -1, 0, 0x10, sub_140001374}};
static struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24 neverd_eh_throw_140003BB0 = (struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24){0, sub_14000138C, neverd_eh_throw_140003BB0_types, 2, ((void*)0)};
static const struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134 sub_140001128_eh_unwind[8] = {(struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){-1, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){0, 1, sub_14000116C, 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){1, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){2, 1, sub_140001114, 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){1, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){4, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){4, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){-1, 0, ((void*)0), 0}};
/* neverd_eh_type.96 */
static const char neverd_eh_type_96[30] = ".\?AUProbeError@\?A0xC08A1B2F@@";
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_140001128_eh_try_0[1] = {(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7){8, neverd_eh_type_96, -56, sub_140001128, (struct neverd_array_2_i64){{0}}, 0}};
/* neverd_eh_type.97 */
static const char neverd_eh_type_97[29] = ".\?AUProbeBase@\?A0xC08A1B2F@@";
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_140001128_eh_try_1[1] = {(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7){8, neverd_eh_type_97, -80, sub_14000119C, (struct neverd_array_2_i64){{0}}, 0}};
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_140001128_eh_try_2[1] = {(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7){0, ((void*)0), 0, sub_140001180, (struct neverd_array_2_i64){{0}}, 0}};
static const struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3 sub_140001128_eh_tries[3] = {(struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3){2, 3, 6, sub_140001128_eh_try_0, 1}, (struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3){5, 5, 6, sub_140001128_eh_try_1, 1}, (struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3){0, 6, 7, sub_140001128_eh_try_2, 1}};
static const struct neverd_aggregate_a05f74ddb5eca304e2dc435786a04c3c sub_140001128_eh = (struct neverd_aggregate_a05f74ddb5eca304e2dc435786a04c3c){sub_140001128_eh_unwind, 8, sub_140001128_eh_tries, 3};
uint64_t sub_1400010A8() {
    void* v0;
    void* v4;
    uint64_t v5;
    uint32_t ld7;
    uint64_t neverd_eh_continuation8;
    _Alignas(8) uint8_t neverd_eh_call9[16];
    _Alignas(16) struct {
        uint8_t gap0[152];
        uint64_t var_m28;
        uint8_t gapA0[32];
    } frame0;

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 168) = (uint64_t)v0;
    *(uint32_t*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(&_nd_codeptr_140004000) + 0x130ULL) = 0;
    sub_14000131C((void*)(uintptr_t)(((char*)&frame0 + 156)), 1);
    sub_14000131C((void*)(uintptr_t)(&frame0.var_m28), 10);
    sub_14000131C((void*)(uintptr_t)(((char*)&frame0 + 148)), 0x1F);
    v4 = neverd_eh_msvc_throw_info(&neverd_eh_throw_140003B48);
    *(uint64_t *)(uintptr_t)(&neverd_eh_call9) = (uint64_t)(uintptr_t)(((char*)&frame0 + 148));
    *(uint64_t *)((char*)&neverd_eh_call9 + 8) = (uint64_t)v4;
    if (neverd_eh_msvc_invoke(sub_1400010A8_eh_call_1, &neverd_eh_call9, &sub_1400010A8_eh, 3, -1, ((char*)&frame0 + 192), &neverd_eh_continuation8)) {
        goto L_neverd_eh_caught;
    } else {
        goto L_neverd_eh_returned;
    }
L_neverd_eh_caught:
    v5 = neverd_eh_continuation8;
    switch ((uint64_t)(v5)) {
    case 5368713464ULL: {
        goto L_bb_2;
    }
    case 5368713476ULL: {
        goto L_bb_3;
    }
    default: {
        goto L_neverd_eh_unknown_continuation;
    }
    }
L_neverd_eh_unknown_continuation:
    __builtin_trap();
    __builtin_unreachable();
L_neverd_eh_returned:
    __builtin_unreachable();
L_bb_2:
    sub_140001324((void*)(uintptr_t)(((char*)&frame0 + 156)));
L_bb_3:
    ld7 = *(uint32_t *)((char*)&frame0 + 108);
    return (uint64_t)((uint32_t)(ld7));
}
void sub_140001114(uint64_t arg0, uint64_t arg1) {
    uint64_t sub1;
    uint64_t sub160;

    sub1 = arg1 - 0x20;
    sub160 = sub1 - 8;
    sub_140001324((void*)(uintptr_t)((void*)sub160));
    return;
}
uint64_t sub_140001128(uint64_t arg0, uint64_t arg1) {
    void* neverd_eh_frame0;
    uint64_t sub1;
    uint64_t ld2;
    uint32_t ld243;
    void* v4;
    uint64_t v5;
    uint64_t neverd_eh_continuation6;
    _Alignas(8) uint8_t neverd_eh_call7[24];
    _Alignas(8) uint8_t neverd_eh_call418[16];

    neverd_eh_frame0 = (void*)arg1;
    sub1 = arg1 - 0x20;
    ld2 = *(uint64_t *)((void*)(sub1 + -24));
    ld243 = *(uint32_t *)((void*)ld2);
    if ((unsigned)ld243 == 0x1F) {
        goto L_bb_3;
    }
    *(uint32_t *)((void*)(sub1 + -52)) = -200;
L_bb_2:
    return 0x1400010F8;
L_bb_3:
    { void* memory_value9 = (void*)(sub1 - 0x28);
        __builtin_memcpy((void *)(uintptr_t)(&neverd_eh_call7), &memory_value9, 8);
    }
    { void* memory_value10 = sub_14000133C;
        __builtin_memcpy((void *)(uintptr_t)(((char*)&neverd_eh_call7 + 8)), &memory_value10, 8);
    }
    if (neverd_eh_msvc_invoke(sub_140001128_eh_call_1, &neverd_eh_call7, &sub_140001128_eh, 4, 4, neverd_eh_frame0, &neverd_eh_continuation6)) {
        goto L_neverd_eh_unknown_continuation;
    } else {
        goto L_bb_4;
    }
L_neverd_eh_unknown_continuation:
    __builtin_trap();
    __builtin_unreachable();
L_bb_4:
    v4 = neverd_eh_msvc_throw_info(&neverd_eh_throw_140003BB0);
    *(uint64_t *)(uintptr_t)(&neverd_eh_call418) = (sub1 - 0x28);
    *(uint64_t *)((char*)&neverd_eh_call418 + 8) = (uint64_t)v4;
    if (neverd_eh_msvc_invoke(sub_140001128_eh_call_2, &neverd_eh_call418, &sub_140001128_eh, 5, 4, neverd_eh_frame0, &neverd_eh_continuation6)) {
        goto L_neverd_eh_caught43;
    } else {
        goto L_neverd_eh_returned42;
    }
L_neverd_eh_caught43:
    v5 = neverd_eh_continuation6;
    if ((uint64_t)(v5) == 0x140001144) {
        goto L_bb_2;
    }
    __builtin_trap();
    __builtin_unreachable();
L_neverd_eh_returned42:
    __builtin_unreachable();
}
void sub_14000116C(uint64_t arg0, uint64_t arg1) {
    uint64_t sub1;
    uint64_t sub160;

    sub1 = arg1 - 0x20;
    sub160 = sub1 - 4;
    sub_140001324((void*)(uintptr_t)((void*)sub160));
    return;
}
uint64_t sub_140001180(uint64_t arg0, uint64_t arg1) {
    uint64_t sub0;

    sub0 = arg1 - 0x20;
    *(uint32_t *)((void*)(sub0 + -52)) = -300;
    return 0x140001104;
}
uint64_t sub_14000119C(uint64_t arg0, uint64_t arg1) {
    uint64_t sub0;
    uint64_t ld1;
    uint64_t ld462;
    uint32_t ld513;
    uint32_t ld564;

    sub0 = arg1 - 0x20;
    ld1 = *(uint64_t *)((void*)(sub0 + -48));
    ld462 = *(uint64_t *)((void*)(sub0 + -24));
    ld513 = *(uint32_t *)((void*)(ld1 + 8));
    ld564 = *(uint32_t *)((void*)ld462);
    *(uint32_t *)((void*)(sub0 + -52)) = (ld564 + ld513);
    return 0x140001144;
}
void sub_140001358(void* arg0, uint64_t arg1) {
    uint64_t v0;

    v0 = (uint64_t)arg0;
    sub_140001374((void*)(uintptr_t)((void*)v0), (void*)(uintptr_t)((void*)arg1));
    *(uint64_t *)((void*)v0) = (uint64_t)(void*)&off_140003008;
    return;
}
void sub_140001374(void* arg0, void* arg1) {
    uint64_t v0;
    uint32_t ld1;

    v0 = (uint64_t)arg0;
    *(uint64_t *)((void*)v0) = (uint64_t)(void*)&off_1400030B0;
    ld1 = *(uint32_t *)((void*)((uint64_t)arg1 + 8));
    *(uint32_t *)((void*)(v0 + 8)) = ld1;
    return;
}
void sub_14000138C() {
    return;
}
static void sub_1400010A8_eh_call_1(void* context) {
    uint64_t v0;
    uint64_t v1;

    v0 = *(uint64_t *)((void*)((uint8_t*)(context)));
    v1 = *(uint64_t *)((void*)((uint8_t*)(context) + 0x8ULL));
    _CxxThrowException(v0, v1);
    __builtin_unreachable();
}
static void sub_140001128_eh_call_1(void* context) {
    void* v0;
    void* v1;

    __builtin_memcpy(&v0, (const void *)(uintptr_t)((void*)((uint8_t*)(context))), 8);
    __builtin_memcpy(&v1, (const void *)(uintptr_t)((void*)((uint8_t*)(context) + 0x8ULL)), 8);
    *(uint64_t *)((void*)((uint8_t*)(context) + 0x10ULL)) = __neverd_aarch64_raw_call(((uint64_t (*)(void*))(v1)))(v0);
    return;
}
static void sub_140001128_eh_call_2(void* context) {
    uint64_t v0;
    uint64_t v1;

    v0 = *(uint64_t *)((void*)((uint8_t*)(context)));
    v1 = *(uint64_t *)((void*)((uint8_t*)(context) + 0x8ULL));
    _CxxThrowException(v0, v1);
    __builtin_unreachable();
}
