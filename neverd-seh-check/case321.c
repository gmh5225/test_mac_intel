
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












#ifndef NEVERD_X86_SEGMENT_MOVE
#if defined(__has_builtin)
#if __has_builtin(__builtin_ia32_readseg) && __has_builtin(__builtin_ia32_readseg_mem) && __has_builtin(__builtin_ia32_writeseg) && __has_builtin(__builtin_ia32_writeseg_mem)
#define NEVERD_X86_SEGMENT_MOVE(native, ...) native
#endif
#endif
#ifndef NEVERD_X86_SEGMENT_MOVE
#define NEVERD_X86_SEGMENT_MOVE(native, ...) __VA_ARGS__
#endif
#endif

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
uint32_t sub_403DC0(uint32_t arg0);
uint32_t sub_403DE0();
void sub_403E00(uint32_t arg0, uint32_t arg1);
void sub_403EC0(uint32_t arg0, uint32_t arg1);
void sub_403F80(uint32_t arg0, uint32_t arg1);
void sub_4040A0(uint32_t arg0, uint32_t arg1);
void sub_4041C0(uint32_t arg0, uint32_t arg1);
void sub_4042B0(uint32_t arg0, uint32_t arg1);
void sub_4043A0(uint32_t arg0, uint32_t arg1);
void sub_4044D0(uint32_t arg0, uint32_t arg1);
void sub_404600(uint32_t arg0, uint32_t arg1);
void sub_404730(uint32_t arg0, uint32_t arg1);
uint32_t sub_404860();
uint32_t sub_404D00();
void sub_404F90(uint32_t arg0, uint32_t arg1);
uint32_t sub_405050();
void sub_405130(uint32_t arg0);
uint32_t sub_4051C0();
void sub_4052C0(uint32_t arg0);
uint32_t sub_405390(uint32_t arg0);
void sub_405520(uint32_t arg0);
void sub_405650(uint32_t arg0);
uint32_t sub_4057C0(uint32_t arg0, uint32_t arg1);
void sub_4057E0();
uint32_t sub_4057F0();
void sub_405890();
uint32_t sub_4058B0(uint32_t arg0);
uint32_t sub_4059D0(uint32_t arg0);
uint32_t sub_4059E1(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg31);
void sub_405A10(uint32_t arg0);
uint32_t sub_405A1E(uint32_t arg0, uint32_t arg1);
uint32_t sub_405A41();
uint32_t sub_405AEC();
uint32_t sub_405AF4();
uint32_t sub_405B06();
uint32_t sub_405C8B();
uint32_t sub_405C95(uint32_t arg0);
uint32_t sub_405CBD(void);
uint32_t sub_405CC0(void);
void sub_405DB8(uint32_t arg0);
uint32_t sub_405DC6(uint32_t arg0, uint32_t arg1);
uint32_t sub_405E08();
uint8_t sub_405E3A(uint32_t arg0);
uint8_t sub_405E73(uint32_t arg0);
uint8_t sub_405EFA(uint32_t arg0);
uint32_t sub_405F91(uint32_t arg0);
uint8_t sub_405FAE(uint32_t arg0, uint32_t arg1);
uint32_t sub_405FD6(uint32_t arg0);
uint32_t sub_406004(uint32_t arg0);
uint32_t sub_406019();
void sub_406066();
uint32_t sub_4060B1();
uint32_t sub_4060B4();
uint32_t sub_4060B8();
void sub_4060BE();
uint8_t sub_4060CA();
uint32_t sub_4060CD();
void sub_4060EE();
uint32_t sub_4060F1();
uint32_t sub_4060F7();
uint32_t sub_406114();
uint32_t sub_406120();
uint32_t sub_406126();
uint32_t sub_40612C(uint32_t arg0);
uint32_t sub_406241();
uint32_t sub_406246();
uint32_t sub_406288();
uint32_t sub_406294(uint32_t arg0);
void sub_4062EA();
void sub_4062F5();
void sub_406321();
uint32_t sub_406350(uint32_t arg0, uint32_t arg1);
void sub_406395(uint32_t arg0);
uint32_t sub_40639A();
uint32_t sub_4066B4();
uint32_t sub_4067A4(uint32_t arg0, uint32_t arg1);
void sub_406820();
void sub_406828();
uint32_t sub_406835(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);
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
static uint32_t sub_401530_seh_filter_4207869(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4208220(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4208269(void* exception_pointers, void* frame);
static uint32_t sub_403E00_seh_filter_4210299(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_403EC0_seh_filter_4210495(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_403F80_seh_filter_4210780(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4040A0_seh_filter_4211073(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4041C0_seh_filter_4211318(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4042B0_seh_filter_4211563(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4043A0_seh_filter_4211769(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4043A0_seh_filter_4211852(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4044D0_seh_filter_4212073(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4044D0_seh_filter_4212161(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404600_seh_filter_4212377(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404600_seh_filter_4212463(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404730_seh_filter_4212686(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404730_seh_filter_4212769(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404D00_seh_filter_4214120(void* exception_pointers, void* frame);
static uint32_t sub_404F90_seh_filter_4214810(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_405650_seh_filter_4216560(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_405650_seh_filter_4216592(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_405650_seh_filter_4216625(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_405650_seh_filter_4216645(void* exception_pointers, void* arg0, void* frame);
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
static uint32_t sub_405B06_seh_filter_4217904(void* exception_pointers, void* frame);
extern int32_t _initialize_onexit_table(struct _onexit_table_t *);
static uint32_t sub_405EFA_seh_filter_4218722(void* exception_pointers, void* frame);
extern int32_t _crt_atexit(void (*)(void));
extern int32_t _register_onexit_function(struct _onexit_table_t *, int32_t (*)(void));
extern int32_t _controlfp_s(uint32_t *, uint32_t, uint32_t);
extern void **__current_exception(void);
extern void **__current_exception_context(void);
extern void terminate(void);
uint32_t __CxxFrameHandler3(uint32_t, uint32_t, uint32_t, uint32_t);
extern __attribute__((stdcall)) void *GetCurrentProcess(void);
extern __attribute__((stdcall)) uint32_t GetCurrentProcessId(void);
extern __attribute__((stdcall)) uint32_t GetCurrentThreadId(void);
extern __attribute__((stdcall)) void *GetModuleHandleW(const uint16_t *);
extern __attribute__((stdcall)) void GetSystemTimeAsFileTime(void *);
extern __attribute__((stdcall)) void InitializeSListHead(void *);
extern __attribute__((stdcall)) int32_t IsDebuggerPresent(void);
extern __attribute__((stdcall)) int32_t IsProcessorFeaturePresent(uint32_t);
extern __attribute__((stdcall)) int32_t QueryPerformanceCounter(int64_t *);
extern __attribute__((stdcall)) void RaiseException(uint32_t, uint32_t, uint32_t, const uintptr_t *);
extern __attribute__((stdcall)) void *SetUnhandledExceptionFilter(int32_t (__attribute__((stdcall)) *)(void *));
extern __attribute__((stdcall)) int32_t TerminateProcess(void *, uint32_t);
extern __attribute__((stdcall)) int32_t UnhandledExceptionFilter(void *);
extern FILE *__acrt_iob_func(uint32_t);
extern int32_t __stdio_common_vfprintf(uint64_t, FILE *, const char *, _locale_t, char *);
/* neverd.image: 0x400000 (original loaded image storage) */
extern uint8_t unk_400000[47044];
/* neverd.image-code: 0x407108=sub_405A41 0x407108=sub_405A41 0x407108=sub_405A41 0x407108=sub_405A41 0x407108=sub_405A41 0x407108=sub_405A41 0x407108=sub_405A41 0x407108=sub_405A41 0x407108=sub_405A41 0x407108=sub_405A41 0x407108=sub_405A41 0x407108=sub_405A41 0x407108=sub_405A41 0x407108=sub_405A41 0x407108=sub_405A41 0x407108=sub_405A41 0x407108=sub_405A41 0x407108=sub_405A41 0x407108=sub_405A41 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E 0x40781C=sub_405A1E */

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
 * code=[0x401530, 0x403E00) */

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
    uint8_t ESI_67_080_known81 = 0;
    uint8_t ESI_69_082_known83 = 0;
    uint8_t ESI_72_084_known85 = 0;
    uint8_t zext1231686_known87 = 0;
    uint8_t zext1232288_known89 = 0;
    uint8_t zext12381_normal90_known91 = 0;
    uint8_t zext12387_normal92_known93 = 0;
    uint8_t ESI_75_094_known95 = 0;
    uint8_t zext1248296_known97 = 0;
    uint8_t zext1248998_known99 = 0;
    uint8_t zext12551_normal100_known101 = 0;
    uint8_t zext12558_normal102_known103 = 0;
    uint32_t call104;
    void* memptr3623105;
    uint32_t call3624106;
    uint32_t ld3691_normal107;
    uint32_t ld3666108;
    void* memptr3676109;
    uint32_t call3677110;
    uint32_t call3709111;
    uint32_t call3722112;
    uint32_t add3755113;
    uint32_t EAX_21_0114;
    uint32_t call3775115;
    uint32_t call3788116;
    uint32_t call3801117;
    uint32_t ld3835118;
    uint32_t ld3840119;
    uint32_t ld3845120;
    uint32_t ld3868122;
    uint32_t sub3882123;
    uint32_t EAX_31_0124;
    uint32_t call3902125;
    uint32_t call3915126;
    uint32_t call3928127;
    uint32_t ld3962128;
    uint32_t ld3967129;
    uint32_t ld3972130;
    uint32_t ld3997132;
    uint32_t add4011133;
    uint32_t EAX_41_0134;
    uint32_t call4031135;
    uint32_t call4044136;
    uint32_t call4057137;
    uint32_t ld4081138;
    uint32_t ld4085139;
    uint32_t add4086140;
    uint32_t add4105141;
    uint32_t EAX_52_0142;
    uint32_t call4125143;
    uint32_t call4138144;
    uint32_t call4151145;
    uint32_t ld4189146;
    uint32_t ld4194147;
    uint32_t ld4199148;
    uint32_t ld4243_normal150;
    uint32_t ld4249_normal151;
    uint32_t ld4237152;
    uint32_t ld4274153;
    uint32_t EAX_66_0154;
    uint32_t call4296155;
    uint32_t call4309156;
    uint32_t call4322157;
    uint32_t ld4350158;
    uint32_t ld4354159;
    uint32_t ld4385_normal160;
    uint32_t ld4391_normal161;
    uint32_t ld4379162;
    uint32_t ld4416163;
    uint32_t EAX_82_0164;
    uint32_t call4438165;
    uint32_t call4451166;
    uint32_t call4464167;
    uint32_t ld4502169;
    uint32_t add4534170;
    uint32_t EAX_95_0171;
    uint32_t call4554172;
    uint32_t call4567173;
    uint32_t call4580174;
    uint32_t ld4630176;
    uint32_t add4663177;
    uint32_t EAX_109_0178;
    uint32_t call4683179;
    uint32_t call4696180;
    uint32_t call4709181;
    uint32_t ld4754183;
    uint32_t sub4787184;
    uint32_t EAX_123_0185;
    uint32_t call4807186;
    uint32_t call4820187;
    uint32_t call4833188;
    uint32_t ld4886190;
    uint32_t sub4919191;
    uint32_t EAX_137_0192;
    uint32_t call4939193;
    uint32_t call4952194;
    uint32_t call4965195;
    uint32_t ld4999197;
    uint32_t ld5060199;
    uint32_t ld5094200;
    uint32_t call5108201;
    uint32_t call5121202;
    uint32_t add5137203;
    uint32_t EAX_160_0204;
    uint32_t EAX_161_0205;
    uint32_t call5157206;
    uint32_t call5170207;
    uint32_t call5183208;
    uint32_t ld5229210;
    uint32_t ld5290212;
    uint32_t ld5324213;
    uint32_t call5338214;
    uint32_t call5351215;
    uint32_t add5367216;
    uint32_t EAX_185_0217;
    uint32_t EAX_186_0218;
    uint32_t call5387219;
    uint32_t call5400220;
    uint32_t call5413221;
    uint32_t ld5456223;
    uint32_t EAX_194_0224;
    uint32_t call5471225;
    uint32_t ld5514226;
    uint32_t ld5539227;
    uint32_t call5556228;
    uint32_t call5569229;
    uint32_t ld5603_normal230;
    uint32_t EBP_51_0231;
    uint32_t add5625232;
    uint32_t ld5631233;
    uint32_t sub5638234;
    uint32_t call5645235;
    uint32_t call5671236;
    uint32_t call5684237;
    uint32_t ld5804_normal239;
    uint32_t ld5743240;
    uint32_t call5756241;
    uint32_t ld5773242;
    uint32_t ld5804_local_unwind243;
    uint32_t ld5798244;
    uint32_t call5828245;
    uint32_t call5841246;
    uint32_t ld5876_normal247;
    uint32_t EBP_57_0248;
    uint32_t add5884249;
    uint32_t ld5899250;
    uint32_t sub5906251;
    uint32_t call5913252;
    uint32_t call5939253;
    uint32_t call5952254;
    uint32_t add5973255;
    uint32_t ld6011257;
    uint32_t call6024258;
    uint32_t call6050259;
    uint32_t call6063260;
    uint32_t add6084261;
    uint32_t ld6119263;
    uint32_t call6132264;
    uint32_t call6164265;
    uint32_t call6177266;
    uint32_t add6192267;
    uint32_t call6213268;
    uint32_t add6237269;
    uint32_t call6256270;
    uint32_t call6269271;
    uint32_t call6282272;
    uint32_t add6297273;
    uint32_t call6318274;
    uint32_t add6342275;
    uint32_t call6361276;
    uint32_t call6374277;
    uint32_t call6387278;
    uint32_t add6404279;
    uint32_t ld6441281;
    uint32_t add6498_normal282;
    uint32_t ld6462283;
    uint32_t call6475284;
    uint32_t call6514285;
    uint32_t call6527286;
    uint32_t add6542287;
    uint32_t call6563288;
    uint32_t add6587289;
    uint32_t add6599290;
    uint32_t EAX_314_0291;
    uint32_t call6619292;
    uint32_t call6632293;
    uint32_t call6645294;
    uint32_t call6680295;
    uint32_t ld6699296;
    uint32_t ld6727297;
    void* memptr6731298;
    uint32_t ld6732299;
    void* memptr6736300;
    uint32_t ld6737301;
    uint32_t ld6782_normal303;
    uint32_t ld13101_normal304;
    uint32_t add6809305;
    uint32_t add6821306;
    uint32_t EAX_333_0307;
    uint32_t call6841308;
    uint32_t call6854309;
    uint32_t call6867310;
    uint32_t call6902311;
    uint32_t add6952312;
    uint32_t add6964313;
    uint32_t EAX_352_0314;
    uint32_t call6984315;
    uint32_t call6997316;
    uint32_t call7010317;
    uint32_t call7045318;
    uint32_t add7095319;
    uint32_t add7107320;
    uint32_t EAX_368_0321;
    uint32_t call7127322;
    uint32_t call7140323;
    uint32_t call7153324;
    uint32_t ld7173325;
    uint32_t ld7239327;
    uint32_t ld7252328;
    uint32_t add7259329;
    uint32_t EAX_386_0330;
    uint32_t call7279331;
    uint32_t call7292332;
    uint32_t call7305333;
    uint32_t ld7357335;
    uint32_t add7390336;
    uint32_t EAX_400_0337;
    uint32_t call7410338;
    uint32_t call7423339;
    uint32_t call7436340;
    uint32_t call7449341;
    uint32_t call7462342;
    uint8_t BL_1_0_low343;
    uint32_t EDX_192_0344;
    uint32_t ECX_205_0345;
    uint32_t EAX_408_0346;
    uint32_t ld7490347;
    uint32_t add7491348;
    uint32_t ld7502349;
    uint32_t ld7509350;
    uint32_t ECX_222_0351;
    uint32_t EAX_433_0352;
    uint32_t add7512353;
    uint32_t ECX_223_0354;
    uint32_t EAX_435_0355;
    uint32_t add7517356;
    uint32_t call7535357;
    uint32_t call7548358;
    uint32_t call7561359;
    uint8_t DL_198_0_low360;
    uint32_t ESI_17_0361;
    uint32_t ECX_211_0362;
    uint32_t EAX_416_0363;
    uint32_t ld7605364;
    uint32_t add7633365;
    uint32_t EAX_424_0366;
    uint32_t add7640367;
    uint32_t call7677368;
    uint32_t call7690369;
    uint32_t call7703370;
    uint8_t CL_215_0_low371;
    uint32_t EDX_211_0372;
    uint32_t ECX_225_0373;
    uint32_t EAX_438_0374;
    uint32_t ld7733375;
    uint32_t add7734376;
    uint32_t ld7745377;
    uint32_t add7746378;
    uint32_t ld7757379;
    uint32_t ECX_248_0380;
    uint32_t EAX_462_0381;
    uint32_t add7761382;
    uint32_t ld7771383;
    uint32_t ld7778384;
    uint32_t ECX_250_0385;
    uint32_t EAX_467_0386;
    uint32_t add7781387;
    uint32_t ECX_251_0388;
    uint32_t EAX_469_0389;
    uint32_t add7786390;
    uint32_t call7802391;
    uint32_t call7815392;
    uint32_t call7828393;
    uint8_t DL_217_0_low394;
    uint32_t ECX_231_0395;
    uint32_t EAX_446_0396;
    uint32_t ld7953_local_unwind397;
    uint32_t ld7870398;
    uint32_t ld7953_normal399;
    uint32_t ld7900400;
    uint32_t add7926401;
    uint32_t ECX_241_0402;
    uint32_t add7939403;
    uint32_t call7988404;
    uint32_t call8001405;
    uint32_t call8014406;
    uint8_t BL_10_0_low407;
    uint32_t EDX_232_0408;
    uint32_t ECX_257_0409;
    uint32_t EAX_472_0410;
    uint32_t ld8068_normal411;
    uint32_t ld8074_normal412;
    uint32_t EAX_482_0413;
    uint32_t t58_203_0414;
    uint32_t add8078415;
    uint32_t call8096416;
    uint32_t call8109417;
    uint32_t call8122418;
    uint8_t DL_240_0_low419;
    uint32_t ECX_266_0420;
    uint32_t EAX_483_0421;
    uint32_t ld8171_normal422;
    uint32_t EBP_100_0423;
    uint32_t ld8201424;
    uint32_t add8222425;
    uint32_t call8243426;
    uint32_t call8256427;
    uint32_t call8269428;
    uint8_t DL_249_0_low429;
    uint32_t ECX_281_0430;
    uint32_t EAX_495_0431;
    uint32_t ld8345_normal432;
    uint32_t ld8319433;
    uint32_t ld8358_normal434;
    uint32_t ECX_296_0435;
    uint32_t EBP_104_0436;
    uint32_t add8367437;
    uint32_t call8388438;
    uint32_t call8401439;
    uint32_t call8414440;
    uint8_t BL_15_0_low441;
    uint32_t EDX_258_0442;
    uint32_t ESI_30_0443;
    uint32_t ECX_297_0444;
    uint32_t EAX_506_0445;
    uint32_t ld8447446;
    uint32_t EAX_509_0447;
    uint32_t call8460448;
    uint32_t add8470449;
    uint32_t ld8483450;
    uint32_t ld8490451;
    uint32_t ECX_315_0452;
    uint32_t EAX_532_0453;
    uint32_t add8492454;
    uint32_t add8493455;
    uint32_t call8501456;
    uint32_t call8514457;
    uint8_t BL_17_0_low458;
    uint32_t EDX_264_0459;
    uint32_t ESI_32_0460;
    uint32_t ECX_303_0461;
    uint32_t EAX_515_0462;
    uint32_t ld8563463;
    uint32_t EAX_523_0464;
    uint32_t call8577465;
    uint32_t add8621466;
    uint32_t add8622467;
    uint32_t call8649468;
    uint32_t call8662469;
    uint8_t CL_290_0_low470;
    uint32_t EDX_276_0471;
    uint32_t ECX_318_0472;
    uint32_t EAX_536_0473;
    uint32_t ld8695474;
    uint32_t EAX_539_0475;
    uint32_t call8708476;
    uint32_t add8719477;
    uint32_t ld8730478;
    uint32_t add8731479;
    uint32_t ld8742480;
    uint32_t ECX_341_0481;
    uint32_t EAX_562_0482;
    uint32_t add8746483;
    uint32_t ld8756484;
    uint32_t ld8763485;
    uint32_t ECX_343_0486;
    uint32_t EAX_567_0487;
    uint32_t add8766488;
    uint32_t call8772489;
    uint32_t call8785490;
    uint8_t DL_282_0_low491;
    uint32_t ESI_38_0492;
    uint32_t ECX_324_0493;
    uint32_t EAX_545_0494;
    uint32_t ld8930_local_unwind495;
    uint32_t ld8832496;
    uint32_t ECX_334_0497;
    uint32_t call8846498;
    uint32_t ld8930_normal499;
    uint32_t ld8884500;
    uint32_t add8909501;
    uint32_t add8916502;
    uint32_t call8955503;
    uint32_t call8968504;
    uint32_t ld9003_normal505;
    uint32_t add9004_normal506;
    uint32_t EAX_572_0507;
    uint32_t EBP_116_0508;
    uint32_t add9011509;
    uint32_t sub9018510;
    uint32_t call9025511;
    uint32_t call9038512;
    uint32_t call9051513;
    uint32_t ld9088_normal514;
    uint32_t EBP_117_0515;
    uint32_t ld9117516;
    uint32_t call9132517;
    uint32_t call9158518;
    uint32_t call9171519;
    uint32_t ld9226_normal520;
    uint32_t ld9204521;
    uint32_t ld9239_normal522;
    uint32_t add9240_normal523;
    uint32_t EAX_595_0524;
    uint32_t EBP_121_0525;
    uint32_t add9247526;
    uint32_t sub9254527;
    uint32_t call9261528;
    uint32_t call9274529;
    uint32_t call9287530;
    uint32_t ld9312531;
    uint32_t ld9329532;
    uint32_t ld9335533;
    uint32_t add9336534;
    uint32_t EAX_606_0535;
    uint32_t call9347536;
    uint32_t EAX_608_0537;
    uint32_t call9368538;
    uint32_t call9382539;
    uint32_t ld9402540;
    uint32_t ld9432541;
    uint32_t EAX_616_0542;
    uint32_t call9451543;
    uint32_t EAX_619_0544;
    uint32_t call9472545;
    uint32_t call9485546;
    uint32_t ld9506547;
    uint32_t ld9523548;
    uint32_t ld9531549;
    uint32_t add9532550;
    uint32_t add9539551;
    uint32_t ld9550552;
    uint32_t EAX_635_0553;
    uint32_t add9553554;
    uint32_t EAX_637_0555;
    uint32_t call9563556;
    uint32_t EAX_639_0557;
    uint32_t call9584558;
    uint32_t call9598559;
    uint32_t ld9618560;
    uint32_t ld9654_local_unwind561;
    uint32_t ld9648562;
    uint32_t EAX_647_0563;
    uint32_t call9667564;
    uint32_t EAX_650_0565;
    uint32_t call9701566;
    uint32_t call9714567;
    uint32_t ld9735568;
    uint32_t ld9768_normal569;
    uint32_t add9769_normal570;
    uint32_t EAX_663_0571;
    uint32_t EAX_664_0572;
    uint32_t call9780573;
    uint32_t EAX_666_0574;
    uint32_t call9801575;
    uint32_t call9815576;
    uint32_t ld9835577;
    uint32_t ld9868_normal578;
    uint32_t EBP_139_0579;
    uint32_t ld9895580;
    uint32_t EAX_681_0581;
    uint32_t call9914582;
    uint32_t EAX_683_0583;
    uint32_t call9935584;
    uint32_t call9949585;
    uint32_t ld9969586;
    uint32_t ld10023_normal587;
    uint32_t ld10001588;
    uint32_t ld10036_normal589;
    uint32_t add10037_normal590;
    uint32_t EAX_697_0591;
    uint32_t EAX_698_0592;
    uint32_t call10048593;
    uint32_t EAX_700_0594;
    uint32_t call10069595;
    uint32_t call10083596;
    uint32_t call1010413889597;
    uint32_t ld10169_normal598;
    uint32_t ld10141599;
    uint32_t call10154600;
    uint32_t call10188601;
    uint32_t call10201602;
    uint32_t EDI_1_0603;
    uint32_t EBX_25_0604;
    uint32_t ESI_45_0605;
    uint32_t ECX_450_0606;
    uint32_t EAX_716_0607;
    uint32_t call1024013890608;
    uint32_t ld10329_normal609;
    uint32_t ld10278610;
    uint32_t call10291611;
    uint32_t add10301612;
    uint32_t ld10314613;
    uint32_t add10315614;
    uint32_t call10348615;
    uint32_t call10361616;
    uint32_t ld10386617;
    uint32_t ld10445_normal618;
    uint32_t ld10417619;
    uint32_t call10430620;
    uint32_t call10464621;
    uint32_t call10477622;
    uint32_t call1050313891623;
    uint32_t ld10566_normal624;
    uint32_t ld10572_normal625;
    uint32_t ld10540626;
    uint32_t call1054713892627;
    uint32_t ESI_50_0628;
    uint32_t ld10635_normal629;
    uint32_t ld10607630;
    uint32_t call10620631;
    uint32_t call10654632;
    uint32_t call10667633;
    uint32_t call1069313893634;
    uint32_t ld10790_normal635;
    uint32_t ld10798_normal636;
    uint32_t ld10731637;
    uint32_t ld10812_normal638;
    uint32_t ld10761639;
    uint32_t call10774640;
    uint32_t call10831641;
    uint32_t call10844642;
    uint32_t ld10879643;
    uint32_t ld10884644;
    uint32_t ld10889645;
    uint32_t ld10914647;
    uint32_t ld10933648;
    uint32_t ld10988_normal649;
    uint32_t ld10958650;
    uint32_t EAX_784_0651;
    uint32_t call10973652;
    uint32_t call11007653;
    uint32_t call11020654;
    uint32_t ld11102_normal655;
    uint32_t ld11133_normal_normal656;
    uint32_t ld11061657;
    uint32_t call11074658;
    uint32_t call11158659;
    uint32_t call11171660;
    uint32_t call11184661;
    uint32_t call11197662;
    uint32_t ld11232663;
    uint32_t ld11237664;
    uint32_t ld11242665;
    uint32_t ld11267667;
    uint32_t ld11282668;
    uint32_t ld11305669;
    uint32_t ld11310670;
    uint32_t ld11315671;
    uint32_t ld11340673;
    uint32_t add11354674;
    uint32_t EAX_816_0675;
    uint32_t EAX_817_0676;
    uint32_t call11374677;
    uint32_t call11387678;
    uint32_t call11400679;
    uint32_t ld11420680;
    uint32_t ld11444681;
    uint32_t ld11449682;
    uint32_t ld11454683;
    uint32_t ld11478685;
    uint32_t add11485686;
    uint32_t EAX_829_0687;
    uint32_t call11505688;
    uint32_t call11518689;
    uint32_t call11531690;
    uint32_t call11544691;
    uint32_t call11557692;
    uint32_t ld11579693;
    uint32_t call11584694;
    uint32_t and11603695;
    uint32_t call11622696;
    void* memptr11641697;
    double call1165113898698;
    double x87_narrow699;
    uint64_t v700;
    void* memptr11673701;
    double call1168313899702;
    double x87_narrow11696703;
    uint64_t v704;
    uint32_t ld11707705;
    uint32_t add11709706;
    uint32_t ld11715707;
    uint32_t EDI_10_0708;
    uint32_t ESI_62_0709;
    uint32_t add11724710;
    uint32_t ld11730711;
    uint32_t EDI_12_0712;
    uint32_t ESI_65_0713;
    uint32_t call11745714;
    uint32_t call11758715;
    uint32_t ld11775716;
    uint32_t call11793717;
    uint32_t call11806718;
    uint32_t ld11848_normal719;
    uint32_t ld11870_normal720;
    uint32_t ld11875_normal721;
    uint32_t ld11880_normal722;
    uint32_t ld11841724;
    uint32_t add11907726;
    uint32_t ESI_67_080;
    uint32_t EAX_863_0727;
    uint32_t call11927728;
    uint32_t call11940729;
    uint32_t call11953730;
    uint32_t ld11987731;
    uint32_t ld11992732;
    uint32_t ld11997733;
    uint32_t ld12039_normal735;
    uint32_t ld12061_normal736;
    uint32_t ld12066_normal737;
    uint32_t ld12071_normal738;
    uint32_t ld12032740;
    uint32_t add12098742;
    uint32_t ESI_69_082;
    uint32_t EAX_875_0743;
    uint32_t call12118744;
    uint32_t call12131745;
    uint32_t call12144746;
    uint32_t ld12183_normal747;
    uint32_t ld12195_normal748;
    uint32_t ld12199_normal749;
    uint32_t ld12205_normal750;
    uint32_t ld12210_normal751;
    uint32_t ld12221_normal752;
    uint32_t ld12177753;
    uint32_t add12235754;
    uint32_t ld12246755;
    uint32_t ESI_72_084;
    uint32_t EAX_892_0756;
    uint32_t call12261757;
    uint32_t call12274758;
    uint32_t call12287759;
    uint32_t ld12311760;
    uint32_t ld12315761;
    uint64_t zext1231686;
    uint32_t ld12319762;
    uint64_t zext1232288;
    uint32_t ld12330763;
    uint32_t ld12363_normal764;
    uint32_t ld12375_normal765;
    uint32_t ld12379_normal766;
    uint64_t zext12381_normal90;
    uint32_t ld12384_normal767;
    uint64_t zext12387_normal92;
    uint32_t ld12395_normal768;
    uint32_t ld12351769;
    uint32_t add12409770;
    uint32_t ld12420771;
    uint32_t ESI_75_094;
    uint32_t EAX_912_0772;
    uint32_t call12435773;
    uint32_t call12448774;
    uint32_t call12461775;
    uint32_t ld12477776;
    uint32_t ld12481777;
    uint64_t zext1248296;
    uint32_t ld12485778;
    uint64_t zext1248998;
    uint32_t ld12533_normal779;
    uint32_t ld12545_normal780;
    uint32_t ld12549_normal781;
    uint64_t zext12551_normal100;
    uint32_t ld12554_normal782;
    uint64_t zext12558_normal102;
    uint32_t ld12567_normal_normal783;
    uint32_t ld12573_normal_normal784;
    uint32_t ld12507785;
    uint32_t add12594786;
    uint32_t EAX_933_0787;
    uint32_t call12614788;
    uint32_t call12627789;
    uint32_t call12640790;
    uint32_t ld12667791;
    uint32_t ld12672792;
    uint32_t ld12677793;
    uint32_t ld12731_normal795;
    uint32_t ld12753_normal796;
    uint32_t ld12758_normal797;
    uint32_t ld12763_normal798;
    uint32_t ld12788_normal_normal800;
    uint32_t ld12711801;
    uint32_t add12809802;
    uint32_t EAX_952_0803;
    uint32_t call12829804;
    uint32_t call12842805;
    uint32_t call12853806;
    uint32_t call12863807;
    uint32_t call12875808;
    uint32_t ld12916809;
    uint32_t add12927810;
    uint32_t ld12942811;
    uint32_t ld12965_normal812;
    uint32_t ld13007813;
    uint32_t ld13029814;
    void* memptr13033815;
    uint32_t ld13034816;
    void* memptr13038817;
    uint32_t ld13039818;
    uint32_t ld13075_normal820;
    uint32_t ld13126821;
    uint32_t EBP_201_0823;
    uint32_t ESP_933_0824;
    uint32_t ld13168825;
    uint32_t add13176826;
    uint32_t sub13178827;
    uint32_t add13182828;
    uint32_t call1319513908829;
    uint32_t ld3691830;
    uint32_t ld12965831;
    uint32_t add6498832;
    uint32_t ld8068833;
    uint32_t ld8074834;
    uint32_t ld8358835;
    uint32_t ld9003836;
    uint32_t add9004837;
    uint32_t ld9239838;
    uint32_t add9240839;
    uint32_t ld9768840;
    uint32_t add9769841;
    uint32_t ld10036842;
    uint32_t add10037843;
    uint32_t ld10169844;
    uint32_t ld10329845;
    uint32_t ld10445846;
    uint32_t ld10635847;
    uint32_t ld10812848;
    uint32_t ld10988849;
    uint32_t ld11133_nested850;
    uint32_t ld11102851;
    uint32_t ld11133_normal852;
    uint32_t ld11133853;
    uint32_t ld4243854;
    uint32_t ld4385855;
    uint32_t ld5603856;
    uint32_t ld5876857;
    uint32_t ld8171858;
    uint32_t ld9088859;
    uint32_t ld9868860;
    uint32_t ld10566861;
    uint32_t ld11875862;
    uint32_t ld11880863;
    uint32_t ld12066865;
    uint32_t ld12071866;
    uint32_t ld12199868;
    uint32_t ld12210869;
    uint32_t ld12357870;
    uint32_t ld12379871;
    uint32_t ld12384872;
    uint32_t ld12573_nested873;
    uint32_t ld12514874;
    uint32_t ld12549875;
    uint32_t ld12554876;
    uint32_t ld12573_normal877;
    uint32_t ld12573878;
    uint32_t ld12788_nested879;
    uint32_t ld12758880;
    uint32_t ld12763881;
    uint32_t ld12788_normal883;
    uint32_t ld12788884;
    uint32_t ld13101885;
    uint32_t ld13221886;
    _Alignas(16) struct {
        uint32_t var_m110;
        uint32_t var_m10C;
        uint32_t var_m108;
        uint32_t var_m104;
        uint32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        uint8_t gap1C[124];
        uint32_t var_m78;
        uint8_t gap9C[32];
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
    volatile unsigned char seh_inner_normal887;
    volatile unsigned char seh_inner_normal888;
    volatile unsigned char seh_inner_normal889;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    frame0.var_m78 = -2;
    goto L_bb_1;
L_bb_1:
    frame0.var_m10 = 1;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7128U);
    call104 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7128U));
    frame0.var_m14 = 0;
    frame0.var_m18 = (uint32_t)(uintptr_t)(&frame0.var_m8);
    memptr3623105 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 28));
    *(uint32_t *)memptr3623105 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call3624106 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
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
        frame0.var_m24 = 1;
        frame0.var_m8 = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_3;
L_bb_3:
        frame0.var_m24 = 0;
        neverd_seh_normal = 1;
        goto L_bb_6_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup933:
            goto seh_cleanup934;
seh_cleanup934:
            ld3691830 = frame0.var_m8;
            if (((unsigned)frame0.var_m24 != 0)) {
                goto seh_cleanup935;
            } else {
                goto seh_cleanup937;
            }
seh_cleanup935:
            goto seh_cleanup936;
seh_cleanup936:
            goto seh_cleanup_done938;
seh_cleanup937:
            frame0.var_m8 = (ld3691830 + 1);
            goto seh_cleanup936;
seh_cleanup_done938:;
        }
    }
L_bb_6_normal:
    ld3691_normal107 = frame0.var_m8;
    if (((unsigned)frame0.var_m24 != 0)) {
        goto L_bb_3_finally_after;
    } else {
        goto L_bb_7_normal;
    }
L_bb_7_normal:
    frame0.var_m8 = (ld3691_normal107 + 1);
    goto L_bb_3_finally_after;
L_bb_3_finally_after:
    ld3666108 = frame0.var_m8;
    goto L_bb_4;
L_bb_4:
    if (((unsigned)ld3666108 == 2)) {
        goto L_bb_9;
    } else {
        goto L_bb_5;
    }
L_bb_5:
    *(uint32_t *)((char*)&frame0 + 32) = ld3666108;
    memptr3676109 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 28));
    *(uint32_t *)memptr3676109 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call3677110 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_10;
L_bb_9:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call3709111 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_10;
L_bb_10:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7174U);
    call3722112 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7174U));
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
    } __except ((int32_t)sub_401530_seh_filter_4199963((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_13;
    }
L_bb_13:
    add3755113 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_21_0114 = add3755113;
    goto L_bb_15;
L_seh_try_end_1_1:
    __try {
        EAX_21_0114 = 1;
        goto L_bb_15;
    } __except ((int32_t)sub_401530_seh_filter_4199963((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_13;
    }
L_bb_15:
    if (((unsigned)EAX_21_0114 == 1)) {
        goto L_bb_17;
    } else {
        goto L_bb_16;
    }
L_bb_16:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_21_0114;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call3775115 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_18;
L_bb_17:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call3788116 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_18;
L_bb_18:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7184U);
    call3801117 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7184U));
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
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        *(uint32_t*)((char*)&frame0 + 28) = 0;
        frame0.var_mF8 = 0;
        frame0.var_mFC = -1073741675;
        ld3835118 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld3840119 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld3845120 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld3835118, ld3840119, (const uintptr_t *)(uintptr_t)(ld3845120));
        goto L_bb_19_seh_cont;
L_bb_19_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_20;
    } __except ((int32_t)sub_401530_seh_filter_4200083((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_22;
    }
L_bb_20:
    ld3868122 = frame0.var_m8;
    EAX_31_0124 = ld3868122;
    goto L_bb_23;
L_bb_22:
    sub3882123 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_31_0124 = sub3882123;
    goto L_bb_23;
L_bb_23:
    if (((unsigned)EAX_31_0124 == (unsigned)-1)) {
        goto L_bb_25;
    } else {
        goto L_bb_24;
    }
L_bb_24:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_31_0124;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call3902125 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_26;
L_bb_25:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call3915126 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_26;
L_bb_26:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7194U);
    call3928127 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7194U));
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
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        *(uint32_t*)((char*)&frame0 + 28) = 0;
        frame0.var_mF8 = 0;
        frame0.var_mFC = -1073741675;
        ld3962128 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld3967129 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld3972130 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld3962128, ld3967129, (const uintptr_t *)(uintptr_t)(ld3972130));
        goto L_bb_27_seh_cont;
L_bb_27_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_28;
    } __except ((int32_t)sub_401530_seh_filter_4200203((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_30;
    }
L_bb_28:
    ld3997132 = frame0.var_m8;
    EAX_41_0134 = ld3997132;
    goto L_bb_31;
L_bb_30:
    add4011133 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_41_0134 = add4011133;
    goto L_bb_31;
L_bb_31:
    if (((unsigned)EAX_41_0134 == 2)) {
        goto L_bb_33;
    } else {
        goto L_bb_32;
    }
L_bb_32:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_41_0134;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4031135 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_34;
L_bb_33:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4044136 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_34;
L_bb_34:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71A4U);
    call4057137 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71A4U));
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
        ld4081138 = *((uint32_t volatile*)(&frame0.var_m14));
        ld4085139 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4081138))));
        add4086140 = ld4085139 + 1;
        frame0.var_m8 = add4086140;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_4_1;
    } __except ((int32_t)sub_401530_seh_filter_4200305((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_37;
    }
L_bb_37:
    add4105141 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_52_0142 = add4105141;
    goto L_bb_39;
L_seh_try_end_4_1:
    __try {
        EAX_52_0142 = add4086140;
        goto L_bb_39;
    } __except ((int32_t)sub_401530_seh_filter_4200305((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_37;
    }
L_bb_39:
    if (((unsigned)EAX_52_0142 == 2)) {
        goto L_bb_41;
    } else {
        goto L_bb_40;
    }
L_bb_40:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_52_0142;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4125143 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_42;
L_bb_41:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4138144 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_42;
L_bb_42:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71B4U);
    call4151145 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71B4U));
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
            frame0.var_m28 = 1;
            frame0.var_m8 = 1;
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            *(uint32_t*)((char*)&frame0 + 28) = 0;
            frame0.var_mF8 = 0;
            frame0.var_mFC = -1073741675;
            ld4189146 = *((uint32_t volatile*)(&frame0.var_mF8));
            ld4194147 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
            ld4199148 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            RaiseException(-1073741675, ld4189146, ld4194147, (const uintptr_t *)(uintptr_t)(ld4199148));
            goto L_bb_44_seh_cont;
L_bb_44_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_45;
L_bb_45:
            frame0.var_m28 = 0;
            neverd_seh_normal = 1;
            goto L_bb_47_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup940:
                goto seh_cleanup941;
seh_cleanup941:
                ld4243854 = frame0.var_m8;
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
                frame0.var_m8 = (ld4243854 + 1);
                goto seh_cleanup943;
seh_cleanup_done945:;
            }
        }
