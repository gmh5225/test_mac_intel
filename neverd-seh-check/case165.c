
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
void sub_401430(uint32_t arg0);
uint32_t sub_4014B0();
uint32_t sub_403C90(uint32_t arg0);
uint32_t sub_403CB0();
void sub_403CD0(uint32_t arg0, uint32_t arg1);
void sub_403D80(uint32_t arg0, uint32_t arg1);
void sub_403E30(uint32_t arg0, uint32_t arg1);
void sub_403F40(uint32_t arg0, uint32_t arg1);
void sub_404050(uint32_t arg0, uint32_t arg1);
void sub_404140(uint32_t arg0, uint32_t arg1);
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
uint32_t sub_4059CB();
void sub_4059D5(uint32_t arg0);
uint32_t sub_4059E3(uint32_t arg0, uint32_t arg1);
uint32_t sub_405A27();
uint8_t sub_405A59(uint32_t arg0);
uint8_t sub_405A92(uint32_t arg0);
uint8_t sub_405B19(uint32_t arg0);
uint32_t sub_405BAD(uint32_t arg0);
uint8_t sub_405BCA(uint32_t arg0, uint32_t arg1);
uint32_t sub_405BF2(uint32_t arg0);
uint32_t sub_405C1F(uint32_t arg0);
uint32_t sub_405C34();
void sub_405C81();
uint32_t sub_405CCC();
uint32_t sub_405CCF();
uint32_t sub_405CD3();
void sub_405CD9();
uint8_t sub_405CE5();
uint32_t sub_405CE8();
void sub_405D09();
uint32_t sub_405D0C();
uint32_t sub_405D12();
uint32_t sub_405D2F();
uint32_t sub_405D3B();
uint32_t sub_405D41();
uint32_t sub_405D47(uint32_t arg0);
uint32_t sub_405E62();
uint32_t sub_405E67();
uint32_t sub_405EAA();
uint32_t sub_405EB6(uint32_t arg0);
void sub_405F0C();
void sub_405F14();
void sub_405F40();
void sub_405F50(uint32_t arg0, uint32_t arg1);
uint32_t sub_405F70(uint32_t arg0, uint32_t arg1);
uint32_t sub_405FB5(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg31);
void sub_405FE4(uint32_t arg0);
uint32_t sub_405FE9();
uint32_t sub_4061BA();
void sub_4061C6(uint32_t arg0);
uint32_t sub_4061D4(uint32_t arg0);
uint32_t sub_4061FC(void);
uint32_t sub_4063E0(uint32_t arg0, uint32_t arg1);
void sub_406460();
void sub_406468();
uint32_t sub_406475(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);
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
static uint32_t sub_4014B0_seh_filter_4199829(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4199949(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4200069(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4200171(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4200330(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4200491(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4200617(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4200754(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4200885(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4201014(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4201144(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4201203(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4201376(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4201435(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4201639(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4203351(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4203528(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4207575(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4207926(void* exception_pointers, void* frame);
static uint32_t sub_4014B0_seh_filter_4207975(void* exception_pointers, void* frame);
static uint32_t sub_403CD0_seh_filter_4209986(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_403D80_seh_filter_4210162(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_403E30_seh_filter_4210431(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_403F40_seh_filter_4210708(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404050_seh_filter_4210943(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404140_seh_filter_4211188(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404230_seh_filter_4211395(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404230_seh_filter_4211481(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404350_seh_filter_4211683(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404350_seh_filter_4211774(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404470_seh_filter_4211971(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404470_seh_filter_4212060(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404590_seh_filter_4212264(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404590_seh_filter_4212350(void* exception_pointers, void* arg0, void* frame);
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
static uint32_t sub_405849_seh_filter_4217200(void* exception_pointers, void* frame);
extern int32_t _initialize_onexit_table(struct _onexit_table_t *);
static uint32_t sub_405B19_seh_filter_4217726(void* exception_pointers, void* frame);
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
extern uint8_t unk_400000[46884];
/* neverd.image-code: 0x407108=sub_405784 0x407108=sub_405784 0x407108=sub_405784 0x407108=sub_405784 0x407108=sub_405784 0x407108=sub_405784 0x407108=sub_405784 0x407108=sub_405784 0x407108=sub_405784 0x407108=sub_405784 0x407108=sub_405784 0x407108=sub_405784 0x407108=sub_405784 0x407108=sub_405784 0x407108=sub_405784 0x407108=sub_405784 0x407108=sub_405784 0x407108=sub_405784 0x407108=sub_405784 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 0x40781C=sub_405761 */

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
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401430, 0x4014A4) */
void sub_401430(uint32_t arg0) {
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
 * code=[0x4014B0, 0x403CD0) */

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
uint32_t sub_4014B0() {
    uint8_t ESI_87_062_known63 = 0;
    uint8_t ESI_89_064_known65 = 0;
    uint8_t ESI_92_066_known67 = 0;
    uint8_t zext1217668_known69 = 0;
    uint8_t zext1218270_known71 = 0;
    uint8_t zext12241_normal72_known73 = 0;
    uint8_t zext12247_normal74_known75 = 0;
    uint8_t ESI_95_076_known77 = 0;
    uint8_t zext1234278_known79 = 0;
    uint8_t zext1234980_known81 = 0;
    uint8_t zext12411_normal82_known83 = 0;
    uint8_t zext12418_normal84_known85 = 0;
    uint32_t call86;
    uint32_t call356987;
    uint32_t ld3636_normal88;
    uint32_t ld361189;
    uint32_t call362290;
    uint32_t call365491;
    uint32_t call366792;
    uint32_t add370093;
    uint32_t EAX_18_094;
    uint32_t call372095;
    uint32_t call373396;
    uint32_t call374697;
    uint32_t ld378098;
    uint32_t ld378599;
    uint32_t ld3790100;
    uint32_t ld3813102;
    uint32_t sub3827103;
    uint32_t EAX_28_0104;
    uint32_t call3847105;
    uint32_t call3860106;
    uint32_t call3873107;
    uint32_t ld3907108;
    uint32_t ld3912109;
    uint32_t ld3917110;
    uint32_t ld3942112;
    uint32_t add3956113;
    uint32_t EAX_38_0114;
    uint32_t call3976115;
    uint32_t call3989116;
    uint32_t call4002117;
    uint32_t ld4026118;
    uint32_t ld4030119;
    uint32_t add4031120;
    uint32_t add4050121;
    uint32_t EAX_49_0122;
    uint32_t call4070123;
    uint32_t call4083124;
    uint32_t call4096125;
    uint32_t ld4134126;
    uint32_t ld4139127;
    uint32_t ld4144128;
    uint32_t ld4188_normal130;
    uint32_t ld4194_normal131;
    uint32_t ld4182132;
    uint32_t sel133;
    uint32_t EAX_63_0134;
    uint32_t call4244135;
    uint32_t call4257136;
    uint32_t call4270137;
    uint32_t ld4298138;
    uint32_t ld4302139;
    uint32_t ld4333_normal140;
    uint32_t ld4339_normal141;
    uint32_t ld4327142;
    uint32_t sel4371143;
    uint32_t EAX_79_0144;
    uint32_t call4391145;
    uint32_t call4404146;
    uint32_t call4417147;
    uint32_t ld4455149;
    uint32_t add4487150;
    uint32_t EAX_92_0151;
    uint32_t call4507152;
    uint32_t call4520153;
    uint32_t call4533154;
    uint32_t ld4583156;
    uint32_t add4616157;
    uint32_t EAX_106_0158;
    uint32_t call4636159;
    uint32_t call4649160;
    uint32_t call4662161;
    uint32_t ld4707163;
    uint32_t sub4739164;
    uint32_t EAX_120_0165;
    uint32_t call4759166;
    uint32_t call4772167;
    uint32_t call4785168;
    uint32_t ld4838170;
    uint32_t sub4871171;
    uint32_t EAX_134_0172;
    uint32_t call4891173;
    uint32_t call4904174;
    uint32_t call4917175;
    uint32_t ld4951177;
    uint32_t ld5012179;
    uint32_t ld5046180;
    uint32_t call5060181;
    uint32_t call5073182;
    uint32_t add5089183;
    uint32_t EAX_157_0184;
    uint32_t EAX_158_0185;
    uint32_t call5109186;
    uint32_t call5122187;
    uint32_t call5135188;
    uint32_t ld5181190;
    uint32_t ld5242192;
    uint32_t ld5275193;
    uint32_t call5289194;
    uint32_t call5302195;
    uint32_t add5318196;
    uint32_t EAX_182_0197;
    uint32_t EAX_183_0198;
    uint32_t call5338199;
    uint32_t call5351200;
    uint32_t call5364201;
    uint32_t ld5407203;
    uint32_t EAX_191_0204;
    uint32_t call5422205;
    uint32_t ld5465206;
    uint32_t ld5489207;
    uint32_t call5506208;
    uint32_t call5519209;
    uint32_t ld5553_normal210;
    uint32_t EBP_51_0211;
    uint32_t sub5562212;
    uint32_t ld5580213;
    uint32_t call5594214;
    uint32_t call5620215;
    uint32_t call5633216;
    uint32_t ld5752_normal218;
    uint32_t ld5692219;
    uint32_t call5705220;
    uint32_t ld5722221;
    uint32_t ld5752_local_unwind222;
    uint32_t ld5746223;
    uint32_t call5776224;
    uint32_t call5789225;
    uint32_t ld5824_normal226;
    uint32_t EBP_57_0227;
    uint32_t add5832228;
    uint32_t ld5847229;
    uint32_t sub5854230;
    uint32_t call5861231;
    uint32_t call5887232;
    uint32_t call5900233;
    uint32_t add5921234;
    uint32_t ld5959236;
    uint32_t call5972237;
    uint32_t call5998238;
    uint32_t call6011239;
    uint32_t add6032240;
    uint32_t ld6067242;
    uint32_t call6080243;
    uint32_t call6112244;
    uint32_t call6125245;
    uint32_t add6140246;
    uint32_t call6158247;
    uint32_t add6182248;
    uint32_t call6201249;
    uint32_t call6214250;
    uint32_t call6227251;
    uint32_t add6242252;
    uint32_t call6260253;
    uint32_t add6284254;
    uint32_t call6303255;
    uint32_t call6316256;
    uint32_t call6329257;
    uint32_t add6346258;
    uint32_t ld6380260;
    uint32_t add6437_normal261;
    uint32_t ld6401262;
    uint32_t call6414263;
    uint32_t call6453264;
    uint32_t call6466265;
    uint32_t add6481266;
    uint32_t call6499267;
    uint32_t add6523268;
    uint32_t add6535269;
    uint32_t EAX_311_0270;
    uint32_t call6555271;
    uint32_t call6568272;
    uint32_t call6581273;
    uint32_t call6613274;
    uint32_t ld6632275;
    uint32_t ld6660276;
    uint32_t ld6665277;
    uint32_t ld6670278;
    uint32_t ld6715_normal280;
    uint32_t ld12960_normal281;
    uint32_t add6742282;
    uint32_t add6754283;
    uint32_t EAX_330_0284;
    uint32_t call6774285;
    uint32_t call6787286;
    uint32_t call6800287;
    uint32_t call6832288;
    uint32_t add6882289;
    uint32_t add6894290;
    uint32_t EAX_349_0291;
    uint32_t call6914292;
    uint32_t call6927293;
    uint32_t call6940294;
    uint32_t call6972295;
    uint32_t add7022296;
    uint32_t add7034297;
    uint32_t EAX_365_0298;
    uint32_t call7054299;
    uint32_t call7067300;
    uint32_t call7080301;
    uint32_t ld7100302;
    uint32_t ld7166304;
    uint32_t ld7179305;
    uint32_t add7186306;
    uint32_t EAX_383_0307;
    uint32_t call7206308;
    uint32_t call7219309;
    uint32_t call7232310;
    uint32_t ld7284312;
    uint32_t add7317313;
    uint32_t EAX_397_0314;
    uint32_t call7337315;
    uint32_t call7350316;
    uint32_t call7363317;
    uint32_t call7376318;
    uint32_t call7389319;
    uint8_t DL_192_0_low320;
    uint32_t EDX_192_0321;
    uint32_t ECX_207_0322;
    uint32_t EAX_405_0323;
    uint32_t ld7417324;
    uint32_t add7418325;
    uint32_t ld7429326;
    uint32_t ld7436327;
    uint32_t ECX_224_0328;
    uint32_t EAX_430_0329;
    uint32_t add7439330;
    uint32_t ECX_225_0331;
    uint32_t EAX_432_0332;
    uint32_t add7444333;
    uint32_t call7460334;
    uint32_t call7473335;
    uint32_t call7486336;
    uint8_t CL_201_0_low337;
    uint32_t ECX_213_0338;
    uint32_t ESI_31_0339;
    uint32_t EAX_413_0340;
    uint32_t ld7529341;
    uint32_t add7554342;
    uint32_t EAX_421_0343;
    uint32_t add7561344;
    uint32_t call7596345;
    uint32_t call7609346;
    uint32_t call7622347;
    uint8_t DL_209_0_low348;
    uint32_t EDX_209_0349;
    uint32_t ECX_227_0350;
    uint32_t EAX_435_0351;
    uint32_t ld7652352;
    uint32_t add7653353;
    uint32_t ld7664354;
    uint32_t add7665355;
    uint32_t ld7676356;
    uint32_t ECX_245_0357;
    uint32_t EAX_463_0358;
    uint32_t add7680359;
    uint32_t ld7690360;
    uint32_t ld7697361;
    uint32_t ECX_247_0362;
    uint32_t EAX_468_0363;
    uint32_t add7700364;
    uint32_t ECX_248_0365;
    uint32_t EAX_470_0366;
    uint32_t add7705367;
    uint32_t call7721368;
    uint32_t call7734369;
    uint32_t call7747370;
    uint8_t CL_221_0_low371;
    uint32_t ECX_233_0372;
    uint32_t ESI_38_0373;
    uint32_t EAX_443_0374;
    uint32_t ld7850_local_unwind375;
    uint32_t ld7856_local_unwind376;
    uint32_t ld7790377;
    uint32_t ld7850_normal378;
    uint32_t ld7856_normal379;
    uint32_t ld7814380;
    uint32_t add7836381;
    uint32_t EAX_454_0382;
    uint32_t add7843383;
    uint32_t call7897384;
    uint32_t call7910385;
    uint32_t call7923386;
    uint8_t DL_228_0_low387;
    uint32_t EDX_228_0388;
    uint32_t ECX_250_0389;
    uint32_t EAX_475_0390;
    uint32_t ld7977_normal391;
    uint32_t ld7983_normal392;
    uint32_t EAX_485_0393;
    uint32_t t57_201_0394;
    uint32_t add7986395;
    uint32_t call8002396;
    uint32_t call8015397;
    uint32_t call8028398;
    uint8_t CL_247_0_low399;
    uint32_t ECX_259_0400;
    uint32_t ESI_47_0401;
    uint32_t EAX_486_0402;
    uint32_t ld8077_normal403;
    uint32_t ld8083_normal404;
    uint32_t t57_204_0405;
    uint32_t EBP_100_0406;
    uint32_t ld8109407;
    uint32_t add8124408;
    uint32_t call8139409;
    uint32_t call8152410;
    uint32_t call8165411;
    uint8_t DL_243_0_low412;
    uint32_t EDX_243_0413;
    uint32_t ECX_268_0414;
    uint32_t EAX_502_0415;
    uint32_t ld8240_normal416;
    uint32_t ld8246_normal417;
    uint32_t ld8218418;
    uint32_t ld8259_normal419;
    uint32_t ld8265_normal420;
    uint32_t EAX_517_0421;
    uint32_t t57_212_0422;
    uint32_t add8268423;
    uint32_t call8283424;
    uint32_t call8296425;
    uint32_t call8309426;
    uint8_t DL_252_0_low427;
    uint32_t EDX_252_0428;
    uint32_t ECX_279_0429;
    uint32_t ESI_52_0430;
    uint32_t EAX_518_0431;
    uint32_t ld8342432;
    uint32_t EAX_521_0433;
    uint32_t call8355434;
    uint32_t add8365435;
    uint32_t ld8378436;
    uint32_t ld8385437;
    uint32_t ECX_297_0438;
    uint32_t EAX_544_0439;
    uint32_t add8386440;
    uint32_t add8387441;
    uint32_t call8392442;
    uint32_t call8405443;
    uint8_t DL_258_0_low444;
    uint32_t EDX_258_0445;
    uint32_t ECX_285_0446;
    uint32_t ESI_54_0447;
    uint32_t EAX_527_0448;
    uint32_t ld8453449;
    uint32_t EAX_535_0450;
    uint32_t call8467451;
    uint32_t add8511452;
    uint32_t add8512453;
    uint32_t call8536454;
    uint32_t call8549455;
    uint8_t DL_270_0_low456;
    uint32_t EDX_270_0457;
    uint32_t ECX_300_0458;
    uint32_t EAX_548_0459;
    uint32_t ld8582460;
    uint32_t EAX_551_0461;
    uint32_t call8595462;
    uint32_t add8606463;
    uint32_t ld8617464;
    uint32_t add8618465;
    uint32_t ld8629466;
    uint32_t ECX_319_0467;
    uint32_t EAX_578_0468;
    uint32_t add8632469;
    uint32_t ld8642470;
    uint32_t ld8649471;
    uint32_t ECX_321_0472;
    uint32_t EAX_583_0473;
    uint32_t add8651474;
    uint32_t call8656475;
    uint32_t call8669476;
    uint8_t DL_276_0_low477;
    uint32_t EDX_276_0478;
    uint32_t ECX_306_0479;
    uint32_t ESI_60_0480;
    uint32_t EAX_557_0481;
    uint32_t ld8804_local_unwind482;
    uint32_t ld8810_local_unwind483;
    uint32_t ld8717484;
    uint32_t EAX_568_0485;
    uint32_t call8731486;
    uint32_t ld8804_normal487;
    uint32_t ld8810_normal488;
    uint32_t ld8769489;
    uint32_t add8796490;
    uint32_t add8797491;
    uint32_t call8840492;
    uint32_t call8853493;
    uint32_t ld8888_normal494;
    uint32_t add8889_normal495;
    uint32_t EAX_590_0496;
    uint32_t EBP_116_0497;
    uint32_t add8896498;
    uint32_t sub8903499;
    uint32_t call8910500;
    uint32_t call8923501;
    uint32_t call8936502;
    uint32_t ld8971_normal503;
    uint32_t EBP_117_0504;
    uint32_t ld8997505;
    uint32_t call9012506;
    uint32_t call9038507;
    uint32_t call9051508;
    uint32_t ld9106_normal509;
    uint32_t ld9084510;
    uint32_t ld9119_normal511;
    uint32_t add9120_normal512;
    uint32_t EAX_619_0513;
    uint32_t EBP_121_0514;
    uint32_t add9127515;
    uint32_t sub9134516;
    uint32_t call9141517;
    uint32_t call9154518;
    uint32_t call9167519;
    uint32_t ld9192520;
    uint32_t ld9209521;
    uint32_t ld9215522;
    uint32_t add9216523;
    uint32_t EAX_630_0524;
    uint32_t call9227525;
    uint32_t EAX_632_0526;
    uint32_t call9248527;
    uint32_t call9262528;
    uint32_t ld9282529;
    uint32_t ld9310530;
    uint32_t EAX_640_0531;
    uint32_t call9329532;
    uint32_t EAX_643_0533;
    uint32_t call9350534;
    uint32_t call9363535;
    uint32_t ld9384536;
    uint32_t ld9401537;
    uint32_t ld9409538;
    uint32_t add9410539;
    uint32_t add9417540;
    uint32_t ld9428541;
    uint32_t EAX_659_0542;
    uint32_t add9431543;
    uint32_t EAX_661_0544;
    uint32_t call9441545;
    uint32_t EAX_663_0546;
    uint32_t call9462547;
    uint32_t call9476548;
    uint32_t ld9496549;
    uint32_t ld9531_local_unwind550;
    uint32_t ld9525551;
    uint32_t EAX_671_0552;
    uint32_t call9544553;
    uint32_t EAX_674_0554;
    uint32_t call9578555;
    uint32_t call9591556;
    uint32_t ld9612557;
    uint32_t ld9645_normal558;
    uint32_t add9646_normal559;
    uint32_t EAX_687_0560;
    uint32_t EAX_688_0561;
    uint32_t call9657562;
    uint32_t EAX_690_0563;
    uint32_t call9678564;
    uint32_t call9692565;
    uint32_t ld9712566;
    uint32_t ld9745_normal567;
    uint32_t EBP_139_0568;
    uint32_t ld9771569;
    uint32_t EAX_705_0570;
    uint32_t call9790571;
    uint32_t EAX_707_0572;
    uint32_t call9811573;
    uint32_t call9825574;
    uint32_t ld9845575;
    uint32_t ld9899_normal576;
    uint32_t ld9877577;
    uint32_t ld9912_normal578;
    uint32_t add9913_normal579;
    uint32_t EAX_721_0580;
    uint32_t EAX_722_0581;
    uint32_t call9924582;
    uint32_t EAX_724_0583;
    uint32_t call9945584;
    uint32_t call9959585;
    uint32_t call998013745586;
    uint32_t ld10045_normal587;
    uint32_t ld10017588;
    uint32_t call10030589;
    uint32_t call10064590;
    uint32_t call10077591;
    uint32_t EDI_15_0592;
    uint32_t ESI_65_0593;
    uint32_t call1011113746594;
    uint32_t ld10189_normal595;
    uint32_t ld10147596;
    uint32_t call10160597;
    uint32_t add10171598;
    uint32_t add10178599;
    uint32_t call10208600;
    uint32_t call10221601;
    uint32_t ld10246602;
    uint32_t ld10305_normal603;
    uint32_t ld10277604;
    uint32_t call10290605;
    uint32_t call10324606;
    uint32_t call10337607;
    uint32_t call1036313747608;
    uint32_t ld10426_normal609;
    uint32_t ld10432_normal610;
    uint32_t ld10400611;
    uint32_t call1040713748612;
    uint32_t ESI_70_0613;
    uint32_t ld10495_normal614;
    uint32_t ld10467615;
    uint32_t call10480616;
    uint32_t call10514617;
    uint32_t call10527618;
    uint32_t call1055313749619;
    uint32_t ld10650_normal620;
    uint32_t ld10658_normal621;
    uint32_t ld10591622;
    uint32_t ld10672_normal623;
    uint32_t ld10621624;
    uint32_t call10634625;
    uint32_t call10691626;
    uint32_t call10704627;
    uint32_t ld10739628;
    uint32_t ld10744629;
    uint32_t ld10749630;
    uint32_t ld10774632;
    uint32_t ld10793633;
    uint32_t ld10848_normal634;
    uint32_t ld10818635;
    uint32_t EAX_805_0636;
    uint32_t call10833637;
    uint32_t call10867638;
    uint32_t call10880639;
    uint32_t ld10962_normal640;
    uint32_t ld10993_normal_normal641;
    uint32_t ld10921642;
    uint32_t call10934643;
    uint32_t call11018644;
    uint32_t call11031645;
    uint32_t call11044646;
    uint32_t call11057647;
    uint32_t ld11092648;
    uint32_t ld11097649;
    uint32_t ld11102650;
    uint32_t ld11127652;
    uint32_t ld11142653;
    uint32_t ld11165654;
    uint32_t ld11170655;
    uint32_t ld11175656;
    uint32_t ld11200658;
    uint32_t add11214659;
    uint32_t EAX_837_0660;
    uint32_t EAX_838_0661;
    uint32_t call11234662;
    uint32_t call11247663;
    uint32_t call11260664;
    uint32_t ld11280665;
    uint32_t ld11304666;
    uint32_t ld11309667;
    uint32_t ld11314668;
    uint32_t ld11338670;
    uint32_t add11345671;
    uint32_t EAX_850_0672;
    uint32_t call11365673;
    uint32_t call11378674;
    uint32_t call11391675;
    uint32_t call11404676;
    uint32_t call11417677;
    uint32_t ld11439678;
    uint32_t call11444679;
    uint32_t and11463680;
    uint32_t call11482681;
    void* memptr11501682;
    double call1151113754683;
    double x87_narrow684;
    uint64_t v685;
    void* memptr11533686;
    double call1154313755687;
    double x87_narrow11556688;
    uint64_t v689;
    uint32_t ld11567690;
    uint32_t add11569691;
    uint32_t ld11575692;
    uint32_t EDI_24_0693;
    uint32_t ESI_82_0694;
    uint32_t add11584695;
    uint32_t ld11590696;
    uint32_t EDI_26_0697;
    uint32_t ESI_85_0698;
    uint32_t call11605699;
    uint32_t call11618700;
    uint32_t ld11635701;
    uint32_t call11653702;
    uint32_t call11666703;
    uint32_t ld11708_normal704;
    uint32_t ld11730_normal705;
    uint32_t ld11735_normal706;
    uint32_t ld11740_normal707;
    uint32_t ld11701709;
    uint32_t add11767711;
    uint32_t ESI_87_062;
    uint32_t EAX_884_0712;
    uint32_t call11787713;
    uint32_t call11800714;
    uint32_t call11813715;
    uint32_t ld11847716;
    uint32_t ld11852717;
    uint32_t ld11857718;
    uint32_t ld11899_normal720;
    uint32_t ld11921_normal721;
    uint32_t ld11926_normal722;
    uint32_t ld11931_normal723;
    uint32_t ld11892725;
    uint32_t add11958727;
    uint32_t ESI_89_064;
    uint32_t EAX_896_0728;
    uint32_t call11978729;
    uint32_t call11991730;
    uint32_t call12004731;
    uint32_t ld12043_normal732;
    uint32_t ld12055_normal733;
    uint32_t ld12059_normal734;
    uint32_t ld12065_normal735;
    uint32_t ld12070_normal736;
    uint32_t ld12081_normal737;
    uint32_t ld12037738;
    uint32_t add12095739;
    uint32_t ld12106740;
    uint32_t ESI_92_066;
    uint32_t EAX_913_0741;
    uint32_t call12121742;
    uint32_t call12134743;
    uint32_t call12147744;
    uint32_t ld12171745;
    uint32_t ld12175746;
    uint64_t zext1217668;
    uint32_t ld12179747;
    uint64_t zext1218270;
    uint32_t ld12190748;
    uint32_t ld12223_normal749;
    uint32_t ld12235_normal750;
    uint32_t ld12239_normal751;
    uint64_t zext12241_normal72;
    uint32_t ld12244_normal752;
    uint64_t zext12247_normal74;
    uint32_t ld12255_normal753;
    uint32_t ld12211754;
    uint32_t add12269755;
    uint32_t ld12280756;
    uint32_t ESI_95_076;
    uint32_t EAX_933_0757;
    uint32_t call12295758;
    uint32_t call12308759;
    uint32_t call12321760;
    uint32_t ld12337761;
    uint32_t ld12341762;
    uint64_t zext1234278;
    uint32_t ld12345763;
    uint64_t zext1234980;
    uint32_t ld12393_normal764;
    uint32_t ld12405_normal765;
    uint32_t ld12409_normal766;
    uint64_t zext12411_normal82;
    uint32_t ld12414_normal767;
    uint64_t zext12418_normal84;
    uint32_t ld12427_normal_normal768;
    uint32_t ld12433_normal_normal769;
    uint32_t ld12367770;
    uint32_t add12454771;
    uint32_t EAX_954_0772;
    uint32_t call12474773;
    uint32_t call12487774;
    uint32_t call12500775;
    uint32_t ld12527776;
    uint32_t ld12532777;
    uint32_t ld12537778;
    uint32_t ld12591_normal780;
    uint32_t ld12613_normal781;
    uint32_t ld12618_normal782;
    uint32_t ld12623_normal783;
    uint32_t ld12648_normal_normal785;
    uint32_t ld12571786;
    uint32_t add12669787;
    uint32_t EAX_973_0788;
    uint32_t call12689789;
    uint32_t call12702790;
    uint32_t call12713791;
    uint32_t call12723792;
    uint32_t call12735793;
    uint32_t ld12775794;
    uint32_t add12786795;
    uint32_t ld12801796;
    uint32_t ld12824_normal797;
    uint32_t ld12866798;
    uint32_t ld12888799;
    uint32_t ld12893800;
    uint32_t ld12898801;
    uint32_t ld12934_normal803;
    uint32_t ld12985804;
    uint32_t EBP_201_0806;
    uint32_t ESP_912_0807;
    uint32_t ld13027808;
    uint32_t add13035809;
    uint32_t sub13037810;
    uint32_t add13041811;
    uint32_t call1305413764812;
    uint32_t ld3636813;
    uint32_t ld12824814;
    uint32_t add6437815;
    uint32_t ld7977816;
    uint32_t ld7983817;
    uint32_t ld8259818;
    uint32_t ld8265819;
    uint32_t ld8888820;
    uint32_t add8889821;
    uint32_t ld9119822;
    uint32_t add9120823;
    uint32_t ld9645824;
    uint32_t add9646825;
    uint32_t ld9912826;
    uint32_t add9913827;
    uint32_t ld10045828;
    uint32_t ld10189829;
    uint32_t ld10305830;
    uint32_t ld10495831;
    uint32_t ld10672832;
    uint32_t ld10848833;
    uint32_t ld10993_nested834;
    uint32_t ld10962835;
    uint32_t ld10993_normal836;
    uint32_t ld10993837;
    uint32_t ld4188838;
    uint32_t ld4333839;
    uint32_t ld5553840;
    uint32_t ld5824841;
    uint32_t ld8077842;
    uint32_t ld8083843;
    uint32_t ld8971844;
    uint32_t ld9745845;
    uint32_t ld10426846;
    uint32_t ld11735847;
    uint32_t ld11740848;
    uint32_t ld11926850;
    uint32_t ld11931851;
    uint32_t ld12059853;
    uint32_t ld12070854;
    uint32_t ld12217855;
    uint32_t ld12239856;
    uint32_t ld12244857;
    uint32_t ld12433_nested858;
    uint32_t ld12374859;
    uint32_t ld12409860;
    uint32_t ld12414861;
    uint32_t ld12433_normal862;
    uint32_t ld12433863;
    uint32_t ld12648_nested864;
    uint32_t ld12618865;
    uint32_t ld12623866;
    uint32_t ld12648_normal868;
    uint32_t ld12648869;
    uint32_t ld12960870;
    uint32_t ld13080871;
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
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7128U);
    call86 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7128U));
    frame0.var_m14 = 0;
    frame0.var_m54 = 0xFFF;
    frame0.var_m18 = (uint32_t)(uintptr_t)(&frame0.var_m8);
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call356987 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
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
seh_cleanup921:
            goto seh_cleanup922;
seh_cleanup922:
            ld3636813 = frame0.var_m8;
            if (((unsigned)frame0.var_m20 != 0)) {
                goto seh_cleanup923;
            } else {
                goto seh_cleanup925;
            }
seh_cleanup923:
            goto seh_cleanup924;
seh_cleanup924:
            goto seh_cleanup_done926;
seh_cleanup925:
            frame0.var_m8 = (ld3636813 + 1);
            goto seh_cleanup924;
seh_cleanup_done926:;
        }
    }
L_bb_6_normal:
    ld3636_normal88 = frame0.var_m8;
    if (((unsigned)frame0.var_m20 != 0)) {
        goto L_bb_3_finally_after;
    } else {
        goto L_bb_7_normal;
    }
L_bb_7_normal:
    frame0.var_m8 = (ld3636_normal88 + 1);
    goto L_bb_3_finally_after;
L_bb_3_finally_after:
    ld361189 = frame0.var_m8;
    goto L_bb_4;
L_bb_4:
    if (((unsigned)ld361189 == 2)) {
        goto L_bb_9;
    } else {
        goto L_bb_5;
    }
L_bb_5:
    *(uint32_t *)((char*)&frame0 + 36) = ld361189;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call362290 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_10;
L_bb_9:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call365491 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_10;
L_bb_10:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7174U);
    call366792 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7174U));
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
    } __except ((int32_t)sub_4014B0_seh_filter_4199829((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_13;
    }
L_bb_13:
    add370093 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_18_094 = add370093;
    goto L_bb_15;
L_seh_try_end_1_1:
    __try {
        EAX_18_094 = 1;
        goto L_bb_15;
    } __except ((int32_t)sub_4014B0_seh_filter_4199829((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_13;
    }
L_bb_15:
    if (((unsigned)EAX_18_094 == 1)) {
        goto L_bb_17;
    } else {
        goto L_bb_16;
    }
L_bb_16:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_18_094;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call372095 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_18;
L_bb_17:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call373396 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_18;
L_bb_18:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7184U);
    call374697 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7184U));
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
        ld378098 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld378599 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld3790100 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld378098, ld378599, (const uintptr_t *)(uintptr_t)(ld3790100));
        goto L_bb_19_seh_cont;
L_bb_19_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_20;
    } __except ((int32_t)sub_4014B0_seh_filter_4199949((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_22;
    }
L_bb_20:
    ld3813102 = frame0.var_m8;
    EAX_28_0104 = ld3813102;
    goto L_bb_23;
L_bb_22:
    sub3827103 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_28_0104 = sub3827103;
    goto L_bb_23;
L_bb_23:
    if (((unsigned)EAX_28_0104 == (unsigned)-1)) {
        goto L_bb_25;
    } else {
        goto L_bb_24;
    }
L_bb_24:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_28_0104;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call3847105 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_26;
L_bb_25:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call3860106 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_26;
L_bb_26:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7194U);
    call3873107 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7194U));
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
        ld3907108 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld3912109 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld3917110 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld3907108, ld3912109, (const uintptr_t *)(uintptr_t)(ld3917110));
        goto L_bb_27_seh_cont;
L_bb_27_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_28;
    } __except ((int32_t)sub_4014B0_seh_filter_4200069((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_30;
    }
L_bb_28:
    ld3942112 = frame0.var_m8;
    EAX_38_0114 = ld3942112;
    goto L_bb_31;
L_bb_30:
    add3956113 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_38_0114 = add3956113;
    goto L_bb_31;
L_bb_31:
    if (((unsigned)EAX_38_0114 == 2)) {
        goto L_bb_33;
    } else {
        goto L_bb_32;
    }
L_bb_32:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_38_0114;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call3976115 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_34;
L_bb_33:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call3989116 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_34;
L_bb_34:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71A4U);
    call4002117 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71A4U));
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
        ld4026118 = *((uint32_t volatile*)(&frame0.var_m14));
        ld4030119 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4026118))));
        add4031120 = ld4030119 + 1;
        frame0.var_m8 = add4031120;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_4_1;
    } __except ((int32_t)sub_4014B0_seh_filter_4200171((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_37;
    }
L_bb_37:
    add4050121 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_49_0122 = add4050121;
    goto L_bb_39;
L_seh_try_end_4_1:
    __try {
        EAX_49_0122 = add4031120;
        goto L_bb_39;
    } __except ((int32_t)sub_4014B0_seh_filter_4200171((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_37;
    }
L_bb_39:
    if (((unsigned)EAX_49_0122 == 2)) {
        goto L_bb_41;
    } else {
        goto L_bb_40;
    }
L_bb_40:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_49_0122;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4070123 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_42;
L_bb_41:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4083124 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_42;
L_bb_42:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71B4U);
    call4096125 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71B4U));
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
            ld4134126 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld4139127 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld4144128 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld4134126, ld4139127, (const uintptr_t *)(uintptr_t)(ld4144128));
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
seh_cleanup928:
                goto seh_cleanup929;
seh_cleanup929:
                ld4188838 = frame0.var_m8;
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup930;
                } else {
                    goto seh_cleanup932;
                }
seh_cleanup930:
                goto seh_cleanup931;
seh_cleanup931:
                goto seh_cleanup_done933;
seh_cleanup932:
                frame0.var_m8 = (ld4188838 + 1);
                goto seh_cleanup931;
seh_cleanup_done933:;
            }
        }
L_bb_47_normal:
        ld4188_normal130 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4194_normal131 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld4194_normal131 == 0)) {
            goto L_bb_45_finally_after;
        } else {
            goto L_bb_48_normal;
        }
L_bb_48_normal:
        frame0.var_m8 = (ld4188_normal130 + 1);
        goto L_bb_45_finally_after;
L_bb_45_finally_after:
        ld4182132 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_46;
L_bb_46:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_5_1;
    } __except ((int32_t)sub_4014B0_seh_filter_4200330((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_51;
    }
L_bb_51:
    sel133 = ((unsigned)frame0.var_m8 == 2) ? 3 : frame0.var_m8;
    frame0.var_m8 = sel133;
    EAX_63_0134 = sel133;
    goto L_bb_53;
L_seh_try_end_5_1:
    __try {
        EAX_63_0134 = ld4182132;
        goto L_bb_53;
    } __except ((int32_t)sub_4014B0_seh_filter_4200330((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_51;
    }
L_bb_53:
    if (((unsigned)EAX_63_0134 == 3)) {
        goto L_bb_55;
    } else {
        goto L_bb_54;
    }
L_bb_54:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_63_0134;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4244135 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_56;
L_bb_55:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4257136 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_56;
L_bb_56:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71C4U);
    call4270137 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71C4U));
    frame0.var_m8 = 0;
    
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
            frame0.var_m28 = 1;
            frame0.var_m8 = 1;
            ld4298138 = *((uint32_t volatile*)(&frame0.var_m14));
            ld4302139 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4298138))));
            frame0.var_m8 = (ld4302139 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_59;
L_bb_59:
            frame0.var_m28 = 0;
            neverd_seh_normal = 1;
            goto L_bb_61_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup935:
                goto seh_cleanup936;
seh_cleanup936:
                ld4333839 = frame0.var_m8;
                if (((unsigned)frame0.var_m28 == 0)) {
                    goto seh_cleanup937;
                } else {
                    goto seh_cleanup939;
                }
seh_cleanup937:
                goto seh_cleanup938;
seh_cleanup938:
                goto seh_cleanup_done940;
seh_cleanup939:
                frame0.var_m8 = (ld4333839 + 1);
                goto seh_cleanup938;
seh_cleanup_done940:;
            }
        }
L_bb_61_normal:
        ld4333_normal140 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4339_normal141 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld4339_normal141 == 0)) {
            goto L_bb_59_finally_after;
        } else {
            goto L_bb_62_normal;
        }
L_bb_62_normal:
        frame0.var_m8 = (ld4333_normal140 + 1);
        goto L_bb_59_finally_after;
L_bb_59_finally_after:
        ld4327142 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_60;
L_bb_60:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_seh_try_end_7_1;
    } __except ((int32_t)sub_4014B0_seh_filter_4200491((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_65;
    }
L_bb_65:
    sel4371143 = ((unsigned)frame0.var_m8 == 2) ? 3 : frame0.var_m8;
    frame0.var_m8 = sel4371143;
    EAX_79_0144 = sel4371143;
    goto L_bb_67;
L_seh_try_end_7_1:
    __try {
        EAX_79_0144 = ld4327142;
        goto L_bb_67;
    } __except ((int32_t)sub_4014B0_seh_filter_4200491((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_65;
    }
L_bb_67:
    if (((unsigned)EAX_79_0144 == 3)) {
        goto L_bb_69;
    } else {
        goto L_bb_68;
    }
L_bb_68:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_79_0144;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4391145 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_70;
L_bb_69:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4404146 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_70;
L_bb_70:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71D4U);
    call4417147 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71D4U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_71;
L_bb_71:
    __try {
        frame0.var_m8 = 1;
        *(uint32_t*)((char*)&frame0 + 36) = -1073741819;
        sub_4013E0(-1073741819);
        goto L_bb_71_seh_cont;
L_bb_71_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_72;
    } __except ((int32_t)sub_4014B0_seh_filter_4200617((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_74;
    }
L_bb_72:
    ld4455149 = frame0.var_m8;
    EAX_92_0151 = ld4455149;
    goto L_bb_75;
L_bb_74:
    add4487150 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_92_0151 = add4487150;
    goto L_bb_75;
L_bb_75:
    if (((unsigned)EAX_92_0151 == 2)) {
        goto L_bb_77;
    } else {
        goto L_bb_76;
    }
L_bb_76:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_92_0151;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4507152 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_78;
L_bb_77:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4520153 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_78;
L_bb_78:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71E4U);
    call4533154 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71E4U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_79;
L_bb_79:
    __try {
        frame0.var_m8 = 1;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = (uint32_t)(uintptr_t)(&frame0.var_m8);
        sub_401400((uint32_t)(uintptr_t)(&frame0.var_m8), 0, 0);
        goto L_bb_79_seh_cont;
L_bb_79_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_80;
    } __except ((int32_t)sub_4014B0_seh_filter_4200754((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_82;
    }
L_bb_80:
    ld4583156 = frame0.var_m8;
    EAX_106_0158 = ld4583156;
    goto L_bb_83;
L_bb_82:
    add4616157 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_106_0158 = add4616157;
    goto L_bb_83;
L_bb_83:
    if (((unsigned)EAX_106_0158 == 2)) {
        goto L_bb_85;
    } else {
        goto L_bb_84;
    }
L_bb_84:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_106_0158;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4636159 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_86;
L_bb_85:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4649160 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_86;
L_bb_86:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71F4U);
    call4662161 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71F4U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_87;
L_bb_87:
    __try {
        *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(&frame0.var_m8);
        *(uint32_t*)((char*)&frame0 + 32) = -1073741819;
        sub_4010C0(-1073741819, (uint32_t)(uintptr_t)(&frame0.var_m8));
        goto L_bb_87_seh_cont;
L_bb_87_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_88;
    } __except ((int32_t)sub_4014B0_seh_filter_4200885((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_90;
    }
L_bb_88:
    ld4707163 = frame0.var_m8;
    EAX_120_0165 = ld4707163;
    goto L_bb_91;
L_bb_90:
    sub4739164 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_120_0165 = sub4739164;
    goto L_bb_91;
L_bb_91:
    if (((unsigned)EAX_120_0165 == 0x62)) {
        goto L_bb_93;
    } else {
        goto L_bb_92;
    }
L_bb_92:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_120_0165;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4759166 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_94;
L_bb_93:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4772167 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_94;
L_bb_94:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7204U);
    call4785168 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7204U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_95;
L_bb_95:
    __try {
        *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(&frame0.var_m8);
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = (uint32_t)(uintptr_t)(&frame0.var_m8);
        sub_401130((uint32_t)(uintptr_t)(&frame0.var_m8), 0, (uint32_t)(uintptr_t)(&frame0.var_m8));
        goto L_bb_95_seh_cont;
L_bb_95_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_96;
    } __except ((int32_t)sub_4014B0_seh_filter_4201014((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_98;
    }
L_bb_96:
    ld4838170 = frame0.var_m8;
    EAX_134_0172 = ld4838170;
    goto L_bb_99;
L_bb_98:
    sub4871171 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_134_0172 = sub4871171;
    goto L_bb_99;
L_bb_99:
    if (((unsigned)EAX_134_0172 == 0x62)) {
        goto L_bb_101;
    } else {
        goto L_bb_100;
    }
L_bb_100:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_134_0172;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4891173 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_102;
L_bb_101:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4904174 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_102;
L_bb_102:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U);
    call4917175 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_103;
L_bb_103:
    __try {
        *(uint32_t*)((char*)&frame0 + 36) = -1073741819;
        sub_4013E0(-1073741819);
        goto L_bb_103_seh_cont;
L_bb_103_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_104;
    } __except ((int32_t)sub_4014B0_seh_filter_4201144((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_106;
    }
L_bb_104:
    ld4951177 = frame0.var_m8;
    EAX_158_0185 = ld4951177;
    goto L_bb_115;
L_bb_106:
    frame0.var_m8 += 1;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_107;
L_bb_107:
    __try {
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        sub_4013E0(0);
        goto L_bb_107_seh_cont;
L_bb_107_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_108;
    } __except ((int32_t)sub_4014B0_seh_filter_4201203((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_110;
    }
L_bb_108:
    ld5012179 = frame0.var_m8;
    EAX_157_0184 = ld5012179;
    goto L_bb_114;
L_bb_110:
    ld5046180 = frame0.var_m8;
    if (((unsigned)ld5046180 == 1)) {
        goto L_bb_112;
    } else {
        goto L_bb_111;
    }
L_bb_111:
    *(uint32_t *)((char*)&frame0 + 36) = ld5046180;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5060181 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_113;
L_bb_112:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U);
    call5073182 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U));
    goto L_bb_113;
L_bb_113:
    add5089183 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_157_0184 = add5089183;
    goto L_bb_114;
L_bb_114:
    EAX_158_0185 = EAX_157_0184;
    goto L_bb_115;
L_bb_115:
    if (((unsigned)EAX_158_0185 == 2)) {
        goto L_bb_117;
    } else {
        goto L_bb_116;
    }
L_bb_116:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_158_0185;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5109186 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_118;
L_bb_117:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5122187 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_118;
L_bb_118:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7234U);
    call5135188 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7234U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_119;
L_bb_119:
    __try {
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = (uint32_t)(uintptr_t)(&frame0.var_m8);
        sub_401400((uint32_t)(uintptr_t)(&frame0.var_m8), 0, 0);
        goto L_bb_119_seh_cont;
L_bb_119_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_120;
    } __except ((int32_t)sub_4014B0_seh_filter_4201376((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_122;
    }
L_bb_120:
    ld5181190 = frame0.var_m8;
    EAX_183_0198 = ld5181190;
    goto L_bb_131;
L_bb_122:
    frame0.var_m8 += 1;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_123;
L_bb_123:
    __try {
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        sub_4013E0(0);
        goto L_bb_123_seh_cont;
L_bb_123_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_124;
    } __except ((int32_t)sub_4014B0_seh_filter_4201435((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_126;
    }
L_bb_124:
    ld5242192 = frame0.var_m8;
    EAX_182_0197 = ld5242192;
    goto L_bb_130;
L_bb_126:
    ld5275193 = frame0.var_m8;
    if (((unsigned)ld5275193 == 1)) {
        goto L_bb_128;
    } else {
        goto L_bb_127;
    }
L_bb_127:
    *(uint32_t *)((char*)&frame0 + 36) = ld5275193;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5289194 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_129;
L_bb_128:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U);
    call5302195 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U));
    goto L_bb_129;
L_bb_129:
    add5318196 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_182_0197 = add5318196;
    goto L_bb_130;
L_bb_130:
    EAX_183_0198 = EAX_182_0197;
    goto L_bb_131;
L_bb_131:
    if (((unsigned)EAX_183_0198 == 2)) {
        goto L_bb_133;
    } else {
        goto L_bb_132;
    }
L_bb_132:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_183_0198;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5338199 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_134;
L_bb_133:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5351200 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_134;
L_bb_134:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7244U);
    call5364201 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7244U));
    frame0.var_m8 = 0;
    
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
            *(uint32_t*)((char*)&frame0 + 36) = -1073741819;
            sub_4013E0(-1073741819);
            goto L_bb_136_seh_cont;
L_bb_136_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_137;
        } __except ((int32_t)sub_4014B0_seh_filter_4201639((void *)GetExceptionInformation(), &frame0)) {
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
            frame0.var_m8 += 1;
        }
    }
L_bb_144_normal:
    frame0.var_m8 += 1;
    goto L_bb_138_finally_after;
L_bb_138_finally_after:
    ld5407203 = frame0.var_m8;
    EAX_191_0204 = ld5407203;
    goto L_bb_139;
L_bb_139:
    if (((unsigned)EAX_191_0204 == 2)) {
        goto L_bb_145;
    } else {
        goto L_bb_140;
    }
L_bb_140:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_191_0204;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5422205 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_146;
L_bb_142:
    neverd_seh_normal = 0;
    __try {
        ld5465206 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5465206 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_144_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_144_local_unwind:
    frame0.var_m8 += 1;
    goto L_bb_143;
L_bb_143:
    ld5489207 = frame0.var_m8;
    EAX_191_0204 = ld5489207;
    goto L_bb_139;
L_bb_145:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5506208 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_146;
L_bb_146:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7254U);
    call5519209 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7254U));
    frame0.var_m8 = 0;
    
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
            frame0.var_m8 = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_150_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup943:
                goto seh_cleanup944;
seh_cleanup944:
                ld5553840 = frame0.var_m8;
                goto seh_cleanup945;
seh_cleanup945:
                frame0.var_m8 = (ld5553840 + 1);
                EBP_51_0211 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5553_normal210 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_151_normal;
L_bb_151_normal:
        frame0.var_m8 = (ld5553_normal210 + 1);
        EBP_51_0211 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_152;
L_bb_152:
        sub5562212 = (EBP_51_0211 + -116) - 4;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_155_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_155_local_unwind:
    frame0.var_m8 += 1;
    goto L_bb_153;
L_bb_153:
    ld5580213 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0211 + 0x6C))));
    if (((unsigned)ld5580213 == 3)) {
        goto L_bb_156;
    } else {
        goto L_bb_154;
    }
