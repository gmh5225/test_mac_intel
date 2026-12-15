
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
uint32_t sub_403CD0(uint32_t arg0);
uint32_t sub_403CF0();
void sub_403D10(uint32_t arg0, uint32_t arg1);
void sub_403DC0(uint32_t arg0, uint32_t arg1);
void sub_403E70(uint32_t arg0, uint32_t arg1);
void sub_403F70(uint32_t arg0, uint32_t arg1);
void sub_404070(uint32_t arg0, uint32_t arg1);
void sub_404150(uint32_t arg0, uint32_t arg1);
void sub_404230(uint32_t arg0, uint32_t arg1);
void sub_404350(uint32_t arg0, uint32_t arg1);
void sub_404470(uint32_t arg0, uint32_t arg1);
void sub_404590(uint32_t arg0, uint32_t arg1);
uint32_t sub_4046B0();
uint32_t sub_404B40();
void sub_404DD0(uint32_t arg0, uint32_t arg1);
uint32_t sub_404E80();
void sub_404F50(uint32_t arg0);
uint32_t sub_404FD0();
void sub_4050B0(uint32_t arg0);
uint32_t sub_405170(uint32_t arg0);
void sub_4052E0(uint32_t arg0);
void sub_4053F0(uint32_t arg0);
uint32_t sub_405550(uint32_t arg0, uint32_t arg1);
void sub_405570();
uint32_t sub_405580();
void sub_405620();
uint32_t sub_405640(uint32_t arg0);
uint32_t sub_405750(uint32_t arg0);
uint32_t sub_405761(uint32_t arg0, uint32_t arg1);
uint32_t sub_405784();
uint32_t sub_40582F();
uint32_t sub_405837();
uint32_t sub_405849();
uint32_t sub_4059CE();
void sub_4059D8(uint32_t arg0);
uint32_t sub_4059E6(uint32_t arg0, uint32_t arg1);
uint32_t sub_405A28();
uint8_t sub_405A5A(uint32_t arg0);
uint8_t sub_405A93(uint32_t arg0);
uint8_t sub_405B1A(uint32_t arg0);
uint32_t sub_405BB1(uint32_t arg0);
uint8_t sub_405BCE(uint32_t arg0, uint32_t arg1);
uint32_t sub_405BF6(uint32_t arg0);
uint32_t sub_405C24(uint32_t arg0);
uint32_t sub_405C39();
void sub_405C86();
uint32_t sub_405CD1();
uint32_t sub_405CD4();
uint32_t sub_405CD8();
void sub_405CDE();
uint8_t sub_405CEA();
uint32_t sub_405CED();
void sub_405D0E();
uint32_t sub_405D11();
uint32_t sub_405D17();
uint32_t sub_405D34();
uint32_t sub_405D40();
uint32_t sub_405D46();
uint32_t sub_405D4C(uint32_t arg0);
uint32_t sub_405E61();
uint32_t sub_405E66();
uint32_t sub_405EA8();
uint32_t sub_405EB4(uint32_t arg0);
void sub_405F0A();
void sub_405F15();
void sub_405F41();
uint32_t sub_405F70(uint32_t arg0, uint32_t arg1);
uint32_t sub_405FB5(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg31);
void sub_405FE4(uint32_t arg0);
uint32_t sub_405FE9();
uint32_t sub_406303();
void sub_40630F(uint32_t arg0);
uint32_t sub_40631D(uint32_t arg0);
uint32_t sub_406345(void);
uint32_t sub_40652A(uint32_t arg0, uint32_t arg1);
void sub_4065B0();
void sub_4065B8();
uint32_t sub_4065C5(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);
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
static uint32_t sub_4014C0_seh_filter_4207630(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4207981(void* exception_pointers, void* frame);
static uint32_t sub_4014C0_seh_filter_4208030(void* exception_pointers, void* frame);
static uint32_t sub_403D10_seh_filter_4210046(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_403DC0_seh_filter_4210226(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_403E70_seh_filter_4210489(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_403F70_seh_filter_4210750(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404070_seh_filter_4210969(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404150_seh_filter_4211198(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404230_seh_filter_4211388(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404230_seh_filter_4211471(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404350_seh_filter_4211676(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404350_seh_filter_4211764(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404470_seh_filter_4211964(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404470_seh_filter_4212050(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404590_seh_filter_4212257(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404590_seh_filter_4212340(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404B40_seh_filter_4213659(void* exception_pointers, void* frame);
static uint32_t sub_404DD0_seh_filter_4214349(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4053F0_seh_filter_4215939(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4053F0_seh_filter_4215971(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4053F0_seh_filter_4216004(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4053F0_seh_filter_4216024(void* exception_pointers, void* arg0, void* frame);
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
static uint32_t sub_405849_seh_filter_4217203(void* exception_pointers, void* frame);
extern int32_t _initialize_onexit_table(struct _onexit_table_t *);
static uint32_t sub_405B1A_seh_filter_4217730(void* exception_pointers, void* frame);
extern int32_t _crt_atexit(void (*)(void));
extern int32_t _register_onexit_function(struct _onexit_table_t *, int32_t (*)(void));
extern int32_t _controlfp_s(uint32_t *, uint32_t, uint32_t);
extern void **__current_exception(void);
extern void **__current_exception_context(void);
extern void terminate(void);
uint32_t _except_handler4_common(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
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
extern uint8_t unk_400000[46932];
/* neverd.image-code: 0x40710C=sub_405784 0x40710C=sub_405784 0x40710C=sub_405784 0x40710C=sub_405784 0x40710C=sub_405784 0x40710C=sub_405784 0x40710C=sub_405784 0x40710C=sub_405784 0x40710C=sub_405784 0x40710C=sub_405784 0x40710C=sub_405784 0x40710C=sub_405784 0x40710C=sub_405784 0x40710C=sub_405784 0x40710C=sub_405784 0x40710C=sub_405784 0x40710C=sub_405784 0x40710C=sub_405784 0x40710C=sub_405784 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 */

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
 * code=[0x4014C0, 0x403D10) */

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
    uint8_t ESI_81_080_known81 = 0;
    uint8_t ESI_83_082_known83 = 0;
    uint8_t ESI_86_084_known85 = 0;
    uint8_t zext1227186_known87 = 0;
    uint8_t zext1227788_known89 = 0;
    uint8_t zext12336_normal90_known91 = 0;
    uint8_t zext12342_normal92_known93 = 0;
    uint8_t ESI_89_094_known95 = 0;
    uint8_t zext1243796_known97 = 0;
    uint8_t zext1244498_known99 = 0;
    uint8_t zext12506_normal100_known101 = 0;
    uint8_t zext12513_normal102_known103 = 0;
    uint32_t call104;
    uint32_t call3612105;
    uint32_t ld3679_normal106;
    uint32_t ld3654107;
    uint32_t call3665108;
    uint32_t call3697109;
    uint32_t call3710110;
    uint32_t add3743111;
    uint32_t EAX_18_0112;
    uint32_t call3763113;
    uint32_t call3776114;
    uint32_t call3789115;
    uint32_t ld3823116;
    uint32_t ld3828117;
    uint32_t ld3833118;
    uint32_t ld3856120;
    uint32_t sub3870121;
    uint32_t EAX_28_0122;
    uint32_t call3890123;
    uint32_t call3903124;
    uint32_t call3916125;
    uint32_t ld3950126;
    uint32_t ld3955127;
    uint32_t ld3960128;
    uint32_t ld3985130;
    uint32_t add3999131;
    uint32_t EAX_38_0132;
    uint32_t call4019133;
    uint32_t call4032134;
    uint32_t call4045135;
    uint32_t ld4069136;
    uint32_t ld4073137;
    uint32_t add4074138;
    uint32_t add4093139;
    uint32_t EAX_49_0140;
    uint32_t call4113141;
    uint32_t call4126142;
    uint32_t call4139143;
    uint32_t ld4177144;
    uint32_t ld4182145;
    uint32_t ld4187146;
    uint32_t ld4231_normal148;
    uint32_t ld4237_normal149;
    uint32_t ld4225150;
    uint32_t ld4262151;
    uint32_t EAX_63_0152;
    uint32_t call4284153;
    uint32_t call4297154;
    uint32_t call4310155;
    uint32_t ld4338156;
    uint32_t ld4342157;
    uint32_t ld4373_normal158;
    uint32_t ld4379_normal159;
    uint32_t ld4367160;
    uint32_t ld4404161;
    uint32_t EAX_79_0162;
    uint32_t call4426163;
    uint32_t call4439164;
    uint32_t call4452165;
    uint32_t ld4490167;
    uint32_t add4522168;
    uint32_t EAX_92_0169;
    uint32_t call4542170;
    uint32_t call4555171;
    uint32_t call4568172;
    uint32_t ld4618174;
    uint32_t add4651175;
    uint32_t EAX_106_0176;
    uint32_t call4671177;
    uint32_t call4684178;
    uint32_t call4697179;
    uint32_t ld4742181;
    uint32_t sub4775182;
    uint32_t EAX_120_0183;
    uint32_t call4795184;
    uint32_t call4808185;
    uint32_t call4821186;
    uint32_t ld4874188;
    uint32_t sub4907189;
    uint32_t EAX_134_0190;
    uint32_t call4927191;
    uint32_t call4940192;
    uint32_t call4953193;
    uint32_t ld4987195;
    uint32_t ld5048197;
    uint32_t ld5082198;
    uint32_t call5096199;
    uint32_t call5109200;
    uint32_t add5125201;
    uint32_t EAX_157_0202;
    uint32_t EAX_158_0203;
    uint32_t call5145204;
    uint32_t call5158205;
    uint32_t call5171206;
    uint32_t ld5217208;
    uint32_t ld5278210;
    uint32_t ld5312211;
    uint32_t call5326212;
    uint32_t call5339213;
    uint32_t add5355214;
    uint32_t EAX_182_0215;
    uint32_t EAX_183_0216;
    uint32_t call5375217;
    uint32_t call5388218;
    uint32_t call5401219;
    uint32_t ld5444221;
    uint32_t EAX_191_0222;
    uint32_t call5459223;
    uint32_t ld5502224;
    uint32_t ld5526225;
    uint32_t call5543226;
    uint32_t call5556227;
    uint32_t ld5590_normal228;
    uint32_t EBP_51_0229;
    uint32_t sub5599230;
    uint32_t ld5617231;
    uint32_t call5631232;
    uint32_t call5657233;
    uint32_t call5670234;
    uint32_t ld5789_normal236;
    uint32_t ld5729237;
    uint32_t call5742238;
    uint32_t ld5759239;
    uint32_t ld5789_local_unwind240;
    uint32_t ld5783241;
    uint32_t call5813242;
    uint32_t call5826243;
    uint32_t ld5861_normal244;
    uint32_t EBP_57_0245;
    uint32_t add5869246;
    uint32_t ld5884247;
    uint32_t sub5891248;
    uint32_t call5898249;
    uint32_t call5924250;
    uint32_t call5937251;
    uint32_t add5958252;
    uint32_t ld5996254;
    uint32_t call6009255;
    uint32_t call6035256;
    uint32_t call6048257;
    uint32_t add6069258;
    uint32_t ld6104260;
    uint32_t call6117261;
    uint32_t call6149262;
    uint32_t call6162263;
    uint32_t add6177264;
    uint32_t call6195265;
    uint32_t add6219266;
    uint32_t call6238267;
    uint32_t call6251268;
    uint32_t call6264269;
    uint32_t add6279270;
    uint32_t call6297271;
    uint32_t add6321272;
    uint32_t call6340273;
    uint32_t call6353274;
    uint32_t call6366275;
    uint32_t add6383276;
    uint32_t ld6417278;
    uint32_t add6474_normal279;
    uint32_t ld6438280;
    uint32_t call6451281;
    uint32_t call6490282;
    uint32_t call6503283;
    uint32_t add6518284;
    uint32_t call6536285;
    uint32_t add6560286;
    uint32_t add6572287;
    uint32_t EAX_311_0288;
    uint32_t call6592289;
    uint32_t call6605290;
    uint32_t call6618291;
    uint32_t call6650292;
    uint32_t ld6669293;
    uint32_t ld6697294;
    uint32_t ld6702295;
    uint32_t ld6707296;
    uint32_t ld6752_normal298;
    uint32_t ld13055_normal299;
    uint32_t add6779300;
    uint32_t add6791301;
    uint32_t EAX_330_0302;
    uint32_t call6811303;
    uint32_t call6824304;
    uint32_t call6837305;
    uint32_t call6869306;
    uint32_t add6919307;
    uint32_t add6931308;
    uint32_t EAX_349_0309;
    uint32_t call6951310;
    uint32_t call6964311;
    uint32_t call6977312;
    uint32_t call7009313;
    uint32_t add7059314;
    uint32_t add7071315;
    uint32_t EAX_365_0316;
    uint32_t call7091317;
    uint32_t call7104318;
    uint32_t call7117319;
    uint32_t ld7137320;
    uint32_t ld7203322;
    uint32_t ld7216323;
    uint32_t add7223324;
    uint32_t EAX_383_0325;
    uint32_t call7243326;
    uint32_t call7256327;
    uint32_t call7269328;
    uint32_t ld7321330;
    uint32_t add7354331;
    uint32_t EAX_397_0332;
    uint32_t call7374333;
    uint32_t call7387334;
    uint32_t call7400335;
    uint32_t call7413336;
    uint32_t call7426337;
    uint8_t BL_1_0_low338;
    uint32_t EDX_192_0339;
    uint32_t ECX_205_0340;
    uint32_t EAX_405_0341;
    uint32_t ld7454342;
    uint32_t add7455343;
    uint32_t ld7466344;
    uint32_t ld7473345;
    uint32_t ECX_222_0346;
    uint32_t EAX_430_0347;
    uint32_t add7476348;
    uint32_t ECX_223_0349;
    uint32_t EAX_432_0350;
    uint32_t add7481351;
    uint32_t call7499352;
    uint32_t call7512353;
    uint32_t call7525354;
    uint8_t DL_198_0_low355;
    uint32_t ECX_211_0356;
    uint32_t ESI_31_0357;
    uint32_t EAX_413_0358;
    uint32_t ld7568359;
    uint32_t add7596360;
    uint32_t EAX_421_0361;
    uint32_t add7603362;
    uint32_t call7640363;
    uint32_t call7653364;
    uint32_t call7666365;
    uint8_t CL_215_0_low366;
    uint32_t EDX_211_0367;
    uint32_t ECX_225_0368;
    uint32_t EAX_435_0369;
    uint32_t ld7696370;
    uint32_t add7697371;
    uint32_t ld7708372;
    uint32_t add7709373;
    uint32_t ld7720374;
    uint32_t ECX_248_0375;
    uint32_t EAX_459_0376;
    uint32_t add7724377;
    uint32_t ld7734378;
    uint32_t ld7741379;
    uint32_t ECX_250_0380;
    uint32_t EAX_464_0381;
    uint32_t add7744382;
    uint32_t ECX_251_0383;
    uint32_t EAX_466_0384;
    uint32_t add7749385;
    uint32_t call7765386;
    uint32_t call7778387;
    uint32_t call7791388;
    uint8_t DL_217_0_low389;
    uint32_t ECX_231_0390;
    uint32_t EAX_443_0391;
    uint32_t ld7915_local_unwind392;
    uint32_t ld7832393;
    uint32_t ld7915_normal394;
    uint32_t ld7862395;
    uint32_t add7888396;
    uint32_t ECX_241_0397;
    uint32_t add7901398;
    uint32_t call7950399;
    uint32_t call7963400;
    uint32_t call7976401;
    uint8_t BL_10_0_low402;
    uint32_t EDX_232_0403;
    uint32_t ECX_257_0404;
    uint32_t EAX_469_0405;
    uint32_t ld8030_normal406;
    uint32_t ld8036_normal407;
    uint32_t EAX_479_0408;
    uint32_t t57_200_0409;
    uint32_t add8040410;
    uint32_t call8058411;
    uint32_t call8071412;
    uint32_t call8084413;
    uint8_t DL_240_0_low414;
    uint32_t ECX_266_0415;
    uint32_t EAX_480_0416;
    uint32_t ld8133_normal417;
    uint32_t EBP_100_0418;
    uint32_t ld8162419;
    uint32_t add8183420;
    uint32_t call8204421;
    uint32_t call8217422;
    uint32_t call8230423;
    uint8_t DL_249_0_low424;
    uint32_t ECX_281_0425;
    uint32_t EAX_492_0426;
    uint32_t ld8306_normal427;
    uint32_t ld8280428;
    uint32_t ld8319_normal429;
    uint32_t ECX_296_0430;
    uint32_t EBP_104_0431;
    uint32_t add8328432;
    uint32_t call8349433;
    uint32_t call8362434;
    uint32_t call8375435;
    uint8_t BL_15_0_low436;
    uint32_t EDX_258_0437;
    uint32_t ECX_297_0438;
    uint32_t ESI_44_0439;
    uint32_t EAX_503_0440;
    uint32_t ld8408441;
    uint32_t EAX_506_0442;
    uint32_t call8421443;
    uint32_t add8431444;
    uint32_t ld8444445;
    uint32_t ld8451446;
    uint32_t ECX_315_0447;
    uint32_t EAX_529_0448;
    uint32_t add8453449;
    uint32_t add8454450;
    uint32_t call8462451;
    uint32_t call8475452;
    uint8_t BL_17_0_low453;
    uint32_t EDX_264_0454;
    uint32_t ECX_303_0455;
    uint32_t ESI_46_0456;
    uint32_t EAX_512_0457;
    uint32_t ld8523458;
    uint32_t EAX_520_0459;
    uint32_t call8537460;
    uint32_t add8581461;
    uint32_t add8582462;
    uint32_t call8609463;
    uint32_t call8622464;
    uint8_t CL_290_0_low465;
    uint32_t EDX_276_0466;
    uint32_t ECX_318_0467;
    uint32_t EAX_533_0468;
    uint32_t ld8655469;
    uint32_t EAX_536_0470;
    uint32_t call8668471;
    uint32_t add8679472;
    uint32_t ld8690473;
    uint32_t add8691474;
    uint32_t ld8702475;
    uint32_t ECX_341_0476;
    uint32_t EAX_559_0477;
    uint32_t add8706478;
    uint32_t ld8716479;
    uint32_t ld8723480;
    uint32_t ECX_343_0481;
    uint32_t EAX_564_0482;
    uint32_t add8726483;
    uint32_t call8732484;
    uint32_t call8745485;
    uint8_t DL_282_0_low486;
    uint32_t ECX_324_0487;
    uint32_t ESI_52_0488;
    uint32_t EAX_542_0489;
    uint32_t ld8889_local_unwind490;
    uint32_t ld8791491;
    uint32_t ECX_334_0492;
    uint32_t call8805493;
    uint32_t ld8889_normal494;
    uint32_t ld8843495;
    uint32_t add8868496;
    uint32_t add8875497;
    uint32_t call8914498;
    uint32_t call8927499;
    uint32_t ld8962_normal500;
    uint32_t add8963_normal501;
    uint32_t EAX_569_0502;
    uint32_t EBP_116_0503;
    uint32_t add8970504;
    uint32_t sub8977505;
    uint32_t call8984506;
    uint32_t call8997507;
    uint32_t call9010508;
    uint32_t ld9047_normal509;
    uint32_t EBP_117_0510;
    uint32_t ld9075511;
    uint32_t call9090512;
    uint32_t call9116513;
    uint32_t call9129514;
    uint32_t ld9184_normal515;
    uint32_t ld9162516;
    uint32_t ld9197_normal517;
    uint32_t add9198_normal518;
    uint32_t EAX_592_0519;
    uint32_t EBP_121_0520;
    uint32_t add9205521;
    uint32_t sub9212522;
    uint32_t call9219523;
    uint32_t call9232524;
    uint32_t call9245525;
    uint32_t ld9270526;
    uint32_t ld9287527;
    uint32_t ld9293528;
    uint32_t add9294529;
    uint32_t EAX_603_0530;
    uint32_t call9305531;
    uint32_t EAX_605_0532;
    uint32_t call9326533;
    uint32_t call9340534;
    uint32_t ld9360535;
    uint32_t ld9389536;
    uint32_t EAX_613_0537;
    uint32_t call9408538;
    uint32_t EAX_616_0539;
    uint32_t call9429540;
    uint32_t call9442541;
    uint32_t ld9463542;
    uint32_t ld9480543;
    uint32_t ld9488544;
    uint32_t add9489545;
    uint32_t add9496546;
    uint32_t ld9507547;
    uint32_t EAX_632_0548;
    uint32_t add9510549;
    uint32_t EAX_634_0550;
    uint32_t call9520551;
    uint32_t EAX_636_0552;
    uint32_t call9541553;
    uint32_t call9555554;
    uint32_t ld9575555;
    uint32_t ld9610_local_unwind556;
    uint32_t ld9604557;
    uint32_t EAX_644_0558;
    uint32_t call9623559;
    uint32_t EAX_647_0560;
    uint32_t call9657561;
    uint32_t call9670562;
    uint32_t ld9691563;
    uint32_t ld9724_normal564;
    uint32_t add9725_normal565;
    uint32_t EAX_660_0566;
    uint32_t EAX_661_0567;
    uint32_t call9736568;
    uint32_t EAX_663_0569;
    uint32_t call9757570;
    uint32_t call9771571;
    uint32_t ld9791572;
    uint32_t ld9824_normal573;
    uint32_t EBP_139_0574;
    uint32_t ld9850575;
    uint32_t EAX_678_0576;
    uint32_t call9869577;
    uint32_t EAX_680_0578;
    uint32_t call9890579;
    uint32_t call9904580;
    uint32_t ld9924581;
    uint32_t ld9978_normal582;
    uint32_t ld9956583;
    uint32_t ld9991_normal584;
    uint32_t add9992_normal585;
    uint32_t EAX_694_0586;
    uint32_t EAX_695_0587;
    uint32_t call10003588;
    uint32_t EAX_697_0589;
    uint32_t call10024590;
    uint32_t call10038591;
    uint32_t call1005913890592;
    uint32_t ld10124_normal593;
    uint32_t ld10096594;
    uint32_t call10109595;
    uint32_t call10143596;
    uint32_t call10156597;
    uint32_t ECX_450_0598;
    uint32_t EDI_15_0599;
    uint32_t ESI_59_0600;
    uint32_t EBX_39_0601;
    uint32_t EAX_713_0602;
    uint32_t call1019513891603;
    uint32_t ld10284_normal604;
    uint32_t ld10233605;
    uint32_t call10246606;
    uint32_t add10256607;
    uint32_t ld10269608;
    uint32_t add10270609;
    uint32_t call10303610;
    uint32_t call10316611;
    uint32_t ld10341612;
    uint32_t ld10400_normal613;
    uint32_t ld10372614;
    uint32_t call10385615;
    uint32_t call10419616;
    uint32_t call10432617;
    uint32_t call1045813892618;
    uint32_t ld10521_normal619;
    uint32_t ld10527_normal620;
    uint32_t ld10495621;
    uint32_t call1050213893622;
    uint32_t ESI_64_0623;
    uint32_t ld10590_normal624;
    uint32_t ld10562625;
    uint32_t call10575626;
    uint32_t call10609627;
    uint32_t call10622628;
    uint32_t call1064813894629;
    uint32_t ld10745_normal630;
    uint32_t ld10753_normal631;
    uint32_t ld10686632;
    uint32_t ld10767_normal633;
    uint32_t ld10716634;
    uint32_t call10729635;
    uint32_t call10786636;
    uint32_t call10799637;
    uint32_t ld10834638;
    uint32_t ld10839639;
    uint32_t ld10844640;
    uint32_t ld10869642;
    uint32_t ld10888643;
    uint32_t ld10943_normal644;
    uint32_t ld10913645;
    uint32_t EAX_781_0646;
    uint32_t call10928647;
    uint32_t call10962648;
    uint32_t call10975649;
    uint32_t ld11057_normal650;
    uint32_t ld11088_normal_normal651;
    uint32_t ld11016652;
    uint32_t call11029653;
    uint32_t call11113654;
    uint32_t call11126655;
    uint32_t call11139656;
    uint32_t call11152657;
    uint32_t ld11187658;
    uint32_t ld11192659;
    uint32_t ld11197660;
    uint32_t ld11222662;
    uint32_t ld11237663;
    uint32_t ld11260664;
    uint32_t ld11265665;
    uint32_t ld11270666;
    uint32_t ld11295668;
    uint32_t add11309669;
    uint32_t EAX_813_0670;
    uint32_t EAX_814_0671;
    uint32_t call11329672;
    uint32_t call11342673;
    uint32_t call11355674;
    uint32_t ld11375675;
    uint32_t ld11399676;
    uint32_t ld11404677;
    uint32_t ld11409678;
    uint32_t ld11433680;
    uint32_t add11440681;
    uint32_t EAX_826_0682;
    uint32_t call11460683;
    uint32_t call11473684;
    uint32_t call11486685;
    uint32_t call11499686;
    uint32_t call11512687;
    uint32_t ld11534688;
    uint32_t call11539689;
    uint32_t and11558690;
    uint32_t call11577691;
    void* memptr11596692;
    double call1160613899693;
    double x87_narrow694;
    uint64_t v695;
    void* memptr11628696;
    double call1163813900697;
    double x87_narrow11651698;
    uint64_t v699;
    uint32_t ld11662700;
    uint32_t add11664701;
    uint32_t ld11670702;
    uint32_t EDI_24_0703;
    uint32_t ESI_76_0704;
    uint32_t add11679705;
    uint32_t ld11685706;
    uint32_t EDI_26_0707;
    uint32_t ESI_79_0708;
    uint32_t call11700709;
    uint32_t call11713710;
    uint32_t ld11730711;
    uint32_t call11748712;
    uint32_t call11761713;
    uint32_t ld11803_normal714;
    uint32_t ld11825_normal715;
    uint32_t ld11830_normal716;
    uint32_t ld11835_normal717;
    uint32_t ld11796719;
    uint32_t add11862721;
    uint32_t ESI_81_080;
    uint32_t EAX_860_0722;
    uint32_t call11882723;
    uint32_t call11895724;
    uint32_t call11908725;
    uint32_t ld11942726;
    uint32_t ld11947727;
    uint32_t ld11952728;
    uint32_t ld11994_normal730;
    uint32_t ld12016_normal731;
    uint32_t ld12021_normal732;
    uint32_t ld12026_normal733;
    uint32_t ld11987735;
    uint32_t add12053737;
    uint32_t ESI_83_082;
    uint32_t EAX_872_0738;
    uint32_t call12073739;
    uint32_t call12086740;
    uint32_t call12099741;
    uint32_t ld12138_normal742;
    uint32_t ld12150_normal743;
    uint32_t ld12154_normal744;
    uint32_t ld12160_normal745;
    uint32_t ld12165_normal746;
    uint32_t ld12176_normal747;
    uint32_t ld12132748;
    uint32_t add12190749;
    uint32_t ld12201750;
    uint32_t ESI_86_084;
    uint32_t EAX_889_0751;
    uint32_t call12216752;
    uint32_t call12229753;
    uint32_t call12242754;
    uint32_t ld12266755;
    uint32_t ld12270756;
    uint64_t zext1227186;
    uint32_t ld12274757;
    uint64_t zext1227788;
    uint32_t ld12285758;
    uint32_t ld12318_normal759;
    uint32_t ld12330_normal760;
    uint32_t ld12334_normal761;
    uint64_t zext12336_normal90;
    uint32_t ld12339_normal762;
    uint64_t zext12342_normal92;
    uint32_t ld12350_normal763;
    uint32_t ld12306764;
    uint32_t add12364765;
    uint32_t ld12375766;
    uint32_t ESI_89_094;
    uint32_t EAX_909_0767;
    uint32_t call12390768;
    uint32_t call12403769;
    uint32_t call12416770;
    uint32_t ld12432771;
    uint32_t ld12436772;
    uint64_t zext1243796;
    uint32_t ld12440773;
    uint64_t zext1244498;
    uint32_t ld12488_normal774;
    uint32_t ld12500_normal775;
    uint32_t ld12504_normal776;
    uint64_t zext12506_normal100;
    uint32_t ld12509_normal777;
    uint64_t zext12513_normal102;
    uint32_t ld12522_normal_normal778;
    uint32_t ld12528_normal_normal779;
    uint32_t ld12462780;
    uint32_t add12549781;
    uint32_t EAX_930_0782;
    uint32_t call12569783;
    uint32_t call12582784;
    uint32_t call12595785;
    uint32_t ld12622786;
    uint32_t ld12627787;
    uint32_t ld12632788;
    uint32_t ld12686_normal790;
    uint32_t ld12708_normal791;
    uint32_t ld12713_normal792;
    uint32_t ld12718_normal793;
    uint32_t ld12743_normal_normal795;
    uint32_t ld12666796;
    uint32_t add12764797;
    uint32_t EAX_949_0798;
    uint32_t call12784799;
    uint32_t call12797800;
    uint32_t call12808801;
    uint32_t call12818802;
    uint32_t call12830803;
    uint32_t ld12870804;
    uint32_t add12881805;
    uint32_t ld12896806;
    uint32_t ld12919_normal807;
    uint32_t ld12961808;
    uint32_t ld12983809;
    uint32_t ld12988810;
    uint32_t ld12993811;
    uint32_t ld13029_normal813;
    uint32_t ld13080814;
    uint32_t EBP_201_0816;
    uint32_t ESP_912_0817;
    uint32_t ld13122818;
    uint32_t add13130819;
    uint32_t sub13132820;
    uint32_t add13136821;
    uint32_t call1314913909822;
    uint32_t ld3679823;
    uint32_t ld12919824;
    uint32_t add6474825;
    uint32_t ld8030826;
    uint32_t ld8036827;
    uint32_t ld8319828;
    uint32_t ld8962829;
    uint32_t add8963830;
    uint32_t ld9197831;
    uint32_t add9198832;
    uint32_t ld9724833;
    uint32_t add9725834;
    uint32_t ld9991835;
    uint32_t add9992836;
    uint32_t ld10124837;
    uint32_t ld10284838;
    uint32_t ld10400839;
    uint32_t ld10590840;
    uint32_t ld10767841;
    uint32_t ld10943842;
    uint32_t ld11088_nested843;
    uint32_t ld11057844;
    uint32_t ld11088_normal845;
    uint32_t ld11088846;
    uint32_t ld4231847;
    uint32_t ld4373848;
    uint32_t ld5590849;
    uint32_t ld5861850;
    uint32_t ld8133851;
    uint32_t ld9047852;
    uint32_t ld9824853;
    uint32_t ld10521854;
    uint32_t ld11830855;
    uint32_t ld11835856;
    uint32_t ld12021858;
    uint32_t ld12026859;
    uint32_t ld12154861;
    uint32_t ld12165862;
    uint32_t ld12312863;
    uint32_t ld12334864;
    uint32_t ld12339865;
    uint32_t ld12528_nested866;
    uint32_t ld12469867;
    uint32_t ld12504868;
    uint32_t ld12509869;
    uint32_t ld12528_normal870;
    uint32_t ld12528871;
    uint32_t ld12743_nested872;
    uint32_t ld12713873;
    uint32_t ld12718874;
    uint32_t ld12743_normal876;
    uint32_t ld12743877;
    uint32_t ld13055878;
    uint32_t ld13175879;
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
    volatile unsigned char seh_inner_normal880;
    volatile unsigned char seh_inner_normal881;
    volatile unsigned char seh_inner_normal882;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    frame0.var_m78 = -1;
    goto L_bb_1;
L_bb_1:
    frame0.var_m10 = 1;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7128U);
    call104 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7128U));
    frame0.var_m14 = 0;
    frame0.var_m18 = (uint32_t)(uintptr_t)(&frame0.var_m8);
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call3612105 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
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
seh_cleanup926:
            goto seh_cleanup927;
seh_cleanup927:
            ld3679823 = frame0.var_m8;
            if (((unsigned)frame0.var_m24 != 0)) {
                goto seh_cleanup928;
            } else {
                goto seh_cleanup930;
            }
seh_cleanup928:
            goto seh_cleanup929;
seh_cleanup929:
            goto seh_cleanup_done931;
seh_cleanup930:
            frame0.var_m8 = (ld3679823 + 1);
            goto seh_cleanup929;
seh_cleanup_done931:;
        }
    }
L_bb_6_normal:
    ld3679_normal106 = frame0.var_m8;
    if (((unsigned)frame0.var_m24 != 0)) {
        goto L_bb_3_finally_after;
    } else {
        goto L_bb_7_normal;
    }
L_bb_7_normal:
    frame0.var_m8 = (ld3679_normal106 + 1);
    goto L_bb_3_finally_after;
L_bb_3_finally_after:
    ld3654107 = frame0.var_m8;
    goto L_bb_4;
L_bb_4:
    if (((unsigned)ld3654107 == 2)) {
        goto L_bb_9;
    } else {
        goto L_bb_5;
    }
L_bb_5:
    *(uint32_t *)((char*)&frame0 + 36) = ld3654107;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call3665108 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_10;
L_bb_9:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call3697109 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_10;
L_bb_10:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7174U);
    call3710110 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7174U));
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
    add3743111 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_18_0112 = add3743111;
    goto L_bb_15;
L_seh_try_end_1_1:
    __try {
        EAX_18_0112 = 1;
        goto L_bb_15;
    } __except ((int32_t)sub_4014C0_seh_filter_4199838((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_13;
    }
L_bb_15:
    if (((unsigned)EAX_18_0112 == 1)) {
        goto L_bb_17;
    } else {
        goto L_bb_16;
    }
L_bb_16:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_18_0112;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call3763113 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_18;
L_bb_17:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call3776114 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_18;
L_bb_18:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7184U);
    call3789115 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7184U));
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
        ld3823116 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld3828117 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld3833118 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld3823116, ld3828117, (const uintptr_t *)(uintptr_t)(ld3833118));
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
    ld3856120 = frame0.var_m8;
    EAX_28_0122 = ld3856120;
    goto L_bb_23;
L_bb_22:
    sub3870121 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_28_0122 = sub3870121;
    goto L_bb_23;
L_bb_23:
    if (((unsigned)EAX_28_0122 == (unsigned)-1)) {
        goto L_bb_25;
    } else {
        goto L_bb_24;
    }
L_bb_24:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_28_0122;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call3890123 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_26;
L_bb_25:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call3903124 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_26;
L_bb_26:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7194U);
    call3916125 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7194U));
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
        ld3950126 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld3955127 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld3960128 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld3950126, ld3955127, (const uintptr_t *)(uintptr_t)(ld3960128));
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
    ld3985130 = frame0.var_m8;
    EAX_38_0132 = ld3985130;
    goto L_bb_31;
L_bb_30:
    add3999131 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_38_0132 = add3999131;
    goto L_bb_31;
L_bb_31:
    if (((unsigned)EAX_38_0132 == 2)) {
        goto L_bb_33;
    } else {
        goto L_bb_32;
    }
L_bb_32:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_38_0132;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4019133 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_34;
L_bb_33:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4032134 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_34;
L_bb_34:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71A4U);
    call4045135 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71A4U));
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
        ld4069136 = *((uint32_t volatile*)(&frame0.var_m14));
        ld4073137 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4069136))));
        add4074138 = ld4073137 + 1;
        frame0.var_m8 = add4074138;
        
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
    add4093139 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_49_0140 = add4093139;
    goto L_bb_39;
