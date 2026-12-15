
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

/* SIMD numerical bits and MXCSR complete in one instruction. */
static inline uint64_t neverd_x86_addsd_bits64_state_value(uint64_t left_bits, uint64_t right_bits, void *state_address) {
    uint32_t state; __builtin_memcpy(&state, state_address, 4);
    double value;
    __builtin_memcpy(&value, &left_bits, 8);
    double right;
    __builtin_memcpy(&right, &right_bits, 8);
    __asm__ volatile("ldmxcsr %1\n\taddsd %2,%0\n\tstmxcsr %1"
        : "+x"(value), "+m"(state) : "x"(right) : "memory");
    uint64_t result;
    __builtin_memcpy(&result, &value, 8);
    __builtin_memcpy(state_address, &state, 4);
    return result;
}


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
    uint64_t call0;
    uint32_t v1;
    double v2;
    double fp_value3;
    uint64_t v4;
    uint32_t fp_state5;
    uint64_t call226;
    double v7;
    long double x87_extend8;
    uint32_t mxcsr_state179;
    uint32_t mxcsr_state1510;
    uint32_t mxcsr_state11;

    call0 = _libm_sse2_log_precise((__uint128_t)((uint64_t)((((uint64_t)((uint64_t)((uint32_t)(arg1)) << 0x20)) | (uint64_t)((uint32_t)(arg0))))));
    __asm__ volatile("stmxcsr (%0)" :: "r"(&mxcsr_state11) : "memory");
    v1 = mxcsr_state11;
    v2 = 0;
    { uint64_t bitcast_source12 = call0;
        __builtin_memcpy(&v2, &bitcast_source12, 8);
    }
    mxcsr_state1510 = v1;
    fp_value3 = __builtin_bit_cast(double, neverd_x86_addsd_bits64_state_value(__builtin_bit_cast(uint64_t, v2), __builtin_bit_cast(uint64_t, v2), (void*)&mxcsr_state1510));
    v4 = 0;
    { double bitcast_source13 = fp_value3;
        __builtin_memcpy(&v4, &bitcast_source13, 8);
    }
    fp_state5 = mxcsr_state1510;
    mxcsr_state179 = fp_state5;
    __asm__ volatile("ldmxcsr (%0)" :: "r"(&mxcsr_state179) : "memory");
    call226 = _libm_sse2_exp_precise((__uint128_t)((uint64_t)(v4)));
    v7 = 0;
    { uint64_t bitcast_source14 = call226;
        __builtin_memcpy(&v7, &bitcast_source14, 8);
    }
    x87_extend8 = neverd_x87_extend64(v7);
    return (double)x87_extend8;
}

uint32_t sub_401040(uint32_t arg0, uint32_t arg1) {
    uint32_t atomic_old0;

    atomic_old0 = ({ uint32_t neverd_atomic_value = (uint32_t)(uintptr_t)(arg1); __asm__ __volatile__("lock xaddl %0, (%1)" : "+r"(neverd_atomic_value) : "r"((uint32_t)(uintptr_t)((void*)arg0)) : "memory", "cc"); neverd_atomic_value; });
    return (atomic_old0 + arg1);
}

uint32_t sub_401060();

uint32_t sub_401070(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);

uint32_t sub_4010A0(uint32_t arg0, uint32_t arg1, uint32_t arg2) {

    RaiseException(-1073741675, 0, 0, 0);
    *(uint32_t *)((void*)arg2) = (arg1 + arg0);
    return arg2;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4010C0, 0x401130) */
void sub_4010C0(uint32_t arg0, uint32_t arg1) {
    uint32_t var_m30;
    uint32_t var_m20;

L_frame_setup:
    __try {
        var_m20 = 1;
        var_m30 = arg0;
        sub_4013E0(arg0);
L_bb_2_seh_cont:
        var_m20 = 0;
    } __finally {
        if (AbnormalTermination()) {
            *(uint32_t *)((void*)arg1) = (((unsigned)var_m20 == 0) ? 100 : 99);
        }
    }
    *(uint32_t *)((void*)arg1) = (((unsigned)var_m20 == 0) ? 100 : 99);
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401130, 0x4011A5) */
void sub_401130(uint32_t arg0, uint32_t arg1, uint32_t arg2) {
    uint32_t var_m38;
    uint32_t var_m34;
    uint32_t var_m30;
    uint32_t var_m20;

L_frame_setup:
    __try {
        var_m20 = 1;
        var_m30 = 0;
        var_m34 = arg1;
        var_m38 = arg0;
        sub_401400(arg0, arg1, 0);
L_bb_2_seh_cont:
        var_m20 = 0;
    } __finally {
        if (AbnormalTermination()) {
            *(uint32_t *)((void*)arg2) = (((unsigned)var_m20 == 0) ? 100 : 99);
        }
    }
    *(uint32_t *)((void*)arg2) = (((unsigned)var_m20 == 0) ? 100 : 99);
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4011B0, 0x401237) */
uint32_t sub_4011B0(uint32_t arg0, uint32_t arg1) {
    void* memptr600;
    uint32_t ld611;
    uint32_t ld812;
    uint32_t ld863;
    uint32_t ld914;
    uint32_t ld104_normal6;
    void* memptr1117;
    void* memptr1038;
    uint32_t var_m38;
    uint32_t var_m34;
    uint32_t var_m30;
    uint32_t var_m2C;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            memptr600 = (void*)arg1;
            ld611 = *((uint32_t volatile*)(memptr600));
            *(uint32_t*)memptr600 = (ld611 + 1);
            var_m2C = 0;
            var_m30 = 0;
            var_m34 = 0;
            var_m38 = -1073741675;
            ld812 = *((uint32_t volatile*)(&var_m34));
            ld863 = *((uint32_t volatile*)(&var_m30));
            ld914 = *((uint32_t volatile*)(&var_m2C));
            RaiseException(-1073741675, ld812, ld863, (const uintptr_t *)(uintptr_t)(ld914));
            neverd_seh_normal = 1;
            goto L_bb_6_normal;
        } __finally {
            if (!neverd_seh_normal) {
                memptr1038 = (void*)arg1;
                *(uint32_t *)memptr1038 += 1;
            }
        }
L_bb_6_normal:
        neverd_seh_normal = 0;
        ld104_normal6 = *((uint32_t volatile*)(memptr600));
        *(uint32_t*)memptr600 = (ld104_normal6 + 1);
        neverd_seh_normal = 1;
        goto L_bb_8_normal;
    } __finally {
        if (!neverd_seh_normal) {
            memptr1117 = (void*)arg1;
            *(uint32_t *)memptr1117 += 1;
            _longjmpex((int32_t *)(uintptr_t)(arg0), 1);
            __builtin_unreachable();
        }
    }
L_bb_8_normal:
    *(uint32_t *)memptr600 += 1;
    _longjmpex((int32_t *)(uintptr_t)(arg0), 1);
    __builtin_unreachable();
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401240, 0x4012E0) */
void sub_401240(uint32_t arg0, uint32_t arg1) {
    void* memptr137_sink83;
    uint32_t ld174_local_unwind4;
    void* memptr1375;
    uint32_t ld1386;
    void* memptr1737;
    uint32_t arg0_filter8;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m2C;
        uint8_t gap8[120];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter8 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m2C = arg0;
            sub_4013E0(arg0);
            neverd_seh_normal = 1;
            goto L_bb_12_normal;
        } __except ((int32_t)sub_401240_seh_filter_4199075((void *)GetExceptionInformation(), &arg0_filter8, &frame0)) {
            neverd_seh_normal = 1;
            goto L_bb_9;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr1737 = (void*)arg1;
            *(uint32_t *)memptr1737 += 1;
        }
    }
L_bb_12_normal:
    memptr137_sink83 = (void*)arg1;
    goto L_common_ret;
L_common_ret:
    ld174_local_unwind4 = *(uint32_t *)memptr137_sink83;
    *(uint32_t *)memptr137_sink83 = (ld174_local_unwind4 + 1);
    return;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        memptr1375 = (void*)arg1;
        ld1386 = *((uint32_t volatile*)(memptr1375));
        *(uint32_t*)memptr1375 = (ld1386 + 1);
        memptr137_sink83 = memptr1375;
        neverd_seh_normal = 1;
        goto L_common_ret;
    } __finally {
        if (!neverd_seh_normal) {
            memptr1737 = (void*)arg1;
            *(uint32_t *)memptr1737 += 1;
        }
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4012E0, 0x401359) */
void sub_4012E0(uint32_t arg0) {
    void* memptr777;
    uint32_t ld780;
    uint32_t ld981;
    uint32_t ld1032;
    uint32_t ld1083;
    void* memptr1379;
    void* memptr14710;
    uint32_t arg0_filter11;
    _Alignas(16) struct {
        uint8_t gap0[8];
        uint32_t var_m38;
        uint32_t var_m34;
        uint32_t var_m30;
        uint32_t var_m2C;
        uint8_t gap18[120];
    } frame0;

L_frame_setup:
    arg0_filter11 = arg0;
    __try {
        memptr777 = (void*)arg0;
        ld780 = *((uint32_t volatile*)(memptr777));
        *(uint32_t*)memptr777 = (ld780 + 5);
        frame0.var_m2C = 0;
        frame0.var_m30 = 0;
        frame0.var_m34 = 0;
        frame0.var_m38 = -1073741675;
        ld981 = *((uint32_t volatile*)(&frame0.var_m34));
        ld1032 = *((uint32_t volatile*)(&frame0.var_m30));
        ld1083 = *((uint32_t volatile*)(&frame0.var_m2C));
        RaiseException(-1073741675, ld981, ld1032, (const uintptr_t *)(uintptr_t)(ld1083));
L_bb_2_seh_cont:
    } __except ((int32_t)sub_4012E0_seh_filter_4199206((void *)GetExceptionInformation(), &arg0_filter11, &frame0)) {
L_bb_4:
        memptr1379 = (void*)arg0;
        *(uint32_t *)memptr1379 += 7;
        goto L_bb_5;
    }
L_bb_5:
    memptr14710 = (void*)arg0;
    *(uint32_t *)memptr14710 += 9;
    return;
}

uint32_t sub_401360(uint32_t arg0, uint32_t arg1) {
    uint32_t ld0;
    uint32_t ld211;
    uint8_t ld252;
    uint32_t _sink3;
    uint32_t common_ret_op4;
    void* memptr385;
    uint32_t ld396;

    ld0 = *(uint32_t *)((void*)arg0);
    ld211 = *(uint32_t *)((void*)ld0);
    if ((unsigned)ld211 == (unsigned)-1073741823) {
        goto L_bb_1;
    } else {
        _sink3 = 0xD;
        common_ret_op4 = 0;
        goto L_common_ret;
    }
L_bb_1:
    ld252 = *(uint8_t *)((void*)(ld0 + 4));
    if ((uint8_t)(((ld252 & 0x10))) == (uint8_t)(0)) {
        _sink3 = 0xB;
        common_ret_op4 = 1;
        goto L_common_ret;
    } else {
        _sink3 = 0xD;
        common_ret_op4 = 0;
        goto L_common_ret;
    }
L_common_ret:
    memptr385 = (void*)arg1;
    ld396 = *(uint32_t *)memptr385;
    *(uint32_t *)memptr385 = (ld396 + _sink3);
    return common_ret_op4;
}

uint32_t sub_401390(uint32_t arg0, uint32_t arg1) {
    uint32_t ld0;
    uint32_t ld451;
    uint8_t ld502;
    void* memptr553;
    uint32_t _sink5;
    uint32_t common_ret_op6;
    void* memptr1207;
    uint32_t ld1218;
    uint8_t ld1119;

    ld0 = *(uint32_t *)((void*)arg0);
    ld451 = *(uint32_t *)((void*)ld0);
    switch ((uint32_t)(ld451)) {
    case 3221225621ULL: {
        goto L_bb_1;
    }
    case 3221225473ULL: {
        goto L_bb_5;
    }
    default: {
        _sink5 = 0x17;
        common_ret_op6 = 1;
        goto L_common_ret;
    }
    }
L_bb_1:
    ld502 = *(uint8_t *)((void*)(ld0 + 4));
    if ((uint8_t)(((ld502 & 0x10))) == (uint8_t)(0)) {
        goto L_bb_2;
    } else {
        _sink5 = 0x17;
        common_ret_op6 = 1;
        goto L_common_ret;
    }
L_bb_2:
    memptr553 = (void*)arg1;
    *(uint32_t *)memptr553 += 0x11;
    RaiseException(-1073741823, 0, 0, 0);
    _sink5 = 0x17;
    common_ret_op6 = 1;
L_common_ret:
    memptr1207 = (void*)arg1;
    ld1218 = *(uint32_t *)memptr1207;
    *(uint32_t *)memptr1207 = (ld1218 + _sink5);
    return common_ret_op6;
L_bb_5:
    ld1119 = *(uint8_t *)((void*)(ld0 + 4));
    _sink5 = (((uint8_t)(((ld1119 & 0x10))) == (uint8_t)(0)) ? 0x17 : 0x13);
    common_ret_op6 = (uint32_t)(((uint8_t)(((uint8_t)(((ld1119 & 0x10))) == (uint8_t)(0))) & 0x1));
    goto L_common_ret;
}

void sub_4013E0(uint32_t arg0) {
    RaiseException(arg0, 0, 0, 0);
    return;
}

uint32_t sub_401400(uint32_t arg0, uint32_t arg1, uint32_t arg2) {
    uint32_t common_ret_op0;
    void* memptr351;
    uint32_t ld2;
    uint32_t call3;
    uint32_t add394;
    uint32_t ld575;
    void* memptr606;
    uint32_t ld617;

    if (!((uint32_t)((uint8_t)(arg2)))) {
        goto L_bb_2;
    }
    memptr351 = (void*)arg0;
    ld2 = *(uint32_t *)memptr351;
    call3 = sub_401040(arg1, 0);
    add394 = call3 + ld2;
    *(uint32_t *)memptr351 = add394;
    common_ret_op0 = add394;
L_common_ret:
    return common_ret_op0;
L_bb_2:
    ld575 = *(uint32_t *)((void*)arg1);
    memptr606 = (void*)arg0;
    ld617 = *(uint32_t *)memptr606;
    *(uint32_t *)memptr606 = (ld617 + ld575);
    common_ret_op0 = arg0;
    goto L_common_ret;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401440, 0x4014B4) */
void sub_401440(uint32_t arg0) {
    void* memptr650;
    uint32_t ld661;
    uint32_t ld73_normal2;
    void* memptr108_local_unwind3;
    void* memptr1084;
    void* memptr725;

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
            memptr650 = (void*)arg0;
            ld661 = *((uint32_t volatile*)(memptr650));
            *(uint32_t*)memptr650 = (ld661 + 1);
            neverd_seh_normal = 1;
            goto L_bb_5_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup6:
                memptr725 = (void*)arg0;
                *(uint32_t *)memptr725 += 1;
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
L_bb_5_normal:
        neverd_seh_normal = 0;
        ld73_normal2 = *((uint32_t volatile*)(memptr650));
        *(uint32_t*)memptr650 = (ld73_normal2 + 1);
        neverd_seh_normal = 1;
        goto L_bb_10_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            memptr1084 = (void*)arg0;
            *(uint32_t *)memptr1084 += 1;
        }
    }
L_bb_10_local_unwind:
    memptr108_local_unwind3 = (void*)arg0;
    *(uint32_t *)memptr108_local_unwind3 += 1;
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
    uint8_t ESI_87_062_known63 = 0;
    uint8_t ESI_89_064_known65 = 0;
    uint8_t ESI_92_066_known67 = 0;
    uint8_t zext1216268_known69 = 0;
    uint8_t zext1216870_known71 = 0;
    uint8_t zext12227_normal72_known73 = 0;
    uint8_t zext12233_normal74_known75 = 0;
    uint8_t ESI_95_076_known77 = 0;
    uint8_t zext1232878_known79 = 0;
    uint8_t zext1233580_known81 = 0;
    uint8_t zext12397_normal82_known83 = 0;
    uint8_t zext12404_normal84_known85 = 0;
    uint32_t call86;
    uint32_t call355887;
    uint32_t ld3625_normal88;
    uint32_t ld360089;
    uint32_t call361190;
    uint32_t call364391;
    uint32_t call365692;
    uint32_t add368993;
    uint32_t EAX_18_094;
    uint32_t call370995;
    uint32_t call372296;
    uint32_t call373597;
    uint32_t ld376998;
    uint32_t ld377499;
    uint32_t ld3779100;
    uint32_t ld3802102;
    uint32_t sub3816103;
    uint32_t EAX_28_0104;
    uint32_t call3836105;
    uint32_t call3849106;
    uint32_t call3862107;
    uint32_t ld3896108;
    uint32_t ld3901109;
    uint32_t ld3906110;
    uint32_t ld3931112;
    uint32_t add3945113;
    uint32_t EAX_38_0114;
    uint32_t call3965115;
    uint32_t call3978116;
    uint32_t call3991117;
    uint32_t ld4015118;
    uint32_t ld4019119;
    uint32_t add4020120;
    uint32_t add4039121;
    uint32_t EAX_49_0122;
    uint32_t call4059123;
    uint32_t call4072124;
    uint32_t call4085125;
    uint32_t ld4123126;
    uint32_t ld4128127;
    uint32_t ld4133128;
    uint32_t ld4177_normal130;
    uint32_t ld4183_normal131;
    uint32_t ld4171132;
    uint32_t ld4208133;
    uint32_t EAX_63_0134;
    uint32_t call4230135;
    uint32_t call4243136;
    uint32_t call4256137;
    uint32_t ld4284138;
    uint32_t ld4288139;
    uint32_t ld4319_normal140;
    uint32_t ld4325_normal141;
    uint32_t ld4313142;
    uint32_t ld4350143;
    uint32_t EAX_79_0144;
    uint32_t call4372145;
    uint32_t call4385146;
    uint32_t call4398147;
    uint32_t ld4436149;
    uint32_t add4468150;
    uint32_t EAX_92_0151;
    uint32_t call4488152;
    uint32_t call4501153;
    uint32_t call4514154;
    uint32_t ld4566156;
    uint32_t add4599157;
    uint32_t EAX_106_0158;
    uint32_t call4619159;
    uint32_t call4632160;
    uint32_t call4645161;
    uint32_t ld4690163;
    uint32_t sub4723164;
    uint32_t EAX_120_0165;
    uint32_t call4743166;
    uint32_t call4756167;
    uint32_t call4769168;
    uint32_t ld4822170;
    uint32_t sub4855171;
    uint32_t EAX_134_0172;
    uint32_t call4875173;
    uint32_t call4888174;
    uint32_t call4901175;
    uint32_t ld4935177;
    uint32_t ld4996179;
    uint32_t ld5030180;
    uint32_t call5044181;
    uint32_t call5057182;
    uint32_t add5073183;
    uint32_t EAX_157_0184;
    uint32_t EAX_158_0185;
    uint32_t call5093186;
    uint32_t call5106187;
    uint32_t call5119188;
    uint32_t ld5167190;
    uint32_t ld5228192;
    uint32_t ld5263193;
    uint32_t call5277194;
    uint32_t call5290195;
    uint32_t add5306196;
    uint32_t EAX_182_0197;
    uint32_t EAX_183_0198;
    uint32_t call5326199;
    uint32_t call5339200;
    uint32_t call5352201;
    uint32_t ld5395203;
    uint32_t EAX_191_0204;
    uint32_t call5410205;
    uint32_t ld5452206;
    uint32_t ld5476207;
    uint32_t call5493208;
    uint32_t call5506209;
    uint32_t ld5540_normal210;
    uint32_t EBP_51_0211;
    uint32_t sub5549212;
    uint32_t ld5567213;
    uint32_t call5581214;
    uint32_t call5607215;
    uint32_t call5620216;
    uint32_t ld5739_normal218;
    uint32_t ld5679219;
    uint32_t call5692220;
    uint32_t ld5709221;
    uint32_t ld5739_local_unwind222;
    uint32_t ld5733223;
    uint32_t call5763224;
    uint32_t call5776225;
    uint32_t ld5811_normal226;
    uint32_t EBP_57_0227;
    uint32_t add5819228;
    uint32_t ld5834229;
    uint32_t sub5841230;
    uint32_t call5848231;
    uint32_t call5874232;
    uint32_t call5887233;
    uint32_t add5908234;
    uint32_t ld5946236;
    uint32_t call5959237;
    uint32_t call5985238;
    uint32_t call5998239;
    uint32_t add6019240;
    uint32_t ld6054242;
    uint32_t call6067243;
    uint32_t call6099244;
    uint32_t call6112245;
    uint32_t add6127246;
    uint32_t call6145247;
    uint32_t add6169248;
    uint32_t call6188249;
    uint32_t call6201250;
    uint32_t call6214251;
    uint32_t add6229252;
    uint32_t call6247253;
    uint32_t add6271254;
    uint32_t call6290255;
    uint32_t call6303256;
    uint32_t call6316257;
    uint32_t add6333258;
    uint32_t ld6367260;
    uint32_t add6424_normal261;
    uint32_t ld6388262;
    uint32_t call6401263;
    uint32_t call6440264;
    uint32_t call6453265;
    uint32_t add6468266;
    uint32_t call6486267;
    uint32_t add6510268;
    uint32_t add6522269;
    uint32_t EAX_311_0270;
    uint32_t call6542271;
    uint32_t call6555272;
    uint32_t call6568273;
    uint32_t call6600274;
    uint32_t ld6619275;
    uint32_t ld6647276;
    uint32_t ld6652277;
    uint32_t ld6657278;
    uint32_t ld6702_normal280;
    uint32_t ld12946_normal281;
    uint32_t add6729282;
    uint32_t add6741283;
    uint32_t EAX_330_0284;
    uint32_t call6761285;
    uint32_t call6774286;
    uint32_t call6787287;
    uint32_t call6819288;
    uint32_t add6869289;
    uint32_t add6881290;
    uint32_t EAX_349_0291;
    uint32_t call6901292;
    uint32_t call6914293;
    uint32_t call6927294;
    uint32_t call6959295;
    uint32_t add7009296;
    uint32_t add7021297;
    uint32_t EAX_365_0298;
    uint32_t call7041299;
    uint32_t call7054300;
    uint32_t call7067301;
    uint32_t ld7087302;
    uint32_t ld7153304;
    uint32_t ld7166305;
    uint32_t add7173306;
    uint32_t EAX_383_0307;
    uint32_t call7193308;
    uint32_t call7206309;
    uint32_t call7219310;
    uint32_t ld7271312;
    uint32_t add7304313;
    uint32_t EAX_397_0314;
    uint32_t call7324315;
    uint32_t call7337316;
    uint32_t call7350317;
    uint32_t call7363318;
    uint32_t call7376319;
    uint8_t DL_194_0_low320;
    uint32_t EDX_194_0321;
    uint32_t ECX_205_0322;
    uint32_t EAX_405_0323;
    uint32_t ld7404324;
    uint32_t add7405325;
    uint32_t ld7416326;
    uint32_t ld7423327;
    uint32_t ECX_222_0328;
    uint32_t EAX_430_0329;
    uint32_t add7426330;
    uint32_t ECX_223_0331;
    uint32_t EAX_432_0332;
    uint32_t add7431333;
    uint32_t call7447334;
    uint32_t call7460335;
    uint32_t call7473336;
    uint8_t CL_201_0_low337;
    uint32_t ECX_211_0338;
    uint32_t ESI_31_0339;
    uint32_t EAX_413_0340;
    uint32_t ld7516341;
    uint32_t add7541342;
    uint32_t EAX_421_0343;
    uint32_t add7548344;
    uint32_t call7583345;
    uint32_t call7596346;
    uint32_t call7609347;
    uint8_t DL_211_0_low348;
    uint32_t EDX_211_0349;
    uint32_t ECX_225_0350;
    uint32_t EAX_435_0351;
    uint32_t ld7639352;
    uint32_t add7640353;
    uint32_t ld7651354;
    uint32_t add7652355;
    uint32_t ld7663356;
    uint32_t ECX_243_0357;
    uint32_t EAX_463_0358;
    uint32_t add7667359;
    uint32_t ld7677360;
    uint32_t ld7684361;
    uint32_t ECX_245_0362;
    uint32_t EAX_468_0363;
    uint32_t add7687364;
    uint32_t ECX_246_0365;
    uint32_t EAX_470_0366;
    uint32_t add7692367;
    uint32_t call7708368;
    uint32_t call7721369;
    uint32_t call7734370;
    uint8_t CL_221_0_low371;
    uint32_t ECX_231_0372;
    uint32_t ESI_38_0373;
    uint32_t EAX_443_0374;
    uint32_t ld7837_local_unwind375;
    uint32_t ld7843_local_unwind376;
    uint32_t ld7777377;
    uint32_t ld7837_normal378;
    uint32_t ld7843_normal379;
    uint32_t ld7801380;
    uint32_t add7823381;
    uint32_t EAX_454_0382;
    uint32_t add7830383;
    uint32_t call7884384;
    uint32_t call7897385;
    uint32_t call7910386;
    uint8_t DL_230_0_low387;
    uint32_t EDX_230_0388;
    uint32_t ECX_248_0389;
    uint32_t EAX_475_0390;
    uint32_t ld7964_normal391;
    uint32_t ld7970_normal392;
    uint32_t EAX_485_0393;
    uint32_t t56_201_0394;
    uint32_t add7974395;
    uint32_t call7990396;
    uint32_t call8003397;
    uint32_t call8016398;
    uint8_t CL_247_0_low399;
    uint32_t ECX_257_0400;
    uint32_t ESI_47_0401;
    uint32_t EAX_486_0402;
    uint32_t ld8065_normal403;
    uint32_t ld8071_normal404;
    uint32_t t56_204_0405;
    uint32_t EBP_100_0406;
    uint32_t ld8097407;
    uint32_t add8112408;
    uint32_t call8127409;
    uint32_t call8140410;
    uint32_t call8153411;
    uint8_t DL_245_0_low412;
    uint32_t EDX_245_0413;
    uint32_t ECX_266_0414;
    uint32_t EAX_502_0415;
    uint32_t ld8228_normal416;
    uint32_t ld8234_normal417;
    uint32_t ld8206418;
    uint32_t ld8247_normal419;
    uint32_t ld8253_normal420;
    uint32_t EAX_517_0421;
    uint32_t t56_212_0422;
    uint32_t add8256423;
    uint32_t call8271424;
    uint32_t call8284425;
    uint32_t call8297426;
    uint8_t DL_254_0_low427;
    uint32_t EDX_254_0428;
    uint32_t ECX_277_0429;
    uint32_t ESI_52_0430;
    uint32_t EAX_518_0431;
    uint32_t ld8330432;
    uint32_t EAX_521_0433;
    uint32_t call8343434;
    uint32_t add8353435;
    uint32_t ld8366436;
    uint32_t ld8373437;
    uint32_t ECX_295_0438;
    uint32_t EAX_544_0439;
    uint32_t add8374440;
    uint32_t add8375441;
    uint32_t call8380442;
    uint32_t call8393443;
    uint8_t DL_260_0_low444;
    uint32_t EDX_260_0445;
    uint32_t ECX_283_0446;
    uint32_t ESI_54_0447;
    uint32_t EAX_527_0448;
    uint32_t ld8441449;
    uint32_t EAX_535_0450;
    uint32_t call8455451;
    uint32_t add8499452;
    uint32_t add8500453;
    uint32_t call8524454;
    uint32_t call8537455;
    uint8_t DL_272_0_low456;
    uint32_t EDX_272_0457;
    uint32_t ECX_298_0458;
    uint32_t EAX_548_0459;
    uint32_t ld8570460;
    uint32_t EAX_551_0461;
    uint32_t call8583462;
    uint32_t add8594463;
    uint32_t ld8605464;
    uint32_t add8606465;
    uint32_t ld8617466;
    uint32_t ECX_317_0467;
    uint32_t EAX_578_0468;
    uint32_t add8620469;
    uint32_t ld8630470;
    uint32_t ld8637471;
    uint32_t ECX_319_0472;
    uint32_t EAX_583_0473;
    uint32_t add8639474;
    uint32_t call8644475;
    uint32_t call8657476;
    uint8_t DL_278_0_low477;
    uint32_t EDX_278_0478;
    uint32_t ECX_304_0479;
    uint32_t ESI_60_0480;
    uint32_t EAX_557_0481;
    uint32_t ld8792_local_unwind482;
    uint32_t ld8798_local_unwind483;
    uint32_t ld8705484;
    uint32_t EAX_568_0485;
    uint32_t call8719486;
    uint32_t ld8792_normal487;
    uint32_t ld8798_normal488;
    uint32_t ld8757489;
    uint32_t add8784490;
    uint32_t add8785491;
    uint32_t call8828492;
    uint32_t call8841493;
    uint32_t ld8876_normal494;
    uint32_t add8877_normal495;
    uint32_t EAX_590_0496;
    uint32_t EBP_116_0497;
    uint32_t add8884498;
    uint32_t sub8891499;
    uint32_t call8898500;
    uint32_t call8911501;
    uint32_t call8924502;
    uint32_t ld8959_normal503;
    uint32_t EBP_117_0504;
    uint32_t ld8985505;
    uint32_t call9000506;
    uint32_t call9026507;
    uint32_t call9039508;
    uint32_t ld9094_normal509;
    uint32_t ld9072510;
    uint32_t ld9107_normal511;
    uint32_t add9108_normal512;
    uint32_t EAX_619_0513;
    uint32_t EBP_121_0514;
    uint32_t add9115515;
    uint32_t sub9122516;
    uint32_t call9129517;
    uint32_t call9142518;
    uint32_t call9155519;
    uint32_t ld9180520;
    uint32_t ld9197521;
    uint32_t ld9203522;
    uint32_t add9204523;
    uint32_t EAX_630_0524;
    uint32_t call9215525;
    uint32_t EAX_632_0526;
    uint32_t call9236527;
    uint32_t call9250528;
    uint32_t ld9270529;
    uint32_t ld9299530;
    uint32_t EAX_640_0531;
    uint32_t call9318532;
    uint32_t EAX_643_0533;
    uint32_t call9339534;
    uint32_t call9352535;
    uint32_t ld9373536;
    uint32_t ld9389537;
    uint32_t ld9397538;
    uint32_t add9398539;
    uint32_t add9405540;
    uint32_t ld9416541;
    uint32_t EAX_659_0542;
    uint32_t add9419543;
    uint32_t EAX_661_0544;
    uint32_t call9429545;
    uint32_t EAX_663_0546;
    uint32_t call9450547;
    uint32_t call9464548;
    uint32_t ld9484549;
    uint32_t ld9518_local_unwind550;
    uint32_t ld9512551;
    uint32_t EAX_671_0552;
    uint32_t call9531553;
    uint32_t EAX_674_0554;
    uint32_t call9565555;
    uint32_t call9578556;
    uint32_t ld9599557;
    uint32_t ld9632_normal558;
    uint32_t add9633_normal559;
    uint32_t EAX_687_0560;
    uint32_t EAX_688_0561;
    uint32_t call9644562;
    uint32_t EAX_690_0563;
    uint32_t call9665564;
    uint32_t call9679565;
    uint32_t ld9699566;
    uint32_t ld9732_normal567;
    uint32_t EBP_139_0568;
    uint32_t ld9758569;
    uint32_t EAX_705_0570;
    uint32_t call9777571;
    uint32_t EAX_707_0572;
    uint32_t call9798573;
    uint32_t call9812574;
    uint32_t ld9832575;
    uint32_t ld9885_normal576;
    uint32_t ld9863577;
    uint32_t ld9898_normal578;
    uint32_t add9899_normal579;
    uint32_t EAX_721_0580;
    uint32_t EAX_722_0581;
    uint32_t call9910582;
    uint32_t EAX_724_0583;
    uint32_t call9931584;
    uint32_t call9945585;
    uint32_t call996613747586;
    uint32_t ld10031_normal587;
    uint32_t ld10003588;
    uint32_t call10016589;
    uint32_t call10050590;
    uint32_t call10063591;
    uint32_t EDI_15_0592;
    uint32_t ESI_65_0593;
    uint32_t call1009713748594;
    uint32_t ld10175_normal595;
    uint32_t ld10133596;
    uint32_t call10146597;
    uint32_t add10157598;
    uint32_t add10164599;
    uint32_t call10194600;
    uint32_t call10207601;
    uint32_t ld10232602;
    uint32_t ld10291_normal603;
    uint32_t ld10263604;
    uint32_t call10276605;
    uint32_t call10310606;
    uint32_t call10323607;
    uint32_t call1034913749608;
    uint32_t ld10412_normal609;
    uint32_t ld10418_normal610;
    uint32_t ld10386611;
    uint32_t call1039313750612;
    uint32_t ESI_70_0613;
    uint32_t ld10481_normal614;
    uint32_t ld10453615;
    uint32_t call10466616;
    uint32_t call10500617;
    uint32_t call10513618;
    uint32_t call1053913751619;
    uint32_t ld10636_normal620;
    uint32_t ld10644_normal621;
    uint32_t ld10577622;
    uint32_t ld10658_normal623;
    uint32_t ld10607624;
    uint32_t call10620625;
    uint32_t call10677626;
    uint32_t call10690627;
    uint32_t ld10725628;
    uint32_t ld10730629;
    uint32_t ld10735630;
    uint32_t ld10760632;
    uint32_t ld10779633;
    uint32_t ld10834_normal634;
    uint32_t ld10804635;
    uint32_t EAX_805_0636;
    uint32_t call10819637;
    uint32_t call10853638;
    uint32_t call10866639;
    uint32_t ld10948_normal640;
    uint32_t ld10979_normal_normal641;
    uint32_t ld10907642;
    uint32_t call10920643;
    uint32_t call11004644;
    uint32_t call11017645;
    uint32_t call11030646;
    uint32_t call11043647;
    uint32_t ld11078648;
    uint32_t ld11083649;
    uint32_t ld11088650;
    uint32_t ld11113652;
    uint32_t ld11128653;
    uint32_t ld11151654;
    uint32_t ld11156655;
    uint32_t ld11161656;
    uint32_t ld11186658;
    uint32_t add11200659;
    uint32_t EAX_837_0660;
    uint32_t EAX_838_0661;
    uint32_t call11220662;
    uint32_t call11233663;
    uint32_t call11246664;
    uint32_t ld11266665;
    uint32_t ld11290666;
    uint32_t ld11295667;
    uint32_t ld11300668;
    uint32_t ld11324670;
    uint32_t add11331671;
    uint32_t EAX_850_0672;
    uint32_t call11351673;
    uint32_t call11364674;
    uint32_t call11377675;
    uint32_t call11390676;
    uint32_t call11403677;
    uint32_t ld11425678;
    uint32_t call11430679;
    uint32_t and11449680;
    uint32_t call11468681;
    void* memptr11487682;
    double call1149713756683;
    double x87_narrow684;
    uint64_t v685;
    void* memptr11519686;
    double call1152913757687;
    double x87_narrow11542688;
    uint64_t v689;
    uint32_t ld11553690;
    uint32_t add11555691;
    uint32_t ld11561692;
    uint32_t EDI_24_0693;
    uint32_t ESI_82_0694;
    uint32_t add11570695;
    uint32_t ld11576696;
    uint32_t EDI_26_0697;
    uint32_t ESI_85_0698;
    uint32_t call11591699;
    uint32_t call11604700;
    uint32_t ld11621701;
    uint32_t call11639702;
    uint32_t call11652703;
    uint32_t ld11694_normal704;
    uint32_t ld11716_normal705;
    uint32_t ld11721_normal706;
    uint32_t ld11726_normal707;
    uint32_t ld11687709;
    uint32_t add11753711;
    uint32_t ESI_87_062;
    uint32_t EAX_884_0712;
    uint32_t call11773713;
    uint32_t call11786714;
    uint32_t call11799715;
    uint32_t ld11833716;
    uint32_t ld11838717;
    uint32_t ld11843718;
    uint32_t ld11885_normal720;
    uint32_t ld11907_normal721;
    uint32_t ld11912_normal722;
    uint32_t ld11917_normal723;
    uint32_t ld11878725;
    uint32_t add11944727;
    uint32_t ESI_89_064;
    uint32_t EAX_896_0728;
    uint32_t call11964729;
    uint32_t call11977730;
    uint32_t call11990731;
    uint32_t ld12029_normal732;
    uint32_t ld12041_normal733;
    uint32_t ld12045_normal734;
    uint32_t ld12051_normal735;
    uint32_t ld12056_normal736;
    uint32_t ld12067_normal737;
    uint32_t ld12023738;
    uint32_t add12081739;
    uint32_t ld12092740;
    uint32_t ESI_92_066;
    uint32_t EAX_913_0741;
    uint32_t call12107742;
    uint32_t call12120743;
    uint32_t call12133744;
    uint32_t ld12157745;
    uint32_t ld12161746;
    uint64_t zext1216268;
    uint32_t ld12165747;
    uint64_t zext1216870;
    uint32_t ld12176748;
    uint32_t ld12209_normal749;
    uint32_t ld12221_normal750;
    uint32_t ld12225_normal751;
    uint64_t zext12227_normal72;
    uint32_t ld12230_normal752;
    uint64_t zext12233_normal74;
    uint32_t ld12241_normal753;
    uint32_t ld12197754;
    uint32_t add12255755;
    uint32_t ld12266756;
    uint32_t ESI_95_076;
    uint32_t EAX_933_0757;
    uint32_t call12281758;
    uint32_t call12294759;
    uint32_t call12307760;
    uint32_t ld12323761;
    uint32_t ld12327762;
    uint64_t zext1232878;
    uint32_t ld12331763;
    uint64_t zext1233580;
    uint32_t ld12379_normal764;
    uint32_t ld12391_normal765;
    uint32_t ld12395_normal766;
    uint64_t zext12397_normal82;
    uint32_t ld12400_normal767;
    uint64_t zext12404_normal84;
    uint32_t ld12413_normal_normal768;
    uint32_t ld12419_normal_normal769;
    uint32_t ld12353770;
    uint32_t add12440771;
    uint32_t EAX_954_0772;
    uint32_t call12460773;
    uint32_t call12473774;
    uint32_t call12486775;
    uint32_t ld12513776;
    uint32_t ld12518777;
    uint32_t ld12523778;
    uint32_t ld12577_normal780;
    uint32_t ld12599_normal781;
    uint32_t ld12604_normal782;
    uint32_t ld12609_normal783;
    uint32_t ld12634_normal_normal785;
    uint32_t ld12557786;
    uint32_t add12655787;
    uint32_t EAX_973_0788;
    uint32_t call12675789;
    uint32_t call12688790;
    uint32_t call12699791;
    uint32_t call12709792;
    uint32_t call12721793;
    uint32_t ld12761794;
    uint32_t add12772795;
    uint32_t ld12787796;
    uint32_t ld12810_normal797;
    uint32_t ld12852798;
    uint32_t ld12874799;
    uint32_t ld12879800;
    uint32_t ld12884801;
    uint32_t ld12920_normal803;
    uint32_t ld12971804;
    uint32_t EBP_201_0806;
    uint32_t ESP_912_0807;
    uint32_t ld13013808;
    uint32_t add13021809;
    uint32_t sub13023810;
    uint32_t add13027811;
    uint32_t call1304013766812;
    uint32_t ld3625813;
    uint32_t ld12810814;
    uint32_t add6424815;
    uint32_t ld7964816;
    uint32_t ld7970817;
    uint32_t ld8247818;
    uint32_t ld8253819;
    uint32_t ld8876820;
    uint32_t add8877821;
    uint32_t ld9107822;
    uint32_t add9108823;
    uint32_t ld9632824;
    uint32_t add9633825;
    uint32_t ld9898826;
    uint32_t add9899827;
    uint32_t ld10031828;
    uint32_t ld10175829;
    uint32_t ld10291830;
    uint32_t ld10481831;
    uint32_t ld10658832;
    uint32_t ld10834833;
    uint32_t ld10979_nested834;
    uint32_t ld10948835;
    uint32_t ld10979_normal836;
    uint32_t ld10979837;
    uint32_t ld4177838;
    uint32_t ld4319839;
    uint32_t ld5540840;
    uint32_t ld5811841;
    uint32_t ld8065842;
    uint32_t ld8071843;
    uint32_t ld8959844;
    uint32_t ld9732845;
    uint32_t ld10412846;
    uint32_t ld11721847;
    uint32_t ld11726848;
    uint32_t ld11912850;
    uint32_t ld11917851;
    uint32_t ld12045853;
    uint32_t ld12056854;
    uint32_t ld12203855;
    uint32_t ld12225856;
    uint32_t ld12230857;
    uint32_t ld12419_nested858;
    uint32_t ld12360859;
    uint32_t ld12395860;
    uint32_t ld12400861;
    uint32_t ld12419_normal862;
    uint32_t ld12419863;
    uint32_t ld12634_nested864;
    uint32_t ld12604865;
    uint32_t ld12609866;
    uint32_t ld12634_normal868;
    uint32_t ld12634869;
    uint32_t ld12946870;
    uint32_t ld13066871;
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
    volatile unsigned char seh_inner_normal872;
    volatile unsigned char seh_inner_normal873;
    volatile unsigned char seh_inner_normal874;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    frame0.var_m78 = -1;
    goto L_bb_1;
