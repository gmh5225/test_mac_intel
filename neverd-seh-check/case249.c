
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
void sub_401140(uint32_t arg0, uint32_t arg1, uint32_t arg2);
uint32_t sub_4011D0(uint32_t arg0, uint32_t arg1);
void sub_401270(uint32_t arg0, uint32_t arg1);
void sub_401330(uint32_t arg0);
uint32_t sub_4013C0(uint32_t arg0, uint32_t arg1);
uint32_t sub_4013F0(uint32_t arg0, uint32_t arg1);
void sub_401440(uint32_t arg0);
uint32_t sub_401460(uint32_t arg0, uint32_t arg1, uint32_t arg2);
void sub_4014A0(uint32_t arg0);
uint32_t sub_401530();
uint32_t sub_403D80(uint32_t arg0);
uint32_t sub_403DA0();
void sub_403DC0(uint32_t arg0, uint32_t arg1);
void sub_403E80(uint32_t arg0, uint32_t arg1);
void sub_403F40(uint32_t arg0, uint32_t arg1);
void sub_404060(uint32_t arg0, uint32_t arg1);
void sub_404180(uint32_t arg0, uint32_t arg1);
void sub_404270(uint32_t arg0, uint32_t arg1);
void sub_404360(uint32_t arg0, uint32_t arg1);
void sub_404490(uint32_t arg0, uint32_t arg1);
void sub_4045C0(uint32_t arg0, uint32_t arg1);
void sub_4046F0(uint32_t arg0, uint32_t arg1);
uint32_t sub_404820();
uint32_t sub_404CC0();
void sub_404F50(uint32_t arg0, uint32_t arg1);
uint32_t sub_405010();
void sub_4050F0(uint32_t arg0);
uint32_t sub_405180();
void sub_405280(uint32_t arg0);
uint32_t sub_405350(uint32_t arg0);
void sub_4054E0(uint32_t arg0);
void sub_405610(uint32_t arg0);
uint32_t sub_405780(uint32_t arg0, uint32_t arg1);
void sub_4057A0();
uint32_t sub_4057B0();
void sub_405850();
uint32_t sub_405870(uint32_t arg0);
uint32_t sub_405990(uint32_t arg0);
uint32_t sub_4059B0(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg31);
void sub_4059E0(uint32_t arg0);
uint32_t sub_4059F0(uint32_t arg0, uint32_t arg1);
uint32_t sub_405A20();
uint32_t sub_405AD0();
uint32_t sub_405AE0();
uint32_t sub_405B00();
uint32_t sub_405CF0();
void sub_405D10(uint32_t arg0);
uint32_t sub_405D20(uint32_t arg0, uint32_t arg1);
uint32_t sub_405D70();
uint8_t sub_405DB0(uint32_t arg0);
uint8_t sub_405DF0(uint32_t arg0);
uint8_t sub_405EA0(uint32_t arg0);
uint32_t sub_405F80(uint32_t arg0);
uint8_t sub_405FA0(uint32_t arg0, uint32_t arg1);
uint32_t sub_405FE0(uint32_t arg0);
uint32_t sub_406030();
uint32_t sub_4060E0();
uint32_t sub_4060F0();
uint32_t sub_406100();
void sub_406110();
uint8_t sub_406120();
uint32_t sub_406130();
void sub_406160();
uint32_t sub_406170();
uint32_t sub_406180();
uint32_t sub_4061A0();
uint32_t sub_4061B0();
uint32_t sub_4061C0();
void sub_4061D0(uint32_t arg0);
uint32_t sub_4061E0();
uint32_t sub_4061F0();
uint32_t sub_406240();
uint32_t sub_406250(uint32_t arg0);
uint32_t sub_4062B0();
uint32_t sub_4062E0();
void sub_406310(uint32_t arg0);
uint32_t sub_406320();
uint32_t sub_406650();
uint32_t sub_406740(uint32_t arg0, uint32_t arg1);
void sub_4067D0();
void sub_4067D8();
uint32_t sub_4067E5(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);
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
static uint32_t sub_401270_seh_filter_4199137(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_401330_seh_filter_4199299(void* exception_pointers, void* arg0, void* frame);
uint64_t _seh_longjmp_unwind4(void);
extern __attribute__((returns_twice)) int32_t _setjmp3(int32_t *, int32_t, ...);
static uint32_t sub_401530_seh_filter_4199963(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4200083(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4200203(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4200305(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4200464(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4200624(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4200749(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4200886(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4201017(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4201146(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4201276(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4201335(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4201508(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4201567(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4201771(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4203547(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4203724(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4207819(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4208170(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4208219(void* exception_pointers, void* frame);
static uint32_t sub_403DC0_seh_filter_4210235(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_403E80_seh_filter_4210431(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_403F40_seh_filter_4210716(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404060_seh_filter_4211009(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404180_seh_filter_4211254(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404270_seh_filter_4211499(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404360_seh_filter_4211705(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404360_seh_filter_4211788(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404490_seh_filter_4212009(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404490_seh_filter_4212097(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4045C0_seh_filter_4212313(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4045C0_seh_filter_4212399(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4046F0_seh_filter_4212622(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4046F0_seh_filter_4212705(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404CC0_seh_filter_4214056(void* exception_pointers, void* frame);
static uint32_t sub_404F50_seh_filter_4214746(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_405610_seh_filter_4216496(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_405610_seh_filter_4216528(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_405610_seh_filter_4216561(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_405610_seh_filter_4216581(void* exception_pointers, void* arg0, void* frame);
uint64_t __CxxLongjmpUnwind(void);
uint32_t _CxxThrowException(uint32_t, uint32_t);
uint32_t _except_handler4_common(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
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
static uint32_t sub_405B00_seh_filter_4217987(void* exception_pointers, void* frame);
extern int32_t _initialize_onexit_table(struct _onexit_table_t *);
static uint32_t sub_405EA0_seh_filter_4218690(void* exception_pointers, void* frame);
extern int32_t _crt_atexit(void (*)(void));
extern int32_t _register_onexit_function(struct _onexit_table_t *, int32_t (*)(void));
extern int32_t _controlfp_s(uint32_t *, uint32_t, uint32_t);
extern void **__current_exception(void);
extern void **__current_exception_context(void);
extern void terminate(void);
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
extern uint8_t unk_400000[46992];
/* neverd.image-code: 0x4070F4=sub_405A20 0x4070F4=sub_405A20 0x4070F4=sub_405A20 0x4070F4=sub_405A20 0x4070F4=sub_405A20 0x4070F4=sub_405A20 0x4070F4=sub_405A20 0x4070F4=sub_405A20 0x4070F4=sub_405A20 0x4070F4=sub_405A20 0x4070F4=sub_405A20 0x4070F4=sub_405A20 0x4070F4=sub_405A20 0x4070F4=sub_405A20 0x4070F4=sub_405A20 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 0x407804=sub_4059F0 */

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
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4010C0, 0x40113E) */
void sub_4010C0(uint32_t arg0, uint32_t arg1) {
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m34;
        uint8_t gap10[16];
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

L_seh_try_begin_0_0:
    __try {
        frame0.var_m20 = 1;
        frame0.var_m34 = arg0;
        sub_401440(arg0);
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
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401140, 0x4011C3) */
void sub_401140(uint32_t arg0, uint32_t arg1, uint32_t arg2) {
    void* memptr710;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m3C;
        uint32_t var_m38;
        uint32_t var_m34;
        uint8_t gap10[16];
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

L_seh_try_begin_0_0:
    __try {
        frame0.var_m20 = 1;
        frame0.var_m34 = 0;
        frame0.var_m38 = arg1;
        memptr710 = (void*)(uint32_t)(uintptr_t)(&frame0.var_m3C);
        frame0.var_m3C = arg0;
        sub_401460(arg0, arg1, 0);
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
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4011D0, 0x401265) */
uint32_t sub_4011D0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld530;
    void* memptr651;
    uint32_t sub672;
    void* memptr723;
    uint32_t ld734;
    uint32_t ld785;
    uint32_t ld836;
    uint32_t ld96_normal8;
    uint32_t ld104_normal9;
    uint32_t ld10410;
    uint32_t ld9611;
    _Alignas(16) struct {
        uint8_t gap0[20];
        uint32_t var_m3C;
        uint32_t var_m38;
        uint32_t var_m34;
        uint32_t var_m30;
        uint8_t gap24[124];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld530 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld530 + 1);
            frame0.var_m30 = 0;
            frame0.var_m34 = 0;
            memptr651 = (void*)(uint32_t)(uintptr_t)(&frame0.var_m38);
            frame0.var_m38 = 0;
            sub672 = (uint32_t)(uintptr_t)(&frame0.var_m38) - 4;
            frame0.var_m3C = -1073741675;
            memptr723 = (void*)(uint32_t)(uintptr_t)(&frame0.var_m38);
            ld734 = *((uint32_t volatile*)(memptr723));
            ld785 = *((uint32_t volatile*)(&frame0.var_m34));
            ld836 = *((uint32_t volatile*)(&frame0.var_m30));
            RaiseException(-1073741675, ld734, ld785, (const uintptr_t *)(uintptr_t)(ld836));
            neverd_seh_normal = 1;
            goto L_bb_6_normal;
        } __finally {
            if (!neverd_seh_normal) {
                ld9611 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld9611 + 1);
            }
        }
L_bb_6_normal:
        neverd_seh_normal = 0;
        ld96_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld96_normal8 + 1);
        neverd_seh_normal = 1;
        goto L_bb_8_normal;
    } __finally {
        if (!neverd_seh_normal) {
            ld10410 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld10410 + 1);
            frame0.var_m30 = 1;
            frame0.var_m34 = arg0;
            _longjmpex((int32_t *)(uintptr_t)(arg0), 1);
            __builtin_unreachable();
        }
    }
L_bb_8_normal:
    ld104_normal9 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld104_normal9 + 1);
    frame0.var_m30 = 1;
    frame0.var_m34 = arg0;
    _longjmpex((int32_t *)(uintptr_t)(arg0), 1);
    __builtin_unreachable();
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401270, 0x401324) */
void sub_401270(uint32_t arg0, uint32_t arg1) {
    uint32_t ld175_normal1;
    uint32_t ld1372;
    uint32_t ld175_local_unwind3;
    uint32_t ld1754;
    uint32_t arg0_filter5;
    _Alignas(16) struct {
        uint32_t var_m30;
        uint8_t gap4[140];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter5 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m30 = arg0;
            sub_401440(arg0);
            neverd_seh_normal = 1;
            goto L_bb_12_normal;
        } __except ((int32_t)sub_401270_seh_filter_4199137((void *)GetExceptionInformation(), &arg0_filter5, &frame0.var_m30)) {
            neverd_seh_normal = 1;
            goto L_bb_9;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld1754 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld1754 + 1);
        }
    }
L_bb_12_normal:
    ld175_normal1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld175_normal1 + 1);
    goto L_bb_7;
L_bb_7:
    return;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        ld1372 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1372 + 1);
        neverd_seh_normal = 1;
        goto L_bb_12_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            ld1754 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld1754 + 1);
        }
    }
L_bb_12_local_unwind:
    ld175_local_unwind3 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld175_local_unwind3 + 1);
    goto L_bb_11;
L_bb_11:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401330, 0x4013B7) */
void sub_401330(uint32_t arg0) {
    uint32_t ld710;
    void* memptr837;
    uint32_t sub858;
    void* memptr909;
    uint32_t ld911;
    uint32_t ld962;
    uint32_t ld1013;
    uint32_t ld13111;
    uint32_t ld14112;
    uint32_t arg0_filter13;
    _Alignas(16) struct {
        uint8_t gap0[20];
        uint32_t var_m3C;
        uint32_t var_m38;
        uint32_t var_m34;
        uint32_t var_m30;
        uint8_t gap24[124];
    } frame0;

    arg0_filter13 = arg0;
L_seh_try_begin_0_0:
    __try {
        ld710 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld710 + 5);
        frame0.var_m30 = 0;
        frame0.var_m34 = 0;
        memptr837 = (void*)(uint32_t)(uintptr_t)(&frame0.var_m38);
        frame0.var_m38 = 0;
        sub858 = (uint32_t)(uintptr_t)(&frame0.var_m38) - 4;
        frame0.var_m3C = -1073741675;
        memptr909 = (void*)(uint32_t)(uintptr_t)(&frame0.var_m38);
        ld911 = *((uint32_t volatile*)(memptr909));
        ld962 = *((uint32_t volatile*)(&frame0.var_m34));
        ld1013 = *((uint32_t volatile*)(&frame0.var_m30));
        RaiseException(-1073741675, ld911, ld962, (const uintptr_t *)(uintptr_t)(ld1013));
L_seh_try_end_0_1:
    } __except ((int32_t)sub_401330_seh_filter_4199299((void *)GetExceptionInformation(), &arg0_filter13, &frame0)) {
L_bb_4:
        ld13111 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld13111 + 7);
        goto L_bb_6;
    }
L_bb_6:
    ld14112 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld14112 + 9);
    return;
}

uint32_t sub_4013C0(uint32_t arg0, uint32_t arg1) {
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

uint32_t sub_4013F0(uint32_t arg0, uint32_t arg1) {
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

void sub_401440(uint32_t arg0) {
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

uint32_t sub_401460(uint32_t arg0, uint32_t arg1, uint32_t arg2) {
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
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4014A0, 0x401527) */
void sub_4014A0(uint32_t arg0) {
    uint32_t ld600;
    uint32_t ld68_normal1;
    uint32_t ld106_local_unwind2;
    uint32_t ld1063;
    uint32_t ld684;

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
            ld600 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld600 + 1);
            neverd_seh_normal = 1;
            goto L_bb_6_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup5:
                goto seh_cleanup6;
seh_cleanup6:
                goto seh_cleanup7;
seh_cleanup7:
                ld684 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld684 + 1);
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
        ld68_normal1 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld68_normal1 + 1);
        neverd_seh_normal = 1;
        goto L_bb_10_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            ld1063 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld1063 + 1);
        }
    }
L_bb_10_local_unwind:
    ld106_local_unwind2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld106_local_unwind2 + 1);
    goto L_bb_9;
L_bb_9:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401530, 0x403DC0) */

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
uint32_t sub_401530() {
    uint32_t call62;
    void* memptr356863;
    uint32_t call356964;
    uint32_t ld3636_normal65;
    uint32_t ld361166;
    void* memptr362167;
    uint32_t call362268;
    uint32_t call365469;
    uint32_t call366770;
    uint32_t add370071;
    uint32_t EAX_21_072;
    uint32_t call372073;
    uint32_t call373374;
    uint32_t call374675;
    uint32_t ld378076;
    uint32_t ld378577;
    uint32_t ld379078;
    uint32_t ld381380;
    uint32_t sub382781;
    uint32_t EAX_31_082;
    uint32_t call384783;
    uint32_t call386084;
    uint32_t call387385;
    uint32_t ld390786;
    uint32_t ld391287;
    uint32_t ld391788;
    uint32_t ld394290;
    uint32_t add395691;
    uint32_t EAX_41_092;
    uint32_t call397693;
    uint32_t call398994;
    uint32_t call400295;
    uint32_t ld402696;
    uint32_t ld403097;
    uint32_t add403198;
    uint32_t add405099;
    uint32_t EAX_52_0100;
    uint32_t call4070101;
    uint32_t call4083102;
    uint32_t call4096103;
    uint32_t ld4134104;
    uint32_t ld4139105;
    uint32_t ld4144106;
    uint32_t ld4188_normal108;
    uint32_t ld4194_normal109;
    uint32_t ld4182110;
    uint32_t ld4219111;
    uint32_t EAX_66_0112;
    uint32_t call4241113;
    uint32_t call4254114;
    uint32_t call4267115;
    uint32_t ld4295116;
    uint32_t ld4299117;
    uint32_t ld4330_normal118;
    uint32_t ld4336_normal119;
    uint32_t ld4324120;
    uint32_t ld4361121;
    uint32_t EAX_82_0122;
    uint32_t call4383123;
    uint32_t call4396124;
    uint32_t call4409125;
    uint32_t ld4447127;
    uint32_t add4479128;
    uint32_t EAX_95_0129;
    uint32_t call4499130;
    uint32_t call4512131;
    uint32_t call4525132;
    uint32_t ld4577134;
    uint32_t add4610135;
    uint32_t EAX_109_0136;
    uint32_t call4630137;
    uint32_t call4643138;
    uint32_t call4656139;
    uint32_t ld4701141;
    uint32_t sub4734142;
    uint32_t EAX_123_0143;
    uint32_t call4754144;
    uint32_t call4767145;
    uint32_t call4780146;
    uint32_t ld4833148;
    uint32_t sub4866149;
    uint32_t EAX_137_0150;
    uint32_t call4886151;
    uint32_t call4899152;
    uint32_t call4912153;
    uint32_t ld4946155;
    uint32_t ld5007157;
    uint32_t ld5041158;
    uint32_t call5055159;
    uint32_t call5068160;
    uint32_t add5084161;
    uint32_t EAX_160_0162;
    uint32_t EAX_161_0163;
    uint32_t call5104164;
    uint32_t call5117165;
    uint32_t call5130166;
    uint32_t ld5178168;
    uint32_t ld5239170;
    uint32_t ld5274171;
    uint32_t call5288172;
    uint32_t call5301173;
    uint32_t add5317174;
    uint32_t EAX_185_0175;
    uint32_t EAX_186_0176;
    uint32_t call5337177;
    uint32_t call5350178;
    uint32_t call5363179;
    uint32_t ld5406181;
    uint32_t EAX_194_0182;
    uint32_t call5421183;
    uint32_t ld5463184;
    uint32_t ld5488185;
    uint32_t call5505186;
    uint32_t call5518187;
    uint32_t ld5552_normal188;
    uint32_t EBP_51_0189;
    uint32_t add5574190;
    uint32_t ld5580191;
    uint32_t sub5587192;
    uint32_t call5594193;
    uint32_t call5620194;
    uint32_t call5633195;
    uint32_t ld5753_normal197;
    uint32_t ld5692198;
    uint32_t call5705199;
    uint32_t ld5722200;
    uint32_t ld5753_local_unwind201;
    uint32_t ld5747202;
    uint32_t call5777203;
    uint32_t call5790204;
    uint32_t ld5825_normal205;
    uint32_t EBP_57_0206;
    uint32_t add5833207;
    uint32_t ld5848208;
    uint32_t sub5855209;
    uint32_t call5862210;
    uint32_t call5888211;
    uint32_t call5901212;
    uint32_t add5922213;
    uint32_t ld5960215;
    uint32_t call5973216;
    uint32_t call5999217;
    uint32_t call6012218;
    uint32_t add6033219;
    uint32_t ld6068221;
    uint32_t call6081222;
    uint32_t call6113223;
    uint32_t call6126224;
    uint32_t add6141225;
    uint32_t call6162226;
    uint32_t add6186227;
    uint32_t call6205228;
    uint32_t call6218229;
    uint32_t call6231230;
    uint32_t add6246231;
    uint32_t call6267232;
    uint32_t add6291233;
    uint32_t call6310234;
    uint32_t call6323235;
    uint32_t call6336236;
    uint32_t add6353237;
    uint32_t ld6390239;
    uint32_t add6447_normal240;
    uint32_t ld6411241;
    uint32_t call6424242;
    uint32_t call6463243;
    uint32_t call6476244;
    uint32_t add6491245;
    uint32_t call6512246;
    uint32_t add6536247;
    uint32_t add6548248;
    uint32_t EAX_314_0249;
    uint32_t call6568250;
    uint32_t call6581251;
    uint32_t call6594252;
    uint32_t call6629253;
    uint32_t ld6648254;
    uint32_t ld6676255;
    void* memptr6680256;
    uint32_t ld6681257;
    void* memptr6685258;
    uint32_t ld6686259;
    uint32_t ld6731_normal261;
    uint32_t ld12994_normal262;
    uint32_t add6758263;
    uint32_t add6770264;
    uint32_t EAX_333_0265;
    uint32_t call6790266;
    uint32_t call6803267;
    uint32_t call6816268;
    uint32_t call6851269;
    uint32_t add6901270;
    uint32_t add6913271;
    uint32_t EAX_352_0272;
    uint32_t call6933273;
    uint32_t call6946274;
    uint32_t call6959275;
    uint32_t call6994276;
    uint32_t add7044277;
    uint32_t add7056278;
    uint32_t EAX_368_0279;
    uint32_t call7076280;
    uint32_t call7089281;
    uint32_t call7102282;
    uint32_t ld7122283;
    uint32_t ld7188285;
    uint32_t ld7201286;
    uint32_t add7208287;
    uint32_t EAX_386_0288;
    uint32_t call7228289;
    uint32_t call7241290;
    uint32_t call7254291;
    uint32_t ld7306293;
    uint32_t add7339294;
    uint32_t EAX_400_0295;
    uint32_t call7359296;
    uint32_t call7372297;
    uint32_t call7385298;
    uint32_t call7398299;
    uint32_t call7411300;
    uint8_t DL_194_0_low301;
    uint32_t EDX_194_0302;
    uint32_t ECX_205_0303;
    uint32_t EAX_408_0304;
    uint32_t ld7439305;
    uint32_t add7440306;
    uint32_t ld7451307;
    uint32_t ld7458308;
    uint32_t ECX_222_0309;
    uint32_t EAX_433_0310;
    uint32_t add7461311;
    uint32_t ECX_223_0312;
    uint32_t EAX_435_0313;
    uint32_t add7466314;
    uint32_t call7482315;
    uint32_t call7495316;
    uint32_t call7508317;
    uint8_t CL_201_0_low318;
    uint32_t ESI_16_0319;
    uint32_t ECX_211_0320;
    uint32_t EAX_416_0321;
    uint32_t ld7552322;
    uint32_t add7577323;
    uint32_t EAX_424_0324;
    uint32_t add7584325;
    uint32_t call7619326;
    uint32_t call7632327;
    uint32_t call7645328;
    uint8_t DL_211_0_low329;
    uint32_t EDX_211_0330;
    uint32_t ECX_225_0331;
    uint32_t EAX_438_0332;
    uint32_t ld7675333;
    uint32_t add7676334;
    uint32_t ld7687335;
    uint32_t add7688336;
    uint32_t ld7699337;
    uint32_t ECX_243_0338;
    uint32_t EAX_466_0339;
    uint32_t add7703340;
    uint32_t ld7713341;
    uint32_t ld7720342;
    uint32_t ECX_245_0343;
    uint32_t EAX_471_0344;
    uint32_t add7723345;
    uint32_t ECX_246_0346;
    uint32_t EAX_473_0347;
    uint32_t add7728348;
    uint32_t call7744349;
    uint32_t call7757350;
    uint32_t call7770351;
    uint8_t CL_221_0_low352;
    uint32_t ESI_23_0353;
    uint32_t ECX_231_0354;
    uint32_t EAX_446_0355;
    uint32_t ld7874_local_unwind356;
    uint32_t ld7880_local_unwind357;
    uint32_t ld7814358;
    uint32_t ld7874_normal359;
    uint32_t ld7880_normal360;
    uint32_t ld7838361;
    uint32_t add7860362;
    uint32_t EAX_457_0363;
    uint32_t add7867364;
    uint32_t call7921365;
    uint32_t call7934366;
    uint32_t call7947367;
    uint8_t DL_230_0_low368;
    uint32_t EDX_230_0369;
    uint32_t ECX_248_0370;
    uint32_t EAX_478_0371;
    uint32_t ld8001_normal372;
    uint32_t ld8007_normal373;
    uint32_t EAX_488_0374;
    uint32_t t57_204_0375;
    uint32_t add8011376;
    uint32_t call8027377;
    uint32_t call8040378;
    uint32_t call8053379;
    uint8_t CL_247_0_low380;
    uint32_t ESI_32_0381;
    uint32_t ECX_257_0382;
    uint32_t EAX_489_0383;
    uint32_t ld8102_normal384;
    uint32_t ld8108_normal385;
    uint32_t t57_207_0386;
    uint32_t EBP_100_0387;
    uint32_t ld8135388;
    uint32_t add8150389;
    uint32_t call8165390;
    uint32_t call8178391;
    uint32_t call8191392;
    uint8_t DL_245_0_low393;
    uint32_t EDX_245_0394;
    uint32_t ECX_266_0395;
    uint32_t EAX_505_0396;
    uint32_t ld8266_normal397;
    uint32_t ld8272_normal398;
    uint32_t ld8244399;
    uint32_t ld8285_normal400;
    uint32_t ld8291_normal401;
    uint32_t EAX_520_0402;
    uint32_t t57_215_0403;
    uint32_t add8294404;
    uint32_t call8309405;
    uint32_t call8322406;
    uint32_t call8335407;
    uint8_t DL_254_0_low408;
    uint32_t EDX_254_0409;
    uint32_t ESI_37_0410;
    uint32_t ECX_277_0411;
    uint32_t EAX_521_0412;
    uint32_t ld8368413;
    uint32_t EAX_524_0414;
    uint32_t call8381415;
    uint32_t add8391416;
    uint32_t ld8404417;
    uint32_t ld8411418;
    uint32_t ECX_295_0419;
    uint32_t EAX_547_0420;
    uint32_t add8412421;
    uint32_t add8413422;
    uint32_t call8418423;
    uint32_t call8431424;
    uint8_t DL_260_0_low425;
    uint32_t EDX_260_0426;
    uint32_t ESI_39_0427;
    uint32_t ECX_283_0428;
    uint32_t EAX_530_0429;
    uint32_t ld8480430;
    uint32_t EAX_538_0431;
    uint32_t call8494432;
    uint32_t add8538433;
    uint32_t add8539434;
    uint32_t call8563435;
    uint32_t call8576436;
    uint8_t DL_272_0_low437;
    uint32_t EDX_272_0438;
    uint32_t ECX_298_0439;
    uint32_t EAX_551_0440;
    uint32_t ld8609441;
    uint32_t EAX_554_0442;
    uint32_t call8622443;
    uint32_t add8633444;
    uint32_t ld8644445;
    uint32_t add8645446;
    uint32_t ld8656447;
    uint32_t ECX_317_0448;
    uint32_t EAX_581_0449;
    uint32_t add8659450;
    uint32_t ld8669451;
    uint32_t ld8676452;
    uint32_t ECX_319_0453;
    uint32_t EAX_586_0454;
    uint32_t add8678455;
    uint32_t call8683456;
    uint32_t call8696457;
    uint8_t DL_278_0_low458;
    uint32_t EDX_278_0459;
    uint32_t ESI_45_0460;
    uint32_t ECX_304_0461;
    uint32_t EAX_560_0462;
    uint32_t ld8832_local_unwind463;
    uint32_t ld8838_local_unwind464;
    uint32_t ld8745465;
    uint32_t EAX_571_0466;
    uint32_t call8759467;
    uint32_t ld8832_normal468;
    uint32_t ld8838_normal469;
    uint32_t ld8797470;
    uint32_t add8824471;
    uint32_t add8825472;
    uint32_t call8868473;
    uint32_t call8881474;
    uint32_t ld8916_normal475;
    uint32_t add8917_normal476;
    uint32_t EAX_593_0477;
    uint32_t EBP_116_0478;
    uint32_t add8924479;
    uint32_t sub8931480;
    uint32_t call8938481;
    uint32_t call8951482;
    uint32_t call8964483;
    uint32_t ld8999_normal484;
    uint32_t EBP_117_0485;
    uint32_t ld9026486;
    uint32_t call9041487;
    uint32_t call9067488;
    uint32_t call9080489;
    uint32_t ld9135_normal490;
    uint32_t ld9113491;
    uint32_t ld9148_normal492;
    uint32_t add9149_normal493;
    uint32_t EAX_622_0494;
    uint32_t EBP_121_0495;
    uint32_t add9156496;
    uint32_t sub9163497;
    uint32_t call9170498;
    uint32_t call9183499;
    uint32_t call9196500;
    uint32_t ld9221501;
    uint32_t ld9238502;
    uint32_t ld9244503;
    uint32_t add9245504;
    uint32_t EAX_633_0505;
    uint32_t call9256506;
    uint32_t EAX_635_0507;
    uint32_t call9277508;
    uint32_t call9291509;
    uint32_t ld9311510;
    uint32_t ld9341511;
    uint32_t EAX_643_0512;
    uint32_t call9360513;
    uint32_t EAX_646_0514;
    uint32_t call9381515;
    uint32_t call9394516;
    uint32_t ld9415517;
    uint32_t ld9431518;
    uint32_t ld9439519;
    uint32_t add9440520;
    uint32_t add9447521;
    uint32_t ld9458522;
    uint32_t EAX_662_0523;
    uint32_t add9461524;
    uint32_t EAX_664_0525;
    uint32_t call9471526;
    uint32_t EAX_666_0527;
    uint32_t call9492528;
    uint32_t call9506529;
    uint32_t ld9526530;
    uint32_t ld9561_local_unwind531;
    uint32_t ld9555532;
    uint32_t EAX_674_0533;
    uint32_t call9574534;
    uint32_t EAX_677_0535;
    uint32_t call9608536;
    uint32_t call9621537;
    uint32_t ld9642538;
    uint32_t ld9675_normal539;
    uint32_t add9676_normal540;
    uint32_t EAX_690_0541;
    uint32_t EAX_691_0542;
    uint32_t call9687543;
    uint32_t EAX_693_0544;
    uint32_t call9708545;
    uint32_t call9722546;
    uint32_t ld9742547;
    uint32_t ld9775_normal548;
    uint32_t EBP_139_0549;
    uint32_t ld9802550;
    uint32_t EAX_708_0551;
    uint32_t call9821552;
    uint32_t EAX_710_0553;
    uint32_t call9842554;
    uint32_t call9856555;
    uint32_t ld9876556;
    uint32_t ld9929_normal557;
    uint32_t ld9907558;
    uint32_t ld9942_normal559;
    uint32_t add9943_normal560;
    uint32_t EAX_724_0561;
    uint32_t EAX_725_0562;
    uint32_t call9954563;
    uint32_t EAX_727_0564;
    uint32_t call9975565;
    uint32_t call9989566;
    uint32_t call1001013750567;
    uint32_t ld10075_normal568;
    uint32_t ld10047569;
    uint32_t call10060570;
    uint32_t call10094571;
    uint32_t call10107572;
    uint32_t EDI_1_0573;
    uint32_t ESI_50_0574;
    uint32_t call1014113751575;
    uint32_t ld10219_normal576;
    uint32_t ld10177577;
    uint32_t call10190578;
    uint32_t add10201579;
    uint32_t add10208580;
    uint32_t call10238581;
    uint32_t call10251582;
    uint32_t ld10276583;
    uint32_t ld10335_normal584;
    uint32_t ld10307585;
    uint32_t call10320586;
    uint32_t call10354587;
    uint32_t call10367588;
    uint32_t call1039313752589;
    uint32_t ld10456_normal590;
    uint32_t ld10462_normal591;
    uint32_t ld10430592;
    uint32_t call1043713753593;
    uint32_t ESI_55_0594;
    uint32_t ld10525_normal595;
    uint32_t ld10497596;
    uint32_t call10510597;
    uint32_t call10544598;
    uint32_t call10557599;
    uint32_t call1058313754600;
    uint32_t ld10680_normal601;
    uint32_t ld10688_normal602;
    uint32_t ld10621603;
    uint32_t ld10702_normal604;
    uint32_t ld10651605;
    uint32_t call10664606;
    uint32_t call10721607;
    uint32_t call10734608;
    uint32_t ld10769609;
    uint32_t ld10774610;
    uint32_t ld10779611;
    uint32_t ld10804613;
    uint32_t ld10823614;
    uint32_t ld10878_normal615;
    uint32_t ld10848616;
    uint32_t EAX_808_0617;
    uint32_t call10863618;
    uint32_t call10897619;
    uint32_t call10910620;
    uint32_t ld10992_normal621;
    uint32_t ld11023_normal_normal622;
    uint32_t ld10951623;
    uint32_t call10964624;
    uint32_t call11048625;
    uint32_t call11061626;
    uint32_t call11074627;
    uint32_t call11087628;
    uint32_t ld11122629;
    uint32_t ld11127630;
    uint32_t ld11132631;
    uint32_t ld11157633;
    uint32_t ld11172634;
    uint32_t ld11195635;
    uint32_t ld11200636;
    uint32_t ld11205637;
    uint32_t ld11230639;
    uint32_t add11244640;
    uint32_t EAX_840_0641;
    uint32_t EAX_841_0642;
    uint32_t call11264643;
    uint32_t call11277644;
    uint32_t call11290645;
    uint32_t ld11310646;
    uint32_t ld11334647;
    uint32_t ld11339648;
    uint32_t ld11344649;
    uint32_t ld11368651;
    uint32_t add11375652;
    uint32_t EAX_853_0653;
    uint32_t call11395654;
    uint32_t call11408655;
    uint32_t call11421656;
    uint32_t call11434657;
    uint32_t call11447658;
    uint32_t ld11469659;
    uint32_t call11474660;
    uint32_t and11493661;
    uint32_t call11512662;
    void* memptr11531663;
    double call1154113759664;
    double x87_narrow665;
    uint64_t v666;
    void* memptr11563667;
    double call1157313760668;
    double x87_narrow11586669;
    uint64_t v670;
    uint32_t ld11597671;
    uint32_t add11599672;
    uint32_t ld11605673;
    uint32_t EDI_10_0674;
    uint32_t ESI_67_0675;
    uint32_t add11614676;
    uint32_t ld11620677;
    uint32_t EDI_12_0678;
    uint32_t ESI_70_0679;
    uint32_t call11635680;
    uint32_t call11648681;
    uint32_t ld11665682;
    uint32_t call11683683;
    uint32_t call11696684;
    uint32_t ld11738_normal685;
    uint32_t ld11760_normal686;
    uint32_t ld11765_normal687;
    uint32_t ld11770_normal688;
    uint32_t ld11731690;
    uint32_t add11796691;
    uint32_t EAX_887_0692;
    uint32_t call11816693;
    uint32_t call11829694;
    uint32_t call11842695;
    uint32_t ld11876696;
    uint32_t ld11881697;
    uint32_t ld11886698;
    uint32_t ld11928_normal700;
    uint32_t ld11950_normal701;
    uint32_t ld11955_normal702;
    uint32_t ld11960_normal703;
    uint32_t ld11921705;
    uint32_t add11986706;
    uint32_t EAX_899_0707;
    uint32_t call12006708;
    uint32_t call12019709;
    uint32_t call12032710;
    uint32_t ld12055711;
    uint32_t ld12076_normal712;
    uint32_t ld12088_normal713;
    uint32_t ld12092_normal714;
    uint32_t ld12098_normal715;
    uint32_t ld12103_normal716;
    uint32_t ld12114_normal717;
    uint32_t ld12070718;
    uint32_t add12128719;
    uint32_t ld12139720;
    uint32_t ESI_76_0721;
    uint32_t EAX_916_0722;
    uint32_t call12154723;
    uint32_t call12167724;
    uint32_t call12180725;
    uint32_t ld12204726;
    uint32_t ld12208727;
    uint32_t ld12212728;
    uint32_t ld12223729;
    uint32_t ld12256_normal730;
    uint32_t ld12268_normal731;
    uint32_t ld12272_normal732;
    uint32_t ld12277_normal733;
    uint32_t ld12288_normal734;
    uint32_t ld12244735;
    uint32_t add12302736;
    uint32_t ld12313737;
    uint32_t ESI_79_0738;
    uint32_t EAX_936_0739;
    uint32_t call12328740;
    uint32_t call12341741;
    uint32_t call12354742;
    uint32_t ld12370743;
    uint32_t ld12374744;
    uint32_t ld12378745;
    uint32_t ld12426_normal746;
    uint32_t ld12438_normal747;
    uint32_t ld12442_normal748;
    uint32_t ld12447_normal749;
    uint32_t ld12460_normal_normal750;
    uint32_t ld12466_normal_normal751;
    uint32_t ld12400752;
    uint32_t add12487753;
    uint32_t EAX_957_0754;
    uint32_t call12507755;
    uint32_t call12520756;
    uint32_t call12533757;
    uint32_t ld12560758;
    uint32_t ld12565759;
    uint32_t ld12570760;
    uint32_t ld12624_normal762;
    uint32_t ld12646_normal763;
    uint32_t ld12651_normal764;
    uint32_t ld12656_normal765;
    uint32_t ld12681_normal_normal767;
    uint32_t ld12604768;
    uint32_t add12702769;
    uint32_t EAX_976_0770;
    uint32_t call12722771;
    uint32_t call12735772;
    uint32_t call12746773;
    uint32_t call12756774;
    uint32_t call12768775;
    uint32_t ld12809776;
    uint32_t add12820777;
    uint32_t ld12835778;
    uint32_t ld12858_normal779;
    uint32_t ld12900780;
    uint32_t ld12922781;
    void* memptr12926782;
    uint32_t ld12927783;
    void* memptr12931784;
    uint32_t ld12932785;
    uint32_t ld12968_normal787;
    uint32_t ld13019788;
    uint32_t EBP_201_0790;
    uint32_t ESP_933_0791;
    uint32_t ld13061792;
    uint32_t add13069793;
    uint32_t sub13071794;
    uint32_t add13075795;
    uint32_t call1308813769796;
    uint32_t ld3636797;
    uint32_t ld12858798;
    uint32_t add6447799;
    uint32_t ld8001800;
    uint32_t ld8007801;
    uint32_t ld8285802;
    uint32_t ld8291803;
    uint32_t ld8916804;
    uint32_t add8917805;
    uint32_t ld9148806;
    uint32_t add9149807;
    uint32_t ld9675808;
    uint32_t add9676809;
    uint32_t ld9942810;
    uint32_t add9943811;
    uint32_t ld10075812;
    uint32_t ld10219813;
    uint32_t ld10335814;
    uint32_t ld10525815;
    uint32_t ld10702816;
    uint32_t ld10878817;
    uint32_t ld11023_nested818;
    uint32_t ld10992819;
    uint32_t ld11023_normal820;
    uint32_t ld11023821;
    uint32_t ld4188822;
    uint32_t ld4330823;
    uint32_t ld5552824;
    uint32_t ld5825825;
    uint32_t ld8102826;
    uint32_t ld8108827;
    uint32_t ld8999828;
    uint32_t ld9775829;
    uint32_t ld10456830;
    uint32_t ld11765831;
    uint32_t ld11770832;
    uint32_t ld11955834;
    uint32_t ld11960835;
    uint32_t ld12092837;
    uint32_t ld12103838;
    uint32_t ld12250839;
    uint32_t ld12272840;
    uint32_t ld12277841;
    uint32_t ld12466_nested842;
    uint32_t ld12407843;
    uint32_t ld12442844;
    uint32_t ld12447845;
    uint32_t ld12466_normal846;
    uint32_t ld12466847;
    uint32_t ld12681_nested848;
    uint32_t ld12651849;
    uint32_t ld12656850;
    uint32_t ld12681_normal852;
    uint32_t ld12681853;
    uint32_t ld12994854;
    uint32_t ld13114855;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m10C;
        uint32_t var_m108;
        uint32_t var_m104;
        uint32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        uint32_t var_mF4;
        uint8_t gap20[120];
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
    volatile unsigned char seh_inner_normal856;
    volatile unsigned char seh_inner_normal857;
    volatile unsigned char seh_inner_normal858;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    frame0.var_m78 = -2;
    goto L_bb_1;
L_bb_1:
    frame0.var_m10 = 1;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7110U);
    call62 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7110U));
    frame0.var_m14 = 0;
    frame0.var_m18 = (uint32_t)(uintptr_t)(&frame0.var_m8);
    memptr356863 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint32_t *)memptr356863 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x712CU);
    call356964 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x712CU));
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
seh_cleanup903:
            goto seh_cleanup904;
seh_cleanup904:
            ld3636797 = frame0.var_m8;
            if (((unsigned)frame0.var_m20 != 0)) {
                goto seh_cleanup905;
            } else {
                goto seh_cleanup907;
            }
seh_cleanup905:
            goto seh_cleanup906;
seh_cleanup906:
            goto seh_cleanup_done908;
seh_cleanup907:
            frame0.var_m8 = (ld3636797 + 1);
            goto seh_cleanup906;
seh_cleanup_done908:;
        }
    }
L_bb_6_normal:
    ld3636_normal65 = frame0.var_m8;
    if (((unsigned)frame0.var_m20 != 0)) {
        goto L_bb_3_finally_after;
    } else {
        goto L_bb_7_normal;
    }
L_bb_7_normal:
    frame0.var_m8 = (ld3636_normal65 + 1);
    goto L_bb_3_finally_after;
L_bb_3_finally_after:
    ld361166 = frame0.var_m8;
    goto L_bb_4;
L_bb_4:
    if (((unsigned)ld361166 == 2)) {
        goto L_bb_9;
    } else {
        goto L_bb_5;
    }
L_bb_5:
    *(uint32_t *)((char*)&frame0 + 36) = ld361166;
    memptr362167 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint32_t *)memptr362167 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call362268 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_10;
L_bb_9:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call365469 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_10;
L_bb_10:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x715CU);
    call366770 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x715CU));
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
    } __except ((int32_t)sub_401530_seh_filter_4199963((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_13;
    }
L_bb_13:
    add370071 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_21_072 = add370071;
    goto L_bb_15;
L_seh_try_end_1_1:
    __try {
        EAX_21_072 = 1;
        goto L_bb_15;
    } __except ((int32_t)sub_401530_seh_filter_4199963((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_13;
    }
L_bb_15:
    if (((unsigned)EAX_21_072 == 1)) {
        goto L_bb_17;
    } else {
        goto L_bb_16;
    }
L_bb_16:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_21_072;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call372073 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_18;
L_bb_17:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call373374 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_18;
L_bb_18:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x716CU);
    call374675 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x716CU));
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
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld378076 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld378577 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld379078 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld378076, ld378577, (const uintptr_t *)(uintptr_t)(ld379078));
        goto L_bb_19_seh_cont;
L_bb_19_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_20;
    } __except ((int32_t)sub_401530_seh_filter_4200083((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_22;
    }
L_bb_20:
    ld381380 = frame0.var_m8;
    EAX_31_082 = ld381380;
    goto L_bb_23;
L_bb_22:
    sub382781 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_31_082 = sub382781;
    goto L_bb_23;
L_bb_23:
    if (((unsigned)EAX_31_082 == (unsigned)-1)) {
        goto L_bb_25;
    } else {
        goto L_bb_24;
    }
L_bb_24:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_31_082;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call384783 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_26;
L_bb_25:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call386084 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_26;
L_bb_26:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x717CU);
    call387385 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x717CU));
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
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld390786 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld391287 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld391788 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld390786, ld391287, (const uintptr_t *)(uintptr_t)(ld391788));
        goto L_bb_27_seh_cont;
L_bb_27_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_28;
    } __except ((int32_t)sub_401530_seh_filter_4200203((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_30;
    }
L_bb_28:
    ld394290 = frame0.var_m8;
    EAX_41_092 = ld394290;
    goto L_bb_31;
L_bb_30:
    add395691 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_41_092 = add395691;
    goto L_bb_31;
L_bb_31:
    if (((unsigned)EAX_41_092 == 2)) {
        goto L_bb_33;
    } else {
        goto L_bb_32;
    }
L_bb_32:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_41_092;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call397693 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_34;
L_bb_33:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call398994 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_34;
L_bb_34:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x718CU);
    call400295 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x718CU));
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
        ld402696 = *((uint32_t volatile*)(&frame0.var_m14));
        ld403097 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld402696))));
        add403198 = ld403097 + 1;
        frame0.var_m8 = add403198;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_4_1;
    } __except ((int32_t)sub_401530_seh_filter_4200305((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_37;
    }
L_bb_37:
    add405099 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_52_0100 = add405099;
    goto L_bb_39;
L_seh_try_end_4_1:
    __try {
        EAX_52_0100 = add403198;
        goto L_bb_39;
    } __except ((int32_t)sub_401530_seh_filter_4200305((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_37;
    }
L_bb_39:
    if (((unsigned)EAX_52_0100 == 2)) {
        goto L_bb_41;
    } else {
        goto L_bb_40;
    }
L_bb_40:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_52_0100;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call4070101 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_42;
L_bb_41:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call4083102 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_42;
L_bb_42:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x719CU);
    call4096103 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x719CU));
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
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            frame0.var_mF4 = 0;
            frame0.var_mF8 = -1073741675;
            ld4134104 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld4139105 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld4144106 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld4134104, ld4139105, (const uintptr_t *)(uintptr_t)(ld4144106));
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
seh_cleanup910:
                goto seh_cleanup911;
