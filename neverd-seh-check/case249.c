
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
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4010C0, 0x40113E) */
void sub_4010C0(uint32_t arg0, uint32_t arg1) {
    uint32_t var_m34;
    uint32_t var_m20;

L_frame_setup:
    __try {
        var_m20 = 1;
        var_m34 = arg0;
        sub_401440(arg0);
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
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401140, 0x4011C3) */
void sub_401140(uint32_t arg0, uint32_t arg1, uint32_t arg2) {
    uint32_t var_m3C;
    uint32_t var_m38;
    uint32_t var_m34;
    uint32_t var_m20;

L_frame_setup:
    __try {
        var_m20 = 1;
        var_m34 = 0;
        var_m38 = arg1;
        var_m3C = arg0;
        sub_401460(arg0, arg1, 0);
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
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4011D0, 0x401265) */
uint32_t sub_4011D0(uint32_t arg0, uint32_t arg1) {
    void* memptr0;
    uint32_t ld531;
    uint32_t ld732;
    uint32_t ld783;
    uint32_t ld834;
    uint32_t ld96_normal6;
    void* memptr1037;
    void* memptr958;
    uint32_t var_m3C;
    uint32_t var_m38;
    uint32_t var_m34;
    uint32_t var_m30;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            memptr0 = (void*)arg1;
            ld531 = *((uint32_t volatile*)(memptr0));
            *(uint32_t*)memptr0 = (ld531 + 1);
            var_m30 = 0;
            var_m34 = 0;
            var_m38 = 0;
            var_m3C = -1073741675;
            ld732 = *((uint32_t volatile*)(&var_m38));
            ld783 = *((uint32_t volatile*)(&var_m34));
            ld834 = *((uint32_t volatile*)(&var_m30));
            RaiseException(-1073741675, ld732, ld783, (const uintptr_t *)(uintptr_t)(ld834));
            neverd_seh_normal = 1;
            goto L_bb_6_normal;
        } __finally {
            if (!neverd_seh_normal) {
                memptr958 = (void*)arg1;
                *(uint32_t *)memptr958 += 1;
            }
        }
L_bb_6_normal:
        neverd_seh_normal = 0;
        ld96_normal6 = *((uint32_t volatile*)(memptr0));
        *(uint32_t*)memptr0 = (ld96_normal6 + 1);
        neverd_seh_normal = 1;
        goto L_bb_8_normal;
    } __finally {
        if (!neverd_seh_normal) {
            memptr1037 = (void*)arg1;
            *(uint32_t *)memptr1037 += 1;
            var_m30 = 1;
            var_m34 = arg0;
            _longjmpex((int32_t *)(uintptr_t)(arg0), 1);
            __builtin_unreachable();
        }
    }
L_bb_8_normal:
    *(uint32_t *)memptr0 += 1;
    var_m30 = 1;
    var_m34 = arg0;
    _longjmpex((int32_t *)(uintptr_t)(arg0), 1);
    __builtin_unreachable();
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401270, 0x401324) */
void sub_401270(uint32_t arg0, uint32_t arg1) {
    void* memptr136_sink83;
    uint32_t ld175_local_unwind4;
    void* memptr1365;
    uint32_t ld1376;
    void* memptr1747;
    uint32_t arg0_filter8;
    _Alignas(16) struct {
        uint32_t var_m30;
        uint8_t gap4[140];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter8 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m30 = arg0;
            sub_401440(arg0);
            neverd_seh_normal = 1;
            goto L_bb_12_normal;
        } __except ((int32_t)sub_401270_seh_filter_4199137((void *)GetExceptionInformation(), &arg0_filter8, &frame0.var_m30)) {
            neverd_seh_normal = 1;
            goto L_bb_9;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr1747 = (void*)arg1;
            *(uint32_t *)memptr1747 += 1;
        }
    }
L_bb_12_normal:
    memptr136_sink83 = (void*)arg1;
    goto L_common_ret;
L_common_ret:
    ld175_local_unwind4 = *(uint32_t *)memptr136_sink83;
    *(uint32_t *)memptr136_sink83 = (ld175_local_unwind4 + 1);
    return;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        memptr1365 = (void*)arg1;
        ld1376 = *((uint32_t volatile*)(memptr1365));
        *(uint32_t*)memptr1365 = (ld1376 + 1);
        memptr136_sink83 = memptr1365;
        neverd_seh_normal = 1;
        goto L_common_ret;
    } __finally {
        if (!neverd_seh_normal) {
            memptr1747 = (void*)arg1;
            *(uint32_t *)memptr1747 += 1;
        }
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401330, 0x4013B7) */
void sub_401330(uint32_t arg0) {
    void* memptr7;
    uint32_t ld710;
    uint32_t ld911;
    uint32_t ld962;
    uint32_t ld1013;
    void* memptr1309;
    void* memptr14010;
    uint32_t arg0_filter11;
    _Alignas(16) struct {
        uint8_t gap0[20];
        uint32_t var_m3C;
        uint32_t var_m38;
        uint32_t var_m34;
        uint32_t var_m30;
        uint8_t gap24[124];
    } frame0;

L_frame_setup:
    arg0_filter11 = arg0;
    __try {
        memptr7 = (void*)arg0;
        ld710 = *((uint32_t volatile*)(memptr7));
        *(uint32_t*)memptr7 = (ld710 + 5);
        frame0.var_m30 = 0;
        frame0.var_m34 = 0;
        frame0.var_m38 = 0;
        frame0.var_m3C = -1073741675;
        ld911 = *((uint32_t volatile*)(&frame0.var_m38));
        ld962 = *((uint32_t volatile*)(&frame0.var_m34));
        ld1013 = *((uint32_t volatile*)(&frame0.var_m30));
        RaiseException(-1073741675, ld911, ld962, (const uintptr_t *)(uintptr_t)(ld1013));
L_bb_2_seh_cont:
    } __except ((int32_t)sub_401330_seh_filter_4199299((void *)GetExceptionInformation(), &arg0_filter11, &frame0)) {
L_bb_4:
        memptr1309 = (void*)arg0;
        *(uint32_t *)memptr1309 += 7;
        goto L_bb_5;
    }
L_bb_5:
    memptr14010 = (void*)arg0;
    *(uint32_t *)memptr14010 += 9;
    return;
}

uint32_t sub_4013C0(uint32_t arg0, uint32_t arg1) {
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

uint32_t sub_4013F0(uint32_t arg0, uint32_t arg1) {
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

void sub_401440(uint32_t arg0) {
    RaiseException(arg0, 0, 0, 0);
    return;
}

uint32_t sub_401460(uint32_t arg0, uint32_t arg1, uint32_t arg2) {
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
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4014A0, 0x401527) */
void sub_4014A0(uint32_t arg0) {
    void* memptr0;
    uint32_t ld601;
    uint32_t ld68_normal2;
    void* memptr105_local_unwind3;
    void* memptr1054;
    void* memptr675;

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
            memptr0 = (void*)arg0;
            ld601 = *((uint32_t volatile*)(memptr0));
            *(uint32_t*)memptr0 = (ld601 + 1);
            neverd_seh_normal = 1;
            goto L_bb_5_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup6:
                memptr675 = (void*)arg0;
                *(uint32_t *)memptr675 += 1;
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
        ld68_normal2 = *((uint32_t volatile*)(memptr0));
        *(uint32_t*)memptr0 = (ld68_normal2 + 1);
        neverd_seh_normal = 1;
        goto L_bb_10_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            memptr1054 = (void*)arg0;
            *(uint32_t *)memptr1054 += 1;
        }
    }
L_bb_10_local_unwind:
    memptr105_local_unwind3 = (void*)arg0;
    *(uint32_t *)memptr105_local_unwind3 += 1;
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
    uint8_t ESI_73_062_known63 = 0;
    uint8_t ESI_75_064_known65 = 0;
    uint8_t ESI_78_066_known67 = 0;
    uint8_t zext1220768_known69 = 0;
    uint8_t zext1221370_known71 = 0;
    uint8_t zext12272_normal72_known73 = 0;
    uint8_t zext12278_normal74_known75 = 0;
    uint8_t ESI_81_076_known77 = 0;
    uint8_t zext1237378_known79 = 0;
    uint8_t zext1238080_known81 = 0;
    uint8_t zext12442_normal82_known83 = 0;
    uint8_t zext12449_normal84_known85 = 0;
    uint32_t call86;
    void* memptr356987;
    uint32_t call357088;
    uint32_t ld3637_normal89;
    uint32_t ld361290;
    void* memptr362291;
    uint32_t call362392;
    uint32_t call365593;
    uint32_t call366894;
    uint32_t add370195;
    uint32_t EAX_21_096;
    uint32_t call372197;
    uint32_t call373498;
    uint32_t call374799;
    uint32_t ld3781100;
    uint32_t ld3786101;
    uint32_t ld3791102;
    uint32_t ld3814104;
    uint32_t sub3828105;
    uint32_t EAX_31_0106;
    uint32_t call3848107;
    uint32_t call3861108;
    uint32_t call3874109;
    uint32_t ld3908110;
    uint32_t ld3913111;
    uint32_t ld3918112;
    uint32_t ld3943114;
    uint32_t add3957115;
    uint32_t EAX_41_0116;
    uint32_t call3977117;
    uint32_t call3990118;
    uint32_t call4003119;
    uint32_t ld4027120;
    uint32_t ld4031121;
    uint32_t add4032122;
    uint32_t add4051123;
    uint32_t EAX_52_0124;
    uint32_t call4071125;
    uint32_t call4084126;
    uint32_t call4097127;
    uint32_t ld4135128;
    uint32_t ld4140129;
    uint32_t ld4145130;
    uint32_t ld4189_normal132;
    uint32_t ld4195_normal133;
    uint32_t ld4183134;
    uint32_t ld4220135;
    uint32_t EAX_66_0136;
    uint32_t call4242137;
    uint32_t call4255138;
    uint32_t call4268139;
    uint32_t ld4296140;
    uint32_t ld4300141;
    uint32_t ld4331_normal142;
    uint32_t ld4337_normal143;
    uint32_t ld4325144;
    uint32_t ld4362145;
    uint32_t EAX_82_0146;
    uint32_t call4384147;
    uint32_t call4397148;
    uint32_t call4410149;
    uint32_t ld4448151;
    uint32_t add4480152;
    uint32_t EAX_95_0153;
    uint32_t call4500154;
    uint32_t call4513155;
    uint32_t call4526156;
    uint32_t ld4578158;
    uint32_t add4611159;
    uint32_t EAX_109_0160;
    uint32_t call4631161;
    uint32_t call4644162;
    uint32_t call4657163;
    uint32_t ld4702165;
    uint32_t sub4735166;
    uint32_t EAX_123_0167;
    uint32_t call4755168;
    uint32_t call4768169;
    uint32_t call4781170;
    uint32_t ld4834172;
    uint32_t sub4867173;
    uint32_t EAX_137_0174;
    uint32_t call4887175;
    uint32_t call4900176;
    uint32_t call4913177;
    uint32_t ld4947179;
    uint32_t ld5008181;
    uint32_t ld5042182;
    uint32_t call5056183;
    uint32_t call5069184;
    uint32_t add5085185;
    uint32_t EAX_160_0186;
    uint32_t EAX_161_0187;
    uint32_t call5105188;
    uint32_t call5118189;
    uint32_t call5131190;
    uint32_t ld5179192;
    uint32_t ld5240194;
    uint32_t ld5275195;
    uint32_t call5289196;
    uint32_t call5302197;
    uint32_t add5318198;
    uint32_t EAX_185_0199;
    uint32_t EAX_186_0200;
    uint32_t call5338201;
    uint32_t call5351202;
    uint32_t call5364203;
    uint32_t ld5407205;
    uint32_t EAX_194_0206;
    uint32_t call5422207;
    uint32_t ld5464208;
    uint32_t ld5489209;
    uint32_t call5506210;
    uint32_t call5519211;
    uint32_t ld5553_normal212;
    uint32_t EBP_51_0213;
    uint32_t add5575214;
    uint32_t ld5581215;
    uint32_t sub5588216;
    uint32_t call5595217;
    uint32_t call5621218;
    uint32_t call5634219;
    uint32_t ld5754_normal221;
    uint32_t ld5693222;
    uint32_t call5706223;
    uint32_t ld5723224;
    uint32_t ld5754_local_unwind225;
    uint32_t ld5748226;
    uint32_t call5778227;
    uint32_t call5791228;
    uint32_t ld5826_normal229;
    uint32_t EBP_57_0230;
    uint32_t add5834231;
    uint32_t ld5849232;
    uint32_t sub5856233;
    uint32_t call5863234;
    uint32_t call5889235;
    uint32_t call5902236;
    uint32_t add5923237;
    uint32_t ld5961239;
    uint32_t call5974240;
    uint32_t call6000241;
    uint32_t call6013242;
    uint32_t add6034243;
    uint32_t ld6069245;
    uint32_t call6082246;
    uint32_t call6114247;
    uint32_t call6127248;
    uint32_t add6142249;
    uint32_t call6163250;
    uint32_t add6187251;
    uint32_t call6206252;
    uint32_t call6219253;
    uint32_t call6232254;
    uint32_t add6247255;
    uint32_t call6268256;
    uint32_t add6292257;
    uint32_t call6311258;
    uint32_t call6324259;
    uint32_t call6337260;
    uint32_t add6354261;
    uint32_t ld6391263;
    uint32_t add6448_normal264;
    uint32_t ld6412265;
    uint32_t call6425266;
    uint32_t call6464267;
    uint32_t call6477268;
    uint32_t add6492269;
    uint32_t call6513270;
    uint32_t add6537271;
    uint32_t add6549272;
    uint32_t EAX_314_0273;
    uint32_t call6569274;
    uint32_t call6582275;
    uint32_t call6595276;
    uint32_t call6630277;
    uint32_t ld6649278;
    uint32_t ld6677279;
    void* memptr6681280;
    uint32_t ld6682281;
    void* memptr6686282;
    uint32_t ld6687283;
    uint32_t ld6732_normal285;
    uint32_t ld12992_normal286;
    uint32_t add6759287;
    uint32_t add6771288;
    uint32_t EAX_333_0289;
    uint32_t call6791290;
    uint32_t call6804291;
    uint32_t call6817292;
    uint32_t call6852293;
    uint32_t add6902294;
    uint32_t add6914295;
    uint32_t EAX_352_0296;
    uint32_t call6934297;
    uint32_t call6947298;
    uint32_t call6960299;
    uint32_t call6995300;
    uint32_t add7045301;
    uint32_t add7057302;
    uint32_t EAX_368_0303;
    uint32_t call7077304;
    uint32_t call7090305;
    uint32_t call7103306;
    uint32_t ld7123307;
    uint32_t ld7189309;
    uint32_t ld7202310;
    uint32_t add7209311;
    uint32_t EAX_386_0312;
    uint32_t call7229313;
    uint32_t call7242314;
    uint32_t call7255315;
    uint32_t ld7307317;
    uint32_t add7340318;
    uint32_t EAX_400_0319;
    uint32_t call7360320;
    uint32_t call7373321;
    uint32_t call7386322;
    uint32_t call7399323;
    uint32_t call7412324;
    uint8_t DL_194_0_low325;
    uint32_t EDX_194_0326;
    uint32_t ECX_205_0327;
    uint32_t EAX_408_0328;
    uint32_t ld7440329;
    uint32_t add7441330;
    uint32_t ld7452331;
    uint32_t ld7459332;
    uint32_t ECX_222_0333;
    uint32_t EAX_433_0334;
    uint32_t add7462335;
    uint32_t ECX_223_0336;
    uint32_t EAX_435_0337;
    uint32_t add7467338;
    uint32_t call7483339;
    uint32_t call7496340;
    uint32_t call7509341;
    uint8_t CL_201_0_low342;
    uint32_t ESI_17_0343;
    uint32_t ECX_211_0344;
    uint32_t EAX_416_0345;
    uint32_t ld7553346;
    uint32_t add7578347;
    uint32_t EAX_424_0348;
    uint32_t add7585349;
    uint32_t call7620350;
    uint32_t call7633351;
    uint32_t call7646352;
    uint8_t DL_211_0_low353;
    uint32_t EDX_211_0354;
    uint32_t ECX_225_0355;
    uint32_t EAX_438_0356;
    uint32_t ld7676357;
    uint32_t add7677358;
    uint32_t ld7688359;
    uint32_t add7689360;
    uint32_t ld7700361;
    uint32_t ECX_243_0362;
    uint32_t EAX_466_0363;
    uint32_t add7704364;
    uint32_t ld7714365;
    uint32_t ld7721366;
    uint32_t ECX_245_0367;
    uint32_t EAX_471_0368;
    uint32_t add7724369;
    uint32_t ECX_246_0370;
    uint32_t EAX_473_0371;
    uint32_t add7729372;
    uint32_t call7745373;
    uint32_t call7758374;
    uint32_t call7771375;
    uint8_t CL_221_0_low376;
    uint32_t ESI_24_0377;
    uint32_t ECX_231_0378;
    uint32_t EAX_446_0379;
    uint32_t ld7875_local_unwind380;
    uint32_t ld7881_local_unwind381;
    uint32_t ld7815382;
    uint32_t ld7875_normal383;
    uint32_t ld7881_normal384;
    uint32_t ld7839385;
    uint32_t add7861386;
    uint32_t EAX_457_0387;
    uint32_t add7868388;
    uint32_t call7922389;
    uint32_t call7935390;
    uint32_t call7948391;
    uint8_t DL_230_0_low392;
    uint32_t EDX_230_0393;
    uint32_t ECX_248_0394;
    uint32_t EAX_478_0395;
    uint32_t ld8002_normal396;
    uint32_t ld8008_normal397;
    uint32_t EAX_488_0398;
    uint32_t t57_204_0399;
    uint32_t add8012400;
    uint32_t call8028401;
    uint32_t call8041402;
    uint32_t call8054403;
    uint8_t CL_247_0_low404;
    uint32_t ESI_33_0405;
    uint32_t ECX_257_0406;
    uint32_t EAX_489_0407;
    uint32_t ld8103_normal408;
    uint32_t ld8109_normal409;
    uint32_t t57_207_0410;
    uint32_t EBP_100_0411;
    uint32_t ld8136412;
    uint32_t add8151413;
    uint32_t call8166414;
    uint32_t call8179415;
    uint32_t call8192416;
    uint8_t DL_245_0_low417;
    uint32_t EDX_245_0418;
    uint32_t ECX_266_0419;
    uint32_t EAX_505_0420;
    uint32_t ld8267_normal421;
    uint32_t ld8273_normal422;
    uint32_t ld8245423;
    uint32_t ld8286_normal424;
    uint32_t ld8292_normal425;
    uint32_t EAX_520_0426;
    uint32_t t57_215_0427;
    uint32_t add8295428;
    uint32_t call8310429;
    uint32_t call8323430;
    uint32_t call8336431;
    uint8_t DL_254_0_low432;
    uint32_t EDX_254_0433;
    uint32_t ESI_38_0434;
    uint32_t ECX_277_0435;
    uint32_t EAX_521_0436;
    uint32_t ld8369437;
    uint32_t EAX_524_0438;
    uint32_t call8382439;
    uint32_t add8392440;
    uint32_t ld8405441;
    uint32_t ld8412442;
    uint32_t ECX_295_0443;
    uint32_t EAX_547_0444;
    uint32_t add8413445;
    uint32_t add8414446;
    uint32_t call8419447;
    uint32_t call8432448;
    uint8_t DL_260_0_low449;
    uint32_t EDX_260_0450;
    uint32_t ESI_40_0451;
    uint32_t ECX_283_0452;
    uint32_t EAX_530_0453;
    uint32_t ld8481454;
    uint32_t EAX_538_0455;
    uint32_t call8495456;
    uint32_t add8539457;
    uint32_t add8540458;
    uint32_t call8564459;
    uint32_t call8577460;
    uint8_t DL_272_0_low461;
    uint32_t EDX_272_0462;
    uint32_t ECX_298_0463;
    uint32_t EAX_551_0464;
    uint32_t ld8610465;
    uint32_t EAX_554_0466;
    uint32_t call8623467;
    uint32_t add8634468;
    uint32_t ld8645469;
    uint32_t add8646470;
    uint32_t ld8657471;
    uint32_t ECX_317_0472;
    uint32_t EAX_581_0473;
    uint32_t add8660474;
    uint32_t ld8670475;
    uint32_t ld8677476;
    uint32_t ECX_319_0477;
    uint32_t EAX_586_0478;
    uint32_t add8679479;
    uint32_t call8684480;
    uint32_t call8697481;
    uint8_t DL_278_0_low482;
    uint32_t EDX_278_0483;
    uint32_t ESI_46_0484;
    uint32_t ECX_304_0485;
    uint32_t EAX_560_0486;
    uint32_t ld8833_local_unwind487;
    uint32_t ld8839_local_unwind488;
    uint32_t ld8746489;
    uint32_t EAX_571_0490;
    uint32_t call8760491;
    uint32_t ld8833_normal492;
    uint32_t ld8839_normal493;
    uint32_t ld8798494;
    uint32_t add8825495;
    uint32_t add8826496;
    uint32_t call8869497;
    uint32_t call8882498;
    uint32_t ld8917_normal499;
    uint32_t add8918_normal500;
    uint32_t EAX_593_0501;
    uint32_t EBP_116_0502;
    uint32_t add8925503;
    uint32_t sub8932504;
    uint32_t call8939505;
    uint32_t call8952506;
    uint32_t call8965507;
    uint32_t ld9000_normal508;
    uint32_t EBP_117_0509;
    uint32_t ld9027510;
    uint32_t call9042511;
    uint32_t call9068512;
    uint32_t call9081513;
    uint32_t ld9136_normal514;
    uint32_t ld9114515;
    uint32_t ld9149_normal516;
    uint32_t add9150_normal517;
    uint32_t EAX_622_0518;
    uint32_t EBP_121_0519;
    uint32_t add9157520;
    uint32_t sub9164521;
    uint32_t call9171522;
    uint32_t call9184523;
    uint32_t call9197524;
    uint32_t ld9222525;
    uint32_t ld9239526;
    uint32_t ld9245527;
    uint32_t add9246528;
    uint32_t EAX_633_0529;
    uint32_t call9257530;
    uint32_t EAX_635_0531;
    uint32_t call9278532;
    uint32_t call9292533;
    uint32_t ld9312534;
    uint32_t ld9342535;
    uint32_t EAX_643_0536;
    uint32_t call9361537;
    uint32_t EAX_646_0538;
    uint32_t call9382539;
    uint32_t call9395540;
    uint32_t ld9416541;
    uint32_t ld9432542;
    uint32_t ld9440543;
    uint32_t add9441544;
    uint32_t add9448545;
    uint32_t ld9459546;
    uint32_t EAX_662_0547;
    uint32_t add9462548;
    uint32_t EAX_664_0549;
    uint32_t call9472550;
    uint32_t EAX_666_0551;
    uint32_t call9493552;
    uint32_t call9507553;
    uint32_t ld9527554;
    uint32_t ld9562_local_unwind555;
    uint32_t ld9556556;
    uint32_t EAX_674_0557;
    uint32_t call9575558;
    uint32_t EAX_677_0559;
    uint32_t call9609560;
    uint32_t call9622561;
    uint32_t ld9643562;
    uint32_t ld9676_normal563;
    uint32_t add9677_normal564;
    uint32_t EAX_690_0565;
    uint32_t EAX_691_0566;
    uint32_t call9688567;
    uint32_t EAX_693_0568;
    uint32_t call9709569;
    uint32_t call9723570;
    uint32_t ld9743571;
    uint32_t ld9776_normal572;
    uint32_t EBP_139_0573;
    uint32_t ld9803574;
    uint32_t EAX_708_0575;
    uint32_t call9822576;
    uint32_t EAX_710_0577;
    uint32_t call9843578;
    uint32_t call9857579;
    uint32_t ld9877580;
    uint32_t ld9930_normal581;
    uint32_t ld9908582;
    uint32_t ld9943_normal583;
    uint32_t add9944_normal584;
    uint32_t EAX_724_0585;
    uint32_t EAX_725_0586;
    uint32_t call9955587;
    uint32_t EAX_727_0588;
    uint32_t call9976589;
    uint32_t call9990590;
    uint32_t call1001113746591;
    uint32_t ld10076_normal592;
    uint32_t ld10048593;
    uint32_t call10061594;
    uint32_t call10095595;
    uint32_t call10108596;
    uint32_t EDI_1_0597;
    uint32_t ESI_51_0598;
    uint32_t call1014213747599;
    uint32_t ld10220_normal600;
    uint32_t ld10178601;
    uint32_t call10191602;
    uint32_t add10202603;
    uint32_t add10209604;
    uint32_t call10239605;
    uint32_t call10252606;
    uint32_t ld10277607;
    uint32_t ld10336_normal608;
    uint32_t ld10308609;
    uint32_t call10321610;
    uint32_t call10355611;
    uint32_t call10368612;
    uint32_t call1039413748613;
    uint32_t ld10457_normal614;
    uint32_t ld10463_normal615;
    uint32_t ld10431616;
    uint32_t call1043813749617;
    uint32_t ESI_56_0618;
    uint32_t ld10526_normal619;
    uint32_t ld10498620;
    uint32_t call10511621;
    uint32_t call10545622;
    uint32_t call10558623;
    uint32_t call1058413750624;
    uint32_t ld10681_normal625;
    uint32_t ld10689_normal626;
    uint32_t ld10622627;
    uint32_t ld10703_normal628;
    uint32_t ld10652629;
    uint32_t call10665630;
    uint32_t call10722631;
    uint32_t call10735632;
    uint32_t ld10770633;
    uint32_t ld10775634;
    uint32_t ld10780635;
    uint32_t ld10805637;
    uint32_t ld10824638;
    uint32_t ld10879_normal639;
    uint32_t ld10849640;
    uint32_t EAX_808_0641;
    uint32_t call10864642;
    uint32_t call10898643;
    uint32_t call10911644;
    uint32_t ld10993_normal645;
    uint32_t ld11024_normal_normal646;
    uint32_t ld10952647;
    uint32_t call10965648;
    uint32_t call11049649;
    uint32_t call11062650;
    uint32_t call11075651;
    uint32_t call11088652;
    uint32_t ld11123653;
    uint32_t ld11128654;
    uint32_t ld11133655;
    uint32_t ld11158657;
    uint32_t ld11173658;
    uint32_t ld11196659;
    uint32_t ld11201660;
    uint32_t ld11206661;
    uint32_t ld11231663;
    uint32_t add11245664;
    uint32_t EAX_840_0665;
    uint32_t EAX_841_0666;
    uint32_t call11265667;
    uint32_t call11278668;
    uint32_t call11291669;
    uint32_t ld11311670;
    uint32_t ld11335671;
    uint32_t ld11340672;
    uint32_t ld11345673;
    uint32_t ld11369675;
    uint32_t add11376676;
    uint32_t EAX_853_0677;
    uint32_t call11396678;
    uint32_t call11409679;
    uint32_t call11422680;
    uint32_t call11435681;
    uint32_t call11448682;
    uint32_t ld11470683;
    uint32_t call11475684;
    uint32_t and11494685;
    uint32_t call11513686;
    void* memptr11532687;
    double call1154213755688;
    double x87_narrow689;
    uint64_t v690;
    void* memptr11564691;
    double call1157413756692;
    double x87_narrow11587693;
    uint64_t v694;
    uint32_t ld11598695;
    uint32_t add11600696;
    uint32_t ld11606697;
    uint32_t EDI_10_0698;
    uint32_t ESI_68_0699;
    uint32_t add11615700;
    uint32_t ld11621701;
    uint32_t EDI_12_0702;
    uint32_t ESI_71_0703;
    uint32_t call11636704;
    uint32_t call11649705;
    uint32_t ld11666706;
    uint32_t call11684707;
    uint32_t call11697708;
    uint32_t ld11739_normal709;
    uint32_t ld11761_normal710;
    uint32_t ld11766_normal711;
    uint32_t ld11771_normal712;
    uint32_t ld11732714;
    uint32_t add11798716;
    uint32_t ESI_73_062;
    uint32_t EAX_887_0717;
    uint32_t call11818718;
    uint32_t call11831719;
    uint32_t call11844720;
    uint32_t ld11878721;
    uint32_t ld11883722;
    uint32_t ld11888723;
    uint32_t ld11930_normal725;
    uint32_t ld11952_normal726;
    uint32_t ld11957_normal727;
    uint32_t ld11962_normal728;
    uint32_t ld11923730;
    uint32_t add11989732;
    uint32_t ESI_75_064;
    uint32_t EAX_899_0733;
    uint32_t call12009734;
    uint32_t call12022735;
    uint32_t call12035736;
    uint32_t ld12074_normal737;
    uint32_t ld12086_normal738;
    uint32_t ld12090_normal739;
    uint32_t ld12096_normal740;
    uint32_t ld12101_normal741;
    uint32_t ld12112_normal742;
    uint32_t ld12068743;
    uint32_t add12126744;
    uint32_t ld12137745;
    uint32_t ESI_78_066;
    uint32_t EAX_916_0746;
    uint32_t call12152747;
    uint32_t call12165748;
    uint32_t call12178749;
    uint32_t ld12202750;
    uint32_t ld12206751;
    uint64_t zext1220768;
    uint32_t ld12210752;
    uint64_t zext1221370;
    uint32_t ld12221753;
    uint32_t ld12254_normal754;
    uint32_t ld12266_normal755;
    uint32_t ld12270_normal756;
    uint64_t zext12272_normal72;
    uint32_t ld12275_normal757;
    uint64_t zext12278_normal74;
    uint32_t ld12286_normal758;
    uint32_t ld12242759;
    uint32_t add12300760;
    uint32_t ld12311761;
    uint32_t ESI_81_076;
    uint32_t EAX_936_0762;
    uint32_t call12326763;
    uint32_t call12339764;
    uint32_t call12352765;
    uint32_t ld12368766;
    uint32_t ld12372767;
    uint64_t zext1237378;
    uint32_t ld12376768;
    uint64_t zext1238080;
    uint32_t ld12424_normal769;
    uint32_t ld12436_normal770;
    uint32_t ld12440_normal771;
    uint64_t zext12442_normal82;
    uint32_t ld12445_normal772;
    uint64_t zext12449_normal84;
    uint32_t ld12458_normal_normal773;
    uint32_t ld12464_normal_normal774;
    uint32_t ld12398775;
    uint32_t add12485776;
    uint32_t EAX_957_0777;
    uint32_t call12505778;
    uint32_t call12518779;
    uint32_t call12531780;
    uint32_t ld12558781;
    uint32_t ld12563782;
    uint32_t ld12568783;
    uint32_t ld12622_normal785;
    uint32_t ld12644_normal786;
    uint32_t ld12649_normal787;
    uint32_t ld12654_normal788;
    uint32_t ld12679_normal_normal790;
    uint32_t ld12602791;
    uint32_t add12700792;
    uint32_t EAX_976_0793;
    uint32_t call12720794;
    uint32_t call12733795;
    uint32_t call12744796;
    uint32_t call12754797;
    uint32_t call12766798;
    uint32_t ld12807799;
    uint32_t add12818800;
    uint32_t ld12833801;
    uint32_t ld12856_normal802;
    uint32_t ld12898803;
    uint32_t ld12920804;
    void* memptr12924805;
    uint32_t ld12925806;
    void* memptr12929807;
    uint32_t ld12930808;
    uint32_t ld12966_normal810;
    uint32_t ld13017811;
    uint32_t EBP_201_0813;
    uint32_t ESP_933_0814;
    uint32_t ld13059815;
    uint32_t add13067816;
    uint32_t sub13069817;
    uint32_t add13073818;
    uint32_t call1308613765819;
    uint32_t ld3637820;
    uint32_t ld12856821;
    uint32_t add6448822;
    uint32_t ld8002823;
    uint32_t ld8008824;
    uint32_t ld8286825;
    uint32_t ld8292826;
    uint32_t ld8917827;
    uint32_t add8918828;
    uint32_t ld9149829;
    uint32_t add9150830;
    uint32_t ld9676831;
    uint32_t add9677832;
    uint32_t ld9943833;
    uint32_t add9944834;
    uint32_t ld10076835;
    uint32_t ld10220836;
    uint32_t ld10336837;
    uint32_t ld10526838;
    uint32_t ld10703839;
    uint32_t ld10879840;
    uint32_t ld11024_nested841;
    uint32_t ld10993842;
    uint32_t ld11024_normal843;
    uint32_t ld11024844;
    uint32_t ld4189845;
    uint32_t ld4331846;
    uint32_t ld5553847;
    uint32_t ld5826848;
    uint32_t ld8103849;
    uint32_t ld8109850;
    uint32_t ld9000851;
    uint32_t ld9776852;
    uint32_t ld10457853;
    uint32_t ld11766854;
    uint32_t ld11771855;
    uint32_t ld11957857;
    uint32_t ld11962858;
    uint32_t ld12090860;
    uint32_t ld12101861;
    uint32_t ld12248862;
    uint32_t ld12270863;
    uint32_t ld12275864;
    uint32_t ld12464_nested865;
    uint32_t ld12405866;
    uint32_t ld12440867;
    uint32_t ld12445868;
    uint32_t ld12464_normal869;
    uint32_t ld12464870;
    uint32_t ld12679_nested871;
    uint32_t ld12649872;
    uint32_t ld12654873;
    uint32_t ld12679_normal875;
    uint32_t ld12679876;
    uint32_t ld12992877;
    uint32_t ld13112878;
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
    volatile unsigned char seh_inner_normal879;
    volatile unsigned char seh_inner_normal880;
    volatile unsigned char seh_inner_normal881;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    frame0.var_m78 = -2;
    goto L_bb_1;
L_bb_1:
    frame0.var_m10 = 1;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7110U);
    call86 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7110U));
    frame0.var_m14 = 0;
    frame0.var_m18 = (uint32_t)(uintptr_t)(&frame0.var_m8);
    memptr356987 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint32_t *)memptr356987 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x712CU);
    call357088 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x712CU));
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
seh_cleanup926:
            goto seh_cleanup927;
