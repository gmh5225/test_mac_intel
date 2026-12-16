
#include <stdint.h>
#include <stddef.h>
struct _EXCEPTION_POINTERS;
#include <stdbool.h>
#define GetExceptionInformation() ((void*)__exception_info())
#define GetExceptionCode() __exception_code()
#define AbnormalTermination() __abnormal_termination()
extern int nd_enter(void),nd_handle(int),nd_unwind(void),nd_leave(void);
#define EXCEPTION_EXECUTE_HANDLER 1
#define EXCEPTION_CONTINUE_SEARCH 0
#define EXCEPTION_CONTINUE_EXECUTION (-1)





#define try if(nd_enter())
#define catch(...) else
#define throw
typedef uint32_t DWORD;
typedef void* _locale_t;
typedef void* _tls_callback_type;
typedef int EXCEPTION_DISPOSITION;
enum _crt_app_type { __none1 };
enum _crt_argv_mode { __none2 };
typedef void* PVOID;
typedef int BOOL;
typedef struct HINSTANCE__ *HINSTANCE;
typedef void* HANDLE;
typedef unsigned long ULONG;
typedef void FILE;
typedef void *va_list;

extern __declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(unsigned int);
extern int printf(const char*,...);
extern int fflush(void*);
extern int _controlfp_s(unsigned*,unsigned,unsigned);
extern void __stdcall RaiseException(uint32_t,uint32_t,uint32_t,const uintptr_t*);











#if !defined(__SIZEOF_INT128__) && defined(__BITINT_MAXWIDTH__) && __BITINT_MAXWIDTH__ >= 128
typedef unsigned _BitInt(128) __uint128_t;
typedef _BitInt(128) __int128_t;
#endif

#if defined(_MSC_VER) && !defined(__clang__)

#elif defined(__GNUC__) && !defined(__clang__)

#else

#endif

_Static_assert(__LDBL_MANT_DIG__ == 64,
               "x87 values need the 80-bit extended long double");

static inline long double neverd_x87_extend64(double value) {
    long double result;
    __asm__ volatile("fldl %1" : "=t"(result) : "m"(value));
    return result;
}

static inline double neverd_x87_narrow64(long double value) {
    double result;
    __asm__ volatile("fstpl %0" : "=m"(result) : "t"(value) : "st");
    return result;
}

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */


#ifndef NEVERD_C_AGGREGATE_76616999f4533985534827996102d1e4
#define NEVERD_C_AGGREGATE_76616999f4533985534827996102d1e4
struct neverd_aggregate_76616999f4533985534827996102d1e4 {
    uint32_t field_0;
    uint8_t field_1;
};
#endif
_Static_assert(sizeof(struct neverd_aggregate_76616999f4533985534827996102d1e4) == 8, "LLVM aggregate size");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_76616999f4533985534827996102d1e4, field_0) == 0, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_76616999f4533985534827996102d1e4, field_1) == 4, "LLVM aggregate field offset");

#ifndef NEVERD_C_AGGREGATE_77f0c95693d014911b111ecc4f09aea2
#define NEVERD_C_AGGREGATE_77f0c95693d014911b111ecc4f09aea2
struct neverd_aggregate_77f0c95693d014911b111ecc4f09aea2 {
    uint32_t field_0;
    uint32_t field_1;
    uint32_t field_2;
    uint32_t field_3;
};
#endif
_Static_assert(sizeof(struct neverd_aggregate_77f0c95693d014911b111ecc4f09aea2) == 16, "LLVM aggregate size");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_77f0c95693d014911b111ecc4f09aea2, field_0) == 0, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_77f0c95693d014911b111ecc4f09aea2, field_1) == 4, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_77f0c95693d014911b111ecc4f09aea2, field_2) == 8, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_77f0c95693d014911b111ecc4f09aea2, field_3) == 12, "LLVM aggregate field offset");

#ifndef NEVERD_C_AGGREGATE_63d95cec9e01ad5c1d447414c9161164
#define NEVERD_C_AGGREGATE_63d95cec9e01ad5c1d447414c9161164
struct neverd_aggregate_63d95cec9e01ad5c1d447414c9161164 {
    uint32_t field_0;
    uint32_t field_1;
};
#endif
_Static_assert(sizeof(struct neverd_aggregate_63d95cec9e01ad5c1d447414c9161164) == 8, "LLVM aggregate size");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_63d95cec9e01ad5c1d447414c9161164, field_0) == 0, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_63d95cec9e01ad5c1d447414c9161164, field_1) == 4, "LLVM aggregate field offset");

extern unsigned char __ImageBase[];
uint32_t sub_401000(uint32_t arg0);
double sub_401010(uint32_t arg0, uint32_t arg1);
uint32_t sub_401040(uint32_t arg0, uint32_t arg1);
uint32_t sub_401060();
uint32_t sub_401070(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);
uint32_t sub_4010A0(uint32_t arg0, uint32_t arg1, uint32_t arg2);
void sub_4010C0(uint32_t arg0, uint32_t arg1);
void sub_401130(uint32_t arg0, uint32_t arg1, uint32_t arg2);
uint32_t sub_4011B0(uint32_t arg0, uint32_t arg1);
void sub_401240(uint32_t arg0, uint32_t arg1);
void sub_4012E0(uint32_t arg0);
uint32_t sub_401360(uint32_t arg0, uint32_t arg1);
uint32_t sub_401390(uint32_t arg0, uint32_t arg1);
void sub_4013E0(uint32_t arg0);
uint32_t sub_401400(uint32_t arg0, uint32_t arg1, uint32_t arg2);
void sub_401440(uint32_t arg0);
uint32_t sub_4014C0();
uint32_t sub_403CA0(uint32_t arg0);
uint32_t sub_403CC0();
void sub_403CE0(uint32_t arg0, uint32_t arg1);
void sub_403D90(uint32_t arg0, uint32_t arg1);
void sub_403E40(uint32_t arg0, uint32_t arg1);
void sub_403F40(uint32_t arg0, uint32_t arg1);
void sub_404040(uint32_t arg0, uint32_t arg1);
void sub_404120(uint32_t arg0, uint32_t arg1);
void sub_404200(uint32_t arg0, uint32_t arg1);
void sub_404320(uint32_t arg0, uint32_t arg1);
void sub_404440(uint32_t arg0, uint32_t arg1);
void sub_404560(uint32_t arg0, uint32_t arg1);
uint32_t sub_404680();
uint32_t sub_404B10();
void sub_404DA0(uint32_t arg0, uint32_t arg1);
uint32_t sub_404E50();
void sub_404F20(uint32_t arg0);
uint32_t sub_404FA0();
void sub_405080(uint32_t arg0);
uint32_t sub_405140(uint32_t arg0);
void sub_4052B0(uint32_t arg0);
void sub_4053C0(uint32_t arg0);
uint32_t sub_405520(uint32_t arg0, uint32_t arg1);
void sub_405540();
uint32_t sub_405550();
void sub_4055F0();
uint32_t sub_405610(uint32_t arg0);
uint32_t sub_405720(uint32_t arg0);
uint32_t sub_405740(uint32_t arg0, uint32_t arg1);
uint32_t sub_405770();
uint32_t sub_405820();
uint32_t sub_405830();
uint32_t sub_405850();
uint32_t sub_405A40();
void sub_405A50(uint32_t arg0);
uint32_t sub_405A60(uint32_t arg0, uint32_t arg1);
uint32_t sub_405AB0();
uint8_t sub_405AF0(uint32_t arg0);
uint8_t sub_405B30(uint32_t arg0);
uint8_t sub_405BE0(uint32_t arg0);
uint32_t sub_405CC0(uint32_t arg0);
uint8_t sub_405CE0(uint32_t arg0, uint32_t arg1);
uint32_t sub_405D10(uint32_t arg0);
uint32_t sub_405D60();
uint32_t sub_405E10();
uint32_t sub_405E20();
uint32_t sub_405E30();
void sub_405E40();
uint8_t sub_405E50();
uint32_t sub_405E60();
void sub_405E90();
uint32_t sub_405EA0();
uint32_t sub_405EB0();
uint32_t sub_405ED0();
uint32_t sub_405EE0();
uint32_t sub_405EF0();
void sub_405F00(uint32_t arg0);
uint32_t sub_405F10();
uint32_t sub_405F20();
uint32_t sub_405F70();
uint32_t sub_405F80(uint32_t arg0);
uint32_t sub_405FE0();
uint32_t sub_406010();
uint32_t sub_406040(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg31);
void sub_406070(uint32_t arg0);
uint32_t sub_406080();
uint32_t sub_4063B0();
void sub_4063C0(uint32_t arg0);
uint32_t sub_4064C0(uint32_t arg0, uint32_t arg1);
void sub_406550();
void sub_406558();
uint32_t sub_406565(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);
typedef uint64_t neverd_xmm_libm_sse2_log_precise __attribute__((vector_size(16)));
extern neverd_xmm_libm_sse2_log_precise __attribute__((vectorcall)) neverd_libm_sse2_log_precise(neverd_xmm_libm_sse2_log_precise) __asm__("__libm_sse2_log_precise");
static inline uint64_t _libm_sse2_log_precise(unsigned _BitInt(128) bits) __asm__("_neverd_call_libm_sse2_log_precise");
static inline uint64_t _libm_sse2_log_precise(unsigned _BitInt(128) bits) {
    return (uint64_t)__builtin_bit_cast(unsigned _BitInt(128), neverd_libm_sse2_log_precise(__builtin_bit_cast(neverd_xmm_libm_sse2_log_precise, bits)));
}
typedef uint64_t neverd_xmm_libm_sse2_exp_precise __attribute__((vector_size(16)));
extern neverd_xmm_libm_sse2_exp_precise __attribute__((vectorcall)) neverd_libm_sse2_exp_precise(neverd_xmm_libm_sse2_exp_precise) __asm__("__libm_sse2_exp_precise");
static inline uint64_t _libm_sse2_exp_precise(unsigned _BitInt(128) bits) __asm__("_neverd_call_libm_sse2_exp_precise");
static inline uint64_t _libm_sse2_exp_precise(unsigned _BitInt(128) bits) {
    return (uint64_t)__builtin_bit_cast(unsigned _BitInt(128), neverd_libm_sse2_exp_precise(__builtin_bit_cast(neverd_xmm_libm_sse2_exp_precise, bits)));
}
extern void _longjmpex(int32_t *, int32_t);
static uint32_t sub_401240_seh_filter_4199075(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4012E0_seh_filter_4199206(void* exception_pointers, void* arg0, void* frame);
uint64_t _seh_longjmp_unwind(void);
extern __attribute__((returns_twice)) int32_t _setjmp3(int32_t *, int32_t, ...);
static uint32_t sub_4014C0_seh_filter_4199838(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4199958(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4200078(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4200180(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4200339(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4200499(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4200624(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4200761(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4200892(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4201021(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4201151(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4201210(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4201383(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4201442(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4201646(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4203358(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4203535(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4207588(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4207939(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4207988(void* exception_pointers, void* frame);
static uint32_t sub_403CE0_seh_filter_4209998(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_403D90_seh_filter_4210178(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_403E40_seh_filter_4210441(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_403F40_seh_filter_4210702(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404040_seh_filter_4210921(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404120_seh_filter_4211150(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404200_seh_filter_4211340(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404200_seh_filter_4211423(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404320_seh_filter_4211628(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404320_seh_filter_4211716(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404440_seh_filter_4211916(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404440_seh_filter_4212002(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404560_seh_filter_4212209(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404560_seh_filter_4212292(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404B10_seh_filter_4213611(void* exception_pointers, void* frame);
static uint32_t sub_404DA0_seh_filter_4214301(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4053C0_seh_filter_4215891(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4053C0_seh_filter_4215923(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4053C0_seh_filter_4215956(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4053C0_seh_filter_4215976(void* exception_pointers, void* arg0, void* frame);
uint64_t __CxxLongjmpUnwind(void);
uint32_t _CxxThrowException(uint32_t, uint32_t);
extern void _set_app_type(enum _crt_app_type);
extern int32_t _set_fmode(int32_t);
extern int32_t *__p__commode(void);
extern int32_t _configure_narrow_argv(enum _crt_argv_mode);
extern void __setusermatherr(int32_t (*)(struct _exception *));
extern int32_t _configthreadlocale(int32_t);
extern int32_t _initialize_narrow_environment(void);
extern int32_t _set_new_mode(int32_t);
extern int32_t _initterm_e(int32_t (**)(void), int32_t (**)(void));
extern void _initterm(void (**)(void), void (**)(void));
extern void _register_thread_local_exe_atexit_callback(_tls_callback_type);
extern char **_get_initial_narrow_environment(void);
extern char ***__p___argv(void);
extern int32_t *__p___argc(void);
extern void _cexit(void);
extern int32_t _seh_filter_exe(unsigned long, struct _EXCEPTION_POINTERS *);
extern void _c_exit(void);
static uint32_t sub_405850_seh_filter_4217299(void* exception_pointers, void* frame);
extern int32_t _initialize_onexit_table(struct _onexit_table_t *);
static uint32_t sub_405BE0_seh_filter_4217986(void* exception_pointers, void* frame);
extern int32_t _crt_atexit(void (*)(void));
extern int32_t _register_onexit_function(struct _onexit_table_t *, int32_t (*)(void));
extern int32_t _controlfp_s(uint32_t *, uint32_t, uint32_t);
extern void **__current_exception(void);
extern void **__current_exception_context(void);
extern void terminate(void);
uint32_t _except_handler4_common(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __CxxFrameHandler3(uint32_t, uint32_t, uint32_t, uint32_t);
extern __attribute__((stdcall)) uint32_t GetCurrentProcessId(void);
extern __attribute__((stdcall)) uint32_t GetCurrentThreadId(void);
extern __attribute__((stdcall)) void *GetModuleHandleW(const uint16_t *);
extern __attribute__((stdcall)) void GetSystemTimeAsFileTime(void *);
extern __attribute__((stdcall)) void InitializeSListHead(void *);
extern __attribute__((stdcall)) int32_t IsProcessorFeaturePresent(uint32_t);
extern __attribute__((stdcall)) int32_t QueryPerformanceCounter(int64_t *);
extern __attribute__((stdcall)) void RaiseException(uint32_t, uint32_t, uint32_t, const uintptr_t *);
extern __attribute__((stdcall)) void *SetUnhandledExceptionFilter(int32_t (__attribute__((stdcall)) *)(void *));
extern FILE *__acrt_iob_func(uint32_t);
extern int32_t __stdio_common_vfprintf(uint64_t, FILE *, const char *, _locale_t, char *);
/* neverd.image: 0x400000 (original loaded image storage) */
extern uint8_t unk_400000[46872];
/* neverd.image-code: 0x4070F8=sub_405770 0x4070F8=sub_405770 0x4070F8=sub_405770 0x4070F8=sub_405770 0x4070F8=sub_405770 0x4070F8=sub_405770 0x4070F8=sub_405770 0x4070F8=sub_405770 0x4070F8=sub_405770 0x4070F8=sub_405770 0x4070F8=sub_405770 0x4070F8=sub_405770 0x4070F8=sub_405770 0x4070F8=sub_405770 0x4070F8=sub_405770 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 0x40780C=sub_405740 */

uint32_t sub_401000(uint32_t arg0) {
    return arg0;
}

double sub_401010(uint32_t arg0, uint32_t arg1) {
    uint64_t call4;
    double v0;
    double v1;
    uint64_t v5;
    uint64_t call196;
    uint64_t ld2;
    double v7;
    long double x87_extend8;
    _Alignas(16) uint8_t frame0[96];

    call4 = _libm_sse2_log_precise((__uint128_t)((uint64_t)((((uint64_t)((uint64_t)((uint32_t)(arg1)) << 0x20)) | (uint64_t)((uint32_t)(arg0))))));
    v0 = 0;
    { uint64_t bitcast_source9 = call4;
        __builtin_memcpy(&v0, &bitcast_source9, 8);
    }
    v1 = 0;
    { uint64_t bitcast_source10 = call4;
        __builtin_memcpy(&v1, &bitcast_source10, 8);
    }
    v5 = 0;
    { double bitcast_source11 = (v0 + v1);
        __builtin_memcpy(&v5, &bitcast_source11, 8);
    }
    call196 = _libm_sse2_exp_precise((__uint128_t)((uint64_t)(v5)));
    *(uint64_t *)((char*)&frame0 + 8) = call196;
    ld2 = *(uint64_t *)((char*)&frame0 + 8);
    v7 = 0;
    { uint64_t bitcast_source12 = ld2;
        __builtin_memcpy(&v7, &bitcast_source12, 8);
    }
    x87_extend8 = neverd_x87_extend64(v7);
    return (double)x87_extend8;
}

uint32_t sub_401040(uint32_t arg0, uint32_t arg1) {
    uint32_t atomic_old0;

    atomic_old0 = ({ uint32_t neverd_atomic_value = (uint32_t)(uintptr_t)(arg1); __asm__ __volatile__("lock xaddl %0, (%1)" : "+r"(neverd_atomic_value) : "r"((uint32_t)(uintptr_t)((void*)(uint64_t)((uint32_t)(arg0)))) : "memory", "cc"); neverd_atomic_value; });
    return (atomic_old0 + arg1);
}

uint32_t sub_401060();

uint32_t sub_401070(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);

uint32_t sub_4010A0(uint32_t arg0, uint32_t arg1, uint32_t arg2) {
    _Alignas(16) struct {
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
    } frame0;

    frame0.var_m4 = 0;
    frame0.var_m8 = 0;
    frame0.var_mC = 0;
    frame0.var_m10 = -1073741675;
    RaiseException(-1073741675, frame0.var_mC, frame0.var_m8, (const uintptr_t *)(uintptr_t)(frame0.var_m4));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg2))) = (arg1 + arg0);
    return arg2;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4010C0, 0x401130) */
void sub_4010C0(uint32_t arg0, uint32_t arg1) {
    _Alignas(16) struct {
        uint32_t var_m30;
        uint8_t gap4[12];
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

L_seh_try_begin_0_0:
    __try {
        frame0.var_m20 = 1;
        frame0.var_m30 = arg0;
        sub_4013E0(arg0);
        frame0.var_m20 = 0;
L_seh_try_end_0_1:
    } __finally {
        if (AbnormalTermination()) {
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = ((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)frame0.var_m20 != 0)) & 0x1))))) + 100);
        }
    }
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = ((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)frame0.var_m20 != 0)) & 0x1))))) + 100);
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401130, 0x4011A5) */
void sub_401130(uint32_t arg0, uint32_t arg1, uint32_t arg2) {
    _Alignas(16) struct {
        uint8_t gap0[8];
        uint32_t var_m38;
        uint32_t var_m34;
        uint32_t var_m30;
        uint8_t gap14[12];
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

L_seh_try_begin_0_0:
    __try {
        frame0.var_m20 = 1;
        frame0.var_m30 = 0;
        frame0.var_m34 = arg1;
        frame0.var_m38 = arg0;
        sub_401400(arg0, arg1, 0);
        frame0.var_m20 = 0;
L_seh_try_end_0_1:
    } __finally {
        if (AbnormalTermination()) {
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg2))) = ((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)frame0.var_m20 != 0)) & 0x1))))) + 100);
        }
    }
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg2))) = ((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)frame0.var_m20 != 0)) & 0x1))))) + 100);
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4011B0, 0x401237) */
uint32_t sub_4011B0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld610;
    void* memptr761;
    uint32_t ld812;
    uint32_t add833;
    uint32_t ld864;
    uint32_t add885;
    uint32_t ld916;
    uint32_t ld104_normal8;
    uint32_t ld112_normal9;
    uint32_t ld11210;
    uint32_t ld10411;
    _Alignas(16) struct {
        uint8_t gap0[8];
        uint32_t var_m38;
        uint32_t var_m34;
        uint32_t var_m30;
        uint32_t var_m2C;
        uint8_t gap18[12];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint8_t gap2C[100];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld610 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld610 + 1);
            frame0.var_m2C = 0;
            frame0.var_m30 = 0;
            frame0.var_m34 = 0;
            memptr761 = (void*)(uint32_t)(uintptr_t)(&frame0.var_m38);
            frame0.var_m38 = -1073741675;
            ld812 = *((uint32_t volatile*)(&frame0.var_m34));
            add833 = (uint32_t)(uintptr_t)(&frame0.var_m38) + 8;
            ld864 = *((uint32_t volatile*)(&frame0.var_m30));
            add885 = (uint32_t)(uintptr_t)(&frame0.var_m38) + 0xC;
            ld916 = *((uint32_t volatile*)(&frame0.var_m2C));
            RaiseException(-1073741675, ld812, ld864, (const uintptr_t *)(uintptr_t)(ld916));
            neverd_seh_normal = 1;
            goto L_bb_6_normal;
        } __finally {
            if (!neverd_seh_normal) {
                ld10411 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld10411 + 1);
            }
        }
L_bb_6_normal:
        neverd_seh_normal = 0;
        ld104_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld104_normal8 + 1);
        neverd_seh_normal = 1;
        goto L_bb_8_normal;
    } __finally {
        if (!neverd_seh_normal) {
            ld11210 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld11210 + 1);
            frame0.var_m18 = 1;
            frame0.var_m1C = arg0;
            _longjmpex((int32_t *)(uintptr_t)(arg0), 1);
            __builtin_unreachable();
        }
    }
L_bb_8_normal:
    ld112_normal9 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld112_normal9 + 1);
    frame0.var_m18 = 1;
    frame0.var_m1C = arg0;
    _longjmpex((int32_t *)(uintptr_t)(arg0), 1);
    __builtin_unreachable();
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401240, 0x4012E0) */
void sub_401240(uint32_t arg0, uint32_t arg1) {
    uint32_t ld174_normal1;
    uint32_t ld1382;
    uint32_t ld174_local_unwind3;
    uint32_t ld1744;
    uint32_t arg0_filter5;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m2C;
        uint8_t gap8[120];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter5 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m2C = arg0;
            sub_4013E0(arg0);
            neverd_seh_normal = 1;
            goto L_bb_12_normal;
        } __except ((int32_t)sub_401240_seh_filter_4199075((void *)GetExceptionInformation(), &arg0_filter5, &frame0)) {
            neverd_seh_normal = 1;
            goto L_bb_9;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld1744 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld1744 + 1);
        }
    }
L_bb_12_normal:
    ld174_normal1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld174_normal1 + 1);
    goto L_bb_7;
L_bb_7:
    return;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        ld1382 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1382 + 1);
        neverd_seh_normal = 1;
        goto L_bb_12_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            ld1744 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld1744 + 1);
        }
    }
L_bb_12_local_unwind:
    ld174_local_unwind3 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld174_local_unwind3 + 1);
    goto L_bb_11;
L_bb_11:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4012E0, 0x401359) */
void sub_4012E0(uint32_t arg0) {
    uint32_t ld780;
    void* memptr937;
    uint32_t ld981;
    uint32_t add1008;
    uint32_t ld1032;
    uint32_t add1059;
    uint32_t ld1083;
    uint32_t ld13811;
    uint32_t ld14812;
    uint32_t arg0_filter13;
    _Alignas(16) struct {
        uint8_t gap0[8];
        uint32_t var_m38;
        uint32_t var_m34;
        uint32_t var_m30;
        uint32_t var_m2C;
        uint8_t gap18[120];
    } frame0;

    arg0_filter13 = arg0;
L_seh_try_begin_0_0:
    __try {
        ld780 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld780 + 5);
        frame0.var_m2C = 0;
        frame0.var_m30 = 0;
        frame0.var_m34 = 0;
        memptr937 = (void*)(uint32_t)(uintptr_t)(&frame0.var_m38);
        frame0.var_m38 = -1073741675;
        ld981 = *((uint32_t volatile*)(&frame0.var_m34));
        add1008 = (uint32_t)(uintptr_t)(&frame0.var_m38) + 8;
        ld1032 = *((uint32_t volatile*)(&frame0.var_m30));
        add1059 = (uint32_t)(uintptr_t)(&frame0.var_m38) + 0xC;
        ld1083 = *((uint32_t volatile*)(&frame0.var_m2C));
        RaiseException(-1073741675, ld981, ld1032, (const uintptr_t *)(uintptr_t)(ld1083));
L_seh_try_end_0_1:
    } __except ((int32_t)sub_4012E0_seh_filter_4199206((void *)GetExceptionInformation(), &arg0_filter13, &frame0)) {
L_bb_4:
        ld13811 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld13811 + 7);
        goto L_bb_6;
    }
L_bb_6:
    ld14812 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld14812 + 9);
    return;
}

uint32_t sub_401360(uint32_t arg0, uint32_t arg1) {
    uint32_t ld0;
    uint32_t ld211;
    uint8_t ld252;
    uint32_t ld313;
    uint32_t ld394;

    ld0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    ld211 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld0)));
    if ((unsigned)ld211 == (unsigned)-1073741823) {
        ld252 = *(uint8_t *)((void*)(uint64_t)((uint32_t)((ld0 + 4))));
        if ((uint8_t)(((ld252 & 0x10))) == (uint8_t)(0)) {
            ld313 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld313 + 0xB);
            return 1;
        }
    }
    ld394 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld394 + 0xD);
    return 0;
}

uint32_t sub_401390(uint32_t arg0, uint32_t arg1) {
    uint32_t ld3;
    uint32_t ld454;
    uint8_t ld505;
    uint32_t ld566;
    uint32_t ld988;
    uint8_t ld1119;
    uint32_t ld12110;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[84];
    } frame0;

    ld3 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    ld454 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld3)));
    if ((unsigned)ld454 != (unsigned)-1073741675) {
        goto L_bb_4;
    }
    ld505 = *(uint8_t *)((void*)(uint64_t)((uint32_t)((ld3 + 4))));
    if ((uint8_t)(((ld505 & 0x10))) == (uint8_t)(0)) {
        ld566 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld566 + 0x11);
        frame0.var_m8 = 0;
        frame0.var_mC = 0;
        frame0.var_m10 = 0;
        frame0.var_m14 = -1073741823;
        RaiseException(-1073741823, frame0.var_m10, frame0.var_mC, (const uintptr_t *)(uintptr_t)(frame0.var_m8));
    }
L_bb_3:
    ld988 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld988 + 0x17);
    return 1;
L_bb_4:
    if ((unsigned)ld454 != (unsigned)-1073741823) {
        goto L_bb_3;
    }
    ld1119 = *(uint8_t *)((void*)(uint64_t)((uint32_t)((ld3 + 4))));
    if ((uint8_t)(((ld1119 & 0x10))) == (uint8_t)(0)) {
        goto L_bb_3;
    }
    ld12110 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld12110 + 0x13);
    return 0;
}

void sub_4013E0(uint32_t arg0) {
    uint32_t ld0;
    uint32_t ld211;
    uint32_t ld262;
    _Alignas(16) struct {
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[80];
    } frame0;

    frame0.var_m4 = 0;
    frame0.var_m8 = 0;
    frame0.var_mC = 0;
    frame0.var_m10 = arg0;
    ld0 = frame0.var_mC;
    ld211 = frame0.var_m8;
    ld262 = frame0.var_m4;
    RaiseException(arg0, ld0, ld211, (const uintptr_t *)(uintptr_t)(ld262));
    return;
}

uint32_t sub_401400(uint32_t arg0, uint32_t arg1, uint32_t arg2) {
    uint32_t ld0;
    uint32_t call1;
    uint32_t add392;
    uint32_t ld573;
    uint32_t ld614;
    _Alignas(16) struct {
        uint32_t var_m10;
        uint32_t var_mC;
        uint8_t gap8[88];
    } frame0;

    if ((uint8_t)(arg2) == (uint8_t)(0)) {
        ld573 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
        ld614 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld614 + ld573);
        return arg0;
    }
    frame0.var_mC = 0;
    frame0.var_m10 = arg1;
    ld0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    call1 = sub_401040(arg1, 0);
    add392 = call1 + ld0;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = add392;
    return add392;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401440, 0x4014B4) */
void sub_401440(uint32_t arg0) {
    uint32_t ld660;
    uint32_t ld73_normal1;
    uint32_t ld109_local_unwind2;
    uint32_t ld1093;
    uint32_t ld734;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_10_local_unwind;
        #endif
        __try {
            ld660 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld660 + 1);
            neverd_seh_normal = 1;
            goto L_bb_6_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup5:
                goto seh_cleanup6;
seh_cleanup6:
                goto seh_cleanup7;
seh_cleanup7:
                ld734 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld734 + 1);
                neverd_seh_normal = 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_10_local_unwind;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_6_normal:
        neverd_seh_normal = 0;
        ld73_normal1 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld73_normal1 + 1);
        neverd_seh_normal = 1;
        goto L_bb_10_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            ld1093 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld1093 + 1);
        }
    }
L_bb_10_local_unwind:
    ld109_local_unwind2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld109_local_unwind2 + 1);
    goto L_bb_9;
L_bb_9:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4014C0, 0x403CE0) */

#ifndef __NEVERD_REGISTRATION_CAPTURE
#define __NEVERD_REGISTRATION_CAPTURE
#if defined(__clang__) && defined(_MSC_VER) && defined(__i386__)
extern void __stdcall __neverd_eh3_unwind(void *) __asm__("__seh_longjmp_unwind@4");
static void __stdcall __neverd_parent_unwind(void *context) {
    uint32_t local[16];
    __builtin_memcpy(local, context, sizeof(local));
    if (local[6] && local[6] != UINT32_MAX)
        local[0] = local[6] + 16;
    __neverd_eh3_unwind(local);
}
static int __neverd_current_level(void) {
    uintptr_t registration = *(volatile unsigned __attribute__((address_space(257))) *)0;
    return ((volatile int *)registration)[3];
}
#define __neverd_eh3_setjmp(buf, count, unwind, level) \
    _setjmp3((buf), 2, (uint32_t)(void *)__neverd_parent_unwind, __neverd_current_level())
#define __neverd_eh4_setjmp(buf, count, unwind, level, cookie) \
    __neverd_eh3_setjmp(buf, count, unwind, level)