L_bb_154:
    *(uint32_t *)((void*)sub5562212) = ld5580213;
    *(uint32_t *)((void*)(sub5562212 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5594214 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_157;
L_bb_156:
    *(uint32_t *)((void*)sub5562212) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5620215 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_157;
L_bb_157:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7264U);
    call5633216 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7264U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0211 + 0x6C)))) = 0;
    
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
                *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_51_0211 + 0x6C))) = 1;
                *(uint32_t*)((char*)&frame0 + 36) = -1073741675;
                sub_4013E0(-1073741675);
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
                frame0.var_m8 += 1;
            }
        }
L_bb_169_normal:
        neverd_seh_normal = 0;
        ld5752_normal218 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5752_normal218 + 1);
        neverd_seh_normal = 1;
        goto L_bb_163;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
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
            frame0.var_m8 += 1;
        }
    }
L_bb_170_normal:
    frame0.var_m8 += 1;
    goto L_bb_164_finally_after;
L_bb_164_finally_after:
    ld5692219 = frame0.var_m8;
    if (((unsigned)ld5692219 == 4)) {
        goto L_bb_171;
    } else {
        goto L_bb_165;
    }
L_bb_165:
    *(uint32_t *)((char*)&frame0 + 36) = ld5692219;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5705220 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_172;
L_bb_167:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld5722221 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld5722221 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_169_local_unwind;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 1;
            }
        }
L_bb_169_local_unwind:
        neverd_seh_normal = 0;
        ld5752_local_unwind222 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5752_local_unwind222 + 1);
        goto L_bb_168;
L_bb_168:
        ld5746223 = *((uint32_t volatile*)(&frame0.var_m8));
        neverd_seh_normal = 1;
        goto L_bb_163;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_171:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5776224 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_172;
L_bb_172:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7274U);
    call5789225 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7274U));
    frame0.var_m8 = 0;
    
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
            frame0.var_m8 = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_176_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup950:
                goto seh_cleanup951;
seh_cleanup951:
                ld5824841 = frame0.var_m8;
                goto seh_cleanup952;
seh_cleanup952:
                frame0.var_m8 = (ld5824841 + 1);
                EBP_57_0227 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5824_normal226 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_177_normal;
L_bb_177_normal:
        frame0.var_m8 = (ld5824_normal226 + 1);
        EBP_57_0227 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_178;
L_bb_178:
        add5832228 = EBP_57_0227 + -116;
        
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
            frame0.var_m8 += 1;
        }
    }
L_bb_183_normal:
    frame0.var_m8 += 1;
    goto L_bb_180_finally_after;
L_bb_180_finally_after:
    ld5847229 = *(uint32_t *)((void*)(EBP_57_0227 + 0x6C));
    goto L_bb_181;
L_bb_181:
    if (((unsigned)ld5847229 == 3)) {
        goto L_bb_184;
    } else {
        goto L_bb_182;
    }
L_bb_182:
    sub5854230 = add5832228 - 4;
    *(uint32_t *)((void*)sub5854230) = ld5847229;
    *(uint32_t *)((void*)(sub5854230 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5861231 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_185;
L_bb_184:
    *(uint32_t *)((void*)(add5832228 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5887232 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_185;
L_bb_185:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7284U);
    call5900233 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7284U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_186;
L_bb_186:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))) = 1;
        add5921234 = EBP_57_0227 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 36) = add5921234;
        *(uint32_t*)((char*)&frame0 + 32) = -1073741819;
        sub_401240(-1073741819, add5921234);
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
            frame0.var_m8 += 1;
        }
    }
L_bb_190_normal:
    frame0.var_m8 += 1;
    goto L_bb_187_finally_after;
L_bb_187_finally_after:
    ld5959236 = *(uint32_t *)((void*)(EBP_57_0227 + 0x6C));
    goto L_bb_188;
L_bb_188:
    if (((unsigned)ld5959236 == 4)) {
        goto L_bb_191;
    } else {
        goto L_bb_189;
    }
