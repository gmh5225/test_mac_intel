#include <stdint.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */

static void sub_140001670(int64_t, int64_t);
extern void noisy_dropped(int32_t id);
extern int32_t rust_raise(int32_t value);

/* neverd.image: 0x140001000 (original loaded image storage) */
extern uint8_t unk_140001000[144040];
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
static const neverd_eh_msvc_unwind inner_eh_unwind[] = {{-1, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001670, 0}};
static const neverd_eh_msvc_try inner_eh_tries[] = {};
static const neverd_eh_msvc_function inner_eh = {inner_eh_unwind, 1, 0, 0, 0};
struct inner_eh_call_1 {
    int32_t a0;
    int32_t a3;
};
static void inner_eh_call_1(void *context)
{
    struct inner_eh_call_1 *call = context;
    (void)call;
    rust_raise(call->a0);
}
/* neverd.entry: 0x140001640 */
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=__CxxFrameHandler3
 * code=[0x140001640, 0x14000166C), unwind=0x14001CF9C
 * highir.structured_regions=0, fallback_regions=1
 * cxx.format=fh3, states=1, try_blocks=0, ip_states=3
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x140001670
 * cxx.ip_state[0]: ip=0x140001640, state=-1
 * cxx.ip_state[1]: ip=0x140001653, state=0
 * cxx.ip_state[2]: ip=0x140001658, state=-1
 */
/* neverd.debug: return=int32_t params=1 */
int32_t inner(int32_t fail, int64_t arg1, int64_t arg2, int32_t arg3) {
    _Alignas(16) struct frame_140001640 {
        uint8_t gap0[56];
        uint64_t var_m10;
        uint8_t gap40[24];
    } stack_storage;
    /* C++ try region [0x140001640, 0x14000166C): its calls pass their states to neverd_eh_msvc_invoke */
    {
        stack_storage.var_m10 = -2;
        {
            struct inner_eh_call_1 neverd_eh_call = {.a0 = fail, .a3 = arg3};
            uintptr_t neverd_eh_continuation;
            if (neverd_eh_msvc_invoke(inner_eh_call_1, &neverd_eh_call, &inner_eh, 0, -1, (void *)((uint8_t *)&stack_storage + 16), &neverd_eh_continuation)) {
                switch (neverd_eh_continuation) {
                }
                __builtin_trap(); /* a continuation the tables do not give */
            }
        }
        noisy_dropped(1);
        return 7;
    }
}

/* neverd.entry: 0x140001670 */
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=none
 * code=[0x140001670, 0x14000168F), unwind=0x14001CFB0
 * highir.structured_regions=0, fallback_regions=0
 */
static void sub_140001670(int64_t arg0, int64_t arg1) {
    noisy_dropped(1);
    return;
}
/* neverd.support: neverd_eh_msvc.c neverd_eh_msvc.h neverd_eh_msvc_x86_64.S (NeverD's C support library, resources/c-support: build neverd_eh_msvc.c, neverd_eh_msvc_x86_64.S and this C with clang for x64 Windows, and link with the Microsoft C++ runtime) */