seh_cleanup911:
                ld4188822 = frame0.var_m8;
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup912;
                } else {
                    goto seh_cleanup914;
                }
seh_cleanup912:
                goto seh_cleanup913;
seh_cleanup913:
                goto seh_cleanup_done915;
seh_cleanup914:
                frame0.var_m8 = (ld4188822 + 1);
                goto seh_cleanup913;
seh_cleanup_done915:;
            }
        }
L_bb_47_normal:
        ld4188_normal108 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4194_normal109 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld4194_normal109 == 0)) {
            goto L_bb_45_finally_after;
        } else {
            goto L_bb_48_normal;
        }
L_bb_48_normal:
        frame0.var_m8 = (ld4188_normal108 + 1);
        goto L_bb_45_finally_after;
L_bb_45_finally_after:
        ld4182110 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_46;
L_bb_46:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_5_1;
    } __except ((int32_t)sub_401530_seh_filter_4200464((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_51;
    }
L_bb_51:
    ld4219111 = frame0.var_m8;
    if (((unsigned)ld4219111 != 2)) {
        goto L_bb_51_phi_bb_53;
    } else {
        goto L_bb_52;
    }
L_bb_52:
    frame0.var_m8 = 3;
    EAX_66_0112 = 3;
    goto L_bb_54;
L_bb_51_phi_bb_53:
    EAX_66_0112 = ld4219111;
    goto L_bb_54;
L_seh_try_end_5_1:
    __try {
        EAX_66_0112 = ld4182110;
        goto L_bb_54;
    } __except ((int32_t)sub_401530_seh_filter_4200464((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_51;
    }
L_bb_54:
    if (((unsigned)EAX_66_0112 == 3)) {
        goto L_bb_56;
    } else {
        goto L_bb_55;
    }
L_bb_55:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_66_0112;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call4241113 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_57;
L_bb_56:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call4254114 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_57;
L_bb_57:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71ACU);
    call4267115 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71ACU));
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
            ld4295116 = *((uint32_t volatile*)(&frame0.var_m14));
            ld4299117 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4295116))));
            frame0.var_m8 = (ld4299117 + 1);
            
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
seh_cleanup917:
                goto seh_cleanup918;
seh_cleanup918:
                ld4330823 = frame0.var_m8;
                if (((unsigned)frame0.var_m28 == 0)) {
                    goto seh_cleanup919;
                } else {
                    goto seh_cleanup921;
                }
seh_cleanup919:
                goto seh_cleanup920;
seh_cleanup920:
                goto seh_cleanup_done922;
seh_cleanup921:
                frame0.var_m8 = (ld4330823 + 1);
                goto seh_cleanup920;
seh_cleanup_done922:;
            }
        }
L_bb_62_normal:
        ld4330_normal118 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4336_normal119 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld4336_normal119 == 0)) {
            goto L_bb_60_finally_after;
        } else {
            goto L_bb_63_normal;
        }
L_bb_63_normal:
        frame0.var_m8 = (ld4330_normal118 + 1);
        goto L_bb_60_finally_after;
L_bb_60_finally_after:
        ld4324120 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_61;
L_bb_61:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_7_1;
    } __except ((int32_t)sub_401530_seh_filter_4200624((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_66;
    }
L_bb_66:
    ld4361121 = frame0.var_m8;
    if (((unsigned)ld4361121 != 2)) {
        goto L_bb_66_phi_bb_68;
    } else {
        goto L_bb_67;
    }
L_bb_67:
    frame0.var_m8 = 3;
    EAX_82_0122 = 3;
    goto L_bb_69;
L_bb_66_phi_bb_68:
    EAX_82_0122 = ld4361121;
    goto L_bb_69;
L_seh_try_end_7_1:
    __try {
        EAX_82_0122 = ld4324120;
        goto L_bb_69;
    } __except ((int32_t)sub_401530_seh_filter_4200624((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_66;
    }
L_bb_69:
    if (((unsigned)EAX_82_0122 == 3)) {
        goto L_bb_71;
    } else {
        goto L_bb_70;
    }
L_bb_70:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_82_0122;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call4383123 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_72;
L_bb_71:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call4396124 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_72;
L_bb_72:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71BCU);
    call4409125 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71BCU));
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
        *(uint32_t*)((char*)&frame0 + 36) = -1073741819;
        sub_401440(-1073741819);
        goto L_bb_73_seh_cont;
L_bb_73_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_74;
    } __except ((int32_t)sub_401530_seh_filter_4200749((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_76;
    }
L_bb_74:
    ld4447127 = frame0.var_m8;
    EAX_95_0129 = ld4447127;
    goto L_bb_77;
L_bb_76:
    add4479128 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_95_0129 = add4479128;
    goto L_bb_77;
L_bb_77:
    if (((unsigned)EAX_95_0129 == 2)) {
        goto L_bb_79;
    } else {
        goto L_bb_78;
    }
L_bb_78:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_95_0129;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call4499130 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_80;
L_bb_79:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call4512131 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_80;
L_bb_80:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71CCU);
    call4525132 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71CCU));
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
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = (uint32_t)(uintptr_t)(&frame0.var_m8);
        sub_401460((uint32_t)(uintptr_t)(&frame0.var_m8), 0, 0);
        goto L_bb_81_seh_cont;
L_bb_81_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_82;
    } __except ((int32_t)sub_401530_seh_filter_4200886((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_84;
    }
L_bb_82:
    ld4577134 = frame0.var_m8;
    EAX_109_0136 = ld4577134;
    goto L_bb_85;
L_bb_84:
    add4610135 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_109_0136 = add4610135;
    goto L_bb_85;
L_bb_85:
    if (((unsigned)EAX_109_0136 == 2)) {
        goto L_bb_87;
    } else {
        goto L_bb_86;
    }
L_bb_86:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_109_0136;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call4630137 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_88;
L_bb_87:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call4643138 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_88;
L_bb_88:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71DCU);
    call4656139 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71DCU));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_89;
L_bb_89:
    __try {
        *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(&frame0.var_m8);
        *(uint32_t*)((char*)&frame0 + 32) = -1073741819;
        sub_4010C0(-1073741819, (uint32_t)(uintptr_t)(&frame0.var_m8));
        goto L_bb_89_seh_cont;
L_bb_89_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_90;
    } __except ((int32_t)sub_401530_seh_filter_4201017((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_92;
    }
L_bb_90:
    ld4701141 = frame0.var_m8;
    EAX_123_0143 = ld4701141;
    goto L_bb_93;
L_bb_92:
    sub4734142 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_123_0143 = sub4734142;
    goto L_bb_93;
L_bb_93:
    if (((unsigned)EAX_123_0143 == 0x62)) {
        goto L_bb_95;
    } else {
        goto L_bb_94;
    }
L_bb_94:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_123_0143;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call4754144 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_96;
L_bb_95:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call4767145 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_96;
L_bb_96:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71ECU);
    call4780146 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71ECU));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_97;
L_bb_97:
    __try {
        *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(&frame0.var_m8);
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = (uint32_t)(uintptr_t)(&frame0.var_m8);
        sub_401140((uint32_t)(uintptr_t)(&frame0.var_m8), 0, (uint32_t)(uintptr_t)(&frame0.var_m8));
        goto L_bb_97_seh_cont;
L_bb_97_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_98;
    } __except ((int32_t)sub_401530_seh_filter_4201146((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_100;
    }
L_bb_98:
    ld4833148 = frame0.var_m8;
    EAX_137_0150 = ld4833148;
    goto L_bb_101;
L_bb_100:
    sub4866149 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_137_0150 = sub4866149;
    goto L_bb_101;
L_bb_101:
    if (((unsigned)EAX_137_0150 == 0x62)) {
        goto L_bb_103;
    } else {
        goto L_bb_102;
    }
L_bb_102:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_137_0150;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call4886151 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_104;
L_bb_103:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call4899152 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_104;
L_bb_104:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71FCU);
    call4912153 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71FCU));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_105;
L_bb_105:
    __try {
        *(uint32_t*)((char*)&frame0 + 36) = -1073741819;
        sub_401440(-1073741819);
        goto L_bb_105_seh_cont;
L_bb_105_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_106;
    } __except ((int32_t)sub_401530_seh_filter_4201276((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_108;
    }
L_bb_106:
    ld4946155 = frame0.var_m8;
    EAX_161_0163 = ld4946155;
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
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        sub_401440(0);
        goto L_bb_109_seh_cont;
L_bb_109_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_110;
    } __except ((int32_t)sub_401530_seh_filter_4201335((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_112;
    }
L_bb_110:
    ld5007157 = frame0.var_m8;
    EAX_160_0162 = ld5007157;
    goto L_bb_116;
L_bb_112:
    ld5041158 = frame0.var_m8;
    if (((unsigned)ld5041158 == 1)) {
        goto L_bb_114;
    } else {
        goto L_bb_113;
    }
L_bb_113:
    *(uint32_t *)((char*)&frame0 + 36) = ld5041158;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5055159 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_115;
L_bb_114:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x720CU);
    call5068160 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x720CU));
    goto L_bb_115;
L_bb_115:
    add5084161 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_160_0162 = add5084161;
    goto L_bb_116;
L_bb_116:
    EAX_161_0163 = EAX_160_0162;
    goto L_bb_117;
L_bb_117:
    if (((unsigned)EAX_161_0163 == 2)) {
        goto L_bb_119;
    } else {
        goto L_bb_118;
    }
L_bb_118:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_161_0163;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5104164 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_120;
L_bb_119:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call5117165 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_120;
L_bb_120:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x721CU);
    call5130166 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x721CU));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_121;
L_bb_121:
    __try {
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = (uint32_t)(uintptr_t)(&frame0.var_m8);
        sub_401460((uint32_t)(uintptr_t)(&frame0.var_m8), 0, 0);
        goto L_bb_121_seh_cont;
L_bb_121_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_122;
    } __except ((int32_t)sub_401530_seh_filter_4201508((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_124;
    }
L_bb_122:
    ld5178168 = frame0.var_m8;
    EAX_186_0176 = ld5178168;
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
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        sub_401440(0);
        goto L_bb_125_seh_cont;
L_bb_125_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_126;
    } __except ((int32_t)sub_401530_seh_filter_4201567((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_128;
    }
L_bb_126:
    ld5239170 = frame0.var_m8;
    EAX_185_0175 = ld5239170;
    goto L_bb_132;
L_bb_128:
    ld5274171 = frame0.var_m8;
    if (((unsigned)ld5274171 == 1)) {
        goto L_bb_130;
    } else {
        goto L_bb_129;
    }
L_bb_129:
    *(uint32_t *)((char*)&frame0 + 36) = ld5274171;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5288172 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_131;
L_bb_130:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x720CU);
    call5301173 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x720CU));
    goto L_bb_131;
L_bb_131:
    add5317174 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_185_0175 = add5317174;
    goto L_bb_132;
L_bb_132:
    EAX_186_0176 = EAX_185_0175;
    goto L_bb_133;
L_bb_133:
    if (((unsigned)EAX_186_0176 == 2)) {
        goto L_bb_135;
    } else {
        goto L_bb_134;
    }
L_bb_134:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_186_0176;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5337177 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_136;
L_bb_135:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call5350178 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_136;
L_bb_136:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x722CU);
    call5363179 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x722CU));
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
            *(uint32_t*)((char*)&frame0 + 36) = -1073741819;
            sub_401440(-1073741819);
            goto L_bb_138_seh_cont;
L_bb_138_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_139;
        } __except ((int32_t)sub_401530_seh_filter_4201771((void *)GetExceptionInformation(), &frame0)) {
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
    ld5406181 = frame0.var_m8;
    EAX_194_0182 = ld5406181;
    goto L_bb_141;
L_bb_141:
    if (((unsigned)EAX_194_0182 == 2)) {
        goto L_bb_147;
    } else {
        goto L_bb_142;
    }
L_bb_142:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_194_0182;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5421183 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_148;
L_bb_144:
    neverd_seh_normal = 0;
    __try {
        ld5463184 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5463184 + 1);
        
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
    ld5488185 = frame0.var_m8;
    EAX_194_0182 = ld5488185;
    goto L_bb_141;
L_bb_147:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call5505186 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_148;
L_bb_148:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x723CU);
    call5518187 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x723CU));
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
seh_cleanup925:
                goto seh_cleanup926;
seh_cleanup926:
                ld5552824 = frame0.var_m8;
                goto seh_cleanup927;
seh_cleanup927:
                frame0.var_m8 = (ld5552824 + 1);
                EBP_51_0189 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5552_normal188 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_153_normal;
L_bb_153_normal:
        frame0.var_m8 = (ld5552_normal188 + 1);
        EBP_51_0189 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_154;
L_bb_154:
        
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
    add5574190 = ((((EBP_51_0189 + -116) - 4) - 4) - 4) + 0xC;
    ld5580191 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0189 + 0x6C))));
    if (((unsigned)ld5580191 == 3)) {
        goto L_bb_158;
    } else {
        goto L_bb_156;
    }