L_bb_189:
    *(uint32_t *)((char*)&frame0 + 36) = ld5959236;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5972237 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_192;
L_bb_191:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5998238 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_192;
L_bb_192:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7294U);
    call6011239 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7294U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_193;
L_bb_193:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))) = 1;
        add6032240 = EBP_57_0227 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 36) = add6032240;
        sub_401430(add6032240);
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
            frame0.var_m8 += 1;
        }
    }
L_bb_195_normal:
    frame0.var_m8 += 1;
    goto L_bb_193_finally_after;
L_bb_193_finally_after:
    ld6067242 = *(uint32_t *)((void*)(EBP_57_0227 + 0x6C));
    if (((unsigned)ld6067242 == 5)) {
        goto L_bb_196;
    } else {
        goto L_bb_194;
    }
L_bb_194:
    *(uint32_t *)((char*)&frame0 + 36) = ld6067242;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6080243 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_197;
L_bb_196:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6112244 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_197;
L_bb_197:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72A4U);
    call6125245 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72A4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = 0;
    add6140246 = EBP_57_0227 + -104;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = add6140246;
    call6158247 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6140246), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_198;
L_bb_198:
    if (((unsigned)call6158247 == 0)) {
        goto L_bb_794;
    } else {
        goto L_bb_199;
    }
L_bb_199:
    add6182248 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = add6182248;
    if (((unsigned)add6182248 == 2)) {
        goto L_bb_201;
    } else {
        goto L_bb_200;
    }
L_bb_200:
    *(uint32_t *)((char*)&frame0 + 36) = add6182248;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6201249 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_202;
L_bb_201:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6214250 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_202;
L_bb_202:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72B4U);
    call6227251 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72B4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = 0;
    add6242252 = EBP_57_0227 + -104;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = add6242252;
    call6260253 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6242252), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_203;
L_bb_203:
    if (((unsigned)call6260253 == 0)) {
        goto L_bb_795;
    } else {
        goto L_bb_204;
    }
L_bb_204:
    add6284254 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = add6284254;
    if (((unsigned)add6284254 == 3)) {
        goto L_bb_206;
    } else {
        goto L_bb_205;
    }
L_bb_205:
    *(uint32_t *)((char*)&frame0 + 36) = add6284254;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6303255 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_207;
L_bb_206:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6316256 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_207;
L_bb_207:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72C4U);
    call6329257 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72C4U));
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
        add6346258 = EBP_57_0227 + -104;
        *(uint32_t*)((char*)&frame0 + 36) = 0x1D;
        *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(void*)_seh_longjmp_unwind;
        frame0.var_mF4 = 2;
        frame0.var_mF8 = add6346258;
        __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6346258), 2, (uint32_t)(void*)_seh_longjmp_unwind, 0x1D);
        goto L_bb_208;
L_bb_208:
        ld6380260 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))) = (ld6380260 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_210_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup957:
            goto seh_cleanup958;
seh_cleanup958:
            add6437815 = frame0.var_m8 + 1;
            frame0.var_m8 += 1;
            if (((unsigned)add6437815 == 2)) {
                goto seh_cleanup959;
            } else {
                goto seh_cleanup960;
            }
seh_cleanup959:
            frame0.var_m8 = 3;
            *(uint32_t *)((char*)&frame0 + 36) = 1;
            *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
            __builtin_unreachable();
seh_cleanup960:
            goto seh_cleanup_done961;
seh_cleanup_done961:;
        }
    }
L_bb_210_normal:
    add6437_normal261 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    if (((unsigned)add6437_normal261 == 2)) {
        goto L_bb_800_normal;
    } else {
        goto L_bb_208_finally_after;
    }
L_bb_800_normal:
    frame0.var_m8 = 3;
    *(uint32_t *)((char*)&frame0 + 36) = 1;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
    __builtin_unreachable();
L_bb_208_finally_after:
    ld6401262 = *(uint32_t *)((void*)(EBP_57_0227 + 0x6C));
    if (((unsigned)ld6401262 == 5)) {
        goto L_bb_212;
    } else {
        goto L_bb_209;
    }
L_bb_209:
    *(uint32_t *)((char*)&frame0 + 36) = ld6401262;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6414263 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_213;
L_bb_212:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6453264 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_213;
L_bb_213:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72D4U);
    call6466265 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72D4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = 0;
    add6481266 = EBP_57_0227 + -104;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = add6481266;
    call6499267 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6481266), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_214;
L_bb_214:
    if (((unsigned)call6499267 == 0)) {
        goto L_bb_801;
    } else {
        goto L_bb_217;
    }
L_bb_216:
    add6523268 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_311_0270 = add6523268;
    goto L_bb_218;
L_bb_217:
    add6535269 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = add6535269;
    EAX_311_0270 = add6535269;
    goto L_bb_218;
L_bb_218:
    if (((unsigned)EAX_311_0270 == 3)) {
        goto L_bb_220;
    } else {
        goto L_bb_219;
    }
L_bb_219:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_311_0270;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6555271 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_221;
L_bb_220:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6568272 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_221;
L_bb_221:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72E4U);
    call6581273 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72E4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call6613274 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_222;
L_bb_222:
    if (((unsigned)call6613274 != 0)) {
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
                    ld6632275 = *((uint32_t volatile*)(&frame0.var_m8));
                    frame0.var_m8 = (ld6632275 + 1);
                    *(uint32_t*)((char*)&frame0 + 36) = call6613274;
                    *(uint32_t*)((char*)&frame0 + 32) = call6613274;
                    frame0.var_mF4 = call6613274;
                    frame0.var_mF8 = -1073741675;
                    ld6660276 = *((uint32_t volatile*)(&frame0.var_mF4));
                    ld6665277 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
                    ld6670278 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
                    RaiseException(-1073741675, ld6660276, ld6665277, (const uintptr_t *)(uintptr_t)(ld6670278));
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
                        frame0.var_m8 += 1;
                    }
                }
L_bb_231_normal:
                neverd_seh_normal = 0;
                ld6715_normal280 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld6715_normal280 + 1);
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
                    ld12960870 = frame0.var_m8;
                    frame0.var_m8 = (ld12960870 + 1);
                    *(uint32_t *)((char*)&frame0 + 36) = 1;
                    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_806_normal:
            neverd_seh_normal = 0;
            ld12960_normal281 = *((uint32_t volatile*)(&frame0.var_m8));
            goto L_bb_807_normal;
L_bb_807_normal:
            frame0.var_m8 = (ld12960_normal281 + 1);
            *(uint32_t*)((char*)&frame0 + 36) = 1;
            *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
            __builtin_unreachable();
L_bb_807_normal_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 1;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_234;
    }
L_bb_234:
    add6742282 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_330_0284 = add6742282;
    goto L_bb_236;
L_bb_235:
    add6754283 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_330_0284 = add6754283;
    goto L_bb_236;
L_bb_236:
    if (((unsigned)EAX_330_0284 == 5)) {
        goto L_bb_238;
    } else {
        goto L_bb_237;
    }
L_bb_237:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_330_0284;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6774285 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_239;
L_bb_238:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6787286 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_239;
L_bb_239:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72F4U);
    call6800287 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72F4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call6832288 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_240;
L_bb_240:
    if (((unsigned)call6832288 == 0)) {
        goto L_bb_808;
    } else {
        goto L_bb_245;
    }
L_bb_244:
    add6882289 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_349_0291 = add6882289;
    goto L_bb_246;
L_bb_245:
    add6894290 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_349_0291 = add6894290;
    goto L_bb_246;
L_bb_246:
    if (((unsigned)EAX_349_0291 == 7)) {
        goto L_bb_248;
    } else {
        goto L_bb_247;
    }
L_bb_247:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_349_0291;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6914292 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_249;
L_bb_248:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6927293 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_249;
L_bb_249:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7304U);
    call6940294 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7304U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call6972295 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_250;
L_bb_250:
    if (((unsigned)call6972295 == 0)) {
        goto L_bb_812;
    } else {
        goto L_bb_255;
    }
L_bb_254:
    add7022296 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_365_0298 = add7022296;
    goto L_bb_256;
L_bb_255:
    add7034297 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_365_0298 = add7034297;
    goto L_bb_256;
L_bb_256:
    if (((unsigned)EAX_365_0298 == 8)) {
        goto L_bb_258;
    } else {
        goto L_bb_257;
    }
L_bb_257:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_365_0298;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7054299 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_259;
L_bb_258:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7067300 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_259;
L_bb_259:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7314U);
    call7080301 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7314U));
    frame0.var_m8 = 0;
    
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
            ld7100302 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld7100302 + 1);
            *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(&frame0.var_m8);
            sub_4012E0((uint32_t)(uintptr_t)(&frame0.var_m8));
            goto L_bb_261_seh_cont;
L_bb_261_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_265;
        } __except ((int32_t)sub_4014B0_seh_filter_4203351((void *)GetExceptionInformation(), &frame0)) {
            goto L_bb_263;
        }
L_bb_263:
        ld7166304 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7166304 + 2);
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
    ld7179305 = frame0.var_m8;
    EAX_383_0307 = ld7179305;
    goto L_bb_269;
L_bb_268:
    add7186306 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_383_0307 = add7186306;
    goto L_bb_269;
L_bb_269:
    if (((unsigned)EAX_383_0307 == 0x37)) {
        goto L_bb_271;
    } else {
        goto L_bb_270;
    }
L_bb_270:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_383_0307;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7206308 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_272;
L_bb_271:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7219309 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_272;
L_bb_272:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7324U);
    call7232310 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7324U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_273;
L_bb_273:
    __try {
        frame0.var_m8 = 1;
        *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(&frame0.var_m8);
        *(uint32_t*)((char*)&frame0 + 32) = 0x10000;
        frame0.var_mF4 = 0x7FFF0000;
        sub_4010A0(0x7FFF0000, 0x10000, (uint32_t)(uintptr_t)(&frame0.var_m8));
        goto L_bb_273_seh_cont;
L_bb_273_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_274;
    } __except ((int32_t)sub_4014B0_seh_filter_4203528((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_276;
    }
L_bb_274:
    ld7284312 = frame0.var_m8;
    EAX_397_0314 = ld7284312;
    goto L_bb_277;
L_bb_276:
    add7317313 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_397_0314 = add7317313;
    goto L_bb_277;
L_bb_277:
    if (((unsigned)EAX_397_0314 == 2)) {
        goto L_bb_279;
    } else {
        goto L_bb_278;
    }
L_bb_278:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_397_0314;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7337315 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_280;
L_bb_279:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7350316 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_280;
L_bb_280:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U);
    call7363317 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call7376318 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7350U);
    call7389319 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7350U));
    frame0.var_m8 = 0;
    DL_192_0_low320 = 0;
    EDX_192_0321 = 0;
    ECX_207_0322 = 0;
    EAX_405_0323 = 0;
    goto L_bb_281;
L_bb_281:
    frame0.var_mC = ECX_207_0322;
    if ((10 <= (unsigned)EDX_192_0321)) {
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
        if (DL_192_0_low320) {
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
    ld7417324 = frame0.var_m8;
    ECX_225_0331 = ECX_207_0322;
    EAX_432_0332 = ld7417324;
    goto L_bb_291;
L_bb_286:
    __try {
        add7418325 = EAX_405_0323 + 1;
        frame0.var_m8 = add7418325;
        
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
    ld7429326 = frame0.var_m8;
    goto L_bb_289;
L_bb_289:
    ld7436327 = frame0.var_mC;
    ECX_224_0328 = ld7436327;
    EAX_430_0329 = (ld7429326 + 0x28);
    goto L_bb_290;
L_seh_try_end_46_2:
    __try {
        ECX_224_0328 = ECX_207_0322;
        EAX_430_0329 = add7418325;
        goto L_bb_290;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_288;
    }
L_bb_290:
    add7439330 = EAX_430_0329 + 2;
    frame0.var_m8 = add7439330;
    ECX_225_0331 = ECX_224_0328;
    EAX_432_0332 = add7439330;
    goto L_bb_291;
L_bb_291:
    add7444333 = ECX_225_0331 + 1;
    DL_192_0_low320 = ((uint8_t)(add7444333) & 0x1);
    EDX_192_0321 = add7444333;
    ECX_207_0322 = add7444333;
    EAX_405_0323 = EAX_432_0332;
    goto L_bb_281;
L_bb_292:
    if (((unsigned)EAX_405_0323 == 0xF)) {
        goto L_bb_294;
    } else {
        goto L_bb_293;
    }
L_bb_293:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_405_0323;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7460334 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_295;
L_bb_294:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7473335 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_295;
L_bb_295:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7360U);
    call7486336 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7360U));
    frame0.var_m8 = 0;
    CL_201_0_low337 = 0;
    ECX_213_0338 = 0;
    ESI_31_0339 = 0;
    EAX_413_0340 = 0;
    goto L_bb_296;
L_bb_296:
    frame0.var_mC = ESI_31_0339;
    if ((10 <= (unsigned)ECX_213_0338)) {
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
        if (CL_201_0_low337) {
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
            frame0.var_m8 += 2;
        }
    }
L_bb_304_local_unwind:
    frame0.var_m8 += 2;
    goto L_bb_300;
L_bb_300:
    ld7529341 = frame0.var_m8;
    EAX_421_0343 = ld7529341;
    goto L_bb_303;
L_bb_301:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (EAX_413_0340 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_304_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 2;
        }
    }
L_bb_304_normal:
    frame0.var_m8 += 2;
    goto L_bb_302_finally_after;
L_bb_302_finally_after:
    add7554342 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_421_0343 = add7554342;
    goto L_bb_303;
L_bb_303:
    add7561344 = ESI_31_0339 + 1;
    CL_201_0_low337 = ((uint8_t)(add7561344) & 0x1);
    ECX_213_0338 = add7561344;
    ESI_31_0339 = add7561344;
    EAX_413_0340 = EAX_421_0343;
    goto L_bb_296;
L_bb_305:
    if (((unsigned)EAX_413_0340 == 0x28)) {
        goto L_bb_307;
    } else {
        goto L_bb_306;
    }
L_bb_306:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_413_0340;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7596345 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_308;
L_bb_307:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7609346 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_308;
L_bb_308:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7370U);
    call7622347 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7370U));
    frame0.var_m8 = 0;
    DL_209_0_low348 = 0;
    EDX_209_0349 = 0;
    ECX_227_0350 = 0;
    EAX_435_0351 = 0;
    goto L_bb_309;
L_bb_309:
    frame0.var_mC = ECX_227_0350;
    if ((10 <= (unsigned)EDX_209_0349)) {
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
            if (DL_209_0_low348) {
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
    ld7652352 = frame0.var_m8;
    ECX_248_0365 = ECX_227_0350;
    EAX_470_0366 = ld7652352;
    goto L_bb_324;
L_bb_315:
    __try {
        __try {
            add7653353 = EAX_435_0351 + 1;
            frame0.var_m8 = add7653353;
            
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
        ld7664354 = *((uint32_t volatile*)(&frame0.var_m8));
        add7665355 = ld7664354 + 10;
        frame0.var_m8 = add7665355;
        goto L_bb_318;
L_bb_318:
        ld7676356 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_245_0357 = ld7676356;
        EAX_463_0358 = add7665355;
        goto L_bb_319;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_321;
    }
L_seh_try_end_49_2:
    __try {
        __try {
            ECX_245_0357 = ECX_227_0350;
            EAX_463_0358 = add7653353;
            goto L_bb_319;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_317;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_321;
    }
L_bb_319:
    __try {
        add7680359 = EAX_463_0358 + 2;
        frame0.var_m8 = add7680359;
        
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
    ld7690360 = frame0.var_m8;
    goto L_bb_322;
L_bb_322:
    ld7697361 = frame0.var_mC;
    ECX_247_0362 = ld7697361;
    EAX_468_0363 = (ld7690360 + 0x14);
    goto L_bb_323;
L_seh_try_end_48_3:
    __try {
        ECX_247_0362 = ECX_245_0357;
        EAX_468_0363 = add7680359;
        goto L_bb_323;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_321;
    }
L_bb_323:
    add7700364 = EAX_468_0363 + 3;
    frame0.var_m8 = add7700364;
    ECX_248_0365 = ECX_247_0362;
    EAX_470_0366 = add7700364;
    goto L_bb_324;
L_bb_324:
    add7705367 = ECX_248_0365 + 1;
    DL_209_0_low348 = ((uint8_t)(add7705367) & 0x1);
    EDX_209_0349 = add7705367;
    ECX_227_0350 = add7705367;
    EAX_435_0351 = EAX_470_0366;
    goto L_bb_309;
L_bb_325:
    if (((unsigned)EAX_435_0351 == 0x1E)) {
        goto L_bb_327;
    } else {
        goto L_bb_326;
    }
L_bb_326:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_435_0351;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7721368 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_328;
L_bb_327:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7734369 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_328;
L_bb_328:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7380U);
    call7747370 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7380U));
    frame0.var_m8 = 0;
    CL_221_0_low371 = 0;
    ECX_233_0372 = 0;
    ESI_38_0373 = 0;
    EAX_443_0374 = 0;
    goto L_bb_329;
L_bb_329:
    frame0.var_mC = ESI_38_0373;
    if ((10 <= (unsigned)ECX_233_0372)) {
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
            if (CL_221_0_low371) {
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
                frame0.var_m8 += 2;
            }
        }
L_bb_339_local_unwind:
        neverd_seh_normal = 0;
        ld7850_local_unwind375 = *((uint32_t volatile*)(&frame0.var_m8));
        ld7856_local_unwind376 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld7850_local_unwind375 + 2);
        neverd_seh_normal = 1;
        goto L_bb_340_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 4;
        }
    }
L_bb_340_local_unwind:
    frame0.var_m8 += 4;
    goto L_bb_334;
L_bb_334:
    ld7790377 = frame0.var_m8;
    EAX_454_0382 = ld7790377;
    goto L_bb_338;
L_bb_335:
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
            goto L_bb_339_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 2;
            }
        }
L_bb_339_normal:
        neverd_seh_normal = 0;
        ld7850_normal378 = *((uint32_t volatile*)(&frame0.var_m8));
        ld7856_normal379 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld7850_normal378 + 2);
        goto L_bb_336_finally_after;
L_bb_336_finally_after:
        ld7814380 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7814380 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_340_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 4;
        }
    }
L_bb_340_normal:
    frame0.var_m8 += 4;
    goto L_bb_337_finally_after;
L_bb_337_finally_after:
    add7836381 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    EAX_454_0382 = add7836381;
    goto L_bb_338;
L_bb_338:
    add7843383 = ESI_38_0373 + 1;
    CL_221_0_low371 = ((uint8_t)(add7843383) & 0x1);
    ECX_233_0372 = add7843383;
    ESI_38_0373 = add7843383;
    EAX_443_0374 = EAX_454_0382;
    goto L_bb_329;
L_bb_341:
    if (((unsigned)EAX_443_0374 == 0x69)) {
        goto L_bb_343;
    } else {
        goto L_bb_342;
    }
L_bb_342:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_443_0374;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7897384 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_344;
L_bb_343:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7910385 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_344;
L_bb_344:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7390U);
    call7923386 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7390U));
    DL_228_0_low387 = 0;
    EDX_228_0388 = 0;
    ECX_250_0389 = 0;
    EAX_475_0390 = 0;
    goto L_bb_345;
L_bb_345:
    frame0.var_mC = ECX_250_0389;
    frame0.var_m8 = EAX_475_0390;
    if ((10 <= (unsigned)EDX_228_0388)) {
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
        if (DL_228_0_low387) {
            goto L_bb_349;
        } else {
            goto L_bb_348;
        }
L_bb_348:
        frame0.var_m8 = (EAX_475_0390 + 1);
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
seh_cleanup969:
            goto seh_cleanup970;
seh_cleanup970:
            ld7977816 = frame0.var_m8;
            ld7983817 = frame0.var_mC;
            goto seh_cleanup971;
seh_cleanup971:
            EAX_485_0393 = (ld7977816 + 2);
            t57_201_0394 = ld7983817;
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
    ld7977_normal391 = frame0.var_m8;
    ld7983_normal392 = frame0.var_mC;
    goto L_bb_352_normal;
L_bb_352_normal:
    EAX_485_0393 = (ld7977_normal391 + 2);
    t57_201_0394 = ld7983_normal392;
    goto L_bb_353;
L_bb_353:
    add7986395 = t57_201_0394 + 1;
    DL_228_0_low387 = ((uint8_t)(add7986395) & 0x1);
    EDX_228_0388 = add7986395;
    ECX_250_0389 = add7986395;
    EAX_475_0390 = EAX_485_0393;
    goto L_bb_345;
L_bb_354:
    if (((unsigned)EAX_475_0390 == 0x19)) {
        goto L_bb_356;
    } else {
        goto L_bb_355;
    }
L_bb_355:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_475_0390;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8002396 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_357;
L_bb_356:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8015397 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_357;
L_bb_357:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A0U);
    call8028398 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A0U));
    frame0.var_m8 = 0;
    CL_247_0_low399 = 0;
    ECX_259_0400 = 0;
    ESI_47_0401 = 0;
    EAX_486_0402 = 0;
    goto L_bb_358;
L_bb_358:
    frame0.var_mC = ESI_47_0401;
    if ((10 <= (unsigned)ECX_259_0400)) {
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
            if (CL_247_0_low399) {
                goto L_bb_363;
            } else {
                goto L_bb_362;
            }
L_bb_362:
            frame0.var_m8 = (EAX_486_0402 + 1);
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
seh_cleanup973:
                goto seh_cleanup974;
seh_cleanup974:
                ld8077842 = frame0.var_m8;
                ld8083843 = frame0.var_mC;
                goto seh_cleanup975;
seh_cleanup975:
                frame0.var_m8 = (ld8077842 + 2);
                t57_204_0405 = ld8083843;
                EBP_100_0406 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld8077_normal403 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8083_normal404 = *((uint32_t volatile*)(&frame0.var_mC));
        goto L_bb_366_normal;
L_bb_366_normal:
        frame0.var_m8 = (ld8077_normal403 + 2);
        t57_204_0405 = ld8083_normal404;
        EBP_100_0406 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
            frame0.var_m8 += 5;
        }
    }
L_bb_369_local_unwind:
    frame0.var_m8 += 5;
    goto L_bb_368;
L_bb_368:
    ld8109407 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0406 + 0x6C))));
    goto L_bb_370;
L_bb_370:
    add8124408 = t57_204_0405 + 1;
    CL_247_0_low399 = ((uint8_t)(add8124408) & 0x1);
    ECX_259_0400 = add8124408;
    ESI_47_0401 = add8124408;
    EAX_486_0402 = ld8109407;
    goto L_bb_358;
L_bb_371:
    if (((unsigned)EAX_486_0402 == 0x4B)) {
        goto L_bb_373;
    } else {
        goto L_bb_372;
    }
L_bb_372:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_486_0402;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8139409 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_374;
L_bb_373:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8152410 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_374;
L_bb_374:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B0U);
    call8165411 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B0U));
    DL_243_0_low412 = 0;
    EDX_243_0413 = 0;
    ECX_268_0414 = 0;
    EAX_502_0415 = 0;
    goto L_bb_375;
L_bb_375:
    frame0.var_mC = ECX_268_0414;
    frame0.var_m8 = EAX_502_0415;
    if ((10 <= (unsigned)EDX_243_0413)) {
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
            if (DL_243_0_low412) {
                goto L_bb_380;
            } else {
                goto L_bb_379;
            }
L_bb_379:
            frame0.var_m8 = (EAX_502_0415 + 1);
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
                frame0.var_m8 += 2;
            }
        }
L_bb_383_normal:
        neverd_seh_normal = 0;
        ld8240_normal416 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8246_normal417 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8240_normal416 + 2);
        goto L_bb_381_finally_after;
L_bb_381_finally_after:
        ld8218418 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8218418 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_384_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup979:
            goto seh_cleanup980;
seh_cleanup980:
            ld8259818 = frame0.var_m8;
            ld8265819 = frame0.var_mC;
            goto seh_cleanup981;
seh_cleanup981:
            EAX_517_0421 = (ld8259818 + 5);
            t57_212_0422 = ld8265819;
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
    ld8259_normal419 = frame0.var_m8;
    ld8265_normal420 = frame0.var_mC;
    goto L_bb_385_normal;
L_bb_385_normal:
    EAX_517_0421 = (ld8259_normal419 + 5);
    t57_212_0422 = ld8265_normal420;
    goto L_bb_386;
L_bb_386:
    add8268423 = t57_212_0422 + 1;
    DL_243_0_low412 = ((uint8_t)(add8268423) & 0x1);
    EDX_243_0413 = add8268423;
    ECX_268_0414 = add8268423;
    EAX_502_0415 = EAX_517_0421;
    goto L_bb_375;
L_bb_387:
    if (((unsigned)EAX_502_0415 == 0x73)) {
        goto L_bb_389;
    } else {
        goto L_bb_388;
    }
L_bb_388:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_502_0415;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8283424 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_390;
L_bb_389:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8296425 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_390;
L_bb_390:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C0U);
    call8309426 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C0U));
    DL_252_0_low427 = 0;
    EDX_252_0428 = 0;
    ECX_279_0429 = 0;
    ESI_52_0430 = 0;
    EAX_518_0431 = 0;
    goto L_bb_391;
L_bb_391:
    frame0.var_mC = ECX_279_0429;
    frame0.var_m8 = EAX_518_0431;
    if ((10 <= (unsigned)EDX_252_0428)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(DL_252_0_low427) & 0x1))) == (uint8_t)(0))) {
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
    ld8342432 = frame0.var_m8;
    EAX_521_0433 = ld8342432;
    goto L_bb_396;
L_bb_391_phi_bb_396:
    EAX_521_0433 = EAX_518_0431;
    goto L_bb_396;
L_bb_396:
    if (((unsigned)EAX_521_0433 == 3)) {
        goto L_bb_403;
    } else {
        goto L_bb_397;
    }
L_bb_397:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_521_0433;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8355434 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_404;
L_bb_398:
    __try {
        add8365435 = ESI_52_0430 + 1;
        frame0.var_m8 = add8365435;
        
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
    ld8378436 = frame0.var_m8;
    goto L_bb_401;
L_bb_401:
    ld8385437 = frame0.var_mC;
    ECX_297_0438 = ld8385437;
    EAX_544_0439 = (ld8378436 + 0x28);
    goto L_bb_402;
L_seh_try_end_57_2:
    __try {
        ECX_297_0438 = ECX_279_0429;
        EAX_544_0439 = add8365435;
        goto L_bb_402;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_400;
    }
L_bb_402:
    add8386440 = EAX_544_0439 + 2;
    add8387441 = ECX_297_0438 + 1;
    DL_252_0_low427 = ((uint8_t)(add8387441) & 0x1);
    EDX_252_0428 = add8387441;
    ECX_279_0429 = add8387441;
    ESI_52_0430 = add8386440;
    EAX_518_0431 = add8386440;
    goto L_bb_391;
L_bb_403:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8392442 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_404;
L_bb_404:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D0U);
    call8405443 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D0U));
    DL_258_0_low444 = 0;
    EDX_258_0445 = 0;
    ECX_285_0446 = 0;
    ESI_54_0447 = 0;
    EAX_527_0448 = 0;
    goto L_bb_405;
