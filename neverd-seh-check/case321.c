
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

#if defined(__NEVERSIGHT_X86_CET_TOKEN_FLAGS__) && __NEVERSIGHT_X86_CET_TOKEN_FLAGS__ >= 1
#define NEVERD_X86_CLRSSBSY_CF(native, ...) native
#define NEVERD_X86_SETSSBSY(native, ...) native
#define NEVERD_X86_CET_FLAGS(native, ...) native
#define NEVERD_X86_INCSSP(native, ...) native
#elif defined(__has_builtin)
#if __has_builtin(__builtin_ia32_clrssbsy_cf)
#define NEVERD_X86_CLRSSBSY_CF(native, ...) native
#endif
#if __has_builtin(__builtin_ia32_setssbsy)
#define NEVERD_X86_SETSSBSY(native, ...) native
#endif
#if __has_builtin(__builtin_ia32_rstorssp_cf) && __has_builtin(__builtin_ia32_saveprevssp_cf)
#define NEVERD_X86_CET_FLAGS(native, ...) native
#endif
#if __has_builtin(__builtin_ia32_incsspd) || __has_builtin(__builtin_ia32_incsspq)
#define NEVERD_X86_INCSSP(native, ...) native
#endif
#endif
#ifndef NEVERD_X86_CLRSSBSY_CF
#define NEVERD_X86_CLRSSBSY_CF(native, ...) __VA_ARGS__
#endif
#ifndef NEVERD_X86_SETSSBSY
#define NEVERD_X86_SETSSBSY(native, ...) __VA_ARGS__
#endif
#ifndef NEVERD_X86_CET_FLAGS
#define NEVERD_X86_CET_FLAGS(native, ...) __VA_ARGS__
#endif
#ifndef NEVERD_X86_INCSSP
#define NEVERD_X86_INCSSP(native, ...) __VA_ARGS__
#endif

#ifndef NEVERD_X86_TLBSYNC
#if defined(__has_builtin)
#if __has_builtin(__builtin_ia32_tlbsync_control64) || ((defined(__i386__) || defined(_M_IX86)) && __has_builtin(__builtin_ia32_tlbsync_control32))
#define NEVERD_X86_TLBSYNC(native, ...) native
#endif
#endif
#ifndef NEVERD_X86_TLBSYNC
#define NEVERD_X86_TLBSYNC(native, ...) __VA_ARGS__
#endif
#endif

#ifndef NEVERD_X86_INVLPGB32
#if defined(__has_builtin)
#if __has_builtin(__builtin_ia32_invlpgb32)
#define NEVERD_X86_INVLPGB32(native, ...) native
#endif
#endif
#ifndef NEVERD_X86_INVLPGB32
#define NEVERD_X86_INVLPGB32(native, ...) __VA_ARGS__
#endif
#endif

#ifndef NEVERD_X86_SKINIT
#if defined(__has_builtin)
#if __has_builtin(__builtin_ia32_skinit)
#define NEVERD_X86_SKINIT(native, ...) native
#endif
#endif
#ifndef NEVERD_X86_SKINIT
#define NEVERD_X86_SKINIT(native, ...) __VA_ARGS__
#endif
#endif

#ifndef NEVERD_X86_WRMSRNS
#if defined(__has_builtin)
#if __has_builtin(__builtin_ia32_wrmsrns)
#define NEVERD_X86_WRMSRNS(native, ...) native
#endif
#endif
#ifndef NEVERD_X86_WRMSRNS
#define NEVERD_X86_WRMSRNS(native, ...) __VA_ARGS__
#endif
#endif

#ifndef NEVERD_X86_SYSTEM_STATE
#if defined(__has_builtin)
#if __has_builtin(__builtin_ia32_clts) && __has_builtin(__builtin_ia32_wrmsrns) && __has_builtin(__builtin_ia32_rdmsrlist) && __has_builtin(__builtin_ia32_wrmsrlist) && __has_builtin(__builtin_ia32_lkgs_reg) && __has_builtin(__builtin_ia32_lkgs_mem) && __has_builtin(__builtin_ia32_lar_reg16) && __has_builtin(__builtin_ia32_lsl_mem64) && __has_builtin(__builtin_ia32_lar_mem16_address) && __has_builtin(__builtin_ia32_lsl_mem64_address) && __has_builtin(__builtin_ia32_lkgs_address) && __has_builtin(__builtin_ia32_invlpgb_addr32) && __has_builtin(__builtin_ia32_tlbsync)
#define NEVERD_X86_SYSTEM_STATE(native, ...) native
#endif
#endif
#ifndef NEVERD_X86_SYSTEM_STATE
#define NEVERD_X86_SYSTEM_STATE(native, ...) __VA_ARGS__
#endif
#endif

#ifndef NEVERD_X86_ARPL
#if defined(__has_builtin)
#if __has_builtin(__builtin_ia32_arpl_reg) && __has_builtin(__builtin_ia32_arpl_mem) && __has_builtin(__builtin_ia32_arpl_mem_address32)
#define NEVERD_X86_ARPL(native, ...) native
#endif
#endif
#ifndef NEVERD_X86_ARPL
#define NEVERD_X86_ARPL(native, ...) __VA_ARGS__
#endif
#endif

#ifndef NEVERD_X86_HRESET
#if defined(__NEVERSIGHT_X86_HRESET__) && __NEVERSIGHT_X86_HRESET__ >= 1
#define NEVERD_X86_HRESET(native, ...) native
#elif defined(__has_builtin)
#if __has_builtin(__builtin_ia32_hreset)
#define NEVERD_X86_HRESET(native, ...) native
#endif
#endif
#ifndef NEVERD_X86_HRESET
#define NEVERD_X86_HRESET(native, ...) __VA_ARGS__
#endif
#endif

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
    uint32_t call80;
    void* memptr362281;
    uint32_t call362382;
    uint32_t ld3690_normal83;
    uint32_t ld366584;
    void* memptr367585;
    uint32_t call367686;
    uint32_t call370887;
    uint32_t call372188;
    uint32_t add375489;
    uint32_t EAX_21_090;
    uint32_t call377491;
    uint32_t call378792;
    uint32_t call380093;
    uint32_t ld383494;
    uint32_t ld383995;
    uint32_t ld384496;
    uint32_t ld386798;
    uint32_t sub388199;
    uint32_t EAX_31_0100;
    uint32_t call3901101;
    uint32_t call3914102;
    uint32_t call3927103;
    uint32_t ld3961104;
    uint32_t ld3966105;
    uint32_t ld3971106;
    uint32_t ld3996108;
    uint32_t add4010109;
    uint32_t EAX_41_0110;
    uint32_t call4030111;
    uint32_t call4043112;
    uint32_t call4056113;
    uint32_t ld4080114;
    uint32_t ld4084115;
    uint32_t add4085116;
    uint32_t add4104117;
    uint32_t EAX_52_0118;
    uint32_t call4124119;
    uint32_t call4137120;
    uint32_t call4150121;
    uint32_t ld4188122;
    uint32_t ld4193123;
    uint32_t ld4198124;
    uint32_t ld4242_normal126;
    uint32_t ld4248_normal127;
    uint32_t ld4236128;
    uint32_t ld4273129;
    uint32_t EAX_66_0130;
    uint32_t call4295131;
    uint32_t call4308132;
    uint32_t call4321133;
    uint32_t ld4349134;
    uint32_t ld4353135;
    uint32_t ld4384_normal136;
    uint32_t ld4390_normal137;
    uint32_t ld4378138;
    uint32_t ld4415139;
    uint32_t EAX_82_0140;
    uint32_t call4437141;
    uint32_t call4450142;
    uint32_t call4463143;
    uint32_t ld4501145;
    uint32_t add4533146;
    uint32_t EAX_95_0147;
    uint32_t call4553148;
    uint32_t call4566149;
    uint32_t call4579150;
    uint32_t ld4629152;
    uint32_t add4662153;
    uint32_t EAX_109_0154;
    uint32_t call4682155;
    uint32_t call4695156;
    uint32_t call4708157;
    uint32_t ld4753159;
    uint32_t sub4786160;
    uint32_t EAX_123_0161;
    uint32_t call4806162;
    uint32_t call4819163;
    uint32_t call4832164;
    uint32_t ld4885166;
    uint32_t sub4918167;
    uint32_t EAX_137_0168;
    uint32_t call4938169;
    uint32_t call4951170;
    uint32_t call4964171;
    uint32_t ld4998173;
    uint32_t ld5059175;
    uint32_t ld5093176;
    uint32_t call5107177;
    uint32_t call5120178;
    uint32_t add5136179;
    uint32_t EAX_160_0180;
    uint32_t EAX_161_0181;
    uint32_t call5156182;
    uint32_t call5169183;
    uint32_t call5182184;
    uint32_t ld5228186;
    uint32_t ld5289188;
    uint32_t ld5323189;
    uint32_t call5337190;
    uint32_t call5350191;
    uint32_t add5366192;
    uint32_t EAX_185_0193;
    uint32_t EAX_186_0194;
    uint32_t call5386195;
    uint32_t call5399196;
    uint32_t call5412197;
    uint32_t ld5455199;
    uint32_t EAX_194_0200;
    uint32_t call5470201;
    uint32_t ld5513202;
    uint32_t ld5538203;
    uint32_t call5555204;
    uint32_t call5568205;
    uint32_t ld5602_normal206;
    uint32_t EBP_51_0207;
    uint32_t add5624208;
    uint32_t ld5630209;
    uint32_t sub5637210;
    uint32_t call5644211;
    uint32_t call5670212;
    uint32_t call5683213;
    uint32_t ld5803_normal215;
    uint32_t ld5742216;
    uint32_t call5755217;
    uint32_t ld5772218;
    uint32_t ld5803_local_unwind219;
    uint32_t ld5797220;
    uint32_t call5827221;
    uint32_t call5840222;
    uint32_t ld5875_normal223;
    uint32_t EBP_57_0224;
    uint32_t add5883225;
    uint32_t ld5898226;
    uint32_t sub5905227;
    uint32_t call5912228;
    uint32_t call5938229;
    uint32_t call5951230;
    uint32_t add5972231;
    uint32_t ld6010233;
    uint32_t call6023234;
    uint32_t call6049235;
    uint32_t call6062236;
    uint32_t add6083237;
    uint32_t ld6118239;
    uint32_t call6131240;
    uint32_t call6163241;
    uint32_t call6176242;
    uint32_t add6191243;
    uint32_t call6212244;
    uint32_t add6236245;
    uint32_t call6255246;
    uint32_t call6268247;
    uint32_t call6281248;
    uint32_t add6296249;
    uint32_t call6317250;
    uint32_t add6341251;
    uint32_t call6360252;
    uint32_t call6373253;
    uint32_t call6386254;
    uint32_t add6403255;
    uint32_t ld6440257;
    uint32_t add6497_normal258;
    uint32_t ld6461259;
    uint32_t call6474260;
    uint32_t call6513261;
    uint32_t call6526262;
    uint32_t add6541263;
    uint32_t call6562264;
    uint32_t add6586265;
    uint32_t add6598266;
    uint32_t EAX_314_0267;
    uint32_t call6618268;
    uint32_t call6631269;
    uint32_t call6644270;
    uint32_t call6679271;
    uint32_t ld6698272;
    uint32_t ld6726273;
    void* memptr6730274;
    uint32_t ld6731275;
    void* memptr6735276;
    uint32_t ld6736277;
    uint32_t ld6781_normal279;
    uint32_t ld13103_normal280;
    uint32_t add6808281;
    uint32_t add6820282;
    uint32_t EAX_333_0283;
    uint32_t call6840284;
    uint32_t call6853285;
    uint32_t call6866286;
    uint32_t call6901287;
    uint32_t add6951288;
    uint32_t add6963289;
    uint32_t EAX_352_0290;
    uint32_t call6983291;
    uint32_t call6996292;
    uint32_t call7009293;
    uint32_t call7044294;
    uint32_t add7094295;
    uint32_t add7106296;
    uint32_t EAX_368_0297;
    uint32_t call7126298;
    uint32_t call7139299;
    uint32_t call7152300;
    uint32_t ld7172301;
    uint32_t ld7238303;
    uint32_t ld7251304;
    uint32_t add7258305;
    uint32_t EAX_386_0306;
    uint32_t call7278307;
    uint32_t call7291308;
    uint32_t call7304309;
    uint32_t ld7356311;
    uint32_t add7389312;
    uint32_t EAX_400_0313;
    uint32_t call7409314;
    uint32_t call7422315;
    uint32_t call7435316;
    uint32_t call7448317;
    uint32_t call7461318;
    uint8_t BL_1_0_low319;
    uint32_t EDX_192_0320;
    uint32_t ECX_205_0321;
    uint32_t EAX_408_0322;
    uint32_t ld7489323;
    uint32_t add7490324;
    uint32_t ld7501325;
    uint32_t ld7508326;
    uint32_t ECX_222_0327;
    uint32_t EAX_433_0328;
    uint32_t add7511329;
    uint32_t ECX_223_0330;
    uint32_t EAX_435_0331;
    uint32_t add7516332;
    uint32_t call7534333;
    uint32_t call7547334;
    uint32_t call7560335;
    uint8_t DL_198_0_low336;
    uint32_t ESI_16_0337;
    uint32_t ECX_211_0338;
    uint32_t EAX_416_0339;
    uint32_t ld7604340;
    uint32_t add7632341;
    uint32_t EAX_424_0342;
    uint32_t add7639343;
    uint32_t call7676344;
    uint32_t call7689345;
    uint32_t call7702346;
    uint8_t CL_215_0_low347;
    uint32_t EDX_211_0348;
    uint32_t ECX_225_0349;
    uint32_t EAX_438_0350;
    uint32_t ld7732351;
    uint32_t add7733352;
    uint32_t ld7744353;
    uint32_t add7745354;
    uint32_t ld7756355;
    uint32_t ECX_248_0356;
    uint32_t EAX_462_0357;
    uint32_t add7760358;
    uint32_t ld7770359;
    uint32_t ld7777360;
    uint32_t ECX_250_0361;
    uint32_t EAX_467_0362;
    uint32_t add7780363;
    uint32_t ECX_251_0364;
    uint32_t EAX_469_0365;
    uint32_t add7785366;
    uint32_t call7801367;
    uint32_t call7814368;
    uint32_t call7827369;
    uint8_t DL_217_0_low370;
    uint32_t ECX_231_0371;
    uint32_t EAX_446_0372;
    uint32_t ld7952_local_unwind373;
    uint32_t ld7869374;
    uint32_t ld7952_normal375;
    uint32_t ld7899376;
    uint32_t add7925377;
    uint32_t ECX_241_0378;
    uint32_t add7938379;
    uint32_t call7987380;
    uint32_t call8000381;
    uint32_t call8013382;
    uint8_t BL_10_0_low383;
    uint32_t EDX_232_0384;
    uint32_t ECX_257_0385;
    uint32_t EAX_472_0386;
    uint32_t ld8067_normal387;
    uint32_t ld8073_normal388;
    uint32_t EAX_482_0389;
    uint32_t t58_203_0390;
    uint32_t add8077391;
    uint32_t call8095392;
    uint32_t call8108393;
    uint32_t call8121394;
    uint8_t DL_240_0_low395;
    uint32_t ECX_266_0396;
    uint32_t EAX_483_0397;
    uint32_t ld8170_normal398;
    uint32_t EBP_100_0399;
    uint32_t ld8200400;
    uint32_t add8221401;
    uint32_t call8242402;
    uint32_t call8255403;
    uint32_t call8268404;
    uint8_t DL_249_0_low405;
    uint32_t ECX_281_0406;
    uint32_t EAX_495_0407;
    uint32_t ld8344_normal408;
    uint32_t ld8318409;
    uint32_t ld8357_normal410;
    uint32_t ECX_296_0411;
    uint32_t EBP_104_0412;
    uint32_t add8366413;
    uint32_t call8387414;
    uint32_t call8400415;
    uint32_t call8413416;
    uint8_t BL_15_0_low417;
    uint32_t EDX_258_0418;
    uint32_t ESI_29_0419;
    uint32_t ECX_297_0420;
    uint32_t EAX_506_0421;
    uint32_t ld8446422;
    uint32_t EAX_509_0423;
    uint32_t call8459424;
    uint32_t add8469425;
    uint32_t ld8482426;
    uint32_t ld8489427;
    uint32_t ECX_315_0428;
    uint32_t EAX_532_0429;
    uint32_t add8491430;
    uint32_t add8492431;
    uint32_t call8500432;
    uint32_t call8513433;
    uint8_t BL_17_0_low434;
    uint32_t EDX_264_0435;
    uint32_t ESI_31_0436;
    uint32_t ECX_303_0437;
    uint32_t EAX_515_0438;
    uint32_t ld8562439;
    uint32_t EAX_523_0440;
    uint32_t call8576441;
    uint32_t add8620442;
    uint32_t add8621443;
    uint32_t call8648444;
    uint32_t call8661445;
    uint8_t CL_290_0_low446;
    uint32_t EDX_276_0447;
    uint32_t ECX_318_0448;
    uint32_t EAX_536_0449;
    uint32_t ld8694450;
    uint32_t EAX_539_0451;
    uint32_t call8707452;
    uint32_t add8718453;
    uint32_t ld8729454;
    uint32_t add8730455;
    uint32_t ld8741456;
    uint32_t ECX_341_0457;
    uint32_t EAX_562_0458;
    uint32_t add8745459;
    uint32_t ld8755460;
    uint32_t ld8762461;
    uint32_t ECX_343_0462;
    uint32_t EAX_567_0463;
    uint32_t add8765464;
    uint32_t call8771465;
    uint32_t call8784466;
    uint8_t DL_282_0_low467;
    uint32_t ESI_37_0468;
    uint32_t ECX_324_0469;
    uint32_t EAX_545_0470;
    uint32_t ld8929_local_unwind471;
    uint32_t ld8831472;
    uint32_t ECX_334_0473;
    uint32_t call8845474;
    uint32_t ld8929_normal475;
    uint32_t ld8883476;
    uint32_t add8908477;
    uint32_t add8915478;
    uint32_t call8954479;
    uint32_t call8967480;
    uint32_t ld9002_normal481;
    uint32_t add9003_normal482;
    uint32_t EAX_572_0483;
    uint32_t EBP_116_0484;
    uint32_t add9010485;
    uint32_t sub9017486;
    uint32_t call9024487;
    uint32_t call9037488;
    uint32_t call9050489;
    uint32_t ld9087_normal490;
    uint32_t EBP_117_0491;
    uint32_t ld9116492;
    uint32_t call9131493;
    uint32_t call9157494;
    uint32_t call9170495;
    uint32_t ld9225_normal496;
    uint32_t ld9203497;
    uint32_t ld9238_normal498;
    uint32_t add9239_normal499;
    uint32_t EAX_595_0500;
    uint32_t EBP_121_0501;
    uint32_t add9246502;
    uint32_t sub9253503;
    uint32_t call9260504;
    uint32_t call9273505;
    uint32_t call9286506;
    uint32_t ld9311507;
    uint32_t ld9328508;
    uint32_t ld9334509;
    uint32_t add9335510;
    uint32_t EAX_606_0511;
    uint32_t call9346512;
    uint32_t EAX_608_0513;
    uint32_t call9367514;
    uint32_t call9381515;
    uint32_t ld9401516;
    uint32_t ld9431517;
    uint32_t EAX_616_0518;
    uint32_t call9450519;
    uint32_t EAX_619_0520;
    uint32_t call9471521;
    uint32_t call9484522;
    uint32_t ld9505523;
    uint32_t ld9522524;
    uint32_t ld9530525;
    uint32_t add9531526;
    uint32_t add9538527;
    uint32_t ld9549528;
    uint32_t EAX_635_0529;
    uint32_t add9552530;
    uint32_t EAX_637_0531;
    uint32_t call9562532;
    uint32_t EAX_639_0533;
    uint32_t call9583534;
    uint32_t call9597535;
    uint32_t ld9617536;
    uint32_t ld9653_local_unwind537;
    uint32_t ld9647538;
    uint32_t EAX_647_0539;
    uint32_t call9666540;
    uint32_t EAX_650_0541;
    uint32_t call9700542;
    uint32_t call9713543;
    uint32_t ld9734544;
    uint32_t ld9767_normal545;
    uint32_t add9768_normal546;
    uint32_t EAX_663_0547;
    uint32_t EAX_664_0548;
    uint32_t call9779549;
    uint32_t EAX_666_0550;
    uint32_t call9800551;
    uint32_t call9814552;
    uint32_t ld9834553;
    uint32_t ld9867_normal554;
    uint32_t EBP_139_0555;
    uint32_t ld9894556;
    uint32_t EAX_681_0557;
    uint32_t call9913558;
    uint32_t EAX_683_0559;
    uint32_t call9934560;
    uint32_t call9948561;
    uint32_t ld9968562;
    uint32_t ld10022_normal563;
    uint32_t ld10000564;
    uint32_t ld10035_normal565;
    uint32_t add10036_normal566;
    uint32_t EAX_697_0567;
    uint32_t EAX_698_0568;
    uint32_t call10047569;
    uint32_t EAX_700_0570;
    uint32_t call10068571;
    uint32_t call10082572;
    uint32_t call1010313893573;
    uint32_t ld10168_normal574;
    uint32_t ld10140575;
    uint32_t call10153576;
    uint32_t call10187577;
    uint32_t call10200578;
    uint32_t EDI_1_0579;
    uint32_t EBX_25_0580;
    uint32_t ESI_44_0581;
    uint32_t ECX_450_0582;
    uint32_t EAX_716_0583;
    uint32_t call1023913894584;
    uint32_t ld10328_normal585;
    uint32_t ld10277586;
    uint32_t call10290587;
    uint32_t add10300588;
    uint32_t ld10313589;
    uint32_t add10314590;
    uint32_t call10347591;
    uint32_t call10360592;
    uint32_t ld10385593;
    uint32_t ld10444_normal594;
    uint32_t ld10416595;
    uint32_t call10429596;
    uint32_t call10463597;
    uint32_t call10476598;
    uint32_t call1050213895599;
    uint32_t ld10565_normal600;
    uint32_t ld10571_normal601;
    uint32_t ld10539602;
    uint32_t call1054613896603;
    uint32_t ESI_49_0604;
    uint32_t ld10634_normal605;
    uint32_t ld10606606;
    uint32_t call10619607;
    uint32_t call10653608;
    uint32_t call10666609;
    uint32_t call1069213897610;
    uint32_t ld10789_normal611;
    uint32_t ld10797_normal612;
    uint32_t ld10730613;
    uint32_t ld10811_normal614;
    uint32_t ld10760615;
    uint32_t call10773616;
    uint32_t call10830617;
    uint32_t call10843618;
    uint32_t ld10878619;
    uint32_t ld10883620;
    uint32_t ld10888621;
    uint32_t ld10913623;
    uint32_t ld10932624;
    uint32_t ld10987_normal625;
    uint32_t ld10957626;
    uint32_t EAX_784_0627;
    uint32_t call10972628;
    uint32_t call11006629;
    uint32_t call11019630;
    uint32_t ld11101_normal631;
    uint32_t ld11132_normal_normal632;
    uint32_t ld11060633;
    uint32_t call11073634;
    uint32_t call11157635;
    uint32_t call11170636;
    uint32_t call11183637;
    uint32_t call11196638;
    uint32_t ld11231639;
    uint32_t ld11236640;
    uint32_t ld11241641;
    uint32_t ld11266643;
    uint32_t ld11281644;
    uint32_t ld11304645;
    uint32_t ld11309646;
    uint32_t ld11314647;
    uint32_t ld11339649;
    uint32_t add11353650;
    uint32_t EAX_816_0651;
    uint32_t EAX_817_0652;
    uint32_t call11373653;
    uint32_t call11386654;
    uint32_t call11399655;
    uint32_t ld11419656;
    uint32_t ld11443657;
    uint32_t ld11448658;
    uint32_t ld11453659;
    uint32_t ld11477661;
    uint32_t add11484662;
    uint32_t EAX_829_0663;
    uint32_t call11504664;
    uint32_t call11517665;
    uint32_t call11530666;
    uint32_t call11543667;
    uint32_t call11556668;
    uint32_t ld11578669;
    uint32_t call11583670;
    uint32_t and11602671;
    uint32_t call11621672;
    void* memptr11640673;
    double call1165013902674;
    double x87_narrow675;
    uint64_t v676;
    void* memptr11672677;
    double call1168213903678;
    double x87_narrow11695679;
    uint64_t v680;
    uint32_t ld11706681;
    uint32_t add11708682;
    uint32_t ld11714683;
    uint32_t EDI_10_0684;
    uint32_t ESI_61_0685;
    uint32_t add11723686;
    uint32_t ld11729687;
    uint32_t EDI_12_0688;
    uint32_t ESI_64_0689;
    uint32_t call11744690;
    uint32_t call11757691;
    uint32_t ld11774692;
    uint32_t call11792693;
    uint32_t call11805694;
    uint32_t ld11847_normal695;
    uint32_t ld11869_normal696;
    uint32_t ld11874_normal697;
    uint32_t ld11879_normal698;
    uint32_t ld11840700;
    uint32_t add11905701;
    uint32_t EAX_863_0702;
    uint32_t call11925703;
    uint32_t call11938704;
    uint32_t call11951705;
    uint32_t ld11985706;
    uint32_t ld11990707;
    uint32_t ld11995708;
    uint32_t ld12037_normal710;
    uint32_t ld12059_normal711;
    uint32_t ld12064_normal712;
    uint32_t ld12069_normal713;
    uint32_t ld12030715;
    uint32_t add12095716;
    uint32_t EAX_875_0717;
    uint32_t call12115718;
    uint32_t call12128719;
    uint32_t call12141720;
    uint32_t ld12164721;
    uint32_t ld12185_normal722;
    uint32_t ld12197_normal723;
    uint32_t ld12201_normal724;
    uint32_t ld12207_normal725;
    uint32_t ld12212_normal726;
    uint32_t ld12223_normal727;
    uint32_t ld12179728;
    uint32_t add12237729;
    uint32_t ld12248730;
    uint32_t ESI_70_0731;
    uint32_t EAX_892_0732;
    uint32_t call12263733;
    uint32_t call12276734;
    uint32_t call12289735;
    uint32_t ld12313736;
    uint32_t ld12317737;
    uint32_t ld12321738;
    uint32_t ld12332739;
    uint32_t ld12365_normal740;
    uint32_t ld12377_normal741;
    uint32_t ld12381_normal742;
    uint32_t ld12386_normal743;
    uint32_t ld12397_normal744;
    uint32_t ld12353745;
    uint32_t add12411746;
    uint32_t ld12422747;
    uint32_t ESI_73_0748;
    uint32_t EAX_912_0749;
    uint32_t call12437750;
    uint32_t call12450751;
    uint32_t call12463752;
    uint32_t ld12479753;
    uint32_t ld12483754;
    uint32_t ld12487755;
    uint32_t ld12535_normal756;
    uint32_t ld12547_normal757;
    uint32_t ld12551_normal758;
    uint32_t ld12556_normal759;
    uint32_t ld12569_normal_normal760;
    uint32_t ld12575_normal_normal761;
    uint32_t ld12509762;
    uint32_t add12596763;
    uint32_t EAX_933_0764;
    uint32_t call12616765;
    uint32_t call12629766;
    uint32_t call12642767;
    uint32_t ld12669768;
    uint32_t ld12674769;
    uint32_t ld12679770;
    uint32_t ld12733_normal772;
    uint32_t ld12755_normal773;
    uint32_t ld12760_normal774;
    uint32_t ld12765_normal775;
    uint32_t ld12790_normal_normal777;
    uint32_t ld12713778;
    uint32_t add12811779;
    uint32_t EAX_952_0780;
    uint32_t call12831781;
    uint32_t call12844782;
    uint32_t call12855783;
    uint32_t call12865784;
    uint32_t call12877785;
    uint32_t ld12918786;
    uint32_t add12929787;
    uint32_t ld12944788;
    uint32_t ld12967_normal789;
    uint32_t ld13009790;
    uint32_t ld13031791;
    void* memptr13035792;
    uint32_t ld13036793;
    void* memptr13040794;
    uint32_t ld13041795;
    uint32_t ld13077_normal797;
    uint32_t ld13128798;
    uint32_t EBP_201_0800;
    uint32_t ESP_933_0801;
    uint32_t ld13170802;
    uint32_t add13178803;
    uint32_t sub13180804;
    uint32_t add13184805;
    uint32_t call1319713912806;
    uint32_t ld3690807;
    uint32_t ld12967808;
    uint32_t add6497809;
    uint32_t ld8067810;
    uint32_t ld8073811;
    uint32_t ld8357812;
    uint32_t ld9002813;
    uint32_t add9003814;
    uint32_t ld9238815;
    uint32_t add9239816;
    uint32_t ld9767817;
    uint32_t add9768818;
    uint32_t ld10035819;
    uint32_t add10036820;
    uint32_t ld10168821;
    uint32_t ld10328822;
    uint32_t ld10444823;
    uint32_t ld10634824;
    uint32_t ld10811825;
    uint32_t ld10987826;
    uint32_t ld11132_nested827;
    uint32_t ld11101828;
    uint32_t ld11132_normal829;
    uint32_t ld11132830;
    uint32_t ld4242831;
    uint32_t ld4384832;
    uint32_t ld5602833;
    uint32_t ld5875834;
    uint32_t ld8170835;
    uint32_t ld9087836;
    uint32_t ld9867837;
    uint32_t ld10565838;
    uint32_t ld11874839;
    uint32_t ld11879840;
    uint32_t ld12064842;
    uint32_t ld12069843;
    uint32_t ld12201845;
    uint32_t ld12212846;
    uint32_t ld12359847;
    uint32_t ld12381848;
    uint32_t ld12386849;
    uint32_t ld12575_nested850;
    uint32_t ld12516851;
    uint32_t ld12551852;
    uint32_t ld12556853;
    uint32_t ld12575_normal854;
    uint32_t ld12575855;
    uint32_t ld12790_nested856;
    uint32_t ld12760857;
    uint32_t ld12765858;
    uint32_t ld12790_normal860;
    uint32_t ld12790861;
    uint32_t ld13103862;
    uint32_t ld13223863;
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
    volatile unsigned char seh_inner_normal864;
    volatile unsigned char seh_inner_normal865;
    volatile unsigned char seh_inner_normal866;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    frame0.var_m78 = -2;
    goto L_bb_1;
