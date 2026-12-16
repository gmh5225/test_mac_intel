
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
    uint32_t call80;
    uint32_t call361081;
    uint32_t ld3677_normal82;
    uint32_t ld365283;
    uint32_t call366384;
    uint32_t call369585;
    uint32_t call370886;
    uint32_t add374187;
    uint32_t EAX_18_088;
    uint32_t call376189;
    uint32_t call377490;
    uint32_t call378791;
    uint32_t ld382192;
    uint32_t ld382693;
    uint32_t ld383194;
    uint32_t ld385496;
    uint32_t sub386897;
    uint32_t EAX_28_098;
    uint32_t call388899;
    uint32_t call3901100;
    uint32_t call3914101;
    uint32_t ld3948102;
    uint32_t ld3953103;
    uint32_t ld3958104;
    uint32_t ld3983106;
    uint32_t add3997107;
    uint32_t EAX_38_0108;
    uint32_t call4017109;
    uint32_t call4030110;
    uint32_t call4043111;
    uint32_t ld4067112;
    uint32_t ld4071113;
    uint32_t add4072114;
    uint32_t add4091115;
    uint32_t EAX_49_0116;
    uint32_t call4111117;
    uint32_t call4124118;
    uint32_t call4137119;
    uint32_t ld4175120;
    uint32_t ld4180121;
    uint32_t ld4185122;
    uint32_t ld4229_normal124;
    uint32_t ld4235_normal125;
    uint32_t ld4223126;
    uint32_t ld4260127;
    uint32_t EAX_63_0128;
    uint32_t call4282129;
    uint32_t call4295130;
    uint32_t call4308131;
    uint32_t ld4336132;
    uint32_t ld4340133;
    uint32_t ld4371_normal134;
    uint32_t ld4377_normal135;
    uint32_t ld4365136;
    uint32_t ld4402137;
    uint32_t EAX_79_0138;
    uint32_t call4424139;
    uint32_t call4437140;
    uint32_t call4450141;
    uint32_t ld4488143;
    uint32_t add4520144;
    uint32_t EAX_92_0145;
    uint32_t call4540146;
    uint32_t call4553147;
    uint32_t call4566148;
    uint32_t ld4616150;
    uint32_t add4649151;
    uint32_t EAX_106_0152;
    uint32_t call4669153;
    uint32_t call4682154;
    uint32_t call4695155;
    uint32_t ld4740157;
    uint32_t sub4773158;
    uint32_t EAX_120_0159;
    uint32_t call4793160;
    uint32_t call4806161;
    uint32_t call4819162;
    uint32_t ld4872164;
    uint32_t sub4905165;
    uint32_t EAX_134_0166;
    uint32_t call4925167;
    uint32_t call4938168;
    uint32_t call4951169;
    uint32_t ld4985171;
    uint32_t ld5046173;
    uint32_t ld5080174;
    uint32_t call5094175;
    uint32_t call5107176;
    uint32_t add5123177;
    uint32_t EAX_157_0178;
    uint32_t EAX_158_0179;
    uint32_t call5143180;
    uint32_t call5156181;
    uint32_t call5169182;
    uint32_t ld5215184;
    uint32_t ld5276186;
    uint32_t ld5310187;
    uint32_t call5324188;
    uint32_t call5337189;
    uint32_t add5353190;
    uint32_t EAX_182_0191;
    uint32_t EAX_183_0192;
    uint32_t call5373193;
    uint32_t call5386194;
    uint32_t call5399195;
    uint32_t ld5442197;
    uint32_t EAX_191_0198;
    uint32_t call5457199;
    uint32_t ld5500200;
    uint32_t ld5524201;
    uint32_t call5541202;
    uint32_t call5554203;
    uint32_t ld5588_normal204;
    uint32_t EBP_51_0205;
    uint32_t sub5597206;
    uint32_t ld5615207;
    uint32_t call5629208;
    uint32_t call5655209;
    uint32_t call5668210;
    uint32_t ld5787_normal212;
    uint32_t ld5727213;
    uint32_t call5740214;
    uint32_t ld5757215;
    uint32_t ld5787_local_unwind216;
    uint32_t ld5781217;
    uint32_t call5811218;
    uint32_t call5824219;
    uint32_t ld5859_normal220;
    uint32_t EBP_57_0221;
    uint32_t add5867222;
    uint32_t ld5882223;
    uint32_t sub5889224;
    uint32_t call5896225;
    uint32_t call5922226;
    uint32_t call5935227;
    uint32_t add5956228;
    uint32_t ld5994230;
    uint32_t call6007231;
    uint32_t call6033232;
    uint32_t call6046233;
    uint32_t add6067234;
    uint32_t ld6102236;
    uint32_t call6115237;
    uint32_t call6147238;
    uint32_t call6160239;
    uint32_t add6175240;
    uint32_t call6193241;
    uint32_t add6217242;
    uint32_t call6236243;
    uint32_t call6249244;
    uint32_t call6262245;
    uint32_t add6277246;
    uint32_t call6295247;
    uint32_t add6319248;
    uint32_t call6338249;
    uint32_t call6351250;
    uint32_t call6364251;
    uint32_t add6381252;
    uint32_t ld6415254;
    uint32_t add6472_normal255;
    uint32_t ld6436256;
    uint32_t call6449257;
    uint32_t call6488258;
    uint32_t call6501259;
    uint32_t add6516260;
    uint32_t call6534261;
    uint32_t add6558262;
    uint32_t add6570263;
    uint32_t EAX_311_0264;
    uint32_t call6590265;
    uint32_t call6603266;
    uint32_t call6616267;
    uint32_t call6648268;
    uint32_t ld6667269;
    uint32_t ld6695270;
    uint32_t ld6700271;
    uint32_t ld6705272;
    uint32_t ld6750_normal274;
    uint32_t ld13056_normal275;
    uint32_t add6777276;
    uint32_t add6789277;
    uint32_t EAX_330_0278;
    uint32_t call6809279;
    uint32_t call6822280;
    uint32_t call6835281;
    uint32_t call6867282;
    uint32_t add6917283;
    uint32_t add6929284;
    uint32_t EAX_349_0285;
    uint32_t call6949286;
    uint32_t call6962287;
    uint32_t call6975288;
    uint32_t call7007289;
    uint32_t add7057290;
    uint32_t add7069291;
    uint32_t EAX_365_0292;
    uint32_t call7089293;
    uint32_t call7102294;
    uint32_t call7115295;
    uint32_t ld7135296;
    uint32_t ld7201298;
    uint32_t ld7214299;
    uint32_t add7221300;
    uint32_t EAX_383_0301;
    uint32_t call7241302;
    uint32_t call7254303;
    uint32_t call7267304;
    uint32_t ld7319306;
    uint32_t add7352307;
    uint32_t EAX_397_0308;
    uint32_t call7372309;
    uint32_t call7385310;
    uint32_t call7398311;
    uint32_t call7411312;
    uint32_t call7424313;
    uint8_t BL_1_0_low314;
    uint32_t EDX_192_0315;
    uint32_t ECX_205_0316;
    uint32_t EAX_405_0317;
    uint32_t ld7452318;
    uint32_t add7453319;
    uint32_t ld7464320;
    uint32_t ld7471321;
    uint32_t ECX_222_0322;
    uint32_t EAX_430_0323;
    uint32_t add7474324;
    uint32_t ECX_223_0325;
    uint32_t EAX_432_0326;
    uint32_t add7479327;
    uint32_t call7497328;
    uint32_t call7510329;
    uint32_t call7523330;
    uint8_t DL_198_0_low331;
    uint32_t ECX_211_0332;
    uint32_t ESI_30_0333;
    uint32_t EAX_413_0334;
    uint32_t ld7566335;
    uint32_t add7594336;
    uint32_t EAX_421_0337;
    uint32_t add7601338;
    uint32_t call7638339;
    uint32_t call7651340;
    uint32_t call7664341;
    uint8_t CL_215_0_low342;
    uint32_t EDX_211_0343;
    uint32_t ECX_225_0344;
    uint32_t EAX_435_0345;
    uint32_t ld7694346;
    uint32_t add7695347;
    uint32_t ld7706348;
    uint32_t add7707349;
    uint32_t ld7718350;
    uint32_t ECX_248_0351;
    uint32_t EAX_459_0352;
    uint32_t add7722353;
    uint32_t ld7732354;
    uint32_t ld7739355;
    uint32_t ECX_250_0356;
    uint32_t EAX_464_0357;
    uint32_t add7742358;
    uint32_t ECX_251_0359;
    uint32_t EAX_466_0360;
    uint32_t add7747361;
    uint32_t call7763362;
    uint32_t call7776363;
    uint32_t call7789364;
    uint8_t DL_217_0_low365;
    uint32_t ECX_231_0366;
    uint32_t EAX_443_0367;
    uint32_t ld7913_local_unwind368;
    uint32_t ld7830369;
    uint32_t ld7913_normal370;
    uint32_t ld7860371;
    uint32_t add7886372;
    uint32_t ECX_241_0373;
    uint32_t add7899374;
    uint32_t call7948375;
    uint32_t call7961376;
    uint32_t call7974377;
    uint8_t BL_10_0_low378;
    uint32_t EDX_232_0379;
    uint32_t ECX_257_0380;
    uint32_t EAX_469_0381;
    uint32_t ld8028_normal382;
    uint32_t ld8034_normal383;
    uint32_t EAX_479_0384;
    uint32_t t57_200_0385;
    uint32_t add8038386;
    uint32_t call8056387;
    uint32_t call8069388;
    uint32_t call8082389;
    uint8_t DL_240_0_low390;
    uint32_t ECX_266_0391;
    uint32_t EAX_480_0392;
    uint32_t ld8131_normal393;
    uint32_t EBP_100_0394;
    uint32_t ld8160395;
    uint32_t add8181396;
    uint32_t call8202397;
    uint32_t call8215398;
    uint32_t call8228399;
    uint8_t DL_249_0_low400;
    uint32_t ECX_281_0401;
    uint32_t EAX_492_0402;
    uint32_t ld8304_normal403;
    uint32_t ld8278404;
    uint32_t ld8317_normal405;
    uint32_t ECX_296_0406;
    uint32_t EBP_104_0407;
    uint32_t add8326408;
    uint32_t call8347409;
    uint32_t call8360410;
    uint32_t call8373411;
    uint8_t BL_15_0_low412;
    uint32_t EDX_258_0413;
    uint32_t ECX_297_0414;
    uint32_t ESI_43_0415;
    uint32_t EAX_503_0416;
    uint32_t ld8406417;
    uint32_t EAX_506_0418;
    uint32_t call8419419;
    uint32_t add8429420;
    uint32_t ld8442421;
    uint32_t ld8449422;
    uint32_t ECX_315_0423;
    uint32_t EAX_529_0424;
    uint32_t add8451425;
    uint32_t add8452426;
    uint32_t call8460427;
    uint32_t call8473428;
    uint8_t BL_17_0_low429;
    uint32_t EDX_264_0430;
    uint32_t ECX_303_0431;
    uint32_t ESI_45_0432;
    uint32_t EAX_512_0433;
    uint32_t ld8521434;
    uint32_t EAX_520_0435;
    uint32_t call8535436;
    uint32_t add8579437;
    uint32_t add8580438;
    uint32_t call8607439;
    uint32_t call8620440;
    uint8_t CL_290_0_low441;
    uint32_t EDX_276_0442;
    uint32_t ECX_318_0443;
    uint32_t EAX_533_0444;
    uint32_t ld8653445;
    uint32_t EAX_536_0446;
    uint32_t call8666447;
    uint32_t add8677448;
    uint32_t ld8688449;
    uint32_t add8689450;
    uint32_t ld8700451;
    uint32_t ECX_341_0452;
    uint32_t EAX_559_0453;
    uint32_t add8704454;
    uint32_t ld8714455;
    uint32_t ld8721456;
    uint32_t ECX_343_0457;
    uint32_t EAX_564_0458;
    uint32_t add8724459;
    uint32_t call8730460;
    uint32_t call8743461;
    uint8_t DL_282_0_low462;
    uint32_t ECX_324_0463;
    uint32_t ESI_51_0464;
    uint32_t EAX_542_0465;
    uint32_t ld8887_local_unwind466;
    uint32_t ld8789467;
    uint32_t ECX_334_0468;
    uint32_t call8803469;
    uint32_t ld8887_normal470;
    uint32_t ld8841471;
    uint32_t add8866472;
    uint32_t add8873473;
    uint32_t call8912474;
    uint32_t call8925475;
    uint32_t ld8960_normal476;
    uint32_t add8961_normal477;
    uint32_t EAX_569_0478;
    uint32_t EBP_116_0479;
    uint32_t add8968480;
    uint32_t sub8975481;
    uint32_t call8982482;
    uint32_t call8995483;
    uint32_t call9008484;
    uint32_t ld9045_normal485;
    uint32_t EBP_117_0486;
    uint32_t ld9073487;
    uint32_t call9088488;
    uint32_t call9114489;
    uint32_t call9127490;
    uint32_t ld9182_normal491;
    uint32_t ld9160492;
    uint32_t ld9195_normal493;
    uint32_t add9196_normal494;
    uint32_t EAX_592_0495;
    uint32_t EBP_121_0496;
    uint32_t add9203497;
    uint32_t sub9210498;
    uint32_t call9217499;
    uint32_t call9230500;
    uint32_t call9243501;
    uint32_t ld9268502;
    uint32_t ld9285503;
    uint32_t ld9291504;
    uint32_t add9292505;
    uint32_t EAX_603_0506;
    uint32_t call9303507;
    uint32_t EAX_605_0508;
    uint32_t call9324509;
    uint32_t call9338510;
    uint32_t ld9358511;
    uint32_t ld9387512;
    uint32_t EAX_613_0513;
    uint32_t call9406514;
    uint32_t EAX_616_0515;
    uint32_t call9427516;
    uint32_t call9440517;
    uint32_t ld9461518;
    uint32_t ld9478519;
    uint32_t ld9486520;
    uint32_t add9487521;
    uint32_t add9494522;
    uint32_t ld9505523;
    uint32_t EAX_632_0524;
    uint32_t add9508525;
    uint32_t EAX_634_0526;
    uint32_t call9518527;
    uint32_t EAX_636_0528;
    uint32_t call9539529;
    uint32_t call9553530;
    uint32_t ld9573531;
    uint32_t ld9608_local_unwind532;
    uint32_t ld9602533;
    uint32_t EAX_644_0534;
    uint32_t call9621535;
    uint32_t EAX_647_0536;
    uint32_t call9655537;
    uint32_t call9668538;
    uint32_t ld9689539;
    uint32_t ld9722_normal540;
    uint32_t add9723_normal541;
    uint32_t EAX_660_0542;
    uint32_t EAX_661_0543;
    uint32_t call9734544;
    uint32_t EAX_663_0545;
    uint32_t call9755546;
    uint32_t call9769547;
    uint32_t ld9789548;
    uint32_t ld9822_normal549;
    uint32_t EBP_139_0550;
    uint32_t ld9848551;
    uint32_t EAX_678_0552;
    uint32_t call9867553;
    uint32_t EAX_680_0554;
    uint32_t call9888555;
    uint32_t call9902556;
    uint32_t ld9922557;
    uint32_t ld9976_normal558;
    uint32_t ld9954559;
    uint32_t ld9989_normal560;
    uint32_t add9990_normal561;
    uint32_t EAX_694_0562;
    uint32_t EAX_695_0563;
    uint32_t call10001564;
    uint32_t EAX_697_0565;
    uint32_t call10022566;
    uint32_t call10036567;
    uint32_t call1005713894568;
    uint32_t ld10122_normal569;
    uint32_t ld10094570;
    uint32_t call10107571;
    uint32_t call10141572;
    uint32_t call10154573;
    uint32_t ECX_450_0574;
    uint32_t EDI_15_0575;
    uint32_t ESI_58_0576;
    uint32_t EBX_39_0577;
    uint32_t EAX_713_0578;
    uint32_t call1019313895579;
    uint32_t ld10282_normal580;
    uint32_t ld10231581;
    uint32_t call10244582;
    uint32_t add10254583;
    uint32_t ld10267584;
    uint32_t add10268585;
    uint32_t call10301586;
    uint32_t call10314587;
    uint32_t ld10339588;
    uint32_t ld10398_normal589;
    uint32_t ld10370590;
    uint32_t call10383591;
    uint32_t call10417592;
    uint32_t call10430593;
    uint32_t call1045613896594;
    uint32_t ld10519_normal595;
    uint32_t ld10525_normal596;
    uint32_t ld10493597;
    uint32_t call1050013897598;
    uint32_t ESI_63_0599;
    uint32_t ld10588_normal600;
    uint32_t ld10560601;
    uint32_t call10573602;
    uint32_t call10607603;
    uint32_t call10620604;
    uint32_t call1064613898605;
    uint32_t ld10743_normal606;
    uint32_t ld10751_normal607;
    uint32_t ld10684608;
    uint32_t ld10765_normal609;
    uint32_t ld10714610;
    uint32_t call10727611;
    uint32_t call10784612;
    uint32_t call10797613;
    uint32_t ld10832614;
    uint32_t ld10837615;
    uint32_t ld10842616;
    uint32_t ld10867618;
    uint32_t ld10886619;
    uint32_t ld10941_normal620;
    uint32_t ld10911621;
    uint32_t EAX_781_0622;
    uint32_t call10926623;
    uint32_t call10960624;
    uint32_t call10973625;
    uint32_t ld11055_normal626;
    uint32_t ld11086_normal_normal627;
    uint32_t ld11014628;
    uint32_t call11027629;
    uint32_t call11111630;
    uint32_t call11124631;
    uint32_t call11137632;
    uint32_t call11150633;
    uint32_t ld11185634;
    uint32_t ld11190635;
    uint32_t ld11195636;
    uint32_t ld11220638;
    uint32_t ld11235639;
    uint32_t ld11258640;
    uint32_t ld11263641;
    uint32_t ld11268642;
    uint32_t ld11293644;
    uint32_t add11307645;
    uint32_t EAX_813_0646;
    uint32_t EAX_814_0647;
    uint32_t call11327648;
    uint32_t call11340649;
    uint32_t call11353650;
    uint32_t ld11373651;
    uint32_t ld11397652;
    uint32_t ld11402653;
    uint32_t ld11407654;
    uint32_t ld11431656;
    uint32_t add11438657;
    uint32_t EAX_826_0658;
    uint32_t call11458659;
    uint32_t call11471660;
    uint32_t call11484661;
    uint32_t call11497662;
    uint32_t call11510663;
    uint32_t ld11532664;
    uint32_t call11537665;
    uint32_t and11556666;
    uint32_t call11575667;
    void* memptr11594668;
    double call1160413903669;
    double x87_narrow670;
    uint64_t v671;
    void* memptr11626672;
    double call1163613904673;
    double x87_narrow11649674;
    uint64_t v675;
    uint32_t ld11660676;
    uint32_t add11662677;
    uint32_t ld11668678;
    uint32_t EDI_24_0679;
    uint32_t ESI_75_0680;
    uint32_t add11677681;
    uint32_t ld11683682;
    uint32_t EDI_26_0683;
    uint32_t ESI_78_0684;
    uint32_t call11698685;
    uint32_t call11711686;
    uint32_t ld11728687;
    uint32_t call11746688;
    uint32_t call11759689;
    uint32_t ld11801_normal690;
    uint32_t ld11823_normal691;
    uint32_t ld11828_normal692;
    uint32_t ld11833_normal693;
    uint32_t ld11794695;
    uint32_t add11859696;
    uint32_t EAX_860_0697;
    uint32_t call11879698;
    uint32_t call11892699;
    uint32_t call11905700;
    uint32_t ld11939701;
    uint32_t ld11944702;
    uint32_t ld11949703;
    uint32_t ld11991_normal705;
    uint32_t ld12013_normal706;
    uint32_t ld12018_normal707;
    uint32_t ld12023_normal708;
    uint32_t ld11984710;
    uint32_t add12049711;
    uint32_t EAX_872_0712;
    uint32_t call12069713;
    uint32_t call12082714;
    uint32_t call12095715;
    uint32_t ld12118716;
    uint32_t ld12139_normal717;
    uint32_t ld12151_normal718;
    uint32_t ld12155_normal719;
    uint32_t ld12161_normal720;
    uint32_t ld12166_normal721;
    uint32_t ld12177_normal722;
    uint32_t ld12133723;
    uint32_t add12191724;
    uint32_t ld12202725;
    uint32_t ESI_84_0726;
    uint32_t EAX_889_0727;
    uint32_t call12217728;
    uint32_t call12230729;
    uint32_t call12243730;
    uint32_t ld12267731;
    uint32_t ld12271732;
    uint32_t ld12275733;
    uint32_t ld12286734;
    uint32_t ld12319_normal735;
    uint32_t ld12331_normal736;
    uint32_t ld12335_normal737;
    uint32_t ld12340_normal738;
    uint32_t ld12351_normal739;
    uint32_t ld12307740;
    uint32_t add12365741;
    uint32_t ld12376742;
    uint32_t ESI_87_0743;
    uint32_t EAX_909_0744;
    uint32_t call12391745;
    uint32_t call12404746;
    uint32_t call12417747;
    uint32_t ld12433748;
    uint32_t ld12437749;
    uint32_t ld12441750;
    uint32_t ld12489_normal751;
    uint32_t ld12501_normal752;
    uint32_t ld12505_normal753;
    uint32_t ld12510_normal754;
    uint32_t ld12523_normal_normal755;
    uint32_t ld12529_normal_normal756;
    uint32_t ld12463757;
    uint32_t add12550758;
    uint32_t EAX_930_0759;
    uint32_t call12570760;
    uint32_t call12583761;
    uint32_t call12596762;
    uint32_t ld12623763;
    uint32_t ld12628764;
    uint32_t ld12633765;
    uint32_t ld12687_normal767;
    uint32_t ld12709_normal768;
    uint32_t ld12714_normal769;
    uint32_t ld12719_normal770;
    uint32_t ld12744_normal_normal772;
    uint32_t ld12667773;
    uint32_t add12765774;
    uint32_t EAX_949_0775;
    uint32_t call12785776;
    uint32_t call12798777;
    uint32_t call12809778;
    uint32_t call12819779;
    uint32_t call12831780;
    uint32_t ld12871781;
    uint32_t add12882782;
    uint32_t ld12897783;
    uint32_t ld12920_normal784;
    uint32_t ld12962785;
    uint32_t ld12984786;
    uint32_t ld12989787;
    uint32_t ld12994788;
    uint32_t ld13030_normal790;
    uint32_t ld13081791;
    uint32_t EBP_201_0793;
    uint32_t ESP_912_0794;
    uint32_t ld13123795;
    uint32_t add13131796;
    uint32_t sub13133797;
    uint32_t add13137798;
    uint32_t call1315013913799;
    uint32_t ld3677800;
    uint32_t ld12920801;
    uint32_t add6472802;
    uint32_t ld8028803;
    uint32_t ld8034804;
    uint32_t ld8317805;
    uint32_t ld8960806;
    uint32_t add8961807;
    uint32_t ld9195808;
    uint32_t add9196809;
    uint32_t ld9722810;
    uint32_t add9723811;
    uint32_t ld9989812;
    uint32_t add9990813;
    uint32_t ld10122814;
    uint32_t ld10282815;
    uint32_t ld10398816;
    uint32_t ld10588817;
    uint32_t ld10765818;
    uint32_t ld10941819;
    uint32_t ld11086_nested820;
    uint32_t ld11055821;
    uint32_t ld11086_normal822;
    uint32_t ld11086823;
    uint32_t ld4229824;
    uint32_t ld4371825;
    uint32_t ld5588826;
    uint32_t ld5859827;
    uint32_t ld8131828;
    uint32_t ld9045829;
    uint32_t ld9822830;
    uint32_t ld10519831;
    uint32_t ld11828832;
    uint32_t ld11833833;
    uint32_t ld12018835;
    uint32_t ld12023836;
    uint32_t ld12155838;
    uint32_t ld12166839;
    uint32_t ld12313840;
    uint32_t ld12335841;
    uint32_t ld12340842;
    uint32_t ld12529_nested843;
    uint32_t ld12470844;
    uint32_t ld12505845;
    uint32_t ld12510846;
    uint32_t ld12529_normal847;
    uint32_t ld12529848;
    uint32_t ld12744_nested849;
    uint32_t ld12714850;
    uint32_t ld12719851;
    uint32_t ld12744_normal853;
    uint32_t ld12744854;
    uint32_t ld13056855;
    uint32_t ld13176856;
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
    volatile unsigned char seh_inner_normal857;
    volatile unsigned char seh_inner_normal858;
    volatile unsigned char seh_inner_normal859;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    frame0.var_m78 = -1;
    goto L_bb_1;