L_bb_405:
    frame0.var_mC = ECX_285_0446;
    frame0.var_m8 = EAX_527_0448;
    if ((10 <= (unsigned)EDX_258_0445)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(DL_258_0_low444) & 0x1))) == (uint8_t)(0))) {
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
            frame0.var_m8 += 2;
        }
    }
L_bb_414_local_unwind:
    frame0.var_m8 += 2;
    goto L_bb_409;
L_bb_409:
    ld8453449 = frame0.var_m8;
    EAX_535_0450 = ld8453449;
    goto L_bb_410;
L_bb_405_phi_bb_410:
    EAX_535_0450 = EAX_527_0448;
    goto L_bb_410;
L_bb_410:
    if (((unsigned)EAX_535_0450 == 8)) {
        goto L_bb_415;
    } else {
        goto L_bb_411;
    }
L_bb_411:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_535_0450;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8467451 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_416;
L_bb_412:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (ESI_54_0447 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_414_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 2;
        }
    }
L_bb_414_normal:
    frame0.var_m8 += 2;
    goto L_bb_413_finally_after;
L_bb_413_finally_after:
    add8511452 = frame0.var_m8 + 3;
    add8512453 = frame0.var_mC + 1;
    DL_258_0_low444 = ((uint8_t)(add8512453) & 0x1);
    EDX_258_0445 = add8512453;
    ECX_285_0446 = add8512453;
    ESI_54_0447 = add8511452;
    EAX_527_0448 = add8511452;
    goto L_bb_405;
L_bb_415:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8536454 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_416;
L_bb_416:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E0U);
    call8549455 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E0U));
    DL_270_0_low456 = 0;
    EDX_270_0457 = 0;
    ECX_300_0458 = 0;
    EAX_548_0459 = 0;
    goto L_bb_417;
L_bb_417:
    frame0.var_mC = ECX_300_0458;
    frame0.var_m8 = EAX_548_0459;
    if ((10 <= (unsigned)EDX_270_0457)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_270_0_low456) & 0x1))) == (uint8_t)(0))) {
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
    ld8582460 = frame0.var_m8;
    EAX_551_0461 = ld8582460;
    goto L_bb_423;
L_bb_417_phi_bb_423:
    EAX_551_0461 = EAX_548_0459;
    goto L_bb_423;
L_bb_423:
    if (((unsigned)EAX_551_0461 == 6)) {
        goto L_bb_434;
    } else {
        goto L_bb_424;
    }
L_bb_424:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_551_0461;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8595462 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_435;
L_bb_425:
    __try {
        __try {
            add8606463 = EAX_548_0459 + 1;
            frame0.var_m8 = add8606463;
            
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
        ld8617464 = *((uint32_t volatile*)(&frame0.var_m8));
        add8618465 = ld8617464 + 10;
        frame0.var_m8 = add8618465;
        goto L_bb_428;
L_bb_428:
        ld8629466 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_319_0467 = ld8629466;
        EAX_578_0468 = add8618465;
        goto L_bb_429;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_431;
    }
L_seh_try_end_60_2:
    __try {
        __try {
            ECX_319_0467 = ECX_300_0458;
            EAX_578_0468 = add8606463;
            goto L_bb_429;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_427;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_431;
    }
L_bb_429:
    __try {
        add8632469 = EAX_578_0468 + 2;
        frame0.var_m8 = add8632469;
        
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
    ld8642470 = frame0.var_m8;
    goto L_bb_432;
L_bb_432:
    ld8649471 = frame0.var_mC;
    ECX_321_0472 = ld8649471;
    EAX_583_0473 = (ld8642470 + 0x14);
    goto L_bb_433;
L_seh_try_end_59_3:
    __try {
        ECX_321_0472 = ECX_319_0467;
        EAX_583_0473 = add8632469;
        goto L_bb_433;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_431;
    }
L_bb_433:
    add8651474 = ECX_321_0472 + 1;
    DL_270_0_low456 = ((uint8_t)(add8651474) & 0x1);
    EDX_270_0457 = add8651474;
    ECX_300_0458 = add8651474;
    EAX_548_0459 = (EAX_583_0473 + 3);
    goto L_bb_417;
L_bb_434:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8656475 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_435;
L_bb_435:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F0U);
    call8669476 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F0U));
    DL_276_0_low477 = 0;
    EDX_276_0478 = 0;
    ECX_306_0479 = 0;
    ESI_60_0480 = 0;
    EAX_557_0481 = 0;
    goto L_bb_436;
L_bb_436:
    frame0.var_mC = ECX_306_0479;
    frame0.var_m8 = EAX_557_0481;
    if ((10 <= (unsigned)EDX_276_0478)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_276_0_low477) & 0x1))) == (uint8_t)(0))) {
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
                frame0.var_m8 += 2;
            }
        }
L_bb_447_local_unwind:
        neverd_seh_normal = 0;
        ld8804_local_unwind482 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8810_local_unwind483 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8804_local_unwind482 + 2);
        neverd_seh_normal = 1;
        goto L_bb_448_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 4;
        }
    }
L_bb_448_local_unwind:
    frame0.var_m8 += 4;
    goto L_bb_441;
L_bb_441:
    ld8717484 = frame0.var_m8;
    EAX_568_0485 = ld8717484;
    goto L_bb_442;
L_bb_436_phi_bb_442:
    EAX_568_0485 = EAX_557_0481;
    goto L_bb_442;
L_bb_442:
    if (((unsigned)EAX_568_0485 == 0x15)) {
        goto L_bb_449;
    } else {
        goto L_bb_443;
    }
L_bb_443:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_568_0485;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8731486 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_450;
L_bb_444:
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
            goto L_bb_447_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 2;
            }
        }
L_bb_447_normal:
        neverd_seh_normal = 0;
        ld8804_normal487 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8810_normal488 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8804_normal487 + 2);
        goto L_bb_445_finally_after;
L_bb_445_finally_after:
        ld8769489 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8769489 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_448_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 4;
        }
    }
L_bb_448_normal:
    frame0.var_m8 += 4;
    goto L_bb_446_finally_after;
L_bb_446_finally_after:
    add8796490 = frame0.var_m8 + 5;
    add8797491 = frame0.var_mC + 1;
    DL_276_0_low477 = ((uint8_t)(add8797491) & 0x1);
    EDX_276_0478 = add8797491;
    ECX_306_0479 = add8797491;
    ESI_60_0480 = add8796490;
    EAX_557_0481 = add8796490;
    goto L_bb_436;
L_bb_449:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8840492 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_450;
L_bb_450:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7400U);
    call8853493 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7400U));
    frame0.var_m8 = 0;
    frame0.var_mC = 0;
    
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
seh_cleanup986:
            goto seh_cleanup987;
seh_cleanup987:
            ld8888820 = frame0.var_m8;
            goto seh_cleanup988;
seh_cleanup988:
            add8889821 = ld8888820 + 2;
            frame0.var_m8 = add8889821;
            EAX_590_0496 = add8889821;
            EBP_116_0497 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8888_normal494 = frame0.var_m8;
    goto L_bb_454_normal;
L_bb_454_normal:
    add8889_normal495 = ld8888_normal494 + 2;
    frame0.var_m8 = add8889_normal495;
    EAX_590_0496 = add8889_normal495;
    EBP_116_0497 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_455;
L_bb_455:
    add8896498 = EBP_116_0497 + -116;
    if (((unsigned)EAX_590_0496 == 2)) {
        goto L_bb_457;
    } else {
        goto L_bb_456;
    }
L_bb_456:
    sub8903499 = add8896498 - 4;
    *(uint32_t *)((void*)sub8903499) = EAX_590_0496;
    *(uint32_t *)((void*)(sub8903499 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8910500 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_458;
L_bb_457:
    *(uint32_t *)((void*)(add8896498 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8923501 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_458;
L_bb_458:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7410U);
    call8936502 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7410U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_116_0497 + 0x6C)))) = 0;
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
seh_cleanup990:
                goto seh_cleanup991;
seh_cleanup991:
                ld8971844 = frame0.var_m8;
                goto seh_cleanup992;
seh_cleanup992:
                frame0.var_m8 = (ld8971844 + 2);
                EBP_117_0504 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld8971_normal503 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_466_normal;
L_bb_466_normal:
        frame0.var_m8 = (ld8971_normal503 + 2);
        EBP_117_0504 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
            frame0.var_m8 += 5;
        }
    }
L_bb_471_local_unwind:
    frame0.var_m8 += 5;
    goto L_bb_468;
L_bb_468:
    ld8997505 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_117_0504 + 0x6C))));
    goto L_bb_469;
L_bb_469:
    if (((unsigned)ld8997505 == 7)) {
        goto L_bb_472;
    } else {
        goto L_bb_470;
    }
L_bb_470:
    *(uint32_t *)((char*)&frame0 + 36) = ld8997505;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9012506 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_473;
L_bb_472:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9038507 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_473;
L_bb_473:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7420U);
    call9051508 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7420U));
    frame0.var_m8 = 0;
    frame0.var_mC = 0;
    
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
                frame0.var_m8 += 2;
            }
        }
L_bb_478_normal:
        neverd_seh_normal = 0;
        ld9106_normal509 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9106_normal509 + 2);
        goto L_bb_476_finally_after;
L_bb_476_finally_after:
        ld9084510 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9084510 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_479_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup996:
            goto seh_cleanup997;
seh_cleanup997:
            ld9119822 = frame0.var_m8;
            goto seh_cleanup998;
seh_cleanup998:
            add9120823 = ld9119822 + 5;
            frame0.var_m8 = add9120823;
            EAX_619_0513 = add9120823;
            EBP_121_0514 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9119_normal511 = frame0.var_m8;
    goto L_bb_480_normal;
L_bb_480_normal:
    add9120_normal512 = ld9119_normal511 + 5;
    frame0.var_m8 = add9120_normal512;
    EAX_619_0513 = add9120_normal512;
    EBP_121_0514 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_481;
L_bb_481:
    add9127515 = EBP_121_0514 + -116;
    if (((unsigned)EAX_619_0513 == 0xB)) {
        goto L_bb_483;
    } else {
        goto L_bb_482;
    }
L_bb_482:
    sub9134516 = add9127515 - 4;
    *(uint32_t *)((void*)sub9134516) = EAX_619_0513;
    *(uint32_t *)((void*)(sub9134516 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9141517 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_484;
L_bb_483:
    *(uint32_t *)((void*)(add9127515 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9154518 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_484;
L_bb_484:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7430U);
    call9167519 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7430U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0514 + 0x6C)))) = 0;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0514 + 0x68)))) = 1;
    ld9192520 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0514 + 100))));
    if (((unsigned)ld9192520 == 0)) {
        goto L_bb_494;
    } else {
        goto L_bb_485;
    }
L_bb_485:
    if (((unsigned)ld9192520 != 1)) {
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
    ld9209521 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0514 + 0x6C))));
    EAX_630_0524 = ld9209521;
    goto L_bb_492;
L_bb_490:
    ld9215522 = frame0.var_m8;
    goto L_bb_491;
L_bb_491:
    add9216523 = ld9215522 + 0x2A;
    frame0.var_m8 = add9216523;
    EAX_630_0524 = add9216523;
    goto L_bb_492;
L_bb_485_phi_bb_492:
    EAX_630_0524 = 0;
    goto L_bb_492;
L_bb_492:
    if (((unsigned)EAX_630_0524 != 0)) {
        goto L_bb_492_phi_bb_495;
    } else {
        goto L_bb_493;
    }
L_bb_493:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9227525 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_496;
L_bb_494:
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0514 + 0x6C)))) = 100;
    EAX_632_0526 = 100;
    goto L_bb_495;
L_bb_492_phi_bb_495:
    EAX_632_0526 = EAX_630_0524;
    goto L_bb_495;
L_bb_495:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_632_0526;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9248527 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_496;
L_bb_496:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7440U);
    call9262528 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7440U));
    frame0.var_m8 = 0;
    ld9282529 = frame0.var_m10;
    if (((unsigned)ld9282529 == 0)) {
        goto L_bb_504;
    } else {
        goto L_bb_497;
    }
L_bb_497:
    if (((unsigned)ld9282529 != 1)) {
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
            frame0.var_m8 += 2;
        }
    }
L_bb_501_local_unwind:
    frame0.var_m8 += 2;
    goto L_bb_500;
L_bb_500:
    ld9310530 = frame0.var_m8;
    EAX_640_0531 = ld9310530;
    goto L_bb_502;
L_bb_497_phi_bb_502:
    EAX_640_0531 = 0;
    goto L_bb_502;
L_bb_502:
    if (((unsigned)EAX_640_0531 != 2)) {
        goto L_bb_502_phi_bb_505;
    } else {
        goto L_bb_503;
    }
L_bb_503:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9329532 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_506;
L_bb_504:
    frame0.var_m8 = 100;
    EAX_643_0533 = 100;
    goto L_bb_505;
L_bb_502_phi_bb_505:
    EAX_643_0533 = EAX_640_0531;
    goto L_bb_505;
L_bb_505:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_643_0533;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9350534 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_506;
L_bb_506:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7450U);
    call9363535 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7450U));
    frame0.var_m8 = 0;
    ld9384536 = frame0.var_m10;
    if (((unsigned)ld9384536 == 0)) {
        goto L_bb_521;
    } else {
        goto L_bb_507;
    }
L_bb_507:
    if (((unsigned)ld9384536 != 1)) {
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
    ld9401537 = frame0.var_m8;
    EAX_661_0544 = ld9401537;
    goto L_bb_519;
L_bb_513:
    __try {
        ld9409538 = *((uint32_t volatile*)(&frame0.var_m8));
        add9410539 = ld9409538 + 10;
        frame0.var_m8 = add9410539;
        goto L_bb_514;
L_bb_514:
        add9417540 = add9410539 + 2;
        frame0.var_m8 = add9417540;
        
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
    ld9428541 = frame0.var_m8;
    EAX_659_0542 = (ld9428541 + 0x14);
    goto L_bb_518;
L_seh_try_end_70_3:
    __try {
        EAX_659_0542 = add9417540;
        goto L_bb_518;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_516;
    }
L_bb_518:
    add9431543 = EAX_659_0542 + 3;
    frame0.var_m8 = add9431543;
    EAX_661_0544 = add9431543;
    goto L_bb_519;
L_bb_507_phi_bb_519:
    EAX_661_0544 = 0;
    goto L_bb_519;
L_bb_519:
    if (((unsigned)EAX_661_0544 != 0)) {
        goto L_bb_519_phi_bb_522;
    } else {
        goto L_bb_520;
    }
L_bb_520:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9441545 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_523;
L_bb_521:
    frame0.var_m8 = 100;
    EAX_663_0546 = 100;
    goto L_bb_522;
L_bb_519_phi_bb_522:
    EAX_663_0546 = EAX_661_0544;
    goto L_bb_522;
L_bb_522:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_663_0546;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9462547 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_523;
L_bb_523:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7460U);
    call9476548 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7460U));
    frame0.var_m8 = 0;
    ld9496549 = frame0.var_m10;
    if (((unsigned)ld9496549 == 0)) {
        goto L_bb_533;
    } else {
        goto L_bb_524;
    }
L_bb_524:
    if (((unsigned)ld9496549 != 1)) {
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
                frame0.var_m8 += 2;
            }
        }
L_bb_529_local_unwind:
        neverd_seh_normal = 0;
        ld9531_local_unwind550 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9531_local_unwind550 + 2);
        neverd_seh_normal = 1;
        goto L_bb_532_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 4;
        }
    }
L_bb_532_local_unwind:
    frame0.var_m8 += 4;
    goto L_bb_528;
L_bb_528:
    ld9525551 = frame0.var_m8;
    EAX_671_0552 = ld9525551;
    goto L_bb_530;
L_bb_524_phi_bb_530:
    EAX_671_0552 = 0;
    goto L_bb_530;
L_bb_530:
    if (((unsigned)EAX_671_0552 != 6)) {
        goto L_bb_530_phi_bb_534;
    } else {
        goto L_bb_531;
    }
L_bb_531:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9544553 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_535;
L_bb_533:
    frame0.var_m8 = 100;
    EAX_674_0554 = 100;
    goto L_bb_534;
L_bb_530_phi_bb_534:
    EAX_674_0554 = EAX_671_0552;
    goto L_bb_534;
L_bb_534:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_674_0554;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9578555 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_535;
L_bb_535:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7470U);
    call9591556 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7470U));
    frame0.var_m8 = 0;
    ld9612557 = frame0.var_m10;
    if (((unsigned)ld9612557 == 0)) {
        goto L_bb_545;
    } else {
        goto L_bb_536;
    }
L_bb_536:
    if (((unsigned)ld9612557 != 1)) {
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
        frame0.var_m8 = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_540_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1003:
            goto seh_cleanup1004;
seh_cleanup1004:
            ld9645824 = frame0.var_m8;
            goto seh_cleanup1005;
seh_cleanup1005:
            add9646825 = ld9645824 + 2;
            frame0.var_m8 = add9646825;
            EAX_687_0560 = add9646825;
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
    ld9645_normal558 = frame0.var_m8;
    goto L_bb_541_normal;
L_bb_541_normal:
    add9646_normal559 = ld9645_normal558 + 2;
    frame0.var_m8 = add9646_normal559;
    EAX_687_0560 = add9646_normal559;
    goto L_bb_542;
L_bb_542:
    EAX_688_0561 = EAX_687_0560;
    goto L_bb_543;
L_bb_536_phi_bb_543:
    EAX_688_0561 = 0;
    goto L_bb_543;
L_bb_543:
    if (((unsigned)EAX_688_0561 != 3)) {
        goto L_bb_543_phi_bb_546;
    } else {
        goto L_bb_544;
    }
L_bb_544:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9657562 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_547;
L_bb_545:
    frame0.var_m8 = 100;
    EAX_690_0563 = 100;
    goto L_bb_546;
L_bb_543_phi_bb_546:
    EAX_690_0563 = EAX_688_0561;
    goto L_bb_546;
L_bb_546:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_690_0563;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9678564 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_547;
L_bb_547:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7480U);
    call9692565 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7480U));
    frame0.var_m8 = 0;
    ld9712566 = frame0.var_m10;
    if (((unsigned)ld9712566 == 0)) {
        goto L_bb_560;
    } else {
        goto L_bb_548;
    }
L_bb_548:
    if (((unsigned)ld9712566 != 1)) {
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
            frame0.var_m8 = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_553_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1007:
                goto seh_cleanup1008;
seh_cleanup1008:
                ld9745845 = frame0.var_m8;
                goto seh_cleanup1009;
seh_cleanup1009:
                frame0.var_m8 = (ld9745845 + 2);
                EBP_139_0568 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld9745_normal567 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_554_normal;
L_bb_554_normal:
        frame0.var_m8 = (ld9745_normal567 + 2);
        EBP_139_0568 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
            frame0.var_m8 += 5;
        }
    }
L_bb_557_local_unwind:
    frame0.var_m8 += 5;
    goto L_bb_556;
L_bb_556:
    ld9771569 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_139_0568 + 0x6C))));
    EAX_705_0570 = ld9771569;
    goto L_bb_558;
L_bb_548_phi_bb_558:
    EAX_705_0570 = 0;
    goto L_bb_558;
L_bb_558:
    if (((unsigned)EAX_705_0570 != 8)) {
        goto L_bb_558_phi_bb_561;
    } else {
        goto L_bb_559;
    }
L_bb_559:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9790571 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_562;
L_bb_560:
    frame0.var_m8 = 100;
    EAX_707_0572 = 100;
    goto L_bb_561;
L_bb_558_phi_bb_561:
    EAX_707_0572 = EAX_705_0570;
    goto L_bb_561;
L_bb_561:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_707_0572;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9811573 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_562;
L_bb_562:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7490U);
    call9825574 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7490U));
    frame0.var_m8 = 0;
    ld9845575 = frame0.var_m10;
    if (((unsigned)ld9845575 == 0)) {
        goto L_bb_575;
    } else {
        goto L_bb_563;
    }
L_bb_563:
    if (((unsigned)ld9845575 != 1)) {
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
            frame0.var_m8 = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_569_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 2;
            }
        }
L_bb_569_normal:
        neverd_seh_normal = 0;
        ld9899_normal576 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9899_normal576 + 2);
        goto L_bb_567_finally_after;
L_bb_567_finally_after:
        ld9877577 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9877577 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_570_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1013:
            goto seh_cleanup1014;
seh_cleanup1014:
            ld9912826 = frame0.var_m8;
            goto seh_cleanup1015;
seh_cleanup1015:
            add9913827 = ld9912826 + 5;
            frame0.var_m8 = add9913827;
            EAX_721_0580 = add9913827;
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
    ld9912_normal578 = frame0.var_m8;
    goto L_bb_571_normal;
L_bb_571_normal:
    add9913_normal579 = ld9912_normal578 + 5;
    frame0.var_m8 = add9913_normal579;
    EAX_721_0580 = add9913_normal579;
    goto L_bb_572;
L_bb_572:
    EAX_722_0581 = EAX_721_0580;
    goto L_bb_573;
L_bb_563_phi_bb_573:
    EAX_722_0581 = 0;
    goto L_bb_573;
L_bb_573:
    if (((unsigned)EAX_722_0581 != 0xC)) {
        goto L_bb_573_phi_bb_576;
    } else {
        goto L_bb_574;
    }
L_bb_574:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9924582 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_577;
L_bb_575:
    frame0.var_m8 = 100;
    EAX_724_0583 = 100;
    goto L_bb_576;
L_bb_573_phi_bb_576:
    EAX_724_0583 = EAX_722_0581;
    goto L_bb_576;
L_bb_576:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_724_0583;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9945584 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_577;
L_bb_577:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A0U);
    call9959585 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A0U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_578;
L_bb_578:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m2C = 1;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        call998013745586 = sub_401000(0);
        goto L_bb_578_seh_cont;
L_bb_578_seh_cont:
        frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call998013745586 != 0)) & 0x1))))) & 0x61) + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_579;
L_bb_579:
        frame0.var_m2C = 0;
        neverd_seh_normal = 1;
        goto L_bb_582_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1017:
            goto seh_cleanup1018;
seh_cleanup1018:
            ld10045828 = frame0.var_m8;
            if (((unsigned)frame0.var_m2C != 0)) {
                goto seh_cleanup1019;
            } else {
                goto seh_cleanup1021;
            }
seh_cleanup1019:
            goto seh_cleanup1020;
seh_cleanup1020:
            goto seh_cleanup_done1022;
seh_cleanup1021:
            frame0.var_m8 = (ld10045828 + 5);
            goto seh_cleanup1020;
seh_cleanup_done1022:;
        }
    }
L_bb_582_normal:
    ld10045_normal587 = frame0.var_m8;
    if (((unsigned)frame0.var_m2C != 0)) {
        goto L_bb_579_finally_after;
    } else {
        goto L_bb_583_normal;
    }
L_bb_583_normal:
    frame0.var_m8 = (ld10045_normal587 + 5);
    goto L_bb_579_finally_after;
L_bb_579_finally_after:
    ld10017588 = frame0.var_m8;
    goto L_bb_580;
L_bb_580:
    if (((unsigned)ld10017588 == 8)) {
        goto L_bb_585;
    } else {
        goto L_bb_581;
    }
L_bb_581:
    *(uint32_t *)((char*)&frame0 + 36) = ld10017588;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10030589 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_586;
L_bb_585:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10064590 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_586;
L_bb_586:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B0U);
    call10077591 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B0U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_587;
L_bb_587:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m30 = 1;
        frame0.var_mC = 0;
        EDI_15_0592 = 0;
        ESI_65_0593 = 0;
        neverd_seh_normal = 1;
        goto L_bb_588;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1024:
            goto seh_cleanup1025;
seh_cleanup1025:
            ld10189829 = frame0.var_m8;
            if (((unsigned)frame0.var_m30 != 0)) {
                goto seh_cleanup1026;
            } else {
                goto seh_cleanup1028;
            }
seh_cleanup1026:
            goto seh_cleanup1027;
seh_cleanup1027:
            goto seh_cleanup_done1029;
seh_cleanup1028:
            frame0.var_m8 = (ld10189829 + 5);
            goto seh_cleanup1027;
seh_cleanup_done1029:;
        }
    }
L_bb_588:
    neverd_seh_normal = 0;
    __try {
        if ((10 <= (unsigned)ESI_65_0593)) {
            goto L_bb_591;
        } else {
            goto L_bb_589;
        }
L_bb_589:
        *(uint32_t*)((char*)&frame0 + 36) = ESI_65_0593;
        call1011113746594 = sub_401000(ESI_65_0593);
        goto L_bb_589_seh_cont;
L_bb_589_seh_cont:
        if (((unsigned)call1011113746594 != (unsigned)ESI_65_0593)) {
            neverd_seh_normal = 1;
            goto L_bb_595;
        } else {
            goto L_bb_590;
        }
L_bb_590:
        frame0.var_m8 = (EDI_15_0592 + 3);
        goto L_bb_591;
L_bb_591:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_592;
L_bb_592:
        frame0.var_m30 = 0;
        neverd_seh_normal = 1;
        goto L_bb_596_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1031:
            goto seh_cleanup1032;
seh_cleanup1032:
            ld10189829 = frame0.var_m8;
            if (((unsigned)frame0.var_m30 != 0)) {
                goto seh_cleanup1033;
            } else {
                goto seh_cleanup1035;
            }
seh_cleanup1033:
            goto seh_cleanup1034;
seh_cleanup1034:
            goto seh_cleanup_done1036;
seh_cleanup1035:
            frame0.var_m8 = (ld10189829 + 5);
            goto seh_cleanup1034;
seh_cleanup_done1036:;
        }
    }