L_bb_47_normal:
        ld4243_normal150 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4249_normal151 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld4249_normal151 == 0)) {
            goto L_bb_45_finally_after;
        } else {
            goto L_bb_48_normal;
        }
L_bb_48_normal:
        frame0.var_m8 = (ld4243_normal150 + 1);
        goto L_bb_45_finally_after;
L_bb_45_finally_after:
        ld4237152 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_46;
L_bb_46:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_5_1;
    } __except ((int32_t)sub_401530_seh_filter_4200464((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_51;
    }
L_bb_51:
    ld4274153 = frame0.var_m8;
    if (((unsigned)ld4274153 != 2)) {
        goto L_bb_51_phi_bb_53;
    } else {
        goto L_bb_52;
    }
L_bb_52:
    frame0.var_m8 = 3;
    EAX_66_0154 = 3;
    goto L_bb_54;
L_bb_51_phi_bb_53:
    EAX_66_0154 = ld4274153;
    goto L_bb_54;
L_seh_try_end_5_1:
    __try {
        EAX_66_0154 = ld4237152;
        goto L_bb_54;
    } __except ((int32_t)sub_401530_seh_filter_4200464((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_51;
    }
L_bb_54:
    if (((unsigned)EAX_66_0154 == 3)) {
        goto L_bb_56;
    } else {
        goto L_bb_55;
    }
L_bb_55:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_66_0154;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4296155 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_57;
L_bb_56:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4309156 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_57;
L_bb_57:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71C4U);
    call4322157 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71C4U));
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
            frame0.var_m2C = 1;
            frame0.var_m8 = 1;
            ld4350158 = *((uint32_t volatile*)(&frame0.var_m14));
            ld4354159 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4350158))));
            frame0.var_m8 = (ld4354159 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_60;
L_bb_60:
            frame0.var_m2C = 0;
            neverd_seh_normal = 1;
            goto L_bb_62_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup947:
                goto seh_cleanup948;
seh_cleanup948:
                ld4385855 = frame0.var_m8;
                if (((unsigned)frame0.var_m2C == 0)) {
                    goto seh_cleanup949;
                } else {
                    goto seh_cleanup951;
                }
seh_cleanup949:
                goto seh_cleanup950;
seh_cleanup950:
                goto seh_cleanup_done952;
seh_cleanup951:
                frame0.var_m8 = (ld4385855 + 1);
                goto seh_cleanup950;
seh_cleanup_done952:;
            }
        }
L_bb_62_normal:
        ld4385_normal160 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4391_normal161 = *((uint32_t volatile*)(&frame0.var_m2C));
        if (((unsigned)ld4391_normal161 == 0)) {
            goto L_bb_60_finally_after;
        } else {
            goto L_bb_63_normal;
        }
L_bb_63_normal:
        frame0.var_m8 = (ld4385_normal160 + 1);
        goto L_bb_60_finally_after;
L_bb_60_finally_after:
        ld4379162 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_61;
L_bb_61:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_7_1;
    } __except ((int32_t)sub_401530_seh_filter_4200624((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_66;
    }
L_bb_66:
    ld4416163 = frame0.var_m8;
    if (((unsigned)ld4416163 != 2)) {
        goto L_bb_66_phi_bb_68;
    } else {
        goto L_bb_67;
    }
L_bb_67:
    frame0.var_m8 = 3;
    EAX_82_0164 = 3;
    goto L_bb_69;
L_bb_66_phi_bb_68:
    EAX_82_0164 = ld4416163;
    goto L_bb_69;
L_seh_try_end_7_1:
    __try {
        EAX_82_0164 = ld4379162;
        goto L_bb_69;
    } __except ((int32_t)sub_401530_seh_filter_4200624((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_66;
    }
L_bb_69:
    if (((unsigned)EAX_82_0164 == 3)) {
        goto L_bb_71;
    } else {
        goto L_bb_70;
    }
L_bb_70:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_82_0164;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4438165 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_72;
L_bb_71:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4451166 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_72;
L_bb_72:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71D4U);
    call4464167 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71D4U));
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
        *(uint32_t*)((char*)&frame0 + 32) = -1073741819;
        sub_401440(-1073741819);
        goto L_bb_73_seh_cont;
L_bb_73_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_74;
    } __except ((int32_t)sub_401530_seh_filter_4200749((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_76;
    }
L_bb_74:
    ld4502169 = frame0.var_m8;
    EAX_95_0171 = ld4502169;
    goto L_bb_77;
L_bb_76:
    add4534170 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_95_0171 = add4534170;
    goto L_bb_77;
L_bb_77:
    if (((unsigned)EAX_95_0171 == 2)) {
        goto L_bb_79;
    } else {
        goto L_bb_78;
    }
L_bb_78:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_95_0171;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4554172 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_80;
L_bb_79:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4567173 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_80;
L_bb_80:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71E4U);
    call4580174 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71E4U));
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
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        *(uint32_t*)((char*)&frame0 + 28) = 0;
        frame0.var_mF8 = (uint32_t)(uintptr_t)(&frame0.var_m8);
        sub_401460((uint32_t)(uintptr_t)(&frame0.var_m8), 0, 0);
        goto L_bb_81_seh_cont;