L_seh_try_end_4_1:
    __try {
        EAX_49_0140 = add4074138;
        goto L_bb_39;
    } __except ((int32_t)sub_4014C0_seh_filter_4200180((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_37;
    }
L_bb_39:
    if (((unsigned)EAX_49_0140 == 2)) {
        goto L_bb_41;
    } else {
        goto L_bb_40;
    }
L_bb_40:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_49_0140;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4113141 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_42;
L_bb_41:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4126142 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_42;
L_bb_42:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71B4U);
    call4139143 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71B4U));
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
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            frame0.var_mF4 = 0;
            frame0.var_mF8 = -1073741675;
            ld4177144 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld4182145 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld4187146 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld4177144, ld4182145, (const uintptr_t *)(uintptr_t)(ld4187146));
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
seh_cleanup933:
                goto seh_cleanup934;
seh_cleanup934:
                ld4231847 = frame0.var_m8;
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
                frame0.var_m8 = (ld4231847 + 1);
                goto seh_cleanup936;
seh_cleanup_done938:;
            }
        }
L_bb_47_normal:
        ld4231_normal148 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4237_normal149 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld4237_normal149 == 0)) {
            goto L_bb_45_finally_after;
        } else {
            goto L_bb_48_normal;
        }
L_bb_48_normal:
        frame0.var_m8 = (ld4231_normal148 + 1);
        goto L_bb_45_finally_after;
L_bb_45_finally_after:
        ld4225150 = *((uint32_t volatile*)(&frame0.var_m8));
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
    ld4262151 = frame0.var_m8;
    if (((unsigned)ld4262151 != 2)) {
        goto L_bb_51_phi_bb_53;
    } else {
        goto L_bb_52;
    }
L_bb_52:
    frame0.var_m8 = 3;
    EAX_63_0152 = 3;
    goto L_bb_54;
L_bb_51_phi_bb_53:
    EAX_63_0152 = ld4262151;
    goto L_bb_54;
L_seh_try_end_5_1:
    __try {
        EAX_63_0152 = ld4225150;
        goto L_bb_54;
    } __except ((int32_t)sub_4014C0_seh_filter_4200339((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_51;
    }
L_bb_54:
    if (((unsigned)EAX_63_0152 == 3)) {
        goto L_bb_56;
    } else {
        goto L_bb_55;
    }
L_bb_55:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_63_0152;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4284153 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_57;
L_bb_56:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4297154 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_57;
L_bb_57:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71C4U);
    call4310155 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71C4U));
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
            ld4338156 = *((uint32_t volatile*)(&frame0.var_m14));
            ld4342157 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4338156))));
            frame0.var_m8 = (ld4342157 + 1);
            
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
seh_cleanup940:
                goto seh_cleanup941;
seh_cleanup941:
                ld4373848 = frame0.var_m8;
                if (((unsigned)frame0.var_m2C == 0)) {
                    goto seh_cleanup942;
                } else {
                    goto seh_cleanup944;
                }
seh_cleanup942:
                goto seh_cleanup943;
seh_cleanup943:
                goto seh_cleanup_done945;
seh_cleanup944:
                frame0.var_m8 = (ld4373848 + 1);
                goto seh_cleanup943;
seh_cleanup_done945:;
            }
        }
L_bb_62_normal:
        ld4373_normal158 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4379_normal159 = *((uint32_t volatile*)(&frame0.var_m2C));
        if (((unsigned)ld4379_normal159 == 0)) {
            goto L_bb_60_finally_after;
        } else {
            goto L_bb_63_normal;
        }
L_bb_63_normal:
        frame0.var_m8 = (ld4373_normal158 + 1);
        goto L_bb_60_finally_after;
L_bb_60_finally_after:
        ld4367160 = *((uint32_t volatile*)(&frame0.var_m8));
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
    ld4404161 = frame0.var_m8;
    if (((unsigned)ld4404161 != 2)) {
        goto L_bb_66_phi_bb_68;
    } else {
        goto L_bb_67;
    }
L_bb_67:
    frame0.var_m8 = 3;
    EAX_79_0162 = 3;
    goto L_bb_69;
L_bb_66_phi_bb_68:
    EAX_79_0162 = ld4404161;
    goto L_bb_69;
L_seh_try_end_7_1:
    __try {
        EAX_79_0162 = ld4367160;
        goto L_bb_69;
    } __except ((int32_t)sub_4014C0_seh_filter_4200499((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_66;
    }
L_bb_69:
    if (((unsigned)EAX_79_0162 == 3)) {
        goto L_bb_71;
    } else {
        goto L_bb_70;
    }
L_bb_70:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_79_0162;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4426163 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_72;
L_bb_71:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4439164 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_72;
L_bb_72:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71D4U);
    call4452165 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71D4U));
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
    ld4490167 = frame0.var_m8;
    EAX_92_0169 = ld4490167;
    goto L_bb_77;
L_bb_76:
    add4522168 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_92_0169 = add4522168;
    goto L_bb_77;
L_bb_77:
    if (((unsigned)EAX_92_0169 == 2)) {
        goto L_bb_79;
    } else {
        goto L_bb_78;
    }
L_bb_78:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_92_0169;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4542170 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_80;
L_bb_79:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4555171 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_80;
L_bb_80:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71E4U);
    call4568172 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71E4U));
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
    ld4618174 = frame0.var_m8;
    EAX_106_0176 = ld4618174;
    goto L_bb_85;
L_bb_84:
    add4651175 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_106_0176 = add4651175;
    goto L_bb_85;
L_bb_85:
    if (((unsigned)EAX_106_0176 == 2)) {
        goto L_bb_87;
    } else {
        goto L_bb_86;
    }
