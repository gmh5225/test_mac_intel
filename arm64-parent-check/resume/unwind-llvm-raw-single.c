// Generated parent and handler bodies from the MIT NeverSight/testbins samples.
// The handler's request to the imported CRT is observed at the call site.
// The parent executes its generated RtlCaptureContext/RtlRestoreContext path.
#include <stdint.h>
#ifdef LOCAL
void RaiseException(unsigned,unsigned,unsigned,void*);
int printf(const char*,...);
int fflush(void*);
#else
#include <windows.h>
#include <stdio.h>
#endif
static volatile uint32_t *counter;
static volatile unsigned fault_enabled,observed;
static volatile uint64_t saved_target;
extern uint64_t observe(uint64_t frame,uint64_t target) {
    ++observed;saved_target=target;
    return 0;
}
#define _local_unwind(a,b) observe(a,b)
__declspec(noinline) void inject(void) {
    if(fault_enabled) RaiseException(0xe0471210,0,0,0);
}

#define sub_1400042C8 sub_1400042C8_99
#define sub_14000AA4C sub_14000AA4C_99
#define sub_14000AA88 sub_14000AA88_99
#define sub_1400042C8_fault sub_1400042C8_fault_99
uint64_t sub_1400042C8(uint64_t arg0);
void sub_14000AA4C_body_99(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld442;
    uint64_t ld543;
    uint64_t X8_2_v4;
    uint64_t ld635;
    uint64_t call6;
    uint64_t ld727;
    uint64_t ld778;
    uint64_t X8_29;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld442 = *(uint32_t *)((void*)ld1);
    X8_29 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld442))) + 1)));
    ld543 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    X8_2_v4 = X8_29;
    *(uint32_t *)((void*)ld543) = (uint32_t)(X8_2_v4);
    ld635 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x18));
    call6 = _local_unwind(ld635, (uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(sub_1400042C8) + 0x68ULL));
    ld727 = *(uint64_t *)(uintptr_t)(&frame0);
    ld778 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_14000AA4C(uint64_t a, void* p) {sub_14000AA4C_body_99(a,p);return UINT64_C(0xa5567f0033221100);}
void sub_14000AA88_body_99(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld352;
    uint64_t ld453;
    uint64_t X8_2_v4;
    uint64_t ld535;
    uint64_t ld586;
    uint64_t X8_27;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld352 = *(uint32_t *)((void*)ld1);
    X8_27 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld352))) + 1)));
    ld453 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    X8_2_v4 = X8_27;
    *(uint32_t *)((void*)ld453) = (uint32_t)(X8_2_v4);
    ld535 = *(uint64_t *)(uintptr_t)(&frame0);
    ld586 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_14000AA88(uint64_t a, void* p) {sub_14000AA88_body_99(a,p);return UINT64_C(0xa5567f0033221100);}
__declspec(noinline) uint64_t sub_1400042C8(uint64_t arg0) {
    void* v0;
    uint64_t ld1;
    uint32_t ld502;
    uint64_t ld573;
    uint64_t ld644;
    uint32_t ld665;
    uint64_t ld756;
    uint64_t call7;
    uint64_t v8;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint64_t *)((char*)&frame0 + 16) = arg0;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            ld1 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            ld502 = *((uint32_t volatile*)((void*)ld1));
            ld573 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            *(uint32_t*)(void*)ld573 = (ld502 + 1);
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_14000AA4C(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        ld644 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        ld665 = *((uint32_t volatile*)((void*)ld644));
        ld756 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        *(uint32_t*)(void*)ld756 = (ld665 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v8 = sub_14000AA88(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call7 = sub_14000AA88(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}
__declspec(noinline) uint64_t sub_1400042C8_fault(uint64_t arg0) {
    void* v0;
    uint64_t ld1;
    uint32_t ld502;
    uint64_t ld573;
    uint64_t ld644;
    uint32_t ld665;
    uint64_t ld756;
    uint64_t call7;
    uint64_t v8;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint64_t *)((char*)&frame0 + 16) = arg0;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            inject();
            ld1 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            ld502 = *((uint32_t volatile*)((void*)ld1));
            ld573 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            *(uint32_t*)(void*)ld573 = (ld502 + 1);
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_14000AA4C(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        ld644 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        ld665 = *((uint32_t volatile*)((void*)ld644));
        ld756 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        *(uint32_t*)(void*)ld756 = (ld665 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v8 = sub_14000AA88(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call7 = sub_14000AA88(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}

static int run_99(void) {
    uint32_t storage[3]={0x78787878,0,0x87878787};
    counter=&storage[1];
    for(unsigned i=0;i<16;++i) {
        fault_enabled=i&1; observed=0; saved_target=0;
        unsigned input=0x92820147u*i;
        *counter=input;
        volatile uint64_t value=99; volatile unsigned caught=0;
        __try {if(fault_enabled)value=sub_1400042C8_fault((uint64_t)(uintptr_t)counter);else value=sub_1400042C8((uint64_t)(uintptr_t)counter);}
        __except(1) {caught=1;}
        if(caught||value||storage[0]!=0x78787878||storage[2]!=0x87878787||
           *counter!=input+(fault_enabled?2u:3u)||observed!=fault_enabled||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_1400042C8+104)) {
            printf("sample 99 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_1400042C8
#undef sub_14000AA4C
#undef sub_14000AA88
#undef sub_1400042C8_fault
#define sub_1400015E0 sub_1400015E0_105
#define sub_140005324 sub_140005324_105
#define sub_140005358 sub_140005358_105
#define sub_1400015E0_fault sub_1400015E0_fault_105
uint64_t sub_1400015E0(void* arg0);
void sub_140005324_body_105(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint64_t ld402;
    uint32_t ld443;
    uint64_t X8_1_v4;
    uint64_t call5;
    uint64_t ld606;
    uint64_t ld657;
    uint64_t X8_18;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld402 = *(uint64_t *)((void*)(((uint64_t)arg1 + 0x10) + 8));
    ld443 = *(uint32_t *)((void*)ld1);
    X8_18 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld443))) + 1)));
    X8_1_v4 = X8_18;
    *(uint32_t *)((void*)ld1) = (uint32_t)(X8_1_v4);
    call5 = _local_unwind(ld402, (uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(sub_1400015E0) + 0x34ULL));
    ld606 = *(uint64_t *)(uintptr_t)(&frame0);
    ld657 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_140005324(uint64_t a, void* p) {sub_140005324_body_105(a,p);return UINT64_C(0xa5567f0033221100);}
void sub_140005358_body_105(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld312;
    uint64_t X8_1_v3;
    uint64_t ld434;
    uint64_t ld485;
    uint64_t X8_16;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld312 = *(uint32_t *)((void*)ld1);
    X8_16 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld312))) + 1)));
    X8_1_v3 = X8_16;
    *(uint32_t *)((void*)ld1) = (uint32_t)(X8_1_v3);
    ld434 = *(uint64_t *)(uintptr_t)(&frame0);
    ld485 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_140005358(uint64_t a, void* p) {sub_140005358_body_105(a,p);return UINT64_C(0xa5567f0033221100);}