L_bb_1:
    frame0.var_m10 = 1;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7118U);
    call86 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7118U));
    frame0.var_m14 = 0;
    frame0.var_m18 = (uint32_t)(uintptr_t)(&frame0.var_m8);
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7134U);
    call355887 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7134U));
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
seh_cleanup919:
            goto seh_cleanup920;
seh_cleanup920:
            ld3625813 = frame0.var_m8;
            if (((unsigned)frame0.var_m20 != 0)) {
                goto seh_cleanup921;
            } else {
                goto seh_cleanup923;
            }
seh_cleanup921:
            goto seh_cleanup922;
seh_cleanup922:
            goto seh_cleanup_done924;
seh_cleanup923:
            frame0.var_m8 = (ld3625813 + 1);
            goto seh_cleanup922;
seh_cleanup_done924:;
        }
    }
L_bb_6_normal:
    ld3625_normal88 = frame0.var_m8;
    if (((unsigned)frame0.var_m20 != 0)) {
        goto L_bb_3_finally_after;
    } else {
        goto L_bb_7_normal;
    }
L_bb_7_normal:
    frame0.var_m8 = (ld3625_normal88 + 1);
    goto L_bb_3_finally_after;
L_bb_3_finally_after:
    ld360089 = frame0.var_m8;
    goto L_bb_4;
L_bb_4:
    if (((unsigned)ld360089 == 2)) {
        goto L_bb_9;
    } else {
        goto L_bb_5;
    }
L_bb_5:
    *(uint32_t *)((char*)&frame0 + 40) = ld360089;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call361190 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_10;
L_bb_9:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call364391 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_10;
L_bb_10:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7164U);
    call365692 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7164U));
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
    add368993 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_18_094 = add368993;
    goto L_bb_15;
L_seh_try_end_1_1:
    __try {
        EAX_18_094 = 1;
        goto L_bb_15;
    } __except ((int32_t)sub_4014C0_seh_filter_4199838((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_13;
    }
L_bb_15:
    if (((unsigned)EAX_18_094 == 1)) {
        goto L_bb_17;
    } else {
        goto L_bb_16;
    }
L_bb_16:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_18_094;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call370995 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_18;
L_bb_17:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call372296 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_18;
L_bb_18:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7174U);
    call373597 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7174U));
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
        ld376998 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld377499 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld3779100 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld376998, ld377499, (const uintptr_t *)(uintptr_t)(ld3779100));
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
    ld3802102 = frame0.var_m8;
    EAX_28_0104 = ld3802102;
    goto L_bb_23;
L_bb_22:
    sub3816103 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_28_0104 = sub3816103;
    goto L_bb_23;
L_bb_23:
    if (((unsigned)EAX_28_0104 == (unsigned)-1)) {
        goto L_bb_25;
    } else {
        goto L_bb_24;
    }
L_bb_24:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_28_0104;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call3836105 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_26;
L_bb_25:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call3849106 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_26;
L_bb_26:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7184U);
    call3862107 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7184U));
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
        ld3896108 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld3901109 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld3906110 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld3896108, ld3901109, (const uintptr_t *)(uintptr_t)(ld3906110));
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
    ld3931112 = frame0.var_m8;
    EAX_38_0114 = ld3931112;
    goto L_bb_31;
L_bb_30:
    add3945113 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_38_0114 = add3945113;
    goto L_bb_31;
L_bb_31:
    if (((unsigned)EAX_38_0114 == 2)) {
        goto L_bb_33;
    } else {
        goto L_bb_32;
    }
L_bb_32:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_38_0114;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call3965115 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_34;
L_bb_33:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call3978116 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_34;
L_bb_34:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7194U);
    call3991117 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7194U));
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
        ld4015118 = *((uint32_t volatile*)(&frame0.var_m14));
        ld4019119 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4015118))));
        add4020120 = ld4019119 + 1;
        frame0.var_m8 = add4020120;
        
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
    add4039121 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_49_0122 = add4039121;
    goto L_bb_39;
L_seh_try_end_4_1:
    __try {
        EAX_49_0122 = add4020120;
        goto L_bb_39;
    } __except ((int32_t)sub_4014C0_seh_filter_4200180((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_37;
    }
L_bb_39:
    if (((unsigned)EAX_49_0122 == 2)) {
        goto L_bb_41;
    } else {
        goto L_bb_40;
    }
L_bb_40:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_49_0122;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call4059123 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_42;
L_bb_41:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call4072124 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_42;
L_bb_42:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71A4U);
    call4085125 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71A4U));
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
            ld4123126 = *((uint32_t volatile*)(&frame0.var_mF0));
            ld4128127 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            ld4133128 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            RaiseException(-1073741675, ld4123126, ld4128127, (const uintptr_t *)(uintptr_t)(ld4133128));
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
seh_cleanup926:
                goto seh_cleanup927;
seh_cleanup927:
                ld4177838 = frame0.var_m8;
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup928;
                } else {
                    goto seh_cleanup930;
                }
seh_cleanup928:
                goto seh_cleanup929;
seh_cleanup929:
                goto seh_cleanup_done931;
seh_cleanup930:
                frame0.var_m8 = (ld4177838 + 1);
                goto seh_cleanup929;
seh_cleanup_done931:;
            }
        }
L_bb_47_normal:
        ld4177_normal130 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4183_normal131 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld4183_normal131 == 0)) {
            goto L_bb_45_finally_after;
        } else {
            goto L_bb_48_normal;
        }
L_bb_48_normal:
        frame0.var_m8 = (ld4177_normal130 + 1);
        goto L_bb_45_finally_after;
L_bb_45_finally_after:
        ld4171132 = *((uint32_t volatile*)(&frame0.var_m8));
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
    ld4208133 = frame0.var_m8;
    if (((unsigned)ld4208133 != 2)) {
        goto L_bb_51_phi_bb_53;
    } else {
        goto L_bb_52;
    }
L_bb_52:
    frame0.var_m8 = 3;
    EAX_63_0134 = 3;
    goto L_bb_54;
L_bb_51_phi_bb_53:
    EAX_63_0134 = ld4208133;
    goto L_bb_54;
L_seh_try_end_5_1:
    __try {
        EAX_63_0134 = ld4171132;
        goto L_bb_54;
    } __except ((int32_t)sub_4014C0_seh_filter_4200339((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_51;
    }
L_bb_54:
    if (((unsigned)EAX_63_0134 == 3)) {
        goto L_bb_56;
    } else {
        goto L_bb_55;
    }
L_bb_55:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_63_0134;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call4230135 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_57;
L_bb_56:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call4243136 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_57;
L_bb_57:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71B4U);
    call4256137 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71B4U));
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
            ld4284138 = *((uint32_t volatile*)(&frame0.var_m14));
            ld4288139 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4284138))));
            frame0.var_m8 = (ld4288139 + 1);
            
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
seh_cleanup933:
                goto seh_cleanup934;
seh_cleanup934:
                ld4319839 = frame0.var_m8;
                if (((unsigned)frame0.var_m28 == 0)) {
                    goto seh_cleanup935;
                } else {
                    goto seh_cleanup937;
                }
seh_cleanup935:
                goto seh_cleanup936;
seh_cleanup936:
                goto seh_cleanup_done938;
seh_cleanup937:
                frame0.var_m8 = (ld4319839 + 1);
                goto seh_cleanup936;
seh_cleanup_done938:;
            }
        }
L_bb_62_normal:
        ld4319_normal140 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4325_normal141 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld4325_normal141 == 0)) {
            goto L_bb_60_finally_after;
        } else {
            goto L_bb_63_normal;
        }
L_bb_63_normal:
        frame0.var_m8 = (ld4319_normal140 + 1);
        goto L_bb_60_finally_after;
L_bb_60_finally_after:
        ld4313142 = *((uint32_t volatile*)(&frame0.var_m8));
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
    ld4350143 = frame0.var_m8;
    if (((unsigned)ld4350143 != 2)) {
        goto L_bb_66_phi_bb_68;
    } else {
        goto L_bb_67;
    }
L_bb_67:
    frame0.var_m8 = 3;
    EAX_79_0144 = 3;
    goto L_bb_69;
L_bb_66_phi_bb_68:
    EAX_79_0144 = ld4350143;
    goto L_bb_69;
L_seh_try_end_7_1:
    __try {
        EAX_79_0144 = ld4313142;
        goto L_bb_69;
    } __except ((int32_t)sub_4014C0_seh_filter_4200499((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_66;
    }
L_bb_69:
    if (((unsigned)EAX_79_0144 == 3)) {
        goto L_bb_71;
    } else {
        goto L_bb_70;
    }
L_bb_70:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_79_0144;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call4372145 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_72;
L_bb_71:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call4385146 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_72;
L_bb_72:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71C4U);
    call4398147 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71C4U));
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
    ld4436149 = frame0.var_m8;
    EAX_92_0151 = ld4436149;
    goto L_bb_77;
L_bb_76:
    add4468150 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_92_0151 = add4468150;
    goto L_bb_77;
L_bb_77:
    if (((unsigned)EAX_92_0151 == 2)) {
        goto L_bb_79;
    } else {
        goto L_bb_78;
    }
L_bb_78:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_92_0151;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call4488152 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_80;
L_bb_79:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call4501153 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_80;
L_bb_80:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71D4U);
    call4514154 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71D4U));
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
    ld4566156 = frame0.var_m8;
    EAX_106_0158 = ld4566156;
    goto L_bb_85;
L_bb_84:
    add4599157 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_106_0158 = add4599157;
    goto L_bb_85;
L_bb_85:
    if (((unsigned)EAX_106_0158 == 2)) {
        goto L_bb_87;
    } else {
        goto L_bb_86;
    }
L_bb_86:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_106_0158;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call4619159 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_88;
L_bb_87:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call4632160 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_88;
L_bb_88:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71E4U);
    call4645161 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71E4U));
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
    ld4690163 = frame0.var_m8;
    EAX_120_0165 = ld4690163;
    goto L_bb_93;
L_bb_92:
    sub4723164 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_120_0165 = sub4723164;
    goto L_bb_93;
L_bb_93:
    if (((unsigned)EAX_120_0165 == 0x62)) {
        goto L_bb_95;
    } else {
        goto L_bb_94;
    }
L_bb_94:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_120_0165;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call4743166 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_96;
L_bb_95:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call4756167 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_96;
L_bb_96:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71F4U);
    call4769168 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71F4U));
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
    ld4822170 = frame0.var_m8;
    EAX_134_0172 = ld4822170;
    goto L_bb_101;
L_bb_100:
    sub4855171 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_134_0172 = sub4855171;
    goto L_bb_101;
L_bb_101:
    if (((unsigned)EAX_134_0172 == 0x62)) {
        goto L_bb_103;
    } else {
        goto L_bb_102;
    }
L_bb_102:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_134_0172;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call4875173 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_104;
L_bb_103:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call4888174 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_104;
L_bb_104:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7204U);
    call4901175 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7204U));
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
    ld4935177 = frame0.var_m8;
    EAX_158_0185 = ld4935177;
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
    ld4996179 = frame0.var_m8;
    EAX_157_0184 = ld4996179;
    goto L_bb_116;
L_bb_112:
    ld5030180 = frame0.var_m8;
    if (((unsigned)ld5030180 == 1)) {
        goto L_bb_114;
    } else {
        goto L_bb_113;
    }
L_bb_113:
    *(uint32_t *)((char*)&frame0 + 40) = ld5030180;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5044181 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_115;
L_bb_114:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U);
    call5057182 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U));
    goto L_bb_115;
L_bb_115:
    add5073183 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_157_0184 = add5073183;
    goto L_bb_116;
L_bb_116:
    EAX_158_0185 = EAX_157_0184;
    goto L_bb_117;
L_bb_117:
    if (((unsigned)EAX_158_0185 == 2)) {
        goto L_bb_119;
    } else {
        goto L_bb_118;
    }
L_bb_118:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_158_0185;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5093186 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_120;
L_bb_119:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call5106187 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_120;
L_bb_120:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U);
    call5119188 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U));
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
    ld5167190 = frame0.var_m8;
    EAX_183_0198 = ld5167190;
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
    ld5228192 = frame0.var_m8;
    EAX_182_0197 = ld5228192;
    goto L_bb_132;
L_bb_128:
    ld5263193 = frame0.var_m8;
    if (((unsigned)ld5263193 == 1)) {
        goto L_bb_130;
    } else {
        goto L_bb_129;
    }
L_bb_129:
    *(uint32_t *)((char*)&frame0 + 40) = ld5263193;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5277194 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_131;
L_bb_130:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U);
    call5290195 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U));
    goto L_bb_131;
L_bb_131:
    add5306196 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_182_0197 = add5306196;
    goto L_bb_132;
L_bb_132:
    EAX_183_0198 = EAX_182_0197;
    goto L_bb_133;
L_bb_133:
    if (((unsigned)EAX_183_0198 == 2)) {
        goto L_bb_135;
    } else {
        goto L_bb_134;
    }
L_bb_134:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_183_0198;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5326199 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_136;
L_bb_135:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call5339200 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_136;
L_bb_136:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7234U);
    call5352201 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7234U));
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
    ld5395203 = frame0.var_m8;
    EAX_191_0204 = ld5395203;
    goto L_bb_141;
L_bb_141:
    if (((unsigned)EAX_191_0204 == 2)) {
        goto L_bb_147;
    } else {
        goto L_bb_142;
    }
L_bb_142:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_191_0204;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5410205 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_148;
L_bb_144:
    neverd_seh_normal = 0;
    __try {
        ld5452206 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5452206 + 1);
        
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
    ld5476207 = frame0.var_m8;
    EAX_191_0204 = ld5476207;
    goto L_bb_141;
L_bb_147:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call5493208 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_148;
L_bb_148:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7244U);
    call5506209 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7244U));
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
seh_cleanup941:
                goto seh_cleanup942;
seh_cleanup942:
                ld5540840 = frame0.var_m8;
                goto seh_cleanup943;
seh_cleanup943:
                frame0.var_m8 = (ld5540840 + 1);
                EBP_51_0211 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5540_normal210 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_153_normal;
L_bb_153_normal:
        frame0.var_m8 = (ld5540_normal210 + 1);
        EBP_51_0211 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_154;
L_bb_154:
        sub5549212 = (EBP_51_0211 + -112) - 4;
        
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
    ld5567213 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0211 + 0x6C))));
    if (((unsigned)ld5567213 == 3)) {
        goto L_bb_158;
    } else {
        goto L_bb_156;
    }
L_bb_156:
    *(uint32_t *)((void*)sub5549212) = ld5567213;
    *(uint32_t *)((void*)(sub5549212 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5581214 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_159;
L_bb_158:
    *(uint32_t *)((void*)sub5549212) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call5607215 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_159;
L_bb_159:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7254U);
    call5620216 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7254U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0211 + 0x6C)))) = 0;
    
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
                *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_51_0211 + 0x6C))) = 1;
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
        ld5739_normal218 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5739_normal218 + 1);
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
    ld5679219 = frame0.var_m8;
    if (((unsigned)ld5679219 == 4)) {
        goto L_bb_173;
    } else {
        goto L_bb_167;
    }
L_bb_167:
    *(uint32_t *)((char*)&frame0 + 40) = ld5679219;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5692220 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_174;
L_bb_169:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld5709221 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld5709221 + 1);
            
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
        ld5739_local_unwind222 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5739_local_unwind222 + 1);
        goto L_bb_170;
L_bb_170:
        ld5733223 = *((uint32_t volatile*)(&frame0.var_m8));
        neverd_seh_normal = 1;
        goto L_bb_165;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_173:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call5763224 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_174;
L_bb_174:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7264U);
    call5776225 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7264U));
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
seh_cleanup948:
                goto seh_cleanup949;
seh_cleanup949:
                ld5811841 = frame0.var_m8;
                goto seh_cleanup950;
seh_cleanup950:
                frame0.var_m8 = (ld5811841 + 1);
                EBP_57_0227 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5811_normal226 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_179_normal;