L_bb_156:
    sub5587192 = add5574190 - 4;
    *(uint32_t *)((void*)sub5587192) = ld5580191;
    *(uint32_t *)((void*)(sub5587192 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5594193 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_159;
L_bb_158:
    *(uint32_t *)((void*)(add5574190 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call5620194 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_159;
L_bb_159:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x724CU);
    call5633195 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x724CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0189 + 0x6C)))) = 0;
    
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
                *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_51_0189 + 0x6C))) = 1;
                *(uint32_t*)((char*)&frame0 + 36) = -1073741675;
                sub_401440(-1073741675);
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
        ld5753_normal197 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5753_normal197 + 1);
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
    ld5692198 = frame0.var_m8;
    if (((unsigned)ld5692198 == 4)) {
        goto L_bb_173;
    } else {
        goto L_bb_167;
    }
L_bb_167:
    *(uint32_t *)((char*)&frame0 + 36) = ld5692198;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5705199 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_174;
L_bb_169:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld5722200 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld5722200 + 1);
            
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
        ld5753_local_unwind201 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5753_local_unwind201 + 1);
        goto L_bb_170;
L_bb_170:
        ld5747202 = *((uint32_t volatile*)(&frame0.var_m8));
        neverd_seh_normal = 1;
        goto L_bb_165;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_173:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call5777203 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_174;
L_bb_174:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x725CU);
    call5790204 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x725CU));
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
seh_cleanup932:
                goto seh_cleanup933;
seh_cleanup933:
                ld5825825 = frame0.var_m8;
                goto seh_cleanup934;
seh_cleanup934:
                frame0.var_m8 = (ld5825825 + 1);
                EBP_57_0206 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5825_normal205 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_179_normal;
L_bb_179_normal:
        frame0.var_m8 = (ld5825_normal205 + 1);
        EBP_57_0206 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_180;
L_bb_180:
        add5833207 = EBP_57_0206 + -116;
        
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
    ld5848208 = *(uint32_t *)((void*)(EBP_57_0206 + 0x6C));
    goto L_bb_183;
L_bb_183:
    if (((unsigned)ld5848208 == 3)) {
        goto L_bb_186;
    } else {
        goto L_bb_184;
    }
L_bb_184:
    sub5855209 = add5833207 - 4;
    *(uint32_t *)((void*)sub5855209) = ld5848208;
    *(uint32_t *)((void*)(sub5855209 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5862210 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_187;
L_bb_186:
    *(uint32_t *)((void*)(add5833207 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call5888211 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_187;
L_bb_187:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x726CU);
    call5901212 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x726CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_188;
L_bb_188:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C))) = 1;
        add5922213 = EBP_57_0206 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 36) = add5922213;
        *(uint32_t*)((char*)&frame0 + 32) = -1073741819;
        sub_401270(-1073741819, add5922213);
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
    ld5960215 = *(uint32_t *)((void*)(EBP_57_0206 + 0x6C));
    goto L_bb_190;
L_bb_190:
    if (((unsigned)ld5960215 == 4)) {
        goto L_bb_193;
    } else {
        goto L_bb_191;
    }
L_bb_191:
    *(uint32_t *)((char*)&frame0 + 36) = ld5960215;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5973216 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_194;
L_bb_193:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call5999217 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_194;
L_bb_194:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x727CU);
    call6012218 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x727CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_195;
L_bb_195:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C))) = 1;
        add6033219 = EBP_57_0206 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 36) = add6033219;
        sub_4014A0(add6033219);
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
    ld6068221 = *(uint32_t *)((void*)(EBP_57_0206 + 0x6C));
    if (((unsigned)ld6068221 == 5)) {
        goto L_bb_198;
    } else {
        goto L_bb_196;
    }
L_bb_196:
    *(uint32_t *)((char*)&frame0 + 36) = ld6068221;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call6081222 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_199;
L_bb_198:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call6113223 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_199;
L_bb_199:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x728CU);
    call6126224 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x728CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C)))) = 0;
    add6141225 = EBP_57_0206 + -100;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF4 = -2;
    frame0.var_mF8 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_mFC = 3;
    frame0.var_m100 = add6141225;
    call6162226 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6141225), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_200;
L_bb_200:
    if (((unsigned)call6162226 == 0)) {
        goto L_bb_796;
    } else {
        goto L_bb_201;
    }
L_bb_201:
    add6186227 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C)))) = add6186227;
    if (((unsigned)add6186227 == 2)) {
        goto L_bb_203;
    } else {
        goto L_bb_202;
    }
L_bb_202:
    *(uint32_t *)((char*)&frame0 + 36) = add6186227;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call6205228 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_204;
L_bb_203:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call6218229 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_204;
L_bb_204:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x729CU);
    call6231230 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x729CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C)))) = 0;
    add6246231 = EBP_57_0206 + -100;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF4 = -2;
    frame0.var_mF8 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_mFC = 3;
    frame0.var_m100 = add6246231;
    call6267232 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6246231), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_205;
L_bb_205:
    if (((unsigned)call6267232 == 0)) {
        goto L_bb_797;
    } else {
        goto L_bb_206;
    }
L_bb_206:
    add6291233 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C)))) = add6291233;
    if (((unsigned)add6291233 == 3)) {
        goto L_bb_208;
    } else {
        goto L_bb_207;
    }
L_bb_207:
    *(uint32_t *)((char*)&frame0 + 36) = add6291233;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call6310234 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_209;
L_bb_208:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call6323235 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_209;
L_bb_209:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72ACU);
    call6336236 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72ACU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_seh_after_wait;
L_seh_after_wait:
    neverd_seh_normal = 0;
    __try {
        add6353237 = EBP_57_0206 + -100;
        *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
        *(uint32_t*)((char*)&frame0 + 32) = 0x1D;
        frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind4;
        frame0.var_mF8 = 3;
        frame0.var_mFC = add6353237;
        __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6353237), 3, (uint32_t)(void*)_seh_longjmp_unwind4, 0x1D, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
        goto L_bb_210;
L_bb_210:
        ld6390239 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C))) = (ld6390239 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_212_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup939:
            goto seh_cleanup940;
seh_cleanup940:
            add6447799 = frame0.var_m8 + 1;
            frame0.var_m8 += 1;
            if (((unsigned)add6447799 == 2)) {
                goto seh_cleanup941;
            } else {
                goto seh_cleanup942;
            }
seh_cleanup941:
            frame0.var_m8 = 3;
            *(uint32_t *)((char*)&frame0 + 36) = 1;
            *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
            __builtin_unreachable();
seh_cleanup942:
            goto seh_cleanup_done943;
seh_cleanup_done943:;
        }
    }
L_bb_212_normal:
    add6447_normal240 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    if (((unsigned)add6447_normal240 == 2)) {
        goto L_bb_802_normal;
    } else {
        goto L_bb_210_finally_after;
    }
L_bb_802_normal:
    frame0.var_m8 = 3;
    *(uint32_t *)((char*)&frame0 + 36) = 1;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
    __builtin_unreachable();
L_bb_210_finally_after:
    ld6411241 = *(uint32_t *)((void*)(EBP_57_0206 + 0x6C));
    if (((unsigned)ld6411241 == 5)) {
        goto L_bb_214;
    } else {
        goto L_bb_211;
    }
L_bb_211:
    *(uint32_t *)((char*)&frame0 + 36) = ld6411241;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call6424242 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_215;
L_bb_214:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call6463243 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_215;
L_bb_215:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72BCU);
    call6476244 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72BCU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C)))) = 0;
    add6491245 = EBP_57_0206 + -100;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF4 = -2;
    frame0.var_mF8 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_mFC = 3;
    frame0.var_m100 = add6491245;
    call6512246 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6491245), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_216;
L_bb_216:
    if (((unsigned)call6512246 == 0)) {
        goto L_bb_803;
    } else {
        goto L_bb_219;
    }
L_bb_218:
    add6536247 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_314_0249 = add6536247;
    goto L_bb_220;
L_bb_219:
    add6548248 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C)))) = add6548248;
    EAX_314_0249 = add6548248;
    goto L_bb_220;
L_bb_220:
    if (((unsigned)EAX_314_0249 == 3)) {
        goto L_bb_222;
    } else {
        goto L_bb_221;
    }
L_bb_221:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_314_0249;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call6568250 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_223;
L_bb_222:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call6581251 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_223;
L_bb_223:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72CCU);
    call6594252 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72CCU));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF4 = -2;
    frame0.var_mF8 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_mFC = 3;
    frame0.var_m100 = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
    call6629253 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_224;
L_bb_224:
    if (((unsigned)call6629253 != 0)) {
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
                    ld6648254 = *((uint32_t volatile*)(&frame0.var_m8));
                    frame0.var_m8 = (ld6648254 + 1);
                    *(uint32_t*)((char*)&frame0 + 36) = call6629253;
                    *(uint32_t*)((char*)&frame0 + 32) = call6629253;
                    frame0.var_mF4 = call6629253;
                    frame0.var_mF8 = -1073741675;
                    ld6676255 = *((uint32_t volatile*)(&frame0.var_mF4));
                    memptr6680256 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 32));
                    ld6681257 = *((uint32_t volatile*)(memptr6680256));
                    memptr6685258 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 36));
                    ld6686259 = *((uint32_t volatile*)(memptr6685258));
                    RaiseException(-1073741675, ld6676255, ld6681257, (const uintptr_t *)(uintptr_t)(ld6686259));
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
                ld6731_normal261 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld6731_normal261 + 1);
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
                    ld12994854 = frame0.var_m8;
                    frame0.var_m8 = (ld12994854 + 1);
                    *(uint32_t *)((char*)&frame0 + 36) = 1;
                    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_808_normal:
            neverd_seh_normal = 0;
            ld12994_normal262 = *((uint32_t volatile*)(&frame0.var_m8));
            goto L_bb_809_normal;
L_bb_809_normal:
            frame0.var_m8 = (ld12994_normal262 + 1);
            *(uint32_t*)((char*)&frame0 + 36) = 1;
            *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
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
    add6758263 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_333_0265 = add6758263;
    goto L_bb_238;
L_bb_237:
    add6770264 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_333_0265 = add6770264;
    goto L_bb_238;
L_bb_238:
    if (((unsigned)EAX_333_0265 == 5)) {
        goto L_bb_240;
    } else {
        goto L_bb_239;
    }
L_bb_239:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_333_0265;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call6790266 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_241;
L_bb_240:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call6803267 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_241;
L_bb_241:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72DCU);
    call6816268 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72DCU));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF4 = -2;
    frame0.var_mF8 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_mFC = 3;
    frame0.var_m100 = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
    call6851269 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_242;
L_bb_242:
    if (((unsigned)call6851269 == 0)) {
        goto L_bb_810;
    } else {
        goto L_bb_247;
    }
L_bb_246:
    add6901270 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_352_0272 = add6901270;
    goto L_bb_248;
L_bb_247:
    add6913271 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_352_0272 = add6913271;
    goto L_bb_248;
L_bb_248:
    if (((unsigned)EAX_352_0272 == 7)) {
        goto L_bb_250;
    } else {
        goto L_bb_249;
    }
L_bb_249:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_352_0272;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call6933273 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_251;
L_bb_250:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call6946274 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_251;
L_bb_251:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72ECU);
    call6959275 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72ECU));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF4 = -2;
    frame0.var_mF8 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_mFC = 3;
    frame0.var_m100 = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
    call6994276 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_252;
L_bb_252:
    if (((unsigned)call6994276 == 0)) {
        goto L_bb_814;
    } else {
        goto L_bb_257;
    }
L_bb_256:
    add7044277 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_368_0279 = add7044277;
    goto L_bb_258;
L_bb_257:
    add7056278 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_368_0279 = add7056278;
    goto L_bb_258;
L_bb_258:
    if (((unsigned)EAX_368_0279 == 8)) {
        goto L_bb_260;
    } else {
        goto L_bb_259;
    }
L_bb_259:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_368_0279;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call7076280 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_261;
L_bb_260:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call7089281 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_261;
L_bb_261:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72FCU);
    call7102282 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72FCU));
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
            ld7122283 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld7122283 + 1);
            *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(&frame0.var_m8);
            sub_401330((uint32_t)(uintptr_t)(&frame0.var_m8));
            goto L_bb_263_seh_cont;
L_bb_263_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_267;
        } __except ((int32_t)sub_401530_seh_filter_4203547((void *)GetExceptionInformation(), &frame0)) {
            goto L_bb_265;
        }
L_bb_265:
        ld7188285 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7188285 + 2);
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
    ld7201286 = frame0.var_m8;
    EAX_386_0288 = ld7201286;
    goto L_bb_271;
L_bb_270:
    add7208287 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_386_0288 = add7208287;
    goto L_bb_271;
L_bb_271:
    if (((unsigned)EAX_386_0288 == 0x37)) {
        goto L_bb_273;
    } else {
        goto L_bb_272;
    }
L_bb_272:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_386_0288;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call7228289 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_274;
L_bb_273:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call7241290 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_274;
L_bb_274:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x730CU);
    call7254291 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x730CU));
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
        *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(&frame0.var_m8);
        *(uint32_t*)((char*)&frame0 + 32) = 0x10000;
        frame0.var_mF4 = 0x7FFF0000;
        sub_4010A0(0x7FFF0000, 0x10000, (uint32_t)(uintptr_t)(&frame0.var_m8));
        goto L_bb_275_seh_cont;
L_bb_275_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_276;
    } __except ((int32_t)sub_401530_seh_filter_4203724((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_278;
    }
L_bb_276:
    ld7306293 = frame0.var_m8;
    EAX_400_0295 = ld7306293;
    goto L_bb_279;
L_bb_278:
    add7339294 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_400_0295 = add7339294;
    goto L_bb_279;
L_bb_279:
    if (((unsigned)EAX_400_0295 == 2)) {
        goto L_bb_281;
    } else {
        goto L_bb_280;
    }
L_bb_280:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_400_0295;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call7359296 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_282;
L_bb_281:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call7372297 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_282;
L_bb_282:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x731CU);
    call7385298 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x731CU));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU);
    call7398299 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7338U);
    call7411300 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7338U));
    frame0.var_m8 = 0;
    DL_194_0_low301 = 0;
    EDX_194_0302 = 0;
    ECX_205_0303 = 0;
    EAX_408_0304 = 0;
    goto L_bb_283;
L_bb_283:
    frame0.var_mC = ECX_205_0303;
    if ((10 <= (unsigned)EDX_194_0302)) {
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
        if (DL_194_0_low301) {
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
    ld7439305 = frame0.var_m8;
    ECX_223_0312 = ECX_205_0303;
    EAX_435_0313 = ld7439305;
    goto L_bb_293;
L_bb_288:
    __try {
        add7440306 = EAX_408_0304 + 1;
        frame0.var_m8 = add7440306;
        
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
    ld7451307 = frame0.var_m8;
    goto L_bb_291;
L_bb_291:
    ld7458308 = frame0.var_mC;
    ECX_222_0309 = ld7458308;
    EAX_433_0310 = (ld7451307 + 0x28);
    goto L_bb_292;
L_seh_try_end_46_2:
    __try {
        ECX_222_0309 = ECX_205_0303;
        EAX_433_0310 = add7440306;
        goto L_bb_292;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_290;
    }
L_bb_292:
    add7461311 = EAX_433_0310 + 2;
    frame0.var_m8 = add7461311;
    ECX_223_0312 = ECX_222_0309;
    EAX_435_0313 = add7461311;
    goto L_bb_293;
L_bb_293:
    add7466314 = ECX_223_0312 + 1;
    DL_194_0_low301 = ((uint8_t)(add7466314) & 0x1);
    EDX_194_0302 = add7466314;
    ECX_205_0303 = add7466314;
    EAX_408_0304 = EAX_435_0313;
    goto L_bb_283;
L_bb_294:
    if (((unsigned)EAX_408_0304 == 0xF)) {
        goto L_bb_296;
    } else {
        goto L_bb_295;
    }
L_bb_295:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_408_0304;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call7482315 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_297;
L_bb_296:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call7495316 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_297;
L_bb_297:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7348U);
    call7508317 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7348U));
    frame0.var_m8 = 0;
    CL_201_0_low318 = 0;
    ESI_16_0319 = 0;
    ECX_211_0320 = 0;
    EAX_416_0321 = 0;
    goto L_bb_298;
L_bb_298:
    frame0.var_mC = ESI_16_0319;
    if ((10 <= (unsigned)ECX_211_0320)) {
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
        if (CL_201_0_low318) {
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
    ld7552322 = frame0.var_m8;
    EAX_424_0324 = ld7552322;
    goto L_bb_305;
L_bb_303:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (EAX_416_0321 + 1);
        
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
    add7577323 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_424_0324 = add7577323;
    goto L_bb_305;
L_bb_305:
    add7584325 = ESI_16_0319 + 1;
    CL_201_0_low318 = ((uint8_t)(add7584325) & 0x1);
    ESI_16_0319 = add7584325;
    ECX_211_0320 = add7584325;
    EAX_416_0321 = EAX_424_0324;
    goto L_bb_298;
L_bb_307:
    if (((unsigned)EAX_416_0321 == 0x28)) {
        goto L_bb_309;
    } else {
        goto L_bb_308;
    }
L_bb_308:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_416_0321;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call7619326 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_310;
L_bb_309:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call7632327 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_310;
L_bb_310:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7358U);
    call7645328 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7358U));
    frame0.var_m8 = 0;
    DL_211_0_low329 = 0;
    EDX_211_0330 = 0;
    ECX_225_0331 = 0;
    EAX_438_0332 = 0;
    goto L_bb_311;
L_bb_311:
    frame0.var_mC = ECX_225_0331;
    if ((10 <= (unsigned)EDX_211_0330)) {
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
            if (DL_211_0_low329) {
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
    ld7675333 = frame0.var_m8;
    ECX_246_0346 = ECX_225_0331;
    EAX_473_0347 = ld7675333;
    goto L_bb_326;
L_bb_317:
    __try {
        __try {
            add7676334 = EAX_438_0332 + 1;
            frame0.var_m8 = add7676334;
            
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
        ld7687335 = *((uint32_t volatile*)(&frame0.var_m8));
        add7688336 = ld7687335 + 10;
        frame0.var_m8 = add7688336;
        goto L_bb_320;
L_bb_320:
        ld7699337 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_243_0338 = ld7699337;
        EAX_466_0339 = add7688336;
        goto L_bb_321;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_seh_try_end_49_2:
    __try {
        __try {
            ECX_243_0338 = ECX_225_0331;
            EAX_466_0339 = add7676334;
            goto L_bb_321;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_319;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_321:
    __try {
        add7703340 = EAX_466_0339 + 2;
        frame0.var_m8 = add7703340;
        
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
    ld7713341 = frame0.var_m8;
    goto L_bb_324;
L_bb_324:
    ld7720342 = frame0.var_mC;
    ECX_245_0343 = ld7720342;
    EAX_471_0344 = (ld7713341 + 0x14);
    goto L_bb_325;
L_seh_try_end_48_3:
    __try {
        ECX_245_0343 = ECX_243_0338;
        EAX_471_0344 = add7703340;
        goto L_bb_325;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_325:
    add7723345 = EAX_471_0344 + 3;
    frame0.var_m8 = add7723345;
    ECX_246_0346 = ECX_245_0343;
    EAX_473_0347 = add7723345;
    goto L_bb_326;
L_bb_326:
    add7728348 = ECX_246_0346 + 1;
    DL_211_0_low329 = ((uint8_t)(add7728348) & 0x1);
    EDX_211_0330 = add7728348;
    ECX_225_0331 = add7728348;
    EAX_438_0332 = EAX_473_0347;
    goto L_bb_311;
L_bb_327:
    if (((unsigned)EAX_438_0332 == 0x1E)) {
        goto L_bb_329;
    } else {
        goto L_bb_328;
    }
L_bb_328:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_438_0332;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call7744349 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_330;
L_bb_329:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call7757350 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_330;
L_bb_330:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7368U);
    call7770351 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7368U));
    frame0.var_m8 = 0;
    CL_221_0_low352 = 0;
    ESI_23_0353 = 0;
    ECX_231_0354 = 0;
    EAX_446_0355 = 0;
    goto L_bb_331;
L_bb_331:
    frame0.var_mC = ESI_23_0353;
    if ((10 <= (unsigned)ECX_231_0354)) {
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
            if (CL_221_0_low352) {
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
        ld7874_local_unwind356 = *((uint32_t volatile*)(&frame0.var_m8));
        ld7880_local_unwind357 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld7874_local_unwind356 + 2);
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
    ld7814358 = frame0.var_m8;
    EAX_457_0363 = ld7814358;
    goto L_bb_340;
L_bb_337:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (EAX_446_0355 + 1);
            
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
        ld7874_normal359 = *((uint32_t volatile*)(&frame0.var_m8));
        ld7880_normal360 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld7874_normal359 + 2);
        goto L_bb_338_finally_after;
L_bb_338_finally_after:
        ld7838361 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7838361 + 3);
        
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
    add7860362 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    EAX_457_0363 = add7860362;
    goto L_bb_340;
L_bb_340:
    add7867364 = ESI_23_0353 + 1;
    CL_221_0_low352 = ((uint8_t)(add7867364) & 0x1);
    ESI_23_0353 = add7867364;
    ECX_231_0354 = add7867364;
    EAX_446_0355 = EAX_457_0363;
    goto L_bb_331;
L_bb_343:
    if (((unsigned)EAX_446_0355 == 0x69)) {
        goto L_bb_345;
    } else {
        goto L_bb_344;
    }
L_bb_344:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_446_0355;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call7921365 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_346;
L_bb_345:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call7934366 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_346;
L_bb_346:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7378U);
    call7947367 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7378U));
    DL_230_0_low368 = 0;
    EDX_230_0369 = 0;
    ECX_248_0370 = 0;
    EAX_478_0371 = 0;
    goto L_bb_347;
L_bb_347:
    frame0.var_mC = ECX_248_0370;
    frame0.var_m8 = EAX_478_0371;
    if ((10 <= (unsigned)EDX_230_0369)) {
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
        if (DL_230_0_low368) {
            goto L_bb_351;
        } else {
            goto L_bb_350;
        }
L_bb_350:
        frame0.var_m8 = (EAX_478_0371 + 1);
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
seh_cleanup951:
            goto seh_cleanup952;
seh_cleanup952:
            ld8001800 = frame0.var_m8;
            ld8007801 = frame0.var_mC;
            goto seh_cleanup953;
seh_cleanup953:
            EAX_488_0374 = (ld8001800 + 2);
            t57_204_0375 = ld8007801;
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
    ld8001_normal372 = frame0.var_m8;
    ld8007_normal373 = frame0.var_mC;
    goto L_bb_354_normal;
L_bb_354_normal:
    EAX_488_0374 = (ld8001_normal372 + 2);
    t57_204_0375 = ld8007_normal373;
    goto L_bb_355;
L_bb_355:
    add8011376 = t57_204_0375 + 1;
    DL_230_0_low368 = ((uint8_t)(add8011376) & 0x1);
    EDX_230_0369 = add8011376;
    ECX_248_0370 = add8011376;
    EAX_478_0371 = EAX_488_0374;
    goto L_bb_347;
L_bb_356:
    if (((unsigned)EAX_478_0371 == 0x19)) {
        goto L_bb_358;
    } else {
        goto L_bb_357;
    }
L_bb_357:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_478_0371;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call8027377 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_359;
L_bb_358:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call8040378 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_359;
L_bb_359:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7388U);
    call8053379 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7388U));
    frame0.var_m8 = 0;
    CL_247_0_low380 = 0;
    ESI_32_0381 = 0;
    ECX_257_0382 = 0;
    EAX_489_0383 = 0;
    goto L_bb_360;
L_bb_360:
    frame0.var_mC = ESI_32_0381;
    if ((10 <= (unsigned)ECX_257_0382)) {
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
            if (CL_247_0_low380) {
                goto L_bb_365;
            } else {
                goto L_bb_364;
            }
L_bb_364:
            frame0.var_m8 = (EAX_489_0383 + 1);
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
seh_cleanup955:
                goto seh_cleanup956;
seh_cleanup956:
                ld8102826 = frame0.var_m8;
                ld8108827 = frame0.var_mC;
                goto seh_cleanup957;
seh_cleanup957:
                frame0.var_m8 = (ld8102826 + 2);
                t57_207_0386 = ld8108827;
                EBP_100_0387 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld8102_normal384 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8108_normal385 = *((uint32_t volatile*)(&frame0.var_mC));
        goto L_bb_368_normal;
L_bb_368_normal:
        frame0.var_m8 = (ld8102_normal384 + 2);
        t57_207_0386 = ld8108_normal385;
        EBP_100_0387 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8135388 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0387 + 0x6C))));
    goto L_bb_372;
L_bb_372:
    add8150389 = t57_207_0386 + 1;
    CL_247_0_low380 = ((uint8_t)(add8150389) & 0x1);
    ESI_32_0381 = add8150389;
    ECX_257_0382 = add8150389;
    EAX_489_0383 = ld8135388;
    goto L_bb_360;
L_bb_373:
    if (((unsigned)EAX_489_0383 == 0x4B)) {
        goto L_bb_375;
    } else {
        goto L_bb_374;
    }
L_bb_374:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_489_0383;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call8165390 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_376;
L_bb_375:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call8178391 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_376;
L_bb_376:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7398U);
    call8191392 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7398U));
    DL_245_0_low393 = 0;
    EDX_245_0394 = 0;
    ECX_266_0395 = 0;
    EAX_505_0396 = 0;
    goto L_bb_377;
L_bb_377:
    frame0.var_mC = ECX_266_0395;
    frame0.var_m8 = EAX_505_0396;
    if ((10 <= (unsigned)EDX_245_0394)) {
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
            if (DL_245_0_low393) {
                goto L_bb_382;
            } else {
                goto L_bb_381;
            }
L_bb_381:
            frame0.var_m8 = (EAX_505_0396 + 1);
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
        ld8266_normal397 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8272_normal398 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8266_normal397 + 2);
        goto L_bb_383_finally_after;
L_bb_383_finally_after:
        ld8244399 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8244399 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_386_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup961:
            goto seh_cleanup962;
seh_cleanup962:
            ld8285802 = frame0.var_m8;
            ld8291803 = frame0.var_mC;
            goto seh_cleanup963;
seh_cleanup963:
            EAX_520_0402 = (ld8285802 + 5);
            t57_215_0403 = ld8291803;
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
    ld8285_normal400 = frame0.var_m8;
    ld8291_normal401 = frame0.var_mC;
    goto L_bb_387_normal;
L_bb_387_normal:
    EAX_520_0402 = (ld8285_normal400 + 5);
    t57_215_0403 = ld8291_normal401;
    goto L_bb_388;
L_bb_388:
    add8294404 = t57_215_0403 + 1;
    DL_245_0_low393 = ((uint8_t)(add8294404) & 0x1);
    EDX_245_0394 = add8294404;
    ECX_266_0395 = add8294404;
    EAX_505_0396 = EAX_520_0402;
    goto L_bb_377;
L_bb_389:
    if (((unsigned)EAX_505_0396 == 0x73)) {
        goto L_bb_391;
    } else {
        goto L_bb_390;
    }
L_bb_390:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_505_0396;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call8309405 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_392;
L_bb_391:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call8322406 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_392;
L_bb_392:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A8U);
    call8335407 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A8U));
    DL_254_0_low408 = 0;
    EDX_254_0409 = 0;
    ESI_37_0410 = 0;
    ECX_277_0411 = 0;
    EAX_521_0412 = 0;
    goto L_bb_393;
L_bb_393:
    frame0.var_mC = ECX_277_0411;
    frame0.var_m8 = EAX_521_0412;
    if ((10 <= (unsigned)EDX_254_0409)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(DL_254_0_low408) & 0x1))) == (uint8_t)(0))) {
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
    ld8368413 = frame0.var_m8;
    EAX_524_0414 = ld8368413;
    goto L_bb_398;
L_bb_393_phi_bb_398:
    EAX_524_0414 = EAX_521_0412;
    goto L_bb_398;
L_bb_398:
    if (((unsigned)EAX_524_0414 == 3)) {
        goto L_bb_405;
    } else {
        goto L_bb_399;
    }
L_bb_399:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_524_0414;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call8381415 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_406;
L_bb_400:
    __try {
        add8391416 = ESI_37_0410 + 1;
        frame0.var_m8 = add8391416;
        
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
    ld8404417 = frame0.var_m8;
    goto L_bb_403;
L_bb_403:
    ld8411418 = frame0.var_mC;
    ECX_295_0419 = ld8411418;
    EAX_547_0420 = (ld8404417 + 0x28);
    goto L_bb_404;
L_seh_try_end_57_2:
    __try {
        ECX_295_0419 = ECX_277_0411;
        EAX_547_0420 = add8391416;
        goto L_bb_404;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_402;
    }
L_bb_404:
    add8412421 = EAX_547_0420 + 2;
    add8413422 = ECX_295_0419 + 1;
    DL_254_0_low408 = ((uint8_t)(add8413422) & 0x1);
    EDX_254_0409 = add8413422;
    ESI_37_0410 = add8412421;
    ECX_277_0411 = add8413422;
    EAX_521_0412 = add8412421;
    goto L_bb_393;
L_bb_405:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call8418423 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_406;
L_bb_406:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B8U);
    call8431424 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B8U));
    DL_260_0_low425 = 0;
    EDX_260_0426 = 0;
    ESI_39_0427 = 0;
    ECX_283_0428 = 0;
    EAX_530_0429 = 0;
    goto L_bb_407;