L_bb_81_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_82;
    } __except ((int32_t)sub_401530_seh_filter_4200886((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_84;
    }
L_bb_82:
    ld4630176 = frame0.var_m8;
    EAX_109_0178 = ld4630176;
    goto L_bb_85;
L_bb_84:
    add4663177 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_109_0178 = add4663177;
    goto L_bb_85;
L_bb_85:
    if (((unsigned)EAX_109_0178 == 2)) {
        goto L_bb_87;
    } else {
        goto L_bb_86;
    }
L_bb_86:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_109_0178;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4683179 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_88;
L_bb_87:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4696180 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_88;
L_bb_88:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71F4U);
    call4709181 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71F4U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_89;
L_bb_89:
    __try {
        *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(&frame0.var_m8);
        *(uint32_t*)((char*)&frame0 + 28) = -1073741819;
        sub_4010C0(-1073741819, (uint32_t)(uintptr_t)(&frame0.var_m8));
        goto L_bb_89_seh_cont;
L_bb_89_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_90;
    } __except ((int32_t)sub_401530_seh_filter_4201017((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_92;
    }
L_bb_90:
    ld4754183 = frame0.var_m8;
    EAX_123_0185 = ld4754183;
    goto L_bb_93;
L_bb_92:
    sub4787184 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_123_0185 = sub4787184;
    goto L_bb_93;
L_bb_93:
    if (((unsigned)EAX_123_0185 == 0x62)) {
        goto L_bb_95;
    } else {
        goto L_bb_94;
    }
L_bb_94:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_123_0185;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4807186 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_96;
L_bb_95:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4820187 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_96;
L_bb_96:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7204U);
    call4833188 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7204U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_97;
L_bb_97:
    __try {
        *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(&frame0.var_m8);
        *(uint32_t*)((char*)&frame0 + 28) = 0;
        frame0.var_mF8 = (uint32_t)(uintptr_t)(&frame0.var_m8);
        sub_401140((uint32_t)(uintptr_t)(&frame0.var_m8), 0, (uint32_t)(uintptr_t)(&frame0.var_m8));
        goto L_bb_97_seh_cont;
L_bb_97_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_98;
    } __except ((int32_t)sub_401530_seh_filter_4201146((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_100;
    }
L_bb_98:
    ld4886190 = frame0.var_m8;
    EAX_137_0192 = ld4886190;
    goto L_bb_101;
L_bb_100:
    sub4919191 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_137_0192 = sub4919191;
    goto L_bb_101;
L_bb_101:
    if (((unsigned)EAX_137_0192 == 0x62)) {
        goto L_bb_103;
    } else {
        goto L_bb_102;
    }
L_bb_102:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_137_0192;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4939193 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_104;
L_bb_103:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4952194 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_104;
L_bb_104:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U);
    call4965195 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_105;
L_bb_105:
    __try {
        *(uint32_t*)((char*)&frame0 + 32) = -1073741819;
        sub_401440(-1073741819);
        goto L_bb_105_seh_cont;
L_bb_105_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_106;
    } __except ((int32_t)sub_401530_seh_filter_4201276((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_108;
    }
L_bb_106:
    ld4999197 = frame0.var_m8;
    EAX_161_0205 = ld4999197;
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
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        sub_401440(0);
        goto L_bb_109_seh_cont;
L_bb_109_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_110;
    } __except ((int32_t)sub_401530_seh_filter_4201335((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_112;
    }
L_bb_110:
    ld5060199 = frame0.var_m8;
    EAX_160_0204 = ld5060199;
    goto L_bb_116;
L_bb_112:
    ld5094200 = frame0.var_m8;
    if (((unsigned)ld5094200 == 1)) {
        goto L_bb_114;
    } else {
        goto L_bb_113;
    }
L_bb_113:
    *(uint32_t *)((char*)&frame0 + 32) = ld5094200;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5108201 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_115;
L_bb_114:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U);
    call5121202 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U));
    goto L_bb_115;
L_bb_115:
    add5137203 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_160_0204 = add5137203;
    goto L_bb_116;
L_bb_116:
    EAX_161_0205 = EAX_160_0204;
    goto L_bb_117;
L_bb_117:
    if (((unsigned)EAX_161_0205 == 2)) {
        goto L_bb_119;
    } else {
        goto L_bb_118;
    }
L_bb_118:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_161_0205;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5157206 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_120;
L_bb_119:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5170207 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_120;
L_bb_120:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7234U);
    call5183208 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7234U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_121;
L_bb_121:
    __try {
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        *(uint32_t*)((char*)&frame0 + 28) = 0;
        frame0.var_mF8 = (uint32_t)(uintptr_t)(&frame0.var_m8);
        sub_401460((uint32_t)(uintptr_t)(&frame0.var_m8), 0, 0);
        goto L_bb_121_seh_cont;
L_bb_121_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_122;
    } __except ((int32_t)sub_401530_seh_filter_4201508((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_124;
    }
L_bb_122:
    ld5229210 = frame0.var_m8;
    EAX_186_0218 = ld5229210;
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
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        sub_401440(0);
        goto L_bb_125_seh_cont;
L_bb_125_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_126;
    } __except ((int32_t)sub_401530_seh_filter_4201567((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_128;
    }
L_bb_126:
    ld5290212 = frame0.var_m8;
    EAX_185_0217 = ld5290212;
    goto L_bb_132;
L_bb_128:
    ld5324213 = frame0.var_m8;
    if (((unsigned)ld5324213 == 1)) {
        goto L_bb_130;
    } else {
        goto L_bb_129;
    }
L_bb_129:
    *(uint32_t *)((char*)&frame0 + 32) = ld5324213;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5338214 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_131;
L_bb_130:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U);
    call5351215 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U));
    goto L_bb_131;
L_bb_131:
    add5367216 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_185_0217 = add5367216;
    goto L_bb_132;
L_bb_132:
    EAX_186_0218 = EAX_185_0217;
    goto L_bb_133;
L_bb_133:
    if (((unsigned)EAX_186_0218 == 2)) {
        goto L_bb_135;
    } else {
        goto L_bb_134;
    }
L_bb_134:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_186_0218;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5387219 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_136;
L_bb_135:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5400220 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_136;
L_bb_136:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7244U);
    call5413221 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7244U));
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
            *(uint32_t*)((char*)&frame0 + 32) = -1073741819;
            sub_401440(-1073741819);
            goto L_bb_138_seh_cont;
L_bb_138_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_139;
        } __except ((int32_t)sub_401530_seh_filter_4201771((void *)GetExceptionInformation(), &frame0.var_m110)) {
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
    ld5456223 = frame0.var_m8;
    EAX_194_0224 = ld5456223;
    goto L_bb_141;
L_bb_141:
    if (((unsigned)EAX_194_0224 == 2)) {
        goto L_bb_147;
    } else {
        goto L_bb_142;
    }
L_bb_142:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_194_0224;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5471225 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_148;
L_bb_144:
    neverd_seh_normal = 0;
    __try {
        ld5514226 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5514226 + 1);
        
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
    ld5539227 = frame0.var_m8;
    EAX_194_0224 = ld5539227;
    goto L_bb_141;
L_bb_147:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5556228 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_148;
L_bb_148:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7254U);
    call5569229 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7254U));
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
seh_cleanup955:
                goto seh_cleanup956;
seh_cleanup956:
                ld5603856 = frame0.var_m8;
                goto seh_cleanup957;
seh_cleanup957:
                frame0.var_m8 = (ld5603856 + 1);
                EBP_51_0231 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5603_normal230 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_153_normal;
L_bb_153_normal:
        frame0.var_m8 = (ld5603_normal230 + 1);
        EBP_51_0231 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    add5625232 = ((((EBP_51_0231 + -120) - 4) - 4) - 4) + 0xC;
    ld5631233 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0231 + 0x6C))));
    if (((unsigned)ld5631233 == 3)) {
        goto L_bb_158;
    } else {
        goto L_bb_156;
    }
L_bb_156:
    sub5638234 = add5625232 - 4;
    *(uint32_t *)((void*)sub5638234) = ld5631233;
    *(uint32_t *)((void*)(sub5638234 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5645235 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_159;
L_bb_158:
    *(uint32_t *)((void*)(add5625232 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5671236 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_159;
L_bb_159:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7264U);
    call5684237 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7264U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0231 + 0x6C)))) = 0;
    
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
                *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_51_0231 + 0x6C))) = 1;
                *(uint32_t*)((char*)&frame0 + 32) = -1073741675;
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
        ld5804_normal239 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5804_normal239 + 1);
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
    ld5743240 = frame0.var_m8;
    if (((unsigned)ld5743240 == 4)) {
        goto L_bb_173;
    } else {
        goto L_bb_167;
    }
L_bb_167:
    *(uint32_t *)((char*)&frame0 + 32) = ld5743240;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5756241 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_174;
L_bb_169:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld5773242 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld5773242 + 1);
            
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
        ld5804_local_unwind243 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5804_local_unwind243 + 1);
        goto L_bb_170;
L_bb_170:
        ld5798244 = *((uint32_t volatile*)(&frame0.var_m8));
        neverd_seh_normal = 1;
        goto L_bb_165;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_173:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5828245 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_174;
L_bb_174:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7274U);
    call5841246 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7274U));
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
seh_cleanup962:
                goto seh_cleanup963;
seh_cleanup963:
                ld5876857 = frame0.var_m8;
                goto seh_cleanup964;
seh_cleanup964:
                frame0.var_m8 = (ld5876857 + 1);
                EBP_57_0248 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5876_normal247 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_179_normal;
L_bb_179_normal:
        frame0.var_m8 = (ld5876_normal247 + 1);
        EBP_57_0248 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_180;
L_bb_180:
        add5884249 = EBP_57_0248 + -120;
        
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
    ld5899250 = *(uint32_t *)((void*)(EBP_57_0248 + 0x6C));
    goto L_bb_183;
L_bb_183:
    if (((unsigned)ld5899250 == 3)) {
        goto L_bb_186;
    } else {
        goto L_bb_184;
    }
L_bb_184:
    sub5906251 = add5884249 - 4;
    *(uint32_t *)((void*)sub5906251) = ld5899250;
    *(uint32_t *)((void*)(sub5906251 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5913252 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_187;
L_bb_186:
    *(uint32_t *)((void*)(add5884249 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5939253 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_187;
L_bb_187:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7284U);
    call5952254 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7284U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_188;
L_bb_188:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C))) = 1;
        add5973255 = EBP_57_0248 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 32) = add5973255;
        *(uint32_t*)((char*)&frame0 + 28) = -1073741819;
        sub_401270(-1073741819, add5973255);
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
    ld6011257 = *(uint32_t *)((void*)(EBP_57_0248 + 0x6C));
    goto L_bb_190;
L_bb_190:
    if (((unsigned)ld6011257 == 4)) {
        goto L_bb_193;
    } else {
        goto L_bb_191;
    }
L_bb_191:
    *(uint32_t *)((char*)&frame0 + 32) = ld6011257;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6024258 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_194;
L_bb_193:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6050259 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_194;
L_bb_194:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7294U);
    call6063260 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7294U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_195;
L_bb_195:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C))) = 1;
        add6084261 = EBP_57_0248 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 32) = add6084261;
        sub_4014A0(add6084261);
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
    ld6119263 = *(uint32_t *)((void*)(EBP_57_0248 + 0x6C));
    if (((unsigned)ld6119263 == 5)) {
        goto L_bb_198;
    } else {
        goto L_bb_196;
    }
L_bb_196:
    *(uint32_t *)((char*)&frame0 + 32) = ld6119263;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6132264 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_199;
L_bb_198:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6164265 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_199;
L_bb_199:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72A4U);
    call6177266 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72A4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C)))) = 0;
    add6192267 = EBP_57_0248 + -104;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF8 = -2;
    frame0.var_mFC = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m100 = 3;
    frame0.var_m104 = add6192267;
    call6213268 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6192267), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_200;
L_bb_200:
    if (((unsigned)call6213268 == 0)) {
        goto L_bb_796;
    } else {
        goto L_bb_201;
    }
L_bb_201:
    add6237269 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C)))) = add6237269;
    if (((unsigned)add6237269 == 2)) {
        goto L_bb_203;
    } else {
        goto L_bb_202;
    }
L_bb_202:
    *(uint32_t *)((char*)&frame0 + 32) = add6237269;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6256270 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_204;
L_bb_203:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6269271 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_204;
L_bb_204:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72B4U);
    call6282272 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72B4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C)))) = 0;
    add6297273 = EBP_57_0248 + -104;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF8 = -2;
    frame0.var_mFC = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m100 = 3;
    frame0.var_m104 = add6297273;
    call6318274 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6297273), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_205;
L_bb_205:
    if (((unsigned)call6318274 == 0)) {
        goto L_bb_797;
    } else {
        goto L_bb_206;
    }
L_bb_206:
    add6342275 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C)))) = add6342275;
    if (((unsigned)add6342275 == 3)) {
        goto L_bb_208;
    } else {
        goto L_bb_207;
    }
L_bb_207:
    *(uint32_t *)((char*)&frame0 + 32) = add6342275;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6361276 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_209;
L_bb_208:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6374277 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_209;
L_bb_209:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72C4U);
    call6387278 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72C4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_seh_after_wait;
L_seh_after_wait:
    neverd_seh_normal = 0;
    __try {
        add6404279 = EBP_57_0248 + -104;
        *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
        *(uint32_t*)((char*)&frame0 + 28) = 0x1D;
        frame0.var_mF8 = (uint32_t)(void*)_seh_longjmp_unwind4;
        frame0.var_mFC = 3;
        frame0.var_m100 = add6404279;
        __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6404279), 3, (uint32_t)(void*)_seh_longjmp_unwind4, 0x1D, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
        goto L_bb_210;
L_bb_210:
        ld6441281 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C))) = (ld6441281 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_212_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup969:
            goto seh_cleanup970;
seh_cleanup970:
            add6498832 = frame0.var_m8 + 1;
            frame0.var_m8 += 1;
            if (((unsigned)add6498832 == 2)) {
                goto seh_cleanup971;
            } else {
                goto seh_cleanup972;
            }
seh_cleanup971:
            frame0.var_m8 = 3;
            *(uint32_t *)((char*)&frame0 + 32) = 1;
            *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
            __builtin_unreachable();
seh_cleanup972:
            goto seh_cleanup_done973;
seh_cleanup_done973:;
        }
    }
L_bb_212_normal:
    add6498_normal282 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    if (((unsigned)add6498_normal282 == 2)) {
        goto L_bb_802_normal;
    } else {
        goto L_bb_210_finally_after;
    }
L_bb_802_normal:
    frame0.var_m8 = 3;
    *(uint32_t *)((char*)&frame0 + 32) = 1;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
    __builtin_unreachable();
L_bb_210_finally_after:
    ld6462283 = *(uint32_t *)((void*)(EBP_57_0248 + 0x6C));
    if (((unsigned)ld6462283 == 5)) {
        goto L_bb_214;
    } else {
        goto L_bb_211;
    }
L_bb_211:
    *(uint32_t *)((char*)&frame0 + 32) = ld6462283;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6475284 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_215;
L_bb_214:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6514285 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_215;
L_bb_215:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72D4U);
    call6527286 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72D4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C)))) = 0;
    add6542287 = EBP_57_0248 + -104;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF8 = -2;
    frame0.var_mFC = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m100 = 3;
    frame0.var_m104 = add6542287;
    call6563288 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6542287), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_216;
L_bb_216:
    if (((unsigned)call6563288 == 0)) {
        goto L_bb_803;
    } else {
        goto L_bb_219;
    }
L_bb_218:
    add6587289 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_314_0291 = add6587289;
    goto L_bb_220;
L_bb_219:
    add6599290 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C)))) = add6599290;
    EAX_314_0291 = add6599290;
    goto L_bb_220;
L_bb_220:
    if (((unsigned)EAX_314_0291 == 3)) {
        goto L_bb_222;
    } else {
        goto L_bb_221;
    }
L_bb_221:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_314_0291;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6619292 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_223;
L_bb_222:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6632293 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_223;
L_bb_223:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72E4U);
    call6645294 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72E4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF8 = -2;
    frame0.var_mFC = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m100 = 3;
    frame0.var_m104 = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call6680295 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_224;
L_bb_224:
    if (((unsigned)call6680295 != 0)) {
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
                    ld6699296 = *((uint32_t volatile*)(&frame0.var_m8));
                    frame0.var_m8 = (ld6699296 + 1);
                    *(uint32_t*)((char*)&frame0 + 32) = call6680295;
                    *(uint32_t*)((char*)&frame0 + 28) = call6680295;
                    frame0.var_mF8 = call6680295;
                    frame0.var_mFC = -1073741675;
                    ld6727297 = *((uint32_t volatile*)(&frame0.var_mF8));
                    memptr6731298 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 28));
                    ld6732299 = *((uint32_t volatile*)(memptr6731298));
                    memptr6736300 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 32));
                    ld6737301 = *((uint32_t volatile*)(memptr6736300));
                    RaiseException(-1073741675, ld6727297, ld6732299, (const uintptr_t *)(uintptr_t)(ld6737301));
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
                ld6782_normal303 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld6782_normal303 + 1);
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
                    ld13101885 = frame0.var_m8;
                    frame0.var_m8 = (ld13101885 + 1);
                    *(uint32_t *)((char*)&frame0 + 32) = 1;
                    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_808_normal:
            neverd_seh_normal = 0;
            ld13101_normal304 = *((uint32_t volatile*)(&frame0.var_m8));
            goto L_bb_809_normal;
L_bb_809_normal:
            frame0.var_m8 = (ld13101_normal304 + 1);
            *(uint32_t*)((char*)&frame0 + 32) = 1;
            *(uint32_t*)((char*)&frame0 + 28) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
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
    add6809305 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_333_0307 = add6809305;
    goto L_bb_238;
L_bb_237:
    add6821306 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_333_0307 = add6821306;
    goto L_bb_238;
L_bb_238:
    if (((unsigned)EAX_333_0307 == 5)) {
        goto L_bb_240;
    } else {
        goto L_bb_239;
    }
L_bb_239:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_333_0307;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6841308 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_241;
L_bb_240:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6854309 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_241;
L_bb_241:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72F4U);
    call6867310 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72F4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF8 = -2;
    frame0.var_mFC = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m100 = 3;
    frame0.var_m104 = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call6902311 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_242;
L_bb_242:
    if (((unsigned)call6902311 == 0)) {
        goto L_bb_810;
    } else {
        goto L_bb_247;
    }
L_bb_246:
    add6952312 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_352_0314 = add6952312;
    goto L_bb_248;
L_bb_247:
    add6964313 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_352_0314 = add6964313;
    goto L_bb_248;
L_bb_248:
    if (((unsigned)EAX_352_0314 == 7)) {
        goto L_bb_250;
    } else {
        goto L_bb_249;
    }
L_bb_249:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_352_0314;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6984315 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_251;
L_bb_250:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6997316 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_251;
L_bb_251:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7304U);
    call7010317 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7304U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF8 = -2;
    frame0.var_mFC = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m100 = 3;
    frame0.var_m104 = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call7045318 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_252;
L_bb_252:
    if (((unsigned)call7045318 == 0)) {
        goto L_bb_814;
    } else {
        goto L_bb_257;
    }
L_bb_256:
    add7095319 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_368_0321 = add7095319;
    goto L_bb_258;
L_bb_257:
    add7107320 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_368_0321 = add7107320;
    goto L_bb_258;
L_bb_258:
    if (((unsigned)EAX_368_0321 == 8)) {
        goto L_bb_260;
    } else {
        goto L_bb_259;
    }
L_bb_259:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_368_0321;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7127322 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_261;
L_bb_260:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7140323 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_261;
L_bb_261:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7314U);
    call7153324 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7314U));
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
            ld7173325 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld7173325 + 1);
            *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(&frame0.var_m8);
            sub_401330((uint32_t)(uintptr_t)(&frame0.var_m8));
            goto L_bb_263_seh_cont;
L_bb_263_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_267;
        } __except ((int32_t)sub_401530_seh_filter_4203547((void *)GetExceptionInformation(), &frame0.var_m110)) {
            goto L_bb_265;
        }
L_bb_265:
        ld7239327 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7239327 + 2);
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
    ld7252328 = frame0.var_m8;
    EAX_386_0330 = ld7252328;
    goto L_bb_271;
L_bb_270:
    add7259329 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_386_0330 = add7259329;
    goto L_bb_271;
L_bb_271:
    if (((unsigned)EAX_386_0330 == 0x37)) {
        goto L_bb_273;
    } else {
        goto L_bb_272;
    }
L_bb_272:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_386_0330;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7279331 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_274;
L_bb_273:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7292332 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_274;
L_bb_274:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7324U);
    call7305333 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7324U));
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
        *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(&frame0.var_m8);
        *(uint32_t*)((char*)&frame0 + 28) = 0x10000;
        frame0.var_mF8 = 0x7FFF0000;
        sub_4010A0(0x7FFF0000, 0x10000, (uint32_t)(uintptr_t)(&frame0.var_m8));
        goto L_bb_275_seh_cont;
L_bb_275_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_276;
    } __except ((int32_t)sub_401530_seh_filter_4203724((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_278;
    }
L_bb_276:
    ld7357335 = frame0.var_m8;
    EAX_400_0337 = ld7357335;
    goto L_bb_279;
L_bb_278:
    add7390336 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_400_0337 = add7390336;
    goto L_bb_279;
L_bb_279:
    if (((unsigned)EAX_400_0337 == 2)) {
        goto L_bb_281;
    } else {
        goto L_bb_280;
    }
L_bb_280:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_400_0337;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7410338 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_282;
L_bb_281:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7423339 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_282;
L_bb_282:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U);
    call7436340 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U));
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call7449341 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7350U);
    call7462342 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7350U));
    frame0.var_m8 = 0;
    BL_1_0_low343 = 0;
    EDX_192_0344 = 0;
    ECX_205_0345 = 0;
    EAX_408_0346 = 0;
    goto L_bb_283;