L_bb_86:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_106_0176;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4671177 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_88;
L_bb_87:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4684178 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_88;
L_bb_88:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71F4U);
    call4697179 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71F4U));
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
    } __except ((int32_t)sub_4014C0_seh_filter_4200892((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_92;
    }
L_bb_90:
    ld4742181 = frame0.var_m8;
    EAX_120_0183 = ld4742181;
    goto L_bb_93;
L_bb_92:
    sub4775182 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_120_0183 = sub4775182;
    goto L_bb_93;
L_bb_93:
    if (((unsigned)EAX_120_0183 == 0x62)) {
        goto L_bb_95;
    } else {
        goto L_bb_94;
    }
L_bb_94:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_120_0183;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4795184 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_96;
L_bb_95:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4808185 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_96;
L_bb_96:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7204U);
    call4821186 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7204U));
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
    ld4874188 = frame0.var_m8;
    EAX_134_0190 = ld4874188;
    goto L_bb_101;
L_bb_100:
    sub4907189 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_134_0190 = sub4907189;
    goto L_bb_101;
L_bb_101:
    if (((unsigned)EAX_134_0190 == 0x62)) {
        goto L_bb_103;
    } else {
        goto L_bb_102;
    }
L_bb_102:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_134_0190;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4927191 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_104;
L_bb_103:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4940192 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_104;
L_bb_104:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U);
    call4953193 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U));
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
    ld4987195 = frame0.var_m8;
    EAX_158_0203 = ld4987195;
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
    ld5048197 = frame0.var_m8;
    EAX_157_0202 = ld5048197;
    goto L_bb_116;
L_bb_112:
    ld5082198 = frame0.var_m8;
    if (((unsigned)ld5082198 == 1)) {
        goto L_bb_114;
    } else {
        goto L_bb_113;
    }
L_bb_113:
    *(uint32_t *)((char*)&frame0 + 36) = ld5082198;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5096199 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_115;
L_bb_114:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U);
    call5109200 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U));
    goto L_bb_115;
L_bb_115:
    add5125201 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_157_0202 = add5125201;
    goto L_bb_116;
L_bb_116:
    EAX_158_0203 = EAX_157_0202;
    goto L_bb_117;
L_bb_117:
    if (((unsigned)EAX_158_0203 == 2)) {
        goto L_bb_119;
    } else {
        goto L_bb_118;
    }
L_bb_118:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_158_0203;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5145204 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_120;
L_bb_119:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5158205 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_120;
L_bb_120:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7234U);
    call5171206 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7234U));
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
    ld5217208 = frame0.var_m8;
    EAX_183_0216 = ld5217208;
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
    ld5278210 = frame0.var_m8;
    EAX_182_0215 = ld5278210;
    goto L_bb_132;
L_bb_128:
    ld5312211 = frame0.var_m8;
    if (((unsigned)ld5312211 == 1)) {
        goto L_bb_130;
    } else {
        goto L_bb_129;
    }
L_bb_129:
    *(uint32_t *)((char*)&frame0 + 36) = ld5312211;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5326212 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_131;
L_bb_130:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U);
    call5339213 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U));
    goto L_bb_131;
L_bb_131:
    add5355214 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_182_0215 = add5355214;
    goto L_bb_132;
L_bb_132:
    EAX_183_0216 = EAX_182_0215;
    goto L_bb_133;
L_bb_133:
    if (((unsigned)EAX_183_0216 == 2)) {
        goto L_bb_135;
    } else {
        goto L_bb_134;
    }
L_bb_134:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_183_0216;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5375217 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_136;
L_bb_135:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5388218 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_136;
L_bb_136:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7244U);
    call5401219 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7244U));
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
    ld5444221 = frame0.var_m8;
    EAX_191_0222 = ld5444221;
    goto L_bb_141;
L_bb_141:
    if (((unsigned)EAX_191_0222 == 2)) {
        goto L_bb_147;
    } else {
        goto L_bb_142;
    }
L_bb_142:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_191_0222;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5459223 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_148;
L_bb_144:
    neverd_seh_normal = 0;
    __try {
        ld5502224 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5502224 + 1);
        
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
    ld5526225 = frame0.var_m8;
    EAX_191_0222 = ld5526225;
    goto L_bb_141;
L_bb_147:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5543226 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_148;
L_bb_148:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7254U);
    call5556227 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7254U));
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
                ld5590849 = frame0.var_m8;
                goto seh_cleanup950;
seh_cleanup950:
                frame0.var_m8 = (ld5590849 + 1);
                EBP_51_0229 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5590_normal228 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_153_normal;
L_bb_153_normal:
        frame0.var_m8 = (ld5590_normal228 + 1);
        EBP_51_0229 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_154;
L_bb_154:
        sub5599230 = (EBP_51_0229 + -116) - 4;
        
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
    ld5617231 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0229 + 0x6C))));
    if (((unsigned)ld5617231 == 3)) {
        goto L_bb_158;
    } else {
        goto L_bb_156;
    }
L_bb_156:
    *(uint32_t *)((void*)sub5599230) = ld5617231;
    *(uint32_t *)((void*)(sub5599230 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5631232 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_159;
L_bb_158:
    *(uint32_t *)((void*)sub5599230) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5657233 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_159;
L_bb_159:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7264U);
    call5670234 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7264U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0229 + 0x6C)))) = 0;
    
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
                *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_51_0229 + 0x6C))) = 1;
                *(uint32_t*)((char*)&frame0 + 36) = -1073741675;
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
        ld5789_normal236 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5789_normal236 + 1);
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
    ld5729237 = frame0.var_m8;
    if (((unsigned)ld5729237 == 4)) {
        goto L_bb_173;
    } else {
        goto L_bb_167;
    }
L_bb_167:
    *(uint32_t *)((char*)&frame0 + 36) = ld5729237;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5742238 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_174;
L_bb_169:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld5759239 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld5759239 + 1);
            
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
        ld5789_local_unwind240 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5789_local_unwind240 + 1);
        goto L_bb_170;
L_bb_170:
        ld5783241 = *((uint32_t volatile*)(&frame0.var_m8));
        neverd_seh_normal = 1;
        goto L_bb_165;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_173:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5813242 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_174;
L_bb_174:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7274U);
    call5826243 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7274U));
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
                ld5861850 = frame0.var_m8;
                goto seh_cleanup957;
seh_cleanup957:
                frame0.var_m8 = (ld5861850 + 1);
                EBP_57_0245 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5861_normal244 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_179_normal;
L_bb_179_normal:
        frame0.var_m8 = (ld5861_normal244 + 1);
        EBP_57_0245 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_180;
L_bb_180:
        add5869246 = EBP_57_0245 + -116;
        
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
    ld5884247 = *(uint32_t *)((void*)(EBP_57_0245 + 0x6C));
    goto L_bb_183;
L_bb_183:
    if (((unsigned)ld5884247 == 3)) {
        goto L_bb_186;
    } else {
        goto L_bb_184;
    }
L_bb_184:
    sub5891248 = add5869246 - 4;
    *(uint32_t *)((void*)sub5891248) = ld5884247;
    *(uint32_t *)((void*)(sub5891248 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5898249 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_187;
L_bb_186:
    *(uint32_t *)((void*)(add5869246 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5924250 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_187;
L_bb_187:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7284U);
    call5937251 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7284U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_188;
L_bb_188:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C))) = 1;
        add5958252 = EBP_57_0245 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 36) = add5958252;
        *(uint32_t*)((char*)&frame0 + 32) = -1073741819;
        sub_401240(-1073741819, add5958252);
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
    ld5996254 = *(uint32_t *)((void*)(EBP_57_0245 + 0x6C));
    goto L_bb_190;
L_bb_190:
    if (((unsigned)ld5996254 == 4)) {
        goto L_bb_193;
    } else {
        goto L_bb_191;
    }
L_bb_191:
    *(uint32_t *)((char*)&frame0 + 36) = ld5996254;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6009255 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_194;
L_bb_193:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6035256 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_194;
L_bb_194:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7294U);
    call6048257 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7294U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_195;
L_bb_195:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C))) = 1;
        add6069258 = EBP_57_0245 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 36) = add6069258;
        sub_401440(add6069258);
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
    ld6104260 = *(uint32_t *)((void*)(EBP_57_0245 + 0x6C));
    if (((unsigned)ld6104260 == 5)) {
        goto L_bb_198;
    } else {
        goto L_bb_196;
    }
L_bb_196:
    *(uint32_t *)((char*)&frame0 + 36) = ld6104260;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6117261 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_199;
L_bb_198:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6149262 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_199;
L_bb_199:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72A4U);
    call6162263 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72A4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C)))) = 0;
    add6177264 = EBP_57_0245 + -104;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = add6177264;
    call6195265 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6177264), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_200;
L_bb_200:
    if (((unsigned)call6195265 == 0)) {
        goto L_bb_796;
    } else {
        goto L_bb_201;
    }
L_bb_201:
    add6219266 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C)))) = add6219266;
    if (((unsigned)add6219266 == 2)) {
        goto L_bb_203;
    } else {
        goto L_bb_202;
    }
L_bb_202:
    *(uint32_t *)((char*)&frame0 + 36) = add6219266;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6238267 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_204;
L_bb_203:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6251268 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_204;
L_bb_204:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72B4U);
    call6264269 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72B4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C)))) = 0;
    add6279270 = EBP_57_0245 + -104;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = add6279270;
    call6297271 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6279270), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_205;
L_bb_205:
    if (((unsigned)call6297271 == 0)) {
        goto L_bb_797;
    } else {
        goto L_bb_206;
    }
L_bb_206:
    add6321272 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C)))) = add6321272;
    if (((unsigned)add6321272 == 3)) {
        goto L_bb_208;
    } else {
        goto L_bb_207;
    }
L_bb_207:
    *(uint32_t *)((char*)&frame0 + 36) = add6321272;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6340273 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_209;
L_bb_208:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6353274 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_209;
L_bb_209:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72C4U);
    call6366275 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72C4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_seh_after_wait;
L_seh_after_wait:
    neverd_seh_normal = 0;
    __try {
        add6383276 = EBP_57_0245 + -104;
        *(uint32_t*)((char*)&frame0 + 36) = 0x1D;
        *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(void*)_seh_longjmp_unwind;
        frame0.var_mF4 = 2;
        frame0.var_mF8 = add6383276;
        __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6383276), 2, (uint32_t)(void*)_seh_longjmp_unwind, 0x1D);
        goto L_bb_210;
L_bb_210:
        ld6417278 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C))) = (ld6417278 + 1);
        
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
            add6474825 = frame0.var_m8 + 1;
            frame0.var_m8 += 1;
            if (((unsigned)add6474825 == 2)) {
                goto seh_cleanup964;
            } else {
                goto seh_cleanup965;
            }
seh_cleanup964:
            frame0.var_m8 = 3;
            *(uint32_t *)((char*)&frame0 + 36) = 1;
            *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
            __builtin_unreachable();
seh_cleanup965:
            goto seh_cleanup_done966;
seh_cleanup_done966:;
        }
    }
L_bb_212_normal:
    add6474_normal279 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    if (((unsigned)add6474_normal279 == 2)) {
        goto L_bb_802_normal;
    } else {
        goto L_bb_210_finally_after;
    }
L_bb_802_normal:
    frame0.var_m8 = 3;
    *(uint32_t *)((char*)&frame0 + 36) = 1;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
    __builtin_unreachable();
L_bb_210_finally_after:
    ld6438280 = *(uint32_t *)((void*)(EBP_57_0245 + 0x6C));
    if (((unsigned)ld6438280 == 5)) {
        goto L_bb_214;
    } else {
        goto L_bb_211;
    }
L_bb_211:
    *(uint32_t *)((char*)&frame0 + 36) = ld6438280;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6451281 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_215;
L_bb_214:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6490282 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_215;
L_bb_215:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72D4U);
    call6503283 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72D4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C)))) = 0;
    add6518284 = EBP_57_0245 + -104;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = add6518284;
    call6536285 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6518284), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_216;
L_bb_216:
    if (((unsigned)call6536285 == 0)) {
        goto L_bb_803;
    } else {
        goto L_bb_219;
    }
L_bb_218:
    add6560286 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_311_0288 = add6560286;
    goto L_bb_220;
L_bb_219:
    add6572287 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C)))) = add6572287;
    EAX_311_0288 = add6572287;
    goto L_bb_220;
L_bb_220:
    if (((unsigned)EAX_311_0288 == 3)) {
        goto L_bb_222;
    } else {
        goto L_bb_221;
    }
L_bb_221:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_311_0288;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6592289 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_223;
L_bb_222:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6605290 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_223;
L_bb_223:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72E4U);
    call6618291 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72E4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call6650292 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_224;
L_bb_224:
    if (((unsigned)call6650292 != 0)) {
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
                    ld6669293 = *((uint32_t volatile*)(&frame0.var_m8));
                    frame0.var_m8 = (ld6669293 + 1);
                    *(uint32_t*)((char*)&frame0 + 36) = call6650292;
                    *(uint32_t*)((char*)&frame0 + 32) = call6650292;
                    frame0.var_mF4 = call6650292;
                    frame0.var_mF8 = -1073741675;
                    ld6697294 = *((uint32_t volatile*)(&frame0.var_mF4));
                    ld6702295 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
                    ld6707296 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
                    RaiseException(-1073741675, ld6697294, ld6702295, (const uintptr_t *)(uintptr_t)(ld6707296));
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
                ld6752_normal298 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld6752_normal298 + 1);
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
                    ld13055878 = frame0.var_m8;
                    frame0.var_m8 = (ld13055878 + 1);
                    *(uint32_t *)((char*)&frame0 + 36) = 1;
                    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_808_normal:
            neverd_seh_normal = 0;
            ld13055_normal299 = *((uint32_t volatile*)(&frame0.var_m8));
            goto L_bb_809_normal;
L_bb_809_normal:
            frame0.var_m8 = (ld13055_normal299 + 1);
            *(uint32_t*)((char*)&frame0 + 36) = 1;
            *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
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
    add6779300 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_330_0302 = add6779300;
    goto L_bb_238;
L_bb_237:
    add6791301 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_330_0302 = add6791301;
    goto L_bb_238;
L_bb_238:
    if (((unsigned)EAX_330_0302 == 5)) {
        goto L_bb_240;
    } else {
        goto L_bb_239;
    }
L_bb_239:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_330_0302;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6811303 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_241;
L_bb_240:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6824304 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_241;
L_bb_241:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72F4U);
    call6837305 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72F4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call6869306 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_242;
L_bb_242:
    if (((unsigned)call6869306 == 0)) {
        goto L_bb_810;
    } else {
        goto L_bb_247;
    }
L_bb_246:
    add6919307 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_349_0309 = add6919307;
    goto L_bb_248;
L_bb_247:
    add6931308 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_349_0309 = add6931308;
    goto L_bb_248;
L_bb_248:
    if (((unsigned)EAX_349_0309 == 7)) {
        goto L_bb_250;
    } else {
        goto L_bb_249;
    }
L_bb_249:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_349_0309;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6951310 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_251;
L_bb_250:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6964311 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_251;
L_bb_251:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7304U);
    call6977312 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7304U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call7009313 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_252;
L_bb_252:
    if (((unsigned)call7009313 == 0)) {
        goto L_bb_814;
    } else {
        goto L_bb_257;
    }
L_bb_256:
    add7059314 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_365_0316 = add7059314;
    goto L_bb_258;
L_bb_257:
    add7071315 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_365_0316 = add7071315;
    goto L_bb_258;
L_bb_258:
    if (((unsigned)EAX_365_0316 == 8)) {
        goto L_bb_260;
    } else {
        goto L_bb_259;
    }
L_bb_259:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_365_0316;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7091317 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_261;
L_bb_260:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7104318 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_261;
L_bb_261:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7314U);
    call7117319 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7314U));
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
            ld7137320 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld7137320 + 1);
            *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(&frame0.var_m8);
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
        ld7203322 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7203322 + 2);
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
    ld7216323 = frame0.var_m8;
    EAX_383_0325 = ld7216323;
    goto L_bb_271;
L_bb_270:
    add7223324 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_383_0325 = add7223324;
    goto L_bb_271;
L_bb_271:
    if (((unsigned)EAX_383_0325 == 0x37)) {
        goto L_bb_273;
    } else {
        goto L_bb_272;
    }
L_bb_272:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_383_0325;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7243326 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_274;
L_bb_273:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7256327 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_274;
L_bb_274:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7324U);
    call7269328 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7324U));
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
    } __except ((int32_t)sub_4014C0_seh_filter_4203535((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_278;
    }
L_bb_276:
    ld7321330 = frame0.var_m8;
    EAX_397_0332 = ld7321330;
    goto L_bb_279;
L_bb_278:
    add7354331 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_397_0332 = add7354331;
    goto L_bb_279;
L_bb_279:
    if (((unsigned)EAX_397_0332 == 2)) {
        goto L_bb_281;
    } else {
        goto L_bb_280;
    }
L_bb_280:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_397_0332;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7374333 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_282;
L_bb_281:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7387334 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_282;
L_bb_282:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U);
    call7400335 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call7413336 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7350U);
    call7426337 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7350U));
    frame0.var_m8 = 0;
    BL_1_0_low338 = 0;
    EDX_192_0339 = 0;
    ECX_205_0340 = 0;
    EAX_405_0341 = 0;
    goto L_bb_283;
L_bb_283:
    frame0.var_mC = ECX_205_0340;
    if ((10 <= (unsigned)EDX_192_0339)) {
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
        if (BL_1_0_low338) {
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
    ld7454342 = frame0.var_m8;
    ECX_223_0349 = ECX_205_0340;
    EAX_432_0350 = ld7454342;
    goto L_bb_293;
L_bb_288:
    __try {
        add7455343 = EAX_405_0341 + 1;
        frame0.var_m8 = add7455343;
        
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
    ld7466344 = frame0.var_m8;
    goto L_bb_291;
L_bb_291:
    ld7473345 = frame0.var_mC;
    ECX_222_0346 = ld7473345;
    EAX_430_0347 = (ld7466344 + 0x28);
    goto L_bb_292;
L_seh_try_end_46_2:
    __try {
        ECX_222_0346 = ECX_205_0340;
        EAX_430_0347 = add7455343;
        goto L_bb_292;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_290;
    }
L_bb_292:
    add7476348 = EAX_430_0347 + 2;
    frame0.var_m8 = add7476348;
    ECX_223_0349 = ECX_222_0346;
    EAX_432_0350 = add7476348;
    goto L_bb_293;
L_bb_293:
    add7481351 = ECX_223_0349 + 1;
    BL_1_0_low338 = ((uint8_t)(add7481351) & 0x1);
    EDX_192_0339 = add7481351;
    ECX_205_0340 = add7481351;
    EAX_405_0341 = EAX_432_0350;
    goto L_bb_283;
L_bb_294:
    if (((unsigned)EAX_405_0341 == 0xF)) {
        goto L_bb_296;
    } else {
        goto L_bb_295;
    }
L_bb_295:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_405_0341;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7499352 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_297;
L_bb_296:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7512353 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_297;
L_bb_297:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7360U);
    call7525354 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7360U));
    frame0.var_m8 = 0;
    DL_198_0_low355 = 0;
    ECX_211_0356 = 0;
    ESI_31_0357 = 0;
    EAX_413_0358 = 0;
    goto L_bb_298;
L_bb_298:
    frame0.var_mC = ESI_31_0357;
    if ((10 <= (unsigned)ECX_211_0356)) {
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
        if (DL_198_0_low355) {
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
    ld7568359 = frame0.var_m8;
    EAX_421_0361 = ld7568359;
    goto L_bb_305;
L_bb_303:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (EAX_413_0358 + 1);
        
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
    add7596360 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_421_0361 = add7596360;
    goto L_bb_305;
L_bb_305:
    add7603362 = ESI_31_0357 + 1;
    DL_198_0_low355 = ((uint8_t)(add7603362) & 0x1);
    ECX_211_0356 = add7603362;
    ESI_31_0357 = add7603362;
    EAX_413_0358 = EAX_421_0361;
    goto L_bb_298;
L_bb_307:
    if (((unsigned)EAX_413_0358 == 0x28)) {
        goto L_bb_309;
    } else {
        goto L_bb_308;
    }
L_bb_308:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_413_0358;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7640363 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_310;
L_bb_309:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7653364 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_310;
L_bb_310:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7370U);
    call7666365 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7370U));
    frame0.var_m8 = 0;
    CL_215_0_low366 = 0;
    EDX_211_0367 = 0;
    ECX_225_0368 = 0;
    EAX_435_0369 = 0;
    goto L_bb_311;