L_bb_1:
    frame0.var_m10 = 1;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7128U);
    call80 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7128U));
    frame0.var_m14 = 0;
    frame0.var_m18 = (uint32_t)(uintptr_t)(&frame0.var_m8);
    memptr362281 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 28));
    *(uint32_t *)memptr362281 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call362382 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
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
seh_cleanup910:
            goto seh_cleanup911;
seh_cleanup911:
            ld3690807 = frame0.var_m8;
            if (((unsigned)frame0.var_m24 != 0)) {
                goto seh_cleanup912;
            } else {
                goto seh_cleanup914;
            }
seh_cleanup912:
            goto seh_cleanup913;
seh_cleanup913:
            goto seh_cleanup_done915;
seh_cleanup914:
            frame0.var_m8 = (ld3690807 + 1);
            goto seh_cleanup913;
seh_cleanup_done915:;
        }
    }
L_bb_6_normal:
    ld3690_normal83 = frame0.var_m8;
    if (((unsigned)frame0.var_m24 != 0)) {
        goto L_bb_3_finally_after;
    } else {
        goto L_bb_7_normal;
    }
L_bb_7_normal:
    frame0.var_m8 = (ld3690_normal83 + 1);
    goto L_bb_3_finally_after;
L_bb_3_finally_after:
    ld366584 = frame0.var_m8;
    goto L_bb_4;
L_bb_4:
    if (((unsigned)ld366584 == 2)) {
        goto L_bb_9;
    } else {
        goto L_bb_5;
    }
L_bb_5:
    *(uint32_t *)((char*)&frame0 + 32) = ld366584;
    memptr367585 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 28));
    *(uint32_t *)memptr367585 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call367686 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_10;
L_bb_9:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call370887 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_10;
L_bb_10:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7174U);
    call372188 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7174U));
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
    add375489 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_21_090 = add375489;
    goto L_bb_15;
L_seh_try_end_1_1:
    __try {
        EAX_21_090 = 1;
        goto L_bb_15;
    } __except ((int32_t)sub_401530_seh_filter_4199963((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_13;
    }
L_bb_15:
    if (((unsigned)EAX_21_090 == 1)) {
        goto L_bb_17;
    } else {
        goto L_bb_16;
    }
L_bb_16:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_21_090;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call377491 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_18;
L_bb_17:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call378792 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_18;
L_bb_18:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7184U);
    call380093 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7184U));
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
        ld383494 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld383995 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld384496 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld383494, ld383995, (const uintptr_t *)(uintptr_t)(ld384496));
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
    ld386798 = frame0.var_m8;
    EAX_31_0100 = ld386798;
    goto L_bb_23;
L_bb_22:
    sub388199 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_31_0100 = sub388199;
    goto L_bb_23;
L_bb_23:
    if (((unsigned)EAX_31_0100 == (unsigned)-1)) {
        goto L_bb_25;
    } else {
        goto L_bb_24;
    }
L_bb_24:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_31_0100;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call3901101 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_26;
L_bb_25:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call3914102 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_26;
L_bb_26:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7194U);
    call3927103 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7194U));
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
        ld3961104 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld3966105 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld3971106 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld3961104, ld3966105, (const uintptr_t *)(uintptr_t)(ld3971106));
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
    ld3996108 = frame0.var_m8;
    EAX_41_0110 = ld3996108;
    goto L_bb_31;
L_bb_30:
    add4010109 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_41_0110 = add4010109;
    goto L_bb_31;
L_bb_31:
    if (((unsigned)EAX_41_0110 == 2)) {
        goto L_bb_33;
    } else {
        goto L_bb_32;
    }
L_bb_32:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_41_0110;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4030111 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_34;
L_bb_33:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4043112 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_34;
L_bb_34:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71A4U);
    call4056113 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71A4U));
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
        ld4080114 = *((uint32_t volatile*)(&frame0.var_m14));
        ld4084115 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4080114))));
        add4085116 = ld4084115 + 1;
        frame0.var_m8 = add4085116;
        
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
    add4104117 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_52_0118 = add4104117;
    goto L_bb_39;
L_seh_try_end_4_1:
    __try {
        EAX_52_0118 = add4085116;
        goto L_bb_39;
    } __except ((int32_t)sub_401530_seh_filter_4200305((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_37;
    }
L_bb_39:
    if (((unsigned)EAX_52_0118 == 2)) {
        goto L_bb_41;
    } else {
        goto L_bb_40;
    }
L_bb_40:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_52_0118;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4124119 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_42;
L_bb_41:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4137120 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_42;
L_bb_42:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71B4U);
    call4150121 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71B4U));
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
            ld4188122 = *((uint32_t volatile*)(&frame0.var_mF8));
            ld4193123 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
            ld4198124 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            RaiseException(-1073741675, ld4188122, ld4193123, (const uintptr_t *)(uintptr_t)(ld4198124));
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
seh_cleanup917:
                goto seh_cleanup918;
seh_cleanup918:
                ld4242831 = frame0.var_m8;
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
                frame0.var_m8 = (ld4242831 + 1);
                goto seh_cleanup920;
seh_cleanup_done922:;
            }
        }
L_bb_47_normal:
        ld4242_normal126 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4248_normal127 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld4248_normal127 == 0)) {
            goto L_bb_45_finally_after;
        } else {
            goto L_bb_48_normal;
        }
L_bb_48_normal:
        frame0.var_m8 = (ld4242_normal126 + 1);
        goto L_bb_45_finally_after;
L_bb_45_finally_after:
        ld4236128 = *((uint32_t volatile*)(&frame0.var_m8));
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
    ld4273129 = frame0.var_m8;
    if (((unsigned)ld4273129 != 2)) {
        goto L_bb_51_phi_bb_53;
    } else {
        goto L_bb_52;
    }
L_bb_52:
    frame0.var_m8 = 3;
    EAX_66_0130 = 3;
    goto L_bb_54;
L_bb_51_phi_bb_53:
    EAX_66_0130 = ld4273129;
    goto L_bb_54;
L_seh_try_end_5_1:
    __try {
        EAX_66_0130 = ld4236128;
        goto L_bb_54;
    } __except ((int32_t)sub_401530_seh_filter_4200464((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_51;
    }
L_bb_54:
    if (((unsigned)EAX_66_0130 == 3)) {
        goto L_bb_56;
    } else {
        goto L_bb_55;
    }
L_bb_55:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_66_0130;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4295131 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_57;
L_bb_56:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4308132 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_57;
L_bb_57:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71C4U);
    call4321133 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71C4U));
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
            ld4349134 = *((uint32_t volatile*)(&frame0.var_m14));
            ld4353135 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4349134))));
            frame0.var_m8 = (ld4353135 + 1);
            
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
seh_cleanup924:
                goto seh_cleanup925;
seh_cleanup925:
                ld4384832 = frame0.var_m8;
                if (((unsigned)frame0.var_m2C == 0)) {
                    goto seh_cleanup926;
                } else {
                    goto seh_cleanup928;
                }
seh_cleanup926:
                goto seh_cleanup927;
seh_cleanup927:
                goto seh_cleanup_done929;
seh_cleanup928:
                frame0.var_m8 = (ld4384832 + 1);
                goto seh_cleanup927;
seh_cleanup_done929:;
            }
        }
L_bb_62_normal:
        ld4384_normal136 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4390_normal137 = *((uint32_t volatile*)(&frame0.var_m2C));
        if (((unsigned)ld4390_normal137 == 0)) {
            goto L_bb_60_finally_after;
        } else {
            goto L_bb_63_normal;
        }
L_bb_63_normal:
        frame0.var_m8 = (ld4384_normal136 + 1);
        goto L_bb_60_finally_after;
L_bb_60_finally_after:
        ld4378138 = *((uint32_t volatile*)(&frame0.var_m8));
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
    ld4415139 = frame0.var_m8;
    if (((unsigned)ld4415139 != 2)) {
        goto L_bb_66_phi_bb_68;
    } else {
        goto L_bb_67;
    }
L_bb_67:
    frame0.var_m8 = 3;
    EAX_82_0140 = 3;
    goto L_bb_69;
L_bb_66_phi_bb_68:
    EAX_82_0140 = ld4415139;
    goto L_bb_69;
L_seh_try_end_7_1:
    __try {
        EAX_82_0140 = ld4378138;
        goto L_bb_69;
    } __except ((int32_t)sub_401530_seh_filter_4200624((void *)GetExceptionInformation(), &frame0.var_m110)) {
        goto L_bb_66;
    }
