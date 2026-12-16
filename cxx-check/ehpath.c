// Public NeverSight/testbins MIT. Generated HighC assignments with controlled branch inputs.
#include <stdint.h>
#ifdef LOCAL
int printf(const char*,...);
void __stdcall RaiseException(unsigned long,unsigned long,unsigned long,const unsigned long*);
unsigned long _exception_code(void);
#define GetExceptionCode _exception_code
#define EXCEPTION_EXECUTE_HANDLER 1
#else
#include <windows.h>
#include <stdio.h>
#if !defined(__clang__)
#define __typeof__(expr) unsigned long
#endif
#endif
#define ATTR __declspec(noinline)
static volatile int observed,called,arguments,branch;
static uint32_t expected;
static void *volatile _imp__puts,*volatile _imp___controlfp_s;
static struct { uint32_t b[1024]; } storage;
static uint8_t g_404000_bytes[4096];
#define RAISE(n) RaiseException((n),0,0,0)
static ATTR void change(int n) {if (branch==n) RAISE(0x4123);}
static ATTR void step(void){change(1);}
static ATTR void trigger(unsigned long n,unsigned long f,unsigned long c,const void *v){
  arguments+=(n==0x4001 && f==0 && c==0 && !v);
  ++called; RAISE(n);
}
static int64_t mul32(uint32_t a,int32_t b,uint32_t c,int32_t d){
  return (((uint64_t)(uint32_t)b<<32)|a)*(((uint64_t)(uint32_t)d<<32)|c);
}
static ATTR uint32_t act(int id,uint32_t a,uint32_t b,uint32_t c){
  ++called;
  observed=id;
  if(a==expected && b==0x1274 && c==0x8001F) ++arguments;
  return 0;
}
static ATTR uint32_t text(int id,const char *p){
  ++called;
  observed=id;
  if(p[0]=='P' && p[5]=='D' && p[6]=='.' && !p[7]) ++arguments;
  return 0;
}