L_bb_311:
    frame0.var_mC = ECX_225_0368;
    if ((10 <= (unsigned)EDX_211_0367)) {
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
            if (CL_215_0_low366) {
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
    ld7696370 = frame0.var_m8;
    ECX_251_0383 = ECX_225_0368;
    EAX_466_0384 = ld7696370;
    goto L_bb_326;
L_bb_317:
    __try {
        __try {
            add7697371 = EAX_435_0369 + 1;
            frame0.var_m8 = add7697371;
            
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
        ld7708372 = *((uint32_t volatile*)(&frame0.var_m8));
        add7709373 = ld7708372 + 10;
        frame0.var_m8 = add7709373;
        goto L_bb_320;
L_bb_320:
        ld7720374 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_248_0375 = ld7720374;
        EAX_459_0376 = add7709373;
        goto L_bb_321;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_seh_try_end_49_2:
    __try {
        __try {
            ECX_248_0375 = ECX_225_0368;
            EAX_459_0376 = add7697371;
            goto L_bb_321;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_319;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_321:
    __try {
        add7724377 = EAX_459_0376 + 2;
        frame0.var_m8 = add7724377;
        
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
    ld7734378 = frame0.var_m8;
    goto L_bb_324;
L_bb_324:
    ld7741379 = frame0.var_mC;
    ECX_250_0380 = ld7741379;
    EAX_464_0381 = (ld7734378 + 0x14);
    goto L_bb_325;
L_seh_try_end_48_3:
    __try {
        ECX_250_0380 = ECX_248_0375;
        EAX_464_0381 = add7724377;
        goto L_bb_325;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_325:
    add7744382 = EAX_464_0381 + 3;
    frame0.var_m8 = add7744382;
    ECX_251_0383 = ECX_250_0380;
    EAX_466_0384 = add7744382;
    goto L_bb_326;
L_bb_326:
    add7749385 = ECX_251_0383 + 1;
    CL_215_0_low366 = ((uint8_t)(add7749385) & 0x1);
    EDX_211_0367 = add7749385;
    ECX_225_0368 = add7749385;
    EAX_435_0369 = EAX_466_0384;
    goto L_bb_311;
L_bb_327:
    if (((unsigned)EAX_435_0369 == 0x1E)) {
        goto L_bb_329;
    } else {
        goto L_bb_328;
    }
L_bb_328:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_435_0369;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7765386 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_330;
L_bb_329:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7778387 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_330;
L_bb_330:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7380U);
    call7791388 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7380U));
    frame0.var_m8 = 0;
    frame0.var_mC = 0;
    DL_217_0_low389 = 0;
    ECX_231_0390 = 0;
    EAX_443_0391 = 0;
    goto L_bb_331;
L_bb_331:
    if ((10 <= (unsigned)EAX_443_0391)) {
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
            if (DL_217_0_low389) {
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
        ld7915_local_unwind392 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7915_local_unwind392 + 2);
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
    ld7832393 = frame0.var_m8;
    ECX_241_0397 = ld7832393;
    goto L_bb_340;
L_bb_337:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (ECX_231_0390 + 1);
            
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
        ld7915_normal394 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7915_normal394 + 2);
        goto L_bb_338_finally_after;
L_bb_338_finally_after:
        ld7862395 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7862395 + 3);
        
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
    add7888396 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    ECX_241_0397 = add7888396;
    goto L_bb_340;
L_bb_340:
    add7901398 = frame0.var_mC + 1;
    frame0.var_mC += 1;
    DL_217_0_low389 = ((uint8_t)(add7901398) & 0x1);
    ECX_231_0390 = ECX_241_0397;
    EAX_443_0391 = add7901398;
    goto L_bb_331;
L_bb_343:
    if (((unsigned)ECX_231_0390 == 0x69)) {
        goto L_bb_345;
    } else {
        goto L_bb_344;
    }
L_bb_344:
    *(uint32_t *)((char*)&frame0 + 36) = ECX_231_0390;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7950399 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_346;
L_bb_345:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7963400 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_346;
L_bb_346:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7390U);
    call7976401 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7390U));
    BL_10_0_low402 = 0;
    EDX_232_0403 = 0;
    ECX_257_0404 = 0;
    EAX_469_0405 = 0;
    goto L_bb_347;
L_bb_347:
    frame0.var_mC = ECX_257_0404;
    frame0.var_m8 = EAX_469_0405;
    if ((10 <= (unsigned)EDX_232_0403)) {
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
        if (BL_10_0_low402) {
            goto L_bb_351;
        } else {
            goto L_bb_350;
        }
L_bb_350:
        frame0.var_m8 = (EAX_469_0405 + 1);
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
            ld8030826 = frame0.var_m8;
            ld8036827 = frame0.var_mC;
            goto seh_cleanup976;
seh_cleanup976:
            EAX_479_0408 = (ld8030826 + 2);
            t57_200_0409 = ld8036827;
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
    ld8030_normal406 = frame0.var_m8;
    ld8036_normal407 = frame0.var_mC;
    goto L_bb_354_normal;
L_bb_354_normal:
    EAX_479_0408 = (ld8030_normal406 + 2);
    t57_200_0409 = ld8036_normal407;
    goto L_bb_355;
L_bb_355:
    add8040410 = t57_200_0409 + 1;
    BL_10_0_low402 = ((uint8_t)(add8040410) & 0x1);
    EDX_232_0403 = add8040410;
    ECX_257_0404 = add8040410;
    EAX_469_0405 = EAX_479_0408;
    goto L_bb_347;
L_bb_356:
    if (((unsigned)EAX_469_0405 == 0x19)) {
        goto L_bb_358;
    } else {
        goto L_bb_357;
    }
L_bb_357:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_469_0405;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8058411 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_359;
L_bb_358:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8071412 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_359;
L_bb_359:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A0U);
    call8084413 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A0U));
    frame0.var_m8 = 0;
    frame0.var_mC = 0;
    DL_240_0_low414 = 0;
    ECX_266_0415 = 0;
    EAX_480_0416 = 0;
    goto L_bb_360;
L_bb_360:
    if ((10 <= (unsigned)EAX_480_0416)) {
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
            if (DL_240_0_low414) {
                goto L_bb_365;
            } else {
                goto L_bb_364;
            }
L_bb_364:
            frame0.var_m8 = (ECX_266_0415 + 1);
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
                ld8133851 = frame0.var_m8;
                goto seh_cleanup980;
seh_cleanup980:
                frame0.var_m8 = (ld8133851 + 2);
                EBP_100_0418 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld8133_normal417 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_368_normal;
L_bb_368_normal:
        frame0.var_m8 = (ld8133_normal417 + 2);
        EBP_100_0418 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8162419 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0418 + 0x6C))));
    goto L_bb_372;
L_bb_372:
    add8183420 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0418 + 0x68))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0418 + 0x68)))) = add8183420;
    DL_240_0_low414 = ((uint8_t)(add8183420) & 0x1);
    ECX_266_0415 = ld8162419;
    EAX_480_0416 = add8183420;
    goto L_bb_360;
L_bb_373:
    if (((unsigned)ECX_266_0415 == 0x4B)) {
        goto L_bb_375;
    } else {
        goto L_bb_374;
    }
L_bb_374:
    *(uint32_t *)((char*)&frame0 + 36) = ECX_266_0415;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8204421 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_376;
L_bb_375:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8217422 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_376;
L_bb_376:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B0U);
    call8230423 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B0U));
    frame0.var_mC = 0;
    DL_249_0_low424 = 0;
    ECX_281_0425 = 0;
    EAX_492_0426 = 0;
    goto L_bb_377;
L_bb_377:
    frame0.var_m8 = ECX_281_0425;
    if ((10 <= (unsigned)EAX_492_0426)) {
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
            if (DL_249_0_low424) {
                goto L_bb_382;
            } else {
                goto L_bb_381;
            }
L_bb_381:
            frame0.var_m8 = (ECX_281_0425 + 1);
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
        ld8306_normal427 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8306_normal427 + 2);
        goto L_bb_383_finally_after;
L_bb_383_finally_after:
        ld8280428 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8280428 + 4);
        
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
            ld8319828 = frame0.var_m8;
            goto seh_cleanup986;
seh_cleanup986:
            ECX_296_0430 = (ld8319828 + 5);
            EBP_104_0431 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8319_normal429 = frame0.var_m8;
    goto L_bb_387_normal;
L_bb_387_normal:
    ECX_296_0430 = (ld8319_normal429 + 5);
    EBP_104_0431 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_388;
L_bb_388:
    add8328432 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_104_0431 + 0x68))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_104_0431 + 0x68)))) = add8328432;
    DL_249_0_low424 = ((uint8_t)(add8328432) & 0x1);
    ECX_281_0425 = ECX_296_0430;
    EAX_492_0426 = add8328432;
    goto L_bb_377;
L_bb_389:
    if (((unsigned)ECX_281_0425 == 0x73)) {
        goto L_bb_391;
    } else {
        goto L_bb_390;
    }
L_bb_390:
    *(uint32_t *)((char*)&frame0 + 36) = ECX_281_0425;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8349433 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_392;
L_bb_391:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8362434 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_392;
L_bb_392:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C0U);
    call8375435 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C0U));
    BL_15_0_low436 = 0;
    EDX_258_0437 = 0;
    ECX_297_0438 = 0;
    ESI_44_0439 = 0;
    EAX_503_0440 = 0;
    goto L_bb_393;
L_bb_393:
    frame0.var_mC = ECX_297_0438;
    frame0.var_m8 = EAX_503_0440;
    if ((10 <= (unsigned)EDX_258_0437)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(BL_15_0_low436) & 0x1))) == (uint8_t)(0))) {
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
    ld8408441 = frame0.var_m8;
    EAX_506_0442 = ld8408441;
    goto L_bb_398;
L_bb_393_phi_bb_398:
    EAX_506_0442 = EAX_503_0440;
    goto L_bb_398;
L_bb_398:
    if (((unsigned)EAX_506_0442 == 3)) {
        goto L_bb_405;
    } else {
        goto L_bb_399;
    }
L_bb_399:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_506_0442;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8421443 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_406;
L_bb_400:
    __try {
        add8431444 = ESI_44_0439 + 1;
        frame0.var_m8 = add8431444;
        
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
    ld8444445 = frame0.var_m8;
    goto L_bb_403;
L_bb_403:
    ld8451446 = frame0.var_mC;
    ECX_315_0447 = ld8451446;
    EAX_529_0448 = (ld8444445 + 0x28);
    goto L_bb_404;
L_seh_try_end_57_2:
    __try {
        ECX_315_0447 = ECX_297_0438;
        EAX_529_0448 = add8431444;
        goto L_bb_404;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_402;
    }
L_bb_404:
    add8453449 = EAX_529_0448 + 2;
    add8454450 = ECX_315_0447 + 1;
    BL_15_0_low436 = ((uint8_t)(add8454450) & 0x1);
    EDX_258_0437 = add8454450;
    ECX_297_0438 = add8454450;
    ESI_44_0439 = add8453449;
    EAX_503_0440 = add8453449;
    goto L_bb_393;
L_bb_405:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8462451 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_406;
L_bb_406:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D0U);
    call8475452 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D0U));
    BL_17_0_low453 = 0;
    EDX_264_0454 = 0;
    ECX_303_0455 = 0;
    ESI_46_0456 = 0;
    EAX_512_0457 = 0;
    goto L_bb_407;
L_bb_407:
    frame0.var_mC = ECX_303_0455;
    frame0.var_m8 = EAX_512_0457;
    if ((10 <= (unsigned)EDX_264_0454)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(BL_17_0_low453) & 0x1))) == (uint8_t)(0))) {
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
    ld8523458 = frame0.var_m8;
    EAX_520_0459 = ld8523458;
    goto L_bb_412;
L_bb_407_phi_bb_412:
    EAX_520_0459 = EAX_512_0457;
    goto L_bb_412;
L_bb_412:
    if (((unsigned)EAX_520_0459 == 8)) {
        goto L_bb_417;
    } else {
        goto L_bb_413;
    }
L_bb_413:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_520_0459;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8537460 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_418;
L_bb_414:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (ESI_46_0456 + 1);
        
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
    add8581461 = frame0.var_m8 + 3;
    add8582462 = frame0.var_mC + 1;
    BL_17_0_low453 = ((uint8_t)(add8582462) & 0x1);
    EDX_264_0454 = add8582462;
    ECX_303_0455 = add8582462;
    ESI_46_0456 = add8581461;
    EAX_512_0457 = add8581461;
    goto L_bb_407;
L_bb_417:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8609463 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_418;
L_bb_418:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E0U);
    call8622464 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E0U));
    CL_290_0_low465 = 0;
    EDX_276_0466 = 0;
    ECX_318_0467 = 0;
    EAX_533_0468 = 0;
    goto L_bb_419;
L_bb_419:
    frame0.var_mC = ECX_318_0467;
    frame0.var_m8 = EAX_533_0468;
    if ((10 <= (unsigned)EDX_276_0466)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(CL_290_0_low465) & 0x1))) == (uint8_t)(0))) {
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
    ld8655469 = frame0.var_m8;
    EAX_536_0470 = ld8655469;
    goto L_bb_425;
L_bb_419_phi_bb_425:
    EAX_536_0470 = EAX_533_0468;
    goto L_bb_425;
L_bb_425:
    if (((unsigned)EAX_536_0470 == 6)) {
        goto L_bb_436;
    } else {
        goto L_bb_426;
    }
L_bb_426:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_536_0470;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8668471 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_437;
L_bb_427:
    __try {
        __try {
            add8679472 = EAX_533_0468 + 1;
            frame0.var_m8 = add8679472;
            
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
        ld8690473 = *((uint32_t volatile*)(&frame0.var_m8));
        add8691474 = ld8690473 + 10;
        frame0.var_m8 = add8691474;
        goto L_bb_430;
L_bb_430:
        ld8702475 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_341_0476 = ld8702475;
        EAX_559_0477 = add8691474;
        goto L_bb_431;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_seh_try_end_60_2:
    __try {
        __try {
            ECX_341_0476 = ECX_318_0467;
            EAX_559_0477 = add8679472;
            goto L_bb_431;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_429;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_431:
    __try {
        add8706478 = EAX_559_0477 + 2;
        frame0.var_m8 = add8706478;
        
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
    ld8716479 = frame0.var_m8;
    goto L_bb_434;
L_bb_434:
    ld8723480 = frame0.var_mC;
    ECX_343_0481 = ld8723480;
    EAX_564_0482 = (ld8716479 + 0x14);
    goto L_bb_435;
L_seh_try_end_59_3:
    __try {
        ECX_343_0481 = ECX_341_0476;
        EAX_564_0482 = add8706478;
        goto L_bb_435;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_435:
    add8726483 = ECX_343_0481 + 1;
    CL_290_0_low465 = ((uint8_t)(add8726483) & 0x1);
    EDX_276_0466 = add8726483;
    ECX_318_0467 = add8726483;
    EAX_533_0468 = (EAX_564_0482 + 3);
    goto L_bb_419;
L_bb_436:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8732484 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_437;
L_bb_437:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F0U);
    call8745485 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F0U));
    frame0.var_mC = 0;
    DL_282_0_low486 = 0;
    ECX_324_0487 = 0;
    ESI_52_0488 = 0;
    EAX_542_0489 = 0;
    goto L_bb_438;
L_bb_438:
    frame0.var_m8 = ECX_324_0487;
    if ((10 <= (unsigned)EAX_542_0489)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_282_0_low486) & 0x1))) == (uint8_t)(0))) {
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
        ld8889_local_unwind490 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8889_local_unwind490 + 2);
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
    ld8791491 = frame0.var_m8;
    ECX_334_0492 = ld8791491;
    goto L_bb_444;
L_bb_438_phi_bb_444:
    ECX_334_0492 = ECX_324_0487;
    goto L_bb_444;
L_bb_444:
    if (((unsigned)ECX_334_0492 == 0x15)) {
        goto L_bb_451;
    } else {
        goto L_bb_445;
    }
L_bb_445:
    *(uint32_t *)((char*)&frame0 + 36) = ECX_334_0492;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8805493 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_452;
L_bb_446:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (ESI_52_0488 + 1);
            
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
        ld8889_normal494 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8889_normal494 + 2);
        goto L_bb_447_finally_after;
L_bb_447_finally_after:
        ld8843495 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8843495 + 3);
        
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
    add8868496 = frame0.var_m8 + 5;
    add8875497 = frame0.var_mC + 1;
    frame0.var_mC += 1;
    DL_282_0_low486 = ((uint8_t)(add8875497) & 0x1);
    ECX_324_0487 = add8868496;
    ESI_52_0488 = add8868496;
    EAX_542_0489 = add8875497;
    goto L_bb_438;
L_bb_451:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8914498 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_452;
L_bb_452:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7400U);
    call8927499 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7400U));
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
            ld8962829 = frame0.var_m8;
            goto seh_cleanup993;
seh_cleanup993:
            add8963830 = ld8962829 + 2;
            frame0.var_m8 = add8963830;
            EAX_569_0502 = add8963830;
            EBP_116_0503 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8962_normal500 = frame0.var_m8;
    goto L_bb_456_normal;
L_bb_456_normal:
    add8963_normal501 = ld8962_normal500 + 2;
    frame0.var_m8 = add8963_normal501;
    EAX_569_0502 = add8963_normal501;
    EBP_116_0503 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_457;
L_bb_457:
    add8970504 = EBP_116_0503 + -116;
    if (((unsigned)EAX_569_0502 == 2)) {
        goto L_bb_459;
    } else {
        goto L_bb_458;
    }
L_bb_458:
    sub8977505 = add8970504 - 4;
    *(uint32_t *)((void*)sub8977505) = EAX_569_0502;
    *(uint32_t *)((void*)(sub8977505 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8984506 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_460;
L_bb_459:
    *(uint32_t *)((void*)(add8970504 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8997507 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_460;
L_bb_460:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7410U);
    call9010508 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7410U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_116_0503 + 0x6C)))) = 0;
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
                ld9047852 = frame0.var_m8;
                goto seh_cleanup997;
seh_cleanup997:
                frame0.var_m8 = (ld9047852 + 2);
                EBP_117_0510 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld9047_normal509 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_468_normal;
L_bb_468_normal:
        frame0.var_m8 = (ld9047_normal509 + 2);
        EBP_117_0510 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9075511 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_117_0510 + 0x6C))));
    goto L_bb_471;
L_bb_471:
    if (((unsigned)ld9075511 == 7)) {
        goto L_bb_474;
    } else {
        goto L_bb_472;
    }
L_bb_472:
    *(uint32_t *)((char*)&frame0 + 36) = ld9075511;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9090512 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_475;
L_bb_474:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9116513 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_475;
L_bb_475:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7420U);
    call9129514 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7420U));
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
        ld9184_normal515 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9184_normal515 + 2);
        goto L_bb_478_finally_after;
L_bb_478_finally_after:
        ld9162516 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9162516 + 4);
        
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
            ld9197831 = frame0.var_m8;
            goto seh_cleanup1003;
seh_cleanup1003:
            add9198832 = ld9197831 + 5;
            frame0.var_m8 = add9198832;
            EAX_592_0519 = add9198832;
            EBP_121_0520 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9197_normal517 = frame0.var_m8;
    goto L_bb_482_normal;
L_bb_482_normal:
    add9198_normal518 = ld9197_normal517 + 5;
    frame0.var_m8 = add9198_normal518;
    EAX_592_0519 = add9198_normal518;
    EBP_121_0520 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_483;
L_bb_483:
    add9205521 = EBP_121_0520 + -116;
    if (((unsigned)EAX_592_0519 == 0xB)) {
        goto L_bb_485;
    } else {
        goto L_bb_484;
    }
L_bb_484:
    sub9212522 = add9205521 - 4;
    *(uint32_t *)((void*)sub9212522) = EAX_592_0519;
    *(uint32_t *)((void*)(sub9212522 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9219523 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_486;
L_bb_485:
    *(uint32_t *)((void*)(add9205521 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9232524 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_486;
L_bb_486:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7430U);
    call9245525 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7430U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0520 + 0x6C)))) = 0;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0520 + 0x68)))) = 1;
    ld9270526 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0520 + 100))));
    if (((unsigned)ld9270526 == 0)) {
        goto L_bb_496;
    } else {
        goto L_bb_487;
    }
L_bb_487:
    if (((unsigned)ld9270526 != 1)) {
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
    ld9287527 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0520 + 0x6C))));
    EAX_603_0530 = ld9287527;
    goto L_bb_494;
L_bb_492:
    ld9293528 = frame0.var_m8;
    goto L_bb_493;
L_bb_493:
    add9294529 = ld9293528 + 0x2A;
    frame0.var_m8 = add9294529;
    EAX_603_0530 = add9294529;
    goto L_bb_494;
L_bb_487_phi_bb_494:
    EAX_603_0530 = 0;
    goto L_bb_494;