L_bb_179_normal:
        frame0.var_m8 = (ld5811_normal226 + 1);
        EBP_57_0227 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_180;
L_bb_180:
        add5819228 = EBP_57_0227 + -112;
        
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
    ld5834229 = *(uint32_t *)((void*)(EBP_57_0227 + 0x6C));
    goto L_bb_183;
L_bb_183:
    if (((unsigned)ld5834229 == 3)) {
        goto L_bb_186;
    } else {
        goto L_bb_184;
    }
L_bb_184:
    sub5841230 = add5819228 - 4;
    *(uint32_t *)((void*)sub5841230) = ld5834229;
    *(uint32_t *)((void*)(sub5841230 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5848231 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_187;
L_bb_186:
    *(uint32_t *)((void*)(add5819228 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call5874232 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_187;
L_bb_187:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7274U);
    call5887233 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7274U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_188;
L_bb_188:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))) = 1;
        add5908234 = EBP_57_0227 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 40) = add5908234;
        *(uint32_t*)((char*)&frame0 + 36) = -1073741819;
        sub_401240(-1073741819, add5908234);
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
    ld5946236 = *(uint32_t *)((void*)(EBP_57_0227 + 0x6C));
    goto L_bb_190;
L_bb_190:
    if (((unsigned)ld5946236 == 4)) {
        goto L_bb_193;
    } else {
        goto L_bb_191;
    }
L_bb_191:
    *(uint32_t *)((char*)&frame0 + 40) = ld5946236;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call5959237 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_194;
L_bb_193:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call5985238 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_194;
L_bb_194:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7284U);
    call5998239 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7284U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_195;
L_bb_195:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))) = 1;
        add6019240 = EBP_57_0227 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 40) = add6019240;
        sub_401440(add6019240);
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
    ld6054242 = *(uint32_t *)((void*)(EBP_57_0227 + 0x6C));
    if (((unsigned)ld6054242 == 5)) {
        goto L_bb_198;
    } else {
        goto L_bb_196;
    }
L_bb_196:
    *(uint32_t *)((char*)&frame0 + 40) = ld6054242;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call6067243 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_199;
L_bb_198:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call6099244 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_199;
L_bb_199:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7294U);
    call6112245 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7294U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = 0;
    add6127246 = EBP_57_0227 + -100;
    *(uint32_t *)((char*)&frame0 + 36) = -1;
    frame0.var_mF0 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF4 = 2;
    frame0.var_mF8 = add6127246;
    call6145247 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6127246), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_200;
L_bb_200:
    if (((unsigned)call6145247 == 0)) {
        goto L_bb_796;
    } else {
        goto L_bb_201;
    }
L_bb_201:
    add6169248 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = add6169248;
    if (((unsigned)add6169248 == 2)) {
        goto L_bb_203;
    } else {
        goto L_bb_202;
    }
L_bb_202:
    *(uint32_t *)((char*)&frame0 + 40) = add6169248;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call6188249 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_204;
L_bb_203:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call6201250 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_204;
L_bb_204:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72A4U);
    call6214251 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72A4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = 0;
    add6229252 = EBP_57_0227 + -100;
    *(uint32_t *)((char*)&frame0 + 36) = -1;
    frame0.var_mF0 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF4 = 2;
    frame0.var_mF8 = add6229252;
    call6247253 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6229252), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_205;
L_bb_205:
    if (((unsigned)call6247253 == 0)) {
        goto L_bb_797;
    } else {
        goto L_bb_206;
    }
L_bb_206:
    add6271254 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = add6271254;
    if (((unsigned)add6271254 == 3)) {
        goto L_bb_208;
    } else {
        goto L_bb_207;
    }
L_bb_207:
    *(uint32_t *)((char*)&frame0 + 40) = add6271254;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call6290255 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_209;
L_bb_208:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call6303256 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_209;
L_bb_209:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72B4U);
    call6316257 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72B4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_seh_after_wait;
L_seh_after_wait:
    neverd_seh_normal = 0;
    __try {
        add6333258 = EBP_57_0227 + -100;
        *(uint32_t*)((char*)&frame0 + 40) = 0x1D;
        *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(void*)_seh_longjmp_unwind;
        frame0.var_mF0 = 2;
        frame0.var_mF4 = add6333258;
        __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6333258), 2, (uint32_t)(void*)_seh_longjmp_unwind, 0x1D);
        goto L_bb_210;
L_bb_210:
        ld6367260 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))) = (ld6367260 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_212_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup955:
            goto seh_cleanup956;
seh_cleanup956:
            add6424815 = frame0.var_m8 + 1;
            frame0.var_m8 += 1;
            if (((unsigned)add6424815 == 2)) {
                goto seh_cleanup957;
            } else {
                goto seh_cleanup958;
            }
seh_cleanup957:
            frame0.var_m8 = 3;
            *(uint32_t *)((char*)&frame0 + 40) = 1;
            *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
            __builtin_unreachable();
seh_cleanup958:
            goto seh_cleanup_done959;
seh_cleanup_done959:;
        }
    }
L_bb_212_normal:
    add6424_normal261 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    if (((unsigned)add6424_normal261 == 2)) {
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
    ld6388262 = *(uint32_t *)((void*)(EBP_57_0227 + 0x6C));
    if (((unsigned)ld6388262 == 5)) {
        goto L_bb_214;
    } else {
        goto L_bb_211;
    }
L_bb_211:
    *(uint32_t *)((char*)&frame0 + 40) = ld6388262;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call6401263 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_215;
L_bb_214:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call6440264 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_215;
L_bb_215:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72C4U);
    call6453265 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72C4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = 0;
    add6468266 = EBP_57_0227 + -100;
    *(uint32_t *)((char*)&frame0 + 36) = -1;
    frame0.var_mF0 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF4 = 2;
    frame0.var_mF8 = add6468266;
    call6486267 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6468266), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_216;
L_bb_216:
    if (((unsigned)call6486267 == 0)) {
        goto L_bb_803;
    } else {
        goto L_bb_219;
    }
L_bb_218:
    add6510268 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_311_0270 = add6510268;
    goto L_bb_220;
L_bb_219:
    add6522269 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = add6522269;
    EAX_311_0270 = add6522269;
    goto L_bb_220;
L_bb_220:
    if (((unsigned)EAX_311_0270 == 3)) {
        goto L_bb_222;
    } else {
        goto L_bb_221;
    }
L_bb_221:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_311_0270;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call6542271 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_223;
L_bb_222:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call6555272 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_223;
L_bb_223:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72D4U);
    call6568273 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72D4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 36) = -1;
    frame0.var_mF0 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF4 = 2;
    frame0.var_mF8 = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
    call6600274 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_224;
L_bb_224:
    if (((unsigned)call6600274 != 0)) {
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
                    ld6619275 = *((uint32_t volatile*)(&frame0.var_m8));
                    frame0.var_m8 = (ld6619275 + 1);
                    *(uint32_t*)((char*)&frame0 + 40) = call6600274;
                    *(uint32_t*)((char*)&frame0 + 36) = call6600274;
                    frame0.var_mF0 = call6600274;
                    frame0.var_mF4 = -1073741675;
                    ld6647276 = *((uint32_t volatile*)(&frame0.var_mF0));
                    ld6652277 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
                    ld6657278 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
                    RaiseException(-1073741675, ld6647276, ld6652277, (const uintptr_t *)(uintptr_t)(ld6657278));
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
                ld6702_normal280 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld6702_normal280 + 1);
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
                    ld12946870 = frame0.var_m8;
                    frame0.var_m8 = (ld12946870 + 1);
                    *(uint32_t *)((char*)&frame0 + 40) = 1;
                    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_808_normal:
            neverd_seh_normal = 0;
            ld12946_normal281 = *((uint32_t volatile*)(&frame0.var_m8));
            goto L_bb_809_normal;
L_bb_809_normal:
            frame0.var_m8 = (ld12946_normal281 + 1);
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
    add6729282 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_330_0284 = add6729282;
    goto L_bb_238;
L_bb_237:
    add6741283 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_330_0284 = add6741283;
    goto L_bb_238;
L_bb_238:
    if (((unsigned)EAX_330_0284 == 5)) {
        goto L_bb_240;
    } else {
        goto L_bb_239;
    }
L_bb_239:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_330_0284;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call6761285 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_241;
L_bb_240:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call6774286 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_241;
L_bb_241:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72E4U);
    call6787287 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72E4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 36) = -1;
    frame0.var_mF0 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF4 = 2;
    frame0.var_mF8 = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
    call6819288 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_242;
L_bb_242:
    if (((unsigned)call6819288 == 0)) {
        goto L_bb_810;
    } else {
        goto L_bb_247;
    }
L_bb_246:
    add6869289 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_349_0291 = add6869289;
    goto L_bb_248;
L_bb_247:
    add6881290 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_349_0291 = add6881290;
    goto L_bb_248;
L_bb_248:
    if (((unsigned)EAX_349_0291 == 7)) {
        goto L_bb_250;
    } else {
        goto L_bb_249;
    }
L_bb_249:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_349_0291;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call6901292 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_251;
L_bb_250:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call6914293 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_251;
L_bb_251:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72F4U);
    call6927294 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72F4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 36) = -1;
    frame0.var_mF0 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF4 = 2;
    frame0.var_mF8 = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
    call6959295 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_252;
L_bb_252:
    if (((unsigned)call6959295 == 0)) {
        goto L_bb_814;
    } else {
        goto L_bb_257;
    }
L_bb_256:
    add7009296 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_365_0298 = add7009296;
    goto L_bb_258;
L_bb_257:
    add7021297 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_365_0298 = add7021297;
    goto L_bb_258;
L_bb_258:
    if (((unsigned)EAX_365_0298 == 8)) {
        goto L_bb_260;
    } else {
        goto L_bb_259;
    }
L_bb_259:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_365_0298;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call7041299 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_261;
L_bb_260:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call7054300 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_261;
L_bb_261:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7304U);
    call7067301 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7304U));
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
            ld7087302 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld7087302 + 1);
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
        ld7153304 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7153304 + 2);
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
    ld7166305 = frame0.var_m8;
    EAX_383_0307 = ld7166305;
    goto L_bb_271;
L_bb_270:
    add7173306 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_383_0307 = add7173306;
    goto L_bb_271;
L_bb_271:
    if (((unsigned)EAX_383_0307 == 0x37)) {
        goto L_bb_273;
    } else {
        goto L_bb_272;
    }
L_bb_272:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_383_0307;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call7193308 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_274;
L_bb_273:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call7206309 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_274;
L_bb_274:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7314U);
    call7219310 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7314U));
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
    ld7271312 = frame0.var_m8;
    EAX_397_0314 = ld7271312;
    goto L_bb_279;
L_bb_278:
    add7304313 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_397_0314 = add7304313;
    goto L_bb_279;
L_bb_279:
    if (((unsigned)EAX_397_0314 == 2)) {
        goto L_bb_281;
    } else {
        goto L_bb_280;
    }
L_bb_280:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_397_0314;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call7324315 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_282;
L_bb_281:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call7337316 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_282;
L_bb_282:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7324U);
    call7350317 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7324U));
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U);
    call7363318 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U));
    frame0.var_mF0 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7340U);
    call7376319 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7340U));
    frame0.var_m8 = 0;
    DL_194_0_low320 = 0;
    EDX_194_0321 = 0;
    ECX_205_0322 = 0;
    EAX_405_0323 = 0;
    goto L_bb_283;
L_bb_283:
    frame0.var_mC = ECX_205_0322;
    if ((10 <= (unsigned)EDX_194_0321)) {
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
        if (DL_194_0_low320) {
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
    ld7404324 = frame0.var_m8;
    ECX_223_0331 = ECX_205_0322;
    EAX_432_0332 = ld7404324;
    goto L_bb_293;
L_bb_288:
    __try {
        add7405325 = EAX_405_0323 + 1;
        frame0.var_m8 = add7405325;
        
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
    ld7416326 = frame0.var_m8;
    goto L_bb_291;
L_bb_291:
    ld7423327 = frame0.var_mC;
    ECX_222_0328 = ld7423327;
    EAX_430_0329 = (ld7416326 + 0x28);
    goto L_bb_292;
L_seh_try_end_46_2:
    __try {
        ECX_222_0328 = ECX_205_0322;
        EAX_430_0329 = add7405325;
        goto L_bb_292;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_290;
    }
L_bb_292:
    add7426330 = EAX_430_0329 + 2;
    frame0.var_m8 = add7426330;
    ECX_223_0331 = ECX_222_0328;
    EAX_432_0332 = add7426330;
    goto L_bb_293;
L_bb_293:
    add7431333 = ECX_223_0331 + 1;
    DL_194_0_low320 = ((uint8_t)(add7431333) & 0x1);
    EDX_194_0321 = add7431333;
    ECX_205_0322 = add7431333;
    EAX_405_0323 = EAX_432_0332;
    goto L_bb_283;
L_bb_294:
    if (((unsigned)EAX_405_0323 == 0xF)) {
        goto L_bb_296;
    } else {
        goto L_bb_295;
    }
L_bb_295:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_405_0323;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call7447334 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_297;
L_bb_296:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call7460335 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_297;
L_bb_297:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7350U);
    call7473336 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7350U));
    frame0.var_m8 = 0;
    CL_201_0_low337 = 0;
    ECX_211_0338 = 0;
    ESI_31_0339 = 0;
    EAX_413_0340 = 0;
    goto L_bb_298;
L_bb_298:
    frame0.var_mC = ESI_31_0339;
    if ((10 <= (unsigned)ECX_211_0338)) {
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
        if (CL_201_0_low337) {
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
    ld7516341 = frame0.var_m8;
    EAX_421_0343 = ld7516341;
    goto L_bb_305;
L_bb_303:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (EAX_413_0340 + 1);
        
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
    add7541342 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_421_0343 = add7541342;
    goto L_bb_305;
L_bb_305:
    add7548344 = ESI_31_0339 + 1;
    CL_201_0_low337 = ((uint8_t)(add7548344) & 0x1);
    ECX_211_0338 = add7548344;
    ESI_31_0339 = add7548344;
    EAX_413_0340 = EAX_421_0343;
    goto L_bb_298;
L_bb_307:
    if (((unsigned)EAX_413_0340 == 0x28)) {
        goto L_bb_309;
    } else {
        goto L_bb_308;
    }
L_bb_308:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_413_0340;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call7583345 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_310;
L_bb_309:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call7596346 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_310;
L_bb_310:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7360U);
    call7609347 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7360U));
    frame0.var_m8 = 0;
    DL_211_0_low348 = 0;
    EDX_211_0349 = 0;
    ECX_225_0350 = 0;
    EAX_435_0351 = 0;
    goto L_bb_311;
L_bb_311:
    frame0.var_mC = ECX_225_0350;
    if ((10 <= (unsigned)EDX_211_0349)) {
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
            if (DL_211_0_low348) {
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
    ld7639352 = frame0.var_m8;
    ECX_246_0365 = ECX_225_0350;
    EAX_470_0366 = ld7639352;
    goto L_bb_326;
L_bb_317:
    __try {
        __try {
            add7640353 = EAX_435_0351 + 1;
            frame0.var_m8 = add7640353;
            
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
        ld7651354 = *((uint32_t volatile*)(&frame0.var_m8));
        add7652355 = ld7651354 + 10;
        frame0.var_m8 = add7652355;
        goto L_bb_320;
L_bb_320:
        ld7663356 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_243_0357 = ld7663356;
        EAX_463_0358 = add7652355;
        goto L_bb_321;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_seh_try_end_49_2:
    __try {
        __try {
            ECX_243_0357 = ECX_225_0350;
            EAX_463_0358 = add7640353;
            goto L_bb_321;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_319;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_321:
    __try {
        add7667359 = EAX_463_0358 + 2;
        frame0.var_m8 = add7667359;
        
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
    ld7677360 = frame0.var_m8;
    goto L_bb_324;
L_bb_324:
    ld7684361 = frame0.var_mC;
    ECX_245_0362 = ld7684361;
    EAX_468_0363 = (ld7677360 + 0x14);
    goto L_bb_325;
L_seh_try_end_48_3:
    __try {
        ECX_245_0362 = ECX_243_0357;
        EAX_468_0363 = add7667359;
        goto L_bb_325;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_325:
    add7687364 = EAX_468_0363 + 3;
    frame0.var_m8 = add7687364;
    ECX_246_0365 = ECX_245_0362;
    EAX_470_0366 = add7687364;
    goto L_bb_326;
L_bb_326:
    add7692367 = ECX_246_0365 + 1;
    DL_211_0_low348 = ((uint8_t)(add7692367) & 0x1);
    EDX_211_0349 = add7692367;
    ECX_225_0350 = add7692367;
    EAX_435_0351 = EAX_470_0366;
    goto L_bb_311;
L_bb_327:
    if (((unsigned)EAX_435_0351 == 0x1E)) {
        goto L_bb_329;
    } else {
        goto L_bb_328;
    }
L_bb_328:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_435_0351;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call7708368 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_330;
L_bb_329:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call7721369 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_330;
L_bb_330:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7370U);
    call7734370 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7370U));
    frame0.var_m8 = 0;
    CL_221_0_low371 = 0;
    ECX_231_0372 = 0;
    ESI_38_0373 = 0;
    EAX_443_0374 = 0;
    goto L_bb_331;
L_bb_331:
    frame0.var_mC = ESI_38_0373;
    if ((10 <= (unsigned)ECX_231_0372)) {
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
            if (CL_221_0_low371) {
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
        ld7837_local_unwind375 = *((uint32_t volatile*)(&frame0.var_m8));
        ld7843_local_unwind376 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld7837_local_unwind375 + 2);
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
    ld7777377 = frame0.var_m8;
    EAX_454_0382 = ld7777377;
    goto L_bb_340;
L_bb_337:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (EAX_443_0374 + 1);
            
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
        ld7837_normal378 = *((uint32_t volatile*)(&frame0.var_m8));
        ld7843_normal379 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld7837_normal378 + 2);
        goto L_bb_338_finally_after;
L_bb_338_finally_after:
        ld7801380 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7801380 + 3);
        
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
    add7823381 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    EAX_454_0382 = add7823381;
    goto L_bb_340;
L_bb_340:
    add7830383 = ESI_38_0373 + 1;
    CL_221_0_low371 = ((uint8_t)(add7830383) & 0x1);
    ECX_231_0372 = add7830383;
    ESI_38_0373 = add7830383;
    EAX_443_0374 = EAX_454_0382;
    goto L_bb_331;
L_bb_343:
    if (((unsigned)EAX_443_0374 == 0x69)) {
        goto L_bb_345;
    } else {
        goto L_bb_344;
    }
L_bb_344:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_443_0374;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call7884384 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_346;
L_bb_345:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call7897385 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_346;
L_bb_346:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7380U);
    call7910386 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7380U));
    DL_230_0_low387 = 0;
    EDX_230_0388 = 0;
    ECX_248_0389 = 0;
    EAX_475_0390 = 0;
    goto L_bb_347;
L_bb_347:
    frame0.var_mC = ECX_248_0389;
    frame0.var_m8 = EAX_475_0390;
    if ((10 <= (unsigned)EDX_230_0388)) {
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
        if (DL_230_0_low387) {
            goto L_bb_351;
        } else {
            goto L_bb_350;
        }
L_bb_350:
        frame0.var_m8 = (EAX_475_0390 + 1);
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
seh_cleanup967:
            goto seh_cleanup968;
seh_cleanup968:
            ld7964816 = frame0.var_m8;
            ld7970817 = frame0.var_mC;
            goto seh_cleanup969;
seh_cleanup969:
            EAX_485_0393 = (ld7964816 + 2);
            t56_201_0394 = ld7970817;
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
    ld7964_normal391 = frame0.var_m8;
    ld7970_normal392 = frame0.var_mC;
    goto L_bb_354_normal;
L_bb_354_normal:
    EAX_485_0393 = (ld7964_normal391 + 2);
    t56_201_0394 = ld7970_normal392;
    goto L_bb_355;
L_bb_355:
    add7974395 = t56_201_0394 + 1;
    DL_230_0_low387 = ((uint8_t)(add7974395) & 0x1);
    EDX_230_0388 = add7974395;
    ECX_248_0389 = add7974395;
    EAX_475_0390 = EAX_485_0393;
    goto L_bb_347;
L_bb_356:
    if (((unsigned)EAX_475_0390 == 0x19)) {
        goto L_bb_358;
    } else {
        goto L_bb_357;
    }
L_bb_357:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_475_0390;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call7990396 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_359;
L_bb_358:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call8003397 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_359;
L_bb_359:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7390U);
    call8016398 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7390U));
    frame0.var_m8 = 0;
    CL_247_0_low399 = 0;
    ECX_257_0400 = 0;
    ESI_47_0401 = 0;
    EAX_486_0402 = 0;
    goto L_bb_360;
L_bb_360:
    frame0.var_mC = ESI_47_0401;
    if ((10 <= (unsigned)ECX_257_0400)) {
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
            if (CL_247_0_low399) {
                goto L_bb_365;
            } else {
                goto L_bb_364;
            }
L_bb_364:
            frame0.var_m8 = (EAX_486_0402 + 1);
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
seh_cleanup971:
                goto seh_cleanup972;
seh_cleanup972:
                ld8065842 = frame0.var_m8;
                ld8071843 = frame0.var_mC;
                goto seh_cleanup973;
seh_cleanup973:
                frame0.var_m8 = (ld8065842 + 2);
                t56_204_0405 = ld8071843;
                EBP_100_0406 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld8065_normal403 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8071_normal404 = *((uint32_t volatile*)(&frame0.var_mC));
        goto L_bb_368_normal;
L_bb_368_normal:
        frame0.var_m8 = (ld8065_normal403 + 2);
        t56_204_0405 = ld8071_normal404;
        EBP_100_0406 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8097407 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0406 + 0x6C))));
    goto L_bb_372;
L_bb_372:
    add8112408 = t56_204_0405 + 1;
    CL_247_0_low399 = ((uint8_t)(add8112408) & 0x1);
    ECX_257_0400 = add8112408;
    ESI_47_0401 = add8112408;
    EAX_486_0402 = ld8097407;
    goto L_bb_360;
L_bb_373:
    if (((unsigned)EAX_486_0402 == 0x4B)) {
        goto L_bb_375;
    } else {
        goto L_bb_374;
    }
L_bb_374:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_486_0402;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call8127409 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_376;
L_bb_375:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call8140410 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_376;
L_bb_376:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A0U);
    call8153411 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A0U));
    DL_245_0_low412 = 0;
    EDX_245_0413 = 0;
    ECX_266_0414 = 0;
    EAX_502_0415 = 0;
    goto L_bb_377;
L_bb_377:
    frame0.var_mC = ECX_266_0414;
    frame0.var_m8 = EAX_502_0415;
    if ((10 <= (unsigned)EDX_245_0413)) {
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
            if (DL_245_0_low412) {
                goto L_bb_382;
            } else {
                goto L_bb_381;
            }
L_bb_381:
            frame0.var_m8 = (EAX_502_0415 + 1);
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
        ld8228_normal416 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8234_normal417 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8228_normal416 + 2);
        goto L_bb_383_finally_after;
L_bb_383_finally_after:
        ld8206418 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8206418 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_386_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup977:
            goto seh_cleanup978;
seh_cleanup978:
            ld8247818 = frame0.var_m8;
            ld8253819 = frame0.var_mC;
            goto seh_cleanup979;
seh_cleanup979:
            EAX_517_0421 = (ld8247818 + 5);
            t56_212_0422 = ld8253819;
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
    ld8247_normal419 = frame0.var_m8;
    ld8253_normal420 = frame0.var_mC;
    goto L_bb_387_normal;
L_bb_387_normal:
    EAX_517_0421 = (ld8247_normal419 + 5);
    t56_212_0422 = ld8253_normal420;
    goto L_bb_388;
L_bb_388:
    add8256423 = t56_212_0422 + 1;
    DL_245_0_low412 = ((uint8_t)(add8256423) & 0x1);
    EDX_245_0413 = add8256423;
    ECX_266_0414 = add8256423;
    EAX_502_0415 = EAX_517_0421;
    goto L_bb_377;
L_bb_389:
    if (((unsigned)EAX_502_0415 == 0x73)) {
        goto L_bb_391;
    } else {
        goto L_bb_390;
    }
L_bb_390:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_502_0415;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call8271424 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_392;
L_bb_391:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call8284425 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_392;
L_bb_392:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B0U);
    call8297426 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B0U));
    DL_254_0_low427 = 0;
    EDX_254_0428 = 0;
    ECX_277_0429 = 0;
    ESI_52_0430 = 0;
    EAX_518_0431 = 0;
    goto L_bb_393;
L_bb_393:
    frame0.var_mC = ECX_277_0429;
    frame0.var_m8 = EAX_518_0431;
    if ((10 <= (unsigned)EDX_254_0428)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(DL_254_0_low427) & 0x1))) == (uint8_t)(0))) {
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
    ld8330432 = frame0.var_m8;
    EAX_521_0433 = ld8330432;
    goto L_bb_398;
L_bb_393_phi_bb_398:
    EAX_521_0433 = EAX_518_0431;
    goto L_bb_398;
L_bb_398:
    if (((unsigned)EAX_521_0433 == 3)) {
        goto L_bb_405;
    } else {
        goto L_bb_399;
    }
L_bb_399:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_521_0433;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call8343434 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_406;
L_bb_400:
    __try {
        add8353435 = ESI_52_0430 + 1;
        frame0.var_m8 = add8353435;
        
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
    ld8366436 = frame0.var_m8;
    goto L_bb_403;
L_bb_403:
    ld8373437 = frame0.var_mC;
    ECX_295_0438 = ld8373437;
    EAX_544_0439 = (ld8366436 + 0x28);
    goto L_bb_404;
L_seh_try_end_57_2:
    __try {
        ECX_295_0438 = ECX_277_0429;
        EAX_544_0439 = add8353435;
        goto L_bb_404;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_402;
    }
L_bb_404:
    add8374440 = EAX_544_0439 + 2;
    add8375441 = ECX_295_0438 + 1;
    DL_254_0_low427 = ((uint8_t)(add8375441) & 0x1);
    EDX_254_0428 = add8375441;
    ECX_277_0429 = add8375441;
    ESI_52_0430 = add8374440;
    EAX_518_0431 = add8374440;
    goto L_bb_393;
L_bb_405:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call8380442 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_406;
L_bb_406:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C0U);
    call8393443 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C0U));
    DL_260_0_low444 = 0;
    EDX_260_0445 = 0;
    ECX_283_0446 = 0;
    ESI_54_0447 = 0;
    EAX_527_0448 = 0;
    goto L_bb_407;
L_bb_407:
    frame0.var_mC = ECX_283_0446;
    frame0.var_m8 = EAX_527_0448;
    if ((10 <= (unsigned)EDX_260_0445)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(DL_260_0_low444) & 0x1))) == (uint8_t)(0))) {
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
    ld8441449 = frame0.var_m8;
    EAX_535_0450 = ld8441449;
    goto L_bb_412;
L_bb_407_phi_bb_412:
    EAX_535_0450 = EAX_527_0448;
    goto L_bb_412;
L_bb_412:
    if (((unsigned)EAX_535_0450 == 8)) {
        goto L_bb_417;
    } else {
        goto L_bb_413;
    }
L_bb_413:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_535_0450;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call8455451 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_418;
L_bb_414:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (ESI_54_0447 + 1);
        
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
    add8499452 = frame0.var_m8 + 3;
    add8500453 = frame0.var_mC + 1;
    DL_260_0_low444 = ((uint8_t)(add8500453) & 0x1);
    EDX_260_0445 = add8500453;
    ECX_283_0446 = add8500453;
    ESI_54_0447 = add8499452;
    EAX_527_0448 = add8499452;
    goto L_bb_407;
L_bb_417:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call8524454 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_418;
L_bb_418:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D0U);
    call8537455 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D0U));
    DL_272_0_low456 = 0;
    EDX_272_0457 = 0;
    ECX_298_0458 = 0;
    EAX_548_0459 = 0;
    goto L_bb_419;
