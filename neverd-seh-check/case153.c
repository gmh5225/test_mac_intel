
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
    uint32_t call0;
    uint32_t ld1;
    uint32_t ld312;
    uint32_t ld353;
    _Alignas(16) struct {
        uint8_t gap0[8];
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[80];
    } frame0;

    if ((uint8_t)(arg2) == (uint8_t)(0)) {
        ld312 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
        ld353 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld353 + ld312);
        return arg0;
    }
    frame0.var_m4 = 0;
    frame0.var_m8 = arg1;
    call0 = sub_401040(arg1, 0);
    ld1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld1 + call0);
    return call0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401490, 0x401517) */
void sub_401490(uint32_t arg0) {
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
    uint32_t ld354762;
    uint32_t call63;
    void* memptr359564;
    uint32_t call359665;
    uint32_t ld3663_normal66;
    uint32_t ld363867;
    void* memptr364868;
    uint32_t call364969;
    uint32_t call368170;
    uint32_t call369471;
    uint32_t add372772;
    uint32_t EAX_21_073;
    uint32_t call374774;
    uint32_t call376075;
    uint32_t call377376;
    uint32_t ld380777;
    uint32_t ld381278;
    uint32_t ld381779;
    uint32_t ld384081;
    uint32_t sub385482;
    uint32_t EAX_31_083;
    uint32_t call387484;
    uint32_t call388785;
    uint32_t call390086;
    uint32_t ld393487;
    uint32_t ld393988;
    uint32_t ld394489;
    uint32_t ld396991;
    uint32_t add398392;
    uint32_t EAX_41_093;
    uint32_t call400394;
    uint32_t call401695;
    uint32_t call402996;
    uint32_t ld405397;
    uint32_t ld405798;
    uint32_t add405899;
    uint32_t add4077100;
    uint32_t EAX_52_0101;
    uint32_t call4097102;
    uint32_t call4110103;
    uint32_t call4123104;
    uint32_t ld4161105;
    uint32_t ld4166106;
    uint32_t ld4171107;
    uint32_t ld4215_normal109;
    uint32_t ld4221_normal110;
    uint32_t ld4209111;
    uint32_t sel112;
    uint32_t EAX_66_0113;
    uint32_t call4271114;
    uint32_t call4284115;
    uint32_t call4297116;
    uint32_t ld4325117;
    uint32_t ld4329118;
    uint32_t ld4360_normal119;
    uint32_t ld4366_normal120;
    uint32_t ld4354121;
    uint32_t sel4398122;
    uint32_t EAX_82_0123;
    uint32_t call4418124;
    uint32_t call4431125;
    uint32_t call4444126;
    uint32_t ld4482128;
    uint32_t add4514129;
    uint32_t EAX_95_0130;
    uint32_t call4534131;
    uint32_t call4547132;
    uint32_t call4560133;
    uint32_t ld4610135;
    uint32_t add4643136;
    uint32_t EAX_109_0137;
    uint32_t call4663138;
    uint32_t call4676139;
    uint32_t call4689140;
    uint32_t ld4734142;
    uint32_t sub4766143;
    uint32_t EAX_123_0144;
    uint32_t call4786145;
    uint32_t call4799146;
    uint32_t call4812147;
    uint32_t ld4865149;
    uint32_t sub4898150;
    uint32_t EAX_137_0151;
    uint32_t call4918152;
    uint32_t call4931153;
    uint32_t call4944154;
    uint32_t ld4978156;
    uint32_t ld5039158;
    uint32_t ld5073159;
    uint32_t call5087160;
    uint32_t call5100161;
    uint32_t add5116162;
    uint32_t EAX_160_0163;
    uint32_t EAX_161_0164;
    uint32_t call5136165;
    uint32_t call5149166;
    uint32_t call5162167;
    uint32_t ld5208169;
    uint32_t ld5269171;
    uint32_t ld5303172;
    uint32_t call5317173;
    uint32_t call5330174;
    uint32_t add5346175;
    uint32_t EAX_185_0176;
    uint32_t EAX_186_0177;
    uint32_t call5366178;
    uint32_t call5379179;
    uint32_t call5392180;
    uint32_t ld5435182;
    uint32_t EAX_194_0183;
    uint32_t call5450184;
    uint32_t ld5493185;
    uint32_t ld5518186;
    uint32_t call5535187;
    uint32_t call5548188;
    uint32_t ld5582_normal189;
    uint32_t EBP_51_0190;
    uint32_t add5604191;
    uint32_t ld5610192;
    uint32_t sub5617193;
    uint32_t call5624194;
    uint32_t call5650195;
    uint32_t call5663196;
    uint32_t ld5783_normal198;
    uint32_t ld5722199;
    uint32_t call5735200;
    uint32_t ld5752201;
    uint32_t ld5783_local_unwind202;
    uint32_t ld5777203;
    uint32_t call5807204;
    uint32_t call5820205;
    uint32_t ld5855_normal206;
    uint32_t EBP_57_0207;
    uint32_t add5863208;
    uint32_t ld5878209;
    uint32_t sub5885210;
    uint32_t call5892211;
    uint32_t call5918212;
    uint32_t call5931213;
    uint32_t add5952214;
    uint32_t ld5990216;
    uint32_t call6003217;
    uint32_t call6029218;
    uint32_t call6042219;
    uint32_t add6063220;
    uint32_t ld6098222;
    uint32_t call6111223;
    uint32_t call6143224;
    uint32_t call6156225;
    uint32_t add6171226;
    uint32_t call6192227;
    uint32_t add6216228;
    uint32_t call6235229;
    uint32_t call6248230;
    uint32_t call6261231;
    uint32_t add6276232;
    uint32_t call6297233;
    uint32_t add6321234;
    uint32_t call6340235;
    uint32_t call6353236;
    uint32_t call6366237;
    uint32_t add6383238;
    uint32_t ld6420240;
    uint32_t add6477_normal241;
    uint32_t ld6441242;
    uint32_t call6454243;
    uint32_t call6493244;
    uint32_t call6506245;
    uint32_t add6521246;
    uint32_t call6542247;
    uint32_t add6566248;
    uint32_t add6578249;
    uint32_t EAX_314_0250;
    uint32_t call6598251;
    uint32_t call6611252;
    uint32_t call6624253;
    uint32_t call6659254;
    uint32_t ld6678255;
    uint32_t ld6706256;
    void* memptr6710257;
    uint32_t ld6711258;
    void* memptr6715259;
    uint32_t ld6716260;
    uint32_t ld6761_normal262;
    uint32_t ld13036_normal263;
    uint32_t add6788264;
    uint32_t add6800265;
    uint32_t EAX_333_0266;
    uint32_t call6820267;
    uint32_t call6833268;
    uint32_t call6846269;
    uint32_t call6881270;
    uint32_t add6931271;
    uint32_t add6943272;
    uint32_t EAX_352_0273;
    uint32_t call6963274;
    uint32_t call6976275;
    uint32_t call6989276;
    uint32_t call7024277;
    uint32_t add7074278;
    uint32_t add7086279;
    uint32_t EAX_368_0280;
    uint32_t call7106281;
    uint32_t call7119282;
    uint32_t call7132283;
    uint32_t ld7152284;
    uint32_t ld7218286;
    uint32_t ld7231287;
    uint32_t add7238288;
    uint32_t EAX_386_0289;
    uint32_t call7258290;
    uint32_t call7271291;
    uint32_t call7284292;
    uint32_t ld7336294;
    uint32_t add7369295;
    uint32_t EAX_400_0296;
    uint32_t call7389297;
    uint32_t call7402298;
    uint32_t call7415299;
    uint32_t call7428300;
    uint32_t call7441301;
    uint8_t DL_192_0_low302;
    uint32_t EDX_192_0303;
    uint32_t ECX_207_0304;
    uint32_t EAX_408_0305;
    uint32_t ld7469306;
    uint32_t add7470307;
    uint32_t ld7481308;
    uint32_t ld7488309;
    uint32_t ECX_224_0310;
    uint32_t EAX_433_0311;
    uint32_t add7491312;
    uint32_t ECX_225_0313;
    uint32_t EAX_435_0314;
    uint32_t add7496315;
    uint32_t call7512316;
    uint32_t call7525317;
    uint32_t call7538318;
    uint8_t CL_201_0_low319;
    uint32_t ESI_16_0320;
    uint32_t ECX_213_0321;
    uint32_t EAX_416_0322;
    uint32_t ld7582323;
    uint32_t add7607324;
    uint32_t EAX_424_0325;
    uint32_t add7614326;
    uint32_t call7649327;
    uint32_t call7662328;
    uint32_t call7675329;
    uint8_t DL_209_0_low330;
    uint32_t EDX_209_0331;
    uint32_t ECX_227_0332;
    uint32_t EAX_438_0333;
    uint32_t ld7705334;
    uint32_t add7706335;
    uint32_t ld7717336;
    uint32_t add7718337;
    uint32_t ld7729338;
    uint32_t ECX_245_0339;
    uint32_t EAX_466_0340;
    uint32_t add7733341;
    uint32_t ld7743342;
    uint32_t ld7750343;
    uint32_t ECX_247_0344;
    uint32_t EAX_471_0345;
    uint32_t add7753346;
    uint32_t ECX_248_0347;
    uint32_t EAX_473_0348;
    uint32_t add7758349;
    uint32_t call7774350;
    uint32_t call7787351;
    uint32_t call7800352;
    uint8_t CL_221_0_low353;
    uint32_t ESI_23_0354;
    uint32_t ECX_233_0355;
    uint32_t EAX_446_0356;
    uint32_t ld7904_local_unwind357;
    uint32_t ld7910_local_unwind358;
    uint32_t ld7844359;
    uint32_t ld7904_normal360;
    uint32_t ld7910_normal361;
    uint32_t ld7868362;
    uint32_t add7890363;
    uint32_t EAX_457_0364;
    uint32_t add7897365;
    uint32_t call7951366;
    uint32_t call7964367;
    uint32_t call7977368;
    uint8_t DL_228_0_low369;
    uint32_t EDX_228_0370;
    uint32_t ECX_250_0371;
    uint32_t EAX_478_0372;
    uint32_t ld8031_normal373;
    uint32_t ld8037_normal374;
    uint32_t EAX_488_0375;
    uint32_t t74_204_0376;
    uint32_t add8040377;
    uint32_t call8056378;
    uint32_t call8069379;
    uint32_t call8082380;
    uint8_t CL_247_0_low381;
    uint32_t ESI_32_0382;
    uint32_t ECX_259_0383;
    uint32_t EAX_489_0384;
    uint32_t ld8131_normal385;
    uint32_t ld8137_normal386;
    uint32_t t74_207_0387;
    uint32_t EBP_100_0388;
    uint32_t ld8164389;
    uint32_t add8179390;
    uint32_t call8194391;
    uint32_t call8207392;
    uint32_t call8220393;
    uint8_t DL_243_0_low394;
    uint32_t EDX_243_0395;
    uint32_t ECX_268_0396;
    uint32_t EAX_505_0397;
    uint32_t ld8295_normal398;
    uint32_t ld8301_normal399;
    uint32_t ld8273400;
    uint32_t ld8314_normal401;
    uint32_t ld8320_normal402;
    uint32_t EAX_520_0403;
    uint32_t t74_215_0404;
    uint32_t add8323405;
    uint32_t call8338406;
    uint32_t call8351407;
    uint32_t call8364408;
    uint8_t DL_252_0_low409;
    uint32_t EDX_252_0410;
    uint32_t ESI_37_0411;
    uint32_t ECX_279_0412;
    uint32_t EAX_521_0413;
    uint32_t ld8397414;
    uint32_t EAX_524_0415;
    uint32_t call8410416;
    uint32_t add8420417;
    uint32_t ld8433418;
    uint32_t ld8440419;
    uint32_t ECX_297_0420;
    uint32_t EAX_547_0421;
    uint32_t add8441422;
    uint32_t add8442423;
    uint32_t call8447424;
    uint32_t call8460425;
    uint8_t DL_258_0_low426;
    uint32_t EDX_258_0427;
    uint32_t ESI_39_0428;
    uint32_t ECX_285_0429;
    uint32_t EAX_530_0430;
    uint32_t ld8509431;
    uint32_t EAX_538_0432;
    uint32_t call8523433;
    uint32_t add8567434;
    uint32_t add8568435;
    uint32_t call8592436;
    uint32_t call8605437;
    uint8_t DL_270_0_low438;
    uint32_t EDX_270_0439;
    uint32_t ECX_300_0440;
    uint32_t EAX_551_0441;
    uint32_t ld8638442;
    uint32_t EAX_554_0443;
    uint32_t call8651444;
    uint32_t add8662445;
    uint32_t ld8673446;
    uint32_t add8674447;
    uint32_t ld8685448;
    uint32_t ECX_319_0449;
    uint32_t EAX_581_0450;
    uint32_t add8688451;
    uint32_t ld8698452;
    uint32_t ld8705453;
    uint32_t ECX_321_0454;
    uint32_t EAX_586_0455;
    uint32_t add8707456;
    uint32_t call8712457;
    uint32_t call8725458;
    uint8_t DL_276_0_low459;
    uint32_t EDX_276_0460;
    uint32_t ESI_45_0461;
    uint32_t ECX_306_0462;
    uint32_t EAX_560_0463;
    uint32_t ld8861_local_unwind464;
    uint32_t ld8867_local_unwind465;
    uint32_t ld8774466;
    uint32_t EAX_571_0467;
    uint32_t call8788468;
    uint32_t ld8861_normal469;
    uint32_t ld8867_normal470;
    uint32_t ld8826471;
    uint32_t add8853472;
    uint32_t add8854473;
    uint32_t call8897474;
    uint32_t call8910475;
    uint32_t ld8945_normal476;
    uint32_t add8946_normal477;
    uint32_t EAX_593_0478;
    uint32_t EBP_116_0479;
    uint32_t add8953480;
    uint32_t sub8960481;
    uint32_t call8967482;
    uint32_t call8980483;
    uint32_t call8993484;
    uint32_t ld9028_normal485;
    uint32_t EBP_117_0486;
    uint32_t ld9055487;
    uint32_t call9070488;
    uint32_t call9096489;
    uint32_t call9109490;
    uint32_t ld9164_normal491;
    uint32_t ld9142492;
    uint32_t ld9177_normal493;
    uint32_t add9178_normal494;
    uint32_t EAX_622_0495;
    uint32_t EBP_121_0496;
    uint32_t add9185497;
    uint32_t sub9192498;
    uint32_t call9199499;
    uint32_t call9212500;
    uint32_t call9225501;
    uint32_t ld9250502;
    uint32_t ld9267503;
    uint32_t ld9273504;
    uint32_t add9274505;
    uint32_t EAX_633_0506;
    uint32_t call9285507;
    uint32_t EAX_635_0508;
    uint32_t call9306509;
    uint32_t call9320510;
    uint32_t ld9340511;
    uint32_t ld9369512;
    uint32_t EAX_643_0513;
    uint32_t call9388514;
    uint32_t EAX_646_0515;
    uint32_t call9409516;
    uint32_t call9422517;
    uint32_t ld9443518;
    uint32_t ld9460519;
    uint32_t ld9468520;
    uint32_t add9469521;
    uint32_t add9476522;
    uint32_t ld9487523;
    uint32_t EAX_662_0524;
    uint32_t add9490525;
    uint32_t EAX_664_0526;
    uint32_t call9500527;
    uint32_t EAX_666_0528;
    uint32_t call9521529;
    uint32_t call9535530;
    uint32_t ld9555531;
    uint32_t ld9591_local_unwind532;
    uint32_t ld9585533;
    uint32_t EAX_674_0534;
    uint32_t call9604535;
    uint32_t EAX_677_0536;
    uint32_t call9638537;
    uint32_t call9651538;
    uint32_t ld9672539;
    uint32_t ld9705_normal540;
    uint32_t add9706_normal541;
    uint32_t EAX_690_0542;
    uint32_t EAX_691_0543;
    uint32_t call9717544;
    uint32_t EAX_693_0545;
    uint32_t call9738546;
    uint32_t call9752547;
    uint32_t ld9772548;
    uint32_t ld9805_normal549;
    uint32_t EBP_139_0550;
    uint32_t ld9832551;
    uint32_t EAX_708_0552;
    uint32_t call9851553;
    uint32_t EAX_710_0554;
    uint32_t call9872555;
    uint32_t call9886556;
    uint32_t ld9906557;
    uint32_t ld9960_normal558;
    uint32_t ld9938559;
    uint32_t ld9973_normal560;
    uint32_t add9974_normal561;
    uint32_t EAX_724_0562;
    uint32_t EAX_725_0563;
    uint32_t call9985564;
    uint32_t EAX_727_0565;
    uint32_t call10006566;
    uint32_t call10020567;
    uint32_t call1004113782568;
    uint32_t ld10106_normal569;
    uint32_t ld10078570;
    uint32_t call10091571;
    uint32_t call10125572;
    uint32_t call10138573;
    uint32_t EDI_1_0574;
    uint32_t ESI_50_0575;
    uint32_t call1017113783576;
    uint32_t ld10248_normal577;
    uint32_t ld10206578;
    uint32_t call10219579;
    uint32_t add10230580;
    uint32_t add10237581;
    uint32_t call10266582;
    uint32_t call10279583;
    uint32_t ld10304584;
    uint32_t ld10363_normal585;
    uint32_t ld10335586;
    uint32_t call10348587;
    uint32_t call10382588;
    uint32_t call10395589;
    uint32_t call1042113784590;
    uint32_t ld10484_normal591;
    uint32_t ld10490_normal592;
    uint32_t ld10458593;
    uint32_t call1046513785594;
    uint32_t ESI_55_0595;
    uint32_t ld10553_normal596;
    uint32_t ld10525597;
    uint32_t call10538598;
    uint32_t call10572599;
    uint32_t call10585600;
    uint32_t call1061113786601;
    uint32_t ld10708_normal602;
    uint32_t ld10716_normal603;
    uint32_t ld10649604;
    uint32_t ld10730_normal605;
    uint32_t ld10679606;
    uint32_t call10692607;
    uint32_t call10749608;
    uint32_t call10762609;
    uint32_t ld10797610;
    uint32_t ld10802611;
    uint32_t ld10807612;
    uint32_t ld10832614;
    uint32_t ld10851615;
    uint32_t ld10906_normal616;
    uint32_t ld10876617;
    uint32_t EAX_808_0618;
    uint32_t call10891619;
    uint32_t call10925620;
    uint32_t call10938621;
    uint32_t ld11020_normal622;
    uint32_t ld11051_normal_normal623;
    uint32_t ld10979624;
    uint32_t call10992625;
    uint32_t call11076626;
    uint32_t call11089627;
    uint32_t call11102628;
    uint32_t call11115629;
    uint32_t ld11150630;
    uint32_t ld11155631;
    uint32_t ld11160632;
    uint32_t ld11185634;
    uint32_t ld11200635;
    uint32_t ld11223636;
    uint32_t ld11228637;
    uint32_t ld11233638;
    uint32_t ld11258640;
    uint32_t add11272641;
    uint32_t EAX_840_0642;
    uint32_t EAX_841_0643;
    uint32_t call11292644;
    uint32_t call11305645;
    uint32_t call11318646;
    uint32_t ld11338647;
    uint32_t ld11362648;
    uint32_t ld11367649;
    uint32_t ld11372650;
    uint32_t ld11396652;
    uint32_t add11403653;
    uint32_t EAX_853_0654;
    uint32_t call11423655;
    uint32_t call11436656;
    uint32_t call11449657;
    uint32_t call11462658;
    uint32_t call11475659;
    uint32_t ld11497660;
    uint32_t call11502661;
    uint32_t and11521662;
    uint32_t call11540663;
    void* memptr11559664;
    double call1156913791665;
    double x87_narrow666;
    uint64_t v667;
    void* memptr11591668;
    double call1160113792669;
    double x87_narrow11614670;
    uint64_t v671;
    uint32_t ld11625672;
    uint32_t add11627673;
    uint32_t ld11633674;
    uint32_t EDI_10_0675;
    uint32_t ESI_67_0676;
    uint32_t add11642677;
    uint32_t ld11648678;
    uint32_t EDI_12_0679;
    uint32_t ESI_70_0680;
    uint32_t call11663681;
    uint32_t call11676682;
    uint32_t ld11693683;
    uint32_t call11711684;
    uint32_t call11724685;
    uint32_t ld11766_normal686;
    uint32_t ld11788_normal687;
    uint32_t ld11793_normal688;
    uint32_t ld11798_normal689;
    uint32_t ld11759691;
    uint32_t add11824692;
    uint32_t EAX_887_0693;
    uint32_t call11844694;
    uint32_t call11857695;
    uint32_t call11870696;
    uint32_t ld11904697;
    uint32_t ld11909698;
    uint32_t ld11914699;
    uint32_t ld11956_normal701;
    uint32_t ld11978_normal702;
    uint32_t ld11983_normal703;
    uint32_t ld11988_normal704;
    uint32_t ld11949706;
    uint32_t add12014707;
    uint32_t EAX_899_0708;
    uint32_t call12034709;
    uint32_t call12047710;
    uint32_t call12060711;
    uint32_t ld12083712;
    uint32_t ld12104_normal713;
    uint32_t ld12116_normal714;
    uint32_t ld12120_normal715;
    uint32_t ld12126_normal716;
    uint32_t ld12131_normal717;
    uint32_t ld12142_normal718;
    uint32_t ld12098719;
    uint32_t add12156720;
    uint32_t ld12167721;
    uint32_t ESI_76_0722;
    uint32_t EAX_916_0723;
    uint32_t call12182724;
    uint32_t call12195725;
    uint32_t call12208726;
    uint32_t ld12232727;
    uint32_t ld12236728;
    uint32_t ld12240729;
    uint32_t ld12251730;
    uint32_t ld12284_normal731;
    uint32_t ld12296_normal732;
    uint32_t ld12300_normal733;
    uint32_t ld12305_normal734;
    uint32_t ld12316_normal735;
    uint32_t ld12272736;
    uint32_t add12330737;
    uint32_t ld12341738;
    uint32_t ESI_79_0739;
    uint32_t EAX_936_0740;
    uint32_t call12356741;
    uint32_t call12369742;
    uint32_t call12382743;
    uint32_t ld12398744;
    uint32_t ld12402745;
    uint32_t ld12406746;
    uint32_t ld12454_normal747;
    uint32_t ld12466_normal748;
    uint32_t ld12470_normal749;
    uint32_t ld12475_normal750;
    uint32_t ld12488_normal_normal751;
    uint32_t ld12494_normal_normal752;
    uint32_t ld12428753;
    uint32_t add12515754;
    uint32_t EAX_957_0755;
    uint32_t call12535756;
    uint32_t call12548757;
    uint32_t call12561758;
    uint32_t ld12588759;
    uint32_t ld12593760;
    uint32_t ld12598761;
    uint32_t ld12652_normal763;
    uint32_t ld12674_normal764;
    uint32_t ld12679_normal765;
    uint32_t ld12684_normal766;
    uint32_t ld12709_normal_normal768;
    uint32_t ld12632769;
    uint32_t add12730770;
    uint32_t EAX_976_0771;
    uint32_t call12750772;
    uint32_t call12763773;
    uint32_t call12774774;
    uint32_t call12784775;
    uint32_t call12796776;
    uint32_t ld12851778;
    uint32_t add12862779;
    uint32_t ld12877780;
    uint32_t ld12900_normal781;
    uint32_t ld12942782;
    uint32_t ld12964783;
    void* memptr12968784;
    uint32_t ld12969785;
    void* memptr12973786;
    uint32_t ld12974787;
    uint32_t ld13010_normal789;
    uint32_t ld13061790;
    uint32_t EBP_201_0792;
    uint32_t ESP_933_0793;
    uint32_t ld13103794;
    uint32_t add13111795;
    uint32_t sub13113796;
    uint32_t add13117797;
    uint32_t call1313013801798;
    uint32_t ld3663799;
    uint32_t ld12900800;
    uint32_t add6477801;
    uint32_t ld8031802;
    uint32_t ld8037803;
    uint32_t ld8314804;
    uint32_t ld8320805;
    uint32_t ld8945806;
    uint32_t add8946807;
    uint32_t ld9177808;
    uint32_t add9178809;
    uint32_t ld9705810;
    uint32_t add9706811;
    uint32_t ld9973812;
    uint32_t add9974813;
    uint32_t ld10106814;
    uint32_t ld10248815;
    uint32_t ld10363816;
    uint32_t ld10553817;
    uint32_t ld10730818;
    uint32_t ld10906819;
    uint32_t ld11051_nested820;
    uint32_t ld11020821;
    uint32_t ld11051_normal822;
    uint32_t ld11051823;
    uint32_t ld4215824;
    uint32_t ld4360825;
    uint32_t ld5582826;
    uint32_t ld5855827;
    uint32_t ld8131828;
    uint32_t ld8137829;
    uint32_t ld9028830;
    uint32_t ld9805831;
    uint32_t ld10484832;
    uint32_t ld11793833;
    uint32_t ld11798834;
    uint32_t ld11983836;
    uint32_t ld11988837;
    uint32_t ld12120839;
    uint32_t ld12131840;
    uint32_t ld12278841;
    uint32_t ld12300842;
    uint32_t ld12305843;
    uint32_t ld12494_nested844;
    uint32_t ld12435845;
    uint32_t ld12470846;
    uint32_t ld12475847;
    uint32_t ld12494_normal848;
    uint32_t ld12494849;
    uint32_t ld12709_nested850;
    uint32_t ld12679851;
    uint32_t ld12684852;
    uint32_t ld12709_normal854;
    uint32_t ld12709855;
    uint32_t ld13036856;
    uint32_t ld13156857;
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
    volatile unsigned char seh_inner_normal858;
    volatile unsigned char seh_inner_normal859;
    volatile unsigned char seh_inner_normal860;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    frame0.var_m78 = -2;
    ld354762 = 0;
    for (unsigned image_byte861 = 0; image_byte861 < 4; ++image_byte861)
        ((uint8_t*)&ld354762)[image_byte861] = ((volatile uint8_t*)(unk_400000 + 36868))[image_byte861];
    frame0.var_m8 = (ld354762 ^ (uint32_t)(uintptr_t)(&frame0.var_m74));
    goto L_bb_1;
L_bb_1:
    frame0.var_m54 = 1;
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7120U);
    call63 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7120U));
    frame0.var_m58 = 0;
    frame0.var_mB0 = 0xFFF;
    frame0.var_m5C = (uint32_t)(uintptr_t)(&frame0.var_m4C);
    memptr359564 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 40));
    *(uint32_t *)memptr359564 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU);
    call359665 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x713CU));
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
seh_cleanup909:
            goto seh_cleanup910;