L_bb_494:
    if (((unsigned)EAX_603_0530 != 0)) {
        goto L_bb_494_phi_bb_497;
    } else {
        goto L_bb_495;
    }
L_bb_495:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9305531 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_498;
L_bb_496:
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0520 + 0x6C)))) = 100;
    EAX_605_0532 = 100;
    goto L_bb_497;
L_bb_494_phi_bb_497:
    EAX_605_0532 = EAX_603_0530;
    goto L_bb_497;
L_bb_497:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_605_0532;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9326533 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_498;
L_bb_498:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7440U);
    call9340534 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7440U));
    frame0.var_m8 = 0;
    ld9360535 = frame0.var_m10;
    if (((unsigned)ld9360535 == 0)) {
        goto L_bb_506;
    } else {
        goto L_bb_499;
    }
L_bb_499:
    if (((unsigned)ld9360535 != 1)) {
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
    ld9389536 = frame0.var_m8;
    EAX_613_0537 = ld9389536;
    goto L_bb_504;
L_bb_499_phi_bb_504:
    EAX_613_0537 = 0;
    goto L_bb_504;
L_bb_504:
    if (((unsigned)EAX_613_0537 != 2)) {
        goto L_bb_504_phi_bb_507;
    } else {
        goto L_bb_505;
    }
L_bb_505:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9408538 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_508;
L_bb_506:
    frame0.var_m8 = 100;
    EAX_616_0539 = 100;
    goto L_bb_507;
L_bb_504_phi_bb_507:
    EAX_616_0539 = EAX_613_0537;
    goto L_bb_507;
L_bb_507:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_616_0539;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9429540 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_508;
L_bb_508:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7450U);
    call9442541 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7450U));
    frame0.var_m8 = 0;
    ld9463542 = frame0.var_m10;
    if (((unsigned)ld9463542 == 0)) {
        goto L_bb_523;
    } else {
        goto L_bb_509;
    }
L_bb_509:
    if (((unsigned)ld9463542 != 1)) {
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
    ld9480543 = frame0.var_m8;
    EAX_634_0550 = ld9480543;
    goto L_bb_521;
L_bb_515:
    __try {
        ld9488544 = *((uint32_t volatile*)(&frame0.var_m8));
        add9489545 = ld9488544 + 10;
        frame0.var_m8 = add9489545;
        goto L_bb_516;
L_bb_516:
        add9496546 = add9489545 + 2;
        frame0.var_m8 = add9496546;
        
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
    ld9507547 = frame0.var_m8;
    EAX_632_0548 = (ld9507547 + 0x14);
    goto L_bb_520;
L_seh_try_end_70_3:
    __try {
        EAX_632_0548 = add9496546;
        goto L_bb_520;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_518;
    }
L_bb_520:
    add9510549 = EAX_632_0548 + 3;
    frame0.var_m8 = add9510549;
    EAX_634_0550 = add9510549;
    goto L_bb_521;
L_bb_509_phi_bb_521:
    EAX_634_0550 = 0;
    goto L_bb_521;
L_bb_521:
    if (((unsigned)EAX_634_0550 != 0)) {
        goto L_bb_521_phi_bb_524;
    } else {
        goto L_bb_522;
    }
L_bb_522:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9520551 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_525;
L_bb_523:
    frame0.var_m8 = 100;
    EAX_636_0552 = 100;
    goto L_bb_524;
L_bb_521_phi_bb_524:
    EAX_636_0552 = EAX_634_0550;
    goto L_bb_524;
L_bb_524:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_636_0552;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9541553 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_525;
L_bb_525:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7460U);
    call9555554 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7460U));
    frame0.var_m8 = 0;
    ld9575555 = frame0.var_m10;
    if (((unsigned)ld9575555 == 0)) {
        goto L_bb_535;
    } else {
        goto L_bb_526;
    }
L_bb_526:
    if (((unsigned)ld9575555 != 1)) {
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
        ld9610_local_unwind556 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9610_local_unwind556 + 2);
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
    ld9604557 = frame0.var_m8;
    EAX_644_0558 = ld9604557;
    goto L_bb_532;
L_bb_526_phi_bb_532:
    EAX_644_0558 = 0;
    goto L_bb_532;
L_bb_532:
    if (((unsigned)EAX_644_0558 != 6)) {
        goto L_bb_532_phi_bb_536;
    } else {
        goto L_bb_533;
    }
L_bb_533:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9623559 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_537;
L_bb_535:
    frame0.var_m8 = 100;
    EAX_647_0560 = 100;
    goto L_bb_536;
L_bb_532_phi_bb_536:
    EAX_647_0560 = EAX_644_0558;
    goto L_bb_536;
L_bb_536:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_647_0560;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9657561 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_537;
L_bb_537:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7470U);
    call9670562 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7470U));
    frame0.var_m8 = 0;
    ld9691563 = frame0.var_m10;
    if (((unsigned)ld9691563 == 0)) {
        goto L_bb_547;
    } else {
        goto L_bb_538;
    }
L_bb_538:
    if (((unsigned)ld9691563 != 1)) {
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
            ld9724833 = frame0.var_m8;
            goto seh_cleanup1010;
seh_cleanup1010:
            add9725834 = ld9724833 + 2;
            frame0.var_m8 = add9725834;
            EAX_660_0566 = add9725834;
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
    ld9724_normal564 = frame0.var_m8;
    goto L_bb_543_normal;
L_bb_543_normal:
    add9725_normal565 = ld9724_normal564 + 2;
    frame0.var_m8 = add9725_normal565;
    EAX_660_0566 = add9725_normal565;
    goto L_bb_544;
L_bb_544:
    EAX_661_0567 = EAX_660_0566;
    goto L_bb_545;
L_bb_538_phi_bb_545:
    EAX_661_0567 = 0;
    goto L_bb_545;
L_bb_545:
    if (((unsigned)EAX_661_0567 != 3)) {
        goto L_bb_545_phi_bb_548;
    } else {
        goto L_bb_546;
    }
L_bb_546:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9736568 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_549;
L_bb_547:
    frame0.var_m8 = 100;
    EAX_663_0569 = 100;
    goto L_bb_548;
L_bb_545_phi_bb_548:
    EAX_663_0569 = EAX_661_0567;
    goto L_bb_548;
L_bb_548:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_663_0569;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9757570 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_549;
L_bb_549:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7480U);
    call9771571 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7480U));
    frame0.var_m8 = 0;
    ld9791572 = frame0.var_m10;
    if (((unsigned)ld9791572 == 0)) {
        goto L_bb_562;
    } else {
        goto L_bb_550;
    }
L_bb_550:
    if (((unsigned)ld9791572 != 1)) {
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
                ld9824853 = frame0.var_m8;
                goto seh_cleanup1014;
seh_cleanup1014:
                frame0.var_m8 = (ld9824853 + 2);
                EBP_139_0574 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld9824_normal573 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_556_normal;
L_bb_556_normal:
        frame0.var_m8 = (ld9824_normal573 + 2);
        EBP_139_0574 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9850575 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_139_0574 + 0x6C))));
    EAX_678_0576 = ld9850575;
    goto L_bb_560;
L_bb_550_phi_bb_560:
    EAX_678_0576 = 0;
    goto L_bb_560;
L_bb_560:
    if (((unsigned)EAX_678_0576 != 8)) {
        goto L_bb_560_phi_bb_563;
    } else {
        goto L_bb_561;
    }
L_bb_561:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9869577 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_564;
L_bb_562:
    frame0.var_m8 = 100;
    EAX_680_0578 = 100;
    goto L_bb_563;
L_bb_560_phi_bb_563:
    EAX_680_0578 = EAX_678_0576;
    goto L_bb_563;
L_bb_563:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_680_0578;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9890579 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_564;
L_bb_564:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7490U);
    call9904580 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7490U));
    frame0.var_m8 = 0;
    ld9924581 = frame0.var_m10;
    if (((unsigned)ld9924581 == 0)) {
        goto L_bb_577;
    } else {
        goto L_bb_565;
    }
L_bb_565:
    if (((unsigned)ld9924581 != 1)) {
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
        ld9978_normal582 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9978_normal582 + 2);
        goto L_bb_569_finally_after;
L_bb_569_finally_after:
        ld9956583 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9956583 + 4);
        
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
            ld9991835 = frame0.var_m8;
            goto seh_cleanup1020;
seh_cleanup1020:
            add9992836 = ld9991835 + 5;
            frame0.var_m8 = add9992836;
            EAX_694_0586 = add9992836;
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
    ld9991_normal584 = frame0.var_m8;
    goto L_bb_573_normal;
L_bb_573_normal:
    add9992_normal585 = ld9991_normal584 + 5;
    frame0.var_m8 = add9992_normal585;
    EAX_694_0586 = add9992_normal585;
    goto L_bb_574;
L_bb_574:
    EAX_695_0587 = EAX_694_0586;
    goto L_bb_575;
L_bb_565_phi_bb_575:
    EAX_695_0587 = 0;
    goto L_bb_575;
L_bb_575:
    if (((unsigned)EAX_695_0587 != 0xC)) {
        goto L_bb_575_phi_bb_578;
    } else {
        goto L_bb_576;
    }
L_bb_576:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10003588 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_579;
L_bb_577:
    frame0.var_m8 = 100;
    EAX_697_0589 = 100;
    goto L_bb_578;
L_bb_575_phi_bb_578:
    EAX_697_0589 = EAX_695_0587;
    goto L_bb_578;
L_bb_578:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_697_0589;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10024590 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_579;
L_bb_579:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A0U);
    call10038591 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A0U));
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
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        call1005913890592 = sub_401000(0);
        goto L_bb_580_seh_cont;
L_bb_580_seh_cont:
        frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1005913890592 != 0)) & 0x1))))) & 0x61) + 3);
        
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
seh_cleanup1022:
            goto seh_cleanup1023;
seh_cleanup1023:
            ld10124837 = frame0.var_m8;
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
            frame0.var_m8 = (ld10124837 + 5);
            goto seh_cleanup1025;
seh_cleanup_done1027:;
        }
    }
L_bb_584_normal:
    ld10124_normal593 = frame0.var_m8;
    if (((unsigned)frame0.var_m30 != 0)) {
        goto L_bb_581_finally_after;
    } else {
        goto L_bb_585_normal;
    }
L_bb_585_normal:
    frame0.var_m8 = (ld10124_normal593 + 5);
    goto L_bb_581_finally_after;
L_bb_581_finally_after:
    ld10096594 = frame0.var_m8;
    goto L_bb_582;
L_bb_582:
    if (((unsigned)ld10096594 == 8)) {
        goto L_bb_587;
    } else {
        goto L_bb_583;
    }
L_bb_583:
    *(uint32_t *)((char*)&frame0 + 36) = ld10096594;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10109595 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_588;
L_bb_587:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10143596 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_588;
L_bb_588:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B0U);
    call10156597 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B0U));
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
        ECX_450_0598 = 0;
        EDI_15_0599 = 0;
        ESI_59_0600 = 0;
        EBX_39_0601 = 0;
        EAX_713_0602 = 0;
        neverd_seh_normal = 1;
        goto L_bb_590;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1029:
            goto seh_cleanup1030;
seh_cleanup1030:
            ld10284838 = frame0.var_m8;
            if (((unsigned)frame0.var_m34 != 0)) {
                goto seh_cleanup1031;
            } else {
                goto seh_cleanup1033;
            }
seh_cleanup1031:
            goto seh_cleanup1032;
seh_cleanup1032:
            goto seh_cleanup_done1034;
seh_cleanup1033:
            frame0.var_m8 = (ld10284838 + 5);
            goto seh_cleanup1032;
seh_cleanup_done1034:;
        }
    }
L_bb_590:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m20 = EAX_713_0602;
        if ((10 <= (unsigned)EAX_713_0602)) {
            goto L_bb_593;
        } else {
            goto L_bb_591;
        }
L_bb_591:
        *(uint32_t*)((char*)&frame0 + 36) = ECX_450_0598;
        call1019513891603 = sub_401000(ECX_450_0598);
        goto L_bb_591_seh_cont;
L_bb_591_seh_cont:
        if (((unsigned)call1019513891603 != (unsigned)EBX_39_0601)) {
            neverd_seh_normal = 1;
            goto L_bb_597;
        } else {
            goto L_bb_592;
        }
L_bb_592:
        frame0.var_m8 = (ESI_59_0600 + 3);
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
seh_cleanup1036:
            goto seh_cleanup1037;
seh_cleanup1037:
            ld10284838 = frame0.var_m8;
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
            frame0.var_m8 = (ld10284838 + 5);
            goto seh_cleanup1039;
seh_cleanup_done1041:;
        }
    }
L_bb_598_normal:
    ld10284_normal604 = frame0.var_m8;
    if (((unsigned)frame0.var_m34 != 0)) {
        goto L_bb_594_finally_after;
    } else {
        goto L_bb_599_normal;
    }
L_bb_599_normal:
    frame0.var_m8 = (ld10284_normal604 + 5);
    goto L_bb_594_finally_after;
L_bb_594_finally_after:
    ld10233605 = frame0.var_m8;
    goto L_bb_595;
L_bb_595:
    if (((unsigned)ld10233605 == 8)) {
        goto L_bb_601;
    } else {
        goto L_bb_596;
    }
L_bb_596:
    *(uint32_t *)((char*)&frame0 + 36) = ld10233605;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10246606 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_602;
L_bb_597:
    neverd_seh_normal = 0;
    __try {
        add10256607 = EDI_15_0599 + 100;
        frame0.var_m8 = add10256607;
        ld10269608 = *((uint32_t volatile*)(&frame0.var_m20));
        add10270609 = ld10269608 + 1;
        frame0.var_mC = add10270609;
        ECX_450_0598 = add10270609;
        EDI_15_0599 = add10256607;
        ESI_59_0600 = add10256607;
        EBX_39_0601 = add10270609;
        EAX_713_0602 = add10270609;
        neverd_seh_normal = 1;
        goto L_bb_590;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1042:
            goto seh_cleanup1043;
seh_cleanup1043:
            ld10284838 = frame0.var_m8;
            if (((unsigned)frame0.var_m34 != 0)) {
                goto seh_cleanup1044;
            } else {
                goto seh_cleanup1046;
            }
seh_cleanup1044:
            goto seh_cleanup1045;
seh_cleanup1045:
            goto seh_cleanup_done1047;
seh_cleanup1046:
            frame0.var_m8 = (ld10284838 + 5);
            goto seh_cleanup1045;
seh_cleanup_done1047:;
        }
    }
L_bb_601:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10303610 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_602;
L_bb_602:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C0U);
    call10316611 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C0U));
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
        ld10341612 = *((uint32_t volatile*)(&frame0.var_m10));
        frame0.var_m8 = 100;
        if (((unsigned)ld10341612 != 1)) {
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
seh_cleanup1048:
            goto seh_cleanup1049;
seh_cleanup1049:
            ld10400839 = frame0.var_m8;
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
            frame0.var_m8 = (ld10400839 + 5);
            goto seh_cleanup1051;
seh_cleanup_done1053:;
        }
    }
L_bb_609_normal:
    ld10400_normal613 = frame0.var_m8;
    if (((unsigned)frame0.var_m38 != 0)) {
        goto L_bb_606_finally_after;
    } else {
        goto L_bb_610_normal;
    }
L_bb_610_normal:
    frame0.var_m8 = (ld10400_normal613 + 5);
    goto L_bb_606_finally_after;
L_bb_606_finally_after:
    ld10372614 = frame0.var_m8;
    goto L_bb_607;
L_bb_607:
    if (((unsigned)ld10372614 == 8)) {
        goto L_bb_612;
    } else {
        goto L_bb_608;
    }
L_bb_608:
    *(uint32_t *)((char*)&frame0 + 36) = ld10372614;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10385615 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_613;
L_bb_612:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10419616 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_613;
L_bb_613:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D0U);
    call10432617 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D0U));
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
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            call1045813892618 = sub_401000(0);
            goto L_bb_615_seh_cont;
L_bb_615_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1045813892618 != 0)) & 0x1))))) & 0x61) + 3);
            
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
seh_cleanup1055:
                goto seh_cleanup1056;
seh_cleanup1056:
                ld10521854 = frame0.var_m8;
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
                frame0.var_m8 = (ld10521854 + 5);
                goto seh_cleanup1058;
seh_cleanup_done1060:;
            }
        }
L_bb_619_normal:
        neverd_seh_normal = 0;
        ld10521_normal619 = *((uint32_t volatile*)(&frame0.var_m8));
        ld10527_normal620 = *((uint32_t volatile*)(&frame0.var_m3C));
        if (((unsigned)ld10527_normal620 != 0)) {
            goto L_bb_616_finally_after;
        } else {
            goto L_bb_620_normal;
        }
L_bb_620_normal:
        frame0.var_m8 = (ld10521_normal619 + 5);
        goto L_bb_616_finally_after;
L_bb_616_finally_after:
        ld10495621 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_617;
L_bb_617:
        *(uint32_t*)((char*)&frame0 + 36) = ld10495621;
        call1050213893622 = sub_401000(ld10495621);
        goto L_bb_617_seh_cont;
L_bb_617_seh_cont:
        if (((unsigned)call1050213893622 != (unsigned)ld10495621)) {
            goto L_bb_622;
        } else {
            goto L_bb_618;
        }
L_bb_618:
        ESI_64_0623 = (ld10495621 + 3);
        goto L_bb_623;
L_bb_622:
        ESI_64_0623 = (ld10495621 + 100);
        goto L_bb_623;
L_bb_623:
        frame0.var_m8 = ESI_64_0623;
        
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
seh_cleanup1062:
            goto seh_cleanup1063;
seh_cleanup1063:
            ld10590840 = frame0.var_m8;
            if (((unsigned)frame0.var_m40 != 0)) {
                goto seh_cleanup1064;
            } else {
                goto seh_cleanup1066;
            }
seh_cleanup1064:
            goto seh_cleanup1065;
seh_cleanup1065:
            goto seh_cleanup_done1067;
seh_cleanup1066:
            frame0.var_m8 = (ld10590840 + 5);
            goto seh_cleanup1065;
seh_cleanup_done1067:;
        }
    }
L_bb_627_normal:
    ld10590_normal624 = frame0.var_m8;
    if (((unsigned)frame0.var_m40 != 0)) {
        goto L_bb_624_finally_after;
    } else {
        goto L_bb_628_normal;
    }
L_bb_628_normal:
    frame0.var_m8 = (ld10590_normal624 + 5);
    goto L_bb_624_finally_after;
L_bb_624_finally_after:
    ld10562625 = frame0.var_m8;
    goto L_bb_625;
L_bb_625:
    if (((unsigned)ld10562625 == 0x10)) {
        goto L_bb_630;
    } else {
        goto L_bb_626;
    }
L_bb_626:
    *(uint32_t *)((char*)&frame0 + 36) = ld10562625;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10575626 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_631;
L_bb_630:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10609627 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_631;
L_bb_631:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E0U);
    call10622628 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E0U));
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
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            call1064813894629 = sub_401000(0);
            goto L_bb_633_seh_cont;
L_bb_633_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1064813894629 != 0)) & 0x1))))) & 0x61) + 3);
            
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
seh_cleanup1069:
                goto seh_cleanup1070;
seh_cleanup1070:
                if (((unsigned)frame0.var_m44 != 0)) {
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
        ld10745_normal630 = *((uint32_t volatile*)(&frame0.var_m44));
        if (((unsigned)ld10745_normal630 != 0)) {
            goto L_bb_635;
        } else {
            goto L_bb_641_normal;
        }
L_bb_641_normal:
        ld10753_normal631 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10753_normal631 + 5);
        neverd_seh_normal = 1;
        goto L_bb_642;
L_bb_635:
        ld10686632 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10686632 + 100);
        neverd_seh_normal = 1;
        goto L_bb_636;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1076:
            goto seh_cleanup1077;
seh_cleanup1077:
            ld10767841 = frame0.var_m8;
            if (((unsigned)frame0.var_m48 != 0)) {
                goto seh_cleanup1078;
            } else {
                goto seh_cleanup1080;
            }
seh_cleanup1078:
            goto seh_cleanup1079;
seh_cleanup1079:
            goto seh_cleanup_done1081;
seh_cleanup1080:
            frame0.var_m8 = (ld10767841 + 5);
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
        frame0.var_m48 = 0;
        neverd_seh_normal = 1;
        goto L_bb_644_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1083:
            goto seh_cleanup1084;
seh_cleanup1084:
            ld10767841 = frame0.var_m8;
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
            frame0.var_m8 = (ld10767841 + 5);
            goto seh_cleanup1086;
seh_cleanup_done1088:;
        }
    }
