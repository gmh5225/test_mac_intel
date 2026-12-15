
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
void sub_401490(uint32_t arg0);
uint32_t sub_401530();
uint32_t sub_403DA0(uint32_t arg0);
uint32_t sub_403DC0();
void sub_403DE0(uint32_t arg0, uint32_t arg1);
void sub_403EA0(uint32_t arg0, uint32_t arg1);
void sub_403F60(uint32_t arg0, uint32_t arg1);
void sub_404080(uint32_t arg0, uint32_t arg1);
void sub_4041A0(uint32_t arg0, uint32_t arg1);
void sub_4042A0(uint32_t arg0, uint32_t arg1);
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
void sub_4058A0();
uint32_t sub_4058C0(uint32_t arg0);
uint32_t sub_4059E0(uint32_t arg0);
void sub_4059F1(uint32_t arg0);
uint32_t sub_4059FF(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg31);
uint32_t sub_405A2E(uint32_t arg0, uint32_t arg1);
uint32_t sub_405A51();
uint32_t sub_405AFC();
uint32_t sub_405B04();
uint32_t sub_405B16();
uint32_t sub_405C98();
uint32_t sub_405CA2(uint32_t arg0);
uint32_t sub_405CCA(void);
void sub_405DC4(uint32_t arg0);
uint32_t sub_405DD2(uint32_t arg0, uint32_t arg1);
uint32_t sub_405E16();
uint8_t sub_405E48(uint32_t arg0);
uint8_t sub_405E81(uint32_t arg0);
uint8_t sub_405F08(uint32_t arg0);
uint32_t sub_405F9C(uint32_t arg0);
uint8_t sub_405FB9(uint32_t arg0, uint32_t arg1);
uint32_t sub_405FE1(uint32_t arg0);
uint32_t sub_40600E(uint32_t arg0);
uint32_t sub_406023();
void sub_406070();
uint32_t sub_4060BB();
uint32_t sub_4060BE();
uint32_t sub_4060C2();
void sub_4060C8();
uint8_t sub_4060D4();
uint32_t sub_4060D7();
void sub_4060F8();
uint32_t sub_4060FB();
uint32_t sub_406101();
uint32_t sub_40611E();
uint32_t sub_40612A();
uint32_t sub_406130();
uint32_t sub_406136(uint32_t arg0);
uint32_t sub_406251();
uint32_t sub_406256();
uint32_t sub_406299();
uint32_t sub_4062A5(uint32_t arg0);
void sub_4062FB();
void sub_406303();
void sub_40632F();
uint32_t sub_406360(uint32_t arg0, uint32_t arg1);
void sub_4063A5(uint32_t arg0);
uint32_t sub_4063AA();
uint32_t sub_40657B();
uint32_t sub_40666B(uint32_t arg0, uint32_t arg1);
void sub_4066F0();
void sub_4066F8();
uint32_t sub_406705(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);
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
static uint32_t sub_401530_seh_filter_4199973(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4200093(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4200213(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4200315(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4200474(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4200635(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4200761(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4200898(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4201029(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4201158(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4201288(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4201347(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4201520(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4201579(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4201783(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4203559(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4203736(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4207831(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4208182(void* exception_pointers, void* frame);
static uint32_t sub_401530_seh_filter_4208231(void* exception_pointers, void* frame);
static uint32_t sub_403DE0_seh_filter_4210271(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_403EA0_seh_filter_4210463(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_403F60_seh_filter_4210754(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404080_seh_filter_4211047(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4041A0_seh_filter_4211292(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4042A0_seh_filter_4211553(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4043A0_seh_filter_4211776(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4043A0_seh_filter_4211862(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4044D0_seh_filter_4212080(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4044D0_seh_filter_4212171(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404600_seh_filter_4212384(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404600_seh_filter_4212473(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404730_seh_filter_4212693(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404730_seh_filter_4212779(void* exception_pointers, void* arg0, void* frame);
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
static uint32_t sub_405B16_seh_filter_4217917(void* exception_pointers, void* frame);
extern int32_t _initialize_onexit_table(struct _onexit_table_t *);
static uint32_t sub_405F08_seh_filter_4218733(void* exception_pointers, void* frame);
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
extern uint8_t unk_400000[47000];
/* neverd.image-code: 0x407104=sub_405A51 0x407104=sub_405A51 0x407104=sub_405A51 0x407104=sub_405A51 0x407104=sub_405A51 0x407104=sub_405A51 0x407104=sub_405A51 0x407104=sub_405A51 0x407104=sub_405A51 0x407104=sub_405A51 0x407104=sub_405A51 0x407104=sub_405A51 0x407104=sub_405A51 0x407104=sub_405A51 0x407104=sub_405A51 0x407104=sub_405A51 0x407104=sub_405A51 0x407104=sub_405A51 0x407104=sub_405A51 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E 0x407814=sub_405A2E */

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
    uint32_t ld31_sink0;
    uint32_t common_ret_op1;
    void* memptr342;
    uint32_t ld353;
    uint32_t call4;
    uint32_t ld315;

    if (!((uint32_t)((uint8_t)(arg2)))) {
        ld315 = *(uint32_t *)((void*)arg1);
        ld31_sink0 = ld315;
        common_ret_op1 = arg0;
        goto L_common_ret;
    }
    call4 = sub_401040(arg1, 0);
    ld31_sink0 = call4;
    common_ret_op1 = call4;
L_common_ret:
    memptr342 = (void*)arg0;
    ld353 = *(uint32_t *)memptr342;
    *(uint32_t *)memptr342 = (ld353 + ld31_sink0);
    return common_ret_op1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401490, 0x401517) */
void sub_401490(uint32_t arg0) {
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
 * code=[0x401530, 0x403DE0) */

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
    uint8_t zext1223568_known69 = 0;
    uint8_t zext1224170_known71 = 0;
    uint8_t zext12300_normal72_known73 = 0;
    uint8_t zext12306_normal74_known75 = 0;
    uint8_t ESI_81_076_known77 = 0;
    uint8_t zext1240178_known79 = 0;
    uint8_t zext1240880_known81 = 0;
    uint8_t zext12470_normal82_known83 = 0;
    uint8_t zext12477_normal84_known85 = 0;
    uint32_t ld354886;
    uint32_t call87;
    void* memptr359688;
    uint32_t call359789;
    uint32_t ld3664_normal90;
    uint32_t ld363991;
    void* memptr364992;
    uint32_t call365093;
    uint32_t call368294;
    uint32_t call369595;
    uint32_t add372896;
    uint32_t EAX_21_097;
    uint32_t call374898;
    uint32_t call376199;
    uint32_t call3774100;
    uint32_t ld3808101;
    uint32_t ld3813102;
    uint32_t ld3818103;
    uint32_t ld3841105;
    uint32_t sub3855106;
    uint32_t EAX_31_0107;
    uint32_t call3875108;
    uint32_t call3888109;
    uint32_t call3901110;
    uint32_t ld3935111;
    uint32_t ld3940112;
    uint32_t ld3945113;
    uint32_t ld3970115;
    uint32_t add3984116;
    uint32_t EAX_41_0117;
    uint32_t call4004118;
    uint32_t call4017119;
    uint32_t call4030120;
    uint32_t ld4054121;
    uint32_t ld4058122;
    uint32_t add4059123;
    uint32_t add4078124;
    uint32_t EAX_52_0125;
    uint32_t call4098126;
    uint32_t call4111127;
    uint32_t call4124128;
    uint32_t ld4162129;
    uint32_t ld4167130;
    uint32_t ld4172131;
    uint32_t ld4216_normal133;
    uint32_t ld4222_normal134;
    uint32_t ld4210135;
    uint32_t sel136;
    uint32_t EAX_66_0137;
    uint32_t call4272138;
    uint32_t call4285139;
    uint32_t call4298140;
    uint32_t ld4326141;
    uint32_t ld4330142;
    uint32_t ld4361_normal143;
    uint32_t ld4367_normal144;
    uint32_t ld4355145;
    uint32_t sel4399146;
    uint32_t EAX_82_0147;
    uint32_t call4419148;
    uint32_t call4432149;
    uint32_t call4445150;
    uint32_t ld4483152;
    uint32_t add4515153;
    uint32_t EAX_95_0154;
    uint32_t call4535155;
    uint32_t call4548156;
    uint32_t call4561157;
    uint32_t ld4611159;
    uint32_t add4644160;
    uint32_t EAX_109_0161;
    uint32_t call4664162;
    uint32_t call4677163;
    uint32_t call4690164;
    uint32_t ld4735166;
    uint32_t sub4767167;
    uint32_t EAX_123_0168;
    uint32_t call4787169;
    uint32_t call4800170;
    uint32_t call4813171;
    uint32_t ld4866173;
    uint32_t sub4899174;
    uint32_t EAX_137_0175;
    uint32_t call4919176;
    uint32_t call4932177;
    uint32_t call4945178;
    uint32_t ld4979180;
    uint32_t ld5040182;
    uint32_t ld5074183;
    uint32_t call5088184;
    uint32_t call5101185;
    uint32_t add5117186;
    uint32_t EAX_160_0187;
    uint32_t EAX_161_0188;
    uint32_t call5137189;
    uint32_t call5150190;
    uint32_t call5163191;
    uint32_t ld5209193;
    uint32_t ld5270195;
    uint32_t ld5304196;
    uint32_t call5318197;
    uint32_t call5331198;
    uint32_t add5347199;
    uint32_t EAX_185_0200;
    uint32_t EAX_186_0201;
    uint32_t call5367202;
    uint32_t call5380203;
    uint32_t call5393204;
    uint32_t ld5436206;
    uint32_t EAX_194_0207;
    uint32_t call5451208;
    uint32_t ld5494209;
    uint32_t ld5519210;
    uint32_t call5536211;
    uint32_t call5549212;
    uint32_t ld5583_normal213;
    uint32_t EBP_51_0214;
    uint32_t add5605215;
    uint32_t ld5611216;
    uint32_t sub5618217;
    uint32_t call5625218;
    uint32_t call5651219;
    uint32_t call5664220;
    uint32_t ld5784_normal222;
    uint32_t ld5723223;
    uint32_t call5736224;
    uint32_t ld5753225;
    uint32_t ld5784_local_unwind226;
    uint32_t ld5778227;
    uint32_t call5808228;
    uint32_t call5821229;
    uint32_t ld5856_normal230;
    uint32_t EBP_57_0231;
    uint32_t add5864232;
    uint32_t ld5879233;
    uint32_t sub5886234;
    uint32_t call5893235;
    uint32_t call5919236;
    uint32_t call5932237;
    uint32_t add5953238;
    uint32_t ld5991240;
    uint32_t call6004241;
    uint32_t call6030242;
    uint32_t call6043243;
    uint32_t add6064244;
    uint32_t ld6099246;
    uint32_t call6112247;
    uint32_t call6144248;
    uint32_t call6157249;
    uint32_t add6172250;
    uint32_t call6193251;
    uint32_t add6217252;
    uint32_t call6236253;
    uint32_t call6249254;
    uint32_t call6262255;
    uint32_t add6277256;
    uint32_t call6298257;
    uint32_t add6322258;
    uint32_t call6341259;
    uint32_t call6354260;
    uint32_t call6367261;
    uint32_t add6384262;
    uint32_t ld6421264;
    uint32_t add6478_normal265;
    uint32_t ld6442266;
    uint32_t call6455267;
    uint32_t call6494268;
    uint32_t call6507269;
    uint32_t add6522270;
    uint32_t call6543271;
    uint32_t add6567272;
    uint32_t add6579273;
    uint32_t EAX_314_0274;
    uint32_t call6599275;
    uint32_t call6612276;
    uint32_t call6625277;
    uint32_t call6660278;
    uint32_t ld6679279;
    uint32_t ld6707280;
    void* memptr6711281;
    uint32_t ld6712282;
    void* memptr6716283;
    uint32_t ld6717284;
    uint32_t ld6762_normal286;
    uint32_t ld13034_normal287;
    uint32_t add6789288;
    uint32_t add6801289;
    uint32_t EAX_333_0290;
    uint32_t call6821291;
    uint32_t call6834292;
    uint32_t call6847293;
    uint32_t call6882294;
    uint32_t add6932295;
    uint32_t add6944296;
    uint32_t EAX_352_0297;
    uint32_t call6964298;
    uint32_t call6977299;
    uint32_t call6990300;
    uint32_t call7025301;
    uint32_t add7075302;
    uint32_t add7087303;
    uint32_t EAX_368_0304;
    uint32_t call7107305;
    uint32_t call7120306;
    uint32_t call7133307;
    uint32_t ld7153308;
    uint32_t ld7219310;
    uint32_t ld7232311;
    uint32_t add7239312;
    uint32_t EAX_386_0313;
    uint32_t call7259314;
    uint32_t call7272315;
    uint32_t call7285316;
    uint32_t ld7337318;
    uint32_t add7370319;
    uint32_t EAX_400_0320;
    uint32_t call7390321;
    uint32_t call7403322;
    uint32_t call7416323;
    uint32_t call7429324;
    uint32_t call7442325;
    uint8_t DL_192_0_low326;
    uint32_t EDX_192_0327;
    uint32_t ECX_207_0328;
    uint32_t EAX_408_0329;
    uint32_t ld7470330;
    uint32_t add7471331;
    uint32_t ld7482332;
    uint32_t ld7489333;
    uint32_t ECX_224_0334;
    uint32_t EAX_433_0335;
    uint32_t add7492336;
    uint32_t ECX_225_0337;
    uint32_t EAX_435_0338;
    uint32_t add7497339;
    uint32_t call7513340;
    uint32_t call7526341;
    uint32_t call7539342;
    uint8_t CL_201_0_low343;
    uint32_t ESI_17_0344;
    uint32_t ECX_213_0345;
    uint32_t EAX_416_0346;
    uint32_t ld7583347;
    uint32_t add7608348;
    uint32_t EAX_424_0349;
    uint32_t add7615350;
    uint32_t call7650351;
    uint32_t call7663352;
    uint32_t call7676353;
    uint8_t DL_209_0_low354;
    uint32_t EDX_209_0355;
    uint32_t ECX_227_0356;
    uint32_t EAX_438_0357;
    uint32_t ld7706358;
    uint32_t add7707359;
    uint32_t ld7718360;
    uint32_t add7719361;
    uint32_t ld7730362;
    uint32_t ECX_245_0363;
    uint32_t EAX_466_0364;
    uint32_t add7734365;
    uint32_t ld7744366;
    uint32_t ld7751367;
    uint32_t ECX_247_0368;
    uint32_t EAX_471_0369;
    uint32_t add7754370;
    uint32_t ECX_248_0371;
    uint32_t EAX_473_0372;
    uint32_t add7759373;
    uint32_t call7775374;
    uint32_t call7788375;
    uint32_t call7801376;
    uint8_t CL_221_0_low377;
    uint32_t ESI_24_0378;
    uint32_t ECX_233_0379;
    uint32_t EAX_446_0380;
    uint32_t ld7905_local_unwind381;
    uint32_t ld7911_local_unwind382;
    uint32_t ld7845383;
    uint32_t ld7905_normal384;
    uint32_t ld7911_normal385;
    uint32_t ld7869386;
    uint32_t add7891387;
    uint32_t EAX_457_0388;
    uint32_t add7898389;
    uint32_t call7952390;
    uint32_t call7965391;
    uint32_t call7978392;
    uint8_t DL_228_0_low393;
    uint32_t EDX_228_0394;
    uint32_t ECX_250_0395;
    uint32_t EAX_478_0396;
    uint32_t ld8032_normal397;
    uint32_t ld8038_normal398;
    uint32_t EAX_488_0399;
    uint32_t t74_204_0400;
    uint32_t add8041401;
    uint32_t call8057402;
    uint32_t call8070403;
    uint32_t call8083404;
    uint8_t CL_247_0_low405;
    uint32_t ESI_33_0406;
    uint32_t ECX_259_0407;
    uint32_t EAX_489_0408;
    uint32_t ld8132_normal409;
    uint32_t ld8138_normal410;
    uint32_t t74_207_0411;
    uint32_t EBP_100_0412;
    uint32_t ld8165413;
    uint32_t add8180414;
    uint32_t call8195415;
    uint32_t call8208416;
    uint32_t call8221417;
    uint8_t DL_243_0_low418;
    uint32_t EDX_243_0419;
    uint32_t ECX_268_0420;
    uint32_t EAX_505_0421;
    uint32_t ld8296_normal422;
    uint32_t ld8302_normal423;
    uint32_t ld8274424;
    uint32_t ld8315_normal425;
    uint32_t ld8321_normal426;
    uint32_t EAX_520_0427;
    uint32_t t74_215_0428;
    uint32_t add8324429;
    uint32_t call8339430;
    uint32_t call8352431;
    uint32_t call8365432;
    uint8_t DL_252_0_low433;
    uint32_t EDX_252_0434;
    uint32_t ESI_38_0435;
    uint32_t ECX_279_0436;
    uint32_t EAX_521_0437;
    uint32_t ld8398438;
    uint32_t EAX_524_0439;
    uint32_t call8411440;
    uint32_t add8421441;
    uint32_t ld8434442;
    uint32_t ld8441443;
    uint32_t ECX_297_0444;
    uint32_t EAX_547_0445;
    uint32_t add8442446;
    uint32_t add8443447;
    uint32_t call8448448;
    uint32_t call8461449;
    uint8_t DL_258_0_low450;
    uint32_t EDX_258_0451;
    uint32_t ESI_40_0452;
    uint32_t ECX_285_0453;
    uint32_t EAX_530_0454;
    uint32_t ld8510455;
    uint32_t EAX_538_0456;
    uint32_t call8524457;
    uint32_t add8568458;
    uint32_t add8569459;
    uint32_t call8593460;
    uint32_t call8606461;
    uint8_t DL_270_0_low462;
    uint32_t EDX_270_0463;
    uint32_t ECX_300_0464;
    uint32_t EAX_551_0465;
    uint32_t ld8639466;
    uint32_t EAX_554_0467;
    uint32_t call8652468;
    uint32_t add8663469;
    uint32_t ld8674470;
    uint32_t add8675471;
    uint32_t ld8686472;
    uint32_t ECX_319_0473;
    uint32_t EAX_581_0474;
    uint32_t add8689475;
    uint32_t ld8699476;
    uint32_t ld8706477;
    uint32_t ECX_321_0478;
    uint32_t EAX_586_0479;
    uint32_t add8708480;
    uint32_t call8713481;
    uint32_t call8726482;
    uint8_t DL_276_0_low483;
    uint32_t EDX_276_0484;
    uint32_t ESI_46_0485;
    uint32_t ECX_306_0486;
    uint32_t EAX_560_0487;
    uint32_t ld8862_local_unwind488;
    uint32_t ld8868_local_unwind489;
    uint32_t ld8775490;
    uint32_t EAX_571_0491;
    uint32_t call8789492;
    uint32_t ld8862_normal493;
    uint32_t ld8868_normal494;
    uint32_t ld8827495;
    uint32_t add8854496;
    uint32_t add8855497;
    uint32_t call8898498;
    uint32_t call8911499;
    uint32_t ld8946_normal500;
    uint32_t add8947_normal501;
    uint32_t EAX_593_0502;
    uint32_t EBP_116_0503;
    uint32_t add8954504;
    uint32_t sub8961505;
    uint32_t call8968506;
    uint32_t call8981507;
    uint32_t call8994508;
    uint32_t ld9029_normal509;
    uint32_t EBP_117_0510;
    uint32_t ld9056511;
    uint32_t call9071512;
    uint32_t call9097513;
    uint32_t call9110514;
    uint32_t ld9165_normal515;
    uint32_t ld9143516;
    uint32_t ld9178_normal517;
    uint32_t add9179_normal518;
    uint32_t EAX_622_0519;
    uint32_t EBP_121_0520;
    uint32_t add9186521;
    uint32_t sub9193522;
    uint32_t call9200523;
    uint32_t call9213524;
    uint32_t call9226525;
    uint32_t ld9251526;
    uint32_t ld9268527;
    uint32_t ld9274528;
    uint32_t add9275529;
    uint32_t EAX_633_0530;
    uint32_t call9286531;
    uint32_t EAX_635_0532;
    uint32_t call9307533;
    uint32_t call9321534;
    uint32_t ld9341535;
    uint32_t ld9370536;
    uint32_t EAX_643_0537;
    uint32_t call9389538;
    uint32_t EAX_646_0539;
    uint32_t call9410540;
    uint32_t call9423541;
    uint32_t ld9444542;
    uint32_t ld9461543;
    uint32_t ld9469544;
    uint32_t add9470545;
    uint32_t add9477546;
    uint32_t ld9488547;
    uint32_t EAX_662_0548;
    uint32_t add9491549;
    uint32_t EAX_664_0550;
    uint32_t call9501551;
    uint32_t EAX_666_0552;
    uint32_t call9522553;
    uint32_t call9536554;
    uint32_t ld9556555;
    uint32_t ld9592_local_unwind556;
    uint32_t ld9586557;
    uint32_t EAX_674_0558;
    uint32_t call9605559;
    uint32_t EAX_677_0560;
    uint32_t call9639561;
    uint32_t call9652562;
    uint32_t ld9673563;
    uint32_t ld9706_normal564;
    uint32_t add9707_normal565;
    uint32_t EAX_690_0566;
    uint32_t EAX_691_0567;
    uint32_t call9718568;
    uint32_t EAX_693_0569;
    uint32_t call9739570;
    uint32_t call9753571;
    uint32_t ld9773572;
    uint32_t ld9806_normal573;
    uint32_t EBP_139_0574;
    uint32_t ld9833575;
    uint32_t EAX_708_0576;
    uint32_t call9852577;
    uint32_t EAX_710_0578;
    uint32_t call9873579;
    uint32_t call9887580;
    uint32_t ld9907581;
    uint32_t ld9961_normal582;
    uint32_t ld9939583;
    uint32_t ld9974_normal584;
    uint32_t add9975_normal585;
    uint32_t EAX_724_0586;
    uint32_t EAX_725_0587;
    uint32_t call9986588;
    uint32_t EAX_727_0589;
    uint32_t call10007590;
    uint32_t call10021591;
    uint32_t call1004213778592;
    uint32_t ld10107_normal593;
    uint32_t ld10079594;
    uint32_t call10092595;
    uint32_t call10126596;
    uint32_t call10139597;
    uint32_t EDI_1_0598;
    uint32_t ESI_51_0599;
    uint32_t call1017213779600;
    uint32_t ld10249_normal601;
    uint32_t ld10207602;
    uint32_t call10220603;
    uint32_t add10231604;
    uint32_t add10238605;
    uint32_t call10267606;
    uint32_t call10280607;
    uint32_t ld10305608;
    uint32_t ld10364_normal609;
    uint32_t ld10336610;
    uint32_t call10349611;
    uint32_t call10383612;
    uint32_t call10396613;
    uint32_t call1042213780614;
    uint32_t ld10485_normal615;
    uint32_t ld10491_normal616;
    uint32_t ld10459617;
    uint32_t call1046613781618;
    uint32_t ESI_56_0619;
    uint32_t ld10554_normal620;
    uint32_t ld10526621;
    uint32_t call10539622;
    uint32_t call10573623;
    uint32_t call10586624;
    uint32_t call1061213782625;
    uint32_t ld10709_normal626;
    uint32_t ld10717_normal627;
    uint32_t ld10650628;
    uint32_t ld10731_normal629;
    uint32_t ld10680630;
    uint32_t call10693631;
    uint32_t call10750632;
    uint32_t call10763633;
    uint32_t ld10798634;
    uint32_t ld10803635;
    uint32_t ld10808636;
    uint32_t ld10833638;
    uint32_t ld10852639;
    uint32_t ld10907_normal640;
    uint32_t ld10877641;
    uint32_t EAX_808_0642;
    uint32_t call10892643;
    uint32_t call10926644;
    uint32_t call10939645;
    uint32_t ld11021_normal646;
    uint32_t ld11052_normal_normal647;
    uint32_t ld10980648;
    uint32_t call10993649;
    uint32_t call11077650;
    uint32_t call11090651;
    uint32_t call11103652;
    uint32_t call11116653;
    uint32_t ld11151654;
    uint32_t ld11156655;
    uint32_t ld11161656;
    uint32_t ld11186658;
    uint32_t ld11201659;
    uint32_t ld11224660;
    uint32_t ld11229661;
    uint32_t ld11234662;
    uint32_t ld11259664;
    uint32_t add11273665;
    uint32_t EAX_840_0666;
    uint32_t EAX_841_0667;
    uint32_t call11293668;
    uint32_t call11306669;
    uint32_t call11319670;
    uint32_t ld11339671;
    uint32_t ld11363672;
    uint32_t ld11368673;
    uint32_t ld11373674;
    uint32_t ld11397676;
    uint32_t add11404677;
    uint32_t EAX_853_0678;
    uint32_t call11424679;
    uint32_t call11437680;
    uint32_t call11450681;
    uint32_t call11463682;
    uint32_t call11476683;
    uint32_t ld11498684;
    uint32_t call11503685;
    uint32_t and11522686;
    uint32_t call11541687;
    void* memptr11560688;
    double call1157013787689;
    double x87_narrow690;
    uint64_t v691;
    void* memptr11592692;
    double call1160213788693;
    double x87_narrow11615694;
    uint64_t v695;
    uint32_t ld11626696;
    uint32_t add11628697;
    uint32_t ld11634698;
    uint32_t EDI_10_0699;
    uint32_t ESI_68_0700;
    uint32_t add11643701;
    uint32_t ld11649702;
    uint32_t EDI_12_0703;
    uint32_t ESI_71_0704;
    uint32_t call11664705;
    uint32_t call11677706;
    uint32_t ld11694707;
    uint32_t call11712708;
    uint32_t call11725709;
    uint32_t ld11767_normal710;
    uint32_t ld11789_normal711;
    uint32_t ld11794_normal712;
    uint32_t ld11799_normal713;
    uint32_t ld11760715;
    uint32_t add11826717;
    uint32_t ESI_73_062;
    uint32_t EAX_887_0718;
    uint32_t call11846719;
    uint32_t call11859720;
    uint32_t call11872721;
    uint32_t ld11906722;
    uint32_t ld11911723;
    uint32_t ld11916724;
    uint32_t ld11958_normal726;
    uint32_t ld11980_normal727;
    uint32_t ld11985_normal728;
    uint32_t ld11990_normal729;
    uint32_t ld11951731;
    uint32_t add12017733;
    uint32_t ESI_75_064;
    uint32_t EAX_899_0734;
    uint32_t call12037735;
    uint32_t call12050736;
    uint32_t call12063737;
    uint32_t ld12102_normal738;
    uint32_t ld12114_normal739;
    uint32_t ld12118_normal740;
    uint32_t ld12124_normal741;
    uint32_t ld12129_normal742;
    uint32_t ld12140_normal743;
    uint32_t ld12096744;
    uint32_t add12154745;
    uint32_t ld12165746;
    uint32_t ESI_78_066;
    uint32_t EAX_916_0747;
    uint32_t call12180748;
    uint32_t call12193749;
    uint32_t call12206750;
    uint32_t ld12230751;
    uint32_t ld12234752;
    uint64_t zext1223568;
    uint32_t ld12238753;
    uint64_t zext1224170;
    uint32_t ld12249754;
    uint32_t ld12282_normal755;
    uint32_t ld12294_normal756;
    uint32_t ld12298_normal757;
    uint64_t zext12300_normal72;
    uint32_t ld12303_normal758;
    uint64_t zext12306_normal74;
    uint32_t ld12314_normal759;
    uint32_t ld12270760;
    uint32_t add12328761;
    uint32_t ld12339762;
    uint32_t ESI_81_076;
    uint32_t EAX_936_0763;
    uint32_t call12354764;
    uint32_t call12367765;
    uint32_t call12380766;
    uint32_t ld12396767;
    uint32_t ld12400768;
    uint64_t zext1240178;
    uint32_t ld12404769;
    uint64_t zext1240880;
    uint32_t ld12452_normal770;
    uint32_t ld12464_normal771;
    uint32_t ld12468_normal772;
    uint64_t zext12470_normal82;
    uint32_t ld12473_normal773;
    uint64_t zext12477_normal84;
    uint32_t ld12486_normal_normal774;
    uint32_t ld12492_normal_normal775;
    uint32_t ld12426776;
    uint32_t add12513777;
    uint32_t EAX_957_0778;
    uint32_t call12533779;
    uint32_t call12546780;
    uint32_t call12559781;
    uint32_t ld12586782;
    uint32_t ld12591783;
    uint32_t ld12596784;
    uint32_t ld12650_normal786;
    uint32_t ld12672_normal787;
    uint32_t ld12677_normal788;
    uint32_t ld12682_normal789;
    uint32_t ld12707_normal_normal791;
    uint32_t ld12630792;
    uint32_t add12728793;
    uint32_t EAX_976_0794;
    uint32_t call12748795;
    uint32_t call12761796;
    uint32_t call12772797;
    uint32_t call12782798;
    uint32_t call12794799;
    uint32_t ld12849801;
    uint32_t add12860802;
    uint32_t ld12875803;
    uint32_t ld12898_normal804;
    uint32_t ld12940805;
    uint32_t ld12962806;
    void* memptr12966807;
    uint32_t ld12967808;
    void* memptr12971809;
    uint32_t ld12972810;
    uint32_t ld13008_normal812;
    uint32_t ld13059813;
    uint32_t EBP_201_0815;
    uint32_t ESP_933_0816;
    uint32_t ld13101817;
    uint32_t add13109818;
    uint32_t sub13111819;
    uint32_t add13115820;
    uint32_t call1312813797821;
    uint32_t ld3664822;
    uint32_t ld12898823;
    uint32_t add6478824;
    uint32_t ld8032825;
    uint32_t ld8038826;
    uint32_t ld8315827;
    uint32_t ld8321828;
    uint32_t ld8946829;
    uint32_t add8947830;
    uint32_t ld9178831;
    uint32_t add9179832;
    uint32_t ld9706833;
    uint32_t add9707834;
    uint32_t ld9974835;
    uint32_t add9975836;
    uint32_t ld10107837;
    uint32_t ld10249838;
    uint32_t ld10364839;
    uint32_t ld10554840;
    uint32_t ld10731841;
    uint32_t ld10907842;
    uint32_t ld11052_nested843;
    uint32_t ld11021844;
    uint32_t ld11052_normal845;
    uint32_t ld11052846;
    uint32_t ld4216847;
    uint32_t ld4361848;
    uint32_t ld5583849;
    uint32_t ld5856850;
    uint32_t ld8132851;
    uint32_t ld8138852;
    uint32_t ld9029853;
    uint32_t ld9806854;
    uint32_t ld10485855;
    uint32_t ld11794856;
    uint32_t ld11799857;
    uint32_t ld11985859;
    uint32_t ld11990860;
    uint32_t ld12118862;
    uint32_t ld12129863;
    uint32_t ld12276864;
    uint32_t ld12298865;
    uint32_t ld12303866;
    uint32_t ld12492_nested867;
    uint32_t ld12433868;
    uint32_t ld12468869;
    uint32_t ld12473870;
    uint32_t ld12492_normal871;
    uint32_t ld12492872;
    uint32_t ld12707_nested873;
    uint32_t ld12677874;
    uint32_t ld12682875;
    uint32_t ld12707_normal877;
    uint32_t ld12707878;
    uint32_t ld13034879;
    uint32_t ld13154880;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m114;
        uint32_t var_m110;
        uint32_t var_m10C;
        uint32_t var_m108;
        uint32_t var_m104;
        uint32_t var_m100;
        uint32_t var_mFC;
        uint8_t gap28[72];
        uint32_t var_mB0;
        uint32_t var_mAC;
        uint32_t var_mA8;
        uint32_t var_mA4;
        uint32_t var_mA0;
        uint32_t var_m9C;
        uint32_t var_m98;
        uint32_t var_m94;
        uint32_t var_m90;
        uint8_t gap94[20];
        uint32_t var_m78;
        uint32_t var_m74;
        uint32_t var_m70;
        uint32_t var_m6C;
        uint32_t var_m68;
        uint32_t var_m64;
        uint8_t gapC0[4];
        uint32_t var_m5C;
        uint32_t var_m58;
        uint32_t var_m54;
        uint32_t var_m50;
        uint32_t var_m4C;
        uint8_t gapD8[64];
        uint32_t var_m8;
        uint8_t gap11C[84];
    } frame0;

    volatile unsigned char neverd_seh_normal;
    volatile unsigned char seh_inner_normal881;
    volatile unsigned char seh_inner_normal882;
    volatile unsigned char seh_inner_normal883;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    frame0.var_m78 = -2;
    ld354886 = 0;
    for (unsigned image_byte884 = 0; image_byte884 < 4; ++image_byte884)
        ((uint8_t*)&ld354886)[image_byte884] = ((volatile uint8_t*)(unk_400000 + 36868))[image_byte884];
    frame0.var_m8 = (ld354886 ^ (uint32_t)(uintptr_t)(&frame0.var_m74));
    goto L_bb_1;
L_bb_1:
    frame0.var_m54 = 1;
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7120U);
    call87 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7120U));
    frame0.var_m58 = 0;
    frame0.var_mB0 = 0xFFF;
    frame0.var_m5C = (uint32_t)(uintptr_t)(&frame0.var_m4C);
    memptr359688 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 40));
    *(uint32_t *)memptr359688 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call359789 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_2;
L_bb_2:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m64 = 1;
        frame0.var_m4C = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_3;
L_bb_3:
        frame0.var_m64 = 0;
        neverd_seh_normal = 1;
        goto L_bb_6_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup932:
            goto seh_cleanup933;
seh_cleanup933:
            ld3664822 = frame0.var_m4C;
            if (((unsigned)frame0.var_m64 != 0)) {
                goto seh_cleanup934;
            } else {
                goto seh_cleanup936;
            }
seh_cleanup934:
            goto seh_cleanup935;
seh_cleanup935:
            goto seh_cleanup_done937;
seh_cleanup936:
            frame0.var_m4C = (ld3664822 + 1);
            goto seh_cleanup935;
seh_cleanup_done937:;
        }
    }
L_bb_6_normal:
    ld3664_normal90 = frame0.var_m4C;
    if (((unsigned)frame0.var_m64 != 0)) {
        goto L_bb_3_finally_after;
    } else {
        goto L_bb_7_normal;
    }
L_bb_7_normal:
    frame0.var_m4C = (ld3664_normal90 + 1);
    goto L_bb_3_finally_after;
L_bb_3_finally_after:
    ld363991 = frame0.var_m4C;
    goto L_bb_4;
L_bb_4:
    if (((unsigned)ld363991 == 2)) {
        goto L_bb_9;
    } else {
        goto L_bb_5;
    }
L_bb_5:
    *(uint32_t *)((char*)&frame0 + 44) = ld363991;
    memptr364992 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 40));
    *(uint32_t *)memptr364992 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call365093 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_10;
L_bb_9:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call368294 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_10;
L_bb_10:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x716CU);
    call369595 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x716CU));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_11;
L_bb_11:
    __try {
        frame0.var_m4C = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_1_1;
    } __except ((int32_t)sub_401530_seh_filter_4199973((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_13;
    }
L_bb_13:
    add372896 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_21_097 = add372896;
    goto L_bb_15;
L_seh_try_end_1_1:
    __try {
        EAX_21_097 = 1;
        goto L_bb_15;
    } __except ((int32_t)sub_401530_seh_filter_4199973((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_13;
    }
L_bb_15:
    if (((unsigned)EAX_21_097 == 1)) {
        goto L_bb_17;
    } else {
        goto L_bb_16;
    }
L_bb_16:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_21_097;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call374898 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_18;
L_bb_17:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call376199 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_18;
L_bb_18:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x717CU);
    call3774100 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x717CU));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_19;
L_bb_19:
    __try {
        frame0.var_m4C = -1;
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_mFC = 0;
        frame0.var_m100 = -1073741675;
        ld3808101 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld3813102 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld3818103 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld3808101, ld3813102, (const uintptr_t *)(uintptr_t)(ld3818103));
        goto L_bb_19_seh_cont;
L_bb_19_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_20;
    } __except ((int32_t)sub_401530_seh_filter_4200093((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_22;
    }
L_bb_20:
    ld3841105 = frame0.var_m4C;
    EAX_31_0107 = ld3841105;
    goto L_bb_23;
L_bb_22:
    sub3855106 = frame0.var_m4C - 1;
    frame0.var_m4C -= 1;
    EAX_31_0107 = sub3855106;
    goto L_bb_23;
L_bb_23:
    if (((unsigned)EAX_31_0107 == (unsigned)-1)) {
        goto L_bb_25;
    } else {
        goto L_bb_24;
    }
L_bb_24:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_31_0107;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call3875108 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_26;
L_bb_25:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call3888109 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_26;
L_bb_26:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x718CU);
    call3901110 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x718CU));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_27;
L_bb_27:
    __try {
        frame0.var_m4C = 1;
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_mFC = 0;
        frame0.var_m100 = -1073741675;
        ld3935111 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld3940112 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld3945113 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld3935111, ld3940112, (const uintptr_t *)(uintptr_t)(ld3945113));
        goto L_bb_27_seh_cont;
L_bb_27_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_28;
    } __except ((int32_t)sub_401530_seh_filter_4200213((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_30;
    }
L_bb_28:
    ld3970115 = frame0.var_m4C;
    EAX_41_0117 = ld3970115;
    goto L_bb_31;
L_bb_30:
    add3984116 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_41_0117 = add3984116;
    goto L_bb_31;
L_bb_31:
    if (((unsigned)EAX_41_0117 == 2)) {
        goto L_bb_33;
    } else {
        goto L_bb_32;
    }
L_bb_32:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_41_0117;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call4004118 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_34;
L_bb_33:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call4017119 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_34;
L_bb_34:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x719CU);
    call4030120 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x719CU));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_35;
L_bb_35:
    __try {
        frame0.var_m4C = 1;
        ld4054121 = *((uint32_t volatile*)(&frame0.var_m58));
        ld4058122 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4054121))));
        add4059123 = ld4058122 + 1;
        frame0.var_m4C = add4059123;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_4_1;
    } __except ((int32_t)sub_401530_seh_filter_4200315((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_37;
    }
L_bb_37:
    add4078124 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_52_0125 = add4078124;
    goto L_bb_39;
L_seh_try_end_4_1:
    __try {
        EAX_52_0125 = add4059123;
        goto L_bb_39;
    } __except ((int32_t)sub_401530_seh_filter_4200315((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_37;
    }
L_bb_39:
    if (((unsigned)EAX_52_0125 == 2)) {
        goto L_bb_41;
    } else {
        goto L_bb_40;
    }
L_bb_40:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_52_0125;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call4098126 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_42;
L_bb_41:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call4111127 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_42;
L_bb_42:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71ACU);
    call4124128 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71ACU));
    frame0.var_m4C = 0;
    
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
            frame0.var_m68 = 1;
            frame0.var_m4C = 1;
            *(uint32_t*)((char*)&frame0 + 44) = 0;
            *(uint32_t*)((char*)&frame0 + 40) = 0;
            frame0.var_mFC = 0;
            frame0.var_m100 = -1073741675;
            ld4162129 = *((uint32_t volatile*)(&frame0.var_mFC));
            ld4167130 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            ld4172131 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
            RaiseException(-1073741675, ld4162129, ld4167130, (const uintptr_t *)(uintptr_t)(ld4172131));
            goto L_bb_44_seh_cont;
L_bb_44_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_45;
L_bb_45:
            frame0.var_m68 = 0;
            neverd_seh_normal = 1;
            goto L_bb_47_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup939:
                goto seh_cleanup940;
seh_cleanup940:
                ld4216847 = frame0.var_m4C;
                if (((unsigned)frame0.var_m68 == 0)) {
                    goto seh_cleanup941;
                } else {
                    goto seh_cleanup943;
                }
seh_cleanup941:
                goto seh_cleanup942;
seh_cleanup942:
                goto seh_cleanup_done944;
seh_cleanup943:
                frame0.var_m4C = (ld4216847 + 1);
                goto seh_cleanup942;
seh_cleanup_done944:;
            }
        }
L_bb_47_normal:
        ld4216_normal133 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld4222_normal134 = *((uint32_t volatile*)(&frame0.var_m68));
        if (((unsigned)ld4222_normal134 == 0)) {
            goto L_bb_45_finally_after;
        } else {
            goto L_bb_48_normal;
        }
L_bb_48_normal:
        frame0.var_m4C = (ld4216_normal133 + 1);
        goto L_bb_45_finally_after;
L_bb_45_finally_after:
        ld4210135 = *((uint32_t volatile*)(&frame0.var_m4C));
        goto L_bb_46;
L_bb_46:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_5_1;
    } __except ((int32_t)sub_401530_seh_filter_4200474((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_51;
    }
L_bb_51:
    sel136 = ((unsigned)frame0.var_m4C == 2) ? 3 : frame0.var_m4C;
    frame0.var_m4C = sel136;
    EAX_66_0137 = sel136;
    goto L_bb_53;
L_seh_try_end_5_1:
    __try {
        EAX_66_0137 = ld4210135;
        goto L_bb_53;
    } __except ((int32_t)sub_401530_seh_filter_4200474((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_51;
    }
L_bb_53:
    if (((unsigned)EAX_66_0137 == 3)) {
        goto L_bb_55;
    } else {
        goto L_bb_54;
    }
L_bb_54:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_66_0137;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call4272138 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_56;
L_bb_55:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call4285139 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_56;
L_bb_56:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71BCU);
    call4298140 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71BCU));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_57;
L_bb_57:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_58;
L_bb_58:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m6C = 1;
            frame0.var_m4C = 1;
            ld4326141 = *((uint32_t volatile*)(&frame0.var_m58));
            ld4330142 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4326141))));
            frame0.var_m4C = (ld4330142 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_59;
L_bb_59:
            frame0.var_m6C = 0;
            neverd_seh_normal = 1;
            goto L_bb_61_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup946:
                goto seh_cleanup947;
seh_cleanup947:
                ld4361848 = frame0.var_m4C;
                if (((unsigned)frame0.var_m6C == 0)) {
                    goto seh_cleanup948;
                } else {
                    goto seh_cleanup950;
                }
seh_cleanup948:
                goto seh_cleanup949;
seh_cleanup949:
                goto seh_cleanup_done951;
seh_cleanup950:
                frame0.var_m4C = (ld4361848 + 1);
                goto seh_cleanup949;
seh_cleanup_done951:;
            }
        }
L_bb_61_normal:
        ld4361_normal143 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld4367_normal144 = *((uint32_t volatile*)(&frame0.var_m6C));
        if (((unsigned)ld4367_normal144 == 0)) {
            goto L_bb_59_finally_after;
        } else {
            goto L_bb_62_normal;
        }
L_bb_62_normal:
        frame0.var_m4C = (ld4361_normal143 + 1);
        goto L_bb_59_finally_after;
L_bb_59_finally_after:
        ld4355145 = *((uint32_t volatile*)(&frame0.var_m4C));
        goto L_bb_60;
L_bb_60:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_7_1;
    } __except ((int32_t)sub_401530_seh_filter_4200635((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_65;
    }
L_bb_65:
    sel4399146 = ((unsigned)frame0.var_m4C == 2) ? 3 : frame0.var_m4C;
    frame0.var_m4C = sel4399146;
    EAX_82_0147 = sel4399146;
    goto L_bb_67;
L_seh_try_end_7_1:
    __try {
        EAX_82_0147 = ld4355145;
        goto L_bb_67;
    } __except ((int32_t)sub_401530_seh_filter_4200635((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_65;
    }
L_bb_67:
    if (((unsigned)EAX_82_0147 == 3)) {
        goto L_bb_69;
    } else {
        goto L_bb_68;
    }
L_bb_68:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_82_0147;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call4419148 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_70;
L_bb_69:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call4432149 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_70;
L_bb_70:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71CCU);
    call4445150 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71CCU));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_71;
L_bb_71:
    __try {
        frame0.var_m4C = 1;
        *(uint32_t*)((char*)&frame0 + 44) = -1073741819;
        sub_401440(-1073741819);
        goto L_bb_71_seh_cont;
L_bb_71_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_72;
    } __except ((int32_t)sub_401530_seh_filter_4200761((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_74;
    }
L_bb_72:
    ld4483152 = frame0.var_m4C;
    EAX_95_0154 = ld4483152;
    goto L_bb_75;
L_bb_74:
    add4515153 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_95_0154 = add4515153;
    goto L_bb_75;
L_bb_75:
    if (((unsigned)EAX_95_0154 == 2)) {
        goto L_bb_77;
    } else {
        goto L_bb_76;
    }
L_bb_76:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_95_0154;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call4535155 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_78;
L_bb_77:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call4548156 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_78;
L_bb_78:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71DCU);
    call4561157 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71DCU));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_79;
L_bb_79:
    __try {
        frame0.var_m4C = 1;
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_mFC = (uint32_t)(uintptr_t)(&frame0.var_m4C);
        sub_401460((uint32_t)(uintptr_t)(&frame0.var_m4C), 0, 0);
        goto L_bb_79_seh_cont;
L_bb_79_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_80;
    } __except ((int32_t)sub_401530_seh_filter_4200898((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_82;
    }
L_bb_80:
    ld4611159 = frame0.var_m4C;
    EAX_109_0161 = ld4611159;
    goto L_bb_83;
L_bb_82:
    add4644160 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_109_0161 = add4644160;
    goto L_bb_83;
L_bb_83:
    if (((unsigned)EAX_109_0161 == 2)) {
        goto L_bb_85;
    } else {
        goto L_bb_84;
    }
L_bb_84:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_109_0161;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call4664162 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_86;
L_bb_85:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call4677163 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_86;
L_bb_86:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71ECU);
    call4690164 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71ECU));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_87;
L_bb_87:
    __try {
        *(uint32_t*)((char*)&frame0 + 44) = (uint32_t)(uintptr_t)(&frame0.var_m4C);
        *(uint32_t*)((char*)&frame0 + 40) = -1073741819;
        sub_4010C0(-1073741819, (uint32_t)(uintptr_t)(&frame0.var_m4C));
        goto L_bb_87_seh_cont;
L_bb_87_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_88;
    } __except ((int32_t)sub_401530_seh_filter_4201029((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_90;
    }
L_bb_88:
    ld4735166 = frame0.var_m4C;
    EAX_123_0168 = ld4735166;
    goto L_bb_91;
L_bb_90:
    sub4767167 = frame0.var_m4C - 1;
    frame0.var_m4C -= 1;
    EAX_123_0168 = sub4767167;
    goto L_bb_91;
L_bb_91:
    if (((unsigned)EAX_123_0168 == 0x62)) {
        goto L_bb_93;
    } else {
        goto L_bb_92;
    }
L_bb_92:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_123_0168;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call4787169 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_94;
L_bb_93:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call4800170 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_94;
L_bb_94:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71FCU);
    call4813171 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71FCU));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_95;
L_bb_95:
    __try {
        *(uint32_t*)((char*)&frame0 + 44) = (uint32_t)(uintptr_t)(&frame0.var_m4C);
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_mFC = (uint32_t)(uintptr_t)(&frame0.var_m4C);
        sub_401140((uint32_t)(uintptr_t)(&frame0.var_m4C), 0, (uint32_t)(uintptr_t)(&frame0.var_m4C));
        goto L_bb_95_seh_cont;
L_bb_95_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_96;
    } __except ((int32_t)sub_401530_seh_filter_4201158((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_98;
    }
L_bb_96:
    ld4866173 = frame0.var_m4C;
    EAX_137_0175 = ld4866173;
    goto L_bb_99;
L_bb_98:
    sub4899174 = frame0.var_m4C - 1;
    frame0.var_m4C -= 1;
    EAX_137_0175 = sub4899174;
    goto L_bb_99;
L_bb_99:
    if (((unsigned)EAX_137_0175 == 0x62)) {
        goto L_bb_101;
    } else {
        goto L_bb_100;
    }
L_bb_100:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_137_0175;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call4919176 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_102;
L_bb_101:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call4932177 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_102;
L_bb_102:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x720CU);
    call4945178 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x720CU));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_103;
L_bb_103:
    __try {
        *(uint32_t*)((char*)&frame0 + 44) = -1073741819;
        sub_401440(-1073741819);
        goto L_bb_103_seh_cont;
L_bb_103_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_104;
    } __except ((int32_t)sub_401530_seh_filter_4201288((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_106;
    }
L_bb_104:
    ld4979180 = frame0.var_m4C;
    EAX_161_0188 = ld4979180;
    goto L_bb_115;
L_bb_106:
    frame0.var_m4C += 1;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_107;
L_bb_107:
    __try {
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        sub_401440(0);
        goto L_bb_107_seh_cont;
L_bb_107_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_108;
    } __except ((int32_t)sub_401530_seh_filter_4201347((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_110;
    }
L_bb_108:
    ld5040182 = frame0.var_m4C;
    EAX_160_0187 = ld5040182;
    goto L_bb_114;
L_bb_110:
    ld5074183 = frame0.var_m4C;
    if (((unsigned)ld5074183 == 1)) {
        goto L_bb_112;
    } else {
        goto L_bb_111;
    }
L_bb_111:
    *(uint32_t *)((char*)&frame0 + 44) = ld5074183;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call5088184 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_113;
L_bb_112:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x721CU);
    call5101185 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x721CU));
    goto L_bb_113;
L_bb_113:
    add5117186 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_160_0187 = add5117186;
    goto L_bb_114;
L_bb_114:
    EAX_161_0188 = EAX_160_0187;
    goto L_bb_115;
L_bb_115:
    if (((unsigned)EAX_161_0188 == 2)) {
        goto L_bb_117;
    } else {
        goto L_bb_116;
    }
L_bb_116:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_161_0188;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call5137189 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_118;
L_bb_117:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call5150190 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_118;
L_bb_118:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x722CU);
    call5163191 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x722CU));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_119;