seh_cleanup910:
            ld3663799 = frame0.var_m4C;
            if (((unsigned)frame0.var_m64 != 0)) {
                goto seh_cleanup911;
            } else {
                goto seh_cleanup913;
            }
seh_cleanup911:
            goto seh_cleanup912;
seh_cleanup912:
            goto seh_cleanup_done914;
seh_cleanup913:
            frame0.var_m4C = (ld3663799 + 1);
            goto seh_cleanup912;
seh_cleanup_done914:;
        }
    }
L_bb_6_normal:
    ld3663_normal66 = frame0.var_m4C;
    if (((unsigned)frame0.var_m64 != 0)) {
        goto L_bb_3_finally_after;
    } else {
        goto L_bb_7_normal;
    }
L_bb_7_normal:
    frame0.var_m4C = (ld3663_normal66 + 1);
    goto L_bb_3_finally_after;
L_bb_3_finally_after:
    ld363867 = frame0.var_m4C;
    goto L_bb_4;
L_bb_4:
    if (((unsigned)ld363867 == 2)) {
        goto L_bb_9;
    } else {
        goto L_bb_5;
    }
L_bb_5:
    *(uint32_t *)((char*)&frame0 + 44) = ld363867;
    memptr364868 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 40));
    *(uint32_t *)memptr364868 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call364969 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_10;
L_bb_9:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call368170 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_10;
L_bb_10:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x716CU);
    call369471 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x716CU));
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
    add372772 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_21_073 = add372772;
    goto L_bb_15;
L_seh_try_end_1_1:
    __try {
        EAX_21_073 = 1;
        goto L_bb_15;
    } __except ((int32_t)sub_401530_seh_filter_4199973((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_13;
    }
L_bb_15:
    if (((unsigned)EAX_21_073 == 1)) {
        goto L_bb_17;
    } else {
        goto L_bb_16;
    }
L_bb_16:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_21_073;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call374774 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_18;
L_bb_17:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call376075 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_18;
L_bb_18:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x717CU);
    call377376 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x717CU));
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
        ld380777 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld381278 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld381779 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld380777, ld381278, (const uintptr_t *)(uintptr_t)(ld381779));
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
    ld384081 = frame0.var_m4C;
    EAX_31_083 = ld384081;
    goto L_bb_23;
L_bb_22:
    sub385482 = frame0.var_m4C - 1;
    frame0.var_m4C -= 1;
    EAX_31_083 = sub385482;
    goto L_bb_23;
L_bb_23:
    if (((unsigned)EAX_31_083 == (unsigned)-1)) {
        goto L_bb_25;
    } else {
        goto L_bb_24;
    }
L_bb_24:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_31_083;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call387484 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_26;
L_bb_25:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call388785 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_26;
L_bb_26:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x718CU);
    call390086 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x718CU));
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
        ld393487 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld393988 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld394489 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld393487, ld393988, (const uintptr_t *)(uintptr_t)(ld394489));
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
    ld396991 = frame0.var_m4C;
    EAX_41_093 = ld396991;
    goto L_bb_31;
L_bb_30:
    add398392 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_41_093 = add398392;
    goto L_bb_31;
L_bb_31:
    if (((unsigned)EAX_41_093 == 2)) {
        goto L_bb_33;
    } else {
        goto L_bb_32;
    }
L_bb_32:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_41_093;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call400394 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_34;
L_bb_33:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call401695 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_34;
L_bb_34:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x719CU);
    call402996 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x719CU));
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
        ld405397 = *((uint32_t volatile*)(&frame0.var_m58));
        ld405798 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld405397))));
        add405899 = ld405798 + 1;
        frame0.var_m4C = add405899;
        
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
    add4077100 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_52_0101 = add4077100;
    goto L_bb_39;
L_seh_try_end_4_1:
    __try {
        EAX_52_0101 = add405899;
        goto L_bb_39;
    } __except ((int32_t)sub_401530_seh_filter_4200315((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_37;
    }
L_bb_39:
    if (((unsigned)EAX_52_0101 == 2)) {
        goto L_bb_41;
    } else {
        goto L_bb_40;
    }
L_bb_40:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_52_0101;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call4097102 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_42;
L_bb_41:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call4110103 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_42;
L_bb_42:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71ACU);
    call4123104 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71ACU));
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
            ld4161105 = *((uint32_t volatile*)(&frame0.var_mFC));
            ld4166106 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            ld4171107 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
            RaiseException(-1073741675, ld4161105, ld4166106, (const uintptr_t *)(uintptr_t)(ld4171107));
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
seh_cleanup916:
                goto seh_cleanup917;
seh_cleanup917:
                ld4215824 = frame0.var_m4C;
                if (((unsigned)frame0.var_m68 == 0)) {
                    goto seh_cleanup918;
                } else {
                    goto seh_cleanup920;
                }
seh_cleanup918:
                goto seh_cleanup919;
seh_cleanup919:
                goto seh_cleanup_done921;
seh_cleanup920:
                frame0.var_m4C = (ld4215824 + 1);
                goto seh_cleanup919;
seh_cleanup_done921:;
            }
        }
L_bb_47_normal:
        ld4215_normal109 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld4221_normal110 = *((uint32_t volatile*)(&frame0.var_m68));
        if (((unsigned)ld4221_normal110 == 0)) {
            goto L_bb_45_finally_after;
        } else {
            goto L_bb_48_normal;
        }
L_bb_48_normal:
        frame0.var_m4C = (ld4215_normal109 + 1);
        goto L_bb_45_finally_after;
L_bb_45_finally_after:
        ld4209111 = *((uint32_t volatile*)(&frame0.var_m4C));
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
    sel112 = ((unsigned)frame0.var_m4C == 2) ? 3 : frame0.var_m4C;
    frame0.var_m4C = sel112;
    EAX_66_0113 = sel112;
    goto L_bb_53;
L_seh_try_end_5_1:
    __try {
        EAX_66_0113 = ld4209111;
        goto L_bb_53;
    } __except ((int32_t)sub_401530_seh_filter_4200474((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_51;
    }
L_bb_53:
    if (((unsigned)EAX_66_0113 == 3)) {
        goto L_bb_55;
    } else {
        goto L_bb_54;
    }
L_bb_54:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_66_0113;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call4271114 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_56;
L_bb_55:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call4284115 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_56;
L_bb_56:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71BCU);
    call4297116 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71BCU));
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
            ld4325117 = *((uint32_t volatile*)(&frame0.var_m58));
            ld4329118 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4325117))));
            frame0.var_m4C = (ld4329118 + 1);
            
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
seh_cleanup923:
                goto seh_cleanup924;
seh_cleanup924:
                ld4360825 = frame0.var_m4C;
                if (((unsigned)frame0.var_m6C == 0)) {
                    goto seh_cleanup925;
                } else {
                    goto seh_cleanup927;
                }
seh_cleanup925:
                goto seh_cleanup926;
seh_cleanup926:
                goto seh_cleanup_done928;
seh_cleanup927:
                frame0.var_m4C = (ld4360825 + 1);
                goto seh_cleanup926;
seh_cleanup_done928:;
            }
        }
L_bb_61_normal:
        ld4360_normal119 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld4366_normal120 = *((uint32_t volatile*)(&frame0.var_m6C));
        if (((unsigned)ld4366_normal120 == 0)) {
            goto L_bb_59_finally_after;
        } else {
            goto L_bb_62_normal;
        }
L_bb_62_normal:
        frame0.var_m4C = (ld4360_normal119 + 1);
        goto L_bb_59_finally_after;
L_bb_59_finally_after:
        ld4354121 = *((uint32_t volatile*)(&frame0.var_m4C));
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
    sel4398122 = ((unsigned)frame0.var_m4C == 2) ? 3 : frame0.var_m4C;
    frame0.var_m4C = sel4398122;
    EAX_82_0123 = sel4398122;
    goto L_bb_67;
L_seh_try_end_7_1:
    __try {
        EAX_82_0123 = ld4354121;
        goto L_bb_67;
    } __except ((int32_t)sub_401530_seh_filter_4200635((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_65;
    }
L_bb_67:
    if (((unsigned)EAX_82_0123 == 3)) {
        goto L_bb_69;
    } else {
        goto L_bb_68;
    }
L_bb_68:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_82_0123;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call4418124 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_70;
L_bb_69:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call4431125 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_70;
L_bb_70:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71CCU);
    call4444126 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71CCU));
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
    ld4482128 = frame0.var_m4C;
    EAX_95_0130 = ld4482128;
    goto L_bb_75;
L_bb_74:
    add4514129 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_95_0130 = add4514129;
    goto L_bb_75;
L_bb_75:
    if (((unsigned)EAX_95_0130 == 2)) {
        goto L_bb_77;
    } else {
        goto L_bb_76;
    }
L_bb_76:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_95_0130;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call4534131 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_78;
L_bb_77:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call4547132 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_78;
L_bb_78:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71DCU);
    call4560133 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71DCU));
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
    ld4610135 = frame0.var_m4C;
    EAX_109_0137 = ld4610135;
    goto L_bb_83;
L_bb_82:
    add4643136 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_109_0137 = add4643136;
    goto L_bb_83;
L_bb_83:
    if (((unsigned)EAX_109_0137 == 2)) {
        goto L_bb_85;
    } else {
        goto L_bb_84;
    }
L_bb_84:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_109_0137;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call4663138 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_86;
L_bb_85:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call4676139 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_86;
L_bb_86:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71ECU);
    call4689140 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71ECU));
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
    ld4734142 = frame0.var_m4C;
    EAX_123_0144 = ld4734142;
    goto L_bb_91;
L_bb_90:
    sub4766143 = frame0.var_m4C - 1;
    frame0.var_m4C -= 1;
    EAX_123_0144 = sub4766143;
    goto L_bb_91;
L_bb_91:
    if (((unsigned)EAX_123_0144 == 0x62)) {
        goto L_bb_93;
    } else {
        goto L_bb_92;
    }
L_bb_92:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_123_0144;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call4786145 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_94;
L_bb_93:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call4799146 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_94;
L_bb_94:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71FCU);
    call4812147 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71FCU));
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
    ld4865149 = frame0.var_m4C;
    EAX_137_0151 = ld4865149;
    goto L_bb_99;
L_bb_98:
    sub4898150 = frame0.var_m4C - 1;
    frame0.var_m4C -= 1;
    EAX_137_0151 = sub4898150;
    goto L_bb_99;
L_bb_99:
    if (((unsigned)EAX_137_0151 == 0x62)) {
        goto L_bb_101;
    } else {
        goto L_bb_100;
    }
L_bb_100:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_137_0151;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call4918152 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_102;
L_bb_101:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call4931153 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_102;
L_bb_102:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x720CU);
    call4944154 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x720CU));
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
    ld4978156 = frame0.var_m4C;
    EAX_161_0164 = ld4978156;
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
    ld5039158 = frame0.var_m4C;
    EAX_160_0163 = ld5039158;
    goto L_bb_114;
L_bb_110:
    ld5073159 = frame0.var_m4C;
    if (((unsigned)ld5073159 == 1)) {
        goto L_bb_112;
    } else {
        goto L_bb_111;
    }
L_bb_111:
    *(uint32_t *)((char*)&frame0 + 44) = ld5073159;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call5087160 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_113;
L_bb_112:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x721CU);
    call5100161 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x721CU));
    goto L_bb_113;
L_bb_113:
    add5116162 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_160_0163 = add5116162;
    goto L_bb_114;
L_bb_114:
    EAX_161_0164 = EAX_160_0163;
    goto L_bb_115;
L_bb_115:
    if (((unsigned)EAX_161_0164 == 2)) {
        goto L_bb_117;
    } else {
        goto L_bb_116;
    }
L_bb_116:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_161_0164;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call5136165 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_118;
L_bb_117:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call5149166 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_118;
L_bb_118:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x722CU);
    call5162167 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x722CU));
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
    ld5208169 = frame0.var_m4C;
    EAX_186_0177 = ld5208169;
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
    ld5269171 = frame0.var_m4C;
    EAX_185_0176 = ld5269171;
    goto L_bb_130;
L_bb_126:
    ld5303172 = frame0.var_m4C;
    if (((unsigned)ld5303172 == 1)) {
        goto L_bb_128;
    } else {
        goto L_bb_127;
    }
L_bb_127:
    *(uint32_t *)((char*)&frame0 + 44) = ld5303172;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call5317173 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_129;
L_bb_128:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x721CU);
    call5330174 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x721CU));
    goto L_bb_129;
L_bb_129:
    add5346175 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_185_0176 = add5346175;
    goto L_bb_130;
L_bb_130:
    EAX_186_0177 = EAX_185_0176;
    goto L_bb_131;
L_bb_131:
    if (((unsigned)EAX_186_0177 == 2)) {
        goto L_bb_133;
    } else {
        goto L_bb_132;
    }
L_bb_132:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_186_0177;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call5366178 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_134;
L_bb_133:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call5379179 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_134;
L_bb_134:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x723CU);
    call5392180 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x723CU));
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
    ld5435182 = frame0.var_m4C;
    EAX_194_0183 = ld5435182;
    goto L_bb_139;
L_bb_139:
    if (((unsigned)EAX_194_0183 == 2)) {
        goto L_bb_145;
    } else {
        goto L_bb_140;
    }
L_bb_140:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_194_0183;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call5450184 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_146;
L_bb_142:
    neverd_seh_normal = 0;
    __try {
        ld5493185 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld5493185 + 1);
        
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
    ld5518186 = frame0.var_m4C;
    EAX_194_0183 = ld5518186;
    goto L_bb_139;
L_bb_145:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call5535187 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_146;
L_bb_146:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x724CU);
    call5548188 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x724CU));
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
seh_cleanup931:
                goto seh_cleanup932;
seh_cleanup932:
                ld5582826 = frame0.var_m4C;
                goto seh_cleanup933;
seh_cleanup933:
                frame0.var_m4C = (ld5582826 + 1);
                EBP_51_0190 = (uint32_t)(uintptr_t)(&frame0.var_m74);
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
        ld5582_normal189 = *((uint32_t volatile*)(&frame0.var_m4C));
        goto L_bb_151_normal;
L_bb_151_normal:
        frame0.var_m4C = (ld5582_normal189 + 1);
        EBP_51_0190 = (uint32_t)(uintptr_t)(&frame0.var_m74);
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
    add5604191 = ((((EBP_51_0190 + -124) - 4) - 4) - 4) + 0xC;
    ld5610192 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0190 + 0x28))));
    if (((unsigned)ld5610192 == 3)) {
        goto L_bb_156;
    } else {
        goto L_bb_154;
    }
L_bb_154:
    sub5617193 = add5604191 - 4;
    *(uint32_t *)((void*)sub5617193) = ld5610192;
    *(uint32_t *)((void*)(sub5617193 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call5624194 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_157;
L_bb_156:
    *(uint32_t *)((void*)(add5604191 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call5650195 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_157;
L_bb_157:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x725CU);
    call5663196 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x725CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0190 + 0x28)))) = 0;
    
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
                *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_51_0190 + 0x28))) = 1;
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
        ld5783_normal198 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld5783_normal198 + 1);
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
    ld5722199 = frame0.var_m4C;
    if (((unsigned)ld5722199 == 4)) {
        goto L_bb_171;
    } else {
        goto L_bb_165;
    }
L_bb_165:
    *(uint32_t *)((char*)&frame0 + 44) = ld5722199;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call5735200 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_172;
L_bb_167:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld5752201 = *((uint32_t volatile*)(&frame0.var_m4C));
            frame0.var_m4C = (ld5752201 + 1);
            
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
        ld5783_local_unwind202 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld5783_local_unwind202 + 1);
        goto L_bb_168;
L_bb_168:
        ld5777203 = *((uint32_t volatile*)(&frame0.var_m4C));
        neverd_seh_normal = 1;
        goto L_bb_163;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m4C += 1;
        }
    }
L_bb_171:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call5807204 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_172;
L_bb_172:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x726CU);
    call5820205 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x726CU));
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
seh_cleanup938:
                goto seh_cleanup939;
seh_cleanup939:
                ld5855827 = frame0.var_m4C;
                goto seh_cleanup940;
seh_cleanup940:
                frame0.var_m4C = (ld5855827 + 1);
                EBP_57_0207 = (uint32_t)(uintptr_t)(&frame0.var_m74);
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
        ld5855_normal206 = *((uint32_t volatile*)(&frame0.var_m4C));
        goto L_bb_177_normal;
L_bb_177_normal:
        frame0.var_m4C = (ld5855_normal206 + 1);
        EBP_57_0207 = (uint32_t)(uintptr_t)(&frame0.var_m74);
        goto L_bb_178;
L_bb_178:
        add5863208 = EBP_57_0207 + -124;
        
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
    ld5878209 = *(uint32_t *)((void*)(EBP_57_0207 + 0x28));
    goto L_bb_181;
L_bb_181:
    if (((unsigned)ld5878209 == 3)) {
        goto L_bb_184;
    } else {
        goto L_bb_182;
    }
L_bb_182:
    sub5885210 = add5863208 - 4;
    *(uint32_t *)((void*)sub5885210) = ld5878209;
    *(uint32_t *)((void*)(sub5885210 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call5892211 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_185;
L_bb_184:
    *(uint32_t *)((void*)(add5863208 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call5918212 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_185;
L_bb_185:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x727CU);
    call5931213 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x727CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_186;
L_bb_186:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28))) = 1;
        add5952214 = EBP_57_0207 + 0x28;
        *(uint32_t*)((char*)&frame0 + 44) = add5952214;
        *(uint32_t*)((char*)&frame0 + 40) = -1073741819;
        sub_401270(-1073741819, add5952214);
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
    ld5990216 = *(uint32_t *)((void*)(EBP_57_0207 + 0x28));
    goto L_bb_188;
L_bb_188:
    if (((unsigned)ld5990216 == 4)) {
        goto L_bb_191;
    } else {
        goto L_bb_189;
    }
L_bb_189:
    *(uint32_t *)((char*)&frame0 + 44) = ld5990216;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call6003217 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_192;
L_bb_191:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call6029218 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_192;
L_bb_192:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x728CU);
    call6042219 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x728CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_193;
L_bb_193:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28))) = 1;
        add6063220 = EBP_57_0207 + 0x28;
        *(uint32_t*)((char*)&frame0 + 44) = add6063220;
        sub_401490(add6063220);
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
    ld6098222 = *(uint32_t *)((void*)(EBP_57_0207 + 0x28));
    if (((unsigned)ld6098222 == 5)) {
        goto L_bb_196;
    } else {
        goto L_bb_194;
    }
L_bb_194:
    *(uint32_t *)((char*)&frame0 + 44) = ld6098222;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call6111223 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_197;
L_bb_196:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call6143224 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_197;
L_bb_197:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x729CU);
    call6156225 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x729CU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28)))) = 0;
    add6171226 = EBP_57_0207 + 0x2C;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U);
    frame0.var_mFC = -2;
    frame0.var_m100 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m104 = 3;
    frame0.var_m108 = add6171226;
    call6192227 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6171226), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U));
    goto L_bb_198;
L_bb_198:
    if (((unsigned)call6192227 == 0)) {
        goto L_bb_794;
    } else {
        goto L_bb_199;
    }
L_bb_199:
    add6216228 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28)))) = add6216228;
    if (((unsigned)add6216228 == 2)) {
        goto L_bb_201;
    } else {
        goto L_bb_200;
    }
L_bb_200:
    *(uint32_t *)((char*)&frame0 + 44) = add6216228;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call6235229 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_202;
L_bb_201:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call6248230 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_202;
L_bb_202:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72ACU);
    call6261231 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72ACU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28)))) = 0;
    add6276232 = EBP_57_0207 + 0x2C;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U);
    frame0.var_mFC = -2;
    frame0.var_m100 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m104 = 3;
    frame0.var_m108 = add6276232;
    call6297233 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6276232), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U));
    goto L_bb_203;
L_bb_203:
    if (((unsigned)call6297233 == 0)) {
        goto L_bb_795;
    } else {
        goto L_bb_204;
    }
L_bb_204:
    add6321234 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28)))) = add6321234;
    if (((unsigned)add6321234 == 3)) {
        goto L_bb_206;
    } else {
        goto L_bb_205;
    }
L_bb_205:
    *(uint32_t *)((char*)&frame0 + 44) = add6321234;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call6340235 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_207;
L_bb_206:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call6353236 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_207;
L_bb_207:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72BCU);
    call6366237 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72BCU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_seh_after_wait;
L_seh_after_wait:
    neverd_seh_normal = 0;
    __try {
        add6383238 = EBP_57_0207 + 0x2C;
        *(uint32_t*)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U);
        *(uint32_t*)((char*)&frame0 + 40) = 0x1D;
        frame0.var_mFC = (uint32_t)(void*)_seh_longjmp_unwind4;
        frame0.var_m100 = 3;
        frame0.var_m104 = add6383238;
        __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6383238), 3, (uint32_t)(void*)_seh_longjmp_unwind4, 0x1D, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U));
        goto L_bb_208;
L_bb_208:
        ld6420240 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28))) = (ld6420240 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_210_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup945:
            goto seh_cleanup946;
seh_cleanup946:
            add6477801 = frame0.var_m4C + 1;
            frame0.var_m4C += 1;
            if (((unsigned)add6477801 == 2)) {
                goto seh_cleanup947;
            } else {
                goto seh_cleanup948;
            }
seh_cleanup947:
            frame0.var_m4C = 3;
            *(uint32_t *)((char*)&frame0 + 44) = 1;
            *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 1);
            __builtin_unreachable();