L_bb_283:
    frame0.var_mC = ECX_205_0345;
    if ((10 <= (unsigned)EDX_192_0344)) {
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
        if (BL_1_0_low343) {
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
    ld7490347 = frame0.var_m8;
    ECX_223_0354 = ECX_205_0345;
    EAX_435_0355 = ld7490347;
    goto L_bb_293;
L_bb_288:
    __try {
        add7491348 = EAX_408_0346 + 1;
        frame0.var_m8 = add7491348;
        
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
    ld7502349 = frame0.var_m8;
    goto L_bb_291;
L_bb_291:
    ld7509350 = frame0.var_mC;
    ECX_222_0351 = ld7509350;
    EAX_433_0352 = (ld7502349 + 0x28);
    goto L_bb_292;
L_seh_try_end_46_2:
    __try {
        ECX_222_0351 = ECX_205_0345;
        EAX_433_0352 = add7491348;
        goto L_bb_292;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_290;
    }
L_bb_292:
    add7512353 = EAX_433_0352 + 2;
    frame0.var_m8 = add7512353;
    ECX_223_0354 = ECX_222_0351;
    EAX_435_0355 = add7512353;
    goto L_bb_293;
L_bb_293:
    add7517356 = ECX_223_0354 + 1;
    BL_1_0_low343 = ((uint8_t)(add7517356) & 0x1);
    EDX_192_0344 = add7517356;
    ECX_205_0345 = add7517356;
    EAX_408_0346 = EAX_435_0355;
    goto L_bb_283;
L_bb_294:
    if (((unsigned)EAX_408_0346 == 0xF)) {
        goto L_bb_296;
    } else {
        goto L_bb_295;
    }
L_bb_295:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_408_0346;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7535357 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_297;
L_bb_296:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7548358 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_297;
L_bb_297:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7360U);
    call7561359 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7360U));
    frame0.var_m8 = 0;
    DL_198_0_low360 = 0;
    ESI_17_0361 = 0;
    ECX_211_0362 = 0;
    EAX_416_0363 = 0;
    goto L_bb_298;
L_bb_298:
    frame0.var_mC = ESI_17_0361;
    if ((10 <= (unsigned)ECX_211_0362)) {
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
        if (DL_198_0_low360) {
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
    ld7605364 = frame0.var_m8;
    EAX_424_0366 = ld7605364;
    goto L_bb_305;
L_bb_303:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (EAX_416_0363 + 1);
        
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
    add7633365 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_424_0366 = add7633365;
    goto L_bb_305;
L_bb_305:
    add7640367 = ESI_17_0361 + 1;
    DL_198_0_low360 = ((uint8_t)(add7640367) & 0x1);
    ESI_17_0361 = add7640367;
    ECX_211_0362 = add7640367;
    EAX_416_0363 = EAX_424_0366;
    goto L_bb_298;
L_bb_307:
    if (((unsigned)EAX_416_0363 == 0x28)) {
        goto L_bb_309;
    } else {
        goto L_bb_308;
    }
L_bb_308:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_416_0363;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7677368 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_310;
L_bb_309:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7690369 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_310;
L_bb_310:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7370U);
    call7703370 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7370U));
    frame0.var_m8 = 0;
    CL_215_0_low371 = 0;
    EDX_211_0372 = 0;
    ECX_225_0373 = 0;
    EAX_438_0374 = 0;
    goto L_bb_311;
L_bb_311:
    frame0.var_mC = ECX_225_0373;
    if ((10 <= (unsigned)EDX_211_0372)) {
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
            if (CL_215_0_low371) {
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
    ld7733375 = frame0.var_m8;
    ECX_251_0388 = ECX_225_0373;
    EAX_469_0389 = ld7733375;
    goto L_bb_326;
L_bb_317:
    __try {
        __try {
            add7734376 = EAX_438_0374 + 1;
            frame0.var_m8 = add7734376;
            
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
        ld7745377 = *((uint32_t volatile*)(&frame0.var_m8));
        add7746378 = ld7745377 + 10;
        frame0.var_m8 = add7746378;
        goto L_bb_320;
L_bb_320:
        ld7757379 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_248_0380 = ld7757379;
        EAX_462_0381 = add7746378;
        goto L_bb_321;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_seh_try_end_49_2:
    __try {
        __try {
            ECX_248_0380 = ECX_225_0373;
            EAX_462_0381 = add7734376;
            goto L_bb_321;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_319;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_321:
    __try {
        add7761382 = EAX_462_0381 + 2;
        frame0.var_m8 = add7761382;
        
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
    ld7771383 = frame0.var_m8;
    goto L_bb_324;
L_bb_324:
    ld7778384 = frame0.var_mC;
    ECX_250_0385 = ld7778384;
    EAX_467_0386 = (ld7771383 + 0x14);
    goto L_bb_325;
L_seh_try_end_48_3:
    __try {
        ECX_250_0385 = ECX_248_0380;
        EAX_467_0386 = add7761382;
        goto L_bb_325;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_325:
    add7781387 = EAX_467_0386 + 3;
    frame0.var_m8 = add7781387;
    ECX_251_0388 = ECX_250_0385;
    EAX_469_0389 = add7781387;
    goto L_bb_326;
L_bb_326:
    add7786390 = ECX_251_0388 + 1;
    CL_215_0_low371 = ((uint8_t)(add7786390) & 0x1);
    EDX_211_0372 = add7786390;
    ECX_225_0373 = add7786390;
    EAX_438_0374 = EAX_469_0389;
    goto L_bb_311;
L_bb_327:
    if (((unsigned)EAX_438_0374 == 0x1E)) {
        goto L_bb_329;
    } else {
        goto L_bb_328;
    }
L_bb_328:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_438_0374;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7802391 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_330;
L_bb_329:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7815392 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_330;
L_bb_330:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7380U);
    call7828393 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7380U));
    frame0.var_m8 = 0;
    frame0.var_mC = 0;
    DL_217_0_low394 = 0;
    ECX_231_0395 = 0;
    EAX_446_0396 = 0;
    goto L_bb_331;
L_bb_331:
    if ((10 <= (unsigned)EAX_446_0396)) {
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
            if (DL_217_0_low394) {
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
        ld7953_local_unwind397 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7953_local_unwind397 + 2);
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
    ld7870398 = frame0.var_m8;
    ECX_241_0402 = ld7870398;
    goto L_bb_340;
L_bb_337:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (ECX_231_0395 + 1);
            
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
        ld7953_normal399 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7953_normal399 + 2);
        goto L_bb_338_finally_after;
L_bb_338_finally_after:
        ld7900400 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7900400 + 3);
        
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
    add7926401 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    ECX_241_0402 = add7926401;
    goto L_bb_340;
L_bb_340:
    add7939403 = frame0.var_mC + 1;
    frame0.var_mC += 1;
    DL_217_0_low394 = ((uint8_t)(add7939403) & 0x1);
    ECX_231_0395 = ECX_241_0402;
    EAX_446_0396 = add7939403;
    goto L_bb_331;
L_bb_343:
    if (((unsigned)ECX_231_0395 == 0x69)) {
        goto L_bb_345;
    } else {
        goto L_bb_344;
    }
L_bb_344:
    *(uint32_t *)((char*)&frame0 + 32) = ECX_231_0395;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7988404 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_346;
L_bb_345:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8001405 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_346;
L_bb_346:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7390U);
    call8014406 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7390U));
    BL_10_0_low407 = 0;
    EDX_232_0408 = 0;
    ECX_257_0409 = 0;
    EAX_472_0410 = 0;
    goto L_bb_347;
L_bb_347:
    frame0.var_mC = ECX_257_0409;
    frame0.var_m8 = EAX_472_0410;
    if ((10 <= (unsigned)EDX_232_0408)) {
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
        if (BL_10_0_low407) {
            goto L_bb_351;
        } else {
            goto L_bb_350;
        }
L_bb_350:
        frame0.var_m8 = (EAX_472_0410 + 1);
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
seh_cleanup981:
            goto seh_cleanup982;
seh_cleanup982:
            ld8068833 = frame0.var_m8;
            ld8074834 = frame0.var_mC;
            goto seh_cleanup983;
seh_cleanup983:
            EAX_482_0413 = (ld8068833 + 2);
            t58_203_0414 = ld8074834;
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
    ld8068_normal411 = frame0.var_m8;
    ld8074_normal412 = frame0.var_mC;
    goto L_bb_354_normal;
L_bb_354_normal:
    EAX_482_0413 = (ld8068_normal411 + 2);
    t58_203_0414 = ld8074_normal412;
    goto L_bb_355;
L_bb_355:
    add8078415 = t58_203_0414 + 1;
    BL_10_0_low407 = ((uint8_t)(add8078415) & 0x1);
    EDX_232_0408 = add8078415;
    ECX_257_0409 = add8078415;
    EAX_472_0410 = EAX_482_0413;
    goto L_bb_347;
L_bb_356:
    if (((unsigned)EAX_472_0410 == 0x19)) {
        goto L_bb_358;
    } else {
        goto L_bb_357;
    }
L_bb_357:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_472_0410;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8096416 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_359;
L_bb_358:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8109417 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_359;
L_bb_359:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A0U);
    call8122418 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A0U));
    frame0.var_m8 = 0;
    frame0.var_mC = 0;
    DL_240_0_low419 = 0;
    ECX_266_0420 = 0;
    EAX_483_0421 = 0;
    goto L_bb_360;
L_bb_360:
    if ((10 <= (unsigned)EAX_483_0421)) {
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
            if (DL_240_0_low419) {
                goto L_bb_365;
            } else {
                goto L_bb_364;
            }
L_bb_364:
            frame0.var_m8 = (ECX_266_0420 + 1);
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
seh_cleanup985:
                goto seh_cleanup986;
seh_cleanup986:
                ld8171858 = frame0.var_m8;
                goto seh_cleanup987;
seh_cleanup987:
                frame0.var_m8 = (ld8171858 + 2);
                EBP_100_0423 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld8171_normal422 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_368_normal;
L_bb_368_normal:
        frame0.var_m8 = (ld8171_normal422 + 2);
        EBP_100_0423 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8201424 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0423 + 0x6C))));
    goto L_bb_372;
L_bb_372:
    add8222425 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0423 + 0x68))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0423 + 0x68)))) = add8222425;
    DL_240_0_low419 = ((uint8_t)(add8222425) & 0x1);
    ECX_266_0420 = ld8201424;
    EAX_483_0421 = add8222425;
    goto L_bb_360;
L_bb_373:
    if (((unsigned)ECX_266_0420 == 0x4B)) {
        goto L_bb_375;
    } else {
        goto L_bb_374;
    }
L_bb_374:
    *(uint32_t *)((char*)&frame0 + 32) = ECX_266_0420;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8243426 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_376;
L_bb_375:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8256427 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_376;
L_bb_376:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B0U);
    call8269428 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B0U));
    frame0.var_mC = 0;
    DL_249_0_low429 = 0;
    ECX_281_0430 = 0;
    EAX_495_0431 = 0;
    goto L_bb_377;
L_bb_377:
    frame0.var_m8 = ECX_281_0430;
    if ((10 <= (unsigned)EAX_495_0431)) {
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
            if (DL_249_0_low429) {
                goto L_bb_382;
            } else {
                goto L_bb_381;
            }
L_bb_381:
            frame0.var_m8 = (ECX_281_0430 + 1);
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
        ld8345_normal432 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8345_normal432 + 2);
        goto L_bb_383_finally_after;
L_bb_383_finally_after:
        ld8319433 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8319433 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_386_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup991:
            goto seh_cleanup992;
seh_cleanup992:
            ld8358835 = frame0.var_m8;
            goto seh_cleanup993;
seh_cleanup993:
            ECX_296_0435 = (ld8358835 + 5);
            EBP_104_0436 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8358_normal434 = frame0.var_m8;
    goto L_bb_387_normal;
L_bb_387_normal:
    ECX_296_0435 = (ld8358_normal434 + 5);
    EBP_104_0436 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_388;
L_bb_388:
    add8367437 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_104_0436 + 0x68))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_104_0436 + 0x68)))) = add8367437;
    DL_249_0_low429 = ((uint8_t)(add8367437) & 0x1);
    ECX_281_0430 = ECX_296_0435;
    EAX_495_0431 = add8367437;
    goto L_bb_377;
L_bb_389:
    if (((unsigned)ECX_281_0430 == 0x73)) {
        goto L_bb_391;
    } else {
        goto L_bb_390;
    }
L_bb_390:
    *(uint32_t *)((char*)&frame0 + 32) = ECX_281_0430;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8388438 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_392;
L_bb_391:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8401439 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_392;
L_bb_392:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C0U);
    call8414440 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C0U));
    BL_15_0_low441 = 0;
    EDX_258_0442 = 0;
    ESI_30_0443 = 0;
    ECX_297_0444 = 0;
    EAX_506_0445 = 0;
    goto L_bb_393;
L_bb_393:
    frame0.var_mC = ECX_297_0444;
    frame0.var_m8 = EAX_506_0445;
    if ((10 <= (unsigned)EDX_258_0442)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(BL_15_0_low441) & 0x1))) == (uint8_t)(0))) {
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
    ld8447446 = frame0.var_m8;
    EAX_509_0447 = ld8447446;
    goto L_bb_398;
L_bb_393_phi_bb_398:
    EAX_509_0447 = EAX_506_0445;
    goto L_bb_398;
L_bb_398:
    if (((unsigned)EAX_509_0447 == 3)) {
        goto L_bb_405;
    } else {
        goto L_bb_399;
    }
L_bb_399:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_509_0447;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8460448 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_406;
L_bb_400:
    __try {
        add8470449 = ESI_30_0443 + 1;
        frame0.var_m8 = add8470449;
        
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
    ld8483450 = frame0.var_m8;
    goto L_bb_403;
L_bb_403:
    ld8490451 = frame0.var_mC;
    ECX_315_0452 = ld8490451;
    EAX_532_0453 = (ld8483450 + 0x28);
    goto L_bb_404;
L_seh_try_end_57_2:
    __try {
        ECX_315_0452 = ECX_297_0444;
        EAX_532_0453 = add8470449;
        goto L_bb_404;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_402;
    }
L_bb_404:
    add8492454 = EAX_532_0453 + 2;
    add8493455 = ECX_315_0452 + 1;
    BL_15_0_low441 = ((uint8_t)(add8493455) & 0x1);
    EDX_258_0442 = add8493455;
    ESI_30_0443 = add8492454;
    ECX_297_0444 = add8493455;
    EAX_506_0445 = add8492454;
    goto L_bb_393;
L_bb_405:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8501456 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_406;
L_bb_406:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D0U);
    call8514457 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D0U));
    BL_17_0_low458 = 0;
    EDX_264_0459 = 0;
    ESI_32_0460 = 0;
    ECX_303_0461 = 0;
    EAX_515_0462 = 0;
    goto L_bb_407;
L_bb_407:
    frame0.var_mC = ECX_303_0461;
    frame0.var_m8 = EAX_515_0462;
    if ((10 <= (unsigned)EDX_264_0459)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(BL_17_0_low458) & 0x1))) == (uint8_t)(0))) {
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
    ld8563463 = frame0.var_m8;
    EAX_523_0464 = ld8563463;
    goto L_bb_412;
L_bb_407_phi_bb_412:
    EAX_523_0464 = EAX_515_0462;
    goto L_bb_412;
L_bb_412:
    if (((unsigned)EAX_523_0464 == 8)) {
        goto L_bb_417;
    } else {
        goto L_bb_413;
    }
L_bb_413:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_523_0464;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8577465 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_418;
L_bb_414:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (ESI_32_0460 + 1);
        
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
    add8621466 = frame0.var_m8 + 3;
    add8622467 = frame0.var_mC + 1;
    BL_17_0_low458 = ((uint8_t)(add8622467) & 0x1);
    EDX_264_0459 = add8622467;
    ESI_32_0460 = add8621466;
    ECX_303_0461 = add8622467;
    EAX_515_0462 = add8621466;
    goto L_bb_407;
L_bb_417:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8649468 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_418;
L_bb_418:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E0U);
    call8662469 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E0U));
    CL_290_0_low470 = 0;
    EDX_276_0471 = 0;
    ECX_318_0472 = 0;
    EAX_536_0473 = 0;
    goto L_bb_419;
L_bb_419:
    frame0.var_mC = ECX_318_0472;
    frame0.var_m8 = EAX_536_0473;
    if ((10 <= (unsigned)EDX_276_0471)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(CL_290_0_low470) & 0x1))) == (uint8_t)(0))) {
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
    ld8695474 = frame0.var_m8;
    EAX_539_0475 = ld8695474;
    goto L_bb_425;
L_bb_419_phi_bb_425:
    EAX_539_0475 = EAX_536_0473;
    goto L_bb_425;
L_bb_425:
    if (((unsigned)EAX_539_0475 == 6)) {
        goto L_bb_436;
    } else {
        goto L_bb_426;
    }
L_bb_426:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_539_0475;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8708476 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_437;
L_bb_427:
    __try {
        __try {
            add8719477 = EAX_536_0473 + 1;
            frame0.var_m8 = add8719477;
            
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
        ld8730478 = *((uint32_t volatile*)(&frame0.var_m8));
        add8731479 = ld8730478 + 10;
        frame0.var_m8 = add8731479;
        goto L_bb_430;
L_bb_430:
        ld8742480 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_341_0481 = ld8742480;
        EAX_562_0482 = add8731479;
        goto L_bb_431;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_seh_try_end_60_2:
    __try {
        __try {
            ECX_341_0481 = ECX_318_0472;
            EAX_562_0482 = add8719477;
            goto L_bb_431;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_429;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_431:
    __try {
        add8746483 = EAX_562_0482 + 2;
        frame0.var_m8 = add8746483;
        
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
    ld8756484 = frame0.var_m8;
    goto L_bb_434;
L_bb_434:
    ld8763485 = frame0.var_mC;
    ECX_343_0486 = ld8763485;
    EAX_567_0487 = (ld8756484 + 0x14);
    goto L_bb_435;
L_seh_try_end_59_3:
    __try {
        ECX_343_0486 = ECX_341_0481;
        EAX_567_0487 = add8746483;
        goto L_bb_435;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_435:
    add8766488 = ECX_343_0486 + 1;
    CL_290_0_low470 = ((uint8_t)(add8766488) & 0x1);
    EDX_276_0471 = add8766488;
    ECX_318_0472 = add8766488;
    EAX_536_0473 = (EAX_567_0487 + 3);
    goto L_bb_419;
L_bb_436:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8772489 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_437;
L_bb_437:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F0U);
    call8785490 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F0U));
    frame0.var_mC = 0;
    DL_282_0_low491 = 0;
    ESI_38_0492 = 0;
    ECX_324_0493 = 0;
    EAX_545_0494 = 0;
    goto L_bb_438;
L_bb_438:
    frame0.var_m8 = ECX_324_0493;
    if ((10 <= (unsigned)EAX_545_0494)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_282_0_low491) & 0x1))) == (uint8_t)(0))) {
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
        ld8930_local_unwind495 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8930_local_unwind495 + 2);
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
    ld8832496 = frame0.var_m8;
    ECX_334_0497 = ld8832496;
    goto L_bb_444;
L_bb_438_phi_bb_444:
    ECX_334_0497 = ECX_324_0493;
    goto L_bb_444;
L_bb_444:
    if (((unsigned)ECX_334_0497 == 0x15)) {
        goto L_bb_451;
    } else {
        goto L_bb_445;
    }
L_bb_445:
    *(uint32_t *)((char*)&frame0 + 32) = ECX_334_0497;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8846498 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_452;
L_bb_446:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (ESI_38_0492 + 1);
            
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
        ld8930_normal499 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8930_normal499 + 2);
        goto L_bb_447_finally_after;
L_bb_447_finally_after:
        ld8884500 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8884500 + 3);
        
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
    add8909501 = frame0.var_m8 + 5;
    add8916502 = frame0.var_mC + 1;
    frame0.var_mC += 1;
    DL_282_0_low491 = ((uint8_t)(add8916502) & 0x1);
    ESI_38_0492 = add8909501;
    ECX_324_0493 = add8909501;
    EAX_545_0494 = add8916502;
    goto L_bb_438;
L_bb_451:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8955503 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_452;
L_bb_452:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7400U);
    call8968504 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7400U));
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
seh_cleanup998:
            goto seh_cleanup999;
seh_cleanup999:
            ld9003836 = frame0.var_m8;
            goto seh_cleanup1000;
seh_cleanup1000:
            add9004837 = ld9003836 + 2;
            frame0.var_m8 = add9004837;
            EAX_572_0507 = add9004837;
            EBP_116_0508 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9003_normal505 = frame0.var_m8;
    goto L_bb_456_normal;
L_bb_456_normal:
    add9004_normal506 = ld9003_normal505 + 2;
    frame0.var_m8 = add9004_normal506;
    EAX_572_0507 = add9004_normal506;
    EBP_116_0508 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_457;
L_bb_457:
    add9011509 = EBP_116_0508 + -120;
    if (((unsigned)EAX_572_0507 == 2)) {
        goto L_bb_459;
    } else {
        goto L_bb_458;
    }
L_bb_458:
    sub9018510 = add9011509 - 4;
    *(uint32_t *)((void*)sub9018510) = EAX_572_0507;
    *(uint32_t *)((void*)(sub9018510 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9025511 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_460;
L_bb_459:
    *(uint32_t *)((void*)(add9011509 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9038512 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_460;
L_bb_460:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7410U);
    call9051513 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7410U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_116_0508 + 0x6C)))) = 0;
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
seh_cleanup1002:
                goto seh_cleanup1003;
seh_cleanup1003:
                ld9088859 = frame0.var_m8;
                goto seh_cleanup1004;
seh_cleanup1004:
                frame0.var_m8 = (ld9088859 + 2);
                EBP_117_0515 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld9088_normal514 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_468_normal;
L_bb_468_normal:
        frame0.var_m8 = (ld9088_normal514 + 2);
        EBP_117_0515 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9117516 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_117_0515 + 0x6C))));
    goto L_bb_471;
L_bb_471:
    if (((unsigned)ld9117516 == 7)) {
        goto L_bb_474;
    } else {
        goto L_bb_472;
    }
L_bb_472:
    *(uint32_t *)((char*)&frame0 + 32) = ld9117516;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9132517 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_475;
L_bb_474:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9158518 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_475;
L_bb_475:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7420U);
    call9171519 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7420U));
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
        ld9226_normal520 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9226_normal520 + 2);
        goto L_bb_478_finally_after;
L_bb_478_finally_after:
        ld9204521 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9204521 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_481_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1008:
            goto seh_cleanup1009;
seh_cleanup1009:
            ld9239838 = frame0.var_m8;
            goto seh_cleanup1010;
seh_cleanup1010:
            add9240839 = ld9239838 + 5;
            frame0.var_m8 = add9240839;
            EAX_595_0524 = add9240839;
            EBP_121_0525 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9239_normal522 = frame0.var_m8;
    goto L_bb_482_normal;
L_bb_482_normal:
    add9240_normal523 = ld9239_normal522 + 5;
    frame0.var_m8 = add9240_normal523;
    EAX_595_0524 = add9240_normal523;
    EBP_121_0525 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_483;
L_bb_483:
    add9247526 = EBP_121_0525 + -120;
    if (((unsigned)EAX_595_0524 == 0xB)) {
        goto L_bb_485;
    } else {
        goto L_bb_484;
    }