L_bb_596_normal:
    ld10189_normal595 = frame0.var_m8;
    if (((unsigned)frame0.var_m30 != 0)) {
        goto L_bb_592_finally_after;
    } else {
        goto L_bb_597_normal;
    }
L_bb_597_normal:
    frame0.var_m8 = (ld10189_normal595 + 5);
    goto L_bb_592_finally_after;
L_bb_592_finally_after:
    ld10147596 = frame0.var_m8;
    goto L_bb_593;
L_bb_593:
    if (((unsigned)ld10147596 == 8)) {
        goto L_bb_599;
    } else {
        goto L_bb_594;
    }
L_bb_594:
    *(uint32_t *)((char*)&frame0 + 36) = ld10147596;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10160597 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_600;
L_bb_595:
    neverd_seh_normal = 0;
    __try {
        add10171598 = EDI_15_0592 + 100;
        frame0.var_m8 = add10171598;
        add10178599 = ESI_65_0593 + 1;
        frame0.var_mC = add10178599;
        EDI_15_0592 = add10171598;
        ESI_65_0593 = add10178599;
        neverd_seh_normal = 1;
        goto L_bb_588;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1037:
            goto seh_cleanup1038;
seh_cleanup1038:
            ld10189829 = frame0.var_m8;
            if (((unsigned)frame0.var_m30 != 0)) {
                goto seh_cleanup1039;
            } else {
                goto seh_cleanup1041;
            }
seh_cleanup1039:
            goto seh_cleanup1040;
seh_cleanup1040:
            goto seh_cleanup_done1042;
seh_cleanup1041:
            frame0.var_m8 = (ld10189829 + 5);
            goto seh_cleanup1040;
seh_cleanup_done1042:;
        }
    }
L_bb_599:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10208600 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_600;
L_bb_600:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C0U);
    call10221601 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C0U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_601;
L_bb_601:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m34 = 1;
        ld10246602 = *((uint32_t volatile*)(&frame0.var_m10));
        frame0.var_m8 = 100;
        if (((unsigned)ld10246602 != 1)) {
            goto L_bb_603;
        } else {
            goto L_bb_602;
        }
L_bb_602:
        frame0.var_m8 = 3;
        goto L_bb_603;
L_bb_603:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_604;
L_bb_604:
        frame0.var_m34 = 0;
        neverd_seh_normal = 1;
        goto L_bb_607_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1043:
            goto seh_cleanup1044;
seh_cleanup1044:
            ld10305830 = frame0.var_m8;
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
            frame0.var_m8 = (ld10305830 + 5);
            goto seh_cleanup1046;
seh_cleanup_done1048:;
        }
    }
L_bb_607_normal:
    ld10305_normal603 = frame0.var_m8;
    if (((unsigned)frame0.var_m34 != 0)) {
        goto L_bb_604_finally_after;
    } else {
        goto L_bb_608_normal;
    }
L_bb_608_normal:
    frame0.var_m8 = (ld10305_normal603 + 5);
    goto L_bb_604_finally_after;
L_bb_604_finally_after:
    ld10277604 = frame0.var_m8;
    goto L_bb_605;
L_bb_605:
    if (((unsigned)ld10277604 == 8)) {
        goto L_bb_610;
    } else {
        goto L_bb_606;
    }
L_bb_606:
    *(uint32_t *)((char*)&frame0 + 36) = ld10277604;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10290605 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_611;
L_bb_610:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10324606 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_611;
L_bb_611:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D0U);
    call10337607 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D0U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_612;
L_bb_612:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m3C = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_613;
L_bb_613:
        __try {
            frame0.var_m38 = 1;
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            call1036313747608 = sub_401000(0);
            goto L_bb_613_seh_cont;
L_bb_613_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1036313747608 != 0)) & 0x1))))) & 0x61) + 3);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_614;
L_bb_614:
            frame0.var_m38 = 0;
            neverd_seh_normal = 1;
            goto L_bb_617_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1050:
                goto seh_cleanup1051;
seh_cleanup1051:
                ld10426846 = frame0.var_m8;
                if (((unsigned)frame0.var_m38 != 0)) {
                    goto seh_cleanup1052;
                } else {
                    goto seh_cleanup1054;
                }
seh_cleanup1052:
                goto seh_cleanup1053;
seh_cleanup1053:
                goto seh_cleanup_done1055;
seh_cleanup1054:
                frame0.var_m8 = (ld10426846 + 5);
                goto seh_cleanup1053;
seh_cleanup_done1055:;
            }
        }
L_bb_617_normal:
        neverd_seh_normal = 0;
        ld10426_normal609 = *((uint32_t volatile*)(&frame0.var_m8));
        ld10432_normal610 = *((uint32_t volatile*)(&frame0.var_m38));
        if (((unsigned)ld10432_normal610 != 0)) {
            goto L_bb_614_finally_after;
        } else {
            goto L_bb_618_normal;
        }
L_bb_618_normal:
        frame0.var_m8 = (ld10426_normal609 + 5);
        goto L_bb_614_finally_after;
L_bb_614_finally_after:
        ld10400611 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_615;
L_bb_615:
        *(uint32_t*)((char*)&frame0 + 36) = ld10400611;
        call1040713748612 = sub_401000(ld10400611);
        goto L_bb_615_seh_cont;
L_bb_615_seh_cont:
        if (((unsigned)call1040713748612 != (unsigned)ld10400611)) {
            goto L_bb_620;
        } else {
            goto L_bb_616;
        }
L_bb_616:
        ESI_70_0613 = (ld10400611 + 3);
        goto L_bb_621;
L_bb_620:
        ESI_70_0613 = (ld10400611 + 100);
        goto L_bb_621;
L_bb_621:
        frame0.var_m8 = ESI_70_0613;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_622;
L_bb_622:
        frame0.var_m3C = 0;
        neverd_seh_normal = 1;
        goto L_bb_625_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1057:
            goto seh_cleanup1058;
seh_cleanup1058:
            ld10495831 = frame0.var_m8;
            if (((unsigned)frame0.var_m3C != 0)) {
                goto seh_cleanup1059;
            } else {
                goto seh_cleanup1061;
            }
seh_cleanup1059:
            goto seh_cleanup1060;
seh_cleanup1060:
            goto seh_cleanup_done1062;
seh_cleanup1061:
            frame0.var_m8 = (ld10495831 + 5);
            goto seh_cleanup1060;
seh_cleanup_done1062:;
        }
    }
L_bb_625_normal:
    ld10495_normal614 = frame0.var_m8;
    if (((unsigned)frame0.var_m3C != 0)) {
        goto L_bb_622_finally_after;
    } else {
        goto L_bb_626_normal;
    }
L_bb_626_normal:
    frame0.var_m8 = (ld10495_normal614 + 5);
    goto L_bb_622_finally_after;
L_bb_622_finally_after:
    ld10467615 = frame0.var_m8;
    goto L_bb_623;
L_bb_623:
    if (((unsigned)ld10467615 == 0x10)) {
        goto L_bb_628;
    } else {
        goto L_bb_624;
    }
L_bb_624:
    *(uint32_t *)((char*)&frame0 + 36) = ld10467615;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10480616 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_629;
L_bb_628:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10514617 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_629;
L_bb_629:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E0U);
    call10527618 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E0U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_630;
L_bb_630:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m44 = 1;
        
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
            frame0.var_m40 = 1;
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            call1055313749619 = sub_401000(0);
            goto L_bb_631_seh_cont;
L_bb_631_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1055313749619 != 0)) & 0x1))))) & 0x61) + 3);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_632;
L_bb_632:
            frame0.var_m40 = 0;
            neverd_seh_normal = 1;
            goto L_bb_638_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1064:
                goto seh_cleanup1065;
seh_cleanup1065:
                if (((unsigned)frame0.var_m40 != 0)) {
                    goto seh_cleanup1066;
                } else {
                    goto seh_cleanup1067;
                }
seh_cleanup1066:
                goto seh_cleanup_done1068;
seh_cleanup1067:
                frame0.var_m8 += 5;
                neverd_seh_normal = 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_640;
                #endif
seh_cleanup_done1068:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_638_normal:
        neverd_seh_normal = 0;
        ld10650_normal620 = *((uint32_t volatile*)(&frame0.var_m40));
        if (((unsigned)ld10650_normal620 != 0)) {
            goto L_bb_633;
        } else {
            goto L_bb_639_normal;
        }
L_bb_639_normal:
        ld10658_normal621 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10658_normal621 + 5);
        neverd_seh_normal = 1;
        goto L_bb_640;
L_bb_633:
        ld10591622 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10591622 + 100);
        neverd_seh_normal = 1;
        goto L_bb_634;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1071:
            goto seh_cleanup1072;
seh_cleanup1072:
            ld10672832 = frame0.var_m8;
            if (((unsigned)frame0.var_m44 != 0)) {
                goto seh_cleanup1073;
            } else {
                goto seh_cleanup1075;
            }
seh_cleanup1073:
            goto seh_cleanup1074;
seh_cleanup1074:
            goto seh_cleanup_done1076;
seh_cleanup1075:
            frame0.var_m8 = (ld10672832 + 5);
            goto seh_cleanup1074;
seh_cleanup_done1076:;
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
        frame0.var_m44 = 0;
        neverd_seh_normal = 1;
        goto L_bb_642_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1078:
            goto seh_cleanup1079;
seh_cleanup1079:
            ld10672832 = frame0.var_m8;
            if (((unsigned)frame0.var_m44 != 0)) {
                goto seh_cleanup1080;
            } else {
                goto seh_cleanup1082;
            }
seh_cleanup1080:
            goto seh_cleanup1081;
seh_cleanup1081:
            goto seh_cleanup_done1083;
seh_cleanup1082:
            frame0.var_m8 = (ld10672832 + 5);
            goto seh_cleanup1081;
seh_cleanup_done1083:;
        }
    }
L_bb_642_normal:
    ld10672_normal623 = frame0.var_m8;
    if (((unsigned)frame0.var_m44 != 0)) {
        goto L_bb_635_finally_after;
    } else {
        goto L_bb_643_normal;
    }
L_bb_643_normal:
    frame0.var_m8 = (ld10672_normal623 + 5);
    goto L_bb_635_finally_after;
L_bb_635_finally_after:
    ld10621624 = frame0.var_m8;
    goto L_bb_636;
L_bb_636:
    if (((unsigned)ld10621624 == 0xD)) {
        goto L_bb_645;
    } else {
        goto L_bb_637;
    }
L_bb_637:
    *(uint32_t *)((char*)&frame0 + 36) = ld10621624;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10634625 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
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
seh_cleanup1084:
            goto seh_cleanup1085;
seh_cleanup1085:
            ld10672832 = frame0.var_m8;
            if (((unsigned)frame0.var_m44 != 0)) {
                goto seh_cleanup1086;
            } else {
                goto seh_cleanup1088;
            }
seh_cleanup1086:
            goto seh_cleanup1087;
seh_cleanup1087:
            goto seh_cleanup_done1089;
seh_cleanup1088:
            frame0.var_m8 = (ld10672832 + 5);
            goto seh_cleanup1087;
seh_cleanup_done1089:;
        }
    }
L_bb_645:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10691626 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_646;
L_bb_646:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F0U);
    call10704627 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F0U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_647;
L_bb_647:
    __try {
        frame0.var_m8 = 1;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld10739628 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld10744629 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld10749630 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld10739628, ld10744629, (const uintptr_t *)(uintptr_t)(ld10749630));
        goto L_bb_647_seh_cont;
L_bb_647_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_648;
    } __except ((int32_t)sub_4014B0_seh_filter_4207575((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_650;
    }
L_bb_648:
    ld10774632 = frame0.var_m8;
    EAX_805_0636 = ld10774632;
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
        frame0.var_m48 = 1;
        ld10793633 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10793633 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_652;
L_bb_652:
        frame0.var_m48 = 0;
        neverd_seh_normal = 1;
        goto L_bb_656_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1090:
            goto seh_cleanup1091;
seh_cleanup1091:
            ld10848833 = frame0.var_m8;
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
            frame0.var_m8 = (ld10848833 + 5);
            goto seh_cleanup1093;
seh_cleanup_done1095:;
        }
    }
L_bb_656_normal:
    ld10848_normal634 = frame0.var_m8;
    if (((unsigned)frame0.var_m48 != 0)) {
        goto L_bb_652_finally_after;
    } else {
        goto L_bb_657_normal;
    }
L_bb_657_normal:
    frame0.var_m8 = (ld10848_normal634 + 5);
    goto L_bb_652_finally_after;
L_bb_652_finally_after:
    ld10818635 = frame0.var_m8;
    goto L_bb_653;
L_bb_653:
    EAX_805_0636 = ld10818635;
    goto L_bb_654;
L_bb_654:
    if (((unsigned)EAX_805_0636 == 9)) {
        goto L_bb_659;
    } else {
        goto L_bb_655;
    }
L_bb_655:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_805_0636;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10833637 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_660;
L_bb_659:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10867638 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_660;
L_bb_660:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7500U);
    call10880639 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7500U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_661;
L_bb_661:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m4C = 1;
        frame0.var_m8 = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_662;
L_bb_662:
        frame0.var_m4C = 0;
        neverd_seh_normal = 1;
        goto L_bb_665_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1097:
            goto seh_cleanup1098;
seh_cleanup1098:
            if (((unsigned)frame0.var_m4C != 0)) {
                goto seh_cleanup1099;
            } else {
                goto seh_cleanup1101;
            }
seh_cleanup1099:
            goto seh_cleanup1100;
seh_cleanup1100:
            goto seh_cleanup_done1108;
seh_cleanup1101:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            seh_inner_normal872 = 0;
            __try {
                frame0.var_m50 = 1;
                ld10962835 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld10962835 + 3);
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal872 = 1;
            } __finally {
                if (!seh_inner_normal872) {
seh_cleanup1110:
                    goto seh_cleanup1111;
seh_cleanup1111:
                    ld10993_nested834 = frame0.var_m8;
                    if (((unsigned)frame0.var_m50 != 0)) {
                        goto seh_cleanup1112;
                    } else {
                        goto seh_cleanup1114;
                    }
seh_cleanup1112:
                    goto seh_cleanup1113;
seh_cleanup1113:
                    goto seh_cleanup_done1115;
seh_cleanup1114:
                    frame0.var_m8 = (ld10993_nested834 + 5);
                    goto seh_cleanup1113;
seh_cleanup_done1115:;
                }
            }
            goto seh_cleanup1102;
seh_cleanup1102:
            frame0.var_m50 = 0;
            goto seh_cleanup1103;
seh_cleanup1103:
            ld10993_normal836 = frame0.var_m8;
            if (((unsigned)frame0.var_m50 != 0)) {
                goto seh_cleanup1104;
            } else {
                goto seh_cleanup1107;
            }
seh_cleanup1104:
            goto seh_cleanup1105;
seh_cleanup1105:
            goto seh_cleanup1106;
seh_cleanup1106:
            goto seh_cleanup1100;
seh_cleanup1107:
            frame0.var_m8 = (ld10993_normal836 + 5);
            goto seh_cleanup1105;
seh_cleanup_done1108:;
        }
    }
L_bb_665_normal:
    if (((unsigned)frame0.var_m4C != 0)) {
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
        frame0.var_m50 = 1;
        ld10962_normal640 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10962_normal640 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_668_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1118:
            goto seh_cleanup1119;
seh_cleanup1119:
            ld10993837 = frame0.var_m8;
            if (((unsigned)frame0.var_m50 != 0)) {
                goto seh_cleanup1120;
            } else {
                goto seh_cleanup1122;
            }
seh_cleanup1120:
            goto seh_cleanup1121;
seh_cleanup1121:
            goto seh_cleanup_done1123;
seh_cleanup1122:
            frame0.var_m8 = (ld10993837 + 5);
            goto seh_cleanup1121;
seh_cleanup_done1123:;
        }
    }
L_bb_668_normal:
    frame0.var_m50 = 0;
    goto L_bb_669_normal_normal;
L_bb_669_normal_normal:
    ld10993_normal_normal641 = frame0.var_m8;
    if (((unsigned)frame0.var_m50 != 0)) {
        goto L_bb_662_finally_after;
    } else {
        goto L_bb_670_normal_normal;
    }
L_bb_670_normal_normal:
    frame0.var_m8 = (ld10993_normal_normal641 + 5);
    goto L_bb_662_finally_after;
L_bb_662_finally_after:
    ld10921642 = frame0.var_m8;
    goto L_bb_663;
L_bb_663:
    if (((unsigned)ld10921642 == 9)) {
        goto L_bb_674;
    } else {
        goto L_bb_664;
    }
L_bb_664:
    *(uint32_t *)((char*)&frame0 + 36) = ld10921642;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10934643 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_675;
L_bb_674:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11018644 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_675;
L_bb_675:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7510U);
    call11031645 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7510U));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call11044646 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7520U);
    call11057647 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7520U));
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_676;
L_bb_676:
    __try {
        frame0.var_m8 = 1;
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11092648 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11097649 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11102650 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11092648, ld11097649, (const uintptr_t *)(uintptr_t)(ld11102650));
        goto L_bb_676_seh_cont;
L_bb_676_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_677;
    } __except ((int32_t)sub_4014B0_seh_filter_4207926((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_679;
    }
L_bb_677:
    ld11127652 = frame0.var_m8;
    EAX_838_0661 = ld11127652;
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
        ld11142653 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11142653 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11165654 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11170655 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11175656 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11165654, ld11170655, (const uintptr_t *)(uintptr_t)(ld11175656));
        goto L_bb_680_seh_cont;
L_bb_680_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_681;
    } __except ((int32_t)sub_4014B0_seh_filter_4207975((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_683;
    }
L_bb_681:
    ld11200658 = frame0.var_m8;
    EAX_837_0660 = ld11200658;
    goto L_bb_684;
L_bb_683:
    add11214659 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    EAX_837_0660 = add11214659;
    goto L_bb_684;
L_bb_684:
    EAX_838_0661 = EAX_837_0660;
    goto L_bb_685;
L_bb_685:
    if (((unsigned)EAX_838_0661 == 9)) {
        goto L_bb_687;
    } else {
        goto L_bb_686;
    }
L_bb_686:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_838_0661;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11234662 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_688;
L_bb_687:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11247663 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_688;
L_bb_688:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7530U);
    call11260664 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7530U));
    frame0.var_m8 = 0;
    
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
        ld11280665 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11280665 + 1);
        goto L_bb_694;
L_bb_694:
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11304666 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11309667 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11314668 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11304666, ld11309667, (const uintptr_t *)(uintptr_t)(ld11314668));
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
    ld11338670 = frame0.var_m8;
    EAX_850_0672 = ld11338670;
    goto L_bb_698;
L_bb_697:
    add11345671 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_850_0672 = add11345671;
    goto L_bb_698;
L_bb_698:
    if (((unsigned)EAX_850_0672 == 3)) {
        goto L_bb_700;
    } else {
        goto L_bb_699;
    }
L_bb_699:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_850_0672;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11365673 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_701;
L_bb_700:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11378674 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_701;
L_bb_701:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7540U);
    call11391675 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7540U));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call11404676 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7550U);
    call11417677 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7550U));
    frame0.var_mF8 = 0;
    frame0.var_mFC = 0;
    frame0.var_m100 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    ld11439678 = 0;
    for (unsigned image_byte912 = 0; image_byte912 < 4; ++image_byte912)
        ((uint8_t*)&ld11439678)[image_byte912] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte912];
    call11444679 = _controlfp_s(((char*)&frame0 + 244), 0, 0);
    frame0.var_m104 = 0x8001F;
    and11463680 = (*(uint32_t *)((char*)&frame0 + 244)) & -5;
    frame0.var_m108 = and11463680;
    frame0.var_m10C = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11482681 = _controlfp_s(((char*)&frame0 + 244), and11463680, 0x8001F);
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_702;
L_bb_702:
    __try {
        memptr11501682 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 32))));
        *(uint64_t*)memptr11501682 = 0x7E444ECD0D33972B;
        call1151113754683 = sub_401010(0xD33972B, 0x7E444ECD);
        goto L_bb_702_seh_cont;
L_bb_702_seh_cont:
        x87_narrow684 = neverd_x87_narrow64((long double)call1151113754683);
        v685 = 0;
        { double bitcast_source913 = x87_narrow684;
            __builtin_memcpy(&v685, &bitcast_source913, 8);
        }
        *(uint64_t*)((char*)&frame0 + 116) = v685;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_703;
L_bb_703:
        __try {
            memptr11533686 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 32))));
            *(uint64_t*)memptr11533686 = 0x3FF0000000000000;
            call1154313755687 = sub_401010(0, 0x3FF00000);
            goto L_bb_703_seh_cont;
L_bb_703_seh_cont:
            x87_narrow11556688 = neverd_x87_narrow64((long double)call1154313755687);
            v689 = 0;
            { double bitcast_source914 = x87_narrow11556688;
                __builtin_memcpy(&v689, &bitcast_source914, 8);
            }
            *(uint64_t*)((char*)&frame0 + 116) = v689;
            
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
        ld11567690 = *((uint32_t volatile*)(&frame0.var_m8));
        add11569691 = ld11567690 + 3;
        frame0.var_m8 = add11569691;
        goto L_bb_706;
L_bb_706:
        ld11575692 = 0;
        for (unsigned image_byte915 = 0; image_byte915 < 4; ++image_byte915)
            ((uint8_t*)&ld11575692)[image_byte915] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte915];
        EDI_24_0693 = ld11575692;
        ESI_82_0694 = add11569691;
        goto L_bb_707;
L_seh_try_end_95_1:
        __try {
            EDI_24_0693 = ld11439678;
            ESI_82_0694 = 0;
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
    add11584695 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    goto L_bb_710;
L_bb_710:
    ld11590696 = 0;
    for (unsigned image_byte916 = 0; image_byte916 < 4; ++image_byte916)
        ((uint8_t*)&ld11590696)[image_byte916] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte916];
    EDI_26_0697 = ld11590696;
    ESI_85_0698 = add11584695;
    goto L_bb_711;
L_seh_try_end_94_2:
    __try {
        EDI_26_0697 = EDI_24_0693;
        ESI_85_0698 = ESI_82_0694;
        goto L_bb_711;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_709;
    }
L_bb_711:
    if (((unsigned)ESI_85_0698 == 1)) {
        goto L_bb_713;
    } else {
        goto L_bb_712;
    }
L_bb_712:
    *(uint32_t *)((char*)&frame0 + 36) = ESI_85_0698;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11605699 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_714;
L_bb_713:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11618700 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_714;
L_bb_714:
    *(uint32_t *)((char*)&frame0 + 36) = 0x8001F;
    ld11635701 = *(uint32_t *)((char*)&frame0 + 244);
    *(uint32_t *)((char*)&frame0 + 32) = ld11635701;
    frame0.var_mF4 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11653702 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t))(EDI_26_0697))((uint32_t)(uintptr_t)(((char*)&frame0 + 244)), ld11635701, 0x8001F);
    frame0.var_mF8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7560U);
    call11666703 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7560U));
    frame0.var_m8 = 0;
    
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
            frame0.var_m8 = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_719_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 3;
                *(uint32_t *)((char*)&frame0 + 36) = 0;
                *(uint32_t *)((char*)&frame0 + 32) = 0;
                frame0.var_mF4 = 0;
                frame0.var_mF8 = -1073741675;
                ld11735847 = *(uint32_t *)((char*)&frame0 + 32);
                ld11740848 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld11735847, (const uintptr_t *)(uintptr_t)(ld11740848));
            }
        }
L_bb_719_normal:
        ld11708_normal704 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11708_normal704 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11730_normal705 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11735_normal706 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11740_normal707 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11730_normal705, ld11735_normal706, (const uintptr_t *)(uintptr_t)(ld11740_normal707));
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
    ld11701709 = frame0.var_m8;
    ESI_87_062 = ESI_85_0698;
    ESI_87_062_known63 = 1;
    EAX_884_0712 = ld11701709;
    goto L_bb_722;
L_bb_721:
    add11767711 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    ESI_87_062 = 0;
    ESI_87_062_known63 = 0;
    EAX_884_0712 = add11767711;
    goto L_bb_722;
L_bb_722:
    if (((unsigned)EAX_884_0712 == 10)) {
        goto L_bb_724;
    } else {
        goto L_bb_723;
    }
L_bb_723:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_884_0712;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11787713 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_725;
L_bb_724:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11800714 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_725;
L_bb_725:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7570U);
    call11813715 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7570U));
    frame0.var_m8 = 0;
    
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
            frame0.var_m8 = 1;
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            frame0.var_mF4 = 0;
            frame0.var_mF8 = -1073741675;
            ld11847716 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld11852717 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld11857718 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld11847716, ld11852717, (const uintptr_t *)(uintptr_t)(ld11857718));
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
                frame0.var_m8 += 3;
                *(uint32_t *)((char*)&frame0 + 36) = 0;
                *(uint32_t *)((char*)&frame0 + 32) = 0;
                frame0.var_mF4 = 0;
                frame0.var_mF8 = -1073741675;
                ld11926850 = *(uint32_t *)((char*)&frame0 + 32);
                ld11931851 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld11926850, (const uintptr_t *)(uintptr_t)(ld11931851));
            }
        }
L_bb_731_normal:
        ld11899_normal720 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11899_normal720 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11921_normal721 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11926_normal722 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11931_normal723 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11921_normal721, ld11926_normal722, (const uintptr_t *)(uintptr_t)(ld11931_normal723));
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
    ld11892725 = frame0.var_m8;
    ESI_89_064 = ESI_87_062_known63 ? (ESI_87_062) : 0;
    ESI_89_064_known65 = ESI_87_062_known63;
    EAX_896_0728 = ld11892725;
    goto L_bb_734;
L_bb_733:
    add11958727 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    ESI_89_064 = 0;
    ESI_89_064_known65 = 0;
    EAX_896_0728 = add11958727;
    goto L_bb_734;
L_bb_734:
    if (((unsigned)EAX_896_0728 == 10)) {
        goto L_bb_736;
    } else {
        goto L_bb_735;
    }
L_bb_735:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_896_0728;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11978729 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_737;
L_bb_736:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11991730 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_737;
L_bb_737:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7580U);
    call12004731 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7580U));
    frame0.var_m8 = 0;
    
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
            frame0.var_m8 = 1;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_741_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 3;
                ld12059853 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12070854 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18))) = (ld12070854 + ld12059853);
                frame0.var_m8 += 13;
            }
        }