L_bb_407:
    frame0.var_mC = ECX_283_0428;
    frame0.var_m8 = EAX_530_0429;
    if ((10 <= (unsigned)EDX_260_0426)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(DL_260_0_low425) & 0x1))) == (uint8_t)(0))) {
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
    ld8480430 = frame0.var_m8;
    EAX_538_0431 = ld8480430;
    goto L_bb_412;
L_bb_407_phi_bb_412:
    EAX_538_0431 = EAX_530_0429;
    goto L_bb_412;
L_bb_412:
    if (((unsigned)EAX_538_0431 == 8)) {
        goto L_bb_417;
    } else {
        goto L_bb_413;
    }
L_bb_413:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_538_0431;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call8494432 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_418;
L_bb_414:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (ESI_39_0427 + 1);
        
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
    add8538433 = frame0.var_m8 + 3;
    add8539434 = frame0.var_mC + 1;
    DL_260_0_low425 = ((uint8_t)(add8539434) & 0x1);
    EDX_260_0426 = add8539434;
    ESI_39_0427 = add8538433;
    ECX_283_0428 = add8539434;
    EAX_530_0429 = add8538433;
    goto L_bb_407;
L_bb_417:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call8563435 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_418;
L_bb_418:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C8U);
    call8576436 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C8U));
    DL_272_0_low437 = 0;
    EDX_272_0438 = 0;
    ECX_298_0439 = 0;
    EAX_551_0440 = 0;
    goto L_bb_419;
L_bb_419:
    frame0.var_mC = ECX_298_0439;
    frame0.var_m8 = EAX_551_0440;
    if ((10 <= (unsigned)EDX_272_0438)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_272_0_low437) & 0x1))) == (uint8_t)(0))) {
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
    ld8609441 = frame0.var_m8;
    EAX_554_0442 = ld8609441;
    goto L_bb_425;
L_bb_419_phi_bb_425:
    EAX_554_0442 = EAX_551_0440;
    goto L_bb_425;
L_bb_425:
    if (((unsigned)EAX_554_0442 == 6)) {
        goto L_bb_436;
    } else {
        goto L_bb_426;
    }
L_bb_426:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_554_0442;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call8622443 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_437;
L_bb_427:
    __try {
        __try {
            add8633444 = EAX_551_0440 + 1;
            frame0.var_m8 = add8633444;
            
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
        ld8644445 = *((uint32_t volatile*)(&frame0.var_m8));
        add8645446 = ld8644445 + 10;
        frame0.var_m8 = add8645446;
        goto L_bb_430;
L_bb_430:
        ld8656447 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_317_0448 = ld8656447;
        EAX_581_0449 = add8645446;
        goto L_bb_431;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_seh_try_end_60_2:
    __try {
        __try {
            ECX_317_0448 = ECX_298_0439;
            EAX_581_0449 = add8633444;
            goto L_bb_431;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_429;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_431:
    __try {
        add8659450 = EAX_581_0449 + 2;
        frame0.var_m8 = add8659450;
        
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
    ld8669451 = frame0.var_m8;
    goto L_bb_434;
L_bb_434:
    ld8676452 = frame0.var_mC;
    ECX_319_0453 = ld8676452;
    EAX_586_0454 = (ld8669451 + 0x14);
    goto L_bb_435;
L_seh_try_end_59_3:
    __try {
        ECX_319_0453 = ECX_317_0448;
        EAX_586_0454 = add8659450;
        goto L_bb_435;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_435:
    add8678455 = ECX_319_0453 + 1;
    DL_272_0_low437 = ((uint8_t)(add8678455) & 0x1);
    EDX_272_0438 = add8678455;
    ECX_298_0439 = add8678455;
    EAX_551_0440 = (EAX_586_0454 + 3);
    goto L_bb_419;
L_bb_436:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call8683456 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_437;
L_bb_437:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D8U);
    call8696457 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D8U));
    DL_278_0_low458 = 0;
    EDX_278_0459 = 0;
    ESI_45_0460 = 0;
    ECX_304_0461 = 0;
    EAX_560_0462 = 0;
    goto L_bb_438;
L_bb_438:
    frame0.var_mC = ECX_304_0461;
    frame0.var_m8 = EAX_560_0462;
    if ((10 <= (unsigned)EDX_278_0459)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_278_0_low458) & 0x1))) == (uint8_t)(0))) {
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
        ld8832_local_unwind463 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8838_local_unwind464 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8832_local_unwind463 + 2);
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
    ld8745465 = frame0.var_m8;
    EAX_571_0466 = ld8745465;
    goto L_bb_444;
L_bb_438_phi_bb_444:
    EAX_571_0466 = EAX_560_0462;
    goto L_bb_444;
L_bb_444:
    if (((unsigned)EAX_571_0466 == 0x15)) {
        goto L_bb_451;
    } else {
        goto L_bb_445;
    }
L_bb_445:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_571_0466;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call8759467 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_452;
L_bb_446:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (ESI_45_0460 + 1);
            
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
        ld8832_normal468 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8838_normal469 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8832_normal468 + 2);
        goto L_bb_447_finally_after;
L_bb_447_finally_after:
        ld8797470 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8797470 + 3);
        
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
    add8824471 = frame0.var_m8 + 5;
    add8825472 = frame0.var_mC + 1;
    DL_278_0_low458 = ((uint8_t)(add8825472) & 0x1);
    EDX_278_0459 = add8825472;
    ESI_45_0460 = add8824471;
    ECX_304_0461 = add8825472;
    EAX_560_0462 = add8824471;
    goto L_bb_438;
L_bb_451:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call8868473 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_452;
L_bb_452:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E8U);
    call8881474 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E8U));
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
seh_cleanup968:
            goto seh_cleanup969;
seh_cleanup969:
            ld8916804 = frame0.var_m8;
            goto seh_cleanup970;
seh_cleanup970:
            add8917805 = ld8916804 + 2;
            frame0.var_m8 = add8917805;
            EAX_593_0477 = add8917805;
            EBP_116_0478 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8916_normal475 = frame0.var_m8;
    goto L_bb_456_normal;
L_bb_456_normal:
    add8917_normal476 = ld8916_normal475 + 2;
    frame0.var_m8 = add8917_normal476;
    EAX_593_0477 = add8917_normal476;
    EBP_116_0478 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_457;
L_bb_457:
    add8924479 = EBP_116_0478 + -116;
    if (((unsigned)EAX_593_0477 == 2)) {
        goto L_bb_459;
    } else {
        goto L_bb_458;
    }
L_bb_458:
    sub8931480 = add8924479 - 4;
    *(uint32_t *)((void*)sub8931480) = EAX_593_0477;
    *(uint32_t *)((void*)(sub8931480 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call8938481 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_460;
L_bb_459:
    *(uint32_t *)((void*)(add8924479 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call8951482 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_460;
L_bb_460:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F8U);
    call8964483 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F8U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_116_0478 + 0x6C)))) = 0;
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
seh_cleanup972:
                goto seh_cleanup973;
seh_cleanup973:
                ld8999828 = frame0.var_m8;
                goto seh_cleanup974;
seh_cleanup974:
                frame0.var_m8 = (ld8999828 + 2);
                EBP_117_0485 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld8999_normal484 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_468_normal;
L_bb_468_normal:
        frame0.var_m8 = (ld8999_normal484 + 2);
        EBP_117_0485 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9026486 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_117_0485 + 0x6C))));
    goto L_bb_471;
L_bb_471:
    if (((unsigned)ld9026486 == 7)) {
        goto L_bb_474;
    } else {
        goto L_bb_472;
    }
L_bb_472:
    *(uint32_t *)((char*)&frame0 + 36) = ld9026486;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9041487 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_475;
L_bb_474:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9067488 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_475;
L_bb_475:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7408U);
    call9080489 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7408U));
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
        ld9135_normal490 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9135_normal490 + 2);
        goto L_bb_478_finally_after;
L_bb_478_finally_after:
        ld9113491 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9113491 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_481_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup978:
            goto seh_cleanup979;
seh_cleanup979:
            ld9148806 = frame0.var_m8;
            goto seh_cleanup980;
seh_cleanup980:
            add9149807 = ld9148806 + 5;
            frame0.var_m8 = add9149807;
            EAX_622_0494 = add9149807;
            EBP_121_0495 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9148_normal492 = frame0.var_m8;
    goto L_bb_482_normal;
L_bb_482_normal:
    add9149_normal493 = ld9148_normal492 + 5;
    frame0.var_m8 = add9149_normal493;
    EAX_622_0494 = add9149_normal493;
    EBP_121_0495 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_483;
L_bb_483:
    add9156496 = EBP_121_0495 + -116;
    if (((unsigned)EAX_622_0494 == 0xB)) {
        goto L_bb_485;
    } else {
        goto L_bb_484;
    }
L_bb_484:
    sub9163497 = add9156496 - 4;
    *(uint32_t *)((void*)sub9163497) = EAX_622_0494;
    *(uint32_t *)((void*)(sub9163497 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9170498 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_486;
L_bb_485:
    *(uint32_t *)((void*)(add9156496 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9183499 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_486;
L_bb_486:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7418U);
    call9196500 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7418U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0495 + 0x6C)))) = 0;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0495 + 0x68)))) = 1;
    ld9221501 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0495 + 100))));
    if (((unsigned)ld9221501 == 0)) {
        goto L_bb_496;
    } else {
        goto L_bb_487;
    }
L_bb_487:
    if (((unsigned)ld9221501 != 1)) {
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
    ld9238502 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0495 + 0x6C))));
    EAX_633_0505 = ld9238502;
    goto L_bb_494;
L_bb_492:
    ld9244503 = frame0.var_m8;
    goto L_bb_493;
L_bb_493:
    add9245504 = ld9244503 + 0x2A;
    frame0.var_m8 = add9245504;
    EAX_633_0505 = add9245504;
    goto L_bb_494;
L_bb_487_phi_bb_494:
    EAX_633_0505 = 0;
    goto L_bb_494;
L_bb_494:
    if (((unsigned)EAX_633_0505 != 0)) {
        goto L_bb_494_phi_bb_497;
    } else {
        goto L_bb_495;
    }
L_bb_495:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9256506 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_498;
L_bb_496:
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0495 + 0x6C)))) = 100;
    EAX_635_0507 = 100;
    goto L_bb_497;
L_bb_494_phi_bb_497:
    EAX_635_0507 = EAX_633_0505;
    goto L_bb_497;
L_bb_497:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_635_0507;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9277508 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_498;
L_bb_498:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7428U);
    call9291509 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7428U));
    frame0.var_m8 = 0;
    ld9311510 = frame0.var_m10;
    if (((unsigned)ld9311510 == 0)) {
        goto L_bb_506;
    } else {
        goto L_bb_499;
    }
L_bb_499:
    if (((unsigned)ld9311510 != 1)) {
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
    ld9341511 = frame0.var_m8;
    EAX_643_0512 = ld9341511;
    goto L_bb_504;
L_bb_499_phi_bb_504:
    EAX_643_0512 = 0;
    goto L_bb_504;
L_bb_504:
    if (((unsigned)EAX_643_0512 != 2)) {
        goto L_bb_504_phi_bb_507;
    } else {
        goto L_bb_505;
    }
L_bb_505:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9360513 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_508;
L_bb_506:
    frame0.var_m8 = 100;
    EAX_646_0514 = 100;
    goto L_bb_507;
L_bb_504_phi_bb_507:
    EAX_646_0514 = EAX_643_0512;
    goto L_bb_507;
L_bb_507:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_646_0514;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9381515 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_508;
L_bb_508:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7438U);
    call9394516 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7438U));
    frame0.var_m8 = 0;
    ld9415517 = frame0.var_m10;
    if (((unsigned)ld9415517 == 0)) {
        goto L_bb_523;
    } else {
        goto L_bb_509;
    }
L_bb_509:
    if (((unsigned)ld9415517 != 1)) {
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
    ld9431518 = frame0.var_m8;
    EAX_664_0525 = ld9431518;
    goto L_bb_521;
L_bb_515:
    __try {
        ld9439519 = *((uint32_t volatile*)(&frame0.var_m8));
        add9440520 = ld9439519 + 10;
        frame0.var_m8 = add9440520;
        goto L_bb_516;
L_bb_516:
        add9447521 = add9440520 + 2;
        frame0.var_m8 = add9447521;
        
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
    ld9458522 = frame0.var_m8;
    EAX_662_0523 = (ld9458522 + 0x14);
    goto L_bb_520;
L_seh_try_end_70_3:
    __try {
        EAX_662_0523 = add9447521;
        goto L_bb_520;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_518;
    }
L_bb_520:
    add9461524 = EAX_662_0523 + 3;
    frame0.var_m8 = add9461524;
    EAX_664_0525 = add9461524;
    goto L_bb_521;
L_bb_509_phi_bb_521:
    EAX_664_0525 = 0;
    goto L_bb_521;
L_bb_521:
    if (((unsigned)EAX_664_0525 != 0)) {
        goto L_bb_521_phi_bb_524;
    } else {
        goto L_bb_522;
    }
L_bb_522:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9471526 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_525;
L_bb_523:
    frame0.var_m8 = 100;
    EAX_666_0527 = 100;
    goto L_bb_524;
L_bb_521_phi_bb_524:
    EAX_666_0527 = EAX_664_0525;
    goto L_bb_524;
L_bb_524:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_666_0527;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9492528 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_525;
L_bb_525:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7448U);
    call9506529 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7448U));
    frame0.var_m8 = 0;
    ld9526530 = frame0.var_m10;
    if (((unsigned)ld9526530 == 0)) {
        goto L_bb_535;
    } else {
        goto L_bb_526;
    }
L_bb_526:
    if (((unsigned)ld9526530 != 1)) {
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
        ld9561_local_unwind531 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9561_local_unwind531 + 2);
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
    ld9555532 = frame0.var_m8;
    EAX_674_0533 = ld9555532;
    goto L_bb_532;
L_bb_526_phi_bb_532:
    EAX_674_0533 = 0;
    goto L_bb_532;
L_bb_532:
    if (((unsigned)EAX_674_0533 != 6)) {
        goto L_bb_532_phi_bb_536;
    } else {
        goto L_bb_533;
    }
L_bb_533:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9574534 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_537;
L_bb_535:
    frame0.var_m8 = 100;
    EAX_677_0535 = 100;
    goto L_bb_536;
L_bb_532_phi_bb_536:
    EAX_677_0535 = EAX_674_0533;
    goto L_bb_536;
L_bb_536:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_677_0535;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9608536 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_537;
L_bb_537:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7458U);
    call9621537 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7458U));
    frame0.var_m8 = 0;
    ld9642538 = frame0.var_m10;
    if (((unsigned)ld9642538 == 0)) {
        goto L_bb_547;
    } else {
        goto L_bb_538;
    }
L_bb_538:
    if (((unsigned)ld9642538 != 1)) {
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
seh_cleanup985:
            goto seh_cleanup986;
seh_cleanup986:
            ld9675808 = frame0.var_m8;
            goto seh_cleanup987;
seh_cleanup987:
            add9676809 = ld9675808 + 2;
            frame0.var_m8 = add9676809;
            EAX_690_0541 = add9676809;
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
    ld9675_normal539 = frame0.var_m8;
    goto L_bb_543_normal;
L_bb_543_normal:
    add9676_normal540 = ld9675_normal539 + 2;
    frame0.var_m8 = add9676_normal540;
    EAX_690_0541 = add9676_normal540;
    goto L_bb_544;
L_bb_544:
    EAX_691_0542 = EAX_690_0541;
    goto L_bb_545;
L_bb_538_phi_bb_545:
    EAX_691_0542 = 0;
    goto L_bb_545;
L_bb_545:
    if (((unsigned)EAX_691_0542 != 3)) {
        goto L_bb_545_phi_bb_548;
    } else {
        goto L_bb_546;
    }
L_bb_546:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9687543 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_549;
L_bb_547:
    frame0.var_m8 = 100;
    EAX_693_0544 = 100;
    goto L_bb_548;
L_bb_545_phi_bb_548:
    EAX_693_0544 = EAX_691_0542;
    goto L_bb_548;
L_bb_548:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_693_0544;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9708545 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_549;
L_bb_549:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7468U);
    call9722546 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7468U));
    frame0.var_m8 = 0;
    ld9742547 = frame0.var_m10;
    if (((unsigned)ld9742547 == 0)) {
        goto L_bb_562;
    } else {
        goto L_bb_550;
    }
L_bb_550:
    if (((unsigned)ld9742547 != 1)) {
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
seh_cleanup989:
                goto seh_cleanup990;
seh_cleanup990:
                ld9775829 = frame0.var_m8;
                goto seh_cleanup991;
seh_cleanup991:
                frame0.var_m8 = (ld9775829 + 2);
                EBP_139_0549 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld9775_normal548 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_556_normal;
L_bb_556_normal:
        frame0.var_m8 = (ld9775_normal548 + 2);
        EBP_139_0549 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9802550 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_139_0549 + 0x6C))));
    EAX_708_0551 = ld9802550;
    goto L_bb_560;
L_bb_550_phi_bb_560:
    EAX_708_0551 = 0;
    goto L_bb_560;
L_bb_560:
    if (((unsigned)EAX_708_0551 != 8)) {
        goto L_bb_560_phi_bb_563;
    } else {
        goto L_bb_561;
    }
L_bb_561:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9821552 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_564;
L_bb_562:
    frame0.var_m8 = 100;
    EAX_710_0553 = 100;
    goto L_bb_563;
L_bb_560_phi_bb_563:
    EAX_710_0553 = EAX_708_0551;
    goto L_bb_563;
L_bb_563:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_710_0553;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9842554 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_564;
L_bb_564:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7478U);
    call9856555 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7478U));
    frame0.var_m8 = 0;
    ld9876556 = frame0.var_m10;
    if (((unsigned)ld9876556 == 0)) {
        goto L_bb_577;
    } else {
        goto L_bb_565;
    }
L_bb_565:
    if (((unsigned)ld9876556 != 1)) {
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
        ld9929_normal557 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9929_normal557 + 2);
        goto L_bb_569_finally_after;
L_bb_569_finally_after:
        ld9907558 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9907558 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_572_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup995:
            goto seh_cleanup996;
seh_cleanup996:
            ld9942810 = frame0.var_m8;
            goto seh_cleanup997;
seh_cleanup997:
            add9943811 = ld9942810 + 5;
            frame0.var_m8 = add9943811;
            EAX_724_0561 = add9943811;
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
    ld9942_normal559 = frame0.var_m8;
    goto L_bb_573_normal;
L_bb_573_normal:
    add9943_normal560 = ld9942_normal559 + 5;
    frame0.var_m8 = add9943_normal560;
    EAX_724_0561 = add9943_normal560;
    goto L_bb_574;
L_bb_574:
    EAX_725_0562 = EAX_724_0561;
    goto L_bb_575;
L_bb_565_phi_bb_575:
    EAX_725_0562 = 0;
    goto L_bb_575;
L_bb_575:
    if (((unsigned)EAX_725_0562 != 0xC)) {
        goto L_bb_575_phi_bb_578;
    } else {
        goto L_bb_576;
    }
L_bb_576:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9954563 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_579;
L_bb_577:
    frame0.var_m8 = 100;
    EAX_727_0564 = 100;
    goto L_bb_578;
L_bb_575_phi_bb_578:
    EAX_727_0564 = EAX_725_0562;
    goto L_bb_578;
L_bb_578:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_727_0564;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9975565 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_579;
L_bb_579:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7488U);
    call9989566 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7488U));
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
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        call1001013750567 = sub_401000(0);
        goto L_bb_580_seh_cont;
L_bb_580_seh_cont:
        frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1001013750567 != 0)) & 0x1))))) & 0x61) + 3);
        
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
seh_cleanup999:
            goto seh_cleanup1000;
seh_cleanup1000:
            ld10075812 = frame0.var_m8;
            if (((unsigned)frame0.var_m2C != 0)) {
                goto seh_cleanup1001;
            } else {
                goto seh_cleanup1003;
            }
seh_cleanup1001:
            goto seh_cleanup1002;
seh_cleanup1002:
            goto seh_cleanup_done1004;
seh_cleanup1003:
            frame0.var_m8 = (ld10075812 + 5);
            goto seh_cleanup1002;
seh_cleanup_done1004:;
        }
    }
L_bb_584_normal:
    ld10075_normal568 = frame0.var_m8;
    if (((unsigned)frame0.var_m2C != 0)) {
        goto L_bb_581_finally_after;
    } else {
        goto L_bb_585_normal;
    }
L_bb_585_normal:
    frame0.var_m8 = (ld10075_normal568 + 5);
    goto L_bb_581_finally_after;
L_bb_581_finally_after:
    ld10047569 = frame0.var_m8;
    goto L_bb_582;
L_bb_582:
    if (((unsigned)ld10047569 == 8)) {
        goto L_bb_587;
    } else {
        goto L_bb_583;
    }
L_bb_583:
    *(uint32_t *)((char*)&frame0 + 36) = ld10047569;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call10060570 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_588;
L_bb_587:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call10094571 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_588;
L_bb_588:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7498U);
    call10107572 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7498U));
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
        EDI_1_0573 = 0;
        ESI_50_0574 = 0;
        neverd_seh_normal = 1;
        goto L_bb_590;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1006:
            goto seh_cleanup1007;
seh_cleanup1007:
            ld10219813 = frame0.var_m8;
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
            frame0.var_m8 = (ld10219813 + 5);
            goto seh_cleanup1009;
seh_cleanup_done1011:;
        }
    }
L_bb_590:
    neverd_seh_normal = 0;
    __try {
        if ((10 <= (unsigned)ESI_50_0574)) {
            goto L_bb_593;
        } else {
            goto L_bb_591;
        }
L_bb_591:
        *(uint32_t*)((char*)&frame0 + 36) = ESI_50_0574;
        call1014113751575 = sub_401000(ESI_50_0574);
        goto L_bb_591_seh_cont;
L_bb_591_seh_cont:
        if (((unsigned)call1014113751575 != (unsigned)ESI_50_0574)) {
            neverd_seh_normal = 1;
            goto L_bb_597;
        } else {
            goto L_bb_592;
        }
L_bb_592:
        frame0.var_m8 = (EDI_1_0573 + 3);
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
seh_cleanup1013:
            goto seh_cleanup1014;
seh_cleanup1014:
            ld10219813 = frame0.var_m8;
            if (((unsigned)frame0.var_m30 != 0)) {
                goto seh_cleanup1015;
            } else {
                goto seh_cleanup1017;
            }
seh_cleanup1015:
            goto seh_cleanup1016;
seh_cleanup1016:
            goto seh_cleanup_done1018;
seh_cleanup1017:
            frame0.var_m8 = (ld10219813 + 5);
            goto seh_cleanup1016;
seh_cleanup_done1018:;
        }
    }
L_bb_598_normal:
    ld10219_normal576 = frame0.var_m8;
    if (((unsigned)frame0.var_m30 != 0)) {
        goto L_bb_594_finally_after;
    } else {
        goto L_bb_599_normal;
    }
L_bb_599_normal:
    frame0.var_m8 = (ld10219_normal576 + 5);
    goto L_bb_594_finally_after;
L_bb_594_finally_after:
    ld10177577 = frame0.var_m8;
    goto L_bb_595;
L_bb_595:
    if (((unsigned)ld10177577 == 8)) {
        goto L_bb_601;
    } else {
        goto L_bb_596;
    }
L_bb_596:
    *(uint32_t *)((char*)&frame0 + 36) = ld10177577;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call10190578 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_602;
L_bb_597:
    neverd_seh_normal = 0;
    __try {
        add10201579 = EDI_1_0573 + 100;
        frame0.var_m8 = add10201579;
        add10208580 = ESI_50_0574 + 1;
        frame0.var_mC = add10208580;
        EDI_1_0573 = add10201579;
        ESI_50_0574 = add10208580;
        neverd_seh_normal = 1;
        goto L_bb_590;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1019:
            goto seh_cleanup1020;
seh_cleanup1020:
            ld10219813 = frame0.var_m8;
            if (((unsigned)frame0.var_m30 != 0)) {
                goto seh_cleanup1021;
            } else {
                goto seh_cleanup1023;
            }
seh_cleanup1021:
            goto seh_cleanup1022;
seh_cleanup1022:
            goto seh_cleanup_done1024;
seh_cleanup1023:
            frame0.var_m8 = (ld10219813 + 5);
            goto seh_cleanup1022;
seh_cleanup_done1024:;
        }
    }
L_bb_601:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call10238581 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_602;
L_bb_602:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A8U);
    call10251582 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A8U));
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
        ld10276583 = *((uint32_t volatile*)(&frame0.var_m10));
        frame0.var_m8 = 100;
        if (((unsigned)ld10276583 != 1)) {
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
seh_cleanup1025:
            goto seh_cleanup1026;
seh_cleanup1026:
            ld10335814 = frame0.var_m8;
            if (((unsigned)frame0.var_m34 != 0)) {
                goto seh_cleanup1027;
            } else {
                goto seh_cleanup1029;
            }
seh_cleanup1027:
            goto seh_cleanup1028;
seh_cleanup1028:
            goto seh_cleanup_done1030;
seh_cleanup1029:
            frame0.var_m8 = (ld10335814 + 5);
            goto seh_cleanup1028;
seh_cleanup_done1030:;
        }
    }
L_bb_609_normal:
    ld10335_normal584 = frame0.var_m8;
    if (((unsigned)frame0.var_m34 != 0)) {
        goto L_bb_606_finally_after;
    } else {
        goto L_bb_610_normal;
    }
L_bb_610_normal:
    frame0.var_m8 = (ld10335_normal584 + 5);
    goto L_bb_606_finally_after;
L_bb_606_finally_after:
    ld10307585 = frame0.var_m8;
    goto L_bb_607;
L_bb_607:
    if (((unsigned)ld10307585 == 8)) {
        goto L_bb_612;
    } else {
        goto L_bb_608;
    }
L_bb_608:
    *(uint32_t *)((char*)&frame0 + 36) = ld10307585;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call10320586 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_613;
L_bb_612:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call10354587 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_613;
L_bb_613:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B8U);
    call10367588 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B8U));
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
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            call1039313752589 = sub_401000(0);
            goto L_bb_615_seh_cont;
L_bb_615_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1039313752589 != 0)) & 0x1))))) & 0x61) + 3);
            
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
seh_cleanup1032:
                goto seh_cleanup1033;
seh_cleanup1033:
                ld10456830 = frame0.var_m8;
                if (((unsigned)frame0.var_m38 != 0)) {
                    goto seh_cleanup1034;
                } else {
                    goto seh_cleanup1036;
                }
seh_cleanup1034:
                goto seh_cleanup1035;
seh_cleanup1035:
                goto seh_cleanup_done1037;
seh_cleanup1036:
                frame0.var_m8 = (ld10456830 + 5);
                goto seh_cleanup1035;
seh_cleanup_done1037:;
            }
        }
L_bb_619_normal:
        neverd_seh_normal = 0;
        ld10456_normal590 = *((uint32_t volatile*)(&frame0.var_m8));
        ld10462_normal591 = *((uint32_t volatile*)(&frame0.var_m38));
        if (((unsigned)ld10462_normal591 != 0)) {
            goto L_bb_616_finally_after;
        } else {
            goto L_bb_620_normal;
        }
L_bb_620_normal:
        frame0.var_m8 = (ld10456_normal590 + 5);
        goto L_bb_616_finally_after;
L_bb_616_finally_after:
        ld10430592 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_617;
L_bb_617:
        *(uint32_t*)((char*)&frame0 + 36) = ld10430592;
        call1043713753593 = sub_401000(ld10430592);
        goto L_bb_617_seh_cont;
L_bb_617_seh_cont:
        if (((unsigned)call1043713753593 != (unsigned)ld10430592)) {
            goto L_bb_622;
        } else {
            goto L_bb_618;
        }
L_bb_618:
        ESI_55_0594 = (ld10430592 + 3);
        goto L_bb_623;
L_bb_622:
        ESI_55_0594 = (ld10430592 + 100);
        goto L_bb_623;
L_bb_623:
        frame0.var_m8 = ESI_55_0594;
        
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
seh_cleanup1039:
            goto seh_cleanup1040;
seh_cleanup1040:
            ld10525815 = frame0.var_m8;
            if (((unsigned)frame0.var_m3C != 0)) {
                goto seh_cleanup1041;
            } else {
                goto seh_cleanup1043;
            }
seh_cleanup1041:
            goto seh_cleanup1042;
seh_cleanup1042:
            goto seh_cleanup_done1044;
seh_cleanup1043:
            frame0.var_m8 = (ld10525815 + 5);
            goto seh_cleanup1042;