seh_cleanup948:
            goto seh_cleanup_done949;
seh_cleanup_done949:;
        }
    }
L_bb_210_normal:
    add6477_normal241 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    if (((unsigned)add6477_normal241 == 2)) {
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
    ld6441242 = *(uint32_t *)((void*)(EBP_57_0207 + 0x28));
    if (((unsigned)ld6441242 == 5)) {
        goto L_bb_212;
    } else {
        goto L_bb_209;
    }
L_bb_209:
    *(uint32_t *)((char*)&frame0 + 44) = ld6441242;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call6454243 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_213;
L_bb_212:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call6493244 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_213;
L_bb_213:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72CCU);
    call6506245 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72CCU));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28)))) = 0;
    add6521246 = EBP_57_0207 + 0x2C;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U);
    frame0.var_mFC = -2;
    frame0.var_m100 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m104 = 3;
    frame0.var_m108 = add6521246;
    call6542247 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add6521246), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U));
    goto L_bb_214;
L_bb_214:
    if (((unsigned)call6542247 == 0)) {
        goto L_bb_801;
    } else {
        goto L_bb_217;
    }
L_bb_216:
    add6566248 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_314_0250 = add6566248;
    goto L_bb_218;
L_bb_217:
    add6578249 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28)))) = add6578249;
    EAX_314_0250 = add6578249;
    goto L_bb_218;
L_bb_218:
    if (((unsigned)EAX_314_0250 == 3)) {
        goto L_bb_220;
    } else {
        goto L_bb_219;
    }
L_bb_219:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_314_0250;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call6598251 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_221;
L_bb_220:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call6611252 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_221;
L_bb_221:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72DCU);
    call6624253 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72DCU));
    frame0.var_m4C = 0;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U);
    frame0.var_mFC = -2;
    frame0.var_m100 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m104 = 3;
    frame0.var_m108 = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
    call6659254 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U));
    goto L_bb_222;
L_bb_222:
    if (((unsigned)call6659254 != 0)) {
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
                    ld6678255 = *((uint32_t volatile*)(&frame0.var_m4C));
                    frame0.var_m4C = (ld6678255 + 1);
                    *(uint32_t*)((char*)&frame0 + 44) = call6659254;
                    *(uint32_t*)((char*)&frame0 + 40) = call6659254;
                    frame0.var_mFC = call6659254;
                    frame0.var_m100 = -1073741675;
                    ld6706256 = *((uint32_t volatile*)(&frame0.var_mFC));
                    memptr6710257 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 40));
                    ld6711258 = *((uint32_t volatile*)(memptr6710257));
                    memptr6715259 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 44));
                    ld6716260 = *((uint32_t volatile*)(memptr6715259));
                    RaiseException(-1073741675, ld6706256, ld6711258, (const uintptr_t *)(uintptr_t)(ld6716260));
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
                ld6761_normal262 = *((uint32_t volatile*)(&frame0.var_m4C));
                frame0.var_m4C = (ld6761_normal262 + 1);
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
                    ld13036856 = frame0.var_m4C;
                    frame0.var_m4C = (ld13036856 + 1);
                    *(uint32_t *)((char*)&frame0 + 44) = 1;
                    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_806_normal:
            neverd_seh_normal = 0;
            ld13036_normal263 = *((uint32_t volatile*)(&frame0.var_m4C));
            goto L_bb_807_normal;
L_bb_807_normal:
            frame0.var_m4C = (ld13036_normal263 + 1);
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
    add6788264 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_333_0266 = add6788264;
    goto L_bb_236;
L_bb_235:
    add6800265 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_333_0266 = add6800265;
    goto L_bb_236;
L_bb_236:
    if (((unsigned)EAX_333_0266 == 5)) {
        goto L_bb_238;
    } else {
        goto L_bb_237;
    }
L_bb_237:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_333_0266;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call6820267 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_239;
L_bb_238:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call6833268 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_239;
L_bb_239:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72ECU);
    call6846269 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72ECU));
    frame0.var_m4C = 0;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U);
    frame0.var_mFC = -2;
    frame0.var_m100 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m104 = 3;
    frame0.var_m108 = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
    call6881270 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U));
    goto L_bb_240;
L_bb_240:
    if (((unsigned)call6881270 == 0)) {
        goto L_bb_808;
    } else {
        goto L_bb_245;
    }
L_bb_244:
    add6931271 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_352_0273 = add6931271;
    goto L_bb_246;
L_bb_245:
    add6943272 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_352_0273 = add6943272;
    goto L_bb_246;
L_bb_246:
    if (((unsigned)EAX_352_0273 == 7)) {
        goto L_bb_248;
    } else {
        goto L_bb_247;
    }
L_bb_247:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_352_0273;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call6963274 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_249;
L_bb_248:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call6976275 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_249;
L_bb_249:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72FCU);
    call6989276 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72FCU));
    frame0.var_m4C = 0;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U);
    frame0.var_mFC = -2;
    frame0.var_m100 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m104 = 3;
    frame0.var_m108 = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
    call7024277 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, -2, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x9004U));
    goto L_bb_250;
L_bb_250:
    if (((unsigned)call7024277 == 0)) {
        goto L_bb_812;
    } else {
        goto L_bb_255;
    }
L_bb_254:
    add7074278 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_368_0280 = add7074278;
    goto L_bb_256;
L_bb_255:
    add7086279 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_368_0280 = add7086279;
    goto L_bb_256;
L_bb_256:
    if (((unsigned)EAX_368_0280 == 8)) {
        goto L_bb_258;
    } else {
        goto L_bb_257;
    }
L_bb_257:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_368_0280;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call7106281 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_259;
L_bb_258:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call7119282 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_259;
L_bb_259:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x730CU);
    call7132283 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x730CU));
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
            ld7152284 = *((uint32_t volatile*)(&frame0.var_m4C));
            frame0.var_m4C = (ld7152284 + 1);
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
        ld7218286 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld7218286 + 2);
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
    ld7231287 = frame0.var_m4C;
    EAX_386_0289 = ld7231287;
    goto L_bb_269;
L_bb_268:
    add7238288 = frame0.var_m4C + 3;
    frame0.var_m4C += 3;
    EAX_386_0289 = add7238288;
    goto L_bb_269;
L_bb_269:
    if (((unsigned)EAX_386_0289 == 0x37)) {
        goto L_bb_271;
    } else {
        goto L_bb_270;
    }
L_bb_270:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_386_0289;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call7258290 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_272;
L_bb_271:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call7271291 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_272;
L_bb_272:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x731CU);
    call7284292 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x731CU));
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
    ld7336294 = frame0.var_m4C;
    EAX_400_0296 = ld7336294;
    goto L_bb_277;
L_bb_276:
    add7369295 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_400_0296 = add7369295;
    goto L_bb_277;
L_bb_277:
    if (((unsigned)EAX_400_0296 == 2)) {
        goto L_bb_279;
    } else {
        goto L_bb_278;
    }
L_bb_278:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_400_0296;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call7389297 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_280;
L_bb_279:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call7402298 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_280;
L_bb_280:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU);
    call7415299 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x732CU));
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x733CU);
    call7428300 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x733CU));
    frame0.var_mFC = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7348U);
    call7441301 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7348U));
    frame0.var_m4C = 0;
    DL_192_0_low302 = 0;
    EDX_192_0303 = 0;
    ECX_207_0304 = 0;
    EAX_408_0305 = 0;
    goto L_bb_281;
L_bb_281:
    frame0.var_m50 = ECX_207_0304;
    if ((10 <= (unsigned)EDX_192_0303)) {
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
        if (DL_192_0_low302) {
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
    ld7469306 = frame0.var_m4C;
    ECX_225_0313 = ECX_207_0304;
    EAX_435_0314 = ld7469306;
    goto L_bb_291;
L_bb_286:
    __try {
        add7470307 = EAX_408_0305 + 1;
        frame0.var_m4C = add7470307;
        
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
    ld7481308 = frame0.var_m4C;
    goto L_bb_289;
L_bb_289:
    ld7488309 = frame0.var_m50;
    ECX_224_0310 = ld7488309;
    EAX_433_0311 = (ld7481308 + 0x28);
    goto L_bb_290;
L_seh_try_end_46_2:
    __try {
        ECX_224_0310 = ECX_207_0304;
        EAX_433_0311 = add7470307;
        goto L_bb_290;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_288;
    }
L_bb_290:
    add7491312 = EAX_433_0311 + 2;
    frame0.var_m4C = add7491312;
    ECX_225_0313 = ECX_224_0310;
    EAX_435_0314 = add7491312;
    goto L_bb_291;
L_bb_291:
    add7496315 = ECX_225_0313 + 1;
    DL_192_0_low302 = ((uint8_t)(add7496315) & 0x1);
    EDX_192_0303 = add7496315;
    ECX_207_0304 = add7496315;
    EAX_408_0305 = EAX_435_0314;
    goto L_bb_281;
L_bb_292:
    if (((unsigned)EAX_408_0305 == 0xF)) {
        goto L_bb_294;
    } else {
        goto L_bb_293;
    }
L_bb_293:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_408_0305;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call7512316 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_295;
L_bb_294:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call7525317 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_295;
L_bb_295:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7358U);
    call7538318 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7358U));
    frame0.var_m4C = 0;
    CL_201_0_low319 = 0;
    ESI_16_0320 = 0;
    ECX_213_0321 = 0;
    EAX_416_0322 = 0;
    goto L_bb_296;
L_bb_296:
    frame0.var_m50 = ESI_16_0320;
    if ((10 <= (unsigned)ECX_213_0321)) {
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
        if (CL_201_0_low319) {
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
    ld7582323 = frame0.var_m4C;
    EAX_424_0325 = ld7582323;
    goto L_bb_303;
L_bb_301:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m4C = (EAX_416_0322 + 1);
        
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
    add7607324 = frame0.var_m4C + 3;
    frame0.var_m4C += 3;
    EAX_424_0325 = add7607324;
    goto L_bb_303;
L_bb_303:
    add7614326 = ESI_16_0320 + 1;
    CL_201_0_low319 = ((uint8_t)(add7614326) & 0x1);
    ESI_16_0320 = add7614326;
    ECX_213_0321 = add7614326;
    EAX_416_0322 = EAX_424_0325;
    goto L_bb_296;
L_bb_305:
    if (((unsigned)EAX_416_0322 == 0x28)) {
        goto L_bb_307;
    } else {
        goto L_bb_306;
    }
L_bb_306:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_416_0322;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call7649327 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_308;
L_bb_307:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call7662328 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_308;
L_bb_308:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7368U);
    call7675329 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7368U));
    frame0.var_m4C = 0;
    DL_209_0_low330 = 0;
    EDX_209_0331 = 0;
    ECX_227_0332 = 0;
    EAX_438_0333 = 0;
    goto L_bb_309;
L_bb_309:
    frame0.var_m50 = ECX_227_0332;
    if ((10 <= (unsigned)EDX_209_0331)) {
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
            if (DL_209_0_low330) {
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
    ld7705334 = frame0.var_m4C;
    ECX_248_0347 = ECX_227_0332;
    EAX_473_0348 = ld7705334;
    goto L_bb_324;
L_bb_315:
    __try {
        __try {
            add7706335 = EAX_438_0333 + 1;
            frame0.var_m4C = add7706335;
            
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
        ld7717336 = *((uint32_t volatile*)(&frame0.var_m4C));
        add7718337 = ld7717336 + 10;
        frame0.var_m4C = add7718337;
        goto L_bb_318;
L_bb_318:
        ld7729338 = *((uint32_t volatile*)(&frame0.var_m50));
        ECX_245_0339 = ld7729338;
        EAX_466_0340 = add7718337;
        goto L_bb_319;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_321;
    }
L_seh_try_end_49_2:
    __try {
        __try {
            ECX_245_0339 = ECX_227_0332;
            EAX_466_0340 = add7706335;
            goto L_bb_319;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_317;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_321;
    }
L_bb_319:
    __try {
        add7733341 = EAX_466_0340 + 2;
        frame0.var_m4C = add7733341;
        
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
    ld7743342 = frame0.var_m4C;
    goto L_bb_322;
L_bb_322:
    ld7750343 = frame0.var_m50;
    ECX_247_0344 = ld7750343;
    EAX_471_0345 = (ld7743342 + 0x14);
    goto L_bb_323;
L_seh_try_end_48_3:
    __try {
        ECX_247_0344 = ECX_245_0339;
        EAX_471_0345 = add7733341;
        goto L_bb_323;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_321;
    }
L_bb_323:
    add7753346 = EAX_471_0345 + 3;
    frame0.var_m4C = add7753346;
    ECX_248_0347 = ECX_247_0344;
    EAX_473_0348 = add7753346;
    goto L_bb_324;
L_bb_324:
    add7758349 = ECX_248_0347 + 1;
    DL_209_0_low330 = ((uint8_t)(add7758349) & 0x1);
    EDX_209_0331 = add7758349;
    ECX_227_0332 = add7758349;
    EAX_438_0333 = EAX_473_0348;
    goto L_bb_309;
L_bb_325:
    if (((unsigned)EAX_438_0333 == 0x1E)) {
        goto L_bb_327;
    } else {
        goto L_bb_326;
    }
L_bb_326:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_438_0333;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call7774350 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_328;
L_bb_327:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call7787351 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_328;
L_bb_328:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7378U);
    call7800352 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7378U));
    frame0.var_m4C = 0;
    CL_221_0_low353 = 0;
    ESI_23_0354 = 0;
    ECX_233_0355 = 0;
    EAX_446_0356 = 0;
    goto L_bb_329;
L_bb_329:
    frame0.var_m50 = ESI_23_0354;
    if ((10 <= (unsigned)ECX_233_0355)) {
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
            if (CL_221_0_low353) {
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
        ld7904_local_unwind357 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld7910_local_unwind358 = *((uint32_t volatile*)(&frame0.var_m50));
        frame0.var_m4C = (ld7904_local_unwind357 + 2);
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
    ld7844359 = frame0.var_m4C;
    EAX_457_0364 = ld7844359;
    goto L_bb_338;
L_bb_335:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m4C = (EAX_446_0356 + 1);
            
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
        ld7904_normal360 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld7910_normal361 = *((uint32_t volatile*)(&frame0.var_m50));
        frame0.var_m4C = (ld7904_normal360 + 2);
        goto L_bb_336_finally_after;
L_bb_336_finally_after:
        ld7868362 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld7868362 + 3);
        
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
    add7890363 = frame0.var_m4C + 5;
    frame0.var_m4C += 5;
    EAX_457_0364 = add7890363;
    goto L_bb_338;
L_bb_338:
    add7897365 = ESI_23_0354 + 1;
    CL_221_0_low353 = ((uint8_t)(add7897365) & 0x1);
    ESI_23_0354 = add7897365;
    ECX_233_0355 = add7897365;
    EAX_446_0356 = EAX_457_0364;
    goto L_bb_329;
L_bb_341:
    if (((unsigned)EAX_446_0356 == 0x69)) {
        goto L_bb_343;
    } else {
        goto L_bb_342;
    }
L_bb_342:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_446_0356;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call7951366 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_344;
L_bb_343:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call7964367 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_344;
L_bb_344:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7388U);
    call7977368 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7388U));
    DL_228_0_low369 = 0;
    EDX_228_0370 = 0;
    ECX_250_0371 = 0;
    EAX_478_0372 = 0;
    goto L_bb_345;
L_bb_345:
    frame0.var_m50 = ECX_250_0371;
    frame0.var_m4C = EAX_478_0372;
    if ((10 <= (unsigned)EDX_228_0370)) {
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
        if (DL_228_0_low369) {
            goto L_bb_349;
        } else {
            goto L_bb_348;
        }
L_bb_348:
        frame0.var_m4C = (EAX_478_0372 + 1);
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
seh_cleanup957:
            goto seh_cleanup958;
seh_cleanup958:
            ld8031802 = frame0.var_m4C;
            ld8037803 = frame0.var_m50;
            goto seh_cleanup959;
seh_cleanup959:
            EAX_488_0375 = (ld8031802 + 2);
            t74_204_0376 = ld8037803;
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
    ld8031_normal373 = frame0.var_m4C;
    ld8037_normal374 = frame0.var_m50;
    goto L_bb_352_normal;
L_bb_352_normal:
    EAX_488_0375 = (ld8031_normal373 + 2);
    t74_204_0376 = ld8037_normal374;
    goto L_bb_353;
L_bb_353:
    add8040377 = t74_204_0376 + 1;
    DL_228_0_low369 = ((uint8_t)(add8040377) & 0x1);
    EDX_228_0370 = add8040377;
    ECX_250_0371 = add8040377;
    EAX_478_0372 = EAX_488_0375;
    goto L_bb_345;
L_bb_354:
    if (((unsigned)EAX_478_0372 == 0x19)) {
        goto L_bb_356;
    } else {
        goto L_bb_355;
    }
L_bb_355:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_478_0372;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call8056378 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_357;
L_bb_356:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call8069379 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_357;
L_bb_357:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7398U);
    call8082380 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7398U));
    frame0.var_m4C = 0;
    CL_247_0_low381 = 0;
    ESI_32_0382 = 0;
    ECX_259_0383 = 0;
    EAX_489_0384 = 0;
    goto L_bb_358;
L_bb_358:
    frame0.var_m50 = ESI_32_0382;
    if ((10 <= (unsigned)ECX_259_0383)) {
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
            if (CL_247_0_low381) {
                goto L_bb_363;
            } else {
                goto L_bb_362;
            }
L_bb_362:
            frame0.var_m4C = (EAX_489_0384 + 1);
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
seh_cleanup961:
                goto seh_cleanup962;
seh_cleanup962:
                ld8131828 = frame0.var_m4C;
                ld8137829 = frame0.var_m50;
                goto seh_cleanup963;
seh_cleanup963:
                frame0.var_m4C = (ld8131828 + 2);
                t74_207_0387 = ld8137829;
                EBP_100_0388 = (uint32_t)(uintptr_t)(&frame0.var_m74);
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
        ld8131_normal385 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld8137_normal386 = *((uint32_t volatile*)(&frame0.var_m50));
        goto L_bb_366_normal;
L_bb_366_normal:
        frame0.var_m4C = (ld8131_normal385 + 2);
        t74_207_0387 = ld8137_normal386;
        EBP_100_0388 = (uint32_t)(uintptr_t)(&frame0.var_m74);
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
    ld8164389 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0388 + 0x28))));
    goto L_bb_370;
L_bb_370:
    add8179390 = t74_207_0387 + 1;
    CL_247_0_low381 = ((uint8_t)(add8179390) & 0x1);
    ESI_32_0382 = add8179390;
    ECX_259_0383 = add8179390;
    EAX_489_0384 = ld8164389;
    goto L_bb_358;
L_bb_371:
    if (((unsigned)EAX_489_0384 == 0x4B)) {
        goto L_bb_373;
    } else {
        goto L_bb_372;
    }
L_bb_372:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_489_0384;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call8194391 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_374;
L_bb_373:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call8207392 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_374;
L_bb_374:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A8U);
    call8220393 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A8U));
    DL_243_0_low394 = 0;
    EDX_243_0395 = 0;
    ECX_268_0396 = 0;
    EAX_505_0397 = 0;
    goto L_bb_375;
L_bb_375:
    frame0.var_m50 = ECX_268_0396;
    frame0.var_m4C = EAX_505_0397;
    if ((10 <= (unsigned)EDX_243_0395)) {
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
            if (DL_243_0_low394) {
                goto L_bb_380;
            } else {
                goto L_bb_379;
            }
L_bb_379:
            frame0.var_m4C = (EAX_505_0397 + 1);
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
        ld8295_normal398 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld8301_normal399 = *((uint32_t volatile*)(&frame0.var_m50));
        frame0.var_m4C = (ld8295_normal398 + 2);
        goto L_bb_381_finally_after;
L_bb_381_finally_after:
        ld8273400 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld8273400 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_384_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup967:
            goto seh_cleanup968;
seh_cleanup968:
            ld8314804 = frame0.var_m4C;
            ld8320805 = frame0.var_m50;
            goto seh_cleanup969;
seh_cleanup969:
            EAX_520_0403 = (ld8314804 + 5);
            t74_215_0404 = ld8320805;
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
    ld8314_normal401 = frame0.var_m4C;
    ld8320_normal402 = frame0.var_m50;
    goto L_bb_385_normal;
L_bb_385_normal:
    EAX_520_0403 = (ld8314_normal401 + 5);
    t74_215_0404 = ld8320_normal402;
    goto L_bb_386;
L_bb_386:
    add8323405 = t74_215_0404 + 1;
    DL_243_0_low394 = ((uint8_t)(add8323405) & 0x1);
    EDX_243_0395 = add8323405;
    ECX_268_0396 = add8323405;
    EAX_505_0397 = EAX_520_0403;
    goto L_bb_375;
L_bb_387:
    if (((unsigned)EAX_505_0397 == 0x73)) {
        goto L_bb_389;
    } else {
        goto L_bb_388;
    }
L_bb_388:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_505_0397;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call8338406 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_390;
L_bb_389:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call8351407 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_390;
L_bb_390:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B8U);
    call8364408 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B8U));
    DL_252_0_low409 = 0;
    EDX_252_0410 = 0;
    ESI_37_0411 = 0;
    ECX_279_0412 = 0;
    EAX_521_0413 = 0;
    goto L_bb_391;
L_bb_391:
    frame0.var_m50 = ECX_279_0412;
    frame0.var_m4C = EAX_521_0413;
    if ((10 <= (unsigned)EDX_252_0410)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(DL_252_0_low409) & 0x1))) == (uint8_t)(0))) {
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
    ld8397414 = frame0.var_m4C;
    EAX_524_0415 = ld8397414;
    goto L_bb_396;
L_bb_391_phi_bb_396:
    EAX_524_0415 = EAX_521_0413;
    goto L_bb_396;
L_bb_396:
    if (((unsigned)EAX_524_0415 == 3)) {
        goto L_bb_403;
    } else {
        goto L_bb_397;
    }
L_bb_397:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_524_0415;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call8410416 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_404;
L_bb_398:
    __try {
        add8420417 = ESI_37_0411 + 1;
        frame0.var_m4C = add8420417;
        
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
    ld8433418 = frame0.var_m4C;
    goto L_bb_401;
L_bb_401:
    ld8440419 = frame0.var_m50;
    ECX_297_0420 = ld8440419;
    EAX_547_0421 = (ld8433418 + 0x28);
    goto L_bb_402;
L_seh_try_end_57_2:
    __try {
        ECX_297_0420 = ECX_279_0412;
        EAX_547_0421 = add8420417;
        goto L_bb_402;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_400;
    }
L_bb_402:
    add8441422 = EAX_547_0421 + 2;
    add8442423 = ECX_297_0420 + 1;
    DL_252_0_low409 = ((uint8_t)(add8442423) & 0x1);
    EDX_252_0410 = add8442423;
    ESI_37_0411 = add8441422;
    ECX_279_0412 = add8442423;
    EAX_521_0413 = add8441422;
    goto L_bb_391;
L_bb_403:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call8447424 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_404;
L_bb_404:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C8U);
    call8460425 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C8U));
    DL_258_0_low426 = 0;
    EDX_258_0427 = 0;
    ESI_39_0428 = 0;
    ECX_285_0429 = 0;
    EAX_530_0430 = 0;
    goto L_bb_405;
