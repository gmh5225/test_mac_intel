#include <stdbool.h>
#include <stdint.h>

#ifndef __neverd_aarch64_code_address
#if defined(__clang__)
#if __has_feature(ptrauth_calls)
#define __neverd_aarch64_code_address(fn) __builtin_ptrauth_strip((void *)(fn), 0)
#endif
#endif
#ifndef __neverd_aarch64_code_address
#define __neverd_aarch64_code_address(fn) (fn)
#endif
#endif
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

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */


#ifndef NEVERD_C_AGGREGATE_cb05ffa9141ec71d54b16a46602d7e2b
#define NEVERD_C_AGGREGATE_cb05ffa9141ec71d54b16a46602d7e2b
struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b {
    uint32_t field_0;
    void* field_1;
    uint32_t field_2;
    uint32_t field_3;
    uint32_t field_4;
    uint32_t field_5;
    void* field_6;
};
#endif
_Static_assert(sizeof(struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b) == 40, "LLVM aggregate size");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b, field_0) == 0, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b, field_1) == 8, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b, field_2) == 16, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b, field_3) == 20, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b, field_4) == 24, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b, field_5) == 28, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b, field_6) == 32, "LLVM aggregate field offset");

#ifndef NEVERD_C_AGGREGATE_7acdf418890bdd3608cf12464c7c5f24
#define NEVERD_C_AGGREGATE_7acdf418890bdd3608cf12464c7c5f24
struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24 {
    uint32_t field_0;
    void* field_1;
    void* field_2;
    uint64_t field_3;
    void* field_4;
};
#endif
_Static_assert(sizeof(struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24) == 40, "LLVM aggregate size");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24, field_0) == 0, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24, field_1) == 8, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24, field_2) == 16, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24, field_3) == 24, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24, field_4) == 32, "LLVM aggregate field offset");

#ifndef NEVERD_C_AGGREGATE_8fb67614ea7645b3f66ae459af4a4134
#define NEVERD_C_AGGREGATE_8fb67614ea7645b3f66ae459af4a4134
struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134 {
    uint64_t field_0;
    uint64_t field_1;
    void* field_2;
    uint64_t field_3;
};
#endif
_Static_assert(sizeof(struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134) == 32, "LLVM aggregate size");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134, field_0) == 0, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134, field_1) == 8, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134, field_2) == 16, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134, field_3) == 24, "LLVM aggregate field offset");

#ifndef NEVERD_C_AGGREGATE_426f6bd6eb46f0eec40b2ac95d871113
#define NEVERD_C_AGGREGATE_426f6bd6eb46f0eec40b2ac95d871113
struct neverd_array_2_i64 {
    uint64_t elements[2];
};
#endif
_Static_assert(sizeof(struct neverd_array_2_i64) == 16, "LLVM aggregate size");

#ifndef NEVERD_C_AGGREGATE_798c63de1a997f6535c58fa128b152b7
#define NEVERD_C_AGGREGATE_798c63de1a997f6535c58fa128b152b7
struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 {
    uint64_t field_0;
    void* field_1;
    uint64_t field_2;
    void* field_3;
    struct neverd_array_2_i64 field_4;
    uint64_t field_5;
};
#endif
_Static_assert(sizeof(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7) == 56, "LLVM aggregate size");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7, field_0) == 0, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7, field_1) == 8, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7, field_2) == 16, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7, field_3) == 24, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7, field_4) == 32, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7, field_5) == 48, "LLVM aggregate field offset");

#ifndef NEVERD_C_AGGREGATE_9ce5c54099077a8c747e8f55a3b8c6f3
#define NEVERD_C_AGGREGATE_9ce5c54099077a8c747e8f55a3b8c6f3
struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3 {
    uint64_t field_0;
    uint64_t field_1;
    uint64_t field_2;
    void* field_3;
    uint64_t field_4;
};
#endif
_Static_assert(sizeof(struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3) == 40, "LLVM aggregate size");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3, field_0) == 0, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3, field_1) == 8, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3, field_2) == 16, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3, field_3) == 24, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3, field_4) == 32, "LLVM aggregate field offset");