L_bb_69:
    if (((unsigned)EAX_82_0140 == 3)) {
        goto L_bb_71;
    } else {
        goto L_bb_70;
    }
L_bb_70:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_82_0140;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4437141 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_72;
L_bb_71:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4450142 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_72;
L_bb_72:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71D4U);
    call4463143 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71D4U));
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
    ld4501145 = frame0.var_m8;
    EAX_95_0147 = ld4501145;
    goto L_bb_77;
L_bb_76:
    add4533146 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_95_0147 = add4533146;
    goto L_bb_77;
L_bb_77:
    if (((unsigned)EAX_95_0147 == 2)) {
        goto L_bb_79;
    } else {
        goto L_bb_78;
    }
L_bb_78:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_95_0147;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4553148 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_80;
L_bb_79:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4566149 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_80;
L_bb_80:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71E4U);
    call4579150 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71E4U));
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
    ld4629152 = frame0.var_m8;
    EAX_109_0154 = ld4629152;
    goto L_bb_85;
L_bb_84:
    add4662153 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_109_0154 = add4662153;
    goto L_bb_85;
L_bb_85:
    if (((unsigned)EAX_109_0154 == 2)) {
        goto L_bb_87;
    } else {
        goto L_bb_86;
    }
L_bb_86:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_109_0154;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4682155 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_88;
L_bb_87:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4695156 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_88;
L_bb_88:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71F4U);
    call4708157 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71F4U));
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
    ld4753159 = frame0.var_m8;
    EAX_123_0161 = ld4753159;
    goto L_bb_93;
L_bb_92:
    sub4786160 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_123_0161 = sub4786160;
    goto L_bb_93;
L_bb_93:
    if (((unsigned)EAX_123_0161 == 0x62)) {
        goto L_bb_95;
    } else {
        goto L_bb_94;
    }
L_bb_94:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_123_0161;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4806162 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_96;
L_bb_95:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4819163 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_96;
L_bb_96:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7204U);
    call4832164 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7204U));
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
    ld4885166 = frame0.var_m8;
    EAX_137_0168 = ld4885166;
    goto L_bb_101;
L_bb_100:
    sub4918167 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_137_0168 = sub4918167;
    goto L_bb_101;
L_bb_101:
    if (((unsigned)EAX_137_0168 == 0x62)) {
        goto L_bb_103;
    } else {
        goto L_bb_102;
    }
L_bb_102:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_137_0168;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4938169 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_104;
L_bb_103:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4951170 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_104;
L_bb_104:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U);
    call4964171 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U));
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
    ld4998173 = frame0.var_m8;
    EAX_161_0181 = ld4998173;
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
    ld5059175 = frame0.var_m8;
    EAX_160_0180 = ld5059175;
    goto L_bb_116;
L_bb_112:
    ld5093176 = frame0.var_m8;
    if (((unsigned)ld5093176 == 1)) {
        goto L_bb_114;
    } else {
        goto L_bb_113;
    }
L_bb_113:
    *(uint32_t *)((char*)&frame0 + 32) = ld5093176;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5107177 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_115;
L_bb_114:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U);
    call5120178 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U));
    goto L_bb_115;
L_bb_115:
    add5136179 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_160_0180 = add5136179;
    goto L_bb_116;
L_bb_116:
    EAX_161_0181 = EAX_160_0180;
    goto L_bb_117;
L_bb_117:
    if (((unsigned)EAX_161_0181 == 2)) {
        goto L_bb_119;
    } else {
        goto L_bb_118;
    }
L_bb_118:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_161_0181;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5156182 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_120;
L_bb_119:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5169183 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_120;
L_bb_120:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7234U);
    call5182184 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7234U));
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
    ld5228186 = frame0.var_m8;
    EAX_186_0194 = ld5228186;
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
    ld5289188 = frame0.var_m8;
    EAX_185_0193 = ld5289188;
    goto L_bb_132;
L_bb_128:
    ld5323189 = frame0.var_m8;
    if (((unsigned)ld5323189 == 1)) {
        goto L_bb_130;
    } else {
        goto L_bb_129;
    }
L_bb_129:
    *(uint32_t *)((char*)&frame0 + 32) = ld5323189;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5337190 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_131;
L_bb_130:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U);
    call5350191 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U));
    goto L_bb_131;
L_bb_131:
    add5366192 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_185_0193 = add5366192;
    goto L_bb_132;
L_bb_132:
    EAX_186_0194 = EAX_185_0193;
    goto L_bb_133;
L_bb_133:
    if (((unsigned)EAX_186_0194 == 2)) {
        goto L_bb_135;
    } else {
        goto L_bb_134;
    }
L_bb_134:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_186_0194;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5386195 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_136;
L_bb_135:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5399196 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_136;
L_bb_136:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7244U);
    call5412197 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7244U));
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
    ld5455199 = frame0.var_m8;
    EAX_194_0200 = ld5455199;
    goto L_bb_141;
L_bb_141:
    if (((unsigned)EAX_194_0200 == 2)) {
        goto L_bb_147;
    } else {
        goto L_bb_142;
    }
L_bb_142:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_194_0200;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5470201 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_148;
L_bb_144:
    neverd_seh_normal = 0;
    __try {
        ld5513202 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5513202 + 1);
        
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
    ld5538203 = frame0.var_m8;
    EAX_194_0200 = ld5538203;
    goto L_bb_141;
L_bb_147:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5555204 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_148;
L_bb_148:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7254U);
    call5568205 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7254U));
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
seh_cleanup932:
                goto seh_cleanup933;
seh_cleanup933:
                ld5602833 = frame0.var_m8;
                goto seh_cleanup934;
seh_cleanup934:
                frame0.var_m8 = (ld5602833 + 1);
                EBP_51_0207 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5602_normal206 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_153_normal;
L_bb_153_normal:
        frame0.var_m8 = (ld5602_normal206 + 1);
        EBP_51_0207 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    add5624208 = ((((EBP_51_0207 + -120) - 4) - 4) - 4) + 0xC;
    ld5630209 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0207 + 0x6C))));
    if (((unsigned)ld5630209 == 3)) {
        goto L_bb_158;
    } else {
        goto L_bb_156;
    }
L_bb_156:
    sub5637210 = add5624208 - 4;
    *(uint32_t *)((void*)sub5637210) = ld5630209;
    *(uint32_t *)((void*)(sub5637210 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5644211 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_159;
L_bb_158:
    *(uint32_t *)((void*)(add5624208 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5670212 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_159;
L_bb_159:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7264U);
    call5683213 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7264U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0207 + 0x6C)))) = 0;
    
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
                *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_51_0207 + 0x6C))) = 1;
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
        ld5803_normal215 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5803_normal215 + 1);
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
    ld5742216 = frame0.var_m8;
    if (((unsigned)ld5742216 == 4)) {
        goto L_bb_173;
    } else {
        goto L_bb_167;
    }
L_bb_167:
    *(uint32_t *)((char*)&frame0 + 32) = ld5742216;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5755217 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_174;
L_bb_169:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld5772218 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld5772218 + 1);
            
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
        ld5803_local_unwind219 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5803_local_unwind219 + 1);
        goto L_bb_170;
L_bb_170:
        ld5797220 = *((uint32_t volatile*)(&frame0.var_m8));
        neverd_seh_normal = 1;
        goto L_bb_165;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_173:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5827221 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_174;
L_bb_174:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7274U);
    call5840222 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7274U));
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
seh_cleanup939:
                goto seh_cleanup940;
seh_cleanup940:
                ld5875834 = frame0.var_m8;
                goto seh_cleanup941;
seh_cleanup941:
                frame0.var_m8 = (ld5875834 + 1);
                EBP_57_0224 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5875_normal223 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_179_normal;
L_bb_179_normal:
        frame0.var_m8 = (ld5875_normal223 + 1);
        EBP_57_0224 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_180;
L_bb_180:
        add5883225 = EBP_57_0224 + -120;
        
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
    ld5898226 = *(uint32_t *)((void*)(EBP_57_0224 + 0x6C));
    goto L_bb_183;
L_bb_183:
    if (((unsigned)ld5898226 == 3)) {
        goto L_bb_186;
    } else {
        goto L_bb_184;
    }
L_bb_184:
    sub5905227 = add5883225 - 4;
    *(uint32_t *)((void*)sub5905227) = ld5898226;
    *(uint32_t *)((void*)(sub5905227 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5912228 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_187;
L_bb_186:
    *(uint32_t *)((void*)(add5883225 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5938229 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_187;
L_bb_187:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7284U);
    call5951230 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7284U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_188;
L_bb_188:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C))) = 1;
        add5972231 = EBP_57_0224 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 32) = add5972231;
        *(uint32_t*)((char*)&frame0 + 28) = -1073741819;
        sub_401270(-1073741819, add5972231);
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
    ld6010233 = *(uint32_t *)((void*)(EBP_57_0224 + 0x6C));
    goto L_bb_190;
L_bb_190:
    if (((unsigned)ld6010233 == 4)) {
        goto L_bb_193;
    } else {
        goto L_bb_191;
    }
L_bb_191:
    *(uint32_t *)((char*)&frame0 + 32) = ld6010233;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6023234 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_194;
L_bb_193:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6049235 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_194;
L_bb_194:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7294U);
    call6062236 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7294U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_195;
L_bb_195:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C))) = 1;
        add6083237 = EBP_57_0224 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 32) = add6083237;
        sub_4014A0(add6083237);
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
    ld6118239 = *(uint32_t *)((void*)(EBP_57_0224 + 0x6C));
    if (((unsigned)ld6118239 == 5)) {
        goto L_bb_198;
    } else {
        goto L_bb_196;
    }
L_bb_196:
    *(uint32_t *)((char*)&frame0 + 32) = ld6118239;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6131240 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_199;
L_bb_198:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6163241 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_199;
L_bb_199:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72A4U);
    call6176242 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72A4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C)))) = 0;
    add6191243 = EBP_57_0224 + -104;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF8 = -2;
    frame0.var_mFC = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m100 = 3;
    frame0.var_m104 = add6191243;
    call6212244 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6191243), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_200;
L_bb_200:
    if (((unsigned)call6212244 == 0)) {
        goto L_bb_796;
    } else {
        goto L_bb_201;
    }
L_bb_201:
    add6236245 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C)))) = add6236245;
    if (((unsigned)add6236245 == 2)) {
        goto L_bb_203;
    } else {
        goto L_bb_202;
    }
L_bb_202:
    *(uint32_t *)((char*)&frame0 + 32) = add6236245;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6255246 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_204;
L_bb_203:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6268247 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_204;
L_bb_204:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72B4U);
    call6281248 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72B4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C)))) = 0;
    add6296249 = EBP_57_0224 + -104;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF8 = -2;
    frame0.var_mFC = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m100 = 3;
    frame0.var_m104 = add6296249;
    call6317250 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6296249), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_205;
L_bb_205:
    if (((unsigned)call6317250 == 0)) {
        goto L_bb_797;
    } else {
        goto L_bb_206;
    }
L_bb_206:
    add6341251 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C)))) = add6341251;
    if (((unsigned)add6341251 == 3)) {
        goto L_bb_208;
    } else {
        goto L_bb_207;
    }
L_bb_207:
    *(uint32_t *)((char*)&frame0 + 32) = add6341251;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6360252 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_209;
L_bb_208:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6373253 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_209;
L_bb_209:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72C4U);
    call6386254 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72C4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_seh_after_wait;
L_seh_after_wait:
    neverd_seh_normal = 0;
    __try {
        add6403255 = EBP_57_0224 + -104;
        *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
        *(uint32_t*)((char*)&frame0 + 28) = 0x1D;
        frame0.var_mF8 = (uint32_t)(void*)_seh_longjmp_unwind4;
        frame0.var_mFC = 3;
        frame0.var_m100 = add6403255;
        __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6403255), 3, (uint32_t)(void*)_seh_longjmp_unwind4, 0x1D, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
        goto L_bb_210;
L_bb_210:
        ld6440257 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C))) = (ld6440257 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_212_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup946:
            goto seh_cleanup947;
seh_cleanup947:
            add6497809 = frame0.var_m8 + 1;
            frame0.var_m8 += 1;
            if (((unsigned)add6497809 == 2)) {
                goto seh_cleanup948;
            } else {
                goto seh_cleanup949;
            }
seh_cleanup948:
            frame0.var_m8 = 3;
            *(uint32_t *)((char*)&frame0 + 32) = 1;
            *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
            __builtin_unreachable();
seh_cleanup949:
            goto seh_cleanup_done950;
seh_cleanup_done950:;
        }
    }
L_bb_212_normal:
    add6497_normal258 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    if (((unsigned)add6497_normal258 == 2)) {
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
    ld6461259 = *(uint32_t *)((void*)(EBP_57_0224 + 0x6C));
    if (((unsigned)ld6461259 == 5)) {
        goto L_bb_214;
    } else {
        goto L_bb_211;
    }
L_bb_211:
    *(uint32_t *)((char*)&frame0 + 32) = ld6461259;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6474260 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_215;
L_bb_214:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6513261 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_215;
L_bb_215:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72D4U);
    call6526262 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72D4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C)))) = 0;
    add6541263 = EBP_57_0224 + -104;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF8 = -2;
    frame0.var_mFC = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m100 = 3;
    frame0.var_m104 = add6541263;
    call6562264 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6541263), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_216;
L_bb_216:
    if (((unsigned)call6562264 == 0)) {
        goto L_bb_803;
    } else {
        goto L_bb_219;
    }
L_bb_218:
    add6586265 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_314_0267 = add6586265;
    goto L_bb_220;
L_bb_219:
    add6598266 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C)))) = add6598266;
    EAX_314_0267 = add6598266;
    goto L_bb_220;
L_bb_220:
    if (((unsigned)EAX_314_0267 == 3)) {
        goto L_bb_222;
    } else {
        goto L_bb_221;
    }
L_bb_221:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_314_0267;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6618268 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_223;
L_bb_222:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6631269 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_223;
L_bb_223:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72E4U);
    call6644270 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72E4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF8 = -2;
    frame0.var_mFC = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m100 = 3;
    frame0.var_m104 = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call6679271 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_224;
L_bb_224:
    if (((unsigned)call6679271 != 0)) {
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
                    ld6698272 = *((uint32_t volatile*)(&frame0.var_m8));
                    frame0.var_m8 = (ld6698272 + 1);
                    *(uint32_t*)((char*)&frame0 + 32) = call6679271;
                    *(uint32_t*)((char*)&frame0 + 28) = call6679271;
                    frame0.var_mF8 = call6679271;
                    frame0.var_mFC = -1073741675;
                    ld6726273 = *((uint32_t volatile*)(&frame0.var_mF8));
                    memptr6730274 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 28));
                    ld6731275 = *((uint32_t volatile*)(memptr6730274));
                    memptr6735276 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 32));
                    ld6736277 = *((uint32_t volatile*)(memptr6735276));
                    RaiseException(-1073741675, ld6726273, ld6731275, (const uintptr_t *)(uintptr_t)(ld6736277));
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
                ld6781_normal279 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld6781_normal279 + 1);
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
                    ld13103862 = frame0.var_m8;
                    frame0.var_m8 = (ld13103862 + 1);
                    *(uint32_t *)((char*)&frame0 + 32) = 1;
                    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_808_normal:
            neverd_seh_normal = 0;
            ld13103_normal280 = *((uint32_t volatile*)(&frame0.var_m8));
            goto L_bb_809_normal;
L_bb_809_normal:
            frame0.var_m8 = (ld13103_normal280 + 1);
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
    add6808281 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_333_0283 = add6808281;
    goto L_bb_238;
L_bb_237:
    add6820282 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_333_0283 = add6820282;
    goto L_bb_238;
L_bb_238:
    if (((unsigned)EAX_333_0283 == 5)) {
        goto L_bb_240;
    } else {
        goto L_bb_239;
    }
L_bb_239:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_333_0283;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6840284 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_241;
L_bb_240:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6853285 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_241;
L_bb_241:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72F4U);
    call6866286 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72F4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF8 = -2;
    frame0.var_mFC = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m100 = 3;
    frame0.var_m104 = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call6901287 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_242;
L_bb_242:
    if (((unsigned)call6901287 == 0)) {
        goto L_bb_810;
    } else {
        goto L_bb_247;
    }
L_bb_246:
    add6951288 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_352_0290 = add6951288;
    goto L_bb_248;
L_bb_247:
    add6963289 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_352_0290 = add6963289;
    goto L_bb_248;
L_bb_248:
    if (((unsigned)EAX_352_0290 == 7)) {
        goto L_bb_250;
    } else {
        goto L_bb_249;
    }
L_bb_249:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_352_0290;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6983291 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_251;
L_bb_250:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6996292 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_251;
L_bb_251:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7304U);
    call7009293 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7304U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U);
    frame0.var_mF8 = -2;
    frame0.var_mFC = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m100 = 3;
    frame0.var_m104 = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call7044294 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9000U));
    goto L_bb_252;
L_bb_252:
    if (((unsigned)call7044294 == 0)) {
        goto L_bb_814;
    } else {
        goto L_bb_257;
    }
L_bb_256:
    add7094295 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_368_0297 = add7094295;
    goto L_bb_258;
L_bb_257:
    add7106296 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_368_0297 = add7106296;
    goto L_bb_258;
L_bb_258:
    if (((unsigned)EAX_368_0297 == 8)) {
        goto L_bb_260;
    } else {
        goto L_bb_259;
    }
L_bb_259:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_368_0297;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7126298 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_261;
L_bb_260:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7139299 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_261;
L_bb_261:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7314U);
    call7152300 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7314U));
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
            ld7172301 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld7172301 + 1);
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
        ld7238303 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7238303 + 2);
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
    ld7251304 = frame0.var_m8;
    EAX_386_0306 = ld7251304;
    goto L_bb_271;
L_bb_270:
    add7258305 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_386_0306 = add7258305;
    goto L_bb_271;
L_bb_271:
    if (((unsigned)EAX_386_0306 == 0x37)) {
        goto L_bb_273;
    } else {
        goto L_bb_272;
    }
L_bb_272:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_386_0306;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7278307 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_274;
L_bb_273:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7291308 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_274;
L_bb_274:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7324U);
    call7304309 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7324U));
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
    ld7356311 = frame0.var_m8;
    EAX_400_0313 = ld7356311;
    goto L_bb_279;
L_bb_278:
    add7389312 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_400_0313 = add7389312;
    goto L_bb_279;
L_bb_279:
    if (((unsigned)EAX_400_0313 == 2)) {
        goto L_bb_281;
    } else {
        goto L_bb_280;
    }
L_bb_280:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_400_0313;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7409314 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_282;
L_bb_281:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7422315 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_282;
L_bb_282:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U);
    call7435316 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U));
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call7448317 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7350U);
    call7461318 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7350U));
    frame0.var_m8 = 0;
    BL_1_0_low319 = 0;
    EDX_192_0320 = 0;
    ECX_205_0321 = 0;
    EAX_408_0322 = 0;
    goto L_bb_283;