seh_cleanup927:
            ld3637820 = frame0.var_m8;
            if (((unsigned)frame0.var_m20 != 0)) {
                goto seh_cleanup928;
            } else {
                goto seh_cleanup930;
            }
seh_cleanup928:
            goto seh_cleanup929;
seh_cleanup929:
            goto seh_cleanup_done931;
seh_cleanup930:
            frame0.var_m8 = (ld3637820 + 1);
            goto seh_cleanup929;
seh_cleanup_done931:;
        }
    }
L_bb_6_normal:
    ld3637_normal89 = frame0.var_m8;
    if (((unsigned)frame0.var_m20 != 0)) {
        goto L_bb_3_finally_after;
    } else {
        goto L_bb_7_normal;
    }
L_bb_7_normal:
    frame0.var_m8 = (ld3637_normal89 + 1);
    goto L_bb_3_finally_after;
L_bb_3_finally_after:
    ld361290 = frame0.var_m8;
    goto L_bb_4;
L_bb_4:
    if (((unsigned)ld361290 == 2)) {
        goto L_bb_9;
    } else {
        goto L_bb_5;
    }
L_bb_5:
    *(uint32_t *)((char*)&frame0 + 36) = ld361290;
    memptr362291 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 32));
    *(uint32_t *)memptr362291 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call362392 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_10;
L_bb_9:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call365593 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_10;
L_bb_10:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x715CU);
    call366894 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x715CU));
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
    add370195 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_21_096 = add370195;
    goto L_bb_15;
L_seh_try_end_1_1:
    __try {
        EAX_21_096 = 1;
        goto L_bb_15;
    } __except ((int32_t)sub_401530_seh_filter_4199963((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_13;
    }
L_bb_15:
    if (((unsigned)EAX_21_096 == 1)) {
        goto L_bb_17;
    } else {
        goto L_bb_16;
    }
L_bb_16:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_21_096;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call372197 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_18;
L_bb_17:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call373498 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_18;
L_bb_18:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x716CU);
    call374799 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x716CU));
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
        ld3781100 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld3786101 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld3791102 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld3781100, ld3786101, (const uintptr_t *)(uintptr_t)(ld3791102));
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
    ld3814104 = frame0.var_m8;
    EAX_31_0106 = ld3814104;
    goto L_bb_23;
L_bb_22:
    sub3828105 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_31_0106 = sub3828105;
    goto L_bb_23;
L_bb_23:
    if (((unsigned)EAX_31_0106 == (unsigned)-1)) {
        goto L_bb_25;
    } else {
        goto L_bb_24;
    }
L_bb_24:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_31_0106;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call3848107 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_26;
L_bb_25:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call3861108 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_26;
L_bb_26:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x717CU);
    call3874109 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x717CU));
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
        ld3908110 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld3913111 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld3918112 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld3908110, ld3913111, (const uintptr_t *)(uintptr_t)(ld3918112));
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
    ld3943114 = frame0.var_m8;
    EAX_41_0116 = ld3943114;
    goto L_bb_31;
L_bb_30:
    add3957115 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_41_0116 = add3957115;
    goto L_bb_31;
L_bb_31:
    if (((unsigned)EAX_41_0116 == 2)) {
        goto L_bb_33;
    } else {
        goto L_bb_32;
    }
L_bb_32:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_41_0116;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call3977117 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_34;
L_bb_33:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call3990118 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_34;
L_bb_34:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x718CU);
    call4003119 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x718CU));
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
        ld4027120 = *((uint32_t volatile*)(&frame0.var_m14));
        ld4031121 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4027120))));
        add4032122 = ld4031121 + 1;
        frame0.var_m8 = add4032122;
        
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
    add4051123 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_52_0124 = add4051123;
    goto L_bb_39;
L_seh_try_end_4_1:
    __try {
        EAX_52_0124 = add4032122;
        goto L_bb_39;
    } __except ((int32_t)sub_401530_seh_filter_4200305((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_37;
    }
L_bb_39:
    if (((unsigned)EAX_52_0124 == 2)) {
        goto L_bb_41;
    } else {
        goto L_bb_40;
    }
L_bb_40:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_52_0124;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call4071125 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_42;
L_bb_41:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call4084126 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_42;
L_bb_42:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x719CU);
    call4097127 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x719CU));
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
            ld4135128 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld4140129 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld4145130 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld4135128, ld4140129, (const uintptr_t *)(uintptr_t)(ld4145130));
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
seh_cleanup933:
                goto seh_cleanup934;
seh_cleanup934:
                ld4189845 = frame0.var_m8;
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup935;
                } else {
                    goto seh_cleanup937;
                }
seh_cleanup935:
                goto seh_cleanup936;
seh_cleanup936:
                goto seh_cleanup_done938;
seh_cleanup937:
                frame0.var_m8 = (ld4189845 + 1);
                goto seh_cleanup936;
seh_cleanup_done938:;
            }
        }
L_bb_47_normal:
        ld4189_normal132 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4195_normal133 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld4195_normal133 == 0)) {
            goto L_bb_45_finally_after;
        } else {
            goto L_bb_48_normal;
        }
L_bb_48_normal:
        frame0.var_m8 = (ld4189_normal132 + 1);
        goto L_bb_45_finally_after;
L_bb_45_finally_after:
        ld4183134 = *((uint32_t volatile*)(&frame0.var_m8));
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
    ld4220135 = frame0.var_m8;
    if (((unsigned)ld4220135 != 2)) {
        goto L_bb_51_phi_bb_53;
    } else {
        goto L_bb_52;
    }
L_bb_52:
    frame0.var_m8 = 3;
    EAX_66_0136 = 3;
    goto L_bb_54;
L_bb_51_phi_bb_53:
    EAX_66_0136 = ld4220135;
    goto L_bb_54;
L_seh_try_end_5_1:
    __try {
        EAX_66_0136 = ld4183134;
        goto L_bb_54;
    } __except ((int32_t)sub_401530_seh_filter_4200464((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_51;
    }
L_bb_54:
    if (((unsigned)EAX_66_0136 == 3)) {
        goto L_bb_56;
    } else {
        goto L_bb_55;
    }
L_bb_55:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_66_0136;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call4242137 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_57;
L_bb_56:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call4255138 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_57;
L_bb_57:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71ACU);
    call4268139 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71ACU));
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
            ld4296140 = *((uint32_t volatile*)(&frame0.var_m14));
            ld4300141 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4296140))));
            frame0.var_m8 = (ld4300141 + 1);
            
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
seh_cleanup940:
                goto seh_cleanup941;
seh_cleanup941:
                ld4331846 = frame0.var_m8;
                if (((unsigned)frame0.var_m28 == 0)) {
                    goto seh_cleanup942;
                } else {
                    goto seh_cleanup944;
                }
seh_cleanup942:
                goto seh_cleanup943;
seh_cleanup943:
                goto seh_cleanup_done945;
seh_cleanup944:
                frame0.var_m8 = (ld4331846 + 1);
                goto seh_cleanup943;
seh_cleanup_done945:;
            }
        }
L_bb_62_normal:
        ld4331_normal142 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4337_normal143 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld4337_normal143 == 0)) {
            goto L_bb_60_finally_after;
        } else {
            goto L_bb_63_normal;
        }
L_bb_63_normal:
        frame0.var_m8 = (ld4331_normal142 + 1);
        goto L_bb_60_finally_after;
L_bb_60_finally_after:
        ld4325144 = *((uint32_t volatile*)(&frame0.var_m8));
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
    ld4362145 = frame0.var_m8;
    if (((unsigned)ld4362145 != 2)) {
        goto L_bb_66_phi_bb_68;
    } else {
        goto L_bb_67;
    }
L_bb_67:
    frame0.var_m8 = 3;
    EAX_82_0146 = 3;
    goto L_bb_69;
L_bb_66_phi_bb_68:
    EAX_82_0146 = ld4362145;
    goto L_bb_69;
L_seh_try_end_7_1:
    __try {
        EAX_82_0146 = ld4325144;
        goto L_bb_69;
    } __except ((int32_t)sub_401530_seh_filter_4200624((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_66;
    }
L_bb_69:
    if (((unsigned)EAX_82_0146 == 3)) {
        goto L_bb_71;
    } else {
        goto L_bb_70;
    }
L_bb_70:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_82_0146;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call4384147 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_72;
L_bb_71:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call4397148 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_72;
L_bb_72:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71BCU);
    call4410149 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71BCU));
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
    ld4448151 = frame0.var_m8;
    EAX_95_0153 = ld4448151;
    goto L_bb_77;
L_bb_76:
    add4480152 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_95_0153 = add4480152;
    goto L_bb_77;
L_bb_77:
    if (((unsigned)EAX_95_0153 == 2)) {
        goto L_bb_79;
    } else {
        goto L_bb_78;
    }
L_bb_78:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_95_0153;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call4500154 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_80;
L_bb_79:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call4513155 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_80;
L_bb_80:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71CCU);
    call4526156 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71CCU));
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
    ld4578158 = frame0.var_m8;
    EAX_109_0160 = ld4578158;
    goto L_bb_85;
L_bb_84:
    add4611159 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_109_0160 = add4611159;
    goto L_bb_85;
L_bb_85:
    if (((unsigned)EAX_109_0160 == 2)) {
        goto L_bb_87;
    } else {
        goto L_bb_86;
    }
L_bb_86:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_109_0160;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call4631161 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_88;
L_bb_87:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call4644162 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_88;
L_bb_88:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71DCU);
    call4657163 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71DCU));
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
    ld4702165 = frame0.var_m8;
    EAX_123_0167 = ld4702165;
    goto L_bb_93;
L_bb_92:
    sub4735166 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_123_0167 = sub4735166;
    goto L_bb_93;
L_bb_93:
    if (((unsigned)EAX_123_0167 == 0x62)) {
        goto L_bb_95;
    } else {
        goto L_bb_94;
    }
L_bb_94:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_123_0167;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call4755168 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_96;
L_bb_95:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call4768169 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_96;
L_bb_96:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71ECU);
    call4781170 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71ECU));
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
    ld4834172 = frame0.var_m8;
    EAX_137_0174 = ld4834172;
    goto L_bb_101;
L_bb_100:
    sub4867173 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_137_0174 = sub4867173;
    goto L_bb_101;
L_bb_101:
    if (((unsigned)EAX_137_0174 == 0x62)) {
        goto L_bb_103;
    } else {
        goto L_bb_102;
    }
L_bb_102:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_137_0174;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call4887175 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_104;
L_bb_103:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call4900176 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_104;
L_bb_104:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71FCU);
    call4913177 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71FCU));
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
    ld4947179 = frame0.var_m8;
    EAX_161_0187 = ld4947179;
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
    ld5008181 = frame0.var_m8;
    EAX_160_0186 = ld5008181;
    goto L_bb_116;
L_bb_112:
    ld5042182 = frame0.var_m8;
    if (((unsigned)ld5042182 == 1)) {
        goto L_bb_114;
    } else {
        goto L_bb_113;
    }
L_bb_113:
    *(uint32_t *)((char*)&frame0 + 36) = ld5042182;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5056183 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_115;
L_bb_114:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x720CU);
    call5069184 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x720CU));
    goto L_bb_115;
L_bb_115:
    add5085185 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_160_0186 = add5085185;
    goto L_bb_116;
L_bb_116:
    EAX_161_0187 = EAX_160_0186;
    goto L_bb_117;
L_bb_117:
    if (((unsigned)EAX_161_0187 == 2)) {
        goto L_bb_119;
    } else {
        goto L_bb_118;
    }
L_bb_118:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_161_0187;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5105188 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_120;
L_bb_119:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call5118189 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_120;
L_bb_120:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x721CU);
    call5131190 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x721CU));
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
    ld5179192 = frame0.var_m8;
    EAX_186_0200 = ld5179192;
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
    ld5240194 = frame0.var_m8;
    EAX_185_0199 = ld5240194;
    goto L_bb_132;
L_bb_128:
    ld5275195 = frame0.var_m8;
    if (((unsigned)ld5275195 == 1)) {
        goto L_bb_130;
    } else {
        goto L_bb_129;
    }
L_bb_129:
    *(uint32_t *)((char*)&frame0 + 36) = ld5275195;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5289196 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_131;
L_bb_130:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x720CU);
    call5302197 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x720CU));
    goto L_bb_131;
L_bb_131:
    add5318198 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_185_0199 = add5318198;
    goto L_bb_132;
L_bb_132:
    EAX_186_0200 = EAX_185_0199;
    goto L_bb_133;
L_bb_133:
    if (((unsigned)EAX_186_0200 == 2)) {
        goto L_bb_135;
    } else {
        goto L_bb_134;
    }
L_bb_134:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_186_0200;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5338201 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_136;
L_bb_135:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call5351202 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_136;
L_bb_136:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x722CU);
    call5364203 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x722CU));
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
    ld5407205 = frame0.var_m8;
    EAX_194_0206 = ld5407205;
    goto L_bb_141;
L_bb_141:
    if (((unsigned)EAX_194_0206 == 2)) {
        goto L_bb_147;
    } else {
        goto L_bb_142;
    }
L_bb_142:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_194_0206;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5422207 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_148;
L_bb_144:
    neverd_seh_normal = 0;
    __try {
        ld5464208 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5464208 + 1);
        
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
    ld5489209 = frame0.var_m8;
    EAX_194_0206 = ld5489209;
    goto L_bb_141;
L_bb_147:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call5506210 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_148;
L_bb_148:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x723CU);
    call5519211 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x723CU));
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
seh_cleanup948:
                goto seh_cleanup949;
seh_cleanup949:
                ld5553847 = frame0.var_m8;
                goto seh_cleanup950;
seh_cleanup950:
                frame0.var_m8 = (ld5553847 + 1);
                EBP_51_0213 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5553_normal212 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_153_normal;
L_bb_153_normal:
        frame0.var_m8 = (ld5553_normal212 + 1);
        EBP_51_0213 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    add5575214 = ((((EBP_51_0213 + -116) - 4) - 4) - 4) + 0xC;
    ld5581215 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0213 + 0x6C))));
    if (((unsigned)ld5581215 == 3)) {
        goto L_bb_158;
    } else {
        goto L_bb_156;
    }
L_bb_156:
    sub5588216 = add5575214 - 4;
    *(uint32_t *)((void*)sub5588216) = ld5581215;
    *(uint32_t *)((void*)(sub5588216 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5595217 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_159;
L_bb_158:
    *(uint32_t *)((void*)(add5575214 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call5621218 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_159;
L_bb_159:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x724CU);
    call5634219 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x724CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0213 + 0x6C)))) = 0;
    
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
                *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_51_0213 + 0x6C))) = 1;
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
        ld5754_normal221 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5754_normal221 + 1);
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
    ld5693222 = frame0.var_m8;
    if (((unsigned)ld5693222 == 4)) {
        goto L_bb_173;
    } else {
        goto L_bb_167;
    }
L_bb_167:
    *(uint32_t *)((char*)&frame0 + 36) = ld5693222;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5706223 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_174;
L_bb_169:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld5723224 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld5723224 + 1);
            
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
        ld5754_local_unwind225 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5754_local_unwind225 + 1);
        goto L_bb_170;
L_bb_170:
        ld5748226 = *((uint32_t volatile*)(&frame0.var_m8));
        neverd_seh_normal = 1;
        goto L_bb_165;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_173:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call5778227 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_174;
L_bb_174:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x725CU);
    call5791228 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x725CU));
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
seh_cleanup955:
                goto seh_cleanup956;
seh_cleanup956:
                ld5826848 = frame0.var_m8;
                goto seh_cleanup957;
seh_cleanup957:
                frame0.var_m8 = (ld5826848 + 1);
                EBP_57_0230 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5826_normal229 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_179_normal;
L_bb_179_normal:
        frame0.var_m8 = (ld5826_normal229 + 1);
        EBP_57_0230 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_180;
L_bb_180:
        add5834231 = EBP_57_0230 + -116;
        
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
    ld5849232 = *(uint32_t *)((void*)(EBP_57_0230 + 0x6C));
    goto L_bb_183;
L_bb_183:
    if (((unsigned)ld5849232 == 3)) {
        goto L_bb_186;
    } else {
        goto L_bb_184;
    }
L_bb_184:
    sub5856233 = add5834231 - 4;
    *(uint32_t *)((void*)sub5856233) = ld5849232;
    *(uint32_t *)((void*)(sub5856233 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5863234 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_187;
L_bb_186:
    *(uint32_t *)((void*)(add5834231 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call5889235 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_187;
L_bb_187:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x726CU);
    call5902236 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x726CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_188;
L_bb_188:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C))) = 1;
        add5923237 = EBP_57_0230 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 36) = add5923237;
        *(uint32_t*)((char*)&frame0 + 32) = -1073741819;
        sub_401270(-1073741819, add5923237);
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
    ld5961239 = *(uint32_t *)((void*)(EBP_57_0230 + 0x6C));
    goto L_bb_190;
L_bb_190:
    if (((unsigned)ld5961239 == 4)) {
        goto L_bb_193;
    } else {
        goto L_bb_191;
    }
L_bb_191:
    *(uint32_t *)((char*)&frame0 + 36) = ld5961239;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call5974240 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_194;
L_bb_193:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call6000241 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_194;
L_bb_194:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x727CU);
    call6013242 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x727CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_195;
L_bb_195:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C))) = 1;
        add6034243 = EBP_57_0230 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 36) = add6034243;
        sub_4014A0(add6034243);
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
    ld6069245 = *(uint32_t *)((void*)(EBP_57_0230 + 0x6C));
    if (((unsigned)ld6069245 == 5)) {
        goto L_bb_198;
    } else {
        goto L_bb_196;
    }
L_bb_196:
    *(uint32_t *)((char*)&frame0 + 36) = ld6069245;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call6082246 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_199;
L_bb_198:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call6114247 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_199;
L_bb_199:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x728CU);
    call6127248 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x728CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C)))) = 0;
    add6142249 = EBP_57_0230 + -100;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF4 = -2;
    frame0.var_mF8 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_mFC = 3;
    frame0.var_m100 = add6142249;
    call6163250 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6142249), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_200;
L_bb_200:
    if (((unsigned)call6163250 == 0)) {
        goto L_bb_796;
    } else {
        goto L_bb_201;
    }
L_bb_201:
    add6187251 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C)))) = add6187251;
    if (((unsigned)add6187251 == 2)) {
        goto L_bb_203;
    } else {
        goto L_bb_202;
    }
L_bb_202:
    *(uint32_t *)((char*)&frame0 + 36) = add6187251;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call6206252 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_204;
L_bb_203:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call6219253 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_204;
L_bb_204:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x729CU);
    call6232254 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x729CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C)))) = 0;
    add6247255 = EBP_57_0230 + -100;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF4 = -2;
    frame0.var_mF8 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_mFC = 3;
    frame0.var_m100 = add6247255;
    call6268256 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6247255), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_205;
L_bb_205:
    if (((unsigned)call6268256 == 0)) {
        goto L_bb_797;
    } else {
        goto L_bb_206;
    }
L_bb_206:
    add6292257 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C)))) = add6292257;
    if (((unsigned)add6292257 == 3)) {
        goto L_bb_208;
    } else {
        goto L_bb_207;
    }
L_bb_207:
    *(uint32_t *)((char*)&frame0 + 36) = add6292257;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call6311258 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_209;
L_bb_208:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call6324259 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_209;
L_bb_209:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72ACU);
    call6337260 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72ACU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_seh_after_wait;