L_bb_119:
    __try {
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_mFC = (uint32_t)(uintptr_t)(&frame0.var_m4C);
        sub_401460((uint32_t)(uintptr_t)(&frame0.var_m4C), 0, 0);
        goto L_bb_119_seh_cont;
L_bb_119_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_120;
    } __except ((int32_t)sub_401530_seh_filter_4201520((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_122;
    }
L_bb_120:
    ld5209193 = frame0.var_m4C;
    EAX_186_0201 = ld5209193;
    goto L_bb_131;
L_bb_122:
    frame0.var_m4C += 1;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_123;
L_bb_123:
    __try {
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        sub_401440(0);
        goto L_bb_123_seh_cont;
L_bb_123_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_124;
    } __except ((int32_t)sub_401530_seh_filter_4201579((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_126;
    }
L_bb_124:
    ld5270195 = frame0.var_m4C;
    EAX_185_0200 = ld5270195;
    goto L_bb_130;
L_bb_126:
    ld5304196 = frame0.var_m4C;
    if (((unsigned)ld5304196 == 1)) {
        goto L_bb_128;
    } else {
        goto L_bb_127;
    }
L_bb_127:
    *(uint32_t *)((char*)&frame0 + 44) = ld5304196;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call5318197 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_129;
L_bb_128:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x721CU);
    call5331198 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x721CU));
    goto L_bb_129;
L_bb_129:
    add5347199 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_185_0200 = add5347199;
    goto L_bb_130;
L_bb_130:
    EAX_186_0201 = EAX_185_0200;
    goto L_bb_131;
L_bb_131:
    if (((unsigned)EAX_186_0201 == 2)) {
        goto L_bb_133;
    } else {
        goto L_bb_132;
    }
L_bb_132:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_186_0201;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call5367202 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_134;
L_bb_133:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call5380203 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_134;
L_bb_134:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x723CU);
    call5393204 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x723CU));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_135;