L_bb_419:
    frame0.var_mC = ECX_298_0458;
    frame0.var_m8 = EAX_548_0459;
    if ((10 <= (unsigned)EDX_272_0457)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_272_0_low456) & 0x1))) == (uint8_t)(0))) {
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
    ld8570460 = frame0.var_m8;
    EAX_551_0461 = ld8570460;
    goto L_bb_425;
L_bb_419_phi_bb_425:
    EAX_551_0461 = EAX_548_0459;
    goto L_bb_425;
L_bb_425:
    if (((unsigned)EAX_551_0461 == 6)) {
        goto L_bb_436;
    } else {
        goto L_bb_426;
    }
L_bb_426:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_551_0461;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call8583462 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_437;
L_bb_427:
    __try {
        __try {
            add8594463 = EAX_548_0459 + 1;
            frame0.var_m8 = add8594463;
            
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
        ld8605464 = *((uint32_t volatile*)(&frame0.var_m8));
        add8606465 = ld8605464 + 10;
        frame0.var_m8 = add8606465;
        goto L_bb_430;
L_bb_430:
        ld8617466 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_317_0467 = ld8617466;
        EAX_578_0468 = add8606465;
        goto L_bb_431;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_seh_try_end_60_2:
    __try {
        __try {
            ECX_317_0467 = ECX_298_0458;
            EAX_578_0468 = add8594463;
            goto L_bb_431;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_429;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_431:
    __try {
        add8620469 = EAX_578_0468 + 2;
        frame0.var_m8 = add8620469;
        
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
    ld8630470 = frame0.var_m8;
    goto L_bb_434;
L_bb_434:
    ld8637471 = frame0.var_mC;
    ECX_319_0472 = ld8637471;
    EAX_583_0473 = (ld8630470 + 0x14);
    goto L_bb_435;
L_seh_try_end_59_3:
    __try {
        ECX_319_0472 = ECX_317_0467;
        EAX_583_0473 = add8620469;
        goto L_bb_435;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_435:
    add8639474 = ECX_319_0472 + 1;
    DL_272_0_low456 = ((uint8_t)(add8639474) & 0x1);
    EDX_272_0457 = add8639474;
    ECX_298_0458 = add8639474;
    EAX_548_0459 = (EAX_583_0473 + 3);
    goto L_bb_419;
L_bb_436:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call8644475 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_437;
L_bb_437:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E0U);
    call8657476 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E0U));
    DL_278_0_low477 = 0;
    EDX_278_0478 = 0;
    ECX_304_0479 = 0;
    ESI_60_0480 = 0;
    EAX_557_0481 = 0;
    goto L_bb_438;
L_bb_438:
    frame0.var_mC = ECX_304_0479;
    frame0.var_m8 = EAX_557_0481;
    if ((10 <= (unsigned)EDX_278_0478)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_278_0_low477) & 0x1))) == (uint8_t)(0))) {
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
        ld8792_local_unwind482 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8798_local_unwind483 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8792_local_unwind482 + 2);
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
    ld8705484 = frame0.var_m8;
    EAX_568_0485 = ld8705484;
    goto L_bb_444;
L_bb_438_phi_bb_444:
    EAX_568_0485 = EAX_557_0481;
    goto L_bb_444;
L_bb_444:
    if (((unsigned)EAX_568_0485 == 0x15)) {
        goto L_bb_451;
    } else {
        goto L_bb_445;
    }
L_bb_445:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_568_0485;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call8719486 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_452;
L_bb_446:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (ESI_60_0480 + 1);
            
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
        ld8792_normal487 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8798_normal488 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8792_normal487 + 2);
        goto L_bb_447_finally_after;
L_bb_447_finally_after:
        ld8757489 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8757489 + 3);
        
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
    add8784490 = frame0.var_m8 + 5;
    add8785491 = frame0.var_mC + 1;
    DL_278_0_low477 = ((uint8_t)(add8785491) & 0x1);
    EDX_278_0478 = add8785491;
    ECX_304_0479 = add8785491;
    ESI_60_0480 = add8784490;
    EAX_557_0481 = add8784490;
    goto L_bb_438;
L_bb_451:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call8828492 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_452;
L_bb_452:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F0U);
    call8841493 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F0U));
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
seh_cleanup984:
            goto seh_cleanup985;
seh_cleanup985:
            ld8876820 = frame0.var_m8;
            goto seh_cleanup986;
seh_cleanup986:
            add8877821 = ld8876820 + 2;
            frame0.var_m8 = add8877821;
            EAX_590_0496 = add8877821;
            EBP_116_0497 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8876_normal494 = frame0.var_m8;
    goto L_bb_456_normal;
L_bb_456_normal:
    add8877_normal495 = ld8876_normal494 + 2;
    frame0.var_m8 = add8877_normal495;
    EAX_590_0496 = add8877_normal495;
    EBP_116_0497 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_457;
L_bb_457:
    add8884498 = EBP_116_0497 + -112;
    if (((unsigned)EAX_590_0496 == 2)) {
        goto L_bb_459;
    } else {
        goto L_bb_458;
    }
L_bb_458:
    sub8891499 = add8884498 - 4;
    *(uint32_t *)((void*)sub8891499) = EAX_590_0496;
    *(uint32_t *)((void*)(sub8891499 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call8898500 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_460;
L_bb_459:
    *(uint32_t *)((void*)(add8884498 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call8911501 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_460;
L_bb_460:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7400U);
    call8924502 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7400U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_116_0497 + 0x6C)))) = 0;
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
seh_cleanup988:
                goto seh_cleanup989;
seh_cleanup989:
                ld8959844 = frame0.var_m8;
                goto seh_cleanup990;
seh_cleanup990:
                frame0.var_m8 = (ld8959844 + 2);
                EBP_117_0504 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld8959_normal503 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_468_normal;
L_bb_468_normal:
        frame0.var_m8 = (ld8959_normal503 + 2);
        EBP_117_0504 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8985505 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_117_0504 + 0x6C))));
    goto L_bb_471;
L_bb_471:
    if (((unsigned)ld8985505 == 7)) {
        goto L_bb_474;
    } else {
        goto L_bb_472;
    }
L_bb_472:
    *(uint32_t *)((char*)&frame0 + 40) = ld8985505;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call9000506 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_475;
L_bb_474:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9026507 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_475;
L_bb_475:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7410U);
    call9039508 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7410U));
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
        ld9094_normal509 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9094_normal509 + 2);
        goto L_bb_478_finally_after;
L_bb_478_finally_after:
        ld9072510 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9072510 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_481_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup994:
            goto seh_cleanup995;
seh_cleanup995:
            ld9107822 = frame0.var_m8;
            goto seh_cleanup996;
seh_cleanup996:
            add9108823 = ld9107822 + 5;
            frame0.var_m8 = add9108823;
            EAX_619_0513 = add9108823;
            EBP_121_0514 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9107_normal511 = frame0.var_m8;
    goto L_bb_482_normal;
L_bb_482_normal:
    add9108_normal512 = ld9107_normal511 + 5;
    frame0.var_m8 = add9108_normal512;
    EAX_619_0513 = add9108_normal512;
    EBP_121_0514 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_483;
L_bb_483:
    add9115515 = EBP_121_0514 + -112;
    if (((unsigned)EAX_619_0513 == 0xB)) {
        goto L_bb_485;
    } else {
        goto L_bb_484;
    }
L_bb_484:
    sub9122516 = add9115515 - 4;
    *(uint32_t *)((void*)sub9122516) = EAX_619_0513;
    *(uint32_t *)((void*)(sub9122516 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call9129517 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_486;
L_bb_485:
    *(uint32_t *)((void*)(add9115515 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9142518 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_486;
L_bb_486:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7420U);
    call9155519 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7420U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0514 + 0x6C)))) = 0;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0514 + 0x68)))) = 1;
    ld9180520 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0514 + 100))));
    if (((unsigned)ld9180520 == 0)) {
        goto L_bb_496;
    } else {
        goto L_bb_487;
    }
L_bb_487:
    if (((unsigned)ld9180520 != 1)) {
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
    ld9197521 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0514 + 0x6C))));
    EAX_630_0524 = ld9197521;
    goto L_bb_494;
L_bb_492:
    ld9203522 = frame0.var_m8;
    goto L_bb_493;
L_bb_493:
    add9204523 = ld9203522 + 0x2A;
    frame0.var_m8 = add9204523;
    EAX_630_0524 = add9204523;
    goto L_bb_494;
L_bb_487_phi_bb_494:
    EAX_630_0524 = 0;
    goto L_bb_494;
L_bb_494:
    if (((unsigned)EAX_630_0524 != 0)) {
        goto L_bb_494_phi_bb_497;
    } else {
        goto L_bb_495;
    }
L_bb_495:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9215525 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_498;
L_bb_496:
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0514 + 0x6C)))) = 100;
    EAX_632_0526 = 100;
    goto L_bb_497;
L_bb_494_phi_bb_497:
    EAX_632_0526 = EAX_630_0524;
    goto L_bb_497;
L_bb_497:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_632_0526;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call9236527 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_498;
L_bb_498:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7430U);
    call9250528 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7430U));
    frame0.var_m8 = 0;
    ld9270529 = frame0.var_m10;
    if (((unsigned)ld9270529 == 0)) {
        goto L_bb_506;
    } else {
        goto L_bb_499;
    }
L_bb_499:
    if (((unsigned)ld9270529 != 1)) {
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
    ld9299530 = frame0.var_m8;
    EAX_640_0531 = ld9299530;
    goto L_bb_504;
L_bb_499_phi_bb_504:
    EAX_640_0531 = 0;
    goto L_bb_504;
L_bb_504:
    if (((unsigned)EAX_640_0531 != 2)) {
        goto L_bb_504_phi_bb_507;
    } else {
        goto L_bb_505;
    }
L_bb_505:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9318532 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_508;
L_bb_506:
    frame0.var_m8 = 100;
    EAX_643_0533 = 100;
    goto L_bb_507;
L_bb_504_phi_bb_507:
    EAX_643_0533 = EAX_640_0531;
    goto L_bb_507;
L_bb_507:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_643_0533;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call9339534 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_508;
L_bb_508:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7440U);
    call9352535 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7440U));
    frame0.var_m8 = 0;
    ld9373536 = frame0.var_m10;
    if (((unsigned)ld9373536 == 0)) {
        goto L_bb_523;
    } else {
        goto L_bb_509;
    }
L_bb_509:
    if (((unsigned)ld9373536 != 1)) {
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
    ld9389537 = frame0.var_m8;
    EAX_661_0544 = ld9389537;
    goto L_bb_521;
L_bb_515:
    __try {
        ld9397538 = *((uint32_t volatile*)(&frame0.var_m8));
        add9398539 = ld9397538 + 10;
        frame0.var_m8 = add9398539;
        goto L_bb_516;
L_bb_516:
        add9405540 = add9398539 + 2;
        frame0.var_m8 = add9405540;
        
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
    ld9416541 = frame0.var_m8;
    EAX_659_0542 = (ld9416541 + 0x14);
    goto L_bb_520;
L_seh_try_end_70_3:
    __try {
        EAX_659_0542 = add9405540;
        goto L_bb_520;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_518;
    }
L_bb_520:
    add9419543 = EAX_659_0542 + 3;
    frame0.var_m8 = add9419543;
    EAX_661_0544 = add9419543;
    goto L_bb_521;
L_bb_509_phi_bb_521:
    EAX_661_0544 = 0;
    goto L_bb_521;
L_bb_521:
    if (((unsigned)EAX_661_0544 != 0)) {
        goto L_bb_521_phi_bb_524;
    } else {
        goto L_bb_522;
    }
L_bb_522:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9429545 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_525;
L_bb_523:
    frame0.var_m8 = 100;
    EAX_663_0546 = 100;
    goto L_bb_524;
L_bb_521_phi_bb_524:
    EAX_663_0546 = EAX_661_0544;
    goto L_bb_524;
L_bb_524:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_663_0546;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call9450547 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_525;
L_bb_525:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7450U);
    call9464548 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7450U));
    frame0.var_m8 = 0;
    ld9484549 = frame0.var_m10;
    if (((unsigned)ld9484549 == 0)) {
        goto L_bb_535;
    } else {
        goto L_bb_526;
    }
L_bb_526:
    if (((unsigned)ld9484549 != 1)) {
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
        ld9518_local_unwind550 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9518_local_unwind550 + 2);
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
    ld9512551 = frame0.var_m8;
    EAX_671_0552 = ld9512551;
    goto L_bb_532;
L_bb_526_phi_bb_532:
    EAX_671_0552 = 0;
    goto L_bb_532;
L_bb_532:
    if (((unsigned)EAX_671_0552 != 6)) {
        goto L_bb_532_phi_bb_536;
    } else {
        goto L_bb_533;
    }
L_bb_533:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9531553 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_537;
L_bb_535:
    frame0.var_m8 = 100;
    EAX_674_0554 = 100;
    goto L_bb_536;
L_bb_532_phi_bb_536:
    EAX_674_0554 = EAX_671_0552;
    goto L_bb_536;
L_bb_536:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_674_0554;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call9565555 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_537;
L_bb_537:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7460U);
    call9578556 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7460U));
    frame0.var_m8 = 0;
    ld9599557 = frame0.var_m10;
    if (((unsigned)ld9599557 == 0)) {
        goto L_bb_547;
    } else {
        goto L_bb_538;
    }
L_bb_538:
    if (((unsigned)ld9599557 != 1)) {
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
seh_cleanup1001:
            goto seh_cleanup1002;
seh_cleanup1002:
            ld9632824 = frame0.var_m8;
            goto seh_cleanup1003;
seh_cleanup1003:
            add9633825 = ld9632824 + 2;
            frame0.var_m8 = add9633825;
            EAX_687_0560 = add9633825;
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
    ld9632_normal558 = frame0.var_m8;
    goto L_bb_543_normal;
L_bb_543_normal:
    add9633_normal559 = ld9632_normal558 + 2;
    frame0.var_m8 = add9633_normal559;
    EAX_687_0560 = add9633_normal559;
    goto L_bb_544;
L_bb_544:
    EAX_688_0561 = EAX_687_0560;
    goto L_bb_545;
L_bb_538_phi_bb_545:
    EAX_688_0561 = 0;
    goto L_bb_545;
L_bb_545:
    if (((unsigned)EAX_688_0561 != 3)) {
        goto L_bb_545_phi_bb_548;
    } else {
        goto L_bb_546;
    }
L_bb_546:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9644562 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_549;
L_bb_547:
    frame0.var_m8 = 100;
    EAX_690_0563 = 100;
    goto L_bb_548;
L_bb_545_phi_bb_548:
    EAX_690_0563 = EAX_688_0561;
    goto L_bb_548;
L_bb_548:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_690_0563;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call9665564 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_549;
L_bb_549:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7470U);
    call9679565 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7470U));
    frame0.var_m8 = 0;
    ld9699566 = frame0.var_m10;
    if (((unsigned)ld9699566 == 0)) {
        goto L_bb_562;
    } else {
        goto L_bb_550;
    }
L_bb_550:
    if (((unsigned)ld9699566 != 1)) {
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
seh_cleanup1005:
                goto seh_cleanup1006;
seh_cleanup1006:
                ld9732845 = frame0.var_m8;
                goto seh_cleanup1007;
seh_cleanup1007:
                frame0.var_m8 = (ld9732845 + 2);
                EBP_139_0568 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld9732_normal567 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_556_normal;
L_bb_556_normal:
        frame0.var_m8 = (ld9732_normal567 + 2);
        EBP_139_0568 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9758569 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_139_0568 + 0x6C))));
    EAX_705_0570 = ld9758569;
    goto L_bb_560;
L_bb_550_phi_bb_560:
    EAX_705_0570 = 0;
    goto L_bb_560;
L_bb_560:
    if (((unsigned)EAX_705_0570 != 8)) {
        goto L_bb_560_phi_bb_563;
    } else {
        goto L_bb_561;
    }
L_bb_561:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9777571 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_564;
L_bb_562:
    frame0.var_m8 = 100;
    EAX_707_0572 = 100;
    goto L_bb_563;
L_bb_560_phi_bb_563:
    EAX_707_0572 = EAX_705_0570;
    goto L_bb_563;
L_bb_563:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_707_0572;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call9798573 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_564;
L_bb_564:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7480U);
    call9812574 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7480U));
    frame0.var_m8 = 0;
    ld9832575 = frame0.var_m10;
    if (((unsigned)ld9832575 == 0)) {
        goto L_bb_577;
    } else {
        goto L_bb_565;
    }
L_bb_565:
    if (((unsigned)ld9832575 != 1)) {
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
        ld9885_normal576 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9885_normal576 + 2);
        goto L_bb_569_finally_after;
L_bb_569_finally_after:
        ld9863577 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9863577 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_572_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1011:
            goto seh_cleanup1012;
seh_cleanup1012:
            ld9898826 = frame0.var_m8;
            goto seh_cleanup1013;
seh_cleanup1013:
            add9899827 = ld9898826 + 5;
            frame0.var_m8 = add9899827;
            EAX_721_0580 = add9899827;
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
    ld9898_normal578 = frame0.var_m8;
    goto L_bb_573_normal;
L_bb_573_normal:
    add9899_normal579 = ld9898_normal578 + 5;
    frame0.var_m8 = add9899_normal579;
    EAX_721_0580 = add9899_normal579;
    goto L_bb_574;
L_bb_574:
    EAX_722_0581 = EAX_721_0580;
    goto L_bb_575;
L_bb_565_phi_bb_575:
    EAX_722_0581 = 0;
    goto L_bb_575;
L_bb_575:
    if (((unsigned)EAX_722_0581 != 0xC)) {
        goto L_bb_575_phi_bb_578;
    } else {
        goto L_bb_576;
    }
L_bb_576:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call9910582 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_579;
L_bb_577:
    frame0.var_m8 = 100;
    EAX_724_0583 = 100;
    goto L_bb_578;
L_bb_575_phi_bb_578:
    EAX_724_0583 = EAX_722_0581;
    goto L_bb_578;
L_bb_578:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_724_0583;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call9931584 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_579;
L_bb_579:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7490U);
    call9945585 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7490U));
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
        call996613747586 = sub_401000(0);
        goto L_bb_580_seh_cont;
L_bb_580_seh_cont:
        frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call996613747586 != 0)) & 0x1))))) & 0x61) + 3);
        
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
seh_cleanup1015:
            goto seh_cleanup1016;
seh_cleanup1016:
            ld10031828 = frame0.var_m8;
            if (((unsigned)frame0.var_m2C != 0)) {
                goto seh_cleanup1017;
            } else {
                goto seh_cleanup1019;
            }
seh_cleanup1017:
            goto seh_cleanup1018;
seh_cleanup1018:
            goto seh_cleanup_done1020;
seh_cleanup1019:
            frame0.var_m8 = (ld10031828 + 5);
            goto seh_cleanup1018;
seh_cleanup_done1020:;
        }
    }
L_bb_584_normal:
    ld10031_normal587 = frame0.var_m8;
    if (((unsigned)frame0.var_m2C != 0)) {
        goto L_bb_581_finally_after;
    } else {
        goto L_bb_585_normal;
    }
L_bb_585_normal:
    frame0.var_m8 = (ld10031_normal587 + 5);
    goto L_bb_581_finally_after;
L_bb_581_finally_after:
    ld10003588 = frame0.var_m8;
    goto L_bb_582;
L_bb_582:
    if (((unsigned)ld10003588 == 8)) {
        goto L_bb_587;
    } else {
        goto L_bb_583;
    }
L_bb_583:
    *(uint32_t *)((char*)&frame0 + 40) = ld10003588;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call10016589 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_588;
L_bb_587:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call10050590 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_588;
L_bb_588:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A0U);
    call10063591 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A0U));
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
        EDI_15_0592 = 0;
        ESI_65_0593 = 0;
        neverd_seh_normal = 1;
        goto L_bb_590;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1022:
            goto seh_cleanup1023;
seh_cleanup1023:
            ld10175829 = frame0.var_m8;
            if (((unsigned)frame0.var_m30 != 0)) {
                goto seh_cleanup1024;
            } else {
                goto seh_cleanup1026;
            }
seh_cleanup1024:
            goto seh_cleanup1025;
seh_cleanup1025:
            goto seh_cleanup_done1027;
seh_cleanup1026:
            frame0.var_m8 = (ld10175829 + 5);
            goto seh_cleanup1025;
seh_cleanup_done1027:;
        }
    }
L_bb_590:
    neverd_seh_normal = 0;
    __try {
        if ((10 <= (unsigned)ESI_65_0593)) {
            goto L_bb_593;
        } else {
            goto L_bb_591;
        }
L_bb_591:
        *(uint32_t*)((char*)&frame0 + 40) = ESI_65_0593;
        call1009713748594 = sub_401000(ESI_65_0593);
        goto L_bb_591_seh_cont;
L_bb_591_seh_cont:
        if (((unsigned)call1009713748594 != (unsigned)ESI_65_0593)) {
            neverd_seh_normal = 1;
            goto L_bb_597;
        } else {
            goto L_bb_592;
        }
L_bb_592:
        frame0.var_m8 = (EDI_15_0592 + 3);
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
seh_cleanup1029:
            goto seh_cleanup1030;
seh_cleanup1030:
            ld10175829 = frame0.var_m8;
            if (((unsigned)frame0.var_m30 != 0)) {
                goto seh_cleanup1031;
            } else {
                goto seh_cleanup1033;
            }
seh_cleanup1031:
            goto seh_cleanup1032;
seh_cleanup1032:
            goto seh_cleanup_done1034;
seh_cleanup1033:
            frame0.var_m8 = (ld10175829 + 5);
            goto seh_cleanup1032;
seh_cleanup_done1034:;
        }
    }
L_bb_598_normal:
    ld10175_normal595 = frame0.var_m8;
    if (((unsigned)frame0.var_m30 != 0)) {
        goto L_bb_594_finally_after;
    } else {
        goto L_bb_599_normal;
    }
L_bb_599_normal:
    frame0.var_m8 = (ld10175_normal595 + 5);
    goto L_bb_594_finally_after;
L_bb_594_finally_after:
    ld10133596 = frame0.var_m8;
    goto L_bb_595;
L_bb_595:
    if (((unsigned)ld10133596 == 8)) {
        goto L_bb_601;
    } else {
        goto L_bb_596;
    }
L_bb_596:
    *(uint32_t *)((char*)&frame0 + 40) = ld10133596;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call10146597 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_602;
L_bb_597:
    neverd_seh_normal = 0;
    __try {
        add10157598 = EDI_15_0592 + 100;
        frame0.var_m8 = add10157598;
        add10164599 = ESI_65_0593 + 1;
        frame0.var_mC = add10164599;
        EDI_15_0592 = add10157598;
        ESI_65_0593 = add10164599;
        neverd_seh_normal = 1;
        goto L_bb_590;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1035:
            goto seh_cleanup1036;
seh_cleanup1036:
            ld10175829 = frame0.var_m8;
            if (((unsigned)frame0.var_m30 != 0)) {
                goto seh_cleanup1037;
            } else {
                goto seh_cleanup1039;
            }
seh_cleanup1037:
            goto seh_cleanup1038;
seh_cleanup1038:
            goto seh_cleanup_done1040;
seh_cleanup1039:
            frame0.var_m8 = (ld10175829 + 5);
            goto seh_cleanup1038;
seh_cleanup_done1040:;
        }
    }
L_bb_601:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call10194600 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_602;
L_bb_602:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B0U);
    call10207601 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B0U));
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
        ld10232602 = *((uint32_t volatile*)(&frame0.var_m10));
        frame0.var_m8 = 100;
        if (((unsigned)ld10232602 != 1)) {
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
seh_cleanup1041:
            goto seh_cleanup1042;
seh_cleanup1042:
            ld10291830 = frame0.var_m8;
            if (((unsigned)frame0.var_m34 != 0)) {
                goto seh_cleanup1043;
            } else {
                goto seh_cleanup1045;
            }
seh_cleanup1043:
            goto seh_cleanup1044;
seh_cleanup1044:
            goto seh_cleanup_done1046;
seh_cleanup1045:
            frame0.var_m8 = (ld10291830 + 5);
            goto seh_cleanup1044;
seh_cleanup_done1046:;
        }
    }
L_bb_609_normal:
    ld10291_normal603 = frame0.var_m8;
    if (((unsigned)frame0.var_m34 != 0)) {
        goto L_bb_606_finally_after;
    } else {
        goto L_bb_610_normal;
    }
L_bb_610_normal:
    frame0.var_m8 = (ld10291_normal603 + 5);
    goto L_bb_606_finally_after;
L_bb_606_finally_after:
    ld10263604 = frame0.var_m8;
    goto L_bb_607;
L_bb_607:
    if (((unsigned)ld10263604 == 8)) {
        goto L_bb_612;
    } else {
        goto L_bb_608;
    }
L_bb_608:
    *(uint32_t *)((char*)&frame0 + 40) = ld10263604;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call10276605 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_613;
L_bb_612:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call10310606 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_613;
L_bb_613:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C0U);
    call10323607 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C0U));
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
            call1034913749608 = sub_401000(0);
            goto L_bb_615_seh_cont;
L_bb_615_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1034913749608 != 0)) & 0x1))))) & 0x61) + 3);
            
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
seh_cleanup1048:
                goto seh_cleanup1049;
seh_cleanup1049:
                ld10412846 = frame0.var_m8;
                if (((unsigned)frame0.var_m38 != 0)) {
                    goto seh_cleanup1050;
                } else {
                    goto seh_cleanup1052;
                }
seh_cleanup1050:
                goto seh_cleanup1051;
seh_cleanup1051:
                goto seh_cleanup_done1053;
seh_cleanup1052:
                frame0.var_m8 = (ld10412846 + 5);
                goto seh_cleanup1051;
seh_cleanup_done1053:;
            }
        }
L_bb_619_normal:
        neverd_seh_normal = 0;
        ld10412_normal609 = *((uint32_t volatile*)(&frame0.var_m8));
        ld10418_normal610 = *((uint32_t volatile*)(&frame0.var_m38));
        if (((unsigned)ld10418_normal610 != 0)) {
            goto L_bb_616_finally_after;
        } else {
            goto L_bb_620_normal;
        }
L_bb_620_normal:
        frame0.var_m8 = (ld10412_normal609 + 5);
        goto L_bb_616_finally_after;
L_bb_616_finally_after:
        ld10386611 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_617;
L_bb_617:
        *(uint32_t*)((char*)&frame0 + 40) = ld10386611;
        call1039313750612 = sub_401000(ld10386611);
        goto L_bb_617_seh_cont;
L_bb_617_seh_cont:
        if (((unsigned)call1039313750612 != (unsigned)ld10386611)) {
            goto L_bb_622;
        } else {
            goto L_bb_618;
        }
L_bb_618:
        ESI_70_0613 = (ld10386611 + 3);
        goto L_bb_623;
L_bb_622:
        ESI_70_0613 = (ld10386611 + 100);
        goto L_bb_623;
L_bb_623:
        frame0.var_m8 = ESI_70_0613;
        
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
seh_cleanup1055:
            goto seh_cleanup1056;
seh_cleanup1056:
            ld10481831 = frame0.var_m8;
            if (((unsigned)frame0.var_m3C != 0)) {
                goto seh_cleanup1057;
            } else {
                goto seh_cleanup1059;
            }
seh_cleanup1057:
            goto seh_cleanup1058;
seh_cleanup1058:
            goto seh_cleanup_done1060;
seh_cleanup1059:
            frame0.var_m8 = (ld10481831 + 5);
            goto seh_cleanup1058;
seh_cleanup_done1060:;
        }
    }
L_bb_627_normal:
    ld10481_normal614 = frame0.var_m8;
    if (((unsigned)frame0.var_m3C != 0)) {
        goto L_bb_624_finally_after;
    } else {
        goto L_bb_628_normal;
    }
L_bb_628_normal:
    frame0.var_m8 = (ld10481_normal614 + 5);
    goto L_bb_624_finally_after;
L_bb_624_finally_after:
    ld10453615 = frame0.var_m8;
    goto L_bb_625;
L_bb_625:
    if (((unsigned)ld10453615 == 0x10)) {
        goto L_bb_630;
    } else {
        goto L_bb_626;
    }
L_bb_626:
    *(uint32_t *)((char*)&frame0 + 40) = ld10453615;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call10466616 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_631;
L_bb_630:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call10500617 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_631;
L_bb_631:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D0U);
    call10513618 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D0U));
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
            call1053913751619 = sub_401000(0);
            goto L_bb_633_seh_cont;
L_bb_633_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1053913751619 != 0)) & 0x1))))) & 0x61) + 3);
            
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
seh_cleanup1062:
                goto seh_cleanup1063;
seh_cleanup1063:
                if (((unsigned)frame0.var_m40 != 0)) {
                    goto seh_cleanup1064;
                } else {
                    goto seh_cleanup1065;
                }
seh_cleanup1064:
                goto seh_cleanup_done1066;
seh_cleanup1065:
                frame0.var_m8 += 5;
                neverd_seh_normal = 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_642;
                #endif