seh_cleanup_done1044:;
        }
    }
L_bb_627_normal:
    ld10525_normal595 = frame0.var_m8;
    if (((unsigned)frame0.var_m3C != 0)) {
        goto L_bb_624_finally_after;
    } else {
        goto L_bb_628_normal;
    }
L_bb_628_normal:
    frame0.var_m8 = (ld10525_normal595 + 5);
    goto L_bb_624_finally_after;
L_bb_624_finally_after:
    ld10497596 = frame0.var_m8;
    goto L_bb_625;
L_bb_625:
    if (((unsigned)ld10497596 == 0x10)) {
        goto L_bb_630;
    } else {
        goto L_bb_626;
    }
L_bb_626:
    *(uint32_t *)((char*)&frame0 + 36) = ld10497596;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call10510597 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_631;
L_bb_630:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call10544598 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_631;
L_bb_631:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C8U);
    call10557599 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C8U));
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
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            call1058313754600 = sub_401000(0);
            goto L_bb_633_seh_cont;
L_bb_633_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1058313754600 != 0)) & 0x1))))) & 0x61) + 3);
            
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
seh_cleanup1046:
                goto seh_cleanup1047;
seh_cleanup1047:
                if (((unsigned)frame0.var_m40 != 0)) {
                    goto seh_cleanup1048;
                } else {
                    goto seh_cleanup1049;
                }
seh_cleanup1048:
                goto seh_cleanup_done1050;
seh_cleanup1049:
                frame0.var_m8 += 5;
                neverd_seh_normal = 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_642;
                #endif
seh_cleanup_done1050:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_640_normal:
        neverd_seh_normal = 0;
        ld10680_normal601 = *((uint32_t volatile*)(&frame0.var_m40));
        if (((unsigned)ld10680_normal601 != 0)) {
            goto L_bb_635;
        } else {
            goto L_bb_641_normal;
        }
L_bb_641_normal:
        ld10688_normal602 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10688_normal602 + 5);
        neverd_seh_normal = 1;
        goto L_bb_642;
L_bb_635:
        ld10621603 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10621603 + 100);
        neverd_seh_normal = 1;
        goto L_bb_636;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1053:
            goto seh_cleanup1054;
seh_cleanup1054:
            ld10702816 = frame0.var_m8;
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
            frame0.var_m8 = (ld10702816 + 5);
            goto seh_cleanup1056;
seh_cleanup_done1058:;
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
seh_cleanup1060:
            goto seh_cleanup1061;
seh_cleanup1061:
            ld10702816 = frame0.var_m8;
            if (((unsigned)frame0.var_m44 != 0)) {
                goto seh_cleanup1062;
            } else {
                goto seh_cleanup1064;
            }
seh_cleanup1062:
            goto seh_cleanup1063;
seh_cleanup1063:
            goto seh_cleanup_done1065;
seh_cleanup1064:
            frame0.var_m8 = (ld10702816 + 5);
            goto seh_cleanup1063;
seh_cleanup_done1065:;
        }
    }
L_bb_644_normal:
    ld10702_normal604 = frame0.var_m8;
    if (((unsigned)frame0.var_m44 != 0)) {
        goto L_bb_637_finally_after;
    } else {
        goto L_bb_645_normal;
    }
L_bb_645_normal:
    frame0.var_m8 = (ld10702_normal604 + 5);
    goto L_bb_637_finally_after;
L_bb_637_finally_after:
    ld10651605 = frame0.var_m8;
    goto L_bb_638;
L_bb_638:
    if (((unsigned)ld10651605 == 0xD)) {
        goto L_bb_647;
    } else {
        goto L_bb_639;
    }
L_bb_639:
    *(uint32_t *)((char*)&frame0 + 36) = ld10651605;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call10664606 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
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
seh_cleanup1066:
            goto seh_cleanup1067;
seh_cleanup1067:
            ld10702816 = frame0.var_m8;
            if (((unsigned)frame0.var_m44 != 0)) {
                goto seh_cleanup1068;
            } else {
                goto seh_cleanup1070;
            }
seh_cleanup1068:
            goto seh_cleanup1069;
seh_cleanup1069:
            goto seh_cleanup_done1071;
seh_cleanup1070:
            frame0.var_m8 = (ld10702816 + 5);
            goto seh_cleanup1069;
seh_cleanup_done1071:;
        }
    }
L_bb_647:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call10721607 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_648;
L_bb_648:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D8U);
    call10734608 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D8U));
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
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld10769609 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld10774610 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld10779611 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld10769609, ld10774610, (const uintptr_t *)(uintptr_t)(ld10779611));
        goto L_bb_649_seh_cont;
L_bb_649_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_650;
    } __except ((int32_t)sub_401530_seh_filter_4207819((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_652;
    }
L_bb_650:
    ld10804613 = frame0.var_m8;
    EAX_808_0617 = ld10804613;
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
        ld10823614 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10823614 + 3);
        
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
seh_cleanup1072:
            goto seh_cleanup1073;
seh_cleanup1073:
            ld10878817 = frame0.var_m8;
            if (((unsigned)frame0.var_m48 != 0)) {
                goto seh_cleanup1074;
            } else {
                goto seh_cleanup1076;
            }
seh_cleanup1074:
            goto seh_cleanup1075;
seh_cleanup1075:
            goto seh_cleanup_done1077;
seh_cleanup1076:
            frame0.var_m8 = (ld10878817 + 5);
            goto seh_cleanup1075;
seh_cleanup_done1077:;
        }
    }
L_bb_658_normal:
    ld10878_normal615 = frame0.var_m8;
    if (((unsigned)frame0.var_m48 != 0)) {
        goto L_bb_654_finally_after;
    } else {
        goto L_bb_659_normal;
    }
L_bb_659_normal:
    frame0.var_m8 = (ld10878_normal615 + 5);
    goto L_bb_654_finally_after;
L_bb_654_finally_after:
    ld10848616 = frame0.var_m8;
    goto L_bb_655;
L_bb_655:
    EAX_808_0617 = ld10848616;
    goto L_bb_656;
L_bb_656:
    if (((unsigned)EAX_808_0617 == 9)) {
        goto L_bb_661;
    } else {
        goto L_bb_657;
    }
L_bb_657:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_808_0617;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call10863618 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_662;
L_bb_661:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call10897619 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_662;
L_bb_662:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E8U);
    call10910620 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E8U));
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
seh_cleanup1079:
            goto seh_cleanup1080;
seh_cleanup1080:
            if (((unsigned)frame0.var_m4C != 0)) {
                goto seh_cleanup1081;
            } else {
                goto seh_cleanup1083;
            }
seh_cleanup1081:
            goto seh_cleanup1082;
seh_cleanup1082:
            goto seh_cleanup_done1090;
seh_cleanup1083:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            seh_inner_normal856 = 0;
            __try {
                frame0.var_m50 = 1;
                ld10992819 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld10992819 + 3);
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal856 = 1;
            } __finally {
                if (!seh_inner_normal856) {
seh_cleanup1092:
                    goto seh_cleanup1093;
seh_cleanup1093:
                    ld11023_nested818 = frame0.var_m8;
                    if (((unsigned)frame0.var_m50 != 0)) {
                        goto seh_cleanup1094;
                    } else {
                        goto seh_cleanup1096;
                    }
seh_cleanup1094:
                    goto seh_cleanup1095;
seh_cleanup1095:
                    goto seh_cleanup_done1097;
seh_cleanup1096:
                    frame0.var_m8 = (ld11023_nested818 + 5);
                    goto seh_cleanup1095;
seh_cleanup_done1097:;
                }
            }
            goto seh_cleanup1084;
seh_cleanup1084:
            frame0.var_m50 = 0;
            goto seh_cleanup1085;
seh_cleanup1085:
            ld11023_normal820 = frame0.var_m8;
            if (((unsigned)frame0.var_m50 != 0)) {
                goto seh_cleanup1086;
            } else {
                goto seh_cleanup1089;
            }
seh_cleanup1086:
            goto seh_cleanup1087;
seh_cleanup1087:
            goto seh_cleanup1088;
seh_cleanup1088:
            goto seh_cleanup1082;
seh_cleanup1089:
            frame0.var_m8 = (ld11023_normal820 + 5);
            goto seh_cleanup1087;
seh_cleanup_done1090:;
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
        ld10992_normal621 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10992_normal621 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_670_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1100:
            goto seh_cleanup1101;
seh_cleanup1101:
            ld11023821 = frame0.var_m8;
            if (((unsigned)frame0.var_m50 != 0)) {
                goto seh_cleanup1102;
            } else {
                goto seh_cleanup1104;
            }
seh_cleanup1102:
            goto seh_cleanup1103;
seh_cleanup1103:
            goto seh_cleanup_done1105;
seh_cleanup1104:
            frame0.var_m8 = (ld11023821 + 5);
            goto seh_cleanup1103;
seh_cleanup_done1105:;
        }
    }
L_bb_670_normal:
    frame0.var_m50 = 0;
    goto L_bb_671_normal_normal;
L_bb_671_normal_normal:
    ld11023_normal_normal622 = frame0.var_m8;
    if (((unsigned)frame0.var_m50 != 0)) {
        goto L_bb_664_finally_after;
    } else {
        goto L_bb_672_normal_normal;
    }
L_bb_672_normal_normal:
    frame0.var_m8 = (ld11023_normal_normal622 + 5);
    goto L_bb_664_finally_after;
L_bb_664_finally_after:
    ld10951623 = frame0.var_m8;
    goto L_bb_665;
L_bb_665:
    if (((unsigned)ld10951623 == 9)) {
        goto L_bb_676;
    } else {
        goto L_bb_666;
    }
L_bb_666:
    *(uint32_t *)((char*)&frame0 + 36) = ld10951623;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call10964624 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_677;
L_bb_676:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call11048625 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_677;
L_bb_677:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F8U);
    call11061626 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F8U));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU);
    call11074627 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7508U);
    call11087628 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7508U));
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
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11122629 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11127630 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11132631 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11122629, ld11127630, (const uintptr_t *)(uintptr_t)(ld11132631));
        goto L_bb_678_seh_cont;
L_bb_678_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_679;
    } __except ((int32_t)sub_401530_seh_filter_4208170((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_681;
    }
L_bb_679:
    ld11157633 = frame0.var_m8;
    EAX_841_0642 = ld11157633;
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
        ld11172634 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11172634 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11195635 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11200636 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11205637 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11195635, ld11200636, (const uintptr_t *)(uintptr_t)(ld11205637));
        goto L_bb_682_seh_cont;
L_bb_682_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_683;
    } __except ((int32_t)sub_401530_seh_filter_4208219((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_685;
    }
L_bb_683:
    ld11230639 = frame0.var_m8;
    EAX_840_0641 = ld11230639;
    goto L_bb_686;
L_bb_685:
    add11244640 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    EAX_840_0641 = add11244640;
    goto L_bb_686;
L_bb_686:
    EAX_841_0642 = EAX_840_0641;
    goto L_bb_687;
L_bb_687:
    if (((unsigned)EAX_841_0642 == 9)) {
        goto L_bb_689;
    } else {
        goto L_bb_688;
    }
L_bb_688:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_841_0642;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call11264643 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_690;
L_bb_689:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call11277644 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_690;
L_bb_690:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7518U);
    call11290645 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7518U));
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
        ld11310646 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11310646 + 1);
        goto L_bb_696;
L_bb_696:
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11334647 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11339648 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11344649 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11334647, ld11339648, (const uintptr_t *)(uintptr_t)(ld11344649));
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
    ld11368651 = frame0.var_m8;
    EAX_853_0653 = ld11368651;
    goto L_bb_700;
L_bb_699:
    add11375652 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_853_0653 = add11375652;
    goto L_bb_700;
L_bb_700:
    if (((unsigned)EAX_853_0653 == 3)) {
        goto L_bb_702;
    } else {
        goto L_bb_701;
    }
L_bb_701:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_853_0653;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call11395654 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_703;
L_bb_702:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call11408655 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_703;
L_bb_703:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7528U);
    call11421656 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7528U));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU);
    call11434657 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7538U);
    call11447658 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7538U));
    frame0.var_mF8 = 0;
    frame0.var_mFC = 0;
    frame0.var_m100 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    ld11469659 = 0;
    for (unsigned image_byte894 = 0; image_byte894 < 4; ++image_byte894)
        ((uint8_t*)&ld11469659)[image_byte894] = ((volatile uint8_t*)(unk_400000 + 28856))[image_byte894];
    call11474660 = _controlfp_s(((char*)&frame0 + 244), 0, 0);
    frame0.var_m104 = 0x8001F;
    and11493661 = (*(uint32_t *)((char*)&frame0 + 244)) & -5;
    frame0.var_m108 = and11493661;
    frame0.var_m10C = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11512662 = _controlfp_s(((char*)&frame0 + 244), and11493661, 0x8001F);
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_704;
L_bb_704:
    __try {
        memptr11531663 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 32))));
        *(uint64_t*)memptr11531663 = 0x7E444ECD0D33972B;
        call1154113759664 = sub_401010(0xD33972B, 0x7E444ECD);
        goto L_bb_704_seh_cont;
L_bb_704_seh_cont:
        x87_narrow665 = neverd_x87_narrow64((long double)call1154113759664);
        v666 = 0;
        { double bitcast_source895 = x87_narrow665;
            __builtin_memcpy(&v666, &bitcast_source895, 8);
        }
        *(uint64_t*)((char*)&frame0 + 120) = v666;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_705;
L_bb_705:
        __try {
            memptr11563667 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 32))));
            *(uint64_t*)memptr11563667 = 0x3FF0000000000000;
            call1157313760668 = sub_401010(0, 0x3FF00000);
            goto L_bb_705_seh_cont;
L_bb_705_seh_cont:
            x87_narrow11586669 = neverd_x87_narrow64((long double)call1157313760668);
            v670 = 0;
            { double bitcast_source896 = x87_narrow11586669;
                __builtin_memcpy(&v670, &bitcast_source896, 8);
            }
            *(uint64_t*)((char*)&frame0 + 120) = v670;
            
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
        ld11597671 = *((uint32_t volatile*)(&frame0.var_m8));
        add11599672 = ld11597671 + 3;
        frame0.var_m8 = add11599672;
        goto L_bb_708;
L_bb_708:
        ld11605673 = 0;
        for (unsigned image_byte897 = 0; image_byte897 < 4; ++image_byte897)
            ((uint8_t*)&ld11605673)[image_byte897] = ((volatile uint8_t*)(unk_400000 + 28856))[image_byte897];
        EDI_10_0674 = ld11605673;
        ESI_67_0675 = add11599672;
        goto L_bb_709;
L_seh_try_end_95_1:
        __try {
            EDI_10_0674 = ld11469659;
            ESI_67_0675 = 0;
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
    add11614676 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    goto L_bb_712;
L_bb_712:
    ld11620677 = 0;
    for (unsigned image_byte898 = 0; image_byte898 < 4; ++image_byte898)
        ((uint8_t*)&ld11620677)[image_byte898] = ((volatile uint8_t*)(unk_400000 + 28856))[image_byte898];
    EDI_12_0678 = ld11620677;
    ESI_70_0679 = add11614676;
    goto L_bb_713;
L_seh_try_end_94_2:
    __try {
        EDI_12_0678 = EDI_10_0674;
        ESI_70_0679 = ESI_67_0675;
        goto L_bb_713;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_711;
    }
L_bb_713:
    if (((unsigned)ESI_70_0679 == 1)) {
        goto L_bb_715;
    } else {
        goto L_bb_714;
    }
L_bb_714:
    *(uint32_t *)((char*)&frame0 + 36) = ESI_70_0679;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call11635680 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_716;
L_bb_715:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call11648681 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_716;
L_bb_716:
    *(uint32_t *)((char*)&frame0 + 36) = 0x8001F;
    ld11665682 = *(uint32_t *)((char*)&frame0 + 244);
    *(uint32_t *)((char*)&frame0 + 32) = ld11665682;
    frame0.var_mF4 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11683683 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t))(EDI_12_0678))((uint32_t)(uintptr_t)(((char*)&frame0 + 244)), ld11665682, 0x8001F);
    frame0.var_mF8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7548U);
    call11696684 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7548U));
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
                *(uint32_t *)((char*)&frame0 + 36) = 0;
                *(uint32_t *)((char*)&frame0 + 32) = 0;
                frame0.var_mF4 = 0;
                frame0.var_mF8 = -1073741675;
                ld11765831 = *(uint32_t *)((char*)&frame0 + 32);
                ld11770832 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld11765831, (const uintptr_t *)(uintptr_t)(ld11770832));
            }
        }
L_bb_721_normal:
        ld11738_normal685 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11738_normal685 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11760_normal686 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11765_normal687 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11770_normal688 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11760_normal686, ld11765_normal687, (const uintptr_t *)(uintptr_t)(ld11770_normal688));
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
    ld11731690 = frame0.var_m8;
    EAX_887_0692 = ld11731690;
    goto L_bb_724;
L_bb_723:
    add11796691 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    EAX_887_0692 = add11796691;
    goto L_bb_724;
L_bb_724:
    if (((unsigned)EAX_887_0692 == 10)) {
        goto L_bb_726;
    } else {
        goto L_bb_725;
    }
L_bb_725:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_887_0692;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call11816693 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_727;
L_bb_726:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call11829694 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_727;
L_bb_727:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7558U);
    call11842695 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7558U));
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
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            frame0.var_mF4 = 0;
            frame0.var_mF8 = -1073741675;
            ld11876696 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld11881697 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld11886698 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld11876696, ld11881697, (const uintptr_t *)(uintptr_t)(ld11886698));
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
                *(uint32_t *)((char*)&frame0 + 36) = 0;
                *(uint32_t *)((char*)&frame0 + 32) = 0;
                frame0.var_mF4 = 0;
                frame0.var_mF8 = -1073741675;
                ld11955834 = *(uint32_t *)((char*)&frame0 + 32);
                ld11960835 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld11955834, (const uintptr_t *)(uintptr_t)(ld11960835));
            }
        }
L_bb_733_normal:
        ld11928_normal700 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11928_normal700 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11950_normal701 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11955_normal702 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11960_normal703 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11950_normal701, ld11955_normal702, (const uintptr_t *)(uintptr_t)(ld11960_normal703));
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
    ld11921705 = frame0.var_m8;
    EAX_899_0707 = ld11921705;
    goto L_bb_736;
L_bb_735:
    add11986706 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    EAX_899_0707 = add11986706;
    goto L_bb_736;
L_bb_736:
    if (((unsigned)EAX_899_0707 == 10)) {
        goto L_bb_738;
    } else {
        goto L_bb_737;
    }
L_bb_737:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_899_0707;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call12006708 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_739;
L_bb_738:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call12019709 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_739;
L_bb_739:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7568U);
    call12032710 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7568U));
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
                ld12092837 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12103838 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18))) = (ld12103838 + ld12092837);
                frame0.var_m8 += 13;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_745;
    }
L_bb_742:
    ld12055711 = frame0.var_m18;
    goto L_bb_743_normal;
L_bb_743_normal:
    __try {
        ld12076_normal712 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12076_normal712 + 3);
        ld12088_normal713 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12092_normal714 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12088_normal713))));
        ld12098_normal715 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12103_normal716 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12098_normal715))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld12098_normal715)) = (ld12103_normal716 + ld12092_normal714);
        ld12114_normal717 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12114_normal717 + 0xD);
        goto L_bb_742_finally_after;
L_bb_742_finally_after:
        ld12070718 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12128719 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_746;
L_bb_746:
    ld12139720 = frame0.var_m18;
    ESI_76_0721 = ld12139720;
    EAX_916_0722 = add12128719;
    goto L_bb_747;
L_seh_try_end_100_3:
    __try {
        ESI_76_0721 = ld12055711;
        EAX_916_0722 = ld12070718;
        goto L_bb_747;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_745;
    }
L_bb_747:
    if (((unsigned)EAX_916_0722 == 10)) {
        goto L_bb_749;
    } else {
        goto L_bb_748;
    }
L_bb_748:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_916_0722;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call12154723 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_750;
L_bb_749:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call12167724 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_750;
L_bb_750:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7578U);
    call12180725 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7578U));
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
            ld12204726 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12208727 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12204726))));
            ld12212728 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_76_0721))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_76_0721)) = (ld12212728 + ld12208727);
            ld12223729 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld12223729 + 0xD);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_754_normal;
        } __finally {
            if (!neverd_seh_normal) {
                ld12250839 = frame0.var_m18;
                frame0.var_m8 += 3;
                ld12272840 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12277841 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12250839)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12250839))) = (ld12277841 + ld12272840);
                frame0.var_m8 += 13;
            }
        }
L_bb_754_normal:
        ld12256_normal730 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12256_normal730 + 3);
        ld12268_normal731 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12272_normal732 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12268_normal731))));
        ld12277_normal733 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_76_0721))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_76_0721)) = (ld12277_normal733 + ld12272_normal732);
        ld12288_normal734 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12288_normal734 + 0xD);
        goto L_bb_753_finally_after;
L_bb_753_finally_after:
        ld12244735 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12302736 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_757;
L_bb_757:
    ld12313737 = frame0.var_m18;
    ESI_79_0738 = ld12313737;
    EAX_936_0739 = add12302736;
    goto L_bb_758;
L_seh_try_end_102_3:
    __try {
        ESI_79_0738 = ESI_76_0721;
        EAX_936_0739 = ld12244735;
        goto L_bb_758;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_756;
    }
L_bb_758:
    if (((unsigned)EAX_936_0739 == 10)) {
        goto L_bb_760;
    } else {
        goto L_bb_759;
    }
L_bb_759:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_936_0739;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call12328740 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_761;
L_bb_760:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call12341741 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_761;
L_bb_761:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7588U);
    call12354742 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7588U));
    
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
            ld12370743 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12374744 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12370743))));
            ld12378745 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_79_0738))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_79_0738)) = (ld12378745 + ld12374744);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_766_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1118:
                goto seh_cleanup1119;
seh_cleanup1119:
                ld12407843 = frame0.var_m18;
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal857 = 0;
                __try {
                    frame0.var_m8 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal857 = 1;
                } __finally {
                    if (!seh_inner_normal857) {
seh_cleanup1127:
                        goto seh_cleanup1128;
seh_cleanup1128:
                        ld12466_nested842 = frame0.var_m8;
                        if (((unsigned)ld12466_nested842 == 0)) {
                            goto seh_cleanup1129;
                        } else {
                            goto seh_cleanup1131;
                        }
seh_cleanup1129:
                        goto seh_cleanup1130;
seh_cleanup1130:
                        goto seh_cleanup_done1132;
seh_cleanup1131:
                        frame0.var_m8 = (ld12466_nested842 + 1);
                        goto seh_cleanup1130;
seh_cleanup_done1132:;
                    }
                }
                goto seh_cleanup1120;
seh_cleanup1120:
                goto seh_cleanup1121;
seh_cleanup1121:
                ld12466_normal846 = frame0.var_m8;
                if (((unsigned)ld12466_normal846 == 0)) {
                    goto seh_cleanup1122;
                } else {
                    goto seh_cleanup1125;
                }
seh_cleanup1122:
                goto seh_cleanup1123;
seh_cleanup1123:
                goto seh_cleanup1124;
seh_cleanup1124:
                frame0.var_m8 += 1;
                ld12442844 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12447845 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12407843)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12407843))) = (ld12447845 + ld12442844);
                goto seh_cleanup_done1126;
seh_cleanup1125:
                frame0.var_m8 = (ld12466_normal846 + 1);
                goto seh_cleanup1123;
seh_cleanup_done1126:;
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
seh_cleanup1135:
                goto seh_cleanup1136;
seh_cleanup1136:
                ld12466847 = frame0.var_m8;
                if (((unsigned)ld12466847 == 0)) {
                    goto seh_cleanup1137;
                } else {
                    goto seh_cleanup1139;
                }
seh_cleanup1137:
                goto seh_cleanup1138;
seh_cleanup1138:
                goto seh_cleanup_done1140;
seh_cleanup1139:
                frame0.var_m8 = (ld12466847 + 1);
                goto seh_cleanup1138;
seh_cleanup_done1140:;
            }
        }
L_bb_768_finally_after_normal:
        ld12426_normal746 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12426_normal746 + 1);
        ld12438_normal747 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12442_normal748 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12438_normal747))));
        ld12447_normal749 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_79_0738))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_79_0738)) = (ld12447_normal749 + ld12442_normal748);
        goto L_bb_764_finally_after;
L_bb_769_normal_normal:
        ld12460_normal_normal750 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12466_normal_normal751 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12466_normal_normal751 == 0)) {
            goto L_bb_768_finally_after_normal;
        } else {
            goto L_bb_770_normal_normal;
        }
L_bb_770_normal_normal:
        frame0.var_m8 = (ld12466_normal_normal751 + 1);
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
    ld12400752 = frame0.var_m8;
    EAX_957_0754 = ld12400752;
    goto L_bb_774;
L_bb_773:
    add12487753 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_957_0754 = add12487753;
    goto L_bb_774;
L_bb_774:
    if (((unsigned)EAX_957_0754 == 2)) {
        goto L_bb_776;
    } else {
        goto L_bb_775;
    }
L_bb_775:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_957_0754;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call12507755 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_777;
L_bb_776:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call12520756 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_777;
L_bb_777:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7598U);
    call12533757 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7598U));
    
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
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            frame0.var_mF4 = 0;
            frame0.var_mF8 = -1073741675;
            ld12560758 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld12565759 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld12570760 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld12560758, ld12565759, (const uintptr_t *)(uintptr_t)(ld12570760));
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
seh_cleanup1141:
                goto seh_cleanup1142;
seh_cleanup1142:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal858 = 0;
                __try {
                    frame0.var_m8 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal858 = 1;
                } __finally {
                    if (!seh_inner_normal858) {
seh_cleanup1151:
                        goto seh_cleanup1152;
seh_cleanup1152:
                        ld12681_nested848 = frame0.var_m8;
                        if (((unsigned)ld12681_nested848 == 0)) {
                            goto seh_cleanup1153;
                        } else {
                            goto seh_cleanup1155;
                        }
seh_cleanup1153:
                        goto seh_cleanup1154;
seh_cleanup1154:
                        goto seh_cleanup_done1156;
seh_cleanup1155:
                        frame0.var_m8 = (ld12681_nested848 + 1);
                        goto seh_cleanup1154;
seh_cleanup_done1156:;
                    }
                }
                goto seh_cleanup1143;
seh_cleanup1143:
                goto seh_cleanup1144;
seh_cleanup1144:
                ld12681_normal852 = frame0.var_m8;
                if (((unsigned)ld12681_normal852 == 0)) {
                    goto seh_cleanup1145;
                } else {
                    goto seh_cleanup1149;
                }
seh_cleanup1145:
                goto seh_cleanup1146;
seh_cleanup1146:
                goto seh_cleanup1147;
seh_cleanup1147:
                frame0.var_m8 += 1;
                *(uint32_t *)((char*)&frame0 + 36) = 0;
                *(uint32_t *)((char*)&frame0 + 32) = 0;
                frame0.var_mF4 = 0;
                frame0.var_mF8 = -1073741675;
                ld12651849 = *(uint32_t *)((char*)&frame0 + 32);
                ld12656850 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld12651849, (const uintptr_t *)(uintptr_t)(ld12656850));
                goto seh_cleanup1148;
seh_cleanup1148:
                goto seh_cleanup_done1150;
seh_cleanup1149:
                frame0.var_m8 = (ld12681_normal852 + 1);
                goto seh_cleanup1146;
seh_cleanup_done1150:;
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
seh_cleanup1159:
                goto seh_cleanup1160;
seh_cleanup1160:
                ld12681853 = frame0.var_m8;
                if (((unsigned)ld12681853 == 0)) {
                    goto seh_cleanup1161;
                } else {
                    goto seh_cleanup1163;
                }
seh_cleanup1161:
                goto seh_cleanup1162;
seh_cleanup1162:
                goto seh_cleanup_done1164;
seh_cleanup1163:
                frame0.var_m8 = (ld12681853 + 1);
                goto seh_cleanup1162;
seh_cleanup_done1164:;
            }
        }
L_bb_785_finally_after_normal:
        ld12624_normal762 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12624_normal762 + 1);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld12646_normal763 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld12651_normal764 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld12656_normal765 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld12646_normal763, ld12651_normal764, (const uintptr_t *)(uintptr_t)(ld12656_normal765));
        goto L_bb_781;
L_bb_786_normal_normal:
        ld12681_normal_normal767 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12681_normal_normal767 == 0)) {
            goto L_bb_785_finally_after_normal;
        } else {
            goto L_bb_787_normal_normal;
        }
L_bb_787_normal_normal:
        frame0.var_m8 = (ld12681_normal_normal767 + 1);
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
    ld12604768 = frame0.var_m8;
    EAX_976_0770 = ld12604768;
    goto L_bb_791;
L_bb_790:
    add12702769 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_976_0770 = add12702769;
    goto L_bb_791;
