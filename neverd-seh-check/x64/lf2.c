#include <stdbool.h>
#include <stdint.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */


typedef struct Box Box;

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

static void sub_1400011D0(uint64_t arg0, uint64_t arg1);
uint64_t __rustc___rust_dealloc(uint64_t, uint64_t, uint64_t) __asm__("_RNvCsdBezzDwma51_7___rustc14___rust_dealloc"); /* __rustc::__rust_dealloc */
uint32_t neverd_eh_msvc_invoke(void*, void*, void*, uint64_t, uint64_t, void*, void*);
static void core_ptr_drop_in_place_eh_call_1(void* context);
static const struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134 core__ptr__drop_in_place_alloc__boxed__Box_dyn__core__any__Any_core__marker__Send__alloc__alloc__Global____eh_unwind[1];
static const struct neverd_aggregate_8864bc735aa4aa05c157b1a3b8ae3f35 core__ptr__drop_in_place_alloc__boxed__Box_dyn__core__any__Any_core__marker__Send__alloc__alloc__Global____eh;
/* core::ptr::drop_in_place<alloc::boxed::Box<dyn$<core::any::Any,core::marker::Send>,alloc::alloc::Global> >_eh_unwind */
static const struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134 core__ptr__drop_in_place_alloc__boxed__Box_dyn__core__any__Any_core__marker__Send__alloc__alloc__Global____eh_unwind[1] = {(struct neverd_aggregate_8fb67614ea7645b3f66ae459af4a4134){-1, 1, sub_1400011D0, 0}};
/* core::ptr::drop_in_place<alloc::boxed::Box<dyn$<core::any::Any,core::marker::Send>,alloc::alloc::Global> >_eh */
static const struct neverd_aggregate_8864bc735aa4aa05c157b1a3b8ae3f35 core__ptr__drop_in_place_alloc__boxed__Box_dyn__core__any__Any_core__marker__Send__alloc__alloc__Global____eh = (struct neverd_aggregate_8864bc735aa4aa05c157b1a3b8ae3f35){core__ptr__drop_in_place_alloc__boxed__Box_dyn__core__any__Any_core__marker__Send__alloc__alloc__Global____eh_unwind, 1, ((void*)0), 0, 0};
/* core::ptr::drop_in_place<alloc::boxed::Box<dyn$<core::any::Any,core::marker::Send>,alloc::alloc::Global> > */
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=__CxxFrameHandler3
 * code=[0x140001170, 0x1400011C5), unwind=0x14001CD14
 * cxx.format=fh3, states=1, try_blocks=0, ip_states=3
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x1400011D0
 * cxx.ip_state[0]: ip=0x140001170, state=-1
 * cxx.ip_state[1]: ip=0x14000119A, state=0
 * cxx.ip_state[2]: ip=0x1400011A0, state=-1
 */
void core_ptr_drop_in_place(Box* arg0) __asm__("core::ptr::drop_in_place<alloc::boxed::Box<dyn$<core::any::Any,core::marker::Send>,alloc::alloc::Global> >");
void core_ptr_drop_in_place(Box* arg0) {
    uint64_t ld2;
    uint64_t ld503;
    uint64_t ld584;
    uint64_t ld83_pre5;
    uint64_t ld836;
    uint64_t ld877;
    uint64_t ld780;
    uint64_t ld991;
    uint64_t neverd_eh_continuation8;
    _Alignas(8) uint8_t neverd_eh_call9[24];
    _Alignas(16) uint8_t frame0[232];

    ld2 = *(uint64_t *)arg0;
    *(uint64_t *)((char*)&frame0 + 56) = ld2;
    ld503 = *(uint64_t *)((void*)((uint64_t)arg0 + 8));
    *(uint64_t *)((char*)&frame0 + 64) = ld503;
    ld584 = *(uint64_t *)((void*)ld503);
    if (!(ld584)) {
        ld836 = ld503;
        goto L_bb_2;
    }
    *(uint64_t *)(uintptr_t)(&neverd_eh_call9) = ld2;
    { void* memory_value10 = (void*)ld584;
        __builtin_memcpy((void *)(uintptr_t)(((char*)&neverd_eh_call9 + 8)), &memory_value10, 8);
    }
    if (!(neverd_eh_msvc_invoke(core_ptr_drop_in_place_eh_call_1, &neverd_eh_call9, &core__ptr__drop_in_place_alloc__boxed__Box_dyn__core__any__Any_core__marker__Send__alloc__alloc__Global____eh, 0, -1, ((char*)&frame0 + 16), &neverd_eh_continuation8))) {
        ld83_pre5 = *(uint64_t *)((char*)&frame0 + 64);
        ld836 = ld83_pre5;
        goto L_bb_2;
    }
    __builtin_trap();
    __builtin_unreachable();
L_bb_2:
    ld877 = *(uint64_t *)((void*)(ld836 + 8));
    if (!(ld877)) {
        goto L_common_ret;
    }
    ld780 = *(uint64_t *)((char*)&frame0 + 56);
    ld991 = *(uint64_t *)((void*)(ld836 + 0x10));
    __rustc___rust_dealloc(ld780, 0, ld991);
L_common_ret:
    return;
}

/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=
 * code=[0x1400011D0, 0x140001203), unwind=0x14001CD28 */
static void sub_1400011D0(uint64_t arg0, uint64_t arg1) {
    uint64_t ld352;
    uint64_t ld403;
    uint64_t ld0;
    uint64_t ld531;

    ld352 = *(uint64_t *)((void*)(arg1 + 0x30));
    ld403 = *(uint64_t *)((void*)(ld352 + 8));
    if (!(ld403)) {
        goto L_bb_2;
    }
    ld0 = *(uint64_t *)((void*)(arg1 + 0x28));
    ld531 = *(uint64_t *)((void*)(ld352 + 0x10));
    __rustc___rust_dealloc(ld0, 0, ld531);
L_bb_2:
    return;
}

/* core::ptr::drop_in_place<alloc::boxed::Box<dyn$<core::any::Any,core::marker::Send>,alloc::alloc::Global> >_eh_call_1 */
static void core_ptr_drop_in_place_eh_call_1(void* context) {
    uint64_t v0;
    void* v1;

    v0 = *(uint64_t *)context;
    __builtin_memcpy(&v1, (const void *)(uintptr_t)((void*)((uint8_t*)(context) + 0x8ULL)), 8);
    *(uint64_t *)((void*)((uint8_t*)(context) + 0x10ULL)) = ((uint64_t (*)(uint64_t))(v1))(v0);
    return;
}

/* neverd.support: neverd_eh_msvc.c neverd_eh_msvc.h neverd_eh_msvc_x86_64.S (NeverD's C support library, resources/c-support: build neverd_eh_msvc.c, neverd_eh_msvc_x86_64.S and this C with clang for x64 Windows, and link with the Microsoft C++ runtime) */