L_bb_741_normal:
        ld12043_normal732 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12043_normal732 + 3);
        ld12055_normal733 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12059_normal734 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12055_normal733))));
        ld12065_normal735 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12070_normal736 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12065_normal735))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld12065_normal735)) = (ld12070_normal736 + ld12059_normal734);
        ld12081_normal737 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12081_normal737 + 0xD);
        goto L_bb_740_finally_after;
L_bb_740_finally_after:
        ld12037738 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12095739 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_744;
L_bb_744:
    ld12106740 = frame0.var_m18;
    ESI_92_066 = ld12106740;
    ESI_92_066_known67 = 1;
    EAX_913_0741 = add12095739;
    goto L_bb_745;
L_seh_try_end_100_3:
    __try {
        ESI_92_066 = ESI_89_064_known65 ? (ESI_89_064) : 0;
        ESI_92_066_known67 = ESI_89_064_known65;
        EAX_913_0741 = ld12037738;
        goto L_bb_745;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_743;
    }
L_bb_745:
    if (((unsigned)EAX_913_0741 == 10)) {
        goto L_bb_747;
    } else {
        goto L_bb_746;
    }
L_bb_746:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_913_0741;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12121742 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_748;
L_bb_747:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12134743 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_748;
L_bb_748:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7590U);
    call12147744 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7590U));
    frame0.var_m8 = 0;
    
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
            frame0.var_m8 = 1;
            ld12171745 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12175746 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12171745))));
            zext1217668 = ESI_92_066_known67 ? ((uint64_t)((uint32_t)(ESI_92_066))) : 0;
            zext1217668_known69 = ESI_92_066_known67;
            ld12179747 = *((uint32_t volatile*)((void*)zext1217668));
            zext1218270 = ESI_92_066_known67 ? ((uint64_t)((uint32_t)(ESI_92_066))) : 0;
            zext1218270_known71 = ESI_92_066_known67;
            *(uint32_t*)(void*)zext1218270 = (ld12179747 + ld12175746);
            ld12190748 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld12190748 + 0xD);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_752_normal;
        } __finally {
            if (!neverd_seh_normal) {
                ld12217855 = frame0.var_m18;
                frame0.var_m8 += 3;
                ld12239856 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12244857 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12217855)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12217855))) = (ld12244857 + ld12239856);
                frame0.var_m8 += 13;
            }
        }
L_bb_752_normal:
        ld12223_normal749 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12223_normal749 + 3);
        ld12235_normal750 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12239_normal751 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12235_normal750))));
        zext12241_normal72 = ESI_92_066_known67 ? ((uint64_t)((uint32_t)(ESI_92_066))) : 0;
        zext12241_normal72_known73 = ESI_92_066_known67;
        ld12244_normal752 = *((uint32_t volatile*)((void*)zext12241_normal72));
        zext12247_normal74 = ESI_92_066_known67 ? ((uint64_t)((uint32_t)(ESI_92_066))) : 0;
        zext12247_normal74_known75 = ESI_92_066_known67;
        *(uint32_t*)(void*)zext12247_normal74 = (ld12244_normal752 + ld12239_normal751);
        ld12255_normal753 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12255_normal753 + 0xD);
        goto L_bb_751_finally_after;
L_bb_751_finally_after:
        ld12211754 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12269755 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_755;
L_bb_755:
    ld12280756 = frame0.var_m18;
    ESI_95_076 = ld12280756;
    ESI_95_076_known77 = 1;
    EAX_933_0757 = add12269755;
    goto L_bb_756;
L_seh_try_end_102_3:
    __try {
        ESI_95_076 = ESI_92_066_known67 ? (ESI_92_066) : 0;
        ESI_95_076_known77 = ESI_92_066_known67;
        EAX_933_0757 = ld12211754;
        goto L_bb_756;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_754;
    }
L_bb_756:
    if (((unsigned)EAX_933_0757 == 10)) {
        goto L_bb_758;
    } else {
        goto L_bb_757;
    }
L_bb_757:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_933_0757;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12295758 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_759;
L_bb_758:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12308759 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_759;
L_bb_759:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A0U);
    call12321760 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A0U));
    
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
            ld12337761 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12341762 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12337761))));
            zext1234278 = ESI_95_076_known77 ? ((uint64_t)((uint32_t)(ESI_95_076))) : 0;
            zext1234278_known79 = ESI_95_076_known77;
            ld12345763 = *((uint32_t volatile*)((void*)zext1234278));
            zext1234980 = ESI_95_076_known77 ? ((uint64_t)((uint32_t)(ESI_95_076))) : 0;
            zext1234980_known81 = ESI_95_076_known77;
            *(uint32_t*)(void*)zext1234980 = (ld12345763 + ld12341762);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_764_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1136:
                goto seh_cleanup1137;
seh_cleanup1137:
                ld12374859 = frame0.var_m18;
                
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
seh_cleanup1145:
                        goto seh_cleanup1146;
seh_cleanup1146:
                        ld12433_nested858 = frame0.var_m8;
                        if (((unsigned)ld12433_nested858 == 0)) {
                            goto seh_cleanup1147;
                        } else {
                            goto seh_cleanup1149;
                        }
seh_cleanup1147:
                        goto seh_cleanup1148;
seh_cleanup1148:
                        goto seh_cleanup_done1150;
seh_cleanup1149:
                        frame0.var_m8 = (ld12433_nested858 + 1);
                        goto seh_cleanup1148;
seh_cleanup_done1150:;
                    }
                }
                goto seh_cleanup1138;
seh_cleanup1138:
                goto seh_cleanup1139;
seh_cleanup1139:
                ld12433_normal862 = frame0.var_m8;
                if (((unsigned)ld12433_normal862 == 0)) {
                    goto seh_cleanup1140;
                } else {
                    goto seh_cleanup1143;
                }
seh_cleanup1140:
                goto seh_cleanup1141;
seh_cleanup1141:
                goto seh_cleanup1142;
seh_cleanup1142:
                frame0.var_m8 += 1;
                ld12409860 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12414861 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12374859)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12374859))) = (ld12414861 + ld12409860);
                goto seh_cleanup_done1144;
seh_cleanup1143:
                frame0.var_m8 = (ld12433_normal862 + 1);
                goto seh_cleanup1141;
seh_cleanup_done1144:;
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
            frame0.var_m8 = 0;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_767_normal_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1153:
                goto seh_cleanup1154;
seh_cleanup1154:
                ld12433863 = frame0.var_m8;
                if (((unsigned)ld12433863 == 0)) {
                    goto seh_cleanup1155;
                } else {
                    goto seh_cleanup1157;
                }
seh_cleanup1155:
                goto seh_cleanup1156;
seh_cleanup1156:
                goto seh_cleanup_done1158;
seh_cleanup1157:
                frame0.var_m8 = (ld12433863 + 1);
                goto seh_cleanup1156;
seh_cleanup_done1158:;
            }
        }
L_bb_766_finally_after_normal:
        ld12393_normal764 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12393_normal764 + 1);
        ld12405_normal765 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12409_normal766 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12405_normal765))));
        zext12411_normal82 = ESI_95_076_known77 ? ((uint64_t)((uint32_t)(ESI_95_076))) : 0;
        zext12411_normal82_known83 = ESI_95_076_known77;
        ld12414_normal767 = *((uint32_t volatile*)((void*)zext12411_normal82));
        zext12418_normal84 = ESI_95_076_known77 ? ((uint64_t)((uint32_t)(ESI_95_076))) : 0;
        zext12418_normal84_known85 = ESI_95_076_known77;
        *(uint32_t*)(void*)zext12418_normal84 = (ld12414_normal767 + ld12409_normal766);
        goto L_bb_762_finally_after;
L_bb_767_normal_normal:
        ld12427_normal_normal768 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12433_normal_normal769 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12433_normal_normal769 == 0)) {
            goto L_bb_766_finally_after_normal;
        } else {
            goto L_bb_768_normal_normal;
        }
L_bb_768_normal_normal:
        frame0.var_m8 = (ld12433_normal_normal769 + 1);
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
    ld12367770 = frame0.var_m8;
    EAX_954_0772 = ld12367770;
    goto L_bb_772;
L_bb_771:
    add12454771 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_954_0772 = add12454771;
    goto L_bb_772;
L_bb_772:
    if (((unsigned)EAX_954_0772 == 2)) {
        goto L_bb_774;
    } else {
        goto L_bb_773;
    }
L_bb_773:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_954_0772;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12474773 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_775;
L_bb_774:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12487774 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_775;
L_bb_775:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B0U);
    call12500775 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B0U));
    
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
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            frame0.var_mF4 = 0;
            frame0.var_mF8 = -1073741675;
            ld12527776 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld12532777 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld12537778 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld12527776, ld12532777, (const uintptr_t *)(uintptr_t)(ld12537778));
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
seh_cleanup1159:
                goto seh_cleanup1160;
seh_cleanup1160:
                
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
seh_cleanup1169:
                        goto seh_cleanup1170;
seh_cleanup1170:
                        ld12648_nested864 = frame0.var_m8;
                        if (((unsigned)ld12648_nested864 == 0)) {
                            goto seh_cleanup1171;
                        } else {
                            goto seh_cleanup1173;
                        }
seh_cleanup1171:
                        goto seh_cleanup1172;
seh_cleanup1172:
                        goto seh_cleanup_done1174;
seh_cleanup1173:
                        frame0.var_m8 = (ld12648_nested864 + 1);
                        goto seh_cleanup1172;
seh_cleanup_done1174:;
                    }
                }
                goto seh_cleanup1161;
seh_cleanup1161:
                goto seh_cleanup1162;
seh_cleanup1162:
                ld12648_normal868 = frame0.var_m8;
                if (((unsigned)ld12648_normal868 == 0)) {
                    goto seh_cleanup1163;
                } else {
                    goto seh_cleanup1167;
                }
seh_cleanup1163:
                goto seh_cleanup1164;
seh_cleanup1164:
                goto seh_cleanup1165;
seh_cleanup1165:
                frame0.var_m8 += 1;
                *(uint32_t *)((char*)&frame0 + 36) = 0;
                *(uint32_t *)((char*)&frame0 + 32) = 0;
                frame0.var_mF4 = 0;
                frame0.var_mF8 = -1073741675;
                ld12618865 = *(uint32_t *)((char*)&frame0 + 32);
                ld12623866 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld12618865, (const uintptr_t *)(uintptr_t)(ld12623866));
                goto seh_cleanup1166;
seh_cleanup1166:
                goto seh_cleanup_done1168;
seh_cleanup1167:
                frame0.var_m8 = (ld12648_normal868 + 1);
                goto seh_cleanup1164;
seh_cleanup_done1168:;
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
            frame0.var_m8 = 0;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_784_normal_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1177:
                goto seh_cleanup1178;
seh_cleanup1178:
                ld12648869 = frame0.var_m8;
                if (((unsigned)ld12648869 == 0)) {
                    goto seh_cleanup1179;
                } else {
                    goto seh_cleanup1181;
                }
seh_cleanup1179:
                goto seh_cleanup1180;
seh_cleanup1180:
                goto seh_cleanup_done1182;
seh_cleanup1181:
                frame0.var_m8 = (ld12648869 + 1);
                goto seh_cleanup1180;
seh_cleanup_done1182:;
            }
        }
L_bb_783_finally_after_normal:
        ld12591_normal780 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12591_normal780 + 1);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld12613_normal781 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld12618_normal782 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld12623_normal783 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld12613_normal781, ld12618_normal782, (const uintptr_t *)(uintptr_t)(ld12623_normal783));
        goto L_bb_779;
L_bb_784_normal_normal:
        ld12648_normal_normal785 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12648_normal_normal785 == 0)) {
            goto L_bb_783_finally_after_normal;
        } else {
            goto L_bb_785_normal_normal;
        }
L_bb_785_normal_normal:
        frame0.var_m8 = (ld12648_normal_normal785 + 1);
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
    ld12571786 = frame0.var_m8;
    EAX_973_0788 = ld12571786;
    goto L_bb_789;
L_bb_788:
    add12669787 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_973_0788 = add12669787;
    goto L_bb_789;
L_bb_789:
    if (((unsigned)EAX_973_0788 == 2)) {
        goto L_bb_791;
    } else {
        goto L_bb_790;
    }
L_bb_790:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_973_0788;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12689789 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_792;
L_bb_791:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12702790 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_792;
L_bb_792:
    call12713791 = sub_4046B0();
    call12723792 = sub_404B40();
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75C0U);
    call12735793 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75C0U));
    goto L_bb_793;
L_bb_793:
    return 0;
L_bb_794:
    ld12775794 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))) = (ld12775794 + 1);
    *(uint32_t *)((char*)&frame0 + 36) = 1;
    add12786795 = EBP_57_0227 + -104;
    *(uint32_t *)((char*)&frame0 + 32) = add12786795;
    _longjmpex((int32_t *)(uintptr_t)(add12786795), 1);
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
        ld12801796 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))) = (ld12801796 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_798_normal;
    } __finally {
        if (!neverd_seh_normal) {
            ld12824814 = frame0.var_m8;
            frame0.var_m8 = (ld12824814 + 1);
            *(uint32_t *)((char*)&frame0 + 36) = 1;
            *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
            __builtin_unreachable();
        }
    }
L_bb_798_normal:
    ld12824_normal797 = frame0.var_m8;
    goto L_bb_799_normal;
L_bb_799_normal:
    frame0.var_m8 = (ld12824_normal797 + 1);
    *(uint32_t *)((char*)&frame0 + 36) = 1;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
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
            ld12866798 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C)))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0227 + 0x6C))) = (ld12866798 + 1);
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            frame0.var_mF4 = 0;
            frame0.var_mF8 = -1073741675;
            ld12888799 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld12893800 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld12898801 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld12888799, ld12893800, (const uintptr_t *)(uintptr_t)(ld12898801));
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
                frame0.var_m8 += 1;
                *(uint32_t *)((char*)&frame0 + 36) = 1;
                *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
                __builtin_unreachable();
            }
        }
L_bb_805_normal:
        ld12934_normal803 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12934_normal803 + 1);
        *(uint32_t*)((char*)&frame0 + 36) = 1;
        *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
        _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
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
                ld12985804 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld12985804 + 1);
                *(uint32_t*)((char*)&frame0 + 36) = (uint32_t)(uintptr_t)(&frame0.var_m8);
                *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                sub_4011B0((uint32_t)(uintptr_t)(((char*)&frame0 + 52)), (uint32_t)(uintptr_t)(&frame0.var_m8));
                neverd_seh_normal = 1;
                goto L_bb_812_seh_level_38;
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
                    frame0.var_m8 += 1;
                }
            }
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 1;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_244;
    }
L_seh_try_begin_39_0:
    EBP_201_0806 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_912_0807 = (uint32_t)(uintptr_t)(((char*)&frame0 + 32));
    goto L_bb_813;
L_seh_try_begin_39_1:
    EBP_201_0806 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_912_0807 = (uint32_t)(uintptr_t)(((char*)&frame0 + 40));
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
                    ld13027808 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_201_0806 + 0x6C)))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_201_0806 + 0x6C))) = (ld13027808 + 1);
                    add13035809 = EBP_201_0806 + 0x6C;
                    sub13037810 = ESP_912_0807 - 4;
                    *(uint32_t*)(void*)sub13037810 = add13035809;
                    add13041811 = EBP_201_0806 + -104;
                    *(uint32_t*)(void*)(sub13037810 - 4) = add13041811;
                    call1305413764812 = sub_4011B0(add13041811, add13035809);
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
                        frame0.var_m8 += 1;
                    }
                }
            } __finally {
                if (!neverd_seh_normal) {
                    ld13080871 = frame0.var_m8;
                    frame0.var_m8 = (ld13080871 + 1);
                    *(uint32_t *)((char*)&frame0 + 36) = 1;
                    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_819_normal:
            neverd_seh_normal = 0;
            frame0.var_m8 = (call1305413764812 + 1);
            *(uint32_t*)((char*)&frame0 + 36) = 1;
            *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
            __builtin_unreachable();
L_bb_819_normal_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 1;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_254;
    }
}

uint32_t sub_403C90(uint32_t arg0) { if(!arg0)ExitProcess(49);
 int r=printf("%s",(const char*)arg0);fflush(0);return r;}

uint32_t sub_403CB0() {
    uint32_t call0;

    call0 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75E8U));
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403CD0, 0x403D7D) */
void sub_403CD0(uint32_t arg0, uint32_t arg1) {
    void* memptr976;
    uint32_t ld980;
    uint32_t ld112_normal1;
    void* memptr118_normal7;
    uint32_t ld119_normal2;
    uint32_t ld126_normal3;
    uint32_t ld1528;
    void* memptr1609;
    void* memptr11810;
    uint32_t ld11911;
    void* memptr12512;
    uint32_t arg0_filter13;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

L_frame_setup:
    arg0_filter13 = arg0;
    __try {
L_seh_try_begin_1_0:
        __try {
L_bb_3:
            frame0.var_m20 = 1;
            memptr976 = (void*)arg1;
            ld980 = *((uint32_t volatile*)(memptr976));
            *(uint32_t*)memptr976 = (ld980 + 1);
            frame0.var_m20 = 0;
        } __finally {
            if (AbnormalTermination()) {
                if (!(frame0.var_m20)) {
                    goto L_bb_9;
                }
                memptr11810 = (void*)arg0;
                ld11911 = *(uint32_t *)memptr11810;
                if ((unsigned)ld11911 == 1) {
                    goto L_bb_7;
                } else {
                    goto L_bb_8;
                }
L_bb_8:
                memptr12512 = (void*)arg1;
                *(uint32_t *)memptr12512 += 1;
L_bb_9:
                goto seh_finally_end16; /* __finally */
L_bb_7:
                *(uint32_t *)memptr11810 = 2;
                /* __finally */
seh_finally_end16:;
            }
        }
        ld112_normal1 = *((uint32_t volatile*)(&frame0.var_m20));
        if (!(ld112_normal1)) {
            goto L_bb_4_finally_after;
        }
        memptr118_normal7 = (void*)arg0;
        ld119_normal2 = *((uint32_t volatile*)(memptr118_normal7));
        if ((unsigned)ld119_normal2 == 1) {
            *(uint32_t*)memptr118_normal7 = 2;
        } else {
            ld126_normal3 = *((uint32_t volatile*)(memptr976));
            *(uint32_t*)memptr976 = (ld126_normal3 + 1);
        }
L_bb_4_finally_after:
    } __except ((int32_t)sub_403CD0_seh_filter_4209986((void *)GetExceptionInformation(), &arg0_filter13, &frame0)) {
L_bb_13:
        ld1528 = *(uint32_t *)((void*)arg0);
        if ((unsigned)ld1528 != 2) {
            memptr1609 = (void*)arg1;
            *(uint32_t *)memptr1609 += 1;
        }
        goto L_bb_15;
    }
L_bb_15:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403D80, 0x403E23) */
void sub_403D80(uint32_t arg0, uint32_t arg1) {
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
                sub_403CB0();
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
        sub_403CB0();
        goto L_bb_15;
L_bb_8_normal:
        ld127_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld127_normal8 + 1);
        goto L_bb_15;
    } __except ((int32_t)sub_403D80_seh_filter_4210162((void *)GetExceptionInformation(), &arg0_filter13, &frame0)) {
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
 * code=[0x403E30, 0x403F33) */
void sub_403E30(uint32_t arg0, uint32_t arg1) {
    void* memptr1334;
    uint32_t ld1345;
    uint32_t ld155_normal6;
    void* memptr161_normal7;
    uint32_t ld162_normal8;
    uint32_t ld199_normal9;
    uint32_t ld209_normal10;
    void* memptr217_normal11;
    uint32_t ld218_normal12;
    uint32_t ld226_normal13;
    uint32_t ld209_local_unwind14;
    void* memptr217_local_unwind15;
    uint32_t ld218_local_unwind16;
    void* memptr225_local_unwind17;
    uint32_t ld226_local_unwind18;
    void* memptr25119;
    void* memptr21720;
    uint32_t ld21821;
    void* memptr22522;
    void* memptr16123;
    uint32_t ld16224;
    void* memptr19825;
    uint32_t arg0_filter26;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter26 = arg0;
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
                memptr1334 = (void*)arg1;
                ld1345 = *((uint32_t volatile*)(memptr1334));
                *(uint32_t*)memptr1334 = (ld1345 + 1);
                frame0.var_m20 = 0;
                neverd_seh_normal = 1;
                goto L_bb_7_normal;
            } __finally {
                if (!neverd_seh_normal) {
seh_cleanup27:
                    if (((unsigned)frame0.var_m20 == 0)) {
                        goto seh_cleanup28;
                    } else {
                        goto seh_cleanup29;
                    }
seh_cleanup28:
                    goto seh_cleanup_done32;
seh_cleanup29:
                    memptr16123 = (void*)arg0;
                    ld16224 = *(uint32_t *)memptr16123;
                    if (((unsigned)ld16224 == 3)) {
                        goto seh_cleanup30;
                    } else {
                        goto seh_cleanup31;
                    }
seh_cleanup30:
                    *(uint32_t *)memptr16123 = 6;
                    neverd_seh_normal = 1;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_bb_15_local_unwind;
                    #endif
seh_cleanup31:
                    memptr19825 = (void*)arg1;
                    *(uint32_t *)memptr19825 += 1;
                    goto seh_cleanup28;
seh_cleanup_done32:;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
L_bb_7_normal:
            neverd_seh_normal = 0;
            ld155_normal6 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld155_normal6 == 0)) {
                goto L_bb_5_finally_after;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            memptr161_normal7 = (void*)arg0;
            ld162_normal8 = *((uint32_t volatile*)(memptr161_normal7));
            if (((unsigned)ld162_normal8 == 3)) {
                goto L_bb_9_normal;
            } else {
                goto L_bb_13_normal;
            }
L_bb_9_normal:
            *(uint32_t*)memptr161_normal7 = 6;
            neverd_seh_normal = 1;
            goto L_bb_15_local_unwind;
L_bb_13_normal:
            ld199_normal9 = *((uint32_t volatile*)(memptr1334));
            *(uint32_t*)memptr1334 = (ld199_normal9 + 1);
            goto L_bb_5_finally_after;
L_bb_5_finally_after:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_15_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup34:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup35;
                } else {
                    goto seh_cleanup36;
                }
seh_cleanup35:
                goto seh_cleanup_done39;
seh_cleanup36:
                memptr21720 = (void*)arg0;
                ld21821 = *(uint32_t *)memptr21720;
                if (((unsigned)ld21821 == 6)) {
                    goto seh_cleanup37;
                } else {
                    goto seh_cleanup38;
                }
seh_cleanup37:
                *(uint32_t *)memptr21720 = 9;
                goto seh_cleanup_done39;
seh_cleanup38:
                memptr22522 = (void*)arg1;
                *(uint32_t *)memptr22522 += 1;
                goto seh_cleanup35;
seh_cleanup_done39:;
            }
        }
L_bb_15_normal:
        ld209_normal10 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld209_normal10 == 0)) {
            goto L_common_ret;
        } else {
            goto L_bb_16_normal;
        }
L_bb_16_normal:
        memptr217_normal11 = (void*)arg0;
        ld218_normal12 = *((uint32_t volatile*)(memptr217_normal11));
        if (((unsigned)ld218_normal12 == 6)) {
            goto L_bb_17_normal;
        } else {
            goto L_bb_18_normal;
        }
L_bb_17_normal:
        *(uint32_t*)memptr217_normal11 = 9;
        goto L_common_ret;
L_bb_18_normal:
        ld226_normal13 = *((uint32_t volatile*)(memptr1334));
        *(uint32_t*)memptr1334 = (ld226_normal13 + 1);
        goto L_common_ret;
L_bb_15_local_unwind:
        ld209_local_unwind14 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld209_local_unwind14 == 0)) {
            goto L_common_ret;
        } else {
            goto L_bb_16_local_unwind;
        }
L_bb_16_local_unwind:
        memptr217_local_unwind15 = (void*)arg0;
        ld218_local_unwind16 = *((uint32_t volatile*)(memptr217_local_unwind15));
        if (((unsigned)ld218_local_unwind16 == 6)) {
            goto L_bb_17_local_unwind;
        } else {
            goto L_bb_18_local_unwind;
        }
L_bb_17_local_unwind:
        *(uint32_t*)memptr217_local_unwind15 = 9;
        goto L_common_ret;
L_bb_18_local_unwind:
        memptr225_local_unwind17 = (void*)arg1;
        ld226_local_unwind18 = *((uint32_t volatile*)(memptr225_local_unwind17));
        *(uint32_t*)memptr225_local_unwind17 = (ld226_local_unwind18 + 1);
        goto L_common_ret;
    } __except ((int32_t)sub_403E30_seh_filter_4210431((void *)GetExceptionInformation(), &arg0_filter26, &frame0)) {
        goto L_bb_23;
    }
L_common_ret:
    return;
L_bb_23:
    memptr25119 = (void*)arg1;
    *(uint32_t *)memptr25119 += 1;
    goto L_common_ret;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403F40, 0x404045) */
void sub_403F40(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1382;
    uint32_t ld159_normal3;
    uint32_t ld166_normal4;
    uint32_t ld203_normal5;
    uint32_t ld214_normal6;
    uint32_t ld223_normal7;
    uint32_t ld234_normal9;
    uint32_t ld214_local_unwind10;
    uint32_t ld223_local_unwind11;
    uint32_t ld234_local_unwind13;
    uint32_t ld25814;
    uint32_t ld22315;
    uint32_t ld23417;
    uint32_t ld16618;
    uint32_t ld20319;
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
                ld1382 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1382 + 1);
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
                    ld16618 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld16618 != 4)) {
                        goto seh_cleanup25;
                    } else {
                        goto seh_cleanup26;
                    }
seh_cleanup25:
                    ld20319 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld20319 + 1);
                    goto seh_cleanup23;
seh_cleanup26:
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 8;
                    neverd_seh_normal = 1;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_bb_15_local_unwind;
                    #endif
seh_cleanup_done27:;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
L_bb_7_normal:
            neverd_seh_normal = 0;
            ld159_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld159_normal3 == 0)) {
                goto L_bb_6;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld166_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld166_normal4 != 4)) {
                goto L_bb_13_normal;
            } else {
                goto L_bb_9_normal;
            }
L_bb_9_normal:
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 8;
            neverd_seh_normal = 1;
            goto L_bb_15_local_unwind;