L_bb_1:
    frame0.var_m10 = 1;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7128U);
    call80 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7128U));
    frame0.var_m14 = 0;
    frame0.var_m18 = (uint32_t)(uintptr_t)(&frame0.var_m8);
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call361081 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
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
seh_cleanup903:
            goto seh_cleanup904;
seh_cleanup904:
            ld3677800 = frame0.var_m8;
            if (((unsigned)frame0.var_m24 != 0)) {
                goto seh_cleanup905;
            } else {
                goto seh_cleanup907;
            }
seh_cleanup905:
            goto seh_cleanup906;
seh_cleanup906:
            goto seh_cleanup_done908;
seh_cleanup907:
            frame0.var_m8 = (ld3677800 + 1);
            goto seh_cleanup906;
seh_cleanup_done908:;
        }
    }
L_bb_6_normal:
    ld3677_normal82 = frame0.var_m8;
    if (((unsigned)frame0.var_m24 != 0)) {
        goto L_bb_3_finally_after;
    } else {
        goto L_bb_7_normal;
    }
L_bb_7_normal:
    frame0.var_m8 = (ld3677_normal82 + 1);
    goto L_bb_3_finally_after;
L_bb_3_finally_after:
    ld365283 = frame0.var_m8;
    goto L_bb_4;
L_bb_4:
    if (((unsigned)ld365283 == 2)) {
        goto L_bb_9;
    } else {
        goto L_bb_5;
    }
L_bb_5:
    *(uint32_t *)((char*)&frame0 + 36) = ld365283;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call366384 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_10;
L_bb_9:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call369585 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_10;
L_bb_10:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7174U);
    call370886 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7174U));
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
    add374187 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_18_088 = add374187;
    goto L_bb_15;
L_seh_try_end_1_1:
    __try {
        EAX_18_088 = 1;
        goto L_bb_15;
    } __except ((int32_t)sub_4014C0_seh_filter_4199838((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_13;
    }
L_bb_15:
    if (((unsigned)EAX_18_088 == 1)) {
        goto L_bb_17;
    } else {
        goto L_bb_16;
    }
L_bb_16:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_18_088;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call376189 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_18;
L_bb_17:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call377490 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_18;
L_bb_18:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7184U);
    call378791 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7184U));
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
        ld382192 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld382693 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld383194 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld382192, ld382693, (const uintptr_t *)(uintptr_t)(ld383194));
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
    ld385496 = frame0.var_m8;
    EAX_28_098 = ld385496;
    goto L_bb_23;
L_bb_22:
    sub386897 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_28_098 = sub386897;
    goto L_bb_23;
L_bb_23:
    if (((unsigned)EAX_28_098 == (unsigned)-1)) {
        goto L_bb_25;
    } else {
        goto L_bb_24;
    }
L_bb_24:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_28_098;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call388899 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_26;
L_bb_25:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call3901100 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_26;
L_bb_26:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7194U);
    call3914101 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7194U));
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
        ld3948102 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld3953103 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld3958104 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld3948102, ld3953103, (const uintptr_t *)(uintptr_t)(ld3958104));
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
    ld3983106 = frame0.var_m8;
    EAX_38_0108 = ld3983106;
    goto L_bb_31;
L_bb_30:
    add3997107 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_38_0108 = add3997107;
    goto L_bb_31;
L_bb_31:
    if (((unsigned)EAX_38_0108 == 2)) {
        goto L_bb_33;
    } else {
        goto L_bb_32;
    }
L_bb_32:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_38_0108;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4017109 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_34;
L_bb_33:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4030110 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_34;
L_bb_34:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71A4U);
    call4043111 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71A4U));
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
        ld4067112 = *((uint32_t volatile*)(&frame0.var_m14));
        ld4071113 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4067112))));
        add4072114 = ld4071113 + 1;
        frame0.var_m8 = add4072114;
        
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
    add4091115 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_49_0116 = add4091115;
    goto L_bb_39;
L_seh_try_end_4_1:
    __try {
        EAX_49_0116 = add4072114;
        goto L_bb_39;
    } __except ((int32_t)sub_4014C0_seh_filter_4200180((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_37;
    }
L_bb_39:
    if (((unsigned)EAX_49_0116 == 2)) {
        goto L_bb_41;
    } else {
        goto L_bb_40;
    }
L_bb_40:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_49_0116;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4111117 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_42;
L_bb_41:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4124118 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_42;
L_bb_42:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71B4U);
    call4137119 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71B4U));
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
            ld4175120 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld4180121 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld4185122 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld4175120, ld4180121, (const uintptr_t *)(uintptr_t)(ld4185122));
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
seh_cleanup910:
                goto seh_cleanup911;
seh_cleanup911:
                ld4229824 = frame0.var_m8;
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
                frame0.var_m8 = (ld4229824 + 1);
                goto seh_cleanup913;
seh_cleanup_done915:;
            }
        }
L_bb_47_normal:
        ld4229_normal124 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4235_normal125 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld4235_normal125 == 0)) {
            goto L_bb_45_finally_after;
        } else {
            goto L_bb_48_normal;
        }
L_bb_48_normal:
        frame0.var_m8 = (ld4229_normal124 + 1);
        goto L_bb_45_finally_after;
L_bb_45_finally_after:
        ld4223126 = *((uint32_t volatile*)(&frame0.var_m8));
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
    ld4260127 = frame0.var_m8;
    if (((unsigned)ld4260127 != 2)) {
        goto L_bb_51_phi_bb_53;
    } else {
        goto L_bb_52;
    }
L_bb_52:
    frame0.var_m8 = 3;
    EAX_63_0128 = 3;
    goto L_bb_54;
L_bb_51_phi_bb_53:
    EAX_63_0128 = ld4260127;
    goto L_bb_54;
L_seh_try_end_5_1:
    __try {
        EAX_63_0128 = ld4223126;
        goto L_bb_54;
    } __except ((int32_t)sub_4014C0_seh_filter_4200339((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_51;
    }
L_bb_54:
    if (((unsigned)EAX_63_0128 == 3)) {
        goto L_bb_56;
    } else {
        goto L_bb_55;
    }
L_bb_55:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_63_0128;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4282129 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_57;
L_bb_56:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4295130 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_57;
L_bb_57:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71C4U);
    call4308131 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71C4U));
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
            ld4336132 = *((uint32_t volatile*)(&frame0.var_m14));
            ld4340133 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4336132))));
            frame0.var_m8 = (ld4340133 + 1);
            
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
seh_cleanup917:
                goto seh_cleanup918;
seh_cleanup918:
                ld4371825 = frame0.var_m8;
                if (((unsigned)frame0.var_m2C == 0)) {
                    goto seh_cleanup919;
                } else {
                    goto seh_cleanup921;
                }
seh_cleanup919:
                goto seh_cleanup920;
seh_cleanup920:
                goto seh_cleanup_done922;
seh_cleanup921:
                frame0.var_m8 = (ld4371825 + 1);
                goto seh_cleanup920;
seh_cleanup_done922:;
            }
        }
L_bb_62_normal:
        ld4371_normal134 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4377_normal135 = *((uint32_t volatile*)(&frame0.var_m2C));
        if (((unsigned)ld4377_normal135 == 0)) {
            goto L_bb_60_finally_after;
        } else {
            goto L_bb_63_normal;
        }
L_bb_63_normal:
        frame0.var_m8 = (ld4371_normal134 + 1);
        goto L_bb_60_finally_after;
L_bb_60_finally_after:
        ld4365136 = *((uint32_t volatile*)(&frame0.var_m8));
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
    ld4402137 = frame0.var_m8;
    if (((unsigned)ld4402137 != 2)) {
        goto L_bb_66_phi_bb_68;
    } else {
        goto L_bb_67;
    }
L_bb_67:
    frame0.var_m8 = 3;
    EAX_79_0138 = 3;
    goto L_bb_69;
L_bb_66_phi_bb_68:
    EAX_79_0138 = ld4402137;
    goto L_bb_69;
L_seh_try_end_7_1:
    __try {
        EAX_79_0138 = ld4365136;
        goto L_bb_69;
    } __except ((int32_t)sub_4014C0_seh_filter_4200499((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_66;
    }
L_bb_69:
    if (((unsigned)EAX_79_0138 == 3)) {
        goto L_bb_71;
    } else {
        goto L_bb_70;
    }
L_bb_70:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_79_0138;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4424139 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_72;
L_bb_71:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4437140 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_72;
L_bb_72:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71D4U);
    call4450141 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71D4U));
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
    ld4488143 = frame0.var_m8;
    EAX_92_0145 = ld4488143;
    goto L_bb_77;
L_bb_76:
    add4520144 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_92_0145 = add4520144;
    goto L_bb_77;
L_bb_77:
    if (((unsigned)EAX_92_0145 == 2)) {
        goto L_bb_79;
    } else {
        goto L_bb_78;
    }
L_bb_78:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_92_0145;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4540146 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_80;
L_bb_79:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4553147 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_80;
L_bb_80:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71E4U);
    call4566148 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71E4U));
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
    ld4616150 = frame0.var_m8;
    EAX_106_0152 = ld4616150;
    goto L_bb_85;
L_bb_84:
    add4649151 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_106_0152 = add4649151;
    goto L_bb_85;
L_bb_85:
    if (((unsigned)EAX_106_0152 == 2)) {
        goto L_bb_87;
    } else {
        goto L_bb_86;
    }
L_bb_86:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_106_0152;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4669153 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_88;
L_bb_87:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4682154 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_88;
L_bb_88:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71F4U);
    call4695155 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71F4U));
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
    ld4740157 = frame0.var_m8;
    EAX_120_0159 = ld4740157;
    goto L_bb_93;
L_bb_92:
    sub4773158 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_120_0159 = sub4773158;
    goto L_bb_93;
L_bb_93:
    if (((unsigned)EAX_120_0159 == 0x62)) {
        goto L_bb_95;
    } else {
        goto L_bb_94;
    }
L_bb_94:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_120_0159;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4793160 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_96;
L_bb_95:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4806161 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_96;
L_bb_96:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7204U);
    call4819162 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7204U));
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
    ld4872164 = frame0.var_m8;
    EAX_134_0166 = ld4872164;
    goto L_bb_101;
L_bb_100:
    sub4905165 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_134_0166 = sub4905165;
    goto L_bb_101;
L_bb_101:
    if (((unsigned)EAX_134_0166 == 0x62)) {
        goto L_bb_103;
    } else {
        goto L_bb_102;
    }
L_bb_102:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_134_0166;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4925167 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_104;
L_bb_103:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4938168 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_104;
L_bb_104:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U);
    call4951169 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U));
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
    ld4985171 = frame0.var_m8;
    EAX_158_0179 = ld4985171;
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
    ld5046173 = frame0.var_m8;
    EAX_157_0178 = ld5046173;
    goto L_bb_116;
L_bb_112:
    ld5080174 = frame0.var_m8;
    if (((unsigned)ld5080174 == 1)) {
        goto L_bb_114;
    } else {
        goto L_bb_113;
    }