__declspec(noinline) uint64_t sub_1400015E0(void* arg0) {
    void* v0;
    uint64_t v1;
    uint32_t ld2;
    uint32_t add353;
    uint64_t call4;
    uint64_t v5;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    v1 = (uint64_t)arg0;
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 16) = v1;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            ld2 = *((uint32_t volatile*)((void*)v1));
            add353 = ld2 + 1;
            *(uint32_t*)(void*)v1 = add353;
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_140005324(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        *(uint32_t*)(void*)v1 = (add353 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v5 = sub_140005358(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call4 = sub_140005358(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}
__declspec(noinline) uint64_t sub_1400015E0_fault(void* arg0) {
    void* v0;
    uint64_t v1;
    uint32_t ld2;
    uint32_t add353;
    uint64_t call4;
    uint64_t v5;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    v1 = (uint64_t)arg0;
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 16) = v1;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            inject();
            ld2 = *((uint32_t volatile*)((void*)v1));
            add353 = ld2 + 1;
            *(uint32_t*)(void*)v1 = add353;
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_140005324(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        *(uint32_t*)(void*)v1 = (add353 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v5 = sub_140005358(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call4 = sub_140005358(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}

static int run_105(void) {
    uint32_t storage[3]={0x78787878,0,0x87878787};
    counter=&storage[1];
    for(unsigned i=0;i<16;++i) {
        fault_enabled=i&1; observed=0; saved_target=0;
        unsigned input=0x92820147u*i;
        *counter=input;
        volatile uint64_t value=99; volatile unsigned caught=0;
        __try {if(fault_enabled)value=sub_1400015E0_fault((void*)counter);else value=sub_1400015E0((void*)counter);}
        __except(1) {caught=1;}
        if(caught||value||storage[0]!=0x78787878||storage[2]!=0x87878787||
           *counter!=input+(fault_enabled?2u:3u)||observed!=fault_enabled||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_1400015E0+52)) {
            printf("sample 105 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_1400015E0
#undef sub_140005324
#undef sub_140005358
#undef sub_1400015E0_fault
#define sub_1400041F8 sub_1400041F8_111
#define sub_14000A6D4 sub_14000A6D4_111
#define sub_14000A710 sub_14000A710_111
#define sub_1400041F8_fault sub_1400041F8_fault_111
uint64_t sub_1400041F8(uint64_t arg0);
void sub_14000A6D4_body_111(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld442;
    uint64_t ld543;
    uint64_t X8_2_v4;
    uint64_t ld635;
    uint64_t call6;
    uint64_t ld727;
    uint64_t ld778;
    uint64_t X8_29;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld442 = *(uint32_t *)((void*)ld1);
    X8_29 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld442))) + 1)));
    ld543 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    X8_2_v4 = X8_29;
    *(uint32_t *)((void*)ld543) = (uint32_t)(X8_2_v4);
    ld635 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x18));
    call6 = _local_unwind(ld635, (uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(sub_1400041F8) + 0x68ULL));
    ld727 = *(uint64_t *)(uintptr_t)(&frame0);
    ld778 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_14000A6D4(uint64_t a, void* p) {sub_14000A6D4_body_111(a,p);return UINT64_C(0xa5567f0033221100);}
void sub_14000A710_body_111(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld352;
    uint64_t ld453;
    uint64_t X8_2_v4;
    uint64_t ld535;
    uint64_t ld586;
    uint64_t X8_27;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld352 = *(uint32_t *)((void*)ld1);
    X8_27 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld352))) + 1)));
    ld453 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    X8_2_v4 = X8_27;
    *(uint32_t *)((void*)ld453) = (uint32_t)(X8_2_v4);
    ld535 = *(uint64_t *)(uintptr_t)(&frame0);
    ld586 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_14000A710(uint64_t a, void* p) {sub_14000A710_body_111(a,p);return UINT64_C(0xa5567f0033221100);}