L_bb_13_normal:
            ld203_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld203_normal5 + 1);
            goto L_bb_6;
L_bb_6:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_15_normal;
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
                goto seh_cleanup_done36;
seh_cleanup32:
                ld22315 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld22315 != 8)) {
                    goto seh_cleanup33;
                } else {
                    goto seh_cleanup34;
                }
seh_cleanup33:
                ld23417 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld23417 + 1);
                goto seh_cleanup31;
seh_cleanup34:
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0xC;
                sub_403CB0();
                goto seh_cleanup35;
seh_cleanup35:
                goto seh_cleanup_done36;
seh_cleanup_done36:;
            }
        }
L_bb_15_normal:
        ld214_normal6 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld214_normal6 == 0)) {
            goto L_bb_24;
        } else {
            goto L_bb_16_normal;
        }
L_bb_16_normal:
        ld223_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld223_normal7 != 8)) {
            goto L_bb_18_normal;
        } else {
            goto L_bb_17_normal;
        }
L_bb_17_normal:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0xC;
        sub_403CB0();
        goto L_bb_24;
L_bb_18_normal:
        ld234_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld234_normal9 + 1);
        goto L_bb_24;
L_bb_15_local_unwind:
        ld214_local_unwind10 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld214_local_unwind10 == 0)) {
            goto L_bb_12;
        } else {
            goto L_bb_16_local_unwind;
        }
L_bb_16_local_unwind:
        ld223_local_unwind11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld223_local_unwind11 != 8)) {
            goto L_bb_18_local_unwind;
        } else {
            goto L_bb_17_local_unwind;
        }
L_bb_17_local_unwind:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0xC;
        sub_403CB0();
        goto L_bb_12;
L_bb_18_local_unwind:
        ld234_local_unwind13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld234_local_unwind13 + 1);
        goto L_bb_12;
    } __except ((int32_t)sub_403F40_seh_filter_4210708((void *)GetExceptionInformation(), &arg0_filter20, &frame0)) {
        goto L_bb_21;
    }
L_bb_12:
    return;
L_bb_21:
    ld25814 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld25814 + 1);
    goto L_bb_24;
L_bb_24:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404050, 0x404134) */
void sub_404050(uint32_t arg0, uint32_t arg1) {
    void* memptr1152;
    uint32_t ld1163;
    uint32_t ld137_normal4;
    void* memptr143_normal5;
    uint32_t ld144_normal6;
    uint32_t ld151_normal7;
    uint32_t ld161_normal8;
    void* memptr169_normal9;
    uint32_t ld170_normal10;
    uint32_t ld178_normal11;
    void* memptr20312;
    void* memptr16913;
    uint32_t ld17014;
    void* memptr17715;
    void* memptr14316;
    uint32_t ld14417;
    void* memptr15018;
    uint32_t arg0_filter19;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter19 = arg0;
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
seh_cleanup20:
                    if (((unsigned)frame0.var_m20 == 0)) {
                        goto seh_cleanup21;
                    } else {
                        goto seh_cleanup22;
                    }
seh_cleanup21:
                    goto seh_cleanup_done25;
seh_cleanup22:
                    memptr14316 = (void*)arg0;
                    ld14417 = *(uint32_t *)memptr14316;
                    if (((unsigned)ld14417 == 5)) {
                        goto seh_cleanup23;
                    } else {
                        goto seh_cleanup24;
                    }
seh_cleanup23:
                    *(uint32_t *)memptr14316 = 10;
                    goto seh_cleanup_done25;
seh_cleanup24:
                    memptr15018 = (void*)arg1;
                    *(uint32_t *)memptr15018 += 1;
                    goto seh_cleanup21;
seh_cleanup_done25:;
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
            if (((unsigned)ld144_normal6 == 5)) {
                goto L_bb_9_normal;
            } else {
                goto L_bb_10_normal;
            }
L_bb_9_normal:
            *(uint32_t*)memptr143_normal5 = 10;
            goto L_bb_5_finally_after;
L_bb_10_normal:
            ld151_normal7 = *((uint32_t volatile*)(memptr1152));
            *(uint32_t*)memptr1152 = (ld151_normal7 + 1);
            goto L_bb_5_finally_after;
L_bb_5_finally_after:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_12_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup27:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup28;
                } else {
                    goto seh_cleanup29;
                }
seh_cleanup28:
                goto seh_cleanup_done32;
seh_cleanup29:
                memptr16913 = (void*)arg0;
                ld17014 = *(uint32_t *)memptr16913;
                if (((unsigned)ld17014 == 10)) {
                    goto seh_cleanup30;
                } else {
                    goto seh_cleanup31;
                }
seh_cleanup30:
                *(uint32_t *)memptr16913 = 0xF;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_23;
                #endif
seh_cleanup31:
                memptr17715 = (void*)arg1;
                *(uint32_t *)memptr17715 += 1;
                goto seh_cleanup28;
seh_cleanup_done32:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_12_normal:
        ld161_normal8 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld161_normal8 == 0)) {
            goto L_bb_23;
        } else {
            goto L_bb_13_normal;
        }
L_bb_13_normal:
        memptr169_normal9 = (void*)arg0;
        ld170_normal10 = *((uint32_t volatile*)(memptr169_normal9));
        if (((unsigned)ld170_normal10 == 10)) {
            goto L_bb_14_normal;
        } else {
            goto L_bb_15_normal;
        }
L_bb_14_normal:
        *(uint32_t*)memptr169_normal9 = 0xF;
        goto L_bb_23;
L_bb_15_normal:
        ld178_normal11 = *((uint32_t volatile*)(memptr1152));
        *(uint32_t*)memptr1152 = (ld178_normal11 + 1);
        goto L_bb_23;
    } __except ((int32_t)sub_404050_seh_filter_4210943((void *)GetExceptionInformation(), &arg0_filter19, &frame0)) {
        goto L_bb_21;
    }
L_bb_21:
    memptr20312 = (void*)arg1;
    *(uint32_t *)memptr20312 += 1;
    goto L_bb_23;
L_bb_23:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404140, 0x404225) */
void sub_404140(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1192;
    uint32_t ld140_normal3;
    uint32_t ld147_normal4;
    uint32_t ld154_normal5;
    uint32_t ld165_normal6;
    uint32_t ld174_normal7;
    uint32_t ld185_normal9;
    uint32_t ld20910;
    uint32_t ld17411;
    uint32_t ld18513;
    uint32_t ld14714;
    uint32_t ld15415;
    uint32_t arg0_filter16;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter16 = arg0;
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
seh_cleanup17:
                    goto seh_cleanup18;
seh_cleanup18:
                    if (((unsigned)frame0.var_m20 == 0)) {
                        goto seh_cleanup19;
                    } else {
                        goto seh_cleanup20;
                    }
seh_cleanup19:
                    goto seh_cleanup_done23;
seh_cleanup20:
                    ld14714 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld14714 != 6)) {
                        goto seh_cleanup21;
                    } else {
                        goto seh_cleanup22;
                    }
seh_cleanup21:
                    ld15415 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld15415 + 1);
                    goto seh_cleanup19;
seh_cleanup22:
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0xC;
                    goto seh_cleanup_done23;
seh_cleanup_done23:;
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
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0xC;
            goto L_bb_6;
L_bb_10_normal:
            ld154_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld154_normal5 + 1);
            goto L_bb_6;
L_bb_6:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_12_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup25:
                goto seh_cleanup26;
seh_cleanup26:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup27;
                } else {
                    goto seh_cleanup28;
                }
seh_cleanup27:
                goto seh_cleanup_done33;
seh_cleanup28:
                ld17411 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld17411 != 0xC)) {
                    goto seh_cleanup29;
                } else {
                    goto seh_cleanup30;
                }
seh_cleanup29:
                ld18513 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld18513 + 1);
                goto seh_cleanup27;
seh_cleanup30:
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0x12;
                sub_403CB0();
                goto seh_cleanup31;
seh_cleanup31:
                goto seh_cleanup32;
seh_cleanup32:
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_22;
                #endif
seh_cleanup_done33:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_12_normal:
        ld165_normal6 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld165_normal6 == 0)) {
            goto L_bb_22;
        } else {
            goto L_bb_13_normal;
        }
L_bb_13_normal:
        ld174_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld174_normal7 != 0xC)) {
            goto L_bb_15_normal;
        } else {
            goto L_bb_14_normal;
        }
L_bb_14_normal:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0x12;
        sub_403CB0();
        goto L_bb_22;
L_bb_15_normal:
        ld185_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld185_normal9 + 1);
        goto L_bb_22;
    } __except ((int32_t)sub_404140_seh_filter_4211188((void *)GetExceptionInformation(), &arg0_filter16, &frame0)) {
        goto L_bb_18;
    }
L_bb_18:
    ld20910 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld20910 + 1);
    goto L_bb_22;
L_bb_22:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404230, 0x40434E) */
void sub_404230(uint32_t arg0, uint32_t arg1) {
    void* memptr1414;
    uint32_t ld1425;
    uint32_t ld158_normal6;
    void* memptr164_normal7;
    uint32_t ld165_normal8;
    uint32_t ld173_normal9;
    void* memptr20210;
    uint32_t ld20311;
    uint32_t ld227_normal12;
    void* memptr235_normal13;
    uint32_t ld236_normal14;
    void* memptr243_normal15;
    uint32_t ld244_normal16;
    void* memptr27017;
    void* memptr23518;
    uint32_t ld23619;
    void* memptr24320;
    void* memptr16421;
    uint32_t ld16522;
    void* memptr17223;
    uint32_t arg0_filter31524;
    uint32_t arg0_filter25;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter31524 = arg0;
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
                    memptr1414 = (void*)arg1;
                    ld1425 = *((uint32_t volatile*)(memptr1414));
                    *(uint32_t*)memptr1414 = (ld1425 + 1);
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
                        memptr16421 = (void*)arg0;
                        ld16522 = *(uint32_t *)memptr16421;
                        if (((unsigned)ld16522 == 7)) {
                            goto seh_cleanup29;
                        } else {
                            goto seh_cleanup30;
                        }
seh_cleanup29:
                        *(uint32_t *)memptr16421 = 0xE;
                        memptr17223 = (void*)arg1;
                        *(uint32_t *)memptr17223 += 1;
                        goto seh_cleanup_done31;
seh_cleanup30:
                        *(uint32_t *)memptr16421 = (ld16522 + 10);
                        goto seh_cleanup27;
seh_cleanup_done31:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld158_normal6 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld158_normal6 == 0)) {
                    goto L_bb_15;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                memptr164_normal7 = (void*)arg0;
                ld165_normal8 = *((uint32_t volatile*)(memptr164_normal7));
                if (((unsigned)ld165_normal8 == 7)) {
                    goto L_bb_9_normal;
                } else {
                    goto L_bb_10_normal;
                }
L_bb_9_normal:
                *(uint32_t*)memptr164_normal7 = 0xE;
                ld173_normal9 = *((uint32_t volatile*)(memptr1414));
                *(uint32_t*)memptr1414 = (ld173_normal9 + 1);
                goto L_bb_15;
L_bb_10_normal:
                *(uint32_t*)memptr164_normal7 = (ld165_normal8 + 10);
                goto L_bb_15;
            } __except ((int32_t)sub_404230_seh_filter_4211395((void *)GetExceptionInformation(), &arg0_filter25, &frame0)) {
                goto L_bb_13;
            }
L_bb_13:
            memptr20210 = (void*)arg1;
            ld20311 = *((uint32_t volatile*)(memptr20210));
            *(uint32_t*)memptr20210 = (ld20311 + 1);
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
                memptr23518 = (void*)arg0;
                ld23619 = *(uint32_t *)memptr23518;
                if (((unsigned)ld23619 == 0x1C)) {
                    goto seh_cleanup36;
                } else {
                    goto seh_cleanup37;
                }
seh_cleanup36:
                *(uint32_t *)memptr23518 = 0x23;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_28;
                #endif
seh_cleanup37:
                memptr24320 = (void*)arg1;
                *(uint32_t *)memptr24320 += 1;
                goto seh_cleanup34;
seh_cleanup_done38:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_17_normal:
        ld227_normal12 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld227_normal12 == 0)) {
            goto L_bb_28;
        } else {
            goto L_bb_18_normal;
        }
L_bb_18_normal:
        memptr235_normal13 = (void*)arg0;
        ld236_normal14 = *((uint32_t volatile*)(memptr235_normal13));
        if (((unsigned)ld236_normal14 == 0x1C)) {
            goto L_bb_19_normal;
        } else {
            goto L_bb_20_normal;
        }
L_bb_19_normal:
        *(uint32_t*)memptr235_normal13 = 0x23;
        goto L_bb_28;
L_bb_20_normal:
        memptr243_normal15 = (void*)arg1;
        ld244_normal16 = *((uint32_t volatile*)(memptr243_normal15));
        *(uint32_t*)memptr243_normal15 = (ld244_normal16 + 1);
        goto L_bb_28;
    } __except ((int32_t)sub_404230_seh_filter_4211481((void *)GetExceptionInformation(), &arg0_filter31524, &frame0)) {
        goto L_bb_26;
    }
L_bb_26:
    memptr27017 = (void*)arg1;
    *(uint32_t *)memptr27017 += 1;
    goto L_bb_28;
L_bb_28:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404350, 0x40446F) */
void sub_404350(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1452;
    uint32_t ld161_normal3;
    uint32_t ld168_normal4;
    uint32_t ld176_normal5;
    uint32_t ld2066;
    uint32_t ld231_normal7;
    uint32_t ld240_normal8;
    uint32_t ld252_normal10;
    uint32_t ld27711;
    uint32_t ld24012;
    uint32_t ld25214;
    uint32_t ld16815;
    uint32_t ld17616;
    uint32_t arg0_filter31917;
    uint32_t arg0_filter18;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter31917 = arg0;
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_27;
        #endif
        __try {
            __try {
                frame0.var_m24 = 1;
                goto L_bb_5;
L_bb_5:
                __try {
                    frame0.var_m20 = 1;
                    ld1452 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1452 + 1);
                    goto L_bb_6;
L_bb_6:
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
                            goto seh_cleanup23;
                        }
seh_cleanup21:
                        goto seh_cleanup22;
seh_cleanup22:
                        goto seh_cleanup_done26;
seh_cleanup23:
                        ld16815 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld16815 != 8)) {
                            goto seh_cleanup24;
                        } else {
                            goto seh_cleanup25;
                        }
seh_cleanup24:
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld16815 + 10);
                        goto seh_cleanup22;
seh_cleanup25:
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0x10;
                        ld17616 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld17616 + 1);
                        goto seh_cleanup_done26;
seh_cleanup_done26:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld161_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld161_normal3 == 0)) {
                    goto L_bb_16;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld168_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld168_normal4 != 8)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0x10;
                ld176_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld176_normal5 + 1);
                goto L_bb_16;
L_bb_10_normal:
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld168_normal4 + 10);
                goto L_bb_16;
            } __except ((int32_t)sub_404350_seh_filter_4211683((void *)GetExceptionInformation(), &arg0_filter18, &frame0)) {
                goto L_bb_13;
            }
L_bb_13:
            ld2066 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld2066 + 1);
            goto L_bb_16;
L_bb_16:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_17_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup28:
                goto seh_cleanup29;
seh_cleanup29:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup30;
                } else {
                    goto seh_cleanup31;
                }
seh_cleanup30:
                goto seh_cleanup_done36;
seh_cleanup31:
                ld24012 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld24012 != 0x20)) {
                    goto seh_cleanup32;
                } else {
                    goto seh_cleanup33;
                }
seh_cleanup32:
                ld25214 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld25214 + 1);
                goto seh_cleanup30;
seh_cleanup33:
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0x28;
                sub_403CB0();
                goto seh_cleanup34;
seh_cleanup34:
                goto seh_cleanup35;
seh_cleanup35:
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_27;
                #endif
seh_cleanup_done36:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_17_normal:
        ld231_normal7 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld231_normal7 == 0)) {
            goto L_bb_27;
        } else {
            goto L_bb_18_normal;
        }
L_bb_18_normal:
        ld240_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld240_normal8 != 0x20)) {
            goto L_bb_20_normal;
        } else {
            goto L_bb_19_normal;
        }
L_bb_19_normal:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0x28;
        sub_403CB0();
        goto L_bb_27;
L_bb_20_normal:
        ld252_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld252_normal10 + 1);
        goto L_bb_27;
    } __except ((int32_t)sub_404350_seh_filter_4211774((void *)GetExceptionInformation(), &arg0_filter31917, &frame0)) {
        goto L_bb_23;
    }
L_bb_23:
    ld27711 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld27711 + 1);
    goto L_bb_27;
L_bb_27:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404470, 0x40458D) */
void sub_404470(uint32_t arg0, uint32_t arg1) {
    void* memptr1414;
    uint32_t ld1425;
    uint32_t ld158_normal6;
    void* memptr164_normal7;
    uint32_t ld165_normal8;
    uint32_t ld173_normal9;
    void* memptr20510;
    uint32_t ld20611;
    uint32_t ld230_normal12;
    void* memptr238_normal13;
    uint32_t ld239_normal14;
    void* memptr246_normal15;
    uint32_t ld247_normal16;
    void* memptr27017;
    void* memptr23818;
    uint32_t ld23919;
    void* memptr24620;
    void* memptr16421;
    uint32_t ld16522;
    void* memptr17223;
    uint32_t arg0_filter31324;
    uint32_t arg0_filter25;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter31324 = arg0;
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
                    memptr1414 = (void*)arg1;
                    ld1425 = *((uint32_t volatile*)(memptr1414));
                    *(uint32_t*)memptr1414 = (ld1425 + 1);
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
                        memptr16421 = (void*)arg0;
                        ld16522 = *(uint32_t *)memptr16421;
                        if (((unsigned)ld16522 == 9)) {
                            goto seh_cleanup29;
                        } else {
                            goto seh_cleanup30;
                        }
seh_cleanup29:
                        *(uint32_t *)memptr16421 = 0x12;
                        memptr17223 = (void*)arg1;
                        *(uint32_t *)memptr17223 += 1;
                        goto seh_cleanup_done31;
seh_cleanup30:
                        *(uint32_t *)memptr16421 = (ld16522 + 10);
                        goto seh_cleanup27;
seh_cleanup_done31:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld158_normal6 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld158_normal6 == 0)) {
                    goto L_bb_17;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                memptr164_normal7 = (void*)arg0;
                ld165_normal8 = *((uint32_t volatile*)(memptr164_normal7));
                if (((unsigned)ld165_normal8 == 9)) {
                    goto L_bb_9_normal;
                } else {
                    goto L_bb_10_normal;
                }
L_bb_9_normal:
                *(uint32_t*)memptr164_normal7 = 0x12;
                ld173_normal9 = *((uint32_t volatile*)(memptr1414));
                *(uint32_t*)memptr1414 = (ld173_normal9 + 1);
                goto L_bb_17;
L_bb_10_normal:
                *(uint32_t*)memptr164_normal7 = (ld165_normal8 + 10);
                goto L_bb_17;
            } __except ((int32_t)sub_404470_seh_filter_4211971((void *)GetExceptionInformation(), &arg0_filter25, &frame0)) {
                goto L_bb_15;
            }
L_bb_15:
            memptr20510 = (void*)arg1;
            ld20611 = *((uint32_t volatile*)(memptr20510));
            *(uint32_t*)memptr20510 = (ld20611 + 1);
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
                memptr23818 = (void*)arg0;
                ld23919 = *(uint32_t *)memptr23818;
                if (((unsigned)ld23919 == 0x24)) {
                    goto seh_cleanup36;
                } else {
                    goto seh_cleanup37;
                }
seh_cleanup36:
                *(uint32_t *)memptr23818 = 0x2D;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_27;
                #endif
seh_cleanup37:
                memptr24620 = (void*)arg1;
                *(uint32_t *)memptr24620 += 1;
                goto seh_cleanup34;
seh_cleanup_done38:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_19_normal:
        ld230_normal12 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld230_normal12 == 0)) {
            goto L_bb_27;
        } else {
            goto L_bb_20_normal;
        }
L_bb_20_normal:
        memptr238_normal13 = (void*)arg0;
        ld239_normal14 = *((uint32_t volatile*)(memptr238_normal13));
        if (((unsigned)ld239_normal14 == 0x24)) {
            goto L_bb_21_normal;
        } else {
            goto L_bb_22_normal;
        }
L_bb_21_normal:
        *(uint32_t*)memptr238_normal13 = 0x2D;
        goto L_bb_27;
L_bb_22_normal:
        memptr246_normal15 = (void*)arg1;
        ld247_normal16 = *((uint32_t volatile*)(memptr246_normal15));
        *(uint32_t*)memptr246_normal15 = (ld247_normal16 + 1);
        goto L_bb_27;
    } __except ((int32_t)sub_404470_seh_filter_4212060((void *)GetExceptionInformation(), &arg0_filter31324, &frame0)) {
        goto L_bb_25;
    }
L_bb_25:
    memptr27017 = (void*)arg1;
    *(uint32_t *)memptr27017 += 1;
    goto L_bb_27;
L_bb_27:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404590, 0x4046AF) */
void sub_404590(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1464;
    uint32_t ld162_normal5;
    uint32_t ld169_normal6;
    uint32_t ld180_normal8;
    uint32_t ld2099;
    uint32_t ld229_normal10;
    uint32_t ld238_normal11;
    uint32_t ld246_normal12;
    uint32_t ld27113;
    uint32_t ld23814;
    uint32_t ld24615;
    uint32_t ld16916;
    uint32_t ld18018;
    uint32_t arg0_filter31019;
    uint32_t arg0_filter20;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter31019 = arg0;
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_27;
        #endif
        __try {
            __try {
                frame0.var_m24 = 1;
                goto L_bb_5;
L_bb_5:
                __try {
                    frame0.var_m20 = 1;
                    ld1464 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1464 + 1);
                    goto L_bb_6;
L_bb_6:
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
                            goto seh_cleanup25;
                        }
seh_cleanup23:
                        goto seh_cleanup24;
seh_cleanup24:
                        goto seh_cleanup_done29;
seh_cleanup25:
                        ld16916 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld16916 != 10)) {
                            goto seh_cleanup26;
                        } else {
                            goto seh_cleanup27;
                        }
seh_cleanup26:
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld16916 + 10);
                        goto seh_cleanup24;
seh_cleanup27:
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0x14;
                        sub_403CB0();
                        goto seh_cleanup28;
seh_cleanup28:
                        ld18018 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld18018 + 1);
                        goto seh_cleanup_done29;
seh_cleanup_done29:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld162_normal5 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld162_normal5 == 0)) {
                    goto L_bb_16;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld169_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld169_normal6 != 10)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0x14;
                sub_403CB0();
                goto L_bb_9_normal_seh_cont;
L_bb_9_normal_seh_cont:
                ld180_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld180_normal8 + 1);
                goto L_bb_16;
L_bb_10_normal:
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld169_normal6 + 10);
                goto L_bb_16;
            } __except ((int32_t)sub_404590_seh_filter_4212264((void *)GetExceptionInformation(), &arg0_filter20, &frame0)) {
                goto L_bb_13;
            }
L_bb_13:
            ld2099 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld2099 + 1);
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
                ld23814 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld23814 != 0x28)) {
                    goto seh_cleanup35;
                } else {
                    goto seh_cleanup36;
                }
seh_cleanup35:
                ld24615 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld24615 + 1);
                goto seh_cleanup33;
seh_cleanup36:
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0x32;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_27;
                #endif
seh_cleanup_done37:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_17_normal:
        ld229_normal10 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld229_normal10 == 0)) {
            goto L_bb_27;
        } else {
            goto L_bb_18_normal;
        }
L_bb_18_normal:
        ld238_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld238_normal11 != 0x28)) {
            goto L_bb_20_normal;
        } else {
            goto L_bb_19_normal;
        }
L_bb_19_normal:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0x32;
        goto L_bb_27;
L_bb_20_normal:
        ld246_normal12 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld246_normal12 + 1);
        goto L_bb_27;
    } __except ((int32_t)sub_404590_seh_filter_4212350((void *)GetExceptionInformation(), &arg0_filter31019, &frame0)) {
        goto L_bb_23;
    }
L_bb_23:
    ld27113 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld27113 + 1);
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
    call0 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    frame0.var_m20 = 0;
    goto L_bb_2;
L_bb_2:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403CD0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_5;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_4;
    }
L_bb_4:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call3952 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call4245 = sub_403C90(_sink4);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7624U);
    call4316 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7624U));
    frame0.var_m20 = 0;
    goto L_bb_10;
L_bb_10:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403D80((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_14;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_12;
    }
L_bb_12:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call4608 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call49111 = sub_403C90(_sink7810);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7634U);
    call49812 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7634U));
    frame0.var_m20 = 0;
    goto L_bb_18;
L_bb_18:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403E30((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_22;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_20;
    }
L_bb_20:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call52714 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call55817 = sub_403C90(_sink7916);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7644U);
    call56518 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7644U));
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
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call59420 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call62523 = sub_403C90(_sink8022);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7654U);
    call63224 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7654U));
    frame0.var_m20 = 0;
    goto L_bb_34;
L_bb_34:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404050((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_38;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_36;
    }
L_bb_36:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call66126 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call69229 = sub_403C90(_sink8128);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7664U);
    call69930 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7664U));
    frame0.var_m20 = 0;
    goto L_bb_42;
