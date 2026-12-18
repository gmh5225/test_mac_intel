#include <stdbool.h>
#include <stdint.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */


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

#ifndef NEVERD_C_AGGREGATE_8864bc735aa4aa05c157b1a3b8ae3f35
#define NEVERD_C_AGGREGATE_8864bc735aa4aa05c157b1a3b8ae3f35
struct neverd_aggregate_8864bc735aa4aa05c157b1a3b8ae3f35 {
    void* field_0;
    uint64_t field_1;
    void* field_2;
    uint64_t field_3;
    uint64_t field_4;
};
#endif
_Static_assert(sizeof(struct neverd_aggregate_8864bc735aa4aa05c157b1a3b8ae3f35) == 40, "LLVM aggregate size");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_8864bc735aa4aa05c157b1a3b8ae3f35, field_0) == 0, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_8864bc735aa4aa05c157b1a3b8ae3f35, field_1) == 8, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_8864bc735aa4aa05c157b1a3b8ae3f35, field_2) == 16, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_8864bc735aa4aa05c157b1a3b8ae3f35, field_3) == 24, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_8864bc735aa4aa05c157b1a3b8ae3f35, field_4) == 32, "LLVM aggregate field offset");

static void sub_140001670(uint64_t arg0, uint64_t arg1);
uint64_t rust_raise(uint32_t);
uint64_t noisy_dropped(uint32_t);
uint32_t neverd_eh_msvc_invoke(void*, void*, void*, uint64_t, uint64_t, void*, void*);
static void inner_eh_call_1(void* context);
static const struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134 inner_eh_unwind[1];
static const struct neverd_aggregate_8864bc735aa4aa05c157b1a3b8ae3f35 inner_eh;
static const struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134 inner_eh_unwind[1] = {(struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){-1, 1, sub_140001670, 0}};
static const struct neverd_aggregate_8864bc735aa4aa05c157b1a3b8ae3f35 inner_eh = (struct neverd_aggregate_8864bc735aa4aa05c157b1a3b8ae3f35){inner_eh_unwind, 1, ((void*)0), 0, 0};
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=__CxxFrameHandler3
 * code=[0x140001640, 0x14000166C), unwind=0x14001CF9C
 * cxx.format=fh3, states=1, try_blocks=0, ip_states=3
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x140001670
 * cxx.ip_state[0]: ip=0x140001640, state=-1
 * cxx.ip_state[1]: ip=0x140001653, state=0
 * cxx.ip_state[2]: ip=0x140001658, state=-1
 */
uint64_t inner(uint32_t fail, uint64_t arg1, uint64_t arg2, uint32_t arg3) {
    uint64_t call160;
    uint64_t neverd_eh_continuation1;
    _Alignas(8) uint8_t neverd_eh_call2[24];
    _Alignas(16) uint8_t frame0[152];

    *(uint32_t *)(uintptr_t)(&neverd_eh_call2) = fail;
    *(uint32_t *)((char*)&neverd_eh_call2 + 4) = arg3;
    { void* memory_value3 = rust_raise;
        __builtin_memcpy((void *)(uintptr_t)(((char*)&neverd_eh_call2 + 8)), &memory_value3, 8);
    }
    if (!(neverd_eh_msvc_invoke(inner_eh_call_1, &neverd_eh_call2, &inner_eh, 0, -1, ((char*)&frame0 + 16), &neverd_eh_continuation1))) {
        call160 = noisy_dropped(1);
        return 7;
    }
    __builtin_trap();
    __builtin_unreachable();
}

/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=
 * code=[0x140001670, 0x14000168F), unwind=0x14001CFB0 */
static void sub_140001670(uint64_t arg0, uint64_t arg1) {
    noisy_dropped(1);
    return;
}

static void inner_eh_call_1(void* context) {
    uint32_t v0;
    uint32_t v1;
    void* v2;

    v0 = *(uint32_t *)context;
    v1 = *(uint32_t *)((void*)((uint8_t*)(context) + 0x4ULL));
    __builtin_memcpy(&v2, (const void *)(uintptr_t)((void*)((uint8_t*)(context) + 0x8ULL)), 8);
    *(uint64_t *)((void*)((uint8_t*)(context) + 0x10ULL)) = ((uint64_t (*)(uint32_t, uint64_t, uint64_t, uint32_t))(v2))(v0, 0, 0, v1);
    return;
}

/* neverd.support: neverd_eh_msvc.c neverd_eh_msvc.h neverd_eh_msvc_x86_64.S (NeverD's C support library, resources/c-support: build neverd_eh_msvc.c, neverd_eh_msvc_x86_64.S and this C with clang for x64 Windows, and link with the Microsoft C++ runtime) */