L_bb_405:
    frame0.var_m50 = ECX_285_0429;
    frame0.var_m4C = EAX_530_0430;
    if ((10 <= (unsigned)EDX_258_0427)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(DL_258_0_low426) & 0x1))) == (uint8_t)(0))) {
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
    ld8509431 = frame0.var_m4C;
    EAX_538_0432 = ld8509431;
    goto L_bb_410;
L_bb_405_phi_bb_410:
    EAX_538_0432 = EAX_530_0430;
    goto L_bb_410;
L_bb_410:
    if (((unsigned)EAX_538_0432 == 8)) {
        goto L_bb_415;
    } else {
        goto L_bb_411;
    }
L_bb_411:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_538_0432;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call8523433 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_416;
L_bb_412:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m4C = (ESI_39_0428 + 1);
        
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
    add8567434 = frame0.var_m4C + 3;
    add8568435 = frame0.var_m50 + 1;
    DL_258_0_low426 = ((uint8_t)(add8568435) & 0x1);
    EDX_258_0427 = add8568435;
    ESI_39_0428 = add8567434;
    ECX_285_0429 = add8568435;
    EAX_530_0430 = add8567434;
    goto L_bb_405;
L_bb_415:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call8592436 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_416;
L_bb_416:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D8U);
    call8605437 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D8U));
    DL_270_0_low438 = 0;
    EDX_270_0439 = 0;
    ECX_300_0440 = 0;
    EAX_551_0441 = 0;
    goto L_bb_417;
L_bb_417:
    frame0.var_m50 = ECX_300_0440;
    frame0.var_m4C = EAX_551_0441;
    if ((10 <= (unsigned)EDX_270_0439)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_270_0_low438) & 0x1))) == (uint8_t)(0))) {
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
    ld8638442 = frame0.var_m4C;
    EAX_554_0443 = ld8638442;
    goto L_bb_423;
L_bb_417_phi_bb_423:
    EAX_554_0443 = EAX_551_0441;
    goto L_bb_423;
L_bb_423:
    if (((unsigned)EAX_554_0443 == 6)) {
        goto L_bb_434;
    } else {
        goto L_bb_424;
    }
L_bb_424:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_554_0443;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call8651444 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_435;
L_bb_425:
    __try {
        __try {
            add8662445 = EAX_551_0441 + 1;
            frame0.var_m4C = add8662445;
            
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
        ld8673446 = *((uint32_t volatile*)(&frame0.var_m4C));
        add8674447 = ld8673446 + 10;
        frame0.var_m4C = add8674447;
        goto L_bb_428;
L_bb_428:
        ld8685448 = *((uint32_t volatile*)(&frame0.var_m50));
        ECX_319_0449 = ld8685448;
        EAX_581_0450 = add8674447;
        goto L_bb_429;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_431;
    }
L_seh_try_end_60_2:
    __try {
        __try {
            ECX_319_0449 = ECX_300_0440;
            EAX_581_0450 = add8662445;
            goto L_bb_429;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_427;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_431;
    }
L_bb_429:
    __try {
        add8688451 = EAX_581_0450 + 2;
        frame0.var_m4C = add8688451;
        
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
    ld8698452 = frame0.var_m4C;
    goto L_bb_432;
L_bb_432:
    ld8705453 = frame0.var_m50;
    ECX_321_0454 = ld8705453;
    EAX_586_0455 = (ld8698452 + 0x14);
    goto L_bb_433;
L_seh_try_end_59_3:
    __try {
        ECX_321_0454 = ECX_319_0449;
        EAX_586_0455 = add8688451;
        goto L_bb_433;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_431;
    }
L_bb_433:
    add8707456 = ECX_321_0454 + 1;
    DL_270_0_low438 = ((uint8_t)(add8707456) & 0x1);
    EDX_270_0439 = add8707456;
    ECX_300_0440 = add8707456;
    EAX_551_0441 = (EAX_586_0455 + 3);
    goto L_bb_417;
L_bb_434:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call8712457 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_435;
L_bb_435:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E8U);
    call8725458 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E8U));
    DL_276_0_low459 = 0;
    EDX_276_0460 = 0;
    ESI_45_0461 = 0;
    ECX_306_0462 = 0;
    EAX_560_0463 = 0;
    goto L_bb_436;
L_bb_436:
    frame0.var_m50 = ECX_306_0462;
    frame0.var_m4C = EAX_560_0463;
    if ((10 <= (unsigned)EDX_276_0460)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_276_0_low459) & 0x1))) == (uint8_t)(0))) {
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
        ld8861_local_unwind464 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld8867_local_unwind465 = *((uint32_t volatile*)(&frame0.var_m50));
        frame0.var_m4C = (ld8861_local_unwind464 + 2);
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
    ld8774466 = frame0.var_m4C;
    EAX_571_0467 = ld8774466;
    goto L_bb_442;
L_bb_436_phi_bb_442:
    EAX_571_0467 = EAX_560_0463;
    goto L_bb_442;
L_bb_442:
    if (((unsigned)EAX_571_0467 == 0x15)) {
        goto L_bb_449;
    } else {
        goto L_bb_443;
    }
L_bb_443:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_571_0467;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call8788468 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_450;
L_bb_444:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m4C = (ESI_45_0461 + 1);
            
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
        ld8861_normal469 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld8867_normal470 = *((uint32_t volatile*)(&frame0.var_m50));
        frame0.var_m4C = (ld8861_normal469 + 2);
        goto L_bb_445_finally_after;
L_bb_445_finally_after:
        ld8826471 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld8826471 + 3);
        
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
    add8853472 = frame0.var_m4C + 5;
    add8854473 = frame0.var_m50 + 1;
    DL_276_0_low459 = ((uint8_t)(add8854473) & 0x1);
    EDX_276_0460 = add8854473;
    ESI_45_0461 = add8853472;
    ECX_306_0462 = add8854473;
    EAX_560_0463 = add8853472;
    goto L_bb_436;
L_bb_449:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call8897474 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_450;
L_bb_450:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F8U);
    call8910475 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F8U));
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
seh_cleanup974:
            goto seh_cleanup975;
seh_cleanup975:
            ld8945806 = frame0.var_m4C;
            goto seh_cleanup976;
seh_cleanup976:
            add8946807 = ld8945806 + 2;
            frame0.var_m4C = add8946807;
            EAX_593_0478 = add8946807;
            EBP_116_0479 = (uint32_t)(uintptr_t)(&frame0.var_m74);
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
    ld8945_normal476 = frame0.var_m4C;
    goto L_bb_454_normal;
L_bb_454_normal:
    add8946_normal477 = ld8945_normal476 + 2;
    frame0.var_m4C = add8946_normal477;
    EAX_593_0478 = add8946_normal477;
    EBP_116_0479 = (uint32_t)(uintptr_t)(&frame0.var_m74);
    goto L_bb_455;
L_bb_455:
    add8953480 = EBP_116_0479 + -124;
    if (((unsigned)EAX_593_0478 == 2)) {
        goto L_bb_457;
    } else {
        goto L_bb_456;
    }
L_bb_456:
    sub8960481 = add8953480 - 4;
    *(uint32_t *)((void*)sub8960481) = EAX_593_0478;
    *(uint32_t *)((void*)(sub8960481 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call8967482 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_458;
L_bb_457:
    *(uint32_t *)((void*)(add8953480 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call8980483 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_458;
L_bb_458:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7408U);
    call8993484 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7408U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_116_0479 + 0x28)))) = 0;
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
seh_cleanup978:
                goto seh_cleanup979;
seh_cleanup979:
                ld9028830 = frame0.var_m4C;
                goto seh_cleanup980;
seh_cleanup980:
                frame0.var_m4C = (ld9028830 + 2);
                EBP_117_0486 = (uint32_t)(uintptr_t)(&frame0.var_m74);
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
        ld9028_normal485 = *((uint32_t volatile*)(&frame0.var_m4C));
        goto L_bb_466_normal;
L_bb_466_normal:
        frame0.var_m4C = (ld9028_normal485 + 2);
        EBP_117_0486 = (uint32_t)(uintptr_t)(&frame0.var_m74);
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
    ld9055487 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_117_0486 + 0x28))));
    goto L_bb_469;
L_bb_469:
    if (((unsigned)ld9055487 == 7)) {
        goto L_bb_472;
    } else {
        goto L_bb_470;
    }
L_bb_470:
    *(uint32_t *)((char*)&frame0 + 44) = ld9055487;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call9070488 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_473;
L_bb_472:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9096489 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_473;
L_bb_473:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7418U);
    call9109490 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7418U));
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
        ld9164_normal491 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld9164_normal491 + 2);
        goto L_bb_476_finally_after;
L_bb_476_finally_after:
        ld9142492 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld9142492 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_479_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup984:
            goto seh_cleanup985;
seh_cleanup985:
            ld9177808 = frame0.var_m4C;
            goto seh_cleanup986;
seh_cleanup986:
            add9178809 = ld9177808 + 5;
            frame0.var_m4C = add9178809;
            EAX_622_0495 = add9178809;
            EBP_121_0496 = (uint32_t)(uintptr_t)(&frame0.var_m74);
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
    ld9177_normal493 = frame0.var_m4C;
    goto L_bb_480_normal;
L_bb_480_normal:
    add9178_normal494 = ld9177_normal493 + 5;
    frame0.var_m4C = add9178_normal494;
    EAX_622_0495 = add9178_normal494;
    EBP_121_0496 = (uint32_t)(uintptr_t)(&frame0.var_m74);
    goto L_bb_481;
L_bb_481:
    add9185497 = EBP_121_0496 + -124;
    if (((unsigned)EAX_622_0495 == 0xB)) {
        goto L_bb_483;
    } else {
        goto L_bb_482;
    }
L_bb_482:
    sub9192498 = add9185497 - 4;
    *(uint32_t *)((void*)sub9192498) = EAX_622_0495;
    *(uint32_t *)((void*)(sub9192498 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call9199499 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_484;
L_bb_483:
    *(uint32_t *)((void*)(add9185497 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9212500 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_484;
L_bb_484:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7428U);
    call9225501 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7428U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0496 + 0x28)))) = 0;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0496 + 0x24)))) = 1;
    ld9250502 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0496 + 0x20))));
    if (((unsigned)ld9250502 == 0)) {
        goto L_bb_494;
    } else {
        goto L_bb_485;
    }
L_bb_485:
    if (((unsigned)ld9250502 != 1)) {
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
    ld9267503 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0496 + 0x28))));
    EAX_633_0506 = ld9267503;
    goto L_bb_492;
L_bb_490:
    ld9273504 = frame0.var_m4C;
    goto L_bb_491;
L_bb_491:
    add9274505 = ld9273504 + 0x2A;
    frame0.var_m4C = add9274505;
    EAX_633_0506 = add9274505;
    goto L_bb_492;
L_bb_485_phi_bb_492:
    EAX_633_0506 = 0;
    goto L_bb_492;
L_bb_492:
    if (((unsigned)EAX_633_0506 != 0)) {
        goto L_bb_492_phi_bb_495;
    } else {
        goto L_bb_493;
    }
L_bb_493:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9285507 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_496;
L_bb_494:
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0496 + 0x28)))) = 100;
    EAX_635_0508 = 100;
    goto L_bb_495;
L_bb_492_phi_bb_495:
    EAX_635_0508 = EAX_633_0506;
    goto L_bb_495;
L_bb_495:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_635_0508;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call9306509 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_496;
L_bb_496:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7438U);
    call9320510 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7438U));
    frame0.var_m4C = 0;
    ld9340511 = frame0.var_m54;
    if (((unsigned)ld9340511 == 0)) {
        goto L_bb_504;
    } else {
        goto L_bb_497;
    }
L_bb_497:
    if (((unsigned)ld9340511 != 1)) {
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
    ld9369512 = frame0.var_m4C;
    EAX_643_0513 = ld9369512;
    goto L_bb_502;
L_bb_497_phi_bb_502:
    EAX_643_0513 = 0;
    goto L_bb_502;
L_bb_502:
    if (((unsigned)EAX_643_0513 != 2)) {
        goto L_bb_502_phi_bb_505;
    } else {
        goto L_bb_503;
    }
L_bb_503:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9388514 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_506;
L_bb_504:
    frame0.var_m4C = 100;
    EAX_646_0515 = 100;
    goto L_bb_505;
L_bb_502_phi_bb_505:
    EAX_646_0515 = EAX_643_0513;
    goto L_bb_505;
L_bb_505:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_646_0515;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call9409516 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_506;
L_bb_506:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7448U);
    call9422517 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7448U));
    frame0.var_m4C = 0;
    ld9443518 = frame0.var_m54;
    if (((unsigned)ld9443518 == 0)) {
        goto L_bb_521;
    } else {
        goto L_bb_507;
    }
L_bb_507:
    if (((unsigned)ld9443518 != 1)) {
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
    ld9460519 = frame0.var_m4C;
    EAX_664_0526 = ld9460519;
    goto L_bb_519;
L_bb_513:
    __try {
        ld9468520 = *((uint32_t volatile*)(&frame0.var_m4C));
        add9469521 = ld9468520 + 10;
        frame0.var_m4C = add9469521;
        goto L_bb_514;
L_bb_514:
        add9476522 = add9469521 + 2;
        frame0.var_m4C = add9476522;
        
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
    ld9487523 = frame0.var_m4C;
    EAX_662_0524 = (ld9487523 + 0x14);
    goto L_bb_518;
L_seh_try_end_70_3:
    __try {
        EAX_662_0524 = add9476522;
        goto L_bb_518;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_516;
    }
L_bb_518:
    add9490525 = EAX_662_0524 + 3;
    frame0.var_m4C = add9490525;
    EAX_664_0526 = add9490525;
    goto L_bb_519;
L_bb_507_phi_bb_519:
    EAX_664_0526 = 0;
    goto L_bb_519;
L_bb_519:
    if (((unsigned)EAX_664_0526 != 0)) {
        goto L_bb_519_phi_bb_522;
    } else {
        goto L_bb_520;
    }
L_bb_520:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9500527 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_523;
L_bb_521:
    frame0.var_m4C = 100;
    EAX_666_0528 = 100;
    goto L_bb_522;
L_bb_519_phi_bb_522:
    EAX_666_0528 = EAX_664_0526;
    goto L_bb_522;
L_bb_522:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_666_0528;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call9521529 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_523;
L_bb_523:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7458U);
    call9535530 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7458U));
    frame0.var_m4C = 0;
    ld9555531 = frame0.var_m54;
    if (((unsigned)ld9555531 == 0)) {
        goto L_bb_533;
    } else {
        goto L_bb_524;
    }
L_bb_524:
    if (((unsigned)ld9555531 != 1)) {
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
        ld9591_local_unwind532 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld9591_local_unwind532 + 2);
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
    ld9585533 = frame0.var_m4C;
    EAX_674_0534 = ld9585533;
    goto L_bb_530;
L_bb_524_phi_bb_530:
    EAX_674_0534 = 0;
    goto L_bb_530;
L_bb_530:
    if (((unsigned)EAX_674_0534 != 6)) {
        goto L_bb_530_phi_bb_534;
    } else {
        goto L_bb_531;
    }
L_bb_531:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9604535 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_535;
L_bb_533:
    frame0.var_m4C = 100;
    EAX_677_0536 = 100;
    goto L_bb_534;
L_bb_530_phi_bb_534:
    EAX_677_0536 = EAX_674_0534;
    goto L_bb_534;
L_bb_534:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_677_0536;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call9638537 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_535;
L_bb_535:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7468U);
    call9651538 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7468U));
    frame0.var_m4C = 0;
    ld9672539 = frame0.var_m54;
    if (((unsigned)ld9672539 == 0)) {
        goto L_bb_545;
    } else {
        goto L_bb_536;
    }
L_bb_536:
    if (((unsigned)ld9672539 != 1)) {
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
seh_cleanup991:
            goto seh_cleanup992;
seh_cleanup992:
            ld9705810 = frame0.var_m4C;
            goto seh_cleanup993;
seh_cleanup993:
            add9706811 = ld9705810 + 2;
            frame0.var_m4C = add9706811;
            EAX_690_0542 = add9706811;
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
    ld9705_normal540 = frame0.var_m4C;
    goto L_bb_541_normal;
L_bb_541_normal:
    add9706_normal541 = ld9705_normal540 + 2;
    frame0.var_m4C = add9706_normal541;
    EAX_690_0542 = add9706_normal541;
    goto L_bb_542;
L_bb_542:
    EAX_691_0543 = EAX_690_0542;
    goto L_bb_543;
L_bb_536_phi_bb_543:
    EAX_691_0543 = 0;
    goto L_bb_543;
L_bb_543:
    if (((unsigned)EAX_691_0543 != 3)) {
        goto L_bb_543_phi_bb_546;
    } else {
        goto L_bb_544;
    }
L_bb_544:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9717544 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_547;
L_bb_545:
    frame0.var_m4C = 100;
    EAX_693_0545 = 100;
    goto L_bb_546;
L_bb_543_phi_bb_546:
    EAX_693_0545 = EAX_691_0543;
    goto L_bb_546;
L_bb_546:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_693_0545;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call9738546 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_547;
L_bb_547:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7478U);
    call9752547 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7478U));
    frame0.var_m4C = 0;
    ld9772548 = frame0.var_m54;
    if (((unsigned)ld9772548 == 0)) {
        goto L_bb_560;
    } else {
        goto L_bb_548;
    }
L_bb_548:
    if (((unsigned)ld9772548 != 1)) {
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
seh_cleanup995:
                goto seh_cleanup996;
seh_cleanup996:
                ld9805831 = frame0.var_m4C;
                goto seh_cleanup997;
seh_cleanup997:
                frame0.var_m4C = (ld9805831 + 2);
                EBP_139_0550 = (uint32_t)(uintptr_t)(&frame0.var_m74);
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
        ld9805_normal549 = *((uint32_t volatile*)(&frame0.var_m4C));
        goto L_bb_554_normal;
L_bb_554_normal:
        frame0.var_m4C = (ld9805_normal549 + 2);
        EBP_139_0550 = (uint32_t)(uintptr_t)(&frame0.var_m74);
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
    ld9832551 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_139_0550 + 0x28))));
    EAX_708_0552 = ld9832551;
    goto L_bb_558;
L_bb_548_phi_bb_558:
    EAX_708_0552 = 0;
    goto L_bb_558;
L_bb_558:
    if (((unsigned)EAX_708_0552 != 8)) {
        goto L_bb_558_phi_bb_561;
    } else {
        goto L_bb_559;
    }
L_bb_559:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9851553 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_562;
L_bb_560:
    frame0.var_m4C = 100;
    EAX_710_0554 = 100;
    goto L_bb_561;
L_bb_558_phi_bb_561:
    EAX_710_0554 = EAX_708_0552;
    goto L_bb_561;
L_bb_561:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_710_0554;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call9872555 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_562;
L_bb_562:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7488U);
    call9886556 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7488U));
    frame0.var_m4C = 0;
    ld9906557 = frame0.var_m54;
    if (((unsigned)ld9906557 == 0)) {
        goto L_bb_575;
    } else {
        goto L_bb_563;
    }
L_bb_563:
    if (((unsigned)ld9906557 != 1)) {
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
        ld9960_normal558 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld9960_normal558 + 2);
        goto L_bb_567_finally_after;
L_bb_567_finally_after:
        ld9938559 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld9938559 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_570_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1001:
            goto seh_cleanup1002;
seh_cleanup1002:
            ld9973812 = frame0.var_m4C;
            goto seh_cleanup1003;
seh_cleanup1003:
            add9974813 = ld9973812 + 5;
            frame0.var_m4C = add9974813;
            EAX_724_0562 = add9974813;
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
    ld9973_normal560 = frame0.var_m4C;
    goto L_bb_571_normal;
L_bb_571_normal:
    add9974_normal561 = ld9973_normal560 + 5;
    frame0.var_m4C = add9974_normal561;
    EAX_724_0562 = add9974_normal561;
    goto L_bb_572;
L_bb_572:
    EAX_725_0563 = EAX_724_0562;
    goto L_bb_573;
L_bb_563_phi_bb_573:
    EAX_725_0563 = 0;
    goto L_bb_573;
L_bb_573:
    if (((unsigned)EAX_725_0563 != 0xC)) {
        goto L_bb_573_phi_bb_576;
    } else {
        goto L_bb_574;
    }
L_bb_574:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call9985564 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_577;
L_bb_575:
    frame0.var_m4C = 100;
    EAX_727_0565 = 100;
    goto L_bb_576;
L_bb_573_phi_bb_576:
    EAX_727_0565 = EAX_725_0563;
    goto L_bb_576;
L_bb_576:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_727_0565;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call10006566 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_577;
L_bb_577:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7498U);
    call10020567 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7498U));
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
        call1004113782568 = sub_401000(0);
        goto L_bb_578_seh_cont;
L_bb_578_seh_cont:
        frame0.var_m4C = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1004113782568 != 0)) & 0x1))))) & 0x61) + 3);
        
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
seh_cleanup1005:
            goto seh_cleanup1006;
seh_cleanup1006:
            ld10106814 = frame0.var_m4C;
            if (((unsigned)frame0.var_m70 != 0)) {
                goto seh_cleanup1007;
            } else {
                goto seh_cleanup1009;
            }
seh_cleanup1007:
            goto seh_cleanup1008;
seh_cleanup1008:
            goto seh_cleanup_done1010;
seh_cleanup1009:
            frame0.var_m4C = (ld10106814 + 5);
            goto seh_cleanup1008;
seh_cleanup_done1010:;
        }
    }
L_bb_582_normal:
    ld10106_normal569 = frame0.var_m4C;
    if (((unsigned)frame0.var_m70 != 0)) {
        goto L_bb_579_finally_after;
    } else {
        goto L_bb_583_normal;
    }
L_bb_583_normal:
    frame0.var_m4C = (ld10106_normal569 + 5);
    goto L_bb_579_finally_after;
L_bb_579_finally_after:
    ld10078570 = frame0.var_m4C;
    goto L_bb_580;
L_bb_580:
    if (((unsigned)ld10078570 == 8)) {
        goto L_bb_585;
    } else {
        goto L_bb_581;
    }
L_bb_581:
    *(uint32_t *)((char*)&frame0 + 44) = ld10078570;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call10091571 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_586;
L_bb_585:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call10125572 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_586;
L_bb_586:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A8U);
    call10138573 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A8U));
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
        EDI_1_0574 = 0;
        ESI_50_0575 = 0;
        neverd_seh_normal = 1;
        goto L_bb_588;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1012:
            goto seh_cleanup1013;
seh_cleanup1013:
            ld10248815 = frame0.var_m4C;
            if (((unsigned)frame0.var_m74 != 0)) {
                goto seh_cleanup1014;
            } else {
                goto seh_cleanup1016;
            }
seh_cleanup1014:
            goto seh_cleanup1015;
seh_cleanup1015:
            goto seh_cleanup_done1017;
seh_cleanup1016:
            frame0.var_m4C = (ld10248815 + 5);
            goto seh_cleanup1015;
seh_cleanup_done1017:;
        }
    }
L_bb_588:
    neverd_seh_normal = 0;
    __try {
        if ((10 <= (unsigned)ESI_50_0575)) {
            goto L_bb_591;
        } else {
            goto L_bb_589;
        }
L_bb_589:
        *(uint32_t*)((char*)&frame0 + 44) = ESI_50_0575;
        call1017113783576 = sub_401000(ESI_50_0575);
        goto L_bb_589_seh_cont;
L_bb_589_seh_cont:
        if (((unsigned)call1017113783576 != (unsigned)ESI_50_0575)) {
            neverd_seh_normal = 1;
            goto L_bb_595;
        } else {
            goto L_bb_590;
        }
L_bb_590:
        frame0.var_m4C = (EDI_1_0574 + 3);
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
seh_cleanup1019:
            goto seh_cleanup1020;
seh_cleanup1020:
            ld10248815 = frame0.var_m4C;
            if (((unsigned)frame0.var_m74 != 0)) {
                goto seh_cleanup1021;
            } else {
                goto seh_cleanup1023;
            }
seh_cleanup1021:
            goto seh_cleanup1022;
seh_cleanup1022:
            goto seh_cleanup_done1024;
seh_cleanup1023:
            frame0.var_m4C = (ld10248815 + 5);
            goto seh_cleanup1022;
seh_cleanup_done1024:;
        }
    }
L_bb_596_normal:
    ld10248_normal577 = frame0.var_m4C;
    if (((unsigned)frame0.var_m74 != 0)) {
        goto L_bb_592_finally_after;
    } else {
        goto L_bb_597_normal;
    }