L_bb_135:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_136;
L_bb_136:
        __try {
            *(uint32_t*)((char*)&frame0 + 44) = -1073741819;
            sub_401440(-1073741819);
            goto L_bb_136_seh_cont;
L_bb_136_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_137;
        } __except ((int32_t)sub_401530_seh_filter_4201783((void *)GetExceptionInformation(), &frame0)) {
            neverd_seh_normal = 1;
            goto L_bb_142;
        }
L_bb_137:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_144_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 1;
        }
    }
L_bb_144_normal:
    frame0.var_m4C += 1;
    goto L_bb_138_finally_after;
L_bb_138_finally_after:
    ld5436206 = frame0.var_m4C;
    EAX_194_0207 = ld5436206;
    goto L_bb_139;
L_bb_139:
    if (((unsigned)EAX_194_0207 == 2)) {
        goto L_bb_145;
    } else {
        goto L_bb_140;
    }
L_bb_140:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_194_0207;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call5451208 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_146;
L_bb_142:
    neverd_seh_normal = 0;
    __try {
        ld5494209 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld5494209 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_144_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 1;
        }
    }
L_bb_144_local_unwind:
    frame0.var_m4C += 1;
    goto L_bb_143;
L_bb_143:
    ld5519210 = frame0.var_m4C;
    EAX_194_0207 = ld5519210;
    goto L_bb_139;
L_bb_145:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call5536211 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_146;
L_bb_146:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x724CU);
    call5549212 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x724CU));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_147;
L_bb_147:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_148;
L_bb_148:
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_152;
        #endif
        __try {
            frame0.var_m4C = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_150_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup954:
                goto seh_cleanup955;
seh_cleanup955:
                ld5583849 = frame0.var_m4C;
                goto seh_cleanup956;
seh_cleanup956:
                frame0.var_m4C = (ld5583849 + 1);
                EBP_51_0214 = (uint32_t)(uintptr_t)(&frame0.var_m74);
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_152;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_150_normal:
        neverd_seh_normal = 0;
        ld5583_normal213 = *((uint32_t volatile*)(&frame0.var_m4C));
        goto L_bb_151_normal;
L_bb_151_normal:
        frame0.var_m4C = (ld5583_normal213 + 1);
        EBP_51_0214 = (uint32_t)(uintptr_t)(&frame0.var_m74);
        goto L_bb_152;
L_bb_152:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_155_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 1;
        }
    }
L_bb_155_local_unwind:
    frame0.var_m4C += 1;
    goto L_bb_153;
L_bb_153:
    add5605215 = ((((EBP_51_0214 + -124) - 4) - 4) - 4) + 0xC;
    ld5611216 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0214 + 0x28))));
    if (((unsigned)ld5611216 == 3)) {
        goto L_bb_156;
    } else {
        goto L_bb_154;
    }
L_bb_154:
    sub5618217 = add5605215 - 4;
    *(uint32_t *)((void*)sub5618217) = ld5611216;
    *(uint32_t *)((void*)(sub5618217 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call5625218 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_157;
L_bb_156:
    *(uint32_t *)((void*)(add5605215 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call5651219 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_157;
L_bb_157:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x725CU);
    call5664220 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x725CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0214 + 0x28)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_158;
L_bb_158:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_159;
L_bb_159:
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_160;
L_bb_160:
            __try {
                *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_51_0214 + 0x28))) = 1;
                *(uint32_t*)((char*)&frame0 + 44) = -1073741675;
                sub_401440(-1073741675);
                goto L_bb_160_seh_cont;
L_bb_160_seh_cont:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                goto L_bb_161;
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                neverd_seh_normal = 1;
                goto L_bb_167;
            }
L_bb_161:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_169_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 1;
            }
        }
L_bb_169_normal:
        neverd_seh_normal = 0;
        ld5784_normal222 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld5784_normal222 + 1);
        neverd_seh_normal = 1;
        goto L_bb_163;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 1;
        }
    }
L_bb_163:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_170_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 1;
        }
    }
L_bb_170_normal:
    frame0.var_m4C += 1;
    goto L_bb_164_finally_after;
L_bb_164_finally_after:
    ld5723223 = frame0.var_m4C;
    if (((unsigned)ld5723223 == 4)) {
        goto L_bb_171;
    } else {
        goto L_bb_165;
    }
L_bb_165:
    *(uint32_t *)((char*)&frame0 + 44) = ld5723223;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call5736224 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_172;
L_bb_167:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld5753225 = *((uint32_t volatile*)(&frame0.var_m4C));
            frame0.var_m4C = (ld5753225 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_169_local_unwind;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 1;
            }
        }
L_bb_169_local_unwind:
        neverd_seh_normal = 0;
        ld5784_local_unwind226 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld5784_local_unwind226 + 1);
        goto L_bb_168;
L_bb_168:
        ld5778227 = *((uint32_t volatile*)(&frame0.var_m4C));
        neverd_seh_normal = 1;
        goto L_bb_163;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 1;
        }
    }
L_bb_171:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call5808228 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_172;
L_bb_172:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x726CU);
    call5821229 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x726CU));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_173;
L_bb_173:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_174;
L_bb_174:
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_178;
        #endif
        __try {
            frame0.var_m4C = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_176_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup961:
                goto seh_cleanup962;
seh_cleanup962:
                ld5856850 = frame0.var_m4C;
                goto seh_cleanup963;
seh_cleanup963:
                frame0.var_m4C = (ld5856850 + 1);
                EBP_57_0231 = (uint32_t)(uintptr_t)(&frame0.var_m74);
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_178;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_176_normal:
        neverd_seh_normal = 0;
        ld5856_normal230 = *((uint32_t volatile*)(&frame0.var_m4C));
        goto L_bb_177_normal;
L_bb_177_normal:
        frame0.var_m4C = (ld5856_normal230 + 1);
        EBP_57_0231 = (uint32_t)(uintptr_t)(&frame0.var_m74);
        goto L_bb_178;
L_bb_178:
        add5864232 = EBP_57_0231 + -124;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_179;
L_bb_179:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_183_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 1;
        }
    }
L_bb_183_normal:
    frame0.var_m4C += 1;
    goto L_bb_180_finally_after;
L_bb_180_finally_after:
    ld5879233 = *(uint32_t *)((void*)(EBP_57_0231 + 0x28));
    goto L_bb_181;
L_bb_181:
    if (((unsigned)ld5879233 == 3)) {
        goto L_bb_184;
    } else {
        goto L_bb_182;
    }
L_bb_182:
    sub5886234 = add5864232 - 4;
    *(uint32_t *)((void*)sub5886234) = ld5879233;
    *(uint32_t *)((void*)(sub5886234 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call5893235 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_185;
L_bb_184:
    *(uint32_t *)((void*)(add5864232 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call5919236 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_185;
L_bb_185:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x727CU);
    call5932237 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x727CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_186;
L_bb_186:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28))) = 1;
        add5953238 = EBP_57_0231 + 0x28;
        *(uint32_t*)((char*)&frame0 + 44) = add5953238;
        *(uint32_t*)((char*)&frame0 + 40) = -1073741819;
        sub_401270(-1073741819, add5953238);
        goto L_bb_186_seh_cont;
L_bb_186_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_190_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 1;
        }
    }
L_bb_190_normal:
    frame0.var_m4C += 1;
    goto L_bb_187_finally_after;
L_bb_187_finally_after:
    ld5991240 = *(uint32_t *)((void*)(EBP_57_0231 + 0x28));
    goto L_bb_188;
L_bb_188:
    if (((unsigned)ld5991240 == 4)) {
        goto L_bb_191;
    } else {
        goto L_bb_189;
    }
L_bb_189:
    *(uint32_t *)((char*)&frame0 + 44) = ld5991240;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call6004241 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_192;
L_bb_191:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call6030242 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_192;
L_bb_192:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x728CU);
    call6043243 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x728CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_193;
L_bb_193:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28))) = 1;
        add6064244 = EBP_57_0231 + 0x28;
        *(uint32_t*)((char*)&frame0 + 44) = add6064244;
        sub_401490(add6064244);
        goto L_bb_193_seh_cont;
L_bb_193_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_195_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 1;
        }
    }
L_bb_195_normal:
    frame0.var_m4C += 1;
    goto L_bb_193_finally_after;
L_bb_193_finally_after:
    ld6099246 = *(uint32_t *)((void*)(EBP_57_0231 + 0x28));
    if (((unsigned)ld6099246 == 5)) {
        goto L_bb_196;
    } else {
        goto L_bb_194;
    }
L_bb_194:
    *(uint32_t *)((char*)&frame0 + 44) = ld6099246;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call6112247 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_197;
L_bb_196:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call6144248 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_197;
L_bb_197:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x729CU);
    call6157249 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x729CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28)))) = 0;
    add6172250 = EBP_57_0231 + 0x2C;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U);
    frame0.var_mFC = -2;
    frame0.var_m100 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m104 = 3;
    frame0.var_m108 = add6172250;
    call6193251 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6172250), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U));
    goto L_bb_198;
L_bb_198:
    if (((unsigned)call6193251 == 0)) {
        goto L_bb_794;
    } else {
        goto L_bb_199;
    }
L_bb_199:
    add6217252 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28)))) = add6217252;
    if (((unsigned)add6217252 == 2)) {
        goto L_bb_201;
    } else {
        goto L_bb_200;
    }
L_bb_200:
    *(uint32_t *)((char*)&frame0 + 44) = add6217252;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call6236253 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_202;
L_bb_201:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call6249254 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_202;
L_bb_202:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72ACU);
    call6262255 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72ACU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28)))) = 0;
    add6277256 = EBP_57_0231 + 0x2C;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U);
    frame0.var_mFC = -2;
    frame0.var_m100 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m104 = 3;
    frame0.var_m108 = add6277256;
    call6298257 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6277256), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U));
    goto L_bb_203;
L_bb_203:
    if (((unsigned)call6298257 == 0)) {
        goto L_bb_795;
    } else {
        goto L_bb_204;
    }
L_bb_204:
    add6322258 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28)))) = add6322258;
    if (((unsigned)add6322258 == 3)) {
        goto L_bb_206;
    } else {
        goto L_bb_205;
    }
L_bb_205:
    *(uint32_t *)((char*)&frame0 + 44) = add6322258;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call6341259 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_207;
L_bb_206:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call6354260 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_207;
L_bb_207:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72BCU);
    call6367261 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72BCU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_seh_after_wait;
L_seh_after_wait:
    neverd_seh_normal = 0;
    __try {
        add6384262 = EBP_57_0231 + 0x2C;
        *(uint32_t*)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U);
        *(uint32_t*)((char*)&frame0 + 40) = 0x1D;
        frame0.var_mFC = (uint32_t)(void*)_seh_longjmp_unwind4;
        frame0.var_m100 = 3;
        frame0.var_m104 = add6384262;
        __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6384262), 3, (uint32_t)(void*)_seh_longjmp_unwind4, 0x1D, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U));
        goto L_bb_208;
L_bb_208:
        ld6421264 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28))) = (ld6421264 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_210_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup968:
            goto seh_cleanup969;
seh_cleanup969:
            add6478824 = frame0.var_m4C + 1;
            frame0.var_m4C += 1;
            if (((unsigned)add6478824 == 2)) {
                goto seh_cleanup970;
            } else {
                goto seh_cleanup971;
            }
seh_cleanup970:
            frame0.var_m4C = 3;
            *(uint32_t *)((char*)&frame0 + 44) = 1;
            *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 1);
            __builtin_unreachable();
seh_cleanup971:
            goto seh_cleanup_done972;
seh_cleanup_done972:;
        }
    }
L_bb_210_normal:
    add6478_normal265 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    if (((unsigned)add6478_normal265 == 2)) {
        goto L_bb_800_normal;
    } else {
        goto L_bb_208_finally_after;
    }
L_bb_800_normal:
    frame0.var_m4C = 3;
    *(uint32_t *)((char*)&frame0 + 44) = 1;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 1);
    __builtin_unreachable();
L_bb_208_finally_after:
    ld6442266 = *(uint32_t *)((void*)(EBP_57_0231 + 0x28));
    if (((unsigned)ld6442266 == 5)) {
        goto L_bb_212;
    } else {
        goto L_bb_209;
    }
L_bb_209:
    *(uint32_t *)((char*)&frame0 + 44) = ld6442266;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call6455267 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_213;
L_bb_212:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call6494268 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_213;
L_bb_213:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72CCU);
    call6507269 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72CCU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28)))) = 0;
    add6522270 = EBP_57_0231 + 0x2C;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U);
    frame0.var_mFC = -2;
    frame0.var_m100 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m104 = 3;
    frame0.var_m108 = add6522270;
    call6543271 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6522270), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U));
    goto L_bb_214;
L_bb_214:
    if (((unsigned)call6543271 == 0)) {
        goto L_bb_801;
    } else {
        goto L_bb_217;
    }
L_bb_216:
    add6567272 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_314_0274 = add6567272;
    goto L_bb_218;
L_bb_217:
    add6579273 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28)))) = add6579273;
    EAX_314_0274 = add6579273;
    goto L_bb_218;
L_bb_218:
    if (((unsigned)EAX_314_0274 == 3)) {
        goto L_bb_220;
    } else {
        goto L_bb_219;
    }
L_bb_219:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_314_0274;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call6599275 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_221;
L_bb_220:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call6612276 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_221;
L_bb_221:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72DCU);
    call6625277 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72DCU));
    frame0.var_m4C = 0;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U);
    frame0.var_mFC = -2;
    frame0.var_m100 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m104 = 3;
    frame0.var_m108 = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
    call6660278 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U));
    goto L_bb_222;
L_bb_222:
    if (((unsigned)call6660278 != 0)) {
        goto L_bb_235;
    } else {
        goto L_bb_223;
    }
L_bb_223:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_224;
L_bb_224:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_225;
L_bb_225:
        neverd_seh_normal = 0;
        __try {
            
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
                __try {
                    ld6679279 = *((uint32_t volatile*)(&frame0.var_m4C));
                    frame0.var_m4C = (ld6679279 + 1);
                    *(uint32_t*)((char*)&frame0 + 44) = call6660278;
                    *(uint32_t*)((char*)&frame0 + 40) = call6660278;
                    frame0.var_mFC = call6660278;
                    frame0.var_m100 = -1073741675;
                    ld6707280 = *((uint32_t volatile*)(&frame0.var_mFC));
                    memptr6711281 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 40));
                    ld6712282 = *((uint32_t volatile*)(memptr6711281));
                    memptr6716283 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 44));
                    ld6717284 = *((uint32_t volatile*)(memptr6716283));
                    RaiseException(-1073741675, ld6707280, ld6712282, (const uintptr_t *)(uintptr_t)(ld6717284));
                    goto L_bb_227_seh_cont;
L_bb_227_seh_cont:
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    neverd_seh_normal = 1;
                    goto L_bb_231_normal;
                } __finally {
                    if (!neverd_seh_normal) {
                        frame0.var_m4C += 1;
                    }
                }
L_bb_231_normal:
                neverd_seh_normal = 0;
                ld6762_normal286 = *((uint32_t volatile*)(&frame0.var_m4C));
                frame0.var_m4C = (ld6762_normal286 + 1);
                goto L_bb_229;
L_bb_229:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                neverd_seh_normal = 1;
                goto L_bb_806_normal;
            } __finally {
                if (!neverd_seh_normal) {
                    ld13034879 = frame0.var_m4C;
                    frame0.var_m4C = (ld13034879 + 1);
                    *(uint32_t *)((char*)&frame0 + 44) = 1;
                    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_806_normal:
            neverd_seh_normal = 0;
            ld13034_normal287 = *((uint32_t volatile*)(&frame0.var_m4C));
            goto L_bb_807_normal;
L_bb_807_normal:
            frame0.var_m4C = (ld13034_normal287 + 1);
            *(uint32_t*)((char*)&frame0 + 44) = 1;
            *(uint32_t*)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 1);
            __builtin_unreachable();
L_bb_807_normal_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 1;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_234;
    }
L_bb_234:
    add6789288 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_333_0290 = add6789288;
    goto L_bb_236;
L_bb_235:
    add6801289 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_333_0290 = add6801289;
    goto L_bb_236;
L_bb_236:
    if (((unsigned)EAX_333_0290 == 5)) {
        goto L_bb_238;
    } else {
        goto L_bb_237;
    }
L_bb_237:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_333_0290;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call6821291 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_239;
L_bb_238:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call6834292 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_239;
L_bb_239:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72ECU);
    call6847293 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72ECU));
    frame0.var_m4C = 0;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U);
    frame0.var_mFC = -2;
    frame0.var_m100 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m104 = 3;
    frame0.var_m108 = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
    call6882294 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U));
    goto L_bb_240;
L_bb_240:
    if (((unsigned)call6882294 == 0)) {
        goto L_bb_808;
    } else {
        goto L_bb_245;
    }
L_bb_244:
    add6932295 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_352_0297 = add6932295;
    goto L_bb_246;
L_bb_245:
    add6944296 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_352_0297 = add6944296;
    goto L_bb_246;
L_bb_246:
    if (((unsigned)EAX_352_0297 == 7)) {
        goto L_bb_248;
    } else {
        goto L_bb_247;
    }
L_bb_247:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_352_0297;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call6964298 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_249;
L_bb_248:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call6977299 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_249;
L_bb_249:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72FCU);
    call6990300 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72FCU));
    frame0.var_m4C = 0;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U);
    frame0.var_mFC = -2;
    frame0.var_m100 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m104 = 3;
    frame0.var_m108 = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
    call7025301 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U));
    goto L_bb_250;
L_bb_250:
    if (((unsigned)call7025301 == 0)) {
        goto L_bb_812;
    } else {
        goto L_bb_255;
    }
L_bb_254:
    add7075302 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_368_0304 = add7075302;
    goto L_bb_256;
L_bb_255:
    add7087303 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_368_0304 = add7087303;
    goto L_bb_256;
L_bb_256:
    if (((unsigned)EAX_368_0304 == 8)) {
        goto L_bb_258;
    } else {
        goto L_bb_257;
    }
L_bb_257:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_368_0304;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call7107305 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_259;
L_bb_258:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call7120306 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_259;
L_bb_259:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x730CU);
    call7133307 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x730CU));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_260;
L_bb_260:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_261;
L_bb_261:
        __try {
            ld7153308 = *((uint32_t volatile*)(&frame0.var_m4C));
            frame0.var_m4C = (ld7153308 + 1);
            *(uint32_t*)((char*)&frame0 + 44) = (uint32_t)(uintptr_t)(&frame0.var_m4C);
            sub_401330((uint32_t)(uintptr_t)(&frame0.var_m4C));
            goto L_bb_261_seh_cont;
L_bb_261_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_265;
        } __except ((int32_t)sub_401530_seh_filter_4203559((void *)GetExceptionInformation(), &frame0)) {
            goto L_bb_263;
        }
L_bb_263:
        ld7219310 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld7219310 + 2);
        goto L_bb_265;
L_bb_265:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_266;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_268;
    }
L_bb_266:
    ld7232311 = frame0.var_m4C;
    EAX_386_0313 = ld7232311;
    goto L_bb_269;
L_bb_268:
    add7239312 = frame0.var_m4C + 3;
    frame0.var_m4C += 3;
    EAX_386_0313 = add7239312;
    goto L_bb_269;
L_bb_269:
    if (((unsigned)EAX_386_0313 == 0x37)) {
        goto L_bb_271;
    } else {
        goto L_bb_270;
    }
L_bb_270:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_386_0313;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call7259314 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_272;
L_bb_271:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call7272315 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_272;
L_bb_272:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x731CU);
    call7285316 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x731CU));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_273;