__declspec(noinline) uint64_t sub_1400041F8(uint64_t arg0) {
    void* v0;
    uint64_t ld1;
    uint32_t ld502;
    uint64_t ld573;
    uint64_t ld644;
    uint32_t ld665;
    uint64_t ld756;
    uint64_t call7;
    uint64_t v8;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint64_t *)((char*)&frame0 + 16) = arg0;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            ld1 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            ld502 = *((uint32_t volatile*)((void*)ld1));
            ld573 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            *(uint32_t*)(void*)ld573 = (ld502 + 1);
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_14000A6D4(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        ld644 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        ld665 = *((uint32_t volatile*)((void*)ld644));
        ld756 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        *(uint32_t*)(void*)ld756 = (ld665 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v8 = sub_14000A710(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call7 = sub_14000A710(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}
__declspec(noinline) uint64_t sub_1400041F8_fault(uint64_t arg0) {
    void* v0;
    uint64_t ld1;
    uint32_t ld502;
    uint64_t ld573;
    uint64_t ld644;
    uint32_t ld665;
    uint64_t ld756;
    uint64_t call7;
    uint64_t v8;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint64_t *)((char*)&frame0 + 16) = arg0;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            inject();
            ld1 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            ld502 = *((uint32_t volatile*)((void*)ld1));
            ld573 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            *(uint32_t*)(void*)ld573 = (ld502 + 1);
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_14000A6D4(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        ld644 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        ld665 = *((uint32_t volatile*)((void*)ld644));
        ld756 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        *(uint32_t*)(void*)ld756 = (ld665 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v8 = sub_14000A710(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call7 = sub_14000A710(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}

static int run_111(void) {
    uint32_t storage[3]={0x78787878,0,0x87878787};
    counter=&storage[1];
    for(unsigned i=0;i<16;++i) {
        fault_enabled=i&1; observed=0; saved_target=0;
        unsigned input=0x92820147u*i;
        *counter=input;
        volatile uint64_t value=99; volatile unsigned caught=0;
        __try {if(fault_enabled)value=sub_1400041F8_fault((uint64_t)(uintptr_t)counter);else value=sub_1400041F8((uint64_t)(uintptr_t)counter);}
        __except(1) {caught=1;}
        if(caught||value||storage[0]!=0x78787878||storage[2]!=0x87878787||
           *counter!=input+(fault_enabled?2u:3u)||observed!=fault_enabled||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_1400041F8+104)) {
            printf("sample 111 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_1400041F8
#undef sub_14000A6D4
#undef sub_14000A710
#undef sub_1400041F8_fault
#define sub_140001520 sub_140001520_117
#define sub_1400050CC sub_1400050CC_117
#define sub_140005100 sub_140005100_117
#define sub_140001520_fault sub_140001520_fault_117
uint64_t sub_140001520(void* arg0);
void sub_1400050CC_body_117(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint64_t ld402;
    uint32_t ld443;
    uint64_t X8_1_v4;
    uint64_t call5;
    uint64_t ld606;
    uint64_t ld657;
    uint64_t X8_18;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld402 = *(uint64_t *)((void*)(((uint64_t)arg1 + 0x10) + 8));
    ld443 = *(uint32_t *)((void*)ld1);
    X8_18 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld443))) + 1)));
    X8_1_v4 = X8_18;
    *(uint32_t *)((void*)ld1) = (uint32_t)(X8_1_v4);
    call5 = _local_unwind(ld402, (uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(sub_140001520) + 0x34ULL));
    ld606 = *(uint64_t *)(uintptr_t)(&frame0);
    ld657 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_1400050CC(uint64_t a, void* p) {sub_1400050CC_body_117(a,p);return UINT64_C(0xa5567f0033221100);}
void sub_140005100_body_117(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld312;
    uint64_t X8_1_v3;
    uint64_t ld434;
    uint64_t ld485;
    uint64_t X8_16;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld312 = *(uint32_t *)((void*)ld1);
    X8_16 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld312))) + 1)));
    X8_1_v3 = X8_16;
    *(uint32_t *)((void*)ld1) = (uint32_t)(X8_1_v3);
    ld434 = *(uint64_t *)(uintptr_t)(&frame0);
    ld485 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_140005100(uint64_t a, void* p) {sub_140005100_body_117(a,p);return UINT64_C(0xa5567f0033221100);}
__declspec(noinline) uint64_t sub_140001520(void* arg0) {
    void* v0;
    uint64_t v1;
    uint32_t ld2;
    uint32_t add353;
    uint64_t call4;
    uint64_t v5;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    v1 = (uint64_t)arg0;
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 16) = v1;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            ld2 = *((uint32_t volatile*)((void*)v1));
            add353 = ld2 + 1;
            *(uint32_t*)(void*)v1 = add353;
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_1400050CC(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        *(uint32_t*)(void*)v1 = (add353 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v5 = sub_140005100(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call4 = sub_140005100(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}
__declspec(noinline) uint64_t sub_140001520_fault(void* arg0) {
    void* v0;
    uint64_t v1;
    uint32_t ld2;
    uint32_t add353;
    uint64_t call4;
    uint64_t v5;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    v1 = (uint64_t)arg0;
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 16) = v1;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            inject();
            ld2 = *((uint32_t volatile*)((void*)v1));
            add353 = ld2 + 1;
            *(uint32_t*)(void*)v1 = add353;
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_1400050CC(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        *(uint32_t*)(void*)v1 = (add353 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v5 = sub_140005100(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call4 = sub_140005100(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}

static int run_117(void) {
    uint32_t storage[3]={0x78787878,0,0x87878787};
    counter=&storage[1];
    for(unsigned i=0;i<16;++i) {
        fault_enabled=i&1; observed=0; saved_target=0;
        unsigned input=0x92820147u*i;
        *counter=input;
        volatile uint64_t value=99; volatile unsigned caught=0;
        __try {if(fault_enabled)value=sub_140001520_fault((void*)counter);else value=sub_140001520((void*)counter);}
        __except(1) {caught=1;}
        if(caught||value||storage[0]!=0x78787878||storage[2]!=0x87878787||
           *counter!=input+(fault_enabled?2u:3u)||observed!=fault_enabled||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_140001520+52)) {
            printf("sample 117 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_140001520
#undef sub_1400050CC
#undef sub_140005100
#undef sub_140001520_fault
#define sub_140001550 sub_140001550_123
#define sub_140007684 sub_140007684_123
#define sub_1400076BC sub_1400076BC_123
#define sub_140001550_fault sub_140001550_fault_123
uint64_t sub_140001550(uint64_t arg0);
void sub_140007684_body_123(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld432;
    uint64_t ld533;
    uint64_t X9_v4;
    uint64_t ld625;
    uint64_t call6;
    uint64_t t3_1_v707;
    uint64_t t3_1_v738;
    uint64_t t3_1_v789;
    uint64_t X910;
    uint64_t t3_111;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    t3_111 = (uint64_t)(uintptr_t)(&frame0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld432 = *(uint32_t *)((void*)ld1);
    X910 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld432))) + 1)));
    ld533 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    X9_v4 = X910;
    *(uint32_t *)((void*)ld533) = (uint32_t)(X9_v4);
    ld625 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x18));
    call6 = _local_unwind(ld625, (uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(sub_140001550) + 0x60ULL));
    t3_1_v707 = t3_111;
    t3_1_v738 = t3_111;
    t3_1_v789 = t3_111;
    return;
}
uint64_t sub_140007684(uint64_t a, void* p) {sub_140007684_body_123(a,p);return UINT64_C(0xa5567f0033221100);}
void sub_1400076BC_body_123(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld342;
    uint64_t ld443;
    uint64_t X9_v4;
    uint64_t t3_1_v505;
    uint64_t t3_1_v536;
    uint64_t t3_1_v587;
    uint64_t X98;
    uint64_t t3_19;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    t3_19 = (uint64_t)(uintptr_t)(&frame0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld342 = *(uint32_t *)((void*)ld1);
    X98 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld342))) + 1)));
    ld443 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    X9_v4 = X98;
    *(uint32_t *)((void*)ld443) = (uint32_t)(X9_v4);
    t3_1_v505 = t3_19;
    t3_1_v536 = t3_19;
    t3_1_v587 = t3_19;
    return;
}
uint64_t sub_1400076BC(uint64_t a, void* p) {sub_1400076BC_body_123(a,p);return UINT64_C(0xa5567f0033221100);}
__declspec(noinline) uint64_t sub_140001550(uint64_t arg0) {
    void* v0;
    uint64_t ld1;
    uint32_t ld492;
    uint64_t ld563;
    uint64_t ld634;
    uint32_t ld655;
    uint64_t ld736;
    uint64_t call7;
    uint64_t v8;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint64_t *)((char*)&frame0 + 16) = arg0;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            ld1 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            ld492 = *((uint32_t volatile*)((void*)ld1));
            ld563 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            *(uint32_t*)(void*)ld563 = (ld492 + 1);
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_140007684(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        ld634 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        ld655 = *((uint32_t volatile*)((void*)ld634));
        ld736 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        *(uint32_t*)(void*)ld736 = (ld655 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v8 = sub_1400076BC(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call7 = sub_1400076BC(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}
__declspec(noinline) uint64_t sub_140001550_fault(uint64_t arg0) {
    void* v0;
    uint64_t ld1;
    uint32_t ld492;
    uint64_t ld563;
    uint64_t ld634;
    uint32_t ld655;
    uint64_t ld736;
    uint64_t call7;
    uint64_t v8;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint64_t *)((char*)&frame0 + 16) = arg0;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            inject();
            ld1 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            ld492 = *((uint32_t volatile*)((void*)ld1));
            ld563 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            *(uint32_t*)(void*)ld563 = (ld492 + 1);
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_140007684(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        ld634 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        ld655 = *((uint32_t volatile*)((void*)ld634));
        ld736 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        *(uint32_t*)(void*)ld736 = (ld655 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v8 = sub_1400076BC(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call7 = sub_1400076BC(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}

static int run_123(void) {
    uint32_t storage[3]={0x78787878,0,0x87878787};
    counter=&storage[1];
    for(unsigned i=0;i<16;++i) {
        fault_enabled=i&1; observed=0; saved_target=0;
        unsigned input=0x92820147u*i;
        *counter=input;
        volatile uint64_t value=99; volatile unsigned caught=0;
        __try {if(fault_enabled)value=sub_140001550_fault((uint64_t)(uintptr_t)counter);else value=sub_140001550((uint64_t)(uintptr_t)counter);}
        __except(1) {caught=1;}
        if(caught||value||storage[0]!=0x78787878||storage[2]!=0x87878787||
           *counter!=input+(fault_enabled?2u:3u)||observed!=fault_enabled||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_140001550+96)) {
            printf("sample 123 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_140001550
#undef sub_140007684
#undef sub_1400076BC
#undef sub_140001550_fault
#define sub_140001478 sub_140001478_129
#define sub_1400052E8 sub_1400052E8_129
#define sub_140005320 sub_140005320_129
#define sub_140001478_fault sub_140001478_fault_129
uint64_t sub_140001478(void* arg0);
void sub_1400052E8_body_129(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld372;
    uint64_t X9_v3;
    uint64_t ld504;
    uint64_t call5;
    uint64_t ld626;
    uint64_t ld677;
    uint64_t X98;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld372 = *(uint32_t *)((void*)ld1);
    X98 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld372))) + 1)));
    X9_v3 = X98;
    *(uint32_t *)((void*)ld1) = (uint32_t)(X9_v3);
    ld504 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x18));
    call5 = _local_unwind(ld504, (uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(sub_140001478) + 0x3CULL));
    ld626 = *(uint64_t *)(uintptr_t)(&frame0);
    ld677 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_1400052E8(uint64_t a, void* p) {sub_1400052E8_body_129(a,p);return UINT64_C(0xa5567f0033221100);}
void sub_140005320_body_129(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld292;
    uint64_t X9_v3;
    uint64_t ld414;
    uint64_t ld465;
    uint64_t X96;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld292 = *(uint32_t *)((void*)ld1);
    X96 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld292))) + 1)));
    X9_v3 = X96;
    *(uint32_t *)((void*)ld1) = (uint32_t)(X9_v3);
    ld414 = *(uint64_t *)(uintptr_t)(&frame0);
    ld465 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_140005320(uint64_t a, void* p) {sub_140005320_body_129(a,p);return UINT64_C(0xa5567f0033221100);}