#ifndef NEVERD_C_AGGREGATE_a05f74ddb5eca304e2dc435786a04c3c
#define NEVERD_C_AGGREGATE_a05f74ddb5eca304e2dc435786a04c3c
struct neverd_aggregate_a05f74ddb5eca304e2dc435786a04c3c {
    void* field_0;
    uint64_t field_1;
    void* field_2;
    uint64_t field_3;
};
#endif
_Static_assert(sizeof(struct neverd_aggregate_a05f74ddb5eca304e2dc435786a04c3c) == 32, "LLVM aggregate size");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_a05f74ddb5eca304e2dc435786a04c3c, field_0) == 0, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_a05f74ddb5eca304e2dc435786a04c3c, field_1) == 8, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_a05f74ddb5eca304e2dc435786a04c3c, field_2) == 16, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_a05f74ddb5eca304e2dc435786a04c3c, field_3) == 24, "LLVM aggregate field offset");

void sub_140001114(uint64_t arg0, uint64_t arg1);
uint64_t sub_140001128(uint64_t arg0, uint64_t arg1);
void sub_14000116C(uint64_t arg0, uint64_t arg1);
uint64_t sub_140001180(uint64_t arg0, uint64_t arg1);
uint64_t sub_14000119C(uint64_t arg0, uint64_t arg1);
void sub_140001384(void* arg0, void* arg1);
void sub_1400013A0(void* arg0, void* arg1);
void sub_1400013B8();
uint64_t sub_140001348(uint64_t, uint64_t);
uint64_t _CxxThrowException(uint64_t, uint64_t);
uint64_t sub_140001350(uint64_t, ...);
void* neverd_eh_msvc_throw_info(void*);
uint32_t neverd_eh_msvc_invoke(void*, void*, void*, uint64_t, uint64_t, void*, void*);
static void sub_1400010A8_eh_call_1(void* context);
uint64_t sub_140001368(uint64_t);
static void sub_140001128_eh_call_1(void* context);
static void sub_140001128_eh_call_2(void* context);
/* neverd.image: 0x140001000 (original loaded image storage) */
_Alignas(4096) extern uint8_t unk_140001000[24640];
/* neverd.image-code: 0x140003008=sub_1400013D4 0x1400030B0=sub_1400013D4 0x1400030E0=sub_1400015E0 0x140003338=sub_1400015D0 0x140003348=sub_1400021C4 0x140003358=sub_140001718 0x140003370=sub_140001640 0x140003378=sub_1400016F8 0x1400030B0=sub_1400013D4 0x1400030E0=sub_1400015E0 0x140003338=sub_1400015D0 0x140003348=sub_1400021C4 0x140003358=sub_140001718 0x140003370=sub_140001640 0x140003378=sub_1400016F8 */
static const char neverd_eh_type[30];
static const struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b neverd_eh_throw_140003B58_types[1];
static struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24 neverd_eh_throw_140003B58;
static const struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134 sub_1400010A8_eh_unwind[8];
static const char neverd_eh_type_24[30];
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_1400010A8_eh_try_0[1];
static const char neverd_eh_type_25[29];
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_1400010A8_eh_try_1[1];
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_1400010A8_eh_try_2[1];
static const struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3 sub_1400010A8_eh_tries[3];
static const struct neverd_aggregate_a05f74ddb5eca304e2dc435786a04c3c sub_1400010A8_eh;
static const char neverd_eh_type_51[32];
static const char neverd_eh_type_52[29];
static const struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b neverd_eh_throw_140003BC0_types[2];
static struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24 neverd_eh_throw_140003BC0;
static const struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134 sub_140001128_eh_unwind[8];
static const char neverd_eh_type_53[30];
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_140001128_eh_try_0[1];
static const char neverd_eh_type_54[29];
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_140001128_eh_try_1[1];
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_140001128_eh_try_2[1];
static const struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3 sub_140001128_eh_tries[3];
static const struct neverd_aggregate_a05f74ddb5eca304e2dc435786a04c3c sub_140001128_eh;
static const char neverd_eh_type[30] = ".\?AUProbeError@\?A0xC08A1B2F@@";
static const struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b neverd_eh_throw_140003B58_types[1] = {(struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b){0, neverd_eh_type, 0, -1, 0, 4, ((void*)0)}};
static struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24 neverd_eh_throw_140003B58 = (struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24){0, ((void*)0), neverd_eh_throw_140003B58_types, 1, ((void*)0)};
static const struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134 sub_1400010A8_eh_unwind[8] = {(struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){-1, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){0, 1, sub_14000116C, 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){1, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){2, 1, sub_140001114, 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){1, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){4, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){4, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){-1, 0, ((void*)0), 0}};
/* neverd_eh_type.24 */
static const char neverd_eh_type_24[30] = ".\?AUProbeError@\?A0xC08A1B2F@@";
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_1400010A8_eh_try_0[1] = {(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7){8, neverd_eh_type_24, -56, sub_140001128, (struct neverd_array_2_i64){{0}}, 0}};
/* neverd_eh_type.25 */
static const char neverd_eh_type_25[29] = ".\?AUProbeBase@\?A0xC08A1B2F@@";
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_1400010A8_eh_try_1[1] = {(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7){8, neverd_eh_type_25, -80, sub_14000119C, (struct neverd_array_2_i64){{0}}, 0}};
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_1400010A8_eh_try_2[1] = {(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7){0, ((void*)0), 0, sub_140001180, (struct neverd_array_2_i64){{0}}, 0}};
static const struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3 sub_1400010A8_eh_tries[3] = {(struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3){2, 3, 6, sub_1400010A8_eh_try_0, 1}, (struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3){5, 5, 6, sub_1400010A8_eh_try_1, 1}, (struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3){0, 6, 7, sub_1400010A8_eh_try_2, 1}};
static const struct neverd_aggregate_a05f74ddb5eca304e2dc435786a04c3c sub_1400010A8_eh = (struct neverd_aggregate_a05f74ddb5eca304e2dc435786a04c3c){sub_1400010A8_eh_unwind, 8, sub_1400010A8_eh_tries, 3};
/* neverd_eh_type.51 */
static const char neverd_eh_type_51[32] = ".\?AUProbeDerived@\?A0xC08A1B2F@@";
/* neverd_eh_type.52 */
static const char neverd_eh_type_52[29] = ".\?AUProbeBase@\?A0xC08A1B2F@@";
static const struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b neverd_eh_throw_140003BC0_types[2] = {(struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b){0, neverd_eh_type_51, 0, -1, 0, 0x10, sub_140001384}, (struct neverd_aggregate_cb05ffa9141ec71d54b16a46602d7e2b){0, neverd_eh_type_52, 0, -1, 0, 0x10, sub_1400013A0}};
static struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24 neverd_eh_throw_140003BC0 = (struct neverd_aggregate_7acdf418890bdd3608cf12464c7c5f24){0, sub_1400013B8, neverd_eh_throw_140003BC0_types, 2, ((void*)0)};
static const struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134 sub_140001128_eh_unwind[8] = {(struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){-1, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){0, 1, sub_14000116C, 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){1, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){2, 1, sub_140001114, 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){1, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){4, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){4, 0, ((void*)0), 0}, (struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){-1, 0, ((void*)0), 0}};
/* neverd_eh_type.53 */
static const char neverd_eh_type_53[30] = ".\?AUProbeError@\?A0xC08A1B2F@@";
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_140001128_eh_try_0[1] = {(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7){8, neverd_eh_type_53, -56, sub_140001128, (struct neverd_array_2_i64){{0}}, 0}};
/* neverd_eh_type.54 */
static const char neverd_eh_type_54[29] = ".\?AUProbeBase@\?A0xC08A1B2F@@";
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_140001128_eh_try_1[1] = {(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7){8, neverd_eh_type_54, -80, sub_14000119C, (struct neverd_array_2_i64){{0}}, 0}};
static const struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7 sub_140001128_eh_try_2[1] = {(struct neverd_aggregate_798c63de1a997f6535c58fa128b152b7){0, ((void*)0), 0, sub_140001180, (struct neverd_array_2_i64){{0}}, 0}};
static const struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3 sub_140001128_eh_tries[3] = {(struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3){2, 3, 6, sub_140001128_eh_try_0, 1}, (struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3){5, 5, 6, sub_140001128_eh_try_1, 1}, (struct neverd_aggregate_9ce5c54099077a8c747e8f55a3b8c6f3){0, 6, 7, sub_140001128_eh_try_2, 1}};
static const struct neverd_aggregate_a05f74ddb5eca304e2dc435786a04c3c sub_140001128_eh = (struct neverd_aggregate_a05f74ddb5eca304e2dc435786a04c3c){sub_140001128_eh_unwind, 8, sub_140001128_eh_tries, 3};
/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=__CxxFrameHandler3
 * code=[0x1400010A8, 0x140001114), unwind=0x140003BD0
 * cxx.format=fh3, states=8, try_blocks=3, ip_states=8
 * cxx.unwind[0]: to_state=-1, kind=none
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x14000116C
 * cxx.unwind[2]: to_state=1, kind=none
 * cxx.unwind[3]: to_state=2, kind=direct, action=0x140001114
 * cxx.unwind[4]: to_state=1, kind=none
 * cxx.unwind[5]: to_state=4, kind=none
 * cxx.unwind[6]: to_state=4, kind=none
 * cxx.unwind[7]: to_state=-1, kind=none
 * cxx.try[0]: states=2..3, catch_high=6, handlers=1
 *   catch[0]: type=0x140004000, handler=0x140001128, adjectives=0x8, object_offset=-56, parent_frame_offset=0
 * cxx.try[1]: states=5..5, catch_high=6, handlers=1
 *   catch[0]: type=0x140004030, handler=0x14000119C, adjectives=0x8, object_offset=-80, parent_frame_offset=0
 * cxx.try[2]: states=0..6, catch_high=7, handlers=1
 *   catch[0]: type=0x0, handler=0x140001180, adjectives=0x40, object_offset=0, parent_frame_offset=0
 * cxx.ip_state[0]: ip=0x1400010A8, state=-1
 * cxx.ip_state[1]: ip=0x1400010E8, state=3
 * cxx.ip_state[2]: ip=0x1400010F4, state=-1
 * cxx.ip_state[3]: ip=0x140001128, state=4
 * cxx.ip_state[4]: ip=0x14000115C, state=5
 * cxx.ip_state[5]: ip=0x140001168, state=4
 * cxx.ip_state[6]: ip=0x140001180, state=7
 * cxx.ip_state[7]: ip=0x14000119C, state=6
 */
