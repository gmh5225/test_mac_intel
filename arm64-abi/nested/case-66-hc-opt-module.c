#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
static union {uint64_t w[512];unsigned char b[4096];} g_140003000_bytes,g_140004000_bytes;
static unsigned char _nd_codeptr_140004000[4096],off_140003008[16],off_1400030B0[16];
int32_t sub_1400010A8(void);
void sub_140001114(int64_t, int64_t);
uint64_t sub_140001128(int64_t, int64_t);
void sub_14000116C(int64_t, int64_t);
uint64_t sub_140001180(int64_t, int64_t);
uint64_t sub_14000119C(int64_t, int64_t);
void sub_14000131C(void*, int32_t);
void sub_140001324(void*);
void sub_14000133C(void*);
void sub_140001358(void*, void*);
void sub_140001374(void*, void*);
void sub_14000138C(void);
void sub_140001390(void*);
extern int64_t _CxxThrowException(int64_t, int64_t) __attribute__((noreturn));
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
static const neverd_eh_msvc_catchable sub_1400010A8_eh_throw_140003B48_types[] = {{0x0, ".?AUProbeError@?A0xC08A1B2F@@", 0, -1, 0, 4, 0}};
static neverd_eh_msvc_throw sub_1400010A8_eh_throw_140003B48 = {0x0, 0, sub_1400010A8_eh_throw_140003B48_types, 1, 0};
static const neverd_eh_msvc_unwind sub_1400010A8_eh_unwind[] = {{-1, NEVERD_EH_MSVC_NONE, 0, 0}, {0, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_14000116C, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {2, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001114, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {4, NEVERD_EH_MSVC_NONE, 0, 0}, {4, NEVERD_EH_MSVC_NONE, 0, 0}, {-1, NEVERD_EH_MSVC_NONE, 0, 0}};
static const neverd_eh_msvc_handler sub_1400010A8_eh_try_0[] = {{0x8, ".?AUProbeError@?A0xC08A1B2F@@", -56, (uintptr_t (*)(uintptr_t, uintptr_t))sub_140001128, {0, 0}, 0}};
static const neverd_eh_msvc_handler sub_1400010A8_eh_try_1[] = {{0x8, ".?AUProbeBase@?A0xC08A1B2F@@", -80, (uintptr_t (*)(uintptr_t, uintptr_t))sub_14000119C, {0, 0}, 0}};
static const neverd_eh_msvc_handler sub_1400010A8_eh_try_2[] = {{0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_140001180, {0, 0}, 0}};
static const neverd_eh_msvc_try sub_1400010A8_eh_tries[] = {{2, 3, 6, sub_1400010A8_eh_try_0, 1}, {5, 5, 6, sub_1400010A8_eh_try_1, 1}, {0, 6, 7, sub_1400010A8_eh_try_2, 1}};
static const neverd_eh_msvc_function sub_1400010A8_eh = {sub_1400010A8_eh_unwind, 8, sub_1400010A8_eh_tries, 3};
struct sub_1400010A8_eh_call_1 {
    uint64_t a0;
};
static void sub_1400010A8_eh_call_1(void *context)
{
    struct sub_1400010A8_eh_call_1 *call = context;
    (void)call;
    _CxxThrowException(call->a0, (uintptr_t)neverd_eh_msvc_throw_info(&sub_1400010A8_eh_throw_140003B48));
}
/* neverd.entry: 0x1400010A8 */
/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=__CxxFrameHandler3
 * code=[0x1400010A8, 0x140001114), unwind=0x140003BC0
 * highir.structured_regions=4, fallback_regions=1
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
int32_t sub_1400010A8(void) {
    _Alignas(16) struct frame_1400010A8 {
        uint8_t gap0[108];
        uint32_t var_m54;
        uint8_t gap70[36];
        uint8_t var_m2C[4];
        uint8_t var_m28[4];
        uint8_t var_m24[20];
        uint64_t var_m10;
        uint8_t gapB8[8];
    } stack_storage;
    stack_storage.var_m10 = -2;
    *(uint32_t *)(uintptr_t)(&g_140004000_bytes.b[304]) = 0;
    sub_14000131C((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m24), 1);
    sub_14000131C((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m28), 10);
    sub_14000131C((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m2C), 0x1F);
    /* C++ try region [0x1400010E8, 0x1400010F4): its calls pass their states to neverd_eh_msvc_invoke */
    {
        /* C++ try region [0x1400010E8, 0x1400010F4): its calls pass their states to neverd_eh_msvc_invoke */
        {
            /* C++ try region [0x1400010E8, 0x1400010F4): its calls pass their states to neverd_eh_msvc_invoke */
            {
                /* C++ try region [0x1400010E8, 0x1400010F4): its calls pass their states to neverd_eh_msvc_invoke */
                {
                    {
                        struct sub_1400010A8_eh_call_1 neverd_eh_call = {.a0 = (uintptr_t)&stack_storage.var_m2C};
                        uintptr_t neverd_eh_continuation;
                        if (neverd_eh_msvc_invoke(sub_1400010A8_eh_call_1, &neverd_eh_call, &sub_1400010A8_eh, 3, -1, (void *)((uint8_t *)&stack_storage + 192), &neverd_eh_continuation)) {
                            switch (neverd_eh_continuation) {
                            case 0x1400010F8: goto L_1400010F8;
                            case 0x140001104: goto L_140001104;
                            }
                            __builtin_trap(); /* a continuation the tables do not give */
                        }
                    }
                }
            }
        }
    }
L_1400010F8:
    ;
    sub_140001324((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m24));
L_140001104: /* catch continuation: the runtime resumes here */
    ;
    return stack_storage.var_m54;
}

/* neverd.entry: 0x140001114 */
/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=none
 * code=[0x140001114, 0x140001128), unwind=0x140003BD4
 * highir.structured_regions=0, fallback_regions=0
 */
void sub_140001114(int64_t arg0, int64_t arg1) {
    _Alignas(16) struct frame_140001114 {
        uint64_t var_m10;
        uint8_t gap8[24];
    } stack_storage;
    uint64_t v3_0;

    v3_0 = (uint64_t)arg1 - 0x20;
    stack_storage.var_m10 = v3_0;
    sub_140001324((void*)(uintptr_t)(__builtin_bit_cast(int64_t, v3_0 - 8)));
    return;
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
static const neverd_eh_msvc_catchable sub_140001128_eh_throw_140003BB0_types[] = {{0x0, ".?AUProbeDerived@?A0xC08A1B2F@@", 0, -1, 0, 16, (void (*)(void))sub_140001358}, {0x0, ".?AUProbeBase@?A0xC08A1B2F@@", 0, -1, 0, 16, (void (*)(void))sub_140001374}};
static neverd_eh_msvc_throw sub_140001128_eh_throw_140003BB0 = {0x0, (void (*)(void))sub_14000138C, sub_140001128_eh_throw_140003BB0_types, 2, 0};
static const neverd_eh_msvc_unwind sub_140001128_eh_unwind[] = {{-1, NEVERD_EH_MSVC_NONE, 0, 0}, {0, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_14000116C, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {2, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001114, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {4, NEVERD_EH_MSVC_NONE, 0, 0}, {4, NEVERD_EH_MSVC_NONE, 0, 0}, {-1, NEVERD_EH_MSVC_NONE, 0, 0}};
static const neverd_eh_msvc_handler sub_140001128_eh_try_0[] = {{0x8, ".?AUProbeError@?A0xC08A1B2F@@", -56, (uintptr_t (*)(uintptr_t, uintptr_t))sub_140001128, {0, 0}, 0}};
static const neverd_eh_msvc_handler sub_140001128_eh_try_1[] = {{0x8, ".?AUProbeBase@?A0xC08A1B2F@@", -80, (uintptr_t (*)(uintptr_t, uintptr_t))sub_14000119C, {0, 0}, 0}};
static const neverd_eh_msvc_handler sub_140001128_eh_try_2[] = {{0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_140001180, {0, 0}, 0}};
static const neverd_eh_msvc_try sub_140001128_eh_tries[] = {{2, 3, 6, sub_140001128_eh_try_0, 1}, {5, 5, 6, sub_140001128_eh_try_1, 1}, {0, 6, 7, sub_140001128_eh_try_2, 1}};
static const neverd_eh_msvc_function sub_140001128_eh = {sub_140001128_eh_unwind, 8, sub_140001128_eh_tries, 3};
struct sub_140001128_eh_call_1 {
    int64_t a0;
};
static void sub_140001128_eh_call_1(void *context)
{
    struct sub_140001128_eh_call_1 *call = context;
    (void)call;
    sub_14000133C((void*)(uintptr_t)(call->a0));
}
struct sub_140001128_eh_call_2 {
    int64_t a0;
};
static void sub_140001128_eh_call_2(void *context)
{
    struct sub_140001128_eh_call_2 *call = context;
    (void)call;
    _CxxThrowException(call->a0, (uintptr_t)neverd_eh_msvc_throw_info(&sub_140001128_eh_throw_140003BB0));
}
/* neverd.entry: 0x140001128 */
/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=__CxxFrameHandler3
 * code=[0x140001128, 0x14000116C), unwind=0x140003BDC
 * highir.structured_regions=3, fallback_regions=1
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
uint64_t sub_140001128(int64_t arg0, int64_t arg1) {
    _Alignas(16) struct frame_140001128 {
        uint64_t var_m10;
        uint8_t gap8[24];
    } stack_storage;
    uint64_t v3_0;

    /* C++ try region [0x140001128, 0x14000116C): its calls pass their states to neverd_eh_msvc_invoke */
    {
        /* C++ try region [0x140001128, 0x14000116C): its calls pass their states to neverd_eh_msvc_invoke */
        {
            v3_0 = (uint64_t)arg1 - 0x20;
            stack_storage.var_m10 = v3_0;
            if (*(int32_t *)(*(int64_t *)(v3_0 - 0x18)) != 0x1F) {
                *(uint32_t *)(v3_0 - 0x34) = 0xFFFFFF38;
L_140001144: /* catch continuation: the runtime resumes here */
                ;
                return 0x1400010F8;
            }
            {
                struct sub_140001128_eh_call_1 neverd_eh_call = {.a0 = __builtin_bit_cast(int64_t, v3_0 - 0x28)};
                uintptr_t neverd_eh_continuation;
                if (neverd_eh_msvc_invoke(sub_140001128_eh_call_1, &neverd_eh_call, &sub_140001128_eh, 4, 4, (void *)(uintptr_t)arg1, &neverd_eh_continuation)) {
                    switch (neverd_eh_continuation) {
                    }
                    __builtin_trap(); /* a continuation the tables do not give */
                }
            }
            /* C++ try region [0x14000115C, 0x140001168): its calls pass their states to neverd_eh_msvc_invoke */
            {
                {
                    struct sub_140001128_eh_call_2 neverd_eh_call = {.a0 = __builtin_bit_cast(int64_t, v3_0 - 0x28)};
                    uintptr_t neverd_eh_continuation;
                    if (neverd_eh_msvc_invoke(sub_140001128_eh_call_2, &neverd_eh_call, &sub_140001128_eh, 5, 4, (void *)(uintptr_t)arg1, &neverd_eh_continuation)) {
                        switch (neverd_eh_continuation) {
                        case 0x140001144: goto L_140001144;
                        }
                        __builtin_trap(); /* a continuation the tables do not give */
                    }
                }
            }
        }
    }
}

/* neverd.entry: 0x14000116C */
/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=none
 * code=[0x14000116C, 0x140001180), unwind=0x140003BF0
 * highir.structured_regions=0, fallback_regions=0
 */
void sub_14000116C(int64_t arg0, int64_t arg1) {
    _Alignas(16) struct frame_14000116C {
        uint64_t var_m10;
        uint8_t gap8[24];
    } stack_storage;
    uint64_t v3_0;

    v3_0 = (uint64_t)arg1 - 0x20;
    stack_storage.var_m10 = v3_0;
    sub_140001324((void*)(uintptr_t)(__builtin_bit_cast(int64_t, v3_0 - 4)));
    return;
}

/* neverd.entry: 0x140001180 */
/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=__CxxFrameHandler3
 * code=[0x140001180, 0x14000119C), unwind=0x140003BF8
 * highir.structured_regions=0, fallback_regions=4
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
uint64_t sub_140001180(int64_t arg0, int64_t arg1) {
    _Alignas(16) struct frame_140001180 {
        uint64_t var_m10;
        uint8_t gap8[24];
    } stack_storage;
    uint64_t v3_0;

    v3_0 = (uint64_t)arg1 - 0x20;
    stack_storage.var_m10 = v3_0;
    *(uint32_t *)(v3_0 - 0x34) = 0xFFFFFED4;
    return 0x140001104;
}

/* neverd.entry: 0x14000119C */
/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=__CxxFrameHandler3
 * code=[0x14000119C, 0x1400011C8), unwind=0x140003C08
 * highir.structured_regions=2, fallback_regions=2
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
uint64_t sub_14000119C(int64_t arg0, int64_t arg1) {
    _Alignas(16) struct frame_14000119C {
        uint64_t var_m10;
        uint8_t gap8[24];
    } stack_storage;
    uint32_t t12_1;
    uint32_t t12_2;
    uint64_t v3_0;

    /* C++ try region [0x14000119C, 0x1400011C8): its calls pass their states to neverd_eh_msvc_invoke */
    {
        /* C++ try region [0x14000119C, 0x1400011C8): its calls pass their states to neverd_eh_msvc_invoke */
        {
            v3_0 = (uint64_t)arg1 - 0x20;
            stack_storage.var_m10 = v3_0;
            t12_1 = *(uint32_t *)((uintptr_t)(*(uint64_t *)(v3_0 - 0x30)) + 8);
            t12_2 = *(uint32_t *)(*(int64_t *)(v3_0 - 0x18));
            *(int32_t *)(v3_0 - 0x34) = t12_2 + t12_1;
            return 0x140001144;
        }
    }
}
void sub_140001358(void* arg0, void* arg1) {
    sub_140001374((void*)(uintptr_t)(arg0), (void*)(uintptr_t)(arg1));
    *(uint64_t *)arg0 = (uintptr_t)&g_140003000_bytes.b[8];
    return;
}
void sub_140001374(void* arg0, void* arg1) {
    *(uint64_t *)arg0 = (uintptr_t)&g_140003000_bytes.b[176];
    *(int32_t *)(arg0 + 8) = *(int32_t *)(arg1 + 8);
    return;
}
void sub_14000138C(void) {
    return;
}