#else
#define __neverd_eh3_setjmp _setjmp3
#define __neverd_eh4_setjmp _setjmp3
#endif
#endif
#if defined(__clang__) && defined(_MSC_VER)
__attribute__((optnone))
#endif
uint32_t sub_4014C0() {
    uint32_t call62;
    uint32_t call355663;
    uint32_t ld3623_normal64;
    uint32_t ld359865;
    uint32_t call360966;
    uint32_t call364167;
    uint32_t call365468;
    uint32_t add368769;
    uint32_t EAX_18_070;
    uint32_t call370771;
    uint32_t call372072;
    uint32_t call373373;
    uint32_t ld376774;
    uint32_t ld377275;
    uint32_t ld377776;
    uint32_t ld380078;
    uint32_t sub381479;
    uint32_t EAX_28_080;
    uint32_t call383481;
    uint32_t call384782;
    uint32_t call386083;
    uint32_t ld389484;
    uint32_t ld389985;
    uint32_t ld390486;
    uint32_t ld392988;
    uint32_t add394389;
    uint32_t EAX_38_090;
    uint32_t call396391;
    uint32_t call397692;
    uint32_t call398993;
    uint32_t ld401394;
    uint32_t ld401795;
    uint32_t add401896;
    uint32_t add403797;
    uint32_t EAX_49_098;
    uint32_t call405799;
    uint32_t call4070100;
    uint32_t call4083101;
    uint32_t ld4121102;
    uint32_t ld4126103;
    uint32_t ld4131104;
    uint32_t ld4175_normal106;
    uint32_t ld4181_normal107;
    uint32_t ld4169108;
    uint32_t ld4206109;
    uint32_t EAX_63_0110;
    uint32_t call4228111;
    uint32_t call4241112;
    uint32_t call4254113;
    uint32_t ld4282114;
    uint32_t ld4286115;
    uint32_t ld4317_normal116;
    uint32_t ld4323_normal117;
    uint32_t ld4311118;
    uint32_t ld4348119;
    uint32_t EAX_79_0120;
    uint32_t call4370121;
    uint32_t call4383122;
    uint32_t call4396123;
    uint32_t ld4434125;
    uint32_t add4466126;
    uint32_t EAX_92_0127;
    uint32_t call4486128;
    uint32_t call4499129;
    uint32_t call4512130;
    uint32_t ld4564132;
    uint32_t add4597133;
    uint32_t EAX_106_0134;
    uint32_t call4617135;
    uint32_t call4630136;
    uint32_t call4643137;
    uint32_t ld4688139;
    uint32_t sub4721140;
    uint32_t EAX_120_0141;
    uint32_t call4741142;
    uint32_t call4754143;
    uint32_t call4767144;
    uint32_t ld4820146;
    uint32_t sub4853147;
    uint32_t EAX_134_0148;
    uint32_t call4873149;
    uint32_t call4886150;
    uint32_t call4899151;
    uint32_t ld4933153;
    uint32_t ld4994155;
    uint32_t ld5028156;
    uint32_t call5042157;
    uint32_t call5055158;
    uint32_t add5071159;
    uint32_t EAX_157_0160;
    uint32_t EAX_158_0161;
    uint32_t call5091162;
    uint32_t call5104163;
    uint32_t call5117164;
    uint32_t ld5165166;
    uint32_t ld5226168;
    uint32_t ld5261169;
    uint32_t call5275170;
    uint32_t call5288171;
    uint32_t add5304172;
    uint32_t EAX_182_0173;
    uint32_t EAX_183_0174;
    uint32_t call5324175;
    uint32_t call5337176;
    uint32_t call5350177;
    uint32_t ld5393179;
    uint32_t EAX_191_0180;
    uint32_t call5408181;
    uint32_t ld5450182;
    uint32_t ld5474183;
    uint32_t call5491184;
    uint32_t call5504185;
    uint32_t ld5538_normal186;
    uint32_t EBP_51_0187;
    uint32_t sub5547188;
    uint32_t ld5565189;
    uint32_t call5579190;
    uint32_t call5605191;
    uint32_t call5618192;
    uint32_t ld5737_normal194;
    uint32_t ld5677195;
    uint32_t call5690196;
    uint32_t ld5707197;
    uint32_t ld5737_local_unwind198;
    uint32_t ld5731199;
    uint32_t call5761200;
    uint32_t call5774201;
    uint32_t ld5809_normal202;
    uint32_t EBP_57_0203;
    uint32_t add5817204;
    uint32_t ld5832205;
    uint32_t sub5839206;
    uint32_t call5846207;
    uint32_t call5872208;
    uint32_t call5885209;
    uint32_t add5906210;
    uint32_t ld5944212;
    uint32_t call5957213;
    uint32_t call5983214;
    uint32_t call5996215;
    uint32_t add6017216;
    uint32_t ld6052218;
    uint32_t call6065219;
    uint32_t call6097220;
    uint32_t call6110221;
    uint32_t add6125222;
    uint32_t call6143223;
    uint32_t add6167224;
    uint32_t call6186225;
    uint32_t call6199226;
    uint32_t call6212227;
    uint32_t add6227228;
    uint32_t call6245229;
    uint32_t add6269230;
    uint32_t call6288231;
    uint32_t call6301232;
    uint32_t call6314233;
    uint32_t add6331234;
    uint32_t ld6365236;
    uint32_t add6422_normal237;
    uint32_t ld6386238;
    uint32_t call6399239;
    uint32_t call6438240;
    uint32_t call6451241;
    uint32_t add6466242;
    uint32_t call6484243;
    uint32_t add6508244;
    uint32_t add6520245;
    uint32_t EAX_311_0246;
    uint32_t call6540247;
    uint32_t call6553248;
    uint32_t call6566249;
    uint32_t call6598250;
    uint32_t ld6617251;
    uint32_t ld6645252;
    uint32_t ld6650253;
    uint32_t ld6655254;
    uint32_t ld6700_normal256;
    uint32_t ld12947_normal257;
    uint32_t add6727258;
    uint32_t add6739259;
    uint32_t EAX_330_0260;
    uint32_t call6759261;
    uint32_t call6772262;
    uint32_t call6785263;
    uint32_t call6817264;
    uint32_t add6867265;
    uint32_t add6879266;
    uint32_t EAX_349_0267;
    uint32_t call6899268;
    uint32_t call6912269;
    uint32_t call6925270;
    uint32_t call6957271;
    uint32_t add7007272;
    uint32_t add7019273;
    uint32_t EAX_365_0274;
    uint32_t call7039275;
    uint32_t call7052276;
    uint32_t call7065277;
    uint32_t ld7085278;
    uint32_t ld7151280;
    uint32_t ld7164281;
    uint32_t add7171282;
    uint32_t EAX_383_0283;
    uint32_t call7191284;
    uint32_t call7204285;
    uint32_t call7217286;
    uint32_t ld7269288;
    uint32_t add7302289;
    uint32_t EAX_397_0290;
    uint32_t call7322291;
    uint32_t call7335292;
    uint32_t call7348293;
    uint32_t call7361294;
    uint32_t call7374295;
    uint8_t DL_194_0_low296;
    uint32_t EDX_194_0297;
    uint32_t ECX_205_0298;
    uint32_t EAX_405_0299;
    uint32_t ld7402300;
    uint32_t add7403301;
    uint32_t ld7414302;
    uint32_t ld7421303;
    uint32_t ECX_222_0304;
    uint32_t EAX_430_0305;
    uint32_t add7424306;
    uint32_t ECX_223_0307;
    uint32_t EAX_432_0308;
    uint32_t add7429309;
    uint32_t call7445310;
    uint32_t call7458311;
    uint32_t call7471312;
    uint8_t CL_201_0_low313;
    uint32_t ECX_211_0314;
    uint32_t ESI_30_0315;
    uint32_t EAX_413_0316;
    uint32_t ld7514317;
    uint32_t add7539318;
    uint32_t EAX_421_0319;
    uint32_t add7546320;
    uint32_t call7581321;
    uint32_t call7594322;
    uint32_t call7607323;
    uint8_t DL_211_0_low324;
    uint32_t EDX_211_0325;
    uint32_t ECX_225_0326;
    uint32_t EAX_435_0327;
    uint32_t ld7637328;
    uint32_t add7638329;
    uint32_t ld7649330;
    uint32_t add7650331;
    uint32_t ld7661332;
    uint32_t ECX_243_0333;
    uint32_t EAX_463_0334;
    uint32_t add7665335;
    uint32_t ld7675336;
    uint32_t ld7682337;
    uint32_t ECX_245_0338;
    uint32_t EAX_468_0339;
    uint32_t add7685340;
    uint32_t ECX_246_0341;
    uint32_t EAX_470_0342;
    uint32_t add7690343;
    uint32_t call7706344;
    uint32_t call7719345;
    uint32_t call7732346;
    uint8_t CL_221_0_low347;
    uint32_t ECX_231_0348;
    uint32_t ESI_37_0349;
    uint32_t EAX_443_0350;
    uint32_t ld7835_local_unwind351;
    uint32_t ld7841_local_unwind352;
    uint32_t ld7775353;
    uint32_t ld7835_normal354;
    uint32_t ld7841_normal355;
    uint32_t ld7799356;
    uint32_t add7821357;
    uint32_t EAX_454_0358;
    uint32_t add7828359;
    uint32_t call7882360;
    uint32_t call7895361;
    uint32_t call7908362;
    uint8_t DL_230_0_low363;
    uint32_t EDX_230_0364;
    uint32_t ECX_248_0365;
    uint32_t EAX_475_0366;
    uint32_t ld7962_normal367;
    uint32_t ld7968_normal368;
    uint32_t EAX_485_0369;
    uint32_t t56_201_0370;
    uint32_t add7972371;
    uint32_t call7988372;
    uint32_t call8001373;
    uint32_t call8014374;
    uint8_t CL_247_0_low375;
    uint32_t ECX_257_0376;
    uint32_t ESI_46_0377;
    uint32_t EAX_486_0378;
    uint32_t ld8063_normal379;
    uint32_t ld8069_normal380;
    uint32_t t56_204_0381;
    uint32_t EBP_100_0382;
    uint32_t ld8095383;
    uint32_t add8110384;
    uint32_t call8125385;
    uint32_t call8138386;
    uint32_t call8151387;
    uint8_t DL_245_0_low388;
    uint32_t EDX_245_0389;
    uint32_t ECX_266_0390;
    uint32_t EAX_502_0391;
    uint32_t ld8226_normal392;
    uint32_t ld8232_normal393;
    uint32_t ld8204394;
    uint32_t ld8245_normal395;
    uint32_t ld8251_normal396;
    uint32_t EAX_517_0397;
    uint32_t t56_212_0398;
    uint32_t add8254399;
    uint32_t call8269400;
    uint32_t call8282401;
    uint32_t call8295402;
    uint8_t DL_254_0_low403;
    uint32_t EDX_254_0404;
    uint32_t ECX_277_0405;
    uint32_t ESI_51_0406;
    uint32_t EAX_518_0407;
    uint32_t ld8328408;
    uint32_t EAX_521_0409;
    uint32_t call8341410;
    uint32_t add8351411;
    uint32_t ld8364412;
    uint32_t ld8371413;
    uint32_t ECX_295_0414;
    uint32_t EAX_544_0415;
    uint32_t add8372416;
    uint32_t add8373417;
    uint32_t call8378418;
    uint32_t call8391419;
    uint8_t DL_260_0_low420;
    uint32_t EDX_260_0421;
    uint32_t ECX_283_0422;
    uint32_t ESI_53_0423;
    uint32_t EAX_527_0424;
    uint32_t ld8439425;
    uint32_t EAX_535_0426;
    uint32_t call8453427;
    uint32_t add8497428;
    uint32_t add8498429;
    uint32_t call8522430;
    uint32_t call8535431;
    uint8_t DL_272_0_low432;
    uint32_t EDX_272_0433;
    uint32_t ECX_298_0434;
    uint32_t EAX_548_0435;
    uint32_t ld8568436;
    uint32_t EAX_551_0437;
    uint32_t call8581438;
    uint32_t add8592439;
    uint32_t ld8603440;
    uint32_t add8604441;
    uint32_t ld8615442;
    uint32_t ECX_317_0443;
    uint32_t EAX_578_0444;
    uint32_t add8618445;
    uint32_t ld8628446;
    uint32_t ld8635447;
    uint32_t ECX_319_0448;
    uint32_t EAX_583_0449;
    uint32_t add8637450;
    uint32_t call8642451;
    uint32_t call8655452;
    uint8_t DL_278_0_low453;
    uint32_t EDX_278_0454;
    uint32_t ECX_304_0455;
    uint32_t ESI_59_0456;
    uint32_t EAX_557_0457;
    uint32_t ld8790_local_unwind458;
    uint32_t ld8796_local_unwind459;
    uint32_t ld8703460;
    uint32_t EAX_568_0461;
    uint32_t call8717462;
    uint32_t ld8790_normal463;
    uint32_t ld8796_normal464;
    uint32_t ld8755465;
    uint32_t add8782466;
    uint32_t add8783467;
    uint32_t call8826468;
    uint32_t call8839469;
    uint32_t ld8874_normal470;
    uint32_t add8875_normal471;
    uint32_t EAX_590_0472;
    uint32_t EBP_116_0473;
    uint32_t add8882474;
    uint32_t sub8889475;
    uint32_t call8896476;
    uint32_t call8909477;
    uint32_t call8922478;
    uint32_t ld8957_normal479;
    uint32_t EBP_117_0480;
    uint32_t ld8983481;
    uint32_t call8998482;
    uint32_t call9024483;
    uint32_t call9037484;
    uint32_t ld9092_normal485;
    uint32_t ld9070486;
    uint32_t ld9105_normal487;
    uint32_t add9106_normal488;
    uint32_t EAX_619_0489;
    uint32_t EBP_121_0490;
    uint32_t add9113491;
    uint32_t sub9120492;
    uint32_t call9127493;
    uint32_t call9140494;
    uint32_t call9153495;
    uint32_t ld9178496;
    uint32_t ld9195497;
    uint32_t ld9201498;
    uint32_t add9202499;
    uint32_t EAX_630_0500;
    uint32_t call9213501;
    uint32_t EAX_632_0502;
    uint32_t call9234503;
    uint32_t call9248504;
    uint32_t ld9268505;
    uint32_t ld9297506;
    uint32_t EAX_640_0507;
    uint32_t call9316508;
    uint32_t EAX_643_0509;
    uint32_t call9337510;
    uint32_t call9350511;
    uint32_t ld9371512;
    uint32_t ld9387513;
    uint32_t ld9395514;
    uint32_t add9396515;
    uint32_t add9403516;
    uint32_t ld9414517;
    uint32_t EAX_659_0518;
    uint32_t add9417519;
    uint32_t EAX_661_0520;
    uint32_t call9427521;
    uint32_t EAX_663_0522;
    uint32_t call9448523;
    uint32_t call9462524;
    uint32_t ld9482525;
    uint32_t ld9516_local_unwind526;
    uint32_t ld9510527;
    uint32_t EAX_671_0528;
    uint32_t call9529529;
    uint32_t EAX_674_0530;
    uint32_t call9563531;
    uint32_t call9576532;
    uint32_t ld9597533;
    uint32_t ld9630_normal534;
    uint32_t add9631_normal535;
    uint32_t EAX_687_0536;
    uint32_t EAX_688_0537;
    uint32_t call9642538;
    uint32_t EAX_690_0539;
    uint32_t call9663540;
    uint32_t call9677541;
    uint32_t ld9697542;
    uint32_t ld9730_normal543;
    uint32_t EBP_139_0544;
    uint32_t ld9756545;
    uint32_t EAX_705_0546;
    uint32_t call9775547;
    uint32_t EAX_707_0548;
    uint32_t call9796549;
    uint32_t call9810550;
    uint32_t ld9830551;
    uint32_t ld9883_normal552;
    uint32_t ld9861553;
    uint32_t ld9896_normal554;
    uint32_t add9897_normal555;
    uint32_t EAX_721_0556;
    uint32_t EAX_722_0557;
    uint32_t call9908558;
    uint32_t EAX_724_0559;
    uint32_t call9929560;
    uint32_t call9943561;
    uint32_t call996413751562;
    uint32_t ld10029_normal563;
    uint32_t ld10001564;
    uint32_t call10014565;
    uint32_t call10048566;
    uint32_t call10061567;
    uint32_t EDI_15_0568;
    uint32_t ESI_64_0569;
    uint32_t call1009513752570;
    uint32_t ld10173_normal571;
    uint32_t ld10131572;
    uint32_t call10144573;
    uint32_t add10155574;
    uint32_t add10162575;
    uint32_t call10192576;
    uint32_t call10205577;
    uint32_t ld10230578;
    uint32_t ld10289_normal579;
    uint32_t ld10261580;
    uint32_t call10274581;
    uint32_t call10308582;
    uint32_t call10321583;
    uint32_t call1034713753584;
    uint32_t ld10410_normal585;
    uint32_t ld10416_normal586;
    uint32_t ld10384587;
    uint32_t call1039113754588;
    uint32_t ESI_69_0589;
    uint32_t ld10479_normal590;
    uint32_t ld10451591;
    uint32_t call10464592;
    uint32_t call10498593;
    uint32_t call10511594;
    uint32_t call1053713755595;
    uint32_t ld10634_normal596;
    uint32_t ld10642_normal597;
    uint32_t ld10575598;
    uint32_t ld10656_normal599;
    uint32_t ld10605600;
    uint32_t call10618601;
    uint32_t call10675602;
    uint32_t call10688603;
    uint32_t ld10723604;
    uint32_t ld10728605;
    uint32_t ld10733606;
    uint32_t ld10758608;
    uint32_t ld10777609;
    uint32_t ld10832_normal610;
    uint32_t ld10802611;
    uint32_t EAX_805_0612;
    uint32_t call10817613;
    uint32_t call10851614;
    uint32_t call10864615;
    uint32_t ld10946_normal616;
    uint32_t ld10977_normal_normal617;
    uint32_t ld10905618;
    uint32_t call10918619;
    uint32_t call11002620;
    uint32_t call11015621;
    uint32_t call11028622;
    uint32_t call11041623;
    uint32_t ld11076624;
    uint32_t ld11081625;
    uint32_t ld11086626;
    uint32_t ld11111628;
    uint32_t ld11126629;
    uint32_t ld11149630;
    uint32_t ld11154631;
    uint32_t ld11159632;
    uint32_t ld11184634;
    uint32_t add11198635;
    uint32_t EAX_837_0636;
    uint32_t EAX_838_0637;
    uint32_t call11218638;
    uint32_t call11231639;
    uint32_t call11244640;
    uint32_t ld11264641;
    uint32_t ld11288642;
    uint32_t ld11293643;
    uint32_t ld11298644;
    uint32_t ld11322646;
    uint32_t add11329647;
    uint32_t EAX_850_0648;
    uint32_t call11349649;
    uint32_t call11362650;
    uint32_t call11375651;
    uint32_t call11388652;
    uint32_t call11401653;
    uint32_t ld11423654;
    uint32_t call11428655;
    uint32_t and11447656;
    uint32_t call11466657;
    void* memptr11485658;
    double call1149513760659;
    double x87_narrow660;
    uint64_t v661;
    void* memptr11517662;
    double call1152713761663;
    double x87_narrow11540664;
    uint64_t v665;
    uint32_t ld11551666;
    uint32_t add11553667;
    uint32_t ld11559668;
    uint32_t EDI_24_0669;
    uint32_t ESI_81_0670;
    uint32_t add11568671;
    uint32_t ld11574672;
    uint32_t EDI_26_0673;
    uint32_t ESI_84_0674;
    uint32_t call11589675;
    uint32_t call11602676;
    uint32_t ld11619677;
    uint32_t call11637678;
    uint32_t call11650679;
    uint32_t ld11692_normal680;
    uint32_t ld11714_normal681;
    uint32_t ld11719_normal682;
    uint32_t ld11724_normal683;
    uint32_t ld11685685;
    uint32_t add11750686;
    uint32_t EAX_884_0687;
    uint32_t call11770688;
    uint32_t call11783689;
    uint32_t call11796690;
    uint32_t ld11830691;
    uint32_t ld11835692;
    uint32_t ld11840693;
    uint32_t ld11882_normal695;
    uint32_t ld11904_normal696;
    uint32_t ld11909_normal697;
    uint32_t ld11914_normal698;
    uint32_t ld11875700;
    uint32_t add11940701;
    uint32_t EAX_896_0702;
    uint32_t call11960703;
    uint32_t call11973704;
    uint32_t call11986705;
    uint32_t ld12009706;
    uint32_t ld12030_normal707;
    uint32_t ld12042_normal708;
    uint32_t ld12046_normal709;
    uint32_t ld12052_normal710;
    uint32_t ld12057_normal711;
    uint32_t ld12068_normal712;
    uint32_t ld12024713;
    uint32_t add12082714;
    uint32_t ld12093715;
    uint32_t ESI_90_0716;
    uint32_t EAX_913_0717;
    uint32_t call12108718;
    uint32_t call12121719;
    uint32_t call12134720;
    uint32_t ld12158721;
    uint32_t ld12162722;
    uint32_t ld12166723;
    uint32_t ld12177724;
    uint32_t ld12210_normal725;
    uint32_t ld12222_normal726;
    uint32_t ld12226_normal727;
    uint32_t ld12231_normal728;
    uint32_t ld12242_normal729;
    uint32_t ld12198730;
    uint32_t add12256731;
    uint32_t ld12267732;
    uint32_t ESI_93_0733;
    uint32_t EAX_933_0734;
    uint32_t call12282735;
    uint32_t call12295736;
    uint32_t call12308737;
    uint32_t ld12324738;
    uint32_t ld12328739;
    uint32_t ld12332740;
    uint32_t ld12380_normal741;
    uint32_t ld12392_normal742;
    uint32_t ld12396_normal743;
    uint32_t ld12401_normal744;
    uint32_t ld12414_normal_normal745;
    uint32_t ld12420_normal_normal746;
    uint32_t ld12354747;
    uint32_t add12441748;
    uint32_t EAX_954_0749;
    uint32_t call12461750;
    uint32_t call12474751;
    uint32_t call12487752;
    uint32_t ld12514753;
    uint32_t ld12519754;
    uint32_t ld12524755;
    uint32_t ld12578_normal757;
    uint32_t ld12600_normal758;
    uint32_t ld12605_normal759;
    uint32_t ld12610_normal760;
    uint32_t ld12635_normal_normal762;
    uint32_t ld12558763;
    uint32_t add12656764;
    uint32_t EAX_973_0765;
    uint32_t call12676766;
    uint32_t call12689767;
    uint32_t call12700768;
    uint32_t call12710769;
    uint32_t call12722770;
    uint32_t ld12762771;
    uint32_t add12773772;
    uint32_t ld12788773;
    uint32_t ld12811_normal774;
    uint32_t ld12853775;
    uint32_t ld12875776;
    uint32_t ld12880777;
    uint32_t ld12885778;
    uint32_t ld12921_normal780;
    uint32_t ld12972781;
    uint32_t EBP_201_0783;
    uint32_t ESP_912_0784;
    uint32_t ld13014785;
    uint32_t add13022786;
    uint32_t sub13024787;
    uint32_t add13028788;
    uint32_t call1304113770789;
    uint32_t ld3623790;
    uint32_t ld12811791;
    uint32_t add6422792;
    uint32_t ld7962793;
    uint32_t ld7968794;
    uint32_t ld8245795;
    uint32_t ld8251796;
    uint32_t ld8874797;
    uint32_t add8875798;
    uint32_t ld9105799;
    uint32_t add9106800;
    uint32_t ld9630801;
    uint32_t add9631802;
    uint32_t ld9896803;
    uint32_t add9897804;
    uint32_t ld10029805;
    uint32_t ld10173806;
    uint32_t ld10289807;
    uint32_t ld10479808;
    uint32_t ld10656809;
    uint32_t ld10832810;
    uint32_t ld10977_nested811;
    uint32_t ld10946812;
    uint32_t ld10977_normal813;
    uint32_t ld10977814;
    uint32_t ld4175815;
    uint32_t ld4317816;
    uint32_t ld5538817;
    uint32_t ld5809818;
    uint32_t ld8063819;
    uint32_t ld8069820;
    uint32_t ld8957821;
    uint32_t ld9730822;
    uint32_t ld10410823;
    uint32_t ld11719824;
    uint32_t ld11724825;
    uint32_t ld11909827;
    uint32_t ld11914828;
    uint32_t ld12046830;
    uint32_t ld12057831;
    uint32_t ld12204832;
    uint32_t ld12226833;
    uint32_t ld12231834;
    uint32_t ld12420_nested835;
    uint32_t ld12361836;
    uint32_t ld12396837;
    uint32_t ld12401838;
    uint32_t ld12420_normal839;
    uint32_t ld12420840;
    uint32_t ld12635_nested841;
    uint32_t ld12605842;
    uint32_t ld12610843;
    uint32_t ld12635_normal845;
    uint32_t ld12635846;
    uint32_t ld12947847;
    uint32_t ld13067848;
    _Alignas(16) struct {
        uint8_t gap0[8];
        uint32_t var_m108;
        uint32_t var_m104;
        uint32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        uint32_t var_mF4;
        uint32_t var_mF0;
        uint8_t gap24[116];
        uint32_t var_m78;
        uint8_t gap9C[36];
        uint32_t var_m50;
        uint32_t var_m4C;
        uint32_t var_m48;
        uint32_t var_m44;
        uint32_t var_m40;
        uint32_t var_m3C;
        uint32_t var_m38;
        uint32_t var_m34;
        uint32_t var_m30;
        uint32_t var_m2C;
        uint32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gapF4[4];
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[84];
    } frame0;

    volatile unsigned char neverd_seh_normal;
    volatile unsigned char seh_inner_normal849;
    volatile unsigned char seh_inner_normal850;
    volatile unsigned char seh_inner_normal851;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    frame0.var_m78 = -1;
    goto L_bb_1;
L_bb_1:
    frame0.var_m10 = 1;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7118U);
    call62 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7118U));
    frame0.var_m14 = 0;
    frame0.var_m18 = (uint32_t)(uintptr_t)(&frame0.var_m8);
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7134U);
    call355663 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7134U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_2;
L_bb_2:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m20 = 1;
        frame0.var_m8 = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_3;
L_bb_3:
        frame0.var_m20 = 0;
        neverd_seh_normal = 1;
        goto L_bb_6_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup896:
            goto seh_cleanup897;
seh_cleanup897:
            ld3623790 = frame0.var_m8;
            if (((unsigned)frame0.var_m20 != 0)) {
                goto seh_cleanup898;
            } else {
                goto seh_cleanup900;
            }
seh_cleanup898:
            goto seh_cleanup899;
seh_cleanup899:
            goto seh_cleanup_done901;
seh_cleanup900:
            frame0.var_m8 = (ld3623790 + 1);
            goto seh_cleanup899;
seh_cleanup_done901:;
        }
    }
L_bb_6_normal:
    ld3623_normal64 = frame0.var_m8;
    if (((unsigned)frame0.var_m20 != 0)) {
        goto L_bb_3_finally_after;
    } else {
        goto L_bb_7_normal;
    }
L_bb_7_normal:
    frame0.var_m8 = (ld3623_normal64 + 1);
    goto L_bb_3_finally_after;
L_bb_3_finally_after:
    ld359865 = frame0.var_m8;
    goto L_bb_4;
L_bb_4:
    if (((unsigned)ld359865 == 2)) {
        goto L_bb_9;
    } else {
        goto L_bb_5;
    }
L_bb_5:
    *(uint32_t *)((char*)&frame0 + 40) = ld359865;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call360966 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_10;
L_bb_9:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call364167 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_10;
L_bb_10:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7164U);
    call365468 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7164U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_11;
L_bb_11:
    __try {
        frame0.var_m8 = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_1_1;
    } __except ((int32_t)sub_4014C0_seh_filter_4199838((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_13;
    }
L_bb_13:
    add368769 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_18_070 = add368769;
    goto L_bb_15;
L_seh_try_end_1_1:
    __try {
        EAX_18_070 = 1;
        goto L_bb_15;
    } __except ((int32_t)sub_4014C0_seh_filter_4199838((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_13;
    }
L_bb_15:
    if (((unsigned)EAX_18_070 == 1)) {
        goto L_bb_17;
    } else {
        goto L_bb_16;
    }
L_bb_16:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_18_070;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call370771 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_18;
L_bb_17:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call372072 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_18;
L_bb_18:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7174U);
    call373373 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7174U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_19;
L_bb_19:
    __try {
        frame0.var_m8 = -1;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        frame0.var_mF0 = 0;
        frame0.var_mF4 = -1073741675;
        ld376774 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld377275 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld377776 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld376774, ld377275, (const uintptr_t *)(uintptr_t)(ld377776));
        goto L_bb_19_seh_cont;
L_bb_19_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_20;
    } __except ((int32_t)sub_4014C0_seh_filter_4199958((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_22;
    }
L_bb_20:
    ld380078 = frame0.var_m8;
    EAX_28_080 = ld380078;
    goto L_bb_23;
L_bb_22:
    sub381479 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_28_080 = sub381479;
    goto L_bb_23;
L_bb_23:
    if (((unsigned)EAX_28_080 == (unsigned)-1)) {
        goto L_bb_25;
    } else {
        goto L_bb_24;
    }
L_bb_24:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_28_080;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call383481 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_26;
L_bb_25:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call384782 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_26;
L_bb_26:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7184U);
    call386083 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7184U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_27;
L_bb_27:
    __try {
        frame0.var_m8 = 1;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        frame0.var_mF0 = 0;
        frame0.var_mF4 = -1073741675;
        ld389484 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld389985 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld390486 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld389484, ld389985, (const uintptr_t *)(uintptr_t)(ld390486));
        goto L_bb_27_seh_cont;
L_bb_27_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_28;
    } __except ((int32_t)sub_4014C0_seh_filter_4200078((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_30;
    }
L_bb_28:
    ld392988 = frame0.var_m8;
    EAX_38_090 = ld392988;
    goto L_bb_31;
L_bb_30:
    add394389 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_38_090 = add394389;
    goto L_bb_31;
L_bb_31:
    if (((unsigned)EAX_38_090 == 2)) {
        goto L_bb_33;
    } else {
        goto L_bb_32;
    }
L_bb_32:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_38_090;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call396391 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_34;
L_bb_33:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call397692 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_34;
L_bb_34:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7194U);
    call398993 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7194U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_35;
L_bb_35:
    __try {
        frame0.var_m8 = 1;
        ld401394 = *((uint32_t volatile*)(&frame0.var_m14));
        ld401795 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld401394))));
        add401896 = ld401795 + 1;
        frame0.var_m8 = add401896;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_4_1;
    } __except ((int32_t)sub_4014C0_seh_filter_4200180((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_37;
    }
L_bb_37:
    add403797 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_49_098 = add403797;
    goto L_bb_39;
L_seh_try_end_4_1:
    __try {
        EAX_49_098 = add401896;
        goto L_bb_39;
    } __except ((int32_t)sub_4014C0_seh_filter_4200180((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_37;
    }
L_bb_39:
    if (((unsigned)EAX_49_098 == 2)) {
        goto L_bb_41;
    } else {
        goto L_bb_40;
    }
L_bb_40:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_49_098;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call405799 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_42;
L_bb_41:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call4070100 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_42;
L_bb_42:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71A4U);
    call4083101 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71A4U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_43;
L_bb_43:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_44;
L_bb_44:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m24 = 1;
            frame0.var_m8 = 1;
            *(uint32_t*)((char*)&frame0 + 40) = 0;
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            frame0.var_mF0 = 0;
            frame0.var_mF4 = -1073741675;
            ld4121102 = *((uint32_t volatile*)(&frame0.var_mF0));
            ld4126103 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            ld4131104 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            RaiseException(-1073741675, ld4121102, ld4126103, (const uintptr_t *)(uintptr_t)(ld4131104));
            goto L_bb_44_seh_cont;
L_bb_44_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_45;
L_bb_45:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_47_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup903:
                goto seh_cleanup904;
seh_cleanup904:
                ld4175815 = frame0.var_m8;
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup905;
                } else {
                    goto seh_cleanup907;
                }
seh_cleanup905:
                goto seh_cleanup906;
seh_cleanup906:
                goto seh_cleanup_done908;
seh_cleanup907:
                frame0.var_m8 = (ld4175815 + 1);
                goto seh_cleanup906;
seh_cleanup_done908:;
            }
        }
L_bb_47_normal:
        ld4175_normal106 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4181_normal107 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld4181_normal107 == 0)) {
            goto L_bb_45_finally_after;
        } else {
            goto L_bb_48_normal;
        }
L_bb_48_normal:
        frame0.var_m8 = (ld4175_normal106 + 1);
        goto L_bb_45_finally_after;
L_bb_45_finally_after:
        ld4169108 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_46;
L_bb_46:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_5_1;
    } __except ((int32_t)sub_4014C0_seh_filter_4200339((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_51;
    }
L_bb_51:
    ld4206109 = frame0.var_m8;
    if (((unsigned)ld4206109 != 2)) {
        goto L_bb_51_phi_bb_53;
    } else {
        goto L_bb_52;
    }
L_bb_52:
    frame0.var_m8 = 3;
    EAX_63_0110 = 3;
    goto L_bb_54;
L_bb_51_phi_bb_53:
    EAX_63_0110 = ld4206109;
    goto L_bb_54;
L_seh_try_end_5_1:
    __try {
        EAX_63_0110 = ld4169108;
        goto L_bb_54;
    } __except ((int32_t)sub_4014C0_seh_filter_4200339((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_51;
    }
L_bb_54:
    if (((unsigned)EAX_63_0110 == 3)) {
        goto L_bb_56;
    } else {
        goto L_bb_55;
    }
L_bb_55:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_63_0110;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call4228111 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_57;
L_bb_56:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call4241112 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_57;
L_bb_57:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71B4U);
    call4254113 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71B4U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_58;
L_bb_58:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_59;
L_bb_59:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m28 = 1;
            frame0.var_m8 = 1;
            ld4282114 = *((uint32_t volatile*)(&frame0.var_m14));
            ld4286115 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4282114))));
            frame0.var_m8 = (ld4286115 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_60;
L_bb_60:
            frame0.var_m28 = 0;
            neverd_seh_normal = 1;
            goto L_bb_62_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup910:
                goto seh_cleanup911;
seh_cleanup911:
                ld4317816 = frame0.var_m8;
                if (((unsigned)frame0.var_m28 == 0)) {
                    goto seh_cleanup912;
                } else {
                    goto seh_cleanup914;
                }
seh_cleanup912:
                goto seh_cleanup913;
seh_cleanup913:
                goto seh_cleanup_done915;
seh_cleanup914:
                frame0.var_m8 = (ld4317816 + 1);
                goto seh_cleanup913;
seh_cleanup_done915:;
            }
        }
L_bb_62_normal:
        ld4317_normal116 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4323_normal117 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld4323_normal117 == 0)) {
            goto L_bb_60_finally_after;
        } else {
            goto L_bb_63_normal;
        }
L_bb_63_normal:
        frame0.var_m8 = (ld4317_normal116 + 1);
        goto L_bb_60_finally_after;
L_bb_60_finally_after:
        ld4311118 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_61;
L_bb_61:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_7_1;
    } __except ((int32_t)sub_4014C0_seh_filter_4200499((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_66;
    }
L_bb_66:
    ld4348119 = frame0.var_m8;
    if (((unsigned)ld4348119 != 2)) {
        goto L_bb_66_phi_bb_68;
    } else {
        goto L_bb_67;
    }
L_bb_67:
    frame0.var_m8 = 3;
    EAX_79_0120 = 3;
    goto L_bb_69;
L_bb_66_phi_bb_68:
    EAX_79_0120 = ld4348119;
    goto L_bb_69;
L_seh_try_end_7_1:
    __try {
        EAX_79_0120 = ld4311118;
        goto L_bb_69;
    } __except ((int32_t)sub_4014C0_seh_filter_4200499((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_66;
    }
L_bb_69:
    if (((unsigned)EAX_79_0120 == 3)) {
        goto L_bb_71;
    } else {
        goto L_bb_70;
    }
L_bb_70:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_79_0120;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call4370121 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_72;
L_bb_71:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call4383122 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_72;
L_bb_72:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71C4U);
    call4396123 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71C4U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_73;
L_bb_73:
    __try {
        frame0.var_m8 = 1;
        *(uint32_t*)((char*)&frame0 + 40) = -1073741819;
        sub_4013E0(-1073741819);
        goto L_bb_73_seh_cont;
L_bb_73_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_74;
    } __except ((int32_t)sub_4014C0_seh_filter_4200624((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_76;
    }
L_bb_74:
    ld4434125 = frame0.var_m8;
    EAX_92_0127 = ld4434125;
    goto L_bb_77;
L_bb_76:
    add4466126 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_92_0127 = add4466126;
    goto L_bb_77;
L_bb_77:
    if (((unsigned)EAX_92_0127 == 2)) {
        goto L_bb_79;
    } else {
        goto L_bb_78;
    }
L_bb_78:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_92_0127;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call4486128 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_80;
L_bb_79:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call4499129 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_80;
L_bb_80:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71D4U);
    call4512130 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71D4U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_81;
L_bb_81:
    __try {
        frame0.var_m8 = 1;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        frame0.var_mF0 = (uint32_t)(uintptr_t)(&frame0.var_m8);
        sub_401400((uint32_t)(uintptr_t)(&frame0.var_m8), 0, 0);
        goto L_bb_81_seh_cont;
L_bb_81_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_82;
    } __except ((int32_t)sub_4014C0_seh_filter_4200761((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_84;
    }
L_bb_82:
    ld4564132 = frame0.var_m8;
    EAX_106_0134 = ld4564132;
    goto L_bb_85;
L_bb_84:
    add4597133 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_106_0134 = add4597133;
    goto L_bb_85;
L_bb_85:
    if (((unsigned)EAX_106_0134 == 2)) {
        goto L_bb_87;
    } else {
        goto L_bb_86;
    }
L_bb_86:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_106_0134;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call4617135 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_88;
L_bb_87:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call4630136 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_88;
L_bb_88:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71E4U);
    call4643137 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71E4U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_89;
L_bb_89:
    __try {
        *(uint32_t*)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(&frame0.var_m8);
        *(uint32_t*)((char*)&frame0 + 36) = -1073741819;
        sub_4010C0(-1073741819, (uint32_t)(uintptr_t)(&frame0.var_m8));
        goto L_bb_89_seh_cont;
L_bb_89_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_90;
    } __except ((int32_t)sub_4014C0_seh_filter_4200892((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_92;
    }
L_bb_90:
    ld4688139 = frame0.var_m8;
    EAX_120_0141 = ld4688139;
    goto L_bb_93;
L_bb_92:
    sub4721140 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_120_0141 = sub4721140;
    goto L_bb_93;
L_bb_93:
    if (((unsigned)EAX_120_0141 == 0x62)) {
        goto L_bb_95;
    } else {
        goto L_bb_94;
    }
L_bb_94:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_120_0141;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call4741142 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_96;
L_bb_95:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call4754143 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_96;
L_bb_96:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71F4U);
    call4767144 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71F4U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_97;
L_bb_97:
    __try {
        *(uint32_t*)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(&frame0.var_m8);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        frame0.var_mF0 = (uint32_t)(uintptr_t)(&frame0.var_m8);
        sub_401130((uint32_t)(uintptr_t)(&frame0.var_m8), 0, (uint32_t)(uintptr_t)(&frame0.var_m8));
        goto L_bb_97_seh_cont;
L_bb_97_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_98;
    } __except ((int32_t)sub_4014C0_seh_filter_4201021((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_100;
    }
L_bb_98:
    ld4820146 = frame0.var_m8;
    EAX_134_0148 = ld4820146;
    goto L_bb_101;
L_bb_100:
    sub4853147 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_134_0148 = sub4853147;
    goto L_bb_101;
L_bb_101:
    if (((unsigned)EAX_134_0148 == 0x62)) {
        goto L_bb_103;
    } else {
        goto L_bb_102;
    }
L_bb_102:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_134_0148;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call4873149 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_104;
L_bb_103:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call4886150 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_104;
L_bb_104:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7204U);
    call4899151 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7204U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_105;
L_bb_105:
    __try {
        *(uint32_t*)((char*)&frame0 + 40) = -1073741819;
        sub_4013E0(-1073741819);
        goto L_bb_105_seh_cont;
L_bb_105_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_106;
    } __except ((int32_t)sub_4014C0_seh_filter_4201151((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_108;
    }
L_bb_106:
    ld4933153 = frame0.var_m8;
    EAX_158_0161 = ld4933153;
    goto L_bb_117;
L_bb_108:
    frame0.var_m8 += 1;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_109;
L_bb_109:
    __try {
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        sub_4013E0(0);
        goto L_bb_109_seh_cont;
L_bb_109_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_110;
    } __except ((int32_t)sub_4014C0_seh_filter_4201210((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_112;
    }
L_bb_110:
    ld4994155 = frame0.var_m8;
    EAX_157_0160 = ld4994155;
    goto L_bb_116;
L_bb_112:
    ld5028156 = frame0.var_m8;
    if (((unsigned)ld5028156 == 1)) {
        goto L_bb_114;
    } else {
        goto L_bb_113;
    }
L_bb_113:
    *(uint32_t *)((char*)&frame0 + 40) = ld5028156;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5042157 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_115;
L_bb_114:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U);
    call5055158 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U));
    goto L_bb_115;
L_bb_115:
    add5071159 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_157_0160 = add5071159;
    goto L_bb_116;
L_bb_116:
    EAX_158_0161 = EAX_157_0160;
    goto L_bb_117;
L_bb_117:
    if (((unsigned)EAX_158_0161 == 2)) {
        goto L_bb_119;
    } else {
        goto L_bb_118;
    }
L_bb_118:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_158_0161;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5091162 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_120;
L_bb_119:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call5104163 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_120;
L_bb_120:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U);
    call5117164 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_121;
L_bb_121:
    __try {
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        frame0.var_mF0 = (uint32_t)(uintptr_t)(&frame0.var_m8);
        sub_401400((uint32_t)(uintptr_t)(&frame0.var_m8), 0, 0);
        goto L_bb_121_seh_cont;
L_bb_121_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_122;
    } __except ((int32_t)sub_4014C0_seh_filter_4201383((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_124;
    }
L_bb_122:
    ld5165166 = frame0.var_m8;
    EAX_183_0174 = ld5165166;
    goto L_bb_133;
L_bb_124:
    frame0.var_m8 += 1;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_125;
L_bb_125:
    __try {
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        sub_4013E0(0);
        goto L_bb_125_seh_cont;
L_bb_125_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_126;
    } __except ((int32_t)sub_4014C0_seh_filter_4201442((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_128;
    }
L_bb_126:
    ld5226168 = frame0.var_m8;
    EAX_182_0173 = ld5226168;
    goto L_bb_132;
L_bb_128:
    ld5261169 = frame0.var_m8;
    if (((unsigned)ld5261169 == 1)) {
        goto L_bb_130;
    } else {
        goto L_bb_129;
    }
L_bb_129:
    *(uint32_t *)((char*)&frame0 + 40) = ld5261169;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5275170 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_131;
L_bb_130:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U);
    call5288171 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U));
    goto L_bb_131;
L_bb_131:
    add5304172 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_182_0173 = add5304172;
    goto L_bb_132;
L_bb_132:
    EAX_183_0174 = EAX_182_0173;
    goto L_bb_133;
L_bb_133:
    if (((unsigned)EAX_183_0174 == 2)) {
        goto L_bb_135;
    } else {
        goto L_bb_134;
    }
L_bb_134:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_183_0174;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5324175 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_136;
L_bb_135:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call5337176 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_136;
L_bb_136:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7234U);
    call5350177 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7234U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_137;
L_bb_137:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_138;
L_bb_138:
        __try {
            *(uint32_t*)((char*)&frame0 + 40) = -1073741819;
            sub_4013E0(-1073741819);
            goto L_bb_138_seh_cont;
L_bb_138_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_139;
        } __except ((int32_t)sub_4014C0_seh_filter_4201646((void *)GetExceptionInformation(), &frame0)) {
            neverd_seh_normal = 1;
            goto L_bb_144;
        }
L_bb_139:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_146_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_146_normal:
    frame0.var_m8 += 1;
    goto L_bb_140_finally_after;
L_bb_140_finally_after:
    ld5393179 = frame0.var_m8;
    EAX_191_0180 = ld5393179;
    goto L_bb_141;
L_bb_141:
    if (((unsigned)EAX_191_0180 == 2)) {
        goto L_bb_147;
    } else {
        goto L_bb_142;
    }
L_bb_142:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_191_0180;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5408181 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_148;
L_bb_144:
    neverd_seh_normal = 0;
    __try {
        ld5450182 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5450182 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_146_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_146_local_unwind:
    frame0.var_m8 += 1;
    goto L_bb_145;
L_bb_145:
    ld5474183 = frame0.var_m8;
    EAX_191_0180 = ld5474183;
    goto L_bb_141;
L_bb_147:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call5491184 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_148;
L_bb_148:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7244U);
    call5504185 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7244U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_149;
L_bb_149:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_150;
L_bb_150:
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_154;
        #endif
        __try {
            frame0.var_m8 = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_152_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup918:
                goto seh_cleanup919;
seh_cleanup919:
                ld5538817 = frame0.var_m8;
                goto seh_cleanup920;
seh_cleanup920:
                frame0.var_m8 = (ld5538817 + 1);
                EBP_51_0187 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_154;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_152_normal:
        neverd_seh_normal = 0;
        ld5538_normal186 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_153_normal;
L_bb_153_normal:
        frame0.var_m8 = (ld5538_normal186 + 1);
        EBP_51_0187 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_154;
L_bb_154:
        sub5547188 = (EBP_51_0187 + -112) - 4;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_157_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_157_local_unwind:
    frame0.var_m8 += 1;
    goto L_bb_155;
L_bb_155:
    ld5565189 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0187 + 0x6C))));
    if (((unsigned)ld5565189 == 3)) {
        goto L_bb_158;
    } else {
        goto L_bb_156;
    }
L_bb_156:
    *(uint32_t *)((void*)sub5547188) = ld5565189;
    *(uint32_t *)((void*)(sub5547188 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5579190 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_159;
L_bb_158:
    *(uint32_t *)((void*)sub5547188) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call5605191 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_159;
L_bb_159:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7254U);
    call5618192 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7254U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0187 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_160;
L_bb_160:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_161;
L_bb_161:
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_162;
L_bb_162:
            __try {
                *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_51_0187 + 0x6C))) = 1;
                *(uint32_t*)((char*)&frame0 + 40) = -1073741675;
                sub_4013E0(-1073741675);
                goto L_bb_162_seh_cont;
L_bb_162_seh_cont:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                goto L_bb_163;
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                neverd_seh_normal = 1;
                goto L_bb_169;
            }
L_bb_163:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_171_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 1;
            }
        }
