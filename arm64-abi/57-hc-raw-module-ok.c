// Public NeverSight/testbins xcpt4 ARM64. Check the two saved pointers on both paths.
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
static volatile int mode,filtered,called;
static uint32_t *first;
#define TEST_EXCEPTION 0xE0467701u
static __declspec(noinline) uint64_t sub_140001420(void) {
    ++called;
    if (mode!=0) RaiseException(TEST_EXCEPTION,0,0,0);
    return 0;
}
static __declspec(noinline) uint64_t sub_1400033A4(void) {
    ++filtered;
    if (mode==4) *first=2;
    return 1;
}
static inline __attribute__((always_inline, unused)) uint64_t neverd_aarch64_load_u64_lsl0(uint64_t base, uint64_t index) {
    return ({ const uint64_t __memory_base_input = (uint64_t)(base); const uint64_t __memory_index_input = (uint64_t)(index); register uint64_t __memory_value __asm__("x17"); register uint64_t __memory_base __asm__("x16") = __memory_base_input; register uint64_t __memory_index __asm__("x15") = __memory_index_input; __asm__ volatile(".inst %c3" : "=&r"(__memory_value) : "r"(__memory_base), "r"(__memory_index), "i"(4168051217) : "memory"); __memory_value; });
}
int64_t sub_140003418(int64_t arg0, void* arg1) {
    int64_t v0;
    int64_t v10_0;

    v0 = neverd_aarch64_load_u64_lsl0((uint64_t)((uintptr_t)arg1), (uint64_t)(-16));
    v10_0 = *(uint32_t *)v0;
    *(int32_t *)v0 = (uint32_t)v10_0 + 1;
    if ((int32_t)v10_0) {
        return 0;
    }
    sub_1400033A4();
    return 1;
}
__declspec(noinline) int64_t sub_1400033C0(int64_t arg0, void* arg1) {
    _Alignas(16) struct frame_1400033C0 {
        int64_t var_m30;
        int64_t var_m28;
        uint8_t gap10[16];
        uint64_t var_m10;
        uint8_t gap28[24];
    } stack_storage;
    int32_t seh_exception_code;
    int64_t t10_4;
    uint32_t t8_2;
    uint32_t t8_6;
    int64_t v3;

    /* unstructured SEH region [0x1400033C0, 0x140003418): dispatch is supplied by the image's exception runtime.
     * except: filter @ 0x140003418, handler @ 0x1400033F4, state=-1, status=complete, continuation @ 0x1400033F4
     */
    {
        t8_2 = *(uint32_t *)arg1;
        stack_storage.var_m30 = arg0;
        stack_storage.var_m28 = (uintptr_t)arg1;
        *(int32_t *)arg1 = t8_2 + 1;
        uintptr_t captured[2]={(uintptr_t)stack_storage.var_m30,(uintptr_t)stack_storage.var_m28};
        __try {
            sub_140001420();
        } __except(sub_140003418((uintptr_t)GetExceptionInformation(),captured+2)) {
            seh_exception_code=GetExceptionCode();
            goto L_1400033F4;
        }
        v3 = arg0;
        return v3;
L_1400033F4:
        ;
        if (*(int32_t *)(stack_storage.var_m30) == 2) {
            v3 = (uint32_t)seh_exception_code;
            return v3;
        }
        t10_4 = stack_storage.var_m28;
        t8_6 = *(uint32_t *)t10_4;
        *(int32_t *)t10_4 = t8_6 + 1;
        v3 = (uint32_t)seh_exception_code;
        return v3;
    }
}

__declspec(noinline) static int trial(unsigned m,unsigned j) {
    static uint32_t a,b;
    uint64_t ret=0; unsigned code=0;
    uint32_t seed=j%3==0?0xffffffffu:j*271;
    first=&a;mode=m;filtered=0;called=0;
    a=m==2?j+1:0;
    b=seed;
    __try {
        ret=sub_1400033C0((uintptr_t)&a,m==3?(void*)0:(void*)&b);
    } __except(EXCEPTION_EXECUTE_HANDLER) {
        code=GetExceptionCode();
    }
    uint32_t expected_a=m==0||m==3?0:m==1?1:m==2?j+2:2;
    uint32_t expected_b=seed+(m!=3)+(m==1);
    unsigned expected_code=m==3?0xc0000005u:m==2?TEST_EXCEPTION:0;
    uint64_t expected_ret=m==0?(uintptr_t)&a:m==1||m==4?TEST_EXCEPTION:0;
    if (code!=expected_code || ret!=expected_ret || a!=expected_a || b!=expected_b ||
        called!=(m!=3) || filtered!=(m==1||m==4)) {
        printf("m=%u j=%u code=%x ret=%llx a=%u b=%u called=%d filtered=%d\n",m,j,code,(unsigned long long)ret,a,b,called,filtered);
        return 1;
    }
    return 0;
}
int main(void) {
    for(unsigned m=0;m<5;++m)
        for(unsigned j=0;j<32;++j)
            if(trial(m,j))return 2;
    puts("OK 160"); return 0;
}
