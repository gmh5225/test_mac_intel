// Public NeverSight/testbins xcpt4 ARM64. Check the two saved pointers on both paths.
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
static volatile int mode,filtered,called;
static uint32_t *first;
#define TEST_EXCEPTION 0xE0467701u
static __declspec(noinline) uint64_t sub_140001420(uint64_t a,uint64_t b,uint64_t c) {
    ++called;
    if (mode!=0) RaiseException(TEST_EXCEPTION,0,0,0);
    return 0;
}
static __declspec(noinline) uint64_t sub_140003388(void) {
    ++filtered;
    if (mode==4) *first=2;
    return 1;
}
static inline __attribute__((always_inline, unused)) uint64_t neverd_aarch64_load_u64_lsl0(uint64_t base, uint64_t index) {
    return ({ const uint64_t __memory_base_input = (uint64_t)(base); const uint64_t __memory_index_input = (uint64_t)(index); register uint64_t __memory_value __asm__("x17"); register uint64_t __memory_base __asm__("x16") = __memory_base_input; register uint64_t __memory_index __asm__("x15") = __memory_index_input; __asm__ volatile(".inst %c3" : "=&r"(__memory_value) : "r"(__memory_base), "r"(__memory_index), "i"(4168051217) : "memory"); __memory_value; });
}
uint64_t sub_1400033FC(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t address_load1;
    uint32_t ld2;
    uint64_t X10_v3;
    uint64_t t3_1_v224;
    uint64_t t3_1_v255;
    uint64_t call6;
    uint64_t t3_1_v337;
    uint64_t t3_1_v368;
    uint64_t X109;
    uint64_t t3_110;
    _Alignas(16) uint8_t frame0[112];

    v0 = __builtin_return_address(0);
    t3_110 = (uint64_t)(uintptr_t)(&frame0);
    *(uint64_t *)(uintptr_t)(&frame0) = (uint64_t)v0;
    address_load1 = neverd_aarch64_load_u64_lsl0((uint64_t)((uint64_t)(void*)(uint64_t)arg1), (uint64_t)(-16));
    ld2 = *(uint32_t *)((void*)address_load1);
    X109 = (uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uint32_t)(ld2))) + 1)));
    X10_v3 = X109;
    *(uint32_t *)((void*)address_load1) = (uint32_t)(X10_v3);
    if (!((uint32_t)((uint64_t)((uint32_t)(ld2))))) {
        call6 = sub_140003388();
        t3_1_v337 = t3_110;
        t3_1_v368 = t3_110;
        return 1;
    }
    t3_1_v224 = t3_110;
    t3_1_v255 = t3_110;
    return 0;
}
__declspec(noinline) uint64_t sub_1400033A4(uint64_t arg0, void* arg1) {
    void* v0;
    uint64_t v1;
    uint32_t ld2;
    uint64_t X0_1_04;
    uint64_t ld645;
    uint64_t zext696;
    uint64_t ld747;
    uint32_t ld768;
    uint64_t ld859;
    uint32_t ld8710;
    uint32_t v11;
    _Alignas(16) uint8_t frame0[128];

L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    v1 = (uint64_t)arg1;
    *(uint64_t *)((char*)&frame0 + 24) = (uint64_t)v0;
    ld2 = *(uint32_t *)((void*)v1);
    *(uint64_t *)(uintptr_t)(&frame0) = arg0;
    *(uint64_t *)((char*)&frame0 + 8) = v1;
    *(uint32_t *)((void*)v1) = (ld2 + 1);
    goto L_bb_1;
L_bb_1:
    __try {
        sub_140001420((uint64_t)(void*)arg0, (uint64_t)(void*)v1, -2);
        goto L_bb_1_seh_cont;
L_bb_1_seh_cont:
        X0_1_04 = arg0;
        goto L_bb_2;
    } __except (sub_1400033FC((uint64_t)GetExceptionInformation(), (void *)((char *)&frame0 + 16))) {
        v11 = GetExceptionCode();
        goto L_bb_4;
    }
L_seh_try_begin_0_1:
    X0_1_04 = zext696;
    goto L_bb_2;
L_seh_try_begin_0_2:
    X0_1_04 = zext696;
    goto L_bb_2;
L_bb_2:
    __try {
        ld645 = *((uint64_t volatile*)(((char*)&frame0 + 24)));
        goto L_bb_3;
    } __except (sub_1400033FC((uint64_t)GetExceptionInformation(), (void *)((char *)&frame0 + 16))) {
        v11 = GetExceptionCode();
        goto L_bb_4;
    }
L_bb_3:
    return X0_1_04;
L_bb_4:
    zext696 = (uint64_t)((uint32_t)(v11));
    ld747 = *(uint64_t *)(uintptr_t)(&frame0);
    ld768 = *(uint32_t *)((void*)ld747);
    if (((uint8_t)(((unsigned)ld768 == 2)) != (uint8_t)(0))) {
        goto L_seh_try_begin_0_1;
    } else {
        goto L_bb_5;
    }
L_bb_5:
    ld859 = *(uint64_t *)((char*)&frame0 + 8);
    ld8710 = *(uint32_t *)((void*)ld859);
    *(uint32_t *)((void*)ld859) = (ld8710 + 1);
    goto L_seh_try_begin_0_2;
}

__declspec(noinline) static int trial(unsigned m,unsigned j) {
    static uint32_t a,b;
    uint64_t ret=0; unsigned code=0;
    uint32_t seed=j%3==0?0xffffffffu:j*271;
    first=&a;mode=m;filtered=0;called=0;
    a=m==2?j+1:0;
    b=seed;
    __try {
        ret=sub_1400033A4((uintptr_t)&a,m==3?(void*)0:(void*)&b);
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