L_bb_273:
    __try {
        frame0.var_m4C = 1;
        *(uint32_t*)((char*)&frame0 + 44) = (uint32_t)(uintptr_t)(&frame0.var_m4C);
        *(uint32_t*)((char*)&frame0 + 40) = 0x10000;
        frame0.var_mFC = 0x7FFF0000;
        sub_4010A0(0x7FFF0000, 0x10000, (uint32_t)(uintptr_t)(&frame0.var_m4C));
        goto L_bb_273_seh_cont;
L_bb_273_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_274;
    } __except ((int32_t)sub_401530_seh_filter_4203736((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_276;
    }
L_bb_274:
    ld7337318 = frame0.var_m4C;
    EAX_400_0320 = ld7337318;
    goto L_bb_277;
L_bb_276:
    add7370319 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_400_0320 = add7370319;
    goto L_bb_277;
L_bb_277:
    if (((unsigned)EAX_400_0320 == 2)) {
        goto L_bb_279;
    } else {
        goto L_bb_278;
    }
L_bb_278:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_400_0320;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call7390321 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_280;
L_bb_279:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call7403322 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_280;
L_bb_280:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU);
    call7416323 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU));
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x733CU);
    call7429324 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x733CU));
    frame0.var_mFC = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7348U);
    call7442325 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7348U));
    frame0.var_m4C = 0;
    DL_192_0_low326 = 0;
    EDX_192_0327 = 0;
    ECX_207_0328 = 0;
    EAX_408_0329 = 0;
    goto L_bb_281;
L_bb_281:
    frame0.var_m50 = ECX_207_0328;
    if ((10 <= (unsigned)EDX_192_0327)) {
        goto L_bb_292;
    } else {
        goto L_bb_282;
    }
L_bb_282:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_283;
L_bb_283:
    __try {
        if (DL_192_0_low326) {
            goto L_bb_286;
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
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_288;
    }
L_bb_285:
    ld7470330 = frame0.var_m4C;
    ECX_225_0337 = ECX_207_0328;
    EAX_435_0338 = ld7470330;
    goto L_bb_291;
L_bb_286:
    __try {
        add7471331 = EAX_408_0329 + 1;
        frame0.var_m4C = add7471331;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_46_2;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_288;
    }
L_bb_288:
    ld7482332 = frame0.var_m4C;
    goto L_bb_289;
L_bb_289:
    ld7489333 = frame0.var_m50;
    ECX_224_0334 = ld7489333;
    EAX_433_0335 = (ld7482332 + 0x28);
    goto L_bb_290;
L_seh_try_end_46_2:
    __try {
        ECX_224_0334 = ECX_207_0328;
        EAX_433_0335 = add7471331;
        goto L_bb_290;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_288;
    }
L_bb_290:
    add7492336 = EAX_433_0335 + 2;
    frame0.var_m4C = add7492336;
    ECX_225_0337 = ECX_224_0334;
    EAX_435_0338 = add7492336;
    goto L_bb_291;
L_bb_291:
    add7497339 = ECX_225_0337 + 1;
    DL_192_0_low326 = ((uint8_t)(add7497339) & 0x1);
    EDX_192_0327 = add7497339;
    ECX_207_0328 = add7497339;
    EAX_408_0329 = EAX_435_0338;
    goto L_bb_281;
L_bb_292:
    if (((unsigned)EAX_408_0329 == 0xF)) {
        goto L_bb_294;
    } else {
        goto L_bb_293;
    }
L_bb_293:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_408_0329;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call7513340 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_295;
L_bb_294:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call7526341 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_295;
L_bb_295:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7358U);
    call7539342 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7358U));
    frame0.var_m4C = 0;
    CL_201_0_low343 = 0;
    ESI_17_0344 = 0;
    ECX_213_0345 = 0;
    EAX_416_0346 = 0;
    goto L_bb_296;
L_bb_296:
    frame0.var_m50 = ESI_17_0344;
    if ((10 <= (unsigned)ECX_213_0345)) {
        goto L_bb_305;
    } else {
        goto L_bb_297;
    }
L_bb_297:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_298;
L_bb_298:
    neverd_seh_normal = 0;
    __try {
        if (CL_201_0_low343) {
            neverd_seh_normal = 1;
            goto L_bb_301;
        } else {
            goto L_bb_299;
        }
L_bb_299:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_304_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 2;
        }
    }
L_bb_304_local_unwind:
    frame0.var_m4C += 2;
    goto L_bb_300;
L_bb_300:
    ld7583347 = frame0.var_m4C;
    EAX_424_0349 = ld7583347;
    goto L_bb_303;
L_bb_301:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m4C = (EAX_416_0346 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_304_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 2;
        }
    }
L_bb_304_normal:
    frame0.var_m4C += 2;
    goto L_bb_302_finally_after;
L_bb_302_finally_after:
    add7608348 = frame0.var_m4C + 3;
    frame0.var_m4C += 3;
    EAX_424_0349 = add7608348;
    goto L_bb_303;
L_bb_303:
    add7615350 = ESI_17_0344 + 1;
    CL_201_0_low343 = ((uint8_t)(add7615350) & 0x1);
    ESI_17_0344 = add7615350;
    ECX_213_0345 = add7615350;
    EAX_416_0346 = EAX_424_0349;
    goto L_bb_296;
L_bb_305:
    if (((unsigned)EAX_416_0346 == 0x28)) {
        goto L_bb_307;
    } else {
        goto L_bb_306;
    }
L_bb_306:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_416_0346;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call7650351 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_308;
L_bb_307:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call7663352 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_308;
L_bb_308:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7368U);
    call7676353 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7368U));
    frame0.var_m4C = 0;
    DL_209_0_low354 = 0;
    EDX_209_0355 = 0;
    ECX_227_0356 = 0;
    EAX_438_0357 = 0;
    goto L_bb_309;
L_bb_309:
    frame0.var_m50 = ECX_227_0356;
    if ((10 <= (unsigned)EDX_209_0355)) {
        goto L_bb_325;
    } else {
        goto L_bb_310;
    }
L_bb_310:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_311;
L_bb_311:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_312;
L_bb_312:
        __try {
            if (DL_209_0_low354) {
                goto L_bb_315;
            } else {
                goto L_bb_313;
            }
L_bb_313:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_314;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_317;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_321;
    }
L_bb_314:
    ld7706358 = frame0.var_m4C;
    ECX_248_0371 = ECX_227_0356;
    EAX_473_0372 = ld7706358;
    goto L_bb_324;
L_bb_315:
    __try {
        __try {
            add7707359 = EAX_438_0357 + 1;
            frame0.var_m4C = add7707359;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_seh_try_end_49_2;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_317;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_321;
    }
L_bb_317:
    __try {
        ld7718360 = *((uint32_t volatile*)(&frame0.var_m4C));
        add7719361 = ld7718360 + 10;
        frame0.var_m4C = add7719361;
        goto L_bb_318;
L_bb_318:
        ld7730362 = *((uint32_t volatile*)(&frame0.var_m50));
        ECX_245_0363 = ld7730362;
        EAX_466_0364 = add7719361;
        goto L_bb_319;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_321;
    }
L_seh_try_end_49_2:
    __try {
        __try {
            ECX_245_0363 = ECX_227_0356;
            EAX_466_0364 = add7707359;
            goto L_bb_319;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_317;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_321;
    }
L_bb_319:
    __try {
        add7734365 = EAX_466_0364 + 2;
        frame0.var_m4C = add7734365;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_48_3;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_321;
    }
L_bb_321:
    ld7744366 = frame0.var_m4C;
    goto L_bb_322;
L_bb_322:
    ld7751367 = frame0.var_m50;
    ECX_247_0368 = ld7751367;
    EAX_471_0369 = (ld7744366 + 0x14);
    goto L_bb_323;
L_seh_try_end_48_3:
    __try {
        ECX_247_0368 = ECX_245_0363;
        EAX_471_0369 = add7734365;
        goto L_bb_323;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_321;
    }
L_bb_323:
    add7754370 = EAX_471_0369 + 3;
    frame0.var_m4C = add7754370;
    ECX_248_0371 = ECX_247_0368;
    EAX_473_0372 = add7754370;
    goto L_bb_324;
L_bb_324:
    add7759373 = ECX_248_0371 + 1;
    DL_209_0_low354 = ((uint8_t)(add7759373) & 0x1);
    EDX_209_0355 = add7759373;
    ECX_227_0356 = add7759373;
    EAX_438_0357 = EAX_473_0372;
    goto L_bb_309;
L_bb_325:
    if (((unsigned)EAX_438_0357 == 0x1E)) {
        goto L_bb_327;
    } else {
        goto L_bb_326;
    }
L_bb_326:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_438_0357;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call7775374 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_328;
L_bb_327:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call7788375 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_328;
L_bb_328:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7378U);
    call7801376 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7378U));
    frame0.var_m4C = 0;
    CL_221_0_low377 = 0;
    ESI_24_0378 = 0;
    ECX_233_0379 = 0;
    EAX_446_0380 = 0;
    goto L_bb_329;
L_bb_329:
    frame0.var_m50 = ESI_24_0378;
    if ((10 <= (unsigned)ECX_233_0379)) {
        goto L_bb_341;
    } else {
        goto L_bb_330;
    }
L_bb_330:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_331;
L_bb_331:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_332;
L_bb_332:
        __try {
            if (CL_221_0_low377) {
                neverd_seh_normal = 1;
                goto L_bb_335;
            } else {
                goto L_bb_333;
            }
L_bb_333:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_339_local_unwind;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 2;
            }
        }
L_bb_339_local_unwind:
        neverd_seh_normal = 0;
        ld7905_local_unwind381 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld7911_local_unwind382 = *((uint32_t volatile*)(&frame0.var_m50));
        frame0.var_m4C = (ld7905_local_unwind381 + 2);
        neverd_seh_normal = 1;
        goto L_bb_340_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 4;
        }
    }
L_bb_340_local_unwind:
    frame0.var_m4C += 4;
    goto L_bb_334;
L_bb_334:
    ld7845383 = frame0.var_m4C;
    EAX_457_0388 = ld7845383;
    goto L_bb_338;
L_bb_335:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m4C = (EAX_446_0380 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_339_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 2;
            }
        }
L_bb_339_normal:
        neverd_seh_normal = 0;
        ld7905_normal384 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld7911_normal385 = *((uint32_t volatile*)(&frame0.var_m50));
        frame0.var_m4C = (ld7905_normal384 + 2);
        goto L_bb_336_finally_after;
L_bb_336_finally_after:
        ld7869386 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld7869386 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_340_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 4;
        }
    }
L_bb_340_normal:
    frame0.var_m4C += 4;
    goto L_bb_337_finally_after;
L_bb_337_finally_after:
    add7891387 = frame0.var_m4C + 5;
    frame0.var_m4C += 5;
    EAX_457_0388 = add7891387;
    goto L_bb_338;
L_bb_338:
    add7898389 = ESI_24_0378 + 1;
    CL_221_0_low377 = ((uint8_t)(add7898389) & 0x1);
    ESI_24_0378 = add7898389;
    ECX_233_0379 = add7898389;
    EAX_446_0380 = EAX_457_0388;
    goto L_bb_329;
L_bb_341:
    if (((unsigned)EAX_446_0380 == 0x69)) {
        goto L_bb_343;
    } else {
        goto L_bb_342;
    }
L_bb_342:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_446_0380;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call7952390 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_344;
L_bb_343:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call7965391 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_344;
L_bb_344:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7388U);
    call7978392 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7388U));
    DL_228_0_low393 = 0;
    EDX_228_0394 = 0;
    ECX_250_0395 = 0;
    EAX_478_0396 = 0;
    goto L_bb_345;
L_bb_345:
    frame0.var_m50 = ECX_250_0395;
    frame0.var_m4C = EAX_478_0396;
    if ((10 <= (unsigned)EDX_228_0394)) {
        goto L_bb_354;
    } else {
        goto L_bb_346;
    }
L_bb_346:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_347;
L_bb_347:
    neverd_seh_normal = 0;
    #if defined(__clang__) && defined(_MSC_VER)
    {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_353;
    #endif
    __try {
        if (DL_228_0_low393) {
            goto L_bb_349;
        } else {
            goto L_bb_348;
        }
L_bb_348:
        frame0.var_m4C = (EAX_478_0396 + 1);
        goto L_bb_349;
L_bb_349:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_351_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup980:
            goto seh_cleanup981;
seh_cleanup981:
            ld8032825 = frame0.var_m4C;
            ld8038826 = frame0.var_m50;
            goto seh_cleanup982;
seh_cleanup982:
            EAX_488_0399 = (ld8032825 + 2);
            t74_204_0400 = ld8038826;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_353;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_351_normal:
    ld8032_normal397 = frame0.var_m4C;
    ld8038_normal398 = frame0.var_m50;
    goto L_bb_352_normal;
L_bb_352_normal:
    EAX_488_0399 = (ld8032_normal397 + 2);
    t74_204_0400 = ld8038_normal398;
    goto L_bb_353;
L_bb_353:
    add8041401 = t74_204_0400 + 1;
    DL_228_0_low393 = ((uint8_t)(add8041401) & 0x1);
    EDX_228_0394 = add8041401;
    ECX_250_0395 = add8041401;
    EAX_478_0396 = EAX_488_0399;
    goto L_bb_345;
L_bb_354:
    if (((unsigned)EAX_478_0396 == 0x19)) {
        goto L_bb_356;
    } else {
        goto L_bb_355;
    }
L_bb_355:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_478_0396;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call8057402 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_357;
L_bb_356:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call8070403 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_357;
L_bb_357:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7398U);
    call8083404 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7398U));
    frame0.var_m4C = 0;
    CL_247_0_low405 = 0;
    ESI_33_0406 = 0;
    ECX_259_0407 = 0;
    EAX_489_0408 = 0;
    goto L_bb_358;
L_bb_358:
    frame0.var_m50 = ESI_33_0406;
    if ((10 <= (unsigned)ECX_259_0407)) {
        goto L_bb_371;
    } else {
        goto L_bb_359;
    }
L_bb_359:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_360;
L_bb_360:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_361;
L_bb_361:
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_367;
        #endif
        __try {
            if (CL_247_0_low405) {
                goto L_bb_363;
            } else {
                goto L_bb_362;
            }
L_bb_362:
            frame0.var_m4C = (EAX_489_0408 + 1);
            goto L_bb_363;
L_bb_363:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_365_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup984:
                goto seh_cleanup985;
seh_cleanup985:
                ld8132851 = frame0.var_m4C;
                ld8138852 = frame0.var_m50;
                goto seh_cleanup986;
seh_cleanup986:
                frame0.var_m4C = (ld8132851 + 2);
                t74_207_0411 = ld8138852;
                EBP_100_0412 = (uint32_t)(uintptr_t)(&frame0.var_m74);
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_367;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_365_normal:
        neverd_seh_normal = 0;
        ld8132_normal409 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld8138_normal410 = *((uint32_t volatile*)(&frame0.var_m50));
        goto L_bb_366_normal;
L_bb_366_normal:
        frame0.var_m4C = (ld8132_normal409 + 2);
        t74_207_0411 = ld8138_normal410;
        EBP_100_0412 = (uint32_t)(uintptr_t)(&frame0.var_m74);
        goto L_bb_367;
L_bb_367:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_369_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 5;
        }
    }
L_bb_369_local_unwind:
    frame0.var_m4C += 5;
    goto L_bb_368;
L_bb_368:
    ld8165413 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0412 + 0x28))));
    goto L_bb_370;
L_bb_370:
    add8180414 = t74_207_0411 + 1;
    CL_247_0_low405 = ((uint8_t)(add8180414) & 0x1);
    ESI_33_0406 = add8180414;
    ECX_259_0407 = add8180414;
    EAX_489_0408 = ld8165413;
    goto L_bb_358;
L_bb_371:
    if (((unsigned)EAX_489_0408 == 0x4B)) {
        goto L_bb_373;
    } else {
        goto L_bb_372;
    }
L_bb_372:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_489_0408;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call8195415 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_374;
L_bb_373:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call8208416 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_374;
L_bb_374:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A8U);
    call8221417 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A8U));
    DL_243_0_low418 = 0;
    EDX_243_0419 = 0;
    ECX_268_0420 = 0;
    EAX_505_0421 = 0;
    goto L_bb_375;
L_bb_375:
    frame0.var_m50 = ECX_268_0420;
    frame0.var_m4C = EAX_505_0421;
    if ((10 <= (unsigned)EDX_243_0419)) {
        goto L_bb_387;
    } else {
        goto L_bb_376;
    }
L_bb_376:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_377;
L_bb_377:
    neverd_seh_normal = 0;
    #if defined(__clang__) && defined(_MSC_VER)
    {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_386;
    #endif
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_378;
L_bb_378:
        __try {
            if (DL_243_0_low418) {
                goto L_bb_380;
            } else {
                goto L_bb_379;
            }
L_bb_379:
            frame0.var_m4C = (EAX_505_0421 + 1);
            goto L_bb_380;
L_bb_380:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_383_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 2;
            }
        }
L_bb_383_normal:
        neverd_seh_normal = 0;
        ld8296_normal422 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld8302_normal423 = *((uint32_t volatile*)(&frame0.var_m50));
        frame0.var_m4C = (ld8296_normal422 + 2);
        goto L_bb_381_finally_after;
L_bb_381_finally_after:
        ld8274424 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld8274424 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_384_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup990:
            goto seh_cleanup991;
seh_cleanup991:
            ld8315827 = frame0.var_m4C;
            ld8321828 = frame0.var_m50;
            goto seh_cleanup992;
seh_cleanup992:
            EAX_520_0427 = (ld8315827 + 5);
            t74_215_0428 = ld8321828;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_386;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_384_normal:
    ld8315_normal425 = frame0.var_m4C;
    ld8321_normal426 = frame0.var_m50;
    goto L_bb_385_normal;
L_bb_385_normal:
    EAX_520_0427 = (ld8315_normal425 + 5);
    t74_215_0428 = ld8321_normal426;
    goto L_bb_386;
L_bb_386:
    add8324429 = t74_215_0428 + 1;
    DL_243_0_low418 = ((uint8_t)(add8324429) & 0x1);
    EDX_243_0419 = add8324429;
    ECX_268_0420 = add8324429;
    EAX_505_0421 = EAX_520_0427;
    goto L_bb_375;
L_bb_387:
    if (((unsigned)EAX_505_0421 == 0x73)) {
        goto L_bb_389;
    } else {
        goto L_bb_388;
    }
L_bb_388:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_505_0421;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call8339430 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_390;
L_bb_389:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call8352431 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_390;
L_bb_390:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B8U);
    call8365432 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B8U));
    DL_252_0_low433 = 0;
    EDX_252_0434 = 0;
    ESI_38_0435 = 0;
    ECX_279_0436 = 0;
    EAX_521_0437 = 0;
    goto L_bb_391;
L_bb_391:
    frame0.var_m50 = ECX_279_0436;
    frame0.var_m4C = EAX_521_0437;
    if ((10 <= (unsigned)EDX_252_0434)) {
        goto L_bb_391_phi_bb_396;
    } else {
        goto L_bb_392;
    }
L_bb_392:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_393;
L_bb_393:
    __try {
        if (((uint8_t)((uint8_t)(((uint8_t)(DL_252_0_low433) & 0x1))) == (uint8_t)(0))) {
            goto L_bb_398;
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
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_400;
    }
L_bb_395:
    ld8398438 = frame0.var_m4C;
    EAX_524_0439 = ld8398438;
    goto L_bb_396;
L_bb_391_phi_bb_396:
    EAX_524_0439 = EAX_521_0437;
    goto L_bb_396;
L_bb_396:
    if (((unsigned)EAX_524_0439 == 3)) {
        goto L_bb_403;
    } else {
        goto L_bb_397;
    }
L_bb_397:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_524_0439;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call8411440 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_404;
L_bb_398:
    __try {
        add8421441 = ESI_38_0435 + 1;
        frame0.var_m4C = add8421441;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_57_2;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_400;
    }
L_bb_400:
    ld8434442 = frame0.var_m4C;
    goto L_bb_401;
L_bb_401:
    ld8441443 = frame0.var_m50;
    ECX_297_0444 = ld8441443;
    EAX_547_0445 = (ld8434442 + 0x28);
    goto L_bb_402;
L_seh_try_end_57_2:
    __try {
        ECX_297_0444 = ECX_279_0436;
        EAX_547_0445 = add8421441;
        goto L_bb_402;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_400;
    }
L_bb_402:
    add8442446 = EAX_547_0445 + 2;
    add8443447 = ECX_297_0444 + 1;
    DL_252_0_low433 = ((uint8_t)(add8443447) & 0x1);
    EDX_252_0434 = add8443447;
    ESI_38_0435 = add8442446;
    ECX_279_0436 = add8443447;
    EAX_521_0437 = add8442446;
    goto L_bb_391;
L_bb_403:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call8448448 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_404;
L_bb_404:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C8U);
    call8461449 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C8U));
    DL_258_0_low450 = 0;
    EDX_258_0451 = 0;
    ESI_40_0452 = 0;
    ECX_285_0453 = 0;
    EAX_530_0454 = 0;
    goto L_bb_405;
L_bb_405:
    frame0.var_m50 = ECX_285_0453;
    frame0.var_m4C = EAX_530_0454;
    if ((10 <= (unsigned)EDX_258_0451)) {
        goto L_bb_405_phi_bb_410;
    } else {
        goto L_bb_406;
    }
L_bb_406:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_407;
L_bb_407:
    neverd_seh_normal = 0;
    __try {
        if (((uint8_t)((uint8_t)(((uint8_t)(DL_258_0_low450) & 0x1))) == (uint8_t)(0))) {
            neverd_seh_normal = 1;
            goto L_bb_412;
        } else {
            goto L_bb_408;
        }
L_bb_408:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_414_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 2;
        }
    }
L_bb_414_local_unwind:
    frame0.var_m4C += 2;
    goto L_bb_409;
L_bb_409:
    ld8510455 = frame0.var_m4C;
    EAX_538_0456 = ld8510455;
    goto L_bb_410;
L_bb_405_phi_bb_410:
    EAX_538_0456 = EAX_530_0454;
    goto L_bb_410;
L_bb_410:
    if (((unsigned)EAX_538_0456 == 8)) {
        goto L_bb_415;
    } else {
        goto L_bb_411;
    }
L_bb_411:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_538_0456;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call8524457 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_416;
L_bb_412:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m4C = (ESI_40_0452 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_414_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 2;
        }
    }
L_bb_414_normal:
    frame0.var_m4C += 2;
    goto L_bb_413_finally_after;
L_bb_413_finally_after:
    add8568458 = frame0.var_m4C + 3;
    add8569459 = frame0.var_m50 + 1;
    DL_258_0_low450 = ((uint8_t)(add8569459) & 0x1);
    EDX_258_0451 = add8569459;
    ESI_40_0452 = add8568458;
    ECX_285_0453 = add8569459;
    EAX_530_0454 = add8568458;
    goto L_bb_405;
L_bb_415:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call8593460 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_416;
L_bb_416:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D8U);
    call8606461 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D8U));
    DL_270_0_low462 = 0;
    EDX_270_0463 = 0;
    ECX_300_0464 = 0;
    EAX_551_0465 = 0;
    goto L_bb_417;
L_bb_417:
    frame0.var_m50 = ECX_300_0464;
    frame0.var_m4C = EAX_551_0465;
    if ((10 <= (unsigned)EDX_270_0463)) {
        goto L_bb_417_phi_bb_423;
    } else {
        goto L_bb_418;
    }
L_bb_418:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_419;
L_bb_419:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_420;
L_bb_420:
        __try {
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_270_0_low462) & 0x1))) == (uint8_t)(0))) {
                goto L_bb_425;
            } else {
                goto L_bb_421;
            }
L_bb_421:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_422;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_427;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_431;
    }
L_bb_422:
    ld8639466 = frame0.var_m4C;
    EAX_554_0467 = ld8639466;
    goto L_bb_423;
L_bb_417_phi_bb_423:
    EAX_554_0467 = EAX_551_0465;
    goto L_bb_423;
L_bb_423:
    if (((unsigned)EAX_554_0467 == 6)) {
        goto L_bb_434;
    } else {
        goto L_bb_424;
    }