seh_cleanup_done1066:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_640_normal:
        neverd_seh_normal = 0;
        ld10636_normal620 = *((uint32_t volatile*)(&frame0.var_m40));
        if (((unsigned)ld10636_normal620 != 0)) {
            goto L_bb_635;
        } else {
            goto L_bb_641_normal;
        }
L_bb_641_normal:
        ld10644_normal621 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10644_normal621 + 5);
        neverd_seh_normal = 1;
        goto L_bb_642;
L_bb_635:
        ld10577622 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10577622 + 100);
        neverd_seh_normal = 1;
        goto L_bb_636;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1069:
            goto seh_cleanup1070;
seh_cleanup1070:
            ld10658832 = frame0.var_m8;
            if (((unsigned)frame0.var_m44 != 0)) {
                goto seh_cleanup1071;
            } else {
                goto seh_cleanup1073;
            }
seh_cleanup1071:
            goto seh_cleanup1072;
seh_cleanup1072:
            goto seh_cleanup_done1074;
seh_cleanup1073:
            frame0.var_m8 = (ld10658832 + 5);
            goto seh_cleanup1072;
seh_cleanup_done1074:;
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
seh_cleanup1076:
            goto seh_cleanup1077;
seh_cleanup1077:
            ld10658832 = frame0.var_m8;
            if (((unsigned)frame0.var_m44 != 0)) {
                goto seh_cleanup1078;
            } else {
                goto seh_cleanup1080;
            }
seh_cleanup1078:
            goto seh_cleanup1079;
seh_cleanup1079:
            goto seh_cleanup_done1081;
seh_cleanup1080:
            frame0.var_m8 = (ld10658832 + 5);
            goto seh_cleanup1079;
seh_cleanup_done1081:;
        }
    }
L_bb_644_normal:
    ld10658_normal623 = frame0.var_m8;
    if (((unsigned)frame0.var_m44 != 0)) {
        goto L_bb_637_finally_after;
    } else {
        goto L_bb_645_normal;
    }
L_bb_645_normal:
    frame0.var_m8 = (ld10658_normal623 + 5);
    goto L_bb_637_finally_after;
L_bb_637_finally_after:
    ld10607624 = frame0.var_m8;
    goto L_bb_638;
L_bb_638:
    if (((unsigned)ld10607624 == 0xD)) {
        goto L_bb_647;
    } else {
        goto L_bb_639;
    }
L_bb_639:
    *(uint32_t *)((char*)&frame0 + 40) = ld10607624;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call10620625 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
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
seh_cleanup1082:
            goto seh_cleanup1083;
seh_cleanup1083:
            ld10658832 = frame0.var_m8;
            if (((unsigned)frame0.var_m44 != 0)) {
                goto seh_cleanup1084;
            } else {
                goto seh_cleanup1086;
            }
seh_cleanup1084:
            goto seh_cleanup1085;
seh_cleanup1085:
            goto seh_cleanup_done1087;
seh_cleanup1086:
            frame0.var_m8 = (ld10658832 + 5);
            goto seh_cleanup1085;
seh_cleanup_done1087:;
        }
    }
L_bb_647:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call10677626 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_648;
L_bb_648:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E0U);
    call10690627 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E0U));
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
        ld10725628 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld10730629 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld10735630 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld10725628, ld10730629, (const uintptr_t *)(uintptr_t)(ld10735630));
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
    ld10760632 = frame0.var_m8;
    EAX_805_0636 = ld10760632;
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
        ld10779633 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10779633 + 3);
        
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
seh_cleanup1088:
            goto seh_cleanup1089;
seh_cleanup1089:
            ld10834833 = frame0.var_m8;
            if (((unsigned)frame0.var_m48 != 0)) {
                goto seh_cleanup1090;
            } else {
                goto seh_cleanup1092;
            }
seh_cleanup1090:
            goto seh_cleanup1091;
seh_cleanup1091:
            goto seh_cleanup_done1093;
seh_cleanup1092:
            frame0.var_m8 = (ld10834833 + 5);
            goto seh_cleanup1091;
seh_cleanup_done1093:;
        }
    }
L_bb_658_normal:
    ld10834_normal634 = frame0.var_m8;
    if (((unsigned)frame0.var_m48 != 0)) {
        goto L_bb_654_finally_after;
    } else {
        goto L_bb_659_normal;
    }
L_bb_659_normal:
    frame0.var_m8 = (ld10834_normal634 + 5);
    goto L_bb_654_finally_after;
L_bb_654_finally_after:
    ld10804635 = frame0.var_m8;
    goto L_bb_655;
L_bb_655:
    EAX_805_0636 = ld10804635;
    goto L_bb_656;
L_bb_656:
    if (((unsigned)EAX_805_0636 == 9)) {
        goto L_bb_661;
    } else {
        goto L_bb_657;
    }
L_bb_657:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_805_0636;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call10819637 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_662;
L_bb_661:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call10853638 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_662;
L_bb_662:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F0U);
    call10866639 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F0U));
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
seh_cleanup1095:
            goto seh_cleanup1096;
seh_cleanup1096:
            if (((unsigned)frame0.var_m4C != 0)) {
                goto seh_cleanup1097;
            } else {
                goto seh_cleanup1099;
            }
seh_cleanup1097:
            goto seh_cleanup1098;
seh_cleanup1098:
            goto seh_cleanup_done1106;
seh_cleanup1099:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            seh_inner_normal872 = 0;
            __try {
                frame0.var_m50 = 1;
                ld10948835 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld10948835 + 3);
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal872 = 1;
            } __finally {
                if (!seh_inner_normal872) {
seh_cleanup1108:
                    goto seh_cleanup1109;
seh_cleanup1109:
                    ld10979_nested834 = frame0.var_m8;
                    if (((unsigned)frame0.var_m50 != 0)) {
                        goto seh_cleanup1110;
                    } else {
                        goto seh_cleanup1112;
                    }
seh_cleanup1110:
                    goto seh_cleanup1111;
seh_cleanup1111:
                    goto seh_cleanup_done1113;
seh_cleanup1112:
                    frame0.var_m8 = (ld10979_nested834 + 5);
                    goto seh_cleanup1111;
seh_cleanup_done1113:;
                }
            }
            goto seh_cleanup1100;
seh_cleanup1100:
            frame0.var_m50 = 0;
            goto seh_cleanup1101;
seh_cleanup1101:
            ld10979_normal836 = frame0.var_m8;
            if (((unsigned)frame0.var_m50 != 0)) {
                goto seh_cleanup1102;
            } else {
                goto seh_cleanup1105;
            }
seh_cleanup1102:
            goto seh_cleanup1103;
seh_cleanup1103:
            goto seh_cleanup1104;
seh_cleanup1104:
            goto seh_cleanup1098;
seh_cleanup1105:
            frame0.var_m8 = (ld10979_normal836 + 5);
            goto seh_cleanup1103;
seh_cleanup_done1106:;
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
        ld10948_normal640 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10948_normal640 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_670_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1116:
            goto seh_cleanup1117;
seh_cleanup1117:
            ld10979837 = frame0.var_m8;
            if (((unsigned)frame0.var_m50 != 0)) {
                goto seh_cleanup1118;
            } else {
                goto seh_cleanup1120;
            }
seh_cleanup1118:
            goto seh_cleanup1119;
seh_cleanup1119:
            goto seh_cleanup_done1121;
seh_cleanup1120:
            frame0.var_m8 = (ld10979837 + 5);
            goto seh_cleanup1119;
seh_cleanup_done1121:;
        }
    }
L_bb_670_normal:
    frame0.var_m50 = 0;
    goto L_bb_671_normal_normal;
L_bb_671_normal_normal:
    ld10979_normal_normal641 = frame0.var_m8;
    if (((unsigned)frame0.var_m50 != 0)) {
        goto L_bb_664_finally_after;
    } else {
        goto L_bb_672_normal_normal;
    }
L_bb_672_normal_normal:
    frame0.var_m8 = (ld10979_normal_normal641 + 5);
    goto L_bb_664_finally_after;
L_bb_664_finally_after:
    ld10907642 = frame0.var_m8;
    goto L_bb_665;
L_bb_665:
    if (((unsigned)ld10907642 == 9)) {
        goto L_bb_676;
    } else {
        goto L_bb_666;
    }
L_bb_666:
    *(uint32_t *)((char*)&frame0 + 40) = ld10907642;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call10920643 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_677;
L_bb_676:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call11004644 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_677;
L_bb_677:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7500U);
    call11017645 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7500U));
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U);
    call11030646 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U));
    frame0.var_mF0 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7510U);
    call11043647 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7510U));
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
        ld11078648 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld11083649 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld11088650 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld11078648, ld11083649, (const uintptr_t *)(uintptr_t)(ld11088650));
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
    ld11113652 = frame0.var_m8;
    EAX_838_0661 = ld11113652;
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
        ld11128653 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11128653 + 3);
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        frame0.var_mF0 = 0;
        frame0.var_mF4 = -1073741675;
        ld11151654 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld11156655 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld11161656 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld11151654, ld11156655, (const uintptr_t *)(uintptr_t)(ld11161656));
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
    ld11186658 = frame0.var_m8;
    EAX_837_0660 = ld11186658;
    goto L_bb_686;
L_bb_685:
    add11200659 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    EAX_837_0660 = add11200659;
    goto L_bb_686;
L_bb_686:
    EAX_838_0661 = EAX_837_0660;
    goto L_bb_687;
L_bb_687:
    if (((unsigned)EAX_838_0661 == 9)) {
        goto L_bb_689;
    } else {
        goto L_bb_688;
    }
L_bb_688:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_838_0661;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call11220662 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_690;
L_bb_689:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call11233663 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_690;
L_bb_690:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7520U);
    call11246664 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7520U));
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
        ld11266665 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11266665 + 1);
        goto L_bb_696;
L_bb_696:
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        frame0.var_mF0 = 0;
        frame0.var_mF4 = -1073741675;
        ld11290666 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld11295667 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld11300668 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld11290666, ld11295667, (const uintptr_t *)(uintptr_t)(ld11300668));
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
    ld11324670 = frame0.var_m8;
    EAX_850_0672 = ld11324670;
    goto L_bb_700;
L_bb_699:
    add11331671 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_850_0672 = add11331671;
    goto L_bb_700;
L_bb_700:
    if (((unsigned)EAX_850_0672 == 3)) {
        goto L_bb_702;
    } else {
        goto L_bb_701;
    }
L_bb_701:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_850_0672;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call11351673 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_703;
L_bb_702:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call11364674 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_703;
L_bb_703:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7530U);
    call11377675 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7530U));
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U);
    call11390676 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U));
    frame0.var_mF0 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7540U);
    call11403677 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7540U));
    frame0.var_mF4 = 0;
    frame0.var_mF8 = 0;
    frame0.var_mFC = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    ld11425678 = 0;
    for (unsigned image_byte910 = 0; image_byte910 < 4; ++image_byte910)
        ((uint8_t*)&ld11425678)[image_byte910] = ((volatile uint8_t*)(unk_400000 + 28860))[image_byte910];
    call11430679 = _controlfp_s(((char*)&frame0 + 244), 0, 0);
    frame0.var_m100 = 0x8001F;
    and11449680 = (*(uint32_t *)((char*)&frame0 + 244)) & -5;
    frame0.var_m104 = and11449680;
    frame0.var_m108 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11468681 = _controlfp_s(((char*)&frame0 + 244), and11449680, 0x8001F);
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_704;
L_bb_704:
    __try {
        memptr11487682 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 36))));
        *(uint64_t*)memptr11487682 = 0x7E444ECD0D33972B;
        call1149713756683 = sub_401010(0xD33972B, 0x7E444ECD);
        goto L_bb_704_seh_cont;
L_bb_704_seh_cont:
        x87_narrow684 = neverd_x87_narrow64((long double)call1149713756683);
        v685 = 0;
        { double bitcast_source911 = x87_narrow684;
            __builtin_memcpy(&v685, &bitcast_source911, 8);
        }
        *(uint64_t*)((char*)&frame0 + 120) = v685;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_705;
L_bb_705:
        __try {
            memptr11519686 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 36))));
            *(uint64_t*)memptr11519686 = 0x3FF0000000000000;
            call1152913757687 = sub_401010(0, 0x3FF00000);
            goto L_bb_705_seh_cont;
L_bb_705_seh_cont:
            x87_narrow11542688 = neverd_x87_narrow64((long double)call1152913757687);
            v689 = 0;
            { double bitcast_source912 = x87_narrow11542688;
                __builtin_memcpy(&v689, &bitcast_source912, 8);
            }
            *(uint64_t*)((char*)&frame0 + 120) = v689;
            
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
        ld11553690 = *((uint32_t volatile*)(&frame0.var_m8));
        add11555691 = ld11553690 + 3;
        frame0.var_m8 = add11555691;
        goto L_bb_708;
L_bb_708:
        ld11561692 = 0;
        for (unsigned image_byte913 = 0; image_byte913 < 4; ++image_byte913)
            ((uint8_t*)&ld11561692)[image_byte913] = ((volatile uint8_t*)(unk_400000 + 28860))[image_byte913];
        EDI_24_0693 = ld11561692;
        ESI_82_0694 = add11555691;
        goto L_bb_709;
L_seh_try_end_95_1:
        __try {
            EDI_24_0693 = ld11425678;
            ESI_82_0694 = 0;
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
    add11570695 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    goto L_bb_712;
L_bb_712:
    ld11576696 = 0;
    for (unsigned image_byte914 = 0; image_byte914 < 4; ++image_byte914)
        ((uint8_t*)&ld11576696)[image_byte914] = ((volatile uint8_t*)(unk_400000 + 28860))[image_byte914];
    EDI_26_0697 = ld11576696;
    ESI_85_0698 = add11570695;
    goto L_bb_713;
L_seh_try_end_94_2:
    __try {
        EDI_26_0697 = EDI_24_0693;
        ESI_85_0698 = ESI_82_0694;
        goto L_bb_713;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_711;
    }
L_bb_713:
    if (((unsigned)ESI_85_0698 == 1)) {
        goto L_bb_715;
    } else {
        goto L_bb_714;
    }
L_bb_714:
    *(uint32_t *)((char*)&frame0 + 40) = ESI_85_0698;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call11591699 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_716;
L_bb_715:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call11604700 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_716;
L_bb_716:
    *(uint32_t *)((char*)&frame0 + 40) = 0x8001F;
    ld11621701 = *(uint32_t *)((char*)&frame0 + 244);
    *(uint32_t *)((char*)&frame0 + 36) = ld11621701;
    frame0.var_mF0 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11639702 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t))(EDI_26_0697))((uint32_t)(uintptr_t)(((char*)&frame0 + 244)), ld11621701, 0x8001F);
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7550U);
    call11652703 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7550U));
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
                ld11721847 = *(uint32_t *)((char*)&frame0 + 36);
                ld11726848 = *(uint32_t *)((char*)&frame0 + 40);
                RaiseException(-1073741675, frame0.var_mF0, ld11721847, (const uintptr_t *)(uintptr_t)(ld11726848));
            }
        }
L_bb_721_normal:
        ld11694_normal704 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11694_normal704 + 3);
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        frame0.var_mF0 = 0;
        frame0.var_mF4 = -1073741675;
        ld11716_normal705 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld11721_normal706 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld11726_normal707 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld11716_normal705, ld11721_normal706, (const uintptr_t *)(uintptr_t)(ld11726_normal707));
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
    ld11687709 = frame0.var_m8;
    ESI_87_062 = ESI_85_0698;
    ESI_87_062_known63 = 1;
    EAX_884_0712 = ld11687709;
    goto L_bb_724;
L_bb_723:
    add11753711 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    ESI_87_062 = 0;
    ESI_87_062_known63 = 0;
    EAX_884_0712 = add11753711;
    goto L_bb_724;
L_bb_724:
    if (((unsigned)EAX_884_0712 == 10)) {
        goto L_bb_726;
    } else {
        goto L_bb_725;
    }
L_bb_725:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_884_0712;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call11773713 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_727;
L_bb_726:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call11786714 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_727;
L_bb_727:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7560U);
    call11799715 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7560U));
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
            ld11833716 = *((uint32_t volatile*)(&frame0.var_mF0));
            ld11838717 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            ld11843718 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            RaiseException(-1073741675, ld11833716, ld11838717, (const uintptr_t *)(uintptr_t)(ld11843718));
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
                ld11912850 = *(uint32_t *)((char*)&frame0 + 36);
                ld11917851 = *(uint32_t *)((char*)&frame0 + 40);
                RaiseException(-1073741675, frame0.var_mF0, ld11912850, (const uintptr_t *)(uintptr_t)(ld11917851));
            }
        }
L_bb_733_normal:
        ld11885_normal720 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11885_normal720 + 3);
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        frame0.var_mF0 = 0;
        frame0.var_mF4 = -1073741675;
        ld11907_normal721 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld11912_normal722 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld11917_normal723 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld11907_normal721, ld11912_normal722, (const uintptr_t *)(uintptr_t)(ld11917_normal723));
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
    ld11878725 = frame0.var_m8;
    ESI_89_064 = ESI_87_062_known63 ? (ESI_87_062) : 0;
    ESI_89_064_known65 = ESI_87_062_known63;
    EAX_896_0728 = ld11878725;
    goto L_bb_736;
L_bb_735:
    add11944727 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    ESI_89_064 = 0;
    ESI_89_064_known65 = 0;
    EAX_896_0728 = add11944727;
    goto L_bb_736;
L_bb_736:
    if (((unsigned)EAX_896_0728 == 10)) {
        goto L_bb_738;
    } else {
        goto L_bb_737;
    }
L_bb_737:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_896_0728;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call11964729 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_739;
L_bb_738:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call11977730 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_739;
L_bb_739:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7570U);
    call11990731 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7570U));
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
            goto L_bb_743_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 3;
                ld12045853 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12056854 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18))) = (ld12056854 + ld12045853);
                frame0.var_m8 += 13;
            }
        }
L_bb_743_normal:
        ld12029_normal732 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12029_normal732 + 3);
        ld12041_normal733 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12045_normal734 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12041_normal733))));
        ld12051_normal735 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12056_normal736 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12051_normal735))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld12051_normal735)) = (ld12056_normal736 + ld12045_normal734);
        ld12067_normal737 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12067_normal737 + 0xD);
        goto L_bb_742_finally_after;
L_bb_742_finally_after:
        ld12023738 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12081739 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_746;
L_bb_746:
    ld12092740 = frame0.var_m18;
    ESI_92_066 = ld12092740;
    ESI_92_066_known67 = 1;
    EAX_913_0741 = add12081739;
    goto L_bb_747;
L_seh_try_end_100_3:
    __try {
        ESI_92_066 = ESI_89_064_known65 ? (ESI_89_064) : 0;
        ESI_92_066_known67 = ESI_89_064_known65;
        EAX_913_0741 = ld12023738;
        goto L_bb_747;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_745;
    }
L_bb_747:
    if (((unsigned)EAX_913_0741 == 10)) {
        goto L_bb_749;
    } else {
        goto L_bb_748;
    }
L_bb_748:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_913_0741;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call12107742 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_750;
L_bb_749:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call12120743 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_750;
L_bb_750:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7580U);
    call12133744 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7580U));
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
            ld12157745 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12161746 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12157745))));
            zext1216268 = ESI_92_066_known67 ? ((uint64_t)((uint32_t)(ESI_92_066))) : 0;
            zext1216268_known69 = ESI_92_066_known67;
            ld12165747 = *((uint32_t volatile*)((void*)zext1216268));
            zext1216870 = ESI_92_066_known67 ? ((uint64_t)((uint32_t)(ESI_92_066))) : 0;
            zext1216870_known71 = ESI_92_066_known67;
            *(uint32_t*)(void*)zext1216870 = (ld12165747 + ld12161746);
            ld12176748 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld12176748 + 0xD);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_754_normal;
        } __finally {
            if (!neverd_seh_normal) {
                ld12203855 = frame0.var_m18;
                frame0.var_m8 += 3;
                ld12225856 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12230857 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12203855)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12203855))) = (ld12230857 + ld12225856);
                frame0.var_m8 += 13;
            }
        }
L_bb_754_normal:
        ld12209_normal749 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12209_normal749 + 3);
        ld12221_normal750 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12225_normal751 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12221_normal750))));
        zext12227_normal72 = ESI_92_066_known67 ? ((uint64_t)((uint32_t)(ESI_92_066))) : 0;
        zext12227_normal72_known73 = ESI_92_066_known67;
        ld12230_normal752 = *((uint32_t volatile*)((void*)zext12227_normal72));
        zext12233_normal74 = ESI_92_066_known67 ? ((uint64_t)((uint32_t)(ESI_92_066))) : 0;
        zext12233_normal74_known75 = ESI_92_066_known67;
        *(uint32_t*)(void*)zext12233_normal74 = (ld12230_normal752 + ld12225_normal751);
        ld12241_normal753 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12241_normal753 + 0xD);
        goto L_bb_753_finally_after;
L_bb_753_finally_after:
        ld12197754 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12255755 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_757;
L_bb_757:
    ld12266756 = frame0.var_m18;
    ESI_95_076 = ld12266756;
    ESI_95_076_known77 = 1;
    EAX_933_0757 = add12255755;
    goto L_bb_758;
L_seh_try_end_102_3:
    __try {
        ESI_95_076 = ESI_92_066_known67 ? (ESI_92_066) : 0;
        ESI_95_076_known77 = ESI_92_066_known67;
        EAX_933_0757 = ld12197754;
        goto L_bb_758;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_756;
    }
L_bb_758:
    if (((unsigned)EAX_933_0757 == 10)) {
        goto L_bb_760;
    } else {
        goto L_bb_759;
    }
L_bb_759:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_933_0757;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call12281758 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_761;
L_bb_760:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call12294759 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_761;
L_bb_761:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7590U);
    call12307760 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7590U));
    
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
            ld12323761 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12327762 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12323761))));
            zext1232878 = ESI_95_076_known77 ? ((uint64_t)((uint32_t)(ESI_95_076))) : 0;
            zext1232878_known79 = ESI_95_076_known77;
            ld12331763 = *((uint32_t volatile*)((void*)zext1232878));
            zext1233580 = ESI_95_076_known77 ? ((uint64_t)((uint32_t)(ESI_95_076))) : 0;
            zext1233580_known81 = ESI_95_076_known77;
            *(uint32_t*)(void*)zext1233580 = (ld12331763 + ld12327762);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_766_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1134:
                goto seh_cleanup1135;
seh_cleanup1135:
                ld12360859 = frame0.var_m18;
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal873 = 0;
                __try {
                    frame0.var_m8 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal873 = 1;
                } __finally {
                    if (!seh_inner_normal873) {
seh_cleanup1143:
                        goto seh_cleanup1144;
seh_cleanup1144:
                        ld12419_nested858 = frame0.var_m8;
                        if (((unsigned)ld12419_nested858 == 0)) {
                            goto seh_cleanup1145;
                        } else {
                            goto seh_cleanup1147;
                        }
seh_cleanup1145:
                        goto seh_cleanup1146;
seh_cleanup1146:
                        goto seh_cleanup_done1148;
seh_cleanup1147:
                        frame0.var_m8 = (ld12419_nested858 + 1);
                        goto seh_cleanup1146;
seh_cleanup_done1148:;
                    }
                }
                goto seh_cleanup1136;
seh_cleanup1136:
                goto seh_cleanup1137;
seh_cleanup1137:
                ld12419_normal862 = frame0.var_m8;
                if (((unsigned)ld12419_normal862 == 0)) {
                    goto seh_cleanup1138;
                } else {
                    goto seh_cleanup1141;
                }
seh_cleanup1138:
                goto seh_cleanup1139;
seh_cleanup1139:
                goto seh_cleanup1140;
seh_cleanup1140:
                frame0.var_m8 += 1;
                ld12395860 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12400861 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12360859)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12360859))) = (ld12400861 + ld12395860);
                goto seh_cleanup_done1142;
seh_cleanup1141:
                frame0.var_m8 = (ld12419_normal862 + 1);
                goto seh_cleanup1139;
seh_cleanup_done1142:;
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
seh_cleanup1151:
                goto seh_cleanup1152;
seh_cleanup1152:
                ld12419863 = frame0.var_m8;
                if (((unsigned)ld12419863 == 0)) {
                    goto seh_cleanup1153;
                } else {
                    goto seh_cleanup1155;
                }
seh_cleanup1153:
                goto seh_cleanup1154;
seh_cleanup1154:
                goto seh_cleanup_done1156;
seh_cleanup1155:
                frame0.var_m8 = (ld12419863 + 1);
                goto seh_cleanup1154;
seh_cleanup_done1156:;
            }
        }
L_bb_768_finally_after_normal:
        ld12379_normal764 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12379_normal764 + 1);
        ld12391_normal765 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12395_normal766 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12391_normal765))));
        zext12397_normal82 = ESI_95_076_known77 ? ((uint64_t)((uint32_t)(ESI_95_076))) : 0;
        zext12397_normal82_known83 = ESI_95_076_known77;
        ld12400_normal767 = *((uint32_t volatile*)((void*)zext12397_normal82));
        zext12404_normal84 = ESI_95_076_known77 ? ((uint64_t)((uint32_t)(ESI_95_076))) : 0;
        zext12404_normal84_known85 = ESI_95_076_known77;
        *(uint32_t*)(void*)zext12404_normal84 = (ld12400_normal767 + ld12395_normal766);
        goto L_bb_764_finally_after;
L_bb_769_normal_normal:
        ld12413_normal_normal768 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12419_normal_normal769 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12419_normal_normal769 == 0)) {
            goto L_bb_768_finally_after_normal;
        } else {
            goto L_bb_770_normal_normal;
        }
L_bb_770_normal_normal:
        frame0.var_m8 = (ld12419_normal_normal769 + 1);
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
    ld12353770 = frame0.var_m8;
    EAX_954_0772 = ld12353770;
    goto L_bb_774;
L_bb_773:
    add12440771 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_954_0772 = add12440771;
    goto L_bb_774;
L_bb_774:
    if (((unsigned)EAX_954_0772 == 2)) {
        goto L_bb_776;
    } else {
        goto L_bb_775;
    }
L_bb_775:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_954_0772;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call12460773 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_777;
L_bb_776:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call12473774 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_777;
L_bb_777:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A0U);
    call12486775 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A0U));
    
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
            ld12513776 = *((uint32_t volatile*)(&frame0.var_mF0));
            ld12518777 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            ld12523778 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            RaiseException(-1073741675, ld12513776, ld12518777, (const uintptr_t *)(uintptr_t)(ld12523778));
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
seh_cleanup1157:
                goto seh_cleanup1158;
seh_cleanup1158:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal874 = 0;
                __try {
                    frame0.var_m8 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal874 = 1;
                } __finally {
                    if (!seh_inner_normal874) {
seh_cleanup1167:
                        goto seh_cleanup1168;
seh_cleanup1168:
                        ld12634_nested864 = frame0.var_m8;
                        if (((unsigned)ld12634_nested864 == 0)) {
                            goto seh_cleanup1169;
                        } else {
                            goto seh_cleanup1171;
                        }
seh_cleanup1169:
                        goto seh_cleanup1170;
seh_cleanup1170:
                        goto seh_cleanup_done1172;
seh_cleanup1171:
                        frame0.var_m8 = (ld12634_nested864 + 1);
                        goto seh_cleanup1170;
seh_cleanup_done1172:;
                    }
                }
                goto seh_cleanup1159;
seh_cleanup1159:
                goto seh_cleanup1160;
seh_cleanup1160:
                ld12634_normal868 = frame0.var_m8;
                if (((unsigned)ld12634_normal868 == 0)) {
                    goto seh_cleanup1161;
                } else {
                    goto seh_cleanup1165;
                }
seh_cleanup1161:
                goto seh_cleanup1162;
seh_cleanup1162:
                goto seh_cleanup1163;
seh_cleanup1163:
                frame0.var_m8 += 1;
                *(uint32_t *)((char*)&frame0 + 40) = 0;
                *(uint32_t *)((char*)&frame0 + 36) = 0;
                frame0.var_mF0 = 0;
                frame0.var_mF4 = -1073741675;
                ld12604865 = *(uint32_t *)((char*)&frame0 + 36);
                ld12609866 = *(uint32_t *)((char*)&frame0 + 40);
                RaiseException(-1073741675, frame0.var_mF0, ld12604865, (const uintptr_t *)(uintptr_t)(ld12609866));
                goto seh_cleanup1164;