L_bb_113:
    *(uint32_t *)((char*)&frame0 + 36) = ld5080174;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5094175 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_115;
L_bb_114:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U);
    call5107176 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U));
    goto L_bb_115;
L_bb_115:
    add5123177 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_157_0178 = add5123177;
    goto L_bb_116;
L_bb_116:
    EAX_158_0179 = EAX_157_0178;
    goto L_bb_117;
L_bb_117:
    if (((unsigned)EAX_158_0179 == 2)) {
        goto L_bb_119;
    } else {
        goto L_bb_118;
    }
L_bb_118:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_158_0179;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5143180 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_120;
L_bb_119:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5156181 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_120;
L_bb_120:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7234U);
    call5169182 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7234U));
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
    ld5215184 = frame0.var_m8;
    EAX_183_0192 = ld5215184;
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
    ld5276186 = frame0.var_m8;
    EAX_182_0191 = ld5276186;
    goto L_bb_132;
L_bb_128:
    ld5310187 = frame0.var_m8;
    if (((unsigned)ld5310187 == 1)) {
        goto L_bb_130;
    } else {
        goto L_bb_129;
    }
L_bb_129:
    *(uint32_t *)((char*)&frame0 + 36) = ld5310187;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5324188 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_131;
L_bb_130:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U);
    call5337189 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U));
    goto L_bb_131;
L_bb_131:
    add5353190 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_182_0191 = add5353190;
    goto L_bb_132;
L_bb_132:
    EAX_183_0192 = EAX_182_0191;
    goto L_bb_133;
L_bb_133:
    if (((unsigned)EAX_183_0192 == 2)) {
        goto L_bb_135;
    } else {
        goto L_bb_134;
    }
L_bb_134:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_183_0192;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5373193 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_136;
L_bb_135:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5386194 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_136;
L_bb_136:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7244U);
    call5399195 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7244U));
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
    ld5442197 = frame0.var_m8;
    EAX_191_0198 = ld5442197;
    goto L_bb_141;
L_bb_141:
    if (((unsigned)EAX_191_0198 == 2)) {
        goto L_bb_147;
    } else {
        goto L_bb_142;
    }
L_bb_142:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_191_0198;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5457199 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_148;
L_bb_144:
    neverd_seh_normal = 0;
    __try {
        ld5500200 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5500200 + 1);
        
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
    ld5524201 = frame0.var_m8;
    EAX_191_0198 = ld5524201;
    goto L_bb_141;
L_bb_147:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5541202 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_148;
L_bb_148:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7254U);
    call5554203 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7254U));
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
                ld5588826 = frame0.var_m8;
                goto seh_cleanup927;
seh_cleanup927:
                frame0.var_m8 = (ld5588826 + 1);
                EBP_51_0205 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5588_normal204 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_153_normal;
L_bb_153_normal:
        frame0.var_m8 = (ld5588_normal204 + 1);
        EBP_51_0205 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_154;
L_bb_154:
        sub5597206 = (EBP_51_0205 + -116) - 4;
        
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
    ld5615207 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0205 + 0x6C))));
    if (((unsigned)ld5615207 == 3)) {
        goto L_bb_158;
    } else {
        goto L_bb_156;
    }
L_bb_156:
    *(uint32_t *)((void*)sub5597206) = ld5615207;
    *(uint32_t *)((void*)(sub5597206 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5629208 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_159;
L_bb_158:
    *(uint32_t *)((void*)sub5597206) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5655209 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_159;
L_bb_159:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7264U);
    call5668210 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7264U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0205 + 0x6C)))) = 0;
    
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
                *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_51_0205 + 0x6C))) = 1;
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
        ld5787_normal212 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5787_normal212 + 1);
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
    ld5727213 = frame0.var_m8;
    if (((unsigned)ld5727213 == 4)) {
        goto L_bb_173;
    } else {
        goto L_bb_167;
    }
L_bb_167:
    *(uint32_t *)((char*)&frame0 + 36) = ld5727213;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5740214 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_174;
L_bb_169:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld5757215 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld5757215 + 1);
            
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
        ld5787_local_unwind216 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5787_local_unwind216 + 1);
        goto L_bb_170;
L_bb_170:
        ld5781217 = *((uint32_t volatile*)(&frame0.var_m8));
        neverd_seh_normal = 1;
        goto L_bb_165;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_173:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5811218 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_174;
L_bb_174:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7274U);
    call5824219 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7274U));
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
                ld5859827 = frame0.var_m8;
                goto seh_cleanup934;
seh_cleanup934:
                frame0.var_m8 = (ld5859827 + 1);
                EBP_57_0221 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5859_normal220 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_179_normal;
L_bb_179_normal:
        frame0.var_m8 = (ld5859_normal220 + 1);
        EBP_57_0221 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_180;
L_bb_180:
        add5867222 = EBP_57_0221 + -116;
        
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
    ld5882223 = *(uint32_t *)((void*)(EBP_57_0221 + 0x6C));
    goto L_bb_183;
L_bb_183:
    if (((unsigned)ld5882223 == 3)) {
        goto L_bb_186;
    } else {
        goto L_bb_184;
    }
L_bb_184:
    sub5889224 = add5867222 - 4;
    *(uint32_t *)((void*)sub5889224) = ld5882223;
    *(uint32_t *)((void*)(sub5889224 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5896225 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_187;
L_bb_186:
    *(uint32_t *)((void*)(add5867222 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5922226 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_187;
L_bb_187:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7284U);
    call5935227 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7284U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_188;
L_bb_188:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C))) = 1;
        add5956228 = EBP_57_0221 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 36) = add5956228;
        *(uint32_t*)((char*)&frame0 + 32) = -1073741819;
        sub_401240(-1073741819, add5956228);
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
    ld5994230 = *(uint32_t *)((void*)(EBP_57_0221 + 0x6C));
    goto L_bb_190;
L_bb_190:
    if (((unsigned)ld5994230 == 4)) {
        goto L_bb_193;
    } else {
        goto L_bb_191;
    }
L_bb_191:
    *(uint32_t *)((char*)&frame0 + 36) = ld5994230;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6007231 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_194;
L_bb_193:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6033232 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_194;
L_bb_194:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7294U);
    call6046233 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7294U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_195;
L_bb_195:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C))) = 1;
        add6067234 = EBP_57_0221 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 36) = add6067234;
        sub_401440(add6067234);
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
    ld6102236 = *(uint32_t *)((void*)(EBP_57_0221 + 0x6C));
    if (((unsigned)ld6102236 == 5)) {
        goto L_bb_198;
    } else {
        goto L_bb_196;
    }
L_bb_196:
    *(uint32_t *)((char*)&frame0 + 36) = ld6102236;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6115237 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_199;
L_bb_198:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6147238 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_199;
L_bb_199:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72A4U);
    call6160239 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72A4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C)))) = 0;
    add6175240 = EBP_57_0221 + -104;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = add6175240;
    call6193241 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6175240), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_200;
L_bb_200:
    if (((unsigned)call6193241 == 0)) {
        goto L_bb_796;
    } else {
        goto L_bb_201;
    }
L_bb_201:
    add6217242 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C)))) = add6217242;
    if (((unsigned)add6217242 == 2)) {
        goto L_bb_203;
    } else {
        goto L_bb_202;
    }
L_bb_202:
    *(uint32_t *)((char*)&frame0 + 36) = add6217242;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6236243 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_204;
L_bb_203:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6249244 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_204;
L_bb_204:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72B4U);
    call6262245 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72B4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C)))) = 0;
    add6277246 = EBP_57_0221 + -104;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = add6277246;
    call6295247 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6277246), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_205;
L_bb_205:
    if (((unsigned)call6295247 == 0)) {
        goto L_bb_797;
    } else {
        goto L_bb_206;
    }
L_bb_206:
    add6319248 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C)))) = add6319248;
    if (((unsigned)add6319248 == 3)) {
        goto L_bb_208;
    } else {
        goto L_bb_207;
    }
L_bb_207:
    *(uint32_t *)((char*)&frame0 + 36) = add6319248;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6338249 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_209;
L_bb_208:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6351250 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_209;
L_bb_209:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72C4U);
    call6364251 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72C4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_seh_after_wait;
L_seh_after_wait:
    neverd_seh_normal = 0;
    __try {
        add6381252 = EBP_57_0221 + -104;
        *(uint32_t*)((char*)&frame0 + 36) = 0x1D;
        *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(void*)_seh_longjmp_unwind;
        frame0.var_mF4 = 2;
        frame0.var_mF8 = add6381252;
        __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6381252), 2, (uint32_t)(void*)_seh_longjmp_unwind, 0x1D);
        goto L_bb_210;
L_bb_210:
        ld6415254 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C))) = (ld6415254 + 1);
        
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
            add6472802 = frame0.var_m8 + 1;
            frame0.var_m8 += 1;
            if (((unsigned)add6472802 == 2)) {
                goto seh_cleanup941;
            } else {
                goto seh_cleanup942;
            }
seh_cleanup941:
            frame0.var_m8 = 3;
            *(uint32_t *)((char*)&frame0 + 36) = 1;
            *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
            __builtin_unreachable();
seh_cleanup942:
            goto seh_cleanup_done943;
seh_cleanup_done943:;
        }
    }
L_bb_212_normal:
    add6472_normal255 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    if (((unsigned)add6472_normal255 == 2)) {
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
    ld6436256 = *(uint32_t *)((void*)(EBP_57_0221 + 0x6C));
    if (((unsigned)ld6436256 == 5)) {
        goto L_bb_214;
    } else {
        goto L_bb_211;
    }
L_bb_211:
    *(uint32_t *)((char*)&frame0 + 36) = ld6436256;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6449257 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_215;
L_bb_214:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6488258 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_215;
L_bb_215:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72D4U);
    call6501259 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72D4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C)))) = 0;
    add6516260 = EBP_57_0221 + -104;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = add6516260;
    call6534261 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6516260), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_216;
L_bb_216:
    if (((unsigned)call6534261 == 0)) {
        goto L_bb_803;
    } else {
        goto L_bb_219;
    }
L_bb_218:
    add6558262 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_311_0264 = add6558262;
    goto L_bb_220;
L_bb_219:
    add6570263 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C)))) = add6570263;
    EAX_311_0264 = add6570263;
    goto L_bb_220;
L_bb_220:
    if (((unsigned)EAX_311_0264 == 3)) {
        goto L_bb_222;
    } else {
        goto L_bb_221;
    }
L_bb_221:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_311_0264;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6590265 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_223;
L_bb_222:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6603266 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_223;
L_bb_223:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72E4U);
    call6616267 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72E4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call6648268 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_224;
L_bb_224:
    if (((unsigned)call6648268 != 0)) {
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
                    ld6667269 = *((uint32_t volatile*)(&frame0.var_m8));
                    frame0.var_m8 = (ld6667269 + 1);
                    *(uint32_t*)((char*)&frame0 + 36) = call6648268;
                    *(uint32_t*)((char*)&frame0 + 32) = call6648268;
                    frame0.var_mF4 = call6648268;
                    frame0.var_mF8 = -1073741675;
                    ld6695270 = *((uint32_t volatile*)(&frame0.var_mF4));
                    ld6700271 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
                    ld6705272 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
                    RaiseException(-1073741675, ld6695270, ld6700271, (const uintptr_t *)(uintptr_t)(ld6705272));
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
                ld6750_normal274 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld6750_normal274 + 1);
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
                    ld13056855 = frame0.var_m8;
                    frame0.var_m8 = (ld13056855 + 1);
                    *(uint32_t *)((char*)&frame0 + 36) = 1;
                    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_808_normal:
            neverd_seh_normal = 0;
            ld13056_normal275 = *((uint32_t volatile*)(&frame0.var_m8));
            goto L_bb_809_normal;
L_bb_809_normal:
            frame0.var_m8 = (ld13056_normal275 + 1);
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
    add6777276 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_330_0278 = add6777276;
    goto L_bb_238;
L_bb_237:
    add6789277 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_330_0278 = add6789277;
    goto L_bb_238;
L_bb_238:
    if (((unsigned)EAX_330_0278 == 5)) {
        goto L_bb_240;
    } else {
        goto L_bb_239;
    }
L_bb_239:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_330_0278;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6809279 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_241;
L_bb_240:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6822280 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_241;
L_bb_241:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72F4U);
    call6835281 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72F4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call6867282 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_242;
L_bb_242:
    if (((unsigned)call6867282 == 0)) {
        goto L_bb_810;
    } else {
        goto L_bb_247;
    }
L_bb_246:
    add6917283 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_349_0285 = add6917283;
    goto L_bb_248;
L_bb_247:
    add6929284 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_349_0285 = add6929284;
    goto L_bb_248;
L_bb_248:
    if (((unsigned)EAX_349_0285 == 7)) {
        goto L_bb_250;
    } else {
        goto L_bb_249;
    }
L_bb_249:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_349_0285;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6949286 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_251;
L_bb_250:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6962287 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_251;
L_bb_251:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7304U);
    call6975288 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7304U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call7007289 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_252;
L_bb_252:
    if (((unsigned)call7007289 == 0)) {
        goto L_bb_814;
    } else {
        goto L_bb_257;
    }
L_bb_256:
    add7057290 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_365_0292 = add7057290;
    goto L_bb_258;
L_bb_257:
    add7069291 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_365_0292 = add7069291;
    goto L_bb_258;
L_bb_258:
    if (((unsigned)EAX_365_0292 == 8)) {
        goto L_bb_260;
    } else {
        goto L_bb_259;
    }
L_bb_259:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_365_0292;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7089293 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_261;
L_bb_260:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7102294 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_261;
L_bb_261:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7314U);
    call7115295 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7314U));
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
            ld7135296 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld7135296 + 1);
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
        ld7201298 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7201298 + 2);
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
    ld7214299 = frame0.var_m8;
    EAX_383_0301 = ld7214299;
    goto L_bb_271;
L_bb_270:
    add7221300 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_383_0301 = add7221300;
    goto L_bb_271;
L_bb_271:
    if (((unsigned)EAX_383_0301 == 0x37)) {
        goto L_bb_273;
    } else {
        goto L_bb_272;
    }
L_bb_272:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_383_0301;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7241302 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_274;
L_bb_273:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7254303 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_274;
L_bb_274:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7324U);
    call7267304 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7324U));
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
    ld7319306 = frame0.var_m8;
    EAX_397_0308 = ld7319306;
    goto L_bb_279;
L_bb_278:
    add7352307 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_397_0308 = add7352307;
    goto L_bb_279;
L_bb_279:
    if (((unsigned)EAX_397_0308 == 2)) {
        goto L_bb_281;
    } else {
        goto L_bb_280;
    }
L_bb_280:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_397_0308;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7372309 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_282;
L_bb_281:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7385310 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_282;
L_bb_282:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U);
    call7398311 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call7411312 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7350U);
    call7424313 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7350U));
    frame0.var_m8 = 0;
    BL_1_0_low314 = 0;
    EDX_192_0315 = 0;
    ECX_205_0316 = 0;
    EAX_405_0317 = 0;
    goto L_bb_283;
L_bb_283:
    frame0.var_mC = ECX_205_0316;
    if ((10 <= (unsigned)EDX_192_0315)) {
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
        if (BL_1_0_low314) {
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
    ld7452318 = frame0.var_m8;
    ECX_223_0325 = ECX_205_0316;
    EAX_432_0326 = ld7452318;
    goto L_bb_293;
L_bb_288:
    __try {
        add7453319 = EAX_405_0317 + 1;
        frame0.var_m8 = add7453319;
        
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
    ld7464320 = frame0.var_m8;
    goto L_bb_291;
L_bb_291:
    ld7471321 = frame0.var_mC;
    ECX_222_0322 = ld7471321;
    EAX_430_0323 = (ld7464320 + 0x28);
    goto L_bb_292;
L_seh_try_end_46_2:
    __try {
        ECX_222_0322 = ECX_205_0316;
        EAX_430_0323 = add7453319;
        goto L_bb_292;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_290;
    }
L_bb_292:
    add7474324 = EAX_430_0323 + 2;
    frame0.var_m8 = add7474324;
    ECX_223_0325 = ECX_222_0322;
    EAX_432_0326 = add7474324;
    goto L_bb_293;
L_bb_293:
    add7479327 = ECX_223_0325 + 1;
    BL_1_0_low314 = ((uint8_t)(add7479327) & 0x1);
    EDX_192_0315 = add7479327;
    ECX_205_0316 = add7479327;
    EAX_405_0317 = EAX_432_0326;
    goto L_bb_283;
L_bb_294:
    if (((unsigned)EAX_405_0317 == 0xF)) {
        goto L_bb_296;
    } else {
        goto L_bb_295;
    }
L_bb_295:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_405_0317;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7497328 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_297;
L_bb_296:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7510329 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_297;
L_bb_297:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7360U);
    call7523330 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7360U));
    frame0.var_m8 = 0;
    DL_198_0_low331 = 0;
    ECX_211_0332 = 0;
    ESI_30_0333 = 0;
    EAX_413_0334 = 0;
    goto L_bb_298;
L_bb_298:
    frame0.var_mC = ESI_30_0333;
    if ((10 <= (unsigned)ECX_211_0332)) {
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
        if (DL_198_0_low331) {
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
    ld7566335 = frame0.var_m8;
    EAX_421_0337 = ld7566335;
    goto L_bb_305;
L_bb_303:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (EAX_413_0334 + 1);
        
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
    add7594336 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_421_0337 = add7594336;
    goto L_bb_305;
L_bb_305:
    add7601338 = ESI_30_0333 + 1;
    DL_198_0_low331 = ((uint8_t)(add7601338) & 0x1);
    ECX_211_0332 = add7601338;
    ESI_30_0333 = add7601338;
    EAX_413_0334 = EAX_421_0337;
    goto L_bb_298;
L_bb_307:
    if (((unsigned)EAX_413_0334 == 0x28)) {
        goto L_bb_309;
    } else {
        goto L_bb_308;
    }
L_bb_308:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_413_0334;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7638339 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_310;
L_bb_309:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7651340 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_310;
L_bb_310:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7370U);
    call7664341 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7370U));
    frame0.var_m8 = 0;
    CL_215_0_low342 = 0;
    EDX_211_0343 = 0;
    ECX_225_0344 = 0;
    EAX_435_0345 = 0;
    goto L_bb_311;