L_bb_171_normal:
        neverd_seh_normal = 0;
        ld5737_normal194 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5737_normal194 + 1);
        neverd_seh_normal = 1;
        goto L_bb_165;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_165:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_172_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_172_normal:
    frame0.var_m8 += 1;
    goto L_bb_166_finally_after;
L_bb_166_finally_after:
    ld5677195 = frame0.var_m8;
    if (((unsigned)ld5677195 == 4)) {
        goto L_bb_173;
    } else {
        goto L_bb_167;
    }
L_bb_167:
    *(uint32_t *)((char*)&frame0 + 40) = ld5677195;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5690196 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_174;
L_bb_169:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld5707197 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld5707197 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_171_local_unwind;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 1;
            }
        }
L_bb_171_local_unwind:
        neverd_seh_normal = 0;
        ld5737_local_unwind198 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5737_local_unwind198 + 1);
        goto L_bb_170;
L_bb_170:
        ld5731199 = *((uint32_t volatile*)(&frame0.var_m8));
        neverd_seh_normal = 1;
        goto L_bb_165;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_173:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call5761200 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_174;
L_bb_174:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7264U);
    call5774201 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7264U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_175;
L_bb_175:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_176;
L_bb_176:
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_180;
        #endif
        __try {
            frame0.var_m8 = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_178_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup925:
                goto seh_cleanup926;
seh_cleanup926:
                ld5809818 = frame0.var_m8;
                goto seh_cleanup927;
seh_cleanup927:
                frame0.var_m8 = (ld5809818 + 1);
                EBP_57_0203 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_180;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_178_normal:
        neverd_seh_normal = 0;
        ld5809_normal202 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_179_normal;
L_bb_179_normal:
        frame0.var_m8 = (ld5809_normal202 + 1);
        EBP_57_0203 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_180;
L_bb_180:
        add5817204 = EBP_57_0203 + -112;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_181;
L_bb_181:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_185_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_185_normal:
    frame0.var_m8 += 1;
    goto L_bb_182_finally_after;
L_bb_182_finally_after:
    ld5832205 = *(uint32_t *)((void*)(EBP_57_0203 + 0x6C));
    goto L_bb_183;
L_bb_183:
    if (((unsigned)ld5832205 == 3)) {
        goto L_bb_186;
    } else {
        goto L_bb_184;
    }
L_bb_184:
    sub5839206 = add5817204 - 4;
    *(uint32_t *)((void*)sub5839206) = ld5832205;
    *(uint32_t *)((void*)(sub5839206 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5846207 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_187;
L_bb_186:
    *(uint32_t *)((void*)(add5817204 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call5872208 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_187;
L_bb_187:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7274U);
    call5885209 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7274U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_188;
L_bb_188:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))) = 1;
        add5906210 = EBP_57_0203 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 40) = add5906210;
        *(uint32_t*)((char*)&frame0 + 36) = -1073741819;
        sub_401240(-1073741819, add5906210);
        goto L_bb_188_seh_cont;
L_bb_188_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_192_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_192_normal:
    frame0.var_m8 += 1;
    goto L_bb_189_finally_after;
L_bb_189_finally_after:
    ld5944212 = *(uint32_t *)((void*)(EBP_57_0203 + 0x6C));
    goto L_bb_190;
L_bb_190:
    if (((unsigned)ld5944212 == 4)) {
        goto L_bb_193;
    } else {
        goto L_bb_191;
    }
L_bb_191:
    *(uint32_t *)((char*)&frame0 + 40) = ld5944212;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5957213 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_194;
L_bb_193:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call5983214 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_194;
L_bb_194:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7284U);
    call5996215 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7284U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_195;
L_bb_195:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))) = 1;
        add6017216 = EBP_57_0203 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 40) = add6017216;
        sub_401440(add6017216);
        goto L_bb_195_seh_cont;
L_bb_195_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_197_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_197_normal:
    frame0.var_m8 += 1;
    goto L_bb_195_finally_after;
L_bb_195_finally_after:
    ld6052218 = *(uint32_t *)((void*)(EBP_57_0203 + 0x6C));
    if (((unsigned)ld6052218 == 5)) {
        goto L_bb_198;
    } else {
        goto L_bb_196;
    }
L_bb_196:
    *(uint32_t *)((char*)&frame0 + 40) = ld6052218;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call6065219 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_199;
L_bb_198:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call6097220 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_199;
L_bb_199:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7294U);
    call6110221 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7294U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = 0;
    add6125222 = EBP_57_0203 + -100;
    *(uint32_t *)((char*)&frame0 + 36) = -1;
    frame0.var_mF0 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF4 = 2;
    frame0.var_mF8 = add6125222;
    call6143223 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6125222), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_200;
L_bb_200:
    if (((unsigned)call6143223 == 0)) {
        goto L_bb_796;
    } else {
        goto L_bb_201;
    }
L_bb_201:
    add6167224 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = add6167224;
    if (((unsigned)add6167224 == 2)) {
        goto L_bb_203;
    } else {
        goto L_bb_202;
    }
L_bb_202:
    *(uint32_t *)((char*)&frame0 + 40) = add6167224;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call6186225 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_204;
L_bb_203:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call6199226 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_204;
L_bb_204:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72A4U);
    call6212227 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72A4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = 0;
    add6227228 = EBP_57_0203 + -100;
    *(uint32_t *)((char*)&frame0 + 36) = -1;
    frame0.var_mF0 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF4 = 2;
    frame0.var_mF8 = add6227228;
    call6245229 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6227228), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_205;
L_bb_205:
    if (((unsigned)call6245229 == 0)) {
        goto L_bb_797;
    } else {
        goto L_bb_206;
    }
L_bb_206:
    add6269230 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = add6269230;
    if (((unsigned)add6269230 == 3)) {
        goto L_bb_208;
    } else {
        goto L_bb_207;
    }
L_bb_207:
    *(uint32_t *)((char*)&frame0 + 40) = add6269230;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call6288231 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_209;
L_bb_208:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call6301232 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_209;
L_bb_209:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72B4U);
    call6314233 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72B4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_seh_after_wait;
L_seh_after_wait:
    neverd_seh_normal = 0;
    __try {
        add6331234 = EBP_57_0203 + -100;
        *(uint32_t*)((char*)&frame0 + 40) = 0x1D;
        *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(void*)_seh_longjmp_unwind;
        frame0.var_mF0 = 2;
        frame0.var_mF4 = add6331234;
        __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6331234), 2, (uint32_t)(void*)_seh_longjmp_unwind, 0x1D);
        goto L_bb_210;
L_bb_210:
        ld6365236 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))) = (ld6365236 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_212_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup932:
            goto seh_cleanup933;
seh_cleanup933:
            add6422792 = frame0.var_m8 + 1;
            frame0.var_m8 += 1;
            if (((unsigned)add6422792 == 2)) {
                goto seh_cleanup934;
            } else {
                goto seh_cleanup935;
            }
seh_cleanup934:
            frame0.var_m8 = 3;
            *(uint32_t *)((char*)&frame0 + 40) = 1;
            *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
            __builtin_unreachable();
seh_cleanup935:
            goto seh_cleanup_done936;
seh_cleanup_done936:;
        }
    }
L_bb_212_normal:
    add6422_normal237 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    if (((unsigned)add6422_normal237 == 2)) {
        goto L_bb_802_normal;
    } else {
        goto L_bb_210_finally_after;
    }
L_bb_802_normal:
    frame0.var_m8 = 3;
    *(uint32_t *)((char*)&frame0 + 40) = 1;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
    __builtin_unreachable();
L_bb_210_finally_after:
    ld6386238 = *(uint32_t *)((void*)(EBP_57_0203 + 0x6C));
    if (((unsigned)ld6386238 == 5)) {
        goto L_bb_214;
    } else {
        goto L_bb_211;
    }
L_bb_211:
    *(uint32_t *)((char*)&frame0 + 40) = ld6386238;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call6399239 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_215;
L_bb_214:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call6438240 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_215;
L_bb_215:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72C4U);
    call6451241 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72C4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = 0;
    add6466242 = EBP_57_0203 + -100;
    *(uint32_t *)((char*)&frame0 + 36) = -1;
    frame0.var_mF0 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF4 = 2;
    frame0.var_mF8 = add6466242;
    call6484243 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6466242), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_216;
L_bb_216:
    if (((unsigned)call6484243 == 0)) {
        goto L_bb_803;
    } else {
        goto L_bb_219;
    }
L_bb_218:
    add6508244 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_311_0246 = add6508244;
    goto L_bb_220;
L_bb_219:
    add6520245 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = add6520245;
    EAX_311_0246 = add6520245;
    goto L_bb_220;
L_bb_220:
    if (((unsigned)EAX_311_0246 == 3)) {
        goto L_bb_222;
    } else {
        goto L_bb_221;
    }
L_bb_221:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_311_0246;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call6540247 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_223;
L_bb_222:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call6553248 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_223;
L_bb_223:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72D4U);
    call6566249 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72D4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 36) = -1;
    frame0.var_mF0 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF4 = 2;
    frame0.var_mF8 = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
    call6598250 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_224;
L_bb_224:
    if (((unsigned)call6598250 != 0)) {
        goto L_bb_237;
    } else {
        goto L_bb_225;
    }
L_bb_225:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_226;
L_bb_226:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_227;
L_bb_227:
        neverd_seh_normal = 0;
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_228;
L_bb_228:
            __try {
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                goto L_bb_229;
L_bb_229:
                __try {
                    ld6617251 = *((uint32_t volatile*)(&frame0.var_m8));
                    frame0.var_m8 = (ld6617251 + 1);
                    *(uint32_t*)((char*)&frame0 + 40) = call6598250;
                    *(uint32_t*)((char*)&frame0 + 36) = call6598250;
                    frame0.var_mF0 = call6598250;
                    frame0.var_mF4 = -1073741675;
                    ld6645252 = *((uint32_t volatile*)(&frame0.var_mF0));
                    ld6650253 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
                    ld6655254 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
                    RaiseException(-1073741675, ld6645252, ld6650253, (const uintptr_t *)(uintptr_t)(ld6655254));
                    goto L_bb_229_seh_cont;
L_bb_229_seh_cont:
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    neverd_seh_normal = 1;
                    goto L_bb_233_normal;
                } __finally {
                    if (!neverd_seh_normal) {
                        frame0.var_m8 += 1;
                    }
                }
L_bb_233_normal:
                neverd_seh_normal = 0;
                ld6700_normal256 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld6700_normal256 + 1);
                goto L_bb_231;
L_bb_231:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                neverd_seh_normal = 1;
                goto L_bb_808_normal;
            } __finally {
                if (!neverd_seh_normal) {
                    ld12947847 = frame0.var_m8;
                    frame0.var_m8 = (ld12947847 + 1);
                    *(uint32_t *)((char*)&frame0 + 40) = 1;
                    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_808_normal:
            neverd_seh_normal = 0;
            ld12947_normal257 = *((uint32_t volatile*)(&frame0.var_m8));
            goto L_bb_809_normal;
L_bb_809_normal:
            frame0.var_m8 = (ld12947_normal257 + 1);
            *(uint32_t*)((char*)&frame0 + 40) = 1;
            *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
            __builtin_unreachable();
L_bb_809_normal_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 1;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_236;
    }
L_bb_236:
    add6727258 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_330_0260 = add6727258;
    goto L_bb_238;
L_bb_237:
    add6739259 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_330_0260 = add6739259;
    goto L_bb_238;
L_bb_238:
    if (((unsigned)EAX_330_0260 == 5)) {
        goto L_bb_240;
    } else {
        goto L_bb_239;
    }
L_bb_239:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_330_0260;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call6759261 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_241;
L_bb_240:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call6772262 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_241;
L_bb_241:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72E4U);
    call6785263 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72E4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 36) = -1;
    frame0.var_mF0 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF4 = 2;
    frame0.var_mF8 = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
    call6817264 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_242;
L_bb_242:
    if (((unsigned)call6817264 == 0)) {
        goto L_bb_810;
    } else {
        goto L_bb_247;
    }
L_bb_246:
    add6867265 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_349_0267 = add6867265;
    goto L_bb_248;
L_bb_247:
    add6879266 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_349_0267 = add6879266;
    goto L_bb_248;
L_bb_248:
    if (((unsigned)EAX_349_0267 == 7)) {
        goto L_bb_250;
    } else {
        goto L_bb_249;
    }
L_bb_249:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_349_0267;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call6899268 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_251;
L_bb_250:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call6912269 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_251;
L_bb_251:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72F4U);
    call6925270 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72F4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 36) = -1;
    frame0.var_mF0 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF4 = 2;
    frame0.var_mF8 = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
    call6957271 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_252;
L_bb_252:
    if (((unsigned)call6957271 == 0)) {
        goto L_bb_814;
    } else {
        goto L_bb_257;
    }
L_bb_256:
    add7007272 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_365_0274 = add7007272;
    goto L_bb_258;
L_bb_257:
    add7019273 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_365_0274 = add7019273;
    goto L_bb_258;
L_bb_258:
    if (((unsigned)EAX_365_0274 == 8)) {
        goto L_bb_260;
    } else {
        goto L_bb_259;
    }
L_bb_259:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_365_0274;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call7039275 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_261;
L_bb_260:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call7052276 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_261;
L_bb_261:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7304U);
    call7065277 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7304U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_262;
L_bb_262:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_263;
L_bb_263:
        __try {
            ld7085278 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld7085278 + 1);
            *(uint32_t*)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(&frame0.var_m8);
            sub_4012E0((uint32_t)(uintptr_t)(&frame0.var_m8));
            goto L_bb_263_seh_cont;
L_bb_263_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_267;
        } __except ((int32_t)sub_4014C0_seh_filter_4203358((void *)GetExceptionInformation(), &frame0)) {
            goto L_bb_265;
        }
L_bb_265:
        ld7151280 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7151280 + 2);
        goto L_bb_267;
L_bb_267:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_268;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_270;
    }
L_bb_268:
    ld7164281 = frame0.var_m8;
    EAX_383_0283 = ld7164281;
    goto L_bb_271;
L_bb_270:
    add7171282 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_383_0283 = add7171282;
    goto L_bb_271;
L_bb_271:
    if (((unsigned)EAX_383_0283 == 0x37)) {
        goto L_bb_273;
    } else {
        goto L_bb_272;
    }
L_bb_272:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_383_0283;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call7191284 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_274;
L_bb_273:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call7204285 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_274;
L_bb_274:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7314U);
    call7217286 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7314U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_275;
L_bb_275:
    __try {
        frame0.var_m8 = 1;
        *(uint32_t*)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(&frame0.var_m8);
        *(uint32_t*)((char*)&frame0 + 36) = 0x10000;
        frame0.var_mF0 = 0x7FFF0000;
        sub_4010A0(0x7FFF0000, 0x10000, (uint32_t)(uintptr_t)(&frame0.var_m8));
        goto L_bb_275_seh_cont;
L_bb_275_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_276;
    } __except ((int32_t)sub_4014C0_seh_filter_4203535((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_278;
    }
L_bb_276:
    ld7269288 = frame0.var_m8;
    EAX_397_0290 = ld7269288;
    goto L_bb_279;
L_bb_278:
    add7302289 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_397_0290 = add7302289;
    goto L_bb_279;
L_bb_279:
    if (((unsigned)EAX_397_0290 == 2)) {
        goto L_bb_281;
    } else {
        goto L_bb_280;
    }
L_bb_280:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_397_0290;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call7322291 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_282;
L_bb_281:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call7335292 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_282;
L_bb_282:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7324U);
    call7348293 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7324U));
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U);
    call7361294 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U));
    frame0.var_mF0 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7340U);
    call7374295 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7340U));
    frame0.var_m8 = 0;
    DL_194_0_low296 = 0;
    EDX_194_0297 = 0;
    ECX_205_0298 = 0;
    EAX_405_0299 = 0;
    goto L_bb_283;
L_bb_283:
    frame0.var_mC = ECX_205_0298;
    if ((10 <= (unsigned)EDX_194_0297)) {
        goto L_bb_294;
    } else {
        goto L_bb_284;
    }
L_bb_284:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_285;
L_bb_285:
    __try {
        if (DL_194_0_low296) {
            goto L_bb_288;
        } else {
            goto L_bb_286;
        }
L_bb_286:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_287;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_290;
    }
L_bb_287:
    ld7402300 = frame0.var_m8;
    ECX_223_0307 = ECX_205_0298;
    EAX_432_0308 = ld7402300;
    goto L_bb_293;
L_bb_288:
    __try {
        add7403301 = EAX_405_0299 + 1;
        frame0.var_m8 = add7403301;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_46_2;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_290;
    }
L_bb_290:
    ld7414302 = frame0.var_m8;
    goto L_bb_291;
L_bb_291:
    ld7421303 = frame0.var_mC;
    ECX_222_0304 = ld7421303;
    EAX_430_0305 = (ld7414302 + 0x28);
    goto L_bb_292;
L_seh_try_end_46_2:
    __try {
        ECX_222_0304 = ECX_205_0298;
        EAX_430_0305 = add7403301;
        goto L_bb_292;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_290;
    }
L_bb_292:
    add7424306 = EAX_430_0305 + 2;
    frame0.var_m8 = add7424306;
    ECX_223_0307 = ECX_222_0304;
    EAX_432_0308 = add7424306;
    goto L_bb_293;
L_bb_293:
    add7429309 = ECX_223_0307 + 1;
    DL_194_0_low296 = ((uint8_t)(add7429309) & 0x1);
    EDX_194_0297 = add7429309;
    ECX_205_0298 = add7429309;
    EAX_405_0299 = EAX_432_0308;
    goto L_bb_283;
L_bb_294:
    if (((unsigned)EAX_405_0299 == 0xF)) {
        goto L_bb_296;
    } else {
        goto L_bb_295;
    }
L_bb_295:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_405_0299;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call7445310 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_297;
L_bb_296:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call7458311 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_297;
L_bb_297:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7350U);
    call7471312 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7350U));
    frame0.var_m8 = 0;
    CL_201_0_low313 = 0;
    ECX_211_0314 = 0;
    ESI_30_0315 = 0;
    EAX_413_0316 = 0;
    goto L_bb_298;
L_bb_298:
    frame0.var_mC = ESI_30_0315;
    if ((10 <= (unsigned)ECX_211_0314)) {
        goto L_bb_307;
    } else {
        goto L_bb_299;
    }
L_bb_299:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_300;
L_bb_300:
    neverd_seh_normal = 0;
    __try {
        if (CL_201_0_low313) {
            neverd_seh_normal = 1;
            goto L_bb_303;
        } else {
            goto L_bb_301;
        }
L_bb_301:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_306_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 2;
        }
    }
L_bb_306_local_unwind:
    frame0.var_m8 += 2;
    goto L_bb_302;
L_bb_302:
    ld7514317 = frame0.var_m8;
    EAX_421_0319 = ld7514317;
    goto L_bb_305;
L_bb_303:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (EAX_413_0316 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_306_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 2;
        }
    }
L_bb_306_normal:
    frame0.var_m8 += 2;
    goto L_bb_304_finally_after;
L_bb_304_finally_after:
    add7539318 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_421_0319 = add7539318;
    goto L_bb_305;
L_bb_305:
    add7546320 = ESI_30_0315 + 1;
    CL_201_0_low313 = ((uint8_t)(add7546320) & 0x1);
    ECX_211_0314 = add7546320;
    ESI_30_0315 = add7546320;
    EAX_413_0316 = EAX_421_0319;
    goto L_bb_298;
L_bb_307:
    if (((unsigned)EAX_413_0316 == 0x28)) {
        goto L_bb_309;
    } else {
        goto L_bb_308;
    }
L_bb_308:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_413_0316;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call7581321 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_310;
L_bb_309:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call7594322 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_310;
L_bb_310:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7360U);
    call7607323 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7360U));
    frame0.var_m8 = 0;
    DL_211_0_low324 = 0;
    EDX_211_0325 = 0;
    ECX_225_0326 = 0;
    EAX_435_0327 = 0;
    goto L_bb_311;
L_bb_311:
    frame0.var_mC = ECX_225_0326;
    if ((10 <= (unsigned)EDX_211_0325)) {
        goto L_bb_327;
    } else {
        goto L_bb_312;
    }
L_bb_312:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_313;
L_bb_313:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_314;
L_bb_314:
        __try {
            if (DL_211_0_low324) {
                goto L_bb_317;
            } else {
                goto L_bb_315;
            }
L_bb_315:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_316;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_319;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_316:
    ld7637328 = frame0.var_m8;
    ECX_246_0341 = ECX_225_0326;
    EAX_470_0342 = ld7637328;
    goto L_bb_326;
L_bb_317:
    __try {
        __try {
            add7638329 = EAX_435_0327 + 1;
            frame0.var_m8 = add7638329;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_seh_try_end_49_2;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_319;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_319:
    __try {
        ld7649330 = *((uint32_t volatile*)(&frame0.var_m8));
        add7650331 = ld7649330 + 10;
        frame0.var_m8 = add7650331;
        goto L_bb_320;
L_bb_320:
        ld7661332 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_243_0333 = ld7661332;
        EAX_463_0334 = add7650331;
        goto L_bb_321;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_seh_try_end_49_2:
    __try {
        __try {
            ECX_243_0333 = ECX_225_0326;
            EAX_463_0334 = add7638329;
            goto L_bb_321;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_319;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_321:
    __try {
        add7665335 = EAX_463_0334 + 2;
        frame0.var_m8 = add7665335;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_48_3;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_323:
    ld7675336 = frame0.var_m8;
    goto L_bb_324;
L_bb_324:
    ld7682337 = frame0.var_mC;
    ECX_245_0338 = ld7682337;
    EAX_468_0339 = (ld7675336 + 0x14);
    goto L_bb_325;
L_seh_try_end_48_3:
    __try {
        ECX_245_0338 = ECX_243_0333;
        EAX_468_0339 = add7665335;
        goto L_bb_325;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_325:
    add7685340 = EAX_468_0339 + 3;
    frame0.var_m8 = add7685340;
    ECX_246_0341 = ECX_245_0338;
    EAX_470_0342 = add7685340;
    goto L_bb_326;
L_bb_326:
    add7690343 = ECX_246_0341 + 1;
    DL_211_0_low324 = ((uint8_t)(add7690343) & 0x1);
    EDX_211_0325 = add7690343;
    ECX_225_0326 = add7690343;
    EAX_435_0327 = EAX_470_0342;
    goto L_bb_311;
L_bb_327:
    if (((unsigned)EAX_435_0327 == 0x1E)) {
        goto L_bb_329;
    } else {
        goto L_bb_328;
    }
L_bb_328:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_435_0327;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call7706344 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_330;
L_bb_329:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call7719345 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_330;
L_bb_330:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7370U);
    call7732346 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7370U));
    frame0.var_m8 = 0;
    CL_221_0_low347 = 0;
    ECX_231_0348 = 0;
    ESI_37_0349 = 0;
    EAX_443_0350 = 0;
    goto L_bb_331;
L_bb_331:
    frame0.var_mC = ESI_37_0349;
    if ((10 <= (unsigned)ECX_231_0348)) {
        goto L_bb_343;
    } else {
        goto L_bb_332;
    }
L_bb_332:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_333;
L_bb_333:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_334;
L_bb_334:
        __try {
            if (CL_221_0_low347) {
                neverd_seh_normal = 1;
                goto L_bb_337;
            } else {
                goto L_bb_335;
            }
L_bb_335:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_341_local_unwind;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 2;
            }
        }
L_bb_341_local_unwind:
        neverd_seh_normal = 0;
        ld7835_local_unwind351 = *((uint32_t volatile*)(&frame0.var_m8));
        ld7841_local_unwind352 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld7835_local_unwind351 + 2);
        neverd_seh_normal = 1;
        goto L_bb_342_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 4;
        }
    }
L_bb_342_local_unwind:
    frame0.var_m8 += 4;
    goto L_bb_336;
L_bb_336:
    ld7775353 = frame0.var_m8;
    EAX_454_0358 = ld7775353;
    goto L_bb_340;
L_bb_337:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (EAX_443_0350 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_341_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 2;
            }
        }
L_bb_341_normal:
        neverd_seh_normal = 0;
        ld7835_normal354 = *((uint32_t volatile*)(&frame0.var_m8));
        ld7841_normal355 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld7835_normal354 + 2);
        goto L_bb_338_finally_after;
L_bb_338_finally_after:
        ld7799356 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7799356 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_342_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 4;
        }
    }
L_bb_342_normal:
    frame0.var_m8 += 4;
    goto L_bb_339_finally_after;
L_bb_339_finally_after:
    add7821357 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    EAX_454_0358 = add7821357;
    goto L_bb_340;
L_bb_340:
    add7828359 = ESI_37_0349 + 1;
    CL_221_0_low347 = ((uint8_t)(add7828359) & 0x1);
    ECX_231_0348 = add7828359;
    ESI_37_0349 = add7828359;
    EAX_443_0350 = EAX_454_0358;
    goto L_bb_331;
L_bb_343:
    if (((unsigned)EAX_443_0350 == 0x69)) {
        goto L_bb_345;
    } else {
        goto L_bb_344;
    }
L_bb_344:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_443_0350;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call7882360 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_346;
L_bb_345:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call7895361 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_346;
L_bb_346:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7380U);
    call7908362 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7380U));
    DL_230_0_low363 = 0;
    EDX_230_0364 = 0;
    ECX_248_0365 = 0;
    EAX_475_0366 = 0;
    goto L_bb_347;
L_bb_347:
    frame0.var_mC = ECX_248_0365;
    frame0.var_m8 = EAX_475_0366;
    if ((10 <= (unsigned)EDX_230_0364)) {
        goto L_bb_356;
    } else {
        goto L_bb_348;
    }
L_bb_348:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_349;
L_bb_349:
    neverd_seh_normal = 0;
    #if defined(__clang__) && defined(_MSC_VER)
    {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_355;
    #endif
    __try {
        if (DL_230_0_low363) {
            goto L_bb_351;
        } else {
            goto L_bb_350;
        }
L_bb_350:
        frame0.var_m8 = (EAX_475_0366 + 1);
        goto L_bb_351;
L_bb_351:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_353_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup944:
            goto seh_cleanup945;
seh_cleanup945:
            ld7962793 = frame0.var_m8;
            ld7968794 = frame0.var_mC;
            goto seh_cleanup946;
seh_cleanup946:
            EAX_485_0369 = (ld7962793 + 2);
            t56_201_0370 = ld7968794;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_355;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_353_normal:
    ld7962_normal367 = frame0.var_m8;
    ld7968_normal368 = frame0.var_mC;
    goto L_bb_354_normal;
L_bb_354_normal:
    EAX_485_0369 = (ld7962_normal367 + 2);
    t56_201_0370 = ld7968_normal368;
    goto L_bb_355;
L_bb_355:
    add7972371 = t56_201_0370 + 1;
    DL_230_0_low363 = ((uint8_t)(add7972371) & 0x1);
    EDX_230_0364 = add7972371;
    ECX_248_0365 = add7972371;
    EAX_475_0366 = EAX_485_0369;
    goto L_bb_347;
L_bb_356:
    if (((unsigned)EAX_475_0366 == 0x19)) {
        goto L_bb_358;
    } else {
        goto L_bb_357;
    }
L_bb_357:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_475_0366;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call7988372 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_359;
L_bb_358:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call8001373 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_359;
L_bb_359:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7390U);
    call8014374 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7390U));
    frame0.var_m8 = 0;
    CL_247_0_low375 = 0;
    ECX_257_0376 = 0;
    ESI_46_0377 = 0;
    EAX_486_0378 = 0;
    goto L_bb_360;
L_bb_360:
    frame0.var_mC = ESI_46_0377;
    if ((10 <= (unsigned)ECX_257_0376)) {
        goto L_bb_373;
    } else {
        goto L_bb_361;
    }
L_bb_361:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_362;
L_bb_362:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_363;
L_bb_363:
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_369;
        #endif
        __try {
            if (CL_247_0_low375) {
                goto L_bb_365;
            } else {
                goto L_bb_364;
            }
L_bb_364:
            frame0.var_m8 = (EAX_486_0378 + 1);
            goto L_bb_365;
L_bb_365:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_367_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup948:
                goto seh_cleanup949;
seh_cleanup949:
                ld8063819 = frame0.var_m8;
                ld8069820 = frame0.var_mC;
                goto seh_cleanup950;
seh_cleanup950:
                frame0.var_m8 = (ld8063819 + 2);
                t56_204_0381 = ld8069820;
                EBP_100_0382 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_369;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_367_normal:
        neverd_seh_normal = 0;
        ld8063_normal379 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8069_normal380 = *((uint32_t volatile*)(&frame0.var_mC));
        goto L_bb_368_normal;
L_bb_368_normal:
        frame0.var_m8 = (ld8063_normal379 + 2);
        t56_204_0381 = ld8069_normal380;
        EBP_100_0382 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_369;
L_bb_369:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_371_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 5;
        }
    }
L_bb_371_local_unwind:
    frame0.var_m8 += 5;
    goto L_bb_370;
L_bb_370:
    ld8095383 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0382 + 0x6C))));
    goto L_bb_372;
L_bb_372:
    add8110384 = t56_204_0381 + 1;
    CL_247_0_low375 = ((uint8_t)(add8110384) & 0x1);
    ECX_257_0376 = add8110384;
    ESI_46_0377 = add8110384;
    EAX_486_0378 = ld8095383;
    goto L_bb_360;
L_bb_373:
    if (((unsigned)EAX_486_0378 == 0x4B)) {
        goto L_bb_375;
    } else {
        goto L_bb_374;
    }
L_bb_374:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_486_0378;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call8125385 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_376;
L_bb_375:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call8138386 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_376;
L_bb_376:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A0U);
    call8151387 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A0U));
    DL_245_0_low388 = 0;
    EDX_245_0389 = 0;
    ECX_266_0390 = 0;
    EAX_502_0391 = 0;
    goto L_bb_377;
L_bb_377:
    frame0.var_mC = ECX_266_0390;
    frame0.var_m8 = EAX_502_0391;
    if ((10 <= (unsigned)EDX_245_0389)) {
        goto L_bb_389;
    } else {
        goto L_bb_378;
    }
