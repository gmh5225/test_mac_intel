#if defined(__GNUC__) && !defined(__clang__) && !__has_builtin(__builtin_rotateleft32)
#define __builtin_rotateleft32(V, A) __extension__ ({ \
    __auto_type __neverd_rotate_value = (__UINT32_TYPE__)(V); \
    unsigned int __neverd_rotate_amount = (A) & 31u; \
    (__UINT32_TYPE__)(__neverd_rotate_amount ? ((__neverd_rotate_value << __neverd_rotate_amount) | (__neverd_rotate_value >> (32 - __neverd_rotate_amount))) : __neverd_rotate_value); })
#endif

typedef struct Box Box;

#include <immintrin.h>
#include <stdint.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */

static _Noreturn void sub_1400017A0(int64_t, int64_t);
static uint64_t sub_1400017C0(int64_t, void*);
static _Noreturn void sub_1400017F0(int64_t, int64_t);
static uint64_t sub_140001810(int64_t, int64_t);
static void sub_140001840(int64_t, int64_t);
static void sub_140001860(int64_t, int64_t);
static void sub_140001890(int64_t, int64_t);
/* External Win64 integer calls with no recorded parameter types. */
#if defined(__cplusplus) || (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L)
#define __NEVERD_WIN64_OPEN(result, name) extern result name(...)
#elif defined(__clang__)
#define __NEVERD_WIN64_OPEN(result, name) extern result name(...) __attribute__((overloadable, enable_if(1, "")))
#elif defined(__GNUC__) && __GNUC__ >= 13
#define __NEVERD_WIN64_OPEN(result, name) __extension__ extern __typeof__(*(result (*)(...))0) name
#else
#define __NEVERD_WIN64_OPEN(result, name) extern result name()
#endif
#define __NEVERD_WIN64_STR_INNER(x) #x
#define __NEVERD_WIN64_STR(x) __NEVERD_WIN64_STR_INNER(x)
__NEVERD_WIN64_OPEN(uint64_t, __rustc___rust_dealloc) __asm__("_RNvCsdBezzDwma51_7___rustc14___rust_dealloc"); /* __rustc::__rust_dealloc */
extern void core_panicking_panic_cannot_unwind() __asm__("_ZN4core9panicking19panic_cannot_unwind17h813ca54278da8ed3E") __attribute__((noreturn)); /* core::panicking::panic_cannot_unwind */
extern void core_ptr_drop_in_place(Box* arg0) __asm__("core::ptr::drop_in_place<alloc::boxed::Box<dyn$<core::any::Any,core::marker::Send>,alloc::alloc::Global> >");
extern int32_t inner(int32_t fail);
extern void noisy_dropped(int32_t id);
extern unsigned __int128 __attribute__((swiftcall)) std_panicking_catch_unwind_cleanup(uint64_t) __asm__("_ZN3std9panicking12catch_unwind7cleanup17hfc25e8bcea25d952E"); /* std::panicking::catch_unwind::cleanup */
#undef __NEVERD_WIN64_STR
#undef __NEVERD_WIN64_STR_INNER
#undef __NEVERD_WIN64_OPEN

/* neverd.image: 0x140001000 (original loaded image storage) */
extern uint8_t unk_140001000[144040];
/* neverd.image-code: 0x140018398=sub_140001010 0x1400183A0=sub_140001010 0x1400183A8=sub_140001010 0x1400183C8=std::panicking::begin_panic::impl$1::fmt<i32> 0x1400183D0=std::panicking::begin_panic::impl$0::take_box<i32> 0x1400183D8=std::panicking::begin_panic::impl$0::get<i32> 0x1400183E0=sub_140001210 0x140018440=sub_140001090 0x140018448=sub_140001090 0x140018450=sub_140001090 0x140018490=core::any::impl$0::type_id<i32> */

#ifndef NEVERD_EH_MSVC_H
#define NEVERD_EH_MSVC_H
#include <stdint.h>
#define NEVERD_EH_MSVC_NONE 0
#define NEVERD_EH_MSVC_FUNCLET 1
#define NEVERD_EH_MSVC_DESTROY 2
#define NEVERD_EH_MSVC_DESTROY_POINTER 3
typedef struct neverd_eh_msvc_unwind {
    intptr_t to_state;
    intptr_t kind;
    void (*action)(void);
    intptr_t object;
} neverd_eh_msvc_unwind;
typedef struct neverd_eh_msvc_handler {
    intptr_t adjectives;
    const char *type;
    intptr_t object;
    uintptr_t (*block)(uintptr_t unused, uintptr_t frame);
    uintptr_t continuations[2];
    intptr_t continuation_count;
} neverd_eh_msvc_handler;
typedef struct neverd_eh_msvc_try {
    intptr_t low, high, catch_high;
    const neverd_eh_msvc_handler *handlers;
    intptr_t count;
} neverd_eh_msvc_try;
typedef struct neverd_eh_msvc_function {
    const neverd_eh_msvc_unwind *unwind;
    intptr_t states;
    const neverd_eh_msvc_try *tries;
    intptr_t try_count;
    intptr_t terminates;
} neverd_eh_msvc_function;
int neverd_eh_msvc_invoke(void (*thunk)(void *), void *context,
                          const neverd_eh_msvc_function *function,
                          intptr_t state, intptr_t floor, void *frame,
                          uintptr_t *continuation);