L_bb_283:
    frame0.var_mC = ECX_205_0321;
    if ((10 <= (unsigned)EDX_192_0320)) {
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
        if (BL_1_0_low319) {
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
    ld7489323 = frame0.var_m8;
    ECX_223_0330 = ECX_205_0321;
    EAX_435_0331 = ld7489323;
    goto L_bb_293;
L_bb_288:
    __try {
        add7490324 = EAX_408_0322 + 1;
        frame0.var_m8 = add7490324;
        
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
    ld7501325 = frame0.var_m8;
    goto L_bb_291;
L_bb_291:
    ld7508326 = frame0.var_mC;
    ECX_222_0327 = ld7508326;
    EAX_433_0328 = (ld7501325 + 0x28);
    goto L_bb_292;
L_seh_try_end_46_2:
    __try {
        ECX_222_0327 = ECX_205_0321;
        EAX_433_0328 = add7490324;
        goto L_bb_292;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_290;
    }
L_bb_292:
    add7511329 = EAX_433_0328 + 2;
    frame0.var_m8 = add7511329;
    ECX_223_0330 = ECX_222_0327;
    EAX_435_0331 = add7511329;
    goto L_bb_293;
L_bb_293:
    add7516332 = ECX_223_0330 + 1;
    BL_1_0_low319 = ((uint8_t)(add7516332) & 0x1);
    EDX_192_0320 = add7516332;
    ECX_205_0321 = add7516332;
    EAX_408_0322 = EAX_435_0331;
    goto L_bb_283;
L_bb_294:
    if (((unsigned)EAX_408_0322 == 0xF)) {
        goto L_bb_296;
    } else {
        goto L_bb_295;
    }
L_bb_295:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_408_0322;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7534333 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_297;
L_bb_296:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7547334 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_297;
L_bb_297:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7360U);
    call7560335 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7360U));
    frame0.var_m8 = 0;
    DL_198_0_low336 = 0;
    ESI_16_0337 = 0;
    ECX_211_0338 = 0;
    EAX_416_0339 = 0;
    goto L_bb_298;
L_bb_298:
    frame0.var_mC = ESI_16_0337;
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
        if (DL_198_0_low336) {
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
    ld7604340 = frame0.var_m8;
    EAX_424_0342 = ld7604340;
    goto L_bb_305;
L_bb_303:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (EAX_416_0339 + 1);
        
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
    add7632341 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_424_0342 = add7632341;
    goto L_bb_305;
L_bb_305:
    add7639343 = ESI_16_0337 + 1;
    DL_198_0_low336 = ((uint8_t)(add7639343) & 0x1);
    ESI_16_0337 = add7639343;
    ECX_211_0338 = add7639343;
    EAX_416_0339 = EAX_424_0342;
    goto L_bb_298;
L_bb_307:
    if (((unsigned)EAX_416_0339 == 0x28)) {
        goto L_bb_309;
    } else {
        goto L_bb_308;
    }
L_bb_308:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_416_0339;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7676344 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_310;
L_bb_309:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7689345 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_310;
L_bb_310:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7370U);
    call7702346 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7370U));
    frame0.var_m8 = 0;
    CL_215_0_low347 = 0;
    EDX_211_0348 = 0;
    ECX_225_0349 = 0;
    EAX_438_0350 = 0;
    goto L_bb_311;
L_bb_311:
    frame0.var_mC = ECX_225_0349;
    if ((10 <= (unsigned)EDX_211_0348)) {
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
            if (CL_215_0_low347) {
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
    ld7732351 = frame0.var_m8;
    ECX_251_0364 = ECX_225_0349;
    EAX_469_0365 = ld7732351;
    goto L_bb_326;
L_bb_317:
    __try {
        __try {
            add7733352 = EAX_438_0350 + 1;
            frame0.var_m8 = add7733352;
            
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
        ld7744353 = *((uint32_t volatile*)(&frame0.var_m8));
        add7745354 = ld7744353 + 10;
        frame0.var_m8 = add7745354;
        goto L_bb_320;
L_bb_320:
        ld7756355 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_248_0356 = ld7756355;
        EAX_462_0357 = add7745354;
        goto L_bb_321;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_seh_try_end_49_2:
    __try {
        __try {
            ECX_248_0356 = ECX_225_0349;
            EAX_462_0357 = add7733352;
            goto L_bb_321;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_319;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_321:
    __try {
        add7760358 = EAX_462_0357 + 2;
        frame0.var_m8 = add7760358;
        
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
    ld7770359 = frame0.var_m8;
    goto L_bb_324;
L_bb_324:
    ld7777360 = frame0.var_mC;
    ECX_250_0361 = ld7777360;
    EAX_467_0362 = (ld7770359 + 0x14);
    goto L_bb_325;
L_seh_try_end_48_3:
    __try {
        ECX_250_0361 = ECX_248_0356;
        EAX_467_0362 = add7760358;
        goto L_bb_325;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_325:
    add7780363 = EAX_467_0362 + 3;
    frame0.var_m8 = add7780363;
    ECX_251_0364 = ECX_250_0361;
    EAX_469_0365 = add7780363;
    goto L_bb_326;
L_bb_326:
    add7785366 = ECX_251_0364 + 1;
    CL_215_0_low347 = ((uint8_t)(add7785366) & 0x1);
    EDX_211_0348 = add7785366;
    ECX_225_0349 = add7785366;
    EAX_438_0350 = EAX_469_0365;
    goto L_bb_311;
L_bb_327:
    if (((unsigned)EAX_438_0350 == 0x1E)) {
        goto L_bb_329;
    } else {
        goto L_bb_328;
    }
L_bb_328:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_438_0350;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7801367 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_330;
L_bb_329:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7814368 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_330;
L_bb_330:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7380U);
    call7827369 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7380U));
    frame0.var_m8 = 0;
    frame0.var_mC = 0;
    DL_217_0_low370 = 0;
    ECX_231_0371 = 0;
    EAX_446_0372 = 0;
    goto L_bb_331;
L_bb_331:
    if ((10 <= (unsigned)EAX_446_0372)) {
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
            if (DL_217_0_low370) {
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
        ld7952_local_unwind373 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7952_local_unwind373 + 2);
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
    ld7869374 = frame0.var_m8;
    ECX_241_0378 = ld7869374;
    goto L_bb_340;
L_bb_337:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (ECX_231_0371 + 1);
            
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
        ld7952_normal375 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7952_normal375 + 2);
        goto L_bb_338_finally_after;
L_bb_338_finally_after:
        ld7899376 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7899376 + 3);
        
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
    add7925377 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    ECX_241_0378 = add7925377;
    goto L_bb_340;
L_bb_340:
    add7938379 = frame0.var_mC + 1;
    frame0.var_mC += 1;
    DL_217_0_low370 = ((uint8_t)(add7938379) & 0x1);
    ECX_231_0371 = ECX_241_0378;
    EAX_446_0372 = add7938379;
    goto L_bb_331;
L_bb_343:
    if (((unsigned)ECX_231_0371 == 0x69)) {
        goto L_bb_345;
    } else {
        goto L_bb_344;
    }
L_bb_344:
    *(uint32_t *)((char*)&frame0 + 32) = ECX_231_0371;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7987380 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_346;
L_bb_345:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8000381 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_346;
L_bb_346:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7390U);
    call8013382 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7390U));
    BL_10_0_low383 = 0;
    EDX_232_0384 = 0;
    ECX_257_0385 = 0;
    EAX_472_0386 = 0;
    goto L_bb_347;
L_bb_347:
    frame0.var_mC = ECX_257_0385;
    frame0.var_m8 = EAX_472_0386;
    if ((10 <= (unsigned)EDX_232_0384)) {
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
        if (BL_10_0_low383) {
            goto L_bb_351;
        } else {
            goto L_bb_350;
        }
L_bb_350:
        frame0.var_m8 = (EAX_472_0386 + 1);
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
seh_cleanup958:
            goto seh_cleanup959;
seh_cleanup959:
            ld8067810 = frame0.var_m8;
            ld8073811 = frame0.var_mC;
            goto seh_cleanup960;
seh_cleanup960:
            EAX_482_0389 = (ld8067810 + 2);
            t58_203_0390 = ld8073811;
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
    ld8067_normal387 = frame0.var_m8;
    ld8073_normal388 = frame0.var_mC;
    goto L_bb_354_normal;
L_bb_354_normal:
    EAX_482_0389 = (ld8067_normal387 + 2);
    t58_203_0390 = ld8073_normal388;
    goto L_bb_355;
L_bb_355:
    add8077391 = t58_203_0390 + 1;
    BL_10_0_low383 = ((uint8_t)(add8077391) & 0x1);
    EDX_232_0384 = add8077391;
    ECX_257_0385 = add8077391;
    EAX_472_0386 = EAX_482_0389;
    goto L_bb_347;
L_bb_356:
    if (((unsigned)EAX_472_0386 == 0x19)) {
        goto L_bb_358;
    } else {
        goto L_bb_357;
    }
L_bb_357:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_472_0386;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8095392 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_359;
L_bb_358:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8108393 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_359;
L_bb_359:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A0U);
    call8121394 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A0U));
    frame0.var_m8 = 0;
    frame0.var_mC = 0;
    DL_240_0_low395 = 0;
    ECX_266_0396 = 0;
    EAX_483_0397 = 0;
    goto L_bb_360;
L_bb_360:
    if ((10 <= (unsigned)EAX_483_0397)) {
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
            if (DL_240_0_low395) {
                goto L_bb_365;
            } else {
                goto L_bb_364;
            }
L_bb_364:
            frame0.var_m8 = (ECX_266_0396 + 1);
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
seh_cleanup962:
                goto seh_cleanup963;
seh_cleanup963:
                ld8170835 = frame0.var_m8;
                goto seh_cleanup964;
seh_cleanup964:
                frame0.var_m8 = (ld8170835 + 2);
                EBP_100_0399 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld8170_normal398 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_368_normal;
L_bb_368_normal:
        frame0.var_m8 = (ld8170_normal398 + 2);
        EBP_100_0399 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8200400 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0399 + 0x6C))));
    goto L_bb_372;
L_bb_372:
    add8221401 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0399 + 0x68))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0399 + 0x68)))) = add8221401;
    DL_240_0_low395 = ((uint8_t)(add8221401) & 0x1);
    ECX_266_0396 = ld8200400;
    EAX_483_0397 = add8221401;
    goto L_bb_360;
L_bb_373:
    if (((unsigned)ECX_266_0396 == 0x4B)) {
        goto L_bb_375;
    } else {
        goto L_bb_374;
    }
L_bb_374:
    *(uint32_t *)((char*)&frame0 + 32) = ECX_266_0396;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8242402 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_376;
L_bb_375:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8255403 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_376;
L_bb_376:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B0U);
    call8268404 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B0U));
    frame0.var_mC = 0;
    DL_249_0_low405 = 0;
    ECX_281_0406 = 0;
    EAX_495_0407 = 0;
    goto L_bb_377;
L_bb_377:
    frame0.var_m8 = ECX_281_0406;
    if ((10 <= (unsigned)EAX_495_0407)) {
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
            if (DL_249_0_low405) {
                goto L_bb_382;
            } else {
                goto L_bb_381;
            }
L_bb_381:
            frame0.var_m8 = (ECX_281_0406 + 1);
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
        ld8344_normal408 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8344_normal408 + 2);
        goto L_bb_383_finally_after;
L_bb_383_finally_after:
        ld8318409 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8318409 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_386_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup968:
            goto seh_cleanup969;
seh_cleanup969:
            ld8357812 = frame0.var_m8;
            goto seh_cleanup970;
seh_cleanup970:
            ECX_296_0411 = (ld8357812 + 5);
            EBP_104_0412 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8357_normal410 = frame0.var_m8;
    goto L_bb_387_normal;
L_bb_387_normal:
    ECX_296_0411 = (ld8357_normal410 + 5);
    EBP_104_0412 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_388;
L_bb_388:
    add8366413 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_104_0412 + 0x68))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_104_0412 + 0x68)))) = add8366413;
    DL_249_0_low405 = ((uint8_t)(add8366413) & 0x1);
    ECX_281_0406 = ECX_296_0411;
    EAX_495_0407 = add8366413;
    goto L_bb_377;
L_bb_389:
    if (((unsigned)ECX_281_0406 == 0x73)) {
        goto L_bb_391;
    } else {
        goto L_bb_390;
    }
L_bb_390:
    *(uint32_t *)((char*)&frame0 + 32) = ECX_281_0406;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8387414 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_392;
L_bb_391:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8400415 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_392;
L_bb_392:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C0U);
    call8413416 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C0U));
    BL_15_0_low417 = 0;
    EDX_258_0418 = 0;
    ESI_29_0419 = 0;
    ECX_297_0420 = 0;
    EAX_506_0421 = 0;
    goto L_bb_393;
L_bb_393:
    frame0.var_mC = ECX_297_0420;
    frame0.var_m8 = EAX_506_0421;
    if ((10 <= (unsigned)EDX_258_0418)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(BL_15_0_low417) & 0x1))) == (uint8_t)(0))) {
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
    ld8446422 = frame0.var_m8;
    EAX_509_0423 = ld8446422;
    goto L_bb_398;
L_bb_393_phi_bb_398:
    EAX_509_0423 = EAX_506_0421;
    goto L_bb_398;
L_bb_398:
    if (((unsigned)EAX_509_0423 == 3)) {
        goto L_bb_405;
    } else {
        goto L_bb_399;
    }
L_bb_399:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_509_0423;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8459424 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_406;
L_bb_400:
    __try {
        add8469425 = ESI_29_0419 + 1;
        frame0.var_m8 = add8469425;
        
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
    ld8482426 = frame0.var_m8;
    goto L_bb_403;
L_bb_403:
    ld8489427 = frame0.var_mC;
    ECX_315_0428 = ld8489427;
    EAX_532_0429 = (ld8482426 + 0x28);
    goto L_bb_404;
L_seh_try_end_57_2:
    __try {
        ECX_315_0428 = ECX_297_0420;
        EAX_532_0429 = add8469425;
        goto L_bb_404;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_402;
    }
L_bb_404:
    add8491430 = EAX_532_0429 + 2;
    add8492431 = ECX_315_0428 + 1;
    BL_15_0_low417 = ((uint8_t)(add8492431) & 0x1);
    EDX_258_0418 = add8492431;
    ESI_29_0419 = add8491430;
    ECX_297_0420 = add8492431;
    EAX_506_0421 = add8491430;
    goto L_bb_393;
L_bb_405:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8500432 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_406;
L_bb_406:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D0U);
    call8513433 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D0U));
    BL_17_0_low434 = 0;
    EDX_264_0435 = 0;
    ESI_31_0436 = 0;
    ECX_303_0437 = 0;
    EAX_515_0438 = 0;
    goto L_bb_407;
L_bb_407:
    frame0.var_mC = ECX_303_0437;
    frame0.var_m8 = EAX_515_0438;
    if ((10 <= (unsigned)EDX_264_0435)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(BL_17_0_low434) & 0x1))) == (uint8_t)(0))) {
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
    ld8562439 = frame0.var_m8;
    EAX_523_0440 = ld8562439;
    goto L_bb_412;
L_bb_407_phi_bb_412:
    EAX_523_0440 = EAX_515_0438;
    goto L_bb_412;
L_bb_412:
    if (((unsigned)EAX_523_0440 == 8)) {
        goto L_bb_417;
    } else {
        goto L_bb_413;
    }
L_bb_413:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_523_0440;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8576441 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_418;
L_bb_414:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (ESI_31_0436 + 1);
        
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
    add8620442 = frame0.var_m8 + 3;
    add8621443 = frame0.var_mC + 1;
    BL_17_0_low434 = ((uint8_t)(add8621443) & 0x1);
    EDX_264_0435 = add8621443;
    ESI_31_0436 = add8620442;
    ECX_303_0437 = add8621443;
    EAX_515_0438 = add8620442;
    goto L_bb_407;
L_bb_417:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8648444 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_418;
L_bb_418:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E0U);
    call8661445 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E0U));
    CL_290_0_low446 = 0;
    EDX_276_0447 = 0;
    ECX_318_0448 = 0;
    EAX_536_0449 = 0;
    goto L_bb_419;
L_bb_419:
    frame0.var_mC = ECX_318_0448;
    frame0.var_m8 = EAX_536_0449;
    if ((10 <= (unsigned)EDX_276_0447)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(CL_290_0_low446) & 0x1))) == (uint8_t)(0))) {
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
    ld8694450 = frame0.var_m8;
    EAX_539_0451 = ld8694450;
    goto L_bb_425;
L_bb_419_phi_bb_425:
    EAX_539_0451 = EAX_536_0449;
    goto L_bb_425;
L_bb_425:
    if (((unsigned)EAX_539_0451 == 6)) {
        goto L_bb_436;
    } else {
        goto L_bb_426;
    }
L_bb_426:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_539_0451;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8707452 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_437;
L_bb_427:
    __try {
        __try {
            add8718453 = EAX_536_0449 + 1;
            frame0.var_m8 = add8718453;
            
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
        ld8729454 = *((uint32_t volatile*)(&frame0.var_m8));
        add8730455 = ld8729454 + 10;
        frame0.var_m8 = add8730455;
        goto L_bb_430;
L_bb_430:
        ld8741456 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_341_0457 = ld8741456;
        EAX_562_0458 = add8730455;
        goto L_bb_431;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_seh_try_end_60_2:
    __try {
        __try {
            ECX_341_0457 = ECX_318_0448;
            EAX_562_0458 = add8718453;
            goto L_bb_431;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_429;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_431:
    __try {
        add8745459 = EAX_562_0458 + 2;
        frame0.var_m8 = add8745459;
        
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
    ld8755460 = frame0.var_m8;
    goto L_bb_434;
L_bb_434:
    ld8762461 = frame0.var_mC;
    ECX_343_0462 = ld8762461;
    EAX_567_0463 = (ld8755460 + 0x14);
    goto L_bb_435;
L_seh_try_end_59_3:
    __try {
        ECX_343_0462 = ECX_341_0457;
        EAX_567_0463 = add8745459;
        goto L_bb_435;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_435:
    add8765464 = ECX_343_0462 + 1;
    CL_290_0_low446 = ((uint8_t)(add8765464) & 0x1);
    EDX_276_0447 = add8765464;
    ECX_318_0448 = add8765464;
    EAX_536_0449 = (EAX_567_0463 + 3);
    goto L_bb_419;
L_bb_436:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8771465 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_437;
L_bb_437:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F0U);
    call8784466 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F0U));
    frame0.var_mC = 0;
    DL_282_0_low467 = 0;
    ESI_37_0468 = 0;
    ECX_324_0469 = 0;
    EAX_545_0470 = 0;
    goto L_bb_438;
L_bb_438:
    frame0.var_m8 = ECX_324_0469;
    if ((10 <= (unsigned)EAX_545_0470)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_282_0_low467) & 0x1))) == (uint8_t)(0))) {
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
        ld8929_local_unwind471 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8929_local_unwind471 + 2);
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
    ld8831472 = frame0.var_m8;
    ECX_334_0473 = ld8831472;
    goto L_bb_444;
L_bb_438_phi_bb_444:
    ECX_334_0473 = ECX_324_0469;
    goto L_bb_444;
L_bb_444:
    if (((unsigned)ECX_334_0473 == 0x15)) {
        goto L_bb_451;
    } else {
        goto L_bb_445;
    }
L_bb_445:
    *(uint32_t *)((char*)&frame0 + 32) = ECX_334_0473;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8845474 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_452;
L_bb_446:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (ESI_37_0468 + 1);
            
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
        ld8929_normal475 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8929_normal475 + 2);
        goto L_bb_447_finally_after;