L_bb_644_normal:
    ld10767_normal633 = frame0.var_m8;
    if (((unsigned)frame0.var_m48 != 0)) {
        goto L_bb_637_finally_after;
    } else {
        goto L_bb_645_normal;
    }
L_bb_645_normal:
    frame0.var_m8 = (ld10767_normal633 + 5);
    goto L_bb_637_finally_after;
L_bb_637_finally_after:
    ld10716634 = frame0.var_m8;
    goto L_bb_638;
L_bb_638:
    if (((unsigned)ld10716634 == 0xD)) {
        goto L_bb_647;
    } else {
        goto L_bb_639;
    }
L_bb_639:
    *(uint32_t *)((char*)&frame0 + 36) = ld10716634;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10729635 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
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
            ld10767841 = frame0.var_m8;
            if (((unsigned)frame0.var_m48 != 0)) {
                goto seh_cleanup1091;
            } else {
                goto seh_cleanup1093;
            }
seh_cleanup1091:
            goto seh_cleanup1092;
seh_cleanup1092:
            goto seh_cleanup_done1094;
seh_cleanup1093:
            frame0.var_m8 = (ld10767841 + 5);
            goto seh_cleanup1092;
seh_cleanup_done1094:;
        }
    }
L_bb_647:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10786636 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_648;
L_bb_648:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F0U);
    call10799637 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F0U));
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
        ld10834638 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld10839639 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld10844640 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld10834638, ld10839639, (const uintptr_t *)(uintptr_t)(ld10844640));
        goto L_bb_649_seh_cont;
L_bb_649_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_650;
    } __except ((int32_t)sub_4014C0_seh_filter_4207630((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_652;
    }
L_bb_650:
    ld10869642 = frame0.var_m8;
    EAX_781_0646 = ld10869642;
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
        ld10888643 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10888643 + 3);
        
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
seh_cleanup1095:
            goto seh_cleanup1096;
seh_cleanup1096:
            ld10943842 = frame0.var_m8;
            if (((unsigned)frame0.var_m4C != 0)) {
                goto seh_cleanup1097;
            } else {
                goto seh_cleanup1099;
            }
seh_cleanup1097:
            goto seh_cleanup1098;
seh_cleanup1098:
            goto seh_cleanup_done1100;
seh_cleanup1099:
            frame0.var_m8 = (ld10943842 + 5);
            goto seh_cleanup1098;
seh_cleanup_done1100:;
        }
    }
L_bb_658_normal:
    ld10943_normal644 = frame0.var_m8;
    if (((unsigned)frame0.var_m4C != 0)) {
        goto L_bb_654_finally_after;
    } else {
        goto L_bb_659_normal;
    }
L_bb_659_normal:
    frame0.var_m8 = (ld10943_normal644 + 5);
    goto L_bb_654_finally_after;
L_bb_654_finally_after:
    ld10913645 = frame0.var_m8;
    goto L_bb_655;
L_bb_655:
    EAX_781_0646 = ld10913645;
    goto L_bb_656;
L_bb_656:
    if (((unsigned)EAX_781_0646 == 9)) {
        goto L_bb_661;
    } else {
        goto L_bb_657;
    }
L_bb_657:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_781_0646;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10928647 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_662;
L_bb_661:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10962648 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_662;
L_bb_662:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7500U);
    call10975649 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7500U));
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
seh_cleanup1102:
            goto seh_cleanup1103;
seh_cleanup1103:
            if (((unsigned)frame0.var_m50 != 0)) {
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
            seh_inner_normal880 = 0;
            __try {
                frame0.var_m54 = 1;
                ld11057844 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld11057844 + 3);
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal880 = 1;
            } __finally {
                if (!seh_inner_normal880) {
seh_cleanup1115:
                    goto seh_cleanup1116;
seh_cleanup1116:
                    ld11088_nested843 = frame0.var_m8;
                    if (((unsigned)frame0.var_m54 != 0)) {
                        goto seh_cleanup1117;
                    } else {
                        goto seh_cleanup1119;
                    }
seh_cleanup1117:
                    goto seh_cleanup1118;
seh_cleanup1118:
                    goto seh_cleanup_done1120;
seh_cleanup1119:
                    frame0.var_m8 = (ld11088_nested843 + 5);
                    goto seh_cleanup1118;
seh_cleanup_done1120:;
                }
            }
            goto seh_cleanup1107;
seh_cleanup1107:
            frame0.var_m54 = 0;
            goto seh_cleanup1108;
seh_cleanup1108:
            ld11088_normal845 = frame0.var_m8;
            if (((unsigned)frame0.var_m54 != 0)) {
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
            frame0.var_m8 = (ld11088_normal845 + 5);
            goto seh_cleanup1110;
seh_cleanup_done1113:;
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
        ld11057_normal650 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11057_normal650 + 3);
        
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
            ld11088846 = frame0.var_m8;
            if (((unsigned)frame0.var_m54 != 0)) {
                goto seh_cleanup1125;
            } else {
                goto seh_cleanup1127;
            }
seh_cleanup1125:
            goto seh_cleanup1126;
seh_cleanup1126:
            goto seh_cleanup_done1128;
seh_cleanup1127:
            frame0.var_m8 = (ld11088846 + 5);
            goto seh_cleanup1126;
seh_cleanup_done1128:;
        }
    }
L_bb_670_normal:
    frame0.var_m54 = 0;
    goto L_bb_671_normal_normal;
L_bb_671_normal_normal:
    ld11088_normal_normal651 = frame0.var_m8;
    if (((unsigned)frame0.var_m54 != 0)) {
        goto L_bb_664_finally_after;
    } else {
        goto L_bb_672_normal_normal;
    }
L_bb_672_normal_normal:
    frame0.var_m8 = (ld11088_normal_normal651 + 5);
    goto L_bb_664_finally_after;
L_bb_664_finally_after:
    ld11016652 = frame0.var_m8;
    goto L_bb_665;
L_bb_665:
    if (((unsigned)ld11016652 == 9)) {
        goto L_bb_676;
    } else {
        goto L_bb_666;
    }
L_bb_666:
    *(uint32_t *)((char*)&frame0 + 36) = ld11016652;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11029653 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_677;
L_bb_676:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11113654 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_677;
L_bb_677:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7510U);
    call11126655 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7510U));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call11139656 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7520U);
    call11152657 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7520U));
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
        ld11187658 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11192659 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11197660 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11187658, ld11192659, (const uintptr_t *)(uintptr_t)(ld11197660));
        goto L_bb_678_seh_cont;
L_bb_678_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_679;
    } __except ((int32_t)sub_4014C0_seh_filter_4207981((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_681;
    }
L_bb_679:
    ld11222662 = frame0.var_m8;
    EAX_814_0671 = ld11222662;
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
        ld11237663 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11237663 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11260664 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11265665 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11270666 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11260664, ld11265665, (const uintptr_t *)(uintptr_t)(ld11270666));
        goto L_bb_682_seh_cont;
L_bb_682_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_683;
    } __except ((int32_t)sub_4014C0_seh_filter_4208030((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_685;
    }
L_bb_683:
    ld11295668 = frame0.var_m8;
    EAX_813_0670 = ld11295668;
    goto L_bb_686;
L_bb_685:
    add11309669 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    EAX_813_0670 = add11309669;
    goto L_bb_686;
L_bb_686:
    EAX_814_0671 = EAX_813_0670;
    goto L_bb_687;
L_bb_687:
    if (((unsigned)EAX_814_0671 == 9)) {
        goto L_bb_689;
    } else {
        goto L_bb_688;
    }
L_bb_688:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_814_0671;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11329672 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_690;
L_bb_689:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11342673 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_690;
L_bb_690:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7530U);
    call11355674 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7530U));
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
        ld11375675 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11375675 + 1);
        goto L_bb_696;
L_bb_696:
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11399676 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11404677 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11409678 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11399676, ld11404677, (const uintptr_t *)(uintptr_t)(ld11409678));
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
    ld11433680 = frame0.var_m8;
    EAX_826_0682 = ld11433680;
    goto L_bb_700;
L_bb_699:
    add11440681 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_826_0682 = add11440681;
    goto L_bb_700;
L_bb_700:
    if (((unsigned)EAX_826_0682 == 3)) {
        goto L_bb_702;
    } else {
        goto L_bb_701;
    }
L_bb_701:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_826_0682;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11460683 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_703;
L_bb_702:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11473684 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_703;
L_bb_703:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7540U);
    call11486685 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7540U));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call11499686 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7550U);
    call11512687 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7550U));
    frame0.var_mF8 = 0;
    frame0.var_mFC = 0;
    frame0.var_m100 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    ld11534688 = 0;
    for (unsigned image_byte917 = 0; image_byte917 < 4; ++image_byte917)
        ((uint8_t*)&ld11534688)[image_byte917] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte917];
    call11539689 = _controlfp_s(((char*)&frame0 + 244), 0, 0);
    frame0.var_m104 = 0x8001F;
    and11558690 = (*(uint32_t *)((char*)&frame0 + 244)) & -5;
    frame0.var_m108 = and11558690;
    frame0.var_m10C = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11577691 = _controlfp_s(((char*)&frame0 + 244), and11558690, 0x8001F);
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_704;
L_bb_704:
    __try {
        memptr11596692 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 32))));
        *(uint64_t*)memptr11596692 = 0x7E444ECD0D33972B;
        call1160613899693 = sub_401010(0xD33972B, 0x7E444ECD);
        goto L_bb_704_seh_cont;
L_bb_704_seh_cont:
        x87_narrow694 = neverd_x87_narrow64((long double)call1160613899693);
        v695 = 0;
        { double bitcast_source918 = x87_narrow694;
            __builtin_memcpy(&v695, &bitcast_source918, 8);
        }
        *(uint64_t*)((char*)&frame0 + 116) = v695;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_705;
L_bb_705:
        __try {
            memptr11628696 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 32))));
            *(uint64_t*)memptr11628696 = 0x3FF0000000000000;
            call1163813900697 = sub_401010(0, 0x3FF00000);
            goto L_bb_705_seh_cont;
L_bb_705_seh_cont:
            x87_narrow11651698 = neverd_x87_narrow64((long double)call1163813900697);
            v699 = 0;
            { double bitcast_source919 = x87_narrow11651698;
                __builtin_memcpy(&v699, &bitcast_source919, 8);
            }
            *(uint64_t*)((char*)&frame0 + 116) = v699;
            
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
        ld11662700 = *((uint32_t volatile*)(&frame0.var_m8));
        add11664701 = ld11662700 + 3;
        frame0.var_m8 = add11664701;
        goto L_bb_708;
L_bb_708:
        ld11670702 = 0;
        for (unsigned image_byte920 = 0; image_byte920 < 4; ++image_byte920)
            ((uint8_t*)&ld11670702)[image_byte920] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte920];
        EDI_24_0703 = ld11670702;
        ESI_76_0704 = add11664701;
        goto L_bb_709;
L_seh_try_end_95_1:
        __try {
            EDI_24_0703 = ld11534688;
            ESI_76_0704 = 0;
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
    add11679705 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    goto L_bb_712;
L_bb_712:
    ld11685706 = 0;
    for (unsigned image_byte921 = 0; image_byte921 < 4; ++image_byte921)
        ((uint8_t*)&ld11685706)[image_byte921] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte921];
    EDI_26_0707 = ld11685706;
    ESI_79_0708 = add11679705;
    goto L_bb_713;
L_seh_try_end_94_2:
    __try {
        EDI_26_0707 = EDI_24_0703;
        ESI_79_0708 = ESI_76_0704;
        goto L_bb_713;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_711;
    }
L_bb_713:
    if (((unsigned)ESI_79_0708 == 1)) {
        goto L_bb_715;
    } else {
        goto L_bb_714;
    }
L_bb_714:
    *(uint32_t *)((char*)&frame0 + 36) = ESI_79_0708;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11700709 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_716;
L_bb_715:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11713710 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_716;
L_bb_716:
    *(uint32_t *)((char*)&frame0 + 36) = 0x8001F;
    ld11730711 = *(uint32_t *)((char*)&frame0 + 244);
    *(uint32_t *)((char*)&frame0 + 32) = ld11730711;
    frame0.var_mF4 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11748712 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t))(EDI_26_0707))((uint32_t)(uintptr_t)(((char*)&frame0 + 244)), ld11730711, 0x8001F);
    frame0.var_mF8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7560U);
    call11761713 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7560U));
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
                ld11830855 = *(uint32_t *)((char*)&frame0 + 32);
                ld11835856 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld11830855, (const uintptr_t *)(uintptr_t)(ld11835856));
            }
        }
L_bb_721_normal:
        ld11803_normal714 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11803_normal714 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11825_normal715 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11830_normal716 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11835_normal717 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11825_normal715, ld11830_normal716, (const uintptr_t *)(uintptr_t)(ld11835_normal717));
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
    ld11796719 = frame0.var_m8;
    ESI_81_080 = ESI_79_0708;
    ESI_81_080_known81 = 1;
    EAX_860_0722 = ld11796719;
    goto L_bb_724;
L_bb_723:
    add11862721 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    ESI_81_080 = 0;
    ESI_81_080_known81 = 0;
    EAX_860_0722 = add11862721;
    goto L_bb_724;
L_bb_724:
    if (((unsigned)EAX_860_0722 == 10)) {
        goto L_bb_726;
    } else {
        goto L_bb_725;
    }
L_bb_725:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_860_0722;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11882723 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_727;
L_bb_726:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11895724 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_727;
L_bb_727:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7570U);
    call11908725 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7570U));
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
            ld11942726 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld11947727 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld11952728 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld11942726, ld11947727, (const uintptr_t *)(uintptr_t)(ld11952728));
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
                ld12021858 = *(uint32_t *)((char*)&frame0 + 32);
                ld12026859 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld12021858, (const uintptr_t *)(uintptr_t)(ld12026859));
            }
        }
L_bb_733_normal:
        ld11994_normal730 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11994_normal730 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld12016_normal731 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld12021_normal732 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld12026_normal733 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld12016_normal731, ld12021_normal732, (const uintptr_t *)(uintptr_t)(ld12026_normal733));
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
    ld11987735 = frame0.var_m8;
    ESI_83_082 = ESI_81_080_known81 ? (ESI_81_080) : 0;
    ESI_83_082_known83 = ESI_81_080_known81;
    EAX_872_0738 = ld11987735;
    goto L_bb_736;
L_bb_735:
    add12053737 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    ESI_83_082 = 0;
    ESI_83_082_known83 = 0;
    EAX_872_0738 = add12053737;
    goto L_bb_736;
L_bb_736:
    if (((unsigned)EAX_872_0738 == 10)) {
        goto L_bb_738;
    } else {
        goto L_bb_737;
    }
L_bb_737:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_872_0738;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12073739 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_739;
L_bb_738:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12086740 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_739;
L_bb_739:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7580U);
    call12099741 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7580U));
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
                ld12154861 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12165862 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18))) = (ld12165862 + ld12154861);
                frame0.var_m8 += 13;
            }
        }
L_bb_743_normal:
        ld12138_normal742 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12138_normal742 + 3);
        ld12150_normal743 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12154_normal744 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12150_normal743))));
        ld12160_normal745 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12165_normal746 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12160_normal745))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld12160_normal745)) = (ld12165_normal746 + ld12154_normal744);
        ld12176_normal747 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12176_normal747 + 0xD);
        goto L_bb_742_finally_after;
L_bb_742_finally_after:
        ld12132748 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12190749 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_746;
L_bb_746:
    ld12201750 = frame0.var_m18;
    ESI_86_084 = ld12201750;
    ESI_86_084_known85 = 1;
    EAX_889_0751 = add12190749;
    goto L_bb_747;
L_seh_try_end_100_3:
    __try {
        ESI_86_084 = ESI_83_082_known83 ? (ESI_83_082) : 0;
        ESI_86_084_known85 = ESI_83_082_known83;
        EAX_889_0751 = ld12132748;
        goto L_bb_747;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_745;
    }
L_bb_747:
    if (((unsigned)EAX_889_0751 == 10)) {
        goto L_bb_749;
    } else {
        goto L_bb_748;
    }
L_bb_748:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_889_0751;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12216752 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_750;
L_bb_749:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12229753 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_750;
L_bb_750:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7590U);
    call12242754 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7590U));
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
            ld12266755 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12270756 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12266755))));
            zext1227186 = ESI_86_084_known85 ? ((uint64_t)((uint32_t)(ESI_86_084))) : 0;
            zext1227186_known87 = ESI_86_084_known85;
            ld12274757 = *((uint32_t volatile*)((void*)zext1227186));
            zext1227788 = ESI_86_084_known85 ? ((uint64_t)((uint32_t)(ESI_86_084))) : 0;
            zext1227788_known89 = ESI_86_084_known85;
            *(uint32_t*)(void*)zext1227788 = (ld12274757 + ld12270756);
            ld12285758 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld12285758 + 0xD);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_754_normal;
        } __finally {
            if (!neverd_seh_normal) {
                ld12312863 = frame0.var_m18;
                frame0.var_m8 += 3;
                ld12334864 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12339865 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12312863)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12312863))) = (ld12339865 + ld12334864);
                frame0.var_m8 += 13;
            }
        }
L_bb_754_normal:
        ld12318_normal759 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12318_normal759 + 3);
        ld12330_normal760 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12334_normal761 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12330_normal760))));
        zext12336_normal90 = ESI_86_084_known85 ? ((uint64_t)((uint32_t)(ESI_86_084))) : 0;
        zext12336_normal90_known91 = ESI_86_084_known85;
        ld12339_normal762 = *((uint32_t volatile*)((void*)zext12336_normal90));
        zext12342_normal92 = ESI_86_084_known85 ? ((uint64_t)((uint32_t)(ESI_86_084))) : 0;
        zext12342_normal92_known93 = ESI_86_084_known85;
        *(uint32_t*)(void*)zext12342_normal92 = (ld12339_normal762 + ld12334_normal761);
        ld12350_normal763 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12350_normal763 + 0xD);
        goto L_bb_753_finally_after;
L_bb_753_finally_after:
        ld12306764 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12364765 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_757;
L_bb_757:
    ld12375766 = frame0.var_m18;
    ESI_89_094 = ld12375766;
    ESI_89_094_known95 = 1;
    EAX_909_0767 = add12364765;
    goto L_bb_758;
L_seh_try_end_102_3:
    __try {
        ESI_89_094 = ESI_86_084_known85 ? (ESI_86_084) : 0;
        ESI_89_094_known95 = ESI_86_084_known85;
        EAX_909_0767 = ld12306764;
        goto L_bb_758;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_756;
    }
L_bb_758:
    if (((unsigned)EAX_909_0767 == 10)) {
        goto L_bb_760;
    } else {
        goto L_bb_759;
    }
L_bb_759:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_909_0767;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12390768 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_761;
L_bb_760:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12403769 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_761;
L_bb_761:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A0U);
    call12416770 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A0U));
    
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
            ld12432771 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12436772 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12432771))));
            zext1243796 = ESI_89_094_known95 ? ((uint64_t)((uint32_t)(ESI_89_094))) : 0;
            zext1243796_known97 = ESI_89_094_known95;
            ld12440773 = *((uint32_t volatile*)((void*)zext1243796));
            zext1244498 = ESI_89_094_known95 ? ((uint64_t)((uint32_t)(ESI_89_094))) : 0;
            zext1244498_known99 = ESI_89_094_known95;
            *(uint32_t*)(void*)zext1244498 = (ld12440773 + ld12436772);
            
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
                ld12469867 = frame0.var_m18;
                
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
seh_cleanup1150:
                        goto seh_cleanup1151;
seh_cleanup1151:
                        ld12528_nested866 = frame0.var_m8;
                        if (((unsigned)ld12528_nested866 == 0)) {
                            goto seh_cleanup1152;
                        } else {
                            goto seh_cleanup1154;
                        }
seh_cleanup1152:
                        goto seh_cleanup1153;
seh_cleanup1153:
                        goto seh_cleanup_done1155;
seh_cleanup1154:
                        frame0.var_m8 = (ld12528_nested866 + 1);
                        goto seh_cleanup1153;
seh_cleanup_done1155:;
                    }
                }
                goto seh_cleanup1143;
seh_cleanup1143:
                goto seh_cleanup1144;
seh_cleanup1144:
                ld12528_normal870 = frame0.var_m8;
                if (((unsigned)ld12528_normal870 == 0)) {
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
                ld12504868 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12509869 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12469867)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12469867))) = (ld12509869 + ld12504868);
                goto seh_cleanup_done1149;