__declspec(noinline) uint64_t sub_140001478(void* arg0) {
    void* v0;
    uint64_t v1;
    uint32_t ld2;
    uint32_t add343;
    uint64_t call4;
    uint64_t v5;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    v1 = (uint64_t)arg0;
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint64_t *)((char*)&frame0 + 16) = v1;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            ld2 = *((uint32_t volatile*)((void*)v1));
            add343 = ld2 + 1;
            *(uint32_t*)(void*)v1 = add343;
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_1400052E8(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        *(uint32_t*)(void*)v1 = (add343 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v5 = sub_140005320(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call4 = sub_140005320(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}
__declspec(noinline) uint64_t sub_140001478_fault(void* arg0) {
    void* v0;
    uint64_t v1;
    uint32_t ld2;
    uint32_t add343;
    uint64_t call4;
    uint64_t v5;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    v1 = (uint64_t)arg0;
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint64_t *)((char*)&frame0 + 16) = v1;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            inject();
            ld2 = *((uint32_t volatile*)((void*)v1));
            add343 = ld2 + 1;
            *(uint32_t*)(void*)v1 = add343;
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_1400052E8(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        *(uint32_t*)(void*)v1 = (add343 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v5 = sub_140005320(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call4 = sub_140005320(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}

static int run_129(void) {
    uint32_t storage[3]={0x78787878,0,0x87878787};
    counter=&storage[1];
    for(unsigned i=0;i<16;++i) {
        fault_enabled=i&1; observed=0; saved_target=0;
        unsigned input=0x92820147u*i;
        *counter=input;
        volatile uint64_t value=99; volatile unsigned caught=0;
        __try {if(fault_enabled)value=sub_140001478_fault((void*)counter);else value=sub_140001478((void*)counter);}
        __except(1) {caught=1;}
        if(caught||value||storage[0]!=0x78787878||storage[2]!=0x87878787||
           *counter!=input+(fault_enabled?2u:3u)||observed!=fault_enabled||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_140001478+60)) {
            printf("sample 129 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_140001478
#undef sub_1400052E8
#undef sub_140005320
#undef sub_140001478_fault
#define sub_140001480 sub_140001480_135
#define sub_14000730C sub_14000730C_135
#define sub_140007344 sub_140007344_135
#define sub_140001480_fault sub_140001480_fault_135
uint64_t sub_140001480(uint64_t arg0);
void sub_14000730C_body_135(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld432;
    uint64_t ld533;
    uint64_t X9_v4;
    uint64_t ld625;
    uint64_t call6;
    uint64_t t3_1_v707;
    uint64_t t3_1_v738;
    uint64_t t3_1_v789;
    uint64_t X910;
    uint64_t t3_111;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    t3_111 = (uint64_t)(uintptr_t)(&frame0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld432 = *(uint32_t *)((void*)ld1);
    X910 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld432))) + 1)));
    ld533 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    X9_v4 = X910;
    *(uint32_t *)((void*)ld533) = (uint32_t)(X9_v4);
    ld625 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x18));
    call6 = _local_unwind(ld625, (uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(sub_140001480) + 0x60ULL));
    t3_1_v707 = t3_111;
    t3_1_v738 = t3_111;
    t3_1_v789 = t3_111;
    return;
}
uint64_t sub_14000730C(uint64_t a, void* p) {sub_14000730C_body_135(a,p);return UINT64_C(0xa5567f0033221100);}
void sub_140007344_body_135(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld342;
    uint64_t ld443;
    uint64_t X9_v4;
    uint64_t t3_1_v505;
    uint64_t t3_1_v536;
    uint64_t t3_1_v587;
    uint64_t X98;
    uint64_t t3_19;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    t3_19 = (uint64_t)(uintptr_t)(&frame0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld342 = *(uint32_t *)((void*)ld1);
    X98 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld342))) + 1)));
    ld443 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    X9_v4 = X98;
    *(uint32_t *)((void*)ld443) = (uint32_t)(X9_v4);
    t3_1_v505 = t3_19;
    t3_1_v536 = t3_19;
    t3_1_v587 = t3_19;
    return;
}
uint64_t sub_140007344(uint64_t a, void* p) {sub_140007344_body_135(a,p);return UINT64_C(0xa5567f0033221100);}
__declspec(noinline) uint64_t sub_140001480(uint64_t arg0) {
    void* v0;
    uint64_t ld1;
    uint32_t ld492;
    uint64_t ld563;
    uint64_t ld634;
    uint32_t ld655;
    uint64_t ld736;
    uint64_t call7;
    uint64_t v8;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint64_t *)((char*)&frame0 + 16) = arg0;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            ld1 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            ld492 = *((uint32_t volatile*)((void*)ld1));
            ld563 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            *(uint32_t*)(void*)ld563 = (ld492 + 1);
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_14000730C(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        ld634 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        ld655 = *((uint32_t volatile*)((void*)ld634));
        ld736 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        *(uint32_t*)(void*)ld736 = (ld655 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v8 = sub_140007344(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call7 = sub_140007344(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}
__declspec(noinline) uint64_t sub_140001480_fault(uint64_t arg0) {
    void* v0;
    uint64_t ld1;
    uint32_t ld492;
    uint64_t ld563;
    uint64_t ld634;
    uint32_t ld655;
    uint64_t ld736;
    uint64_t call7;
    uint64_t v8;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint64_t *)((char*)&frame0 + 16) = arg0;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            inject();
            ld1 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            ld492 = *((uint32_t volatile*)((void*)ld1));
            ld563 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            *(uint32_t*)(void*)ld563 = (ld492 + 1);
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_14000730C(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        ld634 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        ld655 = *((uint32_t volatile*)((void*)ld634));
        ld736 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        *(uint32_t*)(void*)ld736 = (ld655 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v8 = sub_140007344(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call7 = sub_140007344(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}

static int run_135(void) {
    uint32_t storage[3]={0x78787878,0,0x87878787};
    counter=&storage[1];
    for(unsigned i=0;i<16;++i) {
        fault_enabled=i&1; observed=0; saved_target=0;
        unsigned input=0x92820147u*i;
        *counter=input;
        volatile uint64_t value=99; volatile unsigned caught=0;
        __try {if(fault_enabled)value=sub_140001480_fault((uint64_t)(uintptr_t)counter);else value=sub_140001480((uint64_t)(uintptr_t)counter);}
        __except(1) {caught=1;}
        if(caught||value||storage[0]!=0x78787878||storage[2]!=0x87878787||
           *counter!=input+(fault_enabled?2u:3u)||observed!=fault_enabled||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_140001480+96)) {
            printf("sample 135 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_140001480
#undef sub_14000730C
#undef sub_140007344
#undef sub_140001480_fault
#define sub_1400013C0 sub_1400013C0_141
#define sub_1400050B0 sub_1400050B0_141
#define sub_1400050E8 sub_1400050E8_141
#define sub_1400013C0_fault sub_1400013C0_fault_141
uint64_t sub_1400013C0(void* arg0);
void sub_1400050B0_body_141(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld372;
    uint64_t X9_v3;
    uint64_t ld504;
    uint64_t call5;
    uint64_t ld626;
    uint64_t ld677;
    uint64_t X98;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld372 = *(uint32_t *)((void*)ld1);
    X98 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld372))) + 1)));
    X9_v3 = X98;
    *(uint32_t *)((void*)ld1) = (uint32_t)(X9_v3);
    ld504 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x18));
    call5 = _local_unwind(ld504, (uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(sub_1400013C0) + 0x3CULL));
    ld626 = *(uint64_t *)(uintptr_t)(&frame0);
    ld677 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_1400050B0(uint64_t a, void* p) {sub_1400050B0_body_141(a,p);return UINT64_C(0xa5567f0033221100);}
void sub_1400050E8_body_141(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld292;
    uint64_t X9_v3;
    uint64_t ld414;
    uint64_t ld465;
    uint64_t X96;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld292 = *(uint32_t *)((void*)ld1);
    X96 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld292))) + 1)));
    X9_v3 = X96;
    *(uint32_t *)((void*)ld1) = (uint32_t)(X9_v3);
    ld414 = *(uint64_t *)(uintptr_t)(&frame0);
    ld465 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_1400050E8(uint64_t a, void* p) {sub_1400050E8_body_141(a,p);return UINT64_C(0xa5567f0033221100);}