L_bb_311:
    frame0.var_mC = ECX_225_0344;
    if ((10 <= (unsigned)EDX_211_0343)) {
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
            if (CL_215_0_low342) {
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
    ld7694346 = frame0.var_m8;
    ECX_251_0359 = ECX_225_0344;
    EAX_466_0360 = ld7694346;
    goto L_bb_326;
L_bb_317:
    __try {
        __try {
            add7695347 = EAX_435_0345 + 1;
            frame0.var_m8 = add7695347;
            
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
        ld7706348 = *((uint32_t volatile*)(&frame0.var_m8));
        add7707349 = ld7706348 + 10;
        frame0.var_m8 = add7707349;
        goto L_bb_320;
L_bb_320:
        ld7718350 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_248_0351 = ld7718350;
        EAX_459_0352 = add7707349;
        goto L_bb_321;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_seh_try_end_49_2:
    __try {
        __try {
            ECX_248_0351 = ECX_225_0344;
            EAX_459_0352 = add7695347;
            goto L_bb_321;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_319;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_321:
    __try {
        add7722353 = EAX_459_0352 + 2;
        frame0.var_m8 = add7722353;
        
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
    ld7732354 = frame0.var_m8;
    goto L_bb_324;
L_bb_324:
    ld7739355 = frame0.var_mC;
    ECX_250_0356 = ld7739355;
    EAX_464_0357 = (ld7732354 + 0x14);
    goto L_bb_325;
L_seh_try_end_48_3:
    __try {
        ECX_250_0356 = ECX_248_0351;
        EAX_464_0357 = add7722353;
        goto L_bb_325;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_323;
    }
L_bb_325:
    add7742358 = EAX_464_0357 + 3;
    frame0.var_m8 = add7742358;
    ECX_251_0359 = ECX_250_0356;
    EAX_466_0360 = add7742358;
    goto L_bb_326;
L_bb_326:
    add7747361 = ECX_251_0359 + 1;
    CL_215_0_low342 = ((uint8_t)(add7747361) & 0x1);
    EDX_211_0343 = add7747361;
    ECX_225_0344 = add7747361;
    EAX_435_0345 = EAX_466_0360;
    goto L_bb_311;
L_bb_327:
    if (((unsigned)EAX_435_0345 == 0x1E)) {
        goto L_bb_329;
    } else {
        goto L_bb_328;
    }
L_bb_328:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_435_0345;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7763362 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_330;
L_bb_329:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7776363 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_330;
L_bb_330:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7380U);
    call7789364 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7380U));
    frame0.var_m8 = 0;
    frame0.var_mC = 0;
    DL_217_0_low365 = 0;
    ECX_231_0366 = 0;
    EAX_443_0367 = 0;
    goto L_bb_331;
L_bb_331:
    if ((10 <= (unsigned)EAX_443_0367)) {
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
            if (DL_217_0_low365) {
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
        ld7913_local_unwind368 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7913_local_unwind368 + 2);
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
    ld7830369 = frame0.var_m8;
    ECX_241_0373 = ld7830369;
    goto L_bb_340;
L_bb_337:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (ECX_231_0366 + 1);
            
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
        ld7913_normal370 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7913_normal370 + 2);
        goto L_bb_338_finally_after;
L_bb_338_finally_after:
        ld7860371 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7860371 + 3);
        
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
    add7886372 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    ECX_241_0373 = add7886372;
    goto L_bb_340;
L_bb_340:
    add7899374 = frame0.var_mC + 1;
    frame0.var_mC += 1;
    DL_217_0_low365 = ((uint8_t)(add7899374) & 0x1);
    ECX_231_0366 = ECX_241_0373;
    EAX_443_0367 = add7899374;
    goto L_bb_331;
L_bb_343:
    if (((unsigned)ECX_231_0366 == 0x69)) {
        goto L_bb_345;
    } else {
        goto L_bb_344;
    }
L_bb_344:
    *(uint32_t *)((char*)&frame0 + 36) = ECX_231_0366;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7948375 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_346;
L_bb_345:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7961376 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_346;
L_bb_346:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7390U);
    call7974377 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7390U));
    BL_10_0_low378 = 0;
    EDX_232_0379 = 0;
    ECX_257_0380 = 0;
    EAX_469_0381 = 0;
    goto L_bb_347;
L_bb_347:
    frame0.var_mC = ECX_257_0380;
    frame0.var_m8 = EAX_469_0381;
    if ((10 <= (unsigned)EDX_232_0379)) {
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
        if (BL_10_0_low378) {
            goto L_bb_351;
        } else {
            goto L_bb_350;
        }
L_bb_350:
        frame0.var_m8 = (EAX_469_0381 + 1);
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
            ld8028803 = frame0.var_m8;
            ld8034804 = frame0.var_mC;
            goto seh_cleanup953;
seh_cleanup953:
            EAX_479_0384 = (ld8028803 + 2);
            t57_200_0385 = ld8034804;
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
    ld8028_normal382 = frame0.var_m8;
    ld8034_normal383 = frame0.var_mC;
    goto L_bb_354_normal;
L_bb_354_normal:
    EAX_479_0384 = (ld8028_normal382 + 2);
    t57_200_0385 = ld8034_normal383;
    goto L_bb_355;
L_bb_355:
    add8038386 = t57_200_0385 + 1;
    BL_10_0_low378 = ((uint8_t)(add8038386) & 0x1);
    EDX_232_0379 = add8038386;
    ECX_257_0380 = add8038386;
    EAX_469_0381 = EAX_479_0384;
    goto L_bb_347;
L_bb_356:
    if (((unsigned)EAX_469_0381 == 0x19)) {
        goto L_bb_358;
    } else {
        goto L_bb_357;
    }
L_bb_357:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_469_0381;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8056387 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_359;
L_bb_358:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8069388 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_359;
L_bb_359:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A0U);
    call8082389 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A0U));
    frame0.var_m8 = 0;
    frame0.var_mC = 0;
    DL_240_0_low390 = 0;
    ECX_266_0391 = 0;
    EAX_480_0392 = 0;
    goto L_bb_360;
L_bb_360:
    if ((10 <= (unsigned)EAX_480_0392)) {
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
            if (DL_240_0_low390) {
                goto L_bb_365;
            } else {
                goto L_bb_364;
            }
L_bb_364:
            frame0.var_m8 = (ECX_266_0391 + 1);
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
                ld8131828 = frame0.var_m8;
                goto seh_cleanup957;
seh_cleanup957:
                frame0.var_m8 = (ld8131828 + 2);
                EBP_100_0394 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld8131_normal393 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_368_normal;
L_bb_368_normal:
        frame0.var_m8 = (ld8131_normal393 + 2);
        EBP_100_0394 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8160395 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0394 + 0x6C))));
    goto L_bb_372;
L_bb_372:
    add8181396 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0394 + 0x68))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0394 + 0x68)))) = add8181396;
    DL_240_0_low390 = ((uint8_t)(add8181396) & 0x1);
    ECX_266_0391 = ld8160395;
    EAX_480_0392 = add8181396;
    goto L_bb_360;
L_bb_373:
    if (((unsigned)ECX_266_0391 == 0x4B)) {
        goto L_bb_375;
    } else {
        goto L_bb_374;
    }
L_bb_374:
    *(uint32_t *)((char*)&frame0 + 36) = ECX_266_0391;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8202397 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_376;
L_bb_375:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8215398 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_376;
L_bb_376:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B0U);
    call8228399 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B0U));
    frame0.var_mC = 0;
    DL_249_0_low400 = 0;
    ECX_281_0401 = 0;
    EAX_492_0402 = 0;
    goto L_bb_377;
L_bb_377:
    frame0.var_m8 = ECX_281_0401;
    if ((10 <= (unsigned)EAX_492_0402)) {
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
            if (DL_249_0_low400) {
                goto L_bb_382;
            } else {
                goto L_bb_381;
            }
L_bb_381:
            frame0.var_m8 = (ECX_281_0401 + 1);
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
        ld8304_normal403 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8304_normal403 + 2);
        goto L_bb_383_finally_after;
L_bb_383_finally_after:
        ld8278404 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8278404 + 4);
        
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
            ld8317805 = frame0.var_m8;
            goto seh_cleanup963;
seh_cleanup963:
            ECX_296_0406 = (ld8317805 + 5);
            EBP_104_0407 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8317_normal405 = frame0.var_m8;
    goto L_bb_387_normal;
L_bb_387_normal:
    ECX_296_0406 = (ld8317_normal405 + 5);
    EBP_104_0407 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_388;
L_bb_388:
    add8326408 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_104_0407 + 0x68))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_104_0407 + 0x68)))) = add8326408;
    DL_249_0_low400 = ((uint8_t)(add8326408) & 0x1);
    ECX_281_0401 = ECX_296_0406;
    EAX_492_0402 = add8326408;
    goto L_bb_377;
L_bb_389:
    if (((unsigned)ECX_281_0401 == 0x73)) {
        goto L_bb_391;
    } else {
        goto L_bb_390;
    }
L_bb_390:
    *(uint32_t *)((char*)&frame0 + 36) = ECX_281_0401;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8347409 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_392;
L_bb_391:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8360410 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_392;
L_bb_392:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C0U);
    call8373411 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C0U));
    BL_15_0_low412 = 0;
    EDX_258_0413 = 0;
    ECX_297_0414 = 0;
    ESI_43_0415 = 0;
    EAX_503_0416 = 0;
    goto L_bb_393;
L_bb_393:
    frame0.var_mC = ECX_297_0414;
    frame0.var_m8 = EAX_503_0416;
    if ((10 <= (unsigned)EDX_258_0413)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(BL_15_0_low412) & 0x1))) == (uint8_t)(0))) {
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
    ld8406417 = frame0.var_m8;
    EAX_506_0418 = ld8406417;
    goto L_bb_398;
L_bb_393_phi_bb_398:
    EAX_506_0418 = EAX_503_0416;
    goto L_bb_398;
L_bb_398:
    if (((unsigned)EAX_506_0418 == 3)) {
        goto L_bb_405;
    } else {
        goto L_bb_399;
    }
L_bb_399:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_506_0418;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8419419 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_406;
L_bb_400:
    __try {
        add8429420 = ESI_43_0415 + 1;
        frame0.var_m8 = add8429420;
        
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
    ld8442421 = frame0.var_m8;
    goto L_bb_403;
L_bb_403:
    ld8449422 = frame0.var_mC;
    ECX_315_0423 = ld8449422;
    EAX_529_0424 = (ld8442421 + 0x28);
    goto L_bb_404;
L_seh_try_end_57_2:
    __try {
        ECX_315_0423 = ECX_297_0414;
        EAX_529_0424 = add8429420;
        goto L_bb_404;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_402;
    }
L_bb_404:
    add8451425 = EAX_529_0424 + 2;
    add8452426 = ECX_315_0423 + 1;
    BL_15_0_low412 = ((uint8_t)(add8452426) & 0x1);
    EDX_258_0413 = add8452426;
    ECX_297_0414 = add8452426;
    ESI_43_0415 = add8451425;
    EAX_503_0416 = add8451425;
    goto L_bb_393;
L_bb_405:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8460427 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_406;
L_bb_406:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D0U);
    call8473428 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D0U));
    BL_17_0_low429 = 0;
    EDX_264_0430 = 0;
    ECX_303_0431 = 0;
    ESI_45_0432 = 0;
    EAX_512_0433 = 0;
    goto L_bb_407;
L_bb_407:
    frame0.var_mC = ECX_303_0431;
    frame0.var_m8 = EAX_512_0433;
    if ((10 <= (unsigned)EDX_264_0430)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(BL_17_0_low429) & 0x1))) == (uint8_t)(0))) {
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
    ld8521434 = frame0.var_m8;
    EAX_520_0435 = ld8521434;
    goto L_bb_412;
L_bb_407_phi_bb_412:
    EAX_520_0435 = EAX_512_0433;
    goto L_bb_412;
L_bb_412:
    if (((unsigned)EAX_520_0435 == 8)) {
        goto L_bb_417;
    } else {
        goto L_bb_413;
    }
L_bb_413:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_520_0435;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8535436 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_418;
L_bb_414:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (ESI_45_0432 + 1);
        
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
    add8579437 = frame0.var_m8 + 3;
    add8580438 = frame0.var_mC + 1;
    BL_17_0_low429 = ((uint8_t)(add8580438) & 0x1);
    EDX_264_0430 = add8580438;
    ECX_303_0431 = add8580438;
    ESI_45_0432 = add8579437;
    EAX_512_0433 = add8579437;
    goto L_bb_407;
L_bb_417:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8607439 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_418;
L_bb_418:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E0U);
    call8620440 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E0U));
    CL_290_0_low441 = 0;
    EDX_276_0442 = 0;
    ECX_318_0443 = 0;
    EAX_533_0444 = 0;
    goto L_bb_419;
L_bb_419:
    frame0.var_mC = ECX_318_0443;
    frame0.var_m8 = EAX_533_0444;
    if ((10 <= (unsigned)EDX_276_0442)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(CL_290_0_low441) & 0x1))) == (uint8_t)(0))) {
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
    ld8653445 = frame0.var_m8;
    EAX_536_0446 = ld8653445;
    goto L_bb_425;
L_bb_419_phi_bb_425:
    EAX_536_0446 = EAX_533_0444;
    goto L_bb_425;
L_bb_425:
    if (((unsigned)EAX_536_0446 == 6)) {
        goto L_bb_436;
    } else {
        goto L_bb_426;
    }
L_bb_426:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_536_0446;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8666447 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_437;
L_bb_427:
    __try {
        __try {
            add8677448 = EAX_533_0444 + 1;
            frame0.var_m8 = add8677448;
            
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
        ld8688449 = *((uint32_t volatile*)(&frame0.var_m8));
        add8689450 = ld8688449 + 10;
        frame0.var_m8 = add8689450;
        goto L_bb_430;
L_bb_430:
        ld8700451 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_341_0452 = ld8700451;
        EAX_559_0453 = add8689450;
        goto L_bb_431;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_seh_try_end_60_2:
    __try {
        __try {
            ECX_341_0452 = ECX_318_0443;
            EAX_559_0453 = add8677448;
            goto L_bb_431;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_429;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_431:
    __try {
        add8704454 = EAX_559_0453 + 2;
        frame0.var_m8 = add8704454;
        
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
    ld8714455 = frame0.var_m8;
    goto L_bb_434;
L_bb_434:
    ld8721456 = frame0.var_mC;
    ECX_343_0457 = ld8721456;
    EAX_564_0458 = (ld8714455 + 0x14);
    goto L_bb_435;
L_seh_try_end_59_3:
    __try {
        ECX_343_0457 = ECX_341_0452;
        EAX_564_0458 = add8704454;
        goto L_bb_435;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_433;
    }
L_bb_435:
    add8724459 = ECX_343_0457 + 1;
    CL_290_0_low441 = ((uint8_t)(add8724459) & 0x1);
    EDX_276_0442 = add8724459;
    ECX_318_0443 = add8724459;
    EAX_533_0444 = (EAX_564_0458 + 3);
    goto L_bb_419;
L_bb_436:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8730460 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_437;
L_bb_437:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F0U);
    call8743461 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F0U));
    frame0.var_mC = 0;
    DL_282_0_low462 = 0;
    ECX_324_0463 = 0;
    ESI_51_0464 = 0;
    EAX_542_0465 = 0;
    goto L_bb_438;
L_bb_438:
    frame0.var_m8 = ECX_324_0463;
    if ((10 <= (unsigned)EAX_542_0465)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_282_0_low462) & 0x1))) == (uint8_t)(0))) {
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
        ld8887_local_unwind466 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8887_local_unwind466 + 2);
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
    ld8789467 = frame0.var_m8;
    ECX_334_0468 = ld8789467;
    goto L_bb_444;
L_bb_438_phi_bb_444:
    ECX_334_0468 = ECX_324_0463;
    goto L_bb_444;
L_bb_444:
    if (((unsigned)ECX_334_0468 == 0x15)) {
        goto L_bb_451;
    } else {
        goto L_bb_445;
    }
L_bb_445:
    *(uint32_t *)((char*)&frame0 + 36) = ECX_334_0468;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8803469 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_452;
L_bb_446:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (ESI_51_0464 + 1);
            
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
        ld8887_normal470 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8887_normal470 + 2);
        goto L_bb_447_finally_after;
L_bb_447_finally_after:
        ld8841471 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8841471 + 3);
        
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
    add8866472 = frame0.var_m8 + 5;
    add8873473 = frame0.var_mC + 1;
    frame0.var_mC += 1;
    DL_282_0_low462 = ((uint8_t)(add8873473) & 0x1);
    ECX_324_0463 = add8866472;
    ESI_51_0464 = add8866472;
    EAX_542_0465 = add8873473;
    goto L_bb_438;
L_bb_451:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8912474 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_452;
L_bb_452:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7400U);
    call8925475 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7400U));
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
            ld8960806 = frame0.var_m8;
            goto seh_cleanup970;
seh_cleanup970:
            add8961807 = ld8960806 + 2;
            frame0.var_m8 = add8961807;
            EAX_569_0478 = add8961807;
            EBP_116_0479 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8960_normal476 = frame0.var_m8;
    goto L_bb_456_normal;
L_bb_456_normal:
    add8961_normal477 = ld8960_normal476 + 2;
    frame0.var_m8 = add8961_normal477;
    EAX_569_0478 = add8961_normal477;
    EBP_116_0479 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_457;