L_bb_597_normal:
    frame0.var_m4C = (ld10248_normal577 + 5);
    goto L_bb_592_finally_after;
L_bb_592_finally_after:
    ld10206578 = frame0.var_m4C;
    goto L_bb_593;
L_bb_593:
    if (((unsigned)ld10206578 == 8)) {
        goto L_bb_599;
    } else {
        goto L_bb_594;
    }
L_bb_594:
    *(uint32_t *)((char*)&frame0 + 44) = ld10206578;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call10219579 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_600;
L_bb_595:
    neverd_seh_normal = 0;
    __try {
        add10230580 = EDI_1_0574 + 100;
        frame0.var_m4C = add10230580;
        add10237581 = ESI_50_0575 + 1;
        frame0.var_m50 = add10237581;
        EDI_1_0574 = add10230580;
        ESI_50_0575 = add10237581;
        neverd_seh_normal = 1;
        goto L_bb_588;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1025:
            goto seh_cleanup1026;
seh_cleanup1026:
            ld10248815 = frame0.var_m4C;
            if (((unsigned)frame0.var_m74 != 0)) {
                goto seh_cleanup1027;
            } else {
                goto seh_cleanup1029;
            }
seh_cleanup1027:
            goto seh_cleanup1028;
seh_cleanup1028:
            goto seh_cleanup_done1030;
seh_cleanup1029:
            frame0.var_m4C = (ld10248815 + 5);
            goto seh_cleanup1028;
seh_cleanup_done1030:;
        }
    }
L_bb_599:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call10266582 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_600;
L_bb_600:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B8U);
    call10279583 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B8U));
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
        ld10304584 = *((uint32_t volatile*)(&frame0.var_m54));
        frame0.var_m4C = 100;
        if (((unsigned)ld10304584 != 1)) {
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
seh_cleanup1031:
            goto seh_cleanup1032;
seh_cleanup1032:
            ld10363816 = frame0.var_m4C;
            if (((unsigned)frame0.var_m90 != 0)) {
                goto seh_cleanup1033;
            } else {
                goto seh_cleanup1035;
            }
seh_cleanup1033:
            goto seh_cleanup1034;
seh_cleanup1034:
            goto seh_cleanup_done1036;
seh_cleanup1035:
            frame0.var_m4C = (ld10363816 + 5);
            goto seh_cleanup1034;
seh_cleanup_done1036:;
        }
    }
L_bb_607_normal:
    ld10363_normal585 = frame0.var_m4C;
    if (((unsigned)frame0.var_m90 != 0)) {
        goto L_bb_604_finally_after;
    } else {
        goto L_bb_608_normal;
    }
L_bb_608_normal:
    frame0.var_m4C = (ld10363_normal585 + 5);
    goto L_bb_604_finally_after;
L_bb_604_finally_after:
    ld10335586 = frame0.var_m4C;
    goto L_bb_605;
L_bb_605:
    if (((unsigned)ld10335586 == 8)) {
        goto L_bb_610;
    } else {
        goto L_bb_606;
    }
L_bb_606:
    *(uint32_t *)((char*)&frame0 + 44) = ld10335586;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call10348587 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_611;
L_bb_610:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call10382588 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_611;
L_bb_611:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C8U);
    call10395589 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C8U));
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
            call1042113784590 = sub_401000(0);
            goto L_bb_613_seh_cont;
L_bb_613_seh_cont:
            frame0.var_m4C = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1042113784590 != 0)) & 0x1))))) & 0x61) + 3);
            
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
seh_cleanup1038:
                goto seh_cleanup1039;
seh_cleanup1039:
                ld10484832 = frame0.var_m4C;
                if (((unsigned)frame0.var_m94 != 0)) {
                    goto seh_cleanup1040;
                } else {
                    goto seh_cleanup1042;
                }
seh_cleanup1040:
                goto seh_cleanup1041;
seh_cleanup1041:
                goto seh_cleanup_done1043;
seh_cleanup1042:
                frame0.var_m4C = (ld10484832 + 5);
                goto seh_cleanup1041;
seh_cleanup_done1043:;
            }
        }
L_bb_617_normal:
        neverd_seh_normal = 0;
        ld10484_normal591 = *((uint32_t volatile*)(&frame0.var_m4C));
        ld10490_normal592 = *((uint32_t volatile*)(&frame0.var_m94));
        if (((unsigned)ld10490_normal592 != 0)) {
            goto L_bb_614_finally_after;
        } else {
            goto L_bb_618_normal;
        }
L_bb_618_normal:
        frame0.var_m4C = (ld10484_normal591 + 5);
        goto L_bb_614_finally_after;
L_bb_614_finally_after:
        ld10458593 = *((uint32_t volatile*)(&frame0.var_m4C));
        goto L_bb_615;
L_bb_615:
        *(uint32_t*)((char*)&frame0 + 44) = ld10458593;
        call1046513785594 = sub_401000(ld10458593);
        goto L_bb_615_seh_cont;
L_bb_615_seh_cont:
        if (((unsigned)call1046513785594 != (unsigned)ld10458593)) {
            goto L_bb_620;
        } else {
            goto L_bb_616;
        }
L_bb_616:
        ESI_55_0595 = (ld10458593 + 3);
        goto L_bb_621;
L_bb_620:
        ESI_55_0595 = (ld10458593 + 100);
        goto L_bb_621;
L_bb_621:
        frame0.var_m4C = ESI_55_0595;
        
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
seh_cleanup1045:
            goto seh_cleanup1046;
seh_cleanup1046:
            ld10553817 = frame0.var_m4C;
            if (((unsigned)frame0.var_m98 != 0)) {
                goto seh_cleanup1047;
            } else {
                goto seh_cleanup1049;
            }
seh_cleanup1047:
            goto seh_cleanup1048;
seh_cleanup1048:
            goto seh_cleanup_done1050;
seh_cleanup1049:
            frame0.var_m4C = (ld10553817 + 5);
            goto seh_cleanup1048;
seh_cleanup_done1050:;
        }
    }
L_bb_625_normal:
    ld10553_normal596 = frame0.var_m4C;
    if (((unsigned)frame0.var_m98 != 0)) {
        goto L_bb_622_finally_after;
    } else {
        goto L_bb_626_normal;
    }
L_bb_626_normal:
    frame0.var_m4C = (ld10553_normal596 + 5);
    goto L_bb_622_finally_after;
L_bb_622_finally_after:
    ld10525597 = frame0.var_m4C;
    goto L_bb_623;
L_bb_623:
    if (((unsigned)ld10525597 == 0x10)) {
        goto L_bb_628;
    } else {
        goto L_bb_624;
    }
L_bb_624:
    *(uint32_t *)((char*)&frame0 + 44) = ld10525597;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call10538598 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_629;
L_bb_628:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call10572599 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_629;
L_bb_629:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D8U);
    call10585600 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D8U));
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
            call1061113786601 = sub_401000(0);
            goto L_bb_631_seh_cont;
L_bb_631_seh_cont:
            frame0.var_m4C = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1061113786601 != 0)) & 0x1))))) & 0x61) + 3);
            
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
seh_cleanup1052:
                goto seh_cleanup1053;
seh_cleanup1053:
                if (((unsigned)frame0.var_m9C != 0)) {
                    goto seh_cleanup1054;
                } else {
                    goto seh_cleanup1055;
                }
seh_cleanup1054:
                goto seh_cleanup_done1056;
seh_cleanup1055:
                frame0.var_m4C += 5;
                neverd_seh_normal = 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_640;
                #endif
seh_cleanup_done1056:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_638_normal:
        neverd_seh_normal = 0;
        ld10708_normal602 = *((uint32_t volatile*)(&frame0.var_m9C));
        if (((unsigned)ld10708_normal602 != 0)) {
            goto L_bb_633;
        } else {
            goto L_bb_639_normal;
        }
L_bb_639_normal:
        ld10716_normal603 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld10716_normal603 + 5);
        neverd_seh_normal = 1;
        goto L_bb_640;
L_bb_633:
        ld10649604 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld10649604 + 100);
        neverd_seh_normal = 1;
        goto L_bb_634;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1059:
            goto seh_cleanup1060;
seh_cleanup1060:
            ld10730818 = frame0.var_m4C;
            if (((unsigned)frame0.var_mA0 != 0)) {
                goto seh_cleanup1061;
            } else {
                goto seh_cleanup1063;
            }
seh_cleanup1061:
            goto seh_cleanup1062;
seh_cleanup1062:
            goto seh_cleanup_done1064;
seh_cleanup1063:
            frame0.var_m4C = (ld10730818 + 5);
            goto seh_cleanup1062;
seh_cleanup_done1064:;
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
seh_cleanup1066:
            goto seh_cleanup1067;
seh_cleanup1067:
            ld10730818 = frame0.var_m4C;
            if (((unsigned)frame0.var_mA0 != 0)) {
                goto seh_cleanup1068;
            } else {
                goto seh_cleanup1070;
            }
seh_cleanup1068:
            goto seh_cleanup1069;
seh_cleanup1069:
            goto seh_cleanup_done1071;
seh_cleanup1070:
            frame0.var_m4C = (ld10730818 + 5);
            goto seh_cleanup1069;
seh_cleanup_done1071:;
        }
    }
L_bb_642_normal:
    ld10730_normal605 = frame0.var_m4C;
    if (((unsigned)frame0.var_mA0 != 0)) {
        goto L_bb_635_finally_after;
    } else {
        goto L_bb_643_normal;
    }
L_bb_643_normal:
    frame0.var_m4C = (ld10730_normal605 + 5);
    goto L_bb_635_finally_after;
L_bb_635_finally_after:
    ld10679606 = frame0.var_m4C;
    goto L_bb_636;
L_bb_636:
    if (((unsigned)ld10679606 == 0xD)) {
        goto L_bb_645;
    } else {
        goto L_bb_637;
    }
L_bb_637:
    *(uint32_t *)((char*)&frame0 + 44) = ld10679606;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call10692607 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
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
seh_cleanup1072:
            goto seh_cleanup1073;
seh_cleanup1073:
            ld10730818 = frame0.var_m4C;
            if (((unsigned)frame0.var_mA0 != 0)) {
                goto seh_cleanup1074;
            } else {
                goto seh_cleanup1076;
            }
seh_cleanup1074:
            goto seh_cleanup1075;
seh_cleanup1075:
            goto seh_cleanup_done1077;
seh_cleanup1076:
            frame0.var_m4C = (ld10730818 + 5);
            goto seh_cleanup1075;
seh_cleanup_done1077:;
        }
    }
L_bb_645:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call10749608 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_646;
L_bb_646:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E8U);
    call10762609 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E8U));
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
        ld10797610 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld10802611 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld10807612 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld10797610, ld10802611, (const uintptr_t *)(uintptr_t)(ld10807612));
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
    ld10832614 = frame0.var_m4C;
    EAX_808_0618 = ld10832614;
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
        ld10851615 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld10851615 + 3);
        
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
seh_cleanup1078:
            goto seh_cleanup1079;
seh_cleanup1079:
            ld10906819 = frame0.var_m4C;
            if (((unsigned)frame0.var_mA4 != 0)) {
                goto seh_cleanup1080;
            } else {
                goto seh_cleanup1082;
            }
seh_cleanup1080:
            goto seh_cleanup1081;
seh_cleanup1081:
            goto seh_cleanup_done1083;
seh_cleanup1082:
            frame0.var_m4C = (ld10906819 + 5);
            goto seh_cleanup1081;
seh_cleanup_done1083:;
        }
    }
L_bb_656_normal:
    ld10906_normal616 = frame0.var_m4C;
    if (((unsigned)frame0.var_mA4 != 0)) {
        goto L_bb_652_finally_after;
    } else {
        goto L_bb_657_normal;
    }
L_bb_657_normal:
    frame0.var_m4C = (ld10906_normal616 + 5);
    goto L_bb_652_finally_after;
L_bb_652_finally_after:
    ld10876617 = frame0.var_m4C;
    goto L_bb_653;
L_bb_653:
    EAX_808_0618 = ld10876617;
    goto L_bb_654;
L_bb_654:
    if (((unsigned)EAX_808_0618 == 9)) {
        goto L_bb_659;
    } else {
        goto L_bb_655;
    }
L_bb_655:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_808_0618;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call10891619 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_660;
L_bb_659:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call10925620 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_660;
L_bb_660:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F8U);
    call10938621 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F8U));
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
seh_cleanup1085:
            goto seh_cleanup1086;
seh_cleanup1086:
            if (((unsigned)frame0.var_mA8 != 0)) {
                goto seh_cleanup1087;
            } else {
                goto seh_cleanup1089;
            }
seh_cleanup1087:
            goto seh_cleanup1088;
seh_cleanup1088:
            goto seh_cleanup_done1096;
seh_cleanup1089:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            seh_inner_normal858 = 0;
            __try {
                frame0.var_mAC = 1;
                ld11020821 = *((uint32_t volatile*)(&frame0.var_m4C));
                frame0.var_m4C = (ld11020821 + 3);
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal858 = 1;
            } __finally {
                if (!seh_inner_normal858) {
seh_cleanup1098:
                    goto seh_cleanup1099;
seh_cleanup1099:
                    ld11051_nested820 = frame0.var_m4C;
                    if (((unsigned)frame0.var_mAC != 0)) {
                        goto seh_cleanup1100;
                    } else {
                        goto seh_cleanup1102;
                    }
seh_cleanup1100:
                    goto seh_cleanup1101;
seh_cleanup1101:
                    goto seh_cleanup_done1103;
seh_cleanup1102:
                    frame0.var_m4C = (ld11051_nested820 + 5);
                    goto seh_cleanup1101;
seh_cleanup_done1103:;
                }
            }
            goto seh_cleanup1090;
seh_cleanup1090:
            frame0.var_mAC = 0;
            goto seh_cleanup1091;
seh_cleanup1091:
            ld11051_normal822 = frame0.var_m4C;
            if (((unsigned)frame0.var_mAC != 0)) {
                goto seh_cleanup1092;
            } else {
                goto seh_cleanup1095;
            }
seh_cleanup1092:
            goto seh_cleanup1093;
seh_cleanup1093:
            goto seh_cleanup1094;
seh_cleanup1094:
            goto seh_cleanup1088;
seh_cleanup1095:
            frame0.var_m4C = (ld11051_normal822 + 5);
            goto seh_cleanup1093;
seh_cleanup_done1096:;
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
        ld11020_normal622 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld11020_normal622 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_668_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1106:
            goto seh_cleanup1107;
seh_cleanup1107:
            ld11051823 = frame0.var_m4C;
            if (((unsigned)frame0.var_mAC != 0)) {
                goto seh_cleanup1108;
            } else {
                goto seh_cleanup1110;
            }
seh_cleanup1108:
            goto seh_cleanup1109;
seh_cleanup1109:
            goto seh_cleanup_done1111;
seh_cleanup1110:
            frame0.var_m4C = (ld11051823 + 5);
            goto seh_cleanup1109;
seh_cleanup_done1111:;
        }
    }
L_bb_668_normal:
    frame0.var_mAC = 0;
    goto L_bb_669_normal_normal;
L_bb_669_normal_normal:
    ld11051_normal_normal623 = frame0.var_m4C;
    if (((unsigned)frame0.var_mAC != 0)) {
        goto L_bb_662_finally_after;
    } else {
        goto L_bb_670_normal_normal;
    }
L_bb_670_normal_normal:
    frame0.var_m4C = (ld11051_normal_normal623 + 5);
    goto L_bb_662_finally_after;
L_bb_662_finally_after:
    ld10979624 = frame0.var_m4C;
    goto L_bb_663;
L_bb_663:
    if (((unsigned)ld10979624 == 9)) {
        goto L_bb_674;
    } else {
        goto L_bb_664;
    }
L_bb_664:
    *(uint32_t *)((char*)&frame0 + 44) = ld10979624;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call10992625 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_675;
L_bb_674:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call11076626 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_675;
L_bb_675:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7508U);
    call11089627 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7508U));
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x733CU);
    call11102628 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x733CU));
    frame0.var_mFC = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7518U);
    call11115629 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7518U));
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
        ld11150630 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld11155631 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld11160632 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld11150630, ld11155631, (const uintptr_t *)(uintptr_t)(ld11160632));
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
    ld11185634 = frame0.var_m4C;
    EAX_841_0643 = ld11185634;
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
        ld11200635 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld11200635 + 3);
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_mFC = 0;
        frame0.var_m100 = -1073741675;
        ld11223636 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld11228637 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld11233638 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld11223636, ld11228637, (const uintptr_t *)(uintptr_t)(ld11233638));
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
    ld11258640 = frame0.var_m4C;
    EAX_840_0642 = ld11258640;
    goto L_bb_684;
L_bb_683:
    add11272641 = frame0.var_m4C + 5;
    frame0.var_m4C += 5;
    EAX_840_0642 = add11272641;
    goto L_bb_684;
L_bb_684:
    EAX_841_0643 = EAX_840_0642;
    goto L_bb_685;
L_bb_685:
    if (((unsigned)EAX_841_0643 == 9)) {
        goto L_bb_687;
    } else {
        goto L_bb_686;
    }
L_bb_686:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_841_0643;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call11292644 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_688;
L_bb_687:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call11305645 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_688;
L_bb_688:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7528U);
    call11318646 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7528U));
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
        ld11338647 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld11338647 + 1);
        goto L_bb_694;
L_bb_694:
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_mFC = 0;
        frame0.var_m100 = -1073741675;
        ld11362648 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld11367649 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld11372650 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld11362648, ld11367649, (const uintptr_t *)(uintptr_t)(ld11372650));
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
    ld11396652 = frame0.var_m4C;
    EAX_853_0654 = ld11396652;
    goto L_bb_698;
L_bb_697:
    add11403653 = frame0.var_m4C + 3;
    frame0.var_m4C += 3;
    EAX_853_0654 = add11403653;
    goto L_bb_698;
L_bb_698:
    if (((unsigned)EAX_853_0654 == 3)) {
        goto L_bb_700;
    } else {
        goto L_bb_699;
    }
L_bb_699:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_853_0654;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call11423655 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_701;
L_bb_700:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call11436656 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_701;
L_bb_701:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7538U);
    call11449657 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7538U));
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x733CU);
    call11462658 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x733CU));
    frame0.var_mFC = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7548U);
    call11475659 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7548U));
    frame0.var_m100 = 0;
    frame0.var_m104 = 0;
    frame0.var_m108 = (uint32_t)(uintptr_t)(((char*)&frame0 + 192));
    ld11497660 = 0;
    for (unsigned image_byte899 = 0; image_byte899 < 4; ++image_byte899)
        ((uint8_t*)&ld11497660)[image_byte899] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte899];
    call11502661 = _controlfp_s(((char*)&frame0 + 192), 0, 0);
    frame0.var_m10C = 0x8001F;
    and11521662 = (*(uint32_t *)((char*)&frame0 + 192)) & -5;
    frame0.var_m110 = and11521662;
    frame0.var_m114 = (uint32_t)(uintptr_t)(((char*)&frame0 + 192));
    call11540663 = _controlfp_s(((char*)&frame0 + 192), and11521662, 0x8001F);
    frame0.var_m4C = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_702;
L_bb_702:
    __try {
        memptr11559664 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 40))));
        *(uint64_t*)memptr11559664 = 0x7E444ECD0D33972B;
        call1156913791665 = sub_401010(0xD33972B, 0x7E444ECD);
        goto L_bb_702_seh_cont;
L_bb_702_seh_cont:
        x87_narrow666 = neverd_x87_narrow64((long double)call1156913791665);
        v667 = 0;
        { double bitcast_source900 = x87_narrow666;
            __builtin_memcpy(&v667, &bitcast_source900, 8);
        }
        *(uint64_t*)((char*)&frame0 + 64) = v667;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_703;
L_bb_703:
        __try {
            memptr11591668 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 40))));
            *(uint64_t*)memptr11591668 = 0x3FF0000000000000;
            call1160113792669 = sub_401010(0, 0x3FF00000);
            goto L_bb_703_seh_cont;
L_bb_703_seh_cont:
            x87_narrow11614670 = neverd_x87_narrow64((long double)call1160113792669);
            v671 = 0;
            { double bitcast_source901 = x87_narrow11614670;
                __builtin_memcpy(&v671, &bitcast_source901, 8);
            }
            *(uint64_t*)((char*)&frame0 + 64) = v671;
            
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
        ld11625672 = *((uint32_t volatile*)(&frame0.var_m4C));
        add11627673 = ld11625672 + 3;
        frame0.var_m4C = add11627673;
        goto L_bb_706;
L_bb_706:
        ld11633674 = 0;
        for (unsigned image_byte902 = 0; image_byte902 < 4; ++image_byte902)
            ((uint8_t*)&ld11633674)[image_byte902] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte902];
        EDI_10_0675 = ld11633674;
        ESI_67_0676 = add11627673;
        goto L_bb_707;
L_seh_try_end_95_1:
        __try {
            EDI_10_0675 = ld11497660;
            ESI_67_0676 = 0;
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
    add11642677 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    goto L_bb_710;
L_bb_710:
    ld11648678 = 0;
    for (unsigned image_byte903 = 0; image_byte903 < 4; ++image_byte903)
        ((uint8_t*)&ld11648678)[image_byte903] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte903];
    EDI_12_0679 = ld11648678;
    ESI_70_0680 = add11642677;
    goto L_bb_711;
L_seh_try_end_94_2:
    __try {
        EDI_12_0679 = EDI_10_0675;
        ESI_70_0680 = ESI_67_0676;
        goto L_bb_711;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_709;
    }
L_bb_711:
    if (((unsigned)ESI_70_0680 == 1)) {
        goto L_bb_713;
    } else {
        goto L_bb_712;
    }
L_bb_712:
    *(uint32_t *)((char*)&frame0 + 44) = ESI_70_0680;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call11663681 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_714;
L_bb_713:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call11676682 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_714;
L_bb_714:
    *(uint32_t *)((char*)&frame0 + 44) = 0x8001F;
    ld11693683 = *(uint32_t *)((char*)&frame0 + 192);
    *(uint32_t *)((char*)&frame0 + 40) = ld11693683;
    frame0.var_mFC = (uint32_t)(uintptr_t)(((char*)&frame0 + 192));
    call11711684 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t))(EDI_12_0679))((uint32_t)(uintptr_t)(((char*)&frame0 + 192)), ld11693683, 0x8001F);
    frame0.var_m100 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7558U);
    call11724685 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7558U));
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
                ld11793833 = *(uint32_t *)((char*)&frame0 + 40);
                ld11798834 = *(uint32_t *)((char*)&frame0 + 44);
                RaiseException(-1073741675, frame0.var_mFC, ld11793833, (const uintptr_t *)(uintptr_t)(ld11798834));
            }
        }
L_bb_719_normal:
        ld11766_normal686 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld11766_normal686 + 3);
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_mFC = 0;
        frame0.var_m100 = -1073741675;
        ld11788_normal687 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld11793_normal688 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld11798_normal689 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld11788_normal687, ld11793_normal688, (const uintptr_t *)(uintptr_t)(ld11798_normal689));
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
    ld11759691 = frame0.var_m4C;
    EAX_887_0693 = ld11759691;
    goto L_bb_722;
L_bb_721:
    add11824692 = frame0.var_m4C + 6;
    frame0.var_m4C += 6;
    EAX_887_0693 = add11824692;
    goto L_bb_722;
L_bb_722:
    if (((unsigned)EAX_887_0693 == 10)) {
        goto L_bb_724;
    } else {
        goto L_bb_723;
    }