typedef struct neverd_eh_msvc_catchable {
    uint32_t properties;
    const char *type;
    int32_t offset, vbtable, vbentry;
    int32_t size;
    void (*copy)(void);
} neverd_eh_msvc_catchable;
typedef struct neverd_eh_msvc_throw {
    uint32_t attributes;
    void (*destroy)(void);
    const neverd_eh_msvc_catchable *types;
    intptr_t count;
    void *built;
} neverd_eh_msvc_throw;
void *neverd_eh_msvc_throw_info(neverd_eh_msvc_throw *info);
#endif
static const neverd_eh_msvc_unwind outer_eh_unwind[] = {{-1, NEVERD_EH_MSVC_NONE, 0, 0}, {-1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {-1, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001860, 0}, {6, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001890, 0}, {6, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001840, 0}};
static const neverd_eh_msvc_handler outer_eh_try_0[] = {{0x8, "rust_panic", 96, (uintptr_t (*)(uintptr_t, uintptr_t))sub_1400017C0, {0, 0}, 0}, {0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_140001810, {0, 0}, 0}};
static const neverd_eh_msvc_handler outer_eh_try_1[] = {{0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_1400017A0, {0, 0}, 0}};
static const neverd_eh_msvc_handler outer_eh_try_2[] = {{0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_1400017F0, {0, 0}, 0}};
static const neverd_eh_msvc_try outer_eh_tries[] = {{0, 0, 5, outer_eh_try_0, 2}, {2, 2, 3, outer_eh_try_1, 1}, {4, 4, 5, outer_eh_try_2, 1}};
static const neverd_eh_msvc_function outer_eh = {outer_eh_unwind, 9, outer_eh_tries, 3, 0};
struct outer_eh_call_1 {
    int32_t a0;
    int32_t a3;
};
static void outer_eh_call_1(void *context)
{
    struct outer_eh_call_1 *call = context;
    (void)call;
    inner(call->a0);
}
struct outer_eh_call_2 {
    char unused;
};
static void outer_eh_call_2(void *context)
{
    struct outer_eh_call_2 *call = context;
    (void)call;
    noisy_dropped(2);
}
struct outer_eh_call_3 {
    int64_t a0;
    int64_t a1;
    int64_t a2;
    int32_t a3;
    int64_t a4;
    int64_t a5;
    int64_t a6;
    int64_t a7;
    uint64_t a8;
    int64_t target;
};
static void outer_eh_call_3(void *context)
{
    struct outer_eh_call_3 *call = context;
    (void)call;
    ((uint64_t (*)())(uintptr_t)(call->target))(call->a0, call->a1, call->a2, call->a3, call->a4, call->a5, call->a6, call->a7, call->a8);
}
struct outer_eh_call_4 {
    int64_t a0;
    int64_t target;
};
static void outer_eh_call_4(void *context)
{
    struct outer_eh_call_4 *call = context;
    (void)call;
    ((uint64_t (*)())(uintptr_t)(call->target))(call->a0);
}
struct outer_eh_call_5 {
    char unused;
};
static void outer_eh_call_5(void *context)
{
    struct outer_eh_call_5 *call = context;
    (void)call;
    noisy_dropped(2);
}
struct outer_eh_call_6 {
    char unused;
};
static void outer_eh_call_6(void *context)
{
    struct outer_eh_call_6 *call = context;
    (void)call;
    noisy_dropped(2);
}
/* neverd.entry: 0x1400016F0 */
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=__CxxFrameHandler3
 * code=[0x1400016F0, 0x14000179E), unwind=0x14001D0A4
 * highir.structured_regions=2, fallback_regions=4
 * cxx.format=fh3, states=9, try_blocks=3, ip_states=13
 * cxx.unwind[0]: to_state=-1, kind=none
 * cxx.unwind[1]: to_state=-1, kind=none
 * cxx.unwind[2]: to_state=1, kind=none
 * cxx.unwind[3]: to_state=1, kind=none
 * cxx.unwind[4]: to_state=1, kind=none
 * cxx.unwind[5]: to_state=1, kind=none
 * cxx.unwind[6]: to_state=-1, kind=direct, action=0x140001860
 * cxx.unwind[7]: to_state=6, kind=direct, action=0x140001890
 * cxx.unwind[8]: to_state=6, kind=direct, action=0x140001840
 * cxx.try[0]: states=0..0, catch_high=5, handlers=2
 *   catch[0]: type=0x140021000, handler=0x1400017C0, adjectives=0x8, object_offset=96, parent_frame_offset=72
 *   catch[1]: type=0x0, handler=0x140001810, adjectives=0x40, object_offset=0, parent_frame_offset=72
 * cxx.try[1]: states=2..2, catch_high=3, handlers=1
 *   catch[0]: type=0x0, handler=0x1400017A0, adjectives=0x40, object_offset=0, parent_frame_offset=72
 * cxx.try[2]: states=4..4, catch_high=5, handlers=1
 *   catch[0]: type=0x0, handler=0x1400017F0, adjectives=0x40, object_offset=0, parent_frame_offset=72
 * cxx.ip_state[0]: ip=0x1400016F0, state=-1
 * cxx.ip_state[1]: ip=0x140001704, state=0
 * cxx.ip_state[2]: ip=0x140001731, state=8
 * cxx.ip_state[3]: ip=0x140001771, state=7
 * cxx.ip_state[4]: ip=0x140001777, state=-1
 * cxx.ip_state[5]: ip=0x1400017A0, state=3
 * cxx.ip_state[6]: ip=0x1400017C0, state=1
 * cxx.ip_state[7]: ip=0x1400017D4, state=2
 * cxx.ip_state[8]: ip=0x1400017E1, state=1
 * cxx.ip_state[9]: ip=0x1400017F0, state=5
 * cxx.ip_state[10]: ip=0x140001810, state=1
 * cxx.ip_state[11]: ip=0x140001820, state=4
 * cxx.ip_state[12]: ip=0x14000182F, state=1
 */
/* neverd.debug: return=int32_t params=1 */
int32_t outer(int32_t fail, int64_t arg1, int64_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_1400016F0 {
        uint8_t gap0[48];
        __int128 var_m58;
        int64_t var_m48;
        int64_t var_m40;
        uint64_t var_m38;
        int64_t var_m30;
        uint64_t var_m28;
        uint64_t var_m20;
        uint8_t gap70[40];
    } stack_storage;
    int64_t t10_10;
    uint64_t t10_11;
    int64_t t10_14;
    int64_t t10_4;
    uint64_t t10_5;
    int64_t t10_7;
    uint32_t t159;
    __int128 t30;
    __int128 t30_1;
    uint32_t v0;
    uint32_t v3;
    int64_t v4;
    int64_t v5;

    stack_storage.var_m20 = -2;
    {
        struct outer_eh_call_1 neverd_eh_call = {.a0 = fail, .a3 = arg3};
        uintptr_t neverd_eh_continuation;
        if (neverd_eh_msvc_invoke(outer_eh_call_1, &neverd_eh_call, &outer_eh, 0, -1, (void *)((uint8_t *)&stack_storage + 16), &neverd_eh_continuation)) {
            switch (neverd_eh_continuation) {
            case 0x140001720: goto L_140001720;
            }
            __builtin_trap(); /* a continuation the tables do not give */
        }
    }
    v0 = 7;
    {
        struct outer_eh_call_2 neverd_eh_call = {};
        uintptr_t neverd_eh_continuation;
        if (neverd_eh_msvc_invoke(outer_eh_call_2, &neverd_eh_call, &outer_eh, 0, -1, (void *)((uint8_t *)&stack_storage + 16), &neverd_eh_continuation)) {
            switch (neverd_eh_continuation) {
            case 0x140001720: goto L_140001720;
            }
            __builtin_trap(); /* a continuation the tables do not give */
        }
    }
    return v0;
L_140001720: /* catch continuation: the runtime resumes here */
    t10_4 = stack_storage.var_m30;
    stack_storage.var_m40 = t10_4;
    t10_5 = stack_storage.var_m28;
    stack_storage.var_m38 = t10_5;
    /* C++ try region [0x140001731, 0x140001777): its calls pass their states to neverd_eh_msvc_invoke */
    {
        /* C++ try region [0x140001731, 0x140001771): its calls pass their states to neverd_eh_msvc_invoke */
        {
            {
                struct outer_eh_call_3 neverd_eh_call = {.a0 = (uintptr_t)&stack_storage.var_m58, .a1 = t10_4, .a2 = arg2, .a3 = arg3, .a4 = *(int64_t *)&stack_storage.var_m58, .a5 = *(int64_t *)((uint8_t *)&stack_storage.var_m58 + 8), .a6 = stack_storage.var_m48, .a7 = t10_4, .a8 = t10_5, .target = *(int64_t *)(t10_5 + 0x18)};
                uintptr_t neverd_eh_continuation;
                if (neverd_eh_msvc_invoke(outer_eh_call_3, &neverd_eh_call, &outer_eh, 8, -1, (void *)((uint8_t *)&stack_storage + 16), &neverd_eh_continuation)) {
                    switch (neverd_eh_continuation) {
                    }
                    __builtin_trap(); /* a continuation the tables do not give */
                }
            }
            t30 = stack_storage.var_m58;
            __builtin_memcpy(&t30_1, (const void *)(uintptr_t)(&unk_140001000[0x17360]), sizeof(t30_1));
            if (((((((((((((((((int32_t)(uint8_t)((uint8_t)((uint8_t)((uint8_t)t30 == (uint8_t)t30_1 ? (int8_t)0xFF : (int8_t)0) >> 7)) | (uint32_t)((int32_t)(uint8_t)((uint8_t)((uint8_t)((uint8_t)(int8_t)((unsigned __int128)t30 >> 8) == (uint8_t)(int8_t)((unsigned __int128)t30_1 >> 8) ? (int8_t)0xFF : (int8_t)0) >> 7))) << 1) | (uint32_t)((int32_t)(uint8_t)((uint8_t)((uint8_t)((uint8_t)(int8_t)((unsigned __int128)t30 >> 16) == (uint8_t)(int8_t)((unsigned __int128)t30_1 >> 16) ? (int8_t)0xFF : (int8_t)0) >> 7))) << 2) | (uint32_t)((int32_t)(uint8_t)((uint8_t)((uint8_t)((uint8_t)(int8_t)((unsigned __int128)t30 >> 24) == (uint8_t)(int8_t)((unsigned __int128)t30_1 >> 24) ? (int8_t)0xFF : (int8_t)0) >> 7))) << 3) | (uint32_t)((int32_t)(uint8_t)((uint8_t)((uint8_t)((uint8_t)(int8_t)((unsigned __int128)t30 >> 32) == (uint8_t)(int8_t)((unsigned __int128)t30_1 >> 32) ? (int8_t)0xFF : (int8_t)0) >> 7))) << 4) | (uint32_t)((int32_t)(uint8_t)((uint8_t)((uint8_t)((uint8_t)(int8_t)((unsigned __int128)t30 >> 40) == (uint8_t)(int8_t)((unsigned __int128)t30_1 >> 40) ? (int8_t)0xFF : (int8_t)0) >> 7))) << 5) | (uint32_t)((int32_t)(uint8_t)((uint8_t)((uint8_t)((uint8_t)(int8_t)((unsigned __int128)t30 >> 48) == (uint8_t)(int8_t)((unsigned __int128)t30_1 >> 48) ? (int8_t)0xFF : (int8_t)0) >> 7))) << 6) | (uint32_t)((int32_t)(uint8_t)((uint8_t)((uint8_t)((uint8_t)(int8_t)((unsigned __int128)t30 >> 56) == (uint8_t)(int8_t)((unsigned __int128)t30_1 >> 56) ? (int8_t)0xFF : (int8_t)0) >> 7))) << 7) | (uint32_t)((int32_t)(uint8_t)((uint8_t)((uint8_t)((uint8_t)(int8_t)((unsigned __int128)t30 >> 64) == (uint8_t)(int8_t)((unsigned __int128)t30_1 >> 64) ? (int8_t)0xFF : (int8_t)0) >> 7))) << 8) | (uint32_t)((int32_t)(uint8_t)((uint8_t)((uint8_t)((uint8_t)(int8_t)((unsigned __int128)t30 >> 72) == (uint8_t)(int8_t)((unsigned __int128)t30_1 >> 72) ? (int8_t)0xFF : (int8_t)0) >> 7))) << 9) | (uint32_t)((int32_t)(uint8_t)((uint8_t)((uint8_t)((uint8_t)(int8_t)((unsigned __int128)t30 >> 80) == (uint8_t)(int8_t)((unsigned __int128)t30_1 >> 80) ? (int8_t)0xFF : (int8_t)0) >> 7))) << 10) | (uint32_t)((int32_t)(uint8_t)((uint8_t)((uint8_t)((uint8_t)(int8_t)((unsigned __int128)t30 >> 88) == (uint8_t)(int8_t)((unsigned __int128)t30_1 >> 88) ? (int8_t)0xFF : (int8_t)0) >> 7))) << 0xB) | (uint32_t)((int32_t)(uint8_t)((uint8_t)((uint8_t)((uint8_t)(int8_t)((unsigned __int128)t30 >> 96) == (uint8_t)(int8_t)((unsigned __int128)t30_1 >> 96) ? (int8_t)0xFF : (int8_t)0) >> 7))) << 0xC) | (uint32_t)((int32_t)(uint8_t)((uint8_t)((uint8_t)((uint8_t)(int8_t)((unsigned __int128)t30 >> 104) == (uint8_t)(int8_t)((unsigned __int128)t30_1 >> 104) ? (int8_t)0xFF : (int8_t)0) >> 7))) << 0xD) | (uint32_t)((int32_t)(uint8_t)((uint8_t)((uint8_t)((uint8_t)(int8_t)((unsigned __int128)t30 >> 112) == (uint8_t)(int8_t)((unsigned __int128)t30_1 >> 112) ? (int8_t)0xFF : (int8_t)0) >> 7))) << 0xE) | (uint32_t)((int32_t)(uint8_t)((uint8_t)((uint8_t)((uint8_t)(int8_t)((unsigned __int128)t30 >> 120) == (uint8_t)(int8_t)((unsigned __int128)t30_1 >> 120) ? (int8_t)0xFF : (int8_t)0) >> 7))) << 0xF) == 0xFFFF) {
                t10_7 = stack_storage.var_m30;
                t159 = *(uint32_t *)t10_7;
                v3 = 0 - t159;
                v4 = t10_7;
                v5 = 4;
                goto L_140001794;
            }
            if (*(int64_t *)((int64_t)stack_storage.var_m28) == 0) {
                goto L_140001776;
            }
            t10_10 = stack_storage.var_m30;
        }
        {
            struct outer_eh_call_4 neverd_eh_call = {.a0 = t10_10, .target = *(int64_t *)((int64_t)stack_storage.var_m28)};
            uintptr_t neverd_eh_continuation;
            if (neverd_eh_msvc_invoke(outer_eh_call_4, &neverd_eh_call, &outer_eh, 7, -1, (void *)((uint8_t *)&stack_storage + 16), &neverd_eh_continuation)) {
                switch (neverd_eh_continuation) {
                }
                __builtin_trap(); /* a continuation the tables do not give */
            }
        }
L_140001776:
        ;
        t10_11 = stack_storage.var_m28;
    }
    if (*(int64_t *)(t10_11 + 8) == 0) {
        v0 = 0xFFFFFC18;
        {
            struct outer_eh_call_5 neverd_eh_call = {};
            uintptr_t neverd_eh_continuation;
            if (neverd_eh_msvc_invoke(outer_eh_call_5, &neverd_eh_call, &outer_eh, 0, -1, (void *)((uint8_t *)&stack_storage + 16), &neverd_eh_continuation)) {
                switch (neverd_eh_continuation) {
                case 0x140001720: goto L_140001720;
                }
                __builtin_trap(); /* a continuation the tables do not give */
            }
        }
        return v0;
    }
    t10_14 = *(int64_t *)((uintptr_t)(stack_storage.var_m28) + 0x10);
    v3 = 0xFFFFFC18;
    v4 = stack_storage.var_m30;
    v5 = t10_14;
L_140001794:
    __rustc___rust_dealloc(v4, (uint64_t)0, v5);
    v0 = v3;
    {
        struct outer_eh_call_6 neverd_eh_call = {};
        uintptr_t neverd_eh_continuation;
        if (neverd_eh_msvc_invoke(outer_eh_call_6, &neverd_eh_call, &outer_eh, 0, -1, (void *)((uint8_t *)&stack_storage + 16), &neverd_eh_continuation)) {
            switch (neverd_eh_continuation) {
            case 0x140001720: goto L_140001720;
            }
            __builtin_trap(); /* a continuation the tables do not give */
        }
    }
    return v0;
}

#ifndef NEVERD_EH_MSVC_H
#define NEVERD_EH_MSVC_H
#include <stdint.h>
#define NEVERD_EH_MSVC_NONE 0
#define NEVERD_EH_MSVC_FUNCLET 1
#define NEVERD_EH_MSVC_DESTROY 2
#define NEVERD_EH_MSVC_DESTROY_POINTER 3
typedef struct neverd_eh_msvc_unwind {
    intptr_t to_state;
    intptr_t kind;
    void (*action)(void);
    intptr_t object;
} neverd_eh_msvc_unwind;
typedef struct neverd_eh_msvc_handler {
    intptr_t adjectives;
    const char *type;
    intptr_t object;
    uintptr_t (*block)(uintptr_t unused, uintptr_t frame);
    uintptr_t continuations[2];
    intptr_t continuation_count;
} neverd_eh_msvc_handler;
typedef struct neverd_eh_msvc_try {
    intptr_t low, high, catch_high;
    const neverd_eh_msvc_handler *handlers;
    intptr_t count;
} neverd_eh_msvc_try;
typedef struct neverd_eh_msvc_function {
    const neverd_eh_msvc_unwind *unwind;
    intptr_t states;
    const neverd_eh_msvc_try *tries;
    intptr_t try_count;
    intptr_t terminates;
} neverd_eh_msvc_function;
int neverd_eh_msvc_invoke(void (*thunk)(void *), void *context,
                          const neverd_eh_msvc_function *function,
                          intptr_t state, intptr_t floor, void *frame,
                          uintptr_t *continuation);
typedef struct neverd_eh_msvc_catchable {
    uint32_t properties;
    const char *type;
    int32_t offset, vbtable, vbentry;
    int32_t size;
    void (*copy)(void);
} neverd_eh_msvc_catchable;
typedef struct neverd_eh_msvc_throw {
    uint32_t attributes;
    void (*destroy)(void);
    const neverd_eh_msvc_catchable *types;
    intptr_t count;
    void *built;
} neverd_eh_msvc_throw;
void *neverd_eh_msvc_throw_info(neverd_eh_msvc_throw *info);
#endif
static const neverd_eh_msvc_unwind sub_1400017A0_eh_unwind[] = {{-1, NEVERD_EH_MSVC_NONE, 0, 0}, {-1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {-1, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001860, 0}, {6, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001890, 0}, {6, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001840, 0}};
static const neverd_eh_msvc_handler sub_1400017A0_eh_try_0[] = {{0x8, "rust_panic", 96, (uintptr_t (*)(uintptr_t, uintptr_t))sub_1400017C0, {0, 0}, 0}, {0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_140001810, {0, 0}, 0}};
static const neverd_eh_msvc_handler sub_1400017A0_eh_try_1[] = {{0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_1400017A0, {0, 0}, 0}};
static const neverd_eh_msvc_handler sub_1400017A0_eh_try_2[] = {{0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_1400017F0, {0, 0}, 0}};
static const neverd_eh_msvc_try sub_1400017A0_eh_tries[] = {{0, 0, 5, sub_1400017A0_eh_try_0, 2}, {2, 2, 3, sub_1400017A0_eh_try_1, 1}, {4, 4, 5, sub_1400017A0_eh_try_2, 1}};
static const neverd_eh_msvc_function sub_1400017A0_eh = {sub_1400017A0_eh_unwind, 9, sub_1400017A0_eh_tries, 3, 0};
struct sub_1400017A0_eh_call_1 {
    char unused;
};
static void sub_1400017A0_eh_call_1(void *context)
{
    struct sub_1400017A0_eh_call_1 *call = context;
    (void)call;
    core_panicking_panic_cannot_unwind();
}
/* neverd.entry: 0x1400017A0 */
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=__CxxFrameHandler3
 * code=[0x1400017A0, 0x1400017B5), unwind=0x14001D0B8
 * highir.structured_regions=0, fallback_regions=5
 * cxx.format=fh3, states=9, try_blocks=3, ip_states=13
 * cxx.unwind[0]: to_state=-1, kind=none
 * cxx.unwind[1]: to_state=-1, kind=none
 * cxx.unwind[2]: to_state=1, kind=none
 * cxx.unwind[3]: to_state=1, kind=none
 * cxx.unwind[4]: to_state=1, kind=none
 * cxx.unwind[5]: to_state=1, kind=none
 * cxx.unwind[6]: to_state=-1, kind=direct, action=0x140001860
 * cxx.unwind[7]: to_state=6, kind=direct, action=0x140001890
 * cxx.unwind[8]: to_state=6, kind=direct, action=0x140001840
 * cxx.try[0]: states=0..0, catch_high=5, handlers=2
 *   catch[0]: type=0x140021000, handler=0x1400017C0, adjectives=0x8, object_offset=96, parent_frame_offset=72
 *   catch[1]: type=0x0, handler=0x140001810, adjectives=0x40, object_offset=0, parent_frame_offset=72
 * cxx.try[1]: states=2..2, catch_high=3, handlers=1
 *   catch[0]: type=0x0, handler=0x1400017A0, adjectives=0x40, object_offset=0, parent_frame_offset=72
 * cxx.try[2]: states=4..4, catch_high=5, handlers=1
 *   catch[0]: type=0x0, handler=0x1400017F0, adjectives=0x40, object_offset=0, parent_frame_offset=72
 * cxx.ip_state[0]: ip=0x1400016F0, state=-1
 * cxx.ip_state[1]: ip=0x140001704, state=0
 * cxx.ip_state[2]: ip=0x140001731, state=8
 * cxx.ip_state[3]: ip=0x140001771, state=7
 * cxx.ip_state[4]: ip=0x140001777, state=-1
 * cxx.ip_state[5]: ip=0x1400017A0, state=3
 * cxx.ip_state[6]: ip=0x1400017C0, state=1
 * cxx.ip_state[7]: ip=0x1400017D4, state=2
 * cxx.ip_state[8]: ip=0x1400017E1, state=1
 * cxx.ip_state[9]: ip=0x1400017F0, state=5
 * cxx.ip_state[10]: ip=0x140001810, state=1
 * cxx.ip_state[11]: ip=0x140001820, state=4
 * cxx.ip_state[12]: ip=0x14000182F, state=1
 */
static _Noreturn void sub_1400017A0(int64_t arg0, int64_t arg1) {
    {
        struct sub_1400017A0_eh_call_1 neverd_eh_call = {};
        uintptr_t neverd_eh_continuation;
        if (neverd_eh_msvc_invoke(sub_1400017A0_eh_call_1, &neverd_eh_call, &sub_1400017A0_eh, 3, 3, (void *)(uintptr_t)arg1, &neverd_eh_continuation)) {
            switch (neverd_eh_continuation) {
            }
            __builtin_trap(); /* a continuation the tables do not give */
        }
    }
}

#ifndef NEVERD_EH_MSVC_H
#define NEVERD_EH_MSVC_H
#include <stdint.h>
#define NEVERD_EH_MSVC_NONE 0
#define NEVERD_EH_MSVC_FUNCLET 1
#define NEVERD_EH_MSVC_DESTROY 2
#define NEVERD_EH_MSVC_DESTROY_POINTER 3
typedef struct neverd_eh_msvc_unwind {
    intptr_t to_state;
    intptr_t kind;
    void (*action)(void);
    intptr_t object;
} neverd_eh_msvc_unwind;
typedef struct neverd_eh_msvc_handler {
    intptr_t adjectives;
    const char *type;
    intptr_t object;
    uintptr_t (*block)(uintptr_t unused, uintptr_t frame);
    uintptr_t continuations[2];
    intptr_t continuation_count;
} neverd_eh_msvc_handler;
typedef struct neverd_eh_msvc_try {
    intptr_t low, high, catch_high;
    const neverd_eh_msvc_handler *handlers;
    intptr_t count;
} neverd_eh_msvc_try;
typedef struct neverd_eh_msvc_function {
    const neverd_eh_msvc_unwind *unwind;
    intptr_t states;
    const neverd_eh_msvc_try *tries;
    intptr_t try_count;
    intptr_t terminates;
} neverd_eh_msvc_function;
int neverd_eh_msvc_invoke(void (*thunk)(void *), void *context,
                          const neverd_eh_msvc_function *function,
                          intptr_t state, intptr_t floor, void *frame,
                          uintptr_t *continuation);
typedef struct neverd_eh_msvc_catchable {
    uint32_t properties;
    const char *type;
    int32_t offset, vbtable, vbentry;
    int32_t size;
    void (*copy)(void);
} neverd_eh_msvc_catchable;
typedef struct neverd_eh_msvc_throw {
    uint32_t attributes;
    void (*destroy)(void);
    const neverd_eh_msvc_catchable *types;
    intptr_t count;
    void *built;
} neverd_eh_msvc_throw;
void *neverd_eh_msvc_throw_info(neverd_eh_msvc_throw *info);
#endif
static const neverd_eh_msvc_unwind sub_1400017C0_eh_unwind[] = {{-1, NEVERD_EH_MSVC_NONE, 0, 0}, {-1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {-1, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001860, 0}, {6, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001890, 0}, {6, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001840, 0}};
static const neverd_eh_msvc_handler sub_1400017C0_eh_try_0[] = {{0x8, "rust_panic", 96, (uintptr_t (*)(uintptr_t, uintptr_t))sub_1400017C0, {0, 0}, 0}, {0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_140001810, {0, 0}, 0}};
static const neverd_eh_msvc_handler sub_1400017C0_eh_try_1[] = {{0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_1400017A0, {0, 0}, 0}};
static const neverd_eh_msvc_handler sub_1400017C0_eh_try_2[] = {{0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_1400017F0, {0, 0}, 0}};
static const neverd_eh_msvc_try sub_1400017C0_eh_tries[] = {{0, 0, 5, sub_1400017C0_eh_try_0, 2}, {2, 2, 3, sub_1400017C0_eh_try_1, 1}, {4, 4, 5, sub_1400017C0_eh_try_2, 1}};
static const neverd_eh_msvc_function sub_1400017C0_eh = {sub_1400017C0_eh_unwind, 9, sub_1400017C0_eh_tries, 3, 0};
struct sub_1400017C0_eh_call_1 {
    int64_t a0;
    unsigned __int128 result;
};
static void sub_1400017C0_eh_call_1(void *context)
{
    struct sub_1400017C0_eh_call_1 *call = context;
    (void)call;
    call->result = ((unsigned __int128 (__attribute__((swiftcall)) *)(uint64_t))(void *)std_panicking_catch_unwind_cleanup)((uint64_t)(call->a0));
}
/* neverd.entry: 0x1400017C0 */
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=__CxxFrameHandler3
 * code=[0x1400017C0, 0x1400017EE), unwind=0x14001D0CC
 * highir.structured_regions=1, fallback_regions=4
 * cxx.format=fh3, states=9, try_blocks=3, ip_states=13
 * cxx.unwind[0]: to_state=-1, kind=none
 * cxx.unwind[1]: to_state=-1, kind=none
 * cxx.unwind[2]: to_state=1, kind=none
 * cxx.unwind[3]: to_state=1, kind=none
 * cxx.unwind[4]: to_state=1, kind=none
 * cxx.unwind[5]: to_state=1, kind=none
 * cxx.unwind[6]: to_state=-1, kind=direct, action=0x140001860
 * cxx.unwind[7]: to_state=6, kind=direct, action=0x140001890
 * cxx.unwind[8]: to_state=6, kind=direct, action=0x140001840
 * cxx.try[0]: states=0..0, catch_high=5, handlers=2
 *   catch[0]: type=0x140021000, handler=0x1400017C0, adjectives=0x8, object_offset=96, parent_frame_offset=72
 *   catch[1]: type=0x0, handler=0x140001810, adjectives=0x40, object_offset=0, parent_frame_offset=72
 * cxx.try[1]: states=2..2, catch_high=3, handlers=1
 *   catch[0]: type=0x0, handler=0x1400017A0, adjectives=0x40, object_offset=0, parent_frame_offset=72
 * cxx.try[2]: states=4..4, catch_high=5, handlers=1
 *   catch[0]: type=0x0, handler=0x1400017F0, adjectives=0x40, object_offset=0, parent_frame_offset=72
 * cxx.ip_state[0]: ip=0x1400016F0, state=-1
 * cxx.ip_state[1]: ip=0x140001704, state=0
 * cxx.ip_state[2]: ip=0x140001731, state=8
 * cxx.ip_state[3]: ip=0x140001771, state=7
 * cxx.ip_state[4]: ip=0x140001777, state=-1
 * cxx.ip_state[5]: ip=0x1400017A0, state=3
 * cxx.ip_state[6]: ip=0x1400017C0, state=1
 * cxx.ip_state[7]: ip=0x1400017D4, state=2
 * cxx.ip_state[8]: ip=0x1400017E1, state=1
 * cxx.ip_state[9]: ip=0x1400017F0, state=5
 * cxx.ip_state[10]: ip=0x140001810, state=1
 * cxx.ip_state[11]: ip=0x140001820, state=4
 * cxx.ip_state[12]: ip=0x14000182F, state=1
 */
static uint64_t sub_1400017C0(int64_t arg0, void* arg1) {
    int64_t t10_1;
    __int128 t25;
    uint64_t t5_4;

    t5_4 = (uintptr_t)arg1 + 0x60;
    t10_1 = *(int64_t *)(arg1 + 0x60);
    {
        struct sub_1400017C0_eh_call_1 neverd_eh_call = {.a0 = t10_1};
        uintptr_t neverd_eh_continuation;
        if (neverd_eh_msvc_invoke(sub_1400017C0_eh_call_1, &neverd_eh_call, &sub_1400017C0_eh, 2, 1, (void *)(uintptr_t)arg1, &neverd_eh_continuation)) {
            switch (neverd_eh_continuation) {
            }
            __builtin_trap(); /* a continuation the tables do not give */
        }
        t25 = neverd_eh_call.result;
    }
    /* C++ try region [0x1400017D4, 0x1400017E1): its calls pass their states to neverd_eh_msvc_invoke */
    {
        *(int64_t *)(t5_4 - 0x18) = (int64_t)t25;
        *(int64_t *)(t5_4 - 0x10) = (int64_t)((unsigned __int128)t25 >> 64);
    }
    return (uintptr_t)&unk_140001000[0x720];
}

#ifndef NEVERD_EH_MSVC_H
#define NEVERD_EH_MSVC_H
#include <stdint.h>
#define NEVERD_EH_MSVC_NONE 0
#define NEVERD_EH_MSVC_FUNCLET 1
#define NEVERD_EH_MSVC_DESTROY 2
#define NEVERD_EH_MSVC_DESTROY_POINTER 3
typedef struct neverd_eh_msvc_unwind {
    intptr_t to_state;
    intptr_t kind;
    void (*action)(void);
    intptr_t object;
} neverd_eh_msvc_unwind;
typedef struct neverd_eh_msvc_handler {
    intptr_t adjectives;
    const char *type;
    intptr_t object;
    uintptr_t (*block)(uintptr_t unused, uintptr_t frame);
    uintptr_t continuations[2];
    intptr_t continuation_count;
} neverd_eh_msvc_handler;
typedef struct neverd_eh_msvc_try {
    intptr_t low, high, catch_high;
    const neverd_eh_msvc_handler *handlers;
    intptr_t count;
} neverd_eh_msvc_try;
typedef struct neverd_eh_msvc_function {
    const neverd_eh_msvc_unwind *unwind;
    intptr_t states;
    const neverd_eh_msvc_try *tries;
    intptr_t try_count;
    intptr_t terminates;
} neverd_eh_msvc_function;
int neverd_eh_msvc_invoke(void (*thunk)(void *), void *context,
                          const neverd_eh_msvc_function *function,
                          intptr_t state, intptr_t floor, void *frame,
                          uintptr_t *continuation);
typedef struct neverd_eh_msvc_catchable {
    uint32_t properties;
    const char *type;
    int32_t offset, vbtable, vbentry;
    int32_t size;
    void (*copy)(void);
} neverd_eh_msvc_catchable;
typedef struct neverd_eh_msvc_throw {
    uint32_t attributes;
    void (*destroy)(void);
    const neverd_eh_msvc_catchable *types;
    intptr_t count;
    void *built;
} neverd_eh_msvc_throw;
void *neverd_eh_msvc_throw_info(neverd_eh_msvc_throw *info);
#endif
static const neverd_eh_msvc_unwind sub_1400017F0_eh_unwind[] = {{-1, NEVERD_EH_MSVC_NONE, 0, 0}, {-1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {-1, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001860, 0}, {6, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001890, 0}, {6, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001840, 0}};
static const neverd_eh_msvc_handler sub_1400017F0_eh_try_0[] = {{0x8, "rust_panic", 96, (uintptr_t (*)(uintptr_t, uintptr_t))sub_1400017C0, {0, 0}, 0}, {0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_140001810, {0, 0}, 0}};
static const neverd_eh_msvc_handler sub_1400017F0_eh_try_1[] = {{0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_1400017A0, {0, 0}, 0}};
static const neverd_eh_msvc_handler sub_1400017F0_eh_try_2[] = {{0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_1400017F0, {0, 0}, 0}};
static const neverd_eh_msvc_try sub_1400017F0_eh_tries[] = {{0, 0, 5, sub_1400017F0_eh_try_0, 2}, {2, 2, 3, sub_1400017F0_eh_try_1, 1}, {4, 4, 5, sub_1400017F0_eh_try_2, 1}};
static const neverd_eh_msvc_function sub_1400017F0_eh = {sub_1400017F0_eh_unwind, 9, sub_1400017F0_eh_tries, 3, 0};
struct sub_1400017F0_eh_call_1 {
    char unused;
};
static void sub_1400017F0_eh_call_1(void *context)
{
    struct sub_1400017F0_eh_call_1 *call = context;
    (void)call;
    core_panicking_panic_cannot_unwind();
}
/* neverd.entry: 0x1400017F0 */
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=__CxxFrameHandler3
 * code=[0x1400017F0, 0x140001805), unwind=0x14001D0E0
 * highir.structured_regions=0, fallback_regions=5
 * cxx.format=fh3, states=9, try_blocks=3, ip_states=13
 * cxx.unwind[0]: to_state=-1, kind=none
 * cxx.unwind[1]: to_state=-1, kind=none
 * cxx.unwind[2]: to_state=1, kind=none
 * cxx.unwind[3]: to_state=1, kind=none
 * cxx.unwind[4]: to_state=1, kind=none
 * cxx.unwind[5]: to_state=1, kind=none
 * cxx.unwind[6]: to_state=-1, kind=direct, action=0x140001860
 * cxx.unwind[7]: to_state=6, kind=direct, action=0x140001890
 * cxx.unwind[8]: to_state=6, kind=direct, action=0x140001840
 * cxx.try[0]: states=0..0, catch_high=5, handlers=2
 *   catch[0]: type=0x140021000, handler=0x1400017C0, adjectives=0x8, object_offset=96, parent_frame_offset=72
 *   catch[1]: type=0x0, handler=0x140001810, adjectives=0x40, object_offset=0, parent_frame_offset=72
 * cxx.try[1]: states=2..2, catch_high=3, handlers=1
 *   catch[0]: type=0x0, handler=0x1400017A0, adjectives=0x40, object_offset=0, parent_frame_offset=72
 * cxx.try[2]: states=4..4, catch_high=5, handlers=1
 *   catch[0]: type=0x0, handler=0x1400017F0, adjectives=0x40, object_offset=0, parent_frame_offset=72
 * cxx.ip_state[0]: ip=0x1400016F0, state=-1
 * cxx.ip_state[1]: ip=0x140001704, state=0
 * cxx.ip_state[2]: ip=0x140001731, state=8
 * cxx.ip_state[3]: ip=0x140001771, state=7
 * cxx.ip_state[4]: ip=0x140001777, state=-1
 * cxx.ip_state[5]: ip=0x1400017A0, state=3
 * cxx.ip_state[6]: ip=0x1400017C0, state=1
 * cxx.ip_state[7]: ip=0x1400017D4, state=2
 * cxx.ip_state[8]: ip=0x1400017E1, state=1
 * cxx.ip_state[9]: ip=0x1400017F0, state=5
 * cxx.ip_state[10]: ip=0x140001810, state=1
 * cxx.ip_state[11]: ip=0x140001820, state=4
 * cxx.ip_state[12]: ip=0x14000182F, state=1
 */
static _Noreturn void sub_1400017F0(int64_t arg0, int64_t arg1) {
    {
        struct sub_1400017F0_eh_call_1 neverd_eh_call = {};
        uintptr_t neverd_eh_continuation;
        if (neverd_eh_msvc_invoke(sub_1400017F0_eh_call_1, &neverd_eh_call, &sub_1400017F0_eh, 5, 5, (void *)(uintptr_t)arg1, &neverd_eh_continuation)) {
            switch (neverd_eh_continuation) {
            }
            __builtin_trap(); /* a continuation the tables do not give */
        }
    }
}

#ifndef NEVERD_EH_MSVC_H
#define NEVERD_EH_MSVC_H
#include <stdint.h>
#define NEVERD_EH_MSVC_NONE 0
#define NEVERD_EH_MSVC_FUNCLET 1
#define NEVERD_EH_MSVC_DESTROY 2
#define NEVERD_EH_MSVC_DESTROY_POINTER 3
typedef struct neverd_eh_msvc_unwind {
    intptr_t to_state;
    intptr_t kind;
    void (*action)(void);
    intptr_t object;
} neverd_eh_msvc_unwind;
typedef struct neverd_eh_msvc_handler {
    intptr_t adjectives;
    const char *type;
    intptr_t object;
    uintptr_t (*block)(uintptr_t unused, uintptr_t frame);
    uintptr_t continuations[2];
    intptr_t continuation_count;
} neverd_eh_msvc_handler;
typedef struct neverd_eh_msvc_try {
    intptr_t low, high, catch_high;
    const neverd_eh_msvc_handler *handlers;
    intptr_t count;
} neverd_eh_msvc_try;
typedef struct neverd_eh_msvc_function {
    const neverd_eh_msvc_unwind *unwind;
    intptr_t states;
    const neverd_eh_msvc_try *tries;
    intptr_t try_count;
    intptr_t terminates;
} neverd_eh_msvc_function;
int neverd_eh_msvc_invoke(void (*thunk)(void *), void *context,
                          const neverd_eh_msvc_function *function,
                          intptr_t state, intptr_t floor, void *frame,
                          uintptr_t *continuation);
typedef struct neverd_eh_msvc_catchable {
    uint32_t properties;
    const char *type;
    int32_t offset, vbtable, vbentry;
    int32_t size;
    void (*copy)(void);
} neverd_eh_msvc_catchable;
typedef struct neverd_eh_msvc_throw {
    uint32_t attributes;
    void (*destroy)(void);
    const neverd_eh_msvc_catchable *types;
    intptr_t count;
    void *built;
} neverd_eh_msvc_throw;
void *neverd_eh_msvc_throw_info(neverd_eh_msvc_throw *info);
#endif
static const neverd_eh_msvc_unwind sub_140001810_eh_unwind[] = {{-1, NEVERD_EH_MSVC_NONE, 0, 0}, {-1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {-1, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001860, 0}, {6, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001890, 0}, {6, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001840, 0}};
static const neverd_eh_msvc_handler sub_140001810_eh_try_0[] = {{0x8, "rust_panic", 96, (uintptr_t (*)(uintptr_t, uintptr_t))sub_1400017C0, {0, 0}, 0}, {0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_140001810, {0, 0}, 0}};
static const neverd_eh_msvc_handler sub_140001810_eh_try_1[] = {{0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_1400017A0, {0, 0}, 0}};
static const neverd_eh_msvc_handler sub_140001810_eh_try_2[] = {{0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_1400017F0, {0, 0}, 0}};
static const neverd_eh_msvc_try sub_140001810_eh_tries[] = {{0, 0, 5, sub_140001810_eh_try_0, 2}, {2, 2, 3, sub_140001810_eh_try_1, 1}, {4, 4, 5, sub_140001810_eh_try_2, 1}};
static const neverd_eh_msvc_function sub_140001810_eh = {sub_140001810_eh_unwind, 9, sub_140001810_eh_tries, 3, 0};
struct sub_140001810_eh_call_1 {
    unsigned __int128 result;
};
static void sub_140001810_eh_call_1(void *context)
{
    struct sub_140001810_eh_call_1 *call = context;
    (void)call;
    call->result = ((unsigned __int128 (__attribute__((swiftcall)) *)(uint64_t))(void *)std_panicking_catch_unwind_cleanup)((uint64_t)(0));
}
/* neverd.entry: 0x140001810 */
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=__CxxFrameHandler3
 * code=[0x140001810, 0x14000183C), unwind=0x14001D0F4
 * highir.structured_regions=1, fallback_regions=4
 * cxx.format=fh3, states=9, try_blocks=3, ip_states=13
 * cxx.unwind[0]: to_state=-1, kind=none
 * cxx.unwind[1]: to_state=-1, kind=none
 * cxx.unwind[2]: to_state=1, kind=none
 * cxx.unwind[3]: to_state=1, kind=none
 * cxx.unwind[4]: to_state=1, kind=none
 * cxx.unwind[5]: to_state=1, kind=none
 * cxx.unwind[6]: to_state=-1, kind=direct, action=0x140001860
 * cxx.unwind[7]: to_state=6, kind=direct, action=0x140001890
 * cxx.unwind[8]: to_state=6, kind=direct, action=0x140001840
 * cxx.try[0]: states=0..0, catch_high=5, handlers=2
 *   catch[0]: type=0x140021000, handler=0x1400017C0, adjectives=0x8, object_offset=96, parent_frame_offset=72
 *   catch[1]: type=0x0, handler=0x140001810, adjectives=0x40, object_offset=0, parent_frame_offset=72
 * cxx.try[1]: states=2..2, catch_high=3, handlers=1
 *   catch[0]: type=0x0, handler=0x1400017A0, adjectives=0x40, object_offset=0, parent_frame_offset=72
 * cxx.try[2]: states=4..4, catch_high=5, handlers=1
 *   catch[0]: type=0x0, handler=0x1400017F0, adjectives=0x40, object_offset=0, parent_frame_offset=72
 * cxx.ip_state[0]: ip=0x1400016F0, state=-1
 * cxx.ip_state[1]: ip=0x140001704, state=0
 * cxx.ip_state[2]: ip=0x140001731, state=8
 * cxx.ip_state[3]: ip=0x140001771, state=7
 * cxx.ip_state[4]: ip=0x140001777, state=-1
 * cxx.ip_state[5]: ip=0x1400017A0, state=3
 * cxx.ip_state[6]: ip=0x1400017C0, state=1
 * cxx.ip_state[7]: ip=0x1400017D4, state=2
 * cxx.ip_state[8]: ip=0x1400017E1, state=1
 * cxx.ip_state[9]: ip=0x1400017F0, state=5
 * cxx.ip_state[10]: ip=0x140001810, state=1
 * cxx.ip_state[11]: ip=0x140001820, state=4
 * cxx.ip_state[12]: ip=0x14000182F, state=1
 */
static uint64_t sub_140001810(int64_t arg0, int64_t arg1) {
    __int128 t26;
    uint64_t t5_4;

    t5_4 = (uint64_t)arg1 + 0x60;
    /* C++ try region [0x140001820, 0x14000182F): its calls pass their states to neverd_eh_msvc_invoke */
    {
        {
            struct sub_140001810_eh_call_1 neverd_eh_call = {};
            uintptr_t neverd_eh_continuation;
            if (neverd_eh_msvc_invoke(sub_140001810_eh_call_1, &neverd_eh_call, &sub_140001810_eh, 4, 1, (void *)(uintptr_t)arg1, &neverd_eh_continuation)) {
                switch (neverd_eh_continuation) {
                }
                __builtin_trap(); /* a continuation the tables do not give */
            }
            t26 = neverd_eh_call.result;
        }
        *(int64_t *)(t5_4 - 0x18) = (int64_t)t26;
        *(int64_t *)(t5_4 - 0x10) = (int64_t)((unsigned __int128)t26 >> 64);
    }
    return (uintptr_t)&unk_140001000[0x720];
}

/* neverd.entry: 0x140001840 */
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=none
 * code=[0x140001840, 0x140001860), unwind=0x14001D108
 * highir.structured_regions=0, fallback_regions=0
 */
static void sub_140001840(int64_t arg0, int64_t arg1) {
    core_ptr_drop_in_place((Box*)(uintptr_t)__builtin_bit_cast(int64_t, (uint64_t)arg1 + 0x38));
    return;
}

/* neverd.entry: 0x140001860 */
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=none
 * code=[0x140001860, 0x140001881), unwind=0x14001D114
 * highir.structured_regions=0, fallback_regions=0
 */
static void sub_140001860(int64_t arg0, int64_t arg1) {
    noisy_dropped(2);
    return;
}

/* neverd.entry: 0x140001890 */
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=none
 * code=[0x140001890, 0x1400018C5), unwind=0x14001D120
 * highir.structured_regions=0, fallback_regions=0
 */
static void sub_140001890(int64_t arg0, int64_t arg1) {
    int64_t t10_4;
    uint64_t t5_4;
    uint64_t v0;

    t5_4 = (uint64_t)arg1 + 0x60;
    v0 = *(uint64_t *)(t5_4 - 0x10);
    if (*(int64_t *)(v0 + 8)) {
        t10_4 = *(int64_t *)((uintptr_t)(*(uint64_t *)(t5_4 - 0x10)) + 0x10);
        v0 = __rustc___rust_dealloc(*(int64_t *)(t5_4 - 0x18), (uint64_t)0, t10_4);
    }
    return;
}
/* neverd.support: neverd_eh_msvc.c neverd_eh_msvc.h neverd_eh_msvc_x86_64.S (NeverD's C support library, resources/c-support: build neverd_eh_msvc.c, neverd_eh_msvc_x86_64.S and this C with clang for x64 Windows, and link with the Microsoft C++ runtime) */