seh_cleanup1164:
                goto seh_cleanup_done1166;
seh_cleanup1165:
                frame0.var_m8 = (ld12634_normal868 + 1);
                goto seh_cleanup1162;
seh_cleanup_done1166:;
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
seh_cleanup1175:
                goto seh_cleanup1176;
seh_cleanup1176:
                ld12634869 = frame0.var_m8;
                if (((unsigned)ld12634869 == 0)) {
                    goto seh_cleanup1177;
                } else {
                    goto seh_cleanup1179;
                }
seh_cleanup1177:
                goto seh_cleanup1178;
seh_cleanup1178:
                goto seh_cleanup_done1180;
seh_cleanup1179:
                frame0.var_m8 = (ld12634869 + 1);
                goto seh_cleanup1178;
seh_cleanup_done1180:;
            }
        }
L_bb_785_finally_after_normal:
        ld12577_normal780 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12577_normal780 + 1);
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        frame0.var_mF0 = 0;
        frame0.var_mF4 = -1073741675;
        ld12599_normal781 = *((uint32_t volatile*)(&frame0.var_mF0));
        ld12604_normal782 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        ld12609_normal783 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        RaiseException(-1073741675, ld12599_normal781, ld12604_normal782, (const uintptr_t *)(uintptr_t)(ld12609_normal783));
        goto L_bb_781;
L_bb_786_normal_normal:
        ld12634_normal_normal785 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12634_normal_normal785 == 0)) {
            goto L_bb_785_finally_after_normal;
        } else {
            goto L_bb_787_normal_normal;
        }
L_bb_787_normal_normal:
        frame0.var_m8 = (ld12634_normal_normal785 + 1);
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
    ld12557786 = frame0.var_m8;
    EAX_973_0788 = ld12557786;
    goto L_bb_791;
L_bb_790:
    add12655787 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_973_0788 = add12655787;
    goto L_bb_791;
L_bb_791:
    if (((unsigned)EAX_973_0788 == 2)) {
        goto L_bb_793;
    } else {
        goto L_bb_792;
    }
L_bb_792:
    *(uint32_t *)((char*)&frame0 + 40) = EAX_973_0788;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call12675789 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
    goto L_bb_794;
L_bb_793:
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    call12688790 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U));
    goto L_bb_794;
L_bb_794:
    call12699791 = sub_404680();
    call12709792 = sub_404B10();
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B0U);
    call12721793 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B0U));
    goto L_bb_795;
L_bb_795:
    return 0;
L_bb_796:
    ld12761794 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = (ld12761794 + 1);
    *(uint32_t *)((char*)&frame0 + 40) = 1;
    add12772795 = EBP_57_0227 + -100;
    *(uint32_t *)((char*)&frame0 + 36) = add12772795;
    _longjmpex((int32_t *)(uintptr_t)(add12772795), 1);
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
        ld12787796 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))) = (ld12787796 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_800_normal;
    } __finally {
        if (!neverd_seh_normal) {
            ld12810814 = frame0.var_m8;
            frame0.var_m8 = (ld12810814 + 1);
            *(uint32_t *)((char*)&frame0 + 40) = 1;
            *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
            __builtin_unreachable();
        }
    }
L_bb_800_normal:
    ld12810_normal797 = frame0.var_m8;
    goto L_bb_801_normal;
L_bb_801_normal:
    frame0.var_m8 = (ld12810_normal797 + 1);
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
            ld12852798 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))) = (ld12852798 + 1);
            *(uint32_t*)((char*)&frame0 + 40) = 0;
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            frame0.var_mF0 = 0;
            frame0.var_mF4 = -1073741675;
            ld12874799 = *((uint32_t volatile*)(&frame0.var_mF0));
            ld12879800 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            ld12884801 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            RaiseException(-1073741675, ld12874799, ld12879800, (const uintptr_t *)(uintptr_t)(ld12884801));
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
        ld12920_normal803 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12920_normal803 + 1);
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
                ld12971804 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld12971804 + 1);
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
    EBP_201_0806 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_912_0807 = (uint32_t)(uintptr_t)(((char*)&frame0 + 36));
    goto L_bb_815;
L_seh_try_begin_39_1:
    EBP_201_0806 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_912_0807 = (uint32_t)(uintptr_t)(((char*)&frame0 + 44));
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
                    ld13013808 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_201_0806 + 0x6C)))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_201_0806 + 0x6C))) = (ld13013808 + 1);
                    add13021809 = EBP_201_0806 + 0x6C;
                    sub13023810 = ESP_912_0807 - 4;
                    *(uint32_t*)(void*)sub13023810 = add13021809;
                    add13027811 = EBP_201_0806 + -100;
                    *(uint32_t*)(void*)(sub13023810 - 4) = add13027811;
                    call1304013766812 = sub_4011B0(add13027811, add13021809);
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
                    ld13066871 = frame0.var_m8;
                    frame0.var_m8 = (ld13066871 + 1);
                    *(uint32_t *)((char*)&frame0 + 40) = 1;
                    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_821_normal:
            neverd_seh_normal = 0;
            frame0.var_m8 = (call1304013766812 + 1);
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

    call0 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75D8U));
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403CE0, 0x403D89) */
void sub_403CE0(uint32_t arg0, uint32_t arg1) {
    void* memptr1007;
    uint32_t ld1010;
    uint32_t ld115_normal1;
    void* memptr121_normal8;
    uint32_t ld122_normal2;
    uint32_t ld127_normal3;
    uint32_t ld135_normal4;
    uint32_t ld1619;
    void* memptr16910;
    void* memptr12111;
    uint32_t ld12212;
    void* memptr13413;
    uint32_t arg0_filter14;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

L_frame_setup:
    arg0_filter14 = arg0;
    __try {
L_seh_try_begin_1_0:
        __try {
L_bb_3:
            frame0.var_m20 = 1;
            memptr1007 = (void*)arg1;
            ld1010 = *((uint32_t volatile*)(memptr1007));
            *(uint32_t*)memptr1007 = (ld1010 + 1);
            frame0.var_m20 = 0;
        } __finally {
            if (AbnormalTermination()) {
                if (!(frame0.var_m20)) {
                    goto L_bb_9;
                }
                memptr12111 = (void*)arg0;
                ld12212 = *(uint32_t *)memptr12111;
                if ((unsigned)ld12212 == 1) {
                    goto L_bb_7;
                } else {
                    goto L_bb_8;
                }
L_bb_8:
                memptr13413 = (void*)arg1;
                *(uint32_t *)memptr13413 += 1;
L_bb_9:
                goto seh_finally_end17; /* __finally */
L_bb_7:
                *(uint32_t *)memptr12111 = (ld12212 + 1);
                /* __finally */
seh_finally_end17:;
            }
        }
        ld115_normal1 = *((uint32_t volatile*)(&frame0.var_m20));
        if (!(ld115_normal1)) {
            goto L_bb_4_finally_after;
        }
        memptr121_normal8 = (void*)arg0;
        ld122_normal2 = *((uint32_t volatile*)(memptr121_normal8));
        if ((unsigned)ld122_normal2 == 1) {
            ld127_normal3 = *((uint32_t volatile*)(memptr121_normal8));
            *(uint32_t*)memptr121_normal8 = (ld127_normal3 + 1);
        } else {
            ld135_normal4 = *((uint32_t volatile*)(memptr1007));
            *(uint32_t*)memptr1007 = (ld135_normal4 + 1);
        }
L_bb_4_finally_after:
    } __except ((int32_t)sub_403CE0_seh_filter_4209998((void *)GetExceptionInformation(), &arg0_filter14, &frame0)) {
L_bb_13:
        ld1619 = *(uint32_t *)((void*)arg0);
        if ((unsigned)ld1619 != 2) {
            memptr16910 = (void*)arg1;
            *(uint32_t *)memptr16910 += 1;
        }
        goto L_bb_15;
    }
L_bb_15:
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
    void* memptr1394;
    uint32_t ld1405;
    uint32_t ld161_normal6;
    void* memptr167_normal7;
    uint32_t ld168_normal8;
    uint32_t ld173_normal9;
    uint32_t ld211_normal10;
    uint32_t ld221_normal11;
    void* memptr229_normal12;
    uint32_t ld230_normal13;
    uint8_t ne231_normal_not14;
    void* memptr229_normal_memptr13915;
    uint32_t ld244_normal16;
    uint32_t ld221_local_unwind17;
    void* memptr229_local_unwind18;
    uint32_t ld230_local_unwind19;
    uint32_t ld236_local_unwind20;
    void* memptr243_local_unwind21;
    uint32_t ld244_local_unwind22;
    void* memptr26923;
    void* memptr22924;
    uint32_t ld23025;
    void* memptr24326;
    void* memptr16727;
    uint32_t ld16828;
    void* memptr21029;
    uint32_t arg0_filter30;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter30 = arg0;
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
                frame0.var_m20 = 1;
                memptr1394 = (void*)arg1;
                ld1405 = *((uint32_t volatile*)(memptr1394));
                *(uint32_t*)memptr1394 = (ld1405 + 1);
                frame0.var_m20 = 0;
                neverd_seh_normal = 1;
                goto L_bb_7_normal;
            } __finally {
                if (!neverd_seh_normal) {
seh_cleanup31:
                    if (((unsigned)frame0.var_m20 == 0)) {
                        goto seh_cleanup32;
                    } else {
                        goto seh_cleanup33;
                    }
seh_cleanup32:
                    goto seh_cleanup_done36;
seh_cleanup33:
                    memptr16727 = (void*)arg0;
                    ld16828 = *(uint32_t *)memptr16727;
                    if (((unsigned)ld16828 == 3)) {
                        goto seh_cleanup34;
                    } else {
                        goto seh_cleanup35;
                    }
seh_cleanup34:
                    *(uint32_t *)memptr16727 = (ld16828 + 3);
                    neverd_seh_normal = 1;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_bb_15_local_unwind;
                    #endif
seh_cleanup35:
                    memptr21029 = (void*)arg1;
                    *(uint32_t *)memptr21029 += 1;
                    goto seh_cleanup32;
seh_cleanup_done36:;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
L_bb_7_normal:
            neverd_seh_normal = 0;
            ld161_normal6 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld161_normal6 == 0)) {
                goto L_bb_5_finally_after;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            memptr167_normal7 = (void*)arg0;
            ld168_normal8 = *((uint32_t volatile*)(memptr167_normal7));
            if (((unsigned)ld168_normal8 == 3)) {
                goto L_bb_9_normal;
            } else {
                goto L_bb_13_normal;
            }
L_bb_9_normal:
            ld173_normal9 = *((uint32_t volatile*)(memptr167_normal7));
            *(uint32_t*)memptr167_normal7 = (ld173_normal9 + 3);
            neverd_seh_normal = 1;
            goto L_bb_15_local_unwind;
L_bb_13_normal:
            ld211_normal10 = *((uint32_t volatile*)(memptr1394));
            *(uint32_t*)memptr1394 = (ld211_normal10 + 1);
            goto L_bb_5_finally_after;
L_bb_5_finally_after:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_15_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup38:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup39;
                } else {
                    goto seh_cleanup40;
                }
seh_cleanup39:
                goto seh_cleanup_done43;
seh_cleanup40:
                memptr22924 = (void*)arg0;
                ld23025 = *(uint32_t *)memptr22924;
                if (((unsigned)ld23025 == 6)) {
                    goto seh_cleanup41;
                } else {
                    goto seh_cleanup42;
                }
seh_cleanup41:
                *(uint32_t *)memptr22924 = (ld23025 + 3);
                goto seh_cleanup_done43;
seh_cleanup42:
                memptr24326 = (void*)arg1;
                *(uint32_t *)memptr24326 += 1;
                goto seh_cleanup39;
seh_cleanup_done43:;
            }
        }
L_bb_15_normal:
        ld221_normal11 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld221_normal11 == 0)) {
            goto L_common_ret;
        } else {
            goto L_bb_16_normal;
        }
L_bb_16_normal:
        memptr229_normal12 = (void*)arg0;
        ld230_normal13 = *((uint32_t volatile*)(memptr229_normal12));
        ne231_normal_not14 = (unsigned)ld230_normal13 == 6;
        memptr229_normal_memptr13915 = ne231_normal_not14 ? memptr229_normal12 : memptr1394;
        ld244_normal16 = *((uint32_t volatile*)(memptr229_normal_memptr13915));
        *(uint32_t*)memptr229_normal_memptr13915 = (ld244_normal16 + (ne231_normal_not14 ? 3 : 1));
        goto L_common_ret;
L_bb_15_local_unwind:
        ld221_local_unwind17 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld221_local_unwind17 == 0)) {
            goto L_common_ret;
        } else {
            goto L_bb_16_local_unwind;
        }
L_bb_16_local_unwind:
        memptr229_local_unwind18 = (void*)arg0;
        ld230_local_unwind19 = *((uint32_t volatile*)(memptr229_local_unwind18));
        if (((unsigned)ld230_local_unwind19 == 6)) {
            goto L_bb_17_local_unwind;
        } else {
            goto L_bb_18_local_unwind;
        }
L_bb_17_local_unwind:
        ld236_local_unwind20 = *((uint32_t volatile*)(memptr229_local_unwind18));
        *(uint32_t*)memptr229_local_unwind18 = (ld236_local_unwind20 + 3);
        goto L_common_ret;
L_bb_18_local_unwind:
        memptr243_local_unwind21 = (void*)arg1;
        ld244_local_unwind22 = *((uint32_t volatile*)(memptr243_local_unwind21));
        *(uint32_t*)memptr243_local_unwind21 = (ld244_local_unwind22 + 1);
        goto L_common_ret;
    } __except ((int32_t)sub_403E40_seh_filter_4210441((void *)GetExceptionInformation(), &arg0_filter30, &frame0)) {
        goto L_bb_23;
    }
L_common_ret:
    return;
L_bb_23:
    memptr26923 = (void*)arg1;
    *(uint32_t *)memptr26923 += 1;
    goto L_common_ret;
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
    void* memptr1212;
    uint32_t ld1223;
    uint32_t ld143_normal4;
    void* memptr149_normal5;
    uint32_t ld150_normal6;
    uint8_t ne_normal_not7;
    void* memptr149_normal_memptr1218;
    uint32_t ld163_normal9;
    uint32_t ld173_normal10;
    void* memptr181_normal11;
    uint32_t ld182_normal12;
    uint32_t ld188_normal13;
    uint32_t ld196_normal14;
    void* memptr22115;
    void* memptr18116;
    uint32_t ld18217;
    void* memptr19518;
    void* memptr14919;
    uint32_t ld15020;
    void* memptr16221;
    uint32_t arg0_filter22;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_23;
        #endif
        __try {
            __try {
                frame0.var_m24 = 1;
                frame0.var_m20 = 1;
                memptr1212 = (void*)arg1;
                ld1223 = *((uint32_t volatile*)(memptr1212));
                *(uint32_t*)memptr1212 = (ld1223 + 1);
                frame0.var_m20 = 0;
                neverd_seh_normal = 1;
                goto L_bb_7_normal;
            } __finally {
                if (!neverd_seh_normal) {
seh_cleanup23:
                    if (((unsigned)frame0.var_m20 == 0)) {
                        goto seh_cleanup24;
                    } else {
                        goto seh_cleanup25;
                    }
seh_cleanup24:
                    goto seh_cleanup_done28;
seh_cleanup25:
                    memptr14919 = (void*)arg0;
                    ld15020 = *(uint32_t *)memptr14919;
                    if (((unsigned)ld15020 == 5)) {
                        goto seh_cleanup26;
                    } else {
                        goto seh_cleanup27;
                    }
seh_cleanup26:
                    *(uint32_t *)memptr14919 = (ld15020 + 5);
                    goto seh_cleanup_done28;
seh_cleanup27:
                    memptr16221 = (void*)arg1;
                    *(uint32_t *)memptr16221 += 1;
                    goto seh_cleanup24;
seh_cleanup_done28:;
                }
            }
L_bb_7_normal:
            neverd_seh_normal = 0;
            ld143_normal4 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld143_normal4 == 0)) {
                goto L_bb_5_finally_after;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            memptr149_normal5 = (void*)arg0;
            ld150_normal6 = *((uint32_t volatile*)(memptr149_normal5));
            ne_normal_not7 = (unsigned)ld150_normal6 == 5;
            memptr149_normal_memptr1218 = ne_normal_not7 ? memptr149_normal5 : memptr1212;
            ld163_normal9 = *((uint32_t volatile*)(memptr149_normal_memptr1218));
            *(uint32_t*)memptr149_normal_memptr1218 = (ld163_normal9 + (ne_normal_not7 ? 5 : 1));
            goto L_bb_5_finally_after;
L_bb_5_finally_after:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_12_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup30:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup31;
                } else {
                    goto seh_cleanup32;
                }
seh_cleanup31:
                goto seh_cleanup_done35;
seh_cleanup32:
                memptr18116 = (void*)arg0;
                ld18217 = *(uint32_t *)memptr18116;
                if (((unsigned)ld18217 == 10)) {
                    goto seh_cleanup33;
                } else {
                    goto seh_cleanup34;
                }
seh_cleanup33:
                *(uint32_t *)memptr18116 = 0xF;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_23;
                #endif
seh_cleanup34:
                memptr19518 = (void*)arg1;
                *(uint32_t *)memptr19518 += 1;
                goto seh_cleanup31;
seh_cleanup_done35:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_12_normal:
        ld173_normal10 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld173_normal10 == 0)) {
            goto L_bb_23;
        } else {
            goto L_bb_13_normal;
        }
L_bb_13_normal:
        memptr181_normal11 = (void*)arg0;
        ld182_normal12 = *((uint32_t volatile*)(memptr181_normal11));
        if (((unsigned)ld182_normal12 == 10)) {
            goto L_bb_14_normal;
        } else {
            goto L_bb_15_normal;
        }
L_bb_14_normal:
        ld188_normal13 = *((uint32_t volatile*)(memptr181_normal11));
        *(uint32_t*)memptr181_normal11 = (ld188_normal13 + 5);
        goto L_bb_23;
L_bb_15_normal:
        ld196_normal14 = *((uint32_t volatile*)(memptr1212));
        *(uint32_t*)memptr1212 = (ld196_normal14 + 1);
        goto L_bb_23;
    } __except ((int32_t)sub_404040_seh_filter_4210921((void *)GetExceptionInformation(), &arg0_filter22, &frame0)) {
        goto L_bb_21;
    }
L_bb_21:
    memptr22115 = (void*)arg1;
    *(uint32_t *)memptr22115 += 1;
    goto L_bb_23;
L_bb_23:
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
    void* memptr1452;
    uint32_t ld1463;
    uint32_t ld160_normal4;
    void* memptr166_normal5;
    uint32_t ld167_normal6;
    uint32_t ld172_normal7;
    uint32_t ld180_normal8;
    void* memptr2119;
    uint32_t ld21210;
    uint32_t ld231_normal11;
    void* memptr239_normal12;
    uint32_t ld240_normal13;
    uint32_t ld246_normal14;
    void* memptr253_normal15;
    uint32_t ld254_normal16;
    void* memptr27917;
    void* memptr23918;
    uint32_t ld24019;
    void* memptr25320;
    void* memptr16621;
    uint32_t ld16722;
    void* memptr17923;
    uint32_t arg0_filter31924;
    uint32_t arg0_filter25;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter31924 = arg0;
    arg0_filter25 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_28;
        #endif
        __try {
            __try {
                frame0.var_m24 = 1;
                goto L_bb_5;
L_bb_5:
                __try {
                    frame0.var_m20 = 1;
                    memptr1452 = (void*)arg1;
                    ld1463 = *((uint32_t volatile*)(memptr1452));
                    *(uint32_t*)memptr1452 = (ld1463 + 1);
                    frame0.var_m20 = 0;
                    neverd_seh_normal = 1;
                    goto L_bb_7_normal;
                } __finally {
                    if (!neverd_seh_normal) {
seh_cleanup26:
                        if (((unsigned)frame0.var_m20 == 0)) {
                            goto seh_cleanup27;
                        } else {
                            goto seh_cleanup28;
                        }
seh_cleanup27:
                        goto seh_cleanup_done31;
seh_cleanup28:
                        memptr16621 = (void*)arg0;
                        ld16722 = *(uint32_t *)memptr16621;
                        if (((unsigned)ld16722 == 7)) {
                            goto seh_cleanup29;
                        } else {
                            goto seh_cleanup30;
                        }
seh_cleanup29:
                        *(uint32_t *)memptr16621 = (ld16722 + 7);
                        memptr17923 = (void*)arg1;
                        *(uint32_t *)memptr17923 += 1;
                        goto seh_cleanup_done31;
seh_cleanup30:
                        *(uint32_t *)memptr16621 = (ld16722 + 10);
                        goto seh_cleanup27;
seh_cleanup_done31:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld160_normal4 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld160_normal4 == 0)) {
                    goto L_bb_15;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                memptr166_normal5 = (void*)arg0;
                ld167_normal6 = *((uint32_t volatile*)(memptr166_normal5));
                ld172_normal7 = *((uint32_t volatile*)(memptr166_normal5));
                if (((unsigned)ld167_normal6 == 7)) {
                    goto L_bb_9_normal;
                } else {
                    goto L_bb_10_normal;
                }
L_bb_9_normal:
                *(uint32_t*)memptr166_normal5 = (ld172_normal7 + 7);
                ld180_normal8 = *((uint32_t volatile*)(memptr1452));
                *(uint32_t*)memptr1452 = (ld180_normal8 + 1);
                goto L_bb_15;
L_bb_10_normal:
                *(uint32_t*)memptr166_normal5 = (ld172_normal7 + 10);
                goto L_bb_15;
            } __except ((int32_t)sub_404200_seh_filter_4211340((void *)GetExceptionInformation(), &arg0_filter25, &frame0)) {
                goto L_bb_13;
            }
L_bb_13:
            memptr2119 = (void*)arg1;
            ld21210 = *((uint32_t volatile*)(memptr2119));
            *(uint32_t*)memptr2119 = (ld21210 + 1);
            goto L_bb_15;
L_bb_15:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_17_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup33:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup34;
                } else {
                    goto seh_cleanup35;
                }
seh_cleanup34:
                goto seh_cleanup_done38;
seh_cleanup35:
                memptr23918 = (void*)arg0;
                ld24019 = *(uint32_t *)memptr23918;
                if (((unsigned)ld24019 == 0x1C)) {
                    goto seh_cleanup36;
                } else {
                    goto seh_cleanup37;
                }
seh_cleanup36:
                *(uint32_t *)memptr23918 = (ld24019 + 7);
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_28;
                #endif
seh_cleanup37:
                memptr25320 = (void*)arg1;
                *(uint32_t *)memptr25320 += 1;
                goto seh_cleanup34;
seh_cleanup_done38:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_17_normal:
        ld231_normal11 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld231_normal11 == 0)) {
            goto L_bb_28;
        } else {
            goto L_bb_18_normal;
        }
L_bb_18_normal:
        memptr239_normal12 = (void*)arg0;
        ld240_normal13 = *((uint32_t volatile*)(memptr239_normal12));
        if (((unsigned)ld240_normal13 == 0x1C)) {
            goto L_bb_19_normal;
        } else {
            goto L_bb_20_normal;
        }
L_bb_19_normal:
        ld246_normal14 = *((uint32_t volatile*)(memptr239_normal12));
        *(uint32_t*)memptr239_normal12 = (ld246_normal14 + 7);
        goto L_bb_28;
L_bb_20_normal:
        memptr253_normal15 = (void*)arg1;
        ld254_normal16 = *((uint32_t volatile*)(memptr253_normal15));
        *(uint32_t*)memptr253_normal15 = (ld254_normal16 + 1);
        goto L_bb_28;
    } __except ((int32_t)sub_404200_seh_filter_4211423((void *)GetExceptionInformation(), &arg0_filter31924, &frame0)) {
        goto L_bb_26;
    }
L_bb_26:
    memptr27917 = (void*)arg1;
    *(uint32_t *)memptr27917 += 1;
    goto L_bb_28;
L_bb_28:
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
    void* memptr1452;
    uint32_t ld1463;
    uint32_t ld160_normal4;
    void* memptr166_normal5;
    uint32_t ld167_normal6;
    uint32_t ld172_normal7;
    uint32_t ld180_normal8;
    void* memptr2139;
    uint32_t ld21410;
    uint32_t ld233_normal11;
    void* memptr241_normal12;
    uint32_t ld242_normal13;
    uint32_t ld248_normal14;
    void* memptr255_normal15;
    uint32_t ld256_normal16;
    void* memptr27917;
    void* memptr24118;
    uint32_t ld24219;
    void* memptr25520;
    void* memptr16621;
    uint32_t ld16722;
    void* memptr17923;
    uint32_t arg0_filter31824;
    uint32_t arg0_filter25;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter31824 = arg0;
    arg0_filter25 = arg0;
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
                    memptr1452 = (void*)arg1;
                    ld1463 = *((uint32_t volatile*)(memptr1452));
                    *(uint32_t*)memptr1452 = (ld1463 + 1);
                    frame0.var_m20 = 0;
                    neverd_seh_normal = 1;
                    goto L_bb_7_normal;
                } __finally {
                    if (!neverd_seh_normal) {
seh_cleanup26:
                        if (((unsigned)frame0.var_m20 == 0)) {
                            goto seh_cleanup27;
                        } else {
                            goto seh_cleanup28;
                        }
seh_cleanup27:
                        goto seh_cleanup_done31;
seh_cleanup28:
                        memptr16621 = (void*)arg0;
                        ld16722 = *(uint32_t *)memptr16621;
                        if (((unsigned)ld16722 == 9)) {
                            goto seh_cleanup29;
                        } else {
                            goto seh_cleanup30;
                        }
seh_cleanup29:
                        *(uint32_t *)memptr16621 = (ld16722 + 9);
                        memptr17923 = (void*)arg1;
                        *(uint32_t *)memptr17923 += 1;
                        goto seh_cleanup_done31;
seh_cleanup30:
                        *(uint32_t *)memptr16621 = (ld16722 + 10);
                        goto seh_cleanup27;
seh_cleanup_done31:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld160_normal4 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld160_normal4 == 0)) {
                    goto L_bb_17;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                memptr166_normal5 = (void*)arg0;
                ld167_normal6 = *((uint32_t volatile*)(memptr166_normal5));
                ld172_normal7 = *((uint32_t volatile*)(memptr166_normal5));
                if (((unsigned)ld167_normal6 == 9)) {
                    goto L_bb_9_normal;
                } else {
                    goto L_bb_10_normal;
                }
L_bb_9_normal:
                *(uint32_t*)memptr166_normal5 = (ld172_normal7 + 9);
                ld180_normal8 = *((uint32_t volatile*)(memptr1452));
                *(uint32_t*)memptr1452 = (ld180_normal8 + 1);
                goto L_bb_17;
L_bb_10_normal:
                *(uint32_t*)memptr166_normal5 = (ld172_normal7 + 10);
                goto L_bb_17;
            } __except ((int32_t)sub_404440_seh_filter_4211916((void *)GetExceptionInformation(), &arg0_filter25, &frame0)) {
                goto L_bb_15;
            }
L_bb_15:
            memptr2139 = (void*)arg1;
            ld21410 = *((uint32_t volatile*)(memptr2139));
            *(uint32_t*)memptr2139 = (ld21410 + 1);
            goto L_bb_17;
L_bb_17:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_19_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup33:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup34;
                } else {
                    goto seh_cleanup35;
                }
seh_cleanup34:
                goto seh_cleanup_done38;
seh_cleanup35:
                memptr24118 = (void*)arg0;
                ld24219 = *(uint32_t *)memptr24118;
                if (((unsigned)ld24219 == 0x24)) {
                    goto seh_cleanup36;
                } else {
                    goto seh_cleanup37;
                }
seh_cleanup36:
                *(uint32_t *)memptr24118 = 0x2D;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_27;
                #endif
seh_cleanup37:
                memptr25520 = (void*)arg1;
                *(uint32_t *)memptr25520 += 1;
                goto seh_cleanup34;
seh_cleanup_done38:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_19_normal:
        ld233_normal11 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld233_normal11 == 0)) {
            goto L_bb_27;
        } else {
            goto L_bb_20_normal;
        }
L_bb_20_normal:
        memptr241_normal12 = (void*)arg0;
        ld242_normal13 = *((uint32_t volatile*)(memptr241_normal12));
        if (((unsigned)ld242_normal13 == 0x24)) {
            goto L_bb_21_normal;
        } else {
            goto L_bb_22_normal;
        }
