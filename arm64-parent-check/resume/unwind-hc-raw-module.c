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
#define sub_1400042C8_fault sub_1400042C8_fault_99
int64_t sub_1400042C8(int64_t arg0);
__declspec(noinline) int64_t sub_1400042C8(int64_t arg0) {
    _Alignas(16) struct frame_1400042C8 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    uint32_t t10_3;
    uint32_t t2;
    uint32_t t3;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m8 = frame_base;
    stack_storage.var_m10 = arg0;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_140004330;
        #endif
        __try {
            t10_1 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t10_1 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x14000AA4C */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3 = *(uint32_t *)(stack_storage.var_m10);
                *(int32_t *)(stack_storage.var_m10) = t3 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_140004330;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        t10_3 = *(uint32_t *)(stack_storage.var_m10);
        *(int32_t *)(stack_storage.var_m10) = t10_3 + 1;
        goto L_140004330;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x14000AA88 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t2 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_140004330:
    ;
    return 0;
}
__declspec(noinline) int64_t sub_1400042C8_fault(int64_t arg0) {
    _Alignas(16) struct frame_1400042C8 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    uint32_t t10_3;
    uint32_t t2;
    uint32_t t3;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m8 = frame_base;
    stack_storage.var_m10 = arg0;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_140004330;
        #endif
        __try {
            inject();
            t10_1 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t10_1 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x14000AA4C */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3 = *(uint32_t *)(stack_storage.var_m10);
                *(int32_t *)(stack_storage.var_m10) = t3 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_140004330;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        t10_3 = *(uint32_t *)(stack_storage.var_m10);
        *(int32_t *)(stack_storage.var_m10) = t10_3 + 1;
        goto L_140004330;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x14000AA88 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t2 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_140004330:
    ;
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
           *counter!=input+(fault_enabled?2u:3u)||observed!=0||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_1400042C8+0)) {
            printf("sample 99 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_1400042C8
#undef sub_1400042C8_fault
#define sub_1400015E0 sub_1400015E0_105
#define sub_1400015E0_fault sub_1400015E0_fault_105
int64_t sub_1400015E0(void* arg0);
__declspec(noinline) int64_t sub_1400015E0(void* arg0) {
    _Alignas(16) struct frame_1400015E0 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    int64_t t2_1;
    int64_t t3_1;
    uint32_t v0;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m10 = (uintptr_t)arg0;
    stack_storage.var_m8 = frame_base;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_140001614;
        #endif
        __try {
            t10_1 = *(uint32_t *)arg0;
            v0 = t10_1 + 1;
            *(uint32_t *)arg0 = v0;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x140005324 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3_1 = stack_storage.var_m10;
                *(int32_t *)t3_1 = *(uint32_t *)t3_1 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_140001614;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        *(int32_t *)arg0 = v0 + 1;
        goto L_140001614;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x140005358 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2_1 = stack_storage.var_m10;
            *(int32_t *)t2_1 = *(uint32_t *)t2_1 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_140001614:
    ;
    return 0;
}
__declspec(noinline) int64_t sub_1400015E0_fault(void* arg0) {
    _Alignas(16) struct frame_1400015E0 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    int64_t t2_1;
    int64_t t3_1;
    uint32_t v0;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m10 = (uintptr_t)arg0;
    stack_storage.var_m8 = frame_base;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_140001614;
        #endif
        __try {
            inject();
            t10_1 = *(uint32_t *)arg0;
            v0 = t10_1 + 1;
            *(uint32_t *)arg0 = v0;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x140005324 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3_1 = stack_storage.var_m10;
                *(int32_t *)t3_1 = *(uint32_t *)t3_1 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_140001614;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        *(int32_t *)arg0 = v0 + 1;
        goto L_140001614;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x140005358 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2_1 = stack_storage.var_m10;
            *(int32_t *)t2_1 = *(uint32_t *)t2_1 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_140001614:
    ;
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
           *counter!=input+(fault_enabled?2u:3u)||observed!=0||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_1400015E0+0)) {
            printf("sample 105 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_1400015E0
#undef sub_1400015E0_fault
#define sub_1400041F8 sub_1400041F8_111
#define sub_1400041F8_fault sub_1400041F8_fault_111
int64_t sub_1400041F8(int64_t arg0);
__declspec(noinline) int64_t sub_1400041F8(int64_t arg0) {
    _Alignas(16) struct frame_1400041F8 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    uint32_t t10_3;
    uint32_t t2;
    uint32_t t3;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m8 = frame_base;
    stack_storage.var_m10 = arg0;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_140004260;
        #endif
        __try {
            t10_1 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t10_1 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x14000A6D4 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3 = *(uint32_t *)(stack_storage.var_m10);
                *(int32_t *)(stack_storage.var_m10) = t3 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_140004260;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        t10_3 = *(uint32_t *)(stack_storage.var_m10);
        *(int32_t *)(stack_storage.var_m10) = t10_3 + 1;
        goto L_140004260;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x14000A710 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t2 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_140004260:
    ;
    return 0;
}
__declspec(noinline) int64_t sub_1400041F8_fault(int64_t arg0) {
    _Alignas(16) struct frame_1400041F8 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    uint32_t t10_3;
    uint32_t t2;
    uint32_t t3;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m8 = frame_base;
    stack_storage.var_m10 = arg0;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_140004260;
        #endif
        __try {
            inject();
            t10_1 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t10_1 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x14000A6D4 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3 = *(uint32_t *)(stack_storage.var_m10);
                *(int32_t *)(stack_storage.var_m10) = t3 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_140004260;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        t10_3 = *(uint32_t *)(stack_storage.var_m10);
        *(int32_t *)(stack_storage.var_m10) = t10_3 + 1;
        goto L_140004260;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x14000A710 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t2 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_140004260:
    ;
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
           *counter!=input+(fault_enabled?2u:3u)||observed!=0||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_1400041F8+0)) {
            printf("sample 111 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_1400041F8
#undef sub_1400041F8_fault
#define sub_140001520 sub_140001520_117
#define sub_140001520_fault sub_140001520_fault_117
int64_t sub_140001520(void* arg0);
__declspec(noinline) int64_t sub_140001520(void* arg0) {
    _Alignas(16) struct frame_140001520 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    int64_t t2_1;
    int64_t t3_1;
    uint32_t v0;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m10 = (uintptr_t)arg0;
    stack_storage.var_m8 = frame_base;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_140001554;
        #endif
        __try {
            t10_1 = *(uint32_t *)arg0;
            v0 = t10_1 + 1;
            *(uint32_t *)arg0 = v0;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x1400050CC */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3_1 = stack_storage.var_m10;
                *(int32_t *)t3_1 = *(uint32_t *)t3_1 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_140001554;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        *(int32_t *)arg0 = v0 + 1;
        goto L_140001554;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x140005100 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2_1 = stack_storage.var_m10;
            *(int32_t *)t2_1 = *(uint32_t *)t2_1 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_140001554:
    ;
    return 0;
}
__declspec(noinline) int64_t sub_140001520_fault(void* arg0) {
    _Alignas(16) struct frame_140001520 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    int64_t t2_1;
    int64_t t3_1;
    uint32_t v0;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m10 = (uintptr_t)arg0;
    stack_storage.var_m8 = frame_base;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_140001554;
        #endif
        __try {
            inject();
            t10_1 = *(uint32_t *)arg0;
            v0 = t10_1 + 1;
            *(uint32_t *)arg0 = v0;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x1400050CC */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3_1 = stack_storage.var_m10;
                *(int32_t *)t3_1 = *(uint32_t *)t3_1 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_140001554;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        *(int32_t *)arg0 = v0 + 1;
        goto L_140001554;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x140005100 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2_1 = stack_storage.var_m10;
            *(int32_t *)t2_1 = *(uint32_t *)t2_1 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_140001554:
    ;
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
           *counter!=input+(fault_enabled?2u:3u)||observed!=0||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_140001520+0)) {
            printf("sample 117 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_140001520
#undef sub_140001520_fault
#define sub_140001550 sub_140001550_123
#define sub_140001550_fault sub_140001550_fault_123
int64_t sub_140001550(int64_t arg0);
__declspec(noinline) int64_t sub_140001550(int64_t arg0) {
    _Alignas(16) struct frame_140001550 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    uint32_t t10_3;
    uint32_t t2;
    uint32_t t3;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m8 = frame_base;
    stack_storage.var_m10 = arg0;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_1400015B0;
        #endif
        __try {
            t10_1 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t10_1 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x140007684 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3 = *(uint32_t *)(stack_storage.var_m10);
                *(int32_t *)(stack_storage.var_m10) = t3 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_1400015B0;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        t10_3 = *(uint32_t *)(stack_storage.var_m10);
        *(int32_t *)(stack_storage.var_m10) = t10_3 + 1;
        goto L_1400015B0;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x1400076BC */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t2 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_1400015B0:
    ;
    return 0;
}
__declspec(noinline) int64_t sub_140001550_fault(int64_t arg0) {
    _Alignas(16) struct frame_140001550 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    uint32_t t10_3;
    uint32_t t2;
    uint32_t t3;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m8 = frame_base;
    stack_storage.var_m10 = arg0;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_1400015B0;
        #endif
        __try {
            inject();
            t10_1 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t10_1 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x140007684 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3 = *(uint32_t *)(stack_storage.var_m10);
                *(int32_t *)(stack_storage.var_m10) = t3 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_1400015B0;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        t10_3 = *(uint32_t *)(stack_storage.var_m10);
        *(int32_t *)(stack_storage.var_m10) = t10_3 + 1;
        goto L_1400015B0;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x1400076BC */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t2 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_1400015B0:
    ;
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
           *counter!=input+(fault_enabled?2u:3u)||observed!=0||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_140001550+0)) {
            printf("sample 123 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_140001550
#undef sub_140001550_fault
#define sub_140001478 sub_140001478_129
#define sub_140001478_fault sub_140001478_fault_129
int64_t sub_140001478(void* arg0);
__declspec(noinline) int64_t sub_140001478(void* arg0) {
    _Alignas(16) struct frame_140001478 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    int64_t t2_1;
    int64_t t3_1;
    uint32_t v0;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m8 = frame_base;
    stack_storage.var_m10 = (uintptr_t)arg0;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_1400014B4;
        #endif
        __try {
            t10_1 = *(uint32_t *)arg0;
            v0 = t10_1 + 1;
            *(uint32_t *)arg0 = v0;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x1400052E8 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3_1 = stack_storage.var_m10;
                *(int32_t *)t3_1 = *(uint32_t *)t3_1 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_1400014B4;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        *(int32_t *)arg0 = v0 + 1;
        goto L_1400014B4;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x140005320 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2_1 = stack_storage.var_m10;
            *(int32_t *)t2_1 = *(uint32_t *)t2_1 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_1400014B4:
    ;
    return 0;
}
__declspec(noinline) int64_t sub_140001478_fault(void* arg0) {
    _Alignas(16) struct frame_140001478 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    int64_t t2_1;
    int64_t t3_1;
    uint32_t v0;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m8 = frame_base;
    stack_storage.var_m10 = (uintptr_t)arg0;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_1400014B4;
        #endif
        __try {
            inject();
            t10_1 = *(uint32_t *)arg0;
            v0 = t10_1 + 1;
            *(uint32_t *)arg0 = v0;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x1400052E8 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3_1 = stack_storage.var_m10;
                *(int32_t *)t3_1 = *(uint32_t *)t3_1 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_1400014B4;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        *(int32_t *)arg0 = v0 + 1;
        goto L_1400014B4;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x140005320 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2_1 = stack_storage.var_m10;
            *(int32_t *)t2_1 = *(uint32_t *)t2_1 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_1400014B4:
    ;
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
           *counter!=input+(fault_enabled?2u:3u)||observed!=0||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_140001478+0)) {
            printf("sample 129 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_140001478
#undef sub_140001478_fault
#define sub_140001480 sub_140001480_135
#define sub_140001480_fault sub_140001480_fault_135
int64_t sub_140001480(int64_t arg0);
__declspec(noinline) int64_t sub_140001480(int64_t arg0) {
    _Alignas(16) struct frame_140001480 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    uint32_t t10_3;
    uint32_t t2;
    uint32_t t3;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m8 = frame_base;
    stack_storage.var_m10 = arg0;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_1400014E0;
        #endif
        __try {
            t10_1 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t10_1 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x14000730C */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3 = *(uint32_t *)(stack_storage.var_m10);
                *(int32_t *)(stack_storage.var_m10) = t3 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_1400014E0;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        t10_3 = *(uint32_t *)(stack_storage.var_m10);
        *(int32_t *)(stack_storage.var_m10) = t10_3 + 1;
        goto L_1400014E0;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x140007344 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t2 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_1400014E0:
    ;
    return 0;
}
__declspec(noinline) int64_t sub_140001480_fault(int64_t arg0) {
    _Alignas(16) struct frame_140001480 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    uint32_t t10_3;
    uint32_t t2;
    uint32_t t3;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m8 = frame_base;
    stack_storage.var_m10 = arg0;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_1400014E0;
        #endif
        __try {
            inject();
            t10_1 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t10_1 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x14000730C */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3 = *(uint32_t *)(stack_storage.var_m10);
                *(int32_t *)(stack_storage.var_m10) = t3 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_1400014E0;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        t10_3 = *(uint32_t *)(stack_storage.var_m10);
        *(int32_t *)(stack_storage.var_m10) = t10_3 + 1;
        goto L_1400014E0;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x140007344 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t2 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_1400014E0:
    ;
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
           *counter!=input+(fault_enabled?2u:3u)||observed!=0||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_140001480+0)) {
            printf("sample 135 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_140001480
#undef sub_140001480_fault
#define sub_1400013C0 sub_1400013C0_141
#define sub_1400013C0_fault sub_1400013C0_fault_141
int64_t sub_1400013C0(void* arg0);
__declspec(noinline) int64_t sub_1400013C0(void* arg0) {
    _Alignas(16) struct frame_1400013C0 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    int64_t t2_1;
    int64_t t3_1;
    uint32_t v0;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m8 = frame_base;
    stack_storage.var_m10 = (uintptr_t)arg0;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_1400013FC;
        #endif
        __try {
            t10_1 = *(uint32_t *)arg0;
            v0 = t10_1 + 1;
            *(uint32_t *)arg0 = v0;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x1400050B0 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3_1 = stack_storage.var_m10;
                *(int32_t *)t3_1 = *(uint32_t *)t3_1 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_1400013FC;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        *(int32_t *)arg0 = v0 + 1;
        goto L_1400013FC;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x1400050E8 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2_1 = stack_storage.var_m10;
            *(int32_t *)t2_1 = *(uint32_t *)t2_1 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_1400013FC:
    ;
    return 0;
}
__declspec(noinline) int64_t sub_1400013C0_fault(void* arg0) {
    _Alignas(16) struct frame_1400013C0 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    int64_t t2_1;
    int64_t t3_1;
    uint32_t v0;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m8 = frame_base;
    stack_storage.var_m10 = (uintptr_t)arg0;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_1400013FC;
        #endif
        __try {
            inject();
            t10_1 = *(uint32_t *)arg0;
            v0 = t10_1 + 1;
            *(uint32_t *)arg0 = v0;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x1400050B0 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3_1 = stack_storage.var_m10;
                *(int32_t *)t3_1 = *(uint32_t *)t3_1 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_1400013FC;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        *(int32_t *)arg0 = v0 + 1;
        goto L_1400013FC;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x1400050E8 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2_1 = stack_storage.var_m10;
            *(int32_t *)t2_1 = *(uint32_t *)t2_1 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_1400013FC:
    ;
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
           *counter!=input+(fault_enabled?2u:3u)||observed!=0||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_1400013C0+0)) {
            printf("sample 141 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_1400013C0
#undef sub_1400013C0_fault
#define sub_1400042F0 sub_1400042F0_219
#define sub_1400042F0_fault sub_1400042F0_fault_219
int64_t sub_1400042F0(int64_t arg0);
__declspec(noinline) int64_t sub_1400042F0(int64_t arg0) {
    _Alignas(16) struct frame_1400042F0 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    uint32_t t10_3;
    uint32_t t2;
    uint32_t t3;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m8 = frame_base;
    stack_storage.var_m10 = arg0;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_140004358;
        #endif
        __try {
            t10_1 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t10_1 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x14000ACB4 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3 = *(uint32_t *)(stack_storage.var_m10);
                *(int32_t *)(stack_storage.var_m10) = t3 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_140004358;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        t10_3 = *(uint32_t *)(stack_storage.var_m10);
        *(int32_t *)(stack_storage.var_m10) = t10_3 + 1;
        goto L_140004358;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x14000ACF0 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t2 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_140004358:
    ;
    return 0;
}
__declspec(noinline) int64_t sub_1400042F0_fault(int64_t arg0) {
    _Alignas(16) struct frame_1400042F0 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    uint32_t t10_3;
    uint32_t t2;
    uint32_t t3;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m8 = frame_base;
    stack_storage.var_m10 = arg0;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_140004358;
        #endif
        __try {
            inject();
            t10_1 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t10_1 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x14000ACB4 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3 = *(uint32_t *)(stack_storage.var_m10);
                *(int32_t *)(stack_storage.var_m10) = t3 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_140004358;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        t10_3 = *(uint32_t *)(stack_storage.var_m10);
        *(int32_t *)(stack_storage.var_m10) = t10_3 + 1;
        goto L_140004358;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x14000ACF0 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t2 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_140004358:
    ;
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
           *counter!=input+(fault_enabled?2u:3u)||observed!=0||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_1400042F0+0)) {
            printf("sample 219 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_1400042F0
#undef sub_1400042F0_fault
#define sub_140001610 sub_140001610_225
#define sub_140001610_fault sub_140001610_fault_225
int64_t sub_140001610(void* arg0);
__declspec(noinline) int64_t sub_140001610(void* arg0) {
    _Alignas(16) struct frame_140001610 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    int32_t t10_1;
    int64_t t2_1;
    int64_t t3_1;
    uint32_t v0;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m10 = (uintptr_t)arg0;
    stack_storage.var_m8 = frame_base;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_140001644;
        #endif
        __try {
            t10_1 = *(int32_t *)arg0;
            v0 = t10_1;
            *(int32_t *)arg0 = v0 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x14000526C */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3_1 = stack_storage.var_m10;
                *(int32_t *)t3_1 = *(uint32_t *)t3_1 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_140001644;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        *(int32_t *)arg0 = v0 + 2;
        goto L_140001644;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x1400052A0 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2_1 = stack_storage.var_m10;
            *(int32_t *)t2_1 = *(uint32_t *)t2_1 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_140001644:
    ;
    return 0;
}
__declspec(noinline) int64_t sub_140001610_fault(void* arg0) {
    _Alignas(16) struct frame_140001610 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    int32_t t10_1;
    int64_t t2_1;
    int64_t t3_1;
    uint32_t v0;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m10 = (uintptr_t)arg0;
    stack_storage.var_m8 = frame_base;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_140001644;
        #endif
        __try {
            inject();
            t10_1 = *(int32_t *)arg0;
            v0 = t10_1;
            *(int32_t *)arg0 = v0 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x14000526C */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3_1 = stack_storage.var_m10;
                *(int32_t *)t3_1 = *(uint32_t *)t3_1 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_140001644;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        *(int32_t *)arg0 = v0 + 2;
        goto L_140001644;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x1400052A0 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2_1 = stack_storage.var_m10;
            *(int32_t *)t2_1 = *(uint32_t *)t2_1 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_140001644:
    ;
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
           *counter!=input+(fault_enabled?2u:3u)||observed!=0||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_140001610+0)) {
            printf("sample 225 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_140001610
#undef sub_140001610_fault
#define sub_140004220 sub_140004220_231
#define sub_140004220_fault sub_140004220_fault_231
int64_t sub_140004220(int64_t arg0);
__declspec(noinline) int64_t sub_140004220(int64_t arg0) {
    _Alignas(16) struct frame_140004220 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    uint32_t t10_3;
    uint32_t t2;
    uint32_t t3;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m8 = frame_base;
    stack_storage.var_m10 = arg0;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_140004288;
        #endif
        __try {
            t10_1 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t10_1 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x14000A97C */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3 = *(uint32_t *)(stack_storage.var_m10);
                *(int32_t *)(stack_storage.var_m10) = t3 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_140004288;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        t10_3 = *(uint32_t *)(stack_storage.var_m10);
        *(int32_t *)(stack_storage.var_m10) = t10_3 + 1;
        goto L_140004288;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x14000A9B8 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t2 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_140004288:
    ;
    return 0;
}
__declspec(noinline) int64_t sub_140004220_fault(int64_t arg0) {
    _Alignas(16) struct frame_140004220 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    uint32_t t10_1;
    uint32_t t10_3;
    uint32_t t2;
    uint32_t t3;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m8 = frame_base;
    stack_storage.var_m10 = arg0;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_140004288;
        #endif
        __try {
            inject();
            t10_1 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t10_1 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x14000A97C */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3 = *(uint32_t *)(stack_storage.var_m10);
                *(int32_t *)(stack_storage.var_m10) = t3 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_140004288;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        t10_3 = *(uint32_t *)(stack_storage.var_m10);
        *(int32_t *)(stack_storage.var_m10) = t10_3 + 1;
        goto L_140004288;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x14000A9B8 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2 = *(uint32_t *)(stack_storage.var_m10);
            *(int32_t *)(stack_storage.var_m10) = t2 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_140004288:
    ;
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
           *counter!=input+(fault_enabled?2u:3u)||observed!=0||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_140004220+0)) {
            printf("sample 231 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_140004220
#undef sub_140004220_fault
#define sub_140001550 sub_140001550_237
#define sub_140001550_fault sub_140001550_fault_237
int64_t sub_140001550(void* arg0);
__declspec(noinline) int64_t sub_140001550(void* arg0) {
    _Alignas(16) struct frame_140001550 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    int32_t t10_1;
    int64_t t2_1;
    int64_t t3_1;
    uint32_t v0;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m10 = (uintptr_t)arg0;
    stack_storage.var_m8 = frame_base;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_140001584;
        #endif
        __try {
            t10_1 = *(int32_t *)arg0;
            v0 = t10_1;
            *(int32_t *)arg0 = v0 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x140005024 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3_1 = stack_storage.var_m10;
                *(int32_t *)t3_1 = *(uint32_t *)t3_1 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_140001584;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        *(int32_t *)arg0 = v0 + 2;
        goto L_140001584;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x140005058 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2_1 = stack_storage.var_m10;
            *(int32_t *)t2_1 = *(uint32_t *)t2_1 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_140001584:
    ;
    return 0;
}
__declspec(noinline) int64_t sub_140001550_fault(void* arg0) {
    _Alignas(16) struct frame_140001550 {
        uint8_t gap0[16];
        int64_t var_m10;
        int64_t var_m8;
        uint8_t gap20[16];
    } stack_storage;
    int32_t t10_1;
    int64_t t2_1;
    int64_t t3_1;
    uint32_t v0;

    const uintptr_t frame_base = (uintptr_t)((uint8_t *)&stack_storage + 32);
    stack_storage.var_m10 = (uintptr_t)arg0;
    stack_storage.var_m8 = frame_base;
    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_normal = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_normal = 0;
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) void __neverd_seh_save(void *) __asm__("RtlCaptureContext");
            extern void __neverd_seh_restore(void *, void *) __asm__("RtlRestoreContext");
            __declspec(align(16)) unsigned char __neverd_seh_state[912];
            volatile unsigned char __neverd_seh_resume = 0;
            __neverd_seh_save(__neverd_seh_state);
            if (__neverd_seh_resume) goto L_140001584;
        #endif
        __try {
            inject();
            t10_1 = *(int32_t *)arg0;
            v0 = t10_1;
            *(int32_t *)arg0 = v0 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_normal = 1;
            #endif
        } __finally {
            /* finally handler @ 0x140005024 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_normal)
#else
            if (AbnormalTermination())
#endif
            {
                t3_1 = stack_storage.var_m10;
                *(int32_t *)t3_1 = *(uint32_t *)t3_1 + 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_resume = 1;
                __neverd_seh_restore(__neverd_seh_state, (void *)0);
                #else
                goto L_140001584;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        *(int32_t *)arg0 = v0 + 2;
        goto L_140001584;
        #if defined(__clang__) && defined(_MSC_VER)
        __neverd_seh_normal = 1;
        #endif
    } __finally {
        /* finally handler @ 0x140005058 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_normal)
#else
        if (AbnormalTermination())
#endif
        {
            t2_1 = stack_storage.var_m10;
            *(int32_t *)t2_1 = *(uint32_t *)t2_1 + 1;
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_140001584:
    ;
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
           *counter!=input+(fault_enabled?2u:3u)||observed!=0||
           (observed && saved_target!=(uint64_t)(uintptr_t)sub_140001550+0)) {
            printf("sample 237 trial %u result %llx increments %u callbacks %u caught %u\n",i,value,*counter-input,observed,caught);
            fflush(0);return 1;
        }
    }
    return 0;
}
#undef sub_140001550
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