__declspec(noinline) uint64_t sub_1400013C0(void* arg0) {
    void* v0;
    uint64_t v1;
    uint32_t ld2;
    uint32_t add343;
    uint64_t call4;
    uint64_t v5;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    v1 = (uint64_t)arg0;
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint64_t *)((char*)&frame0 + 16) = v1;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            ld2 = *((uint32_t volatile*)((void*)v1));
            add343 = ld2 + 1;
            *(uint32_t*)(void*)v1 = add343;
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_1400050B0(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        *(uint32_t*)(void*)v1 = (add343 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v5 = sub_1400050E8(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call4 = sub_1400050E8(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}
__declspec(noinline) uint64_t sub_1400013C0_fault(void* arg0) {
    void* v0;
    uint64_t v1;
    uint32_t ld2;
    uint32_t add343;
    uint64_t call4;
    uint64_t v5;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    v1 = (uint64_t)arg0;
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint64_t *)((char*)&frame0 + 16) = v1;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            inject();
            ld2 = *((uint32_t volatile*)((void*)v1));
            add343 = ld2 + 1;
            *(uint32_t*)(void*)v1 = add343;
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_1400050B0(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        *(uint32_t*)(void*)v1 = (add343 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v5 = sub_1400050E8(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call4 = sub_1400050E8(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}

static int run_141(void) {
    uint32_t storage[3]={0x78787878,0,0x87878787};
    counter=&storage[1];
    for(unsigned i=0;i<16;++i) {
        fault_enabled=i&1; observed=0; saved_target=0;
        unsigned input=0x92820147u*i;
        *counter=input;
        volatile uint64_t value=99; volatile unsigned caught=0;
        __try {if(fault_enabled)value=sub_1400013C0_fault((void*)counter);else value=sub_1400013C0((void*)counter);}
        __except(1) {caught=1;}
        if(caught||value||storage[0]!=0x78787878||storage[2]!=0x87878787||
           *counter!=input+(fault_enabled?2u:3u)||observed!=fault_enabled||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_1400013C0+60)) {
            printf("sample 141 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_1400013C0
#undef sub_1400050B0
#undef sub_1400050E8
#undef sub_1400013C0_fault
#define sub_1400042F0 sub_1400042F0_219
#define sub_14000ACB4 sub_14000ACB4_219
#define sub_14000ACF0 sub_14000ACF0_219
#define sub_1400042F0_fault sub_1400042F0_fault_219
uint64_t sub_1400042F0(uint64_t arg0);
void sub_14000ACB4_body_219(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld442;
    uint64_t ld543;
    uint64_t X8_2_v4;
    uint64_t ld635;
    uint64_t call6;
    uint64_t ld727;
    uint64_t ld778;
    uint64_t X8_29;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld442 = *(uint32_t *)((void*)ld1);
    X8_29 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld442))) + 1)));
    ld543 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    X8_2_v4 = X8_29;
    *(uint32_t *)((void*)ld543) = (uint32_t)(X8_2_v4);
    ld635 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x18));
    call6 = _local_unwind(ld635, (uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(sub_1400042F0) + 0x68ULL));
    ld727 = *(uint64_t *)(uintptr_t)(&frame0);
    ld778 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_14000ACB4(uint64_t a, void* p) {sub_14000ACB4_body_219(a,p);return UINT64_C(0xa5567f0033221100);}
void sub_14000ACF0_body_219(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld352;
    uint64_t ld453;
    uint64_t X8_2_v4;
    uint64_t ld535;
    uint64_t ld586;
    uint64_t X8_27;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld352 = *(uint32_t *)((void*)ld1);
    X8_27 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld352))) + 1)));
    ld453 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    X8_2_v4 = X8_27;
    *(uint32_t *)((void*)ld453) = (uint32_t)(X8_2_v4);
    ld535 = *(uint64_t *)(uintptr_t)(&frame0);
    ld586 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_14000ACF0(uint64_t a, void* p) {sub_14000ACF0_body_219(a,p);return UINT64_C(0xa5567f0033221100);}