L_bb_484:
    sub9254527 = add9247526 - 4;
    *(uint32_t *)((void*)sub9254527) = EAX_595_0524;
    *(uint32_t *)((void*)(sub9254527 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9261528 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_486;
L_bb_485:
    *(uint32_t *)((void*)(add9247526 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9274529 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_486;
L_bb_486:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7430U);
    call9287530 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7430U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0525 + 0x6C)))) = 0;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0525 + 0x68)))) = 1;
    ld9312531 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0525 + 100))));
    if (((unsigned)ld9312531 == 0)) {
        goto L_bb_496;
    } else {
        goto L_bb_487;
    }
L_bb_487:
    if (((unsigned)ld9312531 != 1)) {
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
    ld9329532 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0525 + 0x6C))));
    EAX_606_0535 = ld9329532;
    goto L_bb_494;
L_bb_492:
    ld9335533 = frame0.var_m8;
    goto L_bb_493;
L_bb_493:
    add9336534 = ld9335533 + 0x2A;
    frame0.var_m8 = add9336534;
    EAX_606_0535 = add9336534;
    goto L_bb_494;
L_bb_487_phi_bb_494:
    EAX_606_0535 = 0;
    goto L_bb_494;
L_bb_494:
    if (((unsigned)EAX_606_0535 != 0)) {
        goto L_bb_494_phi_bb_497;
    } else {
        goto L_bb_495;
    }
L_bb_495:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9347536 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_498;
L_bb_496:
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0525 + 0x6C)))) = 100;
    EAX_608_0537 = 100;
    goto L_bb_497;
L_bb_494_phi_bb_497:
    EAX_608_0537 = EAX_606_0535;
    goto L_bb_497;
L_bb_497:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_608_0537;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9368538 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_498;
L_bb_498:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7440U);
    call9382539 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7440U));
    frame0.var_m8 = 0;
    ld9402540 = frame0.var_m10;
    if (((unsigned)ld9402540 == 0)) {
        goto L_bb_506;
    } else {
        goto L_bb_499;
    }
L_bb_499:
    if (((unsigned)ld9402540 != 1)) {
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
    ld9432541 = frame0.var_m8;
    EAX_616_0542 = ld9432541;
    goto L_bb_504;
L_bb_499_phi_bb_504:
    EAX_616_0542 = 0;
    goto L_bb_504;
L_bb_504:
    if (((unsigned)EAX_616_0542 != 2)) {
        goto L_bb_504_phi_bb_507;
    } else {
        goto L_bb_505;
    }
L_bb_505:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9451543 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_508;
L_bb_506:
    frame0.var_m8 = 100;
    EAX_619_0544 = 100;
    goto L_bb_507;
L_bb_504_phi_bb_507:
    EAX_619_0544 = EAX_616_0542;
    goto L_bb_507;
L_bb_507:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_619_0544;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9472545 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_508;
L_bb_508:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7450U);
    call9485546 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7450U));
    frame0.var_m8 = 0;
    ld9506547 = frame0.var_m10;
    if (((unsigned)ld9506547 == 0)) {
        goto L_bb_523;
    } else {
        goto L_bb_509;
    }
L_bb_509:
    if (((unsigned)ld9506547 != 1)) {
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
    ld9523548 = frame0.var_m8;
    EAX_637_0555 = ld9523548;
    goto L_bb_521;
L_bb_515:
    __try {
        ld9531549 = *((uint32_t volatile*)(&frame0.var_m8));
        add9532550 = ld9531549 + 10;
        frame0.var_m8 = add9532550;
        goto L_bb_516;
L_bb_516:
        add9539551 = add9532550 + 2;
        frame0.var_m8 = add9539551;
        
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
    ld9550552 = frame0.var_m8;
    EAX_635_0553 = (ld9550552 + 0x14);
    goto L_bb_520;
L_seh_try_end_70_3:
    __try {
        EAX_635_0553 = add9539551;
        goto L_bb_520;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_518;
    }
L_bb_520:
    add9553554 = EAX_635_0553 + 3;
    frame0.var_m8 = add9553554;
    EAX_637_0555 = add9553554;
    goto L_bb_521;
L_bb_509_phi_bb_521:
    EAX_637_0555 = 0;
    goto L_bb_521;
L_bb_521:
    if (((unsigned)EAX_637_0555 != 0)) {
        goto L_bb_521_phi_bb_524;
    } else {
        goto L_bb_522;
    }
L_bb_522:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9563556 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_525;
L_bb_523:
    frame0.var_m8 = 100;
    EAX_639_0557 = 100;
    goto L_bb_524;
L_bb_521_phi_bb_524:
    EAX_639_0557 = EAX_637_0555;
    goto L_bb_524;
L_bb_524:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_639_0557;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9584558 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_525;
L_bb_525:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7460U);
    call9598559 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7460U));
    frame0.var_m8 = 0;
    ld9618560 = frame0.var_m10;
    if (((unsigned)ld9618560 == 0)) {
        goto L_bb_535;
    } else {
        goto L_bb_526;
    }
L_bb_526:
    if (((unsigned)ld9618560 != 1)) {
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
        ld9654_local_unwind561 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9654_local_unwind561 + 2);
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
    ld9648562 = frame0.var_m8;
    EAX_647_0563 = ld9648562;
    goto L_bb_532;
L_bb_526_phi_bb_532:
    EAX_647_0563 = 0;
    goto L_bb_532;
L_bb_532:
    if (((unsigned)EAX_647_0563 != 6)) {
        goto L_bb_532_phi_bb_536;
    } else {
        goto L_bb_533;
    }
L_bb_533:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9667564 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_537;
L_bb_535:
    frame0.var_m8 = 100;
    EAX_650_0565 = 100;
    goto L_bb_536;
L_bb_532_phi_bb_536:
    EAX_650_0565 = EAX_647_0563;
    goto L_bb_536;
L_bb_536:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_650_0565;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9701566 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_537;
L_bb_537:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7470U);
    call9714567 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7470U));
    frame0.var_m8 = 0;
    ld9735568 = frame0.var_m10;
    if (((unsigned)ld9735568 == 0)) {
        goto L_bb_547;
    } else {
        goto L_bb_538;
    }
L_bb_538:
    if (((unsigned)ld9735568 != 1)) {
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
seh_cleanup1015:
            goto seh_cleanup1016;
seh_cleanup1016:
            ld9768840 = frame0.var_m8;
            goto seh_cleanup1017;
seh_cleanup1017:
            add9769841 = ld9768840 + 2;
            frame0.var_m8 = add9769841;
            EAX_663_0571 = add9769841;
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
    ld9768_normal569 = frame0.var_m8;
    goto L_bb_543_normal;
L_bb_543_normal:
    add9769_normal570 = ld9768_normal569 + 2;
    frame0.var_m8 = add9769_normal570;
    EAX_663_0571 = add9769_normal570;
    goto L_bb_544;
L_bb_544:
    EAX_664_0572 = EAX_663_0571;
    goto L_bb_545;
L_bb_538_phi_bb_545:
    EAX_664_0572 = 0;
    goto L_bb_545;
L_bb_545:
    if (((unsigned)EAX_664_0572 != 3)) {
        goto L_bb_545_phi_bb_548;
    } else {
        goto L_bb_546;
    }
L_bb_546:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9780573 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_549;
L_bb_547:
    frame0.var_m8 = 100;
    EAX_666_0574 = 100;
    goto L_bb_548;
L_bb_545_phi_bb_548:
    EAX_666_0574 = EAX_664_0572;
    goto L_bb_548;
L_bb_548:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_666_0574;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9801575 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_549;
L_bb_549:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7480U);
    call9815576 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7480U));
    frame0.var_m8 = 0;
    ld9835577 = frame0.var_m10;
    if (((unsigned)ld9835577 == 0)) {
        goto L_bb_562;
    } else {
        goto L_bb_550;
    }
L_bb_550:
    if (((unsigned)ld9835577 != 1)) {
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
seh_cleanup1019:
                goto seh_cleanup1020;
seh_cleanup1020:
                ld9868860 = frame0.var_m8;
                goto seh_cleanup1021;
seh_cleanup1021:
                frame0.var_m8 = (ld9868860 + 2);
                EBP_139_0579 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld9868_normal578 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_556_normal;
L_bb_556_normal:
        frame0.var_m8 = (ld9868_normal578 + 2);
        EBP_139_0579 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9895580 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_139_0579 + 0x6C))));
    EAX_681_0581 = ld9895580;
    goto L_bb_560;
L_bb_550_phi_bb_560:
    EAX_681_0581 = 0;
    goto L_bb_560;
L_bb_560:
    if (((unsigned)EAX_681_0581 != 8)) {
        goto L_bb_560_phi_bb_563;
    } else {
        goto L_bb_561;
    }
L_bb_561:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9914582 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_564;
L_bb_562:
    frame0.var_m8 = 100;
    EAX_683_0583 = 100;
    goto L_bb_563;
L_bb_560_phi_bb_563:
    EAX_683_0583 = EAX_681_0581;
    goto L_bb_563;
L_bb_563:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_683_0583;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9935584 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_564;
L_bb_564:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7490U);
    call9949585 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7490U));
    frame0.var_m8 = 0;
    ld9969586 = frame0.var_m10;
    if (((unsigned)ld9969586 == 0)) {
        goto L_bb_577;
    } else {
        goto L_bb_565;
    }
L_bb_565:
    if (((unsigned)ld9969586 != 1)) {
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
        ld10023_normal587 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10023_normal587 + 2);
        goto L_bb_569_finally_after;
L_bb_569_finally_after:
        ld10001588 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10001588 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_572_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1025:
            goto seh_cleanup1026;
seh_cleanup1026:
            ld10036842 = frame0.var_m8;
            goto seh_cleanup1027;
seh_cleanup1027:
            add10037843 = ld10036842 + 5;
            frame0.var_m8 = add10037843;
            EAX_697_0591 = add10037843;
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
    ld10036_normal589 = frame0.var_m8;
    goto L_bb_573_normal;
L_bb_573_normal:
    add10037_normal590 = ld10036_normal589 + 5;
    frame0.var_m8 = add10037_normal590;
    EAX_697_0591 = add10037_normal590;
    goto L_bb_574;
L_bb_574:
    EAX_698_0592 = EAX_697_0591;
    goto L_bb_575;
L_bb_565_phi_bb_575:
    EAX_698_0592 = 0;
    goto L_bb_575;
L_bb_575:
    if (((unsigned)EAX_698_0592 != 0xC)) {
        goto L_bb_575_phi_bb_578;
    } else {
        goto L_bb_576;
    }
L_bb_576:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10048593 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_579;
L_bb_577:
    frame0.var_m8 = 100;
    EAX_700_0594 = 100;
    goto L_bb_578;
L_bb_575_phi_bb_578:
    EAX_700_0594 = EAX_698_0592;
    goto L_bb_578;
L_bb_578:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_700_0594;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10069595 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_579;
L_bb_579:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A0U);
    call10083596 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A0U));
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
        frame0.var_m30 = 1;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        call1010413889597 = sub_401000(0);
        goto L_bb_580_seh_cont;
L_bb_580_seh_cont:
        frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1010413889597 != 0)) & 0x1))))) & 0x61) + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_581;
L_bb_581:
        frame0.var_m30 = 0;
        neverd_seh_normal = 1;
        goto L_bb_584_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1029:
            goto seh_cleanup1030;
seh_cleanup1030:
            ld10169844 = frame0.var_m8;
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
            frame0.var_m8 = (ld10169844 + 5);
            goto seh_cleanup1032;
seh_cleanup_done1034:;
        }
    }
L_bb_584_normal:
    ld10169_normal598 = frame0.var_m8;
    if (((unsigned)frame0.var_m30 != 0)) {
        goto L_bb_581_finally_after;
    } else {
        goto L_bb_585_normal;
    }
L_bb_585_normal:
    frame0.var_m8 = (ld10169_normal598 + 5);
    goto L_bb_581_finally_after;
L_bb_581_finally_after:
    ld10141599 = frame0.var_m8;
    goto L_bb_582;
L_bb_582:
    if (((unsigned)ld10141599 == 8)) {
        goto L_bb_587;
    } else {
        goto L_bb_583;
    }
L_bb_583:
    *(uint32_t *)((char*)&frame0 + 32) = ld10141599;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10154600 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_588;
L_bb_587:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10188601 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_588;
L_bb_588:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B0U);
    call10201602 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B0U));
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
        frame0.var_m34 = 1;
        frame0.var_mC = 0;
        EDI_1_0603 = 0;
        EBX_25_0604 = 0;
        ESI_45_0605 = 0;
        ECX_450_0606 = 0;
        EAX_716_0607 = 0;
        neverd_seh_normal = 1;
        goto L_bb_590;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1036:
            goto seh_cleanup1037;
seh_cleanup1037:
            ld10329845 = frame0.var_m8;
            if (((unsigned)frame0.var_m34 != 0)) {
                goto seh_cleanup1038;
            } else {
                goto seh_cleanup1040;
            }
seh_cleanup1038:
            goto seh_cleanup1039;
seh_cleanup1039:
            goto seh_cleanup_done1041;
seh_cleanup1040:
            frame0.var_m8 = (ld10329845 + 5);
            goto seh_cleanup1039;
seh_cleanup_done1041:;
        }
    }
L_bb_590:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m20 = EAX_716_0607;
        if ((10 <= (unsigned)EAX_716_0607)) {
            goto L_bb_593;
        } else {
            goto L_bb_591;
        }
L_bb_591:
        *(uint32_t*)((char*)&frame0 + 32) = ECX_450_0606;
        call1024013890608 = sub_401000(ECX_450_0606);
        goto L_bb_591_seh_cont;
L_bb_591_seh_cont:
        if (((unsigned)call1024013890608 != (unsigned)EBX_25_0604)) {
            neverd_seh_normal = 1;
            goto L_bb_597;
        } else {
            goto L_bb_592;
        }
L_bb_592:
        frame0.var_m8 = (ESI_45_0605 + 3);
        goto L_bb_593;
L_bb_593:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_594;
L_bb_594:
        frame0.var_m34 = 0;
        neverd_seh_normal = 1;
        goto L_bb_598_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1043:
            goto seh_cleanup1044;
seh_cleanup1044:
            ld10329845 = frame0.var_m8;
            if (((unsigned)frame0.var_m34 != 0)) {
                goto seh_cleanup1045;
            } else {
                goto seh_cleanup1047;
            }
seh_cleanup1045:
            goto seh_cleanup1046;
seh_cleanup1046:
            goto seh_cleanup_done1048;
seh_cleanup1047:
            frame0.var_m8 = (ld10329845 + 5);
            goto seh_cleanup1046;
seh_cleanup_done1048:;
        }
    }
L_bb_598_normal:
    ld10329_normal609 = frame0.var_m8;
    if (((unsigned)frame0.var_m34 != 0)) {
        goto L_bb_594_finally_after;
    } else {
        goto L_bb_599_normal;
    }
L_bb_599_normal:
    frame0.var_m8 = (ld10329_normal609 + 5);
    goto L_bb_594_finally_after;
L_bb_594_finally_after:
    ld10278610 = frame0.var_m8;
    goto L_bb_595;
L_bb_595:
    if (((unsigned)ld10278610 == 8)) {
        goto L_bb_601;
    } else {
        goto L_bb_596;
    }
L_bb_596:
    *(uint32_t *)((char*)&frame0 + 32) = ld10278610;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10291611 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_602;
L_bb_597:
    neverd_seh_normal = 0;
    __try {
        add10301612 = EDI_1_0603 + 100;
        frame0.var_m8 = add10301612;
        ld10314613 = *((uint32_t volatile*)(&frame0.var_m20));
        add10315614 = ld10314613 + 1;
        frame0.var_mC = add10315614;
        EDI_1_0603 = add10301612;
        EBX_25_0604 = add10315614;
        ESI_45_0605 = add10301612;
        ECX_450_0606 = add10315614;
        EAX_716_0607 = add10315614;
        neverd_seh_normal = 1;
        goto L_bb_590;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1049:
            goto seh_cleanup1050;
seh_cleanup1050:
            ld10329845 = frame0.var_m8;
            if (((unsigned)frame0.var_m34 != 0)) {
                goto seh_cleanup1051;
            } else {
                goto seh_cleanup1053;
            }
seh_cleanup1051:
            goto seh_cleanup1052;
seh_cleanup1052:
            goto seh_cleanup_done1054;
seh_cleanup1053:
            frame0.var_m8 = (ld10329845 + 5);
            goto seh_cleanup1052;
seh_cleanup_done1054:;
        }
    }
L_bb_601:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10348615 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_602;
L_bb_602:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C0U);
    call10361616 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C0U));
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
        frame0.var_m38 = 1;
        ld10386617 = *((uint32_t volatile*)(&frame0.var_m10));
        frame0.var_m8 = 100;
        if (((unsigned)ld10386617 != 1)) {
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
        frame0.var_m38 = 0;
        neverd_seh_normal = 1;
        goto L_bb_609_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1055:
            goto seh_cleanup1056;
seh_cleanup1056:
            ld10445846 = frame0.var_m8;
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
            frame0.var_m8 = (ld10445846 + 5);
            goto seh_cleanup1058;
seh_cleanup_done1060:;
        }
    }
L_bb_609_normal:
    ld10445_normal618 = frame0.var_m8;
    if (((unsigned)frame0.var_m38 != 0)) {
        goto L_bb_606_finally_after;
    } else {
        goto L_bb_610_normal;
    }
L_bb_610_normal:
    frame0.var_m8 = (ld10445_normal618 + 5);
    goto L_bb_606_finally_after;
L_bb_606_finally_after:
    ld10417619 = frame0.var_m8;
    goto L_bb_607;
L_bb_607:
    if (((unsigned)ld10417619 == 8)) {
        goto L_bb_612;
    } else {
        goto L_bb_608;
    }
L_bb_608:
    *(uint32_t *)((char*)&frame0 + 32) = ld10417619;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10430620 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_613;
L_bb_612:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10464621 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_613;
L_bb_613:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D0U);
    call10477622 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D0U));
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
        frame0.var_m40 = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_615;
L_bb_615:
        __try {
            frame0.var_m3C = 1;
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            call1050313891623 = sub_401000(0);
            goto L_bb_615_seh_cont;
L_bb_615_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1050313891623 != 0)) & 0x1))))) & 0x61) + 3);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_616;
L_bb_616:
            frame0.var_m3C = 0;
            neverd_seh_normal = 1;
            goto L_bb_619_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1062:
                goto seh_cleanup1063;
seh_cleanup1063:
                ld10566861 = frame0.var_m8;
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
                frame0.var_m8 = (ld10566861 + 5);
                goto seh_cleanup1065;
seh_cleanup_done1067:;
            }
        }
L_bb_619_normal:
        neverd_seh_normal = 0;
        ld10566_normal624 = *((uint32_t volatile*)(&frame0.var_m8));
        ld10572_normal625 = *((uint32_t volatile*)(&frame0.var_m3C));
        if (((unsigned)ld10572_normal625 != 0)) {
            goto L_bb_616_finally_after;
        } else {
            goto L_bb_620_normal;
        }
L_bb_620_normal:
        frame0.var_m8 = (ld10566_normal624 + 5);
        goto L_bb_616_finally_after;
L_bb_616_finally_after:
        ld10540626 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_617;
L_bb_617:
        *(uint32_t*)((char*)&frame0 + 32) = ld10540626;
        call1054713892627 = sub_401000(ld10540626);
        goto L_bb_617_seh_cont;
L_bb_617_seh_cont:
        if (((unsigned)call1054713892627 != (unsigned)ld10540626)) {
            goto L_bb_622;
        } else {
            goto L_bb_618;
        }
L_bb_618:
        ESI_50_0628 = (ld10540626 + 3);
        goto L_bb_623;
L_bb_622:
        ESI_50_0628 = (ld10540626 + 100);
        goto L_bb_623;
L_bb_623:
        frame0.var_m8 = ESI_50_0628;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_624;
L_bb_624:
        frame0.var_m40 = 0;
        neverd_seh_normal = 1;
        goto L_bb_627_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1069:
            goto seh_cleanup1070;
seh_cleanup1070:
            ld10635847 = frame0.var_m8;
            if (((unsigned)frame0.var_m40 != 0)) {
                goto seh_cleanup1071;
            } else {
                goto seh_cleanup1073;
            }
seh_cleanup1071:
            goto seh_cleanup1072;
seh_cleanup1072:
            goto seh_cleanup_done1074;
seh_cleanup1073:
            frame0.var_m8 = (ld10635847 + 5);
            goto seh_cleanup1072;
seh_cleanup_done1074:;
        }
    }
L_bb_627_normal:
    ld10635_normal629 = frame0.var_m8;
    if (((unsigned)frame0.var_m40 != 0)) {
        goto L_bb_624_finally_after;
    } else {
        goto L_bb_628_normal;
    }
L_bb_628_normal:
    frame0.var_m8 = (ld10635_normal629 + 5);
    goto L_bb_624_finally_after;
L_bb_624_finally_after:
    ld10607630 = frame0.var_m8;
    goto L_bb_625;
L_bb_625:
    if (((unsigned)ld10607630 == 0x10)) {
        goto L_bb_630;
    } else {
        goto L_bb_626;
    }
L_bb_626:
    *(uint32_t *)((char*)&frame0 + 32) = ld10607630;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10620631 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_631;
L_bb_630:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10654632 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_631;
L_bb_631:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E0U);
    call10667633 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E0U));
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
        frame0.var_m48 = 1;
        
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
            frame0.var_m44 = 1;
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            call1069313893634 = sub_401000(0);
            goto L_bb_633_seh_cont;
L_bb_633_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1069313893634 != 0)) & 0x1))))) & 0x61) + 3);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_634;
L_bb_634:
            frame0.var_m44 = 0;
            neverd_seh_normal = 1;
            goto L_bb_640_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1076:
                goto seh_cleanup1077;
seh_cleanup1077:
                if (((unsigned)frame0.var_m44 != 0)) {
                    goto seh_cleanup1078;
                } else {
                    goto seh_cleanup1079;
                }
seh_cleanup1078:
                goto seh_cleanup_done1080;
seh_cleanup1079:
                frame0.var_m8 += 5;
                neverd_seh_normal = 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_642;
                #endif
seh_cleanup_done1080:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_640_normal:
        neverd_seh_normal = 0;
        ld10790_normal635 = *((uint32_t volatile*)(&frame0.var_m44));
        if (((unsigned)ld10790_normal635 != 0)) {
            goto L_bb_635;
        } else {
            goto L_bb_641_normal;
        }
L_bb_641_normal:
        ld10798_normal636 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10798_normal636 + 5);
        neverd_seh_normal = 1;
        goto L_bb_642;
L_bb_635:
        ld10731637 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10731637 + 100);
        neverd_seh_normal = 1;
        goto L_bb_636;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1083:
            goto seh_cleanup1084;