uint64_t sub_1400010A8() {
    void* v0;
    uint64_t call1;
    uint64_t call382;
    uint64_t call433;
    void* v4;
    uint64_t v5;
    uint64_t call536;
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
    { uint32_t image_bits10 = 0;
        for (unsigned image_byte11 = 0; image_byte11 < 4; ++image_byte11)
            ((volatile uint8_t*)(unk_140001000 + 12600))[image_byte11] = ((const uint8_t*)&image_bits10)[image_byte11];
    }
    call1 = sub_140001348((uint64_t)(uintptr_t)(((char*)&frame0 + 156)), 1);
    call382 = sub_140001348((uint64_t)(uintptr_t)(&frame0.var_m28), 10);
    call433 = sub_140001348((uint64_t)(uintptr_t)(((char*)&frame0 + 148)), 0x1F);
    v4 = neverd_eh_msvc_throw_info(&neverd_eh_throw_140003B58);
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
    call536 = sub_140001350((uint64_t)(uintptr_t)(((char*)&frame0 + 156)));
L_bb_3:
    ld7 = *(uint32_t *)((char*)&frame0 + 108);
    return (uint64_t)((uint32_t)(ld7));
}

/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=
 * code=[0x140001114, 0x140001128), unwind=0x140003BE4 */
void sub_140001114(uint64_t arg0, uint64_t arg1) {
    uint64_t sub1;
    uint64_t sub180;

    sub1 = arg1 - 0x20;
    sub180 = sub1 - 8;
    sub_140001350((uint64_t)(void*)sub180, arg1);
    return;
}