__declspec(noinline) uint64_t sub_1400042F0(uint64_t arg0) {
    void* v0;
    uint64_t ld1;
    uint32_t ld502;
    uint64_t ld573;
    uint64_t ld644;
    uint32_t ld665;
    uint64_t ld756;
    uint64_t call7;
    uint64_t v8;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint64_t *)((char*)&frame0 + 16) = arg0;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            ld1 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            ld502 = *((uint32_t volatile*)((void*)ld1));
            ld573 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            *(uint32_t*)(void*)ld573 = (ld502 + 1);
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_14000ACB4(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        ld644 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        ld665 = *((uint32_t volatile*)((void*)ld644));
        ld756 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        *(uint32_t*)(void*)ld756 = (ld665 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v8 = sub_14000ACF0(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call7 = sub_14000ACF0(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}
__declspec(noinline) uint64_t sub_1400042F0_fault(uint64_t arg0) {
    void* v0;
    uint64_t ld1;
    uint32_t ld502;
    uint64_t ld573;
    uint64_t ld644;
    uint32_t ld665;
    uint64_t ld756;
    uint64_t call7;
    uint64_t v8;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint64_t *)((char*)&frame0 + 16) = arg0;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            inject();
            ld1 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            ld502 = *((uint32_t volatile*)((void*)ld1));
            ld573 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            *(uint32_t*)(void*)ld573 = (ld502 + 1);
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_14000ACB4(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        ld644 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        ld665 = *((uint32_t volatile*)((void*)ld644));
        ld756 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        *(uint32_t*)(void*)ld756 = (ld665 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v8 = sub_14000ACF0(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call7 = sub_14000ACF0(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}

static int run_219(void) {
    uint32_t storage[3]={0x78787878,0,0x87878787};
    counter=&storage[1];
    for(unsigned i=0;i<16;++i) {
        fault_enabled=i&1; observed=0; saved_target=0;
        unsigned input=0x92820147u*i;
        *counter=input;
        volatile uint64_t value=99; volatile unsigned caught=0;
        __try {if(fault_enabled)value=sub_1400042F0_fault((uint64_t)(uintptr_t)counter);else value=sub_1400042F0((uint64_t)(uintptr_t)counter);}
        __except(1) {caught=1;}
        if(caught||value||storage[0]!=0x78787878||storage[2]!=0x87878787||
           *counter!=input+(fault_enabled?2u:3u)||observed!=fault_enabled||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_1400042F0+104)) {
            printf("sample 219 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_1400042F0
#undef sub_14000ACB4
#undef sub_14000ACF0
#undef sub_1400042F0_fault
#define sub_140001610 sub_140001610_225
#define sub_14000526C sub_14000526C_225
#define sub_1400052A0 sub_1400052A0_225
#define sub_140001610_fault sub_140001610_fault_225
uint64_t sub_140001610(void* arg0);
void sub_14000526C_body_225(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint64_t ld402;
    uint32_t ld443;
    uint64_t X8_1_v4;
    uint64_t call5;
    uint64_t ld606;
    uint64_t ld657;
    uint64_t X8_18;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld402 = *(uint64_t *)((void*)(((uint64_t)arg1 + 0x10) + 8));
    ld443 = *(uint32_t *)((void*)ld1);
    X8_18 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld443))) + 1)));
    X8_1_v4 = X8_18;
    *(uint32_t *)((void*)ld1) = (uint32_t)(X8_1_v4);
    call5 = _local_unwind(ld402, (uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(sub_140001610) + 0x34ULL));
    ld606 = *(uint64_t *)(uintptr_t)(&frame0);
    ld657 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_14000526C(uint64_t a, void* p) {sub_14000526C_body_225(a,p);return UINT64_C(0xa5567f0033221100);}
void sub_1400052A0_body_225(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld312;
    uint64_t X8_1_v3;
    uint64_t ld434;
    uint64_t ld485;
    uint64_t X8_16;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld312 = *(uint32_t *)((void*)ld1);
    X8_16 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld312))) + 1)));
    X8_1_v3 = X8_16;
    *(uint32_t *)((void*)ld1) = (uint32_t)(X8_1_v3);
    ld434 = *(uint64_t *)(uintptr_t)(&frame0);
    ld485 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_1400052A0(uint64_t a, void* p) {sub_1400052A0_body_225(a,p);return UINT64_C(0xa5567f0033221100);}