L_seh_after_wait:
    neverd_seh_normal = 0;
    __try {
        add6354261 = EBP_57_0230 + -100;
        *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
        *(uint32_t*)((char*)&frame0 + 32) = 0x1D;
        frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind4;
        frame0.var_mF8 = 3;
        frame0.var_mFC = add6354261;
        __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6354261), 3, (uint32_t)(void*)_seh_longjmp_unwind4, 0x1D, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
        goto L_bb_210;
L_bb_210:
        ld6391263 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C))) = (ld6391263 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_212_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup962:
            goto seh_cleanup963;
seh_cleanup963:
            add6448822 = frame0.var_m8 + 1;
            frame0.var_m8 += 1;
            if (((unsigned)add6448822 == 2)) {
                goto seh_cleanup964;
            } else {
                goto seh_cleanup965;
            }
seh_cleanup964:
            frame0.var_m8 = 3;
            *(uint32_t *)((char*)&frame0 + 36) = 1;
            *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
            __builtin_unreachable();
seh_cleanup965:
            goto seh_cleanup_done966;
seh_cleanup_done966:;
        }
    }
L_bb_212_normal:
    add6448_normal264 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    if (((unsigned)add6448_normal264 == 2)) {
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
    ld6412265 = *(uint32_t *)((void*)(EBP_57_0230 + 0x6C));
    if (((unsigned)ld6412265 == 5)) {
        goto L_bb_214;
    } else {
        goto L_bb_211;
    }
L_bb_211:
    *(uint32_t *)((char*)&frame0 + 36) = ld6412265;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call6425266 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_215;
L_bb_214:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call6464267 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_215;
L_bb_215:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72BCU);
    call6477268 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72BCU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C)))) = 0;
    add6492269 = EBP_57_0230 + -100;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF4 = -2;
    frame0.var_mF8 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_mFC = 3;
    frame0.var_m100 = add6492269;
    call6513270 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6492269), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_216;
L_bb_216:
    if (((unsigned)call6513270 == 0)) {
        goto L_bb_803;
    } else {
        goto L_bb_219;
    }
L_bb_218:
    add6537271 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_314_0273 = add6537271;
    goto L_bb_220;
L_bb_219:
    add6549272 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C)))) = add6549272;
    EAX_314_0273 = add6549272;
    goto L_bb_220;
L_bb_220:
    if (((unsigned)EAX_314_0273 == 3)) {
        goto L_bb_222;
    } else {
        goto L_bb_221;
    }
L_bb_221:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_314_0273;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call6569274 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_223;
L_bb_222:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call6582275 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_223;
L_bb_223:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72CCU);
    call6595276 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72CCU));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF4 = -2;
    frame0.var_mF8 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_mFC = 3;
    frame0.var_m100 = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
    call6630277 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_224;
L_bb_224:
    if (((unsigned)call6630277 != 0)) {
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
                    ld6649278 = *((uint32_t volatile*)(&frame0.var_m8));
                    frame0.var_m8 = (ld6649278 + 1);
                    *(uint32_t*)((char*)&frame0 + 36) = call6630277;
                    *(uint32_t*)((char*)&frame0 + 32) = call6630277;
                    frame0.var_mF4 = call6630277;
                    frame0.var_mF8 = -1073741675;
                    ld6677279 = *((uint32_t volatile*)(&frame0.var_mF4));
                    memptr6681280 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 32));
                    ld6682281 = *((uint32_t volatile*)(memptr6681280));
                    memptr6686282 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 36));
                    ld6687283 = *((uint32_t volatile*)(memptr6686282));
                    RaiseException(-1073741675, ld6677279, ld6682281, (const uintptr_t *)(uintptr_t)(ld6687283));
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
                ld6732_normal285 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld6732_normal285 + 1);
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
                    ld12992877 = frame0.var_m8;
                    frame0.var_m8 = (ld12992877 + 1);
                    *(uint32_t *)((char*)&frame0 + 36) = 1;
                    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_808_normal:
            neverd_seh_normal = 0;
            ld12992_normal286 = *((uint32_t volatile*)(&frame0.var_m8));
            goto L_bb_809_normal;
L_bb_809_normal:
            frame0.var_m8 = (ld12992_normal286 + 1);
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
    add6759287 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_333_0289 = add6759287;
    goto L_bb_238;
L_bb_237:
    add6771288 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_333_0289 = add6771288;
    goto L_bb_238;
L_bb_238:
    if (((unsigned)EAX_333_0289 == 5)) {
        goto L_bb_240;
    } else {
        goto L_bb_239;
    }
L_bb_239:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_333_0289;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call6791290 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_241;
L_bb_240:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call6804291 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_241;
L_bb_241:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72DCU);
    call6817292 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72DCU));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF4 = -2;
    frame0.var_mF8 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_mFC = 3;
    frame0.var_m100 = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
    call6852293 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_242;
L_bb_242:
    if (((unsigned)call6852293 == 0)) {
        goto L_bb_810;
    } else {
        goto L_bb_247;
    }
L_bb_246:
    add6902294 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_352_0296 = add6902294;
    goto L_bb_248;
L_bb_247:
    add6914295 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_352_0296 = add6914295;
    goto L_bb_248;
L_bb_248:
    if (((unsigned)EAX_352_0296 == 7)) {
        goto L_bb_250;
    } else {
        goto L_bb_249;
    }
L_bb_249:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_352_0296;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call6934297 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_251;
L_bb_250:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call6947298 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_251;
L_bb_251:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72ECU);
    call6960299 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72ECU));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF4 = -2;
    frame0.var_mF8 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_mFC = 3;
    frame0.var_m100 = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
    call6995300 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_252;
L_bb_252:
    if (((unsigned)call6995300 == 0)) {
        goto L_bb_814;
    } else {
        goto L_bb_257;
    }
L_bb_256:
    add7045301 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_368_0303 = add7045301;
    goto L_bb_258;
L_bb_257:
    add7057302 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_368_0303 = add7057302;
    goto L_bb_258;
L_bb_258:
    if (((unsigned)EAX_368_0303 == 8)) {
        goto L_bb_260;
    } else {
        goto L_bb_259;
    }
L_bb_259:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_368_0303;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call7077304 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_261;
L_bb_260:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call7090305 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_261;
L_bb_261:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72FCU);
    call7103306 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72FCU));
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
            ld7123307 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld7123307 + 1);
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
        ld7189309 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7189309 + 2);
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
    ld7202310 = frame0.var_m8;
    EAX_386_0312 = ld7202310;
    goto L_bb_271;
L_bb_270:
    add7209311 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_386_0312 = add7209311;
    goto L_bb_271;
L_bb_271:
    if (((unsigned)EAX_386_0312 == 0x37)) {
        goto L_bb_273;
    } else {
        goto L_bb_272;
    }
L_bb_272:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_386_0312;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call7229313 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_274;
L_bb_273:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call7242314 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_274;
L_bb_274:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x730CU);
    call7255315 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x730CU));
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
    ld7307317 = frame0.var_m8;
    EAX_400_0319 = ld7307317;
    goto L_bb_279;
L_bb_278:
    add7340318 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_400_0319 = add7340318;
    goto L_bb_279;
L_bb_279:
    if (((unsigned)EAX_400_0319 == 2)) {
        goto L_bb_281;
    } else {
        goto L_bb_280;
    }
L_bb_280:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_400_0319;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call7360320 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_282;
L_bb_281:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call7373321 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_282;
L_bb_282:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x731CU);
    call7386322 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x731CU));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU);
    call7399323 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7338U);
    call7412324 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7338U));
    frame0.var_m8 = 0;
    DL_194_0_low325 = 0;
    EDX_194_0326 = 0;
    ECX_205_0327 = 0;
    EAX_408_0328 = 0;
    goto L_bb_283;
L_bb_283:
    frame0.var_mC = ECX_205_0327;
    if ((10 <= (unsigned)EDX_194_0326)) {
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
        if (DL_194_0_low325) {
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
    ld7440329 = frame0.var_m8;
    ECX_223_0336 = ECX_205_0327;
    EAX_435_0337 = ld7440329;
    goto L_bb_293;
L_bb_288:
    __try {
        add7441330 = EAX_408_0328 + 1;
        frame0.var_m8 = add7441330;
        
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
    ld7452331 = frame0.var_m8;
    goto L_bb_291;
L_bb_291:
    ld7459332 = frame0.var_mC;
    ECX_222_0333 = ld7459332;
    EAX_433_0334 = (ld7452331 + 0x28);
    goto L_bb_292;
L_seh_try_end_46_2:
    __try {
        ECX_222_0333 = ECX_205_0327;
        EAX_433_0334 = add7441330;
        goto L_bb_292;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_290;
    }
L_bb_292:
    add7462335 = EAX_433_0334 + 2;
    frame0.var_m8 = add7462335;
    ECX_223_0336 = ECX_222_0333;
    EAX_435_0337 = add7462335;
    goto L_bb_293;
L_bb_293:
    add7467338 = ECX_223_0336 + 1;
    DL_194_0_low325 = ((uint8_t)(add7467338) & 0x1);
    EDX_194_0326 = add7467338;
    ECX_205_0327 = add7467338;
    EAX_408_0328 = EAX_435_0337;
    goto L_bb_283;
L_bb_294:
    if (((unsigned)EAX_408_0328 == 0xF)) {
        goto L_bb_296;
    } else {
        goto L_bb_295;
    }
L_bb_295:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_408_0328;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call7483339 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_297;
L_bb_296:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call7496340 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_297;
L_bb_297:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7348U);
    call7509341 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7348U));
    frame0.var_m8 = 0;
    CL_201_0_low342 = 0;
    ESI_17_0343 = 0;
    ECX_211_0344 = 0;
    EAX_416_0345 = 0;
    goto L_bb_298;
L_bb_298:
    frame0.var_mC = ESI_17_0343;
    if ((10 <= (unsigned)ECX_211_0344)) {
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
        if (CL_201_0_low342) {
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
    ld7553346 = frame0.var_m8;
    EAX_424_0348 = ld7553346;
    goto L_bb_305;
L_bb_303:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (EAX_416_0345 + 1);
        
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
    add7578347 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_424_0348 = add7578347;
    goto L_bb_305;
L_bb_305:
    add7585349 = ESI_17_0343 + 1;
    CL_201_0_low342 = ((uint8_t)(add7585349) & 0x1);
    ESI_17_0343 = add7585349;
    ECX_211_0344 = add7585349;
    EAX_416_0345 = EAX_424_0348;
    goto L_bb_298;
L_bb_307:
    if (((unsigned)EAX_416_0345 == 0x28)) {
        goto L_bb_309;
    } else {
        goto L_bb_308;
    }
L_bb_308:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_416_0345;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call7620350 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_310;
L_bb_309:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call7633351 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_310;
L_bb_310:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7358U);
    call7646352 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7358U));
    frame0.var_m8 = 0;
    DL_211_0_low353 = 0;
    EDX_211_0354 = 0;
    ECX_225_0355 = 0;
    EAX_438_0356 = 0;
    goto L_bb_311;
L_bb_311:
    frame0.var_mC = ECX_225_0355;
    if ((10 <= (unsigned)EDX_211_0354)) {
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
            if (DL_211_0_low353) {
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
    ld7676357 = frame0.var_m8;
    ECX_246_0370 = ECX_225_0355;
    EAX_473_0371 = ld7676357;
    goto L_bb_326;
L_bb_317:
    __try {
        __try {
            add7677358 = EAX_438_0356 + 1;
            frame0.var_m8 = add7677358;
            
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
        ld7688359 = *((uint32_t volatile*)(&frame0.var_m8));
        add7689360 = ld7688359 + 10;
        frame0.var_m8 = add7689360;
        goto L_bb_320;
L_bb_320:
        ld7700361 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_243_0362 = ld7700361;
        EAX_466_0363 = add7689360;
        goto L_bb_321;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_seh_try_end_49_2:
    __try {
        __try {
            ECX_243_0362 = ECX_225_0355;
            EAX_466_0363 = add7677358;
            goto L_bb_321;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_319;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_321:
    __try {
        add7704364 = EAX_466_0363 + 2;
        frame0.var_m8 = add7704364;
        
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
    ld7714365 = frame0.var_m8;
    goto L_bb_324;
L_bb_324:
    ld7721366 = frame0.var_mC;
    ECX_245_0367 = ld7721366;
    EAX_471_0368 = (ld7714365 + 0x14);
    goto L_bb_325;
L_seh_try_end_48_3:
    __try {
        ECX_245_0367 = ECX_243_0362;
        EAX_471_0368 = add7704364;
        goto L_bb_325;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_325:
    add7724369 = EAX_471_0368 + 3;
    frame0.var_m8 = add7724369;
    ECX_246_0370 = ECX_245_0367;
    EAX_473_0371 = add7724369;
    goto L_bb_326;
L_bb_326:
    add7729372 = ECX_246_0370 + 1;
    DL_211_0_low353 = ((uint8_t)(add7729372) & 0x1);
    EDX_211_0354 = add7729372;
    ECX_225_0355 = add7729372;
    EAX_438_0356 = EAX_473_0371;
    goto L_bb_311;
L_bb_327:
    if (((unsigned)EAX_438_0356 == 0x1E)) {
        goto L_bb_329;
    } else {
        goto L_bb_328;
    }
L_bb_328:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_438_0356;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call7745373 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_330;
L_bb_329:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call7758374 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_330;
L_bb_330:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7368U);
    call7771375 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7368U));
    frame0.var_m8 = 0;
    CL_221_0_low376 = 0;
    ESI_24_0377 = 0;
    ECX_231_0378 = 0;
    EAX_446_0379 = 0;
    goto L_bb_331;
L_bb_331:
    frame0.var_mC = ESI_24_0377;
    if ((10 <= (unsigned)ECX_231_0378)) {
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
            if (CL_221_0_low376) {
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
        ld7875_local_unwind380 = *((uint32_t volatile*)(&frame0.var_m8));
        ld7881_local_unwind381 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld7875_local_unwind380 + 2);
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
    ld7815382 = frame0.var_m8;
    EAX_457_0387 = ld7815382;
    goto L_bb_340;
L_bb_337:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (EAX_446_0379 + 1);
            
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
        ld7875_normal383 = *((uint32_t volatile*)(&frame0.var_m8));
        ld7881_normal384 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld7875_normal383 + 2);
        goto L_bb_338_finally_after;
L_bb_338_finally_after:
        ld7839385 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7839385 + 3);
        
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
    add7861386 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    EAX_457_0387 = add7861386;
    goto L_bb_340;
L_bb_340:
    add7868388 = ESI_24_0377 + 1;
    CL_221_0_low376 = ((uint8_t)(add7868388) & 0x1);
    ESI_24_0377 = add7868388;
    ECX_231_0378 = add7868388;
    EAX_446_0379 = EAX_457_0387;
    goto L_bb_331;
L_bb_343:
    if (((unsigned)EAX_446_0379 == 0x69)) {
        goto L_bb_345;
    } else {
        goto L_bb_344;
    }
L_bb_344:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_446_0379;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call7922389 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_346;
L_bb_345:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call7935390 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_346;
L_bb_346:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7378U);
    call7948391 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7378U));
    DL_230_0_low392 = 0;
    EDX_230_0393 = 0;
    ECX_248_0394 = 0;
    EAX_478_0395 = 0;
    goto L_bb_347;
L_bb_347:
    frame0.var_mC = ECX_248_0394;
    frame0.var_m8 = EAX_478_0395;
    if ((10 <= (unsigned)EDX_230_0393)) {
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
        if (DL_230_0_low392) {
            goto L_bb_351;
        } else {
            goto L_bb_350;
        }
L_bb_350:
        frame0.var_m8 = (EAX_478_0395 + 1);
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
seh_cleanup974:
            goto seh_cleanup975;
seh_cleanup975:
            ld8002823 = frame0.var_m8;
            ld8008824 = frame0.var_mC;
            goto seh_cleanup976;
seh_cleanup976:
            EAX_488_0398 = (ld8002823 + 2);
            t57_204_0399 = ld8008824;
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
    ld8002_normal396 = frame0.var_m8;
    ld8008_normal397 = frame0.var_mC;
    goto L_bb_354_normal;
L_bb_354_normal:
    EAX_488_0398 = (ld8002_normal396 + 2);
    t57_204_0399 = ld8008_normal397;
    goto L_bb_355;
L_bb_355:
    add8012400 = t57_204_0399 + 1;
    DL_230_0_low392 = ((uint8_t)(add8012400) & 0x1);
    EDX_230_0393 = add8012400;
    ECX_248_0394 = add8012400;
    EAX_478_0395 = EAX_488_0398;
    goto L_bb_347;
L_bb_356:
    if (((unsigned)EAX_478_0395 == 0x19)) {
        goto L_bb_358;
    } else {
        goto L_bb_357;
    }
L_bb_357:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_478_0395;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call8028401 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_359;
L_bb_358:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call8041402 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_359;
L_bb_359:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7388U);
    call8054403 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7388U));
    frame0.var_m8 = 0;
    CL_247_0_low404 = 0;
    ESI_33_0405 = 0;
    ECX_257_0406 = 0;
    EAX_489_0407 = 0;
    goto L_bb_360;
L_bb_360:
    frame0.var_mC = ESI_33_0405;
    if ((10 <= (unsigned)ECX_257_0406)) {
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
            if (CL_247_0_low404) {
                goto L_bb_365;
            } else {
                goto L_bb_364;
            }
L_bb_364:
            frame0.var_m8 = (EAX_489_0407 + 1);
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
seh_cleanup978:
                goto seh_cleanup979;
seh_cleanup979:
                ld8103849 = frame0.var_m8;
                ld8109850 = frame0.var_mC;
                goto seh_cleanup980;
seh_cleanup980:
                frame0.var_m8 = (ld8103849 + 2);
                t57_207_0410 = ld8109850;
                EBP_100_0411 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld8103_normal408 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8109_normal409 = *((uint32_t volatile*)(&frame0.var_mC));
        goto L_bb_368_normal;
L_bb_368_normal:
        frame0.var_m8 = (ld8103_normal408 + 2);
        t57_207_0410 = ld8109_normal409;
        EBP_100_0411 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8136412 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0411 + 0x6C))));
    goto L_bb_372;
L_bb_372:
    add8151413 = t57_207_0410 + 1;
    CL_247_0_low404 = ((uint8_t)(add8151413) & 0x1);
    ESI_33_0405 = add8151413;
    ECX_257_0406 = add8151413;
    EAX_489_0407 = ld8136412;
    goto L_bb_360;
L_bb_373:
    if (((unsigned)EAX_489_0407 == 0x4B)) {
        goto L_bb_375;
    } else {
        goto L_bb_374;
    }
L_bb_374:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_489_0407;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call8166414 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_376;
L_bb_375:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call8179415 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_376;
L_bb_376:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7398U);
    call8192416 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7398U));
    DL_245_0_low417 = 0;
    EDX_245_0418 = 0;
    ECX_266_0419 = 0;
    EAX_505_0420 = 0;
    goto L_bb_377;
L_bb_377:
    frame0.var_mC = ECX_266_0419;
    frame0.var_m8 = EAX_505_0420;
    if ((10 <= (unsigned)EDX_245_0418)) {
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
            if (DL_245_0_low417) {
                goto L_bb_382;
            } else {
                goto L_bb_381;
            }
L_bb_381:
            frame0.var_m8 = (EAX_505_0420 + 1);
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
        ld8267_normal421 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8273_normal422 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8267_normal421 + 2);
        goto L_bb_383_finally_after;
L_bb_383_finally_after:
        ld8245423 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8245423 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_386_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup984:
            goto seh_cleanup985;
seh_cleanup985:
            ld8286825 = frame0.var_m8;
            ld8292826 = frame0.var_mC;
            goto seh_cleanup986;
seh_cleanup986:
            EAX_520_0426 = (ld8286825 + 5);
            t57_215_0427 = ld8292826;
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
    ld8286_normal424 = frame0.var_m8;
    ld8292_normal425 = frame0.var_mC;
    goto L_bb_387_normal;
L_bb_387_normal:
    EAX_520_0426 = (ld8286_normal424 + 5);
    t57_215_0427 = ld8292_normal425;
    goto L_bb_388;
L_bb_388:
    add8295428 = t57_215_0427 + 1;
    DL_245_0_low417 = ((uint8_t)(add8295428) & 0x1);
    EDX_245_0418 = add8295428;
    ECX_266_0419 = add8295428;
    EAX_505_0420 = EAX_520_0426;
    goto L_bb_377;
L_bb_389:
    if (((unsigned)EAX_505_0420 == 0x73)) {
        goto L_bb_391;
    } else {
        goto L_bb_390;
    }
L_bb_390:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_505_0420;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call8310429 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_392;
L_bb_391:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call8323430 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_392;
L_bb_392:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A8U);
    call8336431 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A8U));
    DL_254_0_low432 = 0;
    EDX_254_0433 = 0;
    ESI_38_0434 = 0;
    ECX_277_0435 = 0;
    EAX_521_0436 = 0;
    goto L_bb_393;
L_bb_393:
    frame0.var_mC = ECX_277_0435;
    frame0.var_m8 = EAX_521_0436;
    if ((10 <= (unsigned)EDX_254_0433)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(DL_254_0_low432) & 0x1))) == (uint8_t)(0))) {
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
    ld8369437 = frame0.var_m8;
    EAX_524_0438 = ld8369437;
    goto L_bb_398;
L_bb_393_phi_bb_398:
    EAX_524_0438 = EAX_521_0436;
    goto L_bb_398;
L_bb_398:
    if (((unsigned)EAX_524_0438 == 3)) {
        goto L_bb_405;
    } else {
        goto L_bb_399;
    }
L_bb_399:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_524_0438;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call8382439 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_406;
L_bb_400:
    __try {
        add8392440 = ESI_38_0434 + 1;
        frame0.var_m8 = add8392440;
        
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
    ld8405441 = frame0.var_m8;
    goto L_bb_403;
L_bb_403:
    ld8412442 = frame0.var_mC;
    ECX_295_0443 = ld8412442;
    EAX_547_0444 = (ld8405441 + 0x28);
    goto L_bb_404;
L_seh_try_end_57_2:
    __try {
        ECX_295_0443 = ECX_277_0435;
        EAX_547_0444 = add8392440;
        goto L_bb_404;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_402;
    }
L_bb_404:
    add8413445 = EAX_547_0444 + 2;
    add8414446 = ECX_295_0443 + 1;
    DL_254_0_low432 = ((uint8_t)(add8414446) & 0x1);
    EDX_254_0433 = add8414446;
    ESI_38_0434 = add8413445;
    ECX_277_0435 = add8414446;
    EAX_521_0436 = add8413445;
    goto L_bb_393;
L_bb_405:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call8419447 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_406;
L_bb_406:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B8U);
    call8432448 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B8U));
    DL_260_0_low449 = 0;
    EDX_260_0450 = 0;
    ESI_40_0451 = 0;
    ECX_283_0452 = 0;
    EAX_530_0453 = 0;
    goto L_bb_407;
L_bb_407:
    frame0.var_mC = ECX_283_0452;
    frame0.var_m8 = EAX_530_0453;
    if ((10 <= (unsigned)EDX_260_0450)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(DL_260_0_low449) & 0x1))) == (uint8_t)(0))) {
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
    ld8481454 = frame0.var_m8;
    EAX_538_0455 = ld8481454;
    goto L_bb_412;
L_bb_407_phi_bb_412:
    EAX_538_0455 = EAX_530_0453;
    goto L_bb_412;
L_bb_412:
    if (((unsigned)EAX_538_0455 == 8)) {
        goto L_bb_417;
    } else {
        goto L_bb_413;
    }
L_bb_413:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_538_0455;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call8495456 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_418;
L_bb_414:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (ESI_40_0451 + 1);
        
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
    add8539457 = frame0.var_m8 + 3;
    add8540458 = frame0.var_mC + 1;
    DL_260_0_low449 = ((uint8_t)(add8540458) & 0x1);
    EDX_260_0450 = add8540458;
    ESI_40_0451 = add8539457;
    ECX_283_0452 = add8540458;
    EAX_530_0453 = add8539457;
    goto L_bb_407;
L_bb_417:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call8564459 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_418;
L_bb_418:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C8U);
    call8577460 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C8U));
    DL_272_0_low461 = 0;
    EDX_272_0462 = 0;
    ECX_298_0463 = 0;
    EAX_551_0464 = 0;
    goto L_bb_419;
L_bb_419:
    frame0.var_mC = ECX_298_0463;
    frame0.var_m8 = EAX_551_0464;
    if ((10 <= (unsigned)EDX_272_0462)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_272_0_low461) & 0x1))) == (uint8_t)(0))) {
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
    ld8610465 = frame0.var_m8;
    EAX_554_0466 = ld8610465;
    goto L_bb_425;
L_bb_419_phi_bb_425:
    EAX_554_0466 = EAX_551_0464;
    goto L_bb_425;
L_bb_425:
    if (((unsigned)EAX_554_0466 == 6)) {
        goto L_bb_436;
    } else {
        goto L_bb_426;
    }
L_bb_426:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_554_0466;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call8623467 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_437;
L_bb_427:
    __try {
        __try {
            add8634468 = EAX_551_0464 + 1;
            frame0.var_m8 = add8634468;
            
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
        ld8645469 = *((uint32_t volatile*)(&frame0.var_m8));
        add8646470 = ld8645469 + 10;
        frame0.var_m8 = add8646470;
        goto L_bb_430;
L_bb_430:
        ld8657471 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_317_0472 = ld8657471;
        EAX_581_0473 = add8646470;
        goto L_bb_431;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_seh_try_end_60_2:
    __try {
        __try {
            ECX_317_0472 = ECX_298_0463;
            EAX_581_0473 = add8634468;
            goto L_bb_431;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_429;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_431:
    __try {
        add8660474 = EAX_581_0473 + 2;
        frame0.var_m8 = add8660474;
        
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
    ld8670475 = frame0.var_m8;
    goto L_bb_434;
L_bb_434:
    ld8677476 = frame0.var_mC;
    ECX_319_0477 = ld8677476;
    EAX_586_0478 = (ld8670475 + 0x14);
    goto L_bb_435;
L_seh_try_end_59_3:
    __try {
        ECX_319_0477 = ECX_317_0472;
        EAX_586_0478 = add8660474;
        goto L_bb_435;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_435:
    add8679479 = ECX_319_0477 + 1;
    DL_272_0_low461 = ((uint8_t)(add8679479) & 0x1);
    EDX_272_0462 = add8679479;
    ECX_298_0463 = add8679479;
    EAX_551_0464 = (EAX_586_0478 + 3);
    goto L_bb_419;
L_bb_436:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call8684480 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_437;
L_bb_437:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D8U);
    call8697481 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D8U));
    DL_278_0_low482 = 0;
    EDX_278_0483 = 0;
    ESI_46_0484 = 0;
    ECX_304_0485 = 0;
    EAX_560_0486 = 0;
    goto L_bb_438;
L_bb_438:
    frame0.var_mC = ECX_304_0485;
    frame0.var_m8 = EAX_560_0486;
    if ((10 <= (unsigned)EDX_278_0483)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_278_0_low482) & 0x1))) == (uint8_t)(0))) {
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
        ld8833_local_unwind487 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8839_local_unwind488 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8833_local_unwind487 + 2);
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
    ld8746489 = frame0.var_m8;
    EAX_571_0490 = ld8746489;
    goto L_bb_444;