L_bb_378:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_379;
L_bb_379:
    neverd_seh_normal = 0;
    #if defined(__clang__) && defined(_MSC_VER)
    {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_388;
    #endif
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_380;
L_bb_380:
        __try {
            if (DL_245_0_low388) {
                goto L_bb_382;
            } else {
                goto L_bb_381;
            }
L_bb_381:
            frame0.var_m8 = (EAX_502_0391 + 1);
            goto L_bb_382;
L_bb_382:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_385_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 2;
            }
        }
L_bb_385_normal:
        neverd_seh_normal = 0;
        ld8226_normal392 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8232_normal393 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8226_normal392 + 2);
        goto L_bb_383_finally_after;
L_bb_383_finally_after:
        ld8204394 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8204394 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_386_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup954:
            goto seh_cleanup955;
seh_cleanup955:
            ld8245795 = frame0.var_m8;
            ld8251796 = frame0.var_mC;
            goto seh_cleanup956;
seh_cleanup956:
            EAX_517_0397 = (ld8245795 + 5);
            t56_212_0398 = ld8251796;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_388;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_386_normal:
    ld8245_normal395 = frame0.var_m8;
    ld8251_normal396 = frame0.var_mC;
    goto L_bb_387_normal;
L_bb_387_normal:
    EAX_517_0397 = (ld8245_normal395 + 5);
    t56_212_0398 = ld8251_normal396;
    goto L_bb_388;
L_bb_388:
    add8254399 = t56_212_0398 + 1;
    DL_245_0_low388 = ((uint8_t)(add8254399) & 0x1);
    EDX_245_0389 = add8254399;
    ECX_266_0390 = add8254399;
    EAX_502_0391 = EAX_517_0397;
    goto L_bb_377;
L_bb_389:
    if (((unsigned)EAX_502_0391 == 0x73)) {
        goto L_bb_391;
    } else {
        goto L_bb_390;
    }
L_bb_390:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_502_0391;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call8269400 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_392;
L_bb_391:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call8282401 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_392;
L_bb_392:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B0U);
    call8295402 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B0U));
    DL_254_0_low403 = 0;
    EDX_254_0404 = 0;
    ECX_277_0405 = 0;
    ESI_51_0406 = 0;
    EAX_518_0407 = 0;
    goto L_bb_393;
L_bb_393:
    frame0.var_mC = ECX_277_0405;
    frame0.var_m8 = EAX_518_0407;
    if ((10 <= (unsigned)EDX_254_0404)) {
        goto L_bb_393_phi_bb_398;
    } else {
        goto L_bb_394;
    }
L_bb_394:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_395;
L_bb_395:
    __try {
        if (((uint8_t)((uint8_t)(((uint8_t)(DL_254_0_low403) & 0x1))) == (uint8_t)(0))) {
            goto L_bb_400;
        } else {
            goto L_bb_396;
        }
L_bb_396:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_397;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_402;
    }
L_bb_397:
    ld8328408 = frame0.var_m8;
    EAX_521_0409 = ld8328408;
    goto L_bb_398;
L_bb_393_phi_bb_398:
    EAX_521_0409 = EAX_518_0407;
    goto L_bb_398;
L_bb_398:
    if (((unsigned)EAX_521_0409 == 3)) {
        goto L_bb_405;
    } else {
        goto L_bb_399;
    }
L_bb_399:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_521_0409;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call8341410 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_406;
L_bb_400:
    __try {
        add8351411 = ESI_51_0406 + 1;
        frame0.var_m8 = add8351411;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_57_2;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_402;
    }
L_bb_402:
    ld8364412 = frame0.var_m8;
    goto L_bb_403;
L_bb_403:
    ld8371413 = frame0.var_mC;
    ECX_295_0414 = ld8371413;
    EAX_544_0415 = (ld8364412 + 0x28);
    goto L_bb_404;
L_seh_try_end_57_2:
    __try {
        ECX_295_0414 = ECX_277_0405;
        EAX_544_0415 = add8351411;
        goto L_bb_404;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_402;
    }
L_bb_404:
    add8372416 = EAX_544_0415 + 2;
    add8373417 = ECX_295_0414 + 1;
    DL_254_0_low403 = ((uint8_t)(add8373417) & 0x1);
    EDX_254_0404 = add8373417;
    ECX_277_0405 = add8373417;
    ESI_51_0406 = add8372416;
    EAX_518_0407 = add8372416;
    goto L_bb_393;
L_bb_405:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call8378418 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_406;
L_bb_406:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C0U);
    call8391419 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C0U));
    DL_260_0_low420 = 0;
    EDX_260_0421 = 0;
    ECX_283_0422 = 0;
    ESI_53_0423 = 0;
    EAX_527_0424 = 0;
    goto L_bb_407;
L_bb_407:
    frame0.var_mC = ECX_283_0422;
    frame0.var_m8 = EAX_527_0424;
    if ((10 <= (unsigned)EDX_260_0421)) {
        goto L_bb_407_phi_bb_412;
    } else {
        goto L_bb_408;
    }
L_bb_408:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_409;
L_bb_409:
    neverd_seh_normal = 0;
    __try {
        if (((uint8_t)((uint8_t)(((uint8_t)(DL_260_0_low420) & 0x1))) == (uint8_t)(0))) {
            neverd_seh_normal = 1;
            goto L_bb_414;
        } else {
            goto L_bb_410;
        }
L_bb_410:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_416_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 2;
        }
    }
L_bb_416_local_unwind:
    frame0.var_m8 += 2;
    goto L_bb_411;
L_bb_411:
    ld8439425 = frame0.var_m8;
    EAX_535_0426 = ld8439425;
    goto L_bb_412;
L_bb_407_phi_bb_412:
    EAX_535_0426 = EAX_527_0424;
    goto L_bb_412;
L_bb_412:
    if (((unsigned)EAX_535_0426 == 8)) {
        goto L_bb_417;
    } else {
        goto L_bb_413;
    }
L_bb_413:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_535_0426;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call8453427 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_418;
L_bb_414:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (ESI_53_0423 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_416_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 2;
        }
    }
L_bb_416_normal:
    frame0.var_m8 += 2;
    goto L_bb_415_finally_after;
L_bb_415_finally_after:
    add8497428 = frame0.var_m8 + 3;
    add8498429 = frame0.var_mC + 1;
    DL_260_0_low420 = ((uint8_t)(add8498429) & 0x1);
    EDX_260_0421 = add8498429;
    ECX_283_0422 = add8498429;
    ESI_53_0423 = add8497428;
    EAX_527_0424 = add8497428;
    goto L_bb_407;
L_bb_417:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call8522430 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_418;
L_bb_418:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D0U);
    call8535431 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D0U));
    DL_272_0_low432 = 0;
    EDX_272_0433 = 0;
    ECX_298_0434 = 0;
    EAX_548_0435 = 0;
    goto L_bb_419;
L_bb_419:
    frame0.var_mC = ECX_298_0434;
    frame0.var_m8 = EAX_548_0435;
    if ((10 <= (unsigned)EDX_272_0433)) {
        goto L_bb_419_phi_bb_425;
    } else {
        goto L_bb_420;
    }
L_bb_420:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_421;
L_bb_421:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_422;
L_bb_422:
        __try {
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_272_0_low432) & 0x1))) == (uint8_t)(0))) {
                goto L_bb_427;
            } else {
                goto L_bb_423;
            }
L_bb_423:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_424;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_429;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_424:
    ld8568436 = frame0.var_m8;
    EAX_551_0437 = ld8568436;
    goto L_bb_425;
L_bb_419_phi_bb_425:
    EAX_551_0437 = EAX_548_0435;
    goto L_bb_425;
L_bb_425:
    if (((unsigned)EAX_551_0437 == 6)) {
        goto L_bb_436;
    } else {
        goto L_bb_426;
    }
L_bb_426:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_551_0437;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call8581438 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_437;
L_bb_427:
    __try {
        __try {
            add8592439 = EAX_548_0435 + 1;
            frame0.var_m8 = add8592439;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_seh_try_end_60_2;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_429;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_429:
    __try {
        ld8603440 = *((uint32_t volatile*)(&frame0.var_m8));
        add8604441 = ld8603440 + 10;
        frame0.var_m8 = add8604441;
        goto L_bb_430;
L_bb_430:
        ld8615442 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_317_0443 = ld8615442;
        EAX_578_0444 = add8604441;
        goto L_bb_431;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_seh_try_end_60_2:
    __try {
        __try {
            ECX_317_0443 = ECX_298_0434;
            EAX_578_0444 = add8592439;
            goto L_bb_431;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_429;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_431:
    __try {
        add8618445 = EAX_578_0444 + 2;
        frame0.var_m8 = add8618445;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_59_3;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_433:
    ld8628446 = frame0.var_m8;
    goto L_bb_434;
L_bb_434:
    ld8635447 = frame0.var_mC;
    ECX_319_0448 = ld8635447;
    EAX_583_0449 = (ld8628446 + 0x14);
    goto L_bb_435;
L_seh_try_end_59_3:
    __try {
        ECX_319_0448 = ECX_317_0443;
        EAX_583_0449 = add8618445;
        goto L_bb_435;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_435:
    add8637450 = ECX_319_0448 + 1;
    DL_272_0_low432 = ((uint8_t)(add8637450) & 0x1);
    EDX_272_0433 = add8637450;
    ECX_298_0434 = add8637450;
    EAX_548_0435 = (EAX_583_0449 + 3);
    goto L_bb_419;
L_bb_436:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call8642451 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_437;
L_bb_437:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E0U);
    call8655452 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E0U));
    DL_278_0_low453 = 0;
    EDX_278_0454 = 0;
    ECX_304_0455 = 0;
    ESI_59_0456 = 0;
    EAX_557_0457 = 0;
    goto L_bb_438;
L_bb_438:
    frame0.var_mC = ECX_304_0455;
    frame0.var_m8 = EAX_557_0457;
    if ((10 <= (unsigned)EDX_278_0454)) {
        goto L_bb_438_phi_bb_444;
    } else {
        goto L_bb_439;
    }
L_bb_439:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_440;
L_bb_440:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_441;
L_bb_441:
        __try {
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_278_0_low453) & 0x1))) == (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_446;
            } else {
                goto L_bb_442;
            }
L_bb_442:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_449_local_unwind;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 2;
            }
        }
L_bb_449_local_unwind:
        neverd_seh_normal = 0;
        ld8790_local_unwind458 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8796_local_unwind459 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8790_local_unwind458 + 2);
        neverd_seh_normal = 1;
        goto L_bb_450_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 4;
        }
    }
L_bb_450_local_unwind:
    frame0.var_m8 += 4;
    goto L_bb_443;
L_bb_443:
    ld8703460 = frame0.var_m8;
    EAX_568_0461 = ld8703460;
    goto L_bb_444;
L_bb_438_phi_bb_444:
    EAX_568_0461 = EAX_557_0457;
    goto L_bb_444;
L_bb_444:
    if (((unsigned)EAX_568_0461 == 0x15)) {
        goto L_bb_451;
    } else {
        goto L_bb_445;
    }
L_bb_445:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_568_0461;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call8717462 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_452;
L_bb_446:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (ESI_59_0456 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_449_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 2;
            }
        }
L_bb_449_normal:
        neverd_seh_normal = 0;
        ld8790_normal463 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8796_normal464 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8790_normal463 + 2);
        goto L_bb_447_finally_after;
L_bb_447_finally_after:
        ld8755465 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8755465 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_450_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 4;
        }
    }
L_bb_450_normal:
    frame0.var_m8 += 4;
    goto L_bb_448_finally_after;
L_bb_448_finally_after:
    add8782466 = frame0.var_m8 + 5;
    add8783467 = frame0.var_mC + 1;
    DL_278_0_low453 = ((uint8_t)(add8783467) & 0x1);
    EDX_278_0454 = add8783467;
    ECX_304_0455 = add8783467;
    ESI_59_0456 = add8782466;
    EAX_557_0457 = add8782466;
    goto L_bb_438;
L_bb_451:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call8826468 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_452;
L_bb_452:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F0U);
    call8839469 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F0U));
    frame0.var_m8 = 0;
    frame0.var_mC = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_453;
L_bb_453:
    neverd_seh_normal = 0;
    #if defined(__clang__) && defined(_MSC_VER)
    {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_457;
    #endif
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_455_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup961:
            goto seh_cleanup962;
seh_cleanup962:
            ld8874797 = frame0.var_m8;
            goto seh_cleanup963;
seh_cleanup963:
            add8875798 = ld8874797 + 2;
            frame0.var_m8 = add8875798;
            EAX_590_0472 = add8875798;
            EBP_116_0473 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_457;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_455_normal:
    ld8874_normal470 = frame0.var_m8;
    goto L_bb_456_normal;
L_bb_456_normal:
    add8875_normal471 = ld8874_normal470 + 2;
    frame0.var_m8 = add8875_normal471;
    EAX_590_0472 = add8875_normal471;
    EBP_116_0473 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_457;
L_bb_457:
    add8882474 = EBP_116_0473 + -112;
    if (((unsigned)EAX_590_0472 == 2)) {
        goto L_bb_459;
    } else {
        goto L_bb_458;
    }
L_bb_458:
    sub8889475 = add8882474 - 4;
    *(uint32_t *)((void*)sub8889475) = EAX_590_0472;
    *(uint32_t *)((void*)(sub8889475 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call8896476 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_460;
L_bb_459:
    *(uint32_t *)((void*)(add8882474 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call8909477 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_460;
L_bb_460:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7400U);
    call8922478 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7400U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_116_0473 + 0x6C)))) = 0;
    goto L_bb_461;
L_bb_461:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_462;
L_bb_462:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_465;
L_bb_465:
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_469;
        #endif
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_467_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup965:
                goto seh_cleanup966;
seh_cleanup966:
                ld8957821 = frame0.var_m8;
                goto seh_cleanup967;
seh_cleanup967:
                frame0.var_m8 = (ld8957821 + 2);
                EBP_117_0480 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_469;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_467_normal:
        neverd_seh_normal = 0;
        ld8957_normal479 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_468_normal;
L_bb_468_normal:
        frame0.var_m8 = (ld8957_normal479 + 2);
        EBP_117_0480 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_469;
L_bb_469:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_473_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 5;
        }
    }
L_bb_473_local_unwind:
    frame0.var_m8 += 5;
    goto L_bb_470;
L_bb_470:
    ld8983481 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_117_0480 + 0x6C))));
    goto L_bb_471;
L_bb_471:
    if (((unsigned)ld8983481 == 7)) {
        goto L_bb_474;
    } else {
        goto L_bb_472;
    }
L_bb_472:
    *(uint32_t *)((char*)&frame0 + 40) = ld8983481;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call8998482 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_475;
L_bb_474:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9024483 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_475;
L_bb_475:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7410U);
    call9037484 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7410U));
    frame0.var_m8 = 0;
    frame0.var_mC = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_476;
L_bb_476:
    neverd_seh_normal = 0;
    #if defined(__clang__) && defined(_MSC_VER)
    {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_483;
    #endif
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_477;
L_bb_477:
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_480_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 2;
            }
        }
L_bb_480_normal:
        neverd_seh_normal = 0;
        ld9092_normal485 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9092_normal485 + 2);
        goto L_bb_478_finally_after;
L_bb_478_finally_after:
        ld9070486 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9070486 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_481_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup971:
            goto seh_cleanup972;
seh_cleanup972:
            ld9105799 = frame0.var_m8;
            goto seh_cleanup973;
seh_cleanup973:
            add9106800 = ld9105799 + 5;
            frame0.var_m8 = add9106800;
            EAX_619_0489 = add9106800;
            EBP_121_0490 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_483;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_481_normal:
    ld9105_normal487 = frame0.var_m8;
    goto L_bb_482_normal;
L_bb_482_normal:
    add9106_normal488 = ld9105_normal487 + 5;
    frame0.var_m8 = add9106_normal488;
    EAX_619_0489 = add9106_normal488;
    EBP_121_0490 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_483;
L_bb_483:
    add9113491 = EBP_121_0490 + -112;
    if (((unsigned)EAX_619_0489 == 0xB)) {
        goto L_bb_485;
    } else {
        goto L_bb_484;
    }
L_bb_484:
    sub9120492 = add9113491 - 4;
    *(uint32_t *)((void*)sub9120492) = EAX_619_0489;
    *(uint32_t *)((void*)(sub9120492 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call9127493 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_486;
L_bb_485:
    *(uint32_t *)((void*)(add9113491 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9140494 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_486;
L_bb_486:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7420U);
    call9153495 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7420U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0490 + 0x6C)))) = 0;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0490 + 0x68)))) = 1;
    ld9178496 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0490 + 100))));
    if (((unsigned)ld9178496 == 0)) {
        goto L_bb_496;
    } else {
        goto L_bb_487;
    }
L_bb_487:
    if (((unsigned)ld9178496 != 1)) {
        goto L_bb_487_phi_bb_494;
    } else {
        goto L_bb_488;
    }
L_bb_488:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_489;
L_bb_489:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_490;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_492;
    }
L_bb_490:
    ld9195497 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0490 + 0x6C))));
    EAX_630_0500 = ld9195497;
    goto L_bb_494;
L_bb_492:
    ld9201498 = frame0.var_m8;
    goto L_bb_493;
L_bb_493:
    add9202499 = ld9201498 + 0x2A;
    frame0.var_m8 = add9202499;
    EAX_630_0500 = add9202499;
    goto L_bb_494;
L_bb_487_phi_bb_494:
    EAX_630_0500 = 0;
    goto L_bb_494;
L_bb_494:
    if (((unsigned)EAX_630_0500 != 0)) {
        goto L_bb_494_phi_bb_497;
    } else {
        goto L_bb_495;
    }
L_bb_495:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9213501 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_498;
L_bb_496:
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0490 + 0x6C)))) = 100;
    EAX_632_0502 = 100;
    goto L_bb_497;
L_bb_494_phi_bb_497:
    EAX_632_0502 = EAX_630_0500;
    goto L_bb_497;
L_bb_497:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_632_0502;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call9234503 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_498;
L_bb_498:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7430U);
    call9248504 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7430U));
    frame0.var_m8 = 0;
    ld9268505 = frame0.var_m10;
    if (((unsigned)ld9268505 == 0)) {
        goto L_bb_506;
    } else {
        goto L_bb_499;
    }
L_bb_499:
    if (((unsigned)ld9268505 != 1)) {
        goto L_bb_499_phi_bb_504;
    } else {
        goto L_bb_500;
    }
L_bb_500:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_501;
L_bb_501:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_503_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 2;
        }
    }
L_bb_503_local_unwind:
    frame0.var_m8 += 2;
    goto L_bb_502;
L_bb_502:
    ld9297506 = frame0.var_m8;
    EAX_640_0507 = ld9297506;
    goto L_bb_504;
L_bb_499_phi_bb_504:
    EAX_640_0507 = 0;
    goto L_bb_504;
L_bb_504:
    if (((unsigned)EAX_640_0507 != 2)) {
        goto L_bb_504_phi_bb_507;
    } else {
        goto L_bb_505;
    }
L_bb_505:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9316508 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_508;
L_bb_506:
    frame0.var_m8 = 100;
    EAX_643_0509 = 100;
    goto L_bb_507;
L_bb_504_phi_bb_507:
    EAX_643_0509 = EAX_640_0507;
    goto L_bb_507;
L_bb_507:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_643_0509;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call9337510 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_508;
L_bb_508:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7440U);
    call9350511 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7440U));
    frame0.var_m8 = 0;
    ld9371512 = frame0.var_m10;
    if (((unsigned)ld9371512 == 0)) {
        goto L_bb_523;
    } else {
        goto L_bb_509;
    }
L_bb_509:
    if (((unsigned)ld9371512 != 1)) {
        goto L_bb_509_phi_bb_521;
    } else {
        goto L_bb_510;
    }
L_bb_510:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_511;
L_bb_511:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_512;
L_bb_512:
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_513;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_515;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_518;
    }
L_bb_513:
    ld9387513 = frame0.var_m8;
    EAX_661_0520 = ld9387513;
    goto L_bb_521;
L_bb_515:
    __try {
        ld9395514 = *((uint32_t volatile*)(&frame0.var_m8));
        add9396515 = ld9395514 + 10;
        frame0.var_m8 = add9396515;
        goto L_bb_516;
L_bb_516:
        add9403516 = add9396515 + 2;
        frame0.var_m8 = add9403516;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_70_3;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_518;
    }
L_bb_518:
    ld9414517 = frame0.var_m8;
    EAX_659_0518 = (ld9414517 + 0x14);
    goto L_bb_520;
L_seh_try_end_70_3:
    __try {
        EAX_659_0518 = add9403516;
        goto L_bb_520;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_518;
    }
L_bb_520:
    add9417519 = EAX_659_0518 + 3;
    frame0.var_m8 = add9417519;
    EAX_661_0520 = add9417519;
    goto L_bb_521;
L_bb_509_phi_bb_521:
    EAX_661_0520 = 0;
    goto L_bb_521;
L_bb_521:
    if (((unsigned)EAX_661_0520 != 0)) {
        goto L_bb_521_phi_bb_524;
    } else {
        goto L_bb_522;
    }
L_bb_522:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9427521 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_525;
L_bb_523:
    frame0.var_m8 = 100;
    EAX_663_0522 = 100;
    goto L_bb_524;
L_bb_521_phi_bb_524:
    EAX_663_0522 = EAX_661_0520;
    goto L_bb_524;
L_bb_524:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_663_0522;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call9448523 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_525;
L_bb_525:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7450U);
    call9462524 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7450U));
    frame0.var_m8 = 0;
    ld9482525 = frame0.var_m10;
    if (((unsigned)ld9482525 == 0)) {
        goto L_bb_535;
    } else {
        goto L_bb_526;
    }
L_bb_526:
    if (((unsigned)ld9482525 != 1)) {
        goto L_bb_526_phi_bb_532;
    } else {
        goto L_bb_527;
    }
L_bb_527:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_528;
L_bb_528:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_529;
L_bb_529:
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_531_local_unwind;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 2;
            }
        }
L_bb_531_local_unwind:
        neverd_seh_normal = 0;
        ld9516_local_unwind526 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9516_local_unwind526 + 2);
        neverd_seh_normal = 1;
        goto L_bb_534_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 4;
        }
    }
L_bb_534_local_unwind:
    frame0.var_m8 += 4;
    goto L_bb_530;
L_bb_530:
    ld9510527 = frame0.var_m8;
    EAX_671_0528 = ld9510527;
    goto L_bb_532;
L_bb_526_phi_bb_532:
    EAX_671_0528 = 0;
    goto L_bb_532;
L_bb_532:
    if (((unsigned)EAX_671_0528 != 6)) {
        goto L_bb_532_phi_bb_536;
    } else {
        goto L_bb_533;
    }
L_bb_533:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9529529 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_537;
L_bb_535:
    frame0.var_m8 = 100;
    EAX_674_0530 = 100;
    goto L_bb_536;
L_bb_532_phi_bb_536:
    EAX_674_0530 = EAX_671_0528;
    goto L_bb_536;
L_bb_536:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_674_0530;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call9563531 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_537;
L_bb_537:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7460U);
    call9576532 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7460U));
    frame0.var_m8 = 0;
    ld9597533 = frame0.var_m10;
    if (((unsigned)ld9597533 == 0)) {
        goto L_bb_547;
    } else {
        goto L_bb_538;
    }
L_bb_538:
    if (((unsigned)ld9597533 != 1)) {
        goto L_bb_538_phi_bb_545;
    } else {
        goto L_bb_539;
    }
L_bb_539:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_540;
L_bb_540:
    neverd_seh_normal = 0;
    #if defined(__clang__) && defined(_MSC_VER)
    {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_544;
    #endif
    __try {
        frame0.var_m8 = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_542_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup978:
            goto seh_cleanup979;
seh_cleanup979:
            ld9630801 = frame0.var_m8;
            goto seh_cleanup980;
seh_cleanup980:
            add9631802 = ld9630801 + 2;
            frame0.var_m8 = add9631802;
            EAX_687_0536 = add9631802;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_544;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_542_normal:
    ld9630_normal534 = frame0.var_m8;
    goto L_bb_543_normal;
L_bb_543_normal:
    add9631_normal535 = ld9630_normal534 + 2;
    frame0.var_m8 = add9631_normal535;
    EAX_687_0536 = add9631_normal535;
    goto L_bb_544;
L_bb_544:
    EAX_688_0537 = EAX_687_0536;
    goto L_bb_545;
L_bb_538_phi_bb_545:
    EAX_688_0537 = 0;
    goto L_bb_545;
L_bb_545:
    if (((unsigned)EAX_688_0537 != 3)) {
        goto L_bb_545_phi_bb_548;
    } else {
        goto L_bb_546;
    }
L_bb_546:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9642538 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_549;
L_bb_547:
    frame0.var_m8 = 100;
    EAX_690_0539 = 100;
    goto L_bb_548;
L_bb_545_phi_bb_548:
    EAX_690_0539 = EAX_688_0537;
    goto L_bb_548;
L_bb_548:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_690_0539;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call9663540 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_549;
L_bb_549:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7470U);
    call9677541 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7470U));
    frame0.var_m8 = 0;
    ld9697542 = frame0.var_m10;
    if (((unsigned)ld9697542 == 0)) {
        goto L_bb_562;
    } else {
        goto L_bb_550;
    }
L_bb_550:
    if (((unsigned)ld9697542 != 1)) {
        goto L_bb_550_phi_bb_560;
    } else {
        goto L_bb_551;
    }
L_bb_551:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_552;
L_bb_552:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_553;
L_bb_553:
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_557;
        #endif
        __try {
            frame0.var_m8 = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_555_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup982:
                goto seh_cleanup983;
seh_cleanup983:
                ld9730822 = frame0.var_m8;
                goto seh_cleanup984;
seh_cleanup984:
                frame0.var_m8 = (ld9730822 + 2);
                EBP_139_0544 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_557;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_555_normal:
        neverd_seh_normal = 0;
        ld9730_normal543 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_556_normal;
L_bb_556_normal:
        frame0.var_m8 = (ld9730_normal543 + 2);
        EBP_139_0544 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_557;
L_bb_557:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_559_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 5;
        }
    }
L_bb_559_local_unwind:
    frame0.var_m8 += 5;
    goto L_bb_558;
L_bb_558:
    ld9756545 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_139_0544 + 0x6C))));
    EAX_705_0546 = ld9756545;
    goto L_bb_560;
L_bb_550_phi_bb_560:
    EAX_705_0546 = 0;
    goto L_bb_560;
L_bb_560:
    if (((unsigned)EAX_705_0546 != 8)) {
        goto L_bb_560_phi_bb_563;
    } else {
        goto L_bb_561;
    }
L_bb_561:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9775547 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_564;
L_bb_562:
    frame0.var_m8 = 100;
    EAX_707_0548 = 100;
    goto L_bb_563;
L_bb_560_phi_bb_563:
    EAX_707_0548 = EAX_705_0546;
    goto L_bb_563;
L_bb_563:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_707_0548;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call9796549 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_564;
L_bb_564:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7480U);
    call9810550 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7480U));
    frame0.var_m8 = 0;
    ld9830551 = frame0.var_m10;
    if (((unsigned)ld9830551 == 0)) {
        goto L_bb_577;
    } else {
        goto L_bb_565;
    }
L_bb_565:
    if (((unsigned)ld9830551 != 1)) {
        goto L_bb_565_phi_bb_575;
    } else {
        goto L_bb_566;
    }
L_bb_566:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_567;
L_bb_567:
    neverd_seh_normal = 0;
    #if defined(__clang__) && defined(_MSC_VER)
    {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_574;
    #endif
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_568;
L_bb_568:
        __try {
            frame0.var_m8 = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_571_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 2;
            }
        }
L_bb_571_normal:
        neverd_seh_normal = 0;
        ld9883_normal552 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9883_normal552 + 2);
        goto L_bb_569_finally_after;
L_bb_569_finally_after:
        ld9861553 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9861553 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_572_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup988:
            goto seh_cleanup989;
seh_cleanup989:
            ld9896803 = frame0.var_m8;
            goto seh_cleanup990;
seh_cleanup990:
            add9897804 = ld9896803 + 5;
            frame0.var_m8 = add9897804;
            EAX_721_0556 = add9897804;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_574;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_572_normal:
    ld9896_normal554 = frame0.var_m8;
    goto L_bb_573_normal;
L_bb_573_normal:
    add9897_normal555 = ld9896_normal554 + 5;
    frame0.var_m8 = add9897_normal555;
    EAX_721_0556 = add9897_normal555;
    goto L_bb_574;
L_bb_574:
    EAX_722_0557 = EAX_721_0556;
    goto L_bb_575;
L_bb_565_phi_bb_575:
    EAX_722_0557 = 0;
    goto L_bb_575;
L_bb_575:
    if (((unsigned)EAX_722_0557 != 0xC)) {
        goto L_bb_575_phi_bb_578;
    } else {
        goto L_bb_576;
    }
L_bb_576:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9908558 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_579;
L_bb_577:
    frame0.var_m8 = 100;
    EAX_724_0559 = 100;
    goto L_bb_578;
L_bb_575_phi_bb_578:
    EAX_724_0559 = EAX_722_0557;
    goto L_bb_578;
L_bb_578:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_724_0559;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call9929560 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_579;
L_bb_579:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7490U);
    call9943561 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7490U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_580;
L_bb_580:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m2C = 1;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        call996413751562 = sub_401000(0);
        goto L_bb_580_seh_cont;
L_bb_580_seh_cont:
        frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call996413751562 != 0)) & 0x1))))) & 0x61) + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_581;
L_bb_581:
        frame0.var_m2C = 0;
        neverd_seh_normal = 1;
        goto L_bb_584_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup992:
            goto seh_cleanup993;
seh_cleanup993:
            ld10029805 = frame0.var_m8;
            if (((unsigned)frame0.var_m2C != 0)) {
                goto seh_cleanup994;
            } else {
                goto seh_cleanup996;
            }
seh_cleanup994:
            goto seh_cleanup995;
seh_cleanup995:
            goto seh_cleanup_done997;
seh_cleanup996:
            frame0.var_m8 = (ld10029805 + 5);
            goto seh_cleanup995;
seh_cleanup_done997:;
        }
    }
L_bb_584_normal:
    ld10029_normal563 = frame0.var_m8;
    if (((unsigned)frame0.var_m2C != 0)) {
        goto L_bb_581_finally_after;
    } else {
        goto L_bb_585_normal;
    }
L_bb_585_normal:
    frame0.var_m8 = (ld10029_normal563 + 5);
    goto L_bb_581_finally_after;
L_bb_581_finally_after:
    ld10001564 = frame0.var_m8;
    goto L_bb_582;
L_bb_582:
    if (((unsigned)ld10001564 == 8)) {
        goto L_bb_587;
    } else {
        goto L_bb_583;
    }
L_bb_583:
    *(uint32_t *)((char*)&frame0 + 40) = ld10001564;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call10014565 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_588;
L_bb_587:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call10048566 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_588;
L_bb_588:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A0U);
    call10061567 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A0U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_589;
L_bb_589:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m30 = 1;
        frame0.var_mC = 0;
        EDI_15_0568 = 0;
        ESI_64_0569 = 0;
        neverd_seh_normal = 1;
        goto L_bb_590;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup999:
            goto seh_cleanup1000;
seh_cleanup1000:
            ld10173806 = frame0.var_m8;
            if (((unsigned)frame0.var_m30 != 0)) {
                goto seh_cleanup1001;
            } else {
                goto seh_cleanup1003;
            }
seh_cleanup1001:
            goto seh_cleanup1002;
seh_cleanup1002:
            goto seh_cleanup_done1004;
seh_cleanup1003:
            frame0.var_m8 = (ld10173806 + 5);
            goto seh_cleanup1002;
seh_cleanup_done1004:;
        }
    }
L_bb_590:
    neverd_seh_normal = 0;
    __try {
        if ((10 <= (unsigned)ESI_64_0569)) {
            goto L_bb_593;
        } else {
            goto L_bb_591;
        }
L_bb_591:
        *(uint32_t*)((char*)&frame0 + 40) = ESI_64_0569;
        call1009513752570 = sub_401000(ESI_64_0569);
        goto L_bb_591_seh_cont;
L_bb_591_seh_cont:
        if (((unsigned)call1009513752570 != (unsigned)ESI_64_0569)) {
            neverd_seh_normal = 1;
            goto L_bb_597;
        } else {
            goto L_bb_592;
        }
L_bb_592:
        frame0.var_m8 = (EDI_15_0568 + 3);
        goto L_bb_593;
L_bb_593:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_594;
L_bb_594:
        frame0.var_m30 = 0;
        neverd_seh_normal = 1;
        goto L_bb_598_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1006:
            goto seh_cleanup1007;
seh_cleanup1007:
            ld10173806 = frame0.var_m8;
            if (((unsigned)frame0.var_m30 != 0)) {
                goto seh_cleanup1008;
            } else {
                goto seh_cleanup1010;
            }
seh_cleanup1008:
            goto seh_cleanup1009;
seh_cleanup1009:
            goto seh_cleanup_done1011;
seh_cleanup1010:
            frame0.var_m8 = (ld10173806 + 5);
            goto seh_cleanup1009;
seh_cleanup_done1011:;
        }
    }
L_bb_598_normal:
    ld10173_normal571 = frame0.var_m8;
    if (((unsigned)frame0.var_m30 != 0)) {
        goto L_bb_594_finally_after;
    } else {
        goto L_bb_599_normal;
    }
L_bb_599_normal:
    frame0.var_m8 = (ld10173_normal571 + 5);
    goto L_bb_594_finally_after;
L_bb_594_finally_after:
    ld10131572 = frame0.var_m8;
    goto L_bb_595;
L_bb_595:
    if (((unsigned)ld10131572 == 8)) {
        goto L_bb_601;
    } else {
        goto L_bb_596;
    }
L_bb_596:
    *(uint32_t *)((char*)&frame0 + 40) = ld10131572;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call10144573 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_602;
L_bb_597:
    neverd_seh_normal = 0;
    __try {
        add10155574 = EDI_15_0568 + 100;
        frame0.var_m8 = add10155574;
        add10162575 = ESI_64_0569 + 1;
        frame0.var_mC = add10162575;
        EDI_15_0568 = add10155574;
        ESI_64_0569 = add10162575;
        neverd_seh_normal = 1;
        goto L_bb_590;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1012:
            goto seh_cleanup1013;
seh_cleanup1013:
            ld10173806 = frame0.var_m8;
            if (((unsigned)frame0.var_m30 != 0)) {
                goto seh_cleanup1014;
            } else {
                goto seh_cleanup1016;
            }
seh_cleanup1014:
            goto seh_cleanup1015;
seh_cleanup1015:
            goto seh_cleanup_done1017;
seh_cleanup1016:
            frame0.var_m8 = (ld10173806 + 5);
            goto seh_cleanup1015;
seh_cleanup_done1017:;
        }
    }
L_bb_601:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call10192576 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_602;
L_bb_602:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B0U);
    call10205577 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B0U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_603;
L_bb_603:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m34 = 1;
        ld10230578 = *((uint32_t volatile*)(&frame0.var_m10));
        frame0.var_m8 = 100;
        if (((unsigned)ld10230578 != 1)) {
            goto L_bb_605;
        } else {
            goto L_bb_604;
        }
L_bb_604:
        frame0.var_m8 = 3;
        goto L_bb_605;
L_bb_605:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_606;
L_bb_606:
        frame0.var_m34 = 0;
        neverd_seh_normal = 1;
        goto L_bb_609_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1018:
            goto seh_cleanup1019;