L_bb_457:
    add8968480 = EBP_116_0479 + -116;
    if (((unsigned)EAX_569_0478 == 2)) {
        goto L_bb_459;
    } else {
        goto L_bb_458;
    }
L_bb_458:
    sub8975481 = add8968480 - 4;
    *(uint32_t *)((void*)sub8975481) = EAX_569_0478;
    *(uint32_t *)((void*)(sub8975481 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8982482 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_460;
L_bb_459:
    *(uint32_t *)((void*)(add8968480 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8995483 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_460;
L_bb_460:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7410U);
    call9008484 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7410U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_116_0479 + 0x6C)))) = 0;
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
                ld9045829 = frame0.var_m8;
                goto seh_cleanup974;
seh_cleanup974:
                frame0.var_m8 = (ld9045829 + 2);
                EBP_117_0486 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld9045_normal485 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_468_normal;
L_bb_468_normal:
        frame0.var_m8 = (ld9045_normal485 + 2);
        EBP_117_0486 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9073487 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_117_0486 + 0x6C))));
    goto L_bb_471;
L_bb_471:
    if (((unsigned)ld9073487 == 7)) {
        goto L_bb_474;
    } else {
        goto L_bb_472;
    }
L_bb_472:
    *(uint32_t *)((char*)&frame0 + 36) = ld9073487;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9088488 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_475;
L_bb_474:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9114489 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_475;
L_bb_475:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7420U);
    call9127490 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7420U));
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
        ld9182_normal491 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9182_normal491 + 2);
        goto L_bb_478_finally_after;
L_bb_478_finally_after:
        ld9160492 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9160492 + 4);
        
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
            ld9195808 = frame0.var_m8;
            goto seh_cleanup980;
seh_cleanup980:
            add9196809 = ld9195808 + 5;
            frame0.var_m8 = add9196809;
            EAX_592_0495 = add9196809;
            EBP_121_0496 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9195_normal493 = frame0.var_m8;
    goto L_bb_482_normal;
L_bb_482_normal:
    add9196_normal494 = ld9195_normal493 + 5;
    frame0.var_m8 = add9196_normal494;
    EAX_592_0495 = add9196_normal494;
    EBP_121_0496 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_483;
L_bb_483:
    add9203497 = EBP_121_0496 + -116;
    if (((unsigned)EAX_592_0495 == 0xB)) {
        goto L_bb_485;
    } else {
        goto L_bb_484;
    }
L_bb_484:
    sub9210498 = add9203497 - 4;
    *(uint32_t *)((void*)sub9210498) = EAX_592_0495;
    *(uint32_t *)((void*)(sub9210498 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9217499 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_486;
L_bb_485:
    *(uint32_t *)((void*)(add9203497 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9230500 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_486;
L_bb_486:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7430U);
    call9243501 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7430U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0496 + 0x6C)))) = 0;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0496 + 0x68)))) = 1;
    ld9268502 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0496 + 100))));
    if (((unsigned)ld9268502 == 0)) {
        goto L_bb_496;
    } else {
        goto L_bb_487;
    }
L_bb_487:
    if (((unsigned)ld9268502 != 1)) {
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
    ld9285503 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0496 + 0x6C))));
    EAX_603_0506 = ld9285503;
    goto L_bb_494;
L_bb_492:
    ld9291504 = frame0.var_m8;
    goto L_bb_493;
L_bb_493:
    add9292505 = ld9291504 + 0x2A;
    frame0.var_m8 = add9292505;
    EAX_603_0506 = add9292505;
    goto L_bb_494;
L_bb_487_phi_bb_494:
    EAX_603_0506 = 0;
    goto L_bb_494;
L_bb_494:
    if (((unsigned)EAX_603_0506 != 0)) {
        goto L_bb_494_phi_bb_497;
    } else {
        goto L_bb_495;
    }
L_bb_495:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9303507 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_498;
L_bb_496:
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0496 + 0x6C)))) = 100;
    EAX_605_0508 = 100;
    goto L_bb_497;
L_bb_494_phi_bb_497:
    EAX_605_0508 = EAX_603_0506;
    goto L_bb_497;
L_bb_497:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_605_0508;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9324509 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_498;
L_bb_498:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7440U);
    call9338510 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7440U));
    frame0.var_m8 = 0;
    ld9358511 = frame0.var_m10;
    if (((unsigned)ld9358511 == 0)) {
        goto L_bb_506;
    } else {
        goto L_bb_499;
    }
L_bb_499:
    if (((unsigned)ld9358511 != 1)) {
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
    ld9387512 = frame0.var_m8;
    EAX_613_0513 = ld9387512;
    goto L_bb_504;
L_bb_499_phi_bb_504:
    EAX_613_0513 = 0;
    goto L_bb_504;
L_bb_504:
    if (((unsigned)EAX_613_0513 != 2)) {
        goto L_bb_504_phi_bb_507;
    } else {
        goto L_bb_505;
    }
L_bb_505:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9406514 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_508;
L_bb_506:
    frame0.var_m8 = 100;
    EAX_616_0515 = 100;
    goto L_bb_507;
L_bb_504_phi_bb_507:
    EAX_616_0515 = EAX_613_0513;
    goto L_bb_507;
L_bb_507:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_616_0515;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9427516 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_508;
L_bb_508:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7450U);
    call9440517 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7450U));
    frame0.var_m8 = 0;
    ld9461518 = frame0.var_m10;
    if (((unsigned)ld9461518 == 0)) {
        goto L_bb_523;
    } else {
        goto L_bb_509;
    }
L_bb_509:
    if (((unsigned)ld9461518 != 1)) {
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
    ld9478519 = frame0.var_m8;
    EAX_634_0526 = ld9478519;
    goto L_bb_521;
L_bb_515:
    __try {
        ld9486520 = *((uint32_t volatile*)(&frame0.var_m8));
        add9487521 = ld9486520 + 10;
        frame0.var_m8 = add9487521;
        goto L_bb_516;
L_bb_516:
        add9494522 = add9487521 + 2;
        frame0.var_m8 = add9494522;
        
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
    ld9505523 = frame0.var_m8;
    EAX_632_0524 = (ld9505523 + 0x14);
    goto L_bb_520;
L_seh_try_end_70_3:
    __try {
        EAX_632_0524 = add9494522;
        goto L_bb_520;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_518;
    }
L_bb_520:
    add9508525 = EAX_632_0524 + 3;
    frame0.var_m8 = add9508525;
    EAX_634_0526 = add9508525;
    goto L_bb_521;
L_bb_509_phi_bb_521:
    EAX_634_0526 = 0;
    goto L_bb_521;
L_bb_521:
    if (((unsigned)EAX_634_0526 != 0)) {
        goto L_bb_521_phi_bb_524;
    } else {
        goto L_bb_522;
    }
L_bb_522:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9518527 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_525;
L_bb_523:
    frame0.var_m8 = 100;
    EAX_636_0528 = 100;
    goto L_bb_524;
L_bb_521_phi_bb_524:
    EAX_636_0528 = EAX_634_0526;
    goto L_bb_524;
L_bb_524:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_636_0528;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9539529 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_525;
L_bb_525:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7460U);
    call9553530 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7460U));
    frame0.var_m8 = 0;
    ld9573531 = frame0.var_m10;
    if (((unsigned)ld9573531 == 0)) {
        goto L_bb_535;
    } else {
        goto L_bb_526;
    }
L_bb_526:
    if (((unsigned)ld9573531 != 1)) {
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
        ld9608_local_unwind532 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9608_local_unwind532 + 2);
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
    ld9602533 = frame0.var_m8;
    EAX_644_0534 = ld9602533;
    goto L_bb_532;
L_bb_526_phi_bb_532:
    EAX_644_0534 = 0;
    goto L_bb_532;
L_bb_532:
    if (((unsigned)EAX_644_0534 != 6)) {
        goto L_bb_532_phi_bb_536;
    } else {
        goto L_bb_533;
    }
L_bb_533:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9621535 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_537;
L_bb_535:
    frame0.var_m8 = 100;
    EAX_647_0536 = 100;
    goto L_bb_536;
L_bb_532_phi_bb_536:
    EAX_647_0536 = EAX_644_0534;
    goto L_bb_536;
L_bb_536:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_647_0536;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9655537 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_537;
L_bb_537:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7470U);
    call9668538 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7470U));
    frame0.var_m8 = 0;
    ld9689539 = frame0.var_m10;
    if (((unsigned)ld9689539 == 0)) {
        goto L_bb_547;
    } else {
        goto L_bb_538;
    }
L_bb_538:
    if (((unsigned)ld9689539 != 1)) {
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
            ld9722810 = frame0.var_m8;
            goto seh_cleanup987;
seh_cleanup987:
            add9723811 = ld9722810 + 2;
            frame0.var_m8 = add9723811;
            EAX_660_0542 = add9723811;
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
    ld9722_normal540 = frame0.var_m8;
    goto L_bb_543_normal;
L_bb_543_normal:
    add9723_normal541 = ld9722_normal540 + 2;
    frame0.var_m8 = add9723_normal541;
    EAX_660_0542 = add9723_normal541;
    goto L_bb_544;
L_bb_544:
    EAX_661_0543 = EAX_660_0542;
    goto L_bb_545;
L_bb_538_phi_bb_545:
    EAX_661_0543 = 0;
    goto L_bb_545;
L_bb_545:
    if (((unsigned)EAX_661_0543 != 3)) {
        goto L_bb_545_phi_bb_548;
    } else {
        goto L_bb_546;
    }
L_bb_546:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9734544 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_549;
L_bb_547:
    frame0.var_m8 = 100;
    EAX_663_0545 = 100;
    goto L_bb_548;
L_bb_545_phi_bb_548:
    EAX_663_0545 = EAX_661_0543;
    goto L_bb_548;
L_bb_548:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_663_0545;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9755546 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_549;
L_bb_549:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7480U);
    call9769547 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7480U));
    frame0.var_m8 = 0;
    ld9789548 = frame0.var_m10;
    if (((unsigned)ld9789548 == 0)) {
        goto L_bb_562;
    } else {
        goto L_bb_550;
    }
L_bb_550:
    if (((unsigned)ld9789548 != 1)) {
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
                ld9822830 = frame0.var_m8;
                goto seh_cleanup991;
seh_cleanup991:
                frame0.var_m8 = (ld9822830 + 2);
                EBP_139_0550 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld9822_normal549 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_556_normal;
L_bb_556_normal:
        frame0.var_m8 = (ld9822_normal549 + 2);
        EBP_139_0550 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9848551 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_139_0550 + 0x6C))));
    EAX_678_0552 = ld9848551;
    goto L_bb_560;
L_bb_550_phi_bb_560:
    EAX_678_0552 = 0;
    goto L_bb_560;
L_bb_560:
    if (((unsigned)EAX_678_0552 != 8)) {
        goto L_bb_560_phi_bb_563;
    } else {
        goto L_bb_561;
    }
L_bb_561:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9867553 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_564;
L_bb_562:
    frame0.var_m8 = 100;
    EAX_680_0554 = 100;
    goto L_bb_563;
L_bb_560_phi_bb_563:
    EAX_680_0554 = EAX_678_0552;
    goto L_bb_563;
L_bb_563:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_680_0554;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9888555 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_564;
L_bb_564:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7490U);
    call9902556 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7490U));
    frame0.var_m8 = 0;
    ld9922557 = frame0.var_m10;
    if (((unsigned)ld9922557 == 0)) {
        goto L_bb_577;
    } else {
        goto L_bb_565;
    }
L_bb_565:
    if (((unsigned)ld9922557 != 1)) {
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
        ld9976_normal558 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9976_normal558 + 2);
        goto L_bb_569_finally_after;
L_bb_569_finally_after:
        ld9954559 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9954559 + 4);
        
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
            ld9989812 = frame0.var_m8;
            goto seh_cleanup997;
seh_cleanup997:
            add9990813 = ld9989812 + 5;
            frame0.var_m8 = add9990813;
            EAX_694_0562 = add9990813;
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
    ld9989_normal560 = frame0.var_m8;
    goto L_bb_573_normal;
L_bb_573_normal:
    add9990_normal561 = ld9989_normal560 + 5;
    frame0.var_m8 = add9990_normal561;
    EAX_694_0562 = add9990_normal561;
    goto L_bb_574;
L_bb_574:
    EAX_695_0563 = EAX_694_0562;
    goto L_bb_575;
L_bb_565_phi_bb_575:
    EAX_695_0563 = 0;
    goto L_bb_575;
L_bb_575:
    if (((unsigned)EAX_695_0563 != 0xC)) {
        goto L_bb_575_phi_bb_578;
    } else {
        goto L_bb_576;
    }
L_bb_576:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10001564 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_579;
L_bb_577:
    frame0.var_m8 = 100;
    EAX_697_0565 = 100;
    goto L_bb_578;
L_bb_575_phi_bb_578:
    EAX_697_0565 = EAX_695_0563;
    goto L_bb_578;
L_bb_578:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_697_0565;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10022566 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_579;
L_bb_579:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A0U);
    call10036567 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A0U));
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
        call1005713894568 = sub_401000(0);
        goto L_bb_580_seh_cont;
L_bb_580_seh_cont:
        frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1005713894568 != 0)) & 0x1))))) & 0x61) + 3);
        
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
seh_cleanup999:
            goto seh_cleanup1000;
seh_cleanup1000:
            ld10122814 = frame0.var_m8;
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
            frame0.var_m8 = (ld10122814 + 5);
            goto seh_cleanup1002;
seh_cleanup_done1004:;
        }
    }
L_bb_584_normal:
    ld10122_normal569 = frame0.var_m8;
    if (((unsigned)frame0.var_m30 != 0)) {
        goto L_bb_581_finally_after;
    } else {
        goto L_bb_585_normal;
    }
L_bb_585_normal:
    frame0.var_m8 = (ld10122_normal569 + 5);
    goto L_bb_581_finally_after;
L_bb_581_finally_after:
    ld10094570 = frame0.var_m8;
    goto L_bb_582;
L_bb_582:
    if (((unsigned)ld10094570 == 8)) {
        goto L_bb_587;
    } else {
        goto L_bb_583;
    }
L_bb_583:
    *(uint32_t *)((char*)&frame0 + 36) = ld10094570;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10107571 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_588;
L_bb_587:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10141572 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_588;
L_bb_588:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B0U);
    call10154573 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B0U));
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
        ECX_450_0574 = 0;
        EDI_15_0575 = 0;
        ESI_58_0576 = 0;
        EBX_39_0577 = 0;
        EAX_713_0578 = 0;
        neverd_seh_normal = 1;
        goto L_bb_590;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1006:
            goto seh_cleanup1007;
seh_cleanup1007:
            ld10282815 = frame0.var_m8;
            if (((unsigned)frame0.var_m34 != 0)) {
                goto seh_cleanup1008;
            } else {
                goto seh_cleanup1010;
            }
seh_cleanup1008:
            goto seh_cleanup1009;
seh_cleanup1009:
            goto seh_cleanup_done1011;
seh_cleanup1010:
            frame0.var_m8 = (ld10282815 + 5);
            goto seh_cleanup1009;
seh_cleanup_done1011:;
        }
    }
L_bb_590:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m20 = EAX_713_0578;
        if ((10 <= (unsigned)EAX_713_0578)) {
            goto L_bb_593;
        } else {
            goto L_bb_591;
        }
L_bb_591:
        *(uint32_t*)((char*)&frame0 + 36) = ECX_450_0574;
        call1019313895579 = sub_401000(ECX_450_0574);
        goto L_bb_591_seh_cont;
L_bb_591_seh_cont:
        if (((unsigned)call1019313895579 != (unsigned)EBX_39_0577)) {
            neverd_seh_normal = 1;
            goto L_bb_597;
        } else {
            goto L_bb_592;
        }
L_bb_592:
        frame0.var_m8 = (ESI_58_0576 + 3);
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
seh_cleanup1013:
            goto seh_cleanup1014;
seh_cleanup1014:
            ld10282815 = frame0.var_m8;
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
            frame0.var_m8 = (ld10282815 + 5);
            goto seh_cleanup1016;
seh_cleanup_done1018:;
        }
    }
L_bb_598_normal:
    ld10282_normal580 = frame0.var_m8;
    if (((unsigned)frame0.var_m34 != 0)) {
        goto L_bb_594_finally_after;
    } else {
        goto L_bb_599_normal;
    }
L_bb_599_normal:
    frame0.var_m8 = (ld10282_normal580 + 5);
    goto L_bb_594_finally_after;
L_bb_594_finally_after:
    ld10231581 = frame0.var_m8;
    goto L_bb_595;
L_bb_595:
    if (((unsigned)ld10231581 == 8)) {
        goto L_bb_601;
    } else {
        goto L_bb_596;
    }
L_bb_596:
    *(uint32_t *)((char*)&frame0 + 36) = ld10231581;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10244582 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_602;
L_bb_597:
    neverd_seh_normal = 0;
    __try {
        add10254583 = EDI_15_0575 + 100;
        frame0.var_m8 = add10254583;
        ld10267584 = *((uint32_t volatile*)(&frame0.var_m20));
        add10268585 = ld10267584 + 1;
        frame0.var_mC = add10268585;
        ECX_450_0574 = add10268585;
        EDI_15_0575 = add10254583;
        ESI_58_0576 = add10254583;
        EBX_39_0577 = add10268585;
        EAX_713_0578 = add10268585;
        neverd_seh_normal = 1;
        goto L_bb_590;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1019:
            goto seh_cleanup1020;
seh_cleanup1020:
            ld10282815 = frame0.var_m8;
            if (((unsigned)frame0.var_m34 != 0)) {
                goto seh_cleanup1021;
            } else {
                goto seh_cleanup1023;
            }
seh_cleanup1021:
            goto seh_cleanup1022;
seh_cleanup1022:
            goto seh_cleanup_done1024;
seh_cleanup1023:
            frame0.var_m8 = (ld10282815 + 5);
            goto seh_cleanup1022;
seh_cleanup_done1024:;
        }
    }