L_bb_791:
    if (((unsigned)EAX_976_0770 == 2)) {
        goto L_bb_793;
    } else {
        goto L_bb_792;
    }
L_bb_792:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_976_0770;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call12722771 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_794;
L_bb_793:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call12735772 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_794;
L_bb_794:
    call12746773 = sub_404820();
    call12756774 = sub_404CC0();
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A8U);
    call12768775 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A8U));
    goto L_bb_795;
L_bb_795:
    return 0;
L_bb_796:
    ld12809776 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C)))) = (ld12809776 + 1);
    *(uint32_t *)((char*)&frame0 + 36) = 1;
    add12820777 = EBP_57_0206 + -100;
    *(uint32_t *)((char*)&frame0 + 32) = add12820777;
    _longjmpex((int32_t *)(uintptr_t)(add12820777), 1);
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
        ld12835778 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C))) = (ld12835778 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_800_normal;
    } __finally {
        if (!neverd_seh_normal) {
            ld12858798 = frame0.var_m8;
            frame0.var_m8 = (ld12858798 + 1);
            *(uint32_t *)((char*)&frame0 + 36) = 1;
            *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
            __builtin_unreachable();
        }
    }
L_bb_800_normal:
    ld12858_normal779 = frame0.var_m8;
    goto L_bb_801_normal;
L_bb_801_normal:
    frame0.var_m8 = (ld12858_normal779 + 1);
    *(uint32_t *)((char*)&frame0 + 36) = 1;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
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
            ld12900780 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C)))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0206 + 0x6C))) = (ld12900780 + 1);
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            frame0.var_mF4 = 0;
            frame0.var_mF8 = -1073741675;
            ld12922781 = *((uint32_t volatile*)(&frame0.var_mF4));
            memptr12926782 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 32));
            ld12927783 = *((uint32_t volatile*)(memptr12926782));
            memptr12931784 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 36));
            ld12932785 = *((uint32_t volatile*)(memptr12931784));
            RaiseException(-1073741675, ld12922781, ld12927783, (const uintptr_t *)(uintptr_t)(ld12932785));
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
                *(uint32_t *)((char*)&frame0 + 36) = 1;
                *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
                _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
                __builtin_unreachable();
            }
        }
L_bb_807_normal:
        ld12968_normal787 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12968_normal787 + 1);
        *(uint32_t*)((char*)&frame0 + 36) = 1;
        *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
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
                ld13019788 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld13019788 + 1);
                *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(&frame0.var_m8);
                *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
                sub_4011D0((uint32_t)(uintptr_t)(((char*)&frame0 + 56)), (uint32_t)(uintptr_t)(&frame0.var_m8));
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
    EBP_201_0790 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_933_0791 = (uint32_t)(uintptr_t)(((char*)&frame0 + 32));
    goto L_bb_815;
L_seh_try_begin_39_1:
    EBP_201_0790 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_933_0791 = (uint32_t)(uintptr_t)(((char*)&frame0 + 40));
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
                    ld13061792 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_201_0790 + 0x6C)))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_201_0790 + 0x6C))) = (ld13061792 + 1);
                    add13069793 = EBP_201_0790 + 0x6C;
                    sub13071794 = ESP_933_0791 - 4;
                    *(uint32_t*)(void*)sub13071794 = add13069793;
                    add13075795 = EBP_201_0790 + -100;
                    *(uint32_t*)(void*)(sub13071794 - 4) = add13075795;
                    call1308813769796 = sub_4011D0(add13075795, add13069793);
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
                    ld13114855 = frame0.var_m8;
                    frame0.var_m8 = (ld13114855 + 1);
                    *(uint32_t *)((char*)&frame0 + 36) = 1;
                    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_821_normal:
            neverd_seh_normal = 0;
            frame0.var_m8 = (call1308813769796 + 1);
            *(uint32_t*)((char*)&frame0 + 36) = 1;
            *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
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

uint32_t sub_403D80(uint32_t arg0) { if(!arg0)ExitProcess(49);
 int r=printf("%s",(const char*)arg0);fflush(0);return r;}

uint32_t sub_403DA0() {
    uint32_t call0;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m4;
        uint8_t gap10[80];
    } frame0;

    frame0.var_m4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75D0U);
    call0 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75D0U));
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403DC0, 0x403E77) */
void sub_403DC0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld950;
    uint32_t ld109_normal1;
    uint32_t ld116_normal2;
    uint32_t ld121_normal3;
    uint32_t ld129_normal4;
    uint32_t ld1557;
    uint32_t ld1648;
    uint32_t ld1169;
    uint32_t ld12110;
    uint32_t ld12911;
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
            ld950 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld950 + 1);
            frame0.var_m20 = 0;
L_seh_try_end_1_1:
        } __finally {
            if (AbnormalTermination()) {
                if (!(frame0.var_m20)) {
                    goto L_bb_9;
                }
                ld1169 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if ((unsigned)ld1169 != 1) {
                    ld12911 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld12911 + 1);
                    goto L_bb_9;
                }
                ld12110 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld12110 + 1);
                goto seh_finally_end14; /* __finally */
L_bb_9:
                /* __finally */
seh_finally_end14:;
            }
        }
        ld109_normal1 = *((uint32_t volatile*)(&frame0.var_m20));
        if (!(ld109_normal1)) {
            goto L_seh_try_end_0_1;
        }
        ld116_normal2 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if ((unsigned)ld116_normal2 == 1) {
            ld121_normal3 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld121_normal3 + 1);
            goto L_seh_try_end_0_1;
        }
        ld129_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld129_normal4 + 1);
        goto L_seh_try_end_0_1;
L_seh_try_end_0_1:
    } __except ((int32_t)sub_403DC0_seh_filter_4210235((void *)GetExceptionInformation(), &arg0_filter12, &frame0)) {
L_bb_13:
        ld1557 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
        if ((unsigned)ld1557 != 2) {
            ld1648 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld1648 + 1);
        }
        goto L_bb_17;
    }
L_bb_17:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403E80, 0x403F31) */
void sub_403E80(uint32_t arg0, uint32_t arg1) {
    uint32_t ld914;
    uint32_t ld107_normal5;
    uint32_t ld114_normal6;
    uint32_t ld122_normal8;
    uint32_t ld1469;
    uint32_t ld11410;
    uint32_t ld12212;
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
            ld914 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld914 + 1);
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
                ld11410 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld11410 != 2)) {
                    goto seh_cleanup19;
                } else {
                    goto seh_cleanup20;
                }
seh_cleanup19:
                ld12212 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld12212 + 1);
                goto seh_cleanup17;
seh_cleanup20:
                sub_403DA0();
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
        ld107_normal5 = *((uint32_t volatile*)(&frame0.var_m20));
        if (((unsigned)ld107_normal5 == 0)) {
            goto L_bb_15;
        } else {
            goto L_bb_6_normal;
        }
L_bb_6_normal:
        ld114_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld114_normal6 != 2)) {
            goto L_bb_8_normal;
        } else {
            goto L_bb_7_normal;
        }
L_bb_7_normal:
        sub_403DA0();
        goto L_bb_15;
L_bb_8_normal:
        ld122_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld122_normal8 + 1);
        goto L_bb_15;
    } __except ((int32_t)sub_403E80_seh_filter_4210431((void *)GetExceptionInformation(), &arg0_filter13, &frame0)) {
        goto L_bb_11;
    }
L_bb_11:
    ld1469 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld1469 + 1);
    goto L_bb_15;
L_bb_15:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403F40, 0x404051) */
void sub_403F40(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1362;
    uint32_t ld157_normal3;
    uint32_t ld164_normal4;
    uint32_t ld169_normal5;
    uint32_t ld209_normal6;
    uint32_t ld219_normal7;
    uint32_t ld228_normal8;
    uint32_t ld234_normal9;
    uint32_t ld242_normal10;
    uint32_t ld219_local_unwind11;
    uint32_t ld228_local_unwind12;
    uint32_t ld234_local_unwind13;
    uint32_t ld242_local_unwind14;
    uint32_t ld26815;
    uint32_t ld22816;
    uint32_t ld23417;
    uint32_t ld24218;
    uint32_t ld16419;
    uint32_t ld16920;
    uint32_t ld20921;
    uint32_t arg0_filter22;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[124];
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
                ld1362 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1362 + 1);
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
                    ld16419 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld16419 != 3)) {
                        goto seh_cleanup27;
                    } else {
                        goto seh_cleanup28;
                    }
seh_cleanup27:
                    ld20921 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld20921 + 1);
                    goto seh_cleanup25;
seh_cleanup28:
                    ld16920 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld16920 + 3);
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
            ld157_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld157_normal3 == 0)) {
                goto L_bb_6;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld164_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld164_normal4 != 3)) {
                goto L_bb_13_normal;
            } else {
                goto L_bb_9_normal;
            }
L_bb_9_normal:
            ld169_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld169_normal5 + 3);
            neverd_seh_normal = 1;
            goto L_bb_15_local_unwind;
L_bb_13_normal:
            ld209_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld209_normal6 + 1);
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
                ld22816 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld22816 != 6)) {
                    goto seh_cleanup35;
                } else {
                    goto seh_cleanup36;
                }
seh_cleanup35:
                ld24218 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld24218 + 1);
                goto seh_cleanup33;
seh_cleanup36:
                ld23417 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld23417 + 3);
                goto seh_cleanup_done37;
seh_cleanup_done37:;
            }
        }
L_bb_15_normal:
        ld219_normal7 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld219_normal7 == 0)) {
            goto L_bb_26;
        } else {
            goto L_bb_16_normal;
        }
L_bb_16_normal:
        ld228_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld228_normal8 != 6)) {
            goto L_bb_18_normal;
        } else {
            goto L_bb_17_normal;
        }
L_bb_17_normal:
        ld234_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld234_normal9 + 3);
        goto L_bb_26;
L_bb_18_normal:
        ld242_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld242_normal10 + 1);
        goto L_bb_26;
L_bb_15_local_unwind:
        ld219_local_unwind11 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld219_local_unwind11 == 0)) {
            goto L_bb_12;
        } else {
            goto L_bb_16_local_unwind;
        }
L_bb_16_local_unwind:
        ld228_local_unwind12 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld228_local_unwind12 != 6)) {
            goto L_bb_18_local_unwind;
        } else {
            goto L_bb_17_local_unwind;
        }
L_bb_17_local_unwind:
        ld234_local_unwind13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld234_local_unwind13 + 3);
        goto L_bb_12;
L_bb_18_local_unwind:
        ld242_local_unwind14 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld242_local_unwind14 + 1);
        goto L_bb_12;
    } __except ((int32_t)sub_403F40_seh_filter_4210716((void *)GetExceptionInformation(), &arg0_filter22, &frame0)) {
        goto L_bb_23;
    }
L_bb_12:
    return;
L_bb_23:
    ld26815 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld26815 + 1);
    goto L_bb_26;
L_bb_26:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404060, 0x404173) */
void sub_404060(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1402;
    uint32_t ld161_normal3;
    uint32_t ld168_normal4;
    uint32_t ld173_normal5;
    uint32_t ld213_normal6;
    uint32_t ld224_normal7;
    uint32_t ld233_normal8;
    uint32_t ld239_normal9;
    uint32_t ld250_normal11;
    uint32_t ld224_local_unwind12;
    uint32_t ld233_local_unwind13;
    uint32_t ld239_local_unwind14;
    uint32_t ld250_local_unwind16;
    uint32_t ld27417;
    uint32_t ld23318;
    uint32_t ld23919;
    uint32_t ld25021;
    uint32_t ld16822;
    uint32_t ld17323;
    uint32_t ld21324;
    uint32_t arg0_filter25;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[124];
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
                ld1402 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1402 + 1);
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
                    ld16822 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld16822 != 4)) {
                        goto seh_cleanup30;
                    } else {
                        goto seh_cleanup31;
                    }
seh_cleanup30:
                    ld21324 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld21324 + 1);
                    goto seh_cleanup28;
seh_cleanup31:
                    ld17323 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld17323 + 4);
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
            ld161_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld161_normal3 == 0)) {
                goto L_bb_6;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld168_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld168_normal4 != 4)) {
                goto L_bb_13_normal;
            } else {
                goto L_bb_9_normal;
            }
L_bb_9_normal:
            ld173_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld173_normal5 + 4);
            neverd_seh_normal = 1;
            goto L_bb_15_local_unwind;
L_bb_13_normal:
            ld213_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld213_normal6 + 1);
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
                ld23318 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld23318 != 8)) {
                    goto seh_cleanup38;
                } else {
                    goto seh_cleanup39;
                }
seh_cleanup38:
                ld25021 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld25021 + 1);
                goto seh_cleanup36;
seh_cleanup39:
                ld23919 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld23919 + 4);
                sub_403DA0();
                goto seh_cleanup40;
seh_cleanup40:
                goto seh_cleanup_done41;
seh_cleanup_done41:;
            }
        }
L_bb_15_normal:
        ld224_normal7 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld224_normal7 == 0)) {
            goto L_bb_24;
        } else {
            goto L_bb_16_normal;
        }
L_bb_16_normal:
        ld233_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld233_normal8 != 8)) {
            goto L_bb_18_normal;
        } else {
            goto L_bb_17_normal;
        }
L_bb_17_normal:
        ld239_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld239_normal9 + 4);
        sub_403DA0();
        goto L_bb_24;
L_bb_18_normal:
        ld250_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld250_normal11 + 1);
        goto L_bb_24;
L_bb_15_local_unwind:
        ld224_local_unwind12 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld224_local_unwind12 == 0)) {
            goto L_bb_12;
        } else {
            goto L_bb_16_local_unwind;
        }
L_bb_16_local_unwind:
        ld233_local_unwind13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld233_local_unwind13 != 8)) {
            goto L_bb_18_local_unwind;
        } else {
            goto L_bb_17_local_unwind;
        }
L_bb_17_local_unwind:
        ld239_local_unwind14 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld239_local_unwind14 + 4);
        sub_403DA0();
        goto L_bb_12;
L_bb_18_local_unwind:
        ld250_local_unwind16 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld250_local_unwind16 + 1);
        goto L_bb_12;
    } __except ((int32_t)sub_404060_seh_filter_4211009((void *)GetExceptionInformation(), &arg0_filter25, &frame0)) {
        goto L_bb_21;
    }
L_bb_12:
    return;
L_bb_21:
    ld27417 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld27417 + 1);
    goto L_bb_24;
L_bb_24:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404180, 0x40426C) */
void sub_404180(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1162;
    uint32_t ld137_normal3;
    uint32_t ld144_normal4;
    uint32_t ld149_normal5;
    uint32_t ld157_normal6;
    uint32_t ld167_normal7;
    uint32_t ld176_normal8;
    uint32_t ld182_normal9;
    uint32_t ld190_normal10;
    uint32_t ld21611;
    uint32_t ld17612;
    uint32_t ld18213;
    uint32_t ld19014;
    uint32_t ld14415;
    uint32_t ld14916;
    uint32_t ld15717;
    uint32_t arg0_filter18;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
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
                ld1162 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1162 + 1);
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
                    ld14415 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld14415 != 5)) {
                        goto seh_cleanup23;
                    } else {
                        goto seh_cleanup24;
                    }
seh_cleanup23:
                    ld15717 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld15717 + 1);
                    goto seh_cleanup21;
seh_cleanup24:
                    ld14916 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld14916 + 5);
                    goto seh_cleanup_done25;
seh_cleanup_done25:;
                }
            }
L_bb_7_normal:
            neverd_seh_normal = 0;
            ld137_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld137_normal3 == 0)) {
                goto L_bb_6;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld144_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld144_normal4 != 5)) {
                goto L_bb_10_normal;
            } else {
                goto L_bb_9_normal;
            }
L_bb_9_normal:
            ld149_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld149_normal5 + 5);
            goto L_bb_6;
L_bb_10_normal:
            ld157_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld157_normal6 + 1);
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
                ld17612 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld17612 != 10)) {
                    goto seh_cleanup31;
                } else {
                    goto seh_cleanup32;
                }
seh_cleanup31:
                ld19014 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld19014 + 1);
                goto seh_cleanup29;
seh_cleanup32:
                ld18213 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld18213 + 5);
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
        ld167_normal7 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld167_normal7 == 0)) {
            goto L_bb_25;
        } else {
            goto L_bb_13_normal;
        }
L_bb_13_normal:
        ld176_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld176_normal8 != 10)) {
            goto L_bb_15_normal;
        } else {
            goto L_bb_14_normal;
        }
L_bb_14_normal:
        ld182_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld182_normal9 + 5);
        goto L_bb_25;
L_bb_15_normal:
        ld190_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld190_normal10 + 1);
        goto L_bb_25;
    } __except ((int32_t)sub_404180_seh_filter_4211254((void *)GetExceptionInformation(), &arg0_filter18, &frame0)) {
        goto L_bb_21;
    }
L_bb_21:
    ld21611 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld21611 + 1);
    goto L_bb_25;
L_bb_25:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404270, 0x40435D) */
void sub_404270(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1192;
    uint32_t ld140_normal3;
    uint32_t ld147_normal4;
    uint32_t ld152_normal5;
    uint32_t ld160_normal6;
    uint32_t ld171_normal7;
    uint32_t ld180_normal8;
    uint32_t ld186_normal9;
    uint32_t ld197_normal11;
    uint32_t ld22112;
    uint32_t ld18013;
    uint32_t ld18614;
    uint32_t ld19716;
    uint32_t ld14717;
    uint32_t ld15218;
    uint32_t ld16019;
    uint32_t arg0_filter20;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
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
                ld1192 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1192 + 1);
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
                    ld14717 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld14717 != 6)) {
                        goto seh_cleanup25;
                    } else {
                        goto seh_cleanup26;
                    }
seh_cleanup25:
                    ld16019 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld16019 + 1);
                    goto seh_cleanup23;
seh_cleanup26:
                    ld15218 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld15218 + 6);
                    goto seh_cleanup_done27;
seh_cleanup_done27:;
                }
            }
L_bb_7_normal:
            neverd_seh_normal = 0;
            ld140_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld140_normal3 == 0)) {
                goto L_bb_6;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld147_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld147_normal4 != 6)) {
                goto L_bb_10_normal;
            } else {
                goto L_bb_9_normal;
            }
L_bb_9_normal:
            ld152_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld152_normal5 + 6);
            goto L_bb_6;
L_bb_10_normal:
            ld160_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld160_normal6 + 1);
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
                ld18013 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld18013 != 0xC)) {
                    goto seh_cleanup33;
                } else {
                    goto seh_cleanup34;
                }
seh_cleanup33:
                ld19716 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld19716 + 1);
                goto seh_cleanup31;
seh_cleanup34:
                ld18614 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld18614 + 6);
                sub_403DA0();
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
        ld171_normal7 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld171_normal7 == 0)) {
            goto L_bb_22;
        } else {
            goto L_bb_13_normal;
        }
L_bb_13_normal:
        ld180_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld180_normal8 != 0xC)) {
            goto L_bb_15_normal;
        } else {
            goto L_bb_14_normal;
        }
L_bb_14_normal:
        ld186_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld186_normal9 + 6);
        sub_403DA0();
        goto L_bb_22;
L_bb_15_normal:
        ld197_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld197_normal11 + 1);
        goto L_bb_22;
    } __except ((int32_t)sub_404270_seh_filter_4211499((void *)GetExceptionInformation(), &arg0_filter20, &frame0)) {
        goto L_bb_18;
    }
L_bb_18:
    ld22112 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld22112 + 1);
    goto L_bb_22;
L_bb_22:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404360, 0x404482) */
void sub_404360(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1402;
    uint32_t ld154_normal3;
    uint32_t ld161_normal4;
    uint32_t ld166_normal5;
    uint32_t ld174_normal6;
    uint32_t ld182_normal7;
    uint32_t ld2068;
    uint32_t ld225_normal9;
    uint32_t ld234_normal10;
    uint32_t ld240_normal11;
    uint32_t ld248_normal12;
    uint32_t ld27413;
    uint32_t ld23414;
    uint32_t ld24015;
    uint32_t ld24816;
    uint32_t ld16117;
    uint32_t ld16618;
    uint32_t ld17419;
    uint32_t ld18220;
    uint32_t arg0_filter30521;
    uint32_t arg0_filter22;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter30521 = arg0;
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
                    ld1402 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1402 + 1);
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
                        ld16117 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld16117 != 7)) {
                            goto seh_cleanup27;
                        } else {
                            goto seh_cleanup28;
                        }
seh_cleanup27:
                        ld18220 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld18220 + 10);
                        goto seh_cleanup25;
seh_cleanup28:
                        ld16618 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld16618 + 7);
                        ld17419 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld17419 + 1);
                        goto seh_cleanup_done29;
seh_cleanup_done29:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld154_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld154_normal3 == 0)) {
                    goto L_bb_16;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld161_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld161_normal4 != 7)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                ld166_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld166_normal5 + 7);
                ld174_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld174_normal6 + 1);
                goto L_bb_16;
L_bb_10_normal:
                ld182_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld182_normal7 + 10);
                goto L_bb_16;
            } __except ((int32_t)sub_404360_seh_filter_4211705((void *)GetExceptionInformation(), &arg0_filter22, &frame0)) {
                goto L_bb_13;
            }
L_bb_13:
            ld2068 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld2068 + 1);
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
                ld23414 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld23414 != 0x1C)) {
                    goto seh_cleanup35;
                } else {
                    goto seh_cleanup36;
                }
seh_cleanup35:
                ld24816 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld24816 + 1);
                goto seh_cleanup33;
seh_cleanup36:
                ld24015 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld24015 + 7);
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
        ld225_normal9 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld225_normal9 == 0)) {
            goto L_bb_30;
        } else {
            goto L_bb_18_normal;
        }
L_bb_18_normal:
        ld234_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld234_normal10 != 0x1C)) {
            goto L_bb_20_normal;
        } else {
            goto L_bb_19_normal;
        }
L_bb_19_normal:
        ld240_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld240_normal11 + 7);
        goto L_bb_30;
L_bb_20_normal:
        ld248_normal12 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld248_normal12 + 1);
        goto L_bb_30;
    } __except ((int32_t)sub_404360_seh_filter_4211788((void *)GetExceptionInformation(), &arg0_filter30521, &frame0)) {
        goto L_bb_26;
    }
L_bb_26:
    ld27413 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld27413 + 1);
    goto L_bb_30;
L_bb_30:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404490, 0x4045B3) */
void sub_404490(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1432;
    uint32_t ld157_normal3;
    uint32_t ld164_normal4;
    uint32_t ld169_normal5;
    uint32_t ld177_normal6;
    uint32_t ld185_normal7;
    uint32_t ld2098;
    uint32_t ld229_normal9;
    uint32_t ld238_normal10;
    uint32_t ld244_normal11;
    uint32_t ld255_normal13;
    uint32_t ld28014;
    uint32_t ld23815;
    uint32_t ld24416;
    uint32_t ld25518;
    uint32_t ld16419;
    uint32_t ld16920;
    uint32_t ld17721;
    uint32_t ld18522;
    uint32_t arg0_filter31123;
    uint32_t arg0_filter24;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter31123 = arg0;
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
                    ld1432 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1432 + 1);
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
                        ld16419 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld16419 != 8)) {
                            goto seh_cleanup29;
                        } else {
                            goto seh_cleanup30;
                        }
seh_cleanup29:
                        ld18522 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld18522 + 10);
                        goto seh_cleanup27;
seh_cleanup30:
                        ld16920 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld16920 + 8);
                        ld17721 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld17721 + 1);
                        goto seh_cleanup_done31;
seh_cleanup_done31:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld157_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld157_normal3 == 0)) {
                    goto L_bb_16;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld164_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld164_normal4 != 8)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                ld169_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld169_normal5 + 8);
                ld177_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld177_normal6 + 1);
                goto L_bb_16;
L_bb_10_normal:
                ld185_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld185_normal7 + 10);
                goto L_bb_16;
            } __except ((int32_t)sub_404490_seh_filter_4212009((void *)GetExceptionInformation(), &arg0_filter24, &frame0)) {
                goto L_bb_13;
            }
L_bb_13:
            ld2098 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld2098 + 1);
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
                ld23815 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld23815 != 0x20)) {
                    goto seh_cleanup37;
                } else {
                    goto seh_cleanup38;
                }
seh_cleanup37:
                ld25518 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld25518 + 1);
                goto seh_cleanup35;
seh_cleanup38:
                ld24416 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld24416 + 8);
                sub_403DA0();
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
        ld229_normal9 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld229_normal9 == 0)) {
            goto L_bb_27;
        } else {
            goto L_bb_18_normal;
        }
L_bb_18_normal:
        ld238_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld238_normal10 != 0x20)) {
            goto L_bb_20_normal;
        } else {
            goto L_bb_19_normal;
        }
L_bb_19_normal:
        ld244_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld244_normal11 + 8);
        sub_403DA0();
        goto L_bb_27;
L_bb_20_normal:
        ld255_normal13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld255_normal13 + 1);
        goto L_bb_27;
    } __except ((int32_t)sub_404490_seh_filter_4212097((void *)GetExceptionInformation(), &arg0_filter31123, &frame0)) {
        goto L_bb_23;
    }
L_bb_23:
    ld28014 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld28014 + 1);
    goto L_bb_27;
L_bb_27:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4045C0, 0x4046E1) */
void sub_4045C0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1402;
    uint32_t ld154_normal3;
    uint32_t ld161_normal4;
    uint32_t ld166_normal5;
    uint32_t ld174_normal6;
    uint32_t ld182_normal7;
    uint32_t ld2088;
    uint32_t ld227_normal9;
    uint32_t ld236_normal10;
    uint32_t ld242_normal11;
    uint32_t ld250_normal12;
    uint32_t ld27413;
    uint32_t ld23614;
    uint32_t ld24215;
    uint32_t ld25016;
    uint32_t ld16117;
    uint32_t ld16618;
    uint32_t ld17419;
    uint32_t ld18220;
    uint32_t arg0_filter30421;
    uint32_t arg0_filter22;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter30421 = arg0;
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
                    ld1402 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1402 + 1);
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
                        ld16117 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld16117 != 9)) {
                            goto seh_cleanup27;
                        } else {
                            goto seh_cleanup28;
                        }
seh_cleanup27:
                        ld18220 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld18220 + 10);
                        goto seh_cleanup25;
seh_cleanup28:
                        ld16618 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld16618 + 9);
                        ld17419 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld17419 + 1);
                        goto seh_cleanup_done29;
seh_cleanup_done29:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld154_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld154_normal3 == 0)) {
                    goto L_bb_18;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld161_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld161_normal4 != 9)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                ld166_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld166_normal5 + 9);
                ld174_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld174_normal6 + 1);
                goto L_bb_18;
L_bb_10_normal:
                ld182_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld182_normal7 + 10);
                goto L_bb_18;
            } __except ((int32_t)sub_4045C0_seh_filter_4212313((void *)GetExceptionInformation(), &arg0_filter22, &frame0)) {
                goto L_bb_15;
            }
L_bb_15:
            ld2088 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld2088 + 1);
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
                ld23614 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld23614 != 0x24)) {
                    goto seh_cleanup35;
                } else {
                    goto seh_cleanup36;
                }
seh_cleanup35:
                ld25016 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld25016 + 1);
                goto seh_cleanup33;
seh_cleanup36:
                ld24215 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld24215 + 9);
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
        ld227_normal9 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld227_normal9 == 0)) {
            goto L_bb_29;
        } else {
            goto L_bb_20_normal;
        }
L_bb_20_normal:
        ld236_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld236_normal10 != 0x24)) {
            goto L_bb_22_normal;
        } else {
            goto L_bb_21_normal;
        }
L_bb_21_normal:
        ld242_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld242_normal11 + 9);
        goto L_bb_29;
L_bb_22_normal:
        ld250_normal12 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld250_normal12 + 1);
        goto L_bb_29;
    } __except ((int32_t)sub_4045C0_seh_filter_4212399((void *)GetExceptionInformation(), &arg0_filter30421, &frame0)) {
        goto L_bb_25;
    }
L_bb_25:
    ld27413 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld27413 + 1);
    goto L_bb_29;