/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=__CxxFrameHandler3
 * code=[0x140001128, 0x14000116C), unwind=0x140003BEC
 * cxx.format=fh3, states=8, try_blocks=3, ip_states=8
 * cxx.unwind[0]: to_state=-1, kind=none
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x14000116C
 * cxx.unwind[2]: to_state=1, kind=none
 * cxx.unwind[3]: to_state=2, kind=direct, action=0x140001114
 * cxx.unwind[4]: to_state=1, kind=none
 * cxx.unwind[5]: to_state=4, kind=none
 * cxx.unwind[6]: to_state=4, kind=none
 * cxx.unwind[7]: to_state=-1, kind=none
 * cxx.try[0]: states=2..3, catch_high=6, handlers=1
 *   catch[0]: type=0x140004000, handler=0x140001128, adjectives=0x8, object_offset=-56, parent_frame_offset=0
 * cxx.try[1]: states=5..5, catch_high=6, handlers=1
 *   catch[0]: type=0x140004030, handler=0x14000119C, adjectives=0x8, object_offset=-80, parent_frame_offset=0
 * cxx.try[2]: states=0..6, catch_high=7, handlers=1
 *   catch[0]: type=0x0, handler=0x140001180, adjectives=0x40, object_offset=0, parent_frame_offset=0
 * cxx.ip_state[0]: ip=0x1400010A8, state=-1
 * cxx.ip_state[1]: ip=0x1400010E8, state=3
 * cxx.ip_state[2]: ip=0x1400010F4, state=-1
 * cxx.ip_state[3]: ip=0x140001128, state=4
 * cxx.ip_state[4]: ip=0x14000115C, state=5
 * cxx.ip_state[5]: ip=0x140001168, state=4
 * cxx.ip_state[6]: ip=0x140001180, state=7
 * cxx.ip_state[7]: ip=0x14000119C, state=6
 */