L_bb_601:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10301586 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_602;
L_bb_602:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C0U);
    call10314587 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C0U));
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
        ld10339588 = *((uint32_t volatile*)(&frame0.var_m10));
        frame0.var_m8 = 100;
        if (((unsigned)ld10339588 != 1)) {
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
seh_cleanup1025:
            goto seh_cleanup1026;
seh_cleanup1026:
            ld10398816 = frame0.var_m8;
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
            frame0.var_m8 = (ld10398816 + 5);
            goto seh_cleanup1028;
seh_cleanup_done1030:;
        }
    }
L_bb_609_normal:
    ld10398_normal589 = frame0.var_m8;
    if (((unsigned)frame0.var_m38 != 0)) {
        goto L_bb_606_finally_after;
    } else {
        goto L_bb_610_normal;
    }
L_bb_610_normal:
    frame0.var_m8 = (ld10398_normal589 + 5);
    goto L_bb_606_finally_after;
L_bb_606_finally_after:
    ld10370590 = frame0.var_m8;
    goto L_bb_607;
L_bb_607:
    if (((unsigned)ld10370590 == 8)) {
        goto L_bb_612;
    } else {
        goto L_bb_608;
    }
L_bb_608:
    *(uint32_t *)((char*)&frame0 + 36) = ld10370590;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10383591 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_613;
L_bb_612:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10417592 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_613;
L_bb_613:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D0U);
    call10430593 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D0U));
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
            call1045613896594 = sub_401000(0);
            goto L_bb_615_seh_cont;
L_bb_615_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1045613896594 != 0)) & 0x1))))) & 0x61) + 3);
            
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
seh_cleanup1032:
                goto seh_cleanup1033;
seh_cleanup1033:
                ld10519831 = frame0.var_m8;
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
                frame0.var_m8 = (ld10519831 + 5);
                goto seh_cleanup1035;
seh_cleanup_done1037:;
            }
        }
L_bb_619_normal:
        neverd_seh_normal = 0;
        ld10519_normal595 = *((uint32_t volatile*)(&frame0.var_m8));
        ld10525_normal596 = *((uint32_t volatile*)(&frame0.var_m3C));
        if (((unsigned)ld10525_normal596 != 0)) {
            goto L_bb_616_finally_after;
        } else {
            goto L_bb_620_normal;
        }
L_bb_620_normal:
        frame0.var_m8 = (ld10519_normal595 + 5);
        goto L_bb_616_finally_after;
L_bb_616_finally_after:
        ld10493597 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_617;
L_bb_617:
        *(uint32_t*)((char*)&frame0 + 36) = ld10493597;
        call1050013897598 = sub_401000(ld10493597);
        goto L_bb_617_seh_cont;
L_bb_617_seh_cont:
        if (((unsigned)call1050013897598 != (unsigned)ld10493597)) {
            goto L_bb_622;
        } else {
            goto L_bb_618;
        }
L_bb_618:
        ESI_63_0599 = (ld10493597 + 3);
        goto L_bb_623;
L_bb_622:
        ESI_63_0599 = (ld10493597 + 100);
        goto L_bb_623;
L_bb_623:
        frame0.var_m8 = ESI_63_0599;
        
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
seh_cleanup1039:
            goto seh_cleanup1040;
seh_cleanup1040:
            ld10588817 = frame0.var_m8;
            if (((unsigned)frame0.var_m40 != 0)) {
                goto seh_cleanup1041;
            } else {
                goto seh_cleanup1043;
            }
seh_cleanup1041:
            goto seh_cleanup1042;
seh_cleanup1042:
            goto seh_cleanup_done1044;
seh_cleanup1043:
            frame0.var_m8 = (ld10588817 + 5);
            goto seh_cleanup1042;
seh_cleanup_done1044:;
        }
    }
L_bb_627_normal:
    ld10588_normal600 = frame0.var_m8;
    if (((unsigned)frame0.var_m40 != 0)) {
        goto L_bb_624_finally_after;
    } else {
        goto L_bb_628_normal;
    }
L_bb_628_normal:
    frame0.var_m8 = (ld10588_normal600 + 5);
    goto L_bb_624_finally_after;
L_bb_624_finally_after:
    ld10560601 = frame0.var_m8;
    goto L_bb_625;
L_bb_625:
    if (((unsigned)ld10560601 == 0x10)) {
        goto L_bb_630;
    } else {
        goto L_bb_626;
    }
L_bb_626:
    *(uint32_t *)((char*)&frame0 + 36) = ld10560601;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10573602 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_631;
L_bb_630:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10607603 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_631;
L_bb_631:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E0U);
    call10620604 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E0U));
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
            call1064613898605 = sub_401000(0);
            goto L_bb_633_seh_cont;
L_bb_633_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1064613898605 != 0)) & 0x1))))) & 0x61) + 3);
            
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
seh_cleanup1046:
                goto seh_cleanup1047;
seh_cleanup1047:
                if (((unsigned)frame0.var_m44 != 0)) {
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
        ld10743_normal606 = *((uint32_t volatile*)(&frame0.var_m44));
        if (((unsigned)ld10743_normal606 != 0)) {
            goto L_bb_635;
        } else {
            goto L_bb_641_normal;
        }
L_bb_641_normal:
        ld10751_normal607 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10751_normal607 + 5);
        neverd_seh_normal = 1;
        goto L_bb_642;
L_bb_635:
        ld10684608 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10684608 + 100);
        neverd_seh_normal = 1;
        goto L_bb_636;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1053:
            goto seh_cleanup1054;
seh_cleanup1054:
            ld10765818 = frame0.var_m8;
            if (((unsigned)frame0.var_m48 != 0)) {
                goto seh_cleanup1055;
            } else {
                goto seh_cleanup1057;
            }
seh_cleanup1055:
            goto seh_cleanup1056;
seh_cleanup1056:
            goto seh_cleanup_done1058;
seh_cleanup1057:
            frame0.var_m8 = (ld10765818 + 5);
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
        frame0.var_m48 = 0;
        neverd_seh_normal = 1;
        goto L_bb_644_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1060:
            goto seh_cleanup1061;
seh_cleanup1061:
            ld10765818 = frame0.var_m8;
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
            frame0.var_m8 = (ld10765818 + 5);
            goto seh_cleanup1063;
seh_cleanup_done1065:;
        }
    }
L_bb_644_normal:
    ld10765_normal609 = frame0.var_m8;
    if (((unsigned)frame0.var_m48 != 0)) {
        goto L_bb_637_finally_after;
    } else {
        goto L_bb_645_normal;
    }
L_bb_645_normal:
    frame0.var_m8 = (ld10765_normal609 + 5);
    goto L_bb_637_finally_after;
L_bb_637_finally_after:
    ld10714610 = frame0.var_m8;
    goto L_bb_638;
L_bb_638:
    if (((unsigned)ld10714610 == 0xD)) {
        goto L_bb_647;
    } else {
        goto L_bb_639;
    }
L_bb_639:
    *(uint32_t *)((char*)&frame0 + 36) = ld10714610;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10727611 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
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
            ld10765818 = frame0.var_m8;
            if (((unsigned)frame0.var_m48 != 0)) {
                goto seh_cleanup1068;
            } else {
                goto seh_cleanup1070;
            }
seh_cleanup1068:
            goto seh_cleanup1069;
seh_cleanup1069:
            goto seh_cleanup_done1071;
seh_cleanup1070:
            frame0.var_m8 = (ld10765818 + 5);
            goto seh_cleanup1069;
seh_cleanup_done1071:;
        }
    }
L_bb_647:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10784612 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_648;
L_bb_648:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F0U);
    call10797613 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F0U));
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
        ld10832614 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld10837615 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld10842616 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld10832614, ld10837615, (const uintptr_t *)(uintptr_t)(ld10842616));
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
    ld10867618 = frame0.var_m8;
    EAX_781_0622 = ld10867618;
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
        ld10886619 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10886619 + 3);
        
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
seh_cleanup1072:
            goto seh_cleanup1073;
seh_cleanup1073:
            ld10941819 = frame0.var_m8;
            if (((unsigned)frame0.var_m4C != 0)) {
                goto seh_cleanup1074;
            } else {
                goto seh_cleanup1076;
            }
seh_cleanup1074:
            goto seh_cleanup1075;
seh_cleanup1075:
            goto seh_cleanup_done1077;
seh_cleanup1076:
            frame0.var_m8 = (ld10941819 + 5);
            goto seh_cleanup1075;
seh_cleanup_done1077:;
        }
    }
L_bb_658_normal:
    ld10941_normal620 = frame0.var_m8;
    if (((unsigned)frame0.var_m4C != 0)) {
        goto L_bb_654_finally_after;
    } else {
        goto L_bb_659_normal;
    }
L_bb_659_normal:
    frame0.var_m8 = (ld10941_normal620 + 5);
    goto L_bb_654_finally_after;
L_bb_654_finally_after:
    ld10911621 = frame0.var_m8;
    goto L_bb_655;
L_bb_655:
    EAX_781_0622 = ld10911621;
    goto L_bb_656;
L_bb_656:
    if (((unsigned)EAX_781_0622 == 9)) {
        goto L_bb_661;
    } else {
        goto L_bb_657;
    }
L_bb_657:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_781_0622;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10926623 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_662;
L_bb_661:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10960624 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_662;
L_bb_662:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7500U);
    call10973625 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7500U));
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
seh_cleanup1079:
            goto seh_cleanup1080;
seh_cleanup1080:
            if (((unsigned)frame0.var_m50 != 0)) {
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
            seh_inner_normal857 = 0;
            __try {
                frame0.var_m54 = 1;
                ld11055821 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld11055821 + 3);
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal857 = 1;
            } __finally {
                if (!seh_inner_normal857) {
seh_cleanup1092:
                    goto seh_cleanup1093;
seh_cleanup1093:
                    ld11086_nested820 = frame0.var_m8;
                    if (((unsigned)frame0.var_m54 != 0)) {
                        goto seh_cleanup1094;
                    } else {
                        goto seh_cleanup1096;
                    }
seh_cleanup1094:
                    goto seh_cleanup1095;
seh_cleanup1095:
                    goto seh_cleanup_done1097;
seh_cleanup1096:
                    frame0.var_m8 = (ld11086_nested820 + 5);
                    goto seh_cleanup1095;
seh_cleanup_done1097:;
                }
            }
            goto seh_cleanup1084;
seh_cleanup1084:
            frame0.var_m54 = 0;
            goto seh_cleanup1085;
seh_cleanup1085:
            ld11086_normal822 = frame0.var_m8;
            if (((unsigned)frame0.var_m54 != 0)) {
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
            frame0.var_m8 = (ld11086_normal822 + 5);
            goto seh_cleanup1087;
seh_cleanup_done1090:;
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
        ld11055_normal626 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11055_normal626 + 3);
        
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
            ld11086823 = frame0.var_m8;
            if (((unsigned)frame0.var_m54 != 0)) {
                goto seh_cleanup1102;
            } else {
                goto seh_cleanup1104;
            }
seh_cleanup1102:
            goto seh_cleanup1103;
seh_cleanup1103:
            goto seh_cleanup_done1105;
seh_cleanup1104:
            frame0.var_m8 = (ld11086823 + 5);
            goto seh_cleanup1103;
seh_cleanup_done1105:;
        }
    }
L_bb_670_normal:
    frame0.var_m54 = 0;
    goto L_bb_671_normal_normal;
L_bb_671_normal_normal:
    ld11086_normal_normal627 = frame0.var_m8;
    if (((unsigned)frame0.var_m54 != 0)) {
        goto L_bb_664_finally_after;
    } else {
        goto L_bb_672_normal_normal;
    }
L_bb_672_normal_normal:
    frame0.var_m8 = (ld11086_normal_normal627 + 5);
    goto L_bb_664_finally_after;
L_bb_664_finally_after:
    ld11014628 = frame0.var_m8;
    goto L_bb_665;
L_bb_665:
    if (((unsigned)ld11014628 == 9)) {
        goto L_bb_676;
    } else {
        goto L_bb_666;
    }
L_bb_666:
    *(uint32_t *)((char*)&frame0 + 36) = ld11014628;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11027629 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_677;
L_bb_676:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11111630 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_677;
L_bb_677:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7510U);
    call11124631 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7510U));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call11137632 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7520U);
    call11150633 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7520U));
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
        ld11185634 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11190635 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11195636 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11185634, ld11190635, (const uintptr_t *)(uintptr_t)(ld11195636));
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
    ld11220638 = frame0.var_m8;
    EAX_814_0647 = ld11220638;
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
        ld11235639 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11235639 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11258640 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11263641 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11268642 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11258640, ld11263641, (const uintptr_t *)(uintptr_t)(ld11268642));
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
    ld11293644 = frame0.var_m8;
    EAX_813_0646 = ld11293644;
    goto L_bb_686;
L_bb_685:
    add11307645 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    EAX_813_0646 = add11307645;
    goto L_bb_686;
L_bb_686:
    EAX_814_0647 = EAX_813_0646;
    goto L_bb_687;
L_bb_687:
    if (((unsigned)EAX_814_0647 == 9)) {
        goto L_bb_689;
    } else {
        goto L_bb_688;
    }
L_bb_688:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_814_0647;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11327648 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_690;
L_bb_689:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11340649 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_690;
L_bb_690:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7530U);
    call11353650 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7530U));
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
        ld11373651 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11373651 + 1);
        goto L_bb_696;
L_bb_696:
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11397652 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11402653 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11407654 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11397652, ld11402653, (const uintptr_t *)(uintptr_t)(ld11407654));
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
    ld11431656 = frame0.var_m8;
    EAX_826_0658 = ld11431656;
    goto L_bb_700;
L_bb_699:
    add11438657 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_826_0658 = add11438657;
    goto L_bb_700;
L_bb_700:
    if (((unsigned)EAX_826_0658 == 3)) {
        goto L_bb_702;
    } else {
        goto L_bb_701;
    }
L_bb_701:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_826_0658;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11458659 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_703;
L_bb_702:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11471660 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_703;
L_bb_703:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7540U);
    call11484661 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7540U));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call11497662 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7550U);
    call11510663 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7550U));
    frame0.var_mF8 = 0;
    frame0.var_mFC = 0;
    frame0.var_m100 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    ld11532664 = 0;
    for (unsigned image_byte894 = 0; image_byte894 < 4; ++image_byte894)
        ((uint8_t*)&ld11532664)[image_byte894] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte894];
    call11537665 = _controlfp_s(((char*)&frame0 + 244), 0, 0);
    frame0.var_m104 = 0x8001F;
    and11556666 = (*(uint32_t *)((char*)&frame0 + 244)) & -5;
    frame0.var_m108 = and11556666;
    frame0.var_m10C = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11575667 = _controlfp_s(((char*)&frame0 + 244), and11556666, 0x8001F);
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_704;
L_bb_704:
    __try {
        memptr11594668 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 32))));
        *(uint64_t*)memptr11594668 = 0x7E444ECD0D33972B;
        call1160413903669 = sub_401010(0xD33972B, 0x7E444ECD);
        goto L_bb_704_seh_cont;
L_bb_704_seh_cont:
        x87_narrow670 = neverd_x87_narrow64((long double)call1160413903669);
        v671 = 0;
        { double bitcast_source895 = x87_narrow670;
            __builtin_memcpy(&v671, &bitcast_source895, 8);
        }
        *(uint64_t*)((char*)&frame0 + 116) = v671;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_705;
L_bb_705:
        __try {
            memptr11626672 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 32))));
            *(uint64_t*)memptr11626672 = 0x3FF0000000000000;
            call1163613904673 = sub_401010(0, 0x3FF00000);
            goto L_bb_705_seh_cont;
L_bb_705_seh_cont:
            x87_narrow11649674 = neverd_x87_narrow64((long double)call1163613904673);
            v675 = 0;
            { double bitcast_source896 = x87_narrow11649674;
                __builtin_memcpy(&v675, &bitcast_source896, 8);
            }
            *(uint64_t*)((char*)&frame0 + 116) = v675;
            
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
        ld11660676 = *((uint32_t volatile*)(&frame0.var_m8));
        add11662677 = ld11660676 + 3;
        frame0.var_m8 = add11662677;
        goto L_bb_708;
L_bb_708:
        ld11668678 = 0;
        for (unsigned image_byte897 = 0; image_byte897 < 4; ++image_byte897)
            ((uint8_t*)&ld11668678)[image_byte897] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte897];
        EDI_24_0679 = ld11668678;
        ESI_75_0680 = add11662677;
        goto L_bb_709;
L_seh_try_end_95_1:
        __try {
            EDI_24_0679 = ld11532664;
            ESI_75_0680 = 0;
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
    add11677681 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    goto L_bb_712;
L_bb_712:
    ld11683682 = 0;
    for (unsigned image_byte898 = 0; image_byte898 < 4; ++image_byte898)
        ((uint8_t*)&ld11683682)[image_byte898] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte898];
    EDI_26_0683 = ld11683682;
    ESI_78_0684 = add11677681;
    goto L_bb_713;
L_seh_try_end_94_2:
    __try {
        EDI_26_0683 = EDI_24_0679;
        ESI_78_0684 = ESI_75_0680;
        goto L_bb_713;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_711;
    }
L_bb_713:
    if (((unsigned)ESI_78_0684 == 1)) {
        goto L_bb_715;
    } else {
        goto L_bb_714;
    }
L_bb_714:
    *(uint32_t *)((char*)&frame0 + 36) = ESI_78_0684;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11698685 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_716;
L_bb_715:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11711686 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_716;
L_bb_716:
    *(uint32_t *)((char*)&frame0 + 36) = 0x8001F;
    ld11728687 = *(uint32_t *)((char*)&frame0 + 244);
    *(uint32_t *)((char*)&frame0 + 32) = ld11728687;
    frame0.var_mF4 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11746688 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t))(EDI_26_0683))((uint32_t)(uintptr_t)(((char*)&frame0 + 244)), ld11728687, 0x8001F);
    frame0.var_mF8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7560U);
    call11759689 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7560U));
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
                ld11828832 = *(uint32_t *)((char*)&frame0 + 32);
                ld11833833 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld11828832, (const uintptr_t *)(uintptr_t)(ld11833833));
            }
        }