L_bb_447_finally_after:
        ld8883476 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8883476 + 3);
        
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
    add8908477 = frame0.var_m8 + 5;
    add8915478 = frame0.var_mC + 1;
    frame0.var_mC += 1;
    DL_282_0_low467 = ((uint8_t)(add8915478) & 0x1);
    ESI_37_0468 = add8908477;
    ECX_324_0469 = add8908477;
    EAX_545_0470 = add8915478;
    goto L_bb_438;
L_bb_451:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8954479 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_452;
L_bb_452:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7400U);
    call8967480 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7400U));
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
seh_cleanup975:
            goto seh_cleanup976;
seh_cleanup976:
            ld9002813 = frame0.var_m8;
            goto seh_cleanup977;
seh_cleanup977:
            add9003814 = ld9002813 + 2;
            frame0.var_m8 = add9003814;
            EAX_572_0483 = add9003814;
            EBP_116_0484 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9002_normal481 = frame0.var_m8;
    goto L_bb_456_normal;
L_bb_456_normal:
    add9003_normal482 = ld9002_normal481 + 2;
    frame0.var_m8 = add9003_normal482;
    EAX_572_0483 = add9003_normal482;
    EBP_116_0484 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_457;
L_bb_457:
    add9010485 = EBP_116_0484 + -120;
    if (((unsigned)EAX_572_0483 == 2)) {
        goto L_bb_459;
    } else {
        goto L_bb_458;
    }
L_bb_458:
    sub9017486 = add9010485 - 4;
    *(uint32_t *)((void*)sub9017486) = EAX_572_0483;
    *(uint32_t *)((void*)(sub9017486 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9024487 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_460;
L_bb_459:
    *(uint32_t *)((void*)(add9010485 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9037488 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_460;
L_bb_460:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7410U);
    call9050489 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7410U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_116_0484 + 0x6C)))) = 0;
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
seh_cleanup979:
                goto seh_cleanup980;
seh_cleanup980:
                ld9087836 = frame0.var_m8;
                goto seh_cleanup981;
seh_cleanup981:
                frame0.var_m8 = (ld9087836 + 2);
                EBP_117_0491 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld9087_normal490 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_468_normal;
L_bb_468_normal:
        frame0.var_m8 = (ld9087_normal490 + 2);
        EBP_117_0491 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9116492 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_117_0491 + 0x6C))));
    goto L_bb_471;
L_bb_471:
    if (((unsigned)ld9116492 == 7)) {
        goto L_bb_474;
    } else {
        goto L_bb_472;
    }
L_bb_472:
    *(uint32_t *)((char*)&frame0 + 32) = ld9116492;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9131493 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_475;
L_bb_474:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9157494 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_475;
L_bb_475:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7420U);
    call9170495 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7420U));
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
        ld9225_normal496 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9225_normal496 + 2);
        goto L_bb_478_finally_after;
L_bb_478_finally_after:
        ld9203497 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9203497 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_481_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup985:
            goto seh_cleanup986;
seh_cleanup986:
            ld9238815 = frame0.var_m8;
            goto seh_cleanup987;
seh_cleanup987:
            add9239816 = ld9238815 + 5;
            frame0.var_m8 = add9239816;
            EAX_595_0500 = add9239816;
            EBP_121_0501 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9238_normal498 = frame0.var_m8;
    goto L_bb_482_normal;
L_bb_482_normal:
    add9239_normal499 = ld9238_normal498 + 5;
    frame0.var_m8 = add9239_normal499;
    EAX_595_0500 = add9239_normal499;
    EBP_121_0501 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_483;
L_bb_483:
    add9246502 = EBP_121_0501 + -120;
    if (((unsigned)EAX_595_0500 == 0xB)) {
        goto L_bb_485;
    } else {
        goto L_bb_484;
    }
L_bb_484:
    sub9253503 = add9246502 - 4;
    *(uint32_t *)((void*)sub9253503) = EAX_595_0500;
    *(uint32_t *)((void*)(sub9253503 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9260504 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_486;
L_bb_485:
    *(uint32_t *)((void*)(add9246502 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9273505 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_486;
L_bb_486:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7430U);
    call9286506 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7430U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0501 + 0x6C)))) = 0;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0501 + 0x68)))) = 1;
    ld9311507 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0501 + 100))));
    if (((unsigned)ld9311507 == 0)) {
        goto L_bb_496;
    } else {
        goto L_bb_487;
    }
L_bb_487:
    if (((unsigned)ld9311507 != 1)) {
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
    ld9328508 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0501 + 0x6C))));
    EAX_606_0511 = ld9328508;
    goto L_bb_494;
L_bb_492:
    ld9334509 = frame0.var_m8;
    goto L_bb_493;
L_bb_493:
    add9335510 = ld9334509 + 0x2A;
    frame0.var_m8 = add9335510;
    EAX_606_0511 = add9335510;
    goto L_bb_494;
L_bb_487_phi_bb_494:
    EAX_606_0511 = 0;
    goto L_bb_494;
L_bb_494:
    if (((unsigned)EAX_606_0511 != 0)) {
        goto L_bb_494_phi_bb_497;
    } else {
        goto L_bb_495;
    }
L_bb_495:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9346512 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_498;
L_bb_496:
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0501 + 0x6C)))) = 100;
    EAX_608_0513 = 100;
    goto L_bb_497;
L_bb_494_phi_bb_497:
    EAX_608_0513 = EAX_606_0511;
    goto L_bb_497;
L_bb_497:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_608_0513;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9367514 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_498;
L_bb_498:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7440U);
    call9381515 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7440U));
    frame0.var_m8 = 0;
    ld9401516 = frame0.var_m10;
    if (((unsigned)ld9401516 == 0)) {
        goto L_bb_506;
    } else {
        goto L_bb_499;
    }
L_bb_499:
    if (((unsigned)ld9401516 != 1)) {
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
    ld9431517 = frame0.var_m8;
    EAX_616_0518 = ld9431517;
    goto L_bb_504;
L_bb_499_phi_bb_504:
    EAX_616_0518 = 0;
    goto L_bb_504;
L_bb_504:
    if (((unsigned)EAX_616_0518 != 2)) {
        goto L_bb_504_phi_bb_507;
    } else {
        goto L_bb_505;
    }
L_bb_505:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9450519 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_508;
L_bb_506:
    frame0.var_m8 = 100;
    EAX_619_0520 = 100;
    goto L_bb_507;
L_bb_504_phi_bb_507:
    EAX_619_0520 = EAX_616_0518;
    goto L_bb_507;
L_bb_507:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_619_0520;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9471521 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_508;
L_bb_508:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7450U);
    call9484522 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7450U));
    frame0.var_m8 = 0;
    ld9505523 = frame0.var_m10;
    if (((unsigned)ld9505523 == 0)) {
        goto L_bb_523;
    } else {
        goto L_bb_509;
    }
L_bb_509:
    if (((unsigned)ld9505523 != 1)) {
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
    ld9522524 = frame0.var_m8;
    EAX_637_0531 = ld9522524;
    goto L_bb_521;
L_bb_515:
    __try {
        ld9530525 = *((uint32_t volatile*)(&frame0.var_m8));
        add9531526 = ld9530525 + 10;
        frame0.var_m8 = add9531526;
        goto L_bb_516;
L_bb_516:
        add9538527 = add9531526 + 2;
        frame0.var_m8 = add9538527;
        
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
    ld9549528 = frame0.var_m8;
    EAX_635_0529 = (ld9549528 + 0x14);
    goto L_bb_520;
L_seh_try_end_70_3:
    __try {
        EAX_635_0529 = add9538527;
        goto L_bb_520;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_518;
    }
L_bb_520:
    add9552530 = EAX_635_0529 + 3;
    frame0.var_m8 = add9552530;
    EAX_637_0531 = add9552530;
    goto L_bb_521;
L_bb_509_phi_bb_521:
    EAX_637_0531 = 0;
    goto L_bb_521;
L_bb_521:
    if (((unsigned)EAX_637_0531 != 0)) {
        goto L_bb_521_phi_bb_524;
    } else {
        goto L_bb_522;
    }
L_bb_522:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9562532 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_525;
L_bb_523:
    frame0.var_m8 = 100;
    EAX_639_0533 = 100;
    goto L_bb_524;
L_bb_521_phi_bb_524:
    EAX_639_0533 = EAX_637_0531;
    goto L_bb_524;
L_bb_524:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_639_0533;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9583534 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_525;
L_bb_525:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7460U);
    call9597535 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7460U));
    frame0.var_m8 = 0;
    ld9617536 = frame0.var_m10;
    if (((unsigned)ld9617536 == 0)) {
        goto L_bb_535;
    } else {
        goto L_bb_526;
    }
L_bb_526:
    if (((unsigned)ld9617536 != 1)) {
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
        ld9653_local_unwind537 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9653_local_unwind537 + 2);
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
    ld9647538 = frame0.var_m8;
    EAX_647_0539 = ld9647538;
    goto L_bb_532;
L_bb_526_phi_bb_532:
    EAX_647_0539 = 0;
    goto L_bb_532;
L_bb_532:
    if (((unsigned)EAX_647_0539 != 6)) {
        goto L_bb_532_phi_bb_536;
    } else {
        goto L_bb_533;
    }
L_bb_533:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9666540 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_537;
L_bb_535:
    frame0.var_m8 = 100;
    EAX_650_0541 = 100;
    goto L_bb_536;
L_bb_532_phi_bb_536:
    EAX_650_0541 = EAX_647_0539;
    goto L_bb_536;
L_bb_536:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_650_0541;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9700542 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_537;
L_bb_537:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7470U);
    call9713543 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7470U));
    frame0.var_m8 = 0;
    ld9734544 = frame0.var_m10;
    if (((unsigned)ld9734544 == 0)) {
        goto L_bb_547;
    } else {
        goto L_bb_538;
    }
L_bb_538:
    if (((unsigned)ld9734544 != 1)) {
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
seh_cleanup992:
            goto seh_cleanup993;
seh_cleanup993:
            ld9767817 = frame0.var_m8;
            goto seh_cleanup994;
seh_cleanup994:
            add9768818 = ld9767817 + 2;
            frame0.var_m8 = add9768818;
            EAX_663_0547 = add9768818;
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
    ld9767_normal545 = frame0.var_m8;
    goto L_bb_543_normal;
L_bb_543_normal:
    add9768_normal546 = ld9767_normal545 + 2;
    frame0.var_m8 = add9768_normal546;
    EAX_663_0547 = add9768_normal546;
    goto L_bb_544;
L_bb_544:
    EAX_664_0548 = EAX_663_0547;
    goto L_bb_545;
L_bb_538_phi_bb_545:
    EAX_664_0548 = 0;
    goto L_bb_545;
L_bb_545:
    if (((unsigned)EAX_664_0548 != 3)) {
        goto L_bb_545_phi_bb_548;
    } else {
        goto L_bb_546;
    }
L_bb_546:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9779549 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_549;
L_bb_547:
    frame0.var_m8 = 100;
    EAX_666_0550 = 100;
    goto L_bb_548;
L_bb_545_phi_bb_548:
    EAX_666_0550 = EAX_664_0548;
    goto L_bb_548;
L_bb_548:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_666_0550;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9800551 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_549;
L_bb_549:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7480U);
    call9814552 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7480U));
    frame0.var_m8 = 0;
    ld9834553 = frame0.var_m10;
    if (((unsigned)ld9834553 == 0)) {
        goto L_bb_562;
    } else {
        goto L_bb_550;
    }
L_bb_550:
    if (((unsigned)ld9834553 != 1)) {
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
seh_cleanup996:
                goto seh_cleanup997;
seh_cleanup997:
                ld9867837 = frame0.var_m8;
                goto seh_cleanup998;
seh_cleanup998:
                frame0.var_m8 = (ld9867837 + 2);
                EBP_139_0555 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld9867_normal554 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_556_normal;
L_bb_556_normal:
        frame0.var_m8 = (ld9867_normal554 + 2);
        EBP_139_0555 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9894556 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_139_0555 + 0x6C))));
    EAX_681_0557 = ld9894556;
    goto L_bb_560;
L_bb_550_phi_bb_560:
    EAX_681_0557 = 0;
    goto L_bb_560;
L_bb_560:
    if (((unsigned)EAX_681_0557 != 8)) {
        goto L_bb_560_phi_bb_563;
    } else {
        goto L_bb_561;
    }
L_bb_561:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9913558 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_564;
L_bb_562:
    frame0.var_m8 = 100;
    EAX_683_0559 = 100;
    goto L_bb_563;
L_bb_560_phi_bb_563:
    EAX_683_0559 = EAX_681_0557;
    goto L_bb_563;
L_bb_563:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_683_0559;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9934560 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_564;
L_bb_564:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7490U);
    call9948561 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7490U));
    frame0.var_m8 = 0;
    ld9968562 = frame0.var_m10;
    if (((unsigned)ld9968562 == 0)) {
        goto L_bb_577;
    } else {
        goto L_bb_565;
    }
L_bb_565:
    if (((unsigned)ld9968562 != 1)) {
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
        ld10022_normal563 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10022_normal563 + 2);
        goto L_bb_569_finally_after;
L_bb_569_finally_after:
        ld10000564 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10000564 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_572_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1002:
            goto seh_cleanup1003;
seh_cleanup1003:
            ld10035819 = frame0.var_m8;
            goto seh_cleanup1004;
seh_cleanup1004:
            add10036820 = ld10035819 + 5;
            frame0.var_m8 = add10036820;
            EAX_697_0567 = add10036820;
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
    ld10035_normal565 = frame0.var_m8;
    goto L_bb_573_normal;
L_bb_573_normal:
    add10036_normal566 = ld10035_normal565 + 5;
    frame0.var_m8 = add10036_normal566;
    EAX_697_0567 = add10036_normal566;
    goto L_bb_574;
L_bb_574:
    EAX_698_0568 = EAX_697_0567;
    goto L_bb_575;
L_bb_565_phi_bb_575:
    EAX_698_0568 = 0;
    goto L_bb_575;
L_bb_575:
    if (((unsigned)EAX_698_0568 != 0xC)) {
        goto L_bb_575_phi_bb_578;
    } else {
        goto L_bb_576;
    }
L_bb_576:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10047569 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_579;
L_bb_577:
    frame0.var_m8 = 100;
    EAX_700_0570 = 100;
    goto L_bb_578;
L_bb_575_phi_bb_578:
    EAX_700_0570 = EAX_698_0568;
    goto L_bb_578;
L_bb_578:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_700_0570;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10068571 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_579;
L_bb_579:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A0U);
    call10082572 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A0U));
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
        call1010313893573 = sub_401000(0);
        goto L_bb_580_seh_cont;
L_bb_580_seh_cont:
        frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1010313893573 != 0)) & 0x1))))) & 0x61) + 3);
        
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
seh_cleanup1006:
            goto seh_cleanup1007;
seh_cleanup1007:
            ld10168821 = frame0.var_m8;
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
            frame0.var_m8 = (ld10168821 + 5);
            goto seh_cleanup1009;
seh_cleanup_done1011:;
        }
    }
L_bb_584_normal:
    ld10168_normal574 = frame0.var_m8;
    if (((unsigned)frame0.var_m30 != 0)) {
        goto L_bb_581_finally_after;
    } else {
        goto L_bb_585_normal;
    }
L_bb_585_normal:
    frame0.var_m8 = (ld10168_normal574 + 5);
    goto L_bb_581_finally_after;
L_bb_581_finally_after:
    ld10140575 = frame0.var_m8;
    goto L_bb_582;
L_bb_582:
    if (((unsigned)ld10140575 == 8)) {
        goto L_bb_587;
    } else {
        goto L_bb_583;
    }
L_bb_583:
    *(uint32_t *)((char*)&frame0 + 32) = ld10140575;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10153576 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_588;
L_bb_587:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10187577 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_588;
L_bb_588:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B0U);
    call10200578 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B0U));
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
        EDI_1_0579 = 0;
        EBX_25_0580 = 0;
        ESI_44_0581 = 0;
        ECX_450_0582 = 0;
        EAX_716_0583 = 0;
        neverd_seh_normal = 1;
        goto L_bb_590;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1013:
            goto seh_cleanup1014;
seh_cleanup1014:
            ld10328822 = frame0.var_m8;
            if (((unsigned)frame0.var_m34 != 0)) {
                goto seh_cleanup1015;
            } else {
                goto seh_cleanup1017;
            }
seh_cleanup1015:
            goto seh_cleanup1016;
seh_cleanup1016:
            goto seh_cleanup_done1018;
seh_cleanup1017:
            frame0.var_m8 = (ld10328822 + 5);
            goto seh_cleanup1016;
seh_cleanup_done1018:;
        }
    }
L_bb_590:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m20 = EAX_716_0583;
        if ((10 <= (unsigned)EAX_716_0583)) {
            goto L_bb_593;
        } else {
            goto L_bb_591;
        }
L_bb_591:
        *(uint32_t*)((char*)&frame0 + 32) = ECX_450_0582;
        call1023913894584 = sub_401000(ECX_450_0582);
        goto L_bb_591_seh_cont;
L_bb_591_seh_cont:
        if (((unsigned)call1023913894584 != (unsigned)EBX_25_0580)) {
            neverd_seh_normal = 1;
            goto L_bb_597;
        } else {
            goto L_bb_592;
        }
L_bb_592:
        frame0.var_m8 = (ESI_44_0581 + 3);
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
seh_cleanup1020:
            goto seh_cleanup1021;
seh_cleanup1021:
            ld10328822 = frame0.var_m8;
            if (((unsigned)frame0.var_m34 != 0)) {
                goto seh_cleanup1022;
            } else {
                goto seh_cleanup1024;
            }
seh_cleanup1022:
            goto seh_cleanup1023;
seh_cleanup1023:
            goto seh_cleanup_done1025;
seh_cleanup1024:
            frame0.var_m8 = (ld10328822 + 5);
            goto seh_cleanup1023;
seh_cleanup_done1025:;
        }
    }
L_bb_598_normal:
    ld10328_normal585 = frame0.var_m8;
    if (((unsigned)frame0.var_m34 != 0)) {
        goto L_bb_594_finally_after;
    } else {
        goto L_bb_599_normal;
    }
L_bb_599_normal:
    frame0.var_m8 = (ld10328_normal585 + 5);
    goto L_bb_594_finally_after;
L_bb_594_finally_after:
    ld10277586 = frame0.var_m8;
    goto L_bb_595;
L_bb_595:
    if (((unsigned)ld10277586 == 8)) {
        goto L_bb_601;
    } else {
        goto L_bb_596;
    }
L_bb_596:
    *(uint32_t *)((char*)&frame0 + 32) = ld10277586;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10290587 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_602;
L_bb_597:
    neverd_seh_normal = 0;
    __try {
        add10300588 = EDI_1_0579 + 100;
        frame0.var_m8 = add10300588;
        ld10313589 = *((uint32_t volatile*)(&frame0.var_m20));
        add10314590 = ld10313589 + 1;
        frame0.var_mC = add10314590;
        EDI_1_0579 = add10300588;
        EBX_25_0580 = add10314590;
        ESI_44_0581 = add10300588;
        ECX_450_0582 = add10314590;
        EAX_716_0583 = add10314590;
        neverd_seh_normal = 1;
        goto L_bb_590;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1026:
            goto seh_cleanup1027;
seh_cleanup1027:
            ld10328822 = frame0.var_m8;
            if (((unsigned)frame0.var_m34 != 0)) {
                goto seh_cleanup1028;
            } else {
                goto seh_cleanup1030;
            }
seh_cleanup1028:
            goto seh_cleanup1029;
seh_cleanup1029:
            goto seh_cleanup_done1031;
seh_cleanup1030:
            frame0.var_m8 = (ld10328822 + 5);
            goto seh_cleanup1029;
seh_cleanup_done1031:;
        }
    }