L_bb_424:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_554_0467;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call8652468 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_435;
L_bb_425:
    __try {
        __try {
            add8663469 = EAX_551_0465 + 1;
            frame0.var_m4C = add8663469;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_seh_try_end_60_2;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_427;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_431;
    }
L_bb_427:
    __try {
        ld8674470 = *((uint32_t volatile*)(&frame0.var_m4C));
        add8675471 = ld8674470 + 10;
        frame0.var_m4C = add8675471;
        goto L_bb_428;
L_bb_428:
        ld8686472 = *((uint32_t volatile*)(&frame0.var_m50));
        ECX_319_0473 = ld8686472;
        EAX_581_0474 = add8675471;
        goto L_bb_429;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_431;
    }
L_seh_try_end_60_2:
    __try {
        __try {
            ECX_319_0473 = ECX_300_0464;
            EAX_581_0474 = add8663469;
            goto L_bb_429;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_427;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_431;
    }
L_bb_429:
    __try {
        add8689475 = EAX_581_0474 + 2;
        frame0.var_m4C = add8689475;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_59_3;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_431;
    }
L_bb_431:
    ld8699476 = frame0.var_m4C;
    goto L_bb_432;
L_bb_432:
    ld8706477 = frame0.var_m50;
    ECX_321_0478 = ld8706477;
    EAX_586_0479 = (ld8699476 + 0x14);
    goto L_bb_433;
L_seh_try_end_59_3:
    __try {
        ECX_321_0478 = ECX_319_0473;
        EAX_586_0479 = add8689475;
        goto L_bb_433;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_431;
    }
L_bb_433:
    add8708480 = ECX_321_0478 + 1;
    DL_270_0_low462 = ((uint8_t)(add8708480) & 0x1);
    EDX_270_0463 = add8708480;
    ECX_300_0464 = add8708480;
    EAX_551_0465 = (EAX_586_0479 + 3);
    goto L_bb_417;
L_bb_434:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call8713481 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_435;
L_bb_435:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E8U);
    call8726482 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E8U));
    DL_276_0_low483 = 0;
    EDX_276_0484 = 0;
    ESI_46_0485 = 0;
    ECX_306_0486 = 0;
    EAX_560_0487 = 0;
    goto L_bb_436;
L_bb_436:
    frame0.var_m50 = ECX_306_0486;
    frame0.var_m4C = EAX_560_0487;
    if ((10 <= (unsigned)EDX_276_0484)) {
        goto L_bb_436_phi_bb_442;
    } else {
        goto L_bb_437;
    }
L_bb_437:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_438;
L_bb_438:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_439;
L_bb_439:
        __try {
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_276_0_low483) & 0x1))) == (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_444;
            } else {
                goto L_bb_440;
            }
L_bb_440:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_447_local_unwind;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 2;
            }
        }
L_bb_447_local_unwind:
        neverd_seh_normal = 0;
        ld8862_local_unwind488 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld8868_local_unwind489 = *((uint32_t volatile*)(&frame0.var_m50));
        frame0.var_m4C = (ld8862_local_unwind488 + 2);
        neverd_seh_normal = 1;
        goto L_bb_448_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 4;
        }
    }
L_bb_448_local_unwind:
    frame0.var_m4C += 4;
    goto L_bb_441;
L_bb_441:
    ld8775490 = frame0.var_m4C;
    EAX_571_0491 = ld8775490;
    goto L_bb_442;
L_bb_436_phi_bb_442:
    EAX_571_0491 = EAX_560_0487;
    goto L_bb_442;
L_bb_442:
    if (((unsigned)EAX_571_0491 == 0x15)) {
        goto L_bb_449;
    } else {
        goto L_bb_443;
    }
L_bb_443:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_571_0491;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call8789492 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_450;
L_bb_444:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m4C = (ESI_46_0485 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_447_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 2;
            }
        }
L_bb_447_normal:
        neverd_seh_normal = 0;
        ld8862_normal493 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld8868_normal494 = *((uint32_t volatile*)(&frame0.var_m50));
        frame0.var_m4C = (ld8862_normal493 + 2);
        goto L_bb_445_finally_after;
L_bb_445_finally_after:
        ld8827495 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld8827495 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_448_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 4;
        }
    }
L_bb_448_normal:
    frame0.var_m4C += 4;
    goto L_bb_446_finally_after;
L_bb_446_finally_after:
    add8854496 = frame0.var_m4C + 5;
    add8855497 = frame0.var_m50 + 1;
    DL_276_0_low483 = ((uint8_t)(add8855497) & 0x1);
    EDX_276_0484 = add8855497;
    ESI_46_0485 = add8854496;
    ECX_306_0486 = add8855497;
    EAX_560_0487 = add8854496;
    goto L_bb_436;
L_bb_449:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call8898498 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_450;
L_bb_450:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F8U);
    call8911499 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F8U));
    frame0.var_m4C = 0;
    frame0.var_m50 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_451;
L_bb_451:
    neverd_seh_normal = 0;
    #if defined(__clang__) && defined(_MSC_VER)
    {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_455;
    #endif
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_453_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup997:
            goto seh_cleanup998;
seh_cleanup998:
            ld8946829 = frame0.var_m4C;
            goto seh_cleanup999;
seh_cleanup999:
            add8947830 = ld8946829 + 2;
            frame0.var_m4C = add8947830;
            EAX_593_0502 = add8947830;
            EBP_116_0503 = (uint32_t)(uintptr_t)(&frame0.var_m74);
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_455;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_453_normal:
    ld8946_normal500 = frame0.var_m4C;
    goto L_bb_454_normal;
L_bb_454_normal:
    add8947_normal501 = ld8946_normal500 + 2;
    frame0.var_m4C = add8947_normal501;
    EAX_593_0502 = add8947_normal501;
    EBP_116_0503 = (uint32_t)(uintptr_t)(&frame0.var_m74);
    goto L_bb_455;
L_bb_455:
    add8954504 = EBP_116_0503 + -124;
    if (((unsigned)EAX_593_0502 == 2)) {
        goto L_bb_457;
    } else {
        goto L_bb_456;
    }
L_bb_456:
    sub8961505 = add8954504 - 4;
    *(uint32_t *)((void*)sub8961505) = EAX_593_0502;
    *(uint32_t *)((void*)(sub8961505 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call8968506 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_458;
L_bb_457:
    *(uint32_t *)((void*)(add8954504 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call8981507 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_458;
L_bb_458:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7408U);
    call8994508 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7408U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_116_0503 + 0x28)))) = 0;
    goto L_bb_459;
L_bb_459:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_460;
L_bb_460:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_463;
L_bb_463:
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_467;
        #endif
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_465_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1001:
                goto seh_cleanup1002;
seh_cleanup1002:
                ld9029853 = frame0.var_m4C;
                goto seh_cleanup1003;
seh_cleanup1003:
                frame0.var_m4C = (ld9029853 + 2);
                EBP_117_0510 = (uint32_t)(uintptr_t)(&frame0.var_m74);
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_467;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_465_normal:
        neverd_seh_normal = 0;
        ld9029_normal509 = *((uint32_t volatile*)(&frame0.var_m4C));
        goto L_bb_466_normal;
L_bb_466_normal:
        frame0.var_m4C = (ld9029_normal509 + 2);
        EBP_117_0510 = (uint32_t)(uintptr_t)(&frame0.var_m74);
        goto L_bb_467;
L_bb_467:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_471_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 5;
        }
    }
L_bb_471_local_unwind:
    frame0.var_m4C += 5;
    goto L_bb_468;
L_bb_468:
    ld9056511 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_117_0510 + 0x28))));
    goto L_bb_469;
L_bb_469:
    if (((unsigned)ld9056511 == 7)) {
        goto L_bb_472;
    } else {
        goto L_bb_470;
    }
L_bb_470:
    *(uint32_t *)((char*)&frame0 + 44) = ld9056511;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call9071512 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_473;
L_bb_472:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9097513 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_473;
L_bb_473:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7418U);
    call9110514 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7418U));
    frame0.var_m4C = 0;
    frame0.var_m50 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_474;
L_bb_474:
    neverd_seh_normal = 0;
    #if defined(__clang__) && defined(_MSC_VER)
    {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_481;
    #endif
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_475;
L_bb_475:
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_478_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 2;
            }
        }
L_bb_478_normal:
        neverd_seh_normal = 0;
        ld9165_normal515 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld9165_normal515 + 2);
        goto L_bb_476_finally_after;
L_bb_476_finally_after:
        ld9143516 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld9143516 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_479_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1007:
            goto seh_cleanup1008;
seh_cleanup1008:
            ld9178831 = frame0.var_m4C;
            goto seh_cleanup1009;
seh_cleanup1009:
            add9179832 = ld9178831 + 5;
            frame0.var_m4C = add9179832;
            EAX_622_0519 = add9179832;
            EBP_121_0520 = (uint32_t)(uintptr_t)(&frame0.var_m74);
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_481;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_479_normal:
    ld9178_normal517 = frame0.var_m4C;
    goto L_bb_480_normal;
L_bb_480_normal:
    add9179_normal518 = ld9178_normal517 + 5;
    frame0.var_m4C = add9179_normal518;
    EAX_622_0519 = add9179_normal518;
    EBP_121_0520 = (uint32_t)(uintptr_t)(&frame0.var_m74);
    goto L_bb_481;
L_bb_481:
    add9186521 = EBP_121_0520 + -124;
    if (((unsigned)EAX_622_0519 == 0xB)) {
        goto L_bb_483;
    } else {
        goto L_bb_482;
    }
L_bb_482:
    sub9193522 = add9186521 - 4;
    *(uint32_t *)((void*)sub9193522) = EAX_622_0519;
    *(uint32_t *)((void*)(sub9193522 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call9200523 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_484;
L_bb_483:
    *(uint32_t *)((void*)(add9186521 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9213524 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_484;
L_bb_484:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7428U);
    call9226525 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7428U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0520 + 0x28)))) = 0;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0520 + 0x24)))) = 1;
    ld9251526 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0520 + 0x20))));
    if (((unsigned)ld9251526 == 0)) {
        goto L_bb_494;
    } else {
        goto L_bb_485;
    }
L_bb_485:
    if (((unsigned)ld9251526 != 1)) {
        goto L_bb_485_phi_bb_492;
    } else {
        goto L_bb_486;
    }
L_bb_486:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_487;
L_bb_487:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_488;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_490;
    }
L_bb_488:
    ld9268527 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0520 + 0x28))));
    EAX_633_0530 = ld9268527;
    goto L_bb_492;
L_bb_490:
    ld9274528 = frame0.var_m4C;
    goto L_bb_491;
L_bb_491:
    add9275529 = ld9274528 + 0x2A;
    frame0.var_m4C = add9275529;
    EAX_633_0530 = add9275529;
    goto L_bb_492;
L_bb_485_phi_bb_492:
    EAX_633_0530 = 0;
    goto L_bb_492;
L_bb_492:
    if (((unsigned)EAX_633_0530 != 0)) {
        goto L_bb_492_phi_bb_495;
    } else {
        goto L_bb_493;
    }
L_bb_493:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9286531 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_496;
L_bb_494:
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0520 + 0x28)))) = 100;
    EAX_635_0532 = 100;
    goto L_bb_495;
L_bb_492_phi_bb_495:
    EAX_635_0532 = EAX_633_0530;
    goto L_bb_495;
L_bb_495:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_635_0532;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call9307533 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_496;
L_bb_496:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7438U);
    call9321534 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7438U));
    frame0.var_m4C = 0;
    ld9341535 = frame0.var_m54;
    if (((unsigned)ld9341535 == 0)) {
        goto L_bb_504;
    } else {
        goto L_bb_497;
    }
L_bb_497:
    if (((unsigned)ld9341535 != 1)) {
        goto L_bb_497_phi_bb_502;
    } else {
        goto L_bb_498;
    }
L_bb_498:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_499;
L_bb_499:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_501_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 2;
        }
    }
L_bb_501_local_unwind:
    frame0.var_m4C += 2;
    goto L_bb_500;
L_bb_500:
    ld9370536 = frame0.var_m4C;
    EAX_643_0537 = ld9370536;
    goto L_bb_502;
L_bb_497_phi_bb_502:
    EAX_643_0537 = 0;
    goto L_bb_502;
L_bb_502:
    if (((unsigned)EAX_643_0537 != 2)) {
        goto L_bb_502_phi_bb_505;
    } else {
        goto L_bb_503;
    }
L_bb_503:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9389538 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_506;
L_bb_504:
    frame0.var_m4C = 100;
    EAX_646_0539 = 100;
    goto L_bb_505;
L_bb_502_phi_bb_505:
    EAX_646_0539 = EAX_643_0537;
    goto L_bb_505;
L_bb_505:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_646_0539;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call9410540 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_506;
L_bb_506:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7448U);
    call9423541 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7448U));
    frame0.var_m4C = 0;
    ld9444542 = frame0.var_m54;
    if (((unsigned)ld9444542 == 0)) {
        goto L_bb_521;
    } else {
        goto L_bb_507;
    }
L_bb_507:
    if (((unsigned)ld9444542 != 1)) {
        goto L_bb_507_phi_bb_519;
    } else {
        goto L_bb_508;
    }
L_bb_508:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_509;
L_bb_509:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_510;
L_bb_510:
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_511;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_513;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_516;
    }
L_bb_511:
    ld9461543 = frame0.var_m4C;
    EAX_664_0550 = ld9461543;
    goto L_bb_519;
L_bb_513:
    __try {
        ld9469544 = *((uint32_t volatile*)(&frame0.var_m4C));
        add9470545 = ld9469544 + 10;
        frame0.var_m4C = add9470545;
        goto L_bb_514;
L_bb_514:
        add9477546 = add9470545 + 2;
        frame0.var_m4C = add9477546;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_70_3;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_516;
    }
L_bb_516:
    ld9488547 = frame0.var_m4C;
    EAX_662_0548 = (ld9488547 + 0x14);
    goto L_bb_518;
L_seh_try_end_70_3:
    __try {
        EAX_662_0548 = add9477546;
        goto L_bb_518;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_516;
    }
L_bb_518:
    add9491549 = EAX_662_0548 + 3;
    frame0.var_m4C = add9491549;
    EAX_664_0550 = add9491549;
    goto L_bb_519;
L_bb_507_phi_bb_519:
    EAX_664_0550 = 0;
    goto L_bb_519;
L_bb_519:
    if (((unsigned)EAX_664_0550 != 0)) {
        goto L_bb_519_phi_bb_522;
    } else {
        goto L_bb_520;
    }
L_bb_520:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9501551 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_523;
L_bb_521:
    frame0.var_m4C = 100;
    EAX_666_0552 = 100;
    goto L_bb_522;
L_bb_519_phi_bb_522:
    EAX_666_0552 = EAX_664_0550;
    goto L_bb_522;
L_bb_522:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_666_0552;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call9522553 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_523;
L_bb_523:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7458U);
    call9536554 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7458U));
    frame0.var_m4C = 0;
    ld9556555 = frame0.var_m54;
    if (((unsigned)ld9556555 == 0)) {
        goto L_bb_533;
    } else {
        goto L_bb_524;
    }
L_bb_524:
    if (((unsigned)ld9556555 != 1)) {
        goto L_bb_524_phi_bb_530;
    } else {
        goto L_bb_525;
    }
L_bb_525:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_526;
L_bb_526:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_527;
L_bb_527:
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_529_local_unwind;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 2;
            }
        }
L_bb_529_local_unwind:
        neverd_seh_normal = 0;
        ld9592_local_unwind556 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld9592_local_unwind556 + 2);
        neverd_seh_normal = 1;
        goto L_bb_532_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 4;
        }
    }
L_bb_532_local_unwind:
    frame0.var_m4C += 4;
    goto L_bb_528;
L_bb_528:
    ld9586557 = frame0.var_m4C;
    EAX_674_0558 = ld9586557;
    goto L_bb_530;
L_bb_524_phi_bb_530:
    EAX_674_0558 = 0;
    goto L_bb_530;
L_bb_530:
    if (((unsigned)EAX_674_0558 != 6)) {
        goto L_bb_530_phi_bb_534;
    } else {
        goto L_bb_531;
    }
L_bb_531:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9605559 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_535;
L_bb_533:
    frame0.var_m4C = 100;
    EAX_677_0560 = 100;
    goto L_bb_534;
L_bb_530_phi_bb_534:
    EAX_677_0560 = EAX_674_0558;
    goto L_bb_534;
L_bb_534:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_677_0560;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call9639561 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_535;
L_bb_535:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7468U);
    call9652562 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7468U));
    frame0.var_m4C = 0;
    ld9673563 = frame0.var_m54;
    if (((unsigned)ld9673563 == 0)) {
        goto L_bb_545;
    } else {
        goto L_bb_536;
    }
L_bb_536:
    if (((unsigned)ld9673563 != 1)) {
        goto L_bb_536_phi_bb_543;
    } else {
        goto L_bb_537;
    }
L_bb_537:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_538;
L_bb_538:
    neverd_seh_normal = 0;
    #if defined(__clang__) && defined(_MSC_VER)
    {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_542;
    #endif
    __try {
        frame0.var_m4C = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_540_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1014:
            goto seh_cleanup1015;
seh_cleanup1015:
            ld9706833 = frame0.var_m4C;
            goto seh_cleanup1016;
seh_cleanup1016:
            add9707834 = ld9706833 + 2;
            frame0.var_m4C = add9707834;
            EAX_690_0566 = add9707834;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_542;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_540_normal:
    ld9706_normal564 = frame0.var_m4C;
    goto L_bb_541_normal;
L_bb_541_normal:
    add9707_normal565 = ld9706_normal564 + 2;
    frame0.var_m4C = add9707_normal565;
    EAX_690_0566 = add9707_normal565;
    goto L_bb_542;
L_bb_542:
    EAX_691_0567 = EAX_690_0566;
    goto L_bb_543;
L_bb_536_phi_bb_543:
    EAX_691_0567 = 0;
    goto L_bb_543;
L_bb_543:
    if (((unsigned)EAX_691_0567 != 3)) {
        goto L_bb_543_phi_bb_546;
    } else {
        goto L_bb_544;
    }
L_bb_544:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9718568 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_547;
L_bb_545:
    frame0.var_m4C = 100;
    EAX_693_0569 = 100;
    goto L_bb_546;
L_bb_543_phi_bb_546:
    EAX_693_0569 = EAX_691_0567;
    goto L_bb_546;
L_bb_546:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_693_0569;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call9739570 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_547;
L_bb_547:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7478U);
    call9753571 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7478U));
    frame0.var_m4C = 0;
    ld9773572 = frame0.var_m54;
    if (((unsigned)ld9773572 == 0)) {
        goto L_bb_560;
    } else {
        goto L_bb_548;
    }
L_bb_548:
    if (((unsigned)ld9773572 != 1)) {
        goto L_bb_548_phi_bb_558;
    } else {
        goto L_bb_549;
    }
L_bb_549:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_550;
L_bb_550:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_551;
L_bb_551:
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_555;
        #endif
        __try {
            frame0.var_m4C = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_553_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1018:
                goto seh_cleanup1019;
seh_cleanup1019:
                ld9806854 = frame0.var_m4C;
                goto seh_cleanup1020;
seh_cleanup1020:
                frame0.var_m4C = (ld9806854 + 2);
                EBP_139_0574 = (uint32_t)(uintptr_t)(&frame0.var_m74);
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_555;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_553_normal:
        neverd_seh_normal = 0;
        ld9806_normal573 = *((uint32_t volatile*)(&frame0.var_m4C));
        goto L_bb_554_normal;
L_bb_554_normal:
        frame0.var_m4C = (ld9806_normal573 + 2);
        EBP_139_0574 = (uint32_t)(uintptr_t)(&frame0.var_m74);
        goto L_bb_555;
L_bb_555:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_557_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 5;
        }
    }
L_bb_557_local_unwind:
    frame0.var_m4C += 5;
    goto L_bb_556;
L_bb_556:
    ld9833575 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_139_0574 + 0x28))));
    EAX_708_0576 = ld9833575;
    goto L_bb_558;
L_bb_548_phi_bb_558:
    EAX_708_0576 = 0;
    goto L_bb_558;
L_bb_558:
    if (((unsigned)EAX_708_0576 != 8)) {
        goto L_bb_558_phi_bb_561;
    } else {
        goto L_bb_559;
    }
L_bb_559:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9852577 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_562;
L_bb_560:
    frame0.var_m4C = 100;
    EAX_710_0578 = 100;
    goto L_bb_561;
L_bb_558_phi_bb_561:
    EAX_710_0578 = EAX_708_0576;
    goto L_bb_561;
L_bb_561:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_710_0578;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call9873579 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_562;
L_bb_562:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7488U);
    call9887580 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7488U));
    frame0.var_m4C = 0;
    ld9907581 = frame0.var_m54;
    if (((unsigned)ld9907581 == 0)) {
        goto L_bb_575;
    } else {
        goto L_bb_563;
    }
L_bb_563:
    if (((unsigned)ld9907581 != 1)) {
        goto L_bb_563_phi_bb_573;
    } else {
        goto L_bb_564;
    }
L_bb_564:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_565;
L_bb_565:
    neverd_seh_normal = 0;
    #if defined(__clang__) && defined(_MSC_VER)
    {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_572;
    #endif
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_566;
L_bb_566:
        __try {
            frame0.var_m4C = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_569_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 2;
            }
        }
L_bb_569_normal:
        neverd_seh_normal = 0;
        ld9961_normal582 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld9961_normal582 + 2);
        goto L_bb_567_finally_after;
L_bb_567_finally_after:
        ld9939583 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld9939583 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_570_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1024:
            goto seh_cleanup1025;
seh_cleanup1025:
            ld9974835 = frame0.var_m4C;
            goto seh_cleanup1026;
seh_cleanup1026:
            add9975836 = ld9974835 + 5;
            frame0.var_m4C = add9975836;
            EAX_724_0586 = add9975836;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_572;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_570_normal:
    ld9974_normal584 = frame0.var_m4C;
    goto L_bb_571_normal;
L_bb_571_normal:
    add9975_normal585 = ld9974_normal584 + 5;
    frame0.var_m4C = add9975_normal585;
    EAX_724_0586 = add9975_normal585;
    goto L_bb_572;
L_bb_572:
    EAX_725_0587 = EAX_724_0586;
    goto L_bb_573;
L_bb_563_phi_bb_573:
    EAX_725_0587 = 0;
    goto L_bb_573;
L_bb_573:
    if (((unsigned)EAX_725_0587 != 0xC)) {
        goto L_bb_573_phi_bb_576;
    } else {
        goto L_bb_574;
    }
L_bb_574:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9986588 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_577;
L_bb_575:
    frame0.var_m4C = 100;
    EAX_727_0589 = 100;
    goto L_bb_576;
L_bb_573_phi_bb_576:
    EAX_727_0589 = EAX_725_0587;
    goto L_bb_576;
L_bb_576:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_727_0589;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call10007590 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_577;
L_bb_577:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7498U);
    call10021591 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7498U));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_578;
L_bb_578:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m70 = 1;
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        call1004213778592 = sub_401000(0);
        goto L_bb_578_seh_cont;
L_bb_578_seh_cont:
        frame0.var_m4C = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1004213778592 != 0)) & 0x1))))) & 0x61) + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_579;
L_bb_579:
        frame0.var_m70 = 0;
        neverd_seh_normal = 1;
        goto L_bb_582_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1028:
            goto seh_cleanup1029;
seh_cleanup1029:
            ld10107837 = frame0.var_m4C;
            if (((unsigned)frame0.var_m70 != 0)) {
                goto seh_cleanup1030;
            } else {
                goto seh_cleanup1032;
            }
seh_cleanup1030:
            goto seh_cleanup1031;
seh_cleanup1031:
            goto seh_cleanup_done1033;
seh_cleanup1032:
            frame0.var_m4C = (ld10107837 + 5);
            goto seh_cleanup1031;
seh_cleanup_done1033:;
        }
    }
L_bb_582_normal:
    ld10107_normal593 = frame0.var_m4C;
    if (((unsigned)frame0.var_m70 != 0)) {
        goto L_bb_579_finally_after;
    } else {
        goto L_bb_583_normal;
    }
L_bb_583_normal:
    frame0.var_m4C = (ld10107_normal593 + 5);
    goto L_bb_579_finally_after;
L_bb_579_finally_after:
    ld10079594 = frame0.var_m4C;
    goto L_bb_580;
L_bb_580:
    if (((unsigned)ld10079594 == 8)) {
        goto L_bb_585;
    } else {
        goto L_bb_581;
    }