L_bb_721_normal:
        ld11801_normal690 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11801_normal690 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11823_normal691 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11828_normal692 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11833_normal693 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11823_normal691, ld11828_normal692, (const uintptr_t *)(uintptr_t)(ld11833_normal693));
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
    ld11794695 = frame0.var_m8;
    EAX_860_0697 = ld11794695;
    goto L_bb_724;
L_bb_723:
    add11859696 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    EAX_860_0697 = add11859696;
    goto L_bb_724;
L_bb_724:
    if (((unsigned)EAX_860_0697 == 10)) {
        goto L_bb_726;
    } else {
        goto L_bb_725;
    }
L_bb_725:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_860_0697;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11879698 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_727;
L_bb_726:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11892699 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_727;
L_bb_727:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7570U);
    call11905700 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7570U));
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
            ld11939701 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld11944702 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld11949703 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld11939701, ld11944702, (const uintptr_t *)(uintptr_t)(ld11949703));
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
                ld12018835 = *(uint32_t *)((char*)&frame0 + 32);
                ld12023836 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld12018835, (const uintptr_t *)(uintptr_t)(ld12023836));
            }
        }
L_bb_733_normal:
        ld11991_normal705 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11991_normal705 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld12013_normal706 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld12018_normal707 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld12023_normal708 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld12013_normal706, ld12018_normal707, (const uintptr_t *)(uintptr_t)(ld12023_normal708));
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
    ld11984710 = frame0.var_m8;
    EAX_872_0712 = ld11984710;
    goto L_bb_736;
L_bb_735:
    add12049711 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    EAX_872_0712 = add12049711;
    goto L_bb_736;
L_bb_736:
    if (((unsigned)EAX_872_0712 == 10)) {
        goto L_bb_738;
    } else {
        goto L_bb_737;
    }
L_bb_737:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_872_0712;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12069713 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_739;
L_bb_738:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12082714 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_739;
L_bb_739:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7580U);
    call12095715 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7580U));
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
                ld12155838 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12166839 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18))) = (ld12166839 + ld12155838);
                frame0.var_m8 += 13;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_745;
    }
L_bb_742:
    ld12118716 = frame0.var_m18;
    goto L_bb_743_normal;
L_bb_743_normal:
    __try {
        ld12139_normal717 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12139_normal717 + 3);
        ld12151_normal718 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12155_normal719 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12151_normal718))));
        ld12161_normal720 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12166_normal721 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12161_normal720))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld12161_normal720)) = (ld12166_normal721 + ld12155_normal719);
        ld12177_normal722 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12177_normal722 + 0xD);
        goto L_bb_742_finally_after;
L_bb_742_finally_after:
        ld12133723 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12191724 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_746;
L_bb_746:
    ld12202725 = frame0.var_m18;
    ESI_84_0726 = ld12202725;
    EAX_889_0727 = add12191724;
    goto L_bb_747;
L_seh_try_end_100_3:
    __try {
        ESI_84_0726 = ld12118716;
        EAX_889_0727 = ld12133723;
        goto L_bb_747;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_745;
    }
L_bb_747:
    if (((unsigned)EAX_889_0727 == 10)) {
        goto L_bb_749;
    } else {
        goto L_bb_748;
    }
L_bb_748:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_889_0727;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12217728 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_750;
L_bb_749:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12230729 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_750;
L_bb_750:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7590U);
    call12243730 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7590U));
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
            ld12267731 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12271732 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12267731))));
            ld12275733 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_84_0726))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_84_0726)) = (ld12275733 + ld12271732);
            ld12286734 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld12286734 + 0xD);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_754_normal;
        } __finally {
            if (!neverd_seh_normal) {
                ld12313840 = frame0.var_m18;
                frame0.var_m8 += 3;
                ld12335841 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12340842 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12313840)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12313840))) = (ld12340842 + ld12335841);
                frame0.var_m8 += 13;
            }
        }
L_bb_754_normal:
        ld12319_normal735 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12319_normal735 + 3);
        ld12331_normal736 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12335_normal737 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12331_normal736))));
        ld12340_normal738 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_84_0726))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_84_0726)) = (ld12340_normal738 + ld12335_normal737);
        ld12351_normal739 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12351_normal739 + 0xD);
        goto L_bb_753_finally_after;
L_bb_753_finally_after:
        ld12307740 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12365741 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_757;
L_bb_757:
    ld12376742 = frame0.var_m18;
    ESI_87_0743 = ld12376742;
    EAX_909_0744 = add12365741;
    goto L_bb_758;
L_seh_try_end_102_3:
    __try {
        ESI_87_0743 = ESI_84_0726;
        EAX_909_0744 = ld12307740;
        goto L_bb_758;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_756;
    }
L_bb_758:
    if (((unsigned)EAX_909_0744 == 10)) {
        goto L_bb_760;
    } else {
        goto L_bb_759;
    }
L_bb_759:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_909_0744;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12391745 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_761;
L_bb_760:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12404746 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_761;
L_bb_761:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A0U);
    call12417747 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A0U));
    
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
            ld12433748 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12437749 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12433748))));
            ld12441750 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_87_0743))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_87_0743)) = (ld12441750 + ld12437749);
            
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
                ld12470844 = frame0.var_m18;
                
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
seh_cleanup1127:
                        goto seh_cleanup1128;
seh_cleanup1128:
                        ld12529_nested843 = frame0.var_m8;
                        if (((unsigned)ld12529_nested843 == 0)) {
                            goto seh_cleanup1129;
                        } else {
                            goto seh_cleanup1131;
                        }
seh_cleanup1129:
                        goto seh_cleanup1130;
seh_cleanup1130:
                        goto seh_cleanup_done1132;
seh_cleanup1131:
                        frame0.var_m8 = (ld12529_nested843 + 1);
                        goto seh_cleanup1130;
seh_cleanup_done1132:;
                    }
                }
                goto seh_cleanup1120;
seh_cleanup1120:
                goto seh_cleanup1121;
seh_cleanup1121:
                ld12529_normal847 = frame0.var_m8;
                if (((unsigned)ld12529_normal847 == 0)) {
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
                ld12505845 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12510846 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12470844)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12470844))) = (ld12510846 + ld12505845);
                goto seh_cleanup_done1126;
seh_cleanup1125:
                frame0.var_m8 = (ld12529_normal847 + 1);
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
                ld12529848 = frame0.var_m8;
                if (((unsigned)ld12529848 == 0)) {
                    goto seh_cleanup1137;
                } else {
                    goto seh_cleanup1139;
                }
seh_cleanup1137:
                goto seh_cleanup1138;
seh_cleanup1138:
                goto seh_cleanup_done1140;
seh_cleanup1139:
                frame0.var_m8 = (ld12529848 + 1);
                goto seh_cleanup1138;
seh_cleanup_done1140:;
            }
        }
L_bb_768_finally_after_normal:
        ld12489_normal751 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12489_normal751 + 1);
        ld12501_normal752 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12505_normal753 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12501_normal752))));
        ld12510_normal754 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_87_0743))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_87_0743)) = (ld12510_normal754 + ld12505_normal753);
        goto L_bb_764_finally_after;
L_bb_769_normal_normal:
        ld12523_normal_normal755 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12529_normal_normal756 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12529_normal_normal756 == 0)) {
            goto L_bb_768_finally_after_normal;
        } else {
            goto L_bb_770_normal_normal;
        }
L_bb_770_normal_normal:
        frame0.var_m8 = (ld12529_normal_normal756 + 1);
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
    ld12463757 = frame0.var_m8;
    EAX_930_0759 = ld12463757;
    goto L_bb_774;
L_bb_773:
    add12550758 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_930_0759 = add12550758;
    goto L_bb_774;
L_bb_774:
    if (((unsigned)EAX_930_0759 == 2)) {
        goto L_bb_776;
    } else {
        goto L_bb_775;
    }
L_bb_775:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_930_0759;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12570760 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_777;
L_bb_776:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12583761 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_777;
L_bb_777:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B0U);
    call12596762 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B0U));
    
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
            ld12623763 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld12628764 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld12633765 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld12623763, ld12628764, (const uintptr_t *)(uintptr_t)(ld12633765));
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
                seh_inner_normal859 = 0;
                __try {
                    frame0.var_m8 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal859 = 1;
                } __finally {
                    if (!seh_inner_normal859) {
seh_cleanup1151:
                        goto seh_cleanup1152;
seh_cleanup1152:
                        ld12744_nested849 = frame0.var_m8;
                        if (((unsigned)ld12744_nested849 == 0)) {
                            goto seh_cleanup1153;
                        } else {
                            goto seh_cleanup1155;
                        }
seh_cleanup1153:
                        goto seh_cleanup1154;
seh_cleanup1154:
                        goto seh_cleanup_done1156;
seh_cleanup1155:
                        frame0.var_m8 = (ld12744_nested849 + 1);
                        goto seh_cleanup1154;
seh_cleanup_done1156:;
                    }
                }
                goto seh_cleanup1143;
seh_cleanup1143:
                goto seh_cleanup1144;
seh_cleanup1144:
                ld12744_normal853 = frame0.var_m8;
                if (((unsigned)ld12744_normal853 == 0)) {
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
                ld12714850 = *(uint32_t *)((char*)&frame0 + 32);
                ld12719851 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld12714850, (const uintptr_t *)(uintptr_t)(ld12719851));
                goto seh_cleanup1148;
seh_cleanup1148:
                goto seh_cleanup_done1150;
seh_cleanup1149:
                frame0.var_m8 = (ld12744_normal853 + 1);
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
                ld12744854 = frame0.var_m8;
                if (((unsigned)ld12744854 == 0)) {
                    goto seh_cleanup1161;
                } else {
                    goto seh_cleanup1163;
                }
seh_cleanup1161:
                goto seh_cleanup1162;
seh_cleanup1162:
                goto seh_cleanup_done1164;
seh_cleanup1163:
                frame0.var_m8 = (ld12744854 + 1);
                goto seh_cleanup1162;
seh_cleanup_done1164:;
            }
        }
L_bb_785_finally_after_normal:
        ld12687_normal767 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12687_normal767 + 1);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld12709_normal768 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld12714_normal769 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld12719_normal770 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld12709_normal768, ld12714_normal769, (const uintptr_t *)(uintptr_t)(ld12719_normal770));
        goto L_bb_781;
L_bb_786_normal_normal:
        ld12744_normal_normal772 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12744_normal_normal772 == 0)) {
            goto L_bb_785_finally_after_normal;
        } else {
            goto L_bb_787_normal_normal;
        }
L_bb_787_normal_normal:
        frame0.var_m8 = (ld12744_normal_normal772 + 1);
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
    ld12667773 = frame0.var_m8;
    EAX_949_0775 = ld12667773;
    goto L_bb_791;
L_bb_790:
    add12765774 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_949_0775 = add12765774;
    goto L_bb_791;
L_bb_791:
    if (((unsigned)EAX_949_0775 == 2)) {
        goto L_bb_793;
    } else {
        goto L_bb_792;
    }
L_bb_792:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_949_0775;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12785776 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_794;
L_bb_793:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12798777 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_794;
L_bb_794:
    call12809778 = sub_4046B0();
    call12819779 = sub_404B40();
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75C0U);
    call12831780 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75C0U));
    goto L_bb_795;
L_bb_795:
    return 0;
L_bb_796:
    ld12871781 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C)))) = (ld12871781 + 1);
    *(uint32_t *)((char*)&frame0 + 36) = 1;
    add12882782 = EBP_57_0221 + -104;
    *(uint32_t *)((char*)&frame0 + 32) = add12882782;
    _longjmpex((int32_t *)(uintptr_t)(add12882782), 1);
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
        ld12897783 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C))) = (ld12897783 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_800_normal;
    } __finally {
        if (!neverd_seh_normal) {
            ld12920801 = frame0.var_m8;
            frame0.var_m8 = (ld12920801 + 1);
            *(uint32_t *)((char*)&frame0 + 36) = 1;
            *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
            __builtin_unreachable();
        }
    }
L_bb_800_normal:
    ld12920_normal784 = frame0.var_m8;
    goto L_bb_801_normal;
L_bb_801_normal:
    frame0.var_m8 = (ld12920_normal784 + 1);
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
            ld12962785 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C)))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0221 + 0x6C))) = (ld12962785 + 1);
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            frame0.var_mF4 = 0;
            frame0.var_mF8 = -1073741675;
            ld12984786 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld12989787 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld12994788 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld12984786, ld12989787, (const uintptr_t *)(uintptr_t)(ld12994788));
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
        ld13030_normal790 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld13030_normal790 + 1);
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
                ld13081791 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld13081791 + 1);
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
    EBP_201_0793 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_912_0794 = (uint32_t)(uintptr_t)(((char*)&frame0 + 32));
    goto L_bb_815;
L_seh_try_begin_39_1:
    EBP_201_0793 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_912_0794 = (uint32_t)(uintptr_t)(((char*)&frame0 + 40));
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
                    ld13123795 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_201_0793 + 0x6C)))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_201_0793 + 0x6C))) = (ld13123795 + 1);
                    add13131796 = EBP_201_0793 + 0x6C;
                    sub13133797 = ESP_912_0794 - 4;
                    *(uint32_t*)(void*)sub13133797 = add13131796;
                    add13137798 = EBP_201_0793 + -104;
                    *(uint32_t*)(void*)(sub13133797 - 4) = add13137798;
                    call1315013913799 = sub_4011B0(add13137798, add13131796);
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
                    ld13176856 = frame0.var_m8;
                    frame0.var_m8 = (ld13176856 + 1);
                    *(uint32_t *)((char*)&frame0 + 36) = 1;
                    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_821_normal:
            neverd_seh_normal = 0;
            frame0.var_m8 = (call1315013913799 + 1);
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
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m4;
        uint8_t gap10[80];
    } frame0;

    frame0.var_m4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75E8U);
    call0 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75E8U));
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403D10, 0x403DB9) */
void sub_403D10(uint32_t arg0, uint32_t arg1) {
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
    } __except ((int32_t)sub_403D10_seh_filter_4210046((void *)GetExceptionInformation(), &arg0_filter12, &frame0)) {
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
    } __except ((int32_t)sub_403E70_seh_filter_4210489((void *)GetExceptionInformation(), &arg0_filter22, &frame0)) {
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
    } __except ((int32_t)sub_404070_seh_filter_4210969((void *)GetExceptionInformation(), &arg0_filter18, &frame0)) {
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
            } __except ((int32_t)sub_404230_seh_filter_4211388((void *)GetExceptionInformation(), &arg0_filter22, &frame0)) {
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
    } __except ((int32_t)sub_404230_seh_filter_4211471((void *)GetExceptionInformation(), &arg0_filter31921, &frame0)) {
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
            } __except ((int32_t)sub_404470_seh_filter_4211964((void *)GetExceptionInformation(), &arg0_filter22, &frame0)) {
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
    } __except ((int32_t)sub_404470_seh_filter_4212050((void *)GetExceptionInformation(), &arg0_filter31821, &frame0)) {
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
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU);
    call1 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    frame0.var_m20 = 0;
    goto L_bb_2;
L_bb_2:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403D10((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_6;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_4;
    }
L_bb_4:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call3953 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4185 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_9;
L_bb_8:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4246 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_9;
L_bb_9:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7624U);
    call4317 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7624U));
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
    call4609 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call48511 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_17;
L_bb_16:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call49112 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_17;
L_bb_17:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7634U);
    call49813 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7634U));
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
    call52715 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call55217 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_25;
L_bb_24:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call55818 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_25;
L_bb_25:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7644U);
    call56519 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7644U));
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
    call59421 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call61923 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_33;
L_bb_32:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call62524 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_33;
L_bb_33:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7654U);
    call63225 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7654U));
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
    call66127 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call68629 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_41;
L_bb_40:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call69230 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_41;
L_bb_41:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7664U);
    call69931 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7664U));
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
    call72833 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call75335 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_49;
L_bb_48:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call75936 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_49;
L_bb_49:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7674U);
    call76637 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7674U));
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
    call79539 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call82041 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_57;
L_bb_56:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call82642 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_57;
L_bb_57:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7684U);
    call83343 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7684U));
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
    call86245 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call88747 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_65;
L_bb_64:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call89348 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_65;
L_bb_65:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7694U);
    call90049 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7694U));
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
    call92951 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call95453 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_73;
L_bb_72:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call96054 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_73;
L_bb_73:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76A4U);
    call96755 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76A4U));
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
    call99657 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call102159 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_80;
L_bb_80:
    return call102159;
L_bb_81:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call105160 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_82;
L_bb_82:
    return call105160;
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

    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E0U);
    call7 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E0U));
    *(uint32_t *)&frame0.var_m20 = 0;
L_seh_try_begin_0_0:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404DD0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
L_seh_try_end_0_1:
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
    sel0 = ((unsigned)ECX_6_011 != 3) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    frame0.var_m30 = sel0;
    call31612 = sub_403CD0(sel0);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x770CU);
    call32213 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x770CU));
    call32514 = sub_404E80();
    sel3311 = ((unsigned)call32514 != 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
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
    sel4454 = ((unsigned)call43823 != 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    frame0.var_m58 = sel4454;
    call45324 = sub_403CD0(sel4454);
    memptr45825 = (void*)(uint32_t)(uintptr_t)(&frame0.var_m5C);
    frame0.var_m5C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x774CU);
    call45926 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x774CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    sub47027 = (uint32_t)(uintptr_t)(&frame0.var_m5C) - 4;
    frame0.var_m60 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4050B0((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel4915 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 2) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m64 = sel4915;
    call49929 = sub_403CD0(sel4915);
    frame0.var_m68 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x775CU);
    call50530 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x775CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m6C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call52331 = sub_405170((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel5396 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 7) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m30 = sel5396;
    call54632 = sub_403CD0(sel5396);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU);
    call55233 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4052E0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld58035 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld58035 == 4) {
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
        call59937 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU));
        goto L_bb_9;
    }
    frame0.var_m30 = ld58035;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
    call59336 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU));