L_bb_21_normal:
        ld248_normal14 = *((uint32_t volatile*)(memptr241_normal12));
        *(uint32_t*)memptr241_normal12 = (ld248_normal14 + 9);
        goto L_bb_27;
L_bb_22_normal:
        memptr255_normal15 = (void*)arg1;
        ld256_normal16 = *((uint32_t volatile*)(memptr255_normal15));
        *(uint32_t*)memptr255_normal15 = (ld256_normal16 + 1);
        goto L_bb_27;
    } __except ((int32_t)sub_404440_seh_filter_4212002((void *)GetExceptionInformation(), &arg0_filter31824, &frame0)) {
        goto L_bb_25;
    }
L_bb_25:
    memptr27917 = (void*)arg1;
    *(uint32_t *)memptr27917 += 1;
    goto L_bb_27;
L_bb_27:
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
    uint32_t call0;
    uint32_t call3952;
    uint32_t ld4063;
    uint32_t _sink4;
    uint32_t call4245;
    uint32_t call4316;
    uint32_t call4608;
    uint32_t ld4719;
    uint32_t _sink7810;
    uint32_t call49111;
    uint32_t call49812;
    uint32_t call52714;
    uint32_t ld53815;
    uint32_t _sink7916;
    uint32_t call55817;
    uint32_t call56518;
    uint32_t call59420;
    uint32_t ld60521;
    uint32_t _sink8022;
    uint32_t call62523;
    uint32_t call63224;
    uint32_t call66126;
    uint32_t ld67227;
    uint32_t _sink8128;
    uint32_t call69229;
    uint32_t call69930;
    uint32_t call72832;
    uint32_t ld73933;
    uint32_t _sink8234;
    uint32_t call75935;
    uint32_t call76636;
    uint32_t call79538;
    uint32_t ld80639;
    uint32_t _sink8340;
    uint32_t call82641;
    uint32_t call83342;
    uint32_t call86244;
    uint32_t ld87345;
    uint32_t _sink8446;
    uint32_t call89347;
    uint32_t call90048;
    uint32_t call92950;
    uint32_t ld94051;
    uint32_t _sink8552;
    uint32_t call96053;
    uint32_t call96754;
    uint32_t call99656;
    uint32_t ld100757;
    uint32_t _sink8658;
    uint32_t call105159;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m34;
        uint32_t var_m30;
        uint8_t gap14[12];
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

L_frame_setup:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75ECU);
    call0 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75ECU));
    frame0.var_m20 = 0;
    goto L_bb_2;
L_bb_2:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403CE0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_5;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_4;
    }
L_bb_4:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU);
    call3952 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_5;
L_bb_5:
    ld4063 = frame0.var_m20;
    if (((unsigned)ld4063 == 2)) {
        goto L_bb_8;
    } else {
        goto L_bb_7;
    }
L_bb_7:
    frame0.var_m30 = ld4063;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    _sink4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    goto L_bb_9;
L_bb_8:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    _sink4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    goto L_bb_9;
L_bb_9:
    call4245 = sub_403CA0(_sink4);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7614U);
    call4316 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7614U));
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
    call4608 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_14;
L_bb_14:
    ld4719 = frame0.var_m20;
    if (((unsigned)ld4719 == 2)) {
        goto L_bb_16;
    } else {
        goto L_bb_15;
    }
L_bb_15:
    frame0.var_m30 = ld4719;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    _sink7810 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    goto L_bb_17;
L_bb_16:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    _sink7810 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    goto L_bb_17;
L_bb_17:
    call49111 = sub_403CA0(_sink7810);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7624U);
    call49812 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7624U));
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
    call52714 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_22;
L_bb_22:
    ld53815 = frame0.var_m20;
    if (((unsigned)ld53815 == 9)) {
        goto L_bb_24;
    } else {
        goto L_bb_23;
    }
L_bb_23:
    frame0.var_m30 = ld53815;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    _sink7916 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    goto L_bb_25;
L_bb_24:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    _sink7916 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    goto L_bb_25;
L_bb_25:
    call55817 = sub_403CA0(_sink7916);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7634U);
    call56518 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7634U));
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
    call59420 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_30;
L_bb_30:
    ld60521 = frame0.var_m20;
    if (((unsigned)ld60521 == 0xC)) {
        goto L_bb_32;
    } else {
        goto L_bb_31;
    }
L_bb_31:
    frame0.var_m30 = ld60521;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    _sink8022 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    goto L_bb_33;
L_bb_32:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    _sink8022 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    goto L_bb_33;
L_bb_33:
    call62523 = sub_403CA0(_sink8022);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7644U);
    call63224 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7644U));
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
    call66126 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_38;
L_bb_38:
    ld67227 = frame0.var_m20;
    if (((unsigned)ld67227 == 0xF)) {
        goto L_bb_40;
    } else {
        goto L_bb_39;
    }
L_bb_39:
    frame0.var_m30 = ld67227;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    _sink8128 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    goto L_bb_41;
L_bb_40:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    _sink8128 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    goto L_bb_41;
L_bb_41:
    call69229 = sub_403CA0(_sink8128);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7654U);
    call69930 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7654U));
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
    call72832 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_46;
L_bb_46:
    ld73933 = frame0.var_m20;
    if (((unsigned)ld73933 == 0x12)) {
        goto L_bb_48;
    } else {
        goto L_bb_47;
    }
L_bb_47:
    frame0.var_m30 = ld73933;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    _sink8234 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    goto L_bb_49;
L_bb_48:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    _sink8234 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    goto L_bb_49;
L_bb_49:
    call75935 = sub_403CA0(_sink8234);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7664U);
    call76636 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7664U));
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
    call79538 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_54;
L_bb_54:
    ld80639 = frame0.var_m20;
    if (((unsigned)ld80639 == 0x23)) {
        goto L_bb_56;
    } else {
        goto L_bb_55;
    }
L_bb_55:
    frame0.var_m30 = ld80639;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    _sink8340 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    goto L_bb_57;
L_bb_56:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    _sink8340 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    goto L_bb_57;
L_bb_57:
    call82641 = sub_403CA0(_sink8340);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7674U);
    call83342 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7674U));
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
    call86244 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_62;
L_bb_62:
    ld87345 = frame0.var_m20;
    if (((unsigned)ld87345 == 0x28)) {
        goto L_bb_64;
    } else {
        goto L_bb_63;
    }
L_bb_63:
    frame0.var_m30 = ld87345;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    _sink8446 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    goto L_bb_65;
L_bb_64:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    _sink8446 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    goto L_bb_65;
L_bb_65:
    call89347 = sub_403CA0(_sink8446);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7684U);
    call90048 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7684U));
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
    call92950 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_70;
L_bb_70:
    ld94051 = frame0.var_m20;
    if (((unsigned)ld94051 == 0x2D)) {
        goto L_bb_72;
    } else {
        goto L_bb_71;
    }
L_bb_71:
    frame0.var_m30 = ld94051;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    _sink8552 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    goto L_bb_73;
L_bb_72:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    _sink8552 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    goto L_bb_73;
L_bb_73:
    call96053 = sub_403CA0(_sink8552);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7694U);
    call96754 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7694U));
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
    call99656 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    goto L_bb_78;
L_bb_78:
    ld100757 = frame0.var_m20;
    if (((unsigned)ld100757 == 0x32)) {
        goto L_bb_81;
    } else {
        goto L_bb_79;
    }
L_bb_79:
    frame0.var_m30 = ld100757;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    _sink8658 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    goto L_common_ret;
L_common_ret:
    call105159 = sub_403CA0(_sink8658);
    return call105159;
L_bb_81:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    _sink8658 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7158U);
    goto L_common_ret;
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
    uint32_t call45925;
    uint32_t sel4915;
    uint32_t call49927;
    uint32_t call50528;
    uint32_t call52329;
    uint32_t sel5396;
    uint32_t call54630;
    uint32_t call55231;
    uint32_t ld58033;
    uint32_t _sink34;
    uint32_t call59935;
    uint32_t call60536;
    uint32_t call61137;
    uint32_t call61738;
    uint32_t ld64540;
    uint32_t _sink6341;
    uint32_t call66542;
    uint32_t call67143;
    uint32_t call67744;
    uint32_t call68345;
    uint32_t call70146;
    uint32_t ld71147;
    uint32_t _sink6448;
    uint32_t call75649;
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

L_frame_setup:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D0U);
    call7 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D0U));
    *(uint32_t *)&frame0.var_m20 = 0;
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404DA0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
L_bb_2_seh_cont:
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
    sel0 = ((unsigned)ECX_6_011 == 3) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U);
    frame0.var_m30 = sel0;
    call31612 = sub_403CA0(sel0);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    call32213 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU));
    call32514 = sub_404E50();
    sel3311 = ((unsigned)call32514 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U);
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
    sel4454 = ((unsigned)call43823 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U);
    frame0.var_m58 = sel4454;
    call45324 = sub_403CA0(sel4454);
    frame0.var_m5C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x773CU);
    call45925 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x773CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m60 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405080((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel4915 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 2) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U);
    frame0.var_m64 = sel4915;
    call49927 = sub_403CA0(sel4915);
    frame0.var_m68 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x774CU);
    call50528 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x774CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m6C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call52329 = sub_405140((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel5396 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 7) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U);
    frame0.var_m30 = sel5396;
    call54630 = sub_403CA0(sel5396);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x775CU);
    call55231 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x775CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4052B0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld58033 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld58033 == 4) {
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
        _sink34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
    } else {
        frame0.var_m30 = ld58033;
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU);
        _sink34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU);
    }
    call59935 = sub_403CA0(_sink34);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7778U);
    call60536 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7778U));
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U);
    call61137 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7788U);
    call61738 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7788U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4053C0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld64540 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld64540 == 6) {
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
        _sink6341 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
    } else {
        frame0.var_m30 = ld64540;
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU);
        _sink6341 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU);
    }
    call66542 = sub_403CA0(_sink6341);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7798U);
    call67143 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7798U));
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U);
    call67744 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A8U);
    call68345 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A8U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call70146 = sub_405720((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld71147 = *(uint32_t *)&frame0.var_m20;
    if (!(ld71147)) {
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
        _sink6448 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
    } else {
        frame0.var_m30 = ld71147;
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU);
        _sink6448 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU);
    }
    call75649 = sub_403CA0(_sink6448);
    return call75649;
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
    uint32_t common_ret_op1;
    uint32_t ld1192;
    uint32_t EAX_3_0_be3;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    { uint32_t image_bits4 = 1;
        for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
    }
    EAX_3_00 = 1;
    goto L_bb_2;
L_bb_2:
    neverd_seh_normal = 0;
    __try {
        if (((unsigned)EAX_3_00 == 0)) {
            neverd_seh_normal = 1;
            goto L_seh_try_end_0_4;
        } else {
            goto L_bb_4;
        }
L_bb_4:
        __try {
            switch (EAX_3_00) {
            case 10:
                neverd_seh_normal = 1;
                goto L_bb_13_local_unwind;
            case 1:
                neverd_seh_normal = 1;
                goto L_bb_13_local_unwind156;
            default:
                neverd_seh_normal = 1;
                goto L_bb_13_normal;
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
        { uint32_t image_bits6 = 0;
            for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
                ((volatile uint8_t*)(unk_400000 + 37128))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
        }
        common_ret_op1 = 1;
        neverd_seh_normal = 1;
        goto L_common_ret;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits17 = 10;
                for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
            }
        }
    }
L_common_ret:
    { uint32_t image_bits8 = 10;
        for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
    }
    return common_ret_op1;
L_bb_13_local_unwind156:
    neverd_seh_normal = 0;
    __try {
        { uint32_t image_bits10 = 0;
            for (unsigned image_byte11 = 0; image_byte11 < 4; ++image_byte11)
                ((volatile uint8_t*)(unk_400000 + 37128))[image_byte11] = ((const uint8_t*)&image_bits10)[image_byte11];
        }
        ld1192 = 0;
        for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
            ((uint8_t*)&ld1192)[image_byte12] = ((volatile uint8_t*)(unk_400000 + 37128))[image_byte12];
        EAX_3_0_be3 = ld1192;
        neverd_seh_normal = 1;
        goto L_bb_2_backedge;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits19 = 10;
                for (unsigned image_byte20 = 0; image_byte20 < 4; ++image_byte20)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
            }
        }
    }
L_bb_2_backedge:
    neverd_seh_normal = 0;
    __try {
        EAX_3_00 = EAX_3_0_be3;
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
L_bb_13_normal:
    neverd_seh_normal = 0;
    __try {
        { uint32_t image_bits13 = 0;
            for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
                ((volatile uint8_t*)(unk_400000 + 37128))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
        }
        EAX_3_0_be3 = 0;
        neverd_seh_normal = 1;
        goto L_bb_2_backedge;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits23 = 10;
                for (unsigned image_byte24 = 0; image_byte24 < 4; ++image_byte24)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
            }
        }
    }
L_seh_try_end_0_4:
    neverd_seh_normal = 0;
    __try {
        common_ret_op1 = 0;
        neverd_seh_normal = 1;
        goto L_common_ret;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits25 = 10;
                for (unsigned image_byte26 = 0; image_byte26 < 4; ++image_byte26)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte26] = ((const uint8_t*)&image_bits25)[image_byte26];
            }
        }
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404F20, 0x404F98) */
void sub_404F20(uint32_t arg0) {
    uint32_t ld690;
    void* memptr108_normal1;
    void* memptr1082;
    uint32_t var_m20;
    uint32_t var_m8;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    var_m20 = 0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld690 = *((uint32_t volatile*)(&var_m20));
            *(volatile uint8_t*)((void*)ld690) = (uint8_t)(ld690);
            var_m8 = ld690;
            neverd_seh_normal = 1;
            goto L_bb_10_normal;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_10_normal;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr1082 = (void*)arg0;
            *(uint32_t *)memptr1082 += 1;
        }
    }
L_bb_10_normal:
    memptr108_normal1 = (void*)arg0;
    *(uint32_t *)memptr108_normal1 += 1;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404FA0, 0x405079) */
uint32_t sub_404FA0() {
    uint32_t EAX_3_00;
    uint32_t common_ret_op1;
    uint32_t ld1222;
    uint32_t EAX_3_0_be3;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    { uint32_t image_bits4 = 1;
        for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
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
            goto L_bb_17;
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
                goto L_bb_17;
            } else {
                goto L_bb_5;
            }
L_bb_5:
            __try {
                switch (EAX_3_00) {
                case 10:
                    neverd_seh_normal = 1;
                    goto L_bb_14_local_unwind;
                case 1:
                    neverd_seh_normal = 1;
                    goto L_bb_14_local_unwind170;
                default:
                    neverd_seh_normal = 1;
                    goto L_bb_14_normal;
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
            { uint32_t image_bits6 = 0;
                for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
            }
            goto L_seh_try_end_0_3;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_17;
        }
L_seh_try_end_0_3:
        common_ret_op1 = 1;
        neverd_seh_normal = 1;
        goto L_common_ret;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits19 = 10;
                for (unsigned image_byte20 = 0; image_byte20 < 4; ++image_byte20)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
            }
        }
    }
L_common_ret:
    { uint32_t image_bits8 = 10;
        for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
    }
    return common_ret_op1;
L_bb_14_local_unwind170:
    neverd_seh_normal = 0;
    __try {
        __try {
            { uint32_t image_bits10 = 0;
                for (unsigned image_byte11 = 0; image_byte11 < 4; ++image_byte11)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte11] = ((const uint8_t*)&image_bits10)[image_byte11];
            }
            ld1222 = 0;
            for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
                ((uint8_t*)&ld1222)[image_byte12] = ((volatile uint8_t*)(unk_400000 + 37128))[image_byte12];
            EAX_3_0_be3 = ld1222;
            neverd_seh_normal = 1;
            goto L_bb_3_backedge;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_17;
        }
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits21 = 10;
                for (unsigned image_byte22 = 0; image_byte22 < 4; ++image_byte22)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
            }
        }
    }
L_bb_3_backedge:
    neverd_seh_normal = 0;
    __try {
        __try {
            EAX_3_00 = EAX_3_0_be3;
            neverd_seh_normal = 1;
            goto L_bb_3;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_17;
        }
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits23 = 10;
                for (unsigned image_byte24 = 0; image_byte24 < 4; ++image_byte24)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
            }
        }
    }
L_bb_14_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            { uint32_t image_bits13 = 0;
                for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
            }
            EAX_3_0_be3 = 0;
            neverd_seh_normal = 1;
            goto L_bb_3_backedge;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_17;
        }
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits25 = 10;
                for (unsigned image_byte26 = 0; image_byte26 < 4; ++image_byte26)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte26] = ((const uint8_t*)&image_bits25)[image_byte26];
            }
        }
    }
L_bb_17:
    neverd_seh_normal = 0;
    __try {
        common_ret_op1 = 0;
        neverd_seh_normal = 1;
        goto L_common_ret;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits27 = 10;
                for (unsigned image_byte28 = 0; image_byte28 < 4; ++image_byte28)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte28] = ((const uint8_t*)&image_bits27)[image_byte28];
            }
        }
    }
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
    uint32_t ld914;
    void* memptr123_local_unwind5;
    uint32_t ld124_local_unwind6;
    void* memptr123_local_unwind_sink117;
    uint32_t ld171_local_unwind8;
    void* memptr1709;
    void* memptr12310;
    uint32_t var_m20;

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
            var_m20 = 1;
            ld914 = *((uint32_t volatile*)(((void*)0)));
            *(uint32_t*)((void*)0) = (ld914 + 1);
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
                memptr12310 = (void*)arg0;
                *(uint32_t *)memptr12310 += 1;
            }
        }
L_bb_10_local_unwind:
        neverd_seh_normal = 0;
        memptr123_local_unwind5 = (void*)arg0;
        ld124_local_unwind6 = __neverd_seh_load32((uint32_t volatile*)(memptr123_local_unwind5));
        *(uint32_t*)memptr123_local_unwind5 = (ld124_local_unwind6 + 1);
        neverd_seh_normal = 1;
        goto L_bb_14_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup13:
            if (((unsigned)var_m20 == 0)) {
                goto seh_cleanup14;
            } else {
                goto seh_cleanup15;
            }
seh_cleanup14:
            goto seh_cleanup_done16;
seh_cleanup15:
            memptr1709 = (void*)arg0;
            *(uint32_t *)memptr1709 += 1;
            goto seh_cleanup14;
seh_cleanup_done16:;
        }
    }
L_bb_14_local_unwind:
    if (((unsigned)var_m20 == 0)) {
        goto L_common_ret;
    } else {
        memptr123_local_unwind_sink117 = memptr123_local_unwind5;
        goto L_common_ret_sink_split;
    }
L_common_ret_sink_split:
    ld171_local_unwind8 = *(uint32_t *)memptr123_local_unwind_sink117;
    *(uint32_t *)memptr123_local_unwind_sink117 = (ld171_local_unwind8 + 1);
    goto L_common_ret;
L_common_ret:
    return;
L_bb_12:
    neverd_seh_normal = 0;
    __try {
        var_m20 = 0;
        neverd_seh_normal = 1;
        goto L_bb_14_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup18:
            if (((unsigned)var_m20 == 0)) {
                goto seh_cleanup19;
            } else {
                goto seh_cleanup20;
            }
seh_cleanup19:
            goto seh_cleanup_done21;
seh_cleanup20:
            memptr1709 = (void*)arg0;
            *(uint32_t *)memptr1709 += 1;
            goto seh_cleanup19;
seh_cleanup_done21:;
        }
    }
L_bb_14_normal:
    if (((unsigned)var_m20 == 0)) {
        goto L_common_ret;
    } else {
        goto L_bb_15_normal;
    }
L_bb_15_normal:
    memptr123_local_unwind_sink117 = (void*)arg0;
    goto L_common_ret_sink_split;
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
    void* memptr1780;
    void* memptr215_normal1;
    void* memptr215_local_unwind3522;
    uint32_t EAX_3_03;
    uint32_t ld212_local_unwind4;
    void* memptr215_local_unwind5;
    uint32_t ld216_local_unwind6;
    void* memptr224_local_unwind7;
    uint32_t ld225_local_unwind8;
    uint32_t ld258_local_unwind9;
    uint32_t ld262_local_unwind10;
    void* memptr270_local_unwind11;
    uint32_t ld271_local_unwind12;
    void* memptr305_normal_sink713;
    uint32_t ld306_normal14;
    uint32_t ld17915;
    uint32_t ld18916;
    uint32_t ld19217;
    uint32_t ld212_local_unwind34718;
    uint32_t ld216_local_unwind35319;
    void* memptr224_local_unwind36520;
    uint32_t ld225_local_unwind36621;
    uint32_t ld20022;
    uint32_t ld212_normal23;
    uint32_t ld216_normal24;
    void* memptr224_normal25;
    uint32_t ld225_normal26;
    void* memptr23527;
    uint32_t ld23628;
    uint32_t ld24529;
    uint32_t ld258_normal30;
    void* memptr261_normal31;
    uint32_t ld262_normal32;
    void* memptr270_normal33;
    uint32_t ld271_normal34;
    void* memptr28035;
    uint32_t ld28136;
    void* memptr29037;
    uint32_t ld29138;
    void* memptr30539;
    uint32_t ld25840;
    void* memptr26141;
    void* memptr27042;
    uint32_t ld21243;
    void* memptr21544;
    void* memptr22445;
    uint32_t var_m20;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    var_m20 = 0;
    { uint32_t image_bits46 = 1;
        for (unsigned image_byte47 = 0; image_byte47 < 4; ++image_byte47)
            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte47] = ((const uint8_t*)&image_bits46)[image_byte47];
    }
    goto L_bb_4;
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                memptr1780 = (void*)arg0;
                memptr215_normal1 = (void*)arg0;
                memptr215_local_unwind3522 = (void*)arg0;
                EAX_3_03 = 1;
                neverd_seh_normal = 1;
                goto L_bb_5;
            } __finally {
                if (!neverd_seh_normal) {
                    ld25840 = var_m20;
                    { uint32_t image_bits60 = 10;
                        for (unsigned image_byte61 = 0; image_byte61 < 4; ++image_byte61)
                            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte61] = ((const uint8_t*)&image_bits60)[image_byte61];
                    }
                    memptr26141 = (void*)arg0;
                    *(uint32_t *)memptr26141 += 1;
                    memptr27042 = (void*)ld25840;
                    *(uint32_t *)memptr27042 += 1;
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr30539 = (void*)arg0;
            *(uint32_t *)memptr30539 += 1;
        }
    }
L_bb_5:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                if (((unsigned)EAX_3_03 == 0)) {
                    neverd_seh_normal = 1;
                    goto L_bb_30_normal;
                } else {
                    goto L_bb_8;
                }
L_bb_8:
                __try {
                    __try {
                        if (((unsigned)EAX_3_03 == 10)) {
                            neverd_seh_normal = 1;
                            goto L_bb_24_local_unwind;
                        } else {
                            neverd_seh_normal = 1;
                            goto L_bb_14;
                        }
                    } __finally {
                        if (!neverd_seh_normal) {
                            ld21243 = var_m20;
                            { uint32_t image_bits62 = 0;
                                for (unsigned image_byte63 = 0; image_byte63 < 4; ++image_byte63)
                                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte63] = ((const uint8_t*)&image_bits62)[image_byte63];
                            }
                            memptr21544 = (void*)arg0;
                            *(uint32_t *)memptr21544 += 1;
                            memptr22445 = (void*)ld21243;
                            *(uint32_t *)memptr22445 += 1;
                        }
                    }
L_bb_24_local_unwind:
                    neverd_seh_normal = 0;
                    ld212_local_unwind4 = *((uint32_t volatile*)(&var_m20));
                    { uint32_t image_bits48 = 0;
                        for (unsigned image_byte49 = 0; image_byte49 < 4; ++image_byte49)
                            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte49] = ((const uint8_t*)&image_bits48)[image_byte49];
                    }
                    memptr215_local_unwind5 = (void*)arg0;
                    ld216_local_unwind6 = __neverd_seh_load32((uint32_t volatile*)(memptr215_local_unwind5));
                    *(uint32_t*)memptr215_local_unwind5 = (ld216_local_unwind6 + 1);
                    memptr224_local_unwind7 = (void*)ld212_local_unwind4;
                    ld225_local_unwind8 = __neverd_seh_load32((uint32_t volatile*)(memptr224_local_unwind7));
                    *(uint32_t*)memptr224_local_unwind7 = (ld225_local_unwind8 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_30_local_unwind;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_26;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    ld25840 = var_m20;
                    { uint32_t image_bits64 = 10;
                        for (unsigned image_byte65 = 0; image_byte65 < 4; ++image_byte65)
                            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte65] = ((const uint8_t*)&image_bits64)[image_byte65];
                    }
                    memptr26141 = (void*)arg0;
                    *(uint32_t *)memptr26141 += 1;
                    memptr27042 = (void*)ld25840;
                    *(uint32_t *)memptr27042 += 1;
                }
            }
L_bb_30_local_unwind:
            neverd_seh_normal = 0;
            ld258_local_unwind9 = *((uint32_t volatile*)(&var_m20));
            { uint32_t image_bits50 = 10;
                for (unsigned image_byte51 = 0; image_byte51 < 4; ++image_byte51)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte51] = ((const uint8_t*)&image_bits50)[image_byte51];
            }
            ld262_local_unwind10 = __neverd_seh_load32((uint32_t volatile*)(memptr215_local_unwind5));
            *(uint32_t*)memptr215_local_unwind5 = (ld262_local_unwind10 + 1);
            memptr270_local_unwind11 = (void*)ld258_local_unwind9;
            ld271_local_unwind12 = __neverd_seh_load32((uint32_t volatile*)(memptr270_local_unwind11));
            *(uint32_t*)memptr270_local_unwind11 = (ld271_local_unwind12 + 1);
            neverd_seh_normal = 1;
            goto L_bb_36_local_unwind;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr30539 = (void*)arg0;
            *(uint32_t *)memptr30539 += 1;
        }
    }
L_bb_36_local_unwind:
    memptr305_normal_sink713 = memptr215_local_unwind5;
    goto L_bb_11;
L_bb_11:
    ld306_normal14 = *(uint32_t *)memptr305_normal_sink713;
    *(uint32_t *)memptr305_normal_sink713 = (ld306_normal14 + 1);
    return 1;
L_bb_14:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                __try {
                    __try {
                        __try {
                            ld17915 = __neverd_seh_load32((uint32_t volatile*)(memptr1780));
                            *(uint32_t*)memptr1780 = (ld17915 + 1);
                            goto L_bb_18;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            goto L_bb_16;
                        }
L_bb_16:
                        ld18916 = *((uint32_t volatile*)(&var_m20));
                        goto L_bb_18;
L_bb_18:
                        ld19217 = 0;
                        for (unsigned image_byte52 = 0; image_byte52 < 4; ++image_byte52)
                            ((uint8_t*)&ld19217)[image_byte52] = ((volatile uint8_t*)(unk_400000 + 37128))[image_byte52];
                        if (((unsigned)ld19217 == 1)) {
                            neverd_seh_normal = 1;
                            goto L_bb_24_local_unwind338;
                        } else {
                            neverd_seh_normal = 1;
                            goto L_bb_24_normal;
                        }
                    } __finally {
                        if (!neverd_seh_normal) {
                            ld21243 = var_m20;
                            { uint32_t image_bits66 = 0;
                                for (unsigned image_byte67 = 0; image_byte67 < 4; ++image_byte67)
                                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte67] = ((const uint8_t*)&image_bits66)[image_byte67];
                            }
                            memptr21544 = (void*)arg0;
                            *(uint32_t *)memptr21544 += 1;
                            memptr22445 = (void*)ld21243;
                            *(uint32_t *)memptr22445 += 1;
                        }
                    }
L_bb_24_local_unwind338:
                    neverd_seh_normal = 0;
                    ld212_local_unwind34718 = *((uint32_t volatile*)(&var_m20));
                    { uint32_t image_bits53 = 0;
                        for (unsigned image_byte54 = 0; image_byte54 < 4; ++image_byte54)
                            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte54] = ((const uint8_t*)&image_bits53)[image_byte54];
                    }
                    ld216_local_unwind35319 = __neverd_seh_load32((uint32_t volatile*)(memptr215_local_unwind3522));
                    *(uint32_t*)memptr215_local_unwind3522 = (ld216_local_unwind35319 + 1);
                    memptr224_local_unwind36520 = (void*)ld212_local_unwind34718;
                    ld225_local_unwind36621 = __neverd_seh_load32((uint32_t volatile*)(memptr224_local_unwind36520));
                    *(uint32_t*)memptr224_local_unwind36520 = (ld225_local_unwind36621 + 1);
                    goto L_bb_5_backedge;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_26;
                }