L_bb_581:
    *(uint32_t *)((char*)&frame0 + 44) = ld10079594;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call10092595 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_586;
L_bb_585:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call10126596 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_586;
L_bb_586:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A8U);
    call10139597 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A8U));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_587;
L_bb_587:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m74 = 1;
        frame0.var_m50 = 0;
        EDI_1_0598 = 0;
        ESI_51_0599 = 0;
        neverd_seh_normal = 1;
        goto L_bb_588;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1035:
            goto seh_cleanup1036;
seh_cleanup1036:
            ld10249838 = frame0.var_m4C;
            if (((unsigned)frame0.var_m74 != 0)) {
                goto seh_cleanup1037;
            } else {
                goto seh_cleanup1039;
            }
seh_cleanup1037:
            goto seh_cleanup1038;
seh_cleanup1038:
            goto seh_cleanup_done1040;
seh_cleanup1039:
            frame0.var_m4C = (ld10249838 + 5);
            goto seh_cleanup1038;
seh_cleanup_done1040:;
        }
    }
L_bb_588:
    neverd_seh_normal = 0;
    __try {
        if ((10 <= (unsigned)ESI_51_0599)) {
            goto L_bb_591;
        } else {
            goto L_bb_589;
        }
L_bb_589:
        *(uint32_t*)((char*)&frame0 + 44) = ESI_51_0599;
        call1017213779600 = sub_401000(ESI_51_0599);
        goto L_bb_589_seh_cont;
L_bb_589_seh_cont:
        if (((unsigned)call1017213779600 != (unsigned)ESI_51_0599)) {
            neverd_seh_normal = 1;
            goto L_bb_595;
        } else {
            goto L_bb_590;
        }
L_bb_590:
        frame0.var_m4C = (EDI_1_0598 + 3);
        goto L_bb_591;
L_bb_591:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_592;
L_bb_592:
        frame0.var_m74 = 0;
        neverd_seh_normal = 1;
        goto L_bb_596_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1042:
            goto seh_cleanup1043;
seh_cleanup1043:
            ld10249838 = frame0.var_m4C;
            if (((unsigned)frame0.var_m74 != 0)) {
                goto seh_cleanup1044;
            } else {
                goto seh_cleanup1046;
            }
seh_cleanup1044:
            goto seh_cleanup1045;
seh_cleanup1045:
            goto seh_cleanup_done1047;
seh_cleanup1046:
            frame0.var_m4C = (ld10249838 + 5);
            goto seh_cleanup1045;
seh_cleanup_done1047:;
        }
    }
L_bb_596_normal:
    ld10249_normal601 = frame0.var_m4C;
    if (((unsigned)frame0.var_m74 != 0)) {
        goto L_bb_592_finally_after;
    } else {
        goto L_bb_597_normal;
    }
L_bb_597_normal:
    frame0.var_m4C = (ld10249_normal601 + 5);
    goto L_bb_592_finally_after;
L_bb_592_finally_after:
    ld10207602 = frame0.var_m4C;
    goto L_bb_593;
L_bb_593:
    if (((unsigned)ld10207602 == 8)) {
        goto L_bb_599;
    } else {
        goto L_bb_594;
    }
L_bb_594:
    *(uint32_t *)((char*)&frame0 + 44) = ld10207602;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call10220603 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_600;
L_bb_595:
    neverd_seh_normal = 0;
    __try {
        add10231604 = EDI_1_0598 + 100;
        frame0.var_m4C = add10231604;
        add10238605 = ESI_51_0599 + 1;
        frame0.var_m50 = add10238605;
        EDI_1_0598 = add10231604;
        ESI_51_0599 = add10238605;
        neverd_seh_normal = 1;
        goto L_bb_588;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1048:
            goto seh_cleanup1049;
seh_cleanup1049:
            ld10249838 = frame0.var_m4C;
            if (((unsigned)frame0.var_m74 != 0)) {
                goto seh_cleanup1050;
            } else {
                goto seh_cleanup1052;
            }
seh_cleanup1050:
            goto seh_cleanup1051;
seh_cleanup1051:
            goto seh_cleanup_done1053;
seh_cleanup1052:
            frame0.var_m4C = (ld10249838 + 5);
            goto seh_cleanup1051;
seh_cleanup_done1053:;
        }
    }
L_bb_599:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call10267606 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_600;
L_bb_600:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B8U);
    call10280607 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B8U));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_601;
L_bb_601:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m90 = 1;
        ld10305608 = *((uint32_t volatile*)(&frame0.var_m54));
        frame0.var_m4C = 100;
        if (((unsigned)ld10305608 != 1)) {
            goto L_bb_603;
        } else {
            goto L_bb_602;
        }
L_bb_602:
        frame0.var_m4C = 3;
        goto L_bb_603;
L_bb_603:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_604;
L_bb_604:
        frame0.var_m90 = 0;
        neverd_seh_normal = 1;
        goto L_bb_607_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1054:
            goto seh_cleanup1055;
seh_cleanup1055:
            ld10364839 = frame0.var_m4C;
            if (((unsigned)frame0.var_m90 != 0)) {
                goto seh_cleanup1056;
            } else {
                goto seh_cleanup1058;
            }
seh_cleanup1056:
            goto seh_cleanup1057;
seh_cleanup1057:
            goto seh_cleanup_done1059;
seh_cleanup1058:
            frame0.var_m4C = (ld10364839 + 5);
            goto seh_cleanup1057;
seh_cleanup_done1059:;
        }
    }
L_bb_607_normal:
    ld10364_normal609 = frame0.var_m4C;
    if (((unsigned)frame0.var_m90 != 0)) {
        goto L_bb_604_finally_after;
    } else {
        goto L_bb_608_normal;
    }
L_bb_608_normal:
    frame0.var_m4C = (ld10364_normal609 + 5);
    goto L_bb_604_finally_after;
L_bb_604_finally_after:
    ld10336610 = frame0.var_m4C;
    goto L_bb_605;
L_bb_605:
    if (((unsigned)ld10336610 == 8)) {
        goto L_bb_610;
    } else {
        goto L_bb_606;
    }
L_bb_606:
    *(uint32_t *)((char*)&frame0 + 44) = ld10336610;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call10349611 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_611;
L_bb_610:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call10383612 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_611;
L_bb_611:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C8U);
    call10396613 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C8U));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_612;
L_bb_612:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m98 = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_613;
L_bb_613:
        __try {
            frame0.var_m94 = 1;
            *(uint32_t*)((char*)&frame0 + 44) = 0;
            call1042213780614 = sub_401000(0);
            goto L_bb_613_seh_cont;
L_bb_613_seh_cont:
            frame0.var_m4C = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1042213780614 != 0)) & 0x1))))) & 0x61) + 3);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_614;
L_bb_614:
            frame0.var_m94 = 0;
            neverd_seh_normal = 1;
            goto L_bb_617_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1061:
                goto seh_cleanup1062;
seh_cleanup1062:
                ld10485855 = frame0.var_m4C;
                if (((unsigned)frame0.var_m94 != 0)) {
                    goto seh_cleanup1063;
                } else {
                    goto seh_cleanup1065;
                }
seh_cleanup1063:
                goto seh_cleanup1064;
seh_cleanup1064:
                goto seh_cleanup_done1066;
seh_cleanup1065:
                frame0.var_m4C = (ld10485855 + 5);
                goto seh_cleanup1064;
seh_cleanup_done1066:;
            }
        }
L_bb_617_normal:
        neverd_seh_normal = 0;
        ld10485_normal615 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld10491_normal616 = *((uint32_t volatile*)(&frame0.var_m94));
        if (((unsigned)ld10491_normal616 != 0)) {
            goto L_bb_614_finally_after;
        } else {
            goto L_bb_618_normal;
        }
L_bb_618_normal:
        frame0.var_m4C = (ld10485_normal615 + 5);
        goto L_bb_614_finally_after;
L_bb_614_finally_after:
        ld10459617 = *((uint32_t volatile*)(&frame0.var_m4C));
        goto L_bb_615;
L_bb_615:
        *(uint32_t*)((char*)&frame0 + 44) = ld10459617;
        call1046613781618 = sub_401000(ld10459617);
        goto L_bb_615_seh_cont;
L_bb_615_seh_cont:
        if (((unsigned)call1046613781618 != (unsigned)ld10459617)) {
            goto L_bb_620;
        } else {
            goto L_bb_616;
        }
L_bb_616:
        ESI_56_0619 = (ld10459617 + 3);
        goto L_bb_621;
L_bb_620:
        ESI_56_0619 = (ld10459617 + 100);
        goto L_bb_621;
L_bb_621:
        frame0.var_m4C = ESI_56_0619;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_622;
L_bb_622:
        frame0.var_m98 = 0;
        neverd_seh_normal = 1;
        goto L_bb_625_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1068:
            goto seh_cleanup1069;
seh_cleanup1069:
            ld10554840 = frame0.var_m4C;
            if (((unsigned)frame0.var_m98 != 0)) {
                goto seh_cleanup1070;
            } else {
                goto seh_cleanup1072;
            }
seh_cleanup1070:
            goto seh_cleanup1071;
seh_cleanup1071:
            goto seh_cleanup_done1073;
seh_cleanup1072:
            frame0.var_m4C = (ld10554840 + 5);
            goto seh_cleanup1071;
seh_cleanup_done1073:;
        }
    }
L_bb_625_normal:
    ld10554_normal620 = frame0.var_m4C;
    if (((unsigned)frame0.var_m98 != 0)) {
        goto L_bb_622_finally_after;
    } else {
        goto L_bb_626_normal;
    }
L_bb_626_normal:
    frame0.var_m4C = (ld10554_normal620 + 5);
    goto L_bb_622_finally_after;
L_bb_622_finally_after:
    ld10526621 = frame0.var_m4C;
    goto L_bb_623;
L_bb_623:
    if (((unsigned)ld10526621 == 0x10)) {
        goto L_bb_628;
    } else {
        goto L_bb_624;
    }
L_bb_624:
    *(uint32_t *)((char*)&frame0 + 44) = ld10526621;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call10539622 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_629;
L_bb_628:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call10573623 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_629;
L_bb_629:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D8U);
    call10586624 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D8U));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_630;
L_bb_630:
    neverd_seh_normal = 0;
    __try {
        frame0.var_mA0 = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_631;
L_bb_631:
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_640;
        #endif
        __try {
            frame0.var_m9C = 1;
            *(uint32_t*)((char*)&frame0 + 44) = 0;
            call1061213782625 = sub_401000(0);
            goto L_bb_631_seh_cont;
L_bb_631_seh_cont:
            frame0.var_m4C = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1061213782625 != 0)) & 0x1))))) & 0x61) + 3);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_632;
L_bb_632:
            frame0.var_m9C = 0;
            neverd_seh_normal = 1;
            goto L_bb_638_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1075:
                goto seh_cleanup1076;
seh_cleanup1076:
                if (((unsigned)frame0.var_m9C != 0)) {
                    goto seh_cleanup1077;
                } else {
                    goto seh_cleanup1078;
                }
seh_cleanup1077:
                goto seh_cleanup_done1079;
seh_cleanup1078:
                frame0.var_m4C += 5;
                neverd_seh_normal = 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_640;
                #endif
seh_cleanup_done1079:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_638_normal:
        neverd_seh_normal = 0;
        ld10709_normal626 = *((uint32_t volatile*)(&frame0.var_m9C));
        if (((unsigned)ld10709_normal626 != 0)) {
            goto L_bb_633;
        } else {
            goto L_bb_639_normal;
        }
L_bb_639_normal:
        ld10717_normal627 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld10717_normal627 + 5);
        neverd_seh_normal = 1;
        goto L_bb_640;
L_bb_633:
        ld10650628 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld10650628 + 100);
        neverd_seh_normal = 1;
        goto L_bb_634;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1082:
            goto seh_cleanup1083;
seh_cleanup1083:
            ld10731841 = frame0.var_m4C;
            if (((unsigned)frame0.var_mA0 != 0)) {
                goto seh_cleanup1084;
            } else {
                goto seh_cleanup1086;
            }
seh_cleanup1084:
            goto seh_cleanup1085;
seh_cleanup1085:
            goto seh_cleanup_done1087;
seh_cleanup1086:
            frame0.var_m4C = (ld10731841 + 5);
            goto seh_cleanup1085;
seh_cleanup_done1087:;
        }
    }
L_bb_634:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_635;
L_bb_635:
        frame0.var_mA0 = 0;
        neverd_seh_normal = 1;
        goto L_bb_642_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1089:
            goto seh_cleanup1090;
seh_cleanup1090:
            ld10731841 = frame0.var_m4C;
            if (((unsigned)frame0.var_mA0 != 0)) {
                goto seh_cleanup1091;
            } else {
                goto seh_cleanup1093;
            }
seh_cleanup1091:
            goto seh_cleanup1092;
seh_cleanup1092:
            goto seh_cleanup_done1094;
seh_cleanup1093:
            frame0.var_m4C = (ld10731841 + 5);
            goto seh_cleanup1092;
seh_cleanup_done1094:;
        }
    }
L_bb_642_normal:
    ld10731_normal629 = frame0.var_m4C;
    if (((unsigned)frame0.var_mA0 != 0)) {
        goto L_bb_635_finally_after;
    } else {
        goto L_bb_643_normal;
    }
L_bb_643_normal:
    frame0.var_m4C = (ld10731_normal629 + 5);
    goto L_bb_635_finally_after;
L_bb_635_finally_after:
    ld10680630 = frame0.var_m4C;
    goto L_bb_636;
L_bb_636:
    if (((unsigned)ld10680630 == 0xD)) {
        goto L_bb_645;
    } else {
        goto L_bb_637;
    }
L_bb_637:
    *(uint32_t *)((char*)&frame0 + 44) = ld10680630;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call10693631 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_646;
L_bb_640:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_634;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1095:
            goto seh_cleanup1096;
seh_cleanup1096:
            ld10731841 = frame0.var_m4C;
            if (((unsigned)frame0.var_mA0 != 0)) {
                goto seh_cleanup1097;
            } else {
                goto seh_cleanup1099;
            }
seh_cleanup1097:
            goto seh_cleanup1098;
seh_cleanup1098:
            goto seh_cleanup_done1100;
seh_cleanup1099:
            frame0.var_m4C = (ld10731841 + 5);
            goto seh_cleanup1098;
seh_cleanup_done1100:;
        }
    }
L_bb_645:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call10750632 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_646;
L_bb_646:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E8U);
    call10763633 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E8U));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_647;
L_bb_647:
    __try {
        frame0.var_m4C = 1;
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_mFC = 0;
        frame0.var_m100 = -1073741675;
        ld10798634 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld10803635 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld10808636 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld10798634, ld10803635, (const uintptr_t *)(uintptr_t)(ld10808636));
        goto L_bb_647_seh_cont;
L_bb_647_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_648;
    } __except ((int32_t)sub_401530_seh_filter_4207831((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_650;
    }
L_bb_648:
    ld10833638 = frame0.var_m4C;
    EAX_808_0642 = ld10833638;
    goto L_bb_654;
L_bb_650:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_651;
L_bb_651:
    neverd_seh_normal = 0;
    __try {
        frame0.var_mA4 = 1;
        ld10852639 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld10852639 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_652;
L_bb_652:
        frame0.var_mA4 = 0;
        neverd_seh_normal = 1;
        goto L_bb_656_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1101:
            goto seh_cleanup1102;
seh_cleanup1102:
            ld10907842 = frame0.var_m4C;
            if (((unsigned)frame0.var_mA4 != 0)) {
                goto seh_cleanup1103;
            } else {
                goto seh_cleanup1105;
            }
seh_cleanup1103:
            goto seh_cleanup1104;
seh_cleanup1104:
            goto seh_cleanup_done1106;
seh_cleanup1105:
            frame0.var_m4C = (ld10907842 + 5);
            goto seh_cleanup1104;
seh_cleanup_done1106:;
        }
    }
L_bb_656_normal:
    ld10907_normal640 = frame0.var_m4C;
    if (((unsigned)frame0.var_mA4 != 0)) {
        goto L_bb_652_finally_after;
    } else {
        goto L_bb_657_normal;
    }
L_bb_657_normal:
    frame0.var_m4C = (ld10907_normal640 + 5);
    goto L_bb_652_finally_after;
L_bb_652_finally_after:
    ld10877641 = frame0.var_m4C;
    goto L_bb_653;
L_bb_653:
    EAX_808_0642 = ld10877641;
    goto L_bb_654;
L_bb_654:
    if (((unsigned)EAX_808_0642 == 9)) {
        goto L_bb_659;
    } else {
        goto L_bb_655;
    }
L_bb_655:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_808_0642;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call10892643 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_660;
L_bb_659:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call10926644 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_660;
L_bb_660:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F8U);
    call10939645 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F8U));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_661;
L_bb_661:
    neverd_seh_normal = 0;
    __try {
        frame0.var_mA8 = 1;
        frame0.var_m4C = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_662;
L_bb_662:
        frame0.var_mA8 = 0;
        neverd_seh_normal = 1;
        goto L_bb_665_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1108:
            goto seh_cleanup1109;
seh_cleanup1109:
            if (((unsigned)frame0.var_mA8 != 0)) {
                goto seh_cleanup1110;
            } else {
                goto seh_cleanup1112;
            }
seh_cleanup1110:
            goto seh_cleanup1111;
seh_cleanup1111:
            goto seh_cleanup_done1119;
seh_cleanup1112:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            seh_inner_normal881 = 0;
            __try {
                frame0.var_mAC = 1;
                ld11021844 = *((uint32_t volatile*)(&frame0.var_m4C));
                frame0.var_m4C = (ld11021844 + 3);
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal881 = 1;
            } __finally {
                if (!seh_inner_normal881) {
seh_cleanup1121:
                    goto seh_cleanup1122;
seh_cleanup1122:
                    ld11052_nested843 = frame0.var_m4C;
                    if (((unsigned)frame0.var_mAC != 0)) {
                        goto seh_cleanup1123;
                    } else {
                        goto seh_cleanup1125;
                    }
seh_cleanup1123:
                    goto seh_cleanup1124;
seh_cleanup1124:
                    goto seh_cleanup_done1126;
seh_cleanup1125:
                    frame0.var_m4C = (ld11052_nested843 + 5);
                    goto seh_cleanup1124;
seh_cleanup_done1126:;
                }
            }
            goto seh_cleanup1113;
seh_cleanup1113:
            frame0.var_mAC = 0;
            goto seh_cleanup1114;
seh_cleanup1114:
            ld11052_normal845 = frame0.var_m4C;
            if (((unsigned)frame0.var_mAC != 0)) {
                goto seh_cleanup1115;
            } else {
                goto seh_cleanup1118;
            }
seh_cleanup1115:
            goto seh_cleanup1116;
seh_cleanup1116:
            goto seh_cleanup1117;
seh_cleanup1117:
            goto seh_cleanup1111;
seh_cleanup1118:
            frame0.var_m4C = (ld11052_normal845 + 5);
            goto seh_cleanup1116;
seh_cleanup_done1119:;
        }
    }
L_bb_665_normal:
    if (((unsigned)frame0.var_mA8 != 0)) {
        goto L_bb_662_finally_after;
    } else {
        goto L_bb_666_normal;
    }
L_bb_666_normal:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_667_normal;
L_bb_667_normal:
    neverd_seh_normal = 0;
    __try {
        frame0.var_mAC = 1;
        ld11021_normal646 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld11021_normal646 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_668_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1129:
            goto seh_cleanup1130;
seh_cleanup1130:
            ld11052846 = frame0.var_m4C;
            if (((unsigned)frame0.var_mAC != 0)) {
                goto seh_cleanup1131;
            } else {
                goto seh_cleanup1133;
            }
seh_cleanup1131:
            goto seh_cleanup1132;
seh_cleanup1132:
            goto seh_cleanup_done1134;
seh_cleanup1133:
            frame0.var_m4C = (ld11052846 + 5);
            goto seh_cleanup1132;
seh_cleanup_done1134:;
        }
    }
L_bb_668_normal:
    frame0.var_mAC = 0;
    goto L_bb_669_normal_normal;
L_bb_669_normal_normal:
    ld11052_normal_normal647 = frame0.var_m4C;
    if (((unsigned)frame0.var_mAC != 0)) {
        goto L_bb_662_finally_after;
    } else {
        goto L_bb_670_normal_normal;
    }
L_bb_670_normal_normal:
    frame0.var_m4C = (ld11052_normal_normal647 + 5);
    goto L_bb_662_finally_after;
L_bb_662_finally_after:
    ld10980648 = frame0.var_m4C;
    goto L_bb_663;
L_bb_663:
    if (((unsigned)ld10980648 == 9)) {
        goto L_bb_674;
    } else {
        goto L_bb_664;
    }
L_bb_664:
    *(uint32_t *)((char*)&frame0 + 44) = ld10980648;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call10993649 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_675;
L_bb_674:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call11077650 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_675;
L_bb_675:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7508U);
    call11090651 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7508U));
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x733CU);
    call11103652 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x733CU));
    frame0.var_mFC = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7518U);
    call11116653 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7518U));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_676;
L_bb_676:
    __try {
        frame0.var_m4C = 1;
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_mFC = 0;
        frame0.var_m100 = -1073741675;
        ld11151654 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld11156655 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld11161656 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld11151654, ld11156655, (const uintptr_t *)(uintptr_t)(ld11161656));
        goto L_bb_676_seh_cont;
L_bb_676_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_677;
    } __except ((int32_t)sub_401530_seh_filter_4208182((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_679;
    }
L_bb_677:
    ld11186658 = frame0.var_m4C;
    EAX_841_0667 = ld11186658;
    goto L_bb_685;
L_bb_679:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_680;
L_bb_680:
    __try {
        ld11201659 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld11201659 + 3);
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_mFC = 0;
        frame0.var_m100 = -1073741675;
        ld11224660 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld11229661 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld11234662 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld11224660, ld11229661, (const uintptr_t *)(uintptr_t)(ld11234662));
        goto L_bb_680_seh_cont;
L_bb_680_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_681;
    } __except ((int32_t)sub_401530_seh_filter_4208231((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_683;
    }
L_bb_681:
    ld11259664 = frame0.var_m4C;
    EAX_840_0666 = ld11259664;
    goto L_bb_684;
L_bb_683:
    add11273665 = frame0.var_m4C + 5;
    frame0.var_m4C += 5;
    EAX_840_0666 = add11273665;
    goto L_bb_684;
L_bb_684:
    EAX_841_0667 = EAX_840_0666;
    goto L_bb_685;
L_bb_685:
    if (((unsigned)EAX_841_0667 == 9)) {
        goto L_bb_687;
    } else {
        goto L_bb_686;
    }
L_bb_686:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_841_0667;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call11293668 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_688;
L_bb_687:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call11306669 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_688;
L_bb_688:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7528U);
    call11319670 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7528U));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_689;
L_bb_689:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_690;
L_bb_690:
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_694;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_692;
        }
L_bb_692:
        ld11339671 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld11339671 + 1);
        goto L_bb_694;
L_bb_694:
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_mFC = 0;
        frame0.var_m100 = -1073741675;
        ld11363672 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld11368673 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld11373674 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld11363672, ld11368673, (const uintptr_t *)(uintptr_t)(ld11373674));
        goto L_bb_694_seh_cont;
L_bb_694_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_695;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_697;
    }
L_bb_695:
    ld11397676 = frame0.var_m4C;
    EAX_853_0678 = ld11397676;
    goto L_bb_698;
L_bb_697:
    add11404677 = frame0.var_m4C + 3;
    frame0.var_m4C += 3;
    EAX_853_0678 = add11404677;
    goto L_bb_698;
L_bb_698:
    if (((unsigned)EAX_853_0678 == 3)) {
        goto L_bb_700;
    } else {
        goto L_bb_699;
    }