L_bb_9:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7788U);
    call60538 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7788U));
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call61139 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7798U);
    call61740 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7798U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4053F0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld64542 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld64542 == 6) {
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
        call66544 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU));
        goto L_bb_12;
    }
    frame0.var_m30 = ld64542;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
    call65943 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU));
L_bb_12:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A8U);
    call67145 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A8U));
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call67746 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77B8U);
    call68347 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77B8U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call70148 = sub_405750((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld71149 = *(uint32_t *)&frame0.var_m20;
    if (ld71149) {
        frame0.var_m30 = ld71149;
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
        call72650 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU));
        return call72650;
    }
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    call75651 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU));
L_bb_16:
    return call75651;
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
    uint32_t ld1191;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_1;
L_bb_1:
    { uint32_t image_bits2 = 1;
        for (unsigned image_byte3 = 0; image_byte3 < 4; ++image_byte3)
            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte3] = ((const uint8_t*)&image_bits2)[image_byte3];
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
                        ((volatile uint8_t*)(unk_400000 + 37908))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
                }
            }
        }
L_bb_13_local_unwind:
        neverd_seh_normal = 0;
        { uint32_t image_bits4 = 0;
            for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
                ((volatile uint8_t*)(unk_400000 + 37908))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
        }
        neverd_seh_normal = 1;
        goto L_bb_18_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits17 = 10;
                for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
            }
        }
    }
L_bb_18_local_unwind:
    { uint32_t image_bits6 = 10;
        for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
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
                        ((volatile uint8_t*)(unk_400000 + 37908))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
                }
            }
        }
L_bb_13_local_unwind156:
        neverd_seh_normal = 0;
        { uint32_t image_bits8 = 0;
            for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
                ((volatile uint8_t*)(unk_400000 + 37908))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
        }
        goto L_bb_10;
L_bb_10:
        ld1191 = 0;
        for (unsigned image_byte10 = 0; image_byte10 < 4; ++image_byte10)
            ((uint8_t*)&ld1191)[image_byte10] = ((volatile uint8_t*)(unk_400000 + 37908))[image_byte10];
        EAX_3_00 = ld1191;
        neverd_seh_normal = 1;
        goto L_bb_2;
L_bb_13_normal:
        neverd_seh_normal = 0;
        { uint32_t image_bits11 = 0;
            for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
                ((volatile uint8_t*)(unk_400000 + 37908))[image_byte12] = ((const uint8_t*)&image_bits11)[image_byte12];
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
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
            }
        }
    }
L_bb_18_normal:
    { uint32_t image_bits13 = 10;
        for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
    }
    goto L_bb_17;
L_bb_17:
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404F50, 0x404FC8) */
void sub_404F50(uint32_t arg0) {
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
 * code=[0x404FD0, 0x4050A9) */
uint32_t sub_404FD0() {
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
            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte3] = ((const uint8_t*)&image_bits2)[image_byte3];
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
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
                    }
                }
            }
L_bb_14_local_unwind:
            neverd_seh_normal = 0;
            { uint32_t image_bits4 = 0;
                for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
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
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
            }
        }
    }
L_bb_22_local_unwind:
    { uint32_t image_bits6 = 10;
        for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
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
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
                    }
                }
            }
L_bb_14_local_unwind170:
            neverd_seh_normal = 0;
            { uint32_t image_bits8 = 0;
                for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
            }
            goto L_bb_11;
L_bb_11:
            ld1221 = 0;
            for (unsigned image_byte10 = 0; image_byte10 < 4; ++image_byte10)
                ((uint8_t*)&ld1221)[image_byte10] = ((volatile uint8_t*)(unk_400000 + 37908))[image_byte10];
            EAX_3_00 = ld1221;
            neverd_seh_normal = 1;
            goto L_bb_3;
L_bb_14_normal:
            neverd_seh_normal = 0;
            { uint32_t image_bits11 = 0;
                for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte12] = ((const uint8_t*)&image_bits11)[image_byte12];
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
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
            }
        }
    }
L_bb_22_normal:
    { uint32_t image_bits13 = 10;
        for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
    }
    goto L_bb_21;
L_bb_21:
    return 0;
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
            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte43] = ((const uint8_t*)&image_bits42)[image_byte43];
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
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte58] = ((const uint8_t*)&image_bits57)[image_byte58];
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
                                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte60] = ((const uint8_t*)&image_bits59)[image_byte60];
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
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte45] = ((const uint8_t*)&image_bits44)[image_byte45];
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
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte62] = ((const uint8_t*)&image_bits61)[image_byte62];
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
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte47] = ((const uint8_t*)&image_bits46)[image_byte47];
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
                            ((uint8_t*)&ld19216)[image_byte48] = ((volatile uint8_t*)(unk_400000 + 37908))[image_byte48];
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
                                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte64] = ((const uint8_t*)&image_bits63)[image_byte64];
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
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte50] = ((const uint8_t*)&image_bits49)[image_byte50];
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
                    ((uint8_t*)&ld20020)[image_byte51] = ((volatile uint8_t*)(unk_400000 + 37908))[image_byte51];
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
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte53] = ((const uint8_t*)&image_bits52)[image_byte53];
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
                    ((uint8_t*)&ld20624)[image_byte54] = ((volatile uint8_t*)(unk_400000 + 37908))[image_byte54];
                ESI_2_04 = ESI_6_015;
                EAX_3_05 = ld20624;
                neverd_seh_normal = 1;
                goto L_bb_5;
            } __finally {
                if (!neverd_seh_normal) {
                    ld25836 = frame0->var_m20;
                    { uint32_t image_bits65 = 10;
                        for (unsigned image_byte66 = 0; image_byte66 < 4; ++image_byte66)
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte66] = ((const uint8_t*)&image_bits65)[image_byte66];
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
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte68] = ((const uint8_t*)&image_bits67)[image_byte68];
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
                            ((volatile uint8_t*)(unk_400000 + 37908))[image_byte70] = ((const uint8_t*)&image_bits69)[image_byte70];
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
                    ((volatile uint8_t*)(unk_400000 + 37908))[image_byte56] = ((const uint8_t*)&image_bits55)[image_byte56];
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
                                } __except ((int32_t)sub_4053F0_seh_filter_4215939((void *)GetExceptionInformation(), &arg0_filter8, &(*frame0))) {
                                    neverd_seh_normal = 1;
                                    goto L_bb_42_normal;
                                }
                            } __except ((int32_t)sub_4053F0_seh_filter_4215971((void *)GetExceptionInformation(), &arg0_filter2217, &(*frame0))) {
                                goto L_bb_21;
                            }
L_bb_21:
                            ld1361 = *((uint32_t volatile*)(&frame0->var_m20));
                            ld1412 = __neverd_seh_load32((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld1361))));
                            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld1361)) = (ld1412 + 2);
                            neverd_seh_normal = 1;
                            goto L_bb_42_normal;
                        } __except ((int32_t)sub_4053F0_seh_filter_4216004((void *)GetExceptionInformation(), &arg0_filter2226, &(*frame0))) {
                            neverd_seh_normal = 1;
                            goto L_bb_42_normal;
                        }
                    } __except ((int32_t)sub_4053F0_seh_filter_4216024((void *)GetExceptionInformation(), &arg0_filter2235, &(*frame0))) {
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
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) uint32_t sub_405849();
static uint32_t __fastcall neverd_startup_sub_405849(uint32_t neverd_startup_reg) __asm__("neverd_startup_sub_405849");
static __attribute__((used, noinline)) uint32_t __fastcall neverd_startup_sub_405849(uint32_t neverd_startup_reg);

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
    uint32_t ld3733_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3733_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld3733_filter0;
}

/* sub_4014C0.seh_filter.4199958 */
static uint32_t sub_4014C0_seh_filter_4199958(void* exception_pointers, void* frame) {
    uint32_t ld3860_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3860_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld3860_filter0;
}

/* sub_4014C0.seh_filter.4200078 */
static uint32_t sub_4014C0_seh_filter_4200078(void* exception_pointers, void* frame) {
    uint32_t ld3989_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3989_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld3989_filter0;
}

/* sub_4014C0.seh_filter.4200180 */
static uint32_t sub_4014C0_seh_filter_4200180(void* exception_pointers, void* frame) {
    uint32_t ld4083_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4083_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld4083_filter0;
}

/* sub_4014C0.seh_filter.4200339 */
static uint32_t sub_4014C0_seh_filter_4200339(void* exception_pointers, void* frame) {
    uint32_t ld4253_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4253_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld4253_filter0;
}

/* sub_4014C0.seh_filter.4200499 */
static uint32_t sub_4014C0_seh_filter_4200499(void* exception_pointers, void* frame) {
    uint32_t ld4395_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4395_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld4395_filter0;
}

/* sub_4014C0.seh_filter.4200624 */
static uint32_t sub_4014C0_seh_filter_4200624(void* exception_pointers, void* frame) {
    uint32_t ld4494_filter0;
    uint32_t ld4498_filter1;
    uint32_t ld4502_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4494_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4498_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4494_filter0)));
    ld4502_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4498_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x1C)))) = ld4502_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4502_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4200761 */
static uint32_t sub_4014C0_seh_filter_4200761(void* exception_pointers, void* frame) {
    uint32_t ld4622_filter0;
    uint32_t ld4626_filter1;
    uint32_t ld4630_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4622_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4626_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4622_filter0)));
    ld4630_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4626_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x18)))) = ld4630_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4630_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4200892 */
static uint32_t sub_4014C0_seh_filter_4200892(void* exception_pointers, void* frame) {
    uint32_t ld4746_filter0;
    uint32_t ld4750_filter1;
    uint32_t ld4754_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4746_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4750_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4746_filter0)));
    ld4754_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4750_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x14)))) = ld4754_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4754_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4201021 */
static uint32_t sub_4014C0_seh_filter_4201021(void* exception_pointers, void* frame) {
    uint32_t ld4878_filter0;
    uint32_t ld4882_filter1;
    uint32_t ld4886_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4878_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4882_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4878_filter0)));
    ld4886_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4882_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x10)))) = ld4886_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4886_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4201151 */
static uint32_t sub_4014C0_seh_filter_4201151(void* exception_pointers, void* frame) {
    uint32_t ld4991_filter0;
    uint32_t ld4995_filter1;
    uint32_t ld4999_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4991_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4995_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4991_filter0)));
    ld4999_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4995_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0xC)))) = ld4999_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4999_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4201210 */
static uint32_t sub_4014C0_seh_filter_4201210(void* exception_pointers, void* frame) {
    uint32_t ld5052_filter0;
    uint32_t ld5056_filter1;
    uint32_t ld5060_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5052_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5056_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5052_filter0)));
    ld5060_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5056_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 8)))) = ld5060_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5060_filter2 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4201383 */
static uint32_t sub_4014C0_seh_filter_4201383(void* exception_pointers, void* frame) {
    uint32_t ld5221_filter0;
    uint32_t ld5225_filter1;
    uint32_t ld5229_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5221_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5225_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5221_filter0)));
    ld5229_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5225_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 4)))) = ld5229_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5229_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4201442 */
static uint32_t sub_4014C0_seh_filter_4201442(void* exception_pointers, void* frame) {
    uint32_t ld5282_filter0;
    uint32_t ld5286_filter1;
    uint32_t ld5290_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5282_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5286_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5282_filter0)));
    ld5290_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5286_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116)))) = ld5290_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5290_filter2 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4201646 */
static uint32_t sub_4014C0_seh_filter_4201646(void* exception_pointers, void* frame) {
    uint32_t ld5472_filter0;
    uint32_t ld5476_filter1;
    uint32_t ld5480_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5472_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5476_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5472_filter0)));
    ld5480_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5476_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -28)))) = ld5480_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5480_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4203358 */
static uint32_t sub_4014C0_seh_filter_4203358(void* exception_pointers, void* frame) {
    uint32_t registration_source_frame7165_filter2;
    uint32_t add7166_filter1;
    uint32_t ld7177_filter0;
    uint32_t call7188_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value4, 4);
    }
    registration_source_frame7165_filter2 = (uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116;
    add7166_filter1 = registration_source_frame7165_filter2 + 0x6C;
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -232) - 4)) = add7166_filter1;
    ld7177_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((registration_source_frame7165_filter2 + -20))));
    *(uint32_t *)((void*)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -232) - 4) - 4)) = ld7177_filter0;
    call7188_filter3 = sub_401360(ld7177_filter0, add7166_filter1);
    return call7188_filter3;
}

/* sub_4014C0.seh_filter.4203535 */
static uint32_t sub_4014C0_seh_filter_4203535(void* exception_pointers, void* frame) {
    uint32_t ld7325_filter0;
    uint32_t ld7329_filter1;
    uint32_t ld7333_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld7325_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld7329_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld7325_filter0)));
    ld7333_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld7329_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -32)))) = ld7333_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld7333_filter2 - -1073741675 == 0)) & 0x1))));
}

/* sub_4014C0.seh_filter.4207630 */
static uint32_t sub_4014C0_seh_filter_4207630(void* exception_pointers, void* frame) {
    uint32_t ld10873_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld10873_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld10873_filter0;
}

/* sub_4014C0.seh_filter.4207981 */
static uint32_t sub_4014C0_seh_filter_4207981(void* exception_pointers, void* frame) {
    uint32_t ld11226_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11226_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld11226_filter0;
}

/* sub_4014C0.seh_filter.4208030 */
static uint32_t sub_4014C0_seh_filter_4208030(void* exception_pointers, void* frame) {
    uint32_t ld11299_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11299_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return (ld11299_filter0 + -3);
}

/* sub_403D10.seh_filter.4210046 */
static uint32_t sub_403D10_seh_filter_4210046(void* exception_pointers, void* arg0, void* frame) {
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
    call155_filter3 = sub_403CF0();
    return call155_filter3;
}

/* sub_403DC0.seh_filter.4210226 */
static uint32_t sub_403DC0_seh_filter_4210226(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_403E70.seh_filter.4210489 */
static uint32_t sub_403E70_seh_filter_4210489(void* exception_pointers, void* arg0, void* frame) {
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
    call264_filter3 = sub_403CF0();
    return call264_filter3;
}

/* sub_403F70.seh_filter.4210750 */
static uint32_t sub_403F70_seh_filter_4210750(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404070.seh_filter.4210969 */
static uint32_t sub_404070_seh_filter_4210969(void* exception_pointers, void* arg0, void* frame) {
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
    call216_filter3 = sub_403CF0();
    EAX_9_04 = call216_filter3;
L_bb_20_filter:
    return EAX_9_04;
}

/* sub_404150.seh_filter.4211198 */
static uint32_t sub_404150_seh_filter_4211198(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404230.seh_filter.4211388 */
static uint32_t sub_404230_seh_filter_4211388(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404230.seh_filter.4211471 */
static uint32_t sub_404230_seh_filter_4211471(void* exception_pointers, void* arg0, void* frame) {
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
    call274_filter3 = sub_403CF0();
    EAX_14_04 = call274_filter3;
L_bb_25_filter:
    return EAX_14_04;
}

/* sub_404350.seh_filter.4211676 */
static uint32_t sub_404350_seh_filter_4211676(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404350.seh_filter.4211764 */
static uint32_t sub_404350_seh_filter_4211764(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404470.seh_filter.4211964 */
static uint32_t sub_404470_seh_filter_4211964(void* exception_pointers, void* arg0, void* frame) {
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
    call208_filter3 = sub_403CF0();
    return call208_filter3;
}

/* sub_404470.seh_filter.4212050 */
static uint32_t sub_404470_seh_filter_4212050(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404590.seh_filter.4212257 */
static uint32_t sub_404590_seh_filter_4212257(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404590.seh_filter.4212340 */
static uint32_t sub_404590_seh_filter_4212340(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_404B40.seh_filter.4213659 */
static uint32_t sub_404B40_seh_filter_4213659(void* exception_pointers, void* frame) {
    uint32_t call291_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x58U)), &memory_value1, 4);
    }
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x70U)))) + -44) - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F0U);
    call291_filter0 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F0U));
    return 1;
}

/* sub_404DD0.seh_filter.4214349 */
static uint32_t sub_404DD0_seh_filter_4214349(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld111_filter1;
    uint32_t call118_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld111_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld111_filter1 + 1);
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x30U)))) + -40) - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D4U);
    call118_filter2 = sub_403CD0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D4U));
    return 0;
}

/* sub_4053F0.seh_filter.4215939 */
static uint32_t sub_4053F0_seh_filter_4215939(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_4053F0.seh_filter.4215971 */
static uint32_t sub_4053F0_seh_filter_4215971(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_4053F0.seh_filter.4216004 */
static uint32_t sub_4053F0_seh_filter_4216004(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_4053F0.seh_filter.4216024 */
static uint32_t sub_4053F0_seh_filter_4216024(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_405849.seh_filter.4217203 */
static uint32_t sub_405849_seh_filter_4217203(void* exception_pointers, void* frame);

/* sub_405B1A.seh_filter.4217730 */
static uint32_t sub_405B1A_seh_filter_4217730(void* exception_pointers, void* frame);


uint8_t unk_400000[46932]={
#include "image.inc"
};
int _fltused;
void mainCRTStartup(void) { *(uint32_t*)(unk_400000+28876)=(uint32_t)&_controlfp_s; printf("enter\n");fflush(0);unsigned val=sub_4014C0();printf("done %x\n",val);fflush(0);ExitProcess(0); }