L_bb_438_phi_bb_444:
    EAX_571_0490 = EAX_560_0486;
    goto L_bb_444;
L_bb_444:
    if (((unsigned)EAX_571_0490 == 0x15)) {
        goto L_bb_451;
    } else {
        goto L_bb_445;
    }
L_bb_445:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_571_0490;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call8760491 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_452;
L_bb_446:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (ESI_46_0484 + 1);
            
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
        ld8833_normal492 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8839_normal493 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8833_normal492 + 2);
        goto L_bb_447_finally_after;
L_bb_447_finally_after:
        ld8798494 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8798494 + 3);
        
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
    add8825495 = frame0.var_m8 + 5;
    add8826496 = frame0.var_mC + 1;
    DL_278_0_low482 = ((uint8_t)(add8826496) & 0x1);
    EDX_278_0483 = add8826496;
    ESI_46_0484 = add8825495;
    ECX_304_0485 = add8826496;
    EAX_560_0486 = add8825495;
    goto L_bb_438;
L_bb_451:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call8869497 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_452;
L_bb_452:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E8U);
    call8882498 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E8U));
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
seh_cleanup991:
            goto seh_cleanup992;
seh_cleanup992:
            ld8917827 = frame0.var_m8;
            goto seh_cleanup993;
seh_cleanup993:
            add8918828 = ld8917827 + 2;
            frame0.var_m8 = add8918828;
            EAX_593_0501 = add8918828;
            EBP_116_0502 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8917_normal499 = frame0.var_m8;
    goto L_bb_456_normal;
L_bb_456_normal:
    add8918_normal500 = ld8917_normal499 + 2;
    frame0.var_m8 = add8918_normal500;
    EAX_593_0501 = add8918_normal500;
    EBP_116_0502 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_457;
L_bb_457:
    add8925503 = EBP_116_0502 + -116;
    if (((unsigned)EAX_593_0501 == 2)) {
        goto L_bb_459;
    } else {
        goto L_bb_458;
    }
L_bb_458:
    sub8932504 = add8925503 - 4;
    *(uint32_t *)((void*)sub8932504) = EAX_593_0501;
    *(uint32_t *)((void*)(sub8932504 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call8939505 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_460;
L_bb_459:
    *(uint32_t *)((void*)(add8925503 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call8952506 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_460;
L_bb_460:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F8U);
    call8965507 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F8U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_116_0502 + 0x6C)))) = 0;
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
seh_cleanup995:
                goto seh_cleanup996;
seh_cleanup996:
                ld9000851 = frame0.var_m8;
                goto seh_cleanup997;
seh_cleanup997:
                frame0.var_m8 = (ld9000851 + 2);
                EBP_117_0509 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld9000_normal508 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_468_normal;
L_bb_468_normal:
        frame0.var_m8 = (ld9000_normal508 + 2);
        EBP_117_0509 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9027510 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_117_0509 + 0x6C))));
    goto L_bb_471;
L_bb_471:
    if (((unsigned)ld9027510 == 7)) {
        goto L_bb_474;
    } else {
        goto L_bb_472;
    }
L_bb_472:
    *(uint32_t *)((char*)&frame0 + 36) = ld9027510;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9042511 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_475;
L_bb_474:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9068512 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_475;
L_bb_475:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7408U);
    call9081513 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7408U));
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
        ld9136_normal514 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9136_normal514 + 2);
        goto L_bb_478_finally_after;
L_bb_478_finally_after:
        ld9114515 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9114515 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_481_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1001:
            goto seh_cleanup1002;
seh_cleanup1002:
            ld9149829 = frame0.var_m8;
            goto seh_cleanup1003;
seh_cleanup1003:
            add9150830 = ld9149829 + 5;
            frame0.var_m8 = add9150830;
            EAX_622_0518 = add9150830;
            EBP_121_0519 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9149_normal516 = frame0.var_m8;
    goto L_bb_482_normal;
L_bb_482_normal:
    add9150_normal517 = ld9149_normal516 + 5;
    frame0.var_m8 = add9150_normal517;
    EAX_622_0518 = add9150_normal517;
    EBP_121_0519 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_483;
L_bb_483:
    add9157520 = EBP_121_0519 + -116;
    if (((unsigned)EAX_622_0518 == 0xB)) {
        goto L_bb_485;
    } else {
        goto L_bb_484;
    }
L_bb_484:
    sub9164521 = add9157520 - 4;
    *(uint32_t *)((void*)sub9164521) = EAX_622_0518;
    *(uint32_t *)((void*)(sub9164521 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9171522 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_486;
L_bb_485:
    *(uint32_t *)((void*)(add9157520 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9184523 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_486;
L_bb_486:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7418U);
    call9197524 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7418U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0519 + 0x6C)))) = 0;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0519 + 0x68)))) = 1;
    ld9222525 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0519 + 100))));
    if (((unsigned)ld9222525 == 0)) {
        goto L_bb_496;
    } else {
        goto L_bb_487;
    }
L_bb_487:
    if (((unsigned)ld9222525 != 1)) {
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
    ld9239526 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0519 + 0x6C))));
    EAX_633_0529 = ld9239526;
    goto L_bb_494;
L_bb_492:
    ld9245527 = frame0.var_m8;
    goto L_bb_493;
L_bb_493:
    add9246528 = ld9245527 + 0x2A;
    frame0.var_m8 = add9246528;
    EAX_633_0529 = add9246528;
    goto L_bb_494;
L_bb_487_phi_bb_494:
    EAX_633_0529 = 0;
    goto L_bb_494;
L_bb_494:
    if (((unsigned)EAX_633_0529 != 0)) {
        goto L_bb_494_phi_bb_497;
    } else {
        goto L_bb_495;
    }
L_bb_495:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9257530 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_498;
L_bb_496:
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0519 + 0x6C)))) = 100;
    EAX_635_0531 = 100;
    goto L_bb_497;
L_bb_494_phi_bb_497:
    EAX_635_0531 = EAX_633_0529;
    goto L_bb_497;
L_bb_497:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_635_0531;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9278532 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_498;
L_bb_498:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7428U);
    call9292533 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7428U));
    frame0.var_m8 = 0;
    ld9312534 = frame0.var_m10;
    if (((unsigned)ld9312534 == 0)) {
        goto L_bb_506;
    } else {
        goto L_bb_499;
    }
L_bb_499:
    if (((unsigned)ld9312534 != 1)) {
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
    ld9342535 = frame0.var_m8;
    EAX_643_0536 = ld9342535;
    goto L_bb_504;
L_bb_499_phi_bb_504:
    EAX_643_0536 = 0;
    goto L_bb_504;
L_bb_504:
    if (((unsigned)EAX_643_0536 != 2)) {
        goto L_bb_504_phi_bb_507;
    } else {
        goto L_bb_505;
    }
L_bb_505:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9361537 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_508;
L_bb_506:
    frame0.var_m8 = 100;
    EAX_646_0538 = 100;
    goto L_bb_507;
L_bb_504_phi_bb_507:
    EAX_646_0538 = EAX_643_0536;
    goto L_bb_507;
L_bb_507:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_646_0538;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9382539 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_508;
L_bb_508:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7438U);
    call9395540 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7438U));
    frame0.var_m8 = 0;
    ld9416541 = frame0.var_m10;
    if (((unsigned)ld9416541 == 0)) {
        goto L_bb_523;
    } else {
        goto L_bb_509;
    }
L_bb_509:
    if (((unsigned)ld9416541 != 1)) {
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
    ld9432542 = frame0.var_m8;
    EAX_664_0549 = ld9432542;
    goto L_bb_521;
L_bb_515:
    __try {
        ld9440543 = *((uint32_t volatile*)(&frame0.var_m8));
        add9441544 = ld9440543 + 10;
        frame0.var_m8 = add9441544;
        goto L_bb_516;
L_bb_516:
        add9448545 = add9441544 + 2;
        frame0.var_m8 = add9448545;
        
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
    ld9459546 = frame0.var_m8;
    EAX_662_0547 = (ld9459546 + 0x14);
    goto L_bb_520;
L_seh_try_end_70_3:
    __try {
        EAX_662_0547 = add9448545;
        goto L_bb_520;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_518;
    }
L_bb_520:
    add9462548 = EAX_662_0547 + 3;
    frame0.var_m8 = add9462548;
    EAX_664_0549 = add9462548;
    goto L_bb_521;
L_bb_509_phi_bb_521:
    EAX_664_0549 = 0;
    goto L_bb_521;
L_bb_521:
    if (((unsigned)EAX_664_0549 != 0)) {
        goto L_bb_521_phi_bb_524;
    } else {
        goto L_bb_522;
    }
L_bb_522:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9472550 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_525;
L_bb_523:
    frame0.var_m8 = 100;
    EAX_666_0551 = 100;
    goto L_bb_524;
L_bb_521_phi_bb_524:
    EAX_666_0551 = EAX_664_0549;
    goto L_bb_524;
L_bb_524:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_666_0551;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9493552 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_525;
L_bb_525:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7448U);
    call9507553 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7448U));
    frame0.var_m8 = 0;
    ld9527554 = frame0.var_m10;
    if (((unsigned)ld9527554 == 0)) {
        goto L_bb_535;
    } else {
        goto L_bb_526;
    }
L_bb_526:
    if (((unsigned)ld9527554 != 1)) {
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
        ld9562_local_unwind555 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9562_local_unwind555 + 2);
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
    ld9556556 = frame0.var_m8;
    EAX_674_0557 = ld9556556;
    goto L_bb_532;
L_bb_526_phi_bb_532:
    EAX_674_0557 = 0;
    goto L_bb_532;
L_bb_532:
    if (((unsigned)EAX_674_0557 != 6)) {
        goto L_bb_532_phi_bb_536;
    } else {
        goto L_bb_533;
    }
L_bb_533:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9575558 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_537;
L_bb_535:
    frame0.var_m8 = 100;
    EAX_677_0559 = 100;
    goto L_bb_536;
L_bb_532_phi_bb_536:
    EAX_677_0559 = EAX_674_0557;
    goto L_bb_536;
L_bb_536:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_677_0559;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9609560 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_537;
L_bb_537:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7458U);
    call9622561 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7458U));
    frame0.var_m8 = 0;
    ld9643562 = frame0.var_m10;
    if (((unsigned)ld9643562 == 0)) {
        goto L_bb_547;
    } else {
        goto L_bb_538;
    }
L_bb_538:
    if (((unsigned)ld9643562 != 1)) {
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
seh_cleanup1008:
            goto seh_cleanup1009;
seh_cleanup1009:
            ld9676831 = frame0.var_m8;
            goto seh_cleanup1010;
seh_cleanup1010:
            add9677832 = ld9676831 + 2;
            frame0.var_m8 = add9677832;
            EAX_690_0565 = add9677832;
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
    ld9676_normal563 = frame0.var_m8;
    goto L_bb_543_normal;
L_bb_543_normal:
    add9677_normal564 = ld9676_normal563 + 2;
    frame0.var_m8 = add9677_normal564;
    EAX_690_0565 = add9677_normal564;
    goto L_bb_544;
L_bb_544:
    EAX_691_0566 = EAX_690_0565;
    goto L_bb_545;
L_bb_538_phi_bb_545:
    EAX_691_0566 = 0;
    goto L_bb_545;
L_bb_545:
    if (((unsigned)EAX_691_0566 != 3)) {
        goto L_bb_545_phi_bb_548;
    } else {
        goto L_bb_546;
    }
L_bb_546:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9688567 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_549;
L_bb_547:
    frame0.var_m8 = 100;
    EAX_693_0568 = 100;
    goto L_bb_548;
L_bb_545_phi_bb_548:
    EAX_693_0568 = EAX_691_0566;
    goto L_bb_548;
L_bb_548:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_693_0568;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9709569 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_549;
L_bb_549:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7468U);
    call9723570 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7468U));
    frame0.var_m8 = 0;
    ld9743571 = frame0.var_m10;
    if (((unsigned)ld9743571 == 0)) {
        goto L_bb_562;
    } else {
        goto L_bb_550;
    }
L_bb_550:
    if (((unsigned)ld9743571 != 1)) {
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
seh_cleanup1012:
                goto seh_cleanup1013;
seh_cleanup1013:
                ld9776852 = frame0.var_m8;
                goto seh_cleanup1014;
seh_cleanup1014:
                frame0.var_m8 = (ld9776852 + 2);
                EBP_139_0573 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld9776_normal572 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_556_normal;
L_bb_556_normal:
        frame0.var_m8 = (ld9776_normal572 + 2);
        EBP_139_0573 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9803574 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_139_0573 + 0x6C))));
    EAX_708_0575 = ld9803574;
    goto L_bb_560;
L_bb_550_phi_bb_560:
    EAX_708_0575 = 0;
    goto L_bb_560;
L_bb_560:
    if (((unsigned)EAX_708_0575 != 8)) {
        goto L_bb_560_phi_bb_563;
    } else {
        goto L_bb_561;
    }
L_bb_561:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9822576 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_564;
L_bb_562:
    frame0.var_m8 = 100;
    EAX_710_0577 = 100;
    goto L_bb_563;
L_bb_560_phi_bb_563:
    EAX_710_0577 = EAX_708_0575;
    goto L_bb_563;
L_bb_563:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_710_0577;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9843578 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_564;
L_bb_564:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7478U);
    call9857579 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7478U));
    frame0.var_m8 = 0;
    ld9877580 = frame0.var_m10;
    if (((unsigned)ld9877580 == 0)) {
        goto L_bb_577;
    } else {
        goto L_bb_565;
    }
L_bb_565:
    if (((unsigned)ld9877580 != 1)) {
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
        ld9930_normal581 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9930_normal581 + 2);
        goto L_bb_569_finally_after;
L_bb_569_finally_after:
        ld9908582 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9908582 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_572_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1018:
            goto seh_cleanup1019;
seh_cleanup1019:
            ld9943833 = frame0.var_m8;
            goto seh_cleanup1020;
seh_cleanup1020:
            add9944834 = ld9943833 + 5;
            frame0.var_m8 = add9944834;
            EAX_724_0585 = add9944834;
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
    ld9943_normal583 = frame0.var_m8;
    goto L_bb_573_normal;
L_bb_573_normal:
    add9944_normal584 = ld9943_normal583 + 5;
    frame0.var_m8 = add9944_normal584;
    EAX_724_0585 = add9944_normal584;
    goto L_bb_574;
L_bb_574:
    EAX_725_0586 = EAX_724_0585;
    goto L_bb_575;
L_bb_565_phi_bb_575:
    EAX_725_0586 = 0;
    goto L_bb_575;
L_bb_575:
    if (((unsigned)EAX_725_0586 != 0xC)) {
        goto L_bb_575_phi_bb_578;
    } else {
        goto L_bb_576;
    }
L_bb_576:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call9955587 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_579;
L_bb_577:
    frame0.var_m8 = 100;
    EAX_727_0588 = 100;
    goto L_bb_578;
L_bb_575_phi_bb_578:
    EAX_727_0588 = EAX_725_0586;
    goto L_bb_578;
L_bb_578:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_727_0588;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call9976589 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_579;
L_bb_579:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7488U);
    call9990590 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7488U));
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
        call1001113746591 = sub_401000(0);
        goto L_bb_580_seh_cont;
L_bb_580_seh_cont:
        frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1001113746591 != 0)) & 0x1))))) & 0x61) + 3);
        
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
seh_cleanup1022:
            goto seh_cleanup1023;
seh_cleanup1023:
            ld10076835 = frame0.var_m8;
            if (((unsigned)frame0.var_m2C != 0)) {
                goto seh_cleanup1024;
            } else {
                goto seh_cleanup1026;
            }
seh_cleanup1024:
            goto seh_cleanup1025;
seh_cleanup1025:
            goto seh_cleanup_done1027;
seh_cleanup1026:
            frame0.var_m8 = (ld10076835 + 5);
            goto seh_cleanup1025;
seh_cleanup_done1027:;
        }
    }
L_bb_584_normal:
    ld10076_normal592 = frame0.var_m8;
    if (((unsigned)frame0.var_m2C != 0)) {
        goto L_bb_581_finally_after;
    } else {
        goto L_bb_585_normal;
    }
L_bb_585_normal:
    frame0.var_m8 = (ld10076_normal592 + 5);
    goto L_bb_581_finally_after;
L_bb_581_finally_after:
    ld10048593 = frame0.var_m8;
    goto L_bb_582;
L_bb_582:
    if (((unsigned)ld10048593 == 8)) {
        goto L_bb_587;
    } else {
        goto L_bb_583;
    }
L_bb_583:
    *(uint32_t *)((char*)&frame0 + 36) = ld10048593;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call10061594 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_588;
L_bb_587:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call10095595 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_588;
L_bb_588:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7498U);
    call10108596 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7498U));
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
        EDI_1_0597 = 0;
        ESI_51_0598 = 0;
        neverd_seh_normal = 1;
        goto L_bb_590;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1029:
            goto seh_cleanup1030;
seh_cleanup1030:
            ld10220836 = frame0.var_m8;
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
            frame0.var_m8 = (ld10220836 + 5);
            goto seh_cleanup1032;
seh_cleanup_done1034:;
        }
    }
L_bb_590:
    neverd_seh_normal = 0;
    __try {
        if ((10 <= (unsigned)ESI_51_0598)) {
            goto L_bb_593;
        } else {
            goto L_bb_591;
        }
L_bb_591:
        *(uint32_t*)((char*)&frame0 + 36) = ESI_51_0598;
        call1014213747599 = sub_401000(ESI_51_0598);
        goto L_bb_591_seh_cont;
L_bb_591_seh_cont:
        if (((unsigned)call1014213747599 != (unsigned)ESI_51_0598)) {
            neverd_seh_normal = 1;
            goto L_bb_597;
        } else {
            goto L_bb_592;
        }
L_bb_592:
        frame0.var_m8 = (EDI_1_0597 + 3);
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
seh_cleanup1036:
            goto seh_cleanup1037;
seh_cleanup1037:
            ld10220836 = frame0.var_m8;
            if (((unsigned)frame0.var_m30 != 0)) {
                goto seh_cleanup1038;
            } else {
                goto seh_cleanup1040;
            }
seh_cleanup1038:
            goto seh_cleanup1039;
seh_cleanup1039:
            goto seh_cleanup_done1041;
seh_cleanup1040:
            frame0.var_m8 = (ld10220836 + 5);
            goto seh_cleanup1039;
seh_cleanup_done1041:;
        }
    }
L_bb_598_normal:
    ld10220_normal600 = frame0.var_m8;
    if (((unsigned)frame0.var_m30 != 0)) {
        goto L_bb_594_finally_after;
    } else {
        goto L_bb_599_normal;
    }
L_bb_599_normal:
    frame0.var_m8 = (ld10220_normal600 + 5);
    goto L_bb_594_finally_after;
L_bb_594_finally_after:
    ld10178601 = frame0.var_m8;
    goto L_bb_595;
L_bb_595:
    if (((unsigned)ld10178601 == 8)) {
        goto L_bb_601;
    } else {
        goto L_bb_596;
    }
L_bb_596:
    *(uint32_t *)((char*)&frame0 + 36) = ld10178601;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call10191602 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_602;
L_bb_597:
    neverd_seh_normal = 0;
    __try {
        add10202603 = EDI_1_0597 + 100;
        frame0.var_m8 = add10202603;
        add10209604 = ESI_51_0598 + 1;
        frame0.var_mC = add10209604;
        EDI_1_0597 = add10202603;
        ESI_51_0598 = add10209604;
        neverd_seh_normal = 1;
        goto L_bb_590;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1042:
            goto seh_cleanup1043;
seh_cleanup1043:
            ld10220836 = frame0.var_m8;
            if (((unsigned)frame0.var_m30 != 0)) {
                goto seh_cleanup1044;
            } else {
                goto seh_cleanup1046;
            }
seh_cleanup1044:
            goto seh_cleanup1045;
seh_cleanup1045:
            goto seh_cleanup_done1047;
seh_cleanup1046:
            frame0.var_m8 = (ld10220836 + 5);
            goto seh_cleanup1045;
seh_cleanup_done1047:;
        }
    }
L_bb_601:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call10239605 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_602;
L_bb_602:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A8U);
    call10252606 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A8U));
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
        ld10277607 = *((uint32_t volatile*)(&frame0.var_m10));
        frame0.var_m8 = 100;
        if (((unsigned)ld10277607 != 1)) {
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
seh_cleanup1048:
            goto seh_cleanup1049;
seh_cleanup1049:
            ld10336837 = frame0.var_m8;
            if (((unsigned)frame0.var_m34 != 0)) {
                goto seh_cleanup1050;
            } else {
                goto seh_cleanup1052;
            }
seh_cleanup1050:
            goto seh_cleanup1051;
seh_cleanup1051:
            goto seh_cleanup_done1053;
seh_cleanup1052:
            frame0.var_m8 = (ld10336837 + 5);
            goto seh_cleanup1051;
seh_cleanup_done1053:;
        }
    }
L_bb_609_normal:
    ld10336_normal608 = frame0.var_m8;
    if (((unsigned)frame0.var_m34 != 0)) {
        goto L_bb_606_finally_after;
    } else {
        goto L_bb_610_normal;
    }
L_bb_610_normal:
    frame0.var_m8 = (ld10336_normal608 + 5);
    goto L_bb_606_finally_after;
L_bb_606_finally_after:
    ld10308609 = frame0.var_m8;
    goto L_bb_607;
L_bb_607:
    if (((unsigned)ld10308609 == 8)) {
        goto L_bb_612;
    } else {
        goto L_bb_608;
    }
L_bb_608:
    *(uint32_t *)((char*)&frame0 + 36) = ld10308609;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call10321610 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_613;
L_bb_612:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call10355611 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_613;
L_bb_613:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B8U);
    call10368612 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B8U));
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
            call1039413748613 = sub_401000(0);
            goto L_bb_615_seh_cont;
L_bb_615_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1039413748613 != 0)) & 0x1))))) & 0x61) + 3);
            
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
seh_cleanup1055:
                goto seh_cleanup1056;
seh_cleanup1056:
                ld10457853 = frame0.var_m8;
                if (((unsigned)frame0.var_m38 != 0)) {
                    goto seh_cleanup1057;
                } else {
                    goto seh_cleanup1059;
                }
seh_cleanup1057:
                goto seh_cleanup1058;
seh_cleanup1058:
                goto seh_cleanup_done1060;
seh_cleanup1059:
                frame0.var_m8 = (ld10457853 + 5);
                goto seh_cleanup1058;
seh_cleanup_done1060:;
            }
        }
L_bb_619_normal:
        neverd_seh_normal = 0;
        ld10457_normal614 = *((uint32_t volatile*)(&frame0.var_m8));
        ld10463_normal615 = *((uint32_t volatile*)(&frame0.var_m38));
        if (((unsigned)ld10463_normal615 != 0)) {
            goto L_bb_616_finally_after;
        } else {
            goto L_bb_620_normal;
        }
L_bb_620_normal:
        frame0.var_m8 = (ld10457_normal614 + 5);
        goto L_bb_616_finally_after;
L_bb_616_finally_after:
        ld10431616 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_617;
L_bb_617:
        *(uint32_t*)((char*)&frame0 + 36) = ld10431616;
        call1043813749617 = sub_401000(ld10431616);
        goto L_bb_617_seh_cont;
L_bb_617_seh_cont:
        if (((unsigned)call1043813749617 != (unsigned)ld10431616)) {
            goto L_bb_622;
        } else {
            goto L_bb_618;
        }
L_bb_618:
        ESI_56_0618 = (ld10431616 + 3);
        goto L_bb_623;
L_bb_622:
        ESI_56_0618 = (ld10431616 + 100);
        goto L_bb_623;
L_bb_623:
        frame0.var_m8 = ESI_56_0618;
        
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
seh_cleanup1062:
            goto seh_cleanup1063;
seh_cleanup1063:
            ld10526838 = frame0.var_m8;
            if (((unsigned)frame0.var_m3C != 0)) {
                goto seh_cleanup1064;
            } else {
                goto seh_cleanup1066;
            }
seh_cleanup1064:
            goto seh_cleanup1065;
seh_cleanup1065:
            goto seh_cleanup_done1067;
seh_cleanup1066:
            frame0.var_m8 = (ld10526838 + 5);
            goto seh_cleanup1065;
seh_cleanup_done1067:;
        }
    }
L_bb_627_normal:
    ld10526_normal619 = frame0.var_m8;
    if (((unsigned)frame0.var_m3C != 0)) {
        goto L_bb_624_finally_after;
    } else {
        goto L_bb_628_normal;
    }
L_bb_628_normal:
    frame0.var_m8 = (ld10526_normal619 + 5);
    goto L_bb_624_finally_after;
L_bb_624_finally_after:
    ld10498620 = frame0.var_m8;
    goto L_bb_625;
L_bb_625:
    if (((unsigned)ld10498620 == 0x10)) {
        goto L_bb_630;
    } else {
        goto L_bb_626;
    }
L_bb_626:
    *(uint32_t *)((char*)&frame0 + 36) = ld10498620;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call10511621 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_631;
L_bb_630:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call10545622 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_631;
L_bb_631:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C8U);
    call10558623 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C8U));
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
            call1058413750624 = sub_401000(0);
            goto L_bb_633_seh_cont;
L_bb_633_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1058413750624 != 0)) & 0x1))))) & 0x61) + 3);
            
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
seh_cleanup1069:
                goto seh_cleanup1070;
seh_cleanup1070:
                if (((unsigned)frame0.var_m40 != 0)) {
                    goto seh_cleanup1071;
                } else {
                    goto seh_cleanup1072;
                }
seh_cleanup1071:
                goto seh_cleanup_done1073;
seh_cleanup1072:
                frame0.var_m8 += 5;
                neverd_seh_normal = 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_642;
                #endif
seh_cleanup_done1073:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_640_normal:
        neverd_seh_normal = 0;
        ld10681_normal625 = *((uint32_t volatile*)(&frame0.var_m40));
        if (((unsigned)ld10681_normal625 != 0)) {
            goto L_bb_635;
        } else {
            goto L_bb_641_normal;
        }