seh_cleanup1019:
            ld10289807 = frame0.var_m8;
            if (((unsigned)frame0.var_m34 != 0)) {
                goto seh_cleanup1020;
            } else {
                goto seh_cleanup1022;
            }
seh_cleanup1020:
            goto seh_cleanup1021;
seh_cleanup1021:
            goto seh_cleanup_done1023;
seh_cleanup1022:
            frame0.var_m8 = (ld10289807 + 5);
            goto seh_cleanup1021;
seh_cleanup_done1023:;
        }
    }
L_bb_609_normal:
    ld10289_normal579 = frame0.var_m8;
    if (((unsigned)frame0.var_m34 != 0)) {
        goto L_bb_606_finally_after;
    } else {
        goto L_bb_610_normal;
    }
L_bb_610_normal:
    frame0.var_m8 = (ld10289_normal579 + 5);
    goto L_bb_606_finally_after;
L_bb_606_finally_after:
    ld10261580 = frame0.var_m8;
    goto L_bb_607;
L_bb_607:
    if (((unsigned)ld10261580 == 8)) {
        goto L_bb_612;
    } else {
        goto L_bb_608;
    }
L_bb_608:
    *(uint32_t *)((char*)&frame0 + 40) = ld10261580;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call10274581 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_613;
L_bb_612:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call10308582 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_613;
L_bb_613:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C0U);
    call10321583 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C0U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_614;
L_bb_614:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m3C = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_615;
L_bb_615:
        __try {
            frame0.var_m38 = 1;
            *(uint32_t*)((char*)&frame0 + 40) = 0;
            call1034713753584 = sub_401000(0);
            goto L_bb_615_seh_cont;
L_bb_615_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1034713753584 != 0)) & 0x1))))) & 0x61) + 3);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_616;
L_bb_616:
            frame0.var_m38 = 0;
            neverd_seh_normal = 1;
            goto L_bb_619_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1025:
                goto seh_cleanup1026;
seh_cleanup1026:
                ld10410823 = frame0.var_m8;
                if (((unsigned)frame0.var_m38 != 0)) {
                    goto seh_cleanup1027;
                } else {
                    goto seh_cleanup1029;
                }
seh_cleanup1027:
                goto seh_cleanup1028;
seh_cleanup1028:
                goto seh_cleanup_done1030;
seh_cleanup1029:
                frame0.var_m8 = (ld10410823 + 5);
                goto seh_cleanup1028;
seh_cleanup_done1030:;
            }
        }
L_bb_619_normal:
        neverd_seh_normal = 0;
        ld10410_normal585 = *((uint32_t volatile*)(&frame0.var_m8));
        ld10416_normal586 = *((uint32_t volatile*)(&frame0.var_m38));
        if (((unsigned)ld10416_normal586 != 0)) {
            goto L_bb_616_finally_after;
        } else {
            goto L_bb_620_normal;
        }
L_bb_620_normal:
        frame0.var_m8 = (ld10410_normal585 + 5);
        goto L_bb_616_finally_after;
L_bb_616_finally_after:
        ld10384587 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_617;
L_bb_617:
        *(uint32_t*)((char*)&frame0 + 40) = ld10384587;
        call1039113754588 = sub_401000(ld10384587);
        goto L_bb_617_seh_cont;
L_bb_617_seh_cont:
        if (((unsigned)call1039113754588 != (unsigned)ld10384587)) {
            goto L_bb_622;
        } else {
            goto L_bb_618;
        }
L_bb_618:
        ESI_69_0589 = (ld10384587 + 3);
        goto L_bb_623;
L_bb_622:
        ESI_69_0589 = (ld10384587 + 100);
        goto L_bb_623;
L_bb_623:
        frame0.var_m8 = ESI_69_0589;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_624;
L_bb_624:
        frame0.var_m3C = 0;
        neverd_seh_normal = 1;
        goto L_bb_627_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1032:
            goto seh_cleanup1033;
seh_cleanup1033:
            ld10479808 = frame0.var_m8;
            if (((unsigned)frame0.var_m3C != 0)) {
                goto seh_cleanup1034;
            } else {
                goto seh_cleanup1036;
            }
seh_cleanup1034:
            goto seh_cleanup1035;
seh_cleanup1035:
            goto seh_cleanup_done1037;
seh_cleanup1036:
            frame0.var_m8 = (ld10479808 + 5);
            goto seh_cleanup1035;
seh_cleanup_done1037:;
        }
    }
L_bb_627_normal:
    ld10479_normal590 = frame0.var_m8;
    if (((unsigned)frame0.var_m3C != 0)) {
        goto L_bb_624_finally_after;
    } else {
        goto L_bb_628_normal;
    }
L_bb_628_normal:
    frame0.var_m8 = (ld10479_normal590 + 5);
    goto L_bb_624_finally_after;
L_bb_624_finally_after:
    ld10451591 = frame0.var_m8;
    goto L_bb_625;
L_bb_625:
    if (((unsigned)ld10451591 == 0x10)) {
        goto L_bb_630;
    } else {
        goto L_bb_626;
    }
L_bb_626:
    *(uint32_t *)((char*)&frame0 + 40) = ld10451591;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call10464592 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_631;
L_bb_630:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call10498593 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_631;
L_bb_631:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D0U);
    call10511594 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D0U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_632;
L_bb_632:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m44 = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_633;
L_bb_633:
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_642;
        #endif
        __try {
            frame0.var_m40 = 1;
            *(uint32_t*)((char*)&frame0 + 40) = 0;
            call1053713755595 = sub_401000(0);
            goto L_bb_633_seh_cont;
L_bb_633_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1053713755595 != 0)) & 0x1))))) & 0x61) + 3);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_634;
L_bb_634:
            frame0.var_m40 = 0;
            neverd_seh_normal = 1;
            goto L_bb_640_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1039:
                goto seh_cleanup1040;
seh_cleanup1040:
                if (((unsigned)frame0.var_m40 != 0)) {
                    goto seh_cleanup1041;
                } else {
                    goto seh_cleanup1042;
                }
seh_cleanup1041:
                goto seh_cleanup_done1043;
seh_cleanup1042:
                frame0.var_m8 += 5;
                neverd_seh_normal = 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_642;
                #endif
seh_cleanup_done1043:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_640_normal:
        neverd_seh_normal = 0;
        ld10634_normal596 = *((uint32_t volatile*)(&frame0.var_m40));
        if (((unsigned)ld10634_normal596 != 0)) {
            goto L_bb_635;
        } else {
            goto L_bb_641_normal;
        }
L_bb_641_normal:
        ld10642_normal597 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10642_normal597 + 5);
        neverd_seh_normal = 1;
        goto L_bb_642;
L_bb_635:
        ld10575598 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10575598 + 100);
        neverd_seh_normal = 1;
        goto L_bb_636;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1046:
            goto seh_cleanup1047;
seh_cleanup1047:
            ld10656809 = frame0.var_m8;
            if (((unsigned)frame0.var_m44 != 0)) {
                goto seh_cleanup1048;
            } else {
                goto seh_cleanup1050;
            }
seh_cleanup1048:
            goto seh_cleanup1049;
seh_cleanup1049:
            goto seh_cleanup_done1051;
seh_cleanup1050:
            frame0.var_m8 = (ld10656809 + 5);
            goto seh_cleanup1049;
seh_cleanup_done1051:;
        }
    }
L_bb_636:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_637;
L_bb_637:
        frame0.var_m44 = 0;
        neverd_seh_normal = 1;
        goto L_bb_644_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1053:
            goto seh_cleanup1054;
seh_cleanup1054:
            ld10656809 = frame0.var_m8;
            if (((unsigned)frame0.var_m44 != 0)) {
                goto seh_cleanup1055;
            } else {
                goto seh_cleanup1057;
            }
seh_cleanup1055:
            goto seh_cleanup1056;
seh_cleanup1056:
            goto seh_cleanup_done1058;
seh_cleanup1057:
            frame0.var_m8 = (ld10656809 + 5);
            goto seh_cleanup1056;
seh_cleanup_done1058:;
        }
    }
L_bb_644_normal:
    ld10656_normal599 = frame0.var_m8;
    if (((unsigned)frame0.var_m44 != 0)) {
        goto L_bb_637_finally_after;
    } else {
        goto L_bb_645_normal;
    }
L_bb_645_normal:
    frame0.var_m8 = (ld10656_normal599 + 5);
    goto L_bb_637_finally_after;
L_bb_637_finally_after:
    ld10605600 = frame0.var_m8;
    goto L_bb_638;
L_bb_638:
    if (((unsigned)ld10605600 == 0xD)) {
        goto L_bb_647;
    } else {
        goto L_bb_639;
    }
L_bb_639:
    *(uint32_t *)((char*)&frame0 + 40) = ld10605600;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call10618601 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_648;
L_bb_642:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_636;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1059:
            goto seh_cleanup1060;
seh_cleanup1060:
            ld10656809 = frame0.var_m8;
            if (((unsigned)frame0.var_m44 != 0)) {
                goto seh_cleanup1061;
            } else {
                goto seh_cleanup1063;
            }
seh_cleanup1061:
            goto seh_cleanup1062;
seh_cleanup1062:
            goto seh_cleanup_done1064;
seh_cleanup1063:
            frame0.var_m8 = (ld10656809 + 5);
            goto seh_cleanup1062;
seh_cleanup_done1064:;
        }
    }
L_bb_647:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call10675602 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_648;
L_bb_648:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E0U);
    call10688603 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E0U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_649;
L_bb_649:
    __try {
        frame0.var_m8 = 1;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        frame0.var_mF0 = 0;
        frame0.var_mF4 = -1073741675;
        ld10723604 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld10728605 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld10733606 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld10723604, ld10728605, (const uintptr_t *)(uintptr_t)(ld10733606));
        goto L_bb_649_seh_cont;
L_bb_649_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_650;
    } __except ((int32_t)sub_4014C0_seh_filter_4207588((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_652;
    }
L_bb_650:
    ld10758608 = frame0.var_m8;
    EAX_805_0612 = ld10758608;
    goto L_bb_656;
L_bb_652:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_653;
L_bb_653:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m48 = 1;
        ld10777609 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10777609 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_654;
L_bb_654:
        frame0.var_m48 = 0;
        neverd_seh_normal = 1;
        goto L_bb_658_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1065:
            goto seh_cleanup1066;
seh_cleanup1066:
            ld10832810 = frame0.var_m8;
            if (((unsigned)frame0.var_m48 != 0)) {
                goto seh_cleanup1067;
            } else {
                goto seh_cleanup1069;
            }
seh_cleanup1067:
            goto seh_cleanup1068;
seh_cleanup1068:
            goto seh_cleanup_done1070;
seh_cleanup1069:
            frame0.var_m8 = (ld10832810 + 5);
            goto seh_cleanup1068;
seh_cleanup_done1070:;
        }
    }
L_bb_658_normal:
    ld10832_normal610 = frame0.var_m8;
    if (((unsigned)frame0.var_m48 != 0)) {
        goto L_bb_654_finally_after;
    } else {
        goto L_bb_659_normal;
    }
L_bb_659_normal:
    frame0.var_m8 = (ld10832_normal610 + 5);
    goto L_bb_654_finally_after;
L_bb_654_finally_after:
    ld10802611 = frame0.var_m8;
    goto L_bb_655;
L_bb_655:
    EAX_805_0612 = ld10802611;
    goto L_bb_656;
L_bb_656:
    if (((unsigned)EAX_805_0612 == 9)) {
        goto L_bb_661;
    } else {
        goto L_bb_657;
    }
L_bb_657:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_805_0612;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call10817613 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_662;
L_bb_661:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call10851614 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_662;
L_bb_662:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F0U);
    call10864615 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F0U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_663;
L_bb_663:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m4C = 1;
        frame0.var_m8 = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_664;
L_bb_664:
        frame0.var_m4C = 0;
        neverd_seh_normal = 1;
        goto L_bb_667_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1072:
            goto seh_cleanup1073;
seh_cleanup1073:
            if (((unsigned)frame0.var_m4C != 0)) {
                goto seh_cleanup1074;
            } else {
                goto seh_cleanup1076;
            }
seh_cleanup1074:
            goto seh_cleanup1075;
seh_cleanup1075:
            goto seh_cleanup_done1083;
seh_cleanup1076:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            seh_inner_normal849 = 0;
            __try {
                frame0.var_m50 = 1;
                ld10946812 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld10946812 + 3);
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal849 = 1;
            } __finally {
                if (!seh_inner_normal849) {
seh_cleanup1085:
                    goto seh_cleanup1086;
seh_cleanup1086:
                    ld10977_nested811 = frame0.var_m8;
                    if (((unsigned)frame0.var_m50 != 0)) {
                        goto seh_cleanup1087;
                    } else {
                        goto seh_cleanup1089;
                    }
seh_cleanup1087:
                    goto seh_cleanup1088;
seh_cleanup1088:
                    goto seh_cleanup_done1090;
seh_cleanup1089:
                    frame0.var_m8 = (ld10977_nested811 + 5);
                    goto seh_cleanup1088;
seh_cleanup_done1090:;
                }
            }
            goto seh_cleanup1077;
seh_cleanup1077:
            frame0.var_m50 = 0;
            goto seh_cleanup1078;
seh_cleanup1078:
            ld10977_normal813 = frame0.var_m8;
            if (((unsigned)frame0.var_m50 != 0)) {
                goto seh_cleanup1079;
            } else {
                goto seh_cleanup1082;
            }
seh_cleanup1079:
            goto seh_cleanup1080;
seh_cleanup1080:
            goto seh_cleanup1081;
seh_cleanup1081:
            goto seh_cleanup1075;
seh_cleanup1082:
            frame0.var_m8 = (ld10977_normal813 + 5);
            goto seh_cleanup1080;
seh_cleanup_done1083:;
        }
    }
L_bb_667_normal:
    if (((unsigned)frame0.var_m4C != 0)) {
        goto L_bb_664_finally_after;
    } else {
        goto L_bb_668_normal;
    }
L_bb_668_normal:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_669_normal;
L_bb_669_normal:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m50 = 1;
        ld10946_normal616 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10946_normal616 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_670_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1093:
            goto seh_cleanup1094;
seh_cleanup1094:
            ld10977814 = frame0.var_m8;
            if (((unsigned)frame0.var_m50 != 0)) {
                goto seh_cleanup1095;
            } else {
                goto seh_cleanup1097;
            }
seh_cleanup1095:
            goto seh_cleanup1096;
seh_cleanup1096:
            goto seh_cleanup_done1098;
seh_cleanup1097:
            frame0.var_m8 = (ld10977814 + 5);
            goto seh_cleanup1096;
seh_cleanup_done1098:;
        }
    }
L_bb_670_normal:
    frame0.var_m50 = 0;
    goto L_bb_671_normal_normal;
L_bb_671_normal_normal:
    ld10977_normal_normal617 = frame0.var_m8;
    if (((unsigned)frame0.var_m50 != 0)) {
        goto L_bb_664_finally_after;
    } else {
        goto L_bb_672_normal_normal;
    }
L_bb_672_normal_normal:
    frame0.var_m8 = (ld10977_normal_normal617 + 5);
    goto L_bb_664_finally_after;
L_bb_664_finally_after:
    ld10905618 = frame0.var_m8;
    goto L_bb_665;
L_bb_665:
    if (((unsigned)ld10905618 == 9)) {
        goto L_bb_676;
    } else {
        goto L_bb_666;
    }
L_bb_666:
    *(uint32_t *)((char*)&frame0 + 40) = ld10905618;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call10918619 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_677;
L_bb_676:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call11002620 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_677;
L_bb_677:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7500U);
    call11015621 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7500U));
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U);
    call11028622 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U));
    frame0.var_mF0 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7510U);
    call11041623 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7510U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_678;
L_bb_678:
    __try {
        frame0.var_m8 = 1;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        frame0.var_mF0 = 0;
        frame0.var_mF4 = -1073741675;
        ld11076624 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld11081625 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld11086626 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld11076624, ld11081625, (const uintptr_t *)(uintptr_t)(ld11086626));
        goto L_bb_678_seh_cont;
L_bb_678_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_679;
    } __except ((int32_t)sub_4014C0_seh_filter_4207939((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_681;
    }
L_bb_679:
    ld11111628 = frame0.var_m8;
    EAX_838_0637 = ld11111628;
    goto L_bb_687;
L_bb_681:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_682;
L_bb_682:
    __try {
        ld11126629 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11126629 + 3);
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        frame0.var_mF0 = 0;
        frame0.var_mF4 = -1073741675;
        ld11149630 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld11154631 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld11159632 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld11149630, ld11154631, (const uintptr_t *)(uintptr_t)(ld11159632));
        goto L_bb_682_seh_cont;
L_bb_682_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_683;
    } __except ((int32_t)sub_4014C0_seh_filter_4207988((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_685;
    }
L_bb_683:
    ld11184634 = frame0.var_m8;
    EAX_837_0636 = ld11184634;
    goto L_bb_686;
L_bb_685:
    add11198635 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    EAX_837_0636 = add11198635;
    goto L_bb_686;
L_bb_686:
    EAX_838_0637 = EAX_837_0636;
    goto L_bb_687;
L_bb_687:
    if (((unsigned)EAX_838_0637 == 9)) {
        goto L_bb_689;
    } else {
        goto L_bb_688;
    }
L_bb_688:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_838_0637;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call11218638 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_690;
L_bb_689:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call11231639 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_690;
L_bb_690:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7520U);
    call11244640 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7520U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_691;
L_bb_691:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_692;
L_bb_692:
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_696;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_694;
        }
L_bb_694:
        ld11264641 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11264641 + 1);
        goto L_bb_696;
L_bb_696:
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        frame0.var_mF0 = 0;
        frame0.var_mF4 = -1073741675;
        ld11288642 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld11293643 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld11298644 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld11288642, ld11293643, (const uintptr_t *)(uintptr_t)(ld11298644));
        goto L_bb_696_seh_cont;
L_bb_696_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_697;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_699;
    }
L_bb_697:
    ld11322646 = frame0.var_m8;
    EAX_850_0648 = ld11322646;
    goto L_bb_700;
L_bb_699:
    add11329647 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_850_0648 = add11329647;
    goto L_bb_700;
L_bb_700:
    if (((unsigned)EAX_850_0648 == 3)) {
        goto L_bb_702;
    } else {
        goto L_bb_701;
    }
L_bb_701:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_850_0648;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call11349649 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_703;
L_bb_702:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call11362650 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_703;
L_bb_703:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7530U);
    call11375651 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7530U));
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U);
    call11388652 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U));
    frame0.var_mF0 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7540U);
    call11401653 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7540U));
    frame0.var_mF4 = 0;
    frame0.var_mF8 = 0;
    frame0.var_mFC = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    ld11423654 = 0;
    for (unsigned image_byte887 = 0; image_byte887 < 4; ++image_byte887)
        ((uint8_t*)&ld11423654)[image_byte887] = ((volatile uint8_t*)(unk_400000 + 28860))[image_byte887];
    call11428655 = _controlfp_s(((char*)&frame0 + 244), 0, 0);
    frame0.var_m100 = 0x8001F;
    and11447656 = (*(uint32_t *)((char*)&frame0 + 244)) & -5;
    frame0.var_m104 = and11447656;
    frame0.var_m108 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11466657 = _controlfp_s(((char*)&frame0 + 244), and11447656, 0x8001F);
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_704;
L_bb_704:
    __try {
        memptr11485658 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 36))));
        *(uint64_t*)memptr11485658 = 0x7E444ECD0D33972B;
        call1149513760659 = sub_401010(0xD33972B, 0x7E444ECD);
        goto L_bb_704_seh_cont;
L_bb_704_seh_cont:
        x87_narrow660 = neverd_x87_narrow64((long double)call1149513760659);
        v661 = 0;
        { double bitcast_source888 = x87_narrow660;
            __builtin_memcpy(&v661, &bitcast_source888, 8);
        }
        *(uint64_t*)((char*)&frame0 + 120) = v661;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_705;
L_bb_705:
        __try {
            memptr11517662 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 36))));
            *(uint64_t*)memptr11517662 = 0x3FF0000000000000;
            call1152713761663 = sub_401010(0, 0x3FF00000);
            goto L_bb_705_seh_cont;
L_bb_705_seh_cont:
            x87_narrow11540664 = neverd_x87_narrow64((long double)call1152713761663);
            v665 = 0;
            { double bitcast_source889 = x87_narrow11540664;
                __builtin_memcpy(&v665, &bitcast_source889, 8);
            }
            *(uint64_t*)((char*)&frame0 + 120) = v665;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_seh_try_end_95_1;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_707;
        }
L_bb_707:
        ld11551666 = *((uint32_t volatile*)(&frame0.var_m8));
        add11553667 = ld11551666 + 3;
        frame0.var_m8 = add11553667;
        goto L_bb_708;
L_bb_708:
        ld11559668 = 0;
        for (unsigned image_byte890 = 0; image_byte890 < 4; ++image_byte890)
            ((uint8_t*)&ld11559668)[image_byte890] = ((volatile uint8_t*)(unk_400000 + 28860))[image_byte890];
        EDI_24_0669 = ld11559668;
        ESI_81_0670 = add11553667;
        goto L_bb_709;
L_seh_try_end_95_1:
        __try {
            EDI_24_0669 = ld11423654;
            ESI_81_0670 = 0;
            goto L_bb_709;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_707;
        }
L_bb_709:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_94_2;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_711;
    }
L_bb_711:
    add11568671 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    goto L_bb_712;
L_bb_712:
    ld11574672 = 0;
    for (unsigned image_byte891 = 0; image_byte891 < 4; ++image_byte891)
        ((uint8_t*)&ld11574672)[image_byte891] = ((volatile uint8_t*)(unk_400000 + 28860))[image_byte891];
    EDI_26_0673 = ld11574672;
    ESI_84_0674 = add11568671;
    goto L_bb_713;
L_seh_try_end_94_2:
    __try {
        EDI_26_0673 = EDI_24_0669;
        ESI_84_0674 = ESI_81_0670;
        goto L_bb_713;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_711;
    }
L_bb_713:
    if (((unsigned)ESI_84_0674 == 1)) {
        goto L_bb_715;
    } else {
        goto L_bb_714;
    }
L_bb_714:
    *(uint32_t *)((char*)&frame0 + 40) = ESI_84_0674;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call11589675 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_716;
L_bb_715:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call11602676 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_716;
L_bb_716:
    *(uint32_t *)((char*)&frame0 + 40) = 0x8001F;
    ld11619677 = *(uint32_t *)((char*)&frame0 + 244);
    *(uint32_t *)((char*)&frame0 + 36) = ld11619677;
    frame0.var_mF0 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11637678 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t))(EDI_26_0673))((uint32_t)(uintptr_t)(((char*)&frame0 + 244)), ld11619677, 0x8001F);
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7550U);
    call11650679 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7550U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_717;
L_bb_717:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_718;
L_bb_718:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m8 = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_721_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 3;
                *(uint32_t *)((char*)&frame0 + 40) = 0;
                *(uint32_t *)((char*)&frame0 + 36) = 0;
                frame0.var_mF0 = 0;
                frame0.var_mF4 = -1073741675;
                ld11719824 = *(uint32_t *)((char*)&frame0 + 36);
                ld11724825 = *(uint32_t *)((char*)&frame0 + 40);
                RaiseException(-1073741675, frame0.var_mF0, ld11719824, (const uintptr_t *)(uintptr_t)(ld11724825));
            }
        }
L_bb_721_normal:
        ld11692_normal680 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11692_normal680 + 3);
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        frame0.var_mF0 = 0;
        frame0.var_mF4 = -1073741675;
        ld11714_normal681 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld11719_normal682 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld11724_normal683 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld11714_normal681, ld11719_normal682, (const uintptr_t *)(uintptr_t)(ld11724_normal683));
        goto L_bb_719_finally_after;
L_bb_719_finally_after:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_720;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_723;
    }
L_bb_720:
    ld11685685 = frame0.var_m8;
    EAX_884_0687 = ld11685685;
    goto L_bb_724;
L_bb_723:
    add11750686 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    EAX_884_0687 = add11750686;
    goto L_bb_724;
L_bb_724:
    if (((unsigned)EAX_884_0687 == 10)) {
        goto L_bb_726;
    } else {
        goto L_bb_725;
    }
L_bb_725:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_884_0687;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call11770688 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_727;
L_bb_726:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call11783689 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_727;
L_bb_727:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7560U);
    call11796690 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7560U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_728;
L_bb_728:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_729;
L_bb_729:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m8 = 1;
            *(uint32_t*)((char*)&frame0 + 40) = 0;
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            frame0.var_mF0 = 0;
            frame0.var_mF4 = -1073741675;
            ld11830691 = *((uint32_t volatile*)(&frame0.var_mF0));
            ld11835692 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            ld11840693 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            RaiseException(-1073741675, ld11830691, ld11835692, (const uintptr_t *)(uintptr_t)(ld11840693));
            goto L_bb_729_seh_cont;
L_bb_729_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_733_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 3;
                *(uint32_t *)((char*)&frame0 + 40) = 0;
                *(uint32_t *)((char*)&frame0 + 36) = 0;
                frame0.var_mF0 = 0;
                frame0.var_mF4 = -1073741675;
                ld11909827 = *(uint32_t *)((char*)&frame0 + 36);
                ld11914828 = *(uint32_t *)((char*)&frame0 + 40);
                RaiseException(-1073741675, frame0.var_mF0, ld11909827, (const uintptr_t *)(uintptr_t)(ld11914828));
            }
        }
L_bb_733_normal:
        ld11882_normal695 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11882_normal695 + 3);
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        frame0.var_mF0 = 0;
        frame0.var_mF4 = -1073741675;
        ld11904_normal696 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld11909_normal697 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld11914_normal698 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld11904_normal696, ld11909_normal697, (const uintptr_t *)(uintptr_t)(ld11914_normal698));
        goto L_bb_731;
L_bb_731:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_732;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_735;
    }
L_bb_732:
    ld11875700 = frame0.var_m8;
    EAX_896_0702 = ld11875700;
    goto L_bb_736;
L_bb_735:
    add11940701 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    EAX_896_0702 = add11940701;
    goto L_bb_736;
L_bb_736:
    if (((unsigned)EAX_896_0702 == 10)) {
        goto L_bb_738;
    } else {
        goto L_bb_737;
    }
L_bb_737:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_896_0702;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call11960703 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_739;
L_bb_738:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call11973704 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_739;
L_bb_739:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7570U);
    call11986705 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7570U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_740;
L_bb_740:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_741;
L_bb_741:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m8 = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_742;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 3;
                ld12046830 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12057831 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18))) = (ld12057831 + ld12046830);
                frame0.var_m8 += 13;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_745;
    }
L_bb_742:
    ld12009706 = frame0.var_m18;
    goto L_bb_743_normal;
L_bb_743_normal:
    __try {
        ld12030_normal707 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12030_normal707 + 3);
        ld12042_normal708 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12046_normal709 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12042_normal708))));
        ld12052_normal710 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12057_normal711 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12052_normal710))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld12052_normal710)) = (ld12057_normal711 + ld12046_normal709);
        ld12068_normal712 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12068_normal712 + 0xD);
        goto L_bb_742_finally_after;
L_bb_742_finally_after:
        ld12024713 = *((uint32_t volatile*)(&frame0.var_m8));
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_100_3;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_745;
    }
L_bb_745:
    add12082714 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_746;
L_bb_746:
    ld12093715 = frame0.var_m18;
    ESI_90_0716 = ld12093715;
    EAX_913_0717 = add12082714;
    goto L_bb_747;
L_seh_try_end_100_3:
    __try {
        ESI_90_0716 = ld12009706;
        EAX_913_0717 = ld12024713;
        goto L_bb_747;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_745;
    }
L_bb_747:
    if (((unsigned)EAX_913_0717 == 10)) {
        goto L_bb_749;
    } else {
        goto L_bb_748;
    }
L_bb_748:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_913_0717;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call12108718 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_750;
L_bb_749:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call12121719 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_750;
L_bb_750:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7580U);
    call12134720 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7580U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_751;
L_bb_751:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_752;
L_bb_752:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m8 = 1;
            ld12158721 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12162722 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12158721))));
            ld12166723 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_90_0716))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_90_0716)) = (ld12166723 + ld12162722);
            ld12177724 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld12177724 + 0xD);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_754_normal;
        } __finally {
            if (!neverd_seh_normal) {
                ld12204832 = frame0.var_m18;
                frame0.var_m8 += 3;
                ld12226833 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12231834 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12204832)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12204832))) = (ld12231834 + ld12226833);
                frame0.var_m8 += 13;
            }
        }
L_bb_754_normal:
        ld12210_normal725 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12210_normal725 + 3);
        ld12222_normal726 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12226_normal727 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12222_normal726))));
        ld12231_normal728 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_90_0716))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_90_0716)) = (ld12231_normal728 + ld12226_normal727);
        ld12242_normal729 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12242_normal729 + 0xD);
        goto L_bb_753_finally_after;
L_bb_753_finally_after:
        ld12198730 = *((uint32_t volatile*)(&frame0.var_m8));
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_102_3;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_756;
    }
L_bb_756:
    add12256731 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_757;
L_bb_757:
    ld12267732 = frame0.var_m18;
    ESI_93_0733 = ld12267732;
    EAX_933_0734 = add12256731;
    goto L_bb_758;
L_seh_try_end_102_3:
    __try {
        ESI_93_0733 = ESI_90_0716;
        EAX_933_0734 = ld12198730;
        goto L_bb_758;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_756;
    }
L_bb_758:
    if (((unsigned)EAX_933_0734 == 10)) {
        goto L_bb_760;
    } else {
        goto L_bb_759;
    }
L_bb_759:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_933_0734;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call12282735 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_761;
L_bb_760:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call12295736 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_761;
L_bb_761:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7590U);
    call12308737 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7590U));
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_762;
L_bb_762:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_763;
L_bb_763:
        neverd_seh_normal = 0;
        __try {
            ld12324738 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12328739 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12324738))));
            ld12332740 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_93_0733))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_93_0733)) = (ld12332740 + ld12328739);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_766_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1111:
                goto seh_cleanup1112;
seh_cleanup1112:
                ld12361836 = frame0.var_m18;
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal850 = 0;
                __try {
                    frame0.var_m8 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal850 = 1;
                } __finally {
                    if (!seh_inner_normal850) {
seh_cleanup1120:
                        goto seh_cleanup1121;
seh_cleanup1121:
                        ld12420_nested835 = frame0.var_m8;
                        if (((unsigned)ld12420_nested835 == 0)) {
                            goto seh_cleanup1122;
                        } else {
                            goto seh_cleanup1124;
                        }
seh_cleanup1122:
                        goto seh_cleanup1123;
seh_cleanup1123:
                        goto seh_cleanup_done1125;
seh_cleanup1124:
                        frame0.var_m8 = (ld12420_nested835 + 1);
                        goto seh_cleanup1123;
seh_cleanup_done1125:;
                    }
                }
                goto seh_cleanup1113;
seh_cleanup1113:
                goto seh_cleanup1114;
seh_cleanup1114:
                ld12420_normal839 = frame0.var_m8;
                if (((unsigned)ld12420_normal839 == 0)) {
                    goto seh_cleanup1115;
                } else {
                    goto seh_cleanup1118;
                }
seh_cleanup1115:
                goto seh_cleanup1116;
seh_cleanup1116:
                goto seh_cleanup1117;
seh_cleanup1117:
                frame0.var_m8 += 1;
                ld12396837 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12401838 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12361836)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12361836))) = (ld12401838 + ld12396837);
                goto seh_cleanup_done1119;
seh_cleanup1118:
                frame0.var_m8 = (ld12420_normal839 + 1);
                goto seh_cleanup1116;
seh_cleanup_done1119:;
            }
        }
L_bb_766_normal:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_767_normal;
L_bb_767_normal:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m8 = 0;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_769_normal_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1128:
                goto seh_cleanup1129;
seh_cleanup1129:
                ld12420840 = frame0.var_m8;
                if (((unsigned)ld12420840 == 0)) {
                    goto seh_cleanup1130;
                } else {
                    goto seh_cleanup1132;
                }
seh_cleanup1130:
                goto seh_cleanup1131;
seh_cleanup1131:
                goto seh_cleanup_done1133;
seh_cleanup1132:
                frame0.var_m8 = (ld12420840 + 1);
                goto seh_cleanup1131;
seh_cleanup_done1133:;
            }
        }
L_bb_768_finally_after_normal:
        ld12380_normal741 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12380_normal741 + 1);
        ld12392_normal742 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12396_normal743 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12392_normal742))));
        ld12401_normal744 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_93_0733))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_93_0733)) = (ld12401_normal744 + ld12396_normal743);
        goto L_bb_764_finally_after;
L_bb_769_normal_normal:
        ld12414_normal_normal745 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12420_normal_normal746 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12420_normal_normal746 == 0)) {
            goto L_bb_768_finally_after_normal;
        } else {
            goto L_bb_770_normal_normal;
        }
L_bb_770_normal_normal:
        frame0.var_m8 = (ld12420_normal_normal746 + 1);
        goto L_bb_768_finally_after_normal;
L_bb_764_finally_after:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_765;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_773;
    }
L_bb_765:
    ld12354747 = frame0.var_m8;
    EAX_954_0749 = ld12354747;
    goto L_bb_774;
L_bb_773:
    add12441748 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_954_0749 = add12441748;
    goto L_bb_774;
L_bb_774:
    if (((unsigned)EAX_954_0749 == 2)) {
        goto L_bb_776;
    } else {
        goto L_bb_775;
    }
L_bb_775:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_954_0749;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call12461750 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_777;
L_bb_776:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call12474751 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_777;
L_bb_777:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A0U);
    call12487752 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A0U));
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_778;
L_bb_778:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_779;
L_bb_779:
        neverd_seh_normal = 0;
        __try {
            *(uint32_t*)((char*)&frame0 + 40) = 0;
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            frame0.var_mF0 = 0;
            frame0.var_mF4 = -1073741675;
            ld12514753 = *((uint32_t volatile*)(&frame0.var_mF0));
            ld12519754 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            ld12524755 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            RaiseException(-1073741675, ld12514753, ld12519754, (const uintptr_t *)(uintptr_t)(ld12524755));
            goto L_bb_779_seh_cont;
L_bb_779_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_783_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1134:
                goto seh_cleanup1135;
seh_cleanup1135:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal851 = 0;
                __try {
                    frame0.var_m8 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal851 = 1;
                } __finally {
                    if (!seh_inner_normal851) {
seh_cleanup1144:
                        goto seh_cleanup1145;
seh_cleanup1145:
                        ld12635_nested841 = frame0.var_m8;
                        if (((unsigned)ld12635_nested841 == 0)) {
                            goto seh_cleanup1146;
                        } else {
                            goto seh_cleanup1148;
                        }
seh_cleanup1146:
                        goto seh_cleanup1147;
seh_cleanup1147:
                        goto seh_cleanup_done1149;
seh_cleanup1148:
                        frame0.var_m8 = (ld12635_nested841 + 1);
                        goto seh_cleanup1147;
seh_cleanup_done1149:;
                    }
                }
                goto seh_cleanup1136;
seh_cleanup1136:
                goto seh_cleanup1137;
seh_cleanup1137:
                ld12635_normal845 = frame0.var_m8;
                if (((unsigned)ld12635_normal845 == 0)) {
                    goto seh_cleanup1138;
                } else {
                    goto seh_cleanup1142;
                }
seh_cleanup1138:
                goto seh_cleanup1139;
seh_cleanup1139:
                goto seh_cleanup1140;
seh_cleanup1140:
                frame0.var_m8 += 1;
                *(uint32_t *)((char*)&frame0 + 40) = 0;
                *(uint32_t *)((char*)&frame0 + 36) = 0;
                frame0.var_mF0 = 0;
                frame0.var_mF4 = -1073741675;
                ld12605842 = *(uint32_t *)((char*)&frame0 + 36);
                ld12610843 = *(uint32_t *)((char*)&frame0 + 40);
                RaiseException(-1073741675, frame0.var_mF0, ld12605842, (const uintptr_t *)(uintptr_t)(ld12610843));
                goto seh_cleanup1141;
seh_cleanup1141:
                goto seh_cleanup_done1143;
seh_cleanup1142:
                frame0.var_m8 = (ld12635_normal845 + 1);
                goto seh_cleanup1139;
seh_cleanup_done1143:;
            }
        }