L_bb_601:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10347591 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_602;
L_bb_602:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C0U);
    call10360592 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C0U));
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
        ld10385593 = *((uint32_t volatile*)(&frame0.var_m10));
        frame0.var_m8 = 100;
        if (((unsigned)ld10385593 != 1)) {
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
seh_cleanup1032:
            goto seh_cleanup1033;
seh_cleanup1033:
            ld10444823 = frame0.var_m8;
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
            frame0.var_m8 = (ld10444823 + 5);
            goto seh_cleanup1035;
seh_cleanup_done1037:;
        }
    }
L_bb_609_normal:
    ld10444_normal594 = frame0.var_m8;
    if (((unsigned)frame0.var_m38 != 0)) {
        goto L_bb_606_finally_after;
    } else {
        goto L_bb_610_normal;
    }
L_bb_610_normal:
    frame0.var_m8 = (ld10444_normal594 + 5);
    goto L_bb_606_finally_after;
L_bb_606_finally_after:
    ld10416595 = frame0.var_m8;
    goto L_bb_607;
L_bb_607:
    if (((unsigned)ld10416595 == 8)) {
        goto L_bb_612;
    } else {
        goto L_bb_608;
    }
L_bb_608:
    *(uint32_t *)((char*)&frame0 + 32) = ld10416595;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10429596 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_613;
L_bb_612:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10463597 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_613;
L_bb_613:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D0U);
    call10476598 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D0U));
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
            call1050213895599 = sub_401000(0);
            goto L_bb_615_seh_cont;
L_bb_615_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1050213895599 != 0)) & 0x1))))) & 0x61) + 3);
            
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
seh_cleanup1039:
                goto seh_cleanup1040;
seh_cleanup1040:
                ld10565838 = frame0.var_m8;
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
                frame0.var_m8 = (ld10565838 + 5);
                goto seh_cleanup1042;
seh_cleanup_done1044:;
            }
        }
L_bb_619_normal:
        neverd_seh_normal = 0;
        ld10565_normal600 = *((uint32_t volatile*)(&frame0.var_m8));
        ld10571_normal601 = *((uint32_t volatile*)(&frame0.var_m3C));
        if (((unsigned)ld10571_normal601 != 0)) {
            goto L_bb_616_finally_after;
        } else {
            goto L_bb_620_normal;
        }
L_bb_620_normal:
        frame0.var_m8 = (ld10565_normal600 + 5);
        goto L_bb_616_finally_after;
L_bb_616_finally_after:
        ld10539602 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_617;
L_bb_617:
        *(uint32_t*)((char*)&frame0 + 32) = ld10539602;
        call1054613896603 = sub_401000(ld10539602);
        goto L_bb_617_seh_cont;
L_bb_617_seh_cont:
        if (((unsigned)call1054613896603 != (unsigned)ld10539602)) {
            goto L_bb_622;
        } else {
            goto L_bb_618;
        }
L_bb_618:
        ESI_49_0604 = (ld10539602 + 3);
        goto L_bb_623;
L_bb_622:
        ESI_49_0604 = (ld10539602 + 100);
        goto L_bb_623;
L_bb_623:
        frame0.var_m8 = ESI_49_0604;
        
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
seh_cleanup1046:
            goto seh_cleanup1047;
seh_cleanup1047:
            ld10634824 = frame0.var_m8;
            if (((unsigned)frame0.var_m40 != 0)) {
                goto seh_cleanup1048;
            } else {
                goto seh_cleanup1050;
            }
seh_cleanup1048:
            goto seh_cleanup1049;
seh_cleanup1049:
            goto seh_cleanup_done1051;
seh_cleanup1050:
            frame0.var_m8 = (ld10634824 + 5);
            goto seh_cleanup1049;
seh_cleanup_done1051:;
        }
    }
L_bb_627_normal:
    ld10634_normal605 = frame0.var_m8;
    if (((unsigned)frame0.var_m40 != 0)) {
        goto L_bb_624_finally_after;
    } else {
        goto L_bb_628_normal;
    }
L_bb_628_normal:
    frame0.var_m8 = (ld10634_normal605 + 5);
    goto L_bb_624_finally_after;
L_bb_624_finally_after:
    ld10606606 = frame0.var_m8;
    goto L_bb_625;
L_bb_625:
    if (((unsigned)ld10606606 == 0x10)) {
        goto L_bb_630;
    } else {
        goto L_bb_626;
    }
L_bb_626:
    *(uint32_t *)((char*)&frame0 + 32) = ld10606606;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10619607 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_631;
L_bb_630:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10653608 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_631;
L_bb_631:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E0U);
    call10666609 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E0U));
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
            call1069213897610 = sub_401000(0);
            goto L_bb_633_seh_cont;
L_bb_633_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1069213897610 != 0)) & 0x1))))) & 0x61) + 3);
            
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
seh_cleanup1053:
                goto seh_cleanup1054;
seh_cleanup1054:
                if (((unsigned)frame0.var_m44 != 0)) {
                    goto seh_cleanup1055;
                } else {
                    goto seh_cleanup1056;
                }
seh_cleanup1055:
                goto seh_cleanup_done1057;
seh_cleanup1056:
                frame0.var_m8 += 5;
                neverd_seh_normal = 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_642;
                #endif
seh_cleanup_done1057:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_640_normal:
        neverd_seh_normal = 0;
        ld10789_normal611 = *((uint32_t volatile*)(&frame0.var_m44));
        if (((unsigned)ld10789_normal611 != 0)) {
            goto L_bb_635;
        } else {
            goto L_bb_641_normal;
        }
L_bb_641_normal:
        ld10797_normal612 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10797_normal612 + 5);
        neverd_seh_normal = 1;
        goto L_bb_642;
L_bb_635:
        ld10730613 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10730613 + 100);
        neverd_seh_normal = 1;
        goto L_bb_636;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1060:
            goto seh_cleanup1061;
seh_cleanup1061:
            ld10811825 = frame0.var_m8;
            if (((unsigned)frame0.var_m48 != 0)) {
                goto seh_cleanup1062;
            } else {
                goto seh_cleanup1064;
            }
seh_cleanup1062:
            goto seh_cleanup1063;
seh_cleanup1063:
            goto seh_cleanup_done1065;
seh_cleanup1064:
            frame0.var_m8 = (ld10811825 + 5);
            goto seh_cleanup1063;
seh_cleanup_done1065:;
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
seh_cleanup1067:
            goto seh_cleanup1068;
seh_cleanup1068:
            ld10811825 = frame0.var_m8;
            if (((unsigned)frame0.var_m48 != 0)) {
                goto seh_cleanup1069;
            } else {
                goto seh_cleanup1071;
            }
seh_cleanup1069:
            goto seh_cleanup1070;
seh_cleanup1070:
            goto seh_cleanup_done1072;
seh_cleanup1071:
            frame0.var_m8 = (ld10811825 + 5);
            goto seh_cleanup1070;
seh_cleanup_done1072:;
        }
    }
L_bb_644_normal:
    ld10811_normal614 = frame0.var_m8;
    if (((unsigned)frame0.var_m48 != 0)) {
        goto L_bb_637_finally_after;
    } else {
        goto L_bb_645_normal;
    }
L_bb_645_normal:
    frame0.var_m8 = (ld10811_normal614 + 5);
    goto L_bb_637_finally_after;
L_bb_637_finally_after:
    ld10760615 = frame0.var_m8;
    goto L_bb_638;
L_bb_638:
    if (((unsigned)ld10760615 == 0xD)) {
        goto L_bb_647;
    } else {
        goto L_bb_639;
    }
L_bb_639:
    *(uint32_t *)((char*)&frame0 + 32) = ld10760615;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10773616 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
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
seh_cleanup1073:
            goto seh_cleanup1074;
seh_cleanup1074:
            ld10811825 = frame0.var_m8;
            if (((unsigned)frame0.var_m48 != 0)) {
                goto seh_cleanup1075;
            } else {
                goto seh_cleanup1077;
            }
seh_cleanup1075:
            goto seh_cleanup1076;
seh_cleanup1076:
            goto seh_cleanup_done1078;
seh_cleanup1077:
            frame0.var_m8 = (ld10811825 + 5);
            goto seh_cleanup1076;
seh_cleanup_done1078:;
        }
    }
L_bb_647:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10830617 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_648;
L_bb_648:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F0U);
    call10843618 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F0U));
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
        ld10878619 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld10883620 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld10888621 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld10878619, ld10883620, (const uintptr_t *)(uintptr_t)(ld10888621));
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
    ld10913623 = frame0.var_m8;
    EAX_784_0627 = ld10913623;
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
        ld10932624 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10932624 + 3);
        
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
seh_cleanup1079:
            goto seh_cleanup1080;
seh_cleanup1080:
            ld10987826 = frame0.var_m8;
            if (((unsigned)frame0.var_m4C != 0)) {
                goto seh_cleanup1081;
            } else {
                goto seh_cleanup1083;
            }
seh_cleanup1081:
            goto seh_cleanup1082;
seh_cleanup1082:
            goto seh_cleanup_done1084;
seh_cleanup1083:
            frame0.var_m8 = (ld10987826 + 5);
            goto seh_cleanup1082;
seh_cleanup_done1084:;
        }
    }
L_bb_658_normal:
    ld10987_normal625 = frame0.var_m8;
    if (((unsigned)frame0.var_m4C != 0)) {
        goto L_bb_654_finally_after;
    } else {
        goto L_bb_659_normal;
    }
L_bb_659_normal:
    frame0.var_m8 = (ld10987_normal625 + 5);
    goto L_bb_654_finally_after;
L_bb_654_finally_after:
    ld10957626 = frame0.var_m8;
    goto L_bb_655;
L_bb_655:
    EAX_784_0627 = ld10957626;
    goto L_bb_656;
L_bb_656:
    if (((unsigned)EAX_784_0627 == 9)) {
        goto L_bb_661;
    } else {
        goto L_bb_657;
    }
L_bb_657:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_784_0627;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10972628 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_662;
L_bb_661:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11006629 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_662;
L_bb_662:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7500U);
    call11019630 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7500U));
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
seh_cleanup1086:
            goto seh_cleanup1087;
seh_cleanup1087:
            if (((unsigned)frame0.var_m50 != 0)) {
                goto seh_cleanup1088;
            } else {
                goto seh_cleanup1090;
            }
seh_cleanup1088:
            goto seh_cleanup1089;
seh_cleanup1089:
            goto seh_cleanup_done1097;
seh_cleanup1090:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            seh_inner_normal864 = 0;
            __try {
                frame0.var_m54 = 1;
                ld11101828 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld11101828 + 3);
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal864 = 1;
            } __finally {
                if (!seh_inner_normal864) {
seh_cleanup1099:
                    goto seh_cleanup1100;
seh_cleanup1100:
                    ld11132_nested827 = frame0.var_m8;
                    if (((unsigned)frame0.var_m54 != 0)) {
                        goto seh_cleanup1101;
                    } else {
                        goto seh_cleanup1103;
                    }
seh_cleanup1101:
                    goto seh_cleanup1102;
seh_cleanup1102:
                    goto seh_cleanup_done1104;
seh_cleanup1103:
                    frame0.var_m8 = (ld11132_nested827 + 5);
                    goto seh_cleanup1102;
seh_cleanup_done1104:;
                }
            }
            goto seh_cleanup1091;
seh_cleanup1091:
            frame0.var_m54 = 0;
            goto seh_cleanup1092;
seh_cleanup1092:
            ld11132_normal829 = frame0.var_m8;
            if (((unsigned)frame0.var_m54 != 0)) {
                goto seh_cleanup1093;
            } else {
                goto seh_cleanup1096;
            }
seh_cleanup1093:
            goto seh_cleanup1094;
seh_cleanup1094:
            goto seh_cleanup1095;
seh_cleanup1095:
            goto seh_cleanup1089;
seh_cleanup1096:
            frame0.var_m8 = (ld11132_normal829 + 5);
            goto seh_cleanup1094;
seh_cleanup_done1097:;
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
        ld11101_normal631 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11101_normal631 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_670_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1107:
            goto seh_cleanup1108;
seh_cleanup1108:
            ld11132830 = frame0.var_m8;
            if (((unsigned)frame0.var_m54 != 0)) {
                goto seh_cleanup1109;
            } else {
                goto seh_cleanup1111;
            }
seh_cleanup1109:
            goto seh_cleanup1110;
seh_cleanup1110:
            goto seh_cleanup_done1112;
seh_cleanup1111:
            frame0.var_m8 = (ld11132830 + 5);
            goto seh_cleanup1110;
seh_cleanup_done1112:;
        }
    }
L_bb_670_normal:
    frame0.var_m54 = 0;
    goto L_bb_671_normal_normal;
L_bb_671_normal_normal:
    ld11132_normal_normal632 = frame0.var_m8;
    if (((unsigned)frame0.var_m54 != 0)) {
        goto L_bb_664_finally_after;
    } else {
        goto L_bb_672_normal_normal;
    }
L_bb_672_normal_normal:
    frame0.var_m8 = (ld11132_normal_normal632 + 5);
    goto L_bb_664_finally_after;
L_bb_664_finally_after:
    ld11060633 = frame0.var_m8;
    goto L_bb_665;
L_bb_665:
    if (((unsigned)ld11060633 == 9)) {
        goto L_bb_676;
    } else {
        goto L_bb_666;
    }
L_bb_666:
    *(uint32_t *)((char*)&frame0 + 32) = ld11060633;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11073634 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_677;
L_bb_676:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11157635 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_677;
L_bb_677:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7510U);
    call11170636 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7510U));
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call11183637 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7520U);
    call11196638 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7520U));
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
        ld11231639 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld11236640 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld11241641 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld11231639, ld11236640, (const uintptr_t *)(uintptr_t)(ld11241641));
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
    ld11266643 = frame0.var_m8;
    EAX_817_0652 = ld11266643;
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
        ld11281644 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11281644 + 3);
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        *(uint32_t*)((char*)&frame0 + 28) = 0;
        frame0.var_mF8 = 0;
        frame0.var_mFC = -1073741675;
        ld11304645 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld11309646 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld11314647 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld11304645, ld11309646, (const uintptr_t *)(uintptr_t)(ld11314647));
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
    ld11339649 = frame0.var_m8;
    EAX_816_0651 = ld11339649;
    goto L_bb_686;
L_bb_685:
    add11353650 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    EAX_816_0651 = add11353650;
    goto L_bb_686;
L_bb_686:
    EAX_817_0652 = EAX_816_0651;
    goto L_bb_687;
L_bb_687:
    if (((unsigned)EAX_817_0652 == 9)) {
        goto L_bb_689;
    } else {
        goto L_bb_688;
    }
L_bb_688:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_817_0652;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11373653 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_690;
L_bb_689:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11386654 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_690;
L_bb_690:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7530U);
    call11399655 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7530U));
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
        ld11419656 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11419656 + 1);
        goto L_bb_696;
L_bb_696:
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        *(uint32_t*)((char*)&frame0 + 28) = 0;
        frame0.var_mF8 = 0;
        frame0.var_mFC = -1073741675;
        ld11443657 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld11448658 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld11453659 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld11443657, ld11448658, (const uintptr_t *)(uintptr_t)(ld11453659));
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
    ld11477661 = frame0.var_m8;
    EAX_829_0663 = ld11477661;
    goto L_bb_700;
L_bb_699:
    add11484662 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_829_0663 = add11484662;
    goto L_bb_700;
L_bb_700:
    if (((unsigned)EAX_829_0663 == 3)) {
        goto L_bb_702;
    } else {
        goto L_bb_701;
    }
L_bb_701:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_829_0663;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11504664 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_703;
L_bb_702:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11517665 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_703;
L_bb_703:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7540U);
    call11530666 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7540U));
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call11543667 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7550U);
    call11556668 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7550U));
    frame0.var_mFC = 0;
    frame0.var_m100 = 0;
    frame0.var_m104 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    ld11578669 = 0;
    for (unsigned image_byte901 = 0; image_byte901 < 4; ++image_byte901)
        ((uint8_t*)&ld11578669)[image_byte901] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte901];
    call11583670 = _controlfp_s(((char*)&frame0 + 244), 0, 0);
    frame0.var_m108 = 0x8001F;
    and11602671 = (*(uint32_t *)((char*)&frame0 + 244)) & -5;
    frame0.var_m10C = and11602671;
    frame0.var_m110 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11621672 = _controlfp_s(((char*)&frame0 + 244), and11602671, 0x8001F);
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_704;
L_bb_704:
    __try {
        memptr11640673 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 28))));
        *(uint64_t*)memptr11640673 = 0x7E444ECD0D33972B;
        call1165013902674 = sub_401010(0xD33972B, 0x7E444ECD);
        goto L_bb_704_seh_cont;
L_bb_704_seh_cont:
        x87_narrow675 = neverd_x87_narrow64((long double)call1165013902674);
        v676 = 0;
        { double bitcast_source902 = x87_narrow675;
            __builtin_memcpy(&v676, &bitcast_source902, 8);
        }
        *(uint64_t*)((char*)&frame0 + 116) = v676;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_705;
L_bb_705:
        __try {
            memptr11672677 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 28))));
            *(uint64_t*)memptr11672677 = 0x3FF0000000000000;
            call1168213903678 = sub_401010(0, 0x3FF00000);
            goto L_bb_705_seh_cont;
L_bb_705_seh_cont:
            x87_narrow11695679 = neverd_x87_narrow64((long double)call1168213903678);
            v680 = 0;
            { double bitcast_source903 = x87_narrow11695679;
                __builtin_memcpy(&v680, &bitcast_source903, 8);
            }
            *(uint64_t*)((char*)&frame0 + 116) = v680;
            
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
        ld11706681 = *((uint32_t volatile*)(&frame0.var_m8));
        add11708682 = ld11706681 + 3;
        frame0.var_m8 = add11708682;
        goto L_bb_708;
L_bb_708:
        ld11714683 = 0;
        for (unsigned image_byte904 = 0; image_byte904 < 4; ++image_byte904)
            ((uint8_t*)&ld11714683)[image_byte904] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte904];
        EDI_10_0684 = ld11714683;
        ESI_61_0685 = add11708682;
        goto L_bb_709;
L_seh_try_end_95_1:
        __try {
            EDI_10_0684 = ld11578669;
            ESI_61_0685 = 0;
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
    add11723686 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    goto L_bb_712;
L_bb_712:
    ld11729687 = 0;
    for (unsigned image_byte905 = 0; image_byte905 < 4; ++image_byte905)
        ((uint8_t*)&ld11729687)[image_byte905] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte905];
    EDI_12_0688 = ld11729687;
    ESI_64_0689 = add11723686;
    goto L_bb_713;
L_seh_try_end_94_2:
    __try {
        EDI_12_0688 = EDI_10_0684;
        ESI_64_0689 = ESI_61_0685;
        goto L_bb_713;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_711;
    }
L_bb_713:
    if (((unsigned)ESI_64_0689 == 1)) {
        goto L_bb_715;
    } else {
        goto L_bb_714;
    }
L_bb_714:
    *(uint32_t *)((char*)&frame0 + 32) = ESI_64_0689;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11744690 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_716;