L_bb_641_normal:
        ld10689_normal626 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10689_normal626 + 5);
        neverd_seh_normal = 1;
        goto L_bb_642;
L_bb_635:
        ld10622627 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10622627 + 100);
        neverd_seh_normal = 1;
        goto L_bb_636;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1076:
            goto seh_cleanup1077;
seh_cleanup1077:
            ld10703839 = frame0.var_m8;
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
            frame0.var_m8 = (ld10703839 + 5);
            goto seh_cleanup1079;
seh_cleanup_done1081:;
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
seh_cleanup1083:
            goto seh_cleanup1084;
seh_cleanup1084:
            ld10703839 = frame0.var_m8;
            if (((unsigned)frame0.var_m44 != 0)) {
                goto seh_cleanup1085;
            } else {
                goto seh_cleanup1087;
            }
seh_cleanup1085:
            goto seh_cleanup1086;
seh_cleanup1086:
            goto seh_cleanup_done1088;
seh_cleanup1087:
            frame0.var_m8 = (ld10703839 + 5);
            goto seh_cleanup1086;
seh_cleanup_done1088:;
        }
    }
L_bb_644_normal:
    ld10703_normal628 = frame0.var_m8;
    if (((unsigned)frame0.var_m44 != 0)) {
        goto L_bb_637_finally_after;
    } else {
        goto L_bb_645_normal;
    }
L_bb_645_normal:
    frame0.var_m8 = (ld10703_normal628 + 5);
    goto L_bb_637_finally_after;
L_bb_637_finally_after:
    ld10652629 = frame0.var_m8;
    goto L_bb_638;
L_bb_638:
    if (((unsigned)ld10652629 == 0xD)) {
        goto L_bb_647;
    } else {
        goto L_bb_639;
    }
L_bb_639:
    *(uint32_t *)((char*)&frame0 + 36) = ld10652629;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call10665630 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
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
seh_cleanup1089:
            goto seh_cleanup1090;
seh_cleanup1090:
            ld10703839 = frame0.var_m8;
            if (((unsigned)frame0.var_m44 != 0)) {
                goto seh_cleanup1091;
            } else {
                goto seh_cleanup1093;
            }
seh_cleanup1091:
            goto seh_cleanup1092;
seh_cleanup1092:
            goto seh_cleanup_done1094;
seh_cleanup1093:
            frame0.var_m8 = (ld10703839 + 5);
            goto seh_cleanup1092;
seh_cleanup_done1094:;
        }
    }
L_bb_647:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call10722631 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_648;
L_bb_648:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D8U);
    call10735632 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D8U));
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
        ld10770633 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld10775634 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld10780635 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld10770633, ld10775634, (const uintptr_t *)(uintptr_t)(ld10780635));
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
    ld10805637 = frame0.var_m8;
    EAX_808_0641 = ld10805637;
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
        ld10824638 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10824638 + 3);
        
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
seh_cleanup1095:
            goto seh_cleanup1096;
seh_cleanup1096:
            ld10879840 = frame0.var_m8;
            if (((unsigned)frame0.var_m48 != 0)) {
                goto seh_cleanup1097;
            } else {
                goto seh_cleanup1099;
            }
seh_cleanup1097:
            goto seh_cleanup1098;
seh_cleanup1098:
            goto seh_cleanup_done1100;
seh_cleanup1099:
            frame0.var_m8 = (ld10879840 + 5);
            goto seh_cleanup1098;
seh_cleanup_done1100:;
        }
    }
L_bb_658_normal:
    ld10879_normal639 = frame0.var_m8;
    if (((unsigned)frame0.var_m48 != 0)) {
        goto L_bb_654_finally_after;
    } else {
        goto L_bb_659_normal;
    }
L_bb_659_normal:
    frame0.var_m8 = (ld10879_normal639 + 5);
    goto L_bb_654_finally_after;
L_bb_654_finally_after:
    ld10849640 = frame0.var_m8;
    goto L_bb_655;
L_bb_655:
    EAX_808_0641 = ld10849640;
    goto L_bb_656;
L_bb_656:
    if (((unsigned)EAX_808_0641 == 9)) {
        goto L_bb_661;
    } else {
        goto L_bb_657;
    }
L_bb_657:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_808_0641;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call10864642 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_662;
L_bb_661:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call10898643 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_662;
L_bb_662:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E8U);
    call10911644 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E8U));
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
seh_cleanup1102:
            goto seh_cleanup1103;
seh_cleanup1103:
            if (((unsigned)frame0.var_m4C != 0)) {
                goto seh_cleanup1104;
            } else {
                goto seh_cleanup1106;
            }
seh_cleanup1104:
            goto seh_cleanup1105;
seh_cleanup1105:
            goto seh_cleanup_done1113;
seh_cleanup1106:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            seh_inner_normal879 = 0;
            __try {
                frame0.var_m50 = 1;
                ld10993842 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld10993842 + 3);
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal879 = 1;
            } __finally {
                if (!seh_inner_normal879) {
seh_cleanup1115:
                    goto seh_cleanup1116;
seh_cleanup1116:
                    ld11024_nested841 = frame0.var_m8;
                    if (((unsigned)frame0.var_m50 != 0)) {
                        goto seh_cleanup1117;
                    } else {
                        goto seh_cleanup1119;
                    }
seh_cleanup1117:
                    goto seh_cleanup1118;
seh_cleanup1118:
                    goto seh_cleanup_done1120;
seh_cleanup1119:
                    frame0.var_m8 = (ld11024_nested841 + 5);
                    goto seh_cleanup1118;
seh_cleanup_done1120:;
                }
            }
            goto seh_cleanup1107;
seh_cleanup1107:
            frame0.var_m50 = 0;
            goto seh_cleanup1108;
seh_cleanup1108:
            ld11024_normal843 = frame0.var_m8;
            if (((unsigned)frame0.var_m50 != 0)) {
                goto seh_cleanup1109;
            } else {
                goto seh_cleanup1112;
            }
seh_cleanup1109:
            goto seh_cleanup1110;
seh_cleanup1110:
            goto seh_cleanup1111;
seh_cleanup1111:
            goto seh_cleanup1105;
seh_cleanup1112:
            frame0.var_m8 = (ld11024_normal843 + 5);
            goto seh_cleanup1110;
seh_cleanup_done1113:;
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
        ld10993_normal645 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10993_normal645 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_670_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1123:
            goto seh_cleanup1124;
seh_cleanup1124:
            ld11024844 = frame0.var_m8;
            if (((unsigned)frame0.var_m50 != 0)) {
                goto seh_cleanup1125;
            } else {
                goto seh_cleanup1127;
            }
seh_cleanup1125:
            goto seh_cleanup1126;
seh_cleanup1126:
            goto seh_cleanup_done1128;
seh_cleanup1127:
            frame0.var_m8 = (ld11024844 + 5);
            goto seh_cleanup1126;
seh_cleanup_done1128:;
        }
    }
L_bb_670_normal:
    frame0.var_m50 = 0;
    goto L_bb_671_normal_normal;
L_bb_671_normal_normal:
    ld11024_normal_normal646 = frame0.var_m8;
    if (((unsigned)frame0.var_m50 != 0)) {
        goto L_bb_664_finally_after;
    } else {
        goto L_bb_672_normal_normal;
    }
L_bb_672_normal_normal:
    frame0.var_m8 = (ld11024_normal_normal646 + 5);
    goto L_bb_664_finally_after;
L_bb_664_finally_after:
    ld10952647 = frame0.var_m8;
    goto L_bb_665;
L_bb_665:
    if (((unsigned)ld10952647 == 9)) {
        goto L_bb_676;
    } else {
        goto L_bb_666;
    }
L_bb_666:
    *(uint32_t *)((char*)&frame0 + 36) = ld10952647;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call10965648 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_677;
L_bb_676:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call11049649 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_677;
L_bb_677:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F8U);
    call11062650 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F8U));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU);
    call11075651 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7508U);
    call11088652 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7508U));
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
        ld11123653 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11128654 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11133655 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11123653, ld11128654, (const uintptr_t *)(uintptr_t)(ld11133655));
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
    ld11158657 = frame0.var_m8;
    EAX_841_0666 = ld11158657;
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
        ld11173658 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11173658 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11196659 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11201660 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11206661 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11196659, ld11201660, (const uintptr_t *)(uintptr_t)(ld11206661));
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
    ld11231663 = frame0.var_m8;
    EAX_840_0665 = ld11231663;
    goto L_bb_686;
L_bb_685:
    add11245664 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    EAX_840_0665 = add11245664;
    goto L_bb_686;
L_bb_686:
    EAX_841_0666 = EAX_840_0665;
    goto L_bb_687;
L_bb_687:
    if (((unsigned)EAX_841_0666 == 9)) {
        goto L_bb_689;
    } else {
        goto L_bb_688;
    }
L_bb_688:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_841_0666;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call11265667 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_690;
L_bb_689:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call11278668 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_690;
L_bb_690:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7518U);
    call11291669 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7518U));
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
        ld11311670 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11311670 + 1);
        goto L_bb_696;
L_bb_696:
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11335671 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11340672 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11345673 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11335671, ld11340672, (const uintptr_t *)(uintptr_t)(ld11345673));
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
    ld11369675 = frame0.var_m8;
    EAX_853_0677 = ld11369675;
    goto L_bb_700;
L_bb_699:
    add11376676 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_853_0677 = add11376676;
    goto L_bb_700;
L_bb_700:
    if (((unsigned)EAX_853_0677 == 3)) {
        goto L_bb_702;
    } else {
        goto L_bb_701;
    }
L_bb_701:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_853_0677;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call11396678 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_703;
L_bb_702:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call11409679 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_703;
L_bb_703:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7528U);
    call11422680 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7528U));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU);
    call11435681 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7538U);
    call11448682 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7538U));
    frame0.var_mF8 = 0;
    frame0.var_mFC = 0;
    frame0.var_m100 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    ld11470683 = 0;
    for (unsigned image_byte917 = 0; image_byte917 < 4; ++image_byte917)
        ((uint8_t*)&ld11470683)[image_byte917] = ((volatile uint8_t*)(unk_400000 + 28856))[image_byte917];
    call11475684 = _controlfp_s(((char*)&frame0 + 244), 0, 0);
    frame0.var_m104 = 0x8001F;
    and11494685 = (*(uint32_t *)((char*)&frame0 + 244)) & -5;
    frame0.var_m108 = and11494685;
    frame0.var_m10C = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11513686 = _controlfp_s(((char*)&frame0 + 244), and11494685, 0x8001F);
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_704;
L_bb_704:
    __try {
        memptr11532687 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 32))));
        *(uint64_t*)memptr11532687 = 0x7E444ECD0D33972B;
        call1154213755688 = sub_401010(0xD33972B, 0x7E444ECD);
        goto L_bb_704_seh_cont;
L_bb_704_seh_cont:
        x87_narrow689 = neverd_x87_narrow64((long double)call1154213755688);
        v690 = 0;
        { double bitcast_source918 = x87_narrow689;
            __builtin_memcpy(&v690, &bitcast_source918, 8);
        }
        *(uint64_t*)((char*)&frame0 + 120) = v690;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_705;
L_bb_705:
        __try {
            memptr11564691 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 32))));
            *(uint64_t*)memptr11564691 = 0x3FF0000000000000;
            call1157413756692 = sub_401010(0, 0x3FF00000);
            goto L_bb_705_seh_cont;
L_bb_705_seh_cont:
            x87_narrow11587693 = neverd_x87_narrow64((long double)call1157413756692);
            v694 = 0;
            { double bitcast_source919 = x87_narrow11587693;
                __builtin_memcpy(&v694, &bitcast_source919, 8);
            }
            *(uint64_t*)((char*)&frame0 + 120) = v694;
            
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
        ld11598695 = *((uint32_t volatile*)(&frame0.var_m8));
        add11600696 = ld11598695 + 3;
        frame0.var_m8 = add11600696;
        goto L_bb_708;
L_bb_708:
        ld11606697 = 0;
        for (unsigned image_byte920 = 0; image_byte920 < 4; ++image_byte920)
            ((uint8_t*)&ld11606697)[image_byte920] = ((volatile uint8_t*)(unk_400000 + 28856))[image_byte920];
        EDI_10_0698 = ld11606697;
        ESI_68_0699 = add11600696;
        goto L_bb_709;
L_seh_try_end_95_1:
        __try {
            EDI_10_0698 = ld11470683;
            ESI_68_0699 = 0;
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
    add11615700 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    goto L_bb_712;
L_bb_712:
    ld11621701 = 0;
    for (unsigned image_byte921 = 0; image_byte921 < 4; ++image_byte921)
        ((uint8_t*)&ld11621701)[image_byte921] = ((volatile uint8_t*)(unk_400000 + 28856))[image_byte921];
    EDI_12_0702 = ld11621701;
    ESI_71_0703 = add11615700;
    goto L_bb_713;
L_seh_try_end_94_2:
    __try {
        EDI_12_0702 = EDI_10_0698;
        ESI_71_0703 = ESI_68_0699;
        goto L_bb_713;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_711;
    }
L_bb_713:
    if (((unsigned)ESI_71_0703 == 1)) {
        goto L_bb_715;
    } else {
        goto L_bb_714;
    }
L_bb_714:
    *(uint32_t *)((char*)&frame0 + 36) = ESI_71_0703;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call11636704 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_716;
L_bb_715:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call11649705 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_716;
L_bb_716:
    *(uint32_t *)((char*)&frame0 + 36) = 0x8001F;
    ld11666706 = *(uint32_t *)((char*)&frame0 + 244);
    *(uint32_t *)((char*)&frame0 + 32) = ld11666706;
    frame0.var_mF4 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11684707 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t))(EDI_12_0702))((uint32_t)(uintptr_t)(((char*)&frame0 + 244)), ld11666706, 0x8001F);
    frame0.var_mF8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7548U);
    call11697708 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7548U));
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
                ld11766854 = *(uint32_t *)((char*)&frame0 + 32);
                ld11771855 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld11766854, (const uintptr_t *)(uintptr_t)(ld11771855));
            }
        }
L_bb_721_normal:
        ld11739_normal709 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11739_normal709 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11761_normal710 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11766_normal711 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11771_normal712 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11761_normal710, ld11766_normal711, (const uintptr_t *)(uintptr_t)(ld11771_normal712));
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
    ld11732714 = frame0.var_m8;
    ESI_73_062 = ESI_71_0703;
    ESI_73_062_known63 = 1;
    EAX_887_0717 = ld11732714;
    goto L_bb_724;
L_bb_723:
    add11798716 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    ESI_73_062 = 0;
    ESI_73_062_known63 = 0;
    EAX_887_0717 = add11798716;
    goto L_bb_724;
L_bb_724:
    if (((unsigned)EAX_887_0717 == 10)) {
        goto L_bb_726;
    } else {
        goto L_bb_725;
    }
L_bb_725:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_887_0717;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call11818718 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_727;
L_bb_726:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call11831719 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_727;
L_bb_727:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7558U);
    call11844720 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7558U));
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
            ld11878721 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld11883722 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld11888723 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld11878721, ld11883722, (const uintptr_t *)(uintptr_t)(ld11888723));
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
                ld11957857 = *(uint32_t *)((char*)&frame0 + 32);
                ld11962858 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld11957857, (const uintptr_t *)(uintptr_t)(ld11962858));
            }
        }
L_bb_733_normal:
        ld11930_normal725 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11930_normal725 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11952_normal726 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11957_normal727 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11962_normal728 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11952_normal726, ld11957_normal727, (const uintptr_t *)(uintptr_t)(ld11962_normal728));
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
    ld11923730 = frame0.var_m8;
    ESI_75_064 = ESI_73_062_known63 ? (ESI_73_062) : 0;
    ESI_75_064_known65 = ESI_73_062_known63;
    EAX_899_0733 = ld11923730;
    goto L_bb_736;
L_bb_735:
    add11989732 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    ESI_75_064 = 0;
    ESI_75_064_known65 = 0;
    EAX_899_0733 = add11989732;
    goto L_bb_736;
L_bb_736:
    if (((unsigned)EAX_899_0733 == 10)) {
        goto L_bb_738;
    } else {
        goto L_bb_737;
    }
L_bb_737:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_899_0733;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call12009734 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_739;
L_bb_738:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call12022735 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_739;
L_bb_739:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7568U);
    call12035736 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7568U));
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
                ld12090860 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12101861 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18))) = (ld12101861 + ld12090860);
                frame0.var_m8 += 13;
            }
        }
L_bb_743_normal:
        ld12074_normal737 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12074_normal737 + 3);
        ld12086_normal738 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12090_normal739 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12086_normal738))));
        ld12096_normal740 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12101_normal741 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12096_normal740))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld12096_normal740)) = (ld12101_normal741 + ld12090_normal739);
        ld12112_normal742 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12112_normal742 + 0xD);
        goto L_bb_742_finally_after;
L_bb_742_finally_after:
        ld12068743 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12126744 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_746;
L_bb_746:
    ld12137745 = frame0.var_m18;
    ESI_78_066 = ld12137745;
    ESI_78_066_known67 = 1;
    EAX_916_0746 = add12126744;
    goto L_bb_747;
L_seh_try_end_100_3:
    __try {
        ESI_78_066 = ESI_75_064_known65 ? (ESI_75_064) : 0;
        ESI_78_066_known67 = ESI_75_064_known65;
        EAX_916_0746 = ld12068743;
        goto L_bb_747;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_745;
    }
L_bb_747:
    if (((unsigned)EAX_916_0746 == 10)) {
        goto L_bb_749;
    } else {
        goto L_bb_748;
    }
L_bb_748:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_916_0746;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call12152747 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_750;
L_bb_749:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call12165748 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_750;
L_bb_750:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7578U);
    call12178749 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7578U));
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
            ld12202750 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12206751 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12202750))));
            zext1220768 = ESI_78_066_known67 ? ((uint64_t)((uint32_t)(ESI_78_066))) : 0;
            zext1220768_known69 = ESI_78_066_known67;
            ld12210752 = *((uint32_t volatile*)((void*)zext1220768));
            zext1221370 = ESI_78_066_known67 ? ((uint64_t)((uint32_t)(ESI_78_066))) : 0;
            zext1221370_known71 = ESI_78_066_known67;
            *(uint32_t*)(void*)zext1221370 = (ld12210752 + ld12206751);
            ld12221753 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld12221753 + 0xD);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_754_normal;
        } __finally {
            if (!neverd_seh_normal) {
                ld12248862 = frame0.var_m18;
                frame0.var_m8 += 3;
                ld12270863 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12275864 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12248862)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12248862))) = (ld12275864 + ld12270863);
                frame0.var_m8 += 13;
            }
        }
L_bb_754_normal:
        ld12254_normal754 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12254_normal754 + 3);
        ld12266_normal755 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12270_normal756 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12266_normal755))));
        zext12272_normal72 = ESI_78_066_known67 ? ((uint64_t)((uint32_t)(ESI_78_066))) : 0;
        zext12272_normal72_known73 = ESI_78_066_known67;
        ld12275_normal757 = *((uint32_t volatile*)((void*)zext12272_normal72));
        zext12278_normal74 = ESI_78_066_known67 ? ((uint64_t)((uint32_t)(ESI_78_066))) : 0;
        zext12278_normal74_known75 = ESI_78_066_known67;
        *(uint32_t*)(void*)zext12278_normal74 = (ld12275_normal757 + ld12270_normal756);
        ld12286_normal758 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12286_normal758 + 0xD);
        goto L_bb_753_finally_after;
L_bb_753_finally_after:
        ld12242759 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12300760 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_757;
L_bb_757:
    ld12311761 = frame0.var_m18;
    ESI_81_076 = ld12311761;
    ESI_81_076_known77 = 1;
    EAX_936_0762 = add12300760;
    goto L_bb_758;
L_seh_try_end_102_3:
    __try {
        ESI_81_076 = ESI_78_066_known67 ? (ESI_78_066) : 0;
        ESI_81_076_known77 = ESI_78_066_known67;
        EAX_936_0762 = ld12242759;
        goto L_bb_758;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_756;
    }
L_bb_758:
    if (((unsigned)EAX_936_0762 == 10)) {
        goto L_bb_760;
    } else {
        goto L_bb_759;
    }
L_bb_759:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_936_0762;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call12326763 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_761;
L_bb_760:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call12339764 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_761;
L_bb_761:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7588U);
    call12352765 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7588U));
    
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
            ld12368766 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12372767 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12368766))));
            zext1237378 = ESI_81_076_known77 ? ((uint64_t)((uint32_t)(ESI_81_076))) : 0;
            zext1237378_known79 = ESI_81_076_known77;
            ld12376768 = *((uint32_t volatile*)((void*)zext1237378));
            zext1238080 = ESI_81_076_known77 ? ((uint64_t)((uint32_t)(ESI_81_076))) : 0;
            zext1238080_known81 = ESI_81_076_known77;
            *(uint32_t*)(void*)zext1238080 = (ld12376768 + ld12372767);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_766_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1141:
                goto seh_cleanup1142;
seh_cleanup1142:
                ld12405866 = frame0.var_m18;
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal880 = 0;
                __try {
                    frame0.var_m8 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal880 = 1;
                } __finally {
                    if (!seh_inner_normal880) {
seh_cleanup1150:
                        goto seh_cleanup1151;
seh_cleanup1151:
                        ld12464_nested865 = frame0.var_m8;
                        if (((unsigned)ld12464_nested865 == 0)) {
                            goto seh_cleanup1152;
                        } else {
                            goto seh_cleanup1154;
                        }
seh_cleanup1152:
                        goto seh_cleanup1153;
seh_cleanup1153:
                        goto seh_cleanup_done1155;
seh_cleanup1154:
                        frame0.var_m8 = (ld12464_nested865 + 1);
                        goto seh_cleanup1153;
seh_cleanup_done1155:;
                    }
                }
                goto seh_cleanup1143;
seh_cleanup1143:
                goto seh_cleanup1144;
seh_cleanup1144:
                ld12464_normal869 = frame0.var_m8;
                if (((unsigned)ld12464_normal869 == 0)) {
                    goto seh_cleanup1145;
                } else {
                    goto seh_cleanup1148;
                }
seh_cleanup1145:
                goto seh_cleanup1146;
seh_cleanup1146:
                goto seh_cleanup1147;
seh_cleanup1147:
                frame0.var_m8 += 1;
                ld12440867 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12445868 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12405866)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12405866))) = (ld12445868 + ld12440867);
                goto seh_cleanup_done1149;
seh_cleanup1148:
                frame0.var_m8 = (ld12464_normal869 + 1);
                goto seh_cleanup1146;
seh_cleanup_done1149:;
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
seh_cleanup1158:
                goto seh_cleanup1159;
seh_cleanup1159:
                ld12464870 = frame0.var_m8;
                if (((unsigned)ld12464870 == 0)) {
                    goto seh_cleanup1160;
                } else {
                    goto seh_cleanup1162;
                }
seh_cleanup1160:
                goto seh_cleanup1161;
seh_cleanup1161:
                goto seh_cleanup_done1163;
seh_cleanup1162:
                frame0.var_m8 = (ld12464870 + 1);
                goto seh_cleanup1161;
seh_cleanup_done1163:;
            }
        }
L_bb_768_finally_after_normal:
        ld12424_normal769 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12424_normal769 + 1);
        ld12436_normal770 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12440_normal771 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12436_normal770))));
        zext12442_normal82 = ESI_81_076_known77 ? ((uint64_t)((uint32_t)(ESI_81_076))) : 0;
        zext12442_normal82_known83 = ESI_81_076_known77;
        ld12445_normal772 = *((uint32_t volatile*)((void*)zext12442_normal82));
        zext12449_normal84 = ESI_81_076_known77 ? ((uint64_t)((uint32_t)(ESI_81_076))) : 0;
        zext12449_normal84_known85 = ESI_81_076_known77;
        *(uint32_t*)(void*)zext12449_normal84 = (ld12445_normal772 + ld12440_normal771);
        goto L_bb_764_finally_after;
L_bb_769_normal_normal:
        ld12458_normal_normal773 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12464_normal_normal774 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12464_normal_normal774 == 0)) {
            goto L_bb_768_finally_after_normal;
        } else {
            goto L_bb_770_normal_normal;
        }
L_bb_770_normal_normal:
        frame0.var_m8 = (ld12464_normal_normal774 + 1);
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
    ld12398775 = frame0.var_m8;
    EAX_957_0777 = ld12398775;
    goto L_bb_774;
L_bb_773:
    add12485776 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_957_0777 = add12485776;
    goto L_bb_774;
L_bb_774:
    if (((unsigned)EAX_957_0777 == 2)) {
        goto L_bb_776;
    } else {
        goto L_bb_775;
    }
L_bb_775:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_957_0777;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call12505778 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_777;
L_bb_776:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call12518779 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_777;
L_bb_777:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7598U);
    call12531780 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7598U));
    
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
            ld12558781 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld12563782 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld12568783 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld12558781, ld12563782, (const uintptr_t *)(uintptr_t)(ld12568783));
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
seh_cleanup1164:
                goto seh_cleanup1165;
seh_cleanup1165:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal881 = 0;
                __try {
                    frame0.var_m8 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal881 = 1;
                } __finally {
                    if (!seh_inner_normal881) {
seh_cleanup1174:
                        goto seh_cleanup1175;
seh_cleanup1175:
                        ld12679_nested871 = frame0.var_m8;
                        if (((unsigned)ld12679_nested871 == 0)) {
                            goto seh_cleanup1176;
                        } else {
                            goto seh_cleanup1178;
                        }
seh_cleanup1176:
                        goto seh_cleanup1177;
seh_cleanup1177:
                        goto seh_cleanup_done1179;
seh_cleanup1178:
                        frame0.var_m8 = (ld12679_nested871 + 1);
                        goto seh_cleanup1177;
seh_cleanup_done1179:;
                    }
                }
                goto seh_cleanup1166;
seh_cleanup1166:
                goto seh_cleanup1167;
seh_cleanup1167:
                ld12679_normal875 = frame0.var_m8;
                if (((unsigned)ld12679_normal875 == 0)) {
                    goto seh_cleanup1168;
                } else {
                    goto seh_cleanup1172;
                }
seh_cleanup1168:
                goto seh_cleanup1169;
seh_cleanup1169:
                goto seh_cleanup1170;
seh_cleanup1170:
                frame0.var_m8 += 1;
                *(uint32_t *)((char*)&frame0 + 36) = 0;
                *(uint32_t *)((char*)&frame0 + 32) = 0;
                frame0.var_mF4 = 0;
                frame0.var_mF8 = -1073741675;
                ld12649872 = *(uint32_t *)((char*)&frame0 + 32);
                ld12654873 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld12649872, (const uintptr_t *)(uintptr_t)(ld12654873));
                goto seh_cleanup1171;