L_bb_783_normal:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_784_normal;
L_bb_784_normal:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m8 = 0;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_786_normal_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1152:
                goto seh_cleanup1153;
seh_cleanup1153:
                ld12635846 = frame0.var_m8;
                if (((unsigned)ld12635846 == 0)) {
                    goto seh_cleanup1154;
                } else {
                    goto seh_cleanup1156;
                }
seh_cleanup1154:
                goto seh_cleanup1155;
seh_cleanup1155:
                goto seh_cleanup_done1157;
seh_cleanup1156:
                frame0.var_m8 = (ld12635846 + 1);
                goto seh_cleanup1155;
seh_cleanup_done1157:;
            }
        }
L_bb_785_finally_after_normal:
        ld12578_normal757 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12578_normal757 + 1);
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        frame0.var_mF0 = 0;
        frame0.var_mF4 = -1073741675;
        ld12600_normal758 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld12605_normal759 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld12610_normal760 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld12600_normal758, ld12605_normal759, (const uintptr_t *)(uintptr_t)(ld12610_normal760));
        goto L_bb_781;
L_bb_786_normal_normal:
        ld12635_normal_normal762 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12635_normal_normal762 == 0)) {
            goto L_bb_785_finally_after_normal;
        } else {
            goto L_bb_787_normal_normal;
        }
L_bb_787_normal_normal:
        frame0.var_m8 = (ld12635_normal_normal762 + 1);
        goto L_bb_785_finally_after_normal;
L_bb_781:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_782;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_790;
    }
L_bb_782:
    ld12558763 = frame0.var_m8;
    EAX_973_0765 = ld12558763;
    goto L_bb_791;
L_bb_790:
    add12656764 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_973_0765 = add12656764;
    goto L_bb_791;
L_bb_791:
    if (((unsigned)EAX_973_0765 == 2)) {
        goto L_bb_793;
    } else {
        goto L_bb_792;
    }
L_bb_792:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_973_0765;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call12676766 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_794;
L_bb_793:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call12689767 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_794;
L_bb_794:
    call12700768 = sub_404680();
    call12710769 = sub_404B10();
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B0U);
    call12722770 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B0U));
    goto L_bb_795;
L_bb_795:
    return 0;
L_bb_796:
    ld12762771 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = (ld12762771 + 1);
    *(uint32_t *)((char*)&frame0 + 40) = 1;
    add12773772 = EBP_57_0203 + -100;
    *(uint32_t *)((char*)&frame0 + 36) = add12773772;
    _longjmpex((int32_t *)(uintptr_t)(add12773772), 1);
    __builtin_unreachable();
L_bb_797:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_798;
L_bb_798:
    neverd_seh_normal = 0;
    __try {
        ld12788773 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))) = (ld12788773 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_800_normal;
    } __finally {
        if (!neverd_seh_normal) {
            ld12811791 = frame0.var_m8;
            frame0.var_m8 = (ld12811791 + 1);
            *(uint32_t *)((char*)&frame0 + 40) = 1;
            *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
            __builtin_unreachable();
        }
    }
L_bb_800_normal:
    ld12811_normal774 = frame0.var_m8;
    goto L_bb_801_normal;
L_bb_801_normal:
    frame0.var_m8 = (ld12811_normal774 + 1);
    *(uint32_t *)((char*)&frame0 + 40) = 1;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
    __builtin_unreachable();
L_bb_803:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_804;
L_bb_804:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_805;
L_bb_805:
        neverd_seh_normal = 0;
        __try {
            ld12853775 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))) = (ld12853775 + 1);
            *(uint32_t*)((char*)&frame0 + 40) = 0;
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            frame0.var_mF0 = 0;
            frame0.var_mF4 = -1073741675;
            ld12875776 = *((uint32_t volatile*)(&frame0.var_mF0));
            ld12880777 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            ld12885778 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            RaiseException(-1073741675, ld12875776, ld12880777, (const uintptr_t *)(uintptr_t)(ld12885778));
            goto L_bb_805_seh_cont;
L_bb_805_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_807_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 1;
                *(uint32_t *)((char*)&frame0 + 40) = 1;
                *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
                _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
                __builtin_unreachable();
            }
        }
L_bb_807_normal:
        ld12921_normal780 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12921_normal780 + 1);
        *(uint32_t*)((char*)&frame0 + 40) = 1;
        *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
        _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
        __builtin_unreachable();
L_bb_807_normal_seh_cont:
        __builtin_unreachable();
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_218;
    }
L_bb_810:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_811;
L_bb_811:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_812;
L_bb_812:
        neverd_seh_normal = 0;
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_813;
L_bb_813:
            __try {
                ld12972781 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld12972781 + 1);
                *(uint32_t*)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(&frame0.var_m8);
                *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
                sub_4011B0((uint32_t)(uintptr_t)(((char*)&frame0 + 56)), (uint32_t)(uintptr_t)(&frame0.var_m8));
                neverd_seh_normal = 1;
                goto L_bb_814_seh_level_38;
            } __finally {
                if (!neverd_seh_normal) {
                    frame0.var_m8 += 1;
                }
            }
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 1;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_246;
    }
L_bb_814:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_seh_try_begin_39_1;
L_bb_814_seh_level_38:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                neverd_seh_normal = 1;
                goto L_seh_try_begin_39_0;
            } __finally {
                if (!neverd_seh_normal) {
                    frame0.var_m8 += 1;
                }
            }
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 1;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_246;
    }
L_seh_try_begin_39_0:
    EBP_201_0783 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_912_0784 = (uint32_t)(uintptr_t)(((char*)&frame0 + 36));
    goto L_bb_815;
L_seh_try_begin_39_1:
    EBP_201_0783 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_912_0784 = (uint32_t)(uintptr_t)(((char*)&frame0 + 44));
    goto L_bb_815;
L_bb_815:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_816;
L_bb_816:
        neverd_seh_normal = 0;
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_817;
L_bb_817:
            __try {
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                goto L_bb_818;
L_bb_818:
                __try {
                    ld13014785 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_201_0783 + 0x6C)))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_201_0783 + 0x6C))) = (ld13014785 + 1);
                    add13022786 = EBP_201_0783 + 0x6C;
                    sub13024787 = ESP_912_0784 - 4;
                    *(uint32_t*)(void*)sub13024787 = add13022786;
                    add13028788 = EBP_201_0783 + -100;
                    *(uint32_t*)(void*)(sub13024787 - 4) = add13028788;
                    call1304113770789 = sub_4011B0(add13028788, add13022786);
                    goto L_bb_818_seh_cont;
L_bb_818_seh_cont:
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    neverd_seh_normal = 1;
                    goto L_bb_821_normal;
                } __finally {
                    if (!neverd_seh_normal) {
                        frame0.var_m8 += 1;
                    }
                }
            } __finally {
                if (!neverd_seh_normal) {
                    ld13067848 = frame0.var_m8;
                    frame0.var_m8 = (ld13067848 + 1);
                    *(uint32_t *)((char*)&frame0 + 40) = 1;
                    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_821_normal:
            neverd_seh_normal = 0;
            frame0.var_m8 = (call1304113770789 + 1);
            *(uint32_t*)((char*)&frame0 + 40) = 1;
            *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
            __builtin_unreachable();
L_bb_821_normal_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 1;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_256;
    }
}

uint32_t sub_403CA0(uint32_t arg0) { if(!arg0)ExitProcess(49);
 int r=printf("%s",(const char*)arg0);fflush(0);return r;}

uint32_t sub_403CC0() {
    uint32_t call0;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m4;
        uint8_t gap10[80];
    } frame0;

    frame0.var_m4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75D8U);
    call0 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75D8U));
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403CE0, 0x403D89) */
void sub_403CE0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1010;
    uint32_t ld115_normal1;
    uint32_t ld122_normal2;
    uint32_t ld127_normal3;
    uint32_t ld135_normal4;
    uint32_t ld1617;
    uint32_t ld1708;
    uint32_t ld1229;
    uint32_t ld12710;
    uint32_t ld13511;
    uint32_t arg0_filter12;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    arg0_filter12 = arg0;
L_seh_try_begin_0_0:
    __try {
L_seh_try_begin_1_0:
        __try {
            frame0.var_m20 = 1;
            ld1010 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1010 + 1);
            frame0.var_m20 = 0;
L_seh_try_end_1_1:
        } __finally {
            if (AbnormalTermination()) {
                if (!(frame0.var_m20)) {
                    goto L_bb_9;
                }
                ld1229 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if ((unsigned)ld1229 != 1) {
                    ld13511 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld13511 + 1);
                    goto L_bb_9;
                }
                ld12710 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld12710 + 1);
                goto seh_finally_end14; /* __finally */
L_bb_9:
                /* __finally */
seh_finally_end14:;
            }
        }
        ld115_normal1 = *((uint32_t volatile*)(&frame0.var_m20));
        if (!(ld115_normal1)) {
            goto L_seh_try_end_0_1;
        }
        ld122_normal2 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if ((unsigned)ld122_normal2 == 1) {
            ld127_normal3 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld127_normal3 + 1);
            goto L_seh_try_end_0_1;
        }
        ld135_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld135_normal4 + 1);
        goto L_seh_try_end_0_1;
L_seh_try_end_0_1:
    } __except ((int32_t)sub_403CE0_seh_filter_4209998((void *)GetExceptionInformation(), &arg0_filter12, &frame0)) {
L_bb_13:
        ld1617 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
        if ((unsigned)ld1617 != 2) {
            ld1708 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld1708 + 1);
        }
        goto L_bb_17;
    }
L_bb_17:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403D90, 0x403E33) */
void sub_403D90(uint32_t arg0, uint32_t arg1) {
    uint32_t ld964;
    uint32_t ld112_normal5;
    uint32_t ld119_normal6;
    uint32_t ld127_normal8;
    uint32_t ld1519;
    uint32_t ld11910;
    uint32_t ld12712;
    uint32_t arg0_filter13;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter13 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_15;
        #endif
        __try {
            frame0.var_m20 = 1;
            ld964 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld964 + 1);
            goto L_bb_4;
L_bb_4:
            frame0.var_m20 = 0;
            neverd_seh_normal = 1;
            goto L_bb_5_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup14:
                goto seh_cleanup15;
seh_cleanup15:
                if (((unsigned)frame0.var_m20 == 0)) {
                    goto seh_cleanup16;
                } else {
                    goto seh_cleanup18;
                }
seh_cleanup16:
                goto seh_cleanup17;
seh_cleanup17:
                goto seh_cleanup_done23;
seh_cleanup18:
                ld11910 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld11910 != 2)) {
                    goto seh_cleanup19;
                } else {
                    goto seh_cleanup20;
                }
seh_cleanup19:
                ld12712 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld12712 + 1);
                goto seh_cleanup17;
seh_cleanup20:
                sub_403CC0();
                goto seh_cleanup21;
seh_cleanup21:
                goto seh_cleanup22;
seh_cleanup22:
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_15;
                #endif
seh_cleanup_done23:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_5_normal:
        ld112_normal5 = *((uint32_t volatile*)(&frame0.var_m20));
        if (((unsigned)ld112_normal5 == 0)) {
            goto L_bb_15;
        } else {
            goto L_bb_6_normal;
        }
L_bb_6_normal:
        ld119_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld119_normal6 != 2)) {
            goto L_bb_8_normal;
        } else {
            goto L_bb_7_normal;
        }
L_bb_7_normal:
        sub_403CC0();
        goto L_bb_15;
L_bb_8_normal:
        ld127_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld127_normal8 + 1);
        goto L_bb_15;
    } __except ((int32_t)sub_403D90_seh_filter_4210178((void *)GetExceptionInformation(), &arg0_filter13, &frame0)) {
        goto L_bb_11;
    }
L_bb_11:
    ld1519 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld1519 + 1);
    goto L_bb_15;
L_bb_15:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403E40, 0x403F3D) */
void sub_403E40(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1402;
    uint32_t ld161_normal3;
    uint32_t ld168_normal4;
    uint32_t ld173_normal5;
    uint32_t ld211_normal6;
    uint32_t ld221_normal7;
    uint32_t ld230_normal8;
    uint32_t ld236_normal9;
    uint32_t ld244_normal10;
    uint32_t ld221_local_unwind11;
    uint32_t ld230_local_unwind12;
    uint32_t ld236_local_unwind13;
    uint32_t ld244_local_unwind14;
    uint32_t ld27015;
    uint32_t ld23016;
    uint32_t ld23617;
    uint32_t ld24418;
    uint32_t ld16819;
    uint32_t ld17320;
    uint32_t ld21121;
    uint32_t arg0_filter22;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter22 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            #if defined(__clang__) && defined(_MSC_VER)
            {
                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                int __neverd_seh_state[16];
                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_15_local_unwind;
            #endif
            __try {
                frame0.var_m24 = 1;
                goto L_bb_4;
L_bb_4:
                frame0.var_m20 = 1;
                ld1402 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1402 + 1);
                goto L_bb_5;
L_bb_5:
                frame0.var_m20 = 0;
                neverd_seh_normal = 1;
                goto L_bb_7_normal;
            } __finally {
                if (!neverd_seh_normal) {
seh_cleanup23:
                    goto seh_cleanup24;
seh_cleanup24:
                    if (((unsigned)frame0.var_m20 == 0)) {
                        goto seh_cleanup25;
                    } else {
                        goto seh_cleanup26;
                    }
seh_cleanup25:
                    goto seh_cleanup_done29;
seh_cleanup26:
                    ld16819 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld16819 != 3)) {
                        goto seh_cleanup27;
                    } else {
                        goto seh_cleanup28;
                    }
seh_cleanup27:
                    ld21121 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld21121 + 1);
                    goto seh_cleanup25;
seh_cleanup28:
                    ld17320 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld17320 + 3);
                    neverd_seh_normal = 1;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_bb_15_local_unwind;
                    #endif
seh_cleanup_done29:;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
L_bb_7_normal:
            neverd_seh_normal = 0;
            ld161_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld161_normal3 == 0)) {
                goto L_bb_6;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld168_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld168_normal4 != 3)) {
                goto L_bb_13_normal;
            } else {
                goto L_bb_9_normal;
            }
L_bb_9_normal:
            ld173_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld173_normal5 + 3);
            neverd_seh_normal = 1;
            goto L_bb_15_local_unwind;
L_bb_13_normal:
            ld211_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld211_normal6 + 1);
            goto L_bb_6;
L_bb_6:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_15_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup31:
                goto seh_cleanup32;
seh_cleanup32:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup33;
                } else {
                    goto seh_cleanup34;
                }
seh_cleanup33:
                goto seh_cleanup_done37;
seh_cleanup34:
                ld23016 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld23016 != 6)) {
                    goto seh_cleanup35;
                } else {
                    goto seh_cleanup36;
                }
seh_cleanup35:
                ld24418 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld24418 + 1);
                goto seh_cleanup33;
seh_cleanup36:
                ld23617 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld23617 + 3);
                goto seh_cleanup_done37;
seh_cleanup_done37:;
            }
        }
L_bb_15_normal:
        ld221_normal7 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld221_normal7 == 0)) {
            goto L_bb_26;
        } else {
            goto L_bb_16_normal;
        }
L_bb_16_normal:
        ld230_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld230_normal8 != 6)) {
            goto L_bb_18_normal;
        } else {
            goto L_bb_17_normal;
        }
L_bb_17_normal:
        ld236_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld236_normal9 + 3);
        goto L_bb_26;
L_bb_18_normal:
        ld244_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld244_normal10 + 1);
        goto L_bb_26;
L_bb_15_local_unwind:
        ld221_local_unwind11 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld221_local_unwind11 == 0)) {
            goto L_bb_12;
        } else {
            goto L_bb_16_local_unwind;
        }
L_bb_16_local_unwind:
        ld230_local_unwind12 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld230_local_unwind12 != 6)) {
            goto L_bb_18_local_unwind;
        } else {
            goto L_bb_17_local_unwind;
        }
L_bb_17_local_unwind:
        ld236_local_unwind13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld236_local_unwind13 + 3);
        goto L_bb_12;
L_bb_18_local_unwind:
        ld244_local_unwind14 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld244_local_unwind14 + 1);
        goto L_bb_12;
    } __except ((int32_t)sub_403E40_seh_filter_4210441((void *)GetExceptionInformation(), &arg0_filter22, &frame0)) {
        goto L_bb_23;
    }
L_bb_12:
    return;
L_bb_23:
    ld27015 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld27015 + 1);
    goto L_bb_26;
L_bb_26:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403F40, 0x40403F) */
void sub_403F40(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1442;
    uint32_t ld165_normal3;
    uint32_t ld172_normal4;
    uint32_t ld177_normal5;
    uint32_t ld215_normal6;
    uint32_t ld226_normal7;
    uint32_t ld235_normal8;
    uint32_t ld241_normal9;
    uint32_t ld252_normal11;
    uint32_t ld226_local_unwind12;
    uint32_t ld235_local_unwind13;
    uint32_t ld241_local_unwind14;
    uint32_t ld252_local_unwind16;
    uint32_t ld27617;
    uint32_t ld23518;
    uint32_t ld24119;
    uint32_t ld25221;
    uint32_t ld17222;
    uint32_t ld17723;
    uint32_t ld21524;
    uint32_t arg0_filter25;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter25 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            #if defined(__clang__) && defined(_MSC_VER)
            {
                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                int __neverd_seh_state[16];
                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_15_local_unwind;
            #endif
            __try {
                frame0.var_m24 = 1;
                goto L_bb_4;
L_bb_4:
                frame0.var_m20 = 1;
                ld1442 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1442 + 1);
                goto L_bb_5;
L_bb_5:
                frame0.var_m20 = 0;
                neverd_seh_normal = 1;
                goto L_bb_7_normal;
            } __finally {
                if (!neverd_seh_normal) {
seh_cleanup26:
                    goto seh_cleanup27;
seh_cleanup27:
                    if (((unsigned)frame0.var_m20 == 0)) {
                        goto seh_cleanup28;
                    } else {
                        goto seh_cleanup29;
                    }
seh_cleanup28:
                    goto seh_cleanup_done32;
seh_cleanup29:
                    ld17222 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld17222 != 4)) {
                        goto seh_cleanup30;
                    } else {
                        goto seh_cleanup31;
                    }
seh_cleanup30:
                    ld21524 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld21524 + 1);
                    goto seh_cleanup28;
seh_cleanup31:
                    ld17723 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld17723 + 4);
                    neverd_seh_normal = 1;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_bb_15_local_unwind;
                    #endif
seh_cleanup_done32:;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
L_bb_7_normal:
            neverd_seh_normal = 0;
            ld165_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld165_normal3 == 0)) {
                goto L_bb_6;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld172_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld172_normal4 != 4)) {
                goto L_bb_13_normal;
            } else {
                goto L_bb_9_normal;
            }
L_bb_9_normal:
            ld177_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld177_normal5 + 4);
            neverd_seh_normal = 1;
            goto L_bb_15_local_unwind;
L_bb_13_normal:
            ld215_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld215_normal6 + 1);
            goto L_bb_6;
L_bb_6:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_15_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup34:
                goto seh_cleanup35;
seh_cleanup35:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup36;
                } else {
                    goto seh_cleanup37;
                }
seh_cleanup36:
                goto seh_cleanup_done41;
seh_cleanup37:
                ld23518 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld23518 != 8)) {
                    goto seh_cleanup38;
                } else {
                    goto seh_cleanup39;
                }
seh_cleanup38:
                ld25221 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld25221 + 1);
                goto seh_cleanup36;
seh_cleanup39:
                ld24119 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld24119 + 4);
                sub_403CC0();
                goto seh_cleanup40;
seh_cleanup40:
                goto seh_cleanup_done41;
seh_cleanup_done41:;
            }
        }
L_bb_15_normal:
        ld226_normal7 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld226_normal7 == 0)) {
            goto L_bb_24;
        } else {
            goto L_bb_16_normal;
        }
L_bb_16_normal:
        ld235_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld235_normal8 != 8)) {
            goto L_bb_18_normal;
        } else {
            goto L_bb_17_normal;
        }
L_bb_17_normal:
        ld241_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld241_normal9 + 4);
        sub_403CC0();
        goto L_bb_24;
L_bb_18_normal:
        ld252_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld252_normal11 + 1);
        goto L_bb_24;
L_bb_15_local_unwind:
        ld226_local_unwind12 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld226_local_unwind12 == 0)) {
            goto L_bb_12;
        } else {
            goto L_bb_16_local_unwind;
        }
L_bb_16_local_unwind:
        ld235_local_unwind13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld235_local_unwind13 != 8)) {
            goto L_bb_18_local_unwind;
        } else {
            goto L_bb_17_local_unwind;
        }
L_bb_17_local_unwind:
        ld241_local_unwind14 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld241_local_unwind14 + 4);
        sub_403CC0();
        goto L_bb_12;
L_bb_18_local_unwind:
        ld252_local_unwind16 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld252_local_unwind16 + 1);
        goto L_bb_12;
    } __except ((int32_t)sub_403F40_seh_filter_4210702((void *)GetExceptionInformation(), &arg0_filter25, &frame0)) {
        goto L_bb_21;
    }
L_bb_12:
    return;
L_bb_21:
    ld27617 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld27617 + 1);
    goto L_bb_24;
L_bb_24:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404040, 0x40411E) */
void sub_404040(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1222;
    uint32_t ld143_normal3;
    uint32_t ld150_normal4;
    uint32_t ld155_normal5;
    uint32_t ld163_normal6;
    uint32_t ld173_normal7;
    uint32_t ld182_normal8;
    uint32_t ld188_normal9;
    uint32_t ld196_normal10;
    uint32_t ld22211;
    uint32_t ld18212;
    uint32_t ld18813;
    uint32_t ld19614;
    uint32_t ld15015;
    uint32_t ld15516;
    uint32_t ld16317;
    uint32_t arg0_filter18;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter18 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_25;
        #endif
        __try {
            __try {
                frame0.var_m24 = 1;
                goto L_bb_4;
L_bb_4:
                frame0.var_m20 = 1;
                ld1222 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1222 + 1);
                goto L_bb_5;
L_bb_5:
                frame0.var_m20 = 0;
                neverd_seh_normal = 1;
                goto L_bb_7_normal;
            } __finally {
                if (!neverd_seh_normal) {
seh_cleanup19:
                    goto seh_cleanup20;
seh_cleanup20:
                    if (((unsigned)frame0.var_m20 == 0)) {
                        goto seh_cleanup21;
                    } else {
                        goto seh_cleanup22;
                    }
seh_cleanup21:
                    goto seh_cleanup_done25;
seh_cleanup22:
                    ld15015 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld15015 != 5)) {
                        goto seh_cleanup23;
                    } else {
                        goto seh_cleanup24;
                    }
seh_cleanup23:
                    ld16317 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld16317 + 1);
                    goto seh_cleanup21;
seh_cleanup24:
                    ld15516 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld15516 + 5);
                    goto seh_cleanup_done25;
seh_cleanup_done25:;
                }
            }
L_bb_7_normal:
            neverd_seh_normal = 0;
            ld143_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld143_normal3 == 0)) {
                goto L_bb_6;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld150_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld150_normal4 != 5)) {
                goto L_bb_10_normal;
            } else {
                goto L_bb_9_normal;
            }
L_bb_9_normal:
            ld155_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld155_normal5 + 5);
            goto L_bb_6;
L_bb_10_normal:
            ld163_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld163_normal6 + 1);
            goto L_bb_6;
L_bb_6:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_12_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup27:
                goto seh_cleanup28;
seh_cleanup28:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup29;
                } else {
                    goto seh_cleanup30;
                }
seh_cleanup29:
                goto seh_cleanup_done33;
seh_cleanup30:
                ld18212 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld18212 != 10)) {
                    goto seh_cleanup31;
                } else {
                    goto seh_cleanup32;
                }
seh_cleanup31:
                ld19614 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld19614 + 1);
                goto seh_cleanup29;
seh_cleanup32:
                ld18813 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld18813 + 5);
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_25;
                #endif
seh_cleanup_done33:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_12_normal:
        ld173_normal7 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld173_normal7 == 0)) {
            goto L_bb_25;
        } else {
            goto L_bb_13_normal;
        }
L_bb_13_normal:
        ld182_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld182_normal8 != 10)) {
            goto L_bb_15_normal;
        } else {
            goto L_bb_14_normal;
        }
L_bb_14_normal:
        ld188_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld188_normal9 + 5);
        goto L_bb_25;
L_bb_15_normal:
        ld196_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld196_normal10 + 1);
        goto L_bb_25;
    } __except ((int32_t)sub_404040_seh_filter_4210921((void *)GetExceptionInformation(), &arg0_filter18, &frame0)) {
        goto L_bb_21;
    }
L_bb_21:
    ld22211 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld22211 + 1);
    goto L_bb_25;
L_bb_25:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404120, 0x4041FF) */
void sub_404120(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1252;
    uint32_t ld146_normal3;
    uint32_t ld153_normal4;
    uint32_t ld158_normal5;
    uint32_t ld166_normal6;
    uint32_t ld177_normal7;
    uint32_t ld186_normal8;
    uint32_t ld192_normal9;
    uint32_t ld203_normal11;
    uint32_t ld22712;
    uint32_t ld18613;
    uint32_t ld19214;
    uint32_t ld20316;
    uint32_t ld15317;
    uint32_t ld15818;
    uint32_t ld16619;
    uint32_t arg0_filter20;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter20 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_22;
        #endif
        __try {
            __try {
                frame0.var_m24 = 1;
                goto L_bb_4;
L_bb_4:
                frame0.var_m20 = 1;
                ld1252 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1252 + 1);
                goto L_bb_5;
L_bb_5:
                frame0.var_m20 = 0;
                neverd_seh_normal = 1;
                goto L_bb_7_normal;
            } __finally {
                if (!neverd_seh_normal) {
seh_cleanup21:
                    goto seh_cleanup22;
seh_cleanup22:
                    if (((unsigned)frame0.var_m20 == 0)) {
                        goto seh_cleanup23;
                    } else {
                        goto seh_cleanup24;
                    }
seh_cleanup23:
                    goto seh_cleanup_done27;
seh_cleanup24:
                    ld15317 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld15317 != 6)) {
                        goto seh_cleanup25;
                    } else {
                        goto seh_cleanup26;
                    }
seh_cleanup25:
                    ld16619 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld16619 + 1);
                    goto seh_cleanup23;
seh_cleanup26:
                    ld15818 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld15818 + 6);
                    goto seh_cleanup_done27;
seh_cleanup_done27:;
                }
            }
L_bb_7_normal:
            neverd_seh_normal = 0;
            ld146_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld146_normal3 == 0)) {
                goto L_bb_6;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld153_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld153_normal4 != 6)) {
                goto L_bb_10_normal;
            } else {
                goto L_bb_9_normal;
            }
L_bb_9_normal:
            ld158_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld158_normal5 + 6);
            goto L_bb_6;
L_bb_10_normal:
            ld166_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld166_normal6 + 1);
            goto L_bb_6;
L_bb_6:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_12_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup29:
                goto seh_cleanup30;
seh_cleanup30:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup31;
                } else {
                    goto seh_cleanup32;
                }
seh_cleanup31:
                goto seh_cleanup_done37;
seh_cleanup32:
                ld18613 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld18613 != 0xC)) {
                    goto seh_cleanup33;
                } else {
                    goto seh_cleanup34;
                }
seh_cleanup33:
                ld20316 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld20316 + 1);
                goto seh_cleanup31;
seh_cleanup34:
                ld19214 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld19214 + 6);
                sub_403CC0();
                goto seh_cleanup35;
seh_cleanup35:
                goto seh_cleanup36;
seh_cleanup36:
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_22;
                #endif
seh_cleanup_done37:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_12_normal:
        ld177_normal7 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld177_normal7 == 0)) {
            goto L_bb_22;
        } else {
            goto L_bb_13_normal;
        }
L_bb_13_normal:
        ld186_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld186_normal8 != 0xC)) {
            goto L_bb_15_normal;
        } else {
            goto L_bb_14_normal;
        }
L_bb_14_normal:
        ld192_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld192_normal9 + 6);
        sub_403CC0();
        goto L_bb_22;
L_bb_15_normal:
        ld203_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld203_normal11 + 1);
        goto L_bb_22;
    } __except ((int32_t)sub_404120_seh_filter_4211150((void *)GetExceptionInformation(), &arg0_filter20, &frame0)) {
        goto L_bb_18;
    }
L_bb_18:
    ld22712 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld22712 + 1);
    goto L_bb_22;
L_bb_22:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404200, 0x404314) */
void sub_404200(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1462;
    uint32_t ld160_normal3;
    uint32_t ld167_normal4;
    uint32_t ld172_normal5;
    uint32_t ld180_normal6;
    uint32_t ld188_normal7;
    uint32_t ld2128;
    uint32_t ld231_normal9;
    uint32_t ld240_normal10;
    uint32_t ld246_normal11;
    uint32_t ld254_normal12;
    uint32_t ld28013;
    uint32_t ld24014;
    uint32_t ld24615;
    uint32_t ld25416;
    uint32_t ld16717;
    uint32_t ld17218;
    uint32_t ld18019;
    uint32_t ld18820;
    uint32_t arg0_filter31921;
    uint32_t arg0_filter22;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter31921 = arg0;
    arg0_filter22 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_30;
        #endif
        __try {
            __try {
                frame0.var_m24 = 1;
                goto L_bb_5;
L_bb_5:
                __try {
                    frame0.var_m20 = 1;
                    ld1462 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1462 + 1);
                    goto L_bb_6;
L_bb_6:
                    frame0.var_m20 = 0;
                    neverd_seh_normal = 1;
                    goto L_bb_7_normal;
                } __finally {
                    if (!neverd_seh_normal) {
seh_cleanup23:
                        goto seh_cleanup24;
seh_cleanup24:
                        if (((unsigned)frame0.var_m20 == 0)) {
                            goto seh_cleanup25;
                        } else {
                            goto seh_cleanup26;
                        }
seh_cleanup25:
                        goto seh_cleanup_done29;
seh_cleanup26:
                        ld16717 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld16717 != 7)) {
                            goto seh_cleanup27;
                        } else {
                            goto seh_cleanup28;
                        }
seh_cleanup27:
                        ld18820 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld18820 + 10);
                        goto seh_cleanup25;
seh_cleanup28:
                        ld17218 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld17218 + 7);
                        ld18019 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld18019 + 1);
                        goto seh_cleanup_done29;
seh_cleanup_done29:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld160_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld160_normal3 == 0)) {
                    goto L_bb_16;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld167_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld167_normal4 != 7)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                ld172_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld172_normal5 + 7);
                ld180_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld180_normal6 + 1);
                goto L_bb_16;
L_bb_10_normal:
                ld188_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld188_normal7 + 10);
                goto L_bb_16;
            } __except ((int32_t)sub_404200_seh_filter_4211340((void *)GetExceptionInformation(), &arg0_filter22, &frame0)) {
                goto L_bb_13;
            }
L_bb_13:
            ld2128 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld2128 + 1);
            goto L_bb_16;
L_bb_16:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_17_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup31:
                goto seh_cleanup32;
seh_cleanup32:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup33;
                } else {
                    goto seh_cleanup34;
                }
seh_cleanup33:
                goto seh_cleanup_done37;
seh_cleanup34:
                ld24014 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld24014 != 0x1C)) {
                    goto seh_cleanup35;
                } else {
                    goto seh_cleanup36;
                }
seh_cleanup35:
                ld25416 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld25416 + 1);
                goto seh_cleanup33;
seh_cleanup36:
                ld24615 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld24615 + 7);
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_30;
                #endif
seh_cleanup_done37:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_17_normal:
        ld231_normal9 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld231_normal9 == 0)) {
            goto L_bb_30;
        } else {
            goto L_bb_18_normal;
        }
L_bb_18_normal:
        ld240_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld240_normal10 != 0x1C)) {
            goto L_bb_20_normal;
        } else {
            goto L_bb_19_normal;
        }
L_bb_19_normal:
        ld246_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld246_normal11 + 7);
        goto L_bb_30;
L_bb_20_normal:
        ld254_normal12 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld254_normal12 + 1);
        goto L_bb_30;
    } __except ((int32_t)sub_404200_seh_filter_4211423((void *)GetExceptionInformation(), &arg0_filter31921, &frame0)) {
        goto L_bb_26;
    }
L_bb_26:
    ld28013 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld28013 + 1);
    goto L_bb_30;
L_bb_30:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404320, 0x404435) */
void sub_404320(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1492;
    uint32_t ld163_normal3;
    uint32_t ld170_normal4;
    uint32_t ld175_normal5;
    uint32_t ld183_normal6;
    uint32_t ld191_normal7;
    uint32_t ld2158;
    uint32_t ld235_normal9;
    uint32_t ld244_normal10;
    uint32_t ld250_normal11;
    uint32_t ld261_normal13;
    uint32_t ld28614;
    uint32_t ld24415;
    uint32_t ld25016;
    uint32_t ld26118;
    uint32_t ld17019;
    uint32_t ld17520;
    uint32_t ld18321;
    uint32_t ld19122;
    uint32_t arg0_filter32523;
    uint32_t arg0_filter24;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter32523 = arg0;
    arg0_filter24 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_27;
        #endif
        __try {
            __try {
                frame0.var_m24 = 1;
                goto L_bb_5;
L_bb_5:
                __try {
                    frame0.var_m20 = 1;
                    ld1492 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1492 + 1);
                    goto L_bb_6;
L_bb_6:
                    frame0.var_m20 = 0;
                    neverd_seh_normal = 1;
                    goto L_bb_7_normal;
                } __finally {
                    if (!neverd_seh_normal) {
seh_cleanup25:
                        goto seh_cleanup26;
seh_cleanup26:
                        if (((unsigned)frame0.var_m20 == 0)) {
                            goto seh_cleanup27;
                        } else {
                            goto seh_cleanup28;
                        }
seh_cleanup27:
                        goto seh_cleanup_done31;
seh_cleanup28:
                        ld17019 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld17019 != 8)) {
                            goto seh_cleanup29;
                        } else {
                            goto seh_cleanup30;
                        }
seh_cleanup29:
                        ld19122 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld19122 + 10);
                        goto seh_cleanup27;
seh_cleanup30:
                        ld17520 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld17520 + 8);
                        ld18321 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld18321 + 1);
                        goto seh_cleanup_done31;
seh_cleanup_done31:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld163_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld163_normal3 == 0)) {
                    goto L_bb_16;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld170_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld170_normal4 != 8)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                ld175_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld175_normal5 + 8);
                ld183_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld183_normal6 + 1);
                goto L_bb_16;
L_bb_10_normal:
                ld191_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld191_normal7 + 10);
                goto L_bb_16;
            } __except ((int32_t)sub_404320_seh_filter_4211628((void *)GetExceptionInformation(), &arg0_filter24, &frame0)) {
                goto L_bb_13;
            }