__declspec(noinline) uint64_t sub_140001610(void* arg0) {
    void* v0;
    uint64_t v1;
    uint32_t ld2;
    uint64_t call3;
    uint64_t v4;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    v1 = (uint64_t)arg0;
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 16) = v1;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            ld2 = *((uint32_t volatile*)((void*)v1));
            *(uint32_t*)(void*)v1 = (ld2 + 1);
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_14000526C(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        *(uint32_t*)(void*)v1 = (ld2 + 2);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v4 = sub_1400052A0(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call3 = sub_1400052A0(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}
__declspec(noinline) uint64_t sub_140001610_fault(void* arg0) {
    void* v0;
    uint64_t v1;
    uint32_t ld2;
    uint64_t call3;
    uint64_t v4;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    v1 = (uint64_t)arg0;
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 16) = v1;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            inject();
            ld2 = *((uint32_t volatile*)((void*)v1));
            *(uint32_t*)(void*)v1 = (ld2 + 1);
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_14000526C(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        *(uint32_t*)(void*)v1 = (ld2 + 2);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v4 = sub_1400052A0(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call3 = sub_1400052A0(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}

static int run_225(void) {
    uint32_t storage[3]={0x78787878,0,0x87878787};
    counter=&storage[1];
    for(unsigned i=0;i<16;++i) {
        fault_enabled=i&1; observed=0; saved_target=0;
        unsigned input=0x92820147u*i;
        *counter=input;
        volatile uint64_t value=99; volatile unsigned caught=0;
        __try {if(fault_enabled)value=sub_140001610_fault((void*)counter);else value=sub_140001610((void*)counter);}
        __except(1) {caught=1;}
        if(caught||value||storage[0]!=0x78787878||storage[2]!=0x87878787||
           *counter!=input+(fault_enabled?2u:3u)||observed!=fault_enabled||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_140001610+52)) {
            printf("sample 225 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_140001610
#undef sub_14000526C
#undef sub_1400052A0
#undef sub_140001610_fault
#define sub_140004220 sub_140004220_231
#define sub_14000A97C sub_14000A97C_231
#define sub_14000A9B8 sub_14000A9B8_231
#define sub_140004220_fault sub_140004220_fault_231
uint64_t sub_140004220(uint64_t arg0);
void sub_14000A97C_body_231(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld442;
    uint64_t ld543;
    uint64_t X8_2_v4;
    uint64_t ld635;
    uint64_t call6;
    uint64_t ld727;
    uint64_t ld778;
    uint64_t X8_29;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld442 = *(uint32_t *)((void*)ld1);
    X8_29 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld442))) + 1)));
    ld543 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    X8_2_v4 = X8_29;
    *(uint32_t *)((void*)ld543) = (uint32_t)(X8_2_v4);
    ld635 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x18));
    call6 = _local_unwind(ld635, (uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(sub_140004220) + 0x68ULL));
    ld727 = *(uint64_t *)(uintptr_t)(&frame0);
    ld778 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_14000A97C(uint64_t a, void* p) {sub_14000A97C_body_231(a,p);return UINT64_C(0xa5567f0033221100);}
void sub_14000A9B8_body_231(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld352;
    uint64_t ld453;
    uint64_t X8_2_v4;
    uint64_t ld535;
    uint64_t ld586;
    uint64_t X8_27;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld352 = *(uint32_t *)((void*)ld1);
    X8_27 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld352))) + 1)));
    ld453 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    X8_2_v4 = X8_27;
    *(uint32_t *)((void*)ld453) = (uint32_t)(X8_2_v4);
    ld535 = *(uint64_t *)(uintptr_t)(&frame0);
    ld586 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_14000A9B8(uint64_t a, void* p) {sub_14000A9B8_body_231(a,p);return UINT64_C(0xa5567f0033221100);}