seh_cleanup1084:
            ld10812848 = frame0.var_m8;
            if (((unsigned)frame0.var_m48 != 0)) {
                goto seh_cleanup1085;
            } else {
                goto seh_cleanup1087;
            }
seh_cleanup1085:
            goto seh_cleanup1086;
seh_cleanup1086:
            goto seh_cleanup_done1088;
seh_cleanup1087:
            frame0.var_m8 = (ld10812848 + 5);
            goto seh_cleanup1086;
seh_cleanup_done1088:;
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
        frame0.var_m48 = 0;
        neverd_seh_normal = 1;
        goto L_bb_644_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1090:
            goto seh_cleanup1091;
seh_cleanup1091:
            ld10812848 = frame0.var_m8;
            if (((unsigned)frame0.var_m48 != 0)) {
                goto seh_cleanup1092;
            } else {
                goto seh_cleanup1094;
            }
seh_cleanup1092:
            goto seh_cleanup1093;
seh_cleanup1093:
            goto seh_cleanup_done1095;
seh_cleanup1094:
            frame0.var_m8 = (ld10812848 + 5);
            goto seh_cleanup1093;
seh_cleanup_done1095:;
        }
    }
L_bb_644_normal:
    ld10812_normal638 = frame0.var_m8;
    if (((unsigned)frame0.var_m48 != 0)) {
        goto L_bb_637_finally_after;
    } else {
        goto L_bb_645_normal;
    }
L_bb_645_normal:
    frame0.var_m8 = (ld10812_normal638 + 5);
    goto L_bb_637_finally_after;
L_bb_637_finally_after:
    ld10761639 = frame0.var_m8;
    goto L_bb_638;
L_bb_638:
    if (((unsigned)ld10761639 == 0xD)) {
        goto L_bb_647;
    } else {
        goto L_bb_639;
    }
L_bb_639:
    *(uint32_t *)((char*)&frame0 + 32) = ld10761639;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10774640 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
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
seh_cleanup1096:
            goto seh_cleanup1097;
seh_cleanup1097:
            ld10812848 = frame0.var_m8;
            if (((unsigned)frame0.var_m48 != 0)) {
                goto seh_cleanup1098;
            } else {
                goto seh_cleanup1100;
            }
seh_cleanup1098:
            goto seh_cleanup1099;
seh_cleanup1099:
            goto seh_cleanup_done1101;
seh_cleanup1100:
            frame0.var_m8 = (ld10812848 + 5);
            goto seh_cleanup1099;
seh_cleanup_done1101:;
        }
    }
L_bb_647:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10831641 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_648;
L_bb_648:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F0U);
    call10844642 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F0U));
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
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        *(uint32_t*)((char*)&frame0 + 28) = 0;
        frame0.var_mF8 = 0;
        frame0.var_mFC = -1073741675;
        ld10879643 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld10884644 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld10889645 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld10879643, ld10884644, (const uintptr_t *)(uintptr_t)(ld10889645));
        goto L_bb_649_seh_cont;
L_bb_649_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_650;
    } __except ((int32_t)sub_401530_seh_filter_4207869((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_652;
    }
L_bb_650:
    ld10914647 = frame0.var_m8;
    EAX_784_0651 = ld10914647;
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
        frame0.var_m4C = 1;
        ld10933648 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10933648 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_654;
L_bb_654:
        frame0.var_m4C = 0;
        neverd_seh_normal = 1;
        goto L_bb_658_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1102:
            goto seh_cleanup1103;
seh_cleanup1103:
            ld10988849 = frame0.var_m8;
            if (((unsigned)frame0.var_m4C != 0)) {
                goto seh_cleanup1104;
            } else {
                goto seh_cleanup1106;
            }
seh_cleanup1104:
            goto seh_cleanup1105;
seh_cleanup1105:
            goto seh_cleanup_done1107;
seh_cleanup1106:
            frame0.var_m8 = (ld10988849 + 5);
            goto seh_cleanup1105;
seh_cleanup_done1107:;
        }
    }
L_bb_658_normal:
    ld10988_normal649 = frame0.var_m8;
    if (((unsigned)frame0.var_m4C != 0)) {
        goto L_bb_654_finally_after;
    } else {
        goto L_bb_659_normal;
    }
L_bb_659_normal:
    frame0.var_m8 = (ld10988_normal649 + 5);
    goto L_bb_654_finally_after;
L_bb_654_finally_after:
    ld10958650 = frame0.var_m8;
    goto L_bb_655;
L_bb_655:
    EAX_784_0651 = ld10958650;
    goto L_bb_656;
L_bb_656:
    if (((unsigned)EAX_784_0651 == 9)) {
        goto L_bb_661;
    } else {
        goto L_bb_657;
    }
L_bb_657:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_784_0651;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10973652 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_662;
L_bb_661:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11007653 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_662;
L_bb_662:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7500U);
    call11020654 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7500U));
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
        frame0.var_m50 = 1;
        frame0.var_m8 = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_664;
L_bb_664:
        frame0.var_m50 = 0;
        neverd_seh_normal = 1;
        goto L_bb_667_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1109:
            goto seh_cleanup1110;
seh_cleanup1110:
            if (((unsigned)frame0.var_m50 != 0)) {
                goto seh_cleanup1111;
            } else {
                goto seh_cleanup1113;
            }
seh_cleanup1111:
            goto seh_cleanup1112;
seh_cleanup1112:
            goto seh_cleanup_done1120;
seh_cleanup1113:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            seh_inner_normal887 = 0;
            __try {
                frame0.var_m54 = 1;
                ld11102851 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld11102851 + 3);
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal887 = 1;
            } __finally {
                if (!seh_inner_normal887) {
seh_cleanup1122:
                    goto seh_cleanup1123;
seh_cleanup1123:
                    ld11133_nested850 = frame0.var_m8;
                    if (((unsigned)frame0.var_m54 != 0)) {
                        goto seh_cleanup1124;
                    } else {
                        goto seh_cleanup1126;
                    }
seh_cleanup1124:
                    goto seh_cleanup1125;
seh_cleanup1125:
                    goto seh_cleanup_done1127;
seh_cleanup1126:
                    frame0.var_m8 = (ld11133_nested850 + 5);
                    goto seh_cleanup1125;
seh_cleanup_done1127:;
                }
            }
            goto seh_cleanup1114;
seh_cleanup1114:
            frame0.var_m54 = 0;
            goto seh_cleanup1115;
seh_cleanup1115:
            ld11133_normal852 = frame0.var_m8;
            if (((unsigned)frame0.var_m54 != 0)) {
                goto seh_cleanup1116;
            } else {
                goto seh_cleanup1119;
            }
seh_cleanup1116:
            goto seh_cleanup1117;
seh_cleanup1117:
            goto seh_cleanup1118;
seh_cleanup1118:
            goto seh_cleanup1112;
seh_cleanup1119:
            frame0.var_m8 = (ld11133_normal852 + 5);
            goto seh_cleanup1117;
seh_cleanup_done1120:;
        }
    }
L_bb_667_normal:
    if (((unsigned)frame0.var_m50 != 0)) {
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
        frame0.var_m54 = 1;
        ld11102_normal655 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11102_normal655 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_670_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1130:
            goto seh_cleanup1131;
seh_cleanup1131:
            ld11133853 = frame0.var_m8;
            if (((unsigned)frame0.var_m54 != 0)) {
                goto seh_cleanup1132;
            } else {
                goto seh_cleanup1134;
            }
seh_cleanup1132:
            goto seh_cleanup1133;
seh_cleanup1133:
            goto seh_cleanup_done1135;
seh_cleanup1134:
            frame0.var_m8 = (ld11133853 + 5);
            goto seh_cleanup1133;
seh_cleanup_done1135:;
        }
    }
L_bb_670_normal:
    frame0.var_m54 = 0;
    goto L_bb_671_normal_normal;
L_bb_671_normal_normal:
    ld11133_normal_normal656 = frame0.var_m8;
    if (((unsigned)frame0.var_m54 != 0)) {
        goto L_bb_664_finally_after;
    } else {
        goto L_bb_672_normal_normal;
    }
L_bb_672_normal_normal:
    frame0.var_m8 = (ld11133_normal_normal656 + 5);
    goto L_bb_664_finally_after;
L_bb_664_finally_after:
    ld11061657 = frame0.var_m8;
    goto L_bb_665;
L_bb_665:
    if (((unsigned)ld11061657 == 9)) {
        goto L_bb_676;
    } else {
        goto L_bb_666;
    }
L_bb_666:
    *(uint32_t *)((char*)&frame0 + 32) = ld11061657;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11074658 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_677;
L_bb_676:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11158659 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_677;
L_bb_677:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7510U);
    call11171660 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7510U));
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call11184661 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7520U);
    call11197662 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7520U));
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
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        *(uint32_t*)((char*)&frame0 + 28) = 0;
        frame0.var_mF8 = 0;
        frame0.var_mFC = -1073741675;
        ld11232663 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld11237664 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld11242665 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld11232663, ld11237664, (const uintptr_t *)(uintptr_t)(ld11242665));
        goto L_bb_678_seh_cont;
L_bb_678_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_679;
    } __except ((int32_t)sub_401530_seh_filter_4208220((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_681;
    }
L_bb_679:
    ld11267667 = frame0.var_m8;
    EAX_817_0676 = ld11267667;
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
        ld11282668 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11282668 + 3);
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        *(uint32_t*)((char*)&frame0 + 28) = 0;
        frame0.var_mF8 = 0;
        frame0.var_mFC = -1073741675;
        ld11305669 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld11310670 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld11315671 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld11305669, ld11310670, (const uintptr_t *)(uintptr_t)(ld11315671));
        goto L_bb_682_seh_cont;
L_bb_682_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_683;
    } __except ((int32_t)sub_401530_seh_filter_4208269((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_685;
    }
L_bb_683:
    ld11340673 = frame0.var_m8;
    EAX_816_0675 = ld11340673;
    goto L_bb_686;
L_bb_685:
    add11354674 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    EAX_816_0675 = add11354674;
    goto L_bb_686;
L_bb_686:
    EAX_817_0676 = EAX_816_0675;
    goto L_bb_687;
L_bb_687:
    if (((unsigned)EAX_817_0676 == 9)) {
        goto L_bb_689;
    } else {
        goto L_bb_688;
    }
L_bb_688:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_817_0676;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11374677 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_690;
L_bb_689:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11387678 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_690;
L_bb_690:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7530U);
    call11400679 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7530U));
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
        ld11420680 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11420680 + 1);
        goto L_bb_696;
L_bb_696:
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        *(uint32_t*)((char*)&frame0 + 28) = 0;
        frame0.var_mF8 = 0;
        frame0.var_mFC = -1073741675;
        ld11444681 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld11449682 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld11454683 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld11444681, ld11449682, (const uintptr_t *)(uintptr_t)(ld11454683));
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
    ld11478685 = frame0.var_m8;
    EAX_829_0687 = ld11478685;
    goto L_bb_700;
L_bb_699:
    add11485686 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_829_0687 = add11485686;
    goto L_bb_700;
L_bb_700:
    if (((unsigned)EAX_829_0687 == 3)) {
        goto L_bb_702;
    } else {
        goto L_bb_701;
    }
L_bb_701:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_829_0687;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11505688 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_703;
L_bb_702:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11518689 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_703;
L_bb_703:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7540U);
    call11531690 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7540U));
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call11544691 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7550U);
    call11557692 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7550U));
    frame0.var_mFC = 0;
    frame0.var_m100 = 0;
    frame0.var_m104 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    ld11579693 = 0;
    for (unsigned image_byte924 = 0; image_byte924 < 4; ++image_byte924)
        ((uint8_t*)&ld11579693)[image_byte924] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte924];
    call11584694 = _controlfp_s(((char*)&frame0 + 244), 0, 0);
    frame0.var_m108 = 0x8001F;
    and11603695 = (*(uint32_t *)((char*)&frame0 + 244)) & -5;
    frame0.var_m10C = and11603695;
    frame0.var_m110 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11622696 = _controlfp_s(((char*)&frame0 + 244), and11603695, 0x8001F);
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_704;
L_bb_704:
    __try {
        memptr11641697 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 28))));
        *(uint64_t*)memptr11641697 = 0x7E444ECD0D33972B;
        call1165113898698 = sub_401010(0xD33972B, 0x7E444ECD);
        goto L_bb_704_seh_cont;
L_bb_704_seh_cont:
        x87_narrow699 = neverd_x87_narrow64((long double)call1165113898698);
        v700 = 0;
        { double bitcast_source925 = x87_narrow699;
            __builtin_memcpy(&v700, &bitcast_source925, 8);
        }
        *(uint64_t*)((char*)&frame0 + 116) = v700;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_705;
L_bb_705:
        __try {
            memptr11673701 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 28))));
            *(uint64_t*)memptr11673701 = 0x3FF0000000000000;
            call1168313899702 = sub_401010(0, 0x3FF00000);
            goto L_bb_705_seh_cont;
L_bb_705_seh_cont:
            x87_narrow11696703 = neverd_x87_narrow64((long double)call1168313899702);
            v704 = 0;
            { double bitcast_source926 = x87_narrow11696703;
                __builtin_memcpy(&v704, &bitcast_source926, 8);
            }
            *(uint64_t*)((char*)&frame0 + 116) = v704;
            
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
        ld11707705 = *((uint32_t volatile*)(&frame0.var_m8));
        add11709706 = ld11707705 + 3;
        frame0.var_m8 = add11709706;
        goto L_bb_708;
L_bb_708:
        ld11715707 = 0;
        for (unsigned image_byte927 = 0; image_byte927 < 4; ++image_byte927)
            ((uint8_t*)&ld11715707)[image_byte927] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte927];
        EDI_10_0708 = ld11715707;
        ESI_62_0709 = add11709706;
        goto L_bb_709;
L_seh_try_end_95_1:
        __try {
            EDI_10_0708 = ld11579693;
            ESI_62_0709 = 0;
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
    add11724710 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    goto L_bb_712;
L_bb_712:
    ld11730711 = 0;
    for (unsigned image_byte928 = 0; image_byte928 < 4; ++image_byte928)
        ((uint8_t*)&ld11730711)[image_byte928] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte928];
    EDI_12_0712 = ld11730711;
    ESI_65_0713 = add11724710;
    goto L_bb_713;
L_seh_try_end_94_2:
    __try {
        EDI_12_0712 = EDI_10_0708;
        ESI_65_0713 = ESI_62_0709;
        goto L_bb_713;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_711;
    }
L_bb_713:
    if (((unsigned)ESI_65_0713 == 1)) {
        goto L_bb_715;
    } else {
        goto L_bb_714;
    }
L_bb_714:
    *(uint32_t *)((char*)&frame0 + 32) = ESI_65_0713;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11745714 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_716;
L_bb_715:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11758715 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_716;
L_bb_716:
    *(uint32_t *)((char*)&frame0 + 32) = 0x8001F;
    ld11775716 = *(uint32_t *)((char*)&frame0 + 244);
    *(uint32_t *)((char*)&frame0 + 28) = ld11775716;
    frame0.var_mF8 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11793717 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t))(EDI_12_0712))((uint32_t)(uintptr_t)(((char*)&frame0 + 244)), ld11775716, 0x8001F);
    frame0.var_mFC = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7560U);
    call11806718 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7560U));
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
                *(uint32_t *)((char*)&frame0 + 32) = 0;
                *(uint32_t *)((char*)&frame0 + 28) = 0;
                frame0.var_mF8 = 0;
                frame0.var_mFC = -1073741675;
                ld11875862 = *(uint32_t *)((char*)&frame0 + 28);
                ld11880863 = *(uint32_t *)((char*)&frame0 + 32);
                RaiseException(-1073741675, frame0.var_mF8, ld11875862, (const uintptr_t *)(uintptr_t)(ld11880863));
            }
        }
L_bb_721_normal:
        ld11848_normal719 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11848_normal719 + 3);
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        *(uint32_t*)((char*)&frame0 + 28) = 0;
        frame0.var_mF8 = 0;
        frame0.var_mFC = -1073741675;
        ld11870_normal720 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld11875_normal721 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld11880_normal722 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld11870_normal720, ld11875_normal721, (const uintptr_t *)(uintptr_t)(ld11880_normal722));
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
    ld11841724 = frame0.var_m8;
    ESI_67_080 = ESI_65_0713;
    ESI_67_080_known81 = 1;
    EAX_863_0727 = ld11841724;
    goto L_bb_724;
L_bb_723:
    add11907726 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    ESI_67_080 = 0;
    ESI_67_080_known81 = 0;
    EAX_863_0727 = add11907726;
    goto L_bb_724;
L_bb_724:
    if (((unsigned)EAX_863_0727 == 10)) {
        goto L_bb_726;
    } else {
        goto L_bb_725;
    }
L_bb_725:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_863_0727;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11927728 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_727;
L_bb_726:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11940729 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_727;
L_bb_727:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7570U);
    call11953730 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7570U));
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
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            *(uint32_t*)((char*)&frame0 + 28) = 0;
            frame0.var_mF8 = 0;
            frame0.var_mFC = -1073741675;
            ld11987731 = *((uint32_t volatile*)(&frame0.var_mF8));
            ld11992732 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
            ld11997733 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            RaiseException(-1073741675, ld11987731, ld11992732, (const uintptr_t *)(uintptr_t)(ld11997733));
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
                *(uint32_t *)((char*)&frame0 + 32) = 0;
                *(uint32_t *)((char*)&frame0 + 28) = 0;
                frame0.var_mF8 = 0;
                frame0.var_mFC = -1073741675;
                ld12066865 = *(uint32_t *)((char*)&frame0 + 28);
                ld12071866 = *(uint32_t *)((char*)&frame0 + 32);
                RaiseException(-1073741675, frame0.var_mF8, ld12066865, (const uintptr_t *)(uintptr_t)(ld12071866));
            }
        }
L_bb_733_normal:
        ld12039_normal735 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12039_normal735 + 3);
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        *(uint32_t*)((char*)&frame0 + 28) = 0;
        frame0.var_mF8 = 0;
        frame0.var_mFC = -1073741675;
        ld12061_normal736 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld12066_normal737 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld12071_normal738 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld12061_normal736, ld12066_normal737, (const uintptr_t *)(uintptr_t)(ld12071_normal738));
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
    ld12032740 = frame0.var_m8;
    ESI_69_082 = ESI_67_080_known81 ? (ESI_67_080) : 0;
    ESI_69_082_known83 = ESI_67_080_known81;
    EAX_875_0743 = ld12032740;
    goto L_bb_736;
L_bb_735:
    add12098742 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    ESI_69_082 = 0;
    ESI_69_082_known83 = 0;
    EAX_875_0743 = add12098742;
    goto L_bb_736;
L_bb_736:
    if (((unsigned)EAX_875_0743 == 10)) {
        goto L_bb_738;
    } else {
        goto L_bb_737;
    }
L_bb_737:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_875_0743;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12118744 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_739;
L_bb_738:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12131745 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_739;
L_bb_739:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7580U);
    call12144746 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7580U));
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
                ld12199868 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12210869 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18))) = (ld12210869 + ld12199868);
                frame0.var_m8 += 13;
            }
        }
L_bb_743_normal:
        ld12183_normal747 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12183_normal747 + 3);
        ld12195_normal748 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12199_normal749 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12195_normal748))));
        ld12205_normal750 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12210_normal751 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12205_normal750))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld12205_normal750)) = (ld12210_normal751 + ld12199_normal749);
        ld12221_normal752 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12221_normal752 + 0xD);
        goto L_bb_742_finally_after;
L_bb_742_finally_after:
        ld12177753 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12235754 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_746;
L_bb_746:
    ld12246755 = frame0.var_m18;
    ESI_72_084 = ld12246755;
    ESI_72_084_known85 = 1;
    EAX_892_0756 = add12235754;
    goto L_bb_747;
L_seh_try_end_100_3:
    __try {
        ESI_72_084 = ESI_69_082_known83 ? (ESI_69_082) : 0;
        ESI_72_084_known85 = ESI_69_082_known83;
        EAX_892_0756 = ld12177753;
        goto L_bb_747;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_745;
    }
L_bb_747:
    if (((unsigned)EAX_892_0756 == 10)) {
        goto L_bb_749;
    } else {
        goto L_bb_748;
    }
L_bb_748:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_892_0756;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12261757 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_750;
L_bb_749:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12274758 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_750;
L_bb_750:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7590U);
    call12287759 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7590U));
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
            ld12311760 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12315761 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12311760))));
            zext1231686 = ESI_72_084_known85 ? ((uint64_t)((uint32_t)(ESI_72_084))) : 0;
            zext1231686_known87 = ESI_72_084_known85;
            ld12319762 = *((uint32_t volatile*)((void*)zext1231686));
            zext1232288 = ESI_72_084_known85 ? ((uint64_t)((uint32_t)(ESI_72_084))) : 0;
            zext1232288_known89 = ESI_72_084_known85;
            *(uint32_t*)(void*)zext1232288 = (ld12319762 + ld12315761);
            ld12330763 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld12330763 + 0xD);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_754_normal;
        } __finally {
            if (!neverd_seh_normal) {
                ld12357870 = frame0.var_m18;
                frame0.var_m8 += 3;
                ld12379871 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12384872 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12357870)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12357870))) = (ld12384872 + ld12379871);
                frame0.var_m8 += 13;
            }
        }
L_bb_754_normal:
        ld12363_normal764 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12363_normal764 + 3);
        ld12375_normal765 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12379_normal766 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12375_normal765))));
        zext12381_normal90 = ESI_72_084_known85 ? ((uint64_t)((uint32_t)(ESI_72_084))) : 0;
        zext12381_normal90_known91 = ESI_72_084_known85;
        ld12384_normal767 = *((uint32_t volatile*)((void*)zext12381_normal90));
        zext12387_normal92 = ESI_72_084_known85 ? ((uint64_t)((uint32_t)(ESI_72_084))) : 0;
        zext12387_normal92_known93 = ESI_72_084_known85;
        *(uint32_t*)(void*)zext12387_normal92 = (ld12384_normal767 + ld12379_normal766);
        ld12395_normal768 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12395_normal768 + 0xD);
        goto L_bb_753_finally_after;
L_bb_753_finally_after:
        ld12351769 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12409770 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_757;
L_bb_757:
    ld12420771 = frame0.var_m18;
    ESI_75_094 = ld12420771;
    ESI_75_094_known95 = 1;
    EAX_912_0772 = add12409770;
    goto L_bb_758;
L_seh_try_end_102_3:
    __try {
        ESI_75_094 = ESI_72_084_known85 ? (ESI_72_084) : 0;
        ESI_75_094_known95 = ESI_72_084_known85;
        EAX_912_0772 = ld12351769;
        goto L_bb_758;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_756;
    }