L_bb_29:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4046F0, 0x404813) */
void sub_4046F0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1484;
    uint32_t ld164_normal5;
    uint32_t ld171_normal6;
    uint32_t ld176_normal7;
    uint32_t ld187_normal9;
    uint32_t ld195_normal10;
    uint32_t ld21911;
    uint32_t ld239_normal12;
    uint32_t ld248_normal13;
    uint32_t ld254_normal14;
    uint32_t ld262_normal15;
    uint32_t ld28716;
    uint32_t ld24817;
    uint32_t ld25418;
    uint32_t ld26219;
    uint32_t ld17120;
    uint32_t ld17621;
    uint32_t ld18723;
    uint32_t ld19524;
    uint32_t arg0_filter32325;
    uint32_t arg0_filter26;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter32325 = arg0;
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
                    ld1484 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1484 + 1);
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
                        ld17120 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld17120 != 10)) {
                            goto seh_cleanup31;
                        } else {
                            goto seh_cleanup32;
                        }
seh_cleanup31:
                        ld19524 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld19524 + 10);
                        goto seh_cleanup29;
seh_cleanup32:
                        ld17621 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld17621 + 10);
                        sub_403DA0();
                        goto seh_cleanup33;
seh_cleanup33:
                        ld18723 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld18723 + 1);
                        goto seh_cleanup_done34;
seh_cleanup_done34:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld164_normal5 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld164_normal5 == 0)) {
                    goto L_bb_16;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld171_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld171_normal6 != 10)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                ld176_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld176_normal7 + 10);
                sub_403DA0();
                goto L_bb_9_normal_seh_cont;
L_bb_9_normal_seh_cont:
                ld187_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld187_normal9 + 1);
                goto L_bb_16;
L_bb_10_normal:
                ld195_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld195_normal10 + 10);
                goto L_bb_16;
            } __except ((int32_t)sub_4046F0_seh_filter_4212622((void *)GetExceptionInformation(), &arg0_filter26, &frame0)) {
                goto L_bb_13;
            }
L_bb_13:
            ld21911 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld21911 + 1);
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
                ld24817 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld24817 != 0x28)) {
                    goto seh_cleanup40;
                } else {
                    goto seh_cleanup41;
                }
seh_cleanup40:
                ld26219 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld26219 + 1);
                goto seh_cleanup38;
seh_cleanup41:
                ld25418 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld25418 + 10);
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
        ld239_normal12 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld239_normal12 == 0)) {
            goto L_bb_27;
        } else {
            goto L_bb_18_normal;
        }
L_bb_18_normal:
        ld248_normal13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld248_normal13 != 0x28)) {
            goto L_bb_20_normal;
        } else {
            goto L_bb_19_normal;
        }
L_bb_19_normal:
        ld254_normal14 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld254_normal14 + 10);
        goto L_bb_27;
L_bb_20_normal:
        ld262_normal15 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld262_normal15 + 1);
        goto L_bb_27;
    } __except ((int32_t)sub_4046F0_seh_filter_4212705((void *)GetExceptionInformation(), &arg0_filter32325, &frame0)) {
        goto L_bb_23;
    }
L_bb_23:
    ld28716 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld28716 + 1);
    goto L_bb_27;
L_bb_27:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404820, 0x404CB7) */
uint32_t sub_404820() {
    uint32_t v0;
    uint32_t call1;
    uint32_t call3913;
    uint32_t ld4024;
    uint32_t call4145;
    uint32_t call4206;
    uint32_t call4277;
    uint32_t call4569;
    uint32_t ld46710;
    uint32_t call48111;
    uint32_t call48712;
    uint32_t call49413;
    uint32_t call52315;
    uint32_t ld53416;
    uint32_t call54817;
    uint32_t call55418;
    uint32_t call56119;
    uint32_t call59021;
    uint32_t ld60122;
    uint32_t call61523;
    uint32_t call62124;
    uint32_t call62825;
    uint32_t call65727;
    uint32_t ld66828;
    uint32_t call68229;
    uint32_t call68830;
    uint32_t call69531;
    uint32_t call72433;
    uint32_t ld73534;
    uint32_t call74935;
    uint32_t call75536;
    uint32_t call76237;
    uint32_t call79139;
    uint32_t ld80240;
    uint32_t call81641;
    uint32_t call82242;
    uint32_t call82943;
    uint32_t call85845;
    uint32_t ld86946;
    uint32_t call88347;
    uint32_t call88948;
    uint32_t call89649;
    uint32_t call92551;
    uint32_t ld93652;
    uint32_t call95053;
    uint32_t call95654;
    uint32_t call96355;
    uint32_t call99257;
    uint32_t ld100358;
    uint32_t call101759;
    uint32_t call104860;
    _Alignas(16) struct {
        uint8_t gap0[8];
        uint32_t var_m38;
        uint32_t var_m34;
        uint8_t gap10[16];
        uint32_t var_m20;
        uint8_t gap24[124];
    } frame0;

L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = (uint32_t)((uint64_t)(uintptr_t)(((char*)&frame0 + 64)));
    goto L_bb_1;
L_bb_1:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75E4U);
    call1 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75E4U));
    frame0.var_m20 = 0;
    goto L_bb_2;
L_bb_2:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403DC0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_6;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_4;
    }
L_bb_4:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U);
    call3913 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_6;
L_bb_6:
    ld4024 = frame0.var_m20;
    if (((unsigned)ld4024 == 2)) {
        goto L_bb_8;
    } else {
        goto L_bb_7;
    }
L_bb_7:
    frame0.var_m34 = ld4024;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call4145 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_9;
L_bb_8:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call4206 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_9;
L_bb_9:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call4277 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
    frame0.var_m20 = 0;
    goto L_bb_10;
L_bb_10:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403E80((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_14;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_12;
    }
L_bb_12:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U);
    call4569 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_14;
L_bb_14:
    ld46710 = frame0.var_m20;
    if (((unsigned)ld46710 == 2)) {
        goto L_bb_16;
    } else {
        goto L_bb_15;
    }
L_bb_15:
    frame0.var_m34 = ld46710;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call48111 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_17;
L_bb_16:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call48712 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_17;
L_bb_17:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x761CU);
    call49413 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x761CU));
    frame0.var_m20 = 0;
    goto L_bb_18;
L_bb_18:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403F40((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_22;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_20;
    }
L_bb_20:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U);
    call52315 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_22;
L_bb_22:
    ld53416 = frame0.var_m20;
    if (((unsigned)ld53416 == 9)) {
        goto L_bb_24;
    } else {
        goto L_bb_23;
    }
L_bb_23:
    frame0.var_m34 = ld53416;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call54817 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_25;
L_bb_24:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call55418 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_25;
L_bb_25:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x762CU);
    call56119 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x762CU));
    frame0.var_m20 = 0;
    goto L_bb_26;
L_bb_26:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404060((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_30;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_28;
    }
L_bb_28:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U);
    call59021 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_30;
L_bb_30:
    ld60122 = frame0.var_m20;
    if (((unsigned)ld60122 == 0xC)) {
        goto L_bb_32;
    } else {
        goto L_bb_31;
    }
L_bb_31:
    frame0.var_m34 = ld60122;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call61523 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_33;
L_bb_32:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call62124 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_33;
L_bb_33:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x763CU);
    call62825 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x763CU));
    frame0.var_m20 = 0;
    goto L_bb_34;
L_bb_34:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404180((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_38;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_36;
    }
L_bb_36:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U);
    call65727 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_38;
L_bb_38:
    ld66828 = frame0.var_m20;
    if (((unsigned)ld66828 == 0xF)) {
        goto L_bb_40;
    } else {
        goto L_bb_39;
    }
L_bb_39:
    frame0.var_m34 = ld66828;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call68229 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_41;
L_bb_40:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call68830 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_41;
L_bb_41:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x764CU);
    call69531 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x764CU));
    frame0.var_m20 = 0;
    goto L_bb_42;
L_bb_42:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404270((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_46;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_44;
    }
L_bb_44:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U);
    call72433 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_46;
L_bb_46:
    ld73534 = frame0.var_m20;
    if (((unsigned)ld73534 == 0x12)) {
        goto L_bb_48;
    } else {
        goto L_bb_47;
    }
L_bb_47:
    frame0.var_m34 = ld73534;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call74935 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_49;
L_bb_48:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call75536 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_49;
L_bb_49:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x765CU);
    call76237 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x765CU));
    frame0.var_m20 = 0;
    goto L_bb_50;
L_bb_50:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404360((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_54;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_52;
    }
L_bb_52:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U);
    call79139 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_54;
L_bb_54:
    ld80240 = frame0.var_m20;
    if (((unsigned)ld80240 == 0x23)) {
        goto L_bb_56;
    } else {
        goto L_bb_55;
    }
L_bb_55:
    frame0.var_m34 = ld80240;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call81641 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_57;
L_bb_56:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call82242 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_57;
L_bb_57:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x766CU);
    call82943 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x766CU));
    frame0.var_m20 = 0;
    goto L_bb_58;
L_bb_58:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404490((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_62;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_60;
    }
L_bb_60:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U);
    call85845 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_62;
L_bb_62:
    ld86946 = frame0.var_m20;
    if (((unsigned)ld86946 == 0x28)) {
        goto L_bb_64;
    } else {
        goto L_bb_63;
    }
L_bb_63:
    frame0.var_m34 = ld86946;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call88347 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_65;
L_bb_64:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call88948 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_65;
L_bb_65:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x767CU);
    call89649 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x767CU));
    frame0.var_m20 = 0;
    goto L_bb_66;
L_bb_66:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_4045C0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_70;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_68;
    }
L_bb_68:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U);
    call92551 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_70;
L_bb_70:
    ld93652 = frame0.var_m20;
    if (((unsigned)ld93652 == 0x2D)) {
        goto L_bb_72;
    } else {
        goto L_bb_71;
    }
L_bb_71:
    frame0.var_m34 = ld93652;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call95053 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_73;
L_bb_72:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call95654 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_73;
L_bb_73:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x768CU);
    call96355 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x768CU));
    frame0.var_m20 = 0;
    goto L_bb_74;
L_bb_74:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_4046F0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_78;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_76;
    }
L_bb_76:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U);
    call99257 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_78;
L_bb_78:
    ld100358 = frame0.var_m20;
    if (((unsigned)ld100358 == 0x32)) {
        goto L_bb_81;
    } else {
        goto L_bb_79;
    }
L_bb_79:
    frame0.var_m34 = ld100358;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call101759 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_80;
L_bb_80:
    return call101759;
L_bb_81:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call104860 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_82;
L_bb_82:
    return call104860;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404CC0, 0x404F50) */
uint32_t sub_404CC0() {
    uint32_t call7;
    uint32_t ld2869;
    uint32_t add30010;
    uint32_t ECX_6_011;
    uint32_t sel0;
    uint32_t call31412;
    uint32_t call32013;
    uint32_t call32314;
    uint32_t sel3291;
    uint32_t call33715;
    uint32_t call34316;
    uint32_t sel3732;
    uint32_t call38118;
    uint32_t call38719;
    uint32_t call40520;
    uint32_t sel4193;
    uint32_t call42721;
    uint32_t call43322;
    uint32_t call43623;
    uint32_t sel4434;
    uint32_t call45124;
    void* memptr45625;
    uint32_t call45726;
    uint32_t sub46827;
    uint32_t sel4895;
    uint32_t call49729;
    uint32_t call50330;
    uint32_t call52131;
    uint32_t sel5376;
    uint32_t call54432;
    uint32_t call55033;
    uint32_t ld57835;
    uint32_t call59136;
    uint32_t call59737;
    uint32_t call60338;
    uint32_t call60939;
    uint32_t call61540;
    uint32_t ld64342;
    uint32_t call65743;
    uint32_t call66344;
    uint32_t call66945;
    uint32_t call67546;
    uint32_t call68147;
    uint32_t call69948;
    uint32_t ld70949;
    uint32_t call72450;
    uint32_t call75551;
    _Alignas(16) struct {
        uint32_t var_m70;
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
        uint8_t gap40[16];
        uint64_t var_m20;
        uint8_t gap58[120];
    } frame0;

    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C8U);
    call7 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C8U));
    *(uint32_t *)&frame0.var_m20 = 0;
L_seh_try_begin_0_0:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404F50((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
L_seh_try_end_0_1:
    } __except ((int32_t)sub_404CC0_seh_filter_4214056((void *)GetExceptionInformation(), &frame0.var_m70)) {
L_bb_5:
        add30010 = *(uint32_t *)&frame0.var_m20 + 1;
        *(uint32_t *)&frame0.var_m20 += 1;
        ECX_6_011 = add30010;
        goto L_bb_6;
    }
    ld2869 = *(uint32_t *)&frame0.var_m20;
    ECX_6_011 = ld2869;
    goto L_bb_6;
L_bb_6:
    sel0 = ((unsigned)ECX_6_011 != 3) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U);
    frame0.var_m34 = sel0;
    call31412 = sub_403D80(sel0);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U);
    call32013 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U));
    call32314 = sub_405010();
    sel3291 = ((unsigned)call32314 != 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U);
    frame0.var_m3C = sel3291;
    call33715 = sub_403D80(sel3291);
    frame0.var_m40 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    call34316 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m44 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4050F0((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel3732 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 1) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
    frame0.var_m48 = sel3732;
    call38118 = sub_403D80(sel3732);
    frame0.var_m4C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7714U);
    call38719 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7714U));
    *(uint32_t *)&frame0.var_m20 = 1;
    frame0.var_m50 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call40520 = sub_405870((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel4193 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
    frame0.var_m54 = sel4193;
    call42721 = sub_403D80(sel4193);
    frame0.var_m58 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7724U);
    call43322 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7724U));
    call43623 = sub_405180();
    sel4434 = ((unsigned)call43623 != 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U);
    frame0.var_m5C = sel4434;
    call45124 = sub_403D80(sel4434);
    memptr45625 = (void*)(uint32_t)(uintptr_t)(&frame0.var_m60);
    frame0.var_m60 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7734U);
    call45726 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7734U));
    *(uint32_t *)&frame0.var_m20 = 0;
    sub46827 = (uint32_t)(uintptr_t)(&frame0.var_m60) - 4;
    frame0.var_m64 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405280((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel4895 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 2) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
    frame0.var_m68 = sel4895;
    call49729 = sub_403D80(sel4895);
    frame0.var_m6C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7744U);
    call50330 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7744U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m70 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call52131 = sub_405350((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel5376 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 7) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
    frame0.var_m34 = sel5376;
    call54432 = sub_403D80(sel5376);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7754U);
    call55033 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7754U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4054E0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld57835 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld57835 == 4) {
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U);
        call59737 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U));
        goto L_bb_9;
    }
    frame0.var_m34 = ld57835;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7764U);
    call59136 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7764U));
L_bb_9:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7770U);
    call60338 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7770U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU);
    call60939 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU));
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7780U);
    call61540 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7780U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m40 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405610((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld64342 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld64342 == 6) {
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U);
        call66344 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U));
        goto L_bb_12;
    }
    frame0.var_m34 = ld64342;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7764U);
    call65743 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7764U));
L_bb_12:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7790U);
    call66945 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7790U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU);
    call67546 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU));
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A0U);
    call68147 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A0U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m40 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call69948 = sub_405990((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld70949 = *(uint32_t *)&frame0.var_m20;
    if (ld70949) {
        frame0.var_m34 = ld70949;
        frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7764U);
        call72450 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7764U));
        return call72450;
    }
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U);
    call75551 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U));
L_bb_16:
    return call75551;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404F50, 0x40500B) */
void sub_404F50(uint32_t arg0, uint32_t arg1) {
    uint32_t ld742;
    uint32_t ld90_normal4;
    uint32_t ld908;
    uint32_t arg0_filter9;
    _Alignas(16) struct {
        uint32_t var_m30;
        uint8_t gap4[124];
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
                ld742 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld742 + 1);
                neverd_seh_normal = 1;
                goto L_bb_7_normal;
            } __finally {
                if (!neverd_seh_normal) {
                    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x769CU);
                    sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x769CU));
                    ld908 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld908 + 1);
                }
            }
L_bb_7_normal:
            neverd_seh_normal = 0;
            frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x769CU);
            sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x769CU));
            goto L_bb_7_normal_seh_cont;
L_bb_7_normal_seh_cont:
            ld90_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld90_normal4 + 1);
            neverd_seh_normal = 1;
            goto L_bb_8_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ACU);
                sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ACU));
            }
        }
L_bb_8_normal:
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ACU);
        sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ACU));
        goto L_bb_13;
    } __except ((int32_t)sub_404F50_seh_filter_4214746((void *)GetExceptionInformation(), &arg0_filter9, &frame0.var_m30)) {
        goto L_bb_13;
    }
L_bb_13:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405010, 0x4050ED) */
uint32_t sub_405010() {
    uint32_t EAX_6_00;
    uint32_t ld1001;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_1;
L_bb_1:
    { uint32_t image_bits2 = 1;
        for (unsigned image_byte3 = 0; image_byte3 < 4; ++image_byte3)
            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte3] = ((const uint8_t*)&image_bits2)[image_byte3];
    }
    goto L_seh_try_begin_0_0;
L_seh_try_begin_0_0:
    EAX_6_00 = 1;
    goto L_bb_2;
L_bb_2:
    neverd_seh_normal = 0;
    __try {
        if (((unsigned)EAX_6_00 == 0)) {
            neverd_seh_normal = 1;
            goto L_bb_18_normal;
        } else {
            goto L_bb_4;
        }
L_bb_4:
        __try {
            if (((unsigned)EAX_6_00 != 10)) {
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
                        ((volatile uint8_t*)(unk_400000 + 37072))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
                }
            }
        }
L_bb_13_local_unwind:
        neverd_seh_normal = 0;
        { uint32_t image_bits4 = 0;
            for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
                ((volatile uint8_t*)(unk_400000 + 37072))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
        }
        neverd_seh_normal = 1;
        goto L_bb_18_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits17 = 10;
                for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
            }
        }
    }
L_bb_18_local_unwind:
    { uint32_t image_bits6 = 10;
        for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
    }
    goto L_bb_7;
L_bb_7:
    return 1;
L_bb_8:
    neverd_seh_normal = 0;
    __try {
        __try {
            if (((unsigned)EAX_6_00 != 1)) {
                neverd_seh_normal = 1;
                goto L_bb_13_normal;
            } else {
                neverd_seh_normal = 1;
                goto L_bb_13_local_unwind138;
            }
        } __finally {
            if (!neverd_seh_normal) {
                { uint32_t image_bits19 = 0;
                    for (unsigned image_byte20 = 0; image_byte20 < 4; ++image_byte20)
                        ((volatile uint8_t*)(unk_400000 + 37072))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
                }
            }
        }
L_bb_13_local_unwind138:
        neverd_seh_normal = 0;
        { uint32_t image_bits8 = 0;
            for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
                ((volatile uint8_t*)(unk_400000 + 37072))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
        }
        goto L_bb_10;
L_bb_10:
        ld1001 = 0;
        for (unsigned image_byte10 = 0; image_byte10 < 4; ++image_byte10)
            ((uint8_t*)&ld1001)[image_byte10] = ((volatile uint8_t*)(unk_400000 + 37072))[image_byte10];
        EAX_6_00 = ld1001;
        neverd_seh_normal = 1;
        goto L_bb_2;
L_bb_13_normal:
        neverd_seh_normal = 0;
        { uint32_t image_bits11 = 0;
            for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
                ((volatile uint8_t*)(unk_400000 + 37072))[image_byte12] = ((const uint8_t*)&image_bits11)[image_byte12];
        }
        goto L_bb_12_finally_after;
L_bb_12_finally_after:
        EAX_6_00 = 0;
        neverd_seh_normal = 1;
        goto L_bb_2;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits21 = 10;
                for (unsigned image_byte22 = 0; image_byte22 < 4; ++image_byte22)
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
            }
        }
    }
L_bb_18_normal:
    { uint32_t image_bits13 = 10;
        for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
    }
    goto L_bb_17;
L_bb_17:
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4050F0, 0x405176) */
void sub_4050F0(uint32_t arg0) {
    uint32_t ld370;
    uint32_t ld471;
    uint32_t ld88_normal2;
    uint32_t ld883;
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
    goto L_bb_0;
L_bb_0:
    ld370 = 0;
    for (unsigned image_byte4 = 0; image_byte4 < 4; ++image_byte4)
        ((uint8_t*)&ld370)[image_byte4] = ((volatile uint8_t*)(unk_400000 + 36864))[image_byte4];
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        frame0->var_m20 = 0;
        goto L_bb_3;
L_bb_3:
        __try {
            ld471 = *((uint32_t volatile*)(&frame0->var_m20));
            *(volatile uint8_t*)((void*)(uint64_t)((uint32_t)(ld471))) = (uint8_t)(ld471);
            frame0->var_m8 = ld471;
            neverd_seh_normal = 1;
            goto L_bb_10_normal;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_10_normal;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld883 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld883 + 1);
        }
    }
L_bb_10_normal:
    ld88_normal2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld88_normal2 + 1);
    goto L_bb_9;
L_bb_9:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405180, 0x405272) */
uint32_t sub_405180() {
    uint32_t EAX_6_00;
    uint32_t ld1031;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_1;
L_bb_1:
    { uint32_t image_bits2 = 1;
        for (unsigned image_byte3 = 0; image_byte3 < 4; ++image_byte3)
            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte3] = ((const uint8_t*)&image_bits2)[image_byte3];
    }
    goto L_bb_2;
L_bb_2:
    neverd_seh_normal = 0;
    __try {
        __try {
            EAX_6_00 = 1;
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
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
            }
        }
    }
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            if (((unsigned)EAX_6_00 == 0)) {
                neverd_seh_normal = 1;
                goto L_bb_22_normal;
            } else {
                goto L_bb_5;
            }
L_bb_5:
            __try {
                if (((unsigned)EAX_6_00 != 10)) {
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
                            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
                    }
                }
            }
L_bb_14_local_unwind:
            neverd_seh_normal = 0;
            { uint32_t image_bits4 = 0;
                for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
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
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
            }
        }
    }
L_bb_22_local_unwind:
    { uint32_t image_bits6 = 10;
        for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
    }
    goto L_bb_8;
L_bb_8:
    return 1;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                if (((unsigned)EAX_6_00 != 1)) {
                    neverd_seh_normal = 1;
                    goto L_bb_14_normal;
                } else {
                    neverd_seh_normal = 1;
                    goto L_bb_14_local_unwind146;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    { uint32_t image_bits21 = 0;
                        for (unsigned image_byte22 = 0; image_byte22 < 4; ++image_byte22)
                            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
                    }
                }
            }
L_bb_14_local_unwind146:
            neverd_seh_normal = 0;
            { uint32_t image_bits8 = 0;
                for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
            }
            goto L_bb_11;
L_bb_11:
            ld1031 = 0;
            for (unsigned image_byte10 = 0; image_byte10 < 4; ++image_byte10)
                ((uint8_t*)&ld1031)[image_byte10] = ((volatile uint8_t*)(unk_400000 + 37072))[image_byte10];
            EAX_6_00 = ld1031;
            neverd_seh_normal = 1;
            goto L_bb_3;
L_bb_14_normal:
            neverd_seh_normal = 0;
            { uint32_t image_bits11 = 0;
                for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte12] = ((const uint8_t*)&image_bits11)[image_byte12];
            }
            goto L_bb_13_finally_after;
L_bb_13_finally_after:
            EAX_6_00 = 0;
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
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
            }
        }
    }
L_bb_22_normal:
    { uint32_t image_bits13 = 10;
        for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
    }
    goto L_bb_21;
L_bb_21:
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405280, 0x405346) */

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
void sub_405280(uint32_t arg0) {
    uint32_t ld870;
    uint32_t ld122_local_unwind1;
    uint32_t ld169_local_unwind2;
    uint32_t ld169_normal3;
    uint32_t ld1694;
    uint32_t ld1225;
    struct __neverd_frame0 {
        uint8_t gap0[32];
        uint32_t var_m20;
        uint8_t gap24[124];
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
            ld870 = *((uint32_t volatile*)(((void*)0)));
            *(uint32_t*)((void*)0) = (ld870 + 1);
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
                ld1225 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld1225 + 1);
            }
        }
L_bb_10_local_unwind:
        neverd_seh_normal = 0;
        ld122_local_unwind1 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld122_local_unwind1 + 1);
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
            ld1694 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld1694 + 1);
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
    ld169_local_unwind2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld169_local_unwind2 + 1);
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
            ld1694 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld1694 + 1);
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
    ld169_normal3 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld169_normal3 + 1);
    goto L_bb_13;
L_bb_13:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405350, 0x4054D8) */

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
uint32_t sub_405350(uint32_t arg0) {
    uint32_t ESI_1_00;
    uint32_t EAX_6_01;
    uint32_t ld192_local_unwind2;
    uint32_t ld196_local_unwind3;
    uint32_t ld205_local_unwind4;
    uint32_t ld238_local_unwind5;
    uint32_t ld242_local_unwind6;
    uint32_t ld251_local_unwind7;
    uint32_t ld286_local_unwind8;
    uint32_t ld1589;
    uint32_t ld16810;
    uint32_t ESI_5_011;
    uint32_t ld17112;
    uint32_t ld192_local_unwind32013;
    uint32_t ld196_local_unwind32614;
    uint32_t ld205_local_unwind33915;
    uint32_t ld18016;
    uint32_t ld192_normal17;
    uint32_t ld196_normal18;
    uint32_t ld205_normal19;
    uint32_t ld18620;
    uint32_t ld21621;
    uint32_t ld22522;
    uint32_t ESI_8_023;
    uint32_t ld238_normal24;
    uint32_t ld242_normal25;
    uint32_t ld251_normal26;
    uint32_t ld26127;
    uint32_t ESI_11_028;
    uint32_t ld27129;
    uint32_t ld286_normal30;
    uint32_t ld28631;
    uint32_t ld23832;
    uint32_t ld24233;
    uint32_t ld25134;
    uint32_t ld19235;
    uint32_t ld19636;
    uint32_t ld20537;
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
    { uint32_t image_bits38 = 1;
        for (unsigned image_byte39 = 0; image_byte39 < 4; ++image_byte39)
            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte39] = ((const uint8_t*)&image_bits38)[image_byte39];
    }
    goto L_bb_4;
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                ESI_1_00 = arg0;
                EAX_6_01 = 1;
                neverd_seh_normal = 1;
                goto L_bb_5;
            } __finally {
                if (!neverd_seh_normal) {
                    ld23832 = frame0->var_m20;
                    { uint32_t image_bits53 = 10;
                        for (unsigned image_byte54 = 0; image_byte54 < 4; ++image_byte54)
                            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte54] = ((const uint8_t*)&image_bits53)[image_byte54];
                    }
                    ld24233 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld24233 + 1);
                    ld25134 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld23832)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld23832))) = (ld25134 + 1);
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld28631 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld28631 + 1);
        }
    }
L_bb_5:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                if (((unsigned)EAX_6_01 == 0)) {
                    neverd_seh_normal = 1;
                    goto L_bb_5_phi_bb_28;
                } else {
                    goto L_bb_8;
                }
L_bb_8:
                __try {
                    __try {
                        if (((unsigned)EAX_6_01 != 10)) {
                            neverd_seh_normal = 1;
                            goto L_bb_14;
                        } else {
                            neverd_seh_normal = 1;
                            goto L_bb_24_local_unwind;
                        }
                    } __finally {
                        if (!neverd_seh_normal) {
                            ld19235 = frame0->var_m20;
                            { uint32_t image_bits55 = 0;
                                for (unsigned image_byte56 = 0; image_byte56 < 4; ++image_byte56)
                                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte56] = ((const uint8_t*)&image_bits55)[image_byte56];
                            }
                            ld19636 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld19636 + 1);
                            ld20537 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld19235)));
                            *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld19235))) = (ld20537 + 1);
                        }
                    }
L_bb_24_local_unwind:
                    neverd_seh_normal = 0;
                    ld192_local_unwind2 = *((uint32_t volatile*)(&frame0->var_m20));
                    { uint32_t image_bits40 = 0;
                        for (unsigned image_byte41 = 0; image_byte41 < 4; ++image_byte41)
                            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte41] = ((const uint8_t*)&image_bits40)[image_byte41];
                    }
                    ld196_local_unwind3 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld196_local_unwind3 + 1);
                    ld205_local_unwind4 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld192_local_unwind2))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld192_local_unwind2)) = (ld205_local_unwind4 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_30_local_unwind;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_26;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    ld23832 = frame0->var_m20;
                    { uint32_t image_bits57 = 10;
                        for (unsigned image_byte58 = 0; image_byte58 < 4; ++image_byte58)
                            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte58] = ((const uint8_t*)&image_bits57)[image_byte58];
                    }
                    ld24233 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld24233 + 1);
                    ld25134 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld23832)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld23832))) = (ld25134 + 1);
                }
            }
L_bb_30_local_unwind:
            neverd_seh_normal = 0;
            ld238_local_unwind5 = *((uint32_t volatile*)(&frame0->var_m20));
            { uint32_t image_bits42 = 10;
                for (unsigned image_byte43 = 0; image_byte43 < 4; ++image_byte43)
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte43] = ((const uint8_t*)&image_bits42)[image_byte43];
            }
            ld242_local_unwind6 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld242_local_unwind6 + 1);
            ld251_local_unwind7 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld238_local_unwind5))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld238_local_unwind5)) = (ld251_local_unwind7 + 1);
            neverd_seh_normal = 1;
            goto L_bb_36_local_unwind;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld28631 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld28631 + 1);
        }
    }