seh_cleanup1171:
                goto seh_cleanup_done1173;
seh_cleanup1172:
                frame0.var_m8 = (ld12679_normal875 + 1);
                goto seh_cleanup1169;
seh_cleanup_done1173:;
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
seh_cleanup1182:
                goto seh_cleanup1183;
seh_cleanup1183:
                ld12679876 = frame0.var_m8;
                if (((unsigned)ld12679876 == 0)) {
                    goto seh_cleanup1184;
                } else {
                    goto seh_cleanup1186;
                }
seh_cleanup1184:
                goto seh_cleanup1185;
seh_cleanup1185:
                goto seh_cleanup_done1187;
seh_cleanup1186:
                frame0.var_m8 = (ld12679876 + 1);
                goto seh_cleanup1185;
seh_cleanup_done1187:;
            }
        }
L_bb_785_finally_after_normal:
        ld12622_normal785 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12622_normal785 + 1);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld12644_normal786 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld12649_normal787 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld12654_normal788 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld12644_normal786, ld12649_normal787, (const uintptr_t *)(uintptr_t)(ld12654_normal788));
        goto L_bb_781;
L_bb_786_normal_normal:
        ld12679_normal_normal790 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12679_normal_normal790 == 0)) {
            goto L_bb_785_finally_after_normal;
        } else {
            goto L_bb_787_normal_normal;
        }
L_bb_787_normal_normal:
        frame0.var_m8 = (ld12679_normal_normal790 + 1);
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
    ld12602791 = frame0.var_m8;
    EAX_976_0793 = ld12602791;
    goto L_bb_791;
L_bb_790:
    add12700792 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_976_0793 = add12700792;
    goto L_bb_791;
L_bb_791:
    if (((unsigned)EAX_976_0793 == 2)) {
        goto L_bb_793;
    } else {
        goto L_bb_792;
    }
L_bb_792:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_976_0793;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call12720794 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    goto L_bb_794;
L_bb_793:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    call12733795 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U));
    goto L_bb_794;
L_bb_794:
    call12744796 = sub_404820();
    call12754797 = sub_404CC0();
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A8U);
    call12766798 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A8U));
    goto L_bb_795;
L_bb_795:
    return 0;
L_bb_796:
    ld12807799 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C)))) = (ld12807799 + 1);
    *(uint32_t *)((char*)&frame0 + 36) = 1;
    add12818800 = EBP_57_0230 + -100;
    *(uint32_t *)((char*)&frame0 + 32) = add12818800;
    _longjmpex((int32_t *)(uintptr_t)(add12818800), 1);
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
        ld12833801 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C))) = (ld12833801 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_800_normal;
    } __finally {
        if (!neverd_seh_normal) {
            ld12856821 = frame0.var_m8;
            frame0.var_m8 = (ld12856821 + 1);
            *(uint32_t *)((char*)&frame0 + 36) = 1;
            *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
            __builtin_unreachable();
        }
    }
L_bb_800_normal:
    ld12856_normal802 = frame0.var_m8;
    goto L_bb_801_normal;
L_bb_801_normal:
    frame0.var_m8 = (ld12856_normal802 + 1);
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
            ld12898803 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C)))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0230 + 0x6C))) = (ld12898803 + 1);
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            frame0.var_mF4 = 0;
            frame0.var_mF8 = -1073741675;
            ld12920804 = *((uint32_t volatile*)(&frame0.var_mF4));
            memptr12924805 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 32));
            ld12925806 = *((uint32_t volatile*)(memptr12924805));
            memptr12929807 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 36));
            ld12930808 = *((uint32_t volatile*)(memptr12929807));
            RaiseException(-1073741675, ld12920804, ld12925806, (const uintptr_t *)(uintptr_t)(ld12930808));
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
        ld12966_normal810 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12966_normal810 + 1);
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
                ld13017811 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld13017811 + 1);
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
    EBP_201_0813 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_933_0814 = (uint32_t)(uintptr_t)(((char*)&frame0 + 32));
    goto L_bb_815;
L_seh_try_begin_39_1:
    EBP_201_0813 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_933_0814 = (uint32_t)(uintptr_t)(((char*)&frame0 + 40));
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
                    ld13059815 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_201_0813 + 0x6C)))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_201_0813 + 0x6C))) = (ld13059815 + 1);
                    add13067816 = EBP_201_0813 + 0x6C;
                    sub13069817 = ESP_933_0814 - 4;
                    *(uint32_t*)(void*)sub13069817 = add13067816;
                    add13073818 = EBP_201_0813 + -100;
                    *(uint32_t*)(void*)(sub13069817 - 4) = add13073818;
                    call1308613765819 = sub_4011D0(add13073818, add13067816);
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
                    ld13112878 = frame0.var_m8;
                    frame0.var_m8 = (ld13112878 + 1);
                    *(uint32_t *)((char*)&frame0 + 36) = 1;
                    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 56));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 56)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_821_normal:
            neverd_seh_normal = 0;
            frame0.var_m8 = (call1308613765819 + 1);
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

    call0 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75D0U));
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403DC0, 0x403E77) */
void sub_403DC0(uint32_t arg0, uint32_t arg1) {
    void* memptr947;
    uint32_t ld950;
    uint32_t ld109_normal1;
    void* memptr115_normal8;
    uint32_t ld116_normal2;
    uint32_t ld121_normal3;
    uint32_t ld129_normal4;
    uint32_t ld1559;
    void* memptr16310;
    void* memptr11511;
    uint32_t ld11612;
    void* memptr12813;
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
            memptr947 = (void*)arg1;
            ld950 = *((uint32_t volatile*)(memptr947));
            *(uint32_t*)memptr947 = (ld950 + 1);
            frame0.var_m20 = 0;
        } __finally {
            if (AbnormalTermination()) {
                if (!(frame0.var_m20)) {
                    goto L_bb_9;
                }
                memptr11511 = (void*)arg0;
                ld11612 = *(uint32_t *)memptr11511;
                if ((unsigned)ld11612 == 1) {
                    goto L_bb_7;
                } else {
                    goto L_bb_8;
                }
L_bb_8:
                memptr12813 = (void*)arg1;
                *(uint32_t *)memptr12813 += 1;
L_bb_9:
                goto seh_finally_end17; /* __finally */
L_bb_7:
                *(uint32_t *)memptr11511 = (ld11612 + 1);
                /* __finally */
seh_finally_end17:;
            }
        }
        ld109_normal1 = *((uint32_t volatile*)(&frame0.var_m20));
        if (!(ld109_normal1)) {
            goto L_bb_4_finally_after;
        }
        memptr115_normal8 = (void*)arg0;
        ld116_normal2 = *((uint32_t volatile*)(memptr115_normal8));
        if ((unsigned)ld116_normal2 == 1) {
            ld121_normal3 = *((uint32_t volatile*)(memptr115_normal8));
            *(uint32_t*)memptr115_normal8 = (ld121_normal3 + 1);
        } else {
            ld129_normal4 = *((uint32_t volatile*)(memptr947));
            *(uint32_t*)memptr947 = (ld129_normal4 + 1);
        }
L_bb_4_finally_after:
    } __except ((int32_t)sub_403DC0_seh_filter_4210235((void *)GetExceptionInformation(), &arg0_filter14, &frame0)) {
L_bb_13:
        ld1559 = *(uint32_t *)((void*)arg0);
        if ((unsigned)ld1559 != 2) {
            memptr16310 = (void*)arg1;
            *(uint32_t *)memptr16310 += 1;
        }
        goto L_bb_15;
    }
L_bb_15:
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
    void* memptr1354;
    uint32_t ld1365;
    uint32_t ld157_normal6;
    void* memptr163_normal7;
    uint32_t ld164_normal8;
    uint32_t ld169_normal9;
    uint32_t ld209_normal10;
    uint32_t ld219_normal11;
    void* memptr227_normal12;
    uint32_t ld228_normal13;
    uint8_t ne229_normal_not14;
    void* memptr227_normal_memptr13515;
    uint32_t ld242_normal16;
    uint32_t ld219_local_unwind17;
    void* memptr227_local_unwind18;
    uint32_t ld228_local_unwind19;
    uint32_t ld234_local_unwind20;
    void* memptr241_local_unwind21;
    uint32_t ld242_local_unwind22;
    void* memptr26723;
    void* memptr22724;
    uint32_t ld22825;
    void* memptr24126;
    void* memptr16327;
    uint32_t ld16428;
    void* memptr20829;
    uint32_t arg0_filter30;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[124];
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
                memptr1354 = (void*)arg1;
                ld1365 = *((uint32_t volatile*)(memptr1354));
                *(uint32_t*)memptr1354 = (ld1365 + 1);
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
                    memptr16327 = (void*)arg0;
                    ld16428 = *(uint32_t *)memptr16327;
                    if (((unsigned)ld16428 == 3)) {
                        goto seh_cleanup34;
                    } else {
                        goto seh_cleanup35;
                    }
seh_cleanup34:
                    *(uint32_t *)memptr16327 = (ld16428 + 3);
                    neverd_seh_normal = 1;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_bb_15_local_unwind;
                    #endif
seh_cleanup35:
                    memptr20829 = (void*)arg1;
                    *(uint32_t *)memptr20829 += 1;
                    goto seh_cleanup32;
seh_cleanup_done36:;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
L_bb_7_normal:
            neverd_seh_normal = 0;
            ld157_normal6 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld157_normal6 == 0)) {
                goto L_bb_5_finally_after;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            memptr163_normal7 = (void*)arg0;
            ld164_normal8 = *((uint32_t volatile*)(memptr163_normal7));
            if (((unsigned)ld164_normal8 == 3)) {
                goto L_bb_9_normal;
            } else {
                goto L_bb_13_normal;
            }
L_bb_9_normal:
            ld169_normal9 = *((uint32_t volatile*)(memptr163_normal7));
            *(uint32_t*)memptr163_normal7 = (ld169_normal9 + 3);
            neverd_seh_normal = 1;
            goto L_bb_15_local_unwind;
L_bb_13_normal:
            ld209_normal10 = *((uint32_t volatile*)(memptr1354));
            *(uint32_t*)memptr1354 = (ld209_normal10 + 1);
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
                memptr22724 = (void*)arg0;
                ld22825 = *(uint32_t *)memptr22724;
                if (((unsigned)ld22825 == 6)) {
                    goto seh_cleanup41;
                } else {
                    goto seh_cleanup42;
                }
seh_cleanup41:
                *(uint32_t *)memptr22724 = (ld22825 + 3);
                goto seh_cleanup_done43;
seh_cleanup42:
                memptr24126 = (void*)arg1;
                *(uint32_t *)memptr24126 += 1;
                goto seh_cleanup39;
seh_cleanup_done43:;
            }
        }
L_bb_15_normal:
        ld219_normal11 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld219_normal11 == 0)) {
            goto L_common_ret;
        } else {
            goto L_bb_16_normal;
        }
L_bb_16_normal:
        memptr227_normal12 = (void*)arg0;
        ld228_normal13 = *((uint32_t volatile*)(memptr227_normal12));
        ne229_normal_not14 = (unsigned)ld228_normal13 == 6;
        memptr227_normal_memptr13515 = ne229_normal_not14 ? memptr227_normal12 : memptr1354;
        ld242_normal16 = *((uint32_t volatile*)(memptr227_normal_memptr13515));
        *(uint32_t*)memptr227_normal_memptr13515 = (ld242_normal16 + (ne229_normal_not14 ? 3 : 1));
        goto L_common_ret;
L_bb_15_local_unwind:
        ld219_local_unwind17 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld219_local_unwind17 == 0)) {
            goto L_common_ret;
        } else {
            goto L_bb_16_local_unwind;
        }
L_bb_16_local_unwind:
        memptr227_local_unwind18 = (void*)arg0;
        ld228_local_unwind19 = *((uint32_t volatile*)(memptr227_local_unwind18));
        if (((unsigned)ld228_local_unwind19 == 6)) {
            goto L_bb_17_local_unwind;
        } else {
            goto L_bb_18_local_unwind;
        }
L_bb_17_local_unwind:
        ld234_local_unwind20 = *((uint32_t volatile*)(memptr227_local_unwind18));
        *(uint32_t*)memptr227_local_unwind18 = (ld234_local_unwind20 + 3);
        goto L_common_ret;
L_bb_18_local_unwind:
        memptr241_local_unwind21 = (void*)arg1;
        ld242_local_unwind22 = *((uint32_t volatile*)(memptr241_local_unwind21));
        *(uint32_t*)memptr241_local_unwind21 = (ld242_local_unwind22 + 1);
        goto L_common_ret;
    } __except ((int32_t)sub_403F40_seh_filter_4210716((void *)GetExceptionInformation(), &arg0_filter30, &frame0)) {
        goto L_bb_23;
    }
L_common_ret:
    return;
L_bb_23:
    memptr26723 = (void*)arg1;
    *(uint32_t *)memptr26723 += 1;
    goto L_common_ret;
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
    void* memptr1152;
    uint32_t ld1163;
    uint32_t ld137_normal4;
    void* memptr143_normal5;
    uint32_t ld144_normal6;
    uint8_t ne_normal_not7;
    void* memptr143_normal_memptr1158;
    uint32_t ld157_normal9;
    uint32_t ld167_normal10;
    void* memptr175_normal11;
    uint32_t ld176_normal12;
    uint32_t ld182_normal13;
    uint32_t ld190_normal14;
    void* memptr21515;
    void* memptr17516;
    uint32_t ld17617;
    void* memptr18918;
    void* memptr14319;
    uint32_t ld14420;
    void* memptr15621;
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
                memptr1152 = (void*)arg1;
                ld1163 = *((uint32_t volatile*)(memptr1152));
                *(uint32_t*)memptr1152 = (ld1163 + 1);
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
                    memptr14319 = (void*)arg0;
                    ld14420 = *(uint32_t *)memptr14319;
                    if (((unsigned)ld14420 == 5)) {
                        goto seh_cleanup26;
                    } else {
                        goto seh_cleanup27;
                    }
seh_cleanup26:
                    *(uint32_t *)memptr14319 = (ld14420 + 5);
                    goto seh_cleanup_done28;
seh_cleanup27:
                    memptr15621 = (void*)arg1;
                    *(uint32_t *)memptr15621 += 1;
                    goto seh_cleanup24;
seh_cleanup_done28:;
                }
            }
L_bb_7_normal:
            neverd_seh_normal = 0;
            ld137_normal4 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld137_normal4 == 0)) {
                goto L_bb_5_finally_after;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            memptr143_normal5 = (void*)arg0;
            ld144_normal6 = *((uint32_t volatile*)(memptr143_normal5));
            ne_normal_not7 = (unsigned)ld144_normal6 == 5;
            memptr143_normal_memptr1158 = ne_normal_not7 ? memptr143_normal5 : memptr1152;
            ld157_normal9 = *((uint32_t volatile*)(memptr143_normal_memptr1158));
            *(uint32_t*)memptr143_normal_memptr1158 = (ld157_normal9 + (ne_normal_not7 ? 5 : 1));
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
                memptr17516 = (void*)arg0;
                ld17617 = *(uint32_t *)memptr17516;
                if (((unsigned)ld17617 == 10)) {
                    goto seh_cleanup33;
                } else {
                    goto seh_cleanup34;
                }
seh_cleanup33:
                *(uint32_t *)memptr17516 = 0xF;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_23;
                #endif
seh_cleanup34:
                memptr18918 = (void*)arg1;
                *(uint32_t *)memptr18918 += 1;
                goto seh_cleanup31;
seh_cleanup_done35:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_12_normal:
        ld167_normal10 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld167_normal10 == 0)) {
            goto L_bb_23;
        } else {
            goto L_bb_13_normal;
        }
L_bb_13_normal:
        memptr175_normal11 = (void*)arg0;
        ld176_normal12 = *((uint32_t volatile*)(memptr175_normal11));
        if (((unsigned)ld176_normal12 == 10)) {
            goto L_bb_14_normal;
        } else {
            goto L_bb_15_normal;
        }
L_bb_14_normal:
        ld182_normal13 = *((uint32_t volatile*)(memptr175_normal11));
        *(uint32_t*)memptr175_normal11 = (ld182_normal13 + 5);
        goto L_bb_23;
L_bb_15_normal:
        ld190_normal14 = *((uint32_t volatile*)(memptr1152));
        *(uint32_t*)memptr1152 = (ld190_normal14 + 1);
        goto L_bb_23;
    } __except ((int32_t)sub_404180_seh_filter_4211254((void *)GetExceptionInformation(), &arg0_filter22, &frame0)) {
        goto L_bb_21;
    }
L_bb_21:
    memptr21515 = (void*)arg1;
    *(uint32_t *)memptr21515 += 1;
    goto L_bb_23;
L_bb_23:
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
    void* memptr1392;
    uint32_t ld1403;
    uint32_t ld154_normal4;
    void* memptr160_normal5;
    uint32_t ld161_normal6;
    uint32_t ld166_normal7;
    uint32_t ld174_normal8;
    void* memptr2059;
    uint32_t ld20610;
    uint32_t ld225_normal11;
    void* memptr233_normal12;
    uint32_t ld234_normal13;
    uint32_t ld240_normal14;
    void* memptr247_normal15;
    uint32_t ld248_normal16;
    void* memptr27317;
    void* memptr23318;
    uint32_t ld23419;
    void* memptr24720;
    void* memptr16021;
    uint32_t ld16122;
    void* memptr17323;
    uint32_t arg0_filter30524;
    uint32_t arg0_filter25;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter30524 = arg0;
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
                    memptr1392 = (void*)arg1;
                    ld1403 = *((uint32_t volatile*)(memptr1392));
                    *(uint32_t*)memptr1392 = (ld1403 + 1);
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
                        memptr16021 = (void*)arg0;
                        ld16122 = *(uint32_t *)memptr16021;
                        if (((unsigned)ld16122 == 7)) {
                            goto seh_cleanup29;
                        } else {
                            goto seh_cleanup30;
                        }
seh_cleanup29:
                        *(uint32_t *)memptr16021 = (ld16122 + 7);
                        memptr17323 = (void*)arg1;
                        *(uint32_t *)memptr17323 += 1;
                        goto seh_cleanup_done31;
seh_cleanup30:
                        *(uint32_t *)memptr16021 = (ld16122 + 10);
                        goto seh_cleanup27;
seh_cleanup_done31:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld154_normal4 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld154_normal4 == 0)) {
                    goto L_bb_15;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                memptr160_normal5 = (void*)arg0;
                ld161_normal6 = *((uint32_t volatile*)(memptr160_normal5));
                ld166_normal7 = *((uint32_t volatile*)(memptr160_normal5));
                if (((unsigned)ld161_normal6 == 7)) {
                    goto L_bb_9_normal;
                } else {
                    goto L_bb_10_normal;
                }
L_bb_9_normal:
                *(uint32_t*)memptr160_normal5 = (ld166_normal7 + 7);
                ld174_normal8 = *((uint32_t volatile*)(memptr1392));
                *(uint32_t*)memptr1392 = (ld174_normal8 + 1);
                goto L_bb_15;
L_bb_10_normal:
                *(uint32_t*)memptr160_normal5 = (ld166_normal7 + 10);
                goto L_bb_15;
            } __except ((int32_t)sub_404360_seh_filter_4211705((void *)GetExceptionInformation(), &arg0_filter25, &frame0)) {
                goto L_bb_13;
            }
L_bb_13:
            memptr2059 = (void*)arg1;
            ld20610 = *((uint32_t volatile*)(memptr2059));
            *(uint32_t*)memptr2059 = (ld20610 + 1);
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
                memptr23318 = (void*)arg0;
                ld23419 = *(uint32_t *)memptr23318;
                if (((unsigned)ld23419 == 0x1C)) {
                    goto seh_cleanup36;
                } else {
                    goto seh_cleanup37;
                }
seh_cleanup36:
                *(uint32_t *)memptr23318 = (ld23419 + 7);
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_28;
                #endif
seh_cleanup37:
                memptr24720 = (void*)arg1;
                *(uint32_t *)memptr24720 += 1;
                goto seh_cleanup34;
seh_cleanup_done38:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_17_normal:
        ld225_normal11 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld225_normal11 == 0)) {
            goto L_bb_28;
        } else {
            goto L_bb_18_normal;
        }
L_bb_18_normal:
        memptr233_normal12 = (void*)arg0;
        ld234_normal13 = *((uint32_t volatile*)(memptr233_normal12));
        if (((unsigned)ld234_normal13 == 0x1C)) {
            goto L_bb_19_normal;
        } else {
            goto L_bb_20_normal;
        }
L_bb_19_normal:
        ld240_normal14 = *((uint32_t volatile*)(memptr233_normal12));
        *(uint32_t*)memptr233_normal12 = (ld240_normal14 + 7);
        goto L_bb_28;
L_bb_20_normal:
        memptr247_normal15 = (void*)arg1;
        ld248_normal16 = *((uint32_t volatile*)(memptr247_normal15));
        *(uint32_t*)memptr247_normal15 = (ld248_normal16 + 1);
        goto L_bb_28;
    } __except ((int32_t)sub_404360_seh_filter_4211788((void *)GetExceptionInformation(), &arg0_filter30524, &frame0)) {
        goto L_bb_26;
    }
L_bb_26:
    memptr27317 = (void*)arg1;
    *(uint32_t *)memptr27317 += 1;
    goto L_bb_28;
L_bb_28:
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
    void* memptr1392;
    uint32_t ld1403;
    uint32_t ld154_normal4;
    void* memptr160_normal5;
    uint32_t ld161_normal6;
    uint32_t ld166_normal7;
    uint32_t ld174_normal8;
    void* memptr2079;
    uint32_t ld20810;
    uint32_t ld227_normal11;
    void* memptr235_normal12;
    uint32_t ld236_normal13;
    uint32_t ld242_normal14;
    void* memptr249_normal15;
    uint32_t ld250_normal16;
    void* memptr27317;
    void* memptr23518;
    uint32_t ld23619;
    void* memptr24920;
    void* memptr16021;
    uint32_t ld16122;
    void* memptr17323;
    uint32_t arg0_filter30424;
    uint32_t arg0_filter25;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter30424 = arg0;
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
                    memptr1392 = (void*)arg1;
                    ld1403 = *((uint32_t volatile*)(memptr1392));
                    *(uint32_t*)memptr1392 = (ld1403 + 1);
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
                        memptr16021 = (void*)arg0;
                        ld16122 = *(uint32_t *)memptr16021;
                        if (((unsigned)ld16122 == 9)) {
                            goto seh_cleanup29;
                        } else {
                            goto seh_cleanup30;
                        }
seh_cleanup29:
                        *(uint32_t *)memptr16021 = (ld16122 + 9);
                        memptr17323 = (void*)arg1;
                        *(uint32_t *)memptr17323 += 1;
                        goto seh_cleanup_done31;
seh_cleanup30:
                        *(uint32_t *)memptr16021 = (ld16122 + 10);
                        goto seh_cleanup27;
seh_cleanup_done31:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld154_normal4 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld154_normal4 == 0)) {
                    goto L_bb_17;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                memptr160_normal5 = (void*)arg0;
                ld161_normal6 = *((uint32_t volatile*)(memptr160_normal5));
                ld166_normal7 = *((uint32_t volatile*)(memptr160_normal5));
                if (((unsigned)ld161_normal6 == 9)) {
                    goto L_bb_9_normal;
                } else {
                    goto L_bb_10_normal;
                }
L_bb_9_normal:
                *(uint32_t*)memptr160_normal5 = (ld166_normal7 + 9);
                ld174_normal8 = *((uint32_t volatile*)(memptr1392));
                *(uint32_t*)memptr1392 = (ld174_normal8 + 1);
                goto L_bb_17;
L_bb_10_normal:
                *(uint32_t*)memptr160_normal5 = (ld166_normal7 + 10);
                goto L_bb_17;
            } __except ((int32_t)sub_4045C0_seh_filter_4212313((void *)GetExceptionInformation(), &arg0_filter25, &frame0)) {
                goto L_bb_15;
            }
L_bb_15:
            memptr2079 = (void*)arg1;
            ld20810 = *((uint32_t volatile*)(memptr2079));
            *(uint32_t*)memptr2079 = (ld20810 + 1);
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
                memptr23518 = (void*)arg0;
                ld23619 = *(uint32_t *)memptr23518;
                if (((unsigned)ld23619 == 0x24)) {
                    goto seh_cleanup36;
                } else {
                    goto seh_cleanup37;
                }
seh_cleanup36:
                *(uint32_t *)memptr23518 = 0x2D;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_27;
                #endif
seh_cleanup37:
                memptr24920 = (void*)arg1;
                *(uint32_t *)memptr24920 += 1;
                goto seh_cleanup34;
seh_cleanup_done38:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_19_normal:
        ld227_normal11 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld227_normal11 == 0)) {
            goto L_bb_27;
        } else {
            goto L_bb_20_normal;
        }
L_bb_20_normal:
        memptr235_normal12 = (void*)arg0;
        ld236_normal13 = *((uint32_t volatile*)(memptr235_normal12));
        if (((unsigned)ld236_normal13 == 0x24)) {
            goto L_bb_21_normal;
        } else {
            goto L_bb_22_normal;
        }
L_bb_21_normal:
        ld242_normal14 = *((uint32_t volatile*)(memptr235_normal12));
        *(uint32_t*)memptr235_normal12 = (ld242_normal14 + 9);
        goto L_bb_27;
L_bb_22_normal:
        memptr249_normal15 = (void*)arg1;
        ld250_normal16 = *((uint32_t volatile*)(memptr249_normal15));
        *(uint32_t*)memptr249_normal15 = (ld250_normal16 + 1);
        goto L_bb_27;
    } __except ((int32_t)sub_4045C0_seh_filter_4212399((void *)GetExceptionInformation(), &arg0_filter30424, &frame0)) {
        goto L_bb_25;
    }
L_bb_25:
    memptr27317 = (void*)arg1;
    *(uint32_t *)memptr27317 += 1;
    goto L_bb_27;