L_bb_42:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404140((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_46;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_44;
    }
L_bb_44:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call72832 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call75935 = sub_403C90(_sink8234);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7674U);
    call76636 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7674U));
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
    call79538 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call82641 = sub_403C90(_sink8340);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7684U);
    call83342 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7684U));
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
    call86244 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call89347 = sub_403C90(_sink8446);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7694U);
    call90048 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7694U));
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
    call92950 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call96053 = sub_403C90(_sink8552);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76A4U);
    call96754 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76A4U));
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
    call99656 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call105159 = sub_403C90(_sink8658);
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
    uint32_t sel3321;
    uint32_t call34015;
    uint32_t call34616;
    uint32_t sel3772;
    uint32_t call38518;
    uint32_t call39119;
    uint32_t call40920;
    uint32_t sel4233;
    uint32_t call43121;
    uint32_t call43722;
    uint32_t call44023;
    uint32_t sel4494;
    uint32_t call45724;
    uint32_t call46325;
    uint32_t sel4955;
    uint32_t call50327;
    uint32_t call50928;
    uint32_t call52729;
    uint32_t sel5436;
    uint32_t call55030;
    uint32_t call55631;
    uint32_t ld58433;
    uint32_t _sink34;
    uint32_t call60335;
    uint32_t call60936;
    uint32_t call61537;
    uint32_t call62138;
    uint32_t ld64940;
    uint32_t _sink6341;
    uint32_t call66942;
    uint32_t call67543;
    uint32_t call68144;
    uint32_t call68745;
    uint32_t call70546;
    uint32_t ld71547;
    uint32_t _sink6448;
    uint32_t call76049;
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
    call7 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E0U));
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
    call31612 = sub_403C90(sel0);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x770CU);
    call32213 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x770CU));
    call32514 = sub_404E80();
    sel3321 = ((unsigned)call32514 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m38 = sel3321;
    call34015 = sub_403C90(sel3321);
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x771CU);
    call34616 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x771CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m40 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_404F50((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel3772 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 1) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m44 = sel3772;
    call38518 = sub_403C90(sel3772);
    frame0.var_m48 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x772CU);
    call39119 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x772CU));
    *(uint32_t *)&frame0.var_m20 = 1;
    frame0.var_m4C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call40920 = sub_405640((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel4233 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m50 = sel4233;
    call43121 = sub_403C90(sel4233);
    frame0.var_m54 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x773CU);
    call43722 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x773CU));
    call44023 = sub_404FD0();
    sel4494 = ((unsigned)call44023 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m58 = sel4494;
    call45724 = sub_403C90(sel4494);
    frame0.var_m5C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x774CU);
    call46325 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x774CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m60 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4050B0((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel4955 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 2) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m64 = sel4955;
    call50327 = sub_403C90(sel4955);
    frame0.var_m68 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x775CU);
    call50928 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x775CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m6C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call52729 = sub_405170((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel5436 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 7) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m30 = sel5436;
    call55030 = sub_403C90(sel5436);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU);
    call55631 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4052E0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld58433 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld58433 == 4) {
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
        _sink34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    } else {
        frame0.var_m30 = ld58433;
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
        _sink34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
    }
    call60335 = sub_403C90(_sink34);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7788U);
    call60936 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7788U));
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call61537 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7798U);
    call62138 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7798U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4053F0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld64940 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld64940 == 6) {
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
        _sink6341 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    } else {
        frame0.var_m30 = ld64940;
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
        _sink6341 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
    }
    call66942 = sub_403C90(_sink6341);
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A8U);
    call67543 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A8U));
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call68144 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77B8U);
    call68745 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77B8U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call70546 = sub_405750((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld71547 = *(uint32_t *)&frame0.var_m20;
    if (!(ld71547)) {
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
        _sink6448 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    } else {
        frame0.var_m30 = ld71547;
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
        _sink6448 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
    }
    call76049 = sub_403C90(_sink6448);
    return call76049;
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
                    sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76B4U));
                    ld958 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld958 + 1);
                }
            }
L_bb_7_normal:
            neverd_seh_normal = 0;
            frame0.var_m2C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76B4U);
            sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76B4U));
            goto L_bb_7_normal_seh_cont;
L_bb_7_normal_seh_cont:
            ld95_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld95_normal4 + 1);
            neverd_seh_normal = 1;
            goto L_bb_8_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m2C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C4U);
                sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C4U));
            }
        }
L_bb_8_normal:
        frame0.var_m2C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C4U);
        sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76C4U));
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
            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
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
                        ((volatile uint8_t*)(unk_400000 + 37804))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
                }
            }
        }
L_bb_13_local_unwind:
        neverd_seh_normal = 0;
        { uint32_t image_bits6 = 0;
            for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
                ((volatile uint8_t*)(unk_400000 + 37804))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
        }
        common_ret_op1 = 1;
        neverd_seh_normal = 1;
        goto L_common_ret;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits17 = 10;
                for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
            }
        }
    }
L_common_ret:
    { uint32_t image_bits8 = 10;
        for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
    }
    return common_ret_op1;
L_bb_13_local_unwind156:
    neverd_seh_normal = 0;
    __try {
        { uint32_t image_bits10 = 0;
            for (unsigned image_byte11 = 0; image_byte11 < 4; ++image_byte11)
                ((volatile uint8_t*)(unk_400000 + 37804))[image_byte11] = ((const uint8_t*)&image_bits10)[image_byte11];
        }
        ld1192 = 0;
        for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
            ((uint8_t*)&ld1192)[image_byte12] = ((volatile uint8_t*)(unk_400000 + 37804))[image_byte12];
        EAX_3_0_be3 = ld1192;
        neverd_seh_normal = 1;
        goto L_bb_2_backedge;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits19 = 10;
                for (unsigned image_byte20 = 0; image_byte20 < 4; ++image_byte20)
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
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
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
            }
        }
    }
L_bb_13_normal:
    neverd_seh_normal = 0;
    __try {
        { uint32_t image_bits13 = 0;
            for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
                ((volatile uint8_t*)(unk_400000 + 37804))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
        }
        EAX_3_0_be3 = 0;
        neverd_seh_normal = 1;
        goto L_bb_2_backedge;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits23 = 10;
                for (unsigned image_byte24 = 0; image_byte24 < 4; ++image_byte24)
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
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
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte26] = ((const uint8_t*)&image_bits25)[image_byte26];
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
            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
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
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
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
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
                    }
                }
            }
L_bb_14_local_unwind:
            neverd_seh_normal = 0;
            { uint32_t image_bits6 = 0;
                for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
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
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
            }
        }
    }
L_common_ret:
    { uint32_t image_bits8 = 10;
        for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
    }
    return common_ret_op1;
L_bb_14_local_unwind170:
    neverd_seh_normal = 0;
    __try {
        __try {
            { uint32_t image_bits10 = 0;
                for (unsigned image_byte11 = 0; image_byte11 < 4; ++image_byte11)
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte11] = ((const uint8_t*)&image_bits10)[image_byte11];
            }
            ld1222 = 0;
            for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
                ((uint8_t*)&ld1222)[image_byte12] = ((volatile uint8_t*)(unk_400000 + 37804))[image_byte12];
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
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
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
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
            }
        }
    }
L_bb_14_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            { uint32_t image_bits13 = 0;
                for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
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
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte26] = ((const uint8_t*)&image_bits25)[image_byte26];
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
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte28] = ((const uint8_t*)&image_bits27)[image_byte28];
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
            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte47] = ((const uint8_t*)&image_bits46)[image_byte47];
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
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte61] = ((const uint8_t*)&image_bits60)[image_byte61];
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
                                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte63] = ((const uint8_t*)&image_bits62)[image_byte63];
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
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte49] = ((const uint8_t*)&image_bits48)[image_byte49];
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
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte65] = ((const uint8_t*)&image_bits64)[image_byte65];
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
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte51] = ((const uint8_t*)&image_bits50)[image_byte51];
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
                            ((uint8_t*)&ld19217)[image_byte52] = ((volatile uint8_t*)(unk_400000 + 37804))[image_byte52];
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
                                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte67] = ((const uint8_t*)&image_bits66)[image_byte67];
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
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte54] = ((const uint8_t*)&image_bits53)[image_byte54];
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
                    ((uint8_t*)&ld20022)[image_byte55] = ((volatile uint8_t*)(unk_400000 + 37804))[image_byte55];
                EAX_3_03 = ld20022;
                neverd_seh_normal = 1;
                goto L_bb_5;
L_bb_24_normal:
                neverd_seh_normal = 0;
                __try {
                    ld212_normal23 = *((uint32_t volatile*)(&var_m20));
                    { uint32_t image_bits56 = 0;
                        for (unsigned image_byte57 = 0; image_byte57 < 4; ++image_byte57)
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte57] = ((const uint8_t*)&image_bits56)[image_byte57];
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
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte69] = ((const uint8_t*)&image_bits68)[image_byte69];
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
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte71] = ((const uint8_t*)&image_bits70)[image_byte71];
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
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte59] = ((const uint8_t*)&image_bits58)[image_byte59];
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
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x406460
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x406468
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
 * code=[0x405849, 0x4059CB) */
uint32_t sub_405849();

uint32_t sub_4059CB();

void sub_4059D5(uint32_t arg0);

uint32_t sub_4059E3(uint32_t arg0, uint32_t arg1);

uint32_t sub_405A27();

uint8_t sub_405A59(uint32_t arg0);

uint8_t sub_405A92(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405B19, 0x405BAD) */
uint8_t sub_405B19(uint32_t arg0);

uint32_t sub_405BAD(uint32_t arg0);

uint8_t sub_405BCA(uint32_t arg0, uint32_t arg1);

uint32_t sub_405BF2(uint32_t arg0);

uint32_t sub_405C1F(uint32_t arg0);

uint32_t sub_405C34();

void sub_405C81();

uint32_t sub_405CCC();

uint32_t sub_405CCF();

uint32_t sub_405CD3();

void sub_405CD9();

uint8_t sub_405CE5();

uint32_t sub_405CE8();

void sub_405D09();

uint32_t sub_405D0C();

uint32_t sub_405D12();

uint32_t sub_405D2F();

uint32_t sub_405D3B();

uint32_t sub_405D41();

extern uint8_t unk_400000[];
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) uint32_t sub_405D47(uint32_t arg0);

uint32_t sub_405E62();

uint32_t sub_405E67();

uint32_t sub_405EAA();

uint32_t sub_405EB6(uint32_t arg0);

void sub_405F0C();

void sub_405F14();

void sub_405F40();

void sub_405F50(uint32_t arg0, uint32_t arg1);

#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,naked)) static void neverd_cookie4_sub_405F70(void);
__attribute__((used,naked)) static uint32_t neverd_handler4_sub_405F70(uint32_t record, uint32_t frame, uint32_t context, uint32_t dispatcher);
__attribute__((naked)) uint32_t sub_405F70(uint32_t arg0, uint32_t arg1);

uint32_t sub_405FB5(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg31);

void sub_405FE4(uint32_t arg0);

uint32_t sub_405FE9();

uint32_t sub_4061BA();

void sub_4061C6(uint32_t arg0);

uint32_t sub_4061D4(uint32_t arg0);

#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_4061FC(const uint32_t *saved);
__attribute__((naked)) uint32_t sub_4061FC(void);

uint32_t sub_4063E0(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
void sub_406460();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
void sub_406468();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
uint32_t sub_406475(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);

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

/* sub_4014B0.seh_filter.4199829 */
static uint32_t sub_4014B0_seh_filter_4199829(void* exception_pointers, void* frame) {
    uint32_t ld3692_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3692_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld3692_filter0;
}

/* sub_4014B0.seh_filter.4199949 */
static uint32_t sub_4014B0_seh_filter_4199949(void* exception_pointers, void* frame) {
    uint32_t ld3819_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3819_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld3819_filter0;
}

/* sub_4014B0.seh_filter.4200069 */
static uint32_t sub_4014B0_seh_filter_4200069(void* exception_pointers, void* frame) {
    uint32_t ld3948_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3948_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld3948_filter0;
}

/* sub_4014B0.seh_filter.4200171 */
static uint32_t sub_4014B0_seh_filter_4200171(void* exception_pointers, void* frame) {
    uint32_t ld4042_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4042_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld4042_filter0;
}

/* sub_4014B0.seh_filter.4200330 */
static uint32_t sub_4014B0_seh_filter_4200330(void* exception_pointers, void* frame) {
    uint32_t ld4212_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4212_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld4212_filter0;
}

/* sub_4014B0.seh_filter.4200491 */
static uint32_t sub_4014B0_seh_filter_4200491(void* exception_pointers, void* frame) {
    uint32_t ld4357_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4357_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld4357_filter0;
}

/* sub_4014B0.seh_filter.4200617 */
static uint32_t sub_4014B0_seh_filter_4200617(void* exception_pointers, void* frame) {
    uint32_t ld4461_filter0;
    uint32_t ld4465_filter1;
    uint32_t ld4469_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4461_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4465_filter1 = *(uint32_t *)((void*)ld4461_filter0);
    ld4469_filter2 = *(uint32_t *)((void*)ld4465_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -88)) = ld4469_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4469_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014B0.seh_filter.4200754 */
static uint32_t sub_4014B0_seh_filter_4200754(void* exception_pointers, void* frame) {
    uint32_t ld4589_filter0;
    uint32_t ld4593_filter1;
    uint32_t ld4597_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4589_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4593_filter1 = *(uint32_t *)((void*)ld4589_filter0);
    ld4597_filter2 = *(uint32_t *)((void*)ld4593_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -92)) = ld4597_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4597_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014B0.seh_filter.4200885 */
static uint32_t sub_4014B0_seh_filter_4200885(void* exception_pointers, void* frame) {
    uint32_t ld4713_filter0;
    uint32_t ld4717_filter1;
    uint32_t ld4721_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4713_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4717_filter1 = *(uint32_t *)((void*)ld4713_filter0);
    ld4721_filter2 = *(uint32_t *)((void*)ld4717_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -96)) = ld4721_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4721_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014B0.seh_filter.4201014 */
static uint32_t sub_4014B0_seh_filter_4201014(void* exception_pointers, void* frame) {
    uint32_t ld4844_filter0;
    uint32_t ld4848_filter1;
    uint32_t ld4852_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4844_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4848_filter1 = *(uint32_t *)((void*)ld4844_filter0);
    ld4852_filter2 = *(uint32_t *)((void*)ld4848_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -100)) = ld4852_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4852_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014B0.seh_filter.4201144 */
static uint32_t sub_4014B0_seh_filter_4201144(void* exception_pointers, void* frame) {
    uint32_t ld4957_filter0;
    uint32_t ld4961_filter1;
    uint32_t ld4965_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4957_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld4961_filter1 = *(uint32_t *)((void*)ld4957_filter0);
    ld4965_filter2 = *(uint32_t *)((void*)ld4961_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -104)) = ld4965_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld4965_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014B0.seh_filter.4201203 */
static uint32_t sub_4014B0_seh_filter_4201203(void* exception_pointers, void* frame) {
    uint32_t ld5018_filter0;
    uint32_t ld5022_filter1;
    uint32_t ld5026_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5018_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5022_filter1 = *(uint32_t *)((void*)ld5018_filter0);
    ld5026_filter2 = *(uint32_t *)((void*)ld5022_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -108)) = ld5026_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5026_filter2 == 0)) & 0x1));
}

/* sub_4014B0.seh_filter.4201376 */
static uint32_t sub_4014B0_seh_filter_4201376(void* exception_pointers, void* frame) {
    uint32_t ld5187_filter0;
    uint32_t ld5191_filter1;
    uint32_t ld5195_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5187_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5191_filter1 = *(uint32_t *)((void*)ld5187_filter0);
    ld5195_filter2 = *(uint32_t *)((void*)ld5191_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -112)) = ld5195_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5195_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014B0.seh_filter.4201435 */
static uint32_t sub_4014B0_seh_filter_4201435(void* exception_pointers, void* frame) {
    uint32_t ld5248_filter0;
    uint32_t ld5252_filter1;
    uint32_t ld5256_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5248_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5252_filter1 = *(uint32_t *)((void*)ld5248_filter0);
    ld5256_filter2 = *(uint32_t *)((void*)ld5252_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -116)) = ld5256_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5256_filter2 == 0)) & 0x1));
}

/* sub_4014B0.seh_filter.4201639 */
static uint32_t sub_4014B0_seh_filter_4201639(void* exception_pointers, void* frame) {
    uint32_t ld5437_filter0;
    uint32_t ld5441_filter1;
    uint32_t ld5445_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5437_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld5441_filter1 = *(uint32_t *)((void*)ld5437_filter0);
    ld5445_filter2 = *(uint32_t *)((void*)ld5441_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -144)) = ld5445_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld5445_filter2 == (unsigned)-1073741819)) & 0x1));
}

/* sub_4014B0.seh_filter.4203351 */
static uint32_t sub_4014B0_seh_filter_4203351(void* exception_pointers, void* frame) {
    uint32_t v0;
    uint32_t add7131_filter1;
    uint32_t ld7142_filter2;
    uint32_t call7153_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value4, 4);
    }
    v0 = (uint32_t)(void*)((uint8_t*)(frame) + 0x110U);
    add7131_filter1 = v0 + -8;
    *(uint32_t *)((void*)(v0 + -236)) = add7131_filter1;
    ld7142_filter2 = *(uint32_t *)((void*)(v0 + -136));
    *(uint32_t *)((void*)(v0 + -240)) = ld7142_filter2;
    call7153_filter3 = sub_401360(ld7142_filter2, add7131_filter1);
    return call7153_filter3;
}

/* sub_4014B0.seh_filter.4203528 */
static uint32_t sub_4014B0_seh_filter_4203528(void* exception_pointers, void* frame) {
    uint32_t ld7290_filter0;
    uint32_t ld7294_filter1;
    uint32_t ld7298_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld7290_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -136));
    ld7294_filter1 = *(uint32_t *)((void*)ld7290_filter0);
    ld7298_filter2 = *(uint32_t *)((void*)ld7294_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -148)) = ld7298_filter2;
    return (uint32_t)(((uint8_t)(((unsigned)ld7298_filter2 == (unsigned)-1073741675)) & 0x1));
}

/* sub_4014B0.seh_filter.4207575 */
static uint32_t sub_4014B0_seh_filter_4207575(void* exception_pointers, void* frame) {
    uint32_t ld10780_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld10780_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld10780_filter0;
}

/* sub_4014B0.seh_filter.4207926 */
static uint32_t sub_4014B0_seh_filter_4207926(void* exception_pointers, void* frame) {
    uint32_t ld11133_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11133_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return ld11133_filter0;
}

/* sub_4014B0.seh_filter.4207975 */
static uint32_t sub_4014B0_seh_filter_4207975(void* exception_pointers, void* frame) {
    uint32_t ld11206_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11206_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x110U) + -8));
    return (ld11206_filter0 + -3);
}

/* sub_403CD0.seh_filter.4209986 */
static uint32_t sub_403CD0_seh_filter_4209986(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr134_filter1;
    uint32_t ld135_filter2;
    uint32_t common_ret_op3;
    uint32_t call146_filter4;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value5, 4);
    }
    memptr134_filter1 = (void*)arg0_value0;
    ld135_filter2 = *(uint32_t *)memptr134_filter1;
    *(uint32_t *)memptr134_filter1 = (ld135_filter2 + 1);
    if (!(ld135_filter2)) {
        call146_filter4 = sub_403CB0();
        common_ret_op3 = call146_filter4;
    } else {
        common_ret_op3 = 0;
        goto L_common_ret;
    }
L_common_ret:
    return common_ret_op3;
}

/* sub_403D80.seh_filter.4210162 */
static uint32_t sub_403D80_seh_filter_4210162(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_403E30.seh_filter.4210431 */
static uint32_t sub_403E30_seh_filter_4210431(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr234_filter1;
    uint32_t ld235_filter2;
    uint32_t common_ret_op3;
    uint32_t call246_filter4;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value5, 4);
    }
    memptr234_filter1 = (void*)arg0_value0;
    ld235_filter2 = *(uint32_t *)memptr234_filter1;
    *(uint32_t *)memptr234_filter1 = (ld235_filter2 + 3);
    if (!(ld235_filter2)) {
        call246_filter4 = sub_403CB0();
        common_ret_op3 = call246_filter4;
    } else {
        common_ret_op3 = 0;
        goto L_common_ret;
    }
L_common_ret:
    return common_ret_op3;
}

/* sub_403F40.seh_filter.4210708 */
static uint32_t sub_403F40_seh_filter_4210708(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr241_filter1;
    uint32_t ld242_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    memptr241_filter1 = (void*)arg0_value0;
    ld242_filter2 = *(uint32_t *)memptr241_filter1;
    *(uint32_t *)memptr241_filter1 = (ld242_filter2 + 4);
    return (uint32_t)(((uint8_t)(((unsigned)ld242_filter2 == 0)) & 0x1));
}

/* sub_404050.seh_filter.4210943 */
static uint32_t sub_404050_seh_filter_4210943(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr186_filter1;
    uint32_t ld187_filter2;
    uint32_t call198_filter3;
    uint32_t EAX_9_04;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value5, 4);
    }
    memptr186_filter1 = (void*)arg0_value0;
    ld187_filter2 = *(uint32_t *)memptr186_filter1;
    *(uint32_t *)memptr186_filter1 = (ld187_filter2 + 5);
    if (!(ld187_filter2)) {
        goto L_bb_18_filter;
    } else {
        EAX_9_04 = 0;
        goto L_bb_20_filter;
    }
L_bb_18_filter:
    call198_filter3 = sub_403CB0();
    EAX_9_04 = call198_filter3;
L_bb_20_filter:
    return EAX_9_04;
}

/* sub_404140.seh_filter.4211188 */
static uint32_t sub_404140_seh_filter_4211188(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr192_filter1;
    uint32_t ld193_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr192_filter1 = (void*)arg0_value0;
    ld193_filter2 = *(uint32_t *)memptr192_filter1;
    *(uint32_t *)memptr192_filter1 = (ld193_filter2 + 6);
    return (uint32_t)(((uint8_t)(((unsigned)ld193_filter2 == 0)) & 0x1));
}

/* sub_404230.seh_filter.4211395 */
static uint32_t sub_404230_seh_filter_4211395(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr186_filter1;
    uint32_t ld187_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr186_filter1 = (void*)arg0_value0;
    ld187_filter2 = *(uint32_t *)memptr186_filter1;
    *(uint32_t *)memptr186_filter1 = (ld187_filter2 + 7);
    return (uint32_t)(((uint8_t)(((unsigned)ld187_filter2 == 0)) & 0x1));
}

/* sub_404230.seh_filter.4211481 */
static uint32_t sub_404230_seh_filter_4211481(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr252_filter1;
    uint32_t add254_filter2;
    uint32_t call264_filter3;
    uint32_t EAX_16_04;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value5, 4);
    }
    memptr252_filter1 = (void*)arg0_value0;
    add254_filter2 = (*(uint32_t *)memptr252_filter1 += 7);
    if ((unsigned)add254_filter2 == 0x1C) {
        goto L_bb_23_filter;
    } else {
        EAX_16_04 = 0;
        goto L_bb_25_filter;
    }
L_bb_23_filter:
    call264_filter3 = sub_403CB0();
    EAX_16_04 = call264_filter3;
L_bb_25_filter:
    return EAX_16_04;
}

/* sub_404350.seh_filter.4211683 */
static uint32_t sub_404350_seh_filter_4211683(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr189_filter1;
    uint32_t ld190_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr189_filter1 = (void*)arg0_value0;
    ld190_filter2 = *(uint32_t *)memptr189_filter1;
    *(uint32_t *)memptr189_filter1 = (ld190_filter2 + 8);
    return (uint32_t)(((uint8_t)(((unsigned)ld190_filter2 == 0)) & 0x1));
}

/* sub_404350.seh_filter.4211774 */
static uint32_t sub_404350_seh_filter_4211774(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr259_filter1;
    uint32_t ld260_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr259_filter1 = (void*)arg0_value0;
    ld260_filter2 = *(uint32_t *)memptr259_filter1;
    *(uint32_t *)memptr259_filter1 = (ld260_filter2 + 8);
    return (uint32_t)(((uint8_t)(((unsigned)ld260_filter2 == 0x18)) & 0x1));
}

/* sub_404470.seh_filter.4211971 */
static uint32_t sub_404470_seh_filter_4211971(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr187_filter1;
    uint32_t ld188_filter2;
    uint32_t common_ret_op3;
    uint32_t call199_filter4;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value5, 4);
    }
    memptr187_filter1 = (void*)arg0_value0;
    ld188_filter2 = *(uint32_t *)memptr187_filter1;
    *(uint32_t *)memptr187_filter1 = (ld188_filter2 + 9);
    if (!(ld188_filter2)) {
        call199_filter4 = sub_403CB0();
        common_ret_op3 = call199_filter4;
    } else {
        common_ret_op3 = 0;
        goto L_common_ret;
    }
L_common_ret:
    return common_ret_op3;
}

/* sub_404470.seh_filter.4212060 */
static uint32_t sub_404470_seh_filter_4212060(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr254_filter1;
    uint32_t ld255_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr254_filter1 = (void*)arg0_value0;
    ld255_filter2 = *(uint32_t *)memptr254_filter1;
    *(uint32_t *)memptr254_filter1 = (ld255_filter2 + 9);
    return (uint32_t)(((uint8_t)(((unsigned)ld255_filter2 == 0x1B)) & 0x1));
}

/* sub_404590.seh_filter.4212264 */
static uint32_t sub_404590_seh_filter_4212264(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr192_filter1;
    uint32_t ld193_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr192_filter1 = (void*)arg0_value0;
    ld193_filter2 = *(uint32_t *)memptr192_filter1;
    *(uint32_t *)memptr192_filter1 = (ld193_filter2 + 10);
    return (uint32_t)(((uint8_t)(((unsigned)ld193_filter2 == 0)) & 0x1));
}

/* sub_404590.seh_filter.4212350 */
static uint32_t sub_404590_seh_filter_4212350(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr253_filter1;
    uint32_t ld254_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr253_filter1 = (void*)arg0_value0;
    ld254_filter2 = *(uint32_t *)memptr253_filter1;
    *(uint32_t *)memptr253_filter1 = (ld254_filter2 + 10);
    return (uint32_t)(((uint8_t)(((unsigned)ld254_filter2 == 0x1E)) & 0x1));
}

/* sub_404B40.seh_filter.4213659 */
static uint32_t sub_404B40_seh_filter_4213659(void* exception_pointers, void* frame) {
    uint32_t call291_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x58U)), &memory_value1, 4);
    }
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x70U) + -48)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F0U);
    call291_filter0 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F0U));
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
    call118_filter2 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D4U));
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

/* sub_405849.seh_filter.4217200 */
static uint32_t sub_405849_seh_filter_4217200(void* exception_pointers, void* frame);

/* sub_405B19.seh_filter.4217726 */
static uint32_t sub_405B19_seh_filter_4217726(void* exception_pointers, void* frame);


uint8_t unk_400000[46884]={
#include "image.inc"
};
int _fltused;
void mainCRTStartup(void) { *(uint32_t*)(unk_400000+28876)=(uint32_t)&_controlfp_s; printf("enter\n");fflush(0);unsigned val=sub_4014B0();printf("done %x\n",val);fflush(0);ExitProcess(0); }