seh_cleanup1148:
                frame0.var_m8 = (ld12528_normal870 + 1);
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
                ld12528871 = frame0.var_m8;
                if (((unsigned)ld12528871 == 0)) {
                    goto seh_cleanup1160;
                } else {
                    goto seh_cleanup1162;
                }
seh_cleanup1160:
                goto seh_cleanup1161;
seh_cleanup1161:
                goto seh_cleanup_done1163;
seh_cleanup1162:
                frame0.var_m8 = (ld12528871 + 1);
                goto seh_cleanup1161;
seh_cleanup_done1163:;
            }
        }
L_bb_768_finally_after_normal:
        ld12488_normal774 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12488_normal774 + 1);
        ld12500_normal775 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12504_normal776 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12500_normal775))));
        zext12506_normal100 = ESI_89_094_known95 ? ((uint64_t)((uint32_t)(ESI_89_094))) : 0;
        zext12506_normal100_known101 = ESI_89_094_known95;
        ld12509_normal777 = *((uint32_t volatile*)((void*)zext12506_normal100));
        zext12513_normal102 = ESI_89_094_known95 ? ((uint64_t)((uint32_t)(ESI_89_094))) : 0;
        zext12513_normal102_known103 = ESI_89_094_known95;
        *(uint32_t*)(void*)zext12513_normal102 = (ld12509_normal777 + ld12504_normal776);
        goto L_bb_764_finally_after;
L_bb_769_normal_normal:
        ld12522_normal_normal778 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12528_normal_normal779 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12528_normal_normal779 == 0)) {
            goto L_bb_768_finally_after_normal;
        } else {
            goto L_bb_770_normal_normal;
        }
L_bb_770_normal_normal:
        frame0.var_m8 = (ld12528_normal_normal779 + 1);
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
    ld12462780 = frame0.var_m8;
    EAX_930_0782 = ld12462780;
    goto L_bb_774;
L_bb_773:
    add12549781 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_930_0782 = add12549781;
    goto L_bb_774;
L_bb_774:
    if (((unsigned)EAX_930_0782 == 2)) {
        goto L_bb_776;
    } else {
        goto L_bb_775;
    }
L_bb_775:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_930_0782;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12569783 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_777;
L_bb_776:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12582784 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_777;
L_bb_777:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B0U);
    call12595785 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B0U));
    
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
            ld12622786 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld12627787 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld12632788 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld12622786, ld12627787, (const uintptr_t *)(uintptr_t)(ld12632788));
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
                seh_inner_normal882 = 0;
                __try {
                    frame0.var_m8 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal882 = 1;
                } __finally {
                    if (!seh_inner_normal882) {
seh_cleanup1174:
                        goto seh_cleanup1175;
seh_cleanup1175:
                        ld12743_nested872 = frame0.var_m8;
                        if (((unsigned)ld12743_nested872 == 0)) {
                            goto seh_cleanup1176;
                        } else {
                            goto seh_cleanup1178;
                        }
seh_cleanup1176:
                        goto seh_cleanup1177;
seh_cleanup1177:
                        goto seh_cleanup_done1179;
seh_cleanup1178:
                        frame0.var_m8 = (ld12743_nested872 + 1);
                        goto seh_cleanup1177;
seh_cleanup_done1179:;
                    }
                }
                goto seh_cleanup1166;
seh_cleanup1166:
                goto seh_cleanup1167;
seh_cleanup1167:
                ld12743_normal876 = frame0.var_m8;
                if (((unsigned)ld12743_normal876 == 0)) {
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
                ld12713873 = *(uint32_t *)((char*)&frame0 + 32);
                ld12718874 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld12713873, (const uintptr_t *)(uintptr_t)(ld12718874));
                goto seh_cleanup1171;
seh_cleanup1171:
                goto seh_cleanup_done1173;
seh_cleanup1172:
                frame0.var_m8 = (ld12743_normal876 + 1);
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
                ld12743877 = frame0.var_m8;
                if (((unsigned)ld12743877 == 0)) {
                    goto seh_cleanup1184;
                } else {
                    goto seh_cleanup1186;
                }
seh_cleanup1184:
                goto seh_cleanup1185;
seh_cleanup1185:
                goto seh_cleanup_done1187;
seh_cleanup1186:
                frame0.var_m8 = (ld12743877 + 1);
                goto seh_cleanup1185;
seh_cleanup_done1187:;
            }
        }
L_bb_785_finally_after_normal:
        ld12686_normal790 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12686_normal790 + 1);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld12708_normal791 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld12713_normal792 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld12718_normal793 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld12708_normal791, ld12713_normal792, (const uintptr_t *)(uintptr_t)(ld12718_normal793));
        goto L_bb_781;
L_bb_786_normal_normal:
        ld12743_normal_normal795 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12743_normal_normal795 == 0)) {
            goto L_bb_785_finally_after_normal;
        } else {
            goto L_bb_787_normal_normal;
        }
L_bb_787_normal_normal:
        frame0.var_m8 = (ld12743_normal_normal795 + 1);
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
    ld12666796 = frame0.var_m8;
    EAX_949_0798 = ld12666796;
    goto L_bb_791;
L_bb_790:
    add12764797 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_949_0798 = add12764797;
    goto L_bb_791;
L_bb_791:
    if (((unsigned)EAX_949_0798 == 2)) {
        goto L_bb_793;
    } else {
        goto L_bb_792;
    }
L_bb_792:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_949_0798;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12784799 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_794;
L_bb_793:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12797800 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_794;
L_bb_794:
    call12808801 = sub_4046B0();
    call12818802 = sub_404B40();
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75C0U);
    call12830803 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75C0U));
    goto L_bb_795;
L_bb_795:
    return 0;
L_bb_796:
    ld12870804 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C)))) = (ld12870804 + 1);
    *(uint32_t *)((char*)&frame0 + 36) = 1;
    add12881805 = EBP_57_0245 + -104;
    *(uint32_t *)((char*)&frame0 + 32) = add12881805;
    _longjmpex((int32_t *)(uintptr_t)(add12881805), 1);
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
        ld12896806 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C))) = (ld12896806 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_800_normal;
    } __finally {
        if (!neverd_seh_normal) {
            ld12919824 = frame0.var_m8;
            frame0.var_m8 = (ld12919824 + 1);
            *(uint32_t *)((char*)&frame0 + 36) = 1;
            *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
            __builtin_unreachable();
        }
    }
L_bb_800_normal:
    ld12919_normal807 = frame0.var_m8;
    goto L_bb_801_normal;
L_bb_801_normal:
    frame0.var_m8 = (ld12919_normal807 + 1);
    *(uint32_t *)((char*)&frame0 + 36) = 1;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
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
            ld12961808 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C)))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0245 + 0x6C))) = (ld12961808 + 1);
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            frame0.var_mF4 = 0;
            frame0.var_mF8 = -1073741675;
            ld12983809 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld12988810 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld12993811 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld12983809, ld12988810, (const uintptr_t *)(uintptr_t)(ld12993811));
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
                *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
                __builtin_unreachable();
            }
        }
L_bb_807_normal:
        ld13029_normal813 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld13029_normal813 + 1);
        *(uint32_t*)((char*)&frame0 + 36) = 1;
        *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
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
                ld13080814 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld13080814 + 1);
                *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(&frame0.var_m8);
                *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                sub_4011B0((uint32_t)(uintptr_t)(((char*)&frame0 + 52)), (uint32_t)(uintptr_t)(&frame0.var_m8));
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
    EBP_201_0816 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_912_0817 = (uint32_t)(uintptr_t)(((char*)&frame0 + 32));
    goto L_bb_815;
L_seh_try_begin_39_1:
    EBP_201_0816 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_912_0817 = (uint32_t)(uintptr_t)(((char*)&frame0 + 40));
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
                    ld13122818 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_201_0816 + 0x6C)))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_201_0816 + 0x6C))) = (ld13122818 + 1);
                    add13130819 = EBP_201_0816 + 0x6C;
                    sub13132820 = ESP_912_0817 - 4;
                    *(uint32_t*)(void*)sub13132820 = add13130819;
                    add13136821 = EBP_201_0816 + -104;
                    *(uint32_t*)(void*)(sub13132820 - 4) = add13136821;
                    call1314913909822 = sub_4011B0(add13136821, add13130819);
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
                    ld13175879 = frame0.var_m8;
                    frame0.var_m8 = (ld13175879 + 1);
                    *(uint32_t *)((char*)&frame0 + 36) = 1;
                    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_821_normal:
            neverd_seh_normal = 0;
            frame0.var_m8 = (call1314913909822 + 1);
            *(uint32_t*)((char*)&frame0 + 36) = 1;
            *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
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

uint32_t sub_403CD0(uint32_t arg0) { if(!arg0)ExitProcess(49);
 int r=printf("%s",(const char*)arg0);fflush(0);return r;}

uint32_t sub_403CF0() {
    uint32_t call0;

    call0 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75E8U));
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403D10, 0x403DB9) */
void sub_403D10(uint32_t arg0, uint32_t arg1) {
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
    } __except ((int32_t)sub_403D10_seh_filter_4210046((void *)GetExceptionInformation(), &arg0_filter14, &frame0)) {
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
 * code=[0x403DC0, 0x403E63) */
void sub_403DC0(uint32_t arg0, uint32_t arg1) {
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
                sub_403CF0();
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
        sub_403CF0();
        goto L_bb_15;
L_bb_8_normal:
        ld127_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld127_normal8 + 1);
        goto L_bb_15;
    } __except ((int32_t)sub_403DC0_seh_filter_4210226((void *)GetExceptionInformation(), &arg0_filter13, &frame0)) {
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
 * code=[0x403E70, 0x403F6D) */
void sub_403E70(uint32_t arg0, uint32_t arg1) {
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
    } __except ((int32_t)sub_403E70_seh_filter_4210489((void *)GetExceptionInformation(), &arg0_filter30, &frame0)) {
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
 * code=[0x403F70, 0x40406F) */
void sub_403F70(uint32_t arg0, uint32_t arg1) {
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
                sub_403CF0();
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
        sub_403CF0();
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
        sub_403CF0();
        goto L_bb_12;
L_bb_18_local_unwind:
        ld252_local_unwind16 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld252_local_unwind16 + 1);
        goto L_bb_12;
    } __except ((int32_t)sub_403F70_seh_filter_4210750((void *)GetExceptionInformation(), &arg0_filter25, &frame0)) {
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
 * code=[0x404070, 0x40414E) */
void sub_404070(uint32_t arg0, uint32_t arg1) {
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
    } __except ((int32_t)sub_404070_seh_filter_4210969((void *)GetExceptionInformation(), &arg0_filter22, &frame0)) {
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
 * code=[0x404150, 0x40422F) */
void sub_404150(uint32_t arg0, uint32_t arg1) {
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
                sub_403CF0();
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
        sub_403CF0();
        goto L_bb_22;
L_bb_15_normal:
        ld203_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld203_normal11 + 1);
        goto L_bb_22;
    } __except ((int32_t)sub_404150_seh_filter_4211198((void *)GetExceptionInformation(), &arg0_filter20, &frame0)) {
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
 * code=[0x404230, 0x404344) */
void sub_404230(uint32_t arg0, uint32_t arg1) {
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
            } __except ((int32_t)sub_404230_seh_filter_4211388((void *)GetExceptionInformation(), &arg0_filter25, &frame0)) {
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
    } __except ((int32_t)sub_404230_seh_filter_4211471((void *)GetExceptionInformation(), &arg0_filter31924, &frame0)) {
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
 * code=[0x404350, 0x404465) */
void sub_404350(uint32_t arg0, uint32_t arg1) {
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
            } __except ((int32_t)sub_404350_seh_filter_4211676((void *)GetExceptionInformation(), &arg0_filter24, &frame0)) {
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
                sub_403CF0();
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
        sub_403CF0();
        goto L_bb_27;
L_bb_20_normal:
        ld261_normal13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld261_normal13 + 1);
        goto L_bb_27;
    } __except ((int32_t)sub_404350_seh_filter_4211764((void *)GetExceptionInformation(), &arg0_filter32523, &frame0)) {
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
 * code=[0x404470, 0x404583) */
void sub_404470(uint32_t arg0, uint32_t arg1) {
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
            } __except ((int32_t)sub_404470_seh_filter_4211964((void *)GetExceptionInformation(), &arg0_filter25, &frame0)) {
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
    } __except ((int32_t)sub_404470_seh_filter_4212050((void *)GetExceptionInformation(), &arg0_filter31824, &frame0)) {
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
 * code=[0x404590, 0x4046A5) */
void sub_404590(uint32_t arg0, uint32_t arg1) {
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
                        sub_403CF0();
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
                sub_403CF0();
                goto L_bb_9_normal_seh_cont;
L_bb_9_normal_seh_cont:
                ld192_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld192_normal9 + 1);
                goto L_bb_16;
L_bb_10_normal:
                ld200_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld200_normal10 + 10);
                goto L_bb_16;
            } __except ((int32_t)sub_404590_seh_filter_4212257((void *)GetExceptionInformation(), &arg0_filter26, &frame0)) {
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
    } __except ((int32_t)sub_404590_seh_filter_4212340((void *)GetExceptionInformation(), &arg0_filter33025, &frame0)) {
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
 * code=[0x4046B0, 0x404B38) */
uint32_t sub_4046B0() {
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
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU);
    call0 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    frame0.var_m20 = 0;
    goto L_bb_2;
L_bb_2:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403D10((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_5;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_4;
    }
L_bb_4:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call3952 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_9;
L_bb_8:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_9;
L_bb_9:
    call4245 = sub_403CD0(_sink4);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7624U);
    call4316 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7624U));
    frame0.var_m20 = 0;
    goto L_bb_10;
L_bb_10:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403DC0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_14;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_12;
    }
L_bb_12:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call4608 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink7810 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_17;
L_bb_16:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink7810 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_17;
L_bb_17:
    call49111 = sub_403CD0(_sink7810);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7634U);
    call49812 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7634U));
    frame0.var_m20 = 0;
    goto L_bb_18;
L_bb_18:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403E70((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_22;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_20;
    }
L_bb_20:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call52714 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink7916 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_25;
L_bb_24:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink7916 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_25;
L_bb_25:
    call55817 = sub_403CD0(_sink7916);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7644U);
    call56518 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7644U));
    frame0.var_m20 = 0;
    goto L_bb_26;
L_bb_26:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403F70((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_30;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_28;
    }
L_bb_28:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call59420 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink8022 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_33;
L_bb_32:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink8022 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_33;
L_bb_33:
    call62523 = sub_403CD0(_sink8022);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7654U);
    call63224 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7654U));
    frame0.var_m20 = 0;
    goto L_bb_34;
L_bb_34:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404070((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_38;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_36;
    }
L_bb_36:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call66126 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink8128 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_41;
L_bb_40:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink8128 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_41;
L_bb_41:
    call69229 = sub_403CD0(_sink8128);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7664U);
    call69930 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7664U));
    frame0.var_m20 = 0;
    goto L_bb_42;
L_bb_42:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404150((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_46;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_44;
    }
L_bb_44:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call72832 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink8234 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_49;
L_bb_48:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink8234 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_49;
L_bb_49:
    call75935 = sub_403CD0(_sink8234);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7674U);
    call76636 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7674U));
    frame0.var_m20 = 0;
    goto L_bb_50;
L_bb_50:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404230((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_54;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_52;
    }
L_bb_52:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call79538 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink8340 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_57;
L_bb_56:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink8340 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_57;
L_bb_57:
    call82641 = sub_403CD0(_sink8340);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7684U);
    call83342 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7684U));
    frame0.var_m20 = 0;
    goto L_bb_58;
L_bb_58:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404350((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_62;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_60;
    }
L_bb_60:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call86244 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink8446 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_65;
L_bb_64:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink8446 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_65;
L_bb_65:
    call89347 = sub_403CD0(_sink8446);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7694U);
    call90048 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7694U));
    frame0.var_m20 = 0;
    goto L_bb_66;
L_bb_66:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404470((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_70;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_68;
    }
L_bb_68:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call92950 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink8552 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_bb_73;
L_bb_72:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink8552 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_bb_73;
L_bb_73:
    call96053 = sub_403CD0(_sink8552);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76A4U);
    call96754 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76A4U));
    frame0.var_m20 = 0;
    goto L_bb_74;
L_bb_74:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404590((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_78;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_76;
    }
L_bb_76:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call99656 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    _sink8658 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    goto L_common_ret;
L_common_ret:
    call105159 = sub_403CD0(_sink8658);
    return call105159;
L_bb_81:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    _sink8658 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    goto L_common_ret;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404B40, 0x404DC1) */
uint32_t sub_404B40() {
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
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E0U);
    call7 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E0U));
    *(uint32_t *)&frame0.var_m20 = 0;
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404DD0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
L_bb_2_seh_cont:
    } __except ((int32_t)sub_404B40_seh_filter_4213659((void *)GetExceptionInformation(), &frame0)) {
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
    sel0 = ((unsigned)ECX_6_011 == 3) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m30 = sel0;
    call31612 = sub_403CD0(sel0);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x770CU);
    call32213 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x770CU));
    call32514 = sub_404E80();
    sel3311 = ((unsigned)call32514 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m38 = sel3311;
    call33915 = sub_403CD0(sel3311);
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x771CU);
    call34516 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x771CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m40 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_404F50((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel3752 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 1) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m44 = sel3752;
    call38318 = sub_403CD0(sel3752);
    frame0.var_m48 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x772CU);
    call38919 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x772CU));
    *(uint32_t *)&frame0.var_m20 = 1;
    frame0.var_m4C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call40720 = sub_405640((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel4213 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m50 = sel4213;
    call42921 = sub_403CD0(sel4213);
    frame0.var_m54 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x773CU);
    call43522 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x773CU));
    call43823 = sub_404FD0();
    sel4454 = ((unsigned)call43823 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m58 = sel4454;
    call45324 = sub_403CD0(sel4454);
    frame0.var_m5C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x774CU);
    call45925 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x774CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m60 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4050B0((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel4915 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 2) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m64 = sel4915;
    call49927 = sub_403CD0(sel4915);
    frame0.var_m68 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x775CU);
    call50528 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x775CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m6C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call52329 = sub_405170((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel5396 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 7) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m30 = sel5396;
    call54630 = sub_403CD0(sel5396);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU);
    call55231 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4052E0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld58033 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld58033 == 4) {
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
        _sink34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    } else {
        frame0.var_m30 = ld58033;
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
        _sink34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
    }
    call59935 = sub_403CD0(_sink34);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7788U);
    call60536 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7788U));
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call61137 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7798U);
    call61738 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7798U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4053F0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld64540 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld64540 == 6) {
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
        _sink6341 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    } else {
        frame0.var_m30 = ld64540;
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
        _sink6341 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
    }
    call66542 = sub_403CD0(_sink6341);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A8U);
    call67143 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A8U));
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call67744 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77B8U);
    call68345 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77B8U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call70146 = sub_405750((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld71147 = *(uint32_t *)&frame0.var_m20;
    if (!(ld71147)) {
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
        _sink6448 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    } else {
        frame0.var_m30 = ld71147;
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
        _sink6448 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
    }
    call75649 = sub_403CD0(_sink6448);
    return call75649;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404DD0, 0x404E7D) */
void sub_404DD0(uint32_t arg0, uint32_t arg1) {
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
                    frame0.var_m2C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76B4U);
                    sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76B4U));
                    ld958 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld958 + 1);
                }
            }
L_bb_7_normal:
            neverd_seh_normal = 0;
            frame0.var_m2C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76B4U);
            sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76B4U));
            goto L_bb_7_normal_seh_cont;
L_bb_7_normal_seh_cont:
            ld95_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld95_normal4 + 1);
            neverd_seh_normal = 1;
            goto L_bb_8_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m2C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C4U);
                sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C4U));
            }
        }
L_bb_8_normal:
        frame0.var_m2C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C4U);
        sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C4U));
        goto L_bb_13;
    } __except ((int32_t)sub_404DD0_seh_filter_4214349((void *)GetExceptionInformation(), &arg0_filter9, &frame0)) {
        goto L_bb_13;
    }
L_bb_13:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404E80, 0x404F44) */
uint32_t sub_404E80() {
    uint32_t EAX_3_00;
    uint32_t common_ret_op1;
    uint32_t ld1192;
    uint32_t EAX_3_0_be3;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    { uint32_t image_bits4 = 1;
        for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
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
                        ((volatile uint8_t*)(unk_400000 + 37908))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
                }
            }
        }