L_bb_723:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_887_0693;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call11844694 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_725;
L_bb_724:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call11857695 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_725;
L_bb_725:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7568U);
    call11870696 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7568U));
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
            ld11904697 = *((uint32_t volatile*)(&frame0.var_mFC));
            ld11909698 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            ld11914699 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
            RaiseException(-1073741675, ld11904697, ld11909698, (const uintptr_t *)(uintptr_t)(ld11914699));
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
                ld11983836 = *(uint32_t *)((char*)&frame0 + 40);
                ld11988837 = *(uint32_t *)((char*)&frame0 + 44);
                RaiseException(-1073741675, frame0.var_mFC, ld11983836, (const uintptr_t *)(uintptr_t)(ld11988837));
            }
        }
L_bb_731_normal:
        ld11956_normal701 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld11956_normal701 + 3);
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_mFC = 0;
        frame0.var_m100 = -1073741675;
        ld11978_normal702 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld11983_normal703 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld11988_normal704 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld11978_normal702, ld11983_normal703, (const uintptr_t *)(uintptr_t)(ld11988_normal704));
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
    ld11949706 = frame0.var_m4C;
    EAX_899_0708 = ld11949706;
    goto L_bb_734;
L_bb_733:
    add12014707 = frame0.var_m4C + 6;
    frame0.var_m4C += 6;
    EAX_899_0708 = add12014707;
    goto L_bb_734;
L_bb_734:
    if (((unsigned)EAX_899_0708 == 10)) {
        goto L_bb_736;
    } else {
        goto L_bb_735;
    }
L_bb_735:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_899_0708;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call12034709 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_737;
L_bb_736:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call12047710 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_737;
L_bb_737:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7578U);
    call12060711 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7578U));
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
            goto L_bb_740;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m4C += 3;
                ld12120839 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m58)));
                ld12131840 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m5C)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m5C))) = (ld12131840 + ld12120839);
                frame0.var_m4C += 13;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_743;
    }
L_bb_740:
    ld12083712 = frame0.var_m5C;
    goto L_bb_741_normal;
L_bb_741_normal:
    __try {
        ld12104_normal713 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld12104_normal713 + 3);
        ld12116_normal714 = *((uint32_t volatile*)(&frame0.var_m58));
        ld12120_normal715 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12116_normal714))));
        ld12126_normal716 = *((uint32_t volatile*)(&frame0.var_m5C));
        ld12131_normal717 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12126_normal716))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld12126_normal716)) = (ld12131_normal717 + ld12120_normal715);
        ld12142_normal718 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld12142_normal718 + 0xD);
        goto L_bb_740_finally_after;
L_bb_740_finally_after:
        ld12098719 = *((uint32_t volatile*)(&frame0.var_m4C));
        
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
    add12156720 = frame0.var_m4C + 6;
    frame0.var_m4C += 6;
    goto L_bb_744;
L_bb_744:
    ld12167721 = frame0.var_m5C;
    ESI_76_0722 = ld12167721;
    EAX_916_0723 = add12156720;
    goto L_bb_745;
L_seh_try_end_100_3:
    __try {
        ESI_76_0722 = ld12083712;
        EAX_916_0723 = ld12098719;
        goto L_bb_745;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_743;
    }
L_bb_745:
    if (((unsigned)EAX_916_0723 == 10)) {
        goto L_bb_747;
    } else {
        goto L_bb_746;
    }
L_bb_746:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_916_0723;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call12182724 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_748;
L_bb_747:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call12195725 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_748;
L_bb_748:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7588U);
    call12208726 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7588U));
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
            ld12232727 = *((uint32_t volatile*)(&frame0.var_m58));
            ld12236728 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12232727))));
            ld12240729 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_76_0722))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_76_0722)) = (ld12240729 + ld12236728);
            ld12251730 = *((uint32_t volatile*)(&frame0.var_m4C));
            frame0.var_m4C = (ld12251730 + 0xD);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_752_normal;
        } __finally {
            if (!neverd_seh_normal) {
                ld12278841 = frame0.var_m5C;
                frame0.var_m4C += 3;
                ld12300842 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m58)));
                ld12305843 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12278841)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12278841))) = (ld12305843 + ld12300842);
                frame0.var_m4C += 13;
            }
        }
L_bb_752_normal:
        ld12284_normal731 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld12284_normal731 + 3);
        ld12296_normal732 = *((uint32_t volatile*)(&frame0.var_m58));
        ld12300_normal733 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12296_normal732))));
        ld12305_normal734 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_76_0722))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_76_0722)) = (ld12305_normal734 + ld12300_normal733);
        ld12316_normal735 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld12316_normal735 + 0xD);
        goto L_bb_751_finally_after;
L_bb_751_finally_after:
        ld12272736 = *((uint32_t volatile*)(&frame0.var_m4C));
        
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
    add12330737 = frame0.var_m4C + 6;
    frame0.var_m4C += 6;
    goto L_bb_755;
L_bb_755:
    ld12341738 = frame0.var_m5C;
    ESI_79_0739 = ld12341738;
    EAX_936_0740 = add12330737;
    goto L_bb_756;
L_seh_try_end_102_3:
    __try {
        ESI_79_0739 = ESI_76_0722;
        EAX_936_0740 = ld12272736;
        goto L_bb_756;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_754;
    }
L_bb_756:
    if (((unsigned)EAX_936_0740 == 10)) {
        goto L_bb_758;
    } else {
        goto L_bb_757;
    }
L_bb_757:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_936_0740;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call12356741 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_759;
L_bb_758:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call12369742 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_759;
L_bb_759:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7598U);
    call12382743 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7598U));
    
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
            ld12398744 = *((uint32_t volatile*)(&frame0.var_m58));
            ld12402745 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12398744))));
            ld12406746 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_79_0739))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_79_0739)) = (ld12406746 + ld12402745);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_764_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1124:
                goto seh_cleanup1125;
seh_cleanup1125:
                ld12435845 = frame0.var_m5C;
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal859 = 0;
                __try {
                    frame0.var_m4C = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal859 = 1;
                } __finally {
                    if (!seh_inner_normal859) {
seh_cleanup1133:
                        goto seh_cleanup1134;
seh_cleanup1134:
                        ld12494_nested844 = frame0.var_m4C;
                        if (((unsigned)ld12494_nested844 == 0)) {
                            goto seh_cleanup1135;
                        } else {
                            goto seh_cleanup1137;
                        }
seh_cleanup1135:
                        goto seh_cleanup1136;
seh_cleanup1136:
                        goto seh_cleanup_done1138;
seh_cleanup1137:
                        frame0.var_m4C = (ld12494_nested844 + 1);
                        goto seh_cleanup1136;
seh_cleanup_done1138:;
                    }
                }
                goto seh_cleanup1126;
seh_cleanup1126:
                goto seh_cleanup1127;
seh_cleanup1127:
                ld12494_normal848 = frame0.var_m4C;
                if (((unsigned)ld12494_normal848 == 0)) {
                    goto seh_cleanup1128;
                } else {
                    goto seh_cleanup1131;
                }
seh_cleanup1128:
                goto seh_cleanup1129;
seh_cleanup1129:
                goto seh_cleanup1130;
seh_cleanup1130:
                frame0.var_m4C += 1;
                ld12470846 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m58)));
                ld12475847 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12435845)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12435845))) = (ld12475847 + ld12470846);
                goto seh_cleanup_done1132;
seh_cleanup1131:
                frame0.var_m4C = (ld12494_normal848 + 1);
                goto seh_cleanup1129;
seh_cleanup_done1132:;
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
seh_cleanup1141:
                goto seh_cleanup1142;
seh_cleanup1142:
                ld12494849 = frame0.var_m4C;
                if (((unsigned)ld12494849 == 0)) {
                    goto seh_cleanup1143;
                } else {
                    goto seh_cleanup1145;
                }
seh_cleanup1143:
                goto seh_cleanup1144;
seh_cleanup1144:
                goto seh_cleanup_done1146;
seh_cleanup1145:
                frame0.var_m4C = (ld12494849 + 1);
                goto seh_cleanup1144;
seh_cleanup_done1146:;
            }
        }
L_bb_766_finally_after_normal:
        ld12454_normal747 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld12454_normal747 + 1);
        ld12466_normal748 = *((uint32_t volatile*)(&frame0.var_m58));
        ld12470_normal749 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12466_normal748))));
        ld12475_normal750 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_79_0739))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_79_0739)) = (ld12475_normal750 + ld12470_normal749);
        goto L_bb_762_finally_after;
L_bb_767_normal_normal:
        ld12488_normal_normal751 = *((uint32_t volatile*)(&frame0.var_m5C));
        ld12494_normal_normal752 = *((uint32_t volatile*)(&frame0.var_m4C));
        if (((unsigned)ld12494_normal_normal752 == 0)) {
            goto L_bb_766_finally_after_normal;
        } else {
            goto L_bb_768_normal_normal;
        }
L_bb_768_normal_normal:
        frame0.var_m4C = (ld12494_normal_normal752 + 1);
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
    ld12428753 = frame0.var_m4C;
    EAX_957_0755 = ld12428753;
    goto L_bb_772;
L_bb_771:
    add12515754 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_957_0755 = add12515754;
    goto L_bb_772;
L_bb_772:
    if (((unsigned)EAX_957_0755 == 2)) {
        goto L_bb_774;
    } else {
        goto L_bb_773;
    }
L_bb_773:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_957_0755;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call12535756 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_775;
L_bb_774:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call12548757 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_775;
L_bb_775:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A8U);
    call12561758 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A8U));
    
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
            ld12588759 = *((uint32_t volatile*)(&frame0.var_mFC));
            ld12593760 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            ld12598761 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
            RaiseException(-1073741675, ld12588759, ld12593760, (const uintptr_t *)(uintptr_t)(ld12598761));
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
seh_cleanup1147:
                goto seh_cleanup1148;
seh_cleanup1148:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal860 = 0;
                __try {
                    frame0.var_m4C = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal860 = 1;
                } __finally {
                    if (!seh_inner_normal860) {
seh_cleanup1157:
                        goto seh_cleanup1158;
seh_cleanup1158:
                        ld12709_nested850 = frame0.var_m4C;
                        if (((unsigned)ld12709_nested850 == 0)) {
                            goto seh_cleanup1159;
                        } else {
                            goto seh_cleanup1161;
                        }
seh_cleanup1159:
                        goto seh_cleanup1160;
seh_cleanup1160:
                        goto seh_cleanup_done1162;
seh_cleanup1161:
                        frame0.var_m4C = (ld12709_nested850 + 1);
                        goto seh_cleanup1160;
seh_cleanup_done1162:;
                    }
                }
                goto seh_cleanup1149;
seh_cleanup1149:
                goto seh_cleanup1150;
seh_cleanup1150:
                ld12709_normal854 = frame0.var_m4C;
                if (((unsigned)ld12709_normal854 == 0)) {
                    goto seh_cleanup1151;
                } else {
                    goto seh_cleanup1155;
                }
seh_cleanup1151:
                goto seh_cleanup1152;
seh_cleanup1152:
                goto seh_cleanup1153;
seh_cleanup1153:
                frame0.var_m4C += 1;
                *(uint32_t *)((char*)&frame0 + 44) = 0;
                *(uint32_t *)((char*)&frame0 + 40) = 0;
                frame0.var_mFC = 0;
                frame0.var_m100 = -1073741675;
                ld12679851 = *(uint32_t *)((char*)&frame0 + 40);
                ld12684852 = *(uint32_t *)((char*)&frame0 + 44);
                RaiseException(-1073741675, frame0.var_mFC, ld12679851, (const uintptr_t *)(uintptr_t)(ld12684852));
                goto seh_cleanup1154;
seh_cleanup1154:
                goto seh_cleanup_done1156;
seh_cleanup1155:
                frame0.var_m4C = (ld12709_normal854 + 1);
                goto seh_cleanup1152;
seh_cleanup_done1156:;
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
seh_cleanup1165:
                goto seh_cleanup1166;
seh_cleanup1166:
                ld12709855 = frame0.var_m4C;
                if (((unsigned)ld12709855 == 0)) {
                    goto seh_cleanup1167;
                } else {
                    goto seh_cleanup1169;
                }
seh_cleanup1167:
                goto seh_cleanup1168;
seh_cleanup1168:
                goto seh_cleanup_done1170;
seh_cleanup1169:
                frame0.var_m4C = (ld12709855 + 1);
                goto seh_cleanup1168;
seh_cleanup_done1170:;
            }
        }
L_bb_783_finally_after_normal:
        ld12652_normal763 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld12652_normal763 + 1);
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_mFC = 0;
        frame0.var_m100 = -1073741675;
        ld12674_normal764 = *((uint32_t volatile*)(&frame0.var_mFC));
        ld12679_normal765 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld12684_normal766 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld12674_normal764, ld12679_normal765, (const uintptr_t *)(uintptr_t)(ld12684_normal766));
        goto L_bb_779;
L_bb_784_normal_normal:
        ld12709_normal_normal768 = *((uint32_t volatile*)(&frame0.var_m4C));
        if (((unsigned)ld12709_normal_normal768 == 0)) {
            goto L_bb_783_finally_after_normal;
        } else {
            goto L_bb_785_normal_normal;
        }
L_bb_785_normal_normal:
        frame0.var_m4C = (ld12709_normal_normal768 + 1);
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
    ld12632769 = frame0.var_m4C;
    EAX_976_0771 = ld12632769;
    goto L_bb_789;
L_bb_788:
    add12730770 = frame0.var_m4C + 1;
    frame0.var_m4C += 1;
    EAX_976_0771 = add12730770;
    goto L_bb_789;
L_bb_789:
    if (((unsigned)EAX_976_0771 == 2)) {
        goto L_bb_791;
    } else {
        goto L_bb_790;
    }
L_bb_790:
    *(uint32_t *)((char*)&frame0 + 44) = EAX_976_0771;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call12750772 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_792;
L_bb_791:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call12763773 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_792;
L_bb_792:
    call12774774 = sub_404860();
    call12784775 = sub_404D00();
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B8U);
    call12796776 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B8U));
    goto L_bb_793;
L_bb_793:
    sub_4059F1((frame0.var_m8 ^ (uint32_t)(uintptr_t)(&frame0.var_m74)));
    return 0;
L_bb_794:
    ld12851778 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28)))) = (ld12851778 + 1);
    *(uint32_t *)((char*)&frame0 + 44) = 1;
    add12862779 = EBP_57_0207 + 0x2C;
    *(uint32_t *)((char*)&frame0 + 40) = add12862779;
    _longjmpex((int32_t *)(uintptr_t)(add12862779), 1);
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
        ld12877780 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28))) = (ld12877780 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_798_normal;
    } __finally {
        if (!neverd_seh_normal) {
            ld12900800 = frame0.var_m4C;
            frame0.var_m4C = (ld12900800 + 1);
            *(uint32_t *)((char*)&frame0 + 44) = 1;
            *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 1);
            __builtin_unreachable();
        }
    }
L_bb_798_normal:
    ld12900_normal781 = frame0.var_m4C;
    goto L_bb_799_normal;
L_bb_799_normal:
    frame0.var_m4C = (ld12900_normal781 + 1);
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
            ld12942782 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28)))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0207 + 0x28))) = (ld12942782 + 1);
            *(uint32_t*)((char*)&frame0 + 44) = 0;
            *(uint32_t*)((char*)&frame0 + 40) = 0;
            frame0.var_mFC = 0;
            frame0.var_m100 = -1073741675;
            ld12964783 = *((uint32_t volatile*)(&frame0.var_mFC));
            memptr12968784 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 40));
            ld12969785 = *((uint32_t volatile*)(memptr12968784));
            memptr12973786 = (void*)(uint32_t)(uintptr_t)(((char*)&frame0 + 44));
            ld12974787 = *((uint32_t volatile*)(memptr12973786));
            RaiseException(-1073741675, ld12964783, ld12969785, (const uintptr_t *)(uintptr_t)(ld12974787));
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
        ld13010_normal789 = *((uint32_t volatile*)(&frame0.var_m4C));
        frame0.var_m4C = (ld13010_normal789 + 1);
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
                ld13061790 = *((uint32_t volatile*)(&frame0.var_m4C));
                frame0.var_m4C = (ld13061790 + 1);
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
    EBP_201_0792 = (uint32_t)(uintptr_t)(&frame0.var_m74);
    ESP_933_0793 = (uint32_t)(uintptr_t)(((char*)&frame0 + 40));
    goto L_bb_813;
L_seh_try_begin_39_1:
    EBP_201_0792 = (uint32_t)(uintptr_t)(&frame0.var_m74);
    ESP_933_0793 = (uint32_t)(uintptr_t)(((char*)&frame0 + 48));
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
                    ld13103794 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_201_0792 + 0x28)))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_201_0792 + 0x28))) = (ld13103794 + 1);
                    add13111795 = EBP_201_0792 + 0x28;
                    sub13113796 = ESP_933_0793 - 4;
                    *(uint32_t*)(void*)sub13113796 = add13111795;
                    add13117797 = EBP_201_0792 + 0x2C;
                    *(uint32_t*)(void*)(sub13113796 - 4) = add13117797;
                    call1313013801798 = sub_4011D0(add13117797, add13111795);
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
                    ld13156857 = frame0.var_m4C;
                    frame0.var_m4C = (ld13156857 + 1);
                    *(uint32_t *)((char*)&frame0 + 44) = 1;
                    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 216));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 216)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_819_normal:
            neverd_seh_normal = 0;
            frame0.var_m4C = (call1313013801798 + 1);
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

uint32_t sub_403DC0() {
    uint32_t call0;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m4;
        uint8_t gap10[80];
    } frame0;

    frame0.var_m4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75E0U);
    call0 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75E0U));
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403DE0, 0x403E9B) */
void sub_403DE0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld920;
    uint32_t ld106_normal1;
    uint32_t ld113_normal2;
    uint32_t ld120_normal3;
    uint32_t ld1466;
    uint32_t ld1557;
    uint32_t ld1138;
    uint32_t ld1209;
    uint32_t arg0_filter10;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    arg0_filter10 = arg0;
L_seh_try_begin_0_0:
    __try {
L_seh_try_begin_1_0:
        __try {
            frame0.var_m20 = 1;
            ld920 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld920 + 1);
            frame0.var_m20 = 0;
L_seh_try_end_1_1:
        } __finally {
            if (AbnormalTermination()) {
                if (!(frame0.var_m20)) {
                    goto L_bb_9;
                }
                ld1138 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if ((unsigned)ld1138 != 1) {
                    ld1209 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld1209 + 1);
                    goto L_bb_9;
                }
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 2;
                goto seh_finally_end12; /* __finally */
L_bb_9:
                /* __finally */
seh_finally_end12:;
            }
        }
        ld106_normal1 = *((uint32_t volatile*)(&frame0.var_m20));
        if (!(ld106_normal1)) {
            goto L_seh_try_end_0_1;
        }
        ld113_normal2 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if ((unsigned)ld113_normal2 == 1) {
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 2;
            goto L_seh_try_end_0_1;
        }
        ld120_normal3 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld120_normal3 + 1);
        goto L_seh_try_end_0_1;
L_seh_try_end_0_1:
    } __except ((int32_t)sub_403DE0_seh_filter_4210271((void *)GetExceptionInformation(), &arg0_filter10, &frame0)) {
L_bb_13:
        ld1466 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
        if ((unsigned)ld1466 != 2) {
            ld1557 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld1557 + 1);
        }
        goto L_bb_17;
    }
L_bb_17:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403EA0, 0x403F51) */
void sub_403EA0(uint32_t arg0, uint32_t arg1) {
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
                sub_403DC0();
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
        sub_403DC0();
        goto L_bb_15;
L_bb_8_normal:
        ld122_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld122_normal8 + 1);
        goto L_bb_15;
    } __except ((int32_t)sub_403EA0_seh_filter_4210463((void *)GetExceptionInformation(), &arg0_filter13, &frame0)) {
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
 * code=[0x403F60, 0x404077) */
void sub_403F60(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1302;
    uint32_t ld151_normal3;
    uint32_t ld158_normal4;
    uint32_t ld197_normal5;
    uint32_t ld207_normal6;
    uint32_t ld216_normal7;
    uint32_t ld224_normal8;
    uint32_t ld207_local_unwind9;
    uint32_t ld216_local_unwind10;
    uint32_t ld224_local_unwind11;
    uint32_t ld25012;
    uint32_t ld21613;
    uint32_t ld22414;
    uint32_t ld15815;
    uint32_t ld19716;
    uint32_t arg0_filter17;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[124];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter17 = arg0;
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
                ld1302 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1302 + 1);
                goto L_bb_5;
L_bb_5:
                frame0.var_m20 = 0;
                neverd_seh_normal = 1;
                goto L_bb_7_normal;
            } __finally {
                if (!neverd_seh_normal) {
seh_cleanup18:
                    goto seh_cleanup19;
seh_cleanup19:
                    if (((unsigned)frame0.var_m20 == 0)) {
                        goto seh_cleanup20;
                    } else {
                        goto seh_cleanup21;
                    }
seh_cleanup20:
                    goto seh_cleanup_done24;
seh_cleanup21:
                    ld15815 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld15815 != 3)) {
                        goto seh_cleanup22;
                    } else {
                        goto seh_cleanup23;
                    }
seh_cleanup22:
                    ld19716 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld19716 + 1);
                    goto seh_cleanup20;
seh_cleanup23:
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 6;
                    neverd_seh_normal = 1;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_bb_15_local_unwind;
                    #endif
seh_cleanup_done24:;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
L_bb_7_normal:
            neverd_seh_normal = 0;
            ld151_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld151_normal3 == 0)) {
                goto L_bb_6;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld158_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld158_normal4 != 3)) {
                goto L_bb_13_normal;
            } else {
                goto L_bb_9_normal;
            }
L_bb_9_normal:
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 6;
            neverd_seh_normal = 1;
            goto L_bb_15_local_unwind;
L_bb_13_normal:
            ld197_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld197_normal5 + 1);
            goto L_bb_6;
L_bb_6:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_15_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup26:
                goto seh_cleanup27;
seh_cleanup27:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup28;
                } else {
                    goto seh_cleanup29;
                }
seh_cleanup28:
                goto seh_cleanup_done32;
seh_cleanup29:
                ld21613 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld21613 != 6)) {
                    goto seh_cleanup30;
                } else {
                    goto seh_cleanup31;
                }
seh_cleanup30:
                ld22414 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld22414 + 1);
                goto seh_cleanup28;
seh_cleanup31:
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 9;
                goto seh_cleanup_done32;
seh_cleanup_done32:;
            }
        }
L_bb_15_normal:
        ld207_normal6 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld207_normal6 == 0)) {
            goto L_bb_26;
        } else {
            goto L_bb_16_normal;
        }
L_bb_16_normal:
        ld216_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld216_normal7 != 6)) {
            goto L_bb_18_normal;
        } else {
            goto L_bb_17_normal;
        }
L_bb_17_normal:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 9;
        goto L_bb_26;
L_bb_18_normal:
        ld224_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld224_normal8 + 1);
        goto L_bb_26;
L_bb_15_local_unwind:
        ld207_local_unwind9 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld207_local_unwind9 == 0)) {
            goto L_bb_12;
        } else {
            goto L_bb_16_local_unwind;
        }
L_bb_16_local_unwind:
        ld216_local_unwind10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld216_local_unwind10 != 6)) {
            goto L_bb_18_local_unwind;
        } else {
            goto L_bb_17_local_unwind;
        }
L_bb_17_local_unwind:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 9;
        goto L_bb_12;
L_bb_18_local_unwind:
        ld224_local_unwind11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld224_local_unwind11 + 1);
        goto L_bb_12;
    } __except ((int32_t)sub_403F60_seh_filter_4210754((void *)GetExceptionInformation(), &arg0_filter17, &frame0)) {
        goto L_bb_23;
    }
L_bb_12:
    return;
L_bb_23:
    ld25012 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld25012 + 1);
    goto L_bb_26;