L_bb_758:
    if (((unsigned)EAX_912_0772 == 10)) {
        goto L_bb_760;
    } else {
        goto L_bb_759;
    }
L_bb_759:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_912_0772;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12435773 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_761;
L_bb_760:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12448774 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_761;
L_bb_761:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A0U);
    call12461775 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A0U));
    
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
            ld12477776 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12481777 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12477776))));
            zext1248296 = ESI_75_094_known95 ? ((uint64_t)((uint32_t)(ESI_75_094))) : 0;
            zext1248296_known97 = ESI_75_094_known95;
            ld12485778 = *((uint32_t volatile*)((void*)zext1248296));
            zext1248998 = ESI_75_094_known95 ? ((uint64_t)((uint32_t)(ESI_75_094))) : 0;
            zext1248998_known99 = ESI_75_094_known95;
            *(uint32_t*)(void*)zext1248998 = (ld12485778 + ld12481777);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_766_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1148:
                goto seh_cleanup1149;
seh_cleanup1149:
                ld12514874 = frame0.var_m18;
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal888 = 0;
                __try {
                    frame0.var_m8 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal888 = 1;
                } __finally {
                    if (!seh_inner_normal888) {
seh_cleanup1157:
                        goto seh_cleanup1158;
seh_cleanup1158:
                        ld12573_nested873 = frame0.var_m8;
                        if (((unsigned)ld12573_nested873 == 0)) {
                            goto seh_cleanup1159;
                        } else {
                            goto seh_cleanup1161;
                        }
seh_cleanup1159:
                        goto seh_cleanup1160;
seh_cleanup1160:
                        goto seh_cleanup_done1162;
seh_cleanup1161:
                        frame0.var_m8 = (ld12573_nested873 + 1);
                        goto seh_cleanup1160;
seh_cleanup_done1162:;
                    }
                }
                goto seh_cleanup1150;
seh_cleanup1150:
                goto seh_cleanup1151;
seh_cleanup1151:
                ld12573_normal877 = frame0.var_m8;
                if (((unsigned)ld12573_normal877 == 0)) {
                    goto seh_cleanup1152;
                } else {
                    goto seh_cleanup1155;
                }
seh_cleanup1152:
                goto seh_cleanup1153;
seh_cleanup1153:
                goto seh_cleanup1154;
seh_cleanup1154:
                frame0.var_m8 += 1;
                ld12549875 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12554876 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12514874)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12514874))) = (ld12554876 + ld12549875);
                goto seh_cleanup_done1156;
seh_cleanup1155:
                frame0.var_m8 = (ld12573_normal877 + 1);
                goto seh_cleanup1153;
seh_cleanup_done1156:;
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
seh_cleanup1165:
                goto seh_cleanup1166;
seh_cleanup1166:
                ld12573878 = frame0.var_m8;
                if (((unsigned)ld12573878 == 0)) {
                    goto seh_cleanup1167;
                } else {
                    goto seh_cleanup1169;
                }
seh_cleanup1167:
                goto seh_cleanup1168;
seh_cleanup1168:
                goto seh_cleanup_done1170;
seh_cleanup1169:
                frame0.var_m8 = (ld12573878 + 1);
                goto seh_cleanup1168;
seh_cleanup_done1170:;
            }
        }
L_bb_768_finally_after_normal:
        ld12533_normal779 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12533_normal779 + 1);
        ld12545_normal780 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12549_normal781 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12545_normal780))));
        zext12551_normal100 = ESI_75_094_known95 ? ((uint64_t)((uint32_t)(ESI_75_094))) : 0;
        zext12551_normal100_known101 = ESI_75_094_known95;
        ld12554_normal782 = *((uint32_t volatile*)((void*)zext12551_normal100));
        zext12558_normal102 = ESI_75_094_known95 ? ((uint64_t)((uint32_t)(ESI_75_094))) : 0;
        zext12558_normal102_known103 = ESI_75_094_known95;
        *(uint32_t*)(void*)zext12558_normal102 = (ld12554_normal782 + ld12549_normal781);
        goto L_bb_764_finally_after;
L_bb_769_normal_normal:
        ld12567_normal_normal783 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12573_normal_normal784 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12573_normal_normal784 == 0)) {
            goto L_bb_768_finally_after_normal;
        } else {
            goto L_bb_770_normal_normal;
        }
L_bb_770_normal_normal:
        frame0.var_m8 = (ld12573_normal_normal784 + 1);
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
    ld12507785 = frame0.var_m8;
    EAX_933_0787 = ld12507785;
    goto L_bb_774;
L_bb_773:
    add12594786 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_933_0787 = add12594786;
    goto L_bb_774;
L_bb_774:
    if (((unsigned)EAX_933_0787 == 2)) {
        goto L_bb_776;
    } else {
        goto L_bb_775;
    }
L_bb_775:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_933_0787;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12614788 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_777;
L_bb_776:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12627789 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_777;
L_bb_777:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B0U);
    call12640790 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B0U));
    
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
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            *(uint32_t*)((char*)&frame0 + 28) = 0;
            frame0.var_mF8 = 0;
            frame0.var_mFC = -1073741675;
            ld12667791 = *((uint32_t volatile*)(&frame0.var_mF8));
            ld12672792 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
            ld12677793 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            RaiseException(-1073741675, ld12667791, ld12672792, (const uintptr_t *)(uintptr_t)(ld12677793));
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
seh_cleanup1171:
                goto seh_cleanup1172;
seh_cleanup1172:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal889 = 0;
                __try {
                    frame0.var_m8 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal889 = 1;
                } __finally {
                    if (!seh_inner_normal889) {
seh_cleanup1181:
                        goto seh_cleanup1182;
seh_cleanup1182:
                        ld12788_nested879 = frame0.var_m8;
                        if (((unsigned)ld12788_nested879 == 0)) {
                            goto seh_cleanup1183;
                        } else {
                            goto seh_cleanup1185;
                        }
seh_cleanup1183:
                        goto seh_cleanup1184;
seh_cleanup1184:
                        goto seh_cleanup_done1186;
seh_cleanup1185:
                        frame0.var_m8 = (ld12788_nested879 + 1);
                        goto seh_cleanup1184;
seh_cleanup_done1186:;
                    }
                }
                goto seh_cleanup1173;
seh_cleanup1173:
                goto seh_cleanup1174;
seh_cleanup1174:
                ld12788_normal883 = frame0.var_m8;
                if (((unsigned)ld12788_normal883 == 0)) {
                    goto seh_cleanup1175;
                } else {
                    goto seh_cleanup1179;
                }
seh_cleanup1175:
                goto seh_cleanup1176;
seh_cleanup1176:
                goto seh_cleanup1177;
seh_cleanup1177:
                frame0.var_m8 += 1;
                *(uint32_t *)((char*)&frame0 + 32) = 0;
                *(uint32_t *)((char*)&frame0 + 28) = 0;
                frame0.var_mF8 = 0;
                frame0.var_mFC = -1073741675;
                ld12758880 = *(uint32_t *)((char*)&frame0 + 28);
                ld12763881 = *(uint32_t *)((char*)&frame0 + 32);
                RaiseException(-1073741675, frame0.var_mF8, ld12758880, (const uintptr_t *)(uintptr_t)(ld12763881));
                goto seh_cleanup1178;
seh_cleanup1178:
                goto seh_cleanup_done1180;
seh_cleanup1179:
                frame0.var_m8 = (ld12788_normal883 + 1);
                goto seh_cleanup1176;
seh_cleanup_done1180:;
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
seh_cleanup1189:
                goto seh_cleanup1190;
seh_cleanup1190:
                ld12788884 = frame0.var_m8;
                if (((unsigned)ld12788884 == 0)) {
                    goto seh_cleanup1191;
                } else {
                    goto seh_cleanup1193;
                }
seh_cleanup1191:
                goto seh_cleanup1192;
seh_cleanup1192:
                goto seh_cleanup_done1194;
seh_cleanup1193:
                frame0.var_m8 = (ld12788884 + 1);
                goto seh_cleanup1192;
seh_cleanup_done1194:;
            }
        }
L_bb_785_finally_after_normal:
        ld12731_normal795 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12731_normal795 + 1);
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        *(uint32_t*)((char*)&frame0 + 28) = 0;
        frame0.var_mF8 = 0;
        frame0.var_mFC = -1073741675;
        ld12753_normal796 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld12758_normal797 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld12763_normal798 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld12753_normal796, ld12758_normal797, (const uintptr_t *)(uintptr_t)(ld12763_normal798));
        goto L_bb_781;
L_bb_786_normal_normal:
        ld12788_normal_normal800 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12788_normal_normal800 == 0)) {
            goto L_bb_785_finally_after_normal;
        } else {
            goto L_bb_787_normal_normal;
        }
L_bb_787_normal_normal:
        frame0.var_m8 = (ld12788_normal_normal800 + 1);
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
    ld12711801 = frame0.var_m8;
    EAX_952_0803 = ld12711801;
    goto L_bb_791;
L_bb_790:
    add12809802 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_952_0803 = add12809802;
    goto L_bb_791;
L_bb_791:
    if (((unsigned)EAX_952_0803 == 2)) {
        goto L_bb_793;
    } else {
        goto L_bb_792;
    }
L_bb_792:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_952_0803;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12829804 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_794;
L_bb_793:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12842805 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_794;
L_bb_794:
    call12853806 = sub_404860();
    call12863807 = sub_404D00();
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75C0U);
    call12875808 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75C0U));
    goto L_bb_795;
L_bb_795:
    return 0;
L_bb_796:
    ld12916809 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C)))) = (ld12916809 + 1);
    *(uint32_t *)((char*)&frame0 + 32) = 1;
    add12927810 = EBP_57_0248 + -104;
    *(uint32_t *)((char*)&frame0 + 28) = add12927810;
    _longjmpex((int32_t *)(uintptr_t)(add12927810), 1);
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
        ld12942811 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C))) = (ld12942811 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_800_normal;
    } __finally {
        if (!neverd_seh_normal) {
            ld12965831 = frame0.var_m8;
            frame0.var_m8 = (ld12965831 + 1);
            *(uint32_t *)((char*)&frame0 + 32) = 1;
            *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
            __builtin_unreachable();
        }
    }
L_bb_800_normal:
    ld12965_normal812 = frame0.var_m8;
    goto L_bb_801_normal;
L_bb_801_normal:
    frame0.var_m8 = (ld12965_normal812 + 1);
    *(uint32_t *)((char*)&frame0 + 32) = 1;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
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
            ld13007813 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C)))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0248 + 0x6C))) = (ld13007813 + 1);
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            *(uint32_t*)((char*)&frame0 + 28) = 0;
            frame0.var_mF8 = 0;
            frame0.var_mFC = -1073741675;
            ld13029814 = *((uint32_t volatile*)(&frame0.var_mF8));
            memptr13033815 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 28));
            ld13034816 = *((uint32_t volatile*)(memptr13033815));
            memptr13038817 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 32));
            ld13039818 = *((uint32_t volatile*)(memptr13038817));
            RaiseException(-1073741675, ld13029814, ld13034816, (const uintptr_t *)(uintptr_t)(ld13039818));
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
                *(uint32_t *)((char*)&frame0 + 32) = 1;
                *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
                __builtin_unreachable();
            }
        }
L_bb_807_normal:
        ld13075_normal820 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld13075_normal820 + 1);
        *(uint32_t*)((char*)&frame0 + 32) = 1;
        *(uint32_t*)((char*)&frame0 + 28) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
        _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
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
                ld13126821 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld13126821 + 1);
                *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(&frame0.var_m8);
                *(uint32_t*)((char*)&frame0 + 28) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                sub_4011D0((uint32_t)(uintptr_t)(((char*)&frame0 + 52)), (uint32_t)(uintptr_t)(&frame0.var_m8));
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
    EBP_201_0823 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_933_0824 = (uint32_t)(uintptr_t)(((char*)&frame0 + 28));
    goto L_bb_815;
L_seh_try_begin_39_1:
    EBP_201_0823 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_933_0824 = (uint32_t)(uintptr_t)(((char*)&frame0 + 36));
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
                    ld13168825 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_201_0823 + 0x6C)))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_201_0823 + 0x6C))) = (ld13168825 + 1);
                    add13176826 = EBP_201_0823 + 0x6C;
                    sub13178827 = ESP_933_0824 - 4;
                    *(uint32_t*)(void*)sub13178827 = add13176826;
                    add13182828 = EBP_201_0823 + -104;
                    *(uint32_t*)(void*)(sub13178827 - 4) = add13182828;
                    call1319513908829 = sub_4011D0(add13182828, add13176826);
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
                    ld13221886 = frame0.var_m8;
                    frame0.var_m8 = (ld13221886 + 1);
                    *(uint32_t *)((char*)&frame0 + 32) = 1;
                    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_821_normal:
            neverd_seh_normal = 0;
            frame0.var_m8 = (call1319513908829 + 1);
            *(uint32_t*)((char*)&frame0 + 32) = 1;
            *(uint32_t*)((char*)&frame0 + 28) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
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

uint32_t sub_403DC0(uint32_t arg0) { if(!arg0)ExitProcess(49);
 int r=printf("%s",(const char*)arg0);fflush(0);return r;}

uint32_t sub_403DE0() {
    uint32_t call0;

    call0 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75E8U));
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403E00, 0x403EB7) */
void sub_403E00(uint32_t arg0, uint32_t arg1) {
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
    } __except ((int32_t)sub_403E00_seh_filter_4210299((void *)GetExceptionInformation(), &arg0_filter14, &frame0)) {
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
 * code=[0x403EC0, 0x403F71) */
void sub_403EC0(uint32_t arg0, uint32_t arg1) {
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
                sub_403DE0();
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
        sub_403DE0();
        goto L_bb_15;
L_bb_8_normal:
        ld122_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld122_normal8 + 1);
        goto L_bb_15;
    } __except ((int32_t)sub_403EC0_seh_filter_4210495((void *)GetExceptionInformation(), &arg0_filter13, &frame0)) {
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
 * code=[0x403F80, 0x404091) */
void sub_403F80(uint32_t arg0, uint32_t arg1) {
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
    } __except ((int32_t)sub_403F80_seh_filter_4210780((void *)GetExceptionInformation(), &arg0_filter30, &frame0)) {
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
 * code=[0x4040A0, 0x4041B3) */
void sub_4040A0(uint32_t arg0, uint32_t arg1) {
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
                sub_403DE0();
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
        sub_403DE0();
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
        sub_403DE0();
        goto L_bb_12;
L_bb_18_local_unwind:
        ld250_local_unwind16 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld250_local_unwind16 + 1);
        goto L_bb_12;
    } __except ((int32_t)sub_4040A0_seh_filter_4211073((void *)GetExceptionInformation(), &arg0_filter25, &frame0)) {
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
 * code=[0x4041C0, 0x4042AC) */
void sub_4041C0(uint32_t arg0, uint32_t arg1) {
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
    } __except ((int32_t)sub_4041C0_seh_filter_4211318((void *)GetExceptionInformation(), &arg0_filter22, &frame0)) {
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
 * code=[0x4042B0, 0x40439D) */
void sub_4042B0(uint32_t arg0, uint32_t arg1) {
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
                sub_403DE0();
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
        sub_403DE0();
        goto L_bb_22;
L_bb_15_normal:
        ld197_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld197_normal11 + 1);
        goto L_bb_22;
    } __except ((int32_t)sub_4042B0_seh_filter_4211563((void *)GetExceptionInformation(), &arg0_filter20, &frame0)) {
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
 * code=[0x4043A0, 0x4044C2) */
void sub_4043A0(uint32_t arg0, uint32_t arg1) {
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
            } __except ((int32_t)sub_4043A0_seh_filter_4211769((void *)GetExceptionInformation(), &arg0_filter25, &frame0)) {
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
    } __except ((int32_t)sub_4043A0_seh_filter_4211852((void *)GetExceptionInformation(), &arg0_filter30524, &frame0)) {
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
 * code=[0x4044D0, 0x4045F3) */
void sub_4044D0(uint32_t arg0, uint32_t arg1) {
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
            } __except ((int32_t)sub_4044D0_seh_filter_4212073((void *)GetExceptionInformation(), &arg0_filter24, &frame0)) {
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
                sub_403DE0();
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
        sub_403DE0();
        goto L_bb_27;
L_bb_20_normal:
        ld255_normal13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld255_normal13 + 1);
        goto L_bb_27;
    } __except ((int32_t)sub_4044D0_seh_filter_4212161((void *)GetExceptionInformation(), &arg0_filter31123, &frame0)) {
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
 * code=[0x404600, 0x404721) */
void sub_404600(uint32_t arg0, uint32_t arg1) {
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
            } __except ((int32_t)sub_404600_seh_filter_4212377((void *)GetExceptionInformation(), &arg0_filter25, &frame0)) {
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
    } __except ((int32_t)sub_404600_seh_filter_4212463((void *)GetExceptionInformation(), &arg0_filter30424, &frame0)) {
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
 * code=[0x404730, 0x404853) */
void sub_404730(uint32_t arg0, uint32_t arg1) {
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
                        sub_403DE0();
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
                sub_403DE0();
                goto L_bb_9_normal_seh_cont;
L_bb_9_normal_seh_cont:
                ld187_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld187_normal9 + 1);
                goto L_bb_16;
L_bb_10_normal:
                ld195_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld195_normal10 + 10);
                goto L_bb_16;
            } __except ((int32_t)sub_404730_seh_filter_4212686((void *)GetExceptionInformation(), &arg0_filter26, &frame0)) {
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
    } __except ((int32_t)sub_404730_seh_filter_4212769((void *)GetExceptionInformation(), &arg0_filter32325, &frame0)) {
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
 * code=[0x404860, 0x404CF7) */
uint32_t sub_404860() {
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU);
    call0 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    frame0.var_m20 = 0;
    goto L_bb_2;
L_bb_2:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403E00((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_5;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_4;
    }
L_bb_4:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call3912 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_9;
L_bb_8:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_9;
L_bb_9:
    call4205 = sub_403DC0(_sink4);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7624U);
    call4276 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7624U));
    frame0.var_m20 = 0;
    goto L_bb_10;
L_bb_10:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403EC0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_14;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_12;
    }
L_bb_12:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call4568 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink7810 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_17;
L_bb_16:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink7810 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_17;
L_bb_17:
    call48711 = sub_403DC0(_sink7810);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7634U);
    call49412 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7634U));
    frame0.var_m20 = 0;
    goto L_bb_18;
L_bb_18:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403F80((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_22;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_20;
    }
L_bb_20:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call52314 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink7916 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_25;
L_bb_24:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink7916 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_25;
L_bb_25:
    call55417 = sub_403DC0(_sink7916);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7644U);
    call56118 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7644U));
    frame0.var_m20 = 0;
    goto L_bb_26;
L_bb_26:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_4040A0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_30;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_28;
    }
L_bb_28:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call59020 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink8022 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_33;
L_bb_32:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink8022 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_33;
L_bb_33:
    call62123 = sub_403DC0(_sink8022);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7654U);
    call62824 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7654U));
    frame0.var_m20 = 0;
    goto L_bb_34;
L_bb_34:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_4041C0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_38;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_36;
    }
L_bb_36:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call65726 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink8128 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_41;
L_bb_40:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink8128 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_41;
L_bb_41:
    call68829 = sub_403DC0(_sink8128);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7664U);
    call69530 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7664U));
    frame0.var_m20 = 0;
    goto L_bb_42;
L_bb_42:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_4042B0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_46;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_44;
    }
L_bb_44:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call72432 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink8234 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_49;
L_bb_48:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink8234 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_49;
L_bb_49:
    call75535 = sub_403DC0(_sink8234);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7674U);
    call76236 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7674U));
    frame0.var_m20 = 0;
    goto L_bb_50;
L_bb_50:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_4043A0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_54;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_52;
    }
L_bb_52:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call79138 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink8340 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_57;
L_bb_56:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink8340 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_57;
L_bb_57:
    call82241 = sub_403DC0(_sink8340);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7684U);
    call82942 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7684U));
    frame0.var_m20 = 0;
    goto L_bb_58;
L_bb_58:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_4044D0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_62;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_60;
    }
L_bb_60:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call85844 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink8446 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_65;
L_bb_64:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink8446 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_65;
L_bb_65:
    call88947 = sub_403DC0(_sink8446);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7694U);
    call89648 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7694U));
    frame0.var_m20 = 0;
    goto L_bb_66;
L_bb_66:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404600((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_70;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_68;
    }
L_bb_68:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call92550 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink8552 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_73;
L_bb_72:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink8552 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_73;
L_bb_73:
    call95653 = sub_403DC0(_sink8552);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76A4U);
    call96354 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76A4U));
    frame0.var_m20 = 0;
    goto L_bb_74;
L_bb_74:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404730((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_78;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_76;
    }
L_bb_76:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call99256 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink8658 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_common_ret;
L_common_ret:
    call104859 = sub_403DC0(_sink8658);
    return call104859;
L_bb_81:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink8658 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_common_ret;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404D00, 0x404F90) */
uint32_t sub_404D00() {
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E0U);
    call7 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E0U));
    *(uint32_t *)&frame0.var_m20 = 0;
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404F90((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
L_bb_2_seh_cont:
    } __except ((int32_t)sub_404D00_seh_filter_4214120((void *)GetExceptionInformation(), &frame0.var_m70)) {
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
    sel0 = ((unsigned)ECX_6_011 == 3) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m34 = sel0;
    call31412 = sub_403DC0(sel0);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x770CU);
    call32013 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x770CU));
    call32314 = sub_405050();
    sel3291 = ((unsigned)call32314 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m3C = sel3291;
    call33715 = sub_403DC0(sel3291);
    frame0.var_m40 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x771CU);
    call34316 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x771CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m44 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405130((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel3732 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 1) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m48 = sel3732;
    call38118 = sub_403DC0(sel3732);
    frame0.var_m4C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x772CU);
    call38719 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x772CU));
    *(uint32_t *)&frame0.var_m20 = 1;
    frame0.var_m50 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call40520 = sub_4058B0((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel4193 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m54 = sel4193;
    call42721 = sub_403DC0(sel4193);
    frame0.var_m58 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x773CU);
    call43322 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x773CU));
    call43623 = sub_4051C0();
    sel4434 = ((unsigned)call43623 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m5C = sel4434;
    call45124 = sub_403DC0(sel4434);
    frame0.var_m60 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x774CU);
    call45725 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x774CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m64 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4052C0((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel4895 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 2) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m68 = sel4895;
    call49727 = sub_403DC0(sel4895);
    frame0.var_m6C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x775CU);
    call50328 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x775CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m70 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call52129 = sub_405390((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel5376 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 7) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m34 = sel5376;
    call54430 = sub_403DC0(sel5376);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU);
    call55031 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405520((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld57833 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld57833 == 4) {
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
        _sink34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    } else {
        frame0.var_m34 = ld57833;
        frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
        _sink34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
    }
    call59735 = sub_403DC0(_sink34);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7788U);
    call60336 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7788U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call60937 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7798U);
    call61538 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7798U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m40 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405650((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld64340 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld64340 == 6) {
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
        _sink6341 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    } else {
        frame0.var_m34 = ld64340;
        frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
        _sink6341 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
    }
    call66342 = sub_403DC0(_sink6341);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A8U);
    call66943 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A8U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call67544 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77B8U);
    call68145 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77B8U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m40 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call69946 = sub_4059D0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld70947 = *(uint32_t *)&frame0.var_m20;
    if (!(ld70947)) {
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
        _sink6448 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    } else {
        frame0.var_m34 = ld70947;
        frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
        _sink6448 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
    }
    call75549 = sub_403DC0(_sink6448);
    return call75549;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404F90, 0x40504B) */