L_bb_5_backedge:
                ld20022 = 0;
                for (unsigned image_byte55 = 0; image_byte55 < 4; ++image_byte55)
                    ((uint8_t*)&ld20022)[image_byte55] = ((volatile uint8_t*)(unk_400000 + 37128))[image_byte55];
                EAX_3_03 = ld20022;
                neverd_seh_normal = 1;
                goto L_bb_5;
L_bb_24_normal:
                neverd_seh_normal = 0;
                __try {
                    ld212_normal23 = *((uint32_t volatile*)(&var_m20));
                    { uint32_t image_bits56 = 0;
                        for (unsigned image_byte57 = 0; image_byte57 < 4; ++image_byte57)
                            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte57] = ((const uint8_t*)&image_bits56)[image_byte57];
                    }
                    ld216_normal24 = __neverd_seh_load32((uint32_t volatile*)(memptr215_normal1));
                    *(uint32_t*)memptr215_normal1 = (ld216_normal24 + 1);
                    memptr224_normal25 = (void*)ld212_normal23;
                    ld225_normal26 = __neverd_seh_load32((uint32_t volatile*)(memptr224_normal25));
                    *(uint32_t*)memptr224_normal25 = (ld225_normal26 + 1);
                    goto L_bb_5_backedge;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_26;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    ld25840 = var_m20;
                    { uint32_t image_bits68 = 10;
                        for (unsigned image_byte69 = 0; image_byte69 < 4; ++image_byte69)
                            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte69] = ((const uint8_t*)&image_bits68)[image_byte69];
                    }
                    memptr26141 = (void*)arg0;
                    *(uint32_t *)memptr26141 += 1;
                    memptr27042 = (void*)ld25840;
                    *(uint32_t *)memptr27042 += 1;
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr30539 = (void*)arg0;
            *(uint32_t *)memptr30539 += 1;
        }
    }
L_bb_26:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                memptr23527 = (void*)arg0;
                ld23628 = __neverd_seh_load32((uint32_t volatile*)(memptr23527));
                *(uint32_t*)memptr23527 = (ld23628 + 1);
                ld24529 = *((uint32_t volatile*)(&var_m20));
                neverd_seh_normal = 1;
                goto L_bb_30_normal;
            } __finally {
                if (!neverd_seh_normal) {
                    ld25840 = var_m20;
                    { uint32_t image_bits70 = 10;
                        for (unsigned image_byte71 = 0; image_byte71 < 4; ++image_byte71)
                            ((volatile uint8_t*)(unk_400000 + 37128))[image_byte71] = ((const uint8_t*)&image_bits70)[image_byte71];
                    }
                    memptr26141 = (void*)arg0;
                    *(uint32_t *)memptr26141 += 1;
                    memptr27042 = (void*)ld25840;
                    *(uint32_t *)memptr27042 += 1;
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr30539 = (void*)arg0;
            *(uint32_t *)memptr30539 += 1;
        }
    }
L_bb_30_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld258_normal30 = *((uint32_t volatile*)(&var_m20));
            { uint32_t image_bits58 = 10;
                for (unsigned image_byte59 = 0; image_byte59 < 4; ++image_byte59)
                    ((volatile uint8_t*)(unk_400000 + 37128))[image_byte59] = ((const uint8_t*)&image_bits58)[image_byte59];
            }
            memptr261_normal31 = (void*)arg0;
            ld262_normal32 = __neverd_seh_load32((uint32_t volatile*)(memptr261_normal31));
            *(uint32_t*)memptr261_normal31 = (ld262_normal32 + 1);
            memptr270_normal33 = (void*)ld258_normal30;
            ld271_normal34 = __neverd_seh_load32((uint32_t volatile*)(memptr270_normal33));
            *(uint32_t*)memptr270_normal33 = (ld271_normal34 + 1);
            neverd_seh_normal = 1;
            goto L_bb_34;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr30539 = (void*)arg0;
            *(uint32_t *)memptr30539 += 1;
        }
    }
L_bb_32:
    neverd_seh_normal = 0;
    __try {
        memptr28035 = (void*)arg0;
        ld28136 = __neverd_seh_load32((uint32_t volatile*)(memptr28035));
        *(uint32_t*)memptr28035 = (ld28136 + 1);
        neverd_seh_normal = 1;
        goto L_bb_34;
    } __finally {
        if (!neverd_seh_normal) {
            memptr30539 = (void*)arg0;
            *(uint32_t *)memptr30539 += 1;
        }
    }
L_bb_34:
    neverd_seh_normal = 0;
    __try {
        memptr29037 = (void*)arg0;
        ld29138 = __neverd_seh_load32((uint32_t volatile*)(memptr29037));
        *(uint32_t*)memptr29037 = (ld29138 + 1);
        neverd_seh_normal = 1;
        goto L_bb_35;
    } __finally {
        if (!neverd_seh_normal) {
            memptr30539 = (void*)arg0;
            *(uint32_t *)memptr30539 += 1;
        }
    }
L_bb_35:
    memptr305_normal_sink713 = (void*)arg0;
    goto L_bb_11;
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
    void* memptr116_local_unwind3;
    uint32_t ld117_local_unwind4;
    uint32_t ld127_local_unwind5;
    uint32_t ld140_local_unwind6;
    void* memptr126_normal7;
    uint32_t ld127_normal8;
    void* memptr139_normal9;
    uint32_t ld140_normal10;
    void* memptr153_normal11;
    void* memptr15312;
    void* memptr13913;
    void* memptr12614;
    void* memptr11615;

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
                                memptr11615 = (void*)arg0;
                                *(uint32_t *)memptr11615 += 1;
                            }
                        }
L_bb_15_local_unwind:
                        neverd_seh_normal = 0;
                        memptr116_local_unwind3 = (void*)arg0;
                        ld117_local_unwind4 = __neverd_seh_load32((uint32_t volatile*)(memptr116_local_unwind3));
                        *(uint32_t*)memptr116_local_unwind3 = (ld117_local_unwind4 + 1);
                        neverd_seh_normal = 1;
                        goto L_bb_18_local_unwind;
                    } __finally {
                        if (!neverd_seh_normal) {
                            memptr12614 = (void*)arg0;
                            *(uint32_t *)memptr12614 += 1;
                        }
                    }
L_bb_18_local_unwind:
                    neverd_seh_normal = 0;
                    ld127_local_unwind5 = __neverd_seh_load32((uint32_t volatile*)(memptr116_local_unwind3));
                    *(uint32_t*)memptr116_local_unwind3 = (ld127_local_unwind5 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_24_local_unwind;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_24_normal;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    memptr13913 = (void*)arg0;
                    *(uint32_t *)memptr13913 += 1;
                }
            }
L_bb_24_local_unwind:
            neverd_seh_normal = 0;
            ld140_local_unwind6 = __neverd_seh_load32((uint32_t volatile*)(memptr116_local_unwind3));
            *(uint32_t*)memptr116_local_unwind3 = (ld140_local_unwind6 + 1);
            neverd_seh_normal = 1;
            goto L_bb_30_local_unwind;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_29;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr15312 = (void*)arg0;
            *(uint32_t *)memptr15312 += 1;
        }
    }
L_bb_30_local_unwind:
    *(uint32_t *)memptr116_local_unwind3 += 1;
    goto L_bb_13;
L_bb_13:
    return;
L_bb_18_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                __try {
                    memptr126_normal7 = (void*)arg0;
                    ld127_normal8 = __neverd_seh_load32((uint32_t volatile*)(memptr126_normal7));
                    *(uint32_t*)memptr126_normal7 = (ld127_normal8 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_24_normal;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_24_normal;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    memptr13913 = (void*)arg0;
                    *(uint32_t *)memptr13913 += 1;
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_29;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr15312 = (void*)arg0;
            *(uint32_t *)memptr15312 += 1;
        }
    }
L_bb_24_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            memptr139_normal9 = (void*)arg0;
            ld140_normal10 = __neverd_seh_load32((uint32_t volatile*)(memptr139_normal9));
            *(uint32_t*)memptr139_normal9 = (ld140_normal10 + 1);
            neverd_seh_normal = 1;
            goto L_bb_29;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_29;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr15312 = (void*)arg0;
            *(uint32_t *)memptr15312 += 1;
        }
    }
L_bb_29:
    memptr153_normal11 = (void*)arg0;
    *(uint32_t *)memptr153_normal11 += 1;
    goto L_bb_13;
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
    void* memptr1402;
    uint32_t ld1413;
    void* memptr192_normal4;
    void* memptr1925;
    uint32_t arg0_filter2236;
    uint32_t arg0_filter2227;
    uint32_t arg0_filter2218;
    uint32_t arg0_filter9;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter2236 = arg0;
    arg0_filter2227 = arg0;
    arg0_filter2218 = arg0;
    arg0_filter9 = arg0;
    frame0.var_m20 = 0;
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
                                    goto L_bb_39;
                                } __except ((int32_t)sub_4053C0_seh_filter_4215891((void *)GetExceptionInformation(), &arg0_filter9, &frame0)) {
                                    neverd_seh_normal = 1;
                                    goto L_bb_39;
                                }
                            } __except ((int32_t)sub_4053C0_seh_filter_4215923((void *)GetExceptionInformation(), &arg0_filter2218, &frame0)) {
                                goto L_bb_21;
                            }
L_bb_21:
                            ld1361 = *((uint32_t volatile*)(&frame0.var_m20));
                            memptr1402 = (void*)ld1361;
                            ld1413 = __neverd_seh_load32((uint32_t volatile*)(memptr1402));
                            *(uint32_t*)memptr1402 = (ld1413 + 2);
                            neverd_seh_normal = 1;
                            goto L_bb_39;
                        } __except ((int32_t)sub_4053C0_seh_filter_4215956((void *)GetExceptionInformation(), &arg0_filter2227, &frame0)) {
                            neverd_seh_normal = 1;
                            goto L_bb_39;
                        }
                    } __except ((int32_t)sub_4053C0_seh_filter_4215976((void *)GetExceptionInformation(), &arg0_filter2236, &frame0)) {
                        neverd_seh_normal = 1;
                        goto L_bb_39;
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_39;
                }
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                neverd_seh_normal = 1;
                goto L_bb_39;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_39;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr1925 = (void*)arg0;
            *(uint32_t *)memptr1925 += 1;
        }
    }
L_bb_39:
    memptr192_normal4 = (void*)arg0;
    *(uint32_t *)memptr192_normal4 += 1;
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
    ld121_filter1 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x30U) + -24));
    ld125_filter2 = *(uint32_t *)((void*)ld121_filter1);
    ld129_filter3 = *(uint32_t *)((void*)ld125_filter2);
    return (uint32_t)(((uint8_t)(((unsigned)ld129_filter3 == (unsigned)arg0_value0)) & 0x1));
}

/* sub_4012E0.seh_filter.4199206 */
static uint32_t sub_4012E0_seh_filter_4199206(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld121_filter1;
    uint32_t call130_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -44)) = arg0_value0;
    ld121_filter1 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -24));
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -48)) = ld121_filter1;
    call130_filter2 = sub_401390(ld121_filter1, arg0_value0);
    return call130_filter2;
}

/* sub_4014C0.seh_filter.4199838 */
static uint32_t sub_4014C0_seh_filter_4199838(void* exception_pointers, void* frame) {
    uint32_t ld3681_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3681_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld3681_filter0;
}

/* sub_4014C0.seh_filter.4199958 */
static uint32_t sub_4014C0_seh_filter_4199958(void* exception_pointers, void* frame) {
    uint32_t ld3808_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3808_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld3808_filter0;
}

/* sub_4014C0.seh_filter.4200078 */
static uint32_t sub_4014C0_seh_filter_4200078(void* exception_pointers, void* frame) {
    uint32_t ld3937_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3937_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld3937_filter0;
}

/* sub_4014C0.seh_filter.4200180 */
static uint32_t sub_4014C0_seh_filter_4200180(void* exception_pointers, void* frame) {
    uint32_t ld4031_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4031_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld4031_filter0;
}

/* sub_4014C0.seh_filter.4200339 */
static uint32_t sub_4014C0_seh_filter_4200339(void* exception_pointers, void* frame) {
    uint32_t ld4201_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4201_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld4201_filter0;
}

/* sub_4014C0.seh_filter.4200499 */
static uint32_t sub_4014C0_seh_filter_4200499(void* exception_pointers, void* frame) {
    uint32_t ld4343_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4343_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld4343_filter0;
}

/* sub_4014C0.seh_filter.4200624 */
static uint32_t sub_4014C0_seh_filter_4200624(void* exception_pointers, void* frame) {
    uint32_t ld4442_filter0;
    uint32_t ld4446_filter1;
    uint32_t ld4450_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4442_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4446_filter1 = *(uint32_t *)((void*)ld4442_filter0);
    ld4450_filter2 = *(uint32_t *)((void*)ld4446_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -84)) = ld4450_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4450_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014C0.seh_filter.4200761 */
static uint32_t sub_4014C0_seh_filter_4200761(void* exception_pointers, void* frame) {
    uint32_t ld4572_filter0;
    uint32_t ld4576_filter1;
    uint32_t ld4580_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4572_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4576_filter1 = *(uint32_t *)((void*)ld4572_filter0);
    ld4580_filter2 = *(uint32_t *)((void*)ld4576_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -88)) = ld4580_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4580_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014C0.seh_filter.4200892 */
static uint32_t sub_4014C0_seh_filter_4200892(void* exception_pointers, void* frame) {
    uint32_t ld4696_filter0;
    uint32_t ld4700_filter1;
    uint32_t ld4704_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4696_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4700_filter1 = *(uint32_t *)((void*)ld4696_filter0);
    ld4704_filter2 = *(uint32_t *)((void*)ld4700_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -92)) = ld4704_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4704_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014C0.seh_filter.4201021 */
static uint32_t sub_4014C0_seh_filter_4201021(void* exception_pointers, void* frame) {
    uint32_t ld4828_filter0;
    uint32_t ld4832_filter1;
    uint32_t ld4836_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4828_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4832_filter1 = *(uint32_t *)((void*)ld4828_filter0);
    ld4836_filter2 = *(uint32_t *)((void*)ld4832_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -96)) = ld4836_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4836_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014C0.seh_filter.4201151 */
static uint32_t sub_4014C0_seh_filter_4201151(void* exception_pointers, void* frame) {
    uint32_t ld4941_filter0;
    uint32_t ld4945_filter1;
    uint32_t ld4949_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4941_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4945_filter1 = *(uint32_t *)((void*)ld4941_filter0);
    ld4949_filter2 = *(uint32_t *)((void*)ld4945_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -100)) = ld4949_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4949_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014C0.seh_filter.4201210 */
static uint32_t sub_4014C0_seh_filter_4201210(void* exception_pointers, void* frame) {
    uint32_t ld5002_filter0;
    uint32_t ld5006_filter1;
    uint32_t ld5010_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5002_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5006_filter1 = *(uint32_t *)((void*)ld5002_filter0);
    ld5010_filter2 = *(uint32_t *)((void*)ld5006_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -104)) = ld5010_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5010_filter2 == 0)) & 0x1));
}

/* sub_4014C0.seh_filter.4201383 */
static uint32_t sub_4014C0_seh_filter_4201383(void* exception_pointers, void* frame) {
    uint32_t ld5173_filter0;
    uint32_t ld5177_filter1;
    uint32_t ld5181_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5173_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5177_filter1 = *(uint32_t *)((void*)ld5173_filter0);
    ld5181_filter2 = *(uint32_t *)((void*)ld5177_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -108)) = ld5181_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5181_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014C0.seh_filter.4201442 */
static uint32_t sub_4014C0_seh_filter_4201442(void* exception_pointers, void* frame) {
    uint32_t ld5234_filter0;
    uint32_t ld5238_filter1;
    uint32_t ld5242_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5234_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5238_filter1 = *(uint32_t *)((void*)ld5234_filter0);
    ld5242_filter2 = *(uint32_t *)((void*)ld5238_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -112)) = ld5242_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5242_filter2 == 0)) & 0x1));
}

/* sub_4014C0.seh_filter.4201646 */
static uint32_t sub_4014C0_seh_filter_4201646(void* exception_pointers, void* frame) {
    uint32_t ld5425_filter0;
    uint32_t ld5429_filter1;
    uint32_t ld5433_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5425_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5429_filter1 = *(uint32_t *)((void*)ld5425_filter0);
    ld5433_filter2 = *(uint32_t *)((void*)ld5429_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -116)) = ld5433_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5433_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014C0.seh_filter.4203358 */
static uint32_t sub_4014C0_seh_filter_4203358(void* exception_pointers, void* frame) {
    uint32_t v0;
    uint32_t add7118_filter1;
    uint32_t ld7129_filter2;
    uint32_t call7140_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value4, 4);
    }
    v0 = (uint32_t)(void*)((uint8_t*)(frame) + 0x110U);
    add7118_filter1 = v0 + -8;
    *(uint32_t *)((void*)(v0 + -232)) = add7118_filter1;
    ld7129_filter2 = *(uint32_t *)((void*)(v0 + -136));
    *(uint32_t *)((void*)(v0 + -236)) = ld7129_filter2;
    call7140_filter3 = sub_401360(ld7129_filter2, add7118_filter1);
    return call7140_filter3;
}

/* sub_4014C0.seh_filter.4203535 */
static uint32_t sub_4014C0_seh_filter_4203535(void* exception_pointers, void* frame) {
    uint32_t ld7277_filter0;
    uint32_t ld7281_filter1;
    uint32_t ld7285_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld7277_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld7281_filter1 = *(uint32_t *)((void*)ld7277_filter0);
    ld7285_filter2 = *(uint32_t *)((void*)ld7281_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -144)) = ld7285_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld7285_filter2 == (unsigned)-1073741675)) & 0x1));
}

/* sub_4014C0.seh_filter.4207588 */
static uint32_t sub_4014C0_seh_filter_4207588(void* exception_pointers, void* frame) {
    uint32_t ld10766_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld10766_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld10766_filter0;
}

/* sub_4014C0.seh_filter.4207939 */
static uint32_t sub_4014C0_seh_filter_4207939(void* exception_pointers, void* frame) {
    uint32_t ld11119_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11119_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld11119_filter0;
}

/* sub_4014C0.seh_filter.4207988 */
static uint32_t sub_4014C0_seh_filter_4207988(void* exception_pointers, void* frame) {
    uint32_t ld11192_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11192_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return (ld11192_filter0 + -3);
}

/* sub_403CE0.seh_filter.4209998 */
static uint32_t sub_403CE0_seh_filter_4209998(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr143_filter1;
    uint32_t ld144_filter2;
    uint32_t common_ret_op3;
    uint32_t call155_filter4;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value5, 4);
    }
    memptr143_filter1 = (void*)arg0_value0;
    ld144_filter2 = *(uint32_t *)memptr143_filter1;
    *(uint32_t *)memptr143_filter1 = (ld144_filter2 + 1);
    if (!(ld144_filter2)) {
        call155_filter4 = sub_403CC0();
        common_ret_op3 = call155_filter4;
    } else {
        common_ret_op3 = 0;
        goto L_common_ret;
    }
L_common_ret:
    return common_ret_op3;
}

/* sub_403D90.seh_filter.4210178 */
static uint32_t sub_403D90_seh_filter_4210178(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr134_filter1;
    uint32_t ld135_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr134_filter1 = (void*)arg0_value0;
    ld135_filter2 = *(uint32_t *)memptr134_filter1;
    *(uint32_t *)memptr134_filter1 = (ld135_filter2 + 2);
    return (uint32_t)(((uint8_t)(((unsigned)ld135_filter2 == 0)) & 0x1));
}

/* sub_403E40.seh_filter.4210441 */
static uint32_t sub_403E40_seh_filter_4210441(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr252_filter1;
    uint32_t ld253_filter2;
    uint32_t common_ret_op3;
    uint32_t call264_filter4;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value5, 4);
    }
    memptr252_filter1 = (void*)arg0_value0;
    ld253_filter2 = *(uint32_t *)memptr252_filter1;
    *(uint32_t *)memptr252_filter1 = (ld253_filter2 + 3);
    if (!(ld253_filter2)) {
        call264_filter4 = sub_403CC0();
        common_ret_op3 = call264_filter4;
    } else {
        common_ret_op3 = 0;
        goto L_common_ret;
    }
L_common_ret:
    return common_ret_op3;
}

/* sub_403F40.seh_filter.4210702 */
static uint32_t sub_403F40_seh_filter_4210702(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr259_filter1;
    uint32_t ld260_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    memptr259_filter1 = (void*)arg0_value0;
    ld260_filter2 = *(uint32_t *)memptr259_filter1;
    *(uint32_t *)memptr259_filter1 = (ld260_filter2 + 4);
    return (uint32_t)(((uint8_t)(((unsigned)ld260_filter2 == 0)) & 0x1));
}

/* sub_404040.seh_filter.4210921 */
static uint32_t sub_404040_seh_filter_4210921(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr204_filter1;
    uint32_t ld205_filter2;
    uint32_t call216_filter3;
    uint32_t EAX_9_04;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value5, 4);
    }
    memptr204_filter1 = (void*)arg0_value0;
    ld205_filter2 = *(uint32_t *)memptr204_filter1;
    *(uint32_t *)memptr204_filter1 = (ld205_filter2 + 5);
    if (!(ld205_filter2)) {
        goto L_bb_18_filter;
    } else {
        EAX_9_04 = 0;
        goto L_bb_20_filter;
    }
L_bb_18_filter:
    call216_filter3 = sub_403CC0();
    EAX_9_04 = call216_filter3;
L_bb_20_filter:
    return EAX_9_04;
}

/* sub_404120.seh_filter.4211150 */
static uint32_t sub_404120_seh_filter_4211150(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr210_filter1;
    uint32_t ld211_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr210_filter1 = (void*)arg0_value0;
    ld211_filter2 = *(uint32_t *)memptr210_filter1;
    *(uint32_t *)memptr210_filter1 = (ld211_filter2 + 6);
    return (uint32_t)(((uint8_t)(((unsigned)ld211_filter2 == 0)) & 0x1));
}

/* sub_404200.seh_filter.4211340 */
static uint32_t sub_404200_seh_filter_4211340(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr195_filter1;
    uint32_t ld196_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr195_filter1 = (void*)arg0_value0;
    ld196_filter2 = *(uint32_t *)memptr195_filter1;
    *(uint32_t *)memptr195_filter1 = (ld196_filter2 + 7);
    return (uint32_t)(((uint8_t)(((unsigned)ld196_filter2 == 0)) & 0x1));
}

/* sub_404200.seh_filter.4211423 */
static uint32_t sub_404200_seh_filter_4211423(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr262_filter1;
    uint32_t add264_filter2;
    uint32_t call274_filter3;
    uint32_t EAX_14_04;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value5, 4);
    }
    memptr262_filter1 = (void*)arg0_value0;
    add264_filter2 = (*(uint32_t *)memptr262_filter1 += 7);
    if ((unsigned)add264_filter2 == 0x1C) {
        goto L_bb_23_filter;
    } else {
        EAX_14_04 = 0;
        goto L_bb_25_filter;
    }
L_bb_23_filter:
    call274_filter3 = sub_403CC0();
    EAX_14_04 = call274_filter3;
L_bb_25_filter:
    return EAX_14_04;
}

/* sub_404320.seh_filter.4211628 */
static uint32_t sub_404320_seh_filter_4211628(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr198_filter1;
    uint32_t ld199_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr198_filter1 = (void*)arg0_value0;
    ld199_filter2 = *(uint32_t *)memptr198_filter1;
    *(uint32_t *)memptr198_filter1 = (ld199_filter2 + 8);
    return (uint32_t)(((uint8_t)(((unsigned)ld199_filter2 == 0)) & 0x1));
}

/* sub_404320.seh_filter.4211716 */
static uint32_t sub_404320_seh_filter_4211716(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr268_filter1;
    uint32_t ld269_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr268_filter1 = (void*)arg0_value0;
    ld269_filter2 = *(uint32_t *)memptr268_filter1;
    *(uint32_t *)memptr268_filter1 = (ld269_filter2 + 8);
    return (uint32_t)(((uint8_t)(((unsigned)ld269_filter2 == 0x18)) & 0x1));
}

/* sub_404440.seh_filter.4211916 */
static uint32_t sub_404440_seh_filter_4211916(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr196_filter1;
    uint32_t ld197_filter2;
    uint32_t common_ret_op3;
    uint32_t call208_filter4;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value5, 4);
    }
    memptr196_filter1 = (void*)arg0_value0;
    ld197_filter2 = *(uint32_t *)memptr196_filter1;
    *(uint32_t *)memptr196_filter1 = (ld197_filter2 + 9);
    if (!(ld197_filter2)) {
        call208_filter4 = sub_403CC0();
        common_ret_op3 = call208_filter4;
    } else {
        common_ret_op3 = 0;
        goto L_common_ret;
    }
L_common_ret:
    return common_ret_op3;
}

/* sub_404440.seh_filter.4212002 */
static uint32_t sub_404440_seh_filter_4212002(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr263_filter1;
    uint32_t ld264_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr263_filter1 = (void*)arg0_value0;
    ld264_filter2 = *(uint32_t *)memptr263_filter1;
    *(uint32_t *)memptr263_filter1 = (ld264_filter2 + 9);
    return (uint32_t)(((uint8_t)(((unsigned)ld264_filter2 == 0x1B)) & 0x1));
}

/* sub_404560.seh_filter.4212209 */
static uint32_t sub_404560_seh_filter_4212209(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr207_filter1;
    uint32_t ld208_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr207_filter1 = (void*)arg0_value0;
    ld208_filter2 = *(uint32_t *)memptr207_filter1;
    *(uint32_t *)memptr207_filter1 = (ld208_filter2 + 10);
    return (uint32_t)(((uint8_t)(((unsigned)ld208_filter2 == 0)) & 0x1));
}

/* sub_404560.seh_filter.4212292 */
static uint32_t sub_404560_seh_filter_4212292(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr274_filter1;
    uint32_t ld275_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr274_filter1 = (void*)arg0_value0;
    ld275_filter2 = *(uint32_t *)memptr274_filter1;
    *(uint32_t *)memptr274_filter1 = (ld275_filter2 + 10);
    return (uint32_t)(((uint8_t)(((unsigned)ld275_filter2 == 0x1E)) & 0x1));
}

/* sub_404B10.seh_filter.4213611 */
static uint32_t sub_404B10_seh_filter_4213611(void* exception_pointers, void* frame) {
    uint32_t call291_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x58U)), &memory_value1, 4);
    }
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x70U) + -48)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E0U);
    call291_filter0 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E0U));
    return 1;
}

/* sub_404DA0.seh_filter.4214301 */
static uint32_t sub_404DA0_seh_filter_4214301(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr110_filter1;
    uint32_t call118_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr110_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr110_filter1 += 1;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x30U) + -44)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C4U);
    call118_filter2 = sub_403CA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C4U));
    return 0;
}

/* sub_4053C0.seh_filter.4215891 */
static uint32_t sub_4053C0_seh_filter_4215891(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr104_filter1;
    uint32_t ld105_filter2;
    uint32_t ld118_filter3;
    uint32_t ld122_filter4;
    uint32_t EAX_7_05;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value6 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value6, 4);
    }
    memptr104_filter1 = (void*)arg0_value0;
    ld105_filter2 = *(uint32_t *)memptr104_filter1;
    *(uint32_t *)memptr104_filter1 = (ld105_filter2 + 1);
    if (!(ld105_filter2)) {
        goto L_bb_16_filter;
    } else {
        EAX_7_05 = 0;
        goto L_bb_18_filter;
    }
L_bb_16_filter:
    ld118_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x30U) + -32));
    ld122_filter4 = *(uint32_t *)((void*)ld118_filter3);
    EAX_7_05 = ld122_filter4;
L_bb_18_filter:
    return EAX_7_05;
}

/* sub_4053C0.seh_filter.4215923 */
static uint32_t sub_4053C0_seh_filter_4215923(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr125_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value2, 4);
    }
    memptr125_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr125_filter1 += 1;
    return 1;
}

/* sub_4053C0.seh_filter.4215956 */
static uint32_t sub_4053C0_seh_filter_4215956(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr149_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value2, 4);
    }
    memptr149_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr149_filter1 += 1;
    return 0;
}

/* sub_4053C0.seh_filter.4215976 */
static uint32_t sub_4053C0_seh_filter_4215976(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr157_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value2, 4);
    }
    memptr157_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr157_filter1 += 1;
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