__declspec(noinline) uint64_t sub_140004220(uint64_t arg0) {
    void* v0;
    uint64_t ld1;
    uint32_t ld502;
    uint64_t ld573;
    uint64_t ld644;
    uint32_t ld665;
    uint64_t ld756;
    uint64_t call7;
    uint64_t v8;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint64_t *)((char*)&frame0 + 16) = arg0;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            ld1 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            ld502 = *((uint32_t volatile*)((void*)ld1));
            ld573 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            *(uint32_t*)(void*)ld573 = (ld502 + 1);
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_14000A97C(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        ld644 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        ld665 = *((uint32_t volatile*)((void*)ld644));
        ld756 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        *(uint32_t*)(void*)ld756 = (ld665 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v8 = sub_14000A9B8(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call7 = sub_14000A9B8(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}
__declspec(noinline) uint64_t sub_140004220_fault(uint64_t arg0) {
    void* v0;
    uint64_t ld1;
    uint32_t ld502;
    uint64_t ld573;
    uint64_t ld644;
    uint32_t ld665;
    uint64_t ld756;
    uint64_t call7;
    uint64_t v8;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint64_t *)((char*)&frame0 + 16) = arg0;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            inject();
            ld1 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            ld502 = *((uint32_t volatile*)((void*)ld1));
            ld573 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
            *(uint32_t*)(void*)ld573 = (ld502 + 1);
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_14000A97C(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        ld644 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        ld665 = *((uint32_t volatile*)((void*)ld644));
        ld756 = *((uint64_t volatile*)(((char*)&frame0 + 16)));
        *(uint32_t*)(void*)ld756 = (ld665 + 1);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v8 = sub_14000A9B8(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call7 = sub_14000A9B8(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}

static int run_231(void) {
    uint32_t storage[3]={0x78787878,0,0x87878787};
    counter=&storage[1];
    for(unsigned i=0;i<16;++i) {
        fault_enabled=i&1; observed=0; saved_target=0;
        unsigned input=0x92820147u*i;
        *counter=input;
        volatile uint64_t value=99; volatile unsigned caught=0;
        __try {if(fault_enabled)value=sub_140004220_fault((uint64_t)(uintptr_t)counter);else value=sub_140004220((uint64_t)(uintptr_t)counter);}
        __except(1) {caught=1;}
        if(caught||value||storage[0]!=0x78787878||storage[2]!=0x87878787||
           *counter!=input+(fault_enabled?2u:3u)||observed!=fault_enabled||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_140004220+104)) {
            printf("sample 231 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_140004220
#undef sub_14000A97C
#undef sub_14000A9B8
#undef sub_140004220_fault
#define sub_140001550 sub_140001550_237
#define sub_140005024 sub_140005024_237
#define sub_140005058 sub_140005058_237
#define sub_140001550_fault sub_140001550_fault_237
uint64_t sub_140001550(void* arg0);
void sub_140005024_body_237(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint64_t ld402;
    uint32_t ld443;
    uint64_t X8_1_v4;
    uint64_t call5;
    uint64_t ld606;
    uint64_t ld657;
    uint64_t X8_18;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld402 = *(uint64_t *)((void*)(((uint64_t)arg1 + 0x10) + 8));
    ld443 = *(uint32_t *)((void*)ld1);
    X8_18 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld443))) + 1)));
    X8_1_v4 = X8_18;
    *(uint32_t *)((void*)ld1) = (uint32_t)(X8_1_v4);
    call5 = _local_unwind(ld402, (uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(sub_140001550) + 0x34ULL));
    ld606 = *(uint64_t *)(uintptr_t)(&frame0);
    ld657 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_140005024(uint64_t a, void* p) {sub_140005024_body_237(a,p);return UINT64_C(0xa5567f0033221100);}
void sub_140005058_body_237(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t ld1;
    uint32_t ld312;
    uint64_t X8_1_v3;
    uint64_t ld434;
    uint64_t ld485;
    uint64_t X8_16;
    _Alignas(16) uint8_t frame0[96];

    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = *(uint64_t *)((void*)((uint64_t)arg1 + 0x10));
    ld312 = *(uint32_t *)((void*)ld1);
    X8_16 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld312))) + 1)));
    X8_1_v3 = X8_16;
    *(uint32_t *)((void*)ld1) = (uint32_t)(X8_1_v3);
    ld434 = *(uint64_t *)(uintptr_t)(&frame0);
    ld485 = *(uint64_t *)((char*)&frame0 + 8);
    return;
}
uint64_t sub_140005058(uint64_t a, void* p) {sub_140005058_body_237(a,p);return UINT64_C(0xa5567f0033221100);}
__declspec(noinline) uint64_t sub_140001550(void* arg0) {
    void* v0;
    uint64_t v1;
    uint32_t ld2;
    uint64_t call3;
    uint64_t v4;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    v1 = (uint64_t)arg0;
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 16) = v1;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            ld2 = *((uint32_t volatile*)((void*)v1));
            *(uint32_t*)(void*)v1 = (ld2 + 1);
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_140005024(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        *(uint32_t*)(void*)v1 = (ld2 + 2);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v4 = sub_140005058(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call3 = sub_140005058(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}
__declspec(noinline) uint64_t sub_140001550_fault(void* arg0) {
    void* v0;
    uint64_t v1;
    uint32_t ld2;
    uint64_t call3;
    uint64_t v4;
    _Alignas(16) uint8_t frame0[112];

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    v1 = (uint64_t)arg0;
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    *(uint64_t *)((char*)&frame0 + 16) = v1;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)(uintptr_t)(((char*)&frame0 + 32));
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_bb_3;
        #endif
        __try {
            inject();
            ld2 = *((uint32_t volatile*)((void*)v1));
            *(uint32_t*)(void*)v1 = (ld2 + 1);
            neverd_seh_normal = 1;
            goto L_bb_2;
        } __finally {
            if (!neverd_seh_normal) {
                sub_140005024(1, (void*)(uintptr_t)(&frame0));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_bb_3; /* neverd.seh: the handler's _local_unwind resumes here */
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_2:
        neverd_seh_normal = 0;
        *(uint32_t*)(void*)v1 = (ld2 + 2);
        neverd_seh_normal = 1;
        goto L_bb_2_seh_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            v4 = sub_140005058(1, (void*)(uintptr_t)(&frame0));
        }
    }
L_bb_2_seh_unwind:
    call3 = sub_140005058(1, (void*)(uintptr_t)(&frame0));
    goto L_bb_3;
L_bb_3:
    return 0;
}

static int run_237(void) {
    uint32_t storage[3]={0x78787878,0,0x87878787};
    counter=&storage[1];
    for(unsigned i=0;i<16;++i) {
        fault_enabled=i&1; observed=0; saved_target=0;
        unsigned input=0x92820147u*i;
        *counter=input;
        volatile uint64_t value=99; volatile unsigned caught=0;
        __try {if(fault_enabled)value=sub_140001550_fault((void*)counter);else value=sub_140001550((void*)counter);}
        __except(1) {caught=1;}
        if(caught||value||storage[0]!=0x78787878||storage[2]!=0x87878787||
           *counter!=input+(fault_enabled?2u:3u)||observed!=fault_enabled||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_140001550+52)) {
            printf("sample 237 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_140001550
#undef sub_140005024
#undef sub_140005058
#undef sub_140001550_fault
int main(void){int rc;
rc=run_99();if(rc)return rc;
rc=run_105();if(rc)return rc;
rc=run_111();if(rc)return rc;
rc=run_117();if(rc)return rc;
rc=run_123();if(rc)return rc;
rc=run_129();if(rc)return rc;
rc=run_135();if(rc)return rc;
rc=run_141();if(rc)return rc;
rc=run_219();if(rc)return rc;
rc=run_225();if(rc)return rc;
rc=run_231();if(rc)return rc;
rc=run_237();if(rc)return rc;
printf("RESUME OK 192 checks\n");return 0;}