L_bb_699:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_853_0678;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call11424679 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_701;
L_bb_700:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call11437680 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_701;
L_bb_701:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7538U);
    call11450681 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7538U));
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x733CU);
    call11463682 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x733CU));
    frame0.var_mFC = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7548U);
    call11476683 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7548U));
    frame0.var_m100 = 0;
    frame0.var_m104 = 0;
    frame0.var_m108 = (uint32_t)(uintptr_t)(((char*)&frame0 + 192));
    ld11498684 = 0;
    for (unsigned image_byte922 = 0; image_byte922 < 4; ++image_byte922)
        ((uint8_t*)&ld11498684)[image_byte922] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte922];
    call11503685 = _controlfp_s(((char*)&frame0 + 192), 0, 0);
    frame0.var_m10C = 0x8001F;
    and11522686 = (*(uint32_t *)((char*)&frame0 + 192)) & -5;
    frame0.var_m110 = and11522686;
    frame0.var_m114 = (uint32_t)(uintptr_t)(((char*)&frame0 + 192));
    call11541687 = _controlfp_s(((char*)&frame0 + 192), and11522686, 0x8001F);
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_702;
L_bb_702:
    __try {
        memptr11560688 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 40))));
        *(uint64_t*)memptr11560688 = 0x7E444ECD0D33972B;
        call1157013787689 = sub_401010(0xD33972B, 0x7E444ECD);
        goto L_bb_702_seh_cont;
L_bb_702_seh_cont:
        x87_narrow690 = neverd_x87_narrow64((long double)call1157013787689);
        v691 = 0;
        { double bitcast_source923 = x87_narrow690;
            __builtin_memcpy(&v691, &bitcast_source923, 8);
        }
        *(uint64_t*)((char*)&frame0 + 64) = v691;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_703;
L_bb_703:
        __try {
            memptr11592692 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 40))));
            *(uint64_t*)memptr11592692 = 0x3FF0000000000000;
            call1160213788693 = sub_401010(0, 0x3FF00000);
            goto L_bb_703_seh_cont;
L_bb_703_seh_cont:
            x87_narrow11615694 = neverd_x87_narrow64((long double)call1160213788693);
            v695 = 0;
            { double bitcast_source924 = x87_narrow11615694;
                __builtin_memcpy(&v695, &bitcast_source924, 8);
            }
            *(uint64_t*)((char*)&frame0 + 64) = v695;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_seh_try_end_95_1;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_705;
        }
L_bb_705:
        ld11626696 = *((uint32_t volatile*)(&frame0.var_m4C));
        add11628697 = ld11626696 + 3;
        frame0.var_m4C = add11628697;
        goto L_bb_706;
L_bb_706:
        ld11634698 = 0;
        for (unsigned image_byte925 = 0; image_byte925 < 4; ++image_byte925)
            ((uint8_t*)&ld11634698)[image_byte925] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte925];
        EDI_10_0699 = ld11634698;
        ESI_68_0700 = add11628697;
        goto L_bb_707;
L_seh_try_end_95_1:
        __try {
            EDI_10_0699 = ld11498684;
            ESI_68_0700 = 0;
            goto L_bb_707;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_705;
        }
L_bb_707:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_94_2;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_709;
    }
L_bb_709:
    add11643701 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    goto L_bb_710;
L_bb_710:
    ld11649702 = 0;
    for (unsigned image_byte926 = 0; image_byte926 < 4; ++image_byte926)
        ((uint8_t*)&ld11649702)[image_byte926] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte926];
    EDI_12_0703 = ld11649702;
    ESI_71_0704 = add11643701;
    goto L_bb_711;
L_seh_try_end_94_2:
    __try {
        EDI_12_0703 = EDI_10_0699;
        ESI_71_0704 = ESI_68_0700;
        goto L_bb_711;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_709;
    }
L_bb_711:
    if (((unsigned)ESI_71_0704 == 1)) {
        goto L_bb_713;
    } else {
        goto L_bb_712;
    }
L_bb_712:
    *(uint32_t *)((char*)&frame0 + 44) = ESI_71_0704;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call11664705 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_714;
L_bb_713:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call11677706 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_714;
L_bb_714:
    *(uint32_t *)((char*)&frame0 + 44) = 0x8001F;
    ld11694707 = *(uint32_t *)((char*)&frame0 + 192);
    *(uint32_t *)((char*)&frame0 + 40) = ld11694707;
    frame0.var_mFC = (uint32_t)(uintptr_t)(((char*)&frame0 + 192));
    call11712708 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t))(EDI_12_0703))((uint32_t)(uintptr_t)(((char*)&frame0 + 192)), ld11694707, 0x8001F);
    frame0.var_m100 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7558U);
    call11725709 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7558U));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_715;
L_bb_715:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_716;
L_bb_716:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m4C = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_719_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 3;
                *(uint32_t *)((char*)&frame0 + 44) = 0;
                *(uint32_t *)((char*)&frame0 + 40) = 0;
                frame0.var_mFC = 0;
                frame0.var_m100 = -1073741675;
                ld11794856 = *(uint32_t *)((char*)&frame0 + 40);
                ld11799857 = *(uint32_t *)((char*)&frame0 + 44);
                RaiseException(-1073741675, frame0.var_mFC, ld11794856, (const uintptr_t *)(uintptr_t)(ld11799857));
            }
        }
L_bb_719_normal:
        ld11767_normal710 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld11767_normal710 + 3);
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_mFC = 0;
        frame0.var_m100 = -1073741675;
        ld11789_normal711 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld11794_normal712 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld11799_normal713 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld11789_normal711, ld11794_normal712, (const uintptr_t *)(uintptr_t)(ld11799_normal713));
        goto L_bb_717_finally_after;
L_bb_717_finally_after:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_718;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_721;
    }
L_bb_718:
    ld11760715 = frame0.var_m4C;
    ESI_73_062 = ESI_71_0704;
    ESI_73_062_known63 = 1;
    EAX_887_0718 = ld11760715;
    goto L_bb_722;
L_bb_721:
    add11826717 = frame0.var_m4C + 6;
    frame0.var_m4C += 6;
    ESI_73_062 = 0;
    ESI_73_062_known63 = 0;
    EAX_887_0718 = add11826717;
    goto L_bb_722;
L_bb_722:
    if (((unsigned)EAX_887_0718 == 10)) {
        goto L_bb_724;
    } else {
        goto L_bb_723;
    }
L_bb_723:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_887_0718;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call11846719 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_725;
L_bb_724:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call11859720 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_725;
L_bb_725:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7568U);
    call11872721 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7568U));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_726;
L_bb_726:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_727;
L_bb_727:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m4C = 1;
            *(uint32_t*)((char*)&frame0 + 44) = 0;
            *(uint32_t*)((char*)&frame0 + 40) = 0;
            frame0.var_mFC = 0;
            frame0.var_m100 = -1073741675;
            ld11906722 = *((uint32_t volatile*)(&frame0.var_mFC));
            ld11911723 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            ld11916724 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
            RaiseException(-1073741675, ld11906722, ld11911723, (const uintptr_t *)(uintptr_t)(ld11916724));
            goto L_bb_727_seh_cont;
L_bb_727_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_731_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 3;
                *(uint32_t *)((char*)&frame0 + 44) = 0;
                *(uint32_t *)((char*)&frame0 + 40) = 0;
                frame0.var_mFC = 0;
                frame0.var_m100 = -1073741675;
                ld11985859 = *(uint32_t *)((char*)&frame0 + 40);
                ld11990860 = *(uint32_t *)((char*)&frame0 + 44);
                RaiseException(-1073741675, frame0.var_mFC, ld11985859, (const uintptr_t *)(uintptr_t)(ld11990860));
            }
        }
L_bb_731_normal:
        ld11958_normal726 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld11958_normal726 + 3);
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_mFC = 0;
        frame0.var_m100 = -1073741675;
        ld11980_normal727 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld11985_normal728 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld11990_normal729 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld11980_normal727, ld11985_normal728, (const uintptr_t *)(uintptr_t)(ld11990_normal729));
        goto L_bb_729;
L_bb_729:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_730;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_733;
    }
L_bb_730:
    ld11951731 = frame0.var_m4C;
    ESI_75_064 = ESI_73_062_known63 ? (ESI_73_062) : 0;
    ESI_75_064_known65 = ESI_73_062_known63;
    EAX_899_0734 = ld11951731;
    goto L_bb_734;
L_bb_733:
    add12017733 = frame0.var_m4C + 6;
    frame0.var_m4C += 6;
    ESI_75_064 = 0;
    ESI_75_064_known65 = 0;
    EAX_899_0734 = add12017733;
    goto L_bb_734;
L_bb_734:
    if (((unsigned)EAX_899_0734 == 10)) {
        goto L_bb_736;
    } else {
        goto L_bb_735;
    }
L_bb_735:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_899_0734;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call12037735 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_737;
L_bb_736:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call12050736 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_737;
L_bb_737:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7578U);
    call12063737 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7578U));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_738;
L_bb_738:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_739;
L_bb_739:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m4C = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_741_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 3;
                ld12118862 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m58)));
                ld12129863 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m5C)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m5C))) = (ld12129863 + ld12118862);
                frame0.var_m4C += 13;
            }
        }
L_bb_741_normal:
        ld12102_normal738 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld12102_normal738 + 3);
        ld12114_normal739 = *((uint32_t volatile*)(&frame0.var_m58));
        ld12118_normal740 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12114_normal739))));
        ld12124_normal741 = *((uint32_t volatile*)(&frame0.var_m5C));
        ld12129_normal742 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12124_normal741))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld12124_normal741)) = (ld12129_normal742 + ld12118_normal740);
        ld12140_normal743 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld12140_normal743 + 0xD);
        goto L_bb_740_finally_after;
L_bb_740_finally_after:
        ld12096744 = *((uint32_t volatile*)(&frame0.var_m4C));
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_100_3;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_743;
    }
L_bb_743:
    add12154745 = frame0.var_m4C + 6;
    frame0.var_m4C += 6;
    goto L_bb_744;
L_bb_744:
    ld12165746 = frame0.var_m5C;
    ESI_78_066 = ld12165746;
    ESI_78_066_known67 = 1;
    EAX_916_0747 = add12154745;
    goto L_bb_745;
L_seh_try_end_100_3:
    __try {
        ESI_78_066 = ESI_75_064_known65 ? (ESI_75_064) : 0;
        ESI_78_066_known67 = ESI_75_064_known65;
        EAX_916_0747 = ld12096744;
        goto L_bb_745;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_743;
    }
L_bb_745:
    if (((unsigned)EAX_916_0747 == 10)) {
        goto L_bb_747;
    } else {
        goto L_bb_746;
    }
L_bb_746:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_916_0747;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call12180748 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_748;
L_bb_747:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call12193749 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_748;
L_bb_748:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7588U);
    call12206750 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7588U));
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_749;
L_bb_749:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_750;
L_bb_750:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m4C = 1;
            ld12230751 = *((uint32_t volatile*)(&frame0.var_m58));
            ld12234752 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12230751))));
            zext1223568 = ESI_78_066_known67 ? ((uint64_t)((uint32_t)(ESI_78_066))) : 0;
            zext1223568_known69 = ESI_78_066_known67;
            ld12238753 = *((uint32_t volatile*)((void*)zext1223568));
            zext1224170 = ESI_78_066_known67 ? ((uint64_t)((uint32_t)(ESI_78_066))) : 0;
            zext1224170_known71 = ESI_78_066_known67;
            *(uint32_t*)(void*)zext1224170 = (ld12238753 + ld12234752);
            ld12249754 = *((uint32_t volatile*)(&frame0.var_m4C));
            frame0.var_m4C = (ld12249754 + 0xD);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_752_normal;
        } __finally {
            if (!neverd_seh_normal) {
                ld12276864 = frame0.var_m5C;
                frame0.var_m4C += 3;
                ld12298865 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m58)));
                ld12303866 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12276864)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12276864))) = (ld12303866 + ld12298865);
                frame0.var_m4C += 13;
            }
        }
L_bb_752_normal:
        ld12282_normal755 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld12282_normal755 + 3);
        ld12294_normal756 = *((uint32_t volatile*)(&frame0.var_m58));
        ld12298_normal757 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12294_normal756))));
        zext12300_normal72 = ESI_78_066_known67 ? ((uint64_t)((uint32_t)(ESI_78_066))) : 0;
        zext12300_normal72_known73 = ESI_78_066_known67;
        ld12303_normal758 = *((uint32_t volatile*)((void*)zext12300_normal72));
        zext12306_normal74 = ESI_78_066_known67 ? ((uint64_t)((uint32_t)(ESI_78_066))) : 0;
        zext12306_normal74_known75 = ESI_78_066_known67;
        *(uint32_t*)(void*)zext12306_normal74 = (ld12303_normal758 + ld12298_normal757);
        ld12314_normal759 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld12314_normal759 + 0xD);
        goto L_bb_751_finally_after;
L_bb_751_finally_after:
        ld12270760 = *((uint32_t volatile*)(&frame0.var_m4C));
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_102_3;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_754;
    }
L_bb_754:
    add12328761 = frame0.var_m4C + 6;
    frame0.var_m4C += 6;
    goto L_bb_755;
L_bb_755:
    ld12339762 = frame0.var_m5C;
    ESI_81_076 = ld12339762;
    ESI_81_076_known77 = 1;
    EAX_936_0763 = add12328761;
    goto L_bb_756;
L_seh_try_end_102_3:
    __try {
        ESI_81_076 = ESI_78_066_known67 ? (ESI_78_066) : 0;
        ESI_81_076_known77 = ESI_78_066_known67;
        EAX_936_0763 = ld12270760;
        goto L_bb_756;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_754;
    }
L_bb_756:
    if (((unsigned)EAX_936_0763 == 10)) {
        goto L_bb_758;
    } else {
        goto L_bb_757;
    }
L_bb_757:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_936_0763;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call12354764 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_759;
L_bb_758:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call12367765 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_759;
L_bb_759:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7598U);
    call12380766 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7598U));
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_760;
L_bb_760:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_761;
L_bb_761:
        neverd_seh_normal = 0;
        __try {
            ld12396767 = *((uint32_t volatile*)(&frame0.var_m58));
            ld12400768 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12396767))));
            zext1240178 = ESI_81_076_known77 ? ((uint64_t)((uint32_t)(ESI_81_076))) : 0;
            zext1240178_known79 = ESI_81_076_known77;
            ld12404769 = *((uint32_t volatile*)((void*)zext1240178));
            zext1240880 = ESI_81_076_known77 ? ((uint64_t)((uint32_t)(ESI_81_076))) : 0;
            zext1240880_known81 = ESI_81_076_known77;
            *(uint32_t*)(void*)zext1240880 = (ld12404769 + ld12400768);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_764_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1147:
                goto seh_cleanup1148;
seh_cleanup1148:
                ld12433868 = frame0.var_m5C;
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal882 = 0;
                __try {
                    frame0.var_m4C = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal882 = 1;
                } __finally {
                    if (!seh_inner_normal882) {
seh_cleanup1156:
                        goto seh_cleanup1157;
seh_cleanup1157:
                        ld12492_nested867 = frame0.var_m4C;
                        if (((unsigned)ld12492_nested867 == 0)) {
                            goto seh_cleanup1158;
                        } else {
                            goto seh_cleanup1160;
                        }
seh_cleanup1158:
                        goto seh_cleanup1159;
seh_cleanup1159:
                        goto seh_cleanup_done1161;
seh_cleanup1160:
                        frame0.var_m4C = (ld12492_nested867 + 1);
                        goto seh_cleanup1159;
seh_cleanup_done1161:;
                    }
                }
                goto seh_cleanup1149;
seh_cleanup1149:
                goto seh_cleanup1150;
seh_cleanup1150:
                ld12492_normal871 = frame0.var_m4C;
                if (((unsigned)ld12492_normal871 == 0)) {
                    goto seh_cleanup1151;
                } else {
                    goto seh_cleanup1154;
                }
seh_cleanup1151:
                goto seh_cleanup1152;
seh_cleanup1152:
                goto seh_cleanup1153;
seh_cleanup1153:
                frame0.var_m4C += 1;
                ld12468869 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m58)));
                ld12473870 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12433868)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12433868))) = (ld12473870 + ld12468869);
                goto seh_cleanup_done1155;
seh_cleanup1154:
                frame0.var_m4C = (ld12492_normal871 + 1);
                goto seh_cleanup1152;
seh_cleanup_done1155:;
            }
        }
L_bb_764_normal:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_765_normal;
L_bb_765_normal:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m4C = 0;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_767_normal_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1164:
                goto seh_cleanup1165;
seh_cleanup1165:
                ld12492872 = frame0.var_m4C;
                if (((unsigned)ld12492872 == 0)) {
                    goto seh_cleanup1166;
                } else {
                    goto seh_cleanup1168;
                }
seh_cleanup1166:
                goto seh_cleanup1167;
seh_cleanup1167:
                goto seh_cleanup_done1169;
seh_cleanup1168:
                frame0.var_m4C = (ld12492872 + 1);
                goto seh_cleanup1167;
seh_cleanup_done1169:;
            }
        }
L_bb_766_finally_after_normal:
        ld12452_normal770 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld12452_normal770 + 1);
        ld12464_normal771 = *((uint32_t volatile*)(&frame0.var_m58));
        ld12468_normal772 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12464_normal771))));
        zext12470_normal82 = ESI_81_076_known77 ? ((uint64_t)((uint32_t)(ESI_81_076))) : 0;
        zext12470_normal82_known83 = ESI_81_076_known77;
        ld12473_normal773 = *((uint32_t volatile*)((void*)zext12470_normal82));
        zext12477_normal84 = ESI_81_076_known77 ? ((uint64_t)((uint32_t)(ESI_81_076))) : 0;
        zext12477_normal84_known85 = ESI_81_076_known77;
        *(uint32_t*)(void*)zext12477_normal84 = (ld12473_normal773 + ld12468_normal772);
        goto L_bb_762_finally_after;
L_bb_767_normal_normal:
        ld12486_normal_normal774 = *((uint32_t volatile*)(&frame0.var_m5C));
        ld12492_normal_normal775 = *((uint32_t volatile*)(&frame0.var_m4C));
        if (((unsigned)ld12492_normal_normal775 == 0)) {
            goto L_bb_766_finally_after_normal;
        } else {
            goto L_bb_768_normal_normal;
        }
L_bb_768_normal_normal:
        frame0.var_m4C = (ld12492_normal_normal775 + 1);
        goto L_bb_766_finally_after_normal;
L_bb_762_finally_after:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_763;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_771;
    }
L_bb_763:
    ld12426776 = frame0.var_m4C;
    EAX_957_0778 = ld12426776;
    goto L_bb_772;
L_bb_771:
    add12513777 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_957_0778 = add12513777;
    goto L_bb_772;
L_bb_772:
    if (((unsigned)EAX_957_0778 == 2)) {
        goto L_bb_774;
    } else {
        goto L_bb_773;
    }
L_bb_773:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_957_0778;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call12533779 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_775;
L_bb_774:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call12546780 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_775;
L_bb_775:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A8U);
    call12559781 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A8U));
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_776;
L_bb_776:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_777;
L_bb_777:
        neverd_seh_normal = 0;
        __try {
            *(uint32_t*)((char*)&frame0 + 44) = 0;
            *(uint32_t*)((char*)&frame0 + 40) = 0;
            frame0.var_mFC = 0;
            frame0.var_m100 = -1073741675;
            ld12586782 = *((uint32_t volatile*)(&frame0.var_mFC));
            ld12591783 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            ld12596784 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
            RaiseException(-1073741675, ld12586782, ld12591783, (const uintptr_t *)(uintptr_t)(ld12596784));
            goto L_bb_777_seh_cont;
L_bb_777_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_781_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1170:
                goto seh_cleanup1171;
seh_cleanup1171:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal883 = 0;
                __try {
                    frame0.var_m4C = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal883 = 1;
                } __finally {
                    if (!seh_inner_normal883) {
seh_cleanup1180:
                        goto seh_cleanup1181;
seh_cleanup1181:
                        ld12707_nested873 = frame0.var_m4C;
                        if (((unsigned)ld12707_nested873 == 0)) {
                            goto seh_cleanup1182;
                        } else {
                            goto seh_cleanup1184;
                        }
seh_cleanup1182:
                        goto seh_cleanup1183;
seh_cleanup1183:
                        goto seh_cleanup_done1185;
seh_cleanup1184:
                        frame0.var_m4C = (ld12707_nested873 + 1);
                        goto seh_cleanup1183;
seh_cleanup_done1185:;
                    }
                }
                goto seh_cleanup1172;
seh_cleanup1172:
                goto seh_cleanup1173;
seh_cleanup1173:
                ld12707_normal877 = frame0.var_m4C;
                if (((unsigned)ld12707_normal877 == 0)) {
                    goto seh_cleanup1174;
                } else {
                    goto seh_cleanup1178;
                }
seh_cleanup1174:
                goto seh_cleanup1175;
seh_cleanup1175:
                goto seh_cleanup1176;
seh_cleanup1176:
                frame0.var_m4C += 1;
                *(uint32_t *)((char*)&frame0 + 44) = 0;
                *(uint32_t *)((char*)&frame0 + 40) = 0;
                frame0.var_mFC = 0;
                frame0.var_m100 = -1073741675;
                ld12677874 = *(uint32_t *)((char*)&frame0 + 40);
                ld12682875 = *(uint32_t *)((char*)&frame0 + 44);
                RaiseException(-1073741675, frame0.var_mFC, ld12677874, (const uintptr_t *)(uintptr_t)(ld12682875));
                goto seh_cleanup1177;
seh_cleanup1177:
                goto seh_cleanup_done1179;
seh_cleanup1178:
                frame0.var_m4C = (ld12707_normal877 + 1);
                goto seh_cleanup1175;
seh_cleanup_done1179:;
            }
        }
L_bb_781_normal:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_782_normal;
L_bb_782_normal:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m4C = 0;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_784_normal_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1188:
                goto seh_cleanup1189;
seh_cleanup1189:
                ld12707878 = frame0.var_m4C;
                if (((unsigned)ld12707878 == 0)) {
                    goto seh_cleanup1190;
                } else {
                    goto seh_cleanup1192;
                }
seh_cleanup1190:
                goto seh_cleanup1191;
seh_cleanup1191:
                goto seh_cleanup_done1193;
seh_cleanup1192:
                frame0.var_m4C = (ld12707878 + 1);
                goto seh_cleanup1191;
seh_cleanup_done1193:;
            }
        }
L_bb_783_finally_after_normal:
        ld12650_normal786 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld12650_normal786 + 1);
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_mFC = 0;
        frame0.var_m100 = -1073741675;
        ld12672_normal787 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld12677_normal788 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld12682_normal789 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld12672_normal787, ld12677_normal788, (const uintptr_t *)(uintptr_t)(ld12682_normal789));
        goto L_bb_779;
L_bb_784_normal_normal:
        ld12707_normal_normal791 = *((uint32_t volatile*)(&frame0.var_m4C));
        if (((unsigned)ld12707_normal_normal791 == 0)) {
            goto L_bb_783_finally_after_normal;
        } else {
            goto L_bb_785_normal_normal;
        }
L_bb_785_normal_normal:
        frame0.var_m4C = (ld12707_normal_normal791 + 1);
        goto L_bb_783_finally_after_normal;
L_bb_779:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_780;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_788;
    }
L_bb_780:
    ld12630792 = frame0.var_m4C;
    EAX_976_0794 = ld12630792;
    goto L_bb_789;
L_bb_788:
    add12728793 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_976_0794 = add12728793;
    goto L_bb_789;
L_bb_789:
    if (((unsigned)EAX_976_0794 == 2)) {
        goto L_bb_791;
    } else {
        goto L_bb_790;
    }
L_bb_790:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_976_0794;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call12748795 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_792;
L_bb_791:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call12761796 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_792;
L_bb_792:
    call12772797 = sub_404860();
    call12782798 = sub_404D00();
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B8U);
    call12794799 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B8U));
    goto L_bb_793;
L_bb_793:
    sub_4059F1((frame0.var_m8 ^ (uint32_t)(uintptr_t)(&frame0.var_m74)));
    return 0;