L_bb_13:
            ld2158 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld2158 + 1);
            goto L_bb_16;
L_bb_16:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_17_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup33:
                goto seh_cleanup34;
seh_cleanup34:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup35;
                } else {
                    goto seh_cleanup36;
                }
seh_cleanup35:
                goto seh_cleanup_done41;
seh_cleanup36:
                ld24415 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld24415 != 0x20)) {
                    goto seh_cleanup37;
                } else {
                    goto seh_cleanup38;
                }
seh_cleanup37:
                ld26118 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld26118 + 1);
                goto seh_cleanup35;
seh_cleanup38:
                ld25016 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld25016 + 8);
                sub_403CC0();
                goto seh_cleanup39;
seh_cleanup39:
                goto seh_cleanup40;
seh_cleanup40:
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_27;
                #endif
seh_cleanup_done41:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_17_normal:
        ld235_normal9 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld235_normal9 == 0)) {
            goto L_bb_27;
        } else {
            goto L_bb_18_normal;
        }
L_bb_18_normal:
        ld244_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld244_normal10 != 0x20)) {
            goto L_bb_20_normal;
        } else {
            goto L_bb_19_normal;
        }
L_bb_19_normal:
        ld250_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld250_normal11 + 8);
        sub_403CC0();
        goto L_bb_27;
L_bb_20_normal:
        ld261_normal13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld261_normal13 + 1);
        goto L_bb_27;
    } __except ((int32_t)sub_404320_seh_filter_4211716((void *)GetExceptionInformation(), &arg0_filter32523, &frame0)) {
        goto L_bb_23;
    }
L_bb_23:
    ld28614 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld28614 + 1);
    goto L_bb_27;
L_bb_27:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404440, 0x404553) */
void sub_404440(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1462;
    uint32_t ld160_normal3;
    uint32_t ld167_normal4;
    uint32_t ld172_normal5;
    uint32_t ld180_normal6;
    uint32_t ld188_normal7;
    uint32_t ld2148;
    uint32_t ld233_normal9;
    uint32_t ld242_normal10;
    uint32_t ld248_normal11;
    uint32_t ld256_normal12;
    uint32_t ld28013;
    uint32_t ld24214;
    uint32_t ld24815;
    uint32_t ld25616;
    uint32_t ld16717;
    uint32_t ld17218;
    uint32_t ld18019;
    uint32_t ld18820;
    uint32_t arg0_filter31821;
    uint32_t arg0_filter22;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter31821 = arg0;
    arg0_filter22 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_29;
        #endif
        __try {
            __try {
                frame0.var_m24 = 1;
                goto L_bb_5;
L_bb_5:
                __try {
                    frame0.var_m20 = 1;
                    ld1462 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1462 + 1);
                    goto L_bb_6;
L_bb_6:
                    frame0.var_m20 = 0;
                    neverd_seh_normal = 1;
                    goto L_bb_7_normal;
                } __finally {
                    if (!neverd_seh_normal) {
seh_cleanup23:
                        goto seh_cleanup24;
seh_cleanup24:
                        if (((unsigned)frame0.var_m20 == 0)) {
                            goto seh_cleanup25;
                        } else {
                            goto seh_cleanup26;
                        }
seh_cleanup25:
                        goto seh_cleanup_done29;
seh_cleanup26:
                        ld16717 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld16717 != 9)) {
                            goto seh_cleanup27;
                        } else {
                            goto seh_cleanup28;
                        }
seh_cleanup27:
                        ld18820 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld18820 + 10);
                        goto seh_cleanup25;
seh_cleanup28:
                        ld17218 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld17218 + 9);
                        ld18019 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld18019 + 1);
                        goto seh_cleanup_done29;
seh_cleanup_done29:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld160_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld160_normal3 == 0)) {
                    goto L_bb_18;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld167_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld167_normal4 != 9)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                ld172_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld172_normal5 + 9);
                ld180_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld180_normal6 + 1);
                goto L_bb_18;
L_bb_10_normal:
                ld188_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld188_normal7 + 10);
                goto L_bb_18;
            } __except ((int32_t)sub_404440_seh_filter_4211916((void *)GetExceptionInformation(), &arg0_filter22, &frame0)) {
                goto L_bb_15;
            }
L_bb_15:
            ld2148 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld2148 + 1);
            goto L_bb_18;
L_bb_18:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_19_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup31:
                goto seh_cleanup32;
seh_cleanup32:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup33;
                } else {
                    goto seh_cleanup34;
                }
seh_cleanup33:
                goto seh_cleanup_done37;
seh_cleanup34:
                ld24214 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld24214 != 0x24)) {
                    goto seh_cleanup35;
                } else {
                    goto seh_cleanup36;
                }
seh_cleanup35:
                ld25616 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld25616 + 1);
                goto seh_cleanup33;
seh_cleanup36:
                ld24815 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld24815 + 9);
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_29;
                #endif
seh_cleanup_done37:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_19_normal:
        ld233_normal9 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld233_normal9 == 0)) {
            goto L_bb_29;
        } else {
            goto L_bb_20_normal;
        }
L_bb_20_normal:
        ld242_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld242_normal10 != 0x24)) {
            goto L_bb_22_normal;
        } else {
            goto L_bb_21_normal;
        }
L_bb_21_normal:
        ld248_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld248_normal11 + 9);
        goto L_bb_29;
L_bb_22_normal:
        ld256_normal12 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld256_normal12 + 1);
        goto L_bb_29;
    } __except ((int32_t)sub_404440_seh_filter_4212002((void *)GetExceptionInformation(), &arg0_filter31821, &frame0)) {
        goto L_bb_25;
    }
L_bb_25:
    ld28013 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld28013 + 1);
    goto L_bb_29;
L_bb_29:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404560, 0x404675) */
void sub_404560(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1534;
    uint32_t ld169_normal5;
    uint32_t ld176_normal6;
    uint32_t ld181_normal7;
    uint32_t ld192_normal9;
    uint32_t ld200_normal10;
    uint32_t ld22411;
    uint32_t ld244_normal12;
    uint32_t ld253_normal13;
    uint32_t ld259_normal14;
    uint32_t ld267_normal15;
    uint32_t ld29216;
    uint32_t ld25317;
    uint32_t ld25918;
    uint32_t ld26719;
    uint32_t ld17620;
    uint32_t ld18121;
    uint32_t ld19223;
    uint32_t ld20024;
    uint32_t arg0_filter33025;
    uint32_t arg0_filter26;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter33025 = arg0;
    arg0_filter26 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_27;
        #endif
        __try {
            __try {
                frame0.var_m24 = 1;
                goto L_bb_5;
L_bb_5:
                __try {
                    frame0.var_m20 = 1;
                    ld1534 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1534 + 1);
                    goto L_bb_6;
L_bb_6:
                    frame0.var_m20 = 0;
                    neverd_seh_normal = 1;
                    goto L_bb_7_normal;
                } __finally {
                    if (!neverd_seh_normal) {
seh_cleanup27:
                        goto seh_cleanup28;
seh_cleanup28:
                        if (((unsigned)frame0.var_m20 == 0)) {
                            goto seh_cleanup29;
                        } else {
                            goto seh_cleanup30;
                        }
seh_cleanup29:
                        goto seh_cleanup_done34;
seh_cleanup30:
                        ld17620 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld17620 != 10)) {
                            goto seh_cleanup31;
                        } else {
                            goto seh_cleanup32;
                        }
seh_cleanup31:
                        ld20024 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld20024 + 10);
                        goto seh_cleanup29;
seh_cleanup32:
                        ld18121 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld18121 + 10);
                        sub_403CC0();
                        goto seh_cleanup33;
seh_cleanup33:
                        ld19223 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld19223 + 1);
                        goto seh_cleanup_done34;
seh_cleanup_done34:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld169_normal5 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld169_normal5 == 0)) {
                    goto L_bb_16;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld176_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld176_normal6 != 10)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                ld181_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld181_normal7 + 10);
                sub_403CC0();
                goto L_bb_9_normal_seh_cont;
L_bb_9_normal_seh_cont:
                ld192_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld192_normal9 + 1);
                goto L_bb_16;
L_bb_10_normal:
                ld200_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld200_normal10 + 10);
                goto L_bb_16;
            } __except ((int32_t)sub_404560_seh_filter_4212209((void *)GetExceptionInformation(), &arg0_filter26, &frame0)) {
                goto L_bb_13;
            }
L_bb_13:
            ld22411 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld22411 + 1);
            goto L_bb_16;
L_bb_16:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_17_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup36:
                goto seh_cleanup37;
seh_cleanup37:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup38;
                } else {
                    goto seh_cleanup39;
                }
seh_cleanup38:
                goto seh_cleanup_done42;
seh_cleanup39:
                ld25317 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld25317 != 0x28)) {
                    goto seh_cleanup40;
                } else {
                    goto seh_cleanup41;
                }
seh_cleanup40:
                ld26719 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld26719 + 1);
                goto seh_cleanup38;
seh_cleanup41:
                ld25918 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld25918 + 10);
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_27;
                #endif
seh_cleanup_done42:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_17_normal:
        ld244_normal12 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld244_normal12 == 0)) {
            goto L_bb_27;
        } else {
            goto L_bb_18_normal;
        }
L_bb_18_normal:
        ld253_normal13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld253_normal13 != 0x28)) {
            goto L_bb_20_normal;
        } else {
            goto L_bb_19_normal;
        }
L_bb_19_normal:
        ld259_normal14 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld259_normal14 + 10);
        goto L_bb_27;
L_bb_20_normal:
        ld267_normal15 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld267_normal15 + 1);
        goto L_bb_27;
    } __except ((int32_t)sub_404560_seh_filter_4212292((void *)GetExceptionInformation(), &arg0_filter33025, &frame0)) {
        goto L_bb_23;
    }
L_bb_23:
    ld29216 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld29216 + 1);
    goto L_bb_27;
L_bb_27:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404680, 0x404B08) */
uint32_t sub_404680() {
    uint32_t v0;
    uint32_t call1;
    uint32_t call3953;
    uint32_t ld4064;
    uint32_t call4185;
    uint32_t call4246;
    uint32_t call4317;
    uint32_t call4609;
    uint32_t ld47110;
    uint32_t call48511;
    uint32_t call49112;
    uint32_t call49813;
    uint32_t call52715;
    uint32_t ld53816;
    uint32_t call55217;
    uint32_t call55818;
    uint32_t call56519;
    uint32_t call59421;
    uint32_t ld60522;
    uint32_t call61923;
    uint32_t call62524;
    uint32_t call63225;
    uint32_t call66127;
    uint32_t ld67228;
    uint32_t call68629;
    uint32_t call69230;
    uint32_t call69931;
    uint32_t call72833;
    uint32_t ld73934;
    uint32_t call75335;
    uint32_t call75936;
    uint32_t call76637;
    uint32_t call79539;
    uint32_t ld80640;
    uint32_t call82041;
    uint32_t call82642;
    uint32_t call83343;
    uint32_t call86245;
    uint32_t ld87346;
    uint32_t call88747;
    uint32_t call89348;
    uint32_t call90049;
    uint32_t call92951;
    uint32_t ld94052;
    uint32_t call95453;
    uint32_t call96054;
    uint32_t call96755;
    uint32_t call99657;
    uint32_t ld100758;
    uint32_t call102159;
    uint32_t call105160;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m34;
        uint32_t var_m30;
        uint8_t gap14[12];
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = (uint32_t)((uint64_t)(uintptr_t)(((char*)&frame0 + 64)));
    goto L_bb_1;
L_bb_1:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75ECU);
    call1 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75ECU));
    frame0.var_m20 = 0;
    goto L_bb_2;
L_bb_2:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403CE0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_6;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_4;
    }
L_bb_4:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU);
    call3953 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_6;
L_bb_6:
    ld4064 = frame0.var_m20;
    if (((unsigned)ld4064 == 2)) {
        goto L_bb_8;
    } else {
        goto L_bb_7;
    }
L_bb_7:
    frame0.var_m30 = ld4064;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call4185 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_9;
L_bb_8:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call4246 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_9;
L_bb_9:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7614U);
    call4317 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7614U));
    frame0.var_m20 = 0;
    goto L_bb_10;
L_bb_10:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403D90((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_14;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_12;
    }
L_bb_12:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU);
    call4609 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_14;
L_bb_14:
    ld47110 = frame0.var_m20;
    if (((unsigned)ld47110 == 2)) {
        goto L_bb_16;
    } else {
        goto L_bb_15;
    }
L_bb_15:
    frame0.var_m30 = ld47110;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call48511 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_17;
L_bb_16:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call49112 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_17;
L_bb_17:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7624U);
    call49813 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7624U));
    frame0.var_m20 = 0;
    goto L_bb_18;
L_bb_18:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403E40((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_22;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_20;
    }
L_bb_20:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU);
    call52715 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_22;
L_bb_22:
    ld53816 = frame0.var_m20;
    if (((unsigned)ld53816 == 9)) {
        goto L_bb_24;
    } else {
        goto L_bb_23;
    }
L_bb_23:
    frame0.var_m30 = ld53816;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call55217 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_25;
L_bb_24:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call55818 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_25;
L_bb_25:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7634U);
    call56519 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7634U));
    frame0.var_m20 = 0;
    goto L_bb_26;
L_bb_26:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403F40((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_30;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_28;
    }
L_bb_28:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU);
    call59421 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_30;
L_bb_30:
    ld60522 = frame0.var_m20;
    if (((unsigned)ld60522 == 0xC)) {
        goto L_bb_32;
    } else {
        goto L_bb_31;
    }
L_bb_31:
    frame0.var_m30 = ld60522;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call61923 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_33;
L_bb_32:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call62524 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_33;
L_bb_33:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7644U);
    call63225 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7644U));
    frame0.var_m20 = 0;
    goto L_bb_34;
L_bb_34:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404040((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_38;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_36;
    }
L_bb_36:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU);
    call66127 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_38;
L_bb_38:
    ld67228 = frame0.var_m20;
    if (((unsigned)ld67228 == 0xF)) {
        goto L_bb_40;
    } else {
        goto L_bb_39;
    }
L_bb_39:
    frame0.var_m30 = ld67228;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call68629 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_41;
L_bb_40:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call69230 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_41;
L_bb_41:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7654U);
    call69931 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7654U));
    frame0.var_m20 = 0;
    goto L_bb_42;
L_bb_42:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404120((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_46;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_44;
    }
L_bb_44:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU);
    call72833 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_46;
L_bb_46:
    ld73934 = frame0.var_m20;
    if (((unsigned)ld73934 == 0x12)) {
        goto L_bb_48;
    } else {
        goto L_bb_47;
    }
L_bb_47:
    frame0.var_m30 = ld73934;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call75335 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_49;
L_bb_48:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call75936 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_49;
L_bb_49:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7664U);
    call76637 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7664U));
    frame0.var_m20 = 0;
    goto L_bb_50;
L_bb_50:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404200((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_54;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_52;
    }
L_bb_52:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU);
    call79539 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_54;
L_bb_54:
    ld80640 = frame0.var_m20;
    if (((unsigned)ld80640 == 0x23)) {
        goto L_bb_56;
    } else {
        goto L_bb_55;
    }
L_bb_55:
    frame0.var_m30 = ld80640;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call82041 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_57;
L_bb_56:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call82642 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_57;
L_bb_57:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7674U);
    call83343 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7674U));
    frame0.var_m20 = 0;
    goto L_bb_58;
L_bb_58:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404320((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_62;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_60;
    }
L_bb_60:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU);
    call86245 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_62;
L_bb_62:
    ld87346 = frame0.var_m20;
    if (((unsigned)ld87346 == 0x28)) {
        goto L_bb_64;
    } else {
        goto L_bb_63;
    }
L_bb_63:
    frame0.var_m30 = ld87346;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call88747 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_65;
L_bb_64:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call89348 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_65;
L_bb_65:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7684U);
    call90049 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7684U));
    frame0.var_m20 = 0;
    goto L_bb_66;
L_bb_66:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404440((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_70;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_68;
    }
L_bb_68:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU);
    call92951 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_70;
L_bb_70:
    ld94052 = frame0.var_m20;
    if (((unsigned)ld94052 == 0x2D)) {
        goto L_bb_72;
    } else {
        goto L_bb_71;
    }
L_bb_71:
    frame0.var_m30 = ld94052;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call95453 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_73;
L_bb_72:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call96054 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_73;
L_bb_73:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7694U);
    call96755 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7694U));
    frame0.var_m20 = 0;
    goto L_bb_74;
L_bb_74:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404560((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_78;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_76;
    }
L_bb_76:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU);
    call99657 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_78;
L_bb_78:
    ld100758 = frame0.var_m20;
    if (((unsigned)ld100758 == 0x32)) {
        goto L_bb_81;
    } else {
        goto L_bb_79;
    }
L_bb_79:
    frame0.var_m30 = ld100758;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call102159 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_80;
L_bb_80:
    return call102159;
L_bb_81:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call105160 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_82;
L_bb_82:
    return call105160;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404B10, 0x404D91) */
uint32_t sub_404B10() {
    uint32_t call7;
    uint32_t ld2889;
    uint32_t add30210;
    uint32_t ECX_6_011;
    uint32_t sel0;
    uint32_t call31612;
    uint32_t call32213;
    uint32_t call32514;
    uint32_t sel3311;
    uint32_t call33915;
    uint32_t call34516;
    uint32_t sel3752;
    uint32_t call38318;
    uint32_t call38919;
    uint32_t call40720;
    uint32_t sel4213;
    uint32_t call42921;
    uint32_t call43522;
    uint32_t call43823;
    uint32_t sel4454;
    uint32_t call45324;
    void* memptr45825;
    uint32_t call45926;
    uint32_t sub47027;
    uint32_t sel4915;
    uint32_t call49929;
    uint32_t call50530;
    uint32_t call52331;
    uint32_t sel5396;
    uint32_t call54632;
    uint32_t call55233;
    uint32_t ld58035;
    uint32_t call59336;
    uint32_t call59937;
    uint32_t call60538;
    uint32_t call61139;
    uint32_t call61740;
    uint32_t ld64542;
    uint32_t call65943;
    uint32_t call66544;
    uint32_t call67145;
    uint32_t call67746;
    uint32_t call68347;
    uint32_t call70148;
    uint32_t ld71149;
    uint32_t call72650;
    uint32_t call75651;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m6C;
        uint32_t var_m68;
        uint32_t var_m64;
        uint32_t var_m60;
        uint32_t var_m5C;
        uint32_t var_m58;
        uint32_t var_m54;
        uint32_t var_m50;
        uint32_t var_m4C;
        uint32_t var_m48;
        uint32_t var_m44;
        uint32_t var_m40;
        uint32_t var_m3C;
        uint32_t var_m38;
        uint32_t var_m34;
        uint32_t var_m30;
        uint8_t gap44[12];
        uint64_t var_m20;
        uint8_t gap58[104];
    } frame0;

    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D0U);
    call7 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D0U));
    *(uint32_t *)&frame0.var_m20 = 0;
L_seh_try_begin_0_0:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404DA0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
L_seh_try_end_0_1:
    } __except ((int32_t)sub_404B10_seh_filter_4213611((void *)GetExceptionInformation(), &frame0)) {
L_bb_5:
        add30210 = *(uint32_t *)&frame0.var_m20 + 1;
        *(uint32_t *)&frame0.var_m20 += 1;
        ECX_6_011 = add30210;
        goto L_bb_6;
    }
    ld2889 = *(uint32_t *)&frame0.var_m20;
    ECX_6_011 = ld2889;
    goto L_bb_6;
L_bb_6:
    sel0 = ((unsigned)ECX_6_011 != 3) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
    frame0.var_m30 = sel0;
    call31612 = sub_403CA0(sel0);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    call32213 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU));
    call32514 = sub_404E50();
    sel3311 = ((unsigned)call32514 != 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
    frame0.var_m38 = sel3311;
    call33915 = sub_403CA0(sel3311);
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x770CU);
    call34516 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x770CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m40 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_404F20((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel3752 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 1) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U);
    frame0.var_m44 = sel3752;
    call38318 = sub_403CA0(sel3752);
    frame0.var_m48 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x771CU);
    call38919 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x771CU));
    *(uint32_t *)&frame0.var_m20 = 1;
    frame0.var_m4C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call40720 = sub_405610((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel4213 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U);
    frame0.var_m50 = sel4213;
    call42921 = sub_403CA0(sel4213);
    frame0.var_m54 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x772CU);
    call43522 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x772CU));
    call43823 = sub_404FA0();
    sel4454 = ((unsigned)call43823 != 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
    frame0.var_m58 = sel4454;
    call45324 = sub_403CA0(sel4454);
    memptr45825 = (void*)(uint32_t)(uintptr_t)(&frame0.var_m5C);
    frame0.var_m5C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x773CU);
    call45926 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x773CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    sub47027 = (uint32_t)(uintptr_t)(&frame0.var_m5C) - 4;
    frame0.var_m60 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405080((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel4915 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 2) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U);
    frame0.var_m64 = sel4915;
    call49929 = sub_403CA0(sel4915);
    frame0.var_m68 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x774CU);
    call50530 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x774CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m6C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call52331 = sub_405140((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel5396 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 7) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U);
    frame0.var_m30 = sel5396;
    call54632 = sub_403CA0(sel5396);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x775CU);
    call55233 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x775CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4052B0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld58035 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld58035 == 4) {
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
        call59937 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU));
        goto L_bb_9;
    }
    frame0.var_m30 = ld58035;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU);
    call59336 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU));
L_bb_9:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7778U);
    call60538 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7778U));
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U);
    call61139 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7788U);
    call61740 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7788U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4053C0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld64542 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld64542 == 6) {
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
        call66544 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU));
        goto L_bb_12;
    }
    frame0.var_m30 = ld64542;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU);
    call65943 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU));
L_bb_12:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7798U);
    call67145 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7798U));
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U);
    call67746 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A8U);
    call68347 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A8U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call70148 = sub_405720((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld71149 = *(uint32_t *)&frame0.var_m20;
    if (ld71149) {
        frame0.var_m30 = ld71149;
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU);
        call72650 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU));
        return call72650;
    }
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
    call75651 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU));
L_bb_16:
    return call75651;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404DA0, 0x404E4D) */
void sub_404DA0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld802;
    uint32_t ld95_normal4;
    uint32_t ld958;
    uint32_t arg0_filter9;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m2C;
        uint8_t gap8[120];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter9 = arg0;
    goto L_bb_4;
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                ld802 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld802 + 1);
                neverd_seh_normal = 1;
                goto L_bb_7_normal;
            } __finally {
                if (!neverd_seh_normal) {
                    frame0.var_m2C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76A4U);
                    sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76A4U));
                    ld958 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld958 + 1);
                }
            }
L_bb_7_normal:
            neverd_seh_normal = 0;
            frame0.var_m2C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76A4U);
            sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76A4U));
            goto L_bb_7_normal_seh_cont;
L_bb_7_normal_seh_cont:
            ld95_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld95_normal4 + 1);
            neverd_seh_normal = 1;
            goto L_bb_8_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m2C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76B4U);
                sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76B4U));
            }
        }
L_bb_8_normal:
        frame0.var_m2C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76B4U);
        sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76B4U));
        goto L_bb_13;
    } __except ((int32_t)sub_404DA0_seh_filter_4214301((void *)GetExceptionInformation(), &arg0_filter9, &frame0)) {
        goto L_bb_13;
    }
L_bb_13:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404E50, 0x404F14) */
uint32_t sub_404E50() {
    uint32_t EAX_3_00;
    uint32_t ld1191;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_1;
L_bb_1:
    { uint32_t image_bits2 = 1;
        for (unsigned image_byte3 = 0; image_byte3 < 4; ++image_byte3)
            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte3] = ((const uint8_t*)&image_bits2)[image_byte3];
    }
    goto L_seh_try_begin_0_0;
L_seh_try_begin_0_0:
    EAX_3_00 = 1;
    goto L_bb_2;
L_bb_2:
    neverd_seh_normal = 0;
    __try {
        if (((unsigned)EAX_3_00 == 0)) {
            neverd_seh_normal = 1;
            goto L_bb_18_normal;
        } else {
            goto L_bb_4;
        }
L_bb_4:
        __try {
            if (((unsigned)EAX_3_00 != 10)) {
                neverd_seh_normal = 1;
                goto L_bb_8;
            } else {
                neverd_seh_normal = 1;
                goto L_bb_13_local_unwind;
            }
        } __finally {
            if (!neverd_seh_normal) {
                { uint32_t image_bits15 = 0;
                    for (unsigned image_byte16 = 0; image_byte16 < 4; ++image_byte16)
                        ((volatile uint8_t*)(unk_400000 + 37128))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
                }
            }
        }
L_bb_13_local_unwind:
        neverd_seh_normal = 0;
        { uint32_t image_bits4 = 0;
            for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
                ((volatile uint8_t*)(unk_400000 + 37128))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
        }
        neverd_seh_normal = 1;
        goto L_bb_18_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits17 = 10;
                for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
            }
        }
    }
L_bb_18_local_unwind:
    { uint32_t image_bits6 = 10;
        for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
    }
    goto L_bb_7;
L_bb_7:
    return 1;
L_bb_8:
    neverd_seh_normal = 0;
    __try {
        __try {
            if (((unsigned)EAX_3_00 != 1)) {
                neverd_seh_normal = 1;
                goto L_bb_13_normal;
            } else {
                neverd_seh_normal = 1;
                goto L_bb_13_local_unwind156;
            }
        } __finally {
            if (!neverd_seh_normal) {
                { uint32_t image_bits19 = 0;
                    for (unsigned image_byte20 = 0; image_byte20 < 4; ++image_byte20)
                        ((volatile uint8_t*)(unk_400000 + 37128))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
                }
            }
        }
L_bb_13_local_unwind156:
        neverd_seh_normal = 0;
        { uint32_t image_bits8 = 0;
            for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
                ((volatile uint8_t*)(unk_400000 + 37128))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
        }
        goto L_bb_10;
L_bb_10:
        ld1191 = 0;
        for (unsigned image_byte10 = 0; image_byte10 < 4; ++image_byte10)
            ((uint8_t*)&ld1191)[image_byte10] = ((volatile uint8_t*)(unk_400000 + 37128))[image_byte10];
        EAX_3_00 = ld1191;
        neverd_seh_normal = 1;
        goto L_bb_2;
L_bb_13_normal:
        neverd_seh_normal = 0;
        { uint32_t image_bits11 = 0;
            for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
                ((volatile uint8_t*)(unk_400000 + 37128))[image_byte12] = ((const uint8_t*)&image_bits11)[image_byte12];
        }
        goto L_bb_12_finally_after;
L_bb_12_finally_after:
        EAX_3_00 = 0;
        neverd_seh_normal = 1;
        goto L_bb_2;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits21 = 10;
                for (unsigned image_byte22 = 0; image_byte22 < 4; ++image_byte22)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
            }
        }
    }
L_bb_18_normal:
    { uint32_t image_bits13 = 10;
        for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
    }
    goto L_bb_17;
L_bb_17:
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404F20, 0x404F98) */
void sub_404F20(uint32_t arg0) {
    uint32_t ld690;
    uint32_t ld109_normal1;
    uint32_t ld1092;
    struct __neverd_frame0 {
        uint8_t gap0[16];
        uint32_t var_m20;
        uint8_t gap14[20];
        uint32_t var_m8;
        uint8_t gap2C[84];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct __neverd_frame0) + 15];
    struct __neverd_frame0 *const frame0 = (struct __neverd_frame0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct __neverd_frame0 __neverd_frame;
    struct __neverd_frame0 *const frame0 = &__neverd_frame;
#endif

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_1;
L_bb_1:
    frame0->var_m20 = 0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld690 = *((uint32_t volatile*)(&frame0->var_m20));
            *(volatile uint8_t*)((void*)(uint64_t)((uint32_t)(ld690))) = (uint8_t)(ld690);
            frame0->var_m8 = ld690;
            neverd_seh_normal = 1;
            goto L_bb_10_normal;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_10_normal;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld1092 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld1092 + 1);
        }
    }
L_bb_10_normal:
    ld109_normal1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld109_normal1 + 1);
    goto L_bb_9;
L_bb_9:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404FA0, 0x405079) */
uint32_t sub_404FA0() {
    uint32_t EAX_3_00;
    uint32_t ld1221;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_1;
L_bb_1:
    { uint32_t image_bits2 = 1;
        for (unsigned image_byte3 = 0; image_byte3 < 4; ++image_byte3)
            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte3] = ((const uint8_t*)&image_bits2)[image_byte3];
    }
    goto L_bb_2;
L_bb_2:
    neverd_seh_normal = 0;
    __try {
        __try {
            EAX_3_00 = 1;
            neverd_seh_normal = 1;
            goto L_bb_3;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_22_normal;
        }
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits15 = 10;
                for (unsigned image_byte16 = 0; image_byte16 < 4; ++image_byte16)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
            }
        }
    }
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            if (((unsigned)EAX_3_00 == 0)) {
                neverd_seh_normal = 1;
                goto L_bb_22_normal;
            } else {
                goto L_bb_5;
            }
L_bb_5:
            __try {
                if (((unsigned)EAX_3_00 != 10)) {
                    neverd_seh_normal = 1;
                    goto L_bb_9;
                } else {
                    neverd_seh_normal = 1;
                    goto L_bb_14_local_unwind;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    { uint32_t image_bits17 = 0;
                        for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
                    }
                }
            }
L_bb_14_local_unwind:
            neverd_seh_normal = 0;
            { uint32_t image_bits4 = 0;
                for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
            }
            neverd_seh_normal = 1;
            goto L_bb_22_local_unwind;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_22_normal;
        }
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits19 = 10;
                for (unsigned image_byte20 = 0; image_byte20 < 4; ++image_byte20)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
            }
        }
    }
L_bb_22_local_unwind:
    { uint32_t image_bits6 = 10;
        for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
    }
    goto L_bb_8;
L_bb_8:
    return 1;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                if (((unsigned)EAX_3_00 != 1)) {
                    neverd_seh_normal = 1;
                    goto L_bb_14_normal;
                } else {
                    neverd_seh_normal = 1;
                    goto L_bb_14_local_unwind170;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    { uint32_t image_bits21 = 0;
                        for (unsigned image_byte22 = 0; image_byte22 < 4; ++image_byte22)
                            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
                    }
                }
            }
L_bb_14_local_unwind170:
            neverd_seh_normal = 0;
            { uint32_t image_bits8 = 0;
                for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
            }
            goto L_bb_11;
L_bb_11:
            ld1221 = 0;
            for (unsigned image_byte10 = 0; image_byte10 < 4; ++image_byte10)
                ((uint8_t*)&ld1221)[image_byte10] = ((volatile uint8_t*)(unk_400000 + 37128))[image_byte10];
            EAX_3_00 = ld1221;
            neverd_seh_normal = 1;
            goto L_bb_3;
L_bb_14_normal:
            neverd_seh_normal = 0;
            { uint32_t image_bits11 = 0;
                for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte12] = ((const uint8_t*)&image_bits11)[image_byte12];
            }
            goto L_bb_13_finally_after;
L_bb_13_finally_after:
            EAX_3_00 = 0;
            neverd_seh_normal = 1;
            goto L_bb_3;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_22_normal;
        }
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits23 = 10;
                for (unsigned image_byte24 = 0; image_byte24 < 4; ++image_byte24)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
            }
        }
    }
L_bb_22_normal:
    { uint32_t image_bits13 = 10;
        for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
    }
    goto L_bb_21;
L_bb_21:
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405080, 0x405132) */

#ifndef __NEVERD_SEH_LOAD32
#define __NEVERD_SEH_LOAD32
#if defined(__clang__) && defined(_MSC_VER) && defined(__i386__)
__attribute__((noinline)) static uint32_t __neverd_seh_load32(volatile uint32_t *p) {
    return *p;
}
#else
#define __neverd_seh_load32(p) (*(p))
#endif
#endif
void sub_405080(uint32_t arg0) {
    uint32_t ld910;
    uint32_t ld124_local_unwind1;
    uint32_t ld171_local_unwind2;
    uint32_t ld171_normal3;
    uint32_t ld1714;
    uint32_t ld1245;
    struct __neverd_frame0 {
        uint8_t gap0[32];
        uint32_t var_m20;
        uint8_t gap24[108];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct __neverd_frame0) + 15];
    struct __neverd_frame0 *const frame0 = (struct __neverd_frame0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct __neverd_frame0 __neverd_frame;
    struct __neverd_frame0 *const frame0 = &__neverd_frame;
#endif

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_2;
L_bb_2:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0->var_m20 = 1;
            goto L_bb_3;
L_bb_3:
            ld910 = *((uint32_t volatile*)(((void*)0)));
            *(uint32_t*)((void*)0) = (ld910 + 1);
            neverd_seh_normal = 1;
            goto L_bb_12;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_6;
        }
L_bb_6:
        __try {
            neverd_seh_normal = 1;
            goto L_bb_10_local_unwind;
        } __finally {
            if (!neverd_seh_normal) {
                ld1245 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld1245 + 1);
            }
        }
L_bb_10_local_unwind:
        neverd_seh_normal = 0;
        ld124_local_unwind1 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld124_local_unwind1 + 1);
        neverd_seh_normal = 1;
        goto L_bb_14_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup8:
            goto seh_cleanup9;
seh_cleanup9:
            if (((unsigned)frame0->var_m20 == 0)) {
                goto seh_cleanup10;
            } else {
                goto seh_cleanup11;
            }
seh_cleanup10:
            goto seh_cleanup_done12;
seh_cleanup11:
            ld1714 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld1714 + 1);
            goto seh_cleanup10;
seh_cleanup_done12:;
        }
    }
L_bb_14_local_unwind:
    if (((unsigned)frame0->var_m20 == 0)) {
        goto L_bb_9;
    } else {
        goto L_bb_15_local_unwind;
    }
L_bb_15_local_unwind:
    ld171_local_unwind2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld171_local_unwind2 + 1);
    goto L_bb_9;
L_bb_9:
    return;
L_bb_12:
    neverd_seh_normal = 0;
    __try {
        frame0->var_m20 = 0;
        neverd_seh_normal = 1;
        goto L_bb_14_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup14:
            goto seh_cleanup15;
seh_cleanup15:
            if (((unsigned)frame0->var_m20 == 0)) {
                goto seh_cleanup16;
            } else {
                goto seh_cleanup17;
            }
seh_cleanup16:
            goto seh_cleanup_done18;
seh_cleanup17:
            ld1714 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld1714 + 1);
            goto seh_cleanup16;
seh_cleanup_done18:;
        }
    }
L_bb_14_normal:
    if (((unsigned)frame0->var_m20 == 0)) {
        goto L_bb_13;
    } else {
        goto L_bb_15_normal;
    }
L_bb_15_normal:
    ld171_normal3 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld171_normal3 + 1);
    goto L_bb_13;
L_bb_13:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405140, 0x4052B0) */