L_bb_27:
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
    uint32_t call0;
    uint32_t call3912;
    uint32_t ld4023;
    uint32_t _sink4;
    uint32_t call4205;
    uint32_t call4276;
    uint32_t call4568;
    uint32_t ld4679;
    uint32_t _sink7810;
    uint32_t call48711;
    uint32_t call49412;
    uint32_t call52314;
    uint32_t ld53415;
    uint32_t _sink7916;
    uint32_t call55417;
    uint32_t call56118;
    uint32_t call59020;
    uint32_t ld60121;
    uint32_t _sink8022;
    uint32_t call62123;
    uint32_t call62824;
    uint32_t call65726;
    uint32_t ld66827;
    uint32_t _sink8128;
    uint32_t call68829;
    uint32_t call69530;
    uint32_t call72432;
    uint32_t ld73533;
    uint32_t _sink8234;
    uint32_t call75535;
    uint32_t call76236;
    uint32_t call79138;
    uint32_t ld80239;
    uint32_t _sink8340;
    uint32_t call82241;
    uint32_t call82942;
    uint32_t call85844;
    uint32_t ld86945;
    uint32_t _sink8446;
    uint32_t call88947;
    uint32_t call89648;
    uint32_t call92550;
    uint32_t ld93651;
    uint32_t _sink8552;
    uint32_t call95653;
    uint32_t call96354;
    uint32_t call99256;
    uint32_t ld100357;
    uint32_t _sink8658;
    uint32_t call104859;
    _Alignas(16) struct {
        uint8_t gap0[8];
        uint32_t var_m38;
        uint32_t var_m34;
        uint8_t gap10[16];
        uint32_t var_m20;
        uint8_t gap24[124];
    } frame0;

L_frame_setup:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75E4U);
    call0 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75E4U));
    frame0.var_m20 = 0;
    goto L_bb_2;
L_bb_2:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403DC0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_5;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_4;
    }
L_bb_4:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U);
    call3912 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_5;
L_bb_5:
    ld4023 = frame0.var_m20;
    if (((unsigned)ld4023 == 2)) {
        goto L_bb_8;
    } else {
        goto L_bb_7;
    }
L_bb_7:
    frame0.var_m34 = ld4023;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    _sink4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    goto L_bb_9;
L_bb_8:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    _sink4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    goto L_bb_9;
L_bb_9:
    call4205 = sub_403D80(_sink4);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call4276 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call4568 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_14;
L_bb_14:
    ld4679 = frame0.var_m20;
    if (((unsigned)ld4679 == 2)) {
        goto L_bb_16;
    } else {
        goto L_bb_15;
    }
L_bb_15:
    frame0.var_m34 = ld4679;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    _sink7810 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    goto L_bb_17;
L_bb_16:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    _sink7810 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    goto L_bb_17;
L_bb_17:
    call48711 = sub_403D80(_sink7810);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x761CU);
    call49412 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x761CU));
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
    call52314 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_22;
L_bb_22:
    ld53415 = frame0.var_m20;
    if (((unsigned)ld53415 == 9)) {
        goto L_bb_24;
    } else {
        goto L_bb_23;
    }
L_bb_23:
    frame0.var_m34 = ld53415;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    _sink7916 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    goto L_bb_25;
L_bb_24:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    _sink7916 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    goto L_bb_25;
L_bb_25:
    call55417 = sub_403D80(_sink7916);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x762CU);
    call56118 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x762CU));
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
    call59020 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_30;
L_bb_30:
    ld60121 = frame0.var_m20;
    if (((unsigned)ld60121 == 0xC)) {
        goto L_bb_32;
    } else {
        goto L_bb_31;
    }
L_bb_31:
    frame0.var_m34 = ld60121;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    _sink8022 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    goto L_bb_33;
L_bb_32:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    _sink8022 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    goto L_bb_33;
L_bb_33:
    call62123 = sub_403D80(_sink8022);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x763CU);
    call62824 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x763CU));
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
    call65726 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_38;
L_bb_38:
    ld66827 = frame0.var_m20;
    if (((unsigned)ld66827 == 0xF)) {
        goto L_bb_40;
    } else {
        goto L_bb_39;
    }
L_bb_39:
    frame0.var_m34 = ld66827;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    _sink8128 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    goto L_bb_41;
L_bb_40:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    _sink8128 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    goto L_bb_41;
L_bb_41:
    call68829 = sub_403D80(_sink8128);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x764CU);
    call69530 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x764CU));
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
    call72432 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_46;
L_bb_46:
    ld73533 = frame0.var_m20;
    if (((unsigned)ld73533 == 0x12)) {
        goto L_bb_48;
    } else {
        goto L_bb_47;
    }
L_bb_47:
    frame0.var_m34 = ld73533;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    _sink8234 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    goto L_bb_49;
L_bb_48:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    _sink8234 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    goto L_bb_49;
L_bb_49:
    call75535 = sub_403D80(_sink8234);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x765CU);
    call76236 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x765CU));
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
    call79138 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_54;
L_bb_54:
    ld80239 = frame0.var_m20;
    if (((unsigned)ld80239 == 0x23)) {
        goto L_bb_56;
    } else {
        goto L_bb_55;
    }
L_bb_55:
    frame0.var_m34 = ld80239;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    _sink8340 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    goto L_bb_57;
L_bb_56:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    _sink8340 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    goto L_bb_57;
L_bb_57:
    call82241 = sub_403D80(_sink8340);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x766CU);
    call82942 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x766CU));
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
    call85844 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_62;
L_bb_62:
    ld86945 = frame0.var_m20;
    if (((unsigned)ld86945 == 0x28)) {
        goto L_bb_64;
    } else {
        goto L_bb_63;
    }
L_bb_63:
    frame0.var_m34 = ld86945;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    _sink8446 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    goto L_bb_65;
L_bb_64:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    _sink8446 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    goto L_bb_65;
L_bb_65:
    call88947 = sub_403D80(_sink8446);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x767CU);
    call89648 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x767CU));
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
    call92550 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_70;
L_bb_70:
    ld93651 = frame0.var_m20;
    if (((unsigned)ld93651 == 0x2D)) {
        goto L_bb_72;
    } else {
        goto L_bb_71;
    }
L_bb_71:
    frame0.var_m34 = ld93651;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    _sink8552 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    goto L_bb_73;
L_bb_72:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    _sink8552 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    goto L_bb_73;
L_bb_73:
    call95653 = sub_403D80(_sink8552);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x768CU);
    call96354 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x768CU));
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
    call99256 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    goto L_bb_78;
L_bb_78:
    ld100357 = frame0.var_m20;
    if (((unsigned)ld100357 == 0x32)) {
        goto L_bb_81;
    } else {
        goto L_bb_79;
    }
L_bb_79:
    frame0.var_m34 = ld100357;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    _sink8658 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    goto L_common_ret;
L_common_ret:
    call104859 = sub_403D80(_sink8658);
    return call104859;
L_bb_81:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    _sink8658 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7150U);
    goto L_common_ret;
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
    uint32_t call45725;
    uint32_t sel4895;
    uint32_t call49727;
    uint32_t call50328;
    uint32_t call52129;
    uint32_t sel5376;
    uint32_t call54430;
    uint32_t call55031;
    uint32_t ld57833;
    uint32_t _sink34;
    uint32_t call59735;
    uint32_t call60336;
    uint32_t call60937;
    uint32_t call61538;
    uint32_t ld64340;
    uint32_t _sink6341;
    uint32_t call66342;
    uint32_t call66943;
    uint32_t call67544;
    uint32_t call68145;
    uint32_t call69946;
    uint32_t ld70947;
    uint32_t _sink6448;
    uint32_t call75549;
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

L_frame_setup:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C8U);
    call7 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C8U));
    *(uint32_t *)&frame0.var_m20 = 0;
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404F50((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
L_bb_2_seh_cont:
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
    sel0 = ((unsigned)ECX_6_011 == 3) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
    frame0.var_m34 = sel0;
    call31412 = sub_403D80(sel0);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U);
    call32013 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U));
    call32314 = sub_405010();
    sel3291 = ((unsigned)call32314 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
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
    sel4434 = ((unsigned)call43623 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
    frame0.var_m5C = sel4434;
    call45124 = sub_403D80(sel4434);
    frame0.var_m60 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7734U);
    call45725 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7734U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m64 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405280((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel4895 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 2) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
    frame0.var_m68 = sel4895;
    call49727 = sub_403D80(sel4895);
    frame0.var_m6C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7744U);
    call50328 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7744U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m70 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call52129 = sub_405350((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel5376 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 7) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ECU);
    frame0.var_m34 = sel5376;
    call54430 = sub_403D80(sel5376);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7754U);
    call55031 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7754U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4054E0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld57833 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld57833 == 4) {
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U);
        _sink34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U);
    } else {
        frame0.var_m34 = ld57833;
        frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7764U);
        _sink34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7764U);
    }
    call59735 = sub_403D80(_sink34);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7770U);
    call60336 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7770U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU);
    call60937 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU));
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7780U);
    call61538 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7780U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m40 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405610((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld64340 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld64340 == 6) {
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U);
        _sink6341 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U);
    } else {
        frame0.var_m34 = ld64340;
        frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7764U);
        _sink6341 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7764U);
    }
    call66342 = sub_403D80(_sink6341);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7790U);
    call66943 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7790U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU);
    call67544 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU));
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A0U);
    call68145 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A0U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m40 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call69946 = sub_405990((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld70947 = *(uint32_t *)&frame0.var_m20;
    if (!(ld70947)) {
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U);
        _sink6448 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E4U);
    } else {
        frame0.var_m34 = ld70947;
        frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7764U);
        _sink6448 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7764U);
    }
    call75549 = sub_403D80(_sink6448);
    return call75549;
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
    uint32_t common_ret_op1;
    uint32_t ld1002;
    uint32_t EAX_6_0_be3;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    { uint32_t image_bits4 = 1;
        for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
    }
    EAX_6_00 = 1;
    goto L_bb_2;
L_bb_2:
    neverd_seh_normal = 0;
    __try {
        if (((unsigned)EAX_6_00 == 0)) {
            neverd_seh_normal = 1;
            goto L_seh_try_end_0_4;
        } else {
            goto L_bb_4;
        }
L_bb_4:
        __try {
            switch (EAX_6_00) {
            case 10:
                neverd_seh_normal = 1;
                goto L_bb_13_local_unwind;
            case 1:
                neverd_seh_normal = 1;
                goto L_bb_13_local_unwind138;
            default:
                neverd_seh_normal = 1;
                goto L_bb_13_normal;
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
        { uint32_t image_bits6 = 0;
            for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
                ((volatile uint8_t*)(unk_400000 + 37072))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
        }
        common_ret_op1 = 1;
        neverd_seh_normal = 1;
        goto L_common_ret;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits17 = 10;
                for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
            }
        }
    }
L_common_ret:
    { uint32_t image_bits8 = 10;
        for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
    }
    return common_ret_op1;
L_bb_13_local_unwind138:
    neverd_seh_normal = 0;
    __try {
        { uint32_t image_bits10 = 0;
            for (unsigned image_byte11 = 0; image_byte11 < 4; ++image_byte11)
                ((volatile uint8_t*)(unk_400000 + 37072))[image_byte11] = ((const uint8_t*)&image_bits10)[image_byte11];
        }
        ld1002 = 0;
        for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
            ((uint8_t*)&ld1002)[image_byte12] = ((volatile uint8_t*)(unk_400000 + 37072))[image_byte12];
        EAX_6_0_be3 = ld1002;
        neverd_seh_normal = 1;
        goto L_bb_2_backedge;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits19 = 10;
                for (unsigned image_byte20 = 0; image_byte20 < 4; ++image_byte20)
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
            }
        }
    }
L_bb_2_backedge:
    neverd_seh_normal = 0;
    __try {
        EAX_6_00 = EAX_6_0_be3;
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
L_bb_13_normal:
    neverd_seh_normal = 0;
    __try {
        { uint32_t image_bits13 = 0;
            for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
                ((volatile uint8_t*)(unk_400000 + 37072))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
        }
        EAX_6_0_be3 = 0;
        neverd_seh_normal = 1;
        goto L_bb_2_backedge;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits23 = 10;
                for (unsigned image_byte24 = 0; image_byte24 < 4; ++image_byte24)
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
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
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte26] = ((const uint8_t*)&image_bits25)[image_byte26];
            }
        }
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4050F0, 0x405176) */
void sub_4050F0(uint32_t arg0) {
    uint32_t ld370;
    uint32_t ld471;
    void* memptr87_normal2;
    void* memptr873;
    uint32_t var_m20;
    uint32_t var_m8;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    ld370 = 0;
    for (unsigned image_byte4 = 0; image_byte4 < 4; ++image_byte4)
        ((uint8_t*)&ld370)[image_byte4] = ((volatile uint8_t*)(unk_400000 + 36864))[image_byte4];
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        var_m20 = 0;
        goto L_bb_3;
L_bb_3:
        __try {
            ld471 = *((uint32_t volatile*)(&var_m20));
            *(volatile uint8_t*)((void*)ld471) = (uint8_t)(ld471);
            var_m8 = ld471;
            neverd_seh_normal = 1;
            goto L_bb_10_normal;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_10_normal;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr873 = (void*)arg0;
            *(uint32_t *)memptr873 += 1;
        }
    }
L_bb_10_normal:
    memptr87_normal2 = (void*)arg0;
    *(uint32_t *)memptr87_normal2 += 1;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405180, 0x405272) */
uint32_t sub_405180() {
    uint32_t EAX_6_00;
    uint32_t common_ret_op1;
    uint32_t ld1032;
    uint32_t EAX_6_0_be3;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    { uint32_t image_bits4 = 1;
        for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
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
            goto L_bb_17;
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
                goto L_bb_17;
            } else {
                goto L_bb_5;
            }
L_bb_5:
            __try {
                switch (EAX_6_00) {
                case 10:
                    neverd_seh_normal = 1;
                    goto L_bb_14_local_unwind;
                case 1:
                    neverd_seh_normal = 1;
                    goto L_bb_14_local_unwind146;
                default:
                    neverd_seh_normal = 1;
                    goto L_bb_14_normal;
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
            { uint32_t image_bits6 = 0;
                for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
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
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
            }
        }
    }
L_common_ret:
    { uint32_t image_bits8 = 10;
        for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
    }
    return common_ret_op1;
L_bb_14_local_unwind146:
    neverd_seh_normal = 0;
    __try {
        __try {
            { uint32_t image_bits10 = 0;
                for (unsigned image_byte11 = 0; image_byte11 < 4; ++image_byte11)
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte11] = ((const uint8_t*)&image_bits10)[image_byte11];
            }
            ld1032 = 0;
            for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
                ((uint8_t*)&ld1032)[image_byte12] = ((volatile uint8_t*)(unk_400000 + 37072))[image_byte12];
            EAX_6_0_be3 = ld1032;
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
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
            }
        }
    }
L_bb_3_backedge:
    neverd_seh_normal = 0;
    __try {
        __try {
            EAX_6_00 = EAX_6_0_be3;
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
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
            }
        }
    }
L_bb_14_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            { uint32_t image_bits13 = 0;
                for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
            }
            EAX_6_0_be3 = 0;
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
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte26] = ((const uint8_t*)&image_bits25)[image_byte26];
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
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte28] = ((const uint8_t*)&image_bits27)[image_byte28];
            }
        }
    }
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
    uint32_t ld874;
    void* memptr121_local_unwind5;
    uint32_t ld122_local_unwind6;
    void* memptr121_local_unwind_sink117;
    uint32_t ld169_local_unwind8;
    void* memptr1689;
    void* memptr12110;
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
            ld874 = *((uint32_t volatile*)(((void*)0)));
            *(uint32_t*)((void*)0) = (ld874 + 1);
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
                memptr12110 = (void*)arg0;
                *(uint32_t *)memptr12110 += 1;
            }
        }
L_bb_10_local_unwind:
        neverd_seh_normal = 0;
        memptr121_local_unwind5 = (void*)arg0;
        ld122_local_unwind6 = __neverd_seh_load32((uint32_t volatile*)(memptr121_local_unwind5));
        *(uint32_t*)memptr121_local_unwind5 = (ld122_local_unwind6 + 1);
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
            memptr1689 = (void*)arg0;
            *(uint32_t *)memptr1689 += 1;
            goto seh_cleanup14;
seh_cleanup_done16:;
        }
    }
L_bb_14_local_unwind:
    if (((unsigned)var_m20 == 0)) {
        goto L_common_ret;
    } else {
        memptr121_local_unwind_sink117 = memptr121_local_unwind5;
        goto L_common_ret_sink_split;
    }
L_common_ret_sink_split:
    ld169_local_unwind8 = *(uint32_t *)memptr121_local_unwind_sink117;
    *(uint32_t *)memptr121_local_unwind_sink117 = (ld169_local_unwind8 + 1);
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
            memptr1689 = (void*)arg0;
            *(uint32_t *)memptr1689 += 1;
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
    memptr121_local_unwind_sink117 = (void*)arg0;
    goto L_common_ret_sink_split;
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
    void* memptr1570;
    void* memptr195_normal1;
    void* memptr195_local_unwind3252;
    uint32_t EAX_6_03;
    uint32_t ld192_local_unwind4;
    void* memptr195_local_unwind5;
    uint32_t ld196_local_unwind6;
    void* memptr204_local_unwind7;
    uint32_t ld205_local_unwind8;
    uint32_t ld238_local_unwind9;
    uint32_t ld242_local_unwind10;
    void* memptr250_local_unwind11;
    uint32_t ld251_local_unwind12;
    void* memptr285_normal_sink713;
    uint32_t ld286_normal14;
    uint32_t ld15815;
    uint32_t ld16816;
    uint32_t ld17117;
    uint32_t ld192_local_unwind32018;
    uint32_t ld196_local_unwind32619;
    void* memptr204_local_unwind33820;
    uint32_t ld205_local_unwind33921;
    uint32_t ld18022;
    uint32_t ld192_normal23;
    uint32_t ld196_normal24;
    void* memptr204_normal25;
    uint32_t ld205_normal26;
    void* memptr21527;
    uint32_t ld21628;
    uint32_t ld22529;
    uint32_t ld238_normal30;
    void* memptr241_normal31;
    uint32_t ld242_normal32;
    void* memptr250_normal33;
    uint32_t ld251_normal34;
    void* memptr26035;
    uint32_t ld26136;
    void* memptr27037;
    uint32_t ld27138;
    void* memptr28539;
    uint32_t ld23840;
    void* memptr24141;
    void* memptr25042;
    uint32_t ld19243;
    void* memptr19544;
    void* memptr20445;
    uint32_t var_m20;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    var_m20 = 0;
    { uint32_t image_bits46 = 1;
        for (unsigned image_byte47 = 0; image_byte47 < 4; ++image_byte47)
            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte47] = ((const uint8_t*)&image_bits46)[image_byte47];
    }
    goto L_bb_4;
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                memptr1570 = (void*)arg0;
                memptr195_normal1 = (void*)arg0;
                memptr195_local_unwind3252 = (void*)arg0;
                EAX_6_03 = 1;
                neverd_seh_normal = 1;
                goto L_bb_5;
            } __finally {
                if (!neverd_seh_normal) {
                    ld23840 = var_m20;
                    { uint32_t image_bits60 = 10;
                        for (unsigned image_byte61 = 0; image_byte61 < 4; ++image_byte61)
                            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte61] = ((const uint8_t*)&image_bits60)[image_byte61];
                    }
                    memptr24141 = (void*)arg0;
                    *(uint32_t *)memptr24141 += 1;
                    memptr25042 = (void*)ld23840;
                    *(uint32_t *)memptr25042 += 1;
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr28539 = (void*)arg0;
            *(uint32_t *)memptr28539 += 1;
        }
    }
L_bb_5:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                if (((unsigned)EAX_6_03 == 0)) {
                    neverd_seh_normal = 1;
                    goto L_bb_30_normal;
                } else {
                    goto L_bb_8;
                }
L_bb_8:
                __try {
                    __try {
                        if (((unsigned)EAX_6_03 == 10)) {
                            neverd_seh_normal = 1;
                            goto L_bb_24_local_unwind;
                        } else {
                            neverd_seh_normal = 1;
                            goto L_bb_14;
                        }
                    } __finally {
                        if (!neverd_seh_normal) {
                            ld19243 = var_m20;
                            { uint32_t image_bits62 = 0;
                                for (unsigned image_byte63 = 0; image_byte63 < 4; ++image_byte63)
                                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte63] = ((const uint8_t*)&image_bits62)[image_byte63];
                            }
                            memptr19544 = (void*)arg0;
                            *(uint32_t *)memptr19544 += 1;
                            memptr20445 = (void*)ld19243;
                            *(uint32_t *)memptr20445 += 1;
                        }
                    }
L_bb_24_local_unwind:
                    neverd_seh_normal = 0;
                    ld192_local_unwind4 = *((uint32_t volatile*)(&var_m20));
                    { uint32_t image_bits48 = 0;
                        for (unsigned image_byte49 = 0; image_byte49 < 4; ++image_byte49)
                            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte49] = ((const uint8_t*)&image_bits48)[image_byte49];
                    }
                    memptr195_local_unwind5 = (void*)arg0;
                    ld196_local_unwind6 = __neverd_seh_load32((uint32_t volatile*)(memptr195_local_unwind5));
                    *(uint32_t*)memptr195_local_unwind5 = (ld196_local_unwind6 + 1);
                    memptr204_local_unwind7 = (void*)ld192_local_unwind4;
                    ld205_local_unwind8 = __neverd_seh_load32((uint32_t volatile*)(memptr204_local_unwind7));
                    *(uint32_t*)memptr204_local_unwind7 = (ld205_local_unwind8 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_30_local_unwind;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_26;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    ld23840 = var_m20;
                    { uint32_t image_bits64 = 10;
                        for (unsigned image_byte65 = 0; image_byte65 < 4; ++image_byte65)
                            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte65] = ((const uint8_t*)&image_bits64)[image_byte65];
                    }
                    memptr24141 = (void*)arg0;
                    *(uint32_t *)memptr24141 += 1;
                    memptr25042 = (void*)ld23840;
                    *(uint32_t *)memptr25042 += 1;
                }
            }
L_bb_30_local_unwind:
            neverd_seh_normal = 0;
            ld238_local_unwind9 = *((uint32_t volatile*)(&var_m20));
            { uint32_t image_bits50 = 10;
                for (unsigned image_byte51 = 0; image_byte51 < 4; ++image_byte51)
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte51] = ((const uint8_t*)&image_bits50)[image_byte51];
            }
            ld242_local_unwind10 = __neverd_seh_load32((uint32_t volatile*)(memptr195_local_unwind5));
            *(uint32_t*)memptr195_local_unwind5 = (ld242_local_unwind10 + 1);
            memptr250_local_unwind11 = (void*)ld238_local_unwind9;
            ld251_local_unwind12 = __neverd_seh_load32((uint32_t volatile*)(memptr250_local_unwind11));
            *(uint32_t*)memptr250_local_unwind11 = (ld251_local_unwind12 + 1);
            neverd_seh_normal = 1;
            goto L_bb_36_local_unwind;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr28539 = (void*)arg0;
            *(uint32_t *)memptr28539 += 1;
        }
    }
L_bb_36_local_unwind:
    memptr285_normal_sink713 = memptr195_local_unwind5;
    goto L_bb_11;
L_bb_11:
    ld286_normal14 = *(uint32_t *)memptr285_normal_sink713;
    *(uint32_t *)memptr285_normal_sink713 = (ld286_normal14 + 1);
    return 1;
L_bb_14:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                __try {
                    __try {
                        __try {
                            ld15815 = __neverd_seh_load32((uint32_t volatile*)(memptr1570));
                            *(uint32_t*)memptr1570 = (ld15815 + 1);
                            goto L_bb_18;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            goto L_bb_16;
                        }
L_bb_16:
                        ld16816 = *((uint32_t volatile*)(&var_m20));
                        goto L_bb_18;
L_bb_18:
                        ld17117 = 0;
                        for (unsigned image_byte52 = 0; image_byte52 < 4; ++image_byte52)
                            ((uint8_t*)&ld17117)[image_byte52] = ((volatile uint8_t*)(unk_400000 + 37072))[image_byte52];
                        if (((unsigned)ld17117 == 1)) {
                            neverd_seh_normal = 1;
                            goto L_bb_24_local_unwind311;
                        } else {
                            neverd_seh_normal = 1;
                            goto L_bb_24_normal;
                        }
                    } __finally {
                        if (!neverd_seh_normal) {
                            ld19243 = var_m20;
                            { uint32_t image_bits66 = 0;
                                for (unsigned image_byte67 = 0; image_byte67 < 4; ++image_byte67)
                                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte67] = ((const uint8_t*)&image_bits66)[image_byte67];
                            }
                            memptr19544 = (void*)arg0;
                            *(uint32_t *)memptr19544 += 1;
                            memptr20445 = (void*)ld19243;
                            *(uint32_t *)memptr20445 += 1;
                        }
                    }
L_bb_24_local_unwind311:
                    neverd_seh_normal = 0;
                    ld192_local_unwind32018 = *((uint32_t volatile*)(&var_m20));
                    { uint32_t image_bits53 = 0;
                        for (unsigned image_byte54 = 0; image_byte54 < 4; ++image_byte54)
                            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte54] = ((const uint8_t*)&image_bits53)[image_byte54];
                    }
                    ld196_local_unwind32619 = __neverd_seh_load32((uint32_t volatile*)(memptr195_local_unwind3252));
                    *(uint32_t*)memptr195_local_unwind3252 = (ld196_local_unwind32619 + 1);
                    memptr204_local_unwind33820 = (void*)ld192_local_unwind32018;
                    ld205_local_unwind33921 = __neverd_seh_load32((uint32_t volatile*)(memptr204_local_unwind33820));
                    *(uint32_t*)memptr204_local_unwind33820 = (ld205_local_unwind33921 + 1);
                    goto L_bb_5_backedge;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_26;
                }
L_bb_5_backedge:
                ld18022 = 0;
                for (unsigned image_byte55 = 0; image_byte55 < 4; ++image_byte55)
                    ((uint8_t*)&ld18022)[image_byte55] = ((volatile uint8_t*)(unk_400000 + 37072))[image_byte55];
                EAX_6_03 = ld18022;
                neverd_seh_normal = 1;
                goto L_bb_5;
L_bb_24_normal:
                neverd_seh_normal = 0;
                __try {
                    ld192_normal23 = *((uint32_t volatile*)(&var_m20));
                    { uint32_t image_bits56 = 0;
                        for (unsigned image_byte57 = 0; image_byte57 < 4; ++image_byte57)
                            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte57] = ((const uint8_t*)&image_bits56)[image_byte57];
                    }
                    ld196_normal24 = __neverd_seh_load32((uint32_t volatile*)(memptr195_normal1));
                    *(uint32_t*)memptr195_normal1 = (ld196_normal24 + 1);
                    memptr204_normal25 = (void*)ld192_normal23;
                    ld205_normal26 = __neverd_seh_load32((uint32_t volatile*)(memptr204_normal25));
                    *(uint32_t*)memptr204_normal25 = (ld205_normal26 + 1);
                    goto L_bb_5_backedge;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_26;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    ld23840 = var_m20;
                    { uint32_t image_bits68 = 10;
                        for (unsigned image_byte69 = 0; image_byte69 < 4; ++image_byte69)
                            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte69] = ((const uint8_t*)&image_bits68)[image_byte69];
                    }
                    memptr24141 = (void*)arg0;
                    *(uint32_t *)memptr24141 += 1;
                    memptr25042 = (void*)ld23840;
                    *(uint32_t *)memptr25042 += 1;
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr28539 = (void*)arg0;
            *(uint32_t *)memptr28539 += 1;
        }
    }