L_bb_26:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404080, 0x404199) */
void sub_404080(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1342;
    uint32_t ld155_normal3;
    uint32_t ld162_normal4;
    uint32_t ld201_normal5;
    uint32_t ld212_normal6;
    uint32_t ld221_normal7;
    uint32_t ld232_normal9;
    uint32_t ld212_local_unwind10;
    uint32_t ld221_local_unwind11;
    uint32_t ld232_local_unwind13;
    uint32_t ld25614;
    uint32_t ld22115;
    uint32_t ld23217;
    uint32_t ld16218;
    uint32_t ld20119;
    uint32_t arg0_filter20;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[124];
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
                ld1342 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1342 + 1);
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
                    ld16218 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld16218 != 4)) {
                        goto seh_cleanup25;
                    } else {
                        goto seh_cleanup26;
                    }
seh_cleanup25:
                    ld20119 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld20119 + 1);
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
            ld155_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld155_normal3 == 0)) {
                goto L_bb_6;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld162_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld162_normal4 != 4)) {
                goto L_bb_13_normal;
            } else {
                goto L_bb_9_normal;
            }
L_bb_9_normal:
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 8;
            neverd_seh_normal = 1;
            goto L_bb_15_local_unwind;
L_bb_13_normal:
            ld201_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld201_normal5 + 1);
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
                ld22115 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld22115 != 8)) {
                    goto seh_cleanup33;
                } else {
                    goto seh_cleanup34;
                }
seh_cleanup33:
                ld23217 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld23217 + 1);
                goto seh_cleanup31;
seh_cleanup34:
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0xC;
                sub_403DC0();
                goto seh_cleanup35;
seh_cleanup35:
                goto seh_cleanup_done36;
seh_cleanup_done36:;
            }
        }
L_bb_15_normal:
        ld212_normal6 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld212_normal6 == 0)) {
            goto L_bb_24;
        } else {
            goto L_bb_16_normal;
        }
L_bb_16_normal:
        ld221_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld221_normal7 != 8)) {
            goto L_bb_18_normal;
        } else {
            goto L_bb_17_normal;
        }
L_bb_17_normal:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0xC;
        sub_403DC0();
        goto L_bb_24;
L_bb_18_normal:
        ld232_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld232_normal9 + 1);
        goto L_bb_24;
L_bb_15_local_unwind:
        ld212_local_unwind10 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld212_local_unwind10 == 0)) {
            goto L_bb_12;
        } else {
            goto L_bb_16_local_unwind;
        }
L_bb_16_local_unwind:
        ld221_local_unwind11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld221_local_unwind11 != 8)) {
            goto L_bb_18_local_unwind;
        } else {
            goto L_bb_17_local_unwind;
        }
L_bb_17_local_unwind:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0xC;
        sub_403DC0();
        goto L_bb_12;
L_bb_18_local_unwind:
        ld232_local_unwind13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld232_local_unwind13 + 1);
        goto L_bb_12;
    } __except ((int32_t)sub_404080_seh_filter_4211047((void *)GetExceptionInformation(), &arg0_filter20, &frame0)) {
        goto L_bb_21;
    }
L_bb_12:
    return;
L_bb_21:
    ld25614 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld25614 + 1);
    goto L_bb_24;
L_bb_24:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4041A0, 0x404292) */
void sub_4041A0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1102;
    uint32_t ld131_normal3;
    uint32_t ld138_normal4;
    uint32_t ld145_normal5;
    uint32_t ld155_normal6;
    uint32_t ld164_normal7;
    uint32_t ld172_normal8;
    uint32_t ld1989;
    uint32_t ld16410;
    uint32_t ld17211;
    uint32_t ld13812;
    uint32_t ld14513;
    uint32_t arg0_filter14;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter14 = arg0;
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
                ld1102 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1102 + 1);
                goto L_bb_5;
L_bb_5:
                frame0.var_m20 = 0;
                neverd_seh_normal = 1;
                goto L_bb_7_normal;
            } __finally {
                if (!neverd_seh_normal) {
seh_cleanup15:
                    goto seh_cleanup16;
seh_cleanup16:
                    if (((unsigned)frame0.var_m20 == 0)) {
                        goto seh_cleanup17;
                    } else {
                        goto seh_cleanup18;
                    }
seh_cleanup17:
                    goto seh_cleanup_done21;
seh_cleanup18:
                    ld13812 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld13812 != 5)) {
                        goto seh_cleanup19;
                    } else {
                        goto seh_cleanup20;
                    }
seh_cleanup19:
                    ld14513 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld14513 + 1);
                    goto seh_cleanup17;
seh_cleanup20:
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 10;
                    goto seh_cleanup_done21;
seh_cleanup_done21:;
                }
            }
L_bb_7_normal:
            neverd_seh_normal = 0;
            ld131_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld131_normal3 == 0)) {
                goto L_bb_6;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld138_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld138_normal4 != 5)) {
                goto L_bb_10_normal;
            } else {
                goto L_bb_9_normal;
            }
L_bb_9_normal:
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 10;
            goto L_bb_6;
L_bb_10_normal:
            ld145_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld145_normal5 + 1);
            goto L_bb_6;
L_bb_6:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_12_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup23:
                goto seh_cleanup24;
seh_cleanup24:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup25;
                } else {
                    goto seh_cleanup26;
                }
seh_cleanup25:
                goto seh_cleanup_done29;
seh_cleanup26:
                ld16410 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld16410 != 10)) {
                    goto seh_cleanup27;
                } else {
                    goto seh_cleanup28;
                }
seh_cleanup27:
                ld17211 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld17211 + 1);
                goto seh_cleanup25;
seh_cleanup28:
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0xF;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_25;
                #endif
seh_cleanup_done29:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_12_normal:
        ld155_normal6 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld155_normal6 == 0)) {
            goto L_bb_25;
        } else {
            goto L_bb_13_normal;
        }
L_bb_13_normal:
        ld164_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld164_normal7 != 10)) {
            goto L_bb_15_normal;
        } else {
            goto L_bb_14_normal;
        }
L_bb_14_normal:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0xF;
        goto L_bb_25;
L_bb_15_normal:
        ld172_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld172_normal8 + 1);
        goto L_bb_25;
    } __except ((int32_t)sub_4041A0_seh_filter_4211292((void *)GetExceptionInformation(), &arg0_filter14, &frame0)) {
        goto L_bb_21;
    }
L_bb_21:
    ld1989 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld1989 + 1);
    goto L_bb_25;
L_bb_25:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4042A0, 0x404393) */
void sub_4042A0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1132;
    uint32_t ld134_normal3;
    uint32_t ld141_normal4;
    uint32_t ld148_normal5;
    uint32_t ld159_normal6;
    uint32_t ld168_normal7;
    uint32_t ld179_normal9;
    uint32_t ld20310;
    uint32_t ld16811;
    uint32_t ld17913;
    uint32_t ld14114;
    uint32_t ld14815;
    uint32_t arg0_filter16;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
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
                ld1132 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1132 + 1);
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
                    ld14114 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld14114 != 6)) {
                        goto seh_cleanup21;
                    } else {
                        goto seh_cleanup22;
                    }
seh_cleanup21:
                    ld14815 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld14815 + 1);
                    goto seh_cleanup19;
seh_cleanup22:
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0xC;
                    goto seh_cleanup_done23;
seh_cleanup_done23:;
                }
            }
L_bb_7_normal:
            neverd_seh_normal = 0;
            ld134_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld134_normal3 == 0)) {
                goto L_bb_6;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld141_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld141_normal4 != 6)) {
                goto L_bb_10_normal;
            } else {
                goto L_bb_9_normal;
            }
L_bb_9_normal:
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0xC;
            goto L_bb_6;
L_bb_10_normal:
            ld148_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld148_normal5 + 1);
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
                ld16811 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld16811 != 0xC)) {
                    goto seh_cleanup29;
                } else {
                    goto seh_cleanup30;
                }
seh_cleanup29:
                ld17913 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld17913 + 1);
                goto seh_cleanup27;
seh_cleanup30:
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0x12;
                sub_403DC0();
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
        ld159_normal6 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld159_normal6 == 0)) {
            goto L_bb_22;
        } else {
            goto L_bb_13_normal;
        }
L_bb_13_normal:
        ld168_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld168_normal7 != 0xC)) {
            goto L_bb_15_normal;
        } else {
            goto L_bb_14_normal;
        }
L_bb_14_normal:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0x12;
        sub_403DC0();
        goto L_bb_22;
L_bb_15_normal:
        ld179_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld179_normal9 + 1);
        goto L_bb_22;
    } __except ((int32_t)sub_4042A0_seh_filter_4211553((void *)GetExceptionInformation(), &arg0_filter16, &frame0)) {
        goto L_bb_18;
    }
L_bb_18:
    ld20310 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld20310 + 1);
    goto L_bb_22;
L_bb_22:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4043A0, 0x4044CC) */
void sub_4043A0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1374;
    uint32_t ld153_normal5;
    uint32_t ld160_normal6;
    uint32_t ld168_normal7;
    uint32_t ld1988;
    uint32_t ld222_normal9;
    uint32_t ld231_normal10;
    uint32_t ld239_normal11;
    uint32_t ld26612;
    uint32_t ld23113;
    uint32_t ld23914;
    uint32_t ld16015;
    uint32_t ld16816;
    uint32_t arg0_filter30217;
    uint32_t arg0_filter18;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter30217 = arg0;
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_30;
        #endif
        __try {
            __try {
                frame0.var_m24 = 1;
                goto L_bb_5;
L_bb_5:
                __try {
                    frame0.var_m20 = 1;
                    ld1374 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1374 + 1);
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
                        ld16015 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld16015 != 7)) {
                            goto seh_cleanup24;
                        } else {
                            goto seh_cleanup25;
                        }
seh_cleanup24:
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld16015 + 10);
                        goto seh_cleanup22;
seh_cleanup25:
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0xE;
                        ld16816 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld16816 + 1);
                        goto seh_cleanup_done26;
seh_cleanup_done26:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld153_normal5 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld153_normal5 == 0)) {
                    goto L_bb_16;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld160_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld160_normal6 != 7)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0xE;
                ld168_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld168_normal7 + 1);
                goto L_bb_16;
L_bb_10_normal:
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld160_normal6 + 10);
                goto L_bb_16;
            } __except ((int32_t)sub_4043A0_seh_filter_4211776((void *)GetExceptionInformation(), &arg0_filter18, &frame0)) {
                goto L_bb_13;
            }
L_bb_13:
            ld1988 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1988 + 1);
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
                goto seh_cleanup_done34;
seh_cleanup31:
                ld23113 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld23113 != 0x1C)) {
                    goto seh_cleanup32;
                } else {
                    goto seh_cleanup33;
                }
seh_cleanup32:
                ld23914 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld23914 + 1);
                goto seh_cleanup30;
seh_cleanup33:
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0x23;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_30;
                #endif
seh_cleanup_done34:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_17_normal:
        ld222_normal9 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld222_normal9 == 0)) {
            goto L_bb_30;
        } else {
            goto L_bb_18_normal;
        }
L_bb_18_normal:
        ld231_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld231_normal10 != 0x1C)) {
            goto L_bb_20_normal;
        } else {
            goto L_bb_19_normal;
        }
L_bb_19_normal:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0x23;
        goto L_bb_30;
L_bb_20_normal:
        ld239_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld239_normal11 + 1);
        goto L_bb_30;
    } __except ((int32_t)sub_4043A0_seh_filter_4211862((void *)GetExceptionInformation(), &arg0_filter30217, &frame0)) {
        goto L_bb_26;
    }
L_bb_26:
    ld26612 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld26612 + 1);
    goto L_bb_30;
L_bb_30:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4044D0, 0x4045FD) */
void sub_4044D0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1402;
    uint32_t ld156_normal3;
    uint32_t ld163_normal4;
    uint32_t ld171_normal5;
    uint32_t ld2016;
    uint32_t ld226_normal7;
    uint32_t ld235_normal8;
    uint32_t ld247_normal10;
    uint32_t ld27211;
    uint32_t ld23512;
    uint32_t ld24714;
    uint32_t ld16315;
    uint32_t ld17116;
    uint32_t arg0_filter30617;
    uint32_t arg0_filter18;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter30617 = arg0;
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
                    ld1402 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1402 + 1);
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
                        ld16315 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld16315 != 8)) {
                            goto seh_cleanup24;
                        } else {
                            goto seh_cleanup25;
                        }
seh_cleanup24:
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld16315 + 10);
                        goto seh_cleanup22;
seh_cleanup25:
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0x10;
                        ld17116 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld17116 + 1);
                        goto seh_cleanup_done26;
seh_cleanup_done26:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld156_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld156_normal3 == 0)) {
                    goto L_bb_16;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld163_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld163_normal4 != 8)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0x10;
                ld171_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld171_normal5 + 1);
                goto L_bb_16;
L_bb_10_normal:
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld163_normal4 + 10);
                goto L_bb_16;
            } __except ((int32_t)sub_4044D0_seh_filter_4212080((void *)GetExceptionInformation(), &arg0_filter18, &frame0)) {
                goto L_bb_13;
            }
L_bb_13:
            ld2016 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld2016 + 1);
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
                ld23512 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld23512 != 0x20)) {
                    goto seh_cleanup32;
                } else {
                    goto seh_cleanup33;
                }
seh_cleanup32:
                ld24714 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld24714 + 1);
                goto seh_cleanup30;
seh_cleanup33:
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0x28;
                sub_403DC0();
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
        ld226_normal7 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld226_normal7 == 0)) {
            goto L_bb_27;
        } else {
            goto L_bb_18_normal;
        }
L_bb_18_normal:
        ld235_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld235_normal8 != 0x20)) {
            goto L_bb_20_normal;
        } else {
            goto L_bb_19_normal;
        }
L_bb_19_normal:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0x28;
        sub_403DC0();
        goto L_bb_27;
L_bb_20_normal:
        ld247_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld247_normal10 + 1);
        goto L_bb_27;
    } __except ((int32_t)sub_4044D0_seh_filter_4212171((void *)GetExceptionInformation(), &arg0_filter30617, &frame0)) {
        goto L_bb_23;
    }
L_bb_23:
    ld27211 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld27211 + 1);
    goto L_bb_27;
L_bb_27:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404600, 0x40472B) */
void sub_404600(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1374;
    uint32_t ld153_normal5;
    uint32_t ld160_normal6;
    uint32_t ld168_normal7;
    uint32_t ld2018;
    uint32_t ld225_normal9;
    uint32_t ld234_normal10;
    uint32_t ld242_normal11;
    uint32_t ld26612;
    uint32_t ld23413;
    uint32_t ld24214;
    uint32_t ld16015;
    uint32_t ld16816;
    uint32_t arg0_filter30017;
    uint32_t arg0_filter18;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter30017 = arg0;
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_29;
        #endif
        __try {
            __try {
                frame0.var_m24 = 1;
                goto L_bb_5;
L_bb_5:
                __try {
                    frame0.var_m20 = 1;
                    ld1374 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1374 + 1);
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
                        ld16015 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld16015 != 9)) {
                            goto seh_cleanup24;
                        } else {
                            goto seh_cleanup25;
                        }
seh_cleanup24:
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld16015 + 10);
                        goto seh_cleanup22;
seh_cleanup25:
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0x12;
                        ld16816 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld16816 + 1);
                        goto seh_cleanup_done26;
seh_cleanup_done26:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld153_normal5 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld153_normal5 == 0)) {
                    goto L_bb_18;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld160_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld160_normal6 != 9)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0x12;
                ld168_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld168_normal7 + 1);
                goto L_bb_18;
L_bb_10_normal:
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld160_normal6 + 10);
                goto L_bb_18;
            } __except ((int32_t)sub_404600_seh_filter_4212384((void *)GetExceptionInformation(), &arg0_filter18, &frame0)) {
                goto L_bb_15;
            }
L_bb_15:
            ld2018 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld2018 + 1);
            goto L_bb_18;
L_bb_18:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_19_normal;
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
                goto seh_cleanup_done34;
seh_cleanup31:
                ld23413 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld23413 != 0x24)) {
                    goto seh_cleanup32;
                } else {
                    goto seh_cleanup33;
                }
seh_cleanup32:
                ld24214 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld24214 + 1);
                goto seh_cleanup30;
seh_cleanup33:
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0x2D;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_29;
                #endif
seh_cleanup_done34:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_19_normal:
        ld225_normal9 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld225_normal9 == 0)) {
            goto L_bb_29;
        } else {
            goto L_bb_20_normal;
        }
L_bb_20_normal:
        ld234_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld234_normal10 != 0x24)) {
            goto L_bb_22_normal;
        } else {
            goto L_bb_21_normal;
        }
L_bb_21_normal:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0x2D;
        goto L_bb_29;
L_bb_22_normal:
        ld242_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld242_normal11 + 1);
        goto L_bb_29;
    } __except ((int32_t)sub_404600_seh_filter_4212473((void *)GetExceptionInformation(), &arg0_filter30017, &frame0)) {
        goto L_bb_25;
    }
L_bb_25:
    ld26612 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld26612 + 1);
    goto L_bb_29;
L_bb_29:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404730, 0x40485D) */
void sub_404730(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1414;
    uint32_t ld157_normal5;
    uint32_t ld164_normal6;
    uint32_t ld175_normal8;
    uint32_t ld2049;
    uint32_t ld224_normal10;
    uint32_t ld233_normal11;
    uint32_t ld241_normal12;
    uint32_t ld26613;
    uint32_t ld23314;
    uint32_t ld24115;
    uint32_t ld16416;
    uint32_t ld17518;
    uint32_t arg0_filter30319;
    uint32_t arg0_filter20;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter30319 = arg0;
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
                    ld1414 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1414 + 1);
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
                        ld16416 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld16416 != 10)) {
                            goto seh_cleanup26;
                        } else {
                            goto seh_cleanup27;
                        }
seh_cleanup26:
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld16416 + 10);
                        goto seh_cleanup24;
seh_cleanup27:
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0x14;
                        sub_403DC0();
                        goto seh_cleanup28;
seh_cleanup28:
                        ld17518 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld17518 + 1);
                        goto seh_cleanup_done29;
seh_cleanup_done29:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld157_normal5 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld157_normal5 == 0)) {
                    goto L_bb_16;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld164_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld164_normal6 != 10)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0x14;
                sub_403DC0();
                goto L_bb_9_normal_seh_cont;
L_bb_9_normal_seh_cont:
                ld175_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld175_normal8 + 1);
                goto L_bb_16;
L_bb_10_normal:
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld164_normal6 + 10);
                goto L_bb_16;
            } __except ((int32_t)sub_404730_seh_filter_4212693((void *)GetExceptionInformation(), &arg0_filter20, &frame0)) {
                goto L_bb_13;
            }
L_bb_13:
            ld2049 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld2049 + 1);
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
                ld23314 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld23314 != 0x28)) {
                    goto seh_cleanup35;
                } else {
                    goto seh_cleanup36;
                }
seh_cleanup35:
                ld24115 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld24115 + 1);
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
        ld224_normal10 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld224_normal10 == 0)) {
            goto L_bb_27;
        } else {
            goto L_bb_18_normal;
        }
L_bb_18_normal:
        ld233_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld233_normal11 != 0x28)) {
            goto L_bb_20_normal;
        } else {
            goto L_bb_19_normal;
        }
L_bb_19_normal:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0x32;
        goto L_bb_27;
L_bb_20_normal:
        ld241_normal12 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld241_normal12 + 1);
        goto L_bb_27;
    } __except ((int32_t)sub_404730_seh_filter_4212779((void *)GetExceptionInformation(), &arg0_filter30319, &frame0)) {
        goto L_bb_23;
    }
L_bb_23:
    ld26613 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld26613 + 1);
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U);
    call1 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75F4U));
    frame0.var_m20 = 0;
    goto L_bb_2;
L_bb_2:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403DE0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_6;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_4;
    }
L_bb_4:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U);
    call3913 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call4145 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_9;
L_bb_8:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call4206 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_9;
L_bb_9:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x761CU);
    call4277 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x761CU));
    frame0.var_m20 = 0;
    goto L_bb_10;
L_bb_10:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403EA0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_14;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_12;
    }
L_bb_12:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U);
    call4569 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call48111 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_17;
L_bb_16:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call48712 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_17;
L_bb_17:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x762CU);
    call49413 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x762CU));
    frame0.var_m20 = 0;
    goto L_bb_18;
L_bb_18:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403F60((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_22;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_20;
    }
L_bb_20:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U);
    call52315 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call54817 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_25;
L_bb_24:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call55418 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_25;
L_bb_25:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x763CU);
    call56119 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x763CU));
    frame0.var_m20 = 0;
    goto L_bb_26;
L_bb_26:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404080((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_30;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_28;
    }
L_bb_28:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U);
    call59021 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call61523 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_33;
L_bb_32:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call62124 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_33;
L_bb_33:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x764CU);
    call62825 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x764CU));
    frame0.var_m20 = 0;
    goto L_bb_34;
L_bb_34:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_4041A0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_38;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_36;
    }
L_bb_36:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U);
    call65727 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call68229 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_41;
L_bb_40:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call68830 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_41;
L_bb_41:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x765CU);
    call69531 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x765CU));
    frame0.var_m20 = 0;
    goto L_bb_42;
L_bb_42:
    __try {
        frame0.var_m34 = 0;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_4042A0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_46;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_44;
    }
L_bb_44:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U);
    call72433 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call74935 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_49;
L_bb_48:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call75536 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_49;
L_bb_49:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x766CU);
    call76237 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x766CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U);
    call79139 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call81641 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_57;
L_bb_56:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call82242 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_57;
L_bb_57:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x767CU);
    call82943 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x767CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U);
    call85845 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call88347 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_65;
L_bb_64:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call88948 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_65;
L_bb_65:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x768CU);
    call89649 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x768CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U);
    call92551 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call95053 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_73;
L_bb_72:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call95654 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
    goto L_bb_73;
L_bb_73:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x769CU);
    call96355 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x769CU));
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
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U);
    call99257 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7604U));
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
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU);
    call101759 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x714CU));
    goto L_bb_80;
L_bb_80:
    return call101759;
L_bb_81:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U);
    call104860 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7160U));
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
    uint32_t sel3301;
    uint32_t call33815;
    uint32_t call34416;
    uint32_t sel3752;
    uint32_t call38318;
    uint32_t call38919;
    uint32_t call40720;
    uint32_t sel4213;
    uint32_t call42921;
    uint32_t call43522;
    uint32_t call43823;
    uint32_t sel4474;
    uint32_t call45524;
    void* memptr46025;
    uint32_t call46126;
    uint32_t sub47227;
    uint32_t sel4935;
    uint32_t call50129;
    uint32_t call50730;
    uint32_t call52531;
    uint32_t sel5416;
    uint32_t call54832;
    uint32_t call55433;
    uint32_t ld58235;
    uint32_t call59536;
    uint32_t call60137;
    uint32_t call60738;
    uint32_t call61339;
    uint32_t call61940;
    uint32_t ld64742;
    uint32_t call66143;
    uint32_t call66744;
    uint32_t call67345;
    uint32_t call67946;
    uint32_t call68547;
    uint32_t call70348;
    uint32_t ld71349;
    uint32_t call72850;
    uint32_t call75951;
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

    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D8U);
    call7 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D8U));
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
    sel0 = ((unsigned)ECX_6_011 != 3) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U);
    frame0.var_m34 = sel0;
    call31412 = sub_403DA0(sel0);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    call32013 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U));
    call32314 = sub_405050();
    sel3301 = ((unsigned)call32314 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    frame0.var_m3C = sel3301;
    call33815 = sub_403DA0(sel3301);
    frame0.var_m40 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7714U);
    call34416 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7714U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m44 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405130((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel3752 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 1) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    frame0.var_m48 = sel3752;
    call38318 = sub_403DA0(sel3752);
    frame0.var_m4C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7724U);
    call38919 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7724U));
    *(uint32_t *)&frame0.var_m20 = 1;
    frame0.var_m50 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call40720 = sub_4058C0((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel4213 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    frame0.var_m54 = sel4213;
    call42921 = sub_403DA0(sel4213);
    frame0.var_m58 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7734U);
    call43522 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7734U));
    call43823 = sub_4051C0();
    sel4474 = ((unsigned)call43823 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    frame0.var_m5C = sel4474;
    call45524 = sub_403DA0(sel4474);
    memptr46025 = (void*)(uint32_t)(uintptr_t)(&frame0.var_m60);
    frame0.var_m60 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7744U);
    call46126 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7744U));
    *(uint32_t *)&frame0.var_m20 = 0;
    sub47227 = (uint32_t)(uintptr_t)(&frame0.var_m60) - 4;
    frame0.var_m64 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4052C0((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel4935 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 2) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    frame0.var_m68 = sel4935;
    call50129 = sub_403DA0(sel4935);
    frame0.var_m6C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7754U);
    call50730 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7754U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m70 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call52531 = sub_405390((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel5416 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 7) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    frame0.var_m34 = sel5416;
    call54832 = sub_403DA0(sel5416);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7764U);
    call55433 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7764U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405520((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld58235 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld58235 == 4) {
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U);
        call60137 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U));
        goto L_bb_9;
    }
    frame0.var_m34 = ld58235;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7774U);
    call59536 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7774U));