L_bb_715:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11757691 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_716;
L_bb_716:
    *(uint32_t *)((char*)&frame0 + 32) = 0x8001F;
    ld11774692 = *(uint32_t *)((char*)&frame0 + 244);
    *(uint32_t *)((char*)&frame0 + 28) = ld11774692;
    frame0.var_mF8 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11792693 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t))(EDI_12_0688))((uint32_t)(uintptr_t)(((char*)&frame0 + 244)), ld11774692, 0x8001F);
    frame0.var_mFC = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7560U);
    call11805694 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7560U));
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
                ld11874839 = *(uint32_t *)((char*)&frame0 + 28);
                ld11879840 = *(uint32_t *)((char*)&frame0 + 32);
                RaiseException(-1073741675, frame0.var_mF8, ld11874839, (const uintptr_t *)(uintptr_t)(ld11879840));
            }
        }
L_bb_721_normal:
        ld11847_normal695 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11847_normal695 + 3);
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        *(uint32_t*)((char*)&frame0 + 28) = 0;
        frame0.var_mF8 = 0;
        frame0.var_mFC = -1073741675;
        ld11869_normal696 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld11874_normal697 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld11879_normal698 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld11869_normal696, ld11874_normal697, (const uintptr_t *)(uintptr_t)(ld11879_normal698));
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
    ld11840700 = frame0.var_m8;
    EAX_863_0702 = ld11840700;
    goto L_bb_724;
L_bb_723:
    add11905701 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    EAX_863_0702 = add11905701;
    goto L_bb_724;
L_bb_724:
    if (((unsigned)EAX_863_0702 == 10)) {
        goto L_bb_726;
    } else {
        goto L_bb_725;
    }
L_bb_725:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_863_0702;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11925703 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_727;
L_bb_726:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11938704 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_727;
L_bb_727:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7570U);
    call11951705 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7570U));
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
            ld11985706 = *((uint32_t volatile*)(&frame0.var_mF8));
            ld11990707 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
            ld11995708 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            RaiseException(-1073741675, ld11985706, ld11990707, (const uintptr_t *)(uintptr_t)(ld11995708));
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
                ld12064842 = *(uint32_t *)((char*)&frame0 + 28);
                ld12069843 = *(uint32_t *)((char*)&frame0 + 32);
                RaiseException(-1073741675, frame0.var_mF8, ld12064842, (const uintptr_t *)(uintptr_t)(ld12069843));
            }
        }
L_bb_733_normal:
        ld12037_normal710 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12037_normal710 + 3);
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        *(uint32_t*)((char*)&frame0 + 28) = 0;
        frame0.var_mF8 = 0;
        frame0.var_mFC = -1073741675;
        ld12059_normal711 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld12064_normal712 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld12069_normal713 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld12059_normal711, ld12064_normal712, (const uintptr_t *)(uintptr_t)(ld12069_normal713));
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
    ld12030715 = frame0.var_m8;
    EAX_875_0717 = ld12030715;
    goto L_bb_736;
L_bb_735:
    add12095716 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    EAX_875_0717 = add12095716;
    goto L_bb_736;
L_bb_736:
    if (((unsigned)EAX_875_0717 == 10)) {
        goto L_bb_738;
    } else {
        goto L_bb_737;
    }
L_bb_737:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_875_0717;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12115718 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_739;
L_bb_738:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12128719 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_739;
L_bb_739:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7580U);
    call12141720 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7580U));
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
                ld12201845 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12212846 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18))) = (ld12212846 + ld12201845);
                frame0.var_m8 += 13;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_745;
    }
L_bb_742:
    ld12164721 = frame0.var_m18;
    goto L_bb_743_normal;
L_bb_743_normal:
    __try {
        ld12185_normal722 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12185_normal722 + 3);
        ld12197_normal723 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12201_normal724 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12197_normal723))));
        ld12207_normal725 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12212_normal726 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12207_normal725))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld12207_normal725)) = (ld12212_normal726 + ld12201_normal724);
        ld12223_normal727 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12223_normal727 + 0xD);
        goto L_bb_742_finally_after;
L_bb_742_finally_after:
        ld12179728 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12237729 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_746;
L_bb_746:
    ld12248730 = frame0.var_m18;
    ESI_70_0731 = ld12248730;
    EAX_892_0732 = add12237729;
    goto L_bb_747;
L_seh_try_end_100_3:
    __try {
        ESI_70_0731 = ld12164721;
        EAX_892_0732 = ld12179728;
        goto L_bb_747;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_745;
    }
L_bb_747:
    if (((unsigned)EAX_892_0732 == 10)) {
        goto L_bb_749;
    } else {
        goto L_bb_748;
    }
L_bb_748:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_892_0732;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12263733 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_750;
L_bb_749:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12276734 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_750;
L_bb_750:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7590U);
    call12289735 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7590U));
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
            ld12313736 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12317737 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12313736))));
            ld12321738 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_70_0731))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_70_0731)) = (ld12321738 + ld12317737);
            ld12332739 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld12332739 + 0xD);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_754_normal;
        } __finally {
            if (!neverd_seh_normal) {
                ld12359847 = frame0.var_m18;
                frame0.var_m8 += 3;
                ld12381848 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12386849 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12359847)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12359847))) = (ld12386849 + ld12381848);
                frame0.var_m8 += 13;
            }
        }
L_bb_754_normal:
        ld12365_normal740 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12365_normal740 + 3);
        ld12377_normal741 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12381_normal742 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12377_normal741))));
        ld12386_normal743 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_70_0731))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_70_0731)) = (ld12386_normal743 + ld12381_normal742);
        ld12397_normal744 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12397_normal744 + 0xD);
        goto L_bb_753_finally_after;
L_bb_753_finally_after:
        ld12353745 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12411746 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_757;
L_bb_757:
    ld12422747 = frame0.var_m18;
    ESI_73_0748 = ld12422747;
    EAX_912_0749 = add12411746;
    goto L_bb_758;
L_seh_try_end_102_3:
    __try {
        ESI_73_0748 = ESI_70_0731;
        EAX_912_0749 = ld12353745;
        goto L_bb_758;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_756;
    }
L_bb_758:
    if (((unsigned)EAX_912_0749 == 10)) {
        goto L_bb_760;
    } else {
        goto L_bb_759;
    }
L_bb_759:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_912_0749;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12437750 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_761;
L_bb_760:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12450751 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_761;
L_bb_761:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A0U);
    call12463752 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A0U));
    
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
            ld12479753 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12483754 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12479753))));
            ld12487755 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_73_0748))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_73_0748)) = (ld12487755 + ld12483754);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_766_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1125:
                goto seh_cleanup1126;
seh_cleanup1126:
                ld12516851 = frame0.var_m18;
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal865 = 0;
                __try {
                    frame0.var_m8 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal865 = 1;
                } __finally {
                    if (!seh_inner_normal865) {
seh_cleanup1134:
                        goto seh_cleanup1135;
seh_cleanup1135:
                        ld12575_nested850 = frame0.var_m8;
                        if (((unsigned)ld12575_nested850 == 0)) {
                            goto seh_cleanup1136;
                        } else {
                            goto seh_cleanup1138;
                        }
seh_cleanup1136:
                        goto seh_cleanup1137;
seh_cleanup1137:
                        goto seh_cleanup_done1139;
seh_cleanup1138:
                        frame0.var_m8 = (ld12575_nested850 + 1);
                        goto seh_cleanup1137;
seh_cleanup_done1139:;
                    }
                }
                goto seh_cleanup1127;
seh_cleanup1127:
                goto seh_cleanup1128;
seh_cleanup1128:
                ld12575_normal854 = frame0.var_m8;
                if (((unsigned)ld12575_normal854 == 0)) {
                    goto seh_cleanup1129;
                } else {
                    goto seh_cleanup1132;
                }
seh_cleanup1129:
                goto seh_cleanup1130;
seh_cleanup1130:
                goto seh_cleanup1131;
seh_cleanup1131:
                frame0.var_m8 += 1;
                ld12551852 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12556853 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12516851)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12516851))) = (ld12556853 + ld12551852);
                goto seh_cleanup_done1133;
seh_cleanup1132:
                frame0.var_m8 = (ld12575_normal854 + 1);
                goto seh_cleanup1130;
seh_cleanup_done1133:;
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
seh_cleanup1142:
                goto seh_cleanup1143;
seh_cleanup1143:
                ld12575855 = frame0.var_m8;
                if (((unsigned)ld12575855 == 0)) {
                    goto seh_cleanup1144;
                } else {
                    goto seh_cleanup1146;
                }
seh_cleanup1144:
                goto seh_cleanup1145;
seh_cleanup1145:
                goto seh_cleanup_done1147;
seh_cleanup1146:
                frame0.var_m8 = (ld12575855 + 1);
                goto seh_cleanup1145;
seh_cleanup_done1147:;
            }
        }
L_bb_768_finally_after_normal:
        ld12535_normal756 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12535_normal756 + 1);
        ld12547_normal757 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12551_normal758 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12547_normal757))));
        ld12556_normal759 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_73_0748))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_73_0748)) = (ld12556_normal759 + ld12551_normal758);
        goto L_bb_764_finally_after;
L_bb_769_normal_normal:
        ld12569_normal_normal760 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12575_normal_normal761 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12575_normal_normal761 == 0)) {
            goto L_bb_768_finally_after_normal;
        } else {
            goto L_bb_770_normal_normal;
        }
L_bb_770_normal_normal:
        frame0.var_m8 = (ld12575_normal_normal761 + 1);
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
    ld12509762 = frame0.var_m8;
    EAX_933_0764 = ld12509762;
    goto L_bb_774;
L_bb_773:
    add12596763 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_933_0764 = add12596763;
    goto L_bb_774;
L_bb_774:
    if (((unsigned)EAX_933_0764 == 2)) {
        goto L_bb_776;
    } else {
        goto L_bb_775;
    }
L_bb_775:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_933_0764;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12616765 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_777;
L_bb_776:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12629766 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_777;
L_bb_777:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B0U);
    call12642767 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B0U));
    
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
            ld12669768 = *((uint32_t volatile*)(&frame0.var_mF8));
            ld12674769 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
            ld12679770 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            RaiseException(-1073741675, ld12669768, ld12674769, (const uintptr_t *)(uintptr_t)(ld12679770));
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
seh_cleanup1148:
                goto seh_cleanup1149;
seh_cleanup1149:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal866 = 0;
                __try {
                    frame0.var_m8 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal866 = 1;
                } __finally {
                    if (!seh_inner_normal866) {
seh_cleanup1158:
                        goto seh_cleanup1159;
seh_cleanup1159:
                        ld12790_nested856 = frame0.var_m8;
                        if (((unsigned)ld12790_nested856 == 0)) {
                            goto seh_cleanup1160;
                        } else {
                            goto seh_cleanup1162;
                        }
seh_cleanup1160:
                        goto seh_cleanup1161;
seh_cleanup1161:
                        goto seh_cleanup_done1163;
seh_cleanup1162:
                        frame0.var_m8 = (ld12790_nested856 + 1);
                        goto seh_cleanup1161;
seh_cleanup_done1163:;
                    }
                }
                goto seh_cleanup1150;
seh_cleanup1150:
                goto seh_cleanup1151;
seh_cleanup1151:
                ld12790_normal860 = frame0.var_m8;
                if (((unsigned)ld12790_normal860 == 0)) {
                    goto seh_cleanup1152;
                } else {
                    goto seh_cleanup1156;
                }
seh_cleanup1152:
                goto seh_cleanup1153;
seh_cleanup1153:
                goto seh_cleanup1154;
seh_cleanup1154:
                frame0.var_m8 += 1;
                *(uint32_t *)((char*)&frame0 + 32) = 0;
                *(uint32_t *)((char*)&frame0 + 28) = 0;
                frame0.var_mF8 = 0;
                frame0.var_mFC = -1073741675;
                ld12760857 = *(uint32_t *)((char*)&frame0 + 28);
                ld12765858 = *(uint32_t *)((char*)&frame0 + 32);
                RaiseException(-1073741675, frame0.var_mF8, ld12760857, (const uintptr_t *)(uintptr_t)(ld12765858));
                goto seh_cleanup1155;
seh_cleanup1155:
                goto seh_cleanup_done1157;
seh_cleanup1156:
                frame0.var_m8 = (ld12790_normal860 + 1);
                goto seh_cleanup1153;
seh_cleanup_done1157:;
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
seh_cleanup1166:
                goto seh_cleanup1167;
seh_cleanup1167:
                ld12790861 = frame0.var_m8;
                if (((unsigned)ld12790861 == 0)) {
                    goto seh_cleanup1168;
                } else {
                    goto seh_cleanup1170;
                }
seh_cleanup1168:
                goto seh_cleanup1169;
seh_cleanup1169:
                goto seh_cleanup_done1171;
seh_cleanup1170:
                frame0.var_m8 = (ld12790861 + 1);
                goto seh_cleanup1169;
seh_cleanup_done1171:;
            }
        }
L_bb_785_finally_after_normal:
        ld12733_normal772 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12733_normal772 + 1);
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        *(uint32_t*)((char*)&frame0 + 28) = 0;
        frame0.var_mF8 = 0;
        frame0.var_mFC = -1073741675;
        ld12755_normal773 = *((uint32_t volatile*)(&frame0.var_mF8));
        ld12760_normal774 = *((uint32_t volatile*)(((char*)&frame0 + 28)));
        ld12765_normal775 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        RaiseException(-1073741675, ld12755_normal773, ld12760_normal774, (const uintptr_t *)(uintptr_t)(ld12765_normal775));
        goto L_bb_781;
L_bb_786_normal_normal:
        ld12790_normal_normal777 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12790_normal_normal777 == 0)) {
            goto L_bb_785_finally_after_normal;
        } else {
            goto L_bb_787_normal_normal;
        }
L_bb_787_normal_normal:
        frame0.var_m8 = (ld12790_normal_normal777 + 1);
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
    ld12713778 = frame0.var_m8;
    EAX_952_0780 = ld12713778;
    goto L_bb_791;
L_bb_790:
    add12811779 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_952_0780 = add12811779;
    goto L_bb_791;
L_bb_791:
    if (((unsigned)EAX_952_0780 == 2)) {
        goto L_bb_793;
    } else {
        goto L_bb_792;
    }
L_bb_792:
    *(uint32_t *)((char*)&frame0 + 32) = EAX_952_0780;
    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12831781 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_794;
L_bb_793:
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12844782 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_794;
L_bb_794:
    call12855783 = sub_404860();
    call12865784 = sub_404D00();
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75C0U);
    call12877785 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75C0U));
    goto L_bb_795;
L_bb_795:
    return 0;
L_bb_796:
    ld12918786 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C)))) = (ld12918786 + 1);
    *(uint32_t *)((char*)&frame0 + 32) = 1;
    add12929787 = EBP_57_0224 + -104;
    *(uint32_t *)((char*)&frame0 + 28) = add12929787;
    _longjmpex((int32_t *)(uintptr_t)(add12929787), 1);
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
        ld12944788 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C))) = (ld12944788 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_800_normal;
    } __finally {
        if (!neverd_seh_normal) {
            ld12967808 = frame0.var_m8;
            frame0.var_m8 = (ld12967808 + 1);
            *(uint32_t *)((char*)&frame0 + 32) = 1;
            *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
            __builtin_unreachable();
        }
    }
L_bb_800_normal:
    ld12967_normal789 = frame0.var_m8;
    goto L_bb_801_normal;
L_bb_801_normal:
    frame0.var_m8 = (ld12967_normal789 + 1);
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
            ld13009790 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C)))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0224 + 0x6C))) = (ld13009790 + 1);
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            *(uint32_t*)((char*)&frame0 + 28) = 0;
            frame0.var_mF8 = 0;
            frame0.var_mFC = -1073741675;
            ld13031791 = *((uint32_t volatile*)(&frame0.var_mF8));
            memptr13035792 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 28));
            ld13036793 = *((uint32_t volatile*)(memptr13035792));
            memptr13040794 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 32));
            ld13041795 = *((uint32_t volatile*)(memptr13040794));
            RaiseException(-1073741675, ld13031791, ld13036793, (const uintptr_t *)(uintptr_t)(ld13041795));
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
        ld13077_normal797 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld13077_normal797 + 1);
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
                ld13128798 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld13128798 + 1);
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
    EBP_201_0800 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_933_0801 = (uint32_t)(uintptr_t)(((char*)&frame0 + 28));
    goto L_bb_815;
L_seh_try_begin_39_1:
    EBP_201_0800 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_933_0801 = (uint32_t)(uintptr_t)(((char*)&frame0 + 36));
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
                    ld13170802 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_201_0800 + 0x6C)))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_201_0800 + 0x6C))) = (ld13170802 + 1);
                    add13178803 = EBP_201_0800 + 0x6C;
                    sub13180804 = ESP_933_0801 - 4;
                    *(uint32_t*)(void*)sub13180804 = add13178803;
                    add13184805 = EBP_201_0800 + -104;
                    *(uint32_t*)(void*)(sub13180804 - 4) = add13184805;
                    call1319713912806 = sub_4011D0(add13184805, add13178803);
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
                    ld13223863 = frame0.var_m8;
                    frame0.var_m8 = (ld13223863 + 1);
                    *(uint32_t *)((char*)&frame0 + 32) = 1;
                    *(uint32_t *)((char*)&frame0 + 28) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_821_normal:
            neverd_seh_normal = 0;
            frame0.var_m8 = (call1319713912806 + 1);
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
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m4;
        uint8_t gap10[80];
    } frame0;

    frame0.var_m4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75E8U);
    call0 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75E8U));
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403E00, 0x403EB7) */
void sub_403E00(uint32_t arg0, uint32_t arg1) {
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
    } __except ((int32_t)sub_403E00_seh_filter_4210299((void *)GetExceptionInformation(), &arg0_filter12, &frame0)) {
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
    } __except ((int32_t)sub_403F80_seh_filter_4210780((void *)GetExceptionInformation(), &arg0_filter22, &frame0)) {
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
    } __except ((int32_t)sub_4041C0_seh_filter_4211318((void *)GetExceptionInformation(), &arg0_filter18, &frame0)) {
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
            } __except ((int32_t)sub_4043A0_seh_filter_4211769((void *)GetExceptionInformation(), &arg0_filter22, &frame0)) {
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
    } __except ((int32_t)sub_4043A0_seh_filter_4211852((void *)GetExceptionInformation(), &arg0_filter30521, &frame0)) {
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
            } __except ((int32_t)sub_404600_seh_filter_4212377((void *)GetExceptionInformation(), &arg0_filter22, &frame0)) {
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
    } __except ((int32_t)sub_404600_seh_filter_4212463((void *)GetExceptionInformation(), &arg0_filter30421, &frame0)) {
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU);
    call1 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    frame0.var_m20 = 0;
    goto L_bb_2;
L_bb_2:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403E00((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_6;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_4;
    }
L_bb_4:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call3913 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4145 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_9;
L_bb_8:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4206 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_9;
L_bb_9:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7624U);
    call4277 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7624U));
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
    call4569 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call48111 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_17;
L_bb_16:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call48712 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_17;
L_bb_17:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7634U);
    call49413 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7634U));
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
    call52315 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call54817 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_25;
L_bb_24:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call55418 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_25;
L_bb_25:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7644U);
    call56119 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7644U));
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
    call59021 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call61523 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_33;
L_bb_32:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call62124 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_33;
L_bb_33:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7654U);
    call62825 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7654U));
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
    call65727 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call68229 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_41;