L_bb_794:
    ld12849801 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28)))) = (ld12849801 + 1);
    *(uint32_t *)((char*)&frame0 + 44) = 1;
    add12860802 = EBP_57_0231 + 0x2C;
    *(uint32_t *)((char*)&frame0 + 40) = add12860802;
    _longjmpex((int32_t *)(uintptr_t)(add12860802), 1);
    __builtin_unreachable();
L_bb_795:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_796;
L_bb_796:
    neverd_seh_normal = 0;
    __try {
        ld12875803 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28))) = (ld12875803 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_798_normal;
    } __finally {
        if (!neverd_seh_normal) {
            ld12898823 = frame0.var_m4C;
            frame0.var_m4C = (ld12898823 + 1);
            *(uint32_t *)((char*)&frame0 + 44) = 1;
            *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 1);
            __builtin_unreachable();
        }
    }
L_bb_798_normal:
    ld12898_normal804 = frame0.var_m4C;
    goto L_bb_799_normal;
L_bb_799_normal:
    frame0.var_m4C = (ld12898_normal804 + 1);
    *(uint32_t *)((char*)&frame0 + 44) = 1;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 1);
    __builtin_unreachable();
L_bb_801:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_802;
L_bb_802:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_803;
L_bb_803:
        neverd_seh_normal = 0;
        __try {
            ld12940805 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28)))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0231 + 0x28))) = (ld12940805 + 1);
            *(uint32_t*)((char*)&frame0 + 44) = 0;
            *(uint32_t*)((char*)&frame0 + 40) = 0;
            frame0.var_mFC = 0;
            frame0.var_m100 = -1073741675;
            ld12962806 = *((uint32_t volatile*)(&frame0.var_mFC));
            memptr12966807 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 40));
            ld12967808 = *((uint32_t volatile*)(memptr12966807));
            memptr12971809 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 44));
            ld12972810 = *((uint32_t volatile*)(memptr12971809));
            RaiseException(-1073741675, ld12962806, ld12967808, (const uintptr_t *)(uintptr_t)(ld12972810));
            goto L_bb_803_seh_cont;
L_bb_803_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_805_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 1;
                *(uint32_t *)((char*)&frame0 + 44) = 1;
                *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
                _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 1);
                __builtin_unreachable();
            }
        }
L_bb_805_normal:
        ld13008_normal812 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld13008_normal812 + 1);
        *(uint32_t*)((char*)&frame0 + 44) = 1;
        *(uint32_t*)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
        _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 1);
        __builtin_unreachable();
L_bb_805_normal_seh_cont:
        __builtin_unreachable();
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_216;
    }
L_bb_808:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_809;
L_bb_809:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_810;
L_bb_810:
        neverd_seh_normal = 0;
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_811;
L_bb_811:
            __try {
                ld13059813 = *((uint32_t volatile*)(&frame0.var_m4C));
                frame0.var_m4C = (ld13059813 + 1);
                *(uint32_t*)((char*)&frame0 + 44) = (uint32_t)(uintptr_t)(&frame0.var_m4C);
                *(uint32_t*)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
                sub_4011D0((uint32_t)(uintptr_t)(((char*)&frame0 + 216)), (uint32_t)(uintptr_t)(&frame0.var_m4C));
                neverd_seh_normal = 1;
                goto L_bb_812_seh_level_38;
            } __finally {
                if (!neverd_seh_normal) {
                    frame0.var_m4C += 1;
                }
            }
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 1;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_244;
    }
L_bb_812:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_seh_try_begin_39_1;
L_bb_812_seh_level_38:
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
                    frame0.var_m4C += 1;
                }
            }
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 1;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_244;
    }
L_seh_try_begin_39_0:
    EBP_201_0815 = (uint32_t)(uintptr_t)(&frame0.var_m74);
    ESP_933_0816 = (uint32_t)(uintptr_t)(((char*)&frame0 + 40));
    goto L_bb_813;
L_seh_try_begin_39_1:
    EBP_201_0815 = (uint32_t)(uintptr_t)(&frame0.var_m74);
    ESP_933_0816 = (uint32_t)(uintptr_t)(((char*)&frame0 + 48));
    goto L_bb_813;
L_bb_813:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_814;
L_bb_814:
        neverd_seh_normal = 0;
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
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
                __try {
                    ld13101817 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_201_0815 + 0x28)))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_201_0815 + 0x28))) = (ld13101817 + 1);
                    add13109818 = EBP_201_0815 + 0x28;
                    sub13111819 = ESP_933_0816 - 4;
                    *(uint32_t*)(void*)sub13111819 = add13109818;
                    add13115820 = EBP_201_0815 + 0x2C;
                    *(uint32_t*)(void*)(sub13111819 - 4) = add13115820;
                    call1312813797821 = sub_4011D0(add13115820, add13109818);
                    goto L_bb_816_seh_cont;
L_bb_816_seh_cont:
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    neverd_seh_normal = 1;
                    goto L_bb_819_normal;
                } __finally {
                    if (!neverd_seh_normal) {
                        frame0.var_m4C += 1;
                    }
                }
            } __finally {
                if (!neverd_seh_normal) {
                    ld13154880 = frame0.var_m4C;
                    frame0.var_m4C = (ld13154880 + 1);
                    *(uint32_t *)((char*)&frame0 + 44) = 1;
                    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_819_normal:
            neverd_seh_normal = 0;
            frame0.var_m4C = (call1312813797821 + 1);
            *(uint32_t*)((char*)&frame0 + 44) = 1;
            *(uint32_t*)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 1);
            __builtin_unreachable();
L_bb_819_normal_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 1;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_254;
    }
}

uint32_t sub_403DA0(uint32_t arg0) { if(!arg0)ExitProcess(49);
 int r=printf("%s",(const char*)arg0);fflush(0);return r;}

uint32_t sub_403DC0();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403DE0, 0x403E9B) */
void sub_403DE0(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403EA0, 0x403F51) */
void sub_403EA0(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403F60, 0x404077) */
void sub_403F60(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404080, 0x404199) */
void sub_404080(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4041A0, 0x404292) */
void sub_4041A0(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4042A0, 0x404393) */
void sub_4042A0(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4043A0, 0x4044CC) */
void sub_4043A0(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4044D0, 0x4045FD) */
void sub_4044D0(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404600, 0x40472B) */
void sub_404600(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404730, 0x40485D) */
void sub_404730(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404860, 0x404CF7) */
uint32_t sub_404860() {extern void PgTests(void); PgTests();fflush(0);return 0;}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404D00, 0x404F90) */
uint32_t sub_404D00() {extern void ExTests(void); ExTests();fflush(0);return 0;}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404F90, 0x40504B) */
void sub_404F90(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405050, 0x40512D) */
uint32_t sub_405050();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405130, 0x4051B6) */
void sub_405130(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4051C0, 0x4052B2) */
uint32_t sub_4051C0();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4052C0, 0x405386) */
void sub_4052C0(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405390, 0x405518) */
uint32_t sub_405390(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405520, 0x405641) */
void sub_405520(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405650, 0x4057B1) */
void sub_405650(uint32_t arg0);

uint32_t sub_4057C0(uint32_t arg0, uint32_t arg1);

void sub_4057E0();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-cxx-funcinfo, status=complete, personality=__CxxFrameHandler3
 * code=[0x4057F0, 0x4058C0)
 * cxx.format=fh3, states=2, try_blocks=0, ip_states=0
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x4066F0
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x4066F8
 */
uint32_t sub_4057F0();

void sub_4058A0();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4058C0, 0x405A2E) */
uint32_t sub_4058C0(uint32_t arg0);

uint32_t sub_4059E0(uint32_t arg0);

void sub_4059F1(uint32_t arg0) {
    uint32_t ld0;

    ld0 = 0;
    for (unsigned image_byte1 = 0; image_byte1 < 4; ++image_byte1)
        ((uint8_t*)&ld0)[image_byte1] = ((volatile uint8_t*)(unk_400000 + 36868))[image_byte1];
    if (arg0 == (unsigned)ld0) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return;
L_bb_2:
    sub_405CCA();
    __builtin_unreachable();
}

uint32_t sub_4059FF(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg31);

uint32_t sub_405A2E(uint32_t arg0, uint32_t arg1);

uint32_t sub_405A51();

uint32_t sub_405AFC();

uint32_t sub_405B04();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405B16, 0x405C98) */
uint32_t sub_405B16();

uint32_t sub_405C98();

uint32_t sub_405CA2(uint32_t arg0) {
    uint32_t call0;
    uint32_t call231;
    uint32_t icall2;

    call0 = ((uint32_t)(uintptr_t)SetUnhandledExceptionFilter(0));
    call231 = UnhandledExceptionFilter((void *)(uintptr_t)(arg0));
    icall2 = ((uint32_t)(uintptr_t)GetCurrentProcess());
    return TerminateProcess((void *)(uintptr_t)(icall2), -1073740791);
}

#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_405CCA(const uint32_t *saved) {
    typedef uint32_t word __attribute__((may_alias,aligned(1)));
    volatile word *eax = (volatile word *)(unk_400000 + 37208);
    volatile word *record = (volatile word *)(unk_400000 + 36952);
    volatile word *frame = (volatile word *)(uintptr_t)saved[2];
    eax[0] = saved[7];
    eax[-1] = saved[6];
    eax[-2] = saved[5];
    eax[-3] = saved[4];
    eax[-4] = saved[1];
    eax[-5] = saved[0];
    __asm__ volatile("movw %%ss, %0" : "=m"(*(volatile uint16_t *)(&eax[6])));
    __asm__ volatile("movw %%cs, %0" : "=m"(*(volatile uint16_t *)(&eax[3])));
    __asm__ volatile("movw %%ds, %0" : "=m"(*(volatile uint16_t *)(&eax[-6])));
    __asm__ volatile("movw %%es, %0" : "=m"(*(volatile uint16_t *)(&eax[-7])));
    __asm__ volatile("movw %%fs, %0" : "=m"(*(volatile uint16_t *)(&eax[-8])));
    __asm__ volatile("movw %%gs, %0" : "=m"(*(volatile uint16_t *)(&eax[-9])));
    eax[4] = saved[8];
    eax[1] = frame[0];
    eax[2] = frame[1];
    eax[5] = (uint32_t)(uintptr_t)&frame[2];
    __asm__ volatile("movl %0, %%eax" : : "m"(frame[-201]) : "eax");
    eax[-44] = 0x10001U;
    record[3] = eax[2];
    record[0] = 0xc0000409U;
    record[1] = 1;
    record[4] = 1;
    record[5] = 2;
    frame[-2] = *(const volatile word *)(unk_400000 + 36868);
    frame[-1] = *(const volatile word *)(unk_400000 + 36864);
    return sub_405CA2((uint32_t)(uintptr_t)(unk_400000 + 30744));
}
__attribute__((naked)) uint32_t sub_405CCA(void) {
    __asm__("pushl %ebp\n\tmovl %esp, %ebp\n\tsubl $804, %esp\n\t"
            "pushl $23\n\tcalll _IsProcessorFeaturePresent@4\n\ttestl %eax, %eax\n\tje 1f\n\t"
            "pushl $2\n\tpopl %ecx\n\tint $0x29\n1:\n\t"
            "pushfl\n\tpushal\n\tpushl %esp\n\tcalll _neverd_context_sub_405CCA\n\tleave\n\tretl");
}

void sub_405DC4(uint32_t arg0);

uint32_t sub_405DD2(uint32_t arg0, uint32_t arg1);

uint32_t sub_405E16();

uint8_t sub_405E48(uint32_t arg0);

uint8_t sub_405E81(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405F08, 0x405F9C) */
uint8_t sub_405F08(uint32_t arg0);

uint32_t sub_405F9C(uint32_t arg0);

uint8_t sub_405FB9(uint32_t arg0, uint32_t arg1);

uint32_t sub_405FE1(uint32_t arg0);

uint32_t sub_40600E(uint32_t arg0);

uint32_t sub_406023();

void sub_406070();

uint32_t sub_4060BB();

uint32_t sub_4060BE();

uint32_t sub_4060C2();

void sub_4060C8();

uint8_t sub_4060D4();

uint32_t sub_4060D7();

void sub_4060F8();

uint32_t sub_4060FB();

uint32_t sub_406101();

uint32_t sub_40611E();

uint32_t sub_40612A();

uint32_t sub_406130();

uint32_t sub_406136(uint32_t arg0);

uint32_t sub_406251();

uint32_t sub_406256();

uint32_t sub_406299();

uint32_t sub_4062A5(uint32_t arg0);

void sub_4062FB();

void sub_406303();

void sub_40632F();

#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,naked)) static void neverd_cookie4_sub_406360(void);
__attribute__((used,naked)) static uint32_t neverd_handler4_sub_406360(uint32_t record, uint32_t frame, uint32_t context, uint32_t dispatcher);
__attribute__((naked)) uint32_t sub_406360(uint32_t arg0, uint32_t arg1);

void sub_4063A5(uint32_t arg0);

uint32_t sub_4063AA();

uint32_t sub_40657B();

uint32_t sub_40666B(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
void sub_4066F0();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
void sub_4066F8();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
uint32_t sub_406705(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);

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

/* sub_401530.seh_filter.4199973 */
static uint32_t sub_401530_seh_filter_4199973(void* exception_pointers, void* frame) {
    uint32_t ld3720_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld3720_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -76));
    return ld3720_filter0;
}

/* sub_401530.seh_filter.4200093 */
static uint32_t sub_401530_seh_filter_4200093(void* exception_pointers, void* frame) {
    uint32_t ld3847_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld3847_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -76));
    return ld3847_filter0;
}

/* sub_401530.seh_filter.4200213 */
static uint32_t sub_401530_seh_filter_4200213(void* exception_pointers, void* frame) {
    uint32_t ld3976_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld3976_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -76));
    return ld3976_filter0;
}

/* sub_401530.seh_filter.4200315 */
static uint32_t sub_401530_seh_filter_4200315(void* exception_pointers, void* frame) {
    uint32_t ld4070_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld4070_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -76));
    return ld4070_filter0;
}

/* sub_401530.seh_filter.4200474 */
static uint32_t sub_401530_seh_filter_4200474(void* exception_pointers, void* frame) {
    uint32_t ld4240_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld4240_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -76));
    return ld4240_filter0;
}

/* sub_401530.seh_filter.4200635 */
static uint32_t sub_401530_seh_filter_4200635(void* exception_pointers, void* frame) {
    uint32_t ld4385_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld4385_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -76));
    return ld4385_filter0;
}

/* sub_401530.seh_filter.4200761 */
static uint32_t sub_401530_seh_filter_4200761(void* exception_pointers, void* frame) {
    uint32_t ld4489_filter0;
    uint32_t ld4493_filter1;
    uint32_t ld4497_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld4489_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -136));
    ld4493_filter1 = *(uint32_t *)((void*)ld4489_filter0);
    ld4497_filter2 = *(uint32_t *)((void*)ld4493_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -180)) = ld4497_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4497_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4200898 */
static uint32_t sub_401530_seh_filter_4200898(void* exception_pointers, void* frame) {
    uint32_t ld4617_filter0;
    uint32_t ld4621_filter1;
    uint32_t ld4625_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld4617_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -136));
    ld4621_filter1 = *(uint32_t *)((void*)ld4617_filter0);
    ld4625_filter2 = *(uint32_t *)((void*)ld4621_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -184)) = ld4625_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4625_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4201029 */
static uint32_t sub_401530_seh_filter_4201029(void* exception_pointers, void* frame) {
    uint32_t ld4741_filter0;
    uint32_t ld4745_filter1;
    uint32_t ld4749_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld4741_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -136));
    ld4745_filter1 = *(uint32_t *)((void*)ld4741_filter0);
    ld4749_filter2 = *(uint32_t *)((void*)ld4745_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -188)) = ld4749_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4749_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4201158 */
static uint32_t sub_401530_seh_filter_4201158(void* exception_pointers, void* frame) {
    uint32_t ld4872_filter0;
    uint32_t ld4876_filter1;
    uint32_t ld4880_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld4872_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -136));
    ld4876_filter1 = *(uint32_t *)((void*)ld4872_filter0);
    ld4880_filter2 = *(uint32_t *)((void*)ld4876_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -192)) = ld4880_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4880_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4201288 */
static uint32_t sub_401530_seh_filter_4201288(void* exception_pointers, void* frame) {
    uint32_t ld4985_filter0;
    uint32_t ld4989_filter1;
    uint32_t ld4993_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld4985_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -136));
    ld4989_filter1 = *(uint32_t *)((void*)ld4985_filter0);
    ld4993_filter2 = *(uint32_t *)((void*)ld4989_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -196)) = ld4993_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4993_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4201347 */
static uint32_t sub_401530_seh_filter_4201347(void* exception_pointers, void* frame) {
    uint32_t ld5046_filter0;
    uint32_t ld5050_filter1;
    uint32_t ld5054_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld5046_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -136));
    ld5050_filter1 = *(uint32_t *)((void*)ld5046_filter0);
    ld5054_filter2 = *(uint32_t *)((void*)ld5050_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -200)) = ld5054_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5054_filter2 == 0)) & 0x1));
}

/* sub_401530.seh_filter.4201520 */
static uint32_t sub_401530_seh_filter_4201520(void* exception_pointers, void* frame) {
    uint32_t ld5215_filter0;
    uint32_t ld5219_filter1;
    uint32_t ld5223_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld5215_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -136));
    ld5219_filter1 = *(uint32_t *)((void*)ld5215_filter0);
    ld5223_filter2 = *(uint32_t *)((void*)ld5219_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -204)) = ld5223_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5223_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4201579 */
static uint32_t sub_401530_seh_filter_4201579(void* exception_pointers, void* frame) {
    uint32_t ld5276_filter0;
    uint32_t ld5280_filter1;
    uint32_t ld5284_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld5276_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -136));
    ld5280_filter1 = *(uint32_t *)((void*)ld5276_filter0);
    ld5284_filter2 = *(uint32_t *)((void*)ld5280_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -208)) = ld5284_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5284_filter2 == 0)) & 0x1));
}

/* sub_401530.seh_filter.4201783 */
static uint32_t sub_401530_seh_filter_4201783(void* exception_pointers, void* frame) {
    uint32_t ld5466_filter0;
    uint32_t ld5470_filter1;
    uint32_t ld5474_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld5466_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -136));
    ld5470_filter1 = *(uint32_t *)((void*)ld5466_filter0);
    ld5474_filter2 = *(uint32_t *)((void*)ld5470_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -212)) = ld5474_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5474_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_401530.seh_filter.4203559 */
static uint32_t sub_401530_seh_filter_4203559(void* exception_pointers, void* frame) {
    uint32_t v0;
    uint32_t add7184_filter1;
    uint32_t ld7195_filter2;
    uint32_t call7206_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value4, 4);
    }
    v0 = (uint32_t)(void*)((uint8_t*)(frame) + 0x120U);
    add7184_filter1 = v0 + -76;
    *(uint32_t *)((void*)(v0 + -244)) = add7184_filter1;
    ld7195_filter2 = *(uint32_t *)((void*)(v0 + -136));
    *(uint32_t *)((void*)(v0 + -248)) = ld7195_filter2;
    call7206_filter3 = sub_4013C0(ld7195_filter2, add7184_filter1);
    return call7206_filter3;
}

/* sub_401530.seh_filter.4203736 */
static uint32_t sub_401530_seh_filter_4203736(void* exception_pointers, void* frame) {
    uint32_t ld7343_filter0;
    uint32_t ld7347_filter1;
    uint32_t ld7351_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld7343_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -136));
    ld7347_filter1 = *(uint32_t *)((void*)ld7343_filter0);
    ld7351_filter2 = *(uint32_t *)((void*)ld7347_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -216)) = ld7351_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld7351_filter2 == (unsigned)-1073741675)) & 0x1));
}

/* sub_401530.seh_filter.4207831 */
static uint32_t sub_401530_seh_filter_4207831(void* exception_pointers, void* frame) {
    uint32_t ld10839_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld10839_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -76));
    return ld10839_filter0;
}

/* sub_401530.seh_filter.4208182 */
static uint32_t sub_401530_seh_filter_4208182(void* exception_pointers, void* frame) {
    uint32_t ld11192_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld11192_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -76));
    return ld11192_filter0;
}

/* sub_401530.seh_filter.4208231 */
static uint32_t sub_401530_seh_filter_4208231(void* exception_pointers, void* frame) {
    uint32_t ld11265_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld11265_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x120U) + -76));
    return (ld11265_filter0 + -3);
}

/* sub_403DE0.seh_filter.4210271 */
static uint32_t sub_403DE0_seh_filter_4210271(void* exception_pointers, void* arg0, void* frame);

/* sub_403EA0.seh_filter.4210463 */
static uint32_t sub_403EA0_seh_filter_4210463(void* exception_pointers, void* arg0, void* frame);

/* sub_403F60.seh_filter.4210754 */
static uint32_t sub_403F60_seh_filter_4210754(void* exception_pointers, void* arg0, void* frame);

/* sub_404080.seh_filter.4211047 */
static uint32_t sub_404080_seh_filter_4211047(void* exception_pointers, void* arg0, void* frame);

/* sub_4041A0.seh_filter.4211292 */
static uint32_t sub_4041A0_seh_filter_4211292(void* exception_pointers, void* arg0, void* frame);

/* sub_4042A0.seh_filter.4211553 */
static uint32_t sub_4042A0_seh_filter_4211553(void* exception_pointers, void* arg0, void* frame);

/* sub_4043A0.seh_filter.4211776 */
static uint32_t sub_4043A0_seh_filter_4211776(void* exception_pointers, void* arg0, void* frame);

/* sub_4043A0.seh_filter.4211862 */
static uint32_t sub_4043A0_seh_filter_4211862(void* exception_pointers, void* arg0, void* frame);

/* sub_4044D0.seh_filter.4212080 */
static uint32_t sub_4044D0_seh_filter_4212080(void* exception_pointers, void* arg0, void* frame);

/* sub_4044D0.seh_filter.4212171 */
static uint32_t sub_4044D0_seh_filter_4212171(void* exception_pointers, void* arg0, void* frame);

/* sub_404600.seh_filter.4212384 */
static uint32_t sub_404600_seh_filter_4212384(void* exception_pointers, void* arg0, void* frame);

/* sub_404600.seh_filter.4212473 */
static uint32_t sub_404600_seh_filter_4212473(void* exception_pointers, void* arg0, void* frame);

/* sub_404730.seh_filter.4212693 */
static uint32_t sub_404730_seh_filter_4212693(void* exception_pointers, void* arg0, void* frame);

/* sub_404730.seh_filter.4212779 */
static uint32_t sub_404730_seh_filter_4212779(void* exception_pointers, void* arg0, void* frame);

/* sub_404D00.seh_filter.4214120 */
static uint32_t sub_404D00_seh_filter_4214120(void* exception_pointers, void* frame);

/* sub_404F90.seh_filter.4214810 */
static uint32_t sub_404F90_seh_filter_4214810(void* exception_pointers, void* arg0, void* frame);

/* sub_405650.seh_filter.4216560 */
static uint32_t sub_405650_seh_filter_4216560(void* exception_pointers, void* arg0, void* frame);

/* sub_405650.seh_filter.4216592 */
static uint32_t sub_405650_seh_filter_4216592(void* exception_pointers, void* arg0, void* frame);

/* sub_405650.seh_filter.4216625 */
static uint32_t sub_405650_seh_filter_4216625(void* exception_pointers, void* arg0, void* frame);

/* sub_405650.seh_filter.4216645 */
static uint32_t sub_405650_seh_filter_4216645(void* exception_pointers, void* arg0, void* frame);

/* sub_405B16.seh_filter.4217917 */
static uint32_t sub_405B16_seh_filter_4217917(void* exception_pointers, void* frame);

/* sub_405F08.seh_filter.4218733 */
static uint32_t sub_405F08_seh_filter_4218733(void* exception_pointers, void* frame);


uint8_t unk_400000[47000]={
#include "image.inc"
};
int _fltused;
void mainCRTStartup(void) { *(uint32_t*)(unk_400000+28876)=(uint32_t)&_controlfp_s; printf("enter\n");fflush(0);unsigned val=sub_401530();printf("done %x\n",val);fflush(0);ExitProcess(0); }