static ATTR uint32_t fp0(uint32_t a,uint32_t b,uint32_t c){return act(0,a,b,c);}
static ATTR uint32_t p0(const char*p){return text(0,p);}
static ATTR uint32_t fp1(uint32_t a,uint32_t b,uint32_t c){return act(1,a,b,c);}
static ATTR uint32_t p1(const char*p){return text(1,p);}
static ATTR uint32_t fp2(uint32_t a,uint32_t b,uint32_t c){return act(2,a,b,c);}
static ATTR uint32_t p2(const char*p){return text(2,p);}
static ATTR uint32_t fp3(uint32_t a,uint32_t b,uint32_t c){return act(3,a,b,c);}
static ATTR uint32_t p3(const char*p){return text(3,p);}
ATTR static int site_0(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t18_12;
int32_t t18_17;
int32_t v7;
_imp__puts=(void*)&p0;
t18_12 = (int32_t)_imp__puts;
__try {
_imp__puts=(void*)&p1;
change(1);
v7 = t18_12;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t18_17 = (int32_t)_imp__puts;
v7 = t18_17;
}
_imp__puts=(void*)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#define g_403000_bytes image_1
ATTR static int site_1(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t18_12;
int32_t t18_17;
int32_t v7;
static struct { uint8_t b[4096]; } g_403000_bytes;
*(uint32_t*)&g_403000_bytes.b[184]=(uintptr_t)&p0;
t18_12 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[184]);
__try {
*(uint32_t*)&g_403000_bytes.b[184]=(uintptr_t)&p1;
change(1);
v7 = t18_12;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t18_17 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[184]);
v7 = t18_17;
}
*(uint32_t*)&g_403000_bytes.b[184]=(uintptr_t)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_403000_bytes
ATTR static int site_2(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t18_12;
int32_t t18_17;
int32_t v7;
_imp__puts=(void*)&p0;
t18_12 = (int32_t)_imp__puts;
__try {
_imp__puts=(void*)&p1;
change(1);
v7 = t18_12;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t18_17 = (int32_t)_imp__puts;
v7 = t18_17;
}
_imp__puts=(void*)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#define g_403000_bytes image_3
ATTR static int site_3(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t18_12;
int32_t t18_17;
int32_t v7;
static struct { uint8_t b[4096]; } g_403000_bytes;
*(uint32_t*)&g_403000_bytes.b[184]=(uintptr_t)&p0;
t18_12 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[184]);
__try {
*(uint32_t*)&g_403000_bytes.b[184]=(uintptr_t)&p1;
change(1);
v7 = t18_12;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t18_17 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[184]);
v7 = t18_17;
}
*(uint32_t*)&g_403000_bytes.b[184]=(uintptr_t)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_403000_bytes
ATTR static int site_4(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t74_330;
int32_t t74_335;
int32_t t74_338;
int32_t t74_339;
int32_t v725;
int32_t v729;
    struct frame_401530 {
        uint8_t gap0[12];
        int32_t var_m114;
        int32_t var_m110;
        uint32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        int64_t var_mF8;
        uint8_t var_mF0[16];
        uint64_t var_mE0;
        uint8_t gap48[40];
        uint32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        int32_t var_mA4;
        int32_t var_mA0;
        int32_t var_m9C;
        int32_t var_m98;
        int32_t var_m94;
        int32_t var_m90;
        uint8_t gap94[8];
        int32_t var_m84;
        uint8_t gapA0[8];
        uint32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        int32_t var_m60;
        int32_t var_m5C;
        int32_t var_m58;
        int32_t var_m54;
        uint32_t var_m50;
        uint32_t var_m4C;
        uint8_t var_m48[64];
        int32_t var_m8;
        uint8_t gap11C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m60;
t74_339 = 0x1274;
_imp___controlfp_s=(void*)&fp0;
t74_330 = (int32_t)_imp___controlfp_s;
__try {
_imp___controlfp_s=(void*)&fp2;
change(2);
__try {
_imp___controlfp_s=(void*)&fp1;
change(1);
v725 = t74_330;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t74_335 = (int32_t)_imp___controlfp_s;
v725 = t74_335;
}
v729 = v725;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t74_338 = (int32_t)_imp___controlfp_s;
v729 = t74_338;
}
_imp___controlfp_s=(void*)&fp3;
((uint32_t (*)())(uintptr_t)(v729))((uintptr_t)&stack_storage->var_m60, t74_339, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#define g_407000_bytes image_5
ATTR static int site_5(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t74_330;
int32_t t74_335;
int32_t t74_338;
int32_t t74_339;
int32_t v725;
int32_t v729;
static struct { uint8_t b[4096]; } g_407000_bytes;
    struct frame_401530 {
        uint8_t gap0[12];
        int32_t var_m114;
        int32_t var_m110;
        uint32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        int64_t var_mF8;
        uint8_t var_mF0[16];
        uint64_t var_mE0;
        uint8_t gap48[40];
        uint32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        int32_t var_mA4;
        int32_t var_mA0;
        int32_t var_m9C;
        int32_t var_m98;
        int32_t var_m94;
        int32_t var_m90;
        uint8_t gap94[8];
        int32_t var_m84;
        uint8_t gapA0[8];
        uint32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        int32_t var_m60;
        int32_t var_m5C;
        int32_t var_m58;
        int32_t var_m54;
        uint32_t var_m50;
        uint32_t var_m4C;
        uint8_t var_m48[64];
        int32_t var_m8;
        uint8_t gap11C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m60;
t74_339 = 0x1274;
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp0;
t74_330 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
__try {
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp2;
change(2);
__try {
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp1;
change(1);
v725 = t74_330;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t74_335 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
v725 = t74_335;
}
v729 = v725;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t74_338 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
v729 = t74_338;
}
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp3;
((uint32_t (*)())(uintptr_t)(v729))((uintptr_t)&stack_storage->var_m60, t74_339, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_407000_bytes
ATTR static int site_6(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t74_330;
int32_t t74_335;
int32_t t74_338;
int32_t t74_339;
int32_t v725;
int32_t v729;
    struct frame_401530 {
        uint8_t gap0[12];
        int32_t var_m114;
        int32_t var_m110;
        uint32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        int64_t var_mF8;
        uint8_t var_mF0[16];
        uint64_t var_mE0;
        uint8_t gap48[40];
        uint32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        int32_t var_mA4;
        int32_t var_mA0;
        int32_t var_m9C;
        int32_t var_m98;
        int32_t var_m94;
        int32_t var_m90;
        uint8_t gap94[8];
        int32_t var_m84;
        uint8_t gapA0[8];
        uint32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        int32_t var_m60;
        int32_t var_m5C;
        int32_t var_m58;
        int32_t var_m54;
        uint32_t var_m50;
        uint32_t var_m4C;
        uint8_t var_m48[64];
        int32_t var_m8;
        uint8_t gap11C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m60;
t74_339 = 0x1274;
_imp___controlfp_s=(void*)&fp0;
t74_330 = (int32_t)_imp___controlfp_s;
__try {
_imp___controlfp_s=(void*)&fp2;
change(2);
__try {
_imp___controlfp_s=(void*)&fp1;
change(1);
v725 = t74_330;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t74_335 = (int32_t)_imp___controlfp_s;
v725 = t74_335;
}
v729 = v725;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t74_338 = (int32_t)_imp___controlfp_s;
v729 = t74_338;
}
_imp___controlfp_s=(void*)&fp3;
((uint32_t (*)())(uintptr_t)(v729))((uintptr_t)&stack_storage->var_m60, t74_339, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#define g_407000_bytes image_7
ATTR static int site_7(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t74_330;
int32_t t74_335;
int32_t t74_338;
int32_t t74_339;
int32_t v725;
int32_t v729;
static struct { uint8_t b[4096]; } g_407000_bytes;
    struct frame_401530 {
        uint8_t gap0[12];
        int32_t var_m114;
        int32_t var_m110;
        uint32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        int64_t var_mF8;
        uint8_t var_mF0[16];
        uint64_t var_mE0;
        uint8_t gap48[40];
        uint32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        int32_t var_mA4;
        int32_t var_mA0;
        int32_t var_m9C;
        int32_t var_m98;
        int32_t var_m94;
        int32_t var_m90;
        uint8_t gap94[8];
        int32_t var_m84;
        uint8_t gapA0[8];
        uint32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        int32_t var_m60;
        int32_t var_m5C;
        int32_t var_m58;
        int32_t var_m54;
        uint32_t var_m50;
        uint32_t var_m4C;
        uint8_t var_m48[64];
        int32_t var_m8;
        uint8_t gap11C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m60;
t74_339 = 0x1274;
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp0;
t74_330 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
__try {
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp2;
change(2);
__try {
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp1;
change(1);
v725 = t74_330;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t74_335 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
v725 = t74_335;
}
v729 = v725;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t74_338 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
v729 = t74_338;
}
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp3;
((uint32_t (*)())(uintptr_t)(v729))((uintptr_t)&stack_storage->var_m60, t74_339, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_407000_bytes
static int32_t dword_4043E8_8;
static int8_t byte_404070_8;
static int32_t dword_4043EC_8;
#define dword_4043E8 dword_4043E8_8
#define byte_404070 byte_404070_8
#define dword_4043EC dword_4043EC_8
#define sub_401180 original_8
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401000 step
#define sub_401450 mul32
void sub_401180(void) {
    uint32_t var_m30;
    uint32_t var_m2C;
    uint32_t var_m28;
    int64_t t53;

    __try {
        sub_401000();
    } __finally {
        /* finally handler @ 0x4011BD */
        if (byte_404070) {
            __debugbreak();
        }
        t53 = sub_401450(dword_4043E8, dword_4043EC, 0xD, 0);
        dword_4043E8 = t53;
        dword_4043EC = (int32_t)((uint64_t)t53 >> 32);
        var_m28 = 0;
        var_m2C = 0;
        var_m30 = 0;
        RaiseException(0x4001, var_m30, var_m2C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m28);
    }
    return;
}
#undef dword_4043E8
#undef byte_404070
#undef dword_4043EC
#undef sub_401180
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401000
#undef sub_401450
ATTR static int site_8(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_8(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
#define sub_401180 original_9
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401000 step
#define sub_401450 mul32
void sub_401180(void) {
    int32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    int32_t t22_2;
    int32_t t22_3;
    int8_t t27_1;
    int64_t t53;

    __try {
        sub_401000();
    } __finally {
        /* finally handler @ 0x4011BD */
        t27_1 = *(int8_t *)(uintptr_t)(&g_404000_bytes[112]);
        if (t27_1) {
            __debugbreak();
        }
        var_m18 = 0;
        var_m1C = 0xD;
        t22_2 = *(int32_t *)(uintptr_t)(&g_404000_bytes[1004]);
        var_m20 = t22_2;
        t22_3 = *(int32_t *)(uintptr_t)(&g_404000_bytes[1000]);
        t53 = sub_401450(t22_3, t22_2, 0xD, 0);
        *(int32_t *)(uintptr_t)(&g_404000_bytes[1000]) = t53;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[1004]) = (int32_t)((uint64_t)t53 >> 32);
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        _imp__RaiseException(0x4001, var_m20, var_m1C, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef sub_401180
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401000
#undef sub_401450
ATTR static int site_9(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_9(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
static int32_t dword_4043E8_10;
static int8_t byte_404070_10;
static int32_t dword_4043EC_10;
#define dword_4043E8 dword_4043E8_10
#define byte_404070 byte_404070_10
#define dword_4043EC dword_4043EC_10
#define sub_401180 original_10
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401000 step
#define sub_401450 mul32
void sub_401180(void) {
    uint32_t var_m30;
    uint32_t var_m2C;
    uint32_t var_m28;
    int64_t t53;

    __try {
        sub_401000();
    } __finally {
        /* finally handler @ 0x4011BD */
        if (byte_404070) {
            __debugbreak();
        }
        t53 = sub_401450(dword_4043E8, dword_4043EC, 0xD, 0);
        dword_4043E8 = t53;
        dword_4043EC = (int32_t)((uint64_t)t53 >> 32);
        var_m28 = 0;
        var_m2C = 0;
        var_m30 = 0;
        RaiseException(0x4001, var_m30, var_m2C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m28);
    }
    return;
}
#undef dword_4043E8
#undef byte_404070
#undef dword_4043EC
#undef sub_401180
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401000
#undef sub_401450
ATTR static int site_10(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_10(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
#define sub_401180 original_11
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401000 step
#define sub_401450 mul32
void sub_401180(void) {
    int32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    int32_t t22_2;
    int32_t t22_3;
    int8_t t27_1;
    int64_t t53;

    __try {
        sub_401000();
    } __finally {
        /* finally handler @ 0x4011BD */
        t27_1 = *(int8_t *)(uintptr_t)(&g_404000_bytes[112]);
        if (t27_1) {
            __debugbreak();
        }
        var_m18 = 0;
        var_m1C = 0xD;
        t22_2 = *(int32_t *)(uintptr_t)(&g_404000_bytes[1004]);
        var_m20 = t22_2;
        t22_3 = *(int32_t *)(uintptr_t)(&g_404000_bytes[1000]);
        t53 = sub_401450(t22_3, t22_2, 0xD, 0);
        *(int32_t *)(uintptr_t)(&g_404000_bytes[1000]) = t53;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[1004]) = (int32_t)((uint64_t)t53 >> 32);
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        _imp__RaiseException(0x4001, var_m20, var_m1C, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef sub_401180
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401000
#undef sub_401450
ATTR static int site_11(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_11(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
static int8_t byte_404020_12;
static int32_t dword_404394_12;
static int32_t dword_404390_12;
#define byte_404020 byte_404020_12
#define dword_404394 dword_404394_12
#define dword_404390 dword_404390_12
#define sub_401040 original_12
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401110 step
void sub_401040(void) {
    uint32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    uint32_t t14_2;
    uint64_t t40_1;

    __try {
        sub_401110();
    } __finally {
        /* finally handler @ 0x40108C */
        if (byte_404020) {
            __debugbreak();
        }
        t14_2 = dword_404394;
        t40_1 = (uint64_t)(uint32_t)dword_404390 * 0xD;
        dword_404390 = t40_1;
        dword_404394 = t14_2 * 0xD + (uint32_t)((int32_t)((uint64_t)t40_1 >> 32));
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        RaiseException(0x4001, var_m20, var_m1C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef byte_404020
#undef dword_404394
#undef dword_404390
#undef sub_401040
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401110
ATTR static int site_12(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_12(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
#define sub_401040 original_13
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401110 step
void sub_401040(void) {
    uint32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    uint32_t t14_2;
    uint32_t t14_3;
    int8_t t19_1;
    uint64_t t40_1;

    __try {
        sub_401110();
    } __finally {
        /* finally handler @ 0x40108C */
        t19_1 = *(int8_t *)(uintptr_t)(&g_404000_bytes[32]);
        if (t19_1) {
            __debugbreak();
        }
        t14_2 = *(uint32_t *)(uintptr_t)(&g_404000_bytes[916]);
        t14_3 = *(uint32_t *)(uintptr_t)(&g_404000_bytes[912]);
        t40_1 = (uint64_t)t14_3 * 0xD;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[912]) = t40_1;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[916]) = t14_2 * 0xD + (uint32_t)((int32_t)((uint64_t)t40_1 >> 32));
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        RaiseException(0x4001, var_m20, var_m1C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef sub_401040
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401110
ATTR static int site_13(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_13(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
static int8_t byte_404020_14;
static int32_t dword_404394_14;
static int32_t dword_404390_14;
#define byte_404020 byte_404020_14
#define dword_404394 dword_404394_14
#define dword_404390 dword_404390_14
#define sub_401040 original_14
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401110 step
void sub_401040(void) {
    uint32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    uint32_t t14_2;
    uint64_t t40_1;

    __try {
        sub_401110();
    } __finally {
        /* finally handler @ 0x40108C */
        if (byte_404020) {
            __debugbreak();
        }
        t14_2 = dword_404394;
        t40_1 = (uint64_t)(uint32_t)dword_404390 * 0xD;
        dword_404390 = t40_1;
        dword_404394 = t14_2 * 0xD + (uint32_t)((int32_t)((uint64_t)t40_1 >> 32));
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        RaiseException(0x4001, var_m20, var_m1C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef byte_404020
#undef dword_404394
#undef dword_404390
#undef sub_401040
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401110
ATTR static int site_14(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_14(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
#define sub_401040 original_15
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401110 step
void sub_401040(void) {
    uint32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    uint32_t t14_2;
    uint32_t t14_3;
    int8_t t19_1;
    uint64_t t40_1;

    __try {
        sub_401110();
    } __finally {
        /* finally handler @ 0x40108C */
        t19_1 = *(int8_t *)(uintptr_t)(&g_404000_bytes[32]);
        if (t19_1) {
            __debugbreak();
        }
        t14_2 = *(uint32_t *)(uintptr_t)(&g_404000_bytes[916]);
        t14_3 = *(uint32_t *)(uintptr_t)(&g_404000_bytes[912]);
        t40_1 = (uint64_t)t14_3 * 0xD;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[912]) = t40_1;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[916]) = t14_2 * 0xD + (uint32_t)((int32_t)((uint64_t)t40_1 >> 32));
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        RaiseException(0x4001, var_m20, var_m1C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef sub_401040
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401110
ATTR static int site_15(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_15(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
ATTR static int site_16(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t17_14;
int32_t t17_9;
int32_t v7;
_imp__puts=(void*)&p0;
t17_9 = (int32_t)_imp__puts;
__try {
_imp__puts=(void*)&p1;
change(1);
v7 = t17_9;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t17_14 = (int32_t)_imp__puts;
v7 = t17_14;
}
_imp__puts=(void*)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#define g_403000_bytes image_17
ATTR static int site_17(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t17_14;
int32_t t17_9;
int32_t v7;
static struct { uint8_t b[4096]; } g_403000_bytes;
*(uint32_t*)&g_403000_bytes.b[188]=(uintptr_t)&p0;
t17_9 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[188]);
__try {
*(uint32_t*)&g_403000_bytes.b[188]=(uintptr_t)&p1;
change(1);
v7 = t17_9;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t17_14 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[188]);
v7 = t17_14;
}
*(uint32_t*)&g_403000_bytes.b[188]=(uintptr_t)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_403000_bytes
ATTR static int site_18(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t17_14;
int32_t t17_9;
int32_t v7;
_imp__puts=(void*)&p0;
t17_9 = (int32_t)_imp__puts;
__try {
_imp__puts=(void*)&p1;
change(1);
v7 = t17_9;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t17_14 = (int32_t)_imp__puts;
v7 = t17_14;
}
_imp__puts=(void*)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#define g_403000_bytes image_19
ATTR static int site_19(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t17_14;
int32_t t17_9;
int32_t v7;
static struct { uint8_t b[4096]; } g_403000_bytes;
*(uint32_t*)&g_403000_bytes.b[188]=(uintptr_t)&p0;
t17_9 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[188]);
__try {
*(uint32_t*)&g_403000_bytes.b[188]=(uintptr_t)&p1;
change(1);
v7 = t17_9;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t17_14 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[188]);
v7 = t17_14;
}
*(uint32_t*)&g_403000_bytes.b[188]=(uintptr_t)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_403000_bytes
ATTR static int site_20(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t57_327;
int32_t t57_332;
int32_t t57_335;
int32_t t57_336;
int32_t v719;
int32_t v723;
    struct frame_4014B0 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[12];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        uint32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014B0) + 15];
    struct frame_4014B0 *const stack_storage = (struct frame_4014B0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014B0 __neverd_frame;
    struct frame_4014B0 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t57_336 = 0x1274;
_imp___controlfp_s=(void*)&fp0;
t57_327 = (int32_t)_imp___controlfp_s;
__try {
_imp___controlfp_s=(void*)&fp2;
change(2);
__try {
_imp___controlfp_s=(void*)&fp1;
change(1);
v719 = t57_327;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_332 = (int32_t)_imp___controlfp_s;
v719 = t57_332;
}
v723 = v719;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_335 = (int32_t)_imp___controlfp_s;
v723 = t57_335;
}
_imp___controlfp_s=(void*)&fp3;
((uint32_t (*)())(uintptr_t)(v723))((uintptr_t)&stack_storage->var_m1C, t57_336, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#define g_407000_bytes image_21
ATTR static int site_21(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t57_327;
int32_t t57_332;
int32_t t57_335;
int32_t t57_336;
int32_t v719;
int32_t v723;
static struct { uint8_t b[4096]; } g_407000_bytes;
    struct frame_4014B0 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[12];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        uint32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014B0) + 15];
    struct frame_4014B0 *const stack_storage = (struct frame_4014B0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014B0 __neverd_frame;
    struct frame_4014B0 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t57_336 = 0x1274;
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp0;
t57_327 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
__try {
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp2;
change(2);
__try {
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp1;
change(1);
v719 = t57_327;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_332 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
v719 = t57_332;
}
v723 = v719;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_335 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
v723 = t57_335;
}
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp3;
((uint32_t (*)())(uintptr_t)(v723))((uintptr_t)&stack_storage->var_m1C, t57_336, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_407000_bytes
ATTR static int site_22(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t57_327;
int32_t t57_332;
int32_t t57_335;
int32_t t57_336;
int32_t v719;
int32_t v723;
    struct frame_4014B0 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[12];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        uint32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014B0) + 15];
    struct frame_4014B0 *const stack_storage = (struct frame_4014B0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014B0 __neverd_frame;
    struct frame_4014B0 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t57_336 = 0x1274;
_imp___controlfp_s=(void*)&fp0;
t57_327 = (int32_t)_imp___controlfp_s;
__try {
_imp___controlfp_s=(void*)&fp2;
change(2);
__try {
_imp___controlfp_s=(void*)&fp1;
change(1);
v719 = t57_327;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_332 = (int32_t)_imp___controlfp_s;
v719 = t57_332;
}
v723 = v719;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_335 = (int32_t)_imp___controlfp_s;
v723 = t57_335;
}
_imp___controlfp_s=(void*)&fp3;
((uint32_t (*)())(uintptr_t)(v723))((uintptr_t)&stack_storage->var_m1C, t57_336, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#define g_407000_bytes image_23
ATTR static int site_23(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t57_327;
int32_t t57_332;
int32_t t57_335;
int32_t t57_336;
int32_t v719;
int32_t v723;
static struct { uint8_t b[4096]; } g_407000_bytes;
    struct frame_4014B0 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[12];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        uint32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014B0) + 15];
    struct frame_4014B0 *const stack_storage = (struct frame_4014B0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014B0 __neverd_frame;
    struct frame_4014B0 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t57_336 = 0x1274;
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp0;
t57_327 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
__try {
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp2;
change(2);
__try {
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp1;
change(1);
v719 = t57_327;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_332 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
v719 = t57_332;
}
v723 = v719;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_335 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
v723 = t57_335;
}
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp3;
((uint32_t (*)())(uintptr_t)(v723))((uintptr_t)&stack_storage->var_m1C, t57_336, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_407000_bytes
ATTR static int site_24(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t18_11;
int32_t t18_16;
int32_t v7;
_imp__puts=(void*)&p0;
t18_11 = (int32_t)_imp__puts;
__try {
_imp__puts=(void*)&p1;
change(1);
v7 = t18_11;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t18_16 = (int32_t)_imp__puts;
v7 = t18_16;
}
_imp__puts=(void*)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#define g_403000_bytes image_25
ATTR static int site_25(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t18_11;
int32_t t18_16;
int32_t v7;
static struct { uint8_t b[4096]; } g_403000_bytes;
*(uint32_t*)&g_403000_bytes.b[168]=(uintptr_t)&p0;
t18_11 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[168]);
__try {
*(uint32_t*)&g_403000_bytes.b[168]=(uintptr_t)&p1;
change(1);
v7 = t18_11;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t18_16 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[168]);
v7 = t18_16;
}
*(uint32_t*)&g_403000_bytes.b[168]=(uintptr_t)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_403000_bytes
ATTR static int site_26(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t18_11;
int32_t t18_16;
int32_t v7;
_imp__puts=(void*)&p0;
t18_11 = (int32_t)_imp__puts;
__try {
_imp__puts=(void*)&p1;
change(1);
v7 = t18_11;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t18_16 = (int32_t)_imp__puts;
v7 = t18_16;
}
_imp__puts=(void*)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#define g_403000_bytes image_27
ATTR static int site_27(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t18_11;
int32_t t18_16;
int32_t v7;
static struct { uint8_t b[4096]; } g_403000_bytes;
*(uint32_t*)&g_403000_bytes.b[168]=(uintptr_t)&p0;
t18_11 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[168]);
__try {
*(uint32_t*)&g_403000_bytes.b[168]=(uintptr_t)&p1;
change(1);
v7 = t18_11;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t18_16 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[168]);
v7 = t18_16;
}
*(uint32_t*)&g_403000_bytes.b[168]=(uintptr_t)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_403000_bytes
ATTR static int site_28(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t57_330;
int32_t t57_335;
int32_t t57_338;
int32_t t57_339;
int32_t v723;
int32_t v727;
    struct frame_401530 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[16];
        uint8_t var_mD8[64];
        uint64_t var_m98;
        uint8_t gap80[12];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[36];
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t57_339 = 0x1274;
_imp___controlfp_s=(void*)&fp0;
t57_330 = (int32_t)_imp___controlfp_s;
__try {
_imp___controlfp_s=(void*)&fp2;
change(2);
__try {
_imp___controlfp_s=(void*)&fp1;
change(1);
v723 = t57_330;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_335 = (int32_t)_imp___controlfp_s;
v723 = t57_335;
}
v727 = v723;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_338 = (int32_t)_imp___controlfp_s;
v727 = t57_338;
}
_imp___controlfp_s=(void*)&fp3;
((uint32_t (*)())(uintptr_t)(v727))((uintptr_t)&stack_storage->var_m1C, t57_339, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#define g_407000_bytes image_29
ATTR static int site_29(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t57_330;
int32_t t57_335;
int32_t t57_338;
int32_t t57_339;
int32_t v723;
int32_t v727;
static struct { uint8_t b[4096]; } g_407000_bytes;
    struct frame_401530 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[16];
        uint8_t var_mD8[64];
        uint64_t var_m98;
        uint8_t gap80[12];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[36];
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t57_339 = 0x1274;
*(uint32_t*)&g_407000_bytes.b[184]=(uintptr_t)&fp0;
t57_330 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[184]);
__try {
*(uint32_t*)&g_407000_bytes.b[184]=(uintptr_t)&fp2;
change(2);
__try {
*(uint32_t*)&g_407000_bytes.b[184]=(uintptr_t)&fp1;
change(1);
v723 = t57_330;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_335 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[184]);
v723 = t57_335;
}
v727 = v723;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_338 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[184]);
v727 = t57_338;
}
*(uint32_t*)&g_407000_bytes.b[184]=(uintptr_t)&fp3;
((uint32_t (*)())(uintptr_t)(v727))((uintptr_t)&stack_storage->var_m1C, t57_339, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_407000_bytes
ATTR static int site_30(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t57_330;
int32_t t57_335;
int32_t t57_338;
int32_t t57_339;
int32_t v723;
int32_t v727;
    struct frame_401530 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[16];
        uint8_t var_mD8[64];
        uint64_t var_m98;
        uint8_t gap80[12];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[36];
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t57_339 = 0x1274;
_imp___controlfp_s=(void*)&fp0;
t57_330 = (int32_t)_imp___controlfp_s;
__try {
_imp___controlfp_s=(void*)&fp2;
change(2);
__try {
_imp___controlfp_s=(void*)&fp1;
change(1);
v723 = t57_330;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_335 = (int32_t)_imp___controlfp_s;
v723 = t57_335;
}
v727 = v723;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_338 = (int32_t)_imp___controlfp_s;
v727 = t57_338;
}
_imp___controlfp_s=(void*)&fp3;
((uint32_t (*)())(uintptr_t)(v727))((uintptr_t)&stack_storage->var_m1C, t57_339, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#define g_407000_bytes image_31
ATTR static int site_31(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t57_330;
int32_t t57_335;
int32_t t57_338;
int32_t t57_339;
int32_t v723;
int32_t v727;
static struct { uint8_t b[4096]; } g_407000_bytes;
    struct frame_401530 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[16];
        uint8_t var_mD8[64];
        uint64_t var_m98;
        uint8_t gap80[12];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[36];
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t57_339 = 0x1274;
*(uint32_t*)&g_407000_bytes.b[184]=(uintptr_t)&fp0;
t57_330 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[184]);
__try {
*(uint32_t*)&g_407000_bytes.b[184]=(uintptr_t)&fp2;
change(2);
__try {
*(uint32_t*)&g_407000_bytes.b[184]=(uintptr_t)&fp1;
change(1);
v723 = t57_330;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_335 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[184]);
v723 = t57_335;
}
v727 = v723;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_338 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[184]);
v727 = t57_338;
}
*(uint32_t*)&g_407000_bytes.b[184]=(uintptr_t)&fp3;
((uint32_t (*)())(uintptr_t)(v727))((uintptr_t)&stack_storage->var_m1C, t57_339, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_407000_bytes
static int32_t dword_404140_32;
static int8_t byte_4040E0_32;
static int32_t dword_404144_32;
#define dword_404140 dword_404140_32
#define byte_4040E0 byte_4040E0_32
#define dword_404144 dword_404144_32
#define sub_401190 original_32
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401000 step
#define sub_401460 mul32
void sub_401190(void) {
    uint32_t var_m30;
    uint32_t var_m2C;
    uint32_t var_m28;
    int64_t t53;

    __try {
        sub_401000();
    } __finally {
        /* finally handler @ 0x4011CE */
        if (byte_4040E0) {
            __debugbreak();
        }
        t53 = sub_401460(dword_404140, dword_404144, 0xD, 0);
        dword_404140 = t53;
        dword_404144 = (int32_t)((uint64_t)t53 >> 32);
        var_m28 = 0;
        var_m2C = 0;
        var_m30 = 0;
        RaiseException(0x4001, var_m30, var_m2C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m28);
    }
    return;
}
#undef dword_404140
#undef byte_4040E0
#undef dword_404144
#undef sub_401190
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401000
#undef sub_401460
ATTR static int site_32(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_32(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
#define sub_401190 original_33
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401000 step
#define sub_401460 mul32
void sub_401190(void) {
    int32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    int32_t t22_2;
    int32_t t22_3;
    int8_t t27_1;
    int64_t t53;

    __try {
        sub_401000();
    } __finally {
        /* finally handler @ 0x4011CE */
        t27_1 = *(int8_t *)(uintptr_t)(&g_404000_bytes[224]);
        if (t27_1) {
            __debugbreak();
        }
        var_m18 = 0;
        var_m1C = 0xD;
        t22_2 = *(int32_t *)(uintptr_t)(&g_404000_bytes[324]);
        var_m20 = t22_2;
        t22_3 = *(int32_t *)(uintptr_t)(&g_404000_bytes[320]);
        t53 = sub_401460(t22_3, t22_2, 0xD, 0);
        *(int32_t *)(uintptr_t)(&g_404000_bytes[320]) = t53;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[324]) = (int32_t)((uint64_t)t53 >> 32);
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        _imp__RaiseException(0x4001, var_m20, var_m1C, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef sub_401190
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401000
#undef sub_401460
ATTR static int site_33(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_33(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
static int32_t dword_404140_34;
static int8_t byte_4040E0_34;
static int32_t dword_404144_34;
#define dword_404140 dword_404140_34
#define byte_4040E0 byte_4040E0_34
#define dword_404144 dword_404144_34
#define sub_401190 original_34
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401000 step
#define sub_401460 mul32
void sub_401190(void) {
    uint32_t var_m30;
    uint32_t var_m2C;
    uint32_t var_m28;
    int64_t t53;

    __try {
        sub_401000();
    } __finally {
        /* finally handler @ 0x4011CE */
        if (byte_4040E0) {
            __debugbreak();
        }
        t53 = sub_401460(dword_404140, dword_404144, 0xD, 0);
        dword_404140 = t53;
        dword_404144 = (int32_t)((uint64_t)t53 >> 32);
        var_m28 = 0;
        var_m2C = 0;
        var_m30 = 0;
        RaiseException(0x4001, var_m30, var_m2C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m28);
    }
    return;
}
#undef dword_404140
#undef byte_4040E0
#undef dword_404144
#undef sub_401190
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401000
#undef sub_401460
ATTR static int site_34(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_34(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
#define sub_401190 original_35
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401000 step
#define sub_401460 mul32
void sub_401190(void) {
    int32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    int32_t t22_2;
    int32_t t22_3;
    int8_t t27_1;
    int64_t t53;

    __try {
        sub_401000();
    } __finally {
        /* finally handler @ 0x4011CE */
        t27_1 = *(int8_t *)(uintptr_t)(&g_404000_bytes[224]);
        if (t27_1) {
            __debugbreak();
        }
        var_m18 = 0;
        var_m1C = 0xD;
        t22_2 = *(int32_t *)(uintptr_t)(&g_404000_bytes[324]);
        var_m20 = t22_2;
        t22_3 = *(int32_t *)(uintptr_t)(&g_404000_bytes[320]);
        t53 = sub_401460(t22_3, t22_2, 0xD, 0);
        *(int32_t *)(uintptr_t)(&g_404000_bytes[320]) = t53;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[324]) = (int32_t)((uint64_t)t53 >> 32);
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        _imp__RaiseException(0x4001, var_m20, var_m1C, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef sub_401190
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401000
#undef sub_401460
ATTR static int site_35(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_35(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
static int32_t dword_4040F4_36;
static int8_t byte_4040A0_36;
static int32_t dword_4040F0_36;
#define dword_4040F4 dword_4040F4_36
#define byte_4040A0 byte_4040A0_36
#define dword_4040F0 dword_4040F0_36
#define sub_401040 original_36
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401110 step
void sub_401040(void) {
    uint32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    uint32_t t14_2;
    uint64_t t40_1;

    __try {
        sub_401110();
    } __finally {
        /* finally handler @ 0x40108C */
        if (byte_4040A0) {
            __debugbreak();
        }
        t14_2 = dword_4040F4;
        t40_1 = (uint64_t)(uint32_t)dword_4040F0 * 0xD;
        dword_4040F0 = t40_1;
        dword_4040F4 = t14_2 * 0xD + (uint32_t)((int32_t)((uint64_t)t40_1 >> 32));
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        RaiseException(0x4001, var_m20, var_m1C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef dword_4040F4
#undef byte_4040A0
#undef dword_4040F0
#undef sub_401040
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401110
ATTR static int site_36(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_36(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
#define sub_401040 original_37
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401110 step
void sub_401040(void) {
    uint32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    uint32_t t14_2;
    uint32_t t14_3;
    int8_t t19_1;
    uint64_t t40_1;

    __try {
        sub_401110();
    } __finally {
        /* finally handler @ 0x40108C */
        t19_1 = *(int8_t *)(uintptr_t)(&g_404000_bytes[160]);
        if (t19_1) {
            __debugbreak();
        }
        t14_2 = *(uint32_t *)(uintptr_t)(&g_404000_bytes[244]);
        t14_3 = *(uint32_t *)(uintptr_t)(&g_404000_bytes[240]);
        t40_1 = (uint64_t)t14_3 * 0xD;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[240]) = t40_1;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[244]) = t14_2 * 0xD + (uint32_t)((int32_t)((uint64_t)t40_1 >> 32));
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        RaiseException(0x4001, var_m20, var_m1C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef sub_401040
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401110
ATTR static int site_37(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_37(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
static int32_t dword_4040F4_38;
static int8_t byte_4040A0_38;
static int32_t dword_4040F0_38;
#define dword_4040F4 dword_4040F4_38
#define byte_4040A0 byte_4040A0_38
#define dword_4040F0 dword_4040F0_38
#define sub_401040 original_38
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401110 step
void sub_401040(void) {
    uint32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    uint32_t t14_2;
    uint64_t t40_1;

    __try {
        sub_401110();
    } __finally {
        /* finally handler @ 0x40108C */
        if (byte_4040A0) {
            __debugbreak();
        }
        t14_2 = dword_4040F4;
        t40_1 = (uint64_t)(uint32_t)dword_4040F0 * 0xD;
        dword_4040F0 = t40_1;
        dword_4040F4 = t14_2 * 0xD + (uint32_t)((int32_t)((uint64_t)t40_1 >> 32));
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        RaiseException(0x4001, var_m20, var_m1C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef dword_4040F4
#undef byte_4040A0
#undef dword_4040F0
#undef sub_401040
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401110
ATTR static int site_38(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_38(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
#define sub_401040 original_39
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401110 step
void sub_401040(void) {
    uint32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    uint32_t t14_2;
    uint32_t t14_3;
    int8_t t19_1;
    uint64_t t40_1;

    __try {
        sub_401110();
    } __finally {
        /* finally handler @ 0x40108C */
        t19_1 = *(int8_t *)(uintptr_t)(&g_404000_bytes[160]);
        if (t19_1) {
            __debugbreak();
        }
        t14_2 = *(uint32_t *)(uintptr_t)(&g_404000_bytes[244]);
        t14_3 = *(uint32_t *)(uintptr_t)(&g_404000_bytes[240]);
        t40_1 = (uint64_t)t14_3 * 0xD;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[240]) = t40_1;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[244]) = t14_2 * 0xD + (uint32_t)((int32_t)((uint64_t)t40_1 >> 32));
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        RaiseException(0x4001, var_m20, var_m1C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef sub_401040
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401110
ATTR static int site_39(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_39(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
ATTR static int site_40(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t17_13;
int32_t t17_8;
int32_t v7;
_imp__puts=(void*)&p0;
t17_8 = (int32_t)_imp__puts;
__try {
_imp__puts=(void*)&p1;
change(1);
v7 = t17_8;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t17_13 = (int32_t)_imp__puts;
v7 = t17_13;
}
_imp__puts=(void*)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#define g_403000_bytes image_41
ATTR static int site_41(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t17_13;
int32_t t17_8;
int32_t v7;
static struct { uint8_t b[4096]; } g_403000_bytes;
*(uint32_t*)&g_403000_bytes.b[180]=(uintptr_t)&p0;
t17_8 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[180]);
__try {
*(uint32_t*)&g_403000_bytes.b[180]=(uintptr_t)&p1;
change(1);
v7 = t17_8;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t17_13 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[180]);
v7 = t17_13;
}
*(uint32_t*)&g_403000_bytes.b[180]=(uintptr_t)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_403000_bytes
ATTR static int site_42(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t17_13;
int32_t t17_8;
int32_t v7;
_imp__puts=(void*)&p0;
t17_8 = (int32_t)_imp__puts;
__try {
_imp__puts=(void*)&p1;
change(1);
v7 = t17_8;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t17_13 = (int32_t)_imp__puts;
v7 = t17_13;
}
_imp__puts=(void*)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#define g_403000_bytes image_43
ATTR static int site_43(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t17_13;
int32_t t17_8;
int32_t v7;
static struct { uint8_t b[4096]; } g_403000_bytes;
*(uint32_t*)&g_403000_bytes.b[180]=(uintptr_t)&p0;
t17_8 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[180]);
__try {
*(uint32_t*)&g_403000_bytes.b[180]=(uintptr_t)&p1;
change(1);
v7 = t17_8;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t17_13 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[180]);
v7 = t17_13;
}
*(uint32_t*)&g_403000_bytes.b[180]=(uintptr_t)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_403000_bytes
ATTR static int site_44(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t56_327;
int32_t t56_332;
int32_t t56_335;
int32_t t56_336;
int32_t v717;
int32_t v721;
    struct frame_4014C0 {
        uint8_t gap0[8];
        int32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        uint32_t var_mF8;
        uint32_t var_mF4;
        int32_t var_mF0;
        uint8_t var_mEC[8];
        uint8_t var_mE4[12];
        uint8_t var_mD8[64];
        uint64_t var_m98;
        uint8_t gap80[12];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[36];
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014C0) + 15];
    struct frame_4014C0 *const stack_storage = (struct frame_4014C0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014C0 __neverd_frame;
    struct frame_4014C0 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t56_336 = 0x1274;
_imp___controlfp_s=(void*)&fp0;
t56_327 = (int32_t)_imp___controlfp_s;
__try {
_imp___controlfp_s=(void*)&fp2;
change(2);
__try {
_imp___controlfp_s=(void*)&fp1;
change(1);
v717 = t56_327;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t56_332 = (int32_t)_imp___controlfp_s;
v717 = t56_332;
}
v721 = v717;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t56_335 = (int32_t)_imp___controlfp_s;
v721 = t56_335;
}
_imp___controlfp_s=(void*)&fp3;
((uint32_t (*)())(uintptr_t)(v721))((uintptr_t)&stack_storage->var_m1C, t56_336, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#define g_407000_bytes image_45
ATTR static int site_45(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t56_327;
int32_t t56_332;
int32_t t56_335;
int32_t t56_336;
int32_t v717;
int32_t v721;
static struct { uint8_t b[4096]; } g_407000_bytes;
    struct frame_4014C0 {
        uint8_t gap0[8];
        int32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        uint32_t var_mF8;
        uint32_t var_mF4;
        int32_t var_mF0;
        uint8_t var_mEC[8];
        uint8_t var_mE4[12];
        uint8_t var_mD8[64];
        uint64_t var_m98;
        uint8_t gap80[12];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[36];
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014C0) + 15];
    struct frame_4014C0 *const stack_storage = (struct frame_4014C0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014C0 __neverd_frame;
    struct frame_4014C0 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t56_336 = 0x1274;
*(uint32_t*)&g_407000_bytes.b[188]=(uintptr_t)&fp0;
t56_327 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[188]);
__try {
*(uint32_t*)&g_407000_bytes.b[188]=(uintptr_t)&fp2;
change(2);
__try {
*(uint32_t*)&g_407000_bytes.b[188]=(uintptr_t)&fp1;
change(1);
v717 = t56_327;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t56_332 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[188]);
v717 = t56_332;
}
v721 = v717;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t56_335 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[188]);
v721 = t56_335;
}
*(uint32_t*)&g_407000_bytes.b[188]=(uintptr_t)&fp3;
((uint32_t (*)())(uintptr_t)(v721))((uintptr_t)&stack_storage->var_m1C, t56_336, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_407000_bytes
ATTR static int site_46(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t56_327;
int32_t t56_332;
int32_t t56_335;
int32_t t56_336;
int32_t v717;
int32_t v721;
    struct frame_4014C0 {
        uint8_t gap0[8];
        int32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        uint32_t var_mF8;
        uint32_t var_mF4;
        int32_t var_mF0;
        uint8_t var_mEC[8];
        uint8_t var_mE4[12];
        uint8_t var_mD8[64];
        uint64_t var_m98;
        uint8_t gap80[12];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[36];
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014C0) + 15];
    struct frame_4014C0 *const stack_storage = (struct frame_4014C0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014C0 __neverd_frame;
    struct frame_4014C0 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t56_336 = 0x1274;
_imp___controlfp_s=(void*)&fp0;
t56_327 = (int32_t)_imp___controlfp_s;
__try {
_imp___controlfp_s=(void*)&fp2;
change(2);
__try {
_imp___controlfp_s=(void*)&fp1;
change(1);
v717 = t56_327;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t56_332 = (int32_t)_imp___controlfp_s;
v717 = t56_332;
}
v721 = v717;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t56_335 = (int32_t)_imp___controlfp_s;
v721 = t56_335;
}
_imp___controlfp_s=(void*)&fp3;
((uint32_t (*)())(uintptr_t)(v721))((uintptr_t)&stack_storage->var_m1C, t56_336, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#define g_407000_bytes image_47
ATTR static int site_47(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t56_327;
int32_t t56_332;
int32_t t56_335;
int32_t t56_336;
int32_t v717;
int32_t v721;
static struct { uint8_t b[4096]; } g_407000_bytes;
    struct frame_4014C0 {
        uint8_t gap0[8];
        int32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        uint32_t var_mF8;
        uint32_t var_mF4;
        int32_t var_mF0;
        uint8_t var_mEC[8];
        uint8_t var_mE4[12];
        uint8_t var_mD8[64];
        uint64_t var_m98;
        uint8_t gap80[12];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[36];
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014C0) + 15];
    struct frame_4014C0 *const stack_storage = (struct frame_4014C0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014C0 __neverd_frame;
    struct frame_4014C0 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t56_336 = 0x1274;
*(uint32_t*)&g_407000_bytes.b[188]=(uintptr_t)&fp0;
t56_327 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[188]);
__try {
*(uint32_t*)&g_407000_bytes.b[188]=(uintptr_t)&fp2;
change(2);
__try {
*(uint32_t*)&g_407000_bytes.b[188]=(uintptr_t)&fp1;
change(1);
v717 = t56_327;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t56_332 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[188]);
v717 = t56_332;
}
v721 = v717;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t56_335 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[188]);
v721 = t56_335;
}
*(uint32_t*)&g_407000_bytes.b[188]=(uintptr_t)&fp3;
((uint32_t (*)())(uintptr_t)(v721))((uintptr_t)&stack_storage->var_m1C, t56_336, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_407000_bytes
ATTR static int site_48(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t18_12;
int32_t t18_17;
int32_t v7;
_imp__puts=(void*)&p0;
t18_12 = (int32_t)_imp__puts;
__try {
_imp__puts=(void*)&p1;
change(1);
v7 = t18_12;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t18_17 = (int32_t)_imp__puts;
v7 = t18_17;
}
_imp__puts=(void*)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#define g_403000_bytes image_49
ATTR static int site_49(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t18_12;
int32_t t18_17;
int32_t v7;
static struct { uint8_t b[4096]; } g_403000_bytes;
*(uint32_t*)&g_403000_bytes.b[184]=(uintptr_t)&p0;
t18_12 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[184]);
__try {
*(uint32_t*)&g_403000_bytes.b[184]=(uintptr_t)&p1;
change(1);
v7 = t18_12;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t18_17 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[184]);
v7 = t18_17;
}
*(uint32_t*)&g_403000_bytes.b[184]=(uintptr_t)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_403000_bytes
ATTR static int site_50(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t18_12;
int32_t t18_17;
int32_t v7;
_imp__puts=(void*)&p0;
t18_12 = (int32_t)_imp__puts;
__try {
_imp__puts=(void*)&p1;
change(1);
v7 = t18_12;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t18_17 = (int32_t)_imp__puts;
v7 = t18_17;
}
_imp__puts=(void*)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#define g_403000_bytes image_51
ATTR static int site_51(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t18_12;
int32_t t18_17;
int32_t v7;
static struct { uint8_t b[4096]; } g_403000_bytes;
*(uint32_t*)&g_403000_bytes.b[184]=(uintptr_t)&p0;
t18_12 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[184]);
__try {
*(uint32_t*)&g_403000_bytes.b[184]=(uintptr_t)&p1;
change(1);
v7 = t18_12;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t18_17 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[184]);
v7 = t18_17;
}
*(uint32_t*)&g_403000_bytes.b[184]=(uintptr_t)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_403000_bytes
ATTR static int site_52(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t58_329;
int32_t t58_334;
int32_t t58_337;
int32_t t58_338;
int32_t v721;
int32_t v725;
    struct frame_401530 {
        int32_t var_m110;
        int32_t var_m10C;
        uint32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        uint32_t var_mFC;
        int32_t var_mF8;
        uint8_t var_mF4[8];
        uint8_t var_mEC[16];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        int32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        uint32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t58_338 = 0x1274;
_imp___controlfp_s=(void*)&fp0;
t58_329 = (int32_t)_imp___controlfp_s;
__try {
_imp___controlfp_s=(void*)&fp2;
change(2);
__try {
_imp___controlfp_s=(void*)&fp1;
change(1);
v721 = t58_329;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t58_334 = (int32_t)_imp___controlfp_s;
v721 = t58_334;
}
v725 = v721;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t58_337 = (int32_t)_imp___controlfp_s;
v725 = t58_337;
}
_imp___controlfp_s=(void*)&fp3;
((uint32_t (*)())(uintptr_t)(v725))((uintptr_t)&stack_storage->var_m1C, t58_338, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#define g_407000_bytes image_53
ATTR static int site_53(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t58_329;
int32_t t58_334;
int32_t t58_337;
int32_t t58_338;
int32_t v721;
int32_t v725;
static struct { uint8_t b[4096]; } g_407000_bytes;
    struct frame_401530 {
        int32_t var_m110;
        int32_t var_m10C;
        uint32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        uint32_t var_mFC;
        int32_t var_mF8;
        uint8_t var_mF4[8];
        uint8_t var_mEC[16];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        int32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        uint32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t58_338 = 0x1274;
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp0;
t58_329 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
__try {
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp2;
change(2);
__try {
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp1;
change(1);
v721 = t58_329;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t58_334 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
v721 = t58_334;
}
v725 = v721;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t58_337 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
v725 = t58_337;
}
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp3;
((uint32_t (*)())(uintptr_t)(v725))((uintptr_t)&stack_storage->var_m1C, t58_338, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_407000_bytes
ATTR static int site_54(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t58_329;
int32_t t58_334;
int32_t t58_337;
int32_t t58_338;
int32_t v721;
int32_t v725;
    struct frame_401530 {
        int32_t var_m110;
        int32_t var_m10C;
        uint32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        uint32_t var_mFC;
        int32_t var_mF8;
        uint8_t var_mF4[8];
        uint8_t var_mEC[16];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        int32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        uint32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t58_338 = 0x1274;
_imp___controlfp_s=(void*)&fp0;
t58_329 = (int32_t)_imp___controlfp_s;
__try {
_imp___controlfp_s=(void*)&fp2;
change(2);
__try {
_imp___controlfp_s=(void*)&fp1;
change(1);
v721 = t58_329;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t58_334 = (int32_t)_imp___controlfp_s;
v721 = t58_334;
}
v725 = v721;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t58_337 = (int32_t)_imp___controlfp_s;
v725 = t58_337;
}
_imp___controlfp_s=(void*)&fp3;
((uint32_t (*)())(uintptr_t)(v725))((uintptr_t)&stack_storage->var_m1C, t58_338, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#define g_407000_bytes image_55
ATTR static int site_55(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t58_329;
int32_t t58_334;
int32_t t58_337;
int32_t t58_338;
int32_t v721;
int32_t v725;
static struct { uint8_t b[4096]; } g_407000_bytes;
    struct frame_401530 {
        int32_t var_m110;
        int32_t var_m10C;
        uint32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        uint32_t var_mFC;
        int32_t var_mF8;
        uint8_t var_mF4[8];
        uint8_t var_mEC[16];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        int32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        uint32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t58_338 = 0x1274;
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp0;
t58_329 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
__try {
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp2;
change(2);
__try {
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp1;
change(1);
v721 = t58_329;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t58_334 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
v721 = t58_334;
}
v725 = v721;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t58_337 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
v725 = t58_337;
}
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp3;
((uint32_t (*)())(uintptr_t)(v725))((uintptr_t)&stack_storage->var_m1C, t58_338, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_407000_bytes
static int8_t byte_4040C8_56;
static int32_t dword_40444C_56;
static int32_t dword_404448_56;
#define byte_4040C8 byte_4040C8_56
#define dword_40444C dword_40444C_56
#define dword_404448 dword_404448_56
#define sub_401190 original_56
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401000 step
#define sub_401460 mul32
void sub_401190(void) {
    uint32_t var_m30;
    uint32_t var_m2C;
    uint32_t var_m28;
    int64_t t53;

    __try {
        sub_401000();
    } __finally {
        /* finally handler @ 0x4011CE */
        if (byte_4040C8) {
            __debugbreak();
        }
        t53 = sub_401460(dword_404448, dword_40444C, 0xD, 0);
        dword_404448 = t53;
        dword_40444C = (int32_t)((uint64_t)t53 >> 32);
        var_m28 = 0;
        var_m2C = 0;
        var_m30 = 0;
        RaiseException(0x4001, var_m30, var_m2C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m28);
    }
    return;
}
#undef byte_4040C8
#undef dword_40444C
#undef dword_404448
#undef sub_401190
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401000
#undef sub_401460
ATTR static int site_56(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_56(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
#define sub_401190 original_57
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401000 step
#define sub_401460 mul32
void sub_401190(void) {
    int32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    int32_t t22_2;
    int32_t t22_3;
    int8_t t27_1;
    int64_t t53;

    __try {
        sub_401000();
    } __finally {
        /* finally handler @ 0x4011CE */
        t27_1 = *(int8_t *)(uintptr_t)(&g_404000_bytes[200]);
        if (t27_1) {
            __debugbreak();
        }
        var_m18 = 0;
        var_m1C = 0xD;
        t22_2 = *(int32_t *)(uintptr_t)(&g_404000_bytes[1100]);
        var_m20 = t22_2;
        t22_3 = *(int32_t *)(uintptr_t)(&g_404000_bytes[1096]);
        t53 = sub_401460(t22_3, t22_2, 0xD, 0);
        *(int32_t *)(uintptr_t)(&g_404000_bytes[1096]) = t53;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[1100]) = (int32_t)((uint64_t)t53 >> 32);
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        _imp__RaiseException(0x4001, var_m20, var_m1C, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef sub_401190
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401000
#undef sub_401460
ATTR static int site_57(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_57(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
static int8_t byte_4040C8_58;
static int32_t dword_40444C_58;
static int32_t dword_404448_58;
#define byte_4040C8 byte_4040C8_58
#define dword_40444C dword_40444C_58
#define dword_404448 dword_404448_58
#define sub_401190 original_58
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401000 step
#define sub_401460 mul32
void sub_401190(void) {
    uint32_t var_m30;
    uint32_t var_m2C;
    uint32_t var_m28;
    int64_t t53;

    __try {
        sub_401000();
    } __finally {
        /* finally handler @ 0x4011CE */
        if (byte_4040C8) {
            __debugbreak();
        }
        t53 = sub_401460(dword_404448, dword_40444C, 0xD, 0);
        dword_404448 = t53;
        dword_40444C = (int32_t)((uint64_t)t53 >> 32);
        var_m28 = 0;
        var_m2C = 0;
        var_m30 = 0;
        RaiseException(0x4001, var_m30, var_m2C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m28);
    }
    return;
}
#undef byte_4040C8
#undef dword_40444C
#undef dword_404448
#undef sub_401190
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401000
#undef sub_401460
ATTR static int site_58(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_58(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
#define sub_401190 original_59
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401000 step
#define sub_401460 mul32
void sub_401190(void) {
    int32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    int32_t t22_2;
    int32_t t22_3;
    int8_t t27_1;
    int64_t t53;

    __try {
        sub_401000();
    } __finally {
        /* finally handler @ 0x4011CE */
        t27_1 = *(int8_t *)(uintptr_t)(&g_404000_bytes[200]);
        if (t27_1) {
            __debugbreak();
        }
        var_m18 = 0;
        var_m1C = 0xD;
        t22_2 = *(int32_t *)(uintptr_t)(&g_404000_bytes[1100]);
        var_m20 = t22_2;
        t22_3 = *(int32_t *)(uintptr_t)(&g_404000_bytes[1096]);
        t53 = sub_401460(t22_3, t22_2, 0xD, 0);
        *(int32_t *)(uintptr_t)(&g_404000_bytes[1096]) = t53;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[1100]) = (int32_t)((uint64_t)t53 >> 32);
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        _imp__RaiseException(0x4001, var_m20, var_m1C, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef sub_401190
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401000
#undef sub_401460
ATTR static int site_59(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_59(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
static int32_t dword_4043FC_60;
static int32_t dword_4043F8_60;
static int8_t byte_404088_60;
#define dword_4043FC dword_4043FC_60
#define dword_4043F8 dword_4043F8_60
#define byte_404088 byte_404088_60
#define sub_401040 original_60
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401110 step
void sub_401040(void) {
    uint32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    uint32_t t14_2;
    uint64_t t40_1;

    __try {
        sub_401110();
    } __finally {
        /* finally handler @ 0x40108C */
        if (byte_404088) {
            __debugbreak();
        }
        t14_2 = dword_4043FC;
        t40_1 = (uint64_t)(uint32_t)dword_4043F8 * 0xD;
        dword_4043F8 = t40_1;
        dword_4043FC = t14_2 * 0xD + (uint32_t)((int32_t)((uint64_t)t40_1 >> 32));
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        RaiseException(0x4001, var_m20, var_m1C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef dword_4043FC
#undef dword_4043F8
#undef byte_404088
#undef sub_401040
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401110
ATTR static int site_60(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_60(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
#define sub_401040 original_61
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401110 step
void sub_401040(void) {
    uint32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    uint32_t t14_2;
    uint32_t t14_3;
    int8_t t19_1;
    uint64_t t40_1;

    __try {
        sub_401110();
    } __finally {
        /* finally handler @ 0x40108C */
        t19_1 = *(int8_t *)(uintptr_t)(&g_404000_bytes[136]);
        if (t19_1) {
            __debugbreak();
        }
        t14_2 = *(uint32_t *)(uintptr_t)(&g_404000_bytes[1020]);
        t14_3 = *(uint32_t *)(uintptr_t)(&g_404000_bytes[1016]);
        t40_1 = (uint64_t)t14_3 * 0xD;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[1016]) = t40_1;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[1020]) = t14_2 * 0xD + (uint32_t)((int32_t)((uint64_t)t40_1 >> 32));
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        RaiseException(0x4001, var_m20, var_m1C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef sub_401040
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401110
ATTR static int site_61(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_61(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
static int32_t dword_4043FC_62;
static int32_t dword_4043F8_62;
static int8_t byte_404088_62;
#define dword_4043FC dword_4043FC_62
#define dword_4043F8 dword_4043F8_62
#define byte_404088 byte_404088_62
#define sub_401040 original_62
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401110 step
void sub_401040(void) {
    uint32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    uint32_t t14_2;
    uint64_t t40_1;

    __try {
        sub_401110();
    } __finally {
        /* finally handler @ 0x40108C */
        if (byte_404088) {
            __debugbreak();
        }
        t14_2 = dword_4043FC;
        t40_1 = (uint64_t)(uint32_t)dword_4043F8 * 0xD;
        dword_4043F8 = t40_1;
        dword_4043FC = t14_2 * 0xD + (uint32_t)((int32_t)((uint64_t)t40_1 >> 32));
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        RaiseException(0x4001, var_m20, var_m1C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef dword_4043FC
#undef dword_4043F8
#undef byte_404088
#undef sub_401040
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401110
ATTR static int site_62(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_62(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
#define sub_401040 original_63
#define RaiseException trigger
#define _imp__RaiseException trigger
#define sub_401110 step
void sub_401040(void) {
    uint32_t var_m20;
    uint32_t var_m1C;
    uint32_t var_m18;
    uint32_t t14_2;
    uint32_t t14_3;
    int8_t t19_1;
    uint64_t t40_1;

    __try {
        sub_401110();
    } __finally {
        /* finally handler @ 0x40108C */
        t19_1 = *(int8_t *)(uintptr_t)(&g_404000_bytes[136]);
        if (t19_1) {
            __debugbreak();
        }
        t14_2 = *(uint32_t *)(uintptr_t)(&g_404000_bytes[1020]);
        t14_3 = *(uint32_t *)(uintptr_t)(&g_404000_bytes[1016]);
        t40_1 = (uint64_t)t14_3 * 0xD;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[1016]) = t40_1;
        *(int32_t *)(uintptr_t)(&g_404000_bytes[1020]) = t14_2 * 0xD + (uint32_t)((int32_t)((uint64_t)t40_1 >> 32));
        var_m18 = 0;
        var_m1C = 0;
        var_m20 = 0;
        RaiseException(0x4001, var_m20, var_m1C, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m18);
    }
    return;
}
#undef sub_401040
#undef RaiseException
#undef _imp__RaiseException
#undef sub_401110
ATTR static int site_63(int mode) {
branch=mode;observed=-1;called=arguments=0;
int ok=0;
__try { original_63(); } __except (GetExceptionCode()==0x4001 ? EXCEPTION_EXECUTE_HANDLER : 0) {ok=1;}
return !ok || called!=1 || arguments!=1;
}
ATTR static int site_64(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t17_14;
int32_t t17_9;
int32_t v7;
_imp__puts=(void*)&p0;
t17_9 = (int32_t)_imp__puts;
__try {
_imp__puts=(void*)&p1;
change(1);
v7 = t17_9;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t17_14 = (int32_t)_imp__puts;
v7 = t17_14;
}
_imp__puts=(void*)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#define g_403000_bytes image_65
ATTR static int site_65(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t17_14;
int32_t t17_9;
int32_t v7;
static struct { uint8_t b[4096]; } g_403000_bytes;
*(uint32_t*)&g_403000_bytes.b[188]=(uintptr_t)&p0;
t17_9 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[188]);
__try {
*(uint32_t*)&g_403000_bytes.b[188]=(uintptr_t)&p1;
change(1);
v7 = t17_9;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t17_14 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[188]);
v7 = t17_14;
}
*(uint32_t*)&g_403000_bytes.b[188]=(uintptr_t)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_403000_bytes
ATTR static int site_66(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t17_14;
int32_t t17_9;
int32_t v7;
_imp__puts=(void*)&p0;
t17_9 = (int32_t)_imp__puts;
__try {
_imp__puts=(void*)&p1;
change(1);
v7 = t17_9;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t17_14 = (int32_t)_imp__puts;
v7 = t17_14;
}
_imp__puts=(void*)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#define g_403000_bytes image_67
ATTR static int site_67(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t17_14;
int32_t t17_9;
int32_t v7;
static struct { uint8_t b[4096]; } g_403000_bytes;
*(uint32_t*)&g_403000_bytes.b[188]=(uintptr_t)&p0;
t17_9 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[188]);
__try {
*(uint32_t*)&g_403000_bytes.b[188]=(uintptr_t)&p1;
change(1);
v7 = t17_9;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t17_14 = *(int32_t *)(uintptr_t)(&g_403000_bytes.b[188]);
v7 = t17_14;
}
*(uint32_t*)&g_403000_bytes.b[188]=(uintptr_t)&p3;
((uint32_t (*)())(uintptr_t)(v7))("PASSED.");
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_403000_bytes
ATTR static int site_68(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t57_326;
int32_t t57_331;
int32_t t57_334;
int32_t t57_335;
int32_t v715;
int32_t v719;
    struct frame_4014C0 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[12];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        int32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        uint32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014C0) + 15];
    struct frame_4014C0 *const stack_storage = (struct frame_4014C0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014C0 __neverd_frame;
    struct frame_4014C0 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t57_335 = 0x1274;
_imp___controlfp_s=(void*)&fp0;
t57_326 = (int32_t)_imp___controlfp_s;
__try {
_imp___controlfp_s=(void*)&fp2;
change(2);
__try {
_imp___controlfp_s=(void*)&fp1;
change(1);
v715 = t57_326;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_331 = (int32_t)_imp___controlfp_s;
v715 = t57_331;
}
v719 = v715;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_334 = (int32_t)_imp___controlfp_s;
v719 = t57_334;
}
_imp___controlfp_s=(void*)&fp3;
((uint32_t (*)())(uintptr_t)(v719))((uintptr_t)&stack_storage->var_m1C, t57_335, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#define g_407000_bytes image_69
ATTR static int site_69(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t57_326;
int32_t t57_331;
int32_t t57_334;
int32_t t57_335;
int32_t v715;
int32_t v719;
static struct { uint8_t b[4096]; } g_407000_bytes;
    struct frame_4014C0 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[12];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        int32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        uint32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014C0) + 15];
    struct frame_4014C0 *const stack_storage = (struct frame_4014C0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014C0 __neverd_frame;
    struct frame_4014C0 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t57_335 = 0x1274;
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp0;
t57_326 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
__try {
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp2;
change(2);
__try {
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp1;
change(1);
v715 = t57_326;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_331 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
v715 = t57_331;
}
v719 = v715;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_334 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
v719 = t57_334;
}
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp3;
((uint32_t (*)())(uintptr_t)(v719))((uintptr_t)&stack_storage->var_m1C, t57_335, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_407000_bytes
ATTR static int site_70(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t57_326;
int32_t t57_331;
int32_t t57_334;
int32_t t57_335;
int32_t v715;
int32_t v719;
    struct frame_4014C0 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[12];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        int32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        uint32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014C0) + 15];
    struct frame_4014C0 *const stack_storage = (struct frame_4014C0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014C0 __neverd_frame;
    struct frame_4014C0 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t57_335 = 0x1274;
_imp___controlfp_s=(void*)&fp0;
t57_326 = (int32_t)_imp___controlfp_s;
__try {
_imp___controlfp_s=(void*)&fp2;
change(2);
__try {
_imp___controlfp_s=(void*)&fp1;
change(1);
v715 = t57_326;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_331 = (int32_t)_imp___controlfp_s;
v715 = t57_331;
}
v719 = v715;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_334 = (int32_t)_imp___controlfp_s;
v719 = t57_334;
}
_imp___controlfp_s=(void*)&fp3;
((uint32_t (*)())(uintptr_t)(v719))((uintptr_t)&stack_storage->var_m1C, t57_335, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#define g_407000_bytes image_71
ATTR static int site_71(int mode) {
branch=mode;observed=-1;called=arguments=0;
int32_t t57_326;
int32_t t57_331;
int32_t t57_334;
int32_t t57_335;
int32_t v715;
int32_t v719;
static struct { uint8_t b[4096]; } g_407000_bytes;
    struct frame_4014C0 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[12];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        int32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        uint32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014C0) + 15];
    struct frame_4014C0 *const stack_storage = (struct frame_4014C0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014C0 __neverd_frame;
    struct frame_4014C0 *const stack_storage = &__neverd_frame;
#endif
expected=(uintptr_t)&stack_storage->var_m1C;
t57_335 = 0x1274;
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp0;
t57_326 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
__try {
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp2;
change(2);
__try {
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp1;
change(1);
v715 = t57_326;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_331 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
v715 = t57_331;
}
v719 = v715;
} __except (EXCEPTION_EXECUTE_HANDLER) {
t57_334 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
v719 = t57_334;
}
*(uint32_t*)&g_407000_bytes.b[204]=(uintptr_t)&fp3;
((uint32_t (*)())(uintptr_t)(v719))((uintptr_t)&stack_storage->var_m1C, t57_335, 0x8001F);
return observed!=mode || called!=1 || arguments!=1;
}
#undef g_407000_bytes
int main(void){int tests=0;
for(int m=0;m<2;++m){if(site_0(m)){printf("failed 0 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_1(m)){printf("failed 1 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_2(m)){printf("failed 2 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_3(m)){printf("failed 3 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_4(m)){printf("failed 4 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_5(m)){printf("failed 5 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_6(m)){printf("failed 6 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_7(m)){printf("failed 7 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_8(m)){printf("failed 8 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_9(m)){printf("failed 9 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_10(m)){printf("failed 10 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_11(m)){printf("failed 11 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_12(m)){printf("failed 12 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_13(m)){printf("failed 13 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_14(m)){printf("failed 14 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_15(m)){printf("failed 15 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_16(m)){printf("failed 16 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_17(m)){printf("failed 17 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_18(m)){printf("failed 18 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_19(m)){printf("failed 19 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_20(m)){printf("failed 20 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_21(m)){printf("failed 21 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_22(m)){printf("failed 22 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_23(m)){printf("failed 23 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_24(m)){printf("failed 24 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_25(m)){printf("failed 25 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_26(m)){printf("failed 26 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_27(m)){printf("failed 27 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_28(m)){printf("failed 28 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_29(m)){printf("failed 29 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_30(m)){printf("failed 30 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_31(m)){printf("failed 31 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_32(m)){printf("failed 32 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_33(m)){printf("failed 33 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_34(m)){printf("failed 34 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_35(m)){printf("failed 35 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_36(m)){printf("failed 36 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_37(m)){printf("failed 37 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_38(m)){printf("failed 38 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_39(m)){printf("failed 39 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_40(m)){printf("failed 40 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_41(m)){printf("failed 41 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_42(m)){printf("failed 42 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_43(m)){printf("failed 43 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_44(m)){printf("failed 44 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_45(m)){printf("failed 45 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_46(m)){printf("failed 46 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_47(m)){printf("failed 47 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_48(m)){printf("failed 48 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_49(m)){printf("failed 49 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_50(m)){printf("failed 50 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_51(m)){printf("failed 51 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_52(m)){printf("failed 52 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_53(m)){printf("failed 53 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_54(m)){printf("failed 54 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_55(m)){printf("failed 55 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_56(m)){printf("failed 56 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_57(m)){printf("failed 57 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_58(m)){printf("failed 58 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_59(m)){printf("failed 59 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_60(m)){printf("failed 60 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_61(m)){printf("failed 61 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_62(m)){printf("failed 62 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_63(m)){printf("failed 63 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_64(m)){printf("failed 64 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_65(m)){printf("failed 65 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_66(m)){printf("failed 66 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<2;++m){if(site_67(m)){printf("failed 67 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_68(m)){printf("failed 68 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_69(m)){printf("failed 69 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_70(m)){printf("failed 70 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
for(int m=0;m<3;++m){if(site_71(m)){printf("failed 71 %d seen %d args %d\n",m,observed,arguments);return 5;}++tests;}
printf("I386 OK %d checks\n",tests);return 0;}