L_bb_13_local_unwind:
        neverd_seh_normal = 0;
        { uint32_t image_bits6 = 0;
            for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
                ((volatile uint8_t*)(unk_400000 + 37908))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
        }
        common_ret_op1 = 1;
        neverd_seh_normal = 1;
        goto L_common_ret;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits17 = 10;
                for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
            }
        }
    }
L_common_ret:
    { uint32_t image_bits8 = 10;
        for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
    }
    return common_ret_op1;
L_bb_13_local_unwind156:
    neverd_seh_normal = 0;
    __try {
        { uint32_t image_bits10 = 0;
            for (unsigned image_byte11 = 0; image_byte11 < 4; ++image_byte11)
                ((volatile uint8_t*)(unk_400000 + 37908))[image_byte11] = ((const uint8_t*)&image_bits10)[image_byte11];
        }
        ld1192 = 0;
        for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
            ((uint8_t*)&ld1192)[image_byte12] = ((volatile uint8_t*)(unk_400000 + 37908))[image_byte12];
        EAX_3_0_be3 = ld1192;
        neverd_seh_normal = 1;
        goto L_bb_2_backedge;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits19 = 10;
                for (unsigned image_byte20 = 0; image_byte20 < 4; ++image_byte20)
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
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
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
            }
        }
    }
L_bb_13_normal:
    neverd_seh_normal = 0;
    __try {
        { uint32_t image_bits13 = 0;
            for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
                ((volatile uint8_t*)(unk_400000 + 37908))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
        }
        EAX_3_0_be3 = 0;
        neverd_seh_normal = 1;
        goto L_bb_2_backedge;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits23 = 10;
                for (unsigned image_byte24 = 0; image_byte24 < 4; ++image_byte24)
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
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
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte26] = ((const uint8_t*)&image_bits25)[image_byte26];
            }
        }
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404F50, 0x404FC8) */
void sub_404F50(uint32_t arg0) {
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
 * code=[0x404FD0, 0x4050A9) */
uint32_t sub_404FD0() {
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
            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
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
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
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
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
                    }
                }
            }
L_bb_14_local_unwind:
            neverd_seh_normal = 0;
            { uint32_t image_bits6 = 0;
                for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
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
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
            }
        }
    }
L_common_ret:
    { uint32_t image_bits8 = 10;
        for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
    }
    return common_ret_op1;
L_bb_14_local_unwind170:
    neverd_seh_normal = 0;
    __try {
        __try {
            { uint32_t image_bits10 = 0;
                for (unsigned image_byte11 = 0; image_byte11 < 4; ++image_byte11)
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte11] = ((const uint8_t*)&image_bits10)[image_byte11];
            }
            ld1222 = 0;
            for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
                ((uint8_t*)&ld1222)[image_byte12] = ((volatile uint8_t*)(unk_400000 + 37908))[image_byte12];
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
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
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
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
            }
        }
    }
L_bb_14_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            { uint32_t image_bits13 = 0;
                for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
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
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte26] = ((const uint8_t*)&image_bits25)[image_byte26];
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
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte28] = ((const uint8_t*)&image_bits27)[image_byte28];
            }
        }
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4050B0, 0x405162) */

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
void sub_4050B0(uint32_t arg0) {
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
 * code=[0x405170, 0x4052E0) */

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
uint32_t sub_405170(uint32_t arg0) {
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
            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte47] = ((const uint8_t*)&image_bits46)[image_byte47];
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
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte61] = ((const uint8_t*)&image_bits60)[image_byte61];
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
                                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte63] = ((const uint8_t*)&image_bits62)[image_byte63];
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
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte49] = ((const uint8_t*)&image_bits48)[image_byte49];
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
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte65] = ((const uint8_t*)&image_bits64)[image_byte65];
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
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte51] = ((const uint8_t*)&image_bits50)[image_byte51];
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
                            ((uint8_t*)&ld19217)[image_byte52] = ((volatile uint8_t*)(unk_400000 + 37908))[image_byte52];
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
                                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte67] = ((const uint8_t*)&image_bits66)[image_byte67];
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
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte54] = ((const uint8_t*)&image_bits53)[image_byte54];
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
                    ((uint8_t*)&ld20022)[image_byte55] = ((volatile uint8_t*)(unk_400000 + 37908))[image_byte55];
                EAX_3_03 = ld20022;
                neverd_seh_normal = 1;
                goto L_bb_5;
L_bb_24_normal:
                neverd_seh_normal = 0;
                __try {
                    ld212_normal23 = *((uint32_t volatile*)(&var_m20));
                    { uint32_t image_bits56 = 0;
                        for (unsigned image_byte57 = 0; image_byte57 < 4; ++image_byte57)
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte57] = ((const uint8_t*)&image_bits56)[image_byte57];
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
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte69] = ((const uint8_t*)&image_bits68)[image_byte69];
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
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte71] = ((const uint8_t*)&image_bits70)[image_byte71];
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
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte59] = ((const uint8_t*)&image_bits58)[image_byte59];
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
 * code=[0x4052E0, 0x4053EE) */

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
void sub_4052E0(uint32_t arg0) {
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
 * code=[0x4053F0, 0x405543) */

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
void sub_4053F0(uint32_t arg0) {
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
                                } __except ((int32_t)sub_4053F0_seh_filter_4215939((void *)GetExceptionInformation(), &arg0_filter9, &frame0)) {
                                    neverd_seh_normal = 1;
                                    goto L_bb_39;
                                }
                            } __except ((int32_t)sub_4053F0_seh_filter_4215971((void *)GetExceptionInformation(), &arg0_filter2218, &frame0)) {
                                goto L_bb_21;
                            }
L_bb_21:
                            ld1361 = *((uint32_t volatile*)(&frame0.var_m20));
                            memptr1402 = (void*)ld1361;
                            ld1413 = __neverd_seh_load32((uint32_t volatile*)(memptr1402));
                            *(uint32_t*)memptr1402 = (ld1413 + 2);
                            neverd_seh_normal = 1;
                            goto L_bb_39;
                        } __except ((int32_t)sub_4053F0_seh_filter_4216004((void *)GetExceptionInformation(), &arg0_filter2227, &frame0)) {
                            neverd_seh_normal = 1;
                            goto L_bb_39;
                        }
                    } __except ((int32_t)sub_4053F0_seh_filter_4216024((void *)GetExceptionInformation(), &arg0_filter2236, &frame0)) {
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

uint32_t sub_405550(uint32_t arg0, uint32_t arg1);

void sub_405570();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-cxx-funcinfo, status=complete, personality=__CxxFrameHandler3
 * code=[0x405580, 0x405640)
 * cxx.format=fh3, states=2, try_blocks=0, ip_states=0
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x4065B0
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x4065B8
 */
uint32_t sub_405580();

void sub_405620();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405640, 0x405761) */
uint32_t sub_405640(uint32_t arg0) {extern void Test82(long *); Test82((long *)arg0);return 0;}

uint32_t sub_405750(uint32_t arg0) {extern void Test90(long *); Test90((long *)arg0);return 0;}

uint32_t sub_405761(uint32_t arg0, uint32_t arg1);

uint32_t sub_405784();

uint32_t sub_40582F();

uint32_t sub_405837();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405849, 0x4059CE) */
uint32_t sub_405849();

uint32_t sub_4059CE();

void sub_4059D8(uint32_t arg0);

uint32_t sub_4059E6(uint32_t arg0, uint32_t arg1);

uint32_t sub_405A28();

uint8_t sub_405A5A(uint32_t arg0);

uint8_t sub_405A93(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405B1A, 0x405BB1) */
uint8_t sub_405B1A(uint32_t arg0);

uint32_t sub_405BB1(uint32_t arg0);

uint8_t sub_405BCE(uint32_t arg0, uint32_t arg1);

uint32_t sub_405BF6(uint32_t arg0);

uint32_t sub_405C24(uint32_t arg0);

uint32_t sub_405C39();

void sub_405C86();

uint32_t sub_405CD1();

uint32_t sub_405CD4();

uint32_t sub_405CD8();

void sub_405CDE();

uint8_t sub_405CEA();

uint32_t sub_405CED();

void sub_405D0E();

uint32_t sub_405D11();

uint32_t sub_405D17();

uint32_t sub_405D34();

uint32_t sub_405D40();

uint32_t sub_405D46();

extern uint8_t unk_400000[];
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) uint32_t sub_405D4C(uint32_t arg0);

uint32_t sub_405E61();

uint32_t sub_405E66();

uint32_t sub_405EA8();

uint32_t sub_405EB4(uint32_t arg0);

void sub_405F0A();

void sub_405F15();

void sub_405F41();

#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,naked)) static void neverd_cookie4_sub_405F70(void);
__attribute__((used,naked)) static uint32_t neverd_handler4_sub_405F70(uint32_t record, uint32_t frame, uint32_t context, uint32_t dispatcher);
__attribute__((naked)) uint32_t sub_405F70(uint32_t arg0, uint32_t arg1);

uint32_t sub_405FB5(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg31);

void sub_405FE4(uint32_t arg0);

uint32_t sub_405FE9();

uint32_t sub_406303();

void sub_40630F(uint32_t arg0);

uint32_t sub_40631D(uint32_t arg0);

#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_406345(const uint32_t *saved);
__attribute__((naked)) uint32_t sub_406345(void);

uint32_t sub_40652A(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
void sub_4065B0();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
void sub_4065B8();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
uint32_t sub_4065C5(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);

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
    uint32_t ld3735_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3735_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld3735_filter0;
}

/* sub_4014C0.seh_filter.4199958 */
static uint32_t sub_4014C0_seh_filter_4199958(void* exception_pointers, void* frame) {
    uint32_t ld3862_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3862_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld3862_filter0;
}

/* sub_4014C0.seh_filter.4200078 */
static uint32_t sub_4014C0_seh_filter_4200078(void* exception_pointers, void* frame) {
    uint32_t ld3991_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3991_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld3991_filter0;
}

/* sub_4014C0.seh_filter.4200180 */
static uint32_t sub_4014C0_seh_filter_4200180(void* exception_pointers, void* frame) {
    uint32_t ld4085_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4085_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld4085_filter0;
}

/* sub_4014C0.seh_filter.4200339 */
static uint32_t sub_4014C0_seh_filter_4200339(void* exception_pointers, void* frame) {
    uint32_t ld4255_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4255_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld4255_filter0;
}

/* sub_4014C0.seh_filter.4200499 */
static uint32_t sub_4014C0_seh_filter_4200499(void* exception_pointers, void* frame) {
    uint32_t ld4397_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4397_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld4397_filter0;
}

/* sub_4014C0.seh_filter.4200624 */
static uint32_t sub_4014C0_seh_filter_4200624(void* exception_pointers, void* frame) {
    uint32_t ld4496_filter0;
    uint32_t ld4500_filter1;
    uint32_t ld4504_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4496_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4500_filter1 = *(uint32_t *)((void*)ld4496_filter0);
    ld4504_filter2 = *(uint32_t *)((void*)ld4500_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -88)) = ld4504_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4504_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014C0.seh_filter.4200761 */
static uint32_t sub_4014C0_seh_filter_4200761(void* exception_pointers, void* frame) {
    uint32_t ld4624_filter0;
    uint32_t ld4628_filter1;
    uint32_t ld4632_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4624_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4628_filter1 = *(uint32_t *)((void*)ld4624_filter0);
    ld4632_filter2 = *(uint32_t *)((void*)ld4628_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -92)) = ld4632_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4632_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014C0.seh_filter.4200892 */
static uint32_t sub_4014C0_seh_filter_4200892(void* exception_pointers, void* frame) {
    uint32_t ld4748_filter0;
    uint32_t ld4752_filter1;
    uint32_t ld4756_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4748_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4752_filter1 = *(uint32_t *)((void*)ld4748_filter0);
    ld4756_filter2 = *(uint32_t *)((void*)ld4752_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -96)) = ld4756_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4756_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014C0.seh_filter.4201021 */
static uint32_t sub_4014C0_seh_filter_4201021(void* exception_pointers, void* frame) {
    uint32_t ld4880_filter0;
    uint32_t ld4884_filter1;
    uint32_t ld4888_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4880_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4884_filter1 = *(uint32_t *)((void*)ld4880_filter0);
    ld4888_filter2 = *(uint32_t *)((void*)ld4884_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -100)) = ld4888_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4888_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014C0.seh_filter.4201151 */
static uint32_t sub_4014C0_seh_filter_4201151(void* exception_pointers, void* frame) {
    uint32_t ld4993_filter0;
    uint32_t ld4997_filter1;
    uint32_t ld5001_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4993_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4997_filter1 = *(uint32_t *)((void*)ld4993_filter0);
    ld5001_filter2 = *(uint32_t *)((void*)ld4997_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -104)) = ld5001_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5001_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014C0.seh_filter.4201210 */
static uint32_t sub_4014C0_seh_filter_4201210(void* exception_pointers, void* frame) {
    uint32_t ld5054_filter0;
    uint32_t ld5058_filter1;
    uint32_t ld5062_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5054_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5058_filter1 = *(uint32_t *)((void*)ld5054_filter0);
    ld5062_filter2 = *(uint32_t *)((void*)ld5058_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -108)) = ld5062_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5062_filter2 == 0)) & 0x1));
}

/* sub_4014C0.seh_filter.4201383 */
static uint32_t sub_4014C0_seh_filter_4201383(void* exception_pointers, void* frame) {
    uint32_t ld5223_filter0;
    uint32_t ld5227_filter1;
    uint32_t ld5231_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5223_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5227_filter1 = *(uint32_t *)((void*)ld5223_filter0);
    ld5231_filter2 = *(uint32_t *)((void*)ld5227_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -112)) = ld5231_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5231_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014C0.seh_filter.4201442 */
static uint32_t sub_4014C0_seh_filter_4201442(void* exception_pointers, void* frame) {
    uint32_t ld5284_filter0;
    uint32_t ld5288_filter1;
    uint32_t ld5292_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5284_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5288_filter1 = *(uint32_t *)((void*)ld5284_filter0);
    ld5292_filter2 = *(uint32_t *)((void*)ld5288_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -116)) = ld5292_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5292_filter2 == 0)) & 0x1));
}

/* sub_4014C0.seh_filter.4201646 */
static uint32_t sub_4014C0_seh_filter_4201646(void* exception_pointers, void* frame) {
    uint32_t ld5474_filter0;
    uint32_t ld5478_filter1;
    uint32_t ld5482_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5474_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5478_filter1 = *(uint32_t *)((void*)ld5474_filter0);
    ld5482_filter2 = *(uint32_t *)((void*)ld5478_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -144)) = ld5482_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5482_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014C0.seh_filter.4203358 */
static uint32_t sub_4014C0_seh_filter_4203358(void* exception_pointers, void* frame) {
    uint32_t v0;
    uint32_t add7168_filter1;
    uint32_t ld7179_filter2;
    uint32_t call7190_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value4, 4);
    }
    v0 = (uint32_t)(void*)((uint8_t*)(frame) + 0x110U);
    add7168_filter1 = v0 + -8;
    *(uint32_t *)((void*)(v0 + -236)) = add7168_filter1;
    ld7179_filter2 = *(uint32_t *)((void*)(v0 + -136));
    *(uint32_t *)((void*)(v0 + -240)) = ld7179_filter2;
    call7190_filter3 = sub_401360(ld7179_filter2, add7168_filter1);
    return call7190_filter3;
}

/* sub_4014C0.seh_filter.4203535 */
static uint32_t sub_4014C0_seh_filter_4203535(void* exception_pointers, void* frame) {
    uint32_t ld7327_filter0;
    uint32_t ld7331_filter1;
    uint32_t ld7335_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld7327_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld7331_filter1 = *(uint32_t *)((void*)ld7327_filter0);
    ld7335_filter2 = *(uint32_t *)((void*)ld7331_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -148)) = ld7335_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld7335_filter2 == (unsigned)-1073741675)) & 0x1));
}

/* sub_4014C0.seh_filter.4207630 */
static uint32_t sub_4014C0_seh_filter_4207630(void* exception_pointers, void* frame) {
    uint32_t ld10875_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld10875_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld10875_filter0;
}

/* sub_4014C0.seh_filter.4207981 */
static uint32_t sub_4014C0_seh_filter_4207981(void* exception_pointers, void* frame) {
    uint32_t ld11228_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11228_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld11228_filter0;
}

/* sub_4014C0.seh_filter.4208030 */
static uint32_t sub_4014C0_seh_filter_4208030(void* exception_pointers, void* frame) {
    uint32_t ld11301_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11301_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return (ld11301_filter0 + -3);
}

/* sub_403D10.seh_filter.4210046 */
static uint32_t sub_403D10_seh_filter_4210046(void* exception_pointers, void* arg0, void* frame) {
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
        call155_filter4 = sub_403CF0();
        common_ret_op3 = call155_filter4;
    } else {
        common_ret_op3 = 0;
        goto L_common_ret;
    }
L_common_ret:
    return common_ret_op3;
}

/* sub_403DC0.seh_filter.4210226 */
static uint32_t sub_403DC0_seh_filter_4210226(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_403E70.seh_filter.4210489 */
static uint32_t sub_403E70_seh_filter_4210489(void* exception_pointers, void* arg0, void* frame) {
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
        call264_filter4 = sub_403CF0();
        common_ret_op3 = call264_filter4;
    } else {
        common_ret_op3 = 0;
        goto L_common_ret;
    }
L_common_ret:
    return common_ret_op3;
}

/* sub_403F70.seh_filter.4210750 */
static uint32_t sub_403F70_seh_filter_4210750(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404070.seh_filter.4210969 */
static uint32_t sub_404070_seh_filter_4210969(void* exception_pointers, void* arg0, void* frame) {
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
    call216_filter3 = sub_403CF0();
    EAX_9_04 = call216_filter3;
L_bb_20_filter:
    return EAX_9_04;
}

/* sub_404150.seh_filter.4211198 */
static uint32_t sub_404150_seh_filter_4211198(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404230.seh_filter.4211388 */
static uint32_t sub_404230_seh_filter_4211388(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404230.seh_filter.4211471 */
static uint32_t sub_404230_seh_filter_4211471(void* exception_pointers, void* arg0, void* frame) {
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
    call274_filter3 = sub_403CF0();
    EAX_14_04 = call274_filter3;
L_bb_25_filter:
    return EAX_14_04;
}

/* sub_404350.seh_filter.4211676 */
static uint32_t sub_404350_seh_filter_4211676(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404350.seh_filter.4211764 */
static uint32_t sub_404350_seh_filter_4211764(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404470.seh_filter.4211964 */
static uint32_t sub_404470_seh_filter_4211964(void* exception_pointers, void* arg0, void* frame) {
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
        call208_filter4 = sub_403CF0();
        common_ret_op3 = call208_filter4;
    } else {
        common_ret_op3 = 0;
        goto L_common_ret;
    }
L_common_ret:
    return common_ret_op3;
}

/* sub_404470.seh_filter.4212050 */
static uint32_t sub_404470_seh_filter_4212050(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404590.seh_filter.4212257 */
static uint32_t sub_404590_seh_filter_4212257(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404590.seh_filter.4212340 */
static uint32_t sub_404590_seh_filter_4212340(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404B40.seh_filter.4213659 */
static uint32_t sub_404B40_seh_filter_4213659(void* exception_pointers, void* frame) {
    uint32_t call291_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x58U)), &memory_value1, 4);
    }
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x70U) + -48)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F0U);
    call291_filter0 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F0U));
    return 1;
}

/* sub_404DD0.seh_filter.4214349 */
static uint32_t sub_404DD0_seh_filter_4214349(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr110_filter1;
    uint32_t call118_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr110_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr110_filter1 += 1;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x30U) + -44)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D4U);
    call118_filter2 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D4U));
    return 0;
}

/* sub_4053F0.seh_filter.4215939 */
static uint32_t sub_4053F0_seh_filter_4215939(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_4053F0.seh_filter.4215971 */
static uint32_t sub_4053F0_seh_filter_4215971(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_4053F0.seh_filter.4216004 */
static uint32_t sub_4053F0_seh_filter_4216004(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_4053F0.seh_filter.4216024 */
static uint32_t sub_4053F0_seh_filter_4216024(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_405849.seh_filter.4217203 */
static uint32_t sub_405849_seh_filter_4217203(void* exception_pointers, void* frame);

/* sub_405B1A.seh_filter.4217730 */
static uint32_t sub_405B1A_seh_filter_4217730(void* exception_pointers, void* frame);


uint8_t unk_400000[46932]={
#include "image.inc"
};
int _fltused;
void mainCRTStartup(void) { *(uint32_t*)(unk_400000+28876)=(uint32_t)&_controlfp_s; printf("enter\n");fflush(0);unsigned val=sub_4014C0();printf("done %x\n",val);fflush(0);ExitProcess(0); }