void sub_404F90(uint32_t arg0, uint32_t arg1) {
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
                    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76B4U);
                    sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76B4U));
                    ld908 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld908 + 1);
                }
            }
L_bb_7_normal:
            neverd_seh_normal = 0;
            frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76B4U);
            sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76B4U));
            goto L_bb_7_normal_seh_cont;
L_bb_7_normal_seh_cont:
            ld90_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld90_normal4 + 1);
            neverd_seh_normal = 1;
            goto L_bb_8_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C4U);
                sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C4U));
            }
        }
L_bb_8_normal:
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C4U);
        sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C4U));
        goto L_bb_13;
    } __except ((int32_t)sub_404F90_seh_filter_4214810((void *)GetExceptionInformation(), &arg0_filter9, &frame0.var_m30)) {
        goto L_bb_13;
    }
L_bb_13:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405050, 0x40512D) */
uint32_t sub_405050() {
    uint32_t EAX_6_00;
    uint32_t common_ret_op1;
    uint32_t ld1002;
    uint32_t EAX_6_0_be3;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    { uint32_t image_bits4 = 1;
        for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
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
                        ((volatile uint8_t*)(unk_400000 + 37872))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
                }
            }
        }
L_bb_13_local_unwind:
        neverd_seh_normal = 0;
        { uint32_t image_bits6 = 0;
            for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
                ((volatile uint8_t*)(unk_400000 + 37872))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
        }
        common_ret_op1 = 1;
        neverd_seh_normal = 1;
        goto L_common_ret;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits17 = 10;
                for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
            }
        }
    }
L_common_ret:
    { uint32_t image_bits8 = 10;
        for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
    }
    return common_ret_op1;
L_bb_13_local_unwind138:
    neverd_seh_normal = 0;
    __try {
        { uint32_t image_bits10 = 0;
            for (unsigned image_byte11 = 0; image_byte11 < 4; ++image_byte11)
                ((volatile uint8_t*)(unk_400000 + 37872))[image_byte11] = ((const uint8_t*)&image_bits10)[image_byte11];
        }
        ld1002 = 0;
        for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
            ((uint8_t*)&ld1002)[image_byte12] = ((volatile uint8_t*)(unk_400000 + 37872))[image_byte12];
        EAX_6_0_be3 = ld1002;
        neverd_seh_normal = 1;
        goto L_bb_2_backedge;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits19 = 10;
                for (unsigned image_byte20 = 0; image_byte20 < 4; ++image_byte20)
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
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
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
            }
        }
    }
L_bb_13_normal:
    neverd_seh_normal = 0;
    __try {
        { uint32_t image_bits13 = 0;
            for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
                ((volatile uint8_t*)(unk_400000 + 37872))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
        }
        EAX_6_0_be3 = 0;
        neverd_seh_normal = 1;
        goto L_bb_2_backedge;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits23 = 10;
                for (unsigned image_byte24 = 0; image_byte24 < 4; ++image_byte24)
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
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
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte26] = ((const uint8_t*)&image_bits25)[image_byte26];
            }
        }
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405130, 0x4051B6) */
void sub_405130(uint32_t arg0) {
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
 * code=[0x4051C0, 0x4052B2) */
uint32_t sub_4051C0() {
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
            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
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
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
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
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
                    }
                }
            }
L_bb_14_local_unwind:
            neverd_seh_normal = 0;
            { uint32_t image_bits6 = 0;
                for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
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
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
            }
        }
    }
L_common_ret:
    { uint32_t image_bits8 = 10;
        for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
    }
    return common_ret_op1;
L_bb_14_local_unwind146:
    neverd_seh_normal = 0;
    __try {
        __try {
            { uint32_t image_bits10 = 0;
                for (unsigned image_byte11 = 0; image_byte11 < 4; ++image_byte11)
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte11] = ((const uint8_t*)&image_bits10)[image_byte11];
            }
            ld1032 = 0;
            for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
                ((uint8_t*)&ld1032)[image_byte12] = ((volatile uint8_t*)(unk_400000 + 37872))[image_byte12];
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
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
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
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
            }
        }
    }
L_bb_14_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            { uint32_t image_bits13 = 0;
                for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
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
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte26] = ((const uint8_t*)&image_bits25)[image_byte26];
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
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte28] = ((const uint8_t*)&image_bits27)[image_byte28];
            }
        }
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4052C0, 0x405386) */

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
void sub_4052C0(uint32_t arg0) {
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
 * code=[0x405390, 0x405518) */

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
uint32_t sub_405390(uint32_t arg0) {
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
            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte47] = ((const uint8_t*)&image_bits46)[image_byte47];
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
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte61] = ((const uint8_t*)&image_bits60)[image_byte61];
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
                                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte63] = ((const uint8_t*)&image_bits62)[image_byte63];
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
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte49] = ((const uint8_t*)&image_bits48)[image_byte49];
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
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte65] = ((const uint8_t*)&image_bits64)[image_byte65];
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
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte51] = ((const uint8_t*)&image_bits50)[image_byte51];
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
                            ((uint8_t*)&ld17117)[image_byte52] = ((volatile uint8_t*)(unk_400000 + 37872))[image_byte52];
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
                                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte67] = ((const uint8_t*)&image_bits66)[image_byte67];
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
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte54] = ((const uint8_t*)&image_bits53)[image_byte54];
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
                    ((uint8_t*)&ld18022)[image_byte55] = ((volatile uint8_t*)(unk_400000 + 37872))[image_byte55];
                EAX_6_03 = ld18022;
                neverd_seh_normal = 1;
                goto L_bb_5;
L_bb_24_normal:
                neverd_seh_normal = 0;
                __try {
                    ld192_normal23 = *((uint32_t volatile*)(&var_m20));
                    { uint32_t image_bits56 = 0;
                        for (unsigned image_byte57 = 0; image_byte57 < 4; ++image_byte57)
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte57] = ((const uint8_t*)&image_bits56)[image_byte57];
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
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte69] = ((const uint8_t*)&image_bits68)[image_byte69];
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
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte71] = ((const uint8_t*)&image_bits70)[image_byte71];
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
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte59] = ((const uint8_t*)&image_bits58)[image_byte59];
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
 * code=[0x405520, 0x405641) */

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
void sub_405520(uint32_t arg0) {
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
 * code=[0x405650, 0x4057B1) */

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
void sub_405650(uint32_t arg0) {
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
                                } __except ((int32_t)sub_405650_seh_filter_4216560((void *)GetExceptionInformation(), &arg0_filter9, &frame0)) {
                                    neverd_seh_normal = 1;
                                    goto L_bb_39;
                                }
                            } __except ((int32_t)sub_405650_seh_filter_4216592((void *)GetExceptionInformation(), &arg0_filter1898, &frame0)) {
                                goto L_bb_21;
                            }
L_bb_21:
                            ld1121 = *((uint32_t volatile*)(&frame0.var_m20));
                            memptr1162 = (void*)ld1121;
                            ld1173 = __neverd_seh_load32((uint32_t volatile*)(memptr1162));
                            *(uint32_t*)memptr1162 = (ld1173 + 2);
                            neverd_seh_normal = 1;
                            goto L_bb_39;
                        } __except ((int32_t)sub_405650_seh_filter_4216625((void *)GetExceptionInformation(), &arg0_filter1907, &frame0)) {
                            neverd_seh_normal = 1;
                            goto L_bb_39;
                        }
                    } __except ((int32_t)sub_405650_seh_filter_4216645((void *)GetExceptionInformation(), &arg0_filter1916, &frame0)) {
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

uint32_t sub_4057C0(uint32_t arg0, uint32_t arg1);

void sub_4057E0();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-cxx-funcinfo, status=complete, personality=__CxxFrameHandler3
 * code=[0x4057F0, 0x4058B0)
 * cxx.format=fh3, states=2, try_blocks=0, ip_states=0
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x406820
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x406828
 */
uint32_t sub_4057F0();

void sub_405890();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4058B0, 0x405A1E) */
uint32_t sub_4058B0(uint32_t arg0) {extern void Test82(long *); Test82((long *)arg0);return 0;}

uint32_t sub_4059D0(uint32_t arg0) {extern void Test90(long *); Test90((long *)arg0);return 0;}

uint32_t sub_4059E1(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg31);

void sub_405A10(uint32_t arg0);

uint32_t sub_405A1E(uint32_t arg0, uint32_t arg1);

uint32_t sub_405A41();

uint32_t sub_405AEC();

uint32_t sub_405AF4();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405B06, 0x405C8B) */
uint32_t sub_405B06();

uint32_t sub_405C8B();

uint32_t sub_405C95(uint32_t arg0);

__attribute__((naked)) uint32_t sub_405CBD(void);

#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_405CC0(const uint32_t *saved);
__attribute__((naked)) uint32_t sub_405CC0(void);

void sub_405DB8(uint32_t arg0);

uint32_t sub_405DC6(uint32_t arg0, uint32_t arg1);

uint32_t sub_405E08();

uint8_t sub_405E3A(uint32_t arg0);

uint8_t sub_405E73(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405EFA, 0x405F91) */
uint8_t sub_405EFA(uint32_t arg0);

uint32_t sub_405F91(uint32_t arg0);

uint8_t sub_405FAE(uint32_t arg0, uint32_t arg1);

uint32_t sub_405FD6(uint32_t arg0);

uint32_t sub_406004(uint32_t arg0);

uint32_t sub_406019();

void sub_406066();

uint32_t sub_4060B1();

uint32_t sub_4060B4();

uint32_t sub_4060B8();

void sub_4060BE();

uint8_t sub_4060CA();

uint32_t sub_4060CD();

void sub_4060EE();

uint32_t sub_4060F1();

uint32_t sub_4060F7();

uint32_t sub_406114();

uint32_t sub_406120();

uint32_t sub_406126();

extern uint8_t unk_400000[];
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) uint32_t sub_40612C(uint32_t arg0);

uint32_t sub_406241();

uint32_t sub_406246();

uint32_t sub_406288();

uint32_t sub_406294(uint32_t arg0);

void sub_4062EA();

void sub_4062F5();

void sub_406321();

#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,naked)) static void neverd_cookie4_sub_406350(void);
__attribute__((used,naked)) static uint32_t neverd_handler4_sub_406350(uint32_t record, uint32_t frame, uint32_t context, uint32_t dispatcher);
__attribute__((naked)) uint32_t sub_406350(uint32_t arg0, uint32_t arg1);

void sub_406395(uint32_t arg0);

uint32_t sub_40639A();

uint32_t sub_4066B4();

uint32_t sub_4067A4(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
void sub_406820();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
void sub_406828();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
uint32_t sub_406835(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);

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
    uint32_t ld3747_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3747_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld3747_filter0;
}

/* sub_401530.seh_filter.4200083 */
static uint32_t sub_401530_seh_filter_4200083(void* exception_pointers, void* frame) {
    uint32_t ld3874_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3874_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld3874_filter0;
}

/* sub_401530.seh_filter.4200203 */
static uint32_t sub_401530_seh_filter_4200203(void* exception_pointers, void* frame) {
    uint32_t ld4003_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4003_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld4003_filter0;
}

/* sub_401530.seh_filter.4200305 */
static uint32_t sub_401530_seh_filter_4200305(void* exception_pointers, void* frame) {
    uint32_t ld4097_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4097_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld4097_filter0;
}

/* sub_401530.seh_filter.4200464 */
static uint32_t sub_401530_seh_filter_4200464(void* exception_pointers, void* frame) {
    uint32_t ld4267_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4267_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld4267_filter0;
}

/* sub_401530.seh_filter.4200624 */
static uint32_t sub_401530_seh_filter_4200624(void* exception_pointers, void* frame) {
    uint32_t ld4409_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4409_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld4409_filter0;
}

/* sub_401530.seh_filter.4200749 */
static uint32_t sub_401530_seh_filter_4200749(void* exception_pointers, void* frame) {
    uint32_t ld4508_filter0;
    uint32_t ld4512_filter1;
    uint32_t ld4516_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4508_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4512_filter1 = *(uint32_t *)((void*)ld4508_filter0);
    ld4516_filter2 = *(uint32_t *)((void*)ld4512_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -88)) = ld4516_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4516_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4200886 */
static uint32_t sub_401530_seh_filter_4200886(void* exception_pointers, void* frame) {
    uint32_t ld4636_filter0;
    uint32_t ld4640_filter1;
    uint32_t ld4644_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4636_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4640_filter1 = *(uint32_t *)((void*)ld4636_filter0);
    ld4644_filter2 = *(uint32_t *)((void*)ld4640_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -92)) = ld4644_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4644_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4201017 */
static uint32_t sub_401530_seh_filter_4201017(void* exception_pointers, void* frame) {
    uint32_t ld4760_filter0;
    uint32_t ld4764_filter1;
    uint32_t ld4768_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4760_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4764_filter1 = *(uint32_t *)((void*)ld4760_filter0);
    ld4768_filter2 = *(uint32_t *)((void*)ld4764_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -96)) = ld4768_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4768_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4201146 */
static uint32_t sub_401530_seh_filter_4201146(void* exception_pointers, void* frame) {
    uint32_t ld4892_filter0;
    uint32_t ld4896_filter1;
    uint32_t ld4900_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4892_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4896_filter1 = *(uint32_t *)((void*)ld4892_filter0);
    ld4900_filter2 = *(uint32_t *)((void*)ld4896_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -100)) = ld4900_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4900_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4201276 */
static uint32_t sub_401530_seh_filter_4201276(void* exception_pointers, void* frame) {
    uint32_t ld5005_filter0;
    uint32_t ld5009_filter1;
    uint32_t ld5013_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5005_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5009_filter1 = *(uint32_t *)((void*)ld5005_filter0);
    ld5013_filter2 = *(uint32_t *)((void*)ld5009_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -104)) = ld5013_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5013_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4201335 */
static uint32_t sub_401530_seh_filter_4201335(void* exception_pointers, void* frame) {
    uint32_t ld5066_filter0;
    uint32_t ld5070_filter1;
    uint32_t ld5074_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5066_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5070_filter1 = *(uint32_t *)((void*)ld5066_filter0);
    ld5074_filter2 = *(uint32_t *)((void*)ld5070_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -108)) = ld5074_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5074_filter2 == 0)) & 0x1));
}

/* sub_401530.seh_filter.4201508 */
static uint32_t sub_401530_seh_filter_4201508(void* exception_pointers, void* frame) {
    uint32_t ld5235_filter0;
    uint32_t ld5239_filter1;
    uint32_t ld5243_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5235_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5239_filter1 = *(uint32_t *)((void*)ld5235_filter0);
    ld5243_filter2 = *(uint32_t *)((void*)ld5239_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -112)) = ld5243_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5243_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4201567 */
static uint32_t sub_401530_seh_filter_4201567(void* exception_pointers, void* frame) {
    uint32_t ld5296_filter0;
    uint32_t ld5300_filter1;
    uint32_t ld5304_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5296_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5300_filter1 = *(uint32_t *)((void*)ld5296_filter0);
    ld5304_filter2 = *(uint32_t *)((void*)ld5300_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -116)) = ld5304_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5304_filter2 == 0)) & 0x1));
}

/* sub_401530.seh_filter.4201771 */
static uint32_t sub_401530_seh_filter_4201771(void* exception_pointers, void* frame) {
    uint32_t ld5486_filter0;
    uint32_t ld5490_filter1;
    uint32_t ld5494_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5486_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5490_filter1 = *(uint32_t *)((void*)ld5486_filter0);
    ld5494_filter2 = *(uint32_t *)((void*)ld5490_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -144)) = ld5494_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5494_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4203547 */
static uint32_t sub_401530_seh_filter_4203547(void* exception_pointers, void* frame) {
    uint32_t v0;
    uint32_t add7204_filter1;
    uint32_t ld7215_filter2;
    uint32_t call7226_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value4, 4);
    }
    v0 = (uint32_t)(void*)((uint8_t*)(frame) + 0x110U);
    add7204_filter1 = v0 + -8;
    *(uint32_t *)((void*)(v0 + -240)) = add7204_filter1;
    ld7215_filter2 = *(uint32_t *)((void*)(v0 + -136));
    *(uint32_t *)((void*)(v0 + -244)) = ld7215_filter2;
    call7226_filter3 = sub_4013C0(ld7215_filter2, add7204_filter1);
    return call7226_filter3;
}

/* sub_401530.seh_filter.4203724 */
static uint32_t sub_401530_seh_filter_4203724(void* exception_pointers, void* frame) {
    uint32_t ld7363_filter0;
    uint32_t ld7367_filter1;
    uint32_t ld7371_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld7363_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld7367_filter1 = *(uint32_t *)((void*)ld7363_filter0);
    ld7371_filter2 = *(uint32_t *)((void*)ld7367_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -148)) = ld7371_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld7371_filter2 == (unsigned)-1073741675)) & 0x1));
}

/* sub_401530.seh_filter.4207869 */
static uint32_t sub_401530_seh_filter_4207869(void* exception_pointers, void* frame) {
    uint32_t ld10920_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld10920_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld10920_filter0;
}

/* sub_401530.seh_filter.4208220 */
static uint32_t sub_401530_seh_filter_4208220(void* exception_pointers, void* frame) {
    uint32_t ld11273_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11273_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld11273_filter0;
}

/* sub_401530.seh_filter.4208269 */
static uint32_t sub_401530_seh_filter_4208269(void* exception_pointers, void* frame) {
    uint32_t ld11346_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11346_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return (ld11346_filter0 + -3);
}

/* sub_403E00.seh_filter.4210299 */
static uint32_t sub_403E00_seh_filter_4210299(void* exception_pointers, void* arg0, void* frame) {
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
        call149_filter4 = sub_403DE0();
        common_ret_op3 = call149_filter4;
    } else {
        common_ret_op3 = 0;
        goto L_common_ret;
    }
L_common_ret:
    return common_ret_op3;
}

/* sub_403EC0.seh_filter.4210495 */
static uint32_t sub_403EC0_seh_filter_4210495(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_403F80.seh_filter.4210780 */
static uint32_t sub_403F80_seh_filter_4210780(void* exception_pointers, void* arg0, void* frame) {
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
        call262_filter4 = sub_403DE0();
        common_ret_op3 = call262_filter4;
    } else {
        common_ret_op3 = 0;
        goto L_common_ret;
    }
L_common_ret:
    return common_ret_op3;
}

/* sub_4040A0.seh_filter.4211073 */
static uint32_t sub_4040A0_seh_filter_4211073(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_4041C0.seh_filter.4211318 */
static uint32_t sub_4041C0_seh_filter_4211318(void* exception_pointers, void* arg0, void* frame) {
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
    call210_filter3 = sub_403DE0();
    EAX_12_04 = call210_filter3;
L_bb_20_filter:
    return EAX_12_04;
}

/* sub_4042B0.seh_filter.4211563 */
static uint32_t sub_4042B0_seh_filter_4211563(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_4043A0.seh_filter.4211769 */
static uint32_t sub_4043A0_seh_filter_4211769(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_4043A0.seh_filter.4211852 */
static uint32_t sub_4043A0_seh_filter_4211852(void* exception_pointers, void* arg0, void* frame) {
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
    call268_filter3 = sub_403DE0();
    EAX_17_04 = call268_filter3;
L_bb_25_filter:
    return EAX_17_04;
}

/* sub_4044D0.seh_filter.4212073 */
static uint32_t sub_4044D0_seh_filter_4212073(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_4044D0.seh_filter.4212161 */
static uint32_t sub_4044D0_seh_filter_4212161(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404600.seh_filter.4212377 */
static uint32_t sub_404600_seh_filter_4212377(void* exception_pointers, void* arg0, void* frame) {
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
        call202_filter4 = sub_403DE0();
        common_ret_op3 = call202_filter4;
    } else {
        common_ret_op3 = 0;
        goto L_common_ret;
    }
L_common_ret:
    return common_ret_op3;
}

/* sub_404600.seh_filter.4212463 */
static uint32_t sub_404600_seh_filter_4212463(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404730.seh_filter.4212686 */
static uint32_t sub_404730_seh_filter_4212686(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404730.seh_filter.4212769 */
static uint32_t sub_404730_seh_filter_4212769(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404D00.seh_filter.4214120 */
static uint32_t sub_404D00_seh_filter_4214120(void* exception_pointers, void* frame) {
    uint32_t call289_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x58U)), &memory_value1, 4);
    }
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x70U) + -52)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F0U);
    call289_filter0 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F0U));
    return 1;
}

/* sub_404F90.seh_filter.4214810 */
static uint32_t sub_404F90_seh_filter_4214810(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr105_filter1;
    uint32_t call113_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr105_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr105_filter1 += 1;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x30U) + -48)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D4U);
    call113_filter2 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D4U));
    return 0;
}

/* sub_405650.seh_filter.4216560 */
static uint32_t sub_405650_seh_filter_4216560(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_405650.seh_filter.4216592 */
static uint32_t sub_405650_seh_filter_4216592(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_405650.seh_filter.4216625 */
static uint32_t sub_405650_seh_filter_4216625(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_405650.seh_filter.4216645 */
static uint32_t sub_405650_seh_filter_4216645(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_405B06.seh_filter.4217904 */
static uint32_t sub_405B06_seh_filter_4217904(void* exception_pointers, void* frame);

/* sub_405EFA.seh_filter.4218722 */
static uint32_t sub_405EFA_seh_filter_4218722(void* exception_pointers, void* frame);


uint8_t unk_400000[47044]={
#include "image.inc"
};
int _fltused;
void mainCRTStartup(void) { *(uint32_t*)(unk_400000+28876)=(uint32_t)&_controlfp_s; printf("enter\n");fflush(0);unsigned val=sub_401530();printf("done %x\n",val);fflush(0);ExitProcess(0); }