L_bb_26:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                memptr21527 = (void*)arg0;
                ld21628 = __neverd_seh_load32((uint32_t volatile*)(memptr21527));
                *(uint32_t*)memptr21527 = (ld21628 + 1);
                ld22529 = *((uint32_t volatile*)(&var_m20));
                neverd_seh_normal = 1;
                goto L_bb_30_normal;
            } __finally {
                if (!neverd_seh_normal) {
                    ld23840 = var_m20;
                    { uint32_t image_bits70 = 10;
                        for (unsigned image_byte71 = 0; image_byte71 < 4; ++image_byte71)
                            ((volatile uint8_t*)(unk_400000 + 37072))[image_byte71] = ((const uint8_t*)&image_bits70)[image_byte71];
                    }
                    memptr24141 = (void*)arg0;
                    *(uint32_t *)memptr24141 += 1;
                    memptr25042 = (void*)ld23840;
                    *(uint32_t *)memptr25042 += 1;
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr28539 = (void*)arg0;
            *(uint32_t *)memptr28539 += 1;
        }
    }
L_bb_30_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld238_normal30 = *((uint32_t volatile*)(&var_m20));
            { uint32_t image_bits58 = 10;
                for (unsigned image_byte59 = 0; image_byte59 < 4; ++image_byte59)
                    ((volatile uint8_t*)(unk_400000 + 37072))[image_byte59] = ((const uint8_t*)&image_bits58)[image_byte59];
            }
            memptr241_normal31 = (void*)arg0;
            ld242_normal32 = __neverd_seh_load32((uint32_t volatile*)(memptr241_normal31));
            *(uint32_t*)memptr241_normal31 = (ld242_normal32 + 1);
            memptr250_normal33 = (void*)ld238_normal30;
            ld251_normal34 = __neverd_seh_load32((uint32_t volatile*)(memptr250_normal33));
            *(uint32_t*)memptr250_normal33 = (ld251_normal34 + 1);
            neverd_seh_normal = 1;
            goto L_bb_34;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_32;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr28539 = (void*)arg0;
            *(uint32_t *)memptr28539 += 1;
        }
    }
L_bb_32:
    neverd_seh_normal = 0;
    __try {
        memptr26035 = (void*)arg0;
        ld26136 = __neverd_seh_load32((uint32_t volatile*)(memptr26035));
        *(uint32_t*)memptr26035 = (ld26136 + 1);
        neverd_seh_normal = 1;
        goto L_bb_34;
    } __finally {
        if (!neverd_seh_normal) {
            memptr28539 = (void*)arg0;
            *(uint32_t *)memptr28539 += 1;
        }
    }
L_bb_34:
    neverd_seh_normal = 0;
    __try {
        memptr27037 = (void*)arg0;
        ld27138 = __neverd_seh_load32((uint32_t volatile*)(memptr27037));
        *(uint32_t*)memptr27037 = (ld27138 + 1);
        neverd_seh_normal = 1;
        goto L_bb_35;
    } __finally {
        if (!neverd_seh_normal) {
            memptr28539 = (void*)arg0;
            *(uint32_t *)memptr28539 += 1;
        }
    }
L_bb_35:
    memptr285_normal_sink713 = (void*)arg0;
    goto L_bb_11;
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
    void* memptr113_local_unwind3;
    uint32_t ld114_local_unwind4;
    uint32_t ld124_local_unwind5;
    uint32_t ld137_local_unwind6;
    void* memptr150_normal_sink47;
    uint32_t ld151_normal8;
    void* memptr123_normal9;
    uint32_t ld124_normal10;
    void* memptr136_normal11;
    uint32_t ld137_normal12;
    void* memptr15013;
    void* memptr13614;
    void* memptr12315;
    void* memptr11316;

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
                                memptr11316 = (void*)arg0;
                                *(uint32_t *)memptr11316 += 1;
                            }
                        }
L_bb_15_local_unwind:
                        neverd_seh_normal = 0;
                        memptr113_local_unwind3 = (void*)arg0;
                        ld114_local_unwind4 = __neverd_seh_load32((uint32_t volatile*)(memptr113_local_unwind3));
                        *(uint32_t*)memptr113_local_unwind3 = (ld114_local_unwind4 + 1);
                        neverd_seh_normal = 1;
                        goto L_bb_18_local_unwind;
                    } __finally {
                        if (!neverd_seh_normal) {
                            memptr12315 = (void*)arg0;
                            *(uint32_t *)memptr12315 += 1;
                        }
                    }
L_bb_18_local_unwind:
                    neverd_seh_normal = 0;
                    ld124_local_unwind5 = __neverd_seh_load32((uint32_t volatile*)(memptr113_local_unwind3));
                    *(uint32_t*)memptr113_local_unwind3 = (ld124_local_unwind5 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_24_local_unwind;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_24_normal;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    memptr13614 = (void*)arg0;
                    *(uint32_t *)memptr13614 += 1;
                }
            }
L_bb_24_local_unwind:
            neverd_seh_normal = 0;
            ld137_local_unwind6 = __neverd_seh_load32((uint32_t volatile*)(memptr113_local_unwind3));
            *(uint32_t*)memptr113_local_unwind3 = (ld137_local_unwind6 + 1);
            goto L_seh_try_end_0_6;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_29;
        }
L_seh_try_end_0_6:
        memptr150_normal_sink47 = memptr113_local_unwind3;
        neverd_seh_normal = 1;
        goto L_bb_13;
    } __finally {
        if (!neverd_seh_normal) {
            memptr15013 = (void*)arg0;
            *(uint32_t *)memptr15013 += 1;
        }
    }
L_bb_13:
    ld151_normal8 = *(uint32_t *)memptr150_normal_sink47;
    *(uint32_t *)memptr150_normal_sink47 = (ld151_normal8 + 1);
    return;
L_bb_18_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                __try {
                    memptr123_normal9 = (void*)arg0;
                    ld124_normal10 = __neverd_seh_load32((uint32_t volatile*)(memptr123_normal9));
                    *(uint32_t*)memptr123_normal9 = (ld124_normal10 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_24_normal;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_24_normal;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    memptr13614 = (void*)arg0;
                    *(uint32_t *)memptr13614 += 1;
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_29;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr15013 = (void*)arg0;
            *(uint32_t *)memptr15013 += 1;
        }
    }
L_bb_24_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            memptr136_normal11 = (void*)arg0;
            ld137_normal12 = __neverd_seh_load32((uint32_t volatile*)(memptr136_normal11));
            *(uint32_t*)memptr136_normal11 = (ld137_normal12 + 1);
            neverd_seh_normal = 1;
            goto L_bb_29;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_29;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr15013 = (void*)arg0;
            *(uint32_t *)memptr15013 += 1;
        }
    }
L_bb_29:
    memptr150_normal_sink47 = (void*)arg0;
    goto L_bb_13;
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
    void* memptr1162;
    uint32_t ld1173;
    void* memptr169_normal4;
    void* memptr1695;
    uint32_t arg0_filter1916;
    uint32_t arg0_filter1907;
    uint32_t arg0_filter1898;
    uint32_t arg0_filter9;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter1916 = arg0;
    arg0_filter1907 = arg0;
    arg0_filter1898 = arg0;
    arg0_filter9 = arg0;
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m20 = 0;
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
                                    goto L_bb_39;
                                } __except ((int32_t)sub_405610_seh_filter_4216496((void *)GetExceptionInformation(), &arg0_filter9, &frame0)) {
                                    neverd_seh_normal = 1;
                                    goto L_bb_39;
                                }
                            } __except ((int32_t)sub_405610_seh_filter_4216528((void *)GetExceptionInformation(), &arg0_filter1898, &frame0)) {
                                goto L_bb_21;
                            }
L_bb_21:
                            ld1121 = *((uint32_t volatile*)(&frame0.var_m20));
                            memptr1162 = (void*)ld1121;
                            ld1173 = __neverd_seh_load32((uint32_t volatile*)(memptr1162));
                            *(uint32_t*)memptr1162 = (ld1173 + 2);
                            neverd_seh_normal = 1;
                            goto L_bb_39;
                        } __except ((int32_t)sub_405610_seh_filter_4216561((void *)GetExceptionInformation(), &arg0_filter1907, &frame0)) {
                            neverd_seh_normal = 1;
                            goto L_bb_39;
                        }
                    } __except ((int32_t)sub_405610_seh_filter_4216581((void *)GetExceptionInformation(), &arg0_filter1916, &frame0)) {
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
            memptr1695 = (void*)arg0;
            *(uint32_t *)memptr1695 += 1;
        }
    }
L_bb_39:
    memptr169_normal4 = (void*)arg0;
    *(uint32_t *)memptr169_normal4 += 1;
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
    ld120_filter1 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x30U) + -24));
    ld124_filter2 = *(uint32_t *)((void*)ld120_filter1);
    ld128_filter3 = *(uint32_t *)((void*)ld124_filter2);
    return (uint32_t)(((uint8_t)(((unsigned)ld128_filter3 == (unsigned)arg0_value0)) & 0x1));
}

/* sub_401330.seh_filter.4199299 */
static uint32_t sub_401330_seh_filter_4199299(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld114_filter1;
    uint32_t call123_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x38U)), &memory_value3, 4);
    }
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x50U) + -48)) = arg0_value0;
    ld114_filter1 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x50U) + -24));
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x50U) + -52)) = ld114_filter1;
    call123_filter2 = sub_4013F0(ld114_filter1, arg0_value0);
    return call123_filter2;
}

/* sub_401530.seh_filter.4199963 */
static uint32_t sub_401530_seh_filter_4199963(void* exception_pointers, void* frame) {
    uint32_t ld3693_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3693_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld3693_filter0;
}

/* sub_401530.seh_filter.4200083 */
static uint32_t sub_401530_seh_filter_4200083(void* exception_pointers, void* frame) {
    uint32_t ld3820_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3820_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld3820_filter0;
}

/* sub_401530.seh_filter.4200203 */
static uint32_t sub_401530_seh_filter_4200203(void* exception_pointers, void* frame) {
    uint32_t ld3949_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3949_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld3949_filter0;
}

/* sub_401530.seh_filter.4200305 */
static uint32_t sub_401530_seh_filter_4200305(void* exception_pointers, void* frame) {
    uint32_t ld4043_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4043_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld4043_filter0;
}

/* sub_401530.seh_filter.4200464 */
static uint32_t sub_401530_seh_filter_4200464(void* exception_pointers, void* frame) {
    uint32_t ld4213_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4213_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld4213_filter0;
}

/* sub_401530.seh_filter.4200624 */
static uint32_t sub_401530_seh_filter_4200624(void* exception_pointers, void* frame) {
    uint32_t ld4355_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4355_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld4355_filter0;
}

/* sub_401530.seh_filter.4200749 */
static uint32_t sub_401530_seh_filter_4200749(void* exception_pointers, void* frame) {
    uint32_t ld4454_filter0;
    uint32_t ld4458_filter1;
    uint32_t ld4462_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4454_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4458_filter1 = *(uint32_t *)((void*)ld4454_filter0);
    ld4462_filter2 = *(uint32_t *)((void*)ld4458_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -84)) = ld4462_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4462_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4200886 */
static uint32_t sub_401530_seh_filter_4200886(void* exception_pointers, void* frame) {
    uint32_t ld4584_filter0;
    uint32_t ld4588_filter1;
    uint32_t ld4592_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4584_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4588_filter1 = *(uint32_t *)((void*)ld4584_filter0);
    ld4592_filter2 = *(uint32_t *)((void*)ld4588_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -88)) = ld4592_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4592_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4201017 */
static uint32_t sub_401530_seh_filter_4201017(void* exception_pointers, void* frame) {
    uint32_t ld4708_filter0;
    uint32_t ld4712_filter1;
    uint32_t ld4716_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4708_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4712_filter1 = *(uint32_t *)((void*)ld4708_filter0);
    ld4716_filter2 = *(uint32_t *)((void*)ld4712_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -92)) = ld4716_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4716_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4201146 */
static uint32_t sub_401530_seh_filter_4201146(void* exception_pointers, void* frame) {
    uint32_t ld4840_filter0;
    uint32_t ld4844_filter1;
    uint32_t ld4848_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4840_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4844_filter1 = *(uint32_t *)((void*)ld4840_filter0);
    ld4848_filter2 = *(uint32_t *)((void*)ld4844_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -96)) = ld4848_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4848_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4201276 */
static uint32_t sub_401530_seh_filter_4201276(void* exception_pointers, void* frame) {
    uint32_t ld4953_filter0;
    uint32_t ld4957_filter1;
    uint32_t ld4961_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4953_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4957_filter1 = *(uint32_t *)((void*)ld4953_filter0);
    ld4961_filter2 = *(uint32_t *)((void*)ld4957_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -100)) = ld4961_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4961_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4201335 */
static uint32_t sub_401530_seh_filter_4201335(void* exception_pointers, void* frame) {
    uint32_t ld5014_filter0;
    uint32_t ld5018_filter1;
    uint32_t ld5022_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5014_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5018_filter1 = *(uint32_t *)((void*)ld5014_filter0);
    ld5022_filter2 = *(uint32_t *)((void*)ld5018_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -104)) = ld5022_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5022_filter2 == 0)) & 0x1));
}

/* sub_401530.seh_filter.4201508 */
static uint32_t sub_401530_seh_filter_4201508(void* exception_pointers, void* frame) {
    uint32_t ld5185_filter0;
    uint32_t ld5189_filter1;
    uint32_t ld5193_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5185_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5189_filter1 = *(uint32_t *)((void*)ld5185_filter0);
    ld5193_filter2 = *(uint32_t *)((void*)ld5189_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -108)) = ld5193_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5193_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4201567 */
static uint32_t sub_401530_seh_filter_4201567(void* exception_pointers, void* frame) {
    uint32_t ld5246_filter0;
    uint32_t ld5250_filter1;
    uint32_t ld5254_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5246_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5250_filter1 = *(uint32_t *)((void*)ld5246_filter0);
    ld5254_filter2 = *(uint32_t *)((void*)ld5250_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -112)) = ld5254_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5254_filter2 == 0)) & 0x1));
}

/* sub_401530.seh_filter.4201771 */
static uint32_t sub_401530_seh_filter_4201771(void* exception_pointers, void* frame) {
    uint32_t ld5437_filter0;
    uint32_t ld5441_filter1;
    uint32_t ld5445_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5437_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5441_filter1 = *(uint32_t *)((void*)ld5437_filter0);
    ld5445_filter2 = *(uint32_t *)((void*)ld5441_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -116)) = ld5445_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5445_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4203547 */
static uint32_t sub_401530_seh_filter_4203547(void* exception_pointers, void* frame) {
    uint32_t v0;
    uint32_t add7154_filter1;
    uint32_t ld7165_filter2;
    uint32_t call7176_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value4, 4);
    }
    v0 = (uint32_t)(void*)((uint8_t*)(frame) + 0x110U);
    add7154_filter1 = v0 + -8;
    *(uint32_t *)((void*)(v0 + -236)) = add7154_filter1;
    ld7165_filter2 = *(uint32_t *)((void*)(v0 + -136));
    *(uint32_t *)((void*)(v0 + -240)) = ld7165_filter2;
    call7176_filter3 = sub_4013C0(ld7165_filter2, add7154_filter1);
    return call7176_filter3;
}

/* sub_401530.seh_filter.4203724 */
static uint32_t sub_401530_seh_filter_4203724(void* exception_pointers, void* frame) {
    uint32_t ld7313_filter0;
    uint32_t ld7317_filter1;
    uint32_t ld7321_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld7313_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld7317_filter1 = *(uint32_t *)((void*)ld7313_filter0);
    ld7321_filter2 = *(uint32_t *)((void*)ld7317_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -144)) = ld7321_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld7321_filter2 == (unsigned)-1073741675)) & 0x1));
}

/* sub_401530.seh_filter.4207819 */
static uint32_t sub_401530_seh_filter_4207819(void* exception_pointers, void* frame) {
    uint32_t ld10811_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld10811_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld10811_filter0;
}

/* sub_401530.seh_filter.4208170 */
static uint32_t sub_401530_seh_filter_4208170(void* exception_pointers, void* frame) {
    uint32_t ld11164_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11164_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld11164_filter0;
}

/* sub_401530.seh_filter.4208219 */
static uint32_t sub_401530_seh_filter_4208219(void* exception_pointers, void* frame) {
    uint32_t ld11237_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11237_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return (ld11237_filter0 + -3);
}

/* sub_403DC0.seh_filter.4210235 */
static uint32_t sub_403DC0_seh_filter_4210235(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr137_filter1;
    uint32_t ld138_filter2;
    uint32_t common_ret_op3;
    uint32_t call149_filter4;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value5, 4);
    }
    memptr137_filter1 = (void*)arg0_value0;
    ld138_filter2 = *(uint32_t *)memptr137_filter1;
    *(uint32_t *)memptr137_filter1 = (ld138_filter2 + 1);
    if (!(ld138_filter2)) {
        call149_filter4 = sub_403DA0();
        common_ret_op3 = call149_filter4;
    } else {
        common_ret_op3 = 0;
        goto L_common_ret;
    }
L_common_ret:
    return common_ret_op3;
}

/* sub_403E80.seh_filter.4210431 */
static uint32_t sub_403E80_seh_filter_4210431(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr129_filter1;
    uint32_t ld130_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr129_filter1 = (void*)arg0_value0;
    ld130_filter2 = *(uint32_t *)memptr129_filter1;
    *(uint32_t *)memptr129_filter1 = (ld130_filter2 + 2);
    return (uint32_t)(((uint8_t)(((unsigned)ld130_filter2 == 0)) & 0x1));
}

/* sub_403F40.seh_filter.4210716 */
static uint32_t sub_403F40_seh_filter_4210716(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr250_filter1;
    uint32_t ld251_filter2;
    uint32_t common_ret_op3;
    uint32_t call262_filter4;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value5, 4);
    }
    memptr250_filter1 = (void*)arg0_value0;
    ld251_filter2 = *(uint32_t *)memptr250_filter1;
    *(uint32_t *)memptr250_filter1 = (ld251_filter2 + 3);
    if (!(ld251_filter2)) {
        call262_filter4 = sub_403DA0();
        common_ret_op3 = call262_filter4;
    } else {
        common_ret_op3 = 0;
        goto L_common_ret;
    }
L_common_ret:
    return common_ret_op3;
}

/* sub_404060.seh_filter.4211009 */
static uint32_t sub_404060_seh_filter_4211009(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr257_filter1;
    uint32_t ld258_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    memptr257_filter1 = (void*)arg0_value0;
    ld258_filter2 = *(uint32_t *)memptr257_filter1;
    *(uint32_t *)memptr257_filter1 = (ld258_filter2 + 4);
    return (uint32_t)(((uint8_t)(((unsigned)ld258_filter2 == 0)) & 0x1));
}

/* sub_404180.seh_filter.4211254 */
static uint32_t sub_404180_seh_filter_4211254(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr198_filter1;
    uint32_t ld199_filter2;
    uint32_t call210_filter3;
    uint32_t EAX_12_04;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value5, 4);
    }
    memptr198_filter1 = (void*)arg0_value0;
    ld199_filter2 = *(uint32_t *)memptr198_filter1;
    *(uint32_t *)memptr198_filter1 = (ld199_filter2 + 5);
    if (!(ld199_filter2)) {
        goto L_bb_18_filter;
    } else {
        EAX_12_04 = 0;
        goto L_bb_20_filter;
    }
L_bb_18_filter:
    call210_filter3 = sub_403DA0();
    EAX_12_04 = call210_filter3;
L_bb_20_filter:
    return EAX_12_04;
}

/* sub_404270.seh_filter.4211499 */
static uint32_t sub_404270_seh_filter_4211499(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr204_filter1;
    uint32_t ld205_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    memptr204_filter1 = (void*)arg0_value0;
    ld205_filter2 = *(uint32_t *)memptr204_filter1;
    *(uint32_t *)memptr204_filter1 = (ld205_filter2 + 6);
    return (uint32_t)(((uint8_t)(((unsigned)ld205_filter2 == 0)) & 0x1));
}

/* sub_404360.seh_filter.4211705 */
static uint32_t sub_404360_seh_filter_4211705(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr189_filter1;
    uint32_t ld190_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    memptr189_filter1 = (void*)arg0_value0;
    ld190_filter2 = *(uint32_t *)memptr189_filter1;
    *(uint32_t *)memptr189_filter1 = (ld190_filter2 + 7);
    return (uint32_t)(((uint8_t)(((unsigned)ld190_filter2 == 0)) & 0x1));
}

/* sub_404360.seh_filter.4211788 */
static uint32_t sub_404360_seh_filter_4211788(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr256_filter1;
    uint32_t add258_filter2;
    uint32_t call268_filter3;
    uint32_t EAX_17_04;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value5, 4);
    }
    memptr256_filter1 = (void*)arg0_value0;
    add258_filter2 = (*(uint32_t *)memptr256_filter1 += 7);
    if ((unsigned)add258_filter2 == 0x1C) {
        goto L_bb_23_filter;
    } else {
        EAX_17_04 = 0;
        goto L_bb_25_filter;
    }
L_bb_23_filter:
    call268_filter3 = sub_403DA0();
    EAX_17_04 = call268_filter3;
L_bb_25_filter:
    return EAX_17_04;
}

/* sub_404490.seh_filter.4212009 */
static uint32_t sub_404490_seh_filter_4212009(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr192_filter1;
    uint32_t ld193_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    memptr192_filter1 = (void*)arg0_value0;
    ld193_filter2 = *(uint32_t *)memptr192_filter1;
    *(uint32_t *)memptr192_filter1 = (ld193_filter2 + 8);
    return (uint32_t)(((uint8_t)(((unsigned)ld193_filter2 == 0)) & 0x1));
}

/* sub_404490.seh_filter.4212097 */
static uint32_t sub_404490_seh_filter_4212097(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr262_filter1;
    uint32_t ld263_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    memptr262_filter1 = (void*)arg0_value0;
    ld263_filter2 = *(uint32_t *)memptr262_filter1;
    *(uint32_t *)memptr262_filter1 = (ld263_filter2 + 8);
    return (uint32_t)(((uint8_t)(((unsigned)ld263_filter2 == 0x18)) & 0x1));
}

/* sub_4045C0.seh_filter.4212313 */
static uint32_t sub_4045C0_seh_filter_4212313(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr190_filter1;
    uint32_t ld191_filter2;
    uint32_t common_ret_op3;
    uint32_t call202_filter4;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value5, 4);
    }
    memptr190_filter1 = (void*)arg0_value0;
    ld191_filter2 = *(uint32_t *)memptr190_filter1;
    *(uint32_t *)memptr190_filter1 = (ld191_filter2 + 9);
    if (!(ld191_filter2)) {
        call202_filter4 = sub_403DA0();
        common_ret_op3 = call202_filter4;
    } else {
        common_ret_op3 = 0;
        goto L_common_ret;
    }
L_common_ret:
    return common_ret_op3;
}

/* sub_4045C0.seh_filter.4212399 */
static uint32_t sub_4045C0_seh_filter_4212399(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr257_filter1;
    uint32_t ld258_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    memptr257_filter1 = (void*)arg0_value0;
    ld258_filter2 = *(uint32_t *)memptr257_filter1;
    *(uint32_t *)memptr257_filter1 = (ld258_filter2 + 9);
    return (uint32_t)(((uint8_t)(((unsigned)ld258_filter2 == 0x1B)) & 0x1));
}

/* sub_4046F0.seh_filter.4212622 */
static uint32_t sub_4046F0_seh_filter_4212622(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr202_filter1;
    uint32_t ld203_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    memptr202_filter1 = (void*)arg0_value0;
    ld203_filter2 = *(uint32_t *)memptr202_filter1;
    *(uint32_t *)memptr202_filter1 = (ld203_filter2 + 10);
    return (uint32_t)(((uint8_t)(((unsigned)ld203_filter2 == 0)) & 0x1));
}

/* sub_4046F0.seh_filter.4212705 */
static uint32_t sub_4046F0_seh_filter_4212705(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr269_filter1;
    uint32_t ld270_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    memptr269_filter1 = (void*)arg0_value0;
    ld270_filter2 = *(uint32_t *)memptr269_filter1;
    *(uint32_t *)memptr269_filter1 = (ld270_filter2 + 10);
    return (uint32_t)(((uint8_t)(((unsigned)ld270_filter2 == 0x1E)) & 0x1));
}

/* sub_404CC0.seh_filter.4214056 */
static uint32_t sub_404CC0_seh_filter_4214056(void* exception_pointers, void* frame) {
    uint32_t call289_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x58U)), &memory_value1, 4);
    }
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x70U) + -52)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D8U);
    call289_filter0 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D8U));
    return 1;
}

/* sub_404F50.seh_filter.4214746 */
static uint32_t sub_404F50_seh_filter_4214746(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr105_filter1;
    uint32_t call113_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr105_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr105_filter1 += 1;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x30U) + -48)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76BCU);
    call113_filter2 = sub_403D80((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76BCU));
    return 0;
}

/* sub_405610.seh_filter.4216496 */
static uint32_t sub_405610_seh_filter_4216496(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr80_filter1;
    uint32_t ld81_filter2;
    uint32_t ld94_filter3;
    uint32_t ld98_filter4;
    uint32_t EAX_10_05;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value6 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value6, 4);
    }
    memptr80_filter1 = (void*)arg0_value0;
    ld81_filter2 = *(uint32_t *)memptr80_filter1;
    *(uint32_t *)memptr80_filter1 = (ld81_filter2 + 1);
    if (!(ld81_filter2)) {
        goto L_bb_16_filter;
    } else {
        EAX_10_05 = 0;
        goto L_bb_18_filter;
    }
L_bb_16_filter:
    ld94_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x30U) + -32));
    ld98_filter4 = *(uint32_t *)((void*)ld94_filter3);
    EAX_10_05 = ld98_filter4;
L_bb_18_filter:
    return EAX_10_05;
}

/* sub_405610.seh_filter.4216528 */
static uint32_t sub_405610_seh_filter_4216528(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr101_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value2, 4);
    }
    memptr101_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr101_filter1 += 1;
    return 1;
}

/* sub_405610.seh_filter.4216561 */
static uint32_t sub_405610_seh_filter_4216561(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr125_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value2, 4);
    }
    memptr125_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr125_filter1 += 1;
    return 0;
}

/* sub_405610.seh_filter.4216581 */
static uint32_t sub_405610_seh_filter_4216581(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr133_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value2, 4);
    }
    memptr133_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr133_filter1 += 1;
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