#ifndef __NEVERD_SEH_LOAD32
#define __NEVERD_SEH_LOAD32
#if defined(__clang__) && defined(_MSC_VER) && defined(__i386__)
__attribute__((noinline)) static uint32_t __neverd_seh_load32(volatile uint32_t *p) {
    return *p;
}
#else
#define __neverd_seh_load32(p) (*(p))
#endif
#endif
uint32_t sub_405140(uint32_t arg0) {
    uint32_t ESI_2_04;
    uint32_t EAX_3_05;
    uint32_t ld212_local_unwind6;
    uint32_t ld216_local_unwind7;
    uint32_t ld225_local_unwind8;
    uint32_t ld258_local_unwind9;
    uint32_t ld262_local_unwind10;
    uint32_t ld271_local_unwind11;
    uint32_t ld306_local_unwind12;
    uint32_t ld17913;
    uint32_t ld18914;
    uint32_t ESI_6_015;
    uint32_t ld19216;
    uint32_t ld212_local_unwind34717;
    uint32_t ld216_local_unwind35318;
    uint32_t ld225_local_unwind36619;
    uint32_t ld20020;
    uint32_t ld212_normal21;
    uint32_t ld216_normal22;
    uint32_t ld225_normal23;
    uint32_t ld20624;
    uint32_t ld23625;
    uint32_t ld24526;
    uint32_t ESI_9_027;
    uint32_t ld258_normal28;
    uint32_t ld262_normal29;
    uint32_t ld271_normal30;
    uint32_t ld28131;
    uint32_t ESI_12_032;
    uint32_t ld29133;
    uint32_t ld306_normal34;
    uint32_t ld30635;
    uint32_t ld25836;
    uint32_t ld26237;
    uint32_t ld27138;
    uint32_t ld21239;
    uint32_t ld21640;
    uint32_t ld22541;
    struct __neverd_frame0 {
        uint8_t gap0[32];
        uint32_t var_m20;
        uint8_t gap24[108];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct __neverd_frame0) + 15];
    struct __neverd_frame0 *const frame0 = (struct __neverd_frame0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct __neverd_frame0 __neverd_frame;
    struct __neverd_frame0 *const frame0 = &__neverd_frame;
#endif

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_1;
L_bb_1:
    frame0->var_m20 = 0;
    { uint32_t image_bits42 = 1;
        for (unsigned image_byte43 = 0; image_byte43 < 4; ++image_byte43)
            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte43] = ((const uint8_t*)&image_bits42)[image_byte43];
    }
    goto L_bb_4;
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                ESI_2_04 = arg0;
                EAX_3_05 = 1;
                neverd_seh_normal = 1;
                goto L_bb_5;
            } __finally {
                if (!neverd_seh_normal) {
                    ld25836 = frame0->var_m20;
                    { uint32_t image_bits57 = 10;
                        for (unsigned image_byte58 = 0; image_byte58 < 4; ++image_byte58)
                            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte58] = ((const uint8_t*)&image_bits57)[image_byte58];
                    }
                    ld26237 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld26237 + 1);
                    ld27138 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld25836)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld25836))) = (ld27138 + 1);
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld30635 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld30635 + 1);
        }
    }
L_bb_5:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                if (((unsigned)EAX_3_05 == 0)) {
                    neverd_seh_normal = 1;
                    goto L_bb_5_phi_bb_28;
                } else {
                    goto L_bb_8;
                }
L_bb_8:
                __try {
                    __try {
                        if (((unsigned)EAX_3_05 != 10)) {
                            neverd_seh_normal = 1;
                            goto L_bb_14;
                        } else {
                            neverd_seh_normal = 1;
                            goto L_bb_24_local_unwind;
                        }
                    } __finally {
                        if (!neverd_seh_normal) {
                            ld21239 = frame0->var_m20;
                            { uint32_t image_bits59 = 0;
                                for (unsigned image_byte60 = 0; image_byte60 < 4; ++image_byte60)
                                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte60] = ((const uint8_t*)&image_bits59)[image_byte60];
                            }
                            ld21640 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld21640 + 1);
                            ld22541 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld21239)));
                            *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld21239))) = (ld22541 + 1);
                        }
                    }
L_bb_24_local_unwind:
                    neverd_seh_normal = 0;
                    ld212_local_unwind6 = *((uint32_t volatile*)(&frame0->var_m20));
                    { uint32_t image_bits44 = 0;
                        for (unsigned image_byte45 = 0; image_byte45 < 4; ++image_byte45)
                            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte45] = ((const uint8_t*)&image_bits44)[image_byte45];
                    }
                    ld216_local_unwind7 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld216_local_unwind7 + 1);
                    ld225_local_unwind8 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld212_local_unwind6))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld212_local_unwind6)) = (ld225_local_unwind8 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_30_local_unwind;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_26;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    ld25836 = frame0->var_m20;
                    { uint32_t image_bits61 = 10;
                        for (unsigned image_byte62 = 0; image_byte62 < 4; ++image_byte62)
                            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte62] = ((const uint8_t*)&image_bits61)[image_byte62];
                    }
                    ld26237 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld26237 + 1);
                    ld27138 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld25836)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld25836))) = (ld27138 + 1);
                }
            }
L_bb_30_local_unwind:
            neverd_seh_normal = 0;
            ld258_local_unwind9 = *((uint32_t volatile*)(&frame0->var_m20));
            { uint32_t image_bits46 = 10;
                for (unsigned image_byte47 = 0; image_byte47 < 4; ++image_byte47)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte47] = ((const uint8_t*)&image_bits46)[image_byte47];
            }
            ld262_local_unwind10 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld262_local_unwind10 + 1);
            ld271_local_unwind11 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld258_local_unwind9))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld258_local_unwind9)) = (ld271_local_unwind11 + 1);
            neverd_seh_normal = 1;
            goto L_bb_36_local_unwind;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld30635 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld30635 + 1);
        }
    }
L_bb_36_local_unwind:
    ld306_local_unwind12 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld306_local_unwind12 + 1);
    goto L_bb_12;
L_bb_12:
    return 1;
L_bb_14:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                __try {
                    __try {
                        __try {
                            ld17913 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_2_04))));
                            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_2_04)) = (ld17913 + 1);
                            goto L_seh_try_end_5_1;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            goto L_bb_17;
                        }
L_bb_17:
                        ld18914 = *((uint32_t volatile*)(&frame0->var_m20));
                        ESI_6_015 = arg0;
                        goto L_bb_18;
L_seh_try_end_5_1:
                        __try {
                            ESI_6_015 = ESI_2_04;
                            goto L_bb_18;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            goto L_bb_17;
                        }
L_bb_18:
                        ld19216 = 0;
                        for (unsigned image_byte48 = 0; image_byte48 < 4; ++image_byte48)
                            ((uint8_t*)&ld19216)[image_byte48] = ((volatile uint8_t*)(unk_400000 + 37128))[image_byte48];
                        if (((unsigned)ld19216 != 1)) {
                            neverd_seh_normal = 1;
                            goto L_bb_24_normal;
                        } else {
                            neverd_seh_normal = 1;
                            goto L_bb_24_local_unwind338;
                        }
                    } __finally {
                        if (!neverd_seh_normal) {
                            ld21239 = frame0->var_m20;
                            { uint32_t image_bits63 = 0;
                                for (unsigned image_byte64 = 0; image_byte64 < 4; ++image_byte64)
                                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte64] = ((const uint8_t*)&image_bits63)[image_byte64];
                            }
                            ld21640 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld21640 + 1);
                            ld22541 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld21239)));
                            *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld21239))) = (ld22541 + 1);
                        }
                    }
L_bb_24_local_unwind338:
                    neverd_seh_normal = 0;
                    ld212_local_unwind34717 = *((uint32_t volatile*)(&frame0->var_m20));
                    { uint32_t image_bits49 = 0;
                        for (unsigned image_byte50 = 0; image_byte50 < 4; ++image_byte50)
                            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte50] = ((const uint8_t*)&image_bits49)[image_byte50];
                    }
                    ld216_local_unwind35318 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld216_local_unwind35318 + 1);
                    ld225_local_unwind36619 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld212_local_unwind34717))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld212_local_unwind34717)) = (ld225_local_unwind36619 + 1);
                    goto L_bb_20;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_26;
                }
L_bb_20:
                ld20020 = 0;
                for (unsigned image_byte51 = 0; image_byte51 < 4; ++image_byte51)
                    ((uint8_t*)&ld20020)[image_byte51] = ((volatile uint8_t*)(unk_400000 + 37128))[image_byte51];
                ESI_2_04 = ESI_6_015;
                EAX_3_05 = ld20020;
                neverd_seh_normal = 1;
                goto L_bb_5;
L_bb_24_normal:
                neverd_seh_normal = 0;
                __try {
                    ld212_normal21 = *((uint32_t volatile*)(&frame0->var_m20));
                    { uint32_t image_bits52 = 0;
                        for (unsigned image_byte53 = 0; image_byte53 < 4; ++image_byte53)
                            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte53] = ((const uint8_t*)&image_bits52)[image_byte53];
                    }
                    ld216_normal22 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld216_normal22 + 1);
                    ld225_normal23 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld212_normal21))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld212_normal21)) = (ld225_normal23 + 1);
                    goto L_bb_23;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_26;
                }
L_bb_23:
                ld20624 = 0;
                for (unsigned image_byte54 = 0; image_byte54 < 4; ++image_byte54)
                    ((uint8_t*)&ld20624)[image_byte54] = ((volatile uint8_t*)(unk_400000 + 37128))[image_byte54];
                ESI_2_04 = ESI_6_015;
                EAX_3_05 = ld20624;
                neverd_seh_normal = 1;
                goto L_bb_5;
            } __finally {
                if (!neverd_seh_normal) {
                    ld25836 = frame0->var_m20;
                    { uint32_t image_bits65 = 10;
                        for (unsigned image_byte66 = 0; image_byte66 < 4; ++image_byte66)
                            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte66] = ((const uint8_t*)&image_bits65)[image_byte66];
                    }
                    ld26237 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld26237 + 1);
                    ld27138 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld25836)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld25836))) = (ld27138 + 1);
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld30635 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld30635 + 1);
        }
    }
L_bb_26:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                ld23625 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld23625 + 1);
                goto L_bb_27;
L_bb_27:
                ld24526 = *((uint32_t volatile*)(&frame0->var_m20));
                ESI_9_027 = arg0;
                neverd_seh_normal = 1;
                goto L_bb_30_normal;
            } __finally {
                if (!neverd_seh_normal) {
                    ld25836 = frame0->var_m20;
                    { uint32_t image_bits67 = 10;
                        for (unsigned image_byte68 = 0; image_byte68 < 4; ++image_byte68)
                            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte68] = ((const uint8_t*)&image_bits67)[image_byte68];
                    }
                    ld26237 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld26237 + 1);
                    ld27138 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld25836)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld25836))) = (ld27138 + 1);
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld30635 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld30635 + 1);
        }
    }
L_bb_5_phi_bb_28:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                ESI_9_027 = ESI_2_04;
                neverd_seh_normal = 1;
                goto L_bb_30_normal;
            } __finally {
                if (!neverd_seh_normal) {
                    ld25836 = frame0->var_m20;
                    { uint32_t image_bits69 = 10;
                        for (unsigned image_byte70 = 0; image_byte70 < 4; ++image_byte70)
                            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte70] = ((const uint8_t*)&image_bits69)[image_byte70];
                    }
                    ld26237 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld26237 + 1);
                    ld27138 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld25836)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld25836))) = (ld27138 + 1);
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld30635 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld30635 + 1);
        }
    }
L_bb_30_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld258_normal28 = *((uint32_t volatile*)(&frame0->var_m20));
            { uint32_t image_bits55 = 10;
                for (unsigned image_byte56 = 0; image_byte56 < 4; ++image_byte56)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte56] = ((const uint8_t*)&image_bits55)[image_byte56];
            }
            ld262_normal29 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld262_normal29 + 1);
            ld271_normal30 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld258_normal28))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld258_normal28)) = (ld271_normal30 + 1);
            neverd_seh_normal = 1;
            goto L_seh_try_end_1_8;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld30635 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld30635 + 1);
        }
    }
L_bb_32:
    neverd_seh_normal = 0;
    __try {
        ld28131 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld28131 + 1);
        ESI_12_032 = arg0;
        neverd_seh_normal = 1;
        goto L_bb_34;
    } __finally {
        if (!neverd_seh_normal) {
            ld30635 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld30635 + 1);
        }
    }
L_seh_try_end_1_8:
    neverd_seh_normal = 0;
    __try {
        __try {
            ESI_12_032 = ESI_9_027;
            neverd_seh_normal = 1;
            goto L_bb_34;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld30635 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld30635 + 1);
        }
    }
L_bb_34:
    neverd_seh_normal = 0;
    __try {
        ld29133 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_12_032))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_12_032)) = (ld29133 + 1);
        neverd_seh_normal = 1;
        goto L_bb_36_normal;
    } __finally {
        if (!neverd_seh_normal) {
            ld30635 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld30635 + 1);
        }
    }
L_bb_36_normal:
    ld306_normal34 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld306_normal34 + 1);
    goto L_bb_12;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4052B0, 0x4053BE) */

#ifndef __NEVERD_SEH_LOAD32
#define __NEVERD_SEH_LOAD32
#if defined(__clang__) && defined(_MSC_VER) && defined(__i386__)
__attribute__((noinline)) static uint32_t __neverd_seh_load32(volatile uint32_t *p) {
    return *p;
}
#else
#define __neverd_seh_load32(p) (*(p))
#endif
#endif
void sub_4052B0(uint32_t arg0) {
    uint32_t ld852;
    uint32_t ld117_local_unwind3;
    uint32_t ld127_local_unwind4;
    uint32_t ld140_local_unwind5;
    uint32_t ld154_local_unwind6;
    uint32_t ld127_normal7;
    uint32_t ld140_normal8;
    uint32_t ld154_normal9;
    uint32_t ld15410;
    uint32_t ld14011;
    uint32_t ld12712;
    uint32_t ld11713;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_7;
L_bb_7:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                __try {
                    __try {
                        __try {
                            ld852 = *((uint32_t volatile*)(((void*)0)));
                            *(uint32_t*)((void*)0) = (ld852 + 1);
                            neverd_seh_normal = 1;
                            goto L_bb_18_normal;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            goto L_bb_10;
                        }
L_bb_10:
                        __try {
                            neverd_seh_normal = 1;
                            goto L_bb_15_local_unwind;
                        } __finally {
                            if (!neverd_seh_normal) {
                                ld11713 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld11713 + 1);
                            }
                        }
L_bb_15_local_unwind:
                        neverd_seh_normal = 0;
                        ld117_local_unwind3 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld117_local_unwind3 + 1);
                        neverd_seh_normal = 1;
                        goto L_bb_18_local_unwind;
                    } __finally {
                        if (!neverd_seh_normal) {
                            ld12712 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld12712 + 1);
                        }
                    }
L_bb_18_local_unwind:
                    neverd_seh_normal = 0;
                    ld127_local_unwind4 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld127_local_unwind4 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_24_local_unwind;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_24_normal;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    ld14011 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld14011 + 1);
                }
            }
L_bb_24_local_unwind:
            neverd_seh_normal = 0;
            ld140_local_unwind5 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld140_local_unwind5 + 1);
            neverd_seh_normal = 1;
            goto L_bb_30_local_unwind;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_30_normal;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld15410 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld15410 + 1);
        }
    }
L_bb_30_local_unwind:
    ld154_local_unwind6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld154_local_unwind6 + 1);
    goto L_bb_14;
L_bb_14:
    return;
L_bb_18_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                __try {
                    ld127_normal7 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld127_normal7 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_24_normal;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_24_normal;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    ld14011 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld14011 + 1);
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_30_normal;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld15410 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld15410 + 1);
        }
    }
L_bb_24_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld140_normal8 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld140_normal8 + 1);
            neverd_seh_normal = 1;
            goto L_bb_30_normal;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_30_normal;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld15410 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld15410 + 1);
        }
    }
L_bb_30_normal:
    ld154_normal9 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld154_normal9 + 1);
    goto L_bb_14;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4053C0, 0x405513) */

#ifndef __NEVERD_SEH_LOAD32
#define __NEVERD_SEH_LOAD32
#if defined(__clang__) && defined(_MSC_VER) && defined(__i386__)
__attribute__((noinline)) static uint32_t __neverd_seh_load32(volatile uint32_t *p) {
    return *p;
}
#else
#define __neverd_seh_load32(p) (*(p))
#endif
#endif
void sub_4053C0(uint32_t arg0) {
    uint32_t ld990;
    uint32_t ld1361;
    uint32_t ld1412;
    uint32_t ld193_normal3;
    uint32_t ld1934;
    uint32_t arg0_filter2235;
    uint32_t arg0_filter2226;
    uint32_t arg0_filter2217;
    uint32_t arg0_filter8;
    struct __neverd_frame0 {
        uint8_t gap0[16];
        uint32_t var_m20;
        uint8_t gap14[108];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct __neverd_frame0) + 15];
    struct __neverd_frame0 *const frame0 = (struct __neverd_frame0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct __neverd_frame0 __neverd_frame;
    struct __neverd_frame0 *const frame0 = &__neverd_frame;
#endif

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter2235 = arg0;
    arg0_filter2226 = arg0;
    arg0_filter2217 = arg0;
    arg0_filter8 = arg0;
    goto L_bb_1;
L_bb_1:
    frame0->var_m20 = 0;
    goto L_bb_9;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                __try {
                    __try {
                        __try {
                            __try {
                                __try {
                                    ld990 = *((uint32_t volatile*)(((void*)0)));
                                    *(uint32_t*)((void*)0) = (ld990 + 1);
                                    neverd_seh_normal = 1;
                                    goto L_bb_42_normal;
                                } __except ((int32_t)sub_4053C0_seh_filter_4215891((void *)GetExceptionInformation(), &arg0_filter8, &(*frame0))) {
                                    neverd_seh_normal = 1;
                                    goto L_bb_42_normal;
                                }
                            } __except ((int32_t)sub_4053C0_seh_filter_4215923((void *)GetExceptionInformation(), &arg0_filter2217, &(*frame0))) {
                                goto L_bb_21;
                            }
L_bb_21:
                            ld1361 = *((uint32_t volatile*)(&frame0->var_m20));
                            ld1412 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld1361))));
                            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld1361)) = (ld1412 + 2);
                            neverd_seh_normal = 1;
                            goto L_bb_42_normal;
                        } __except ((int32_t)sub_4053C0_seh_filter_4215956((void *)GetExceptionInformation(), &arg0_filter2226, &(*frame0))) {
                            neverd_seh_normal = 1;
                            goto L_bb_42_normal;
                        }
                    } __except ((int32_t)sub_4053C0_seh_filter_4215976((void *)GetExceptionInformation(), &arg0_filter2235, &(*frame0))) {
                        neverd_seh_normal = 1;
                        goto L_bb_42_normal;
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_42_normal;
                }
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                neverd_seh_normal = 1;
                goto L_bb_42_normal;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_42_normal;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld1934 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld1934 + 1);
        }
    }
L_bb_42_normal:
    ld193_normal3 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld193_normal3 + 1);
    goto L_bb_41;
L_bb_41:
    return;
}

uint32_t sub_405520(uint32_t arg0, uint32_t arg1);

void sub_405540();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-cxx-funcinfo, status=complete, personality=__CxxFrameHandler3
 * code=[0x405550, 0x405610)
 * cxx.format=fh3, states=2, try_blocks=0, ip_states=0
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x406550
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x406558
 */
uint32_t sub_405550();

void sub_4055F0();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405610, 0x405740) */
uint32_t sub_405610(uint32_t arg0) {extern void Test82(long *); Test82((long *)arg0);return 0;}

uint32_t sub_405720(uint32_t arg0) {extern void Test90(long *); Test90((long *)arg0);return 0;}

uint32_t sub_405740(uint32_t arg0, uint32_t arg1);

uint32_t sub_405770();

uint32_t sub_405820();

uint32_t sub_405830();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405850, 0x405A40) */
uint32_t sub_405850();

uint32_t sub_405A40();

void sub_405A50(uint32_t arg0);

uint32_t sub_405A60(uint32_t arg0, uint32_t arg1);

uint32_t sub_405AB0();

uint8_t sub_405AF0(uint32_t arg0);

uint8_t sub_405B30(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405BE0, 0x405CB3) */
uint8_t sub_405BE0(uint32_t arg0);

uint32_t sub_405CC0(uint32_t arg0);

uint8_t sub_405CE0(uint32_t arg0, uint32_t arg1);

uint32_t sub_405D10(uint32_t arg0);

uint32_t sub_405D60();

uint32_t sub_405E10();

uint32_t sub_405E20();

uint32_t sub_405E30();

void sub_405E40();

uint8_t sub_405E50();

uint32_t sub_405E60();

void sub_405E90();

uint32_t sub_405EA0();

uint32_t sub_405EB0();

uint32_t sub_405ED0();

uint32_t sub_405EE0();

uint32_t sub_405EF0();

void sub_405F00(uint32_t arg0);

uint32_t sub_405F10();

uint32_t sub_405F20();

uint32_t sub_405F70();

uint32_t sub_405F80(uint32_t arg0);

uint32_t sub_405FE0();

uint32_t sub_406010();

uint32_t sub_406040(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg31);

void sub_406070(uint32_t arg0);

uint32_t sub_406080();

uint32_t sub_4063B0();

void sub_4063C0(uint32_t arg0);

uint32_t sub_4064C0(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
void sub_406550();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
void sub_406558();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
uint32_t sub_406565(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);

/* sub_401240.seh_filter.4199075 */
static uint32_t sub_401240_seh_filter_4199075(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld121_filter1;
    uint32_t ld125_filter2;
    uint32_t ld129_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value4, 4);
    }
    ld121_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x30U)))) + -4) + -20))));
    ld125_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld121_filter1)));
    ld129_filter3 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld125_filter2)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld129_filter3 - arg0_value0 == 0)) & 0x1))));
}

/* sub_4012E0.seh_filter.4199206 */
static uint32_t sub_4012E0_seh_filter_4199206(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value1;
    uint32_t ld121_filter0;
    uint32_t call130_filter2;

    arg0_value1 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x40U)))) + -40) - 4)) = arg0_value1;
    ld121_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x40U)))) + -4) + -20))));
    *(uint32_t *)((void*)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x40U)))) + -40) - 4) - 4)) = ld121_filter0;
    call130_filter2 = sub_401390(ld121_filter0, arg0_value1);
    return call130_filter2;
}

/* sub_4014C0.seh_filter.4199838 */
static uint32_t sub_4014C0_seh_filter_4199838(void* exception_pointers, void* frame) {
    uint32_t ld3679_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3679_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld3679_filter0;
}

/* sub_4014C0.seh_filter.4199958 */
static uint32_t sub_4014C0_seh_filter_4199958(void* exception_pointers, void* frame) {
    uint32_t ld3806_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3806_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld3806_filter0;
}

/* sub_4014C0.seh_filter.4200078 */
static uint32_t sub_4014C0_seh_filter_4200078(void* exception_pointers, void* frame) {
    uint32_t ld3935_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3935_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld3935_filter0;
}

/* sub_4014C0.seh_filter.4200180 */
static uint32_t sub_4014C0_seh_filter_4200180(void* exception_pointers, void* frame) {
    uint32_t ld4029_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4029_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld4029_filter0;
}

/* sub_4014C0.seh_filter.4200339 */
static uint32_t sub_4014C0_seh_filter_4200339(void* exception_pointers, void* frame) {
    uint32_t ld4199_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4199_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld4199_filter0;
}

/* sub_4014C0.seh_filter.4200499 */
static uint32_t sub_4014C0_seh_filter_4200499(void* exception_pointers, void* frame) {
    uint32_t ld4341_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4341_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld4341_filter0;
}

/* sub_4014C0.seh_filter.4200624 */
static uint32_t sub_4014C0_seh_filter_4200624(void* exception_pointers, void* frame) {
    uint32_t ld4440_filter0;
    uint32_t ld4444_filter1;
    uint32_t ld4448_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4440_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4444_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4440_filter0)));
    ld4448_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4444_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x20)))) = ld4448_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4448_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4200761 */
static uint32_t sub_4014C0_seh_filter_4200761(void* exception_pointers, void* frame) {
    uint32_t ld4570_filter0;
    uint32_t ld4574_filter1;
    uint32_t ld4578_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4570_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4574_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4570_filter0)));
    ld4578_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4574_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x1C)))) = ld4578_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4578_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4200892 */
static uint32_t sub_4014C0_seh_filter_4200892(void* exception_pointers, void* frame) {
    uint32_t ld4694_filter0;
    uint32_t ld4698_filter1;
    uint32_t ld4702_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4694_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4698_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4694_filter0)));
    ld4702_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4698_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x18)))) = ld4702_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4702_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4201021 */
static uint32_t sub_4014C0_seh_filter_4201021(void* exception_pointers, void* frame) {
    uint32_t ld4826_filter0;
    uint32_t ld4830_filter1;
    uint32_t ld4834_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4826_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4830_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4826_filter0)));
    ld4834_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4830_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x14)))) = ld4834_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4834_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4201151 */
static uint32_t sub_4014C0_seh_filter_4201151(void* exception_pointers, void* frame) {
    uint32_t ld4939_filter0;
    uint32_t ld4943_filter1;
    uint32_t ld4947_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4939_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4943_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4939_filter0)));
    ld4947_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4943_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x10)))) = ld4947_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4947_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4201210 */
static uint32_t sub_4014C0_seh_filter_4201210(void* exception_pointers, void* frame) {
    uint32_t ld5000_filter0;
    uint32_t ld5004_filter1;
    uint32_t ld5008_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5000_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5004_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5000_filter0)));
    ld5008_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5004_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0xC)))) = ld5008_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5008_filter2 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4201383 */
static uint32_t sub_4014C0_seh_filter_4201383(void* exception_pointers, void* frame) {
    uint32_t ld5171_filter0;
    uint32_t ld5175_filter1;
    uint32_t ld5179_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5171_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5175_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5171_filter0)));
    ld5179_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5175_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 8)))) = ld5179_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5179_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4201442 */
static uint32_t sub_4014C0_seh_filter_4201442(void* exception_pointers, void* frame) {
    uint32_t ld5232_filter0;
    uint32_t ld5236_filter1;
    uint32_t ld5240_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5232_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5236_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5232_filter0)));
    ld5240_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5236_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 4)))) = ld5240_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5240_filter2 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4201646 */
static uint32_t sub_4014C0_seh_filter_4201646(void* exception_pointers, void* frame) {
    uint32_t ld5423_filter0;
    uint32_t ld5427_filter1;
    uint32_t ld5431_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5423_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5427_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5423_filter0)));
    ld5431_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5427_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116)))) = ld5431_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5431_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4203358 */
static uint32_t sub_4014C0_seh_filter_4203358(void* exception_pointers, void* frame) {
    uint32_t registration_source_frame7115_filter2;
    uint32_t add7116_filter1;
    uint32_t ld7127_filter0;
    uint32_t call7138_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value4, 4);
    }
    registration_source_frame7115_filter2 = (uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116;
    add7116_filter1 = registration_source_frame7115_filter2 + 0x6C;
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -228) - 4)) = add7116_filter1;
    ld7127_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((registration_source_frame7115_filter2 + -20))));
    *(uint32_t *)((void*)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -228) - 4) - 4)) = ld7127_filter0;
    call7138_filter3 = sub_401360(ld7127_filter0, add7116_filter1);
    return call7138_filter3;
}

/* sub_4014C0.seh_filter.4203535 */
static uint32_t sub_4014C0_seh_filter_4203535(void* exception_pointers, void* frame) {
    uint32_t ld7275_filter0;
    uint32_t ld7279_filter1;
    uint32_t ld7283_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld7275_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld7279_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld7275_filter0)));
    ld7283_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld7279_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -28)))) = ld7283_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld7283_filter2 - -1073741675 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4207588 */
static uint32_t sub_4014C0_seh_filter_4207588(void* exception_pointers, void* frame) {
    uint32_t ld10764_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld10764_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld10764_filter0;
}

/* sub_4014C0.seh_filter.4207939 */
static uint32_t sub_4014C0_seh_filter_4207939(void* exception_pointers, void* frame) {
    uint32_t ld11117_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11117_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld11117_filter0;
}

/* sub_4014C0.seh_filter.4207988 */
static uint32_t sub_4014C0_seh_filter_4207988(void* exception_pointers, void* frame) {
    uint32_t ld11190_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11190_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return (ld11190_filter0 + -3);
}

/* sub_403CE0.seh_filter.4209998 */
static uint32_t sub_403CE0_seh_filter_4209998(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld144_filter1;
    uint32_t ld152_filter2;
    uint32_t call155_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value4, 4);
    }
    ld144_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld144_filter1 + 1);
    ld152_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld152_filter2 != 1) {
        return 0;
    }
    call155_filter3 = sub_403CC0();
    return call155_filter3;
}

/* sub_403D90.seh_filter.4210178 */
static uint32_t sub_403D90_seh_filter_4210178(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld135_filter1;
    uint32_t ld143_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld135_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld135_filter1 + 2);
    ld143_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld143_filter2 - 2 == 0)) & 0x1))));
}

/* sub_403E40.seh_filter.4210441 */
static uint32_t sub_403E40_seh_filter_4210441(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld253_filter1;
    uint32_t ld261_filter2;
    uint32_t call264_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    ld253_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld253_filter1 + 3);
    ld261_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld261_filter2 != 3) {
        return 0;
    }
    call264_filter3 = sub_403CC0();
    return call264_filter3;
}

/* sub_403F40.seh_filter.4210702 */
static uint32_t sub_403F40_seh_filter_4210702(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld260_filter1;
    uint32_t ld268_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld260_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld260_filter1 + 4);
    ld268_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld268_filter2 - 4 == 0)) & 0x1))));
}

/* sub_404040.seh_filter.4210921 */
static uint32_t sub_404040_seh_filter_4210921(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld205_filter1;
    uint32_t ld213_filter2;
    uint32_t call216_filter3;
    uint32_t EAX_9_04;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value5, 4);
    }
    ld205_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld205_filter1 + 5);
    ld213_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld213_filter2 != 5) {
        EAX_9_04 = 0;
        goto L_bb_20_filter;
    }
    call216_filter3 = sub_403CC0();
    EAX_9_04 = call216_filter3;
L_bb_20_filter:
    return EAX_9_04;
}

/* sub_404120.seh_filter.4211150 */
static uint32_t sub_404120_seh_filter_4211150(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld211_filter1;
    uint32_t ld219_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld211_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld211_filter1 + 6);
    ld219_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld219_filter2 - 6 == 0)) & 0x1))));
}

/* sub_404200.seh_filter.4211340 */
static uint32_t sub_404200_seh_filter_4211340(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld196_filter1;
    uint32_t ld204_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld196_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld196_filter1 + 7);
    ld204_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld204_filter2 - 7 == 0)) & 0x1))));
}

/* sub_404200.seh_filter.4211423 */
static uint32_t sub_404200_seh_filter_4211423(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld263_filter1;
    uint32_t ld271_filter2;
    uint32_t call274_filter3;
    uint32_t EAX_14_04;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value5, 4);
    }
    ld263_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld263_filter1 + 7);
    ld271_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld271_filter2 != 0x1C) {
        EAX_14_04 = 0;
        goto L_bb_25_filter;
    }
    call274_filter3 = sub_403CC0();
    EAX_14_04 = call274_filter3;
L_bb_25_filter:
    return EAX_14_04;
}

/* sub_404320.seh_filter.4211628 */
static uint32_t sub_404320_seh_filter_4211628(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld199_filter1;
    uint32_t ld207_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld199_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld199_filter1 + 8);
    ld207_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld207_filter2 - 8 == 0)) & 0x1))));
}

/* sub_404320.seh_filter.4211716 */
static uint32_t sub_404320_seh_filter_4211716(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld269_filter1;
    uint32_t ld277_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld269_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld269_filter1 + 8);
    ld277_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld277_filter2 - 0x20 == 0)) & 0x1))));
}

/* sub_404440.seh_filter.4211916 */
static uint32_t sub_404440_seh_filter_4211916(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld197_filter1;
    uint32_t ld205_filter2;
    uint32_t call208_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value4, 4);
    }
    ld197_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld197_filter1 + 9);
    ld205_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld205_filter2 != 9) {
        return 0;
    }
    call208_filter3 = sub_403CC0();
    return call208_filter3;
}

/* sub_404440.seh_filter.4212002 */
static uint32_t sub_404440_seh_filter_4212002(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld264_filter1;
    uint32_t ld272_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld264_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld264_filter1 + 9);
    ld272_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld272_filter2 - 0x24 == 0)) & 0x1))));
}

/* sub_404560.seh_filter.4212209 */
static uint32_t sub_404560_seh_filter_4212209(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld208_filter1;
    uint32_t ld216_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld208_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld208_filter1 + 10);
    ld216_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld216_filter2 - 10 == 0)) & 0x1))));
}

/* sub_404560.seh_filter.4212292 */
static uint32_t sub_404560_seh_filter_4212292(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld275_filter1;
    uint32_t ld283_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld275_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld275_filter1 + 10);
    ld283_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld283_filter2 - 0x28 == 0)) & 0x1))));
}

/* sub_404B10.seh_filter.4213611 */
static uint32_t sub_404B10_seh_filter_4213611(void* exception_pointers, void* frame) {
    uint32_t call291_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x58U)), &memory_value1, 4);
    }
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x70U)))) + -44) - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E0U);
    call291_filter0 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E0U));
    return 1;
}

/* sub_404DA0.seh_filter.4214301 */
static uint32_t sub_404DA0_seh_filter_4214301(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld111_filter1;
    uint32_t call118_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld111_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld111_filter1 + 1);
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x30U)))) + -40) - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C4U);
    call118_filter2 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C4U));
    return 0;
}

/* sub_4053C0.seh_filter.4215891 */
static uint32_t sub_4053C0_seh_filter_4215891(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld105_filter1;
    uint32_t ld113_filter2;
    uint32_t ld118_filter3;
    uint32_t ld122_filter4;
    uint32_t EAX_7_05;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value6 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value6, 4);
    }
    ld105_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld105_filter1 + 1);
    ld113_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld113_filter2 != 1) {
        EAX_7_05 = 0;
        goto L_bb_18_filter;
    }
    ld118_filter3 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x30U)))) + -4) + -28))));
    ld122_filter4 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld118_filter3)));
    EAX_7_05 = ld122_filter4;
L_bb_18_filter:
    return EAX_7_05;
}

/* sub_4053C0.seh_filter.4215923 */
static uint32_t sub_4053C0_seh_filter_4215923(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld126_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value2, 4);
    }
    ld126_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld126_filter1 + 1);
    return 1;
}

/* sub_4053C0.seh_filter.4215956 */
static uint32_t sub_4053C0_seh_filter_4215956(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld150_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value2, 4);
    }
    ld150_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld150_filter1 + 1);
    return 0;
}

/* sub_4053C0.seh_filter.4215976 */
static uint32_t sub_4053C0_seh_filter_4215976(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld158_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value2, 4);
    }
    ld158_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld158_filter1 + 1);
    return 0;
}

/* sub_405850.seh_filter.4217299 */
static uint32_t sub_405850_seh_filter_4217299(void* exception_pointers, void* frame);

/* sub_405BE0.seh_filter.4217986 */
static uint32_t sub_405BE0_seh_filter_4217986(void* exception_pointers, void* frame);


uint8_t unk_400000[46872]={
#include "image.inc"
};
int _fltused;
void mainCRTStartup(void) { *(uint32_t*)(unk_400000+28860)=(uint32_t)&_controlfp_s; printf("enter\n");fflush(0);unsigned val=sub_4014C0();printf("done %x\n",val);fflush(0);ExitProcess(0); }