L_bb_36_local_unwind:
    ld286_local_unwind8 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld286_local_unwind8 + 1);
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
                            ld1589 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_1_00))));
                            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_1_00)) = (ld1589 + 1);
                            goto L_seh_try_end_5_1;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            goto L_bb_17;
                        }
L_bb_17:
                        ld16810 = *((uint32_t volatile*)(&frame0->var_m20));
                        ESI_5_011 = arg0;
                        goto L_bb_18;
L_seh_try_end_5_1:
                        __try {
                            ESI_5_011 = ESI_1_00;
                            goto L_bb_18;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            goto L_bb_17;
                        }
L_bb_18:
                        ld17112 = 0;
                        for (unsigned image_byte44 = 0; image_byte44 < 4; ++image_byte44)
                            ((uint8_t*)&ld17112)[image_byte44] = ((volatile uint8_t*)(unk_400000 + 37072))[image_byte44];
                        if (((unsigned)ld17112 != 1)) {
                            neverd_seh_normal = 1;
                            goto L_bb_24_normal;
                        } else {
                            neverd_seh_normal = 1;
                            goto L_bb_24_local_unwind311;
                        }
                    } __finally {
                        if (!neverd_seh_normal) {
                            ld19235 = frame0->var_m20;
                            { uint32_t image_bits59 = 0;
                                for (unsigned image_byte60 = 0; image_byte60 < 4; ++image_byte60)
                                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte60] = ((const uint8_t*)&image_bits59)[image_byte60];
                            }
                            ld19636 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld19636 + 1);
                            ld20537 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld19235)));
                            *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld19235))) = (ld20537 + 1);
                        }
                    }
L_bb_24_local_unwind311:
                    neverd_seh_normal = 0;
                    ld192_local_unwind32013 = *((uint32_t volatile*)(&frame0->var_m20));
                    { uint32_t image_bits45 = 0;
                        for (unsigned image_byte46 = 0; image_byte46 < 4; ++image_byte46)
                            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte46] = ((const uint8_t*)&image_bits45)[image_byte46];
                    }
                    ld196_local_unwind32614 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld196_local_unwind32614 + 1);
                    ld205_local_unwind33915 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld192_local_unwind32013))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld192_local_unwind32013)) = (ld205_local_unwind33915 + 1);
                    goto L_bb_20;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_26;
                }
L_bb_20:
                ld18016 = 0;
                for (unsigned image_byte47 = 0; image_byte47 < 4; ++image_byte47)
                    ((uint8_t*)&ld18016)[image_byte47] = ((volatile uint8_t*)(unk_400000 + 37072))[image_byte47];
                ESI_1_00 = ESI_5_011;
                EAX_6_01 = ld18016;
                neverd_seh_normal = 1;
                goto L_bb_5;
L_bb_24_normal:
                neverd_seh_normal = 0;
                __try {
                    ld192_normal17 = *((uint32_t volatile*)(&frame0->var_m20));
                    { uint32_t image_bits48 = 0;
                        for (unsigned image_byte49 = 0; image_byte49 < 4; ++image_byte49)
                            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte49] = ((const uint8_t*)&image_bits48)[image_byte49];
                    }
                    ld196_normal18 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld196_normal18 + 1);
                    ld205_normal19 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld192_normal17))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld192_normal17)) = (ld205_normal19 + 1);
                    goto L_bb_23;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_26;
                }
L_bb_23:
                ld18620 = 0;
                for (unsigned image_byte50 = 0; image_byte50 < 4; ++image_byte50)
                    ((uint8_t*)&ld18620)[image_byte50] = ((volatile uint8_t*)(unk_400000 + 37072))[image_byte50];
                ESI_1_00 = ESI_5_011;
                EAX_6_01 = ld18620;
                neverd_seh_normal = 1;
                goto L_bb_5;
            } __finally {
                if (!neverd_seh_normal) {
                    ld23832 = frame0->var_m20;
                    { uint32_t image_bits61 = 10;
                        for (unsigned image_byte62 = 0; image_byte62 < 4; ++image_byte62)
                            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte62] = ((const uint8_t*)&image_bits61)[image_byte62];
                    }
                    ld24233 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld24233 + 1);
                    ld25134 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld23832)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld23832))) = (ld25134 + 1);
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld28631 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld28631 + 1);
        }
    }
L_bb_26:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                ld21621 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld21621 + 1);
                goto L_bb_27;
L_bb_27:
                ld22522 = *((uint32_t volatile*)(&frame0->var_m20));
                ESI_8_023 = arg0;
                neverd_seh_normal = 1;
                goto L_bb_30_normal;
            } __finally {
                if (!neverd_seh_normal) {
                    ld23832 = frame0->var_m20;
                    { uint32_t image_bits63 = 10;
                        for (unsigned image_byte64 = 0; image_byte64 < 4; ++image_byte64)
                            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte64] = ((const uint8_t*)&image_bits63)[image_byte64];
                    }
                    ld24233 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld24233 + 1);
                    ld25134 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld23832)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld23832))) = (ld25134 + 1);
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld28631 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld28631 + 1);
        }
    }
L_bb_5_phi_bb_28:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                ESI_8_023 = ESI_1_00;
                neverd_seh_normal = 1;
                goto L_bb_30_normal;
            } __finally {
                if (!neverd_seh_normal) {
                    ld23832 = frame0->var_m20;
                    { uint32_t image_bits65 = 10;
                        for (unsigned image_byte66 = 0; image_byte66 < 4; ++image_byte66)
                            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte66] = ((const uint8_t*)&image_bits65)[image_byte66];
                    }
                    ld24233 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld24233 + 1);
                    ld25134 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld23832)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld23832))) = (ld25134 + 1);
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld28631 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld28631 + 1);
        }
    }
L_bb_30_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld238_normal24 = *((uint32_t volatile*)(&frame0->var_m20));
            { uint32_t image_bits51 = 10;
                for (unsigned image_byte52 = 0; image_byte52 < 4; ++image_byte52)
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte52] = ((const uint8_t*)&image_bits51)[image_byte52];
            }
            ld242_normal25 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld242_normal25 + 1);
            ld251_normal26 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld238_normal24))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld238_normal24)) = (ld251_normal26 + 1);
            neverd_seh_normal = 1;
            goto L_seh_try_end_1_8;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld28631 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld28631 + 1);
        }
    }
L_bb_32:
    neverd_seh_normal = 0;
    __try {
        ld26127 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld26127 + 1);
        ESI_11_028 = arg0;
        neverd_seh_normal = 1;
        goto L_bb_34;
    } __finally {
        if (!neverd_seh_normal) {
            ld28631 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld28631 + 1);
        }
    }
L_seh_try_end_1_8:
    neverd_seh_normal = 0;
    __try {
        __try {
            ESI_11_028 = ESI_8_023;
            neverd_seh_normal = 1;
            goto L_bb_34;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld28631 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld28631 + 1);
        }
    }
L_bb_34:
    neverd_seh_normal = 0;
    __try {
        ld27129 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_11_028))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_11_028)) = (ld27129 + 1);
        neverd_seh_normal = 1;
        goto L_bb_36_normal;
    } __finally {
        if (!neverd_seh_normal) {
            ld28631 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld28631 + 1);
        }
    }
L_bb_36_normal:
    ld286_normal30 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld286_normal30 + 1);
    goto L_bb_12;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4054E0, 0x405601) */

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
void sub_4054E0(uint32_t arg0) {
    uint32_t ld792;
    uint32_t ld114_local_unwind3;
    uint32_t ld124_local_unwind4;
    uint32_t ld137_local_unwind5;
    uint32_t ld151_local_unwind6;
    uint32_t ld124_normal7;
    uint32_t ld137_normal8;
    uint32_t ld151_normal9;
    uint32_t ld15110;
    uint32_t ld13711;
    uint32_t ld12412;
    uint32_t ld11413;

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
                            ld792 = *((uint32_t volatile*)(((void*)0)));
                            *(uint32_t*)((void*)0) = (ld792 + 1);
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
                                ld11413 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld11413 + 1);
                            }
                        }
L_bb_15_local_unwind:
                        neverd_seh_normal = 0;
                        ld114_local_unwind3 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld114_local_unwind3 + 1);
                        neverd_seh_normal = 1;
                        goto L_bb_18_local_unwind;
                    } __finally {
                        if (!neverd_seh_normal) {
                            ld12412 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld12412 + 1);
                        }
                    }
L_bb_18_local_unwind:
                    neverd_seh_normal = 0;
                    ld124_local_unwind4 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld124_local_unwind4 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_24_local_unwind;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_24_normal;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    ld13711 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld13711 + 1);
                }
            }
L_bb_24_local_unwind:
            neverd_seh_normal = 0;
            ld137_local_unwind5 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld137_local_unwind5 + 1);
            neverd_seh_normal = 1;
            goto L_bb_30_local_unwind;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_30_normal;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld15110 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld15110 + 1);
        }
    }
L_bb_30_local_unwind:
    ld151_local_unwind6 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld151_local_unwind6 + 1);
    goto L_bb_14;
L_bb_14:
    return;
L_bb_18_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                __try {
                    ld124_normal7 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld124_normal7 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_24_normal;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_24_normal;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    ld13711 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld13711 + 1);
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_30_normal;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld15110 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld15110 + 1);
        }
    }
L_bb_24_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld137_normal8 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld137_normal8 + 1);
            neverd_seh_normal = 1;
            goto L_bb_30_normal;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_30_normal;
        }
    } __finally {
        if (!neverd_seh_normal) {
            ld15110 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld15110 + 1);
        }
    }
L_bb_30_normal:
    ld151_normal9 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld151_normal9 + 1);
    goto L_bb_14;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405610, 0x405771) */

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
void sub_405610(uint32_t arg0) {
    uint32_t ld750;
    uint32_t ld1121;
    uint32_t ld1172;
    uint32_t ld170_normal3;
    uint32_t ld1704;
    uint32_t arg0_filter1915;
    uint32_t arg0_filter1906;
    uint32_t arg0_filter1897;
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
    arg0_filter1915 = arg0;
    arg0_filter1906 = arg0;
    arg0_filter1897 = arg0;
    arg0_filter8 = arg0;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        frame0->var_m20 = 0;
        goto L_bb_9;
L_bb_9:
        __try {
            __try {
                __try {
                    __try {
                        __try {
                            __try {
                                __try {
                                    ld750 = *((uint32_t volatile*)(((void*)0)));
                                    *(uint32_t*)((void*)0) = (ld750 + 1);
                                    neverd_seh_normal = 1;
                                    goto L_bb_42_normal;
                                } __except ((int32_t)sub_405610_seh_filter_4216496((void *)GetExceptionInformation(), &arg0_filter8, &(*frame0))) {
                                    neverd_seh_normal = 1;
                                    goto L_bb_42_normal;
                                }
                            } __except ((int32_t)sub_405610_seh_filter_4216528((void *)GetExceptionInformation(), &arg0_filter1897, &(*frame0))) {
                                goto L_bb_21;
                            }
L_bb_21:
                            ld1121 = *((uint32_t volatile*)(&frame0->var_m20));
                            ld1172 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld1121))));
                            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld1121)) = (ld1172 + 2);
                            neverd_seh_normal = 1;
                            goto L_bb_42_normal;
                        } __except ((int32_t)sub_405610_seh_filter_4216561((void *)GetExceptionInformation(), &arg0_filter1906, &(*frame0))) {
                            neverd_seh_normal = 1;
                            goto L_bb_42_normal;
                        }
                    } __except ((int32_t)sub_405610_seh_filter_4216581((void *)GetExceptionInformation(), &arg0_filter1915, &(*frame0))) {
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
            ld1704 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld1704 + 1);
        }
    }
L_bb_42_normal:
    ld170_normal3 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld170_normal3 + 1);
    goto L_bb_41;
L_bb_41:
    return;
}

uint32_t sub_405780(uint32_t arg0, uint32_t arg1);

void sub_4057A0();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-cxx-funcinfo, status=complete, personality=__CxxFrameHandler3
 * code=[0x4057B0, 0x405870)
 * cxx.format=fh3, states=2, try_blocks=0, ip_states=0
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x4067D0
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x4067D8
 */
uint32_t sub_4057B0();

void sub_405850();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405870, 0x4059B0) */
uint32_t sub_405870(uint32_t arg0) {extern void Test82(long *); Test82((long *)arg0);return 0;}

uint32_t sub_405990(uint32_t arg0) {extern void Test90(long *); Test90((long *)arg0);return 0;}

uint32_t sub_4059B0(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg31);

void sub_4059E0(uint32_t arg0);

uint32_t sub_4059F0(uint32_t arg0, uint32_t arg1);

uint32_t sub_405A20();

uint32_t sub_405AD0();

uint32_t sub_405AE0();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405B00, 0x405CF0) */
uint32_t sub_405B00();

uint32_t sub_405CF0();

void sub_405D10(uint32_t arg0);

uint32_t sub_405D20(uint32_t arg0, uint32_t arg1);

uint32_t sub_405D70();

uint8_t sub_405DB0(uint32_t arg0);

uint8_t sub_405DF0(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405EA0, 0x405F73) */
uint8_t sub_405EA0(uint32_t arg0);

uint32_t sub_405F80(uint32_t arg0);

uint8_t sub_405FA0(uint32_t arg0, uint32_t arg1);

uint32_t sub_405FE0(uint32_t arg0);

uint32_t sub_406030();

uint32_t sub_4060E0();

uint32_t sub_4060F0();

uint32_t sub_406100();

void sub_406110();

uint8_t sub_406120();

uint32_t sub_406130();

void sub_406160();

uint32_t sub_406170();

uint32_t sub_406180();

uint32_t sub_4061A0();

uint32_t sub_4061B0();

uint32_t sub_4061C0();

void sub_4061D0(uint32_t arg0);

uint32_t sub_4061E0();

uint32_t sub_4061F0();

uint32_t sub_406240();

uint32_t sub_406250(uint32_t arg0);

uint32_t sub_4062B0();

uint32_t sub_4062E0();

void sub_406310(uint32_t arg0);

uint32_t sub_406320();

uint32_t sub_406650();

uint32_t sub_406740(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
void sub_4067D0();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
void sub_4067D8();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
uint32_t sub_4067E5(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);

/* sub_401270.seh_filter.4199137 */
static uint32_t sub_401270_seh_filter_4199137(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld120_filter1;
    uint32_t ld124_filter2;
    uint32_t ld128_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value4, 4);
    }
    ld120_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x30U)))) + -4) + -20))));
    ld124_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld120_filter1)));
    ld128_filter3 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld124_filter2)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld128_filter3 - arg0_value0 == 0)) & 0x1))));
}

/* sub_401330.seh_filter.4199299 */
static uint32_t sub_401330_seh_filter_4199299(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value1;
    uint32_t ld114_filter0;
    uint32_t call123_filter2;

    arg0_value1 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x38U)), &memory_value3, 4);
    }
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x50U)))) + -44) - 4)) = arg0_value1;
    ld114_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x50U)))) + -4) + -20))));
    *(uint32_t *)((void*)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x50U)))) + -44) - 4) - 4)) = ld114_filter0;
    call123_filter2 = sub_4013F0(ld114_filter0, arg0_value1);
    return call123_filter2;
}

/* sub_401530.seh_filter.4199963 */
static uint32_t sub_401530_seh_filter_4199963(void* exception_pointers, void* frame) {
    uint32_t ld3692_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3692_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld3692_filter0;
}

/* sub_401530.seh_filter.4200083 */
static uint32_t sub_401530_seh_filter_4200083(void* exception_pointers, void* frame) {
    uint32_t ld3819_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3819_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld3819_filter0;
}

/* sub_401530.seh_filter.4200203 */
static uint32_t sub_401530_seh_filter_4200203(void* exception_pointers, void* frame) {
    uint32_t ld3948_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3948_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld3948_filter0;
}

/* sub_401530.seh_filter.4200305 */
static uint32_t sub_401530_seh_filter_4200305(void* exception_pointers, void* frame) {
    uint32_t ld4042_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4042_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld4042_filter0;
}

/* sub_401530.seh_filter.4200464 */
static uint32_t sub_401530_seh_filter_4200464(void* exception_pointers, void* frame) {
    uint32_t ld4212_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4212_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld4212_filter0;
}

/* sub_401530.seh_filter.4200624 */
static uint32_t sub_401530_seh_filter_4200624(void* exception_pointers, void* frame) {
    uint32_t ld4354_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4354_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld4354_filter0;
}

/* sub_401530.seh_filter.4200749 */
static uint32_t sub_401530_seh_filter_4200749(void* exception_pointers, void* frame) {
    uint32_t ld4453_filter0;
    uint32_t ld4457_filter1;
    uint32_t ld4461_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4453_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4457_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4453_filter0)));
    ld4461_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4457_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x20)))) = ld4461_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4461_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4200886 */
static uint32_t sub_401530_seh_filter_4200886(void* exception_pointers, void* frame) {
    uint32_t ld4583_filter0;
    uint32_t ld4587_filter1;
    uint32_t ld4591_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4583_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4587_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4583_filter0)));
    ld4591_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4587_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x1C)))) = ld4591_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4591_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201017 */
static uint32_t sub_401530_seh_filter_4201017(void* exception_pointers, void* frame) {
    uint32_t ld4707_filter0;
    uint32_t ld4711_filter1;
    uint32_t ld4715_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4707_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4711_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4707_filter0)));
    ld4715_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4711_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x18)))) = ld4715_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4715_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201146 */
static uint32_t sub_401530_seh_filter_4201146(void* exception_pointers, void* frame) {
    uint32_t ld4839_filter0;
    uint32_t ld4843_filter1;
    uint32_t ld4847_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4839_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4843_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4839_filter0)));
    ld4847_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4843_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x14)))) = ld4847_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4847_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201276 */
static uint32_t sub_401530_seh_filter_4201276(void* exception_pointers, void* frame) {
    uint32_t ld4952_filter0;
    uint32_t ld4956_filter1;
    uint32_t ld4960_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4952_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4956_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4952_filter0)));
    ld4960_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4956_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x10)))) = ld4960_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4960_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201335 */
static uint32_t sub_401530_seh_filter_4201335(void* exception_pointers, void* frame) {
    uint32_t ld5013_filter0;
    uint32_t ld5017_filter1;
    uint32_t ld5021_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5013_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5017_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5013_filter0)));
    ld5021_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5017_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0xC)))) = ld5021_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5021_filter2 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201508 */
static uint32_t sub_401530_seh_filter_4201508(void* exception_pointers, void* frame) {
    uint32_t ld5184_filter0;
    uint32_t ld5188_filter1;
    uint32_t ld5192_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5184_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5188_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5184_filter0)));
    ld5192_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5188_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 8)))) = ld5192_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5192_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201567 */
static uint32_t sub_401530_seh_filter_4201567(void* exception_pointers, void* frame) {
    uint32_t ld5245_filter0;
    uint32_t ld5249_filter1;
    uint32_t ld5253_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5245_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5249_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5245_filter0)));
    ld5253_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5249_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 4)))) = ld5253_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5253_filter2 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201771 */
static uint32_t sub_401530_seh_filter_4201771(void* exception_pointers, void* frame) {
    uint32_t ld5436_filter0;
    uint32_t ld5440_filter1;
    uint32_t ld5444_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5436_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5440_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5436_filter0)));
    ld5444_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5440_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116)))) = ld5444_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5444_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4203547 */
static uint32_t sub_401530_seh_filter_4203547(void* exception_pointers, void* frame) {
    uint32_t registration_source_frame7152_filter2;
    uint32_t add7153_filter1;
    uint32_t ld7164_filter0;
    uint32_t call7175_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value4, 4);
    }
    registration_source_frame7152_filter2 = (uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116;
    add7153_filter1 = registration_source_frame7152_filter2 + 0x6C;
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -232) - 4)) = add7153_filter1;
    ld7164_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((registration_source_frame7152_filter2 + -20))));
    *(uint32_t *)((void*)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -232) - 4) - 4)) = ld7164_filter0;
    call7175_filter3 = sub_4013C0(ld7164_filter0, add7153_filter1);
    return call7175_filter3;
}

/* sub_401530.seh_filter.4203724 */
static uint32_t sub_401530_seh_filter_4203724(void* exception_pointers, void* frame) {
    uint32_t ld7312_filter0;
    uint32_t ld7316_filter1;
    uint32_t ld7320_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld7312_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld7316_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld7312_filter0)));
    ld7320_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld7316_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -28)))) = ld7320_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld7320_filter2 - -1073741675 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4207819 */
static uint32_t sub_401530_seh_filter_4207819(void* exception_pointers, void* frame) {
    uint32_t ld10810_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld10810_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld10810_filter0;
}

/* sub_401530.seh_filter.4208170 */
static uint32_t sub_401530_seh_filter_4208170(void* exception_pointers, void* frame) {
    uint32_t ld11163_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11163_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld11163_filter0;
}

/* sub_401530.seh_filter.4208219 */
static uint32_t sub_401530_seh_filter_4208219(void* exception_pointers, void* frame) {
    uint32_t ld11236_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11236_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return (ld11236_filter0 + -3);
}

/* sub_403DC0.seh_filter.4210235 */
static uint32_t sub_403DC0_seh_filter_4210235(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld138_filter1;
    uint32_t ld146_filter2;
    uint32_t call149_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value4, 4);
    }
    ld138_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld138_filter1 + 1);
    ld146_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld146_filter2 != 1) {
        return 0;
    }
    call149_filter3 = sub_403DA0();
    return call149_filter3;
}

/* sub_403E80.seh_filter.4210431 */
static uint32_t sub_403E80_seh_filter_4210431(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld130_filter1;
    uint32_t ld138_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld130_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld130_filter1 + 2);
    ld138_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld138_filter2 - 2 == 0)) & 0x1))));
}

/* sub_403F40.seh_filter.4210716 */
static uint32_t sub_403F40_seh_filter_4210716(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld251_filter1;
    uint32_t ld259_filter2;
    uint32_t call262_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    ld251_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld251_filter1 + 3);
    ld259_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld259_filter2 != 3) {
        return 0;
    }
    call262_filter3 = sub_403DA0();
    return call262_filter3;
}

/* sub_404060.seh_filter.4211009 */
static uint32_t sub_404060_seh_filter_4211009(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld258_filter1;
    uint32_t ld266_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld258_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld258_filter1 + 4);
    ld266_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld266_filter2 - 4 == 0)) & 0x1))));
}

/* sub_404180.seh_filter.4211254 */
static uint32_t sub_404180_seh_filter_4211254(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld199_filter1;
    uint32_t ld207_filter2;
    uint32_t call210_filter3;
    uint32_t EAX_12_04;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value5, 4);
    }
    ld199_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld199_filter1 + 5);
    ld207_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld207_filter2 != 5) {
        EAX_12_04 = 0;
        goto L_bb_20_filter;
    }
    call210_filter3 = sub_403DA0();
    EAX_12_04 = call210_filter3;
L_bb_20_filter:
    return EAX_12_04;
}

/* sub_404270.seh_filter.4211499 */
static uint32_t sub_404270_seh_filter_4211499(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld205_filter1;
    uint32_t ld213_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld205_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld205_filter1 + 6);
    ld213_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld213_filter2 - 6 == 0)) & 0x1))));
}

/* sub_404360.seh_filter.4211705 */
static uint32_t sub_404360_seh_filter_4211705(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld190_filter1;
    uint32_t ld198_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld190_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld190_filter1 + 7);
    ld198_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld198_filter2 - 7 == 0)) & 0x1))));
}

/* sub_404360.seh_filter.4211788 */
static uint32_t sub_404360_seh_filter_4211788(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld257_filter1;
    uint32_t ld265_filter2;
    uint32_t call268_filter3;
    uint32_t EAX_17_04;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value5, 4);
    }
    ld257_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld257_filter1 + 7);
    ld265_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld265_filter2 != 0x1C) {
        EAX_17_04 = 0;
        goto L_bb_25_filter;
    }
    call268_filter3 = sub_403DA0();
    EAX_17_04 = call268_filter3;
L_bb_25_filter:
    return EAX_17_04;
}

/* sub_404490.seh_filter.4212009 */
static uint32_t sub_404490_seh_filter_4212009(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld193_filter1;
    uint32_t ld201_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld193_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld193_filter1 + 8);
    ld201_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld201_filter2 - 8 == 0)) & 0x1))));
}

/* sub_404490.seh_filter.4212097 */
static uint32_t sub_404490_seh_filter_4212097(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld263_filter1;
    uint32_t ld271_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld263_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld263_filter1 + 8);
    ld271_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld271_filter2 - 0x20 == 0)) & 0x1))));
}

/* sub_4045C0.seh_filter.4212313 */
static uint32_t sub_4045C0_seh_filter_4212313(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld191_filter1;
    uint32_t ld199_filter2;
    uint32_t call202_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    ld191_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld191_filter1 + 9);
    ld199_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld199_filter2 != 9) {
        return 0;
    }
    call202_filter3 = sub_403DA0();
    return call202_filter3;
}

/* sub_4045C0.seh_filter.4212399 */
static uint32_t sub_4045C0_seh_filter_4212399(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld258_filter1;
    uint32_t ld266_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld258_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld258_filter1 + 9);
    ld266_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld266_filter2 - 0x24 == 0)) & 0x1))));
}

/* sub_4046F0.seh_filter.4212622 */
static uint32_t sub_4046F0_seh_filter_4212622(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld203_filter1;
    uint32_t ld211_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld203_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld203_filter1 + 10);
    ld211_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld211_filter2 - 10 == 0)) & 0x1))));
}

/* sub_4046F0.seh_filter.4212705 */
static uint32_t sub_4046F0_seh_filter_4212705(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld270_filter1;
    uint32_t ld278_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld270_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld270_filter1 + 10);
    ld278_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld278_filter2 - 0x28 == 0)) & 0x1))));
}

/* sub_404CC0.seh_filter.4214056 */
static uint32_t sub_404CC0_seh_filter_4214056(void* exception_pointers, void* frame) {
    uint32_t call289_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x58U)), &memory_value1, 4);
    }
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x70U)))) + -48) - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D8U);
    call289_filter0 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D8U));
    return 1;
}

/* sub_404F50.seh_filter.4214746 */
static uint32_t sub_404F50_seh_filter_4214746(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld106_filter1;
    uint32_t call113_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld106_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld106_filter1 + 1);
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x30U)))) + -44) - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76BCU);
    call113_filter2 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76BCU));
    return 0;
}

/* sub_405610.seh_filter.4216496 */
static uint32_t sub_405610_seh_filter_4216496(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld81_filter1;
    uint32_t ld89_filter2;
    uint32_t ld94_filter3;
    uint32_t ld98_filter4;
    uint32_t EAX_10_05;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value6 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value6, 4);
    }
    ld81_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld81_filter1 + 1);
    ld89_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld89_filter2 != 1) {
        EAX_10_05 = 0;
        goto L_bb_18_filter;
    }
    ld94_filter3 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x30U)))) + -4) + -28))));
    ld98_filter4 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld94_filter3)));
    EAX_10_05 = ld98_filter4;
L_bb_18_filter:
    return EAX_10_05;
}

/* sub_405610.seh_filter.4216528 */
static uint32_t sub_405610_seh_filter_4216528(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld102_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value2, 4);
    }
    ld102_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld102_filter1 + 1);
    return 1;
}

/* sub_405610.seh_filter.4216561 */
static uint32_t sub_405610_seh_filter_4216561(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld126_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value2, 4);
    }
    ld126_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld126_filter1 + 1);
    return 0;
}

/* sub_405610.seh_filter.4216581 */
static uint32_t sub_405610_seh_filter_4216581(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld134_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value2, 4);
    }
    ld134_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld134_filter1 + 1);
    return 0;
}

/* sub_405B00.seh_filter.4217987 */
static uint32_t sub_405B00_seh_filter_4217987(void* exception_pointers, void* frame);

/* sub_405EA0.seh_filter.4218690 */
static uint32_t sub_405EA0_seh_filter_4218690(void* exception_pointers, void* frame);


uint8_t unk_400000[46992]={
#include "image.inc"
};
int _fltused;
void mainCRTStartup(void) { *(uint32_t*)(unk_400000+28856)=(uint32_t)&_controlfp_s; printf("enter\n");fflush(0);unsigned val=sub_401530();printf("done %x\n",val);fflush(0);ExitProcess(0); }