uint64_t sub_140001128(uint64_t arg0, uint64_t arg1) {
    void* neverd_eh_frame0;
    uint64_t sub1;
    uint64_t ld2;
    uint32_t ld253;
    void* v4;
    uint64_t v5;
    uint64_t neverd_eh_continuation6;
    _Alignas(8) uint8_t neverd_eh_call7[24];
    _Alignas(8) uint8_t neverd_eh_call468[16];

    neverd_eh_frame0 = (void*)arg1;
    sub1 = arg1 - 0x20;
    ld2 = *(uint64_t *)((void*)(sub1 + -24));
    ld253 = *(uint32_t *)((void*)ld2);
    if ((unsigned)ld253 == 0x1F) {
        goto L_bb_3;
    }
    *(uint32_t *)((void*)(sub1 + -52)) = -200;
L_bb_2:
    return 0x1400010F8;
L_bb_3:
    *(uint64_t *)(uintptr_t)(&neverd_eh_call7) = (uint64_t)(void*)(sub1 - 0x28);
    { void* memory_value9 = sub_140001368;
        __builtin_memcpy((void *)(uintptr_t)(((char*)&neverd_eh_call7 + 8)), &memory_value9, 8);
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
    v4 = neverd_eh_msvc_throw_info(&neverd_eh_throw_140003BC0);
    *(uint64_t *)(uintptr_t)(&neverd_eh_call468) = (uint64_t)(void*)(sub1 - 0x28);
    *(uint64_t *)((char*)&neverd_eh_call468 + 8) = (uint64_t)v4;
    if (neverd_eh_msvc_invoke(sub_140001128_eh_call_2, &neverd_eh_call468, &sub_140001128_eh, 5, 4, neverd_eh_frame0, &neverd_eh_continuation6)) {
        goto L_neverd_eh_caught48;
    } else {
        goto L_neverd_eh_returned47;
    }
L_neverd_eh_caught48:
    v5 = neverd_eh_continuation6;
    if ((uint64_t)(v5) == 0x140001144) {
        goto L_bb_2;
    }
    __builtin_trap();
    __builtin_unreachable();
L_neverd_eh_returned47:
    __builtin_unreachable();
}

/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=
 * code=[0x14000116C, 0x140001180), unwind=0x140003C00 */
void sub_14000116C(uint64_t arg0, uint64_t arg1) {
    uint64_t sub1;
    uint64_t sub180;

    sub1 = arg1 - 0x20;
    sub180 = sub1 - 4;
    sub_140001350((uint64_t)(void*)sub180, arg1);
    return;
}

/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=__CxxFrameHandler3
 * code=[0x140001180, 0x14000119C), unwind=0x140003C08
 * cxx.format=fh3, states=8, try_blocks=3, ip_states=8
 * cxx.unwind[0]: to_state=-1, kind=none
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x14000116C
 * cxx.unwind[2]: to_state=1, kind=none
 * cxx.unwind[3]: to_state=2, kind=direct, action=0x140001114
 * cxx.unwind[4]: to_state=1, kind=none
 * cxx.unwind[5]: to_state=4, kind=none
 * cxx.unwind[6]: to_state=4, kind=none
 * cxx.unwind[7]: to_state=-1, kind=none
 * cxx.try[0]: states=2..3, catch_high=6, handlers=1
 *   catch[0]: type=0x140004000, handler=0x140001128, adjectives=0x8, object_offset=-56, parent_frame_offset=0
 * cxx.try[1]: states=5..5, catch_high=6, handlers=1
 *   catch[0]: type=0x140004030, handler=0x14000119C, adjectives=0x8, object_offset=-80, parent_frame_offset=0
 * cxx.try[2]: states=0..6, catch_high=7, handlers=1
 *   catch[0]: type=0x0, handler=0x140001180, adjectives=0x40, object_offset=0, parent_frame_offset=0
 * cxx.ip_state[0]: ip=0x1400010A8, state=-1
 * cxx.ip_state[1]: ip=0x1400010E8, state=3
 * cxx.ip_state[2]: ip=0x1400010F4, state=-1
 * cxx.ip_state[3]: ip=0x140001128, state=4
 * cxx.ip_state[4]: ip=0x14000115C, state=5
 * cxx.ip_state[5]: ip=0x140001168, state=4
 * cxx.ip_state[6]: ip=0x140001180, state=7
 * cxx.ip_state[7]: ip=0x14000119C, state=6
 */
uint64_t sub_140001180(uint64_t arg0, uint64_t arg1) {
    uint64_t sub0;

    sub0 = arg1 - 0x20;
    *(uint32_t *)((void*)(sub0 + -52)) = -300;
    return 0x140001104;
}

/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=__CxxFrameHandler3
 * code=[0x14000119C, 0x1400011C8), unwind=0x140003C18
 * cxx.format=fh3, states=8, try_blocks=3, ip_states=8
 * cxx.unwind[0]: to_state=-1, kind=none
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x14000116C
 * cxx.unwind[2]: to_state=1, kind=none
 * cxx.unwind[3]: to_state=2, kind=direct, action=0x140001114
 * cxx.unwind[4]: to_state=1, kind=none
 * cxx.unwind[5]: to_state=4, kind=none
 * cxx.unwind[6]: to_state=4, kind=none
 * cxx.unwind[7]: to_state=-1, kind=none
 * cxx.try[0]: states=2..3, catch_high=6, handlers=1
 *   catch[0]: type=0x140004000, handler=0x140001128, adjectives=0x8, object_offset=-56, parent_frame_offset=0
 * cxx.try[1]: states=5..5, catch_high=6, handlers=1
 *   catch[0]: type=0x140004030, handler=0x14000119C, adjectives=0x8, object_offset=-80, parent_frame_offset=0
 * cxx.try[2]: states=0..6, catch_high=7, handlers=1
 *   catch[0]: type=0x0, handler=0x140001180, adjectives=0x40, object_offset=0, parent_frame_offset=0
 * cxx.ip_state[0]: ip=0x1400010A8, state=-1
 * cxx.ip_state[1]: ip=0x1400010E8, state=3
 * cxx.ip_state[2]: ip=0x1400010F4, state=-1
 * cxx.ip_state[3]: ip=0x140001128, state=4
 * cxx.ip_state[4]: ip=0x14000115C, state=5
 * cxx.ip_state[5]: ip=0x140001168, state=4
 * cxx.ip_state[6]: ip=0x140001180, state=7
 * cxx.ip_state[7]: ip=0x14000119C, state=6
 */
uint64_t sub_14000119C(uint64_t arg0, uint64_t arg1) {
    uint64_t sub0;
    uint64_t ld1;
    uint64_t ld472;
    uint32_t ld523;
    uint32_t ld574;

    sub0 = arg1 - 0x20;
    ld1 = *(uint64_t *)((void*)(sub0 + -48));
    ld472 = *(uint64_t *)((void*)(sub0 + -24));
    ld523 = *(uint32_t *)((void*)(ld1 + 8));
    ld574 = *(uint32_t *)((void*)ld472);
    *(uint32_t *)((void*)(sub0 + -52)) = (ld574 + ld523);
    return 0x140001144;
}

/* neverd.exception: encoding=arm64-packed, status=complete, personality=
 * code=[0x140001384, 0x1400013A0) */
void sub_140001384(void* arg0, void* arg1) {
    uint64_t v0;

    v0 = (uint64_t)arg0;
    sub_1400013A0((void*)(uintptr_t)((void*)v0), (void*)(uintptr_t)((void*)(uint64_t)arg1));
    *(uint64_t *)((void*)v0) = (uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x2008ULL);
    return;
}

void sub_1400013A0(void* arg0, void* arg1) {
    uint64_t v0;
    uint32_t ld1;

    v0 = (uint64_t)arg0;
    *(uint64_t *)((void*)v0) = (uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x20B0ULL);
    ld1 = *(uint32_t *)((void*)((uint64_t)arg1 + 8));
    *(uint32_t *)((void*)(v0 + 8)) = ld1;
    return;
}

void sub_1400013B8() {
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
    uint64_t v0;
    void* v1;

    v0 = *(uint64_t *)((void*)((uint8_t*)(context)));
    __builtin_memcpy(&v1, (const void *)(uintptr_t)((void*)((uint8_t*)(context) + 0x8ULL)), 8);
    *(uint64_t *)((void*)((uint8_t*)(context) + 0x10ULL)) = __neverd_aarch64_raw_call(((uint64_t (*)(uint64_t))(v1)))(v0);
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

/* neverd.support: neverd_eh_msvc.c neverd_eh_msvc.h neverd_eh_msvc_aarch64.S (NeverD's C support library, resources/c-support: build neverd_eh_msvc.c, neverd_eh_msvc_aarch64.S and this C with clang for ARM64 Windows, and link with the Microsoft C++ runtime) */