L_bb_40:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call68830 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_41;
L_bb_41:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7664U);
    call69531 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7664U));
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
    call72433 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call74935 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_49;
L_bb_48:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call75536 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_49;
L_bb_49:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7674U);
    call76237 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7674U));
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
    call79139 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call81641 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_57;
L_bb_56:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call82242 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_57;
L_bb_57:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7684U);
    call82943 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7684U));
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
    call85845 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call88347 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_65;
L_bb_64:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call88948 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_65;
L_bb_65:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7694U);
    call89649 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7694U));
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
    call92551 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call95053 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_73;
L_bb_72:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call95654 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_73;
L_bb_73:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76A4U);
    call96355 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76A4U));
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
    call99257 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call101759 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_80;
L_bb_80:
    return call101759;
L_bb_81:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call104860 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_82;
L_bb_82:
    return call104860;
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

    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E0U);
    call7 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E0U));
    *(uint32_t *)&frame0.var_m20 = 0;
L_seh_try_begin_0_0:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404F90((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
L_seh_try_end_0_1:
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
    sel0 = ((unsigned)ECX_6_011 != 3) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    frame0.var_m34 = sel0;
    call31412 = sub_403DC0(sel0);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x770CU);
    call32013 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x770CU));
    call32314 = sub_405050();
    sel3291 = ((unsigned)call32314 != 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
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
    sel4434 = ((unsigned)call43623 != 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    frame0.var_m5C = sel4434;
    call45124 = sub_403DC0(sel4434);
    memptr45625 = (void*)(uint32_t)(uintptr_t)(&frame0.var_m60);
    frame0.var_m60 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x774CU);
    call45726 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x774CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    sub46827 = (uint32_t)(uintptr_t)(&frame0.var_m60) - 4;
    frame0.var_m64 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4052C0((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel4895 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 2) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m68 = sel4895;
    call49729 = sub_403DC0(sel4895);
    frame0.var_m6C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x775CU);
    call50330 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x775CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m70 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call52131 = sub_405390((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel5376 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 7) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m34 = sel5376;
    call54432 = sub_403DC0(sel5376);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU);
    call55033 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405520((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld57835 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld57835 == 4) {
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
        call59737 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU));
        goto L_bb_9;
    }
    frame0.var_m34 = ld57835;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
    call59136 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU));
L_bb_9:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7788U);
    call60338 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7788U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call60939 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7798U);
    call61540 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7798U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m40 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405650((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld64342 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld64342 == 6) {
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
        call66344 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU));
        goto L_bb_12;
    }
    frame0.var_m34 = ld64342;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
    call65743 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU));
L_bb_12:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A8U);
    call66945 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A8U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call67546 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77B8U);
    call68147 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77B8U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m40 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call69948 = sub_4059D0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld70949 = *(uint32_t *)&frame0.var_m20;
    if (ld70949) {
        frame0.var_m34 = ld70949;
        frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
        call72450 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU));
        return call72450;
    }
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    call75551 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU));
L_bb_16:
    return call75551;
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
    uint32_t ld1001;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_1;
L_bb_1:
    { uint32_t image_bits2 = 1;
        for (unsigned image_byte3 = 0; image_byte3 < 4; ++image_byte3)
            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte3] = ((const uint8_t*)&image_bits2)[image_byte3];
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
                        ((volatile uint8_t*)(unk_400000 + 37872))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
                }
            }
        }
L_bb_13_local_unwind:
        neverd_seh_normal = 0;
        { uint32_t image_bits4 = 0;
            for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
                ((volatile uint8_t*)(unk_400000 + 37872))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
        }
        neverd_seh_normal = 1;
        goto L_bb_18_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits17 = 10;
                for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
            }
        }
    }
L_bb_18_local_unwind:
    { uint32_t image_bits6 = 10;
        for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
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
                        ((volatile uint8_t*)(unk_400000 + 37872))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
                }
            }
        }
L_bb_13_local_unwind138:
        neverd_seh_normal = 0;
        { uint32_t image_bits8 = 0;
            for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
                ((volatile uint8_t*)(unk_400000 + 37872))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
        }
        goto L_bb_10;
L_bb_10:
        ld1001 = 0;
        for (unsigned image_byte10 = 0; image_byte10 < 4; ++image_byte10)
            ((uint8_t*)&ld1001)[image_byte10] = ((volatile uint8_t*)(unk_400000 + 37872))[image_byte10];
        EAX_6_00 = ld1001;
        neverd_seh_normal = 1;
        goto L_bb_2;
L_bb_13_normal:
        neverd_seh_normal = 0;
        { uint32_t image_bits11 = 0;
            for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
                ((volatile uint8_t*)(unk_400000 + 37872))[image_byte12] = ((const uint8_t*)&image_bits11)[image_byte12];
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
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
            }
        }
    }
L_bb_18_normal:
    { uint32_t image_bits13 = 10;
        for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
    }
    goto L_bb_17;
L_bb_17:
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405130, 0x4051B6) */
void sub_405130(uint32_t arg0) {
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
 * code=[0x4051C0, 0x4052B2) */
uint32_t sub_4051C0() {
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
            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte3] = ((const uint8_t*)&image_bits2)[image_byte3];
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
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
                    }
                }
            }
L_bb_14_local_unwind:
            neverd_seh_normal = 0;
            { uint32_t image_bits4 = 0;
                for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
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
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
            }
        }
    }
L_bb_22_local_unwind:
    { uint32_t image_bits6 = 10;
        for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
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
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
                    }
                }
            }
L_bb_14_local_unwind146:
            neverd_seh_normal = 0;
            { uint32_t image_bits8 = 0;
                for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
            }
            goto L_bb_11;
L_bb_11:
            ld1031 = 0;
            for (unsigned image_byte10 = 0; image_byte10 < 4; ++image_byte10)
                ((uint8_t*)&ld1031)[image_byte10] = ((volatile uint8_t*)(unk_400000 + 37872))[image_byte10];
            EAX_6_00 = ld1031;
            neverd_seh_normal = 1;
            goto L_bb_3;
L_bb_14_normal:
            neverd_seh_normal = 0;
            { uint32_t image_bits11 = 0;
                for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte12] = ((const uint8_t*)&image_bits11)[image_byte12];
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
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
            }
        }
    }
L_bb_22_normal:
    { uint32_t image_bits13 = 10;
        for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
    }
    goto L_bb_21;
L_bb_21:
    return 0;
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
            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte39] = ((const uint8_t*)&image_bits38)[image_byte39];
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
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte54] = ((const uint8_t*)&image_bits53)[image_byte54];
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
                                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte56] = ((const uint8_t*)&image_bits55)[image_byte56];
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
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte41] = ((const uint8_t*)&image_bits40)[image_byte41];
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
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte58] = ((const uint8_t*)&image_bits57)[image_byte58];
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
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte43] = ((const uint8_t*)&image_bits42)[image_byte43];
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
                            ((uint8_t*)&ld17112)[image_byte44] = ((volatile uint8_t*)(unk_400000 + 37872))[image_byte44];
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
                                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte60] = ((const uint8_t*)&image_bits59)[image_byte60];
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
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte46] = ((const uint8_t*)&image_bits45)[image_byte46];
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
                    ((uint8_t*)&ld18016)[image_byte47] = ((volatile uint8_t*)(unk_400000 + 37872))[image_byte47];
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
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte49] = ((const uint8_t*)&image_bits48)[image_byte49];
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
                    ((uint8_t*)&ld18620)[image_byte50] = ((volatile uint8_t*)(unk_400000 + 37872))[image_byte50];
                ESI_1_00 = ESI_5_011;
                EAX_6_01 = ld18620;
                neverd_seh_normal = 1;
                goto L_bb_5;
            } __finally {
                if (!neverd_seh_normal) {
                    ld23832 = frame0->var_m20;
                    { uint32_t image_bits61 = 10;
                        for (unsigned image_byte62 = 0; image_byte62 < 4; ++image_byte62)
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte62] = ((const uint8_t*)&image_bits61)[image_byte62];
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
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte64] = ((const uint8_t*)&image_bits63)[image_byte64];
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
                            ((volatile uint8_t*)(unk_400000 + 37872))[image_byte66] = ((const uint8_t*)&image_bits65)[image_byte66];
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
                    ((volatile uint8_t*)(unk_400000 + 37872))[image_byte52] = ((const uint8_t*)&image_bits51)[image_byte52];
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
                                } __except ((int32_t)sub_405650_seh_filter_4216560((void *)GetExceptionInformation(), &arg0_filter8, &(*frame0))) {
                                    neverd_seh_normal = 1;
                                    goto L_bb_42_normal;
                                }
                            } __except ((int32_t)sub_405650_seh_filter_4216592((void *)GetExceptionInformation(), &arg0_filter1897, &(*frame0))) {
                                goto L_bb_21;
                            }
L_bb_21:
                            ld1121 = *((uint32_t volatile*)(&frame0->var_m20));
                            ld1172 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld1121))));
                            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld1121)) = (ld1172 + 2);
                            neverd_seh_normal = 1;
                            goto L_bb_42_normal;
                        } __except ((int32_t)sub_405650_seh_filter_4216625((void *)GetExceptionInformation(), &arg0_filter1906, &(*frame0))) {
                            neverd_seh_normal = 1;
                            goto L_bb_42_normal;
                        }
                    } __except ((int32_t)sub_405650_seh_filter_4216645((void *)GetExceptionInformation(), &arg0_filter1915, &(*frame0))) {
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
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) uint32_t sub_405B06();
static uint32_t __fastcall neverd_startup_sub_405B06(uint32_t neverd_startup_reg) __asm__("neverd_startup_sub_405B06");
static __attribute__((used, noinline)) uint32_t __fastcall neverd_startup_sub_405B06(uint32_t neverd_startup_reg);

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
    uint32_t ld3746_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3746_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld3746_filter0;
}

/* sub_401530.seh_filter.4200083 */
static uint32_t sub_401530_seh_filter_4200083(void* exception_pointers, void* frame) {
    uint32_t ld3873_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3873_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld3873_filter0;
}

/* sub_401530.seh_filter.4200203 */
static uint32_t sub_401530_seh_filter_4200203(void* exception_pointers, void* frame) {
    uint32_t ld4002_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4002_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld4002_filter0;
}

/* sub_401530.seh_filter.4200305 */
static uint32_t sub_401530_seh_filter_4200305(void* exception_pointers, void* frame) {
    uint32_t ld4096_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4096_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld4096_filter0;
}

/* sub_401530.seh_filter.4200464 */
static uint32_t sub_401530_seh_filter_4200464(void* exception_pointers, void* frame) {
    uint32_t ld4266_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4266_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld4266_filter0;
}

/* sub_401530.seh_filter.4200624 */
static uint32_t sub_401530_seh_filter_4200624(void* exception_pointers, void* frame) {
    uint32_t ld4408_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4408_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld4408_filter0;
}

/* sub_401530.seh_filter.4200749 */
static uint32_t sub_401530_seh_filter_4200749(void* exception_pointers, void* frame) {
    uint32_t ld4507_filter0;
    uint32_t ld4511_filter1;
    uint32_t ld4515_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4507_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4511_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4507_filter0)));
    ld4515_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4511_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x1C)))) = ld4515_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4515_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4200886 */
static uint32_t sub_401530_seh_filter_4200886(void* exception_pointers, void* frame) {
    uint32_t ld4635_filter0;
    uint32_t ld4639_filter1;
    uint32_t ld4643_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4635_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4639_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4635_filter0)));
    ld4643_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4639_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x18)))) = ld4643_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4643_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201017 */
static uint32_t sub_401530_seh_filter_4201017(void* exception_pointers, void* frame) {
    uint32_t ld4759_filter0;
    uint32_t ld4763_filter1;
    uint32_t ld4767_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4759_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4763_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4759_filter0)));
    ld4767_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4763_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x14)))) = ld4767_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4767_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201146 */
static uint32_t sub_401530_seh_filter_4201146(void* exception_pointers, void* frame) {
    uint32_t ld4891_filter0;
    uint32_t ld4895_filter1;
    uint32_t ld4899_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4891_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4895_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4891_filter0)));
    ld4899_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4895_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x10)))) = ld4899_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4899_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201276 */
static uint32_t sub_401530_seh_filter_4201276(void* exception_pointers, void* frame) {
    uint32_t ld5004_filter0;
    uint32_t ld5008_filter1;
    uint32_t ld5012_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5004_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5008_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5004_filter0)));
    ld5012_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5008_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0xC)))) = ld5012_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5012_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201335 */
static uint32_t sub_401530_seh_filter_4201335(void* exception_pointers, void* frame) {
    uint32_t ld5065_filter0;
    uint32_t ld5069_filter1;
    uint32_t ld5073_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5065_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5069_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5065_filter0)));
    ld5073_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5069_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 8)))) = ld5073_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5073_filter2 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201508 */
static uint32_t sub_401530_seh_filter_4201508(void* exception_pointers, void* frame) {
    uint32_t ld5234_filter0;
    uint32_t ld5238_filter1;
    uint32_t ld5242_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5234_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5238_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5234_filter0)));
    ld5242_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5238_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 4)))) = ld5242_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5242_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201567 */
static uint32_t sub_401530_seh_filter_4201567(void* exception_pointers, void* frame) {
    uint32_t ld5295_filter0;
    uint32_t ld5299_filter1;
    uint32_t ld5303_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5295_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5299_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5295_filter0)));
    ld5303_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5299_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116)))) = ld5303_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5303_filter2 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201771 */
static uint32_t sub_401530_seh_filter_4201771(void* exception_pointers, void* frame) {
    uint32_t ld5485_filter0;
    uint32_t ld5489_filter1;
    uint32_t ld5493_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5485_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5489_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5485_filter0)));
    ld5493_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5489_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -28)))) = ld5493_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5493_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4203547 */
static uint32_t sub_401530_seh_filter_4203547(void* exception_pointers, void* frame) {
    uint32_t registration_source_frame7202_filter2;
    uint32_t add7203_filter1;
    uint32_t ld7214_filter0;
    uint32_t call7225_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value4, 4);
    }
    registration_source_frame7202_filter2 = (uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116;
    add7203_filter1 = registration_source_frame7202_filter2 + 0x6C;
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -236) - 4)) = add7203_filter1;
    ld7214_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((registration_source_frame7202_filter2 + -20))));
    *(uint32_t *)((void*)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -236) - 4) - 4)) = ld7214_filter0;
    call7225_filter3 = sub_4013C0(ld7214_filter0, add7203_filter1);
    return call7225_filter3;
}

/* sub_401530.seh_filter.4203724 */
static uint32_t sub_401530_seh_filter_4203724(void* exception_pointers, void* frame) {
    uint32_t ld7362_filter0;
    uint32_t ld7366_filter1;
    uint32_t ld7370_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld7362_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld7366_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld7362_filter0)));
    ld7370_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld7366_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -32)))) = ld7370_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld7370_filter2 - -1073741675 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4207869 */
static uint32_t sub_401530_seh_filter_4207869(void* exception_pointers, void* frame) {
    uint32_t ld10919_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld10919_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld10919_filter0;
}

/* sub_401530.seh_filter.4208220 */
static uint32_t sub_401530_seh_filter_4208220(void* exception_pointers, void* frame) {
    uint32_t ld11272_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11272_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld11272_filter0;
}

/* sub_401530.seh_filter.4208269 */
static uint32_t sub_401530_seh_filter_4208269(void* exception_pointers, void* frame) {
    uint32_t ld11345_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11345_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return (ld11345_filter0 + -3);
}

/* sub_403E00.seh_filter.4210299 */
static uint32_t sub_403E00_seh_filter_4210299(void* exception_pointers, void* arg0, void* frame) {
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
    call149_filter3 = sub_403DE0();
    return call149_filter3;
}

/* sub_403EC0.seh_filter.4210495 */
static uint32_t sub_403EC0_seh_filter_4210495(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_403F80.seh_filter.4210780 */
static uint32_t sub_403F80_seh_filter_4210780(void* exception_pointers, void* arg0, void* frame) {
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
    call262_filter3 = sub_403DE0();
    return call262_filter3;
}

/* sub_4040A0.seh_filter.4211073 */
static uint32_t sub_4040A0_seh_filter_4211073(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_4041C0.seh_filter.4211318 */
static uint32_t sub_4041C0_seh_filter_4211318(void* exception_pointers, void* arg0, void* frame) {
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
    call210_filter3 = sub_403DE0();
    EAX_12_04 = call210_filter3;
L_bb_20_filter:
    return EAX_12_04;
}

/* sub_4042B0.seh_filter.4211563 */
static uint32_t sub_4042B0_seh_filter_4211563(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_4043A0.seh_filter.4211769 */
static uint32_t sub_4043A0_seh_filter_4211769(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_4043A0.seh_filter.4211852 */
static uint32_t sub_4043A0_seh_filter_4211852(void* exception_pointers, void* arg0, void* frame) {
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
    call268_filter3 = sub_403DE0();
    EAX_17_04 = call268_filter3;
L_bb_25_filter:
    return EAX_17_04;
}

/* sub_4044D0.seh_filter.4212073 */
static uint32_t sub_4044D0_seh_filter_4212073(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_4044D0.seh_filter.4212161 */
static uint32_t sub_4044D0_seh_filter_4212161(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404600.seh_filter.4212377 */
static uint32_t sub_404600_seh_filter_4212377(void* exception_pointers, void* arg0, void* frame) {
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
    call202_filter3 = sub_403DE0();
    return call202_filter3;
}

/* sub_404600.seh_filter.4212463 */
static uint32_t sub_404600_seh_filter_4212463(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404730.seh_filter.4212686 */
static uint32_t sub_404730_seh_filter_4212686(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404730.seh_filter.4212769 */
static uint32_t sub_404730_seh_filter_4212769(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404D00.seh_filter.4214120 */
static uint32_t sub_404D00_seh_filter_4214120(void* exception_pointers, void* frame) {
    uint32_t call289_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x58U)), &memory_value1, 4);
    }
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x70U)))) + -48) - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F0U);
    call289_filter0 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F0U));
    return 1;
}

/* sub_404F90.seh_filter.4214810 */
static uint32_t sub_404F90_seh_filter_4214810(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld106_filter1;
    uint32_t call113_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld106_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld106_filter1 + 1);
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x30U)))) + -44) - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D4U);
    call113_filter2 = sub_403DC0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D4U));
    return 0;
}

/* sub_405650.seh_filter.4216560 */
static uint32_t sub_405650_seh_filter_4216560(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_405650.seh_filter.4216592 */
static uint32_t sub_405650_seh_filter_4216592(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_405650.seh_filter.4216625 */
static uint32_t sub_405650_seh_filter_4216625(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_405650.seh_filter.4216645 */
static uint32_t sub_405650_seh_filter_4216645(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_405B06.seh_filter.4217904 */
static uint32_t sub_405B06_seh_filter_4217904(void* exception_pointers, void* frame);

/* sub_405EFA.seh_filter.4218722 */
static uint32_t sub_405EFA_seh_filter_4218722(void* exception_pointers, void* frame);


uint8_t unk_400000[47044]={
#include "image.inc"
};
int _fltused;
void mainCRTStartup(void) { *(uint32_t*)(unk_400000+28876)=(uint32_t)&_controlfp_s; printf("enter\n");fflush(0);unsigned val=sub_401530();printf("done %x\n",val);fflush(0);ExitProcess(0); }
