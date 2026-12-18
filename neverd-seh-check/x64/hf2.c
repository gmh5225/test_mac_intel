typedef struct Box Box;

#include <stdint.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */

static void sub_1400011D0(int64_t, int64_t);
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
#undef __NEVERD_WIN64_STR
#undef __NEVERD_WIN64_STR_INNER
#undef __NEVERD_WIN64_OPEN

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
static const neverd_eh_msvc_unwind core_ptr_drop_in_place_eh_unwind[] = {{-1, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_1400011D0, 0}};
static const neverd_eh_msvc_try core_ptr_drop_in_place_eh_tries[] = {};
static const neverd_eh_msvc_function core_ptr_drop_in_place_eh = {core_ptr_drop_in_place_eh_unwind, 1, 0, 0, 0};
struct core_ptr_drop_in_place_eh_call_1 {
    int64_t a0;
    int64_t target;
};
static void core_ptr_drop_in_place_eh_call_1(void *context)
{
    struct core_ptr_drop_in_place_eh_call_1 *call = context;
    (void)call;
    ((uint64_t (*)())(uintptr_t)(call->target))(call->a0);
}
/* neverd.entry: 0x140001170 */
/* core::ptr::drop_in_place<alloc::boxed::Box<dyn$<core::any::Any,core::marker::Send>,alloc::alloc::Global> > */
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=__CxxFrameHandler3
 * code=[0x140001170, 0x1400011C5), unwind=0x14001CD14
 * highir.structured_regions=1, fallback_regions=0
 * cxx.format=fh3, states=1, try_blocks=0, ip_states=3
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x1400011D0
 * cxx.ip_state[0]: ip=0x140001170, state=-1
 * cxx.ip_state[1]: ip=0x14000119A, state=0
 * cxx.ip_state[2]: ip=0x1400011A0, state=-1
 */
/* neverd.debug: return=void params=1 */
void core_ptr_drop_in_place(Box* arg0) __asm__("core::ptr::drop_in_place<alloc::boxed::Box<dyn$<core::any::Any,core::marker::Send>,alloc::alloc::Global> >");
void core_ptr_drop_in_place(Box* arg0) {
    _Alignas(16) struct frame_140001170 {
        uint8_t gap0[56];
        int64_t var_m20;
        uint64_t var_m18;
        uint64_t var_m10;
        uint8_t gap50[88];
    } stack_storage;
    int64_t t11_1;
    int64_t t11_2;
    int64_t t11_4;
    int64_t t11_5;
    uint64_t t11_6;
    int64_t t11_8;

    stack_storage.var_m10 = -2;
    t11_1 = *(int64_t *)arg0;
    stack_storage.var_m20 = t11_1;
    t11_2 = *(int64_t *)((uintptr_t)arg0 + 8);
    stack_storage.var_m18 = t11_2;
    if (*(int64_t *)t11_2) {
        t11_4 = stack_storage.var_m20;
        /* C++ try region [0x14000119A, 0x1400011A0): its calls pass their states to neverd_eh_msvc_invoke */
        {
            {
                struct core_ptr_drop_in_place_eh_call_1 neverd_eh_call = {.a0 = t11_4, .target = *(int64_t *)(*(int64_t *)((uintptr_t)arg0 + 8))};
                uintptr_t neverd_eh_continuation;
                if (neverd_eh_msvc_invoke(core_ptr_drop_in_place_eh_call_1, &neverd_eh_call, &core_ptr_drop_in_place_eh, 0, -1, (void *)((uint8_t *)&stack_storage + 16), &neverd_eh_continuation)) {
                    switch (neverd_eh_continuation) {
                    }
                    __builtin_trap(); /* a continuation the tables do not give */
                }
            }
        }
    }
    t11_5 = stack_storage.var_m20;
    t11_6 = stack_storage.var_m18;
    if (*(int64_t *)(t11_6 + 8)) {
        t11_8 = *(int64_t *)(t11_6 + 0x10);
        __rustc___rust_dealloc(t11_5, (uint64_t)0, t11_8);
        return;
    }
    return;
}

/* neverd.entry: 0x1400011D0 */
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=none
 * code=[0x1400011D0, 0x140001203), unwind=0x14001CD28
 * highir.structured_regions=0, fallback_regions=0
 */
static void sub_1400011D0(int64_t arg0, int64_t arg1) {
    uint64_t t4_4;
    int64_t t8_1;
    uint64_t v0;

    t4_4 = (uint64_t)arg1 + 0x40;
    t8_1 = *(int64_t *)(t4_4 - 0x18);
    v0 = *(uint64_t *)(t4_4 - 0x10);
    if (*(int64_t *)(v0 + 8)) {
        v0 = __rustc___rust_dealloc(t8_1, (uint64_t)0, *(int64_t *)((uintptr_t)(*(uint64_t *)(t4_4 - 0x10)) + 0x10));
    }
    return;
}
/* neverd.support: neverd_eh_msvc.c neverd_eh_msvc.h neverd_eh_msvc_x86_64.S (NeverD's C support library, resources/c-support: build neverd_eh_msvc.c, neverd_eh_msvc_x86_64.S and this C with clang for x64 Windows, and link with the Microsoft C++ runtime) */