L_bb_9:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7780U);
    call60738 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7780U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x733CU);
    call61339 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x733CU));
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7790U);
    call61940 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7790U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m40 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405650((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld64742 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld64742 == 6) {
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U);
        call66744 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U));
        goto L_bb_12;
    }
    frame0.var_m34 = ld64742;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7774U);
    call66143 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7774U));
L_bb_12:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A0U);
    call67345 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A0U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x733CU);
    call67946 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x733CU));
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77B0U);
    call68547 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77B0U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m40 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call70348 = sub_4059E0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld71349 = *(uint32_t *)&frame0.var_m20;
    if (ld71349) {
        frame0.var_m34 = ld71349;
        frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7774U);
        call72850 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7774U));
        return call72850;
    }
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U);
    call75951 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F4U));
L_bb_16:
    return call75951;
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
                    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ACU);
                    sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ACU));
                    ld908 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld908 + 1);
                }
            }
L_bb_7_normal:
            neverd_seh_normal = 0;
            frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ACU);
            sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76ACU));
            goto L_bb_7_normal_seh_cont;
L_bb_7_normal_seh_cont:
            ld90_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld90_normal4 + 1);
            neverd_seh_normal = 1;
            goto L_bb_8_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76BCU);
                sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76BCU));
            }
        }
L_bb_8_normal:
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76BCU);
        sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76BCU));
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
            ((volatile uint8_t*)(unk_400000 + 37816))[image_byte3] = ((const uint8_t*)&image_bits2)[image_byte3];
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
                        ((volatile uint8_t*)(unk_400000 + 37816))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
                }
            }
        }
L_bb_13_local_unwind:
        neverd_seh_normal = 0;
        { uint32_t image_bits4 = 0;
            for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
                ((volatile uint8_t*)(unk_400000 + 37816))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
        }
        neverd_seh_normal = 1;
        goto L_bb_18_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits17 = 10;
                for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                    ((volatile uint8_t*)(unk_400000 + 37816))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
            }
        }
    }
L_bb_18_local_unwind:
    { uint32_t image_bits6 = 10;
        for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
            ((volatile uint8_t*)(unk_400000 + 37816))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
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
                        ((volatile uint8_t*)(unk_400000 + 37816))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
                }
            }
        }
L_bb_13_local_unwind138:
        neverd_seh_normal = 0;
        { uint32_t image_bits8 = 0;
            for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
                ((volatile uint8_t*)(unk_400000 + 37816))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
        }
        goto L_bb_10;
L_bb_10:
        ld1001 = 0;
        for (unsigned image_byte10 = 0; image_byte10 < 4; ++image_byte10)
            ((uint8_t*)&ld1001)[image_byte10] = ((volatile uint8_t*)(unk_400000 + 37816))[image_byte10];
        EAX_6_00 = ld1001;
        neverd_seh_normal = 1;
        goto L_bb_2;
L_bb_13_normal:
        neverd_seh_normal = 0;
        { uint32_t image_bits11 = 0;
            for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
                ((volatile uint8_t*)(unk_400000 + 37816))[image_byte12] = ((const uint8_t*)&image_bits11)[image_byte12];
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
                    ((volatile uint8_t*)(unk_400000 + 37816))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
            }
        }
    }
L_bb_18_normal:
    { uint32_t image_bits13 = 10;
        for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
            ((volatile uint8_t*)(unk_400000 + 37816))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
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
        ((uint8_t*)&ld370)[image_byte4] = ((volatile uint8_t*)(unk_400000 + 36868))[image_byte4];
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
            ((volatile uint8_t*)(unk_400000 + 37816))[image_byte3] = ((const uint8_t*)&image_bits2)[image_byte3];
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
                    ((volatile uint8_t*)(unk_400000 + 37816))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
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
                            ((volatile uint8_t*)(unk_400000 + 37816))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
                    }
                }
            }
L_bb_14_local_unwind:
            neverd_seh_normal = 0;
            { uint32_t image_bits4 = 0;
                for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
                    ((volatile uint8_t*)(unk_400000 + 37816))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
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
                    ((volatile uint8_t*)(unk_400000 + 37816))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
            }
        }
    }
L_bb_22_local_unwind:
    { uint32_t image_bits6 = 10;
        for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
            ((volatile uint8_t*)(unk_400000 + 37816))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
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
                            ((volatile uint8_t*)(unk_400000 + 37816))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
                    }
                }
            }
L_bb_14_local_unwind146:
            neverd_seh_normal = 0;
            { uint32_t image_bits8 = 0;
                for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
                    ((volatile uint8_t*)(unk_400000 + 37816))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
            }
            goto L_bb_11;
L_bb_11:
            ld1031 = 0;
            for (unsigned image_byte10 = 0; image_byte10 < 4; ++image_byte10)
                ((uint8_t*)&ld1031)[image_byte10] = ((volatile uint8_t*)(unk_400000 + 37816))[image_byte10];
            EAX_6_00 = ld1031;
            neverd_seh_normal = 1;
            goto L_bb_3;
L_bb_14_normal:
            neverd_seh_normal = 0;
            { uint32_t image_bits11 = 0;
                for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
                    ((volatile uint8_t*)(unk_400000 + 37816))[image_byte12] = ((const uint8_t*)&image_bits11)[image_byte12];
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
                    ((volatile uint8_t*)(unk_400000 + 37816))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
            }
        }
    }
L_bb_22_normal:
    { uint32_t image_bits13 = 10;
        for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
            ((volatile uint8_t*)(unk_400000 + 37816))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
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
            ((volatile uint8_t*)(unk_400000 + 37816))[image_byte39] = ((const uint8_t*)&image_bits38)[image_byte39];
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
                            ((volatile uint8_t*)(unk_400000 + 37816))[image_byte54] = ((const uint8_t*)&image_bits53)[image_byte54];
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
                                    ((volatile uint8_t*)(unk_400000 + 37816))[image_byte56] = ((const uint8_t*)&image_bits55)[image_byte56];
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
                            ((volatile uint8_t*)(unk_400000 + 37816))[image_byte41] = ((const uint8_t*)&image_bits40)[image_byte41];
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
                            ((volatile uint8_t*)(unk_400000 + 37816))[image_byte58] = ((const uint8_t*)&image_bits57)[image_byte58];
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
                    ((volatile uint8_t*)(unk_400000 + 37816))[image_byte43] = ((const uint8_t*)&image_bits42)[image_byte43];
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
                            ((uint8_t*)&ld17112)[image_byte44] = ((volatile uint8_t*)(unk_400000 + 37816))[image_byte44];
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
                                    ((volatile uint8_t*)(unk_400000 + 37816))[image_byte60] = ((const uint8_t*)&image_bits59)[image_byte60];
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
                            ((volatile uint8_t*)(unk_400000 + 37816))[image_byte46] = ((const uint8_t*)&image_bits45)[image_byte46];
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
                    ((uint8_t*)&ld18016)[image_byte47] = ((volatile uint8_t*)(unk_400000 + 37816))[image_byte47];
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
                            ((volatile uint8_t*)(unk_400000 + 37816))[image_byte49] = ((const uint8_t*)&image_bits48)[image_byte49];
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
                    ((uint8_t*)&ld18620)[image_byte50] = ((volatile uint8_t*)(unk_400000 + 37816))[image_byte50];
                ESI_1_00 = ESI_5_011;
                EAX_6_01 = ld18620;
                neverd_seh_normal = 1;
                goto L_bb_5;
            } __finally {
                if (!neverd_seh_normal) {
                    ld23832 = frame0->var_m20;
                    { uint32_t image_bits61 = 10;
                        for (unsigned image_byte62 = 0; image_byte62 < 4; ++image_byte62)
                            ((volatile uint8_t*)(unk_400000 + 37816))[image_byte62] = ((const uint8_t*)&image_bits61)[image_byte62];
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
                            ((volatile uint8_t*)(unk_400000 + 37816))[image_byte64] = ((const uint8_t*)&image_bits63)[image_byte64];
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
                            ((volatile uint8_t*)(unk_400000 + 37816))[image_byte66] = ((const uint8_t*)&image_bits65)[image_byte66];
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
                    ((volatile uint8_t*)(unk_400000 + 37816))[image_byte52] = ((const uint8_t*)&image_bits51)[image_byte52];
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
uint32_t sub_4058C0(uint32_t arg0) {extern void Test82(long *); Test82((long *)arg0);return 0;}

uint32_t sub_4059E0(uint32_t arg0) {extern void Test90(long *); Test90((long *)arg0);return 0;}

void sub_4059F1(uint32_t arg0) {
    uint32_t ld0;

    ld0 = 0;
    for (unsigned image_byte1 = 0; image_byte1 < 4; ++image_byte1)
        ((uint8_t*)&ld0)[image_byte1] = ((volatile uint8_t*)(unk_400000 + 36868))[image_byte1];
    if (arg0 != (unsigned)ld0) {
        sub_405CCA();
        __builtin_unreachable();
    }
    return;
}

uint32_t sub_4059FF(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg31);

uint32_t sub_405A2E(uint32_t arg0, uint32_t arg1);

uint32_t sub_405A51();

uint32_t sub_405AFC();

uint32_t sub_405B04();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405B16, 0x405C98) */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) uint32_t sub_405B16();
static uint32_t __fastcall neverd_startup_sub_405B16(uint32_t neverd_startup_reg) __asm__("neverd_startup_sub_405B16");
static __attribute__((used, noinline)) uint32_t __fastcall neverd_startup_sub_405B16(uint32_t neverd_startup_reg);

uint32_t sub_405C98();

uint32_t sub_405CA2(uint32_t arg0) {
    uint32_t call2;
    uint32_t call233;
    uint32_t icall0;
    uint32_t ld1;
    _Alignas(16) struct {
        uint8_t gap0[20];
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap1C[84];
    } frame0;

    frame0.var_m8 = 0;
    frame0.var_mC = 0x405CAD;
    call2 = ((uint32_t)(uintptr_t)SetUnhandledExceptionFilter(0));
    frame0.var_m8 = arg0;
    frame0.var_mC = 0x405CB6;
    call233 = UnhandledExceptionFilter((void *)(uintptr_t)(arg0));
    frame0.var_m8 = -1073740791;
    frame0.var_mC = 0x405CC1;
    icall0 = ((uint32_t)(uintptr_t)GetCurrentProcess());
    frame0.var_mC = icall0;
    ld1 = frame0.var_m8;
    return TerminateProcess((void *)(uintptr_t)(icall0), ld1);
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

extern uint8_t unk_400000[];
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) uint32_t sub_406136(uint32_t arg0);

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

/* sub_401530.seh_filter.4199973 */
static uint32_t sub_401530_seh_filter_4199973(void* exception_pointers, void* frame) {
    uint32_t ld3719_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld3719_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + 0x28))));
    return ld3719_filter0;
}

/* sub_401530.seh_filter.4200093 */
static uint32_t sub_401530_seh_filter_4200093(void* exception_pointers, void* frame) {
    uint32_t ld3846_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld3846_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + 0x28))));
    return ld3846_filter0;
}

/* sub_401530.seh_filter.4200213 */
static uint32_t sub_401530_seh_filter_4200213(void* exception_pointers, void* frame) {
    uint32_t ld3975_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld3975_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + 0x28))));
    return ld3975_filter0;
}

/* sub_401530.seh_filter.4200315 */
static uint32_t sub_401530_seh_filter_4200315(void* exception_pointers, void* frame) {
    uint32_t ld4069_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld4069_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + 0x28))));
    return ld4069_filter0;
}

/* sub_401530.seh_filter.4200474 */
static uint32_t sub_401530_seh_filter_4200474(void* exception_pointers, void* frame) {
    uint32_t ld4239_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld4239_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + 0x28))));
    return ld4239_filter0;
}

/* sub_401530.seh_filter.4200635 */
static uint32_t sub_401530_seh_filter_4200635(void* exception_pointers, void* frame) {
    uint32_t ld4384_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld4384_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + 0x28))));
    return ld4384_filter0;
}

/* sub_401530.seh_filter.4200761 */
static uint32_t sub_401530_seh_filter_4200761(void* exception_pointers, void* frame) {
    uint32_t ld4488_filter0;
    uint32_t ld4492_filter1;
    uint32_t ld4496_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld4488_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -20))));
    ld4492_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4488_filter0)));
    ld4496_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4492_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -64)))) = ld4496_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4496_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4200898 */
static uint32_t sub_401530_seh_filter_4200898(void* exception_pointers, void* frame) {
    uint32_t ld4616_filter0;
    uint32_t ld4620_filter1;
    uint32_t ld4624_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld4616_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -20))));
    ld4620_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4616_filter0)));
    ld4624_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4620_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -68)))) = ld4624_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4624_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201029 */
static uint32_t sub_401530_seh_filter_4201029(void* exception_pointers, void* frame) {
    uint32_t ld4740_filter0;
    uint32_t ld4744_filter1;
    uint32_t ld4748_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld4740_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -20))));
    ld4744_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4740_filter0)));
    ld4748_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4744_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -72)))) = ld4748_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4748_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201158 */
static uint32_t sub_401530_seh_filter_4201158(void* exception_pointers, void* frame) {
    uint32_t ld4871_filter0;
    uint32_t ld4875_filter1;
    uint32_t ld4879_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld4871_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -20))));
    ld4875_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4871_filter0)));
    ld4879_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4875_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -76)))) = ld4879_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4879_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201288 */
static uint32_t sub_401530_seh_filter_4201288(void* exception_pointers, void* frame) {
    uint32_t ld4984_filter0;
    uint32_t ld4988_filter1;
    uint32_t ld4992_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld4984_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -20))));
    ld4988_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4984_filter0)));
    ld4992_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4988_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -80)))) = ld4992_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4992_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201347 */
static uint32_t sub_401530_seh_filter_4201347(void* exception_pointers, void* frame) {
    uint32_t ld5045_filter0;
    uint32_t ld5049_filter1;
    uint32_t ld5053_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld5045_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -20))));
    ld5049_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5045_filter0)));
    ld5053_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5049_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -84)))) = ld5053_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5053_filter2 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201520 */
static uint32_t sub_401530_seh_filter_4201520(void* exception_pointers, void* frame) {
    uint32_t ld5214_filter0;
    uint32_t ld5218_filter1;
    uint32_t ld5222_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld5214_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -20))));
    ld5218_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5214_filter0)));
    ld5222_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5218_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -88)))) = ld5222_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5222_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201579 */
static uint32_t sub_401530_seh_filter_4201579(void* exception_pointers, void* frame) {
    uint32_t ld5275_filter0;
    uint32_t ld5279_filter1;
    uint32_t ld5283_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld5275_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -20))));
    ld5279_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5275_filter0)));
    ld5283_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5279_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -92)))) = ld5283_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5283_filter2 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4201783 */
static uint32_t sub_401530_seh_filter_4201783(void* exception_pointers, void* frame) {
    uint32_t ld5465_filter0;
    uint32_t ld5469_filter1;
    uint32_t ld5473_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld5465_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -20))));
    ld5469_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5465_filter0)));
    ld5473_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5469_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -96)))) = ld5473_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5473_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4203559 */
static uint32_t sub_401530_seh_filter_4203559(void* exception_pointers, void* frame) {
    uint32_t registration_source_frame7182_filter2;
    uint32_t add7183_filter1;
    uint32_t ld7194_filter0;
    uint32_t call7205_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value4, 4);
    }
    registration_source_frame7182_filter2 = (uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116;
    add7183_filter1 = registration_source_frame7182_filter2 + 0x28;
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -240) - 4)) = add7183_filter1;
    ld7194_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((registration_source_frame7182_filter2 + -20))));
    *(uint32_t *)((void*)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -240) - 4) - 4)) = ld7194_filter0;
    call7205_filter3 = sub_4013C0(ld7194_filter0, add7183_filter1);
    return call7205_filter3;
}

/* sub_401530.seh_filter.4203736 */
static uint32_t sub_401530_seh_filter_4203736(void* exception_pointers, void* frame) {
    uint32_t ld7342_filter0;
    uint32_t ld7346_filter1;
    uint32_t ld7350_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value3, 4);
    }
    ld7342_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -20))));
    ld7346_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld7342_filter0)));
    ld7350_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld7346_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + -100)))) = ld7350_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld7350_filter2 - -1073741675 == 0)) & 0x1))));
}

/* sub_401530.seh_filter.4207831 */
static uint32_t sub_401530_seh_filter_4207831(void* exception_pointers, void* frame) {
    uint32_t ld10838_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld10838_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + 0x28))));
    return ld10838_filter0;
}

/* sub_401530.seh_filter.4208182 */
static uint32_t sub_401530_seh_filter_4208182(void* exception_pointers, void* frame) {
    uint32_t ld11191_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld11191_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + 0x28))));
    return ld11191_filter0;
}

/* sub_401530.seh_filter.4208231 */
static uint32_t sub_401530_seh_filter_4208231(void* exception_pointers, void* frame) {
    uint32_t ld11264_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x98U)), &memory_value1, 4);
    }
    ld11264_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x120U)))) + -116) + 0x28))));
    return (ld11264_filter0 + -3);
}

/* sub_403DE0.seh_filter.4210271 */
static uint32_t sub_403DE0_seh_filter_4210271(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld129_filter1;
    uint32_t ld137_filter2;
    uint32_t call140_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value4, 4);
    }
    ld129_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld129_filter1 + 1);
    ld137_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld137_filter2 != 1) {
        return 0;
    }
    call140_filter3 = sub_403DC0();
    return call140_filter3;
}

/* sub_403EA0.seh_filter.4210463 */
static uint32_t sub_403EA0_seh_filter_4210463(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_403F60.seh_filter.4210754 */
static uint32_t sub_403F60_seh_filter_4210754(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld233_filter1;
    uint32_t ld241_filter2;
    uint32_t call244_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    ld233_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld233_filter1 + 3);
    ld241_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld241_filter2 != 3) {
        return 0;
    }
    call244_filter3 = sub_403DC0();
    return call244_filter3;
}

/* sub_404080.seh_filter.4211047 */
static uint32_t sub_404080_seh_filter_4211047(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld240_filter1;
    uint32_t ld248_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld240_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld240_filter1 + 4);
    ld248_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld248_filter2 - 4 == 0)) & 0x1))));
}

/* sub_4041A0.seh_filter.4211292 */
static uint32_t sub_4041A0_seh_filter_4211292(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld181_filter1;
    uint32_t ld189_filter2;
    uint32_t call192_filter3;
    uint32_t EAX_12_04;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value5, 4);
    }
    ld181_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld181_filter1 + 5);
    ld189_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld189_filter2 != 5) {
        EAX_12_04 = 0;
        goto L_bb_20_filter;
    }
    call192_filter3 = sub_403DC0();
    EAX_12_04 = call192_filter3;
L_bb_20_filter:
    return EAX_12_04;
}

/* sub_4042A0.seh_filter.4211553 */
static uint32_t sub_4042A0_seh_filter_4211553(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld187_filter1;
    uint32_t ld195_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld187_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld187_filter1 + 6);
    ld195_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld195_filter2 - 6 == 0)) & 0x1))));
}

/* sub_4043A0.seh_filter.4211776 */
static uint32_t sub_4043A0_seh_filter_4211776(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld182_filter1;
    uint32_t ld190_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld182_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld182_filter1 + 7);
    ld190_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld190_filter2 - 7 == 0)) & 0x1))));
}

/* sub_4043A0.seh_filter.4211862 */
static uint32_t sub_4043A0_seh_filter_4211862(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld248_filter1;
    uint32_t ld256_filter2;
    uint32_t call259_filter3;
    uint32_t EAX_19_04;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value5, 4);
    }
    ld248_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld248_filter1 + 7);
    ld256_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld256_filter2 != 0x1C) {
        EAX_19_04 = 0;
        goto L_bb_25_filter;
    }
    call259_filter3 = sub_403DC0();
    EAX_19_04 = call259_filter3;
L_bb_25_filter:
    return EAX_19_04;
}

/* sub_4044D0.seh_filter.4212080 */
static uint32_t sub_4044D0_seh_filter_4212080(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld185_filter1;
    uint32_t ld193_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld185_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld185_filter1 + 8);
    ld193_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld193_filter2 - 8 == 0)) & 0x1))));
}

/* sub_4044D0.seh_filter.4212171 */
static uint32_t sub_4044D0_seh_filter_4212171(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld255_filter1;
    uint32_t ld263_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld255_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld255_filter1 + 8);
    ld263_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld263_filter2 - 0x20 == 0)) & 0x1))));
}

/* sub_404600.seh_filter.4212384 */
static uint32_t sub_404600_seh_filter_4212384(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld183_filter1;
    uint32_t ld191_filter2;
    uint32_t call194_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    ld183_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld183_filter1 + 9);
    ld191_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld191_filter2 != 9) {
        return 0;
    }
    call194_filter3 = sub_403DC0();
    return call194_filter3;
}

/* sub_404600.seh_filter.4212473 */
static uint32_t sub_404600_seh_filter_4212473(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld250_filter1;
    uint32_t ld258_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld250_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld250_filter1 + 9);
    ld258_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld258_filter2 - 0x24 == 0)) & 0x1))));
}

/* sub_404730.seh_filter.4212693 */
static uint32_t sub_404730_seh_filter_4212693(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld188_filter1;
    uint32_t ld196_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld188_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld188_filter1 + 10);
    ld196_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld196_filter2 - 10 == 0)) & 0x1))));
}

/* sub_404730.seh_filter.4212779 */
static uint32_t sub_404730_seh_filter_4212779(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld249_filter1;
    uint32_t ld257_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld249_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld249_filter1 + 10);
    ld257_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld257_filter2 - 0x28 == 0)) & 0x1))));
}

/* sub_404D00.seh_filter.4214120 */
static uint32_t sub_404D00_seh_filter_4214120(void* exception_pointers, void* frame) {
    uint32_t call289_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x58U)), &memory_value1, 4);
    }
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x70U)))) + -48) - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E8U);
    call289_filter0 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E8U));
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
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x30U)))) + -44) - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76CCU);
    call113_filter2 = sub_403DA0((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76CCU));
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

/* sub_405B16.seh_filter.4217917 */
static uint32_t sub_405B16_seh_filter_4217917(void* exception_pointers, void* frame);

/* sub_405F08.seh_filter.4218733 */
static uint32_t sub_405F08_seh_filter_4218733(void* exception_pointers, void* frame);


uint8_t unk_400000[47000]={
#include "image.inc"
};
int _fltused;
void mainCRTStartup(void) { *(uint32_t*)(unk_400000+28876)=(uint32_t)&_controlfp_s; printf("enter\n");fflush(0);unsigned val=sub_401530();printf("done %x\n",val);fflush(0);ExitProcess(0); }
