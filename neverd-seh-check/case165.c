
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
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401430, 0x4014A4) */
void sub_401430(uint32_t arg0) {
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
    uint32_t call62;
    uint32_t call356763;
    uint32_t ld3634_normal64;
    uint32_t ld360965;
    uint32_t call362066;
    uint32_t call365267;
    uint32_t call366568;
    uint32_t add369869;
    uint32_t EAX_18_070;
    uint32_t call371871;
    uint32_t call373172;
    uint32_t call374473;
    uint32_t ld377874;
    uint32_t ld378375;
    uint32_t ld378876;
    uint32_t ld381178;
    uint32_t sub382579;
    uint32_t EAX_28_080;
    uint32_t call384581;
    uint32_t call385882;
    uint32_t call387183;
    uint32_t ld390584;
    uint32_t ld391085;
    uint32_t ld391586;
    uint32_t ld394088;
    uint32_t add395489;
    uint32_t EAX_38_090;
    uint32_t call397491;
    uint32_t call398792;
    uint32_t call400093;
    uint32_t ld402494;
    uint32_t ld402895;
    uint32_t add402996;
    uint32_t add404897;
    uint32_t EAX_49_098;
    uint32_t call406899;
    uint32_t call4081100;
    uint32_t call4094101;
    uint32_t ld4132102;
    uint32_t ld4137103;
    uint32_t ld4142104;
    uint32_t ld4186_normal106;
    uint32_t ld4192_normal107;
    uint32_t ld4180108;
    uint32_t sel109;
    uint32_t EAX_63_0110;
    uint32_t call4242111;
    uint32_t call4255112;
    uint32_t call4268113;
    uint32_t ld4296114;
    uint32_t ld4300115;
    uint32_t ld4331_normal116;
    uint32_t ld4337_normal117;
    uint32_t ld4325118;
    uint32_t sel4369119;
    uint32_t EAX_79_0120;
    uint32_t call4389121;
    uint32_t call4402122;
    uint32_t call4415123;
    uint32_t ld4453125;
    uint32_t add4485126;
    uint32_t EAX_92_0127;
    uint32_t call4505128;
    uint32_t call4518129;
    uint32_t call4531130;
    uint32_t ld4581132;
    uint32_t add4614133;
    uint32_t EAX_106_0134;
    uint32_t call4634135;
    uint32_t call4647136;
    uint32_t call4660137;
    uint32_t ld4705139;
    uint32_t sub4737140;
    uint32_t EAX_120_0141;
    uint32_t call4757142;
    uint32_t call4770143;
    uint32_t call4783144;
    uint32_t ld4836146;
    uint32_t sub4869147;
    uint32_t EAX_134_0148;
    uint32_t call4889149;
    uint32_t call4902150;
    uint32_t call4915151;
    uint32_t ld4949153;
    uint32_t ld5010155;
    uint32_t ld5044156;
    uint32_t call5058157;
    uint32_t call5071158;
    uint32_t add5087159;
    uint32_t EAX_157_0160;
    uint32_t EAX_158_0161;
    uint32_t call5107162;
    uint32_t call5120163;
    uint32_t call5133164;
    uint32_t ld5179166;
    uint32_t ld5240168;
    uint32_t ld5273169;
    uint32_t call5287170;
    uint32_t call5300171;
    uint32_t add5316172;
    uint32_t EAX_182_0173;
    uint32_t EAX_183_0174;
    uint32_t call5336175;
    uint32_t call5349176;
    uint32_t call5362177;
    uint32_t ld5405179;
    uint32_t EAX_191_0180;
    uint32_t call5420181;
    uint32_t ld5463182;
    uint32_t ld5487183;
    uint32_t call5504184;
    uint32_t call5517185;
    uint32_t ld5551_normal186;
    uint32_t EBP_51_0187;
    uint32_t sub5560188;
    uint32_t ld5578189;
    uint32_t call5592190;
    uint32_t call5618191;
    uint32_t call5631192;
    uint32_t ld5750_normal194;
    uint32_t ld5690195;
    uint32_t call5703196;
    uint32_t ld5720197;
    uint32_t ld5750_local_unwind198;
    uint32_t ld5744199;
    uint32_t call5774200;
    uint32_t call5787201;
    uint32_t ld5822_normal202;
    uint32_t EBP_57_0203;
    uint32_t add5830204;
    uint32_t ld5845205;
    uint32_t sub5852206;
    uint32_t call5859207;
    uint32_t call5885208;
    uint32_t call5898209;
    uint32_t add5919210;
    uint32_t ld5957212;
    uint32_t call5970213;
    uint32_t call5996214;
    uint32_t call6009215;
    uint32_t add6030216;
    uint32_t ld6065218;
    uint32_t call6078219;
    uint32_t call6110220;
    uint32_t call6123221;
    uint32_t add6138222;
    uint32_t call6156223;
    uint32_t add6180224;
    uint32_t call6199225;
    uint32_t call6212226;
    uint32_t call6225227;
    uint32_t add6240228;
    uint32_t call6258229;
    uint32_t add6282230;
    uint32_t call6301231;
    uint32_t call6314232;
    uint32_t call6327233;
    uint32_t add6344234;
    uint32_t ld6378236;
    uint32_t add6435_normal237;
    uint32_t ld6399238;
    uint32_t call6412239;
    uint32_t call6451240;
    uint32_t call6464241;
    uint32_t add6479242;
    uint32_t call6497243;
    uint32_t add6521244;
    uint32_t add6533245;
    uint32_t EAX_311_0246;
    uint32_t call6553247;
    uint32_t call6566248;
    uint32_t call6579249;
    uint32_t call6611250;
    uint32_t ld6630251;
    uint32_t ld6658252;
    uint32_t ld6663253;
    uint32_t ld6668254;
    uint32_t ld6713_normal256;
    uint32_t ld12961_normal257;
    uint32_t add6740258;
    uint32_t add6752259;
    uint32_t EAX_330_0260;
    uint32_t call6772261;
    uint32_t call6785262;
    uint32_t call6798263;
    uint32_t call6830264;
    uint32_t add6880265;
    uint32_t add6892266;
    uint32_t EAX_349_0267;
    uint32_t call6912268;
    uint32_t call6925269;
    uint32_t call6938270;
    uint32_t call6970271;
    uint32_t add7020272;
    uint32_t add7032273;
    uint32_t EAX_365_0274;
    uint32_t call7052275;
    uint32_t call7065276;
    uint32_t call7078277;
    uint32_t ld7098278;
    uint32_t ld7164280;
    uint32_t ld7177281;
    uint32_t add7184282;
    uint32_t EAX_383_0283;
    uint32_t call7204284;
    uint32_t call7217285;
    uint32_t call7230286;
    uint32_t ld7282288;
    uint32_t add7315289;
    uint32_t EAX_397_0290;
    uint32_t call7335291;
    uint32_t call7348292;
    uint32_t call7361293;
    uint32_t call7374294;
    uint32_t call7387295;
    uint8_t DL_192_0_low296;
    uint32_t EDX_192_0297;
    uint32_t ECX_207_0298;
    uint32_t EAX_405_0299;
    uint32_t ld7415300;
    uint32_t add7416301;
    uint32_t ld7427302;
    uint32_t ld7434303;
    uint32_t ECX_224_0304;
    uint32_t EAX_430_0305;
    uint32_t add7437306;
    uint32_t ECX_225_0307;
    uint32_t EAX_432_0308;
    uint32_t add7442309;
    uint32_t call7458310;
    uint32_t call7471311;
    uint32_t call7484312;
    uint8_t CL_201_0_low313;
    uint32_t ECX_213_0314;
    uint32_t ESI_30_0315;
    uint32_t EAX_413_0316;
    uint32_t ld7527317;
    uint32_t add7552318;
    uint32_t EAX_421_0319;
    uint32_t add7559320;
    uint32_t call7594321;
    uint32_t call7607322;
    uint32_t call7620323;
    uint8_t DL_209_0_low324;
    uint32_t EDX_209_0325;
    uint32_t ECX_227_0326;
    uint32_t EAX_435_0327;
    uint32_t ld7650328;
    uint32_t add7651329;
    uint32_t ld7662330;
    uint32_t add7663331;
    uint32_t ld7674332;
    uint32_t ECX_245_0333;
    uint32_t EAX_463_0334;
    uint32_t add7678335;
    uint32_t ld7688336;
    uint32_t ld7695337;
    uint32_t ECX_247_0338;
    uint32_t EAX_468_0339;
    uint32_t add7698340;
    uint32_t ECX_248_0341;
    uint32_t EAX_470_0342;
    uint32_t add7703343;
    uint32_t call7719344;
    uint32_t call7732345;
    uint32_t call7745346;
    uint8_t CL_221_0_low347;
    uint32_t ECX_233_0348;
    uint32_t ESI_37_0349;
    uint32_t EAX_443_0350;
    uint32_t ld7848_local_unwind351;
    uint32_t ld7854_local_unwind352;
    uint32_t ld7788353;
    uint32_t ld7848_normal354;
    uint32_t ld7854_normal355;
    uint32_t ld7812356;
    uint32_t add7834357;
    uint32_t EAX_454_0358;
    uint32_t add7841359;
    uint32_t call7895360;
    uint32_t call7908361;
    uint32_t call7921362;
    uint8_t DL_228_0_low363;
    uint32_t EDX_228_0364;
    uint32_t ECX_250_0365;
    uint32_t EAX_475_0366;
    uint32_t ld7975_normal367;
    uint32_t ld7981_normal368;
    uint32_t EAX_485_0369;
    uint32_t t57_201_0370;
    uint32_t add7984371;
    uint32_t call8000372;
    uint32_t call8013373;
    uint32_t call8026374;
    uint8_t CL_247_0_low375;
    uint32_t ECX_259_0376;
    uint32_t ESI_46_0377;
    uint32_t EAX_486_0378;
    uint32_t ld8075_normal379;
    uint32_t ld8081_normal380;
    uint32_t t57_204_0381;
    uint32_t EBP_100_0382;
    uint32_t ld8107383;
    uint32_t add8122384;
    uint32_t call8137385;
    uint32_t call8150386;
    uint32_t call8163387;
    uint8_t DL_243_0_low388;
    uint32_t EDX_243_0389;
    uint32_t ECX_268_0390;
    uint32_t EAX_502_0391;
    uint32_t ld8238_normal392;
    uint32_t ld8244_normal393;
    uint32_t ld8216394;
    uint32_t ld8257_normal395;
    uint32_t ld8263_normal396;
    uint32_t EAX_517_0397;
    uint32_t t57_212_0398;
    uint32_t add8266399;
    uint32_t call8281400;
    uint32_t call8294401;
    uint32_t call8307402;
    uint8_t DL_252_0_low403;
    uint32_t EDX_252_0404;
    uint32_t ECX_279_0405;
    uint32_t ESI_51_0406;
    uint32_t EAX_518_0407;
    uint32_t ld8340408;
    uint32_t EAX_521_0409;
    uint32_t call8353410;
    uint32_t add8363411;
    uint32_t ld8376412;
    uint32_t ld8383413;
    uint32_t ECX_297_0414;
    uint32_t EAX_544_0415;
    uint32_t add8384416;
    uint32_t add8385417;
    uint32_t call8390418;
    uint32_t call8403419;
    uint8_t DL_258_0_low420;
    uint32_t EDX_258_0421;
    uint32_t ECX_285_0422;
    uint32_t ESI_53_0423;
    uint32_t EAX_527_0424;
    uint32_t ld8451425;
    uint32_t EAX_535_0426;
    uint32_t call8465427;
    uint32_t add8509428;
    uint32_t add8510429;
    uint32_t call8534430;
    uint32_t call8547431;
    uint8_t DL_270_0_low432;
    uint32_t EDX_270_0433;
    uint32_t ECX_300_0434;
    uint32_t EAX_548_0435;
    uint32_t ld8580436;
    uint32_t EAX_551_0437;
    uint32_t call8593438;
    uint32_t add8604439;
    uint32_t ld8615440;
    uint32_t add8616441;
    uint32_t ld8627442;
    uint32_t ECX_319_0443;
    uint32_t EAX_578_0444;
    uint32_t add8630445;
    uint32_t ld8640446;
    uint32_t ld8647447;
    uint32_t ECX_321_0448;
    uint32_t EAX_583_0449;
    uint32_t add8649450;
    uint32_t call8654451;
    uint32_t call8667452;
    uint8_t DL_276_0_low453;
    uint32_t EDX_276_0454;
    uint32_t ECX_306_0455;
    uint32_t ESI_59_0456;
    uint32_t EAX_557_0457;
    uint32_t ld8802_local_unwind458;
    uint32_t ld8808_local_unwind459;
    uint32_t ld8715460;
    uint32_t EAX_568_0461;
    uint32_t call8729462;
    uint32_t ld8802_normal463;
    uint32_t ld8808_normal464;
    uint32_t ld8767465;
    uint32_t add8794466;
    uint32_t add8795467;
    uint32_t call8838468;
    uint32_t call8851469;
    uint32_t ld8886_normal470;
    uint32_t add8887_normal471;
    uint32_t EAX_590_0472;
    uint32_t EBP_116_0473;
    uint32_t add8894474;
    uint32_t sub8901475;
    uint32_t call8908476;
    uint32_t call8921477;
    uint32_t call8934478;
    uint32_t ld8969_normal479;
    uint32_t EBP_117_0480;
    uint32_t ld8995481;
    uint32_t call9010482;
    uint32_t call9036483;
    uint32_t call9049484;
    uint32_t ld9104_normal485;
    uint32_t ld9082486;
    uint32_t ld9117_normal487;
    uint32_t add9118_normal488;
    uint32_t EAX_619_0489;
    uint32_t EBP_121_0490;
    uint32_t add9125491;
    uint32_t sub9132492;
    uint32_t call9139493;
    uint32_t call9152494;
    uint32_t call9165495;
    uint32_t ld9190496;
    uint32_t ld9207497;
    uint32_t ld9213498;
    uint32_t add9214499;
    uint32_t EAX_630_0500;
    uint32_t call9225501;
    uint32_t EAX_632_0502;
    uint32_t call9246503;
    uint32_t call9260504;
    uint32_t ld9280505;
    uint32_t ld9308506;
    uint32_t EAX_640_0507;
    uint32_t call9327508;
    uint32_t EAX_643_0509;
    uint32_t call9348510;
    uint32_t call9361511;
    uint32_t ld9382512;
    uint32_t ld9399513;
    uint32_t ld9407514;
    uint32_t add9408515;
    uint32_t add9415516;
    uint32_t ld9426517;
    uint32_t EAX_659_0518;
    uint32_t add9429519;
    uint32_t EAX_661_0520;
    uint32_t call9439521;
    uint32_t EAX_663_0522;
    uint32_t call9460523;
    uint32_t call9474524;
    uint32_t ld9494525;
    uint32_t ld9529_local_unwind526;
    uint32_t ld9523527;
    uint32_t EAX_671_0528;
    uint32_t call9542529;
    uint32_t EAX_674_0530;
    uint32_t call9576531;
    uint32_t call9589532;
    uint32_t ld9610533;
    uint32_t ld9643_normal534;
    uint32_t add9644_normal535;
    uint32_t EAX_687_0536;
    uint32_t EAX_688_0537;
    uint32_t call9655538;
    uint32_t EAX_690_0539;
    uint32_t call9676540;
    uint32_t call9690541;
    uint32_t ld9710542;
    uint32_t ld9743_normal543;
    uint32_t EBP_139_0544;
    uint32_t ld9769545;
    uint32_t EAX_705_0546;
    uint32_t call9788547;
    uint32_t EAX_707_0548;
    uint32_t call9809549;
    uint32_t call9823550;
    uint32_t ld9843551;
    uint32_t ld9897_normal552;
    uint32_t ld9875553;
    uint32_t ld9910_normal554;
    uint32_t add9911_normal555;
    uint32_t EAX_721_0556;
    uint32_t EAX_722_0557;
    uint32_t call9922558;
    uint32_t EAX_724_0559;
    uint32_t call9943560;
    uint32_t call9957561;
    uint32_t call997813749562;
    uint32_t ld10043_normal563;
    uint32_t ld10015564;
    uint32_t call10028565;
    uint32_t call10062566;
    uint32_t call10075567;
    uint32_t EDI_15_0568;
    uint32_t ESI_64_0569;
    uint32_t call1010913750570;
    uint32_t ld10187_normal571;
    uint32_t ld10145572;
    uint32_t call10158573;
    uint32_t add10169574;
    uint32_t add10176575;
    uint32_t call10206576;
    uint32_t call10219577;
    uint32_t ld10244578;
    uint32_t ld10303_normal579;
    uint32_t ld10275580;
    uint32_t call10288581;
    uint32_t call10322582;
    uint32_t call10335583;
    uint32_t call1036113751584;
    uint32_t ld10424_normal585;
    uint32_t ld10430_normal586;
    uint32_t ld10398587;
    uint32_t call1040513752588;
    uint32_t ESI_69_0589;
    uint32_t ld10493_normal590;
    uint32_t ld10465591;
    uint32_t call10478592;
    uint32_t call10512593;
    uint32_t call10525594;
    uint32_t call1055113753595;
    uint32_t ld10648_normal596;
    uint32_t ld10656_normal597;
    uint32_t ld10589598;
    uint32_t ld10670_normal599;
    uint32_t ld10619600;
    uint32_t call10632601;
    uint32_t call10689602;
    uint32_t call10702603;
    uint32_t ld10737604;
    uint32_t ld10742605;
    uint32_t ld10747606;
    uint32_t ld10772608;
    uint32_t ld10791609;
    uint32_t ld10846_normal610;
    uint32_t ld10816611;
    uint32_t EAX_805_0612;
    uint32_t call10831613;
    uint32_t call10865614;
    uint32_t call10878615;
    uint32_t ld10960_normal616;
    uint32_t ld10991_normal_normal617;
    uint32_t ld10919618;
    uint32_t call10932619;
    uint32_t call11016620;
    uint32_t call11029621;
    uint32_t call11042622;
    uint32_t call11055623;
    uint32_t ld11090624;
    uint32_t ld11095625;
    uint32_t ld11100626;
    uint32_t ld11125628;
    uint32_t ld11140629;
    uint32_t ld11163630;
    uint32_t ld11168631;
    uint32_t ld11173632;
    uint32_t ld11198634;
    uint32_t add11212635;
    uint32_t EAX_837_0636;
    uint32_t EAX_838_0637;
    uint32_t call11232638;
    uint32_t call11245639;
    uint32_t call11258640;
    uint32_t ld11278641;
    uint32_t ld11302642;
    uint32_t ld11307643;
    uint32_t ld11312644;
    uint32_t ld11336646;
    uint32_t add11343647;
    uint32_t EAX_850_0648;
    uint32_t call11363649;
    uint32_t call11376650;
    uint32_t call11389651;
    uint32_t call11402652;
    uint32_t call11415653;
    uint32_t ld11437654;
    uint32_t call11442655;
    uint32_t and11461656;
    uint32_t call11480657;
    void* memptr11499658;
    double call1150913758659;
    double x87_narrow660;
    uint64_t v661;
    void* memptr11531662;
    double call1154113759663;
    double x87_narrow11554664;
    uint64_t v665;
    uint32_t ld11565666;
    uint32_t add11567667;
    uint32_t ld11573668;
    uint32_t EDI_24_0669;
    uint32_t ESI_81_0670;
    uint32_t add11582671;
    uint32_t ld11588672;
    uint32_t EDI_26_0673;
    uint32_t ESI_84_0674;
    uint32_t call11603675;
    uint32_t call11616676;
    uint32_t ld11633677;
    uint32_t call11651678;
    uint32_t call11664679;
    uint32_t ld11706_normal680;
    uint32_t ld11728_normal681;
    uint32_t ld11733_normal682;
    uint32_t ld11738_normal683;
    uint32_t ld11699685;
    uint32_t add11764686;
    uint32_t EAX_884_0687;
    uint32_t call11784688;
    uint32_t call11797689;
    uint32_t call11810690;
    uint32_t ld11844691;
    uint32_t ld11849692;
    uint32_t ld11854693;
    uint32_t ld11896_normal695;
    uint32_t ld11918_normal696;
    uint32_t ld11923_normal697;
    uint32_t ld11928_normal698;
    uint32_t ld11889700;
    uint32_t add11954701;
    uint32_t EAX_896_0702;
    uint32_t call11974703;
    uint32_t call11987704;
    uint32_t call12000705;
    uint32_t ld12023706;
    uint32_t ld12044_normal707;
    uint32_t ld12056_normal708;
    uint32_t ld12060_normal709;
    uint32_t ld12066_normal710;
    uint32_t ld12071_normal711;
    uint32_t ld12082_normal712;
    uint32_t ld12038713;
    uint32_t add12096714;
    uint32_t ld12107715;
    uint32_t ESI_90_0716;
    uint32_t EAX_913_0717;
    uint32_t call12122718;
    uint32_t call12135719;
    uint32_t call12148720;
    uint32_t ld12172721;
    uint32_t ld12176722;
    uint32_t ld12180723;
    uint32_t ld12191724;
    uint32_t ld12224_normal725;
    uint32_t ld12236_normal726;
    uint32_t ld12240_normal727;
    uint32_t ld12245_normal728;
    uint32_t ld12256_normal729;
    uint32_t ld12212730;
    uint32_t add12270731;
    uint32_t ld12281732;
    uint32_t ESI_93_0733;
    uint32_t EAX_933_0734;
    uint32_t call12296735;
    uint32_t call12309736;
    uint32_t call12322737;
    uint32_t ld12338738;
    uint32_t ld12342739;
    uint32_t ld12346740;
    uint32_t ld12394_normal741;
    uint32_t ld12406_normal742;
    uint32_t ld12410_normal743;
    uint32_t ld12415_normal744;
    uint32_t ld12428_normal_normal745;
    uint32_t ld12434_normal_normal746;
    uint32_t ld12368747;
    uint32_t add12455748;
    uint32_t EAX_954_0749;
    uint32_t call12475750;
    uint32_t call12488751;
    uint32_t call12501752;
    uint32_t ld12528753;
    uint32_t ld12533754;
    uint32_t ld12538755;
    uint32_t ld12592_normal757;
    uint32_t ld12614_normal758;
    uint32_t ld12619_normal759;
    uint32_t ld12624_normal760;
    uint32_t ld12649_normal_normal762;
    uint32_t ld12572763;
    uint32_t add12670764;
    uint32_t EAX_973_0765;
    uint32_t call12690766;
    uint32_t call12703767;
    uint32_t call12714768;
    uint32_t call12724769;
    uint32_t call12736770;
    uint32_t ld12776771;
    uint32_t add12787772;
    uint32_t ld12802773;
    uint32_t ld12825_normal774;
    uint32_t ld12867775;
    uint32_t ld12889776;
    uint32_t ld12894777;
    uint32_t ld12899778;
    uint32_t ld12935_normal780;
    uint32_t ld12986781;
    uint32_t EBP_201_0783;
    uint32_t ESP_912_0784;
    uint32_t ld13028785;
    uint32_t add13036786;
    uint32_t sub13038787;
    uint32_t add13042788;
    uint32_t call1305513768789;
    uint32_t ld3634790;
    uint32_t ld12825791;
    uint32_t add6435792;
    uint32_t ld7975793;
    uint32_t ld7981794;
    uint32_t ld8257795;
    uint32_t ld8263796;
    uint32_t ld8886797;
    uint32_t add8887798;
    uint32_t ld9117799;
    uint32_t add9118800;
    uint32_t ld9643801;
    uint32_t add9644802;
    uint32_t ld9910803;
    uint32_t add9911804;
    uint32_t ld10043805;
    uint32_t ld10187806;
    uint32_t ld10303807;
    uint32_t ld10493808;
    uint32_t ld10670809;
    uint32_t ld10846810;
    uint32_t ld10991_nested811;
    uint32_t ld10960812;
    uint32_t ld10991_normal813;
    uint32_t ld10991814;
    uint32_t ld4186815;
    uint32_t ld4331816;
    uint32_t ld5551817;
    uint32_t ld5822818;
    uint32_t ld8075819;
    uint32_t ld8081820;
    uint32_t ld8969821;
    uint32_t ld9743822;
    uint32_t ld10424823;
    uint32_t ld11733824;
    uint32_t ld11738825;
    uint32_t ld11923827;
    uint32_t ld11928828;
    uint32_t ld12060830;
    uint32_t ld12071831;
    uint32_t ld12218832;
    uint32_t ld12240833;
    uint32_t ld12245834;
    uint32_t ld12434_nested835;
    uint32_t ld12375836;
    uint32_t ld12410837;
    uint32_t ld12415838;
    uint32_t ld12434_normal839;
    uint32_t ld12434840;
    uint32_t ld12649_nested841;
    uint32_t ld12619842;
    uint32_t ld12624843;
    uint32_t ld12649_normal845;
    uint32_t ld12649846;
    uint32_t ld12961847;
    uint32_t ld13081848;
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
    volatile unsigned char seh_inner_normal849;
    volatile unsigned char seh_inner_normal850;
    volatile unsigned char seh_inner_normal851;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    frame0.var_m78 = -1;
    goto L_bb_1;
L_bb_1:
    frame0.var_m10 = 1;
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7128U);
    call62 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7128U));
    frame0.var_m14 = 0;
    frame0.var_m54 = 0xFFF;
    frame0.var_m18 = (uint32_t)(uintptr_t)(&frame0.var_m8);
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U);
    call356763 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7144U));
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
seh_cleanup898:
            goto seh_cleanup899;
seh_cleanup899:
            ld3634790 = frame0.var_m8;
            if (((unsigned)frame0.var_m20 != 0)) {
                goto seh_cleanup900;
            } else {
                goto seh_cleanup902;
            }
seh_cleanup900:
            goto seh_cleanup901;
seh_cleanup901:
            goto seh_cleanup_done903;
seh_cleanup902:
            frame0.var_m8 = (ld3634790 + 1);
            goto seh_cleanup901;
seh_cleanup_done903:;
        }
    }
L_bb_6_normal:
    ld3634_normal64 = frame0.var_m8;
    if (((unsigned)frame0.var_m20 != 0)) {
        goto L_bb_3_finally_after;
    } else {
        goto L_bb_7_normal;
    }
L_bb_7_normal:
    frame0.var_m8 = (ld3634_normal64 + 1);
    goto L_bb_3_finally_after;
L_bb_3_finally_after:
    ld360965 = frame0.var_m8;
    goto L_bb_4;
L_bb_4:
    if (((unsigned)ld360965 == 2)) {
        goto L_bb_9;
    } else {
        goto L_bb_5;
    }
L_bb_5:
    *(uint32_t *)((char*)&frame0 + 36) = ld360965;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call362066 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_10;
L_bb_9:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call365267 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_10;
L_bb_10:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7174U);
    call366568 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7174U));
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
    add369869 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_18_070 = add369869;
    goto L_bb_15;
L_seh_try_end_1_1:
    __try {
        EAX_18_070 = 1;
        goto L_bb_15;
    } __except ((int32_t)sub_4014B0_seh_filter_4199829((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_13;
    }
L_bb_15:
    if (((unsigned)EAX_18_070 == 1)) {
        goto L_bb_17;
    } else {
        goto L_bb_16;
    }
L_bb_16:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_18_070;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call371871 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_18;
L_bb_17:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call373172 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_18;
L_bb_18:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7184U);
    call374473 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7184U));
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
        ld377874 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld378375 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld378876 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld377874, ld378375, (const uintptr_t *)(uintptr_t)(ld378876));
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
    ld381178 = frame0.var_m8;
    EAX_28_080 = ld381178;
    goto L_bb_23;
L_bb_22:
    sub382579 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_28_080 = sub382579;
    goto L_bb_23;
L_bb_23:
    if (((unsigned)EAX_28_080 == (unsigned)-1)) {
        goto L_bb_25;
    } else {
        goto L_bb_24;
    }
L_bb_24:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_28_080;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call384581 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_26;
L_bb_25:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call385882 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_26;
L_bb_26:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7194U);
    call387183 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7194U));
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
        ld390584 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld391085 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld391586 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld390584, ld391085, (const uintptr_t *)(uintptr_t)(ld391586));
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
    ld394088 = frame0.var_m8;
    EAX_38_090 = ld394088;
    goto L_bb_31;
L_bb_30:
    add395489 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_38_090 = add395489;
    goto L_bb_31;
L_bb_31:
    if (((unsigned)EAX_38_090 == 2)) {
        goto L_bb_33;
    } else {
        goto L_bb_32;
    }
L_bb_32:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_38_090;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call397491 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_34;
L_bb_33:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call398792 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_34;
L_bb_34:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71A4U);
    call400093 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71A4U));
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
        ld402494 = *((uint32_t volatile*)(&frame0.var_m14));
        ld402895 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld402494))));
        add402996 = ld402895 + 1;
        frame0.var_m8 = add402996;
        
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
    add404897 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_49_098 = add404897;
    goto L_bb_39;
L_seh_try_end_4_1:
    __try {
        EAX_49_098 = add402996;
        goto L_bb_39;
    } __except ((int32_t)sub_4014B0_seh_filter_4200171((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_37;
    }
L_bb_39:
    if (((unsigned)EAX_49_098 == 2)) {
        goto L_bb_41;
    } else {
        goto L_bb_40;
    }
L_bb_40:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_49_098;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call406899 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_42;
L_bb_41:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4081100 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_42;
L_bb_42:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71B4U);
    call4094101 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71B4U));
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
            ld4132102 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld4137103 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld4142104 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld4132102, ld4137103, (const uintptr_t *)(uintptr_t)(ld4142104));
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
seh_cleanup905:
                goto seh_cleanup906;
seh_cleanup906:
                ld4186815 = frame0.var_m8;
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup907;
                } else {
                    goto seh_cleanup909;
                }
seh_cleanup907:
                goto seh_cleanup908;
seh_cleanup908:
                goto seh_cleanup_done910;
seh_cleanup909:
                frame0.var_m8 = (ld4186815 + 1);
                goto seh_cleanup908;
seh_cleanup_done910:;
            }
        }
L_bb_47_normal:
        ld4186_normal106 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4192_normal107 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld4192_normal107 == 0)) {
            goto L_bb_45_finally_after;
        } else {
            goto L_bb_48_normal;
        }
L_bb_48_normal:
        frame0.var_m8 = (ld4186_normal106 + 1);
        goto L_bb_45_finally_after;
L_bb_45_finally_after:
        ld4180108 = *((uint32_t volatile*)(&frame0.var_m8));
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
    sel109 = ((unsigned)frame0.var_m8 == 2) ? 3 : frame0.var_m8;
    frame0.var_m8 = sel109;
    EAX_63_0110 = sel109;
    goto L_bb_53;
L_seh_try_end_5_1:
    __try {
        EAX_63_0110 = ld4180108;
        goto L_bb_53;
    } __except ((int32_t)sub_4014B0_seh_filter_4200330((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_51;
    }
L_bb_53:
    if (((unsigned)EAX_63_0110 == 3)) {
        goto L_bb_55;
    } else {
        goto L_bb_54;
    }
L_bb_54:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_63_0110;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4242111 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_56;
L_bb_55:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4255112 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_56;
L_bb_56:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71C4U);
    call4268113 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71C4U));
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
            ld4296114 = *((uint32_t volatile*)(&frame0.var_m14));
            ld4300115 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld4296114))));
            frame0.var_m8 = (ld4300115 + 1);
            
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
seh_cleanup912:
                goto seh_cleanup913;
seh_cleanup913:
                ld4331816 = frame0.var_m8;
                if (((unsigned)frame0.var_m28 == 0)) {
                    goto seh_cleanup914;
                } else {
                    goto seh_cleanup916;
                }
seh_cleanup914:
                goto seh_cleanup915;
seh_cleanup915:
                goto seh_cleanup_done917;
seh_cleanup916:
                frame0.var_m8 = (ld4331816 + 1);
                goto seh_cleanup915;
seh_cleanup_done917:;
            }
        }
L_bb_61_normal:
        ld4331_normal116 = *((uint32_t volatile*)(&frame0.var_m8));
        ld4337_normal117 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld4337_normal117 == 0)) {
            goto L_bb_59_finally_after;
        } else {
            goto L_bb_62_normal;
        }
L_bb_62_normal:
        frame0.var_m8 = (ld4331_normal116 + 1);
        goto L_bb_59_finally_after;
L_bb_59_finally_after:
        ld4325118 = *((uint32_t volatile*)(&frame0.var_m8));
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
    sel4369119 = ((unsigned)frame0.var_m8 == 2) ? 3 : frame0.var_m8;
    frame0.var_m8 = sel4369119;
    EAX_79_0120 = sel4369119;
    goto L_bb_67;
L_seh_try_end_7_1:
    __try {
        EAX_79_0120 = ld4325118;
        goto L_bb_67;
    } __except ((int32_t)sub_4014B0_seh_filter_4200491((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_65;
    }
L_bb_67:
    if (((unsigned)EAX_79_0120 == 3)) {
        goto L_bb_69;
    } else {
        goto L_bb_68;
    }
L_bb_68:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_79_0120;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4389121 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_70;
L_bb_69:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4402122 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_70;
L_bb_70:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71D4U);
    call4415123 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71D4U));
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
    ld4453125 = frame0.var_m8;
    EAX_92_0127 = ld4453125;
    goto L_bb_75;
L_bb_74:
    add4485126 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_92_0127 = add4485126;
    goto L_bb_75;
L_bb_75:
    if (((unsigned)EAX_92_0127 == 2)) {
        goto L_bb_77;
    } else {
        goto L_bb_76;
    }
L_bb_76:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_92_0127;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4505128 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_78;
L_bb_77:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4518129 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_78;
L_bb_78:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71E4U);
    call4531130 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71E4U));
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
    ld4581132 = frame0.var_m8;
    EAX_106_0134 = ld4581132;
    goto L_bb_83;
L_bb_82:
    add4614133 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_106_0134 = add4614133;
    goto L_bb_83;
L_bb_83:
    if (((unsigned)EAX_106_0134 == 2)) {
        goto L_bb_85;
    } else {
        goto L_bb_84;
    }
L_bb_84:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_106_0134;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4634135 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_86;
L_bb_85:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4647136 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_86;
L_bb_86:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71F4U);
    call4660137 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x71F4U));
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
    ld4705139 = frame0.var_m8;
    EAX_120_0141 = ld4705139;
    goto L_bb_91;
L_bb_90:
    sub4737140 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_120_0141 = sub4737140;
    goto L_bb_91;
L_bb_91:
    if (((unsigned)EAX_120_0141 == 0x62)) {
        goto L_bb_93;
    } else {
        goto L_bb_92;
    }
L_bb_92:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_120_0141;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4757142 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_94;
L_bb_93:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4770143 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_94;
L_bb_94:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7204U);
    call4783144 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7204U));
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
    ld4836146 = frame0.var_m8;
    EAX_134_0148 = ld4836146;
    goto L_bb_99;
L_bb_98:
    sub4869147 = frame0.var_m8 - 1;
    frame0.var_m8 -= 1;
    EAX_134_0148 = sub4869147;
    goto L_bb_99;
L_bb_99:
    if (((unsigned)EAX_134_0148 == 0x62)) {
        goto L_bb_101;
    } else {
        goto L_bb_100;
    }
L_bb_100:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_134_0148;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call4889149 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_102;
L_bb_101:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4902150 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_102;
L_bb_102:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U);
    call4915151 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7214U));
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
    ld4949153 = frame0.var_m8;
    EAX_158_0161 = ld4949153;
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
    ld5010155 = frame0.var_m8;
    EAX_157_0160 = ld5010155;
    goto L_bb_114;
L_bb_110:
    ld5044156 = frame0.var_m8;
    if (((unsigned)ld5044156 == 1)) {
        goto L_bb_112;
    } else {
        goto L_bb_111;
    }
L_bb_111:
    *(uint32_t *)((char*)&frame0 + 36) = ld5044156;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5058157 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_113;
L_bb_112:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U);
    call5071158 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U));
    goto L_bb_113;
L_bb_113:
    add5087159 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_157_0160 = add5087159;
    goto L_bb_114;
L_bb_114:
    EAX_158_0161 = EAX_157_0160;
    goto L_bb_115;
L_bb_115:
    if (((unsigned)EAX_158_0161 == 2)) {
        goto L_bb_117;
    } else {
        goto L_bb_116;
    }
L_bb_116:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_158_0161;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5107162 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_118;
L_bb_117:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5120163 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_118;
L_bb_118:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7234U);
    call5133164 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7234U));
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
    ld5179166 = frame0.var_m8;
    EAX_183_0174 = ld5179166;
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
    ld5240168 = frame0.var_m8;
    EAX_182_0173 = ld5240168;
    goto L_bb_130;
L_bb_126:
    ld5273169 = frame0.var_m8;
    if (((unsigned)ld5273169 == 1)) {
        goto L_bb_128;
    } else {
        goto L_bb_127;
    }
L_bb_127:
    *(uint32_t *)((char*)&frame0 + 36) = ld5273169;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5287170 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_129;
L_bb_128:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U);
    call5300171 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7224U));
    goto L_bb_129;
L_bb_129:
    add5316172 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_182_0173 = add5316172;
    goto L_bb_130;
L_bb_130:
    EAX_183_0174 = EAX_182_0173;
    goto L_bb_131;
L_bb_131:
    if (((unsigned)EAX_183_0174 == 2)) {
        goto L_bb_133;
    } else {
        goto L_bb_132;
    }
L_bb_132:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_183_0174;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5336175 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_134;
L_bb_133:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5349176 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_134;
L_bb_134:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7244U);
    call5362177 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7244U));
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
    ld5405179 = frame0.var_m8;
    EAX_191_0180 = ld5405179;
    goto L_bb_139;
L_bb_139:
    if (((unsigned)EAX_191_0180 == 2)) {
        goto L_bb_145;
    } else {
        goto L_bb_140;
    }
L_bb_140:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_191_0180;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5420181 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_146;
L_bb_142:
    neverd_seh_normal = 0;
    __try {
        ld5463182 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5463182 + 1);
        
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
    ld5487183 = frame0.var_m8;
    EAX_191_0180 = ld5487183;
    goto L_bb_139;
L_bb_145:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5504184 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_146;
L_bb_146:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7254U);
    call5517185 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7254U));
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
seh_cleanup920:
                goto seh_cleanup921;
seh_cleanup921:
                ld5551817 = frame0.var_m8;
                goto seh_cleanup922;
seh_cleanup922:
                frame0.var_m8 = (ld5551817 + 1);
                EBP_51_0187 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5551_normal186 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_151_normal;
L_bb_151_normal:
        frame0.var_m8 = (ld5551_normal186 + 1);
        EBP_51_0187 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_152;
L_bb_152:
        sub5560188 = (EBP_51_0187 + -116) - 4;
        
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
    ld5578189 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0187 + 0x6C))));
    if (((unsigned)ld5578189 == 3)) {
        goto L_bb_156;
    } else {
        goto L_bb_154;
    }
L_bb_154:
    *(uint32_t *)((void*)sub5560188) = ld5578189;
    *(uint32_t *)((void*)(sub5560188 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5592190 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_157;
L_bb_156:
    *(uint32_t *)((void*)sub5560188) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5618191 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_157;
L_bb_157:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7264U);
    call5631192 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7264U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0187 + 0x6C)))) = 0;
    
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
                *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_51_0187 + 0x6C))) = 1;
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
        ld5750_normal194 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5750_normal194 + 1);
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
    ld5690195 = frame0.var_m8;
    if (((unsigned)ld5690195 == 4)) {
        goto L_bb_171;
    } else {
        goto L_bb_165;
    }
L_bb_165:
    *(uint32_t *)((char*)&frame0 + 36) = ld5690195;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5703196 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_172;
L_bb_167:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld5720197 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld5720197 + 1);
            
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
        ld5750_local_unwind198 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld5750_local_unwind198 + 1);
        goto L_bb_168;
L_bb_168:
        ld5744199 = *((uint32_t volatile*)(&frame0.var_m8));
        neverd_seh_normal = 1;
        goto L_bb_163;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m8 += 1;
        }
    }
L_bb_171:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5774200 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_172;
L_bb_172:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7274U);
    call5787201 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7274U));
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
seh_cleanup927:
                goto seh_cleanup928;
seh_cleanup928:
                ld5822818 = frame0.var_m8;
                goto seh_cleanup929;
seh_cleanup929:
                frame0.var_m8 = (ld5822818 + 1);
                EBP_57_0203 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld5822_normal202 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_177_normal;
L_bb_177_normal:
        frame0.var_m8 = (ld5822_normal202 + 1);
        EBP_57_0203 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
        goto L_bb_178;
L_bb_178:
        add5830204 = EBP_57_0203 + -116;
        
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
    ld5845205 = *(uint32_t *)((void*)(EBP_57_0203 + 0x6C));
    goto L_bb_181;
L_bb_181:
    if (((unsigned)ld5845205 == 3)) {
        goto L_bb_184;
    } else {
        goto L_bb_182;
    }
L_bb_182:
    sub5852206 = add5830204 - 4;
    *(uint32_t *)((void*)sub5852206) = ld5845205;
    *(uint32_t *)((void*)(sub5852206 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5859207 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_185;
L_bb_184:
    *(uint32_t *)((void*)(add5830204 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5885208 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_185;
L_bb_185:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7284U);
    call5898209 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7284U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_186;
L_bb_186:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))) = 1;
        add5919210 = EBP_57_0203 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 36) = add5919210;
        *(uint32_t*)((char*)&frame0 + 32) = -1073741819;
        sub_401240(-1073741819, add5919210);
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
    ld5957212 = *(uint32_t *)((void*)(EBP_57_0203 + 0x6C));
    goto L_bb_188;
L_bb_188:
    if (((unsigned)ld5957212 == 4)) {
        goto L_bb_191;
    } else {
        goto L_bb_189;
    }
L_bb_189:
    *(uint32_t *)((char*)&frame0 + 36) = ld5957212;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call5970213 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_192;
L_bb_191:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call5996214 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_192;
L_bb_192:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7294U);
    call6009215 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7294U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_193;
L_bb_193:
    neverd_seh_normal = 0;
    __try {
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))) = 1;
        add6030216 = EBP_57_0203 + 0x6C;
        *(uint32_t*)((char*)&frame0 + 36) = add6030216;
        sub_401430(add6030216);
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
    ld6065218 = *(uint32_t *)((void*)(EBP_57_0203 + 0x6C));
    if (((unsigned)ld6065218 == 5)) {
        goto L_bb_196;
    } else {
        goto L_bb_194;
    }
L_bb_194:
    *(uint32_t *)((char*)&frame0 + 36) = ld6065218;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6078219 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_197;
L_bb_196:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6110220 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_197;
L_bb_197:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72A4U);
    call6123221 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72A4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = 0;
    add6138222 = EBP_57_0203 + -104;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = add6138222;
    call6156223 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6138222), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_198;
L_bb_198:
    if (((unsigned)call6156223 == 0)) {
        goto L_bb_794;
    } else {
        goto L_bb_199;
    }
L_bb_199:
    add6180224 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = add6180224;
    if (((unsigned)add6180224 == 2)) {
        goto L_bb_201;
    } else {
        goto L_bb_200;
    }
L_bb_200:
    *(uint32_t *)((char*)&frame0 + 36) = add6180224;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6199225 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_202;
L_bb_201:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6212226 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_202;
L_bb_202:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72B4U);
    call6225227 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72B4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = 0;
    add6240228 = EBP_57_0203 + -104;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = add6240228;
    call6258229 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6240228), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_203;
L_bb_203:
    if (((unsigned)call6258229 == 0)) {
        goto L_bb_795;
    } else {
        goto L_bb_204;
    }
L_bb_204:
    add6282230 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = add6282230;
    if (((unsigned)add6282230 == 3)) {
        goto L_bb_206;
    } else {
        goto L_bb_205;
    }
L_bb_205:
    *(uint32_t *)((char*)&frame0 + 36) = add6282230;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6301231 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_207;
L_bb_206:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6314232 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_207;
L_bb_207:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72C4U);
    call6327233 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72C4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_seh_after_wait;
L_seh_after_wait:
    neverd_seh_normal = 0;
    __try {
        add6344234 = EBP_57_0203 + -104;
        *(uint32_t*)((char*)&frame0 + 36) = 0x1D;
        *(uint32_t*)((char*)&frame0 + 32) = (uint32_t)(void*)_seh_longjmp_unwind;
        frame0.var_mF4 = 2;
        frame0.var_mF8 = add6344234;
        __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6344234), 2, (uint32_t)(void*)_seh_longjmp_unwind, 0x1D);
        goto L_bb_208;
L_bb_208:
        ld6378236 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))) = (ld6378236 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_210_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup934:
            goto seh_cleanup935;
seh_cleanup935:
            add6435792 = frame0.var_m8 + 1;
            frame0.var_m8 += 1;
            if (((unsigned)add6435792 == 2)) {
                goto seh_cleanup936;
            } else {
                goto seh_cleanup937;
            }
seh_cleanup936:
            frame0.var_m8 = 3;
            *(uint32_t *)((char*)&frame0 + 36) = 1;
            *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
            __builtin_unreachable();
seh_cleanup937:
            goto seh_cleanup_done938;
seh_cleanup_done938:;
        }
    }
L_bb_210_normal:
    add6435_normal237 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    if (((unsigned)add6435_normal237 == 2)) {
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
    ld6399238 = *(uint32_t *)((void*)(EBP_57_0203 + 0x6C));
    if (((unsigned)ld6399238 == 5)) {
        goto L_bb_212;
    } else {
        goto L_bb_209;
    }
L_bb_209:
    *(uint32_t *)((char*)&frame0 + 36) = ld6399238;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6412239 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_213;
L_bb_212:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6451240 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_213;
L_bb_213:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72D4U);
    call6464241 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72D4U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = 0;
    add6479242 = EBP_57_0203 + -104;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = add6479242;
    call6497243 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add6479242), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_214;
L_bb_214:
    if (((unsigned)call6497243 == 0)) {
        goto L_bb_801;
    } else {
        goto L_bb_217;
    }
L_bb_216:
    add6521244 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_311_0246 = add6521244;
    goto L_bb_218;
L_bb_217:
    add6533245 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = add6533245;
    EAX_311_0246 = add6533245;
    goto L_bb_218;
L_bb_218:
    if (((unsigned)EAX_311_0246 == 3)) {
        goto L_bb_220;
    } else {
        goto L_bb_219;
    }
L_bb_219:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_311_0246;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6553247 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_221;
L_bb_220:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6566248 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_221;
L_bb_221:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72E4U);
    call6579249 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72E4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call6611250 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_222;
L_bb_222:
    if (((unsigned)call6611250 != 0)) {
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
                    ld6630251 = *((uint32_t volatile*)(&frame0.var_m8));
                    frame0.var_m8 = (ld6630251 + 1);
                    *(uint32_t*)((char*)&frame0 + 36) = call6611250;
                    *(uint32_t*)((char*)&frame0 + 32) = call6611250;
                    frame0.var_mF4 = call6611250;
                    frame0.var_mF8 = -1073741675;
                    ld6658252 = *((uint32_t volatile*)(&frame0.var_mF4));
                    ld6663253 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
                    ld6668254 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
                    RaiseException(-1073741675, ld6658252, ld6663253, (const uintptr_t *)(uintptr_t)(ld6668254));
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
                ld6713_normal256 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld6713_normal256 + 1);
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
                    ld12961847 = frame0.var_m8;
                    frame0.var_m8 = (ld12961847 + 1);
                    *(uint32_t *)((char*)&frame0 + 36) = 1;
                    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_806_normal:
            neverd_seh_normal = 0;
            ld12961_normal257 = *((uint32_t volatile*)(&frame0.var_m8));
            goto L_bb_807_normal;
L_bb_807_normal:
            frame0.var_m8 = (ld12961_normal257 + 1);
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
    add6740258 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_330_0260 = add6740258;
    goto L_bb_236;
L_bb_235:
    add6752259 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_330_0260 = add6752259;
    goto L_bb_236;
L_bb_236:
    if (((unsigned)EAX_330_0260 == 5)) {
        goto L_bb_238;
    } else {
        goto L_bb_237;
    }
L_bb_237:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_330_0260;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6772261 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_239;
L_bb_238:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6785262 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_239;
L_bb_239:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72F4U);
    call6798263 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x72F4U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call6830264 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_240;
L_bb_240:
    if (((unsigned)call6830264 == 0)) {
        goto L_bb_808;
    } else {
        goto L_bb_245;
    }
L_bb_244:
    add6880265 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_349_0267 = add6880265;
    goto L_bb_246;
L_bb_245:
    add6892266 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_349_0267 = add6892266;
    goto L_bb_246;
L_bb_246:
    if (((unsigned)EAX_349_0267 == 7)) {
        goto L_bb_248;
    } else {
        goto L_bb_247;
    }
L_bb_247:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_349_0267;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call6912268 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_249;
L_bb_248:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call6925269 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_249;
L_bb_249:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7304U);
    call6938270 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7304U));
    frame0.var_m8 = 0;
    *(uint32_t *)((char*)&frame0 + 32) = -1;
    frame0.var_mF4 = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_mF8 = 2;
    frame0.var_mFC = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
    call6970271 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 2, (uint32_t)(void*)_seh_longjmp_unwind, -1);
    goto L_bb_250;
L_bb_250:
    if (((unsigned)call6970271 == 0)) {
        goto L_bb_812;
    } else {
        goto L_bb_255;
    }
L_bb_254:
    add7020272 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_365_0274 = add7020272;
    goto L_bb_256;
L_bb_255:
    add7032273 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_365_0274 = add7032273;
    goto L_bb_256;
L_bb_256:
    if (((unsigned)EAX_365_0274 == 8)) {
        goto L_bb_258;
    } else {
        goto L_bb_257;
    }
L_bb_257:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_365_0274;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7052275 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_259;
L_bb_258:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7065276 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_259;
L_bb_259:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7314U);
    call7078277 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7314U));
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
            ld7098278 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld7098278 + 1);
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
        ld7164280 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7164280 + 2);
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
    ld7177281 = frame0.var_m8;
    EAX_383_0283 = ld7177281;
    goto L_bb_269;
L_bb_268:
    add7184282 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_383_0283 = add7184282;
    goto L_bb_269;
L_bb_269:
    if (((unsigned)EAX_383_0283 == 0x37)) {
        goto L_bb_271;
    } else {
        goto L_bb_270;
    }
L_bb_270:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_383_0283;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7204284 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_272;
L_bb_271:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7217285 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_272;
L_bb_272:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7324U);
    call7230286 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7324U));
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
    ld7282288 = frame0.var_m8;
    EAX_397_0290 = ld7282288;
    goto L_bb_277;
L_bb_276:
    add7315289 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_397_0290 = add7315289;
    goto L_bb_277;
L_bb_277:
    if (((unsigned)EAX_397_0290 == 2)) {
        goto L_bb_279;
    } else {
        goto L_bb_278;
    }
L_bb_278:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_397_0290;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7335291 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_280;
L_bb_279:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7348292 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_280;
L_bb_280:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U);
    call7361293 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7334U));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call7374294 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7350U);
    call7387295 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7350U));
    frame0.var_m8 = 0;
    DL_192_0_low296 = 0;
    EDX_192_0297 = 0;
    ECX_207_0298 = 0;
    EAX_405_0299 = 0;
    goto L_bb_281;
L_bb_281:
    frame0.var_mC = ECX_207_0298;
    if ((10 <= (unsigned)EDX_192_0297)) {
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
        if (DL_192_0_low296) {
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
    ld7415300 = frame0.var_m8;
    ECX_225_0307 = ECX_207_0298;
    EAX_432_0308 = ld7415300;
    goto L_bb_291;
L_bb_286:
    __try {
        add7416301 = EAX_405_0299 + 1;
        frame0.var_m8 = add7416301;
        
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
    ld7427302 = frame0.var_m8;
    goto L_bb_289;
L_bb_289:
    ld7434303 = frame0.var_mC;
    ECX_224_0304 = ld7434303;
    EAX_430_0305 = (ld7427302 + 0x28);
    goto L_bb_290;
L_seh_try_end_46_2:
    __try {
        ECX_224_0304 = ECX_207_0298;
        EAX_430_0305 = add7416301;
        goto L_bb_290;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_288;
    }
L_bb_290:
    add7437306 = EAX_430_0305 + 2;
    frame0.var_m8 = add7437306;
    ECX_225_0307 = ECX_224_0304;
    EAX_432_0308 = add7437306;
    goto L_bb_291;
L_bb_291:
    add7442309 = ECX_225_0307 + 1;
    DL_192_0_low296 = ((uint8_t)(add7442309) & 0x1);
    EDX_192_0297 = add7442309;
    ECX_207_0298 = add7442309;
    EAX_405_0299 = EAX_432_0308;
    goto L_bb_281;
L_bb_292:
    if (((unsigned)EAX_405_0299 == 0xF)) {
        goto L_bb_294;
    } else {
        goto L_bb_293;
    }
L_bb_293:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_405_0299;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7458310 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_295;
L_bb_294:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7471311 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_295;
L_bb_295:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7360U);
    call7484312 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7360U));
    frame0.var_m8 = 0;
    CL_201_0_low313 = 0;
    ECX_213_0314 = 0;
    ESI_30_0315 = 0;
    EAX_413_0316 = 0;
    goto L_bb_296;
L_bb_296:
    frame0.var_mC = ESI_30_0315;
    if ((10 <= (unsigned)ECX_213_0314)) {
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
        if (CL_201_0_low313) {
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
    ld7527317 = frame0.var_m8;
    EAX_421_0319 = ld7527317;
    goto L_bb_303;
L_bb_301:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (EAX_413_0316 + 1);
        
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
    add7552318 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_421_0319 = add7552318;
    goto L_bb_303;
L_bb_303:
    add7559320 = ESI_30_0315 + 1;
    CL_201_0_low313 = ((uint8_t)(add7559320) & 0x1);
    ECX_213_0314 = add7559320;
    ESI_30_0315 = add7559320;
    EAX_413_0316 = EAX_421_0319;
    goto L_bb_296;
L_bb_305:
    if (((unsigned)EAX_413_0316 == 0x28)) {
        goto L_bb_307;
    } else {
        goto L_bb_306;
    }
L_bb_306:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_413_0316;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7594321 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_308;
L_bb_307:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7607322 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_308;
L_bb_308:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7370U);
    call7620323 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7370U));
    frame0.var_m8 = 0;
    DL_209_0_low324 = 0;
    EDX_209_0325 = 0;
    ECX_227_0326 = 0;
    EAX_435_0327 = 0;
    goto L_bb_309;
L_bb_309:
    frame0.var_mC = ECX_227_0326;
    if ((10 <= (unsigned)EDX_209_0325)) {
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
            if (DL_209_0_low324) {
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
    ld7650328 = frame0.var_m8;
    ECX_248_0341 = ECX_227_0326;
    EAX_470_0342 = ld7650328;
    goto L_bb_324;
L_bb_315:
    __try {
        __try {
            add7651329 = EAX_435_0327 + 1;
            frame0.var_m8 = add7651329;
            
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
        ld7662330 = *((uint32_t volatile*)(&frame0.var_m8));
        add7663331 = ld7662330 + 10;
        frame0.var_m8 = add7663331;
        goto L_bb_318;
L_bb_318:
        ld7674332 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_245_0333 = ld7674332;
        EAX_463_0334 = add7663331;
        goto L_bb_319;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_321;
    }
L_seh_try_end_49_2:
    __try {
        __try {
            ECX_245_0333 = ECX_227_0326;
            EAX_463_0334 = add7651329;
            goto L_bb_319;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_317;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_321;
    }
L_bb_319:
    __try {
        add7678335 = EAX_463_0334 + 2;
        frame0.var_m8 = add7678335;
        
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
    ld7688336 = frame0.var_m8;
    goto L_bb_322;
L_bb_322:
    ld7695337 = frame0.var_mC;
    ECX_247_0338 = ld7695337;
    EAX_468_0339 = (ld7688336 + 0x14);
    goto L_bb_323;
L_seh_try_end_48_3:
    __try {
        ECX_247_0338 = ECX_245_0333;
        EAX_468_0339 = add7678335;
        goto L_bb_323;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_321;
    }
L_bb_323:
    add7698340 = EAX_468_0339 + 3;
    frame0.var_m8 = add7698340;
    ECX_248_0341 = ECX_247_0338;
    EAX_470_0342 = add7698340;
    goto L_bb_324;
L_bb_324:
    add7703343 = ECX_248_0341 + 1;
    DL_209_0_low324 = ((uint8_t)(add7703343) & 0x1);
    EDX_209_0325 = add7703343;
    ECX_227_0326 = add7703343;
    EAX_435_0327 = EAX_470_0342;
    goto L_bb_309;
L_bb_325:
    if (((unsigned)EAX_435_0327 == 0x1E)) {
        goto L_bb_327;
    } else {
        goto L_bb_326;
    }
L_bb_326:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_435_0327;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7719344 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_328;
L_bb_327:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7732345 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_328;
L_bb_328:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7380U);
    call7745346 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7380U));
    frame0.var_m8 = 0;
    CL_221_0_low347 = 0;
    ECX_233_0348 = 0;
    ESI_37_0349 = 0;
    EAX_443_0350 = 0;
    goto L_bb_329;
L_bb_329:
    frame0.var_mC = ESI_37_0349;
    if ((10 <= (unsigned)ECX_233_0348)) {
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
            if (CL_221_0_low347) {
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
        ld7848_local_unwind351 = *((uint32_t volatile*)(&frame0.var_m8));
        ld7854_local_unwind352 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld7848_local_unwind351 + 2);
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
    ld7788353 = frame0.var_m8;
    EAX_454_0358 = ld7788353;
    goto L_bb_338;
L_bb_335:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (EAX_443_0350 + 1);
            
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
        ld7848_normal354 = *((uint32_t volatile*)(&frame0.var_m8));
        ld7854_normal355 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld7848_normal354 + 2);
        goto L_bb_336_finally_after;
L_bb_336_finally_after:
        ld7812356 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld7812356 + 3);
        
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
    add7834357 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    EAX_454_0358 = add7834357;
    goto L_bb_338;
L_bb_338:
    add7841359 = ESI_37_0349 + 1;
    CL_221_0_low347 = ((uint8_t)(add7841359) & 0x1);
    ECX_233_0348 = add7841359;
    ESI_37_0349 = add7841359;
    EAX_443_0350 = EAX_454_0358;
    goto L_bb_329;
L_bb_341:
    if (((unsigned)EAX_443_0350 == 0x69)) {
        goto L_bb_343;
    } else {
        goto L_bb_342;
    }
L_bb_342:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_443_0350;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call7895360 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_344;
L_bb_343:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call7908361 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_344;
L_bb_344:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7390U);
    call7921362 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7390U));
    DL_228_0_low363 = 0;
    EDX_228_0364 = 0;
    ECX_250_0365 = 0;
    EAX_475_0366 = 0;
    goto L_bb_345;
L_bb_345:
    frame0.var_mC = ECX_250_0365;
    frame0.var_m8 = EAX_475_0366;
    if ((10 <= (unsigned)EDX_228_0364)) {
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
        if (DL_228_0_low363) {
            goto L_bb_349;
        } else {
            goto L_bb_348;
        }
L_bb_348:
        frame0.var_m8 = (EAX_475_0366 + 1);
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
seh_cleanup946:
            goto seh_cleanup947;
seh_cleanup947:
            ld7975793 = frame0.var_m8;
            ld7981794 = frame0.var_mC;
            goto seh_cleanup948;
seh_cleanup948:
            EAX_485_0369 = (ld7975793 + 2);
            t57_201_0370 = ld7981794;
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
    ld7975_normal367 = frame0.var_m8;
    ld7981_normal368 = frame0.var_mC;
    goto L_bb_352_normal;
L_bb_352_normal:
    EAX_485_0369 = (ld7975_normal367 + 2);
    t57_201_0370 = ld7981_normal368;
    goto L_bb_353;
L_bb_353:
    add7984371 = t57_201_0370 + 1;
    DL_228_0_low363 = ((uint8_t)(add7984371) & 0x1);
    EDX_228_0364 = add7984371;
    ECX_250_0365 = add7984371;
    EAX_475_0366 = EAX_485_0369;
    goto L_bb_345;
L_bb_354:
    if (((unsigned)EAX_475_0366 == 0x19)) {
        goto L_bb_356;
    } else {
        goto L_bb_355;
    }
L_bb_355:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_475_0366;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8000372 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_357;
L_bb_356:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8013373 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_357;
L_bb_357:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A0U);
    call8026374 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73A0U));
    frame0.var_m8 = 0;
    CL_247_0_low375 = 0;
    ECX_259_0376 = 0;
    ESI_46_0377 = 0;
    EAX_486_0378 = 0;
    goto L_bb_358;
L_bb_358:
    frame0.var_mC = ESI_46_0377;
    if ((10 <= (unsigned)ECX_259_0376)) {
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
            if (CL_247_0_low375) {
                goto L_bb_363;
            } else {
                goto L_bb_362;
            }
L_bb_362:
            frame0.var_m8 = (EAX_486_0378 + 1);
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
seh_cleanup950:
                goto seh_cleanup951;
seh_cleanup951:
                ld8075819 = frame0.var_m8;
                ld8081820 = frame0.var_mC;
                goto seh_cleanup952;
seh_cleanup952:
                frame0.var_m8 = (ld8075819 + 2);
                t57_204_0381 = ld8081820;
                EBP_100_0382 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld8075_normal379 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8081_normal380 = *((uint32_t volatile*)(&frame0.var_mC));
        goto L_bb_366_normal;
L_bb_366_normal:
        frame0.var_m8 = (ld8075_normal379 + 2);
        t57_204_0381 = ld8081_normal380;
        EBP_100_0382 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8107383 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_100_0382 + 0x6C))));
    goto L_bb_370;
L_bb_370:
    add8122384 = t57_204_0381 + 1;
    CL_247_0_low375 = ((uint8_t)(add8122384) & 0x1);
    ECX_259_0376 = add8122384;
    ESI_46_0377 = add8122384;
    EAX_486_0378 = ld8107383;
    goto L_bb_358;
L_bb_371:
    if (((unsigned)EAX_486_0378 == 0x4B)) {
        goto L_bb_373;
    } else {
        goto L_bb_372;
    }
L_bb_372:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_486_0378;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8137385 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_374;
L_bb_373:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8150386 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_374;
L_bb_374:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B0U);
    call8163387 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73B0U));
    DL_243_0_low388 = 0;
    EDX_243_0389 = 0;
    ECX_268_0390 = 0;
    EAX_502_0391 = 0;
    goto L_bb_375;
L_bb_375:
    frame0.var_mC = ECX_268_0390;
    frame0.var_m8 = EAX_502_0391;
    if ((10 <= (unsigned)EDX_243_0389)) {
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
            if (DL_243_0_low388) {
                goto L_bb_380;
            } else {
                goto L_bb_379;
            }
L_bb_379:
            frame0.var_m8 = (EAX_502_0391 + 1);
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
        ld8238_normal392 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8244_normal393 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8238_normal392 + 2);
        goto L_bb_381_finally_after;
L_bb_381_finally_after:
        ld8216394 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8216394 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_384_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup956:
            goto seh_cleanup957;
seh_cleanup957:
            ld8257795 = frame0.var_m8;
            ld8263796 = frame0.var_mC;
            goto seh_cleanup958;
seh_cleanup958:
            EAX_517_0397 = (ld8257795 + 5);
            t57_212_0398 = ld8263796;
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
    ld8257_normal395 = frame0.var_m8;
    ld8263_normal396 = frame0.var_mC;
    goto L_bb_385_normal;
L_bb_385_normal:
    EAX_517_0397 = (ld8257_normal395 + 5);
    t57_212_0398 = ld8263_normal396;
    goto L_bb_386;
L_bb_386:
    add8266399 = t57_212_0398 + 1;
    DL_243_0_low388 = ((uint8_t)(add8266399) & 0x1);
    EDX_243_0389 = add8266399;
    ECX_268_0390 = add8266399;
    EAX_502_0391 = EAX_517_0397;
    goto L_bb_375;
L_bb_387:
    if (((unsigned)EAX_502_0391 == 0x73)) {
        goto L_bb_389;
    } else {
        goto L_bb_388;
    }
L_bb_388:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_502_0391;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8281400 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_390;
L_bb_389:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8294401 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_390;
L_bb_390:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C0U);
    call8307402 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73C0U));
    DL_252_0_low403 = 0;
    EDX_252_0404 = 0;
    ECX_279_0405 = 0;
    ESI_51_0406 = 0;
    EAX_518_0407 = 0;
    goto L_bb_391;
L_bb_391:
    frame0.var_mC = ECX_279_0405;
    frame0.var_m8 = EAX_518_0407;
    if ((10 <= (unsigned)EDX_252_0404)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(DL_252_0_low403) & 0x1))) == (uint8_t)(0))) {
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
    ld8340408 = frame0.var_m8;
    EAX_521_0409 = ld8340408;
    goto L_bb_396;
L_bb_391_phi_bb_396:
    EAX_521_0409 = EAX_518_0407;
    goto L_bb_396;
L_bb_396:
    if (((unsigned)EAX_521_0409 == 3)) {
        goto L_bb_403;
    } else {
        goto L_bb_397;
    }
L_bb_397:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_521_0409;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8353410 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_404;
L_bb_398:
    __try {
        add8363411 = ESI_51_0406 + 1;
        frame0.var_m8 = add8363411;
        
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
    ld8376412 = frame0.var_m8;
    goto L_bb_401;
L_bb_401:
    ld8383413 = frame0.var_mC;
    ECX_297_0414 = ld8383413;
    EAX_544_0415 = (ld8376412 + 0x28);
    goto L_bb_402;
L_seh_try_end_57_2:
    __try {
        ECX_297_0414 = ECX_279_0405;
        EAX_544_0415 = add8363411;
        goto L_bb_402;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_400;
    }
L_bb_402:
    add8384416 = EAX_544_0415 + 2;
    add8385417 = ECX_297_0414 + 1;
    DL_252_0_low403 = ((uint8_t)(add8385417) & 0x1);
    EDX_252_0404 = add8385417;
    ECX_279_0405 = add8385417;
    ESI_51_0406 = add8384416;
    EAX_518_0407 = add8384416;
    goto L_bb_391;
L_bb_403:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8390418 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_404;
L_bb_404:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D0U);
    call8403419 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73D0U));
    DL_258_0_low420 = 0;
    EDX_258_0421 = 0;
    ECX_285_0422 = 0;
    ESI_53_0423 = 0;
    EAX_527_0424 = 0;
    goto L_bb_405;
L_bb_405:
    frame0.var_mC = ECX_285_0422;
    frame0.var_m8 = EAX_527_0424;
    if ((10 <= (unsigned)EDX_258_0421)) {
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
        if (((uint8_t)((uint8_t)(((uint8_t)(DL_258_0_low420) & 0x1))) == (uint8_t)(0))) {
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
    ld8451425 = frame0.var_m8;
    EAX_535_0426 = ld8451425;
    goto L_bb_410;
L_bb_405_phi_bb_410:
    EAX_535_0426 = EAX_527_0424;
    goto L_bb_410;
L_bb_410:
    if (((unsigned)EAX_535_0426 == 8)) {
        goto L_bb_415;
    } else {
        goto L_bb_411;
    }
L_bb_411:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_535_0426;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8465427 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_416;
L_bb_412:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m8 = (ESI_53_0423 + 1);
        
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
    add8509428 = frame0.var_m8 + 3;
    add8510429 = frame0.var_mC + 1;
    DL_258_0_low420 = ((uint8_t)(add8510429) & 0x1);
    EDX_258_0421 = add8510429;
    ECX_285_0422 = add8510429;
    ESI_53_0423 = add8509428;
    EAX_527_0424 = add8509428;
    goto L_bb_405;
L_bb_415:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8534430 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_416;
L_bb_416:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E0U);
    call8547431 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73E0U));
    DL_270_0_low432 = 0;
    EDX_270_0433 = 0;
    ECX_300_0434 = 0;
    EAX_548_0435 = 0;
    goto L_bb_417;
L_bb_417:
    frame0.var_mC = ECX_300_0434;
    frame0.var_m8 = EAX_548_0435;
    if ((10 <= (unsigned)EDX_270_0433)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_270_0_low432) & 0x1))) == (uint8_t)(0))) {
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
    ld8580436 = frame0.var_m8;
    EAX_551_0437 = ld8580436;
    goto L_bb_423;
L_bb_417_phi_bb_423:
    EAX_551_0437 = EAX_548_0435;
    goto L_bb_423;
L_bb_423:
    if (((unsigned)EAX_551_0437 == 6)) {
        goto L_bb_434;
    } else {
        goto L_bb_424;
    }
L_bb_424:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_551_0437;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8593438 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_435;
L_bb_425:
    __try {
        __try {
            add8604439 = EAX_548_0435 + 1;
            frame0.var_m8 = add8604439;
            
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
        ld8615440 = *((uint32_t volatile*)(&frame0.var_m8));
        add8616441 = ld8615440 + 10;
        frame0.var_m8 = add8616441;
        goto L_bb_428;
L_bb_428:
        ld8627442 = *((uint32_t volatile*)(&frame0.var_mC));
        ECX_319_0443 = ld8627442;
        EAX_578_0444 = add8616441;
        goto L_bb_429;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_431;
    }
L_seh_try_end_60_2:
    __try {
        __try {
            ECX_319_0443 = ECX_300_0434;
            EAX_578_0444 = add8604439;
            goto L_bb_429;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_427;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_431;
    }
L_bb_429:
    __try {
        add8630445 = EAX_578_0444 + 2;
        frame0.var_m8 = add8630445;
        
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
    ld8640446 = frame0.var_m8;
    goto L_bb_432;
L_bb_432:
    ld8647447 = frame0.var_mC;
    ECX_321_0448 = ld8647447;
    EAX_583_0449 = (ld8640446 + 0x14);
    goto L_bb_433;
L_seh_try_end_59_3:
    __try {
        ECX_321_0448 = ECX_319_0443;
        EAX_583_0449 = add8630445;
        goto L_bb_433;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_431;
    }
L_bb_433:
    add8649450 = ECX_321_0448 + 1;
    DL_270_0_low432 = ((uint8_t)(add8649450) & 0x1);
    EDX_270_0433 = add8649450;
    ECX_300_0434 = add8649450;
    EAX_548_0435 = (EAX_583_0449 + 3);
    goto L_bb_417;
L_bb_434:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8654451 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_435;
L_bb_435:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F0U);
    call8667452 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x73F0U));
    DL_276_0_low453 = 0;
    EDX_276_0454 = 0;
    ECX_306_0455 = 0;
    ESI_59_0456 = 0;
    EAX_557_0457 = 0;
    goto L_bb_436;
L_bb_436:
    frame0.var_mC = ECX_306_0455;
    frame0.var_m8 = EAX_557_0457;
    if ((10 <= (unsigned)EDX_276_0454)) {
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
            if (((uint8_t)((uint8_t)(((uint8_t)(DL_276_0_low453) & 0x1))) == (uint8_t)(0))) {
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
        ld8802_local_unwind458 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8808_local_unwind459 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8802_local_unwind458 + 2);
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
    ld8715460 = frame0.var_m8;
    EAX_568_0461 = ld8715460;
    goto L_bb_442;
L_bb_436_phi_bb_442:
    EAX_568_0461 = EAX_557_0457;
    goto L_bb_442;
L_bb_442:
    if (((unsigned)EAX_568_0461 == 0x15)) {
        goto L_bb_449;
    } else {
        goto L_bb_443;
    }
L_bb_443:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_568_0461;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8729462 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_450;
L_bb_444:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m8 = (ESI_59_0456 + 1);
            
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
        ld8802_normal463 = *((uint32_t volatile*)(&frame0.var_m8));
        ld8808_normal464 = *((uint32_t volatile*)(&frame0.var_mC));
        frame0.var_m8 = (ld8802_normal463 + 2);
        goto L_bb_445_finally_after;
L_bb_445_finally_after:
        ld8767465 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld8767465 + 3);
        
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
    add8794466 = frame0.var_m8 + 5;
    add8795467 = frame0.var_mC + 1;
    DL_276_0_low453 = ((uint8_t)(add8795467) & 0x1);
    EDX_276_0454 = add8795467;
    ECX_306_0455 = add8795467;
    ESI_59_0456 = add8794466;
    EAX_557_0457 = add8794466;
    goto L_bb_436;
L_bb_449:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8838468 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_450;
L_bb_450:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7400U);
    call8851469 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7400U));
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
seh_cleanup963:
            goto seh_cleanup964;
seh_cleanup964:
            ld8886797 = frame0.var_m8;
            goto seh_cleanup965;
seh_cleanup965:
            add8887798 = ld8886797 + 2;
            frame0.var_m8 = add8887798;
            EAX_590_0472 = add8887798;
            EBP_116_0473 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8886_normal470 = frame0.var_m8;
    goto L_bb_454_normal;
L_bb_454_normal:
    add8887_normal471 = ld8886_normal470 + 2;
    frame0.var_m8 = add8887_normal471;
    EAX_590_0472 = add8887_normal471;
    EBP_116_0473 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_455;
L_bb_455:
    add8894474 = EBP_116_0473 + -116;
    if (((unsigned)EAX_590_0472 == 2)) {
        goto L_bb_457;
    } else {
        goto L_bb_456;
    }
L_bb_456:
    sub8901475 = add8894474 - 4;
    *(uint32_t *)((void*)sub8901475) = EAX_590_0472;
    *(uint32_t *)((void*)(sub8901475 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call8908476 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_458;
L_bb_457:
    *(uint32_t *)((void*)(add8894474 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call8921477 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_458;
L_bb_458:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7410U);
    call8934478 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7410U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_116_0473 + 0x6C)))) = 0;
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
seh_cleanup967:
                goto seh_cleanup968;
seh_cleanup968:
                ld8969821 = frame0.var_m8;
                goto seh_cleanup969;
seh_cleanup969:
                frame0.var_m8 = (ld8969821 + 2);
                EBP_117_0480 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld8969_normal479 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_466_normal;
L_bb_466_normal:
        frame0.var_m8 = (ld8969_normal479 + 2);
        EBP_117_0480 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld8995481 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_117_0480 + 0x6C))));
    goto L_bb_469;
L_bb_469:
    if (((unsigned)ld8995481 == 7)) {
        goto L_bb_472;
    } else {
        goto L_bb_470;
    }
L_bb_470:
    *(uint32_t *)((char*)&frame0 + 36) = ld8995481;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9010482 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_473;
L_bb_472:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9036483 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_473;
L_bb_473:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7420U);
    call9049484 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7420U));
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
        ld9104_normal485 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9104_normal485 + 2);
        goto L_bb_476_finally_after;
L_bb_476_finally_after:
        ld9082486 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9082486 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_479_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup973:
            goto seh_cleanup974;
seh_cleanup974:
            ld9117799 = frame0.var_m8;
            goto seh_cleanup975;
seh_cleanup975:
            add9118800 = ld9117799 + 5;
            frame0.var_m8 = add9118800;
            EAX_619_0489 = add9118800;
            EBP_121_0490 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9117_normal487 = frame0.var_m8;
    goto L_bb_480_normal;
L_bb_480_normal:
    add9118_normal488 = ld9117_normal487 + 5;
    frame0.var_m8 = add9118_normal488;
    EAX_619_0489 = add9118_normal488;
    EBP_121_0490 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    goto L_bb_481;
L_bb_481:
    add9125491 = EBP_121_0490 + -116;
    if (((unsigned)EAX_619_0489 == 0xB)) {
        goto L_bb_483;
    } else {
        goto L_bb_482;
    }
L_bb_482:
    sub9132492 = add9125491 - 4;
    *(uint32_t *)((void*)sub9132492) = EAX_619_0489;
    *(uint32_t *)((void*)(sub9132492 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9139493 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_484;
L_bb_483:
    *(uint32_t *)((void*)(add9125491 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9152494 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_484;
L_bb_484:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7430U);
    call9165495 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7430U));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0490 + 0x6C)))) = 0;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0490 + 0x68)))) = 1;
    ld9190496 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0490 + 100))));
    if (((unsigned)ld9190496 == 0)) {
        goto L_bb_494;
    } else {
        goto L_bb_485;
    }
L_bb_485:
    if (((unsigned)ld9190496 != 1)) {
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
    ld9207497 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0490 + 0x6C))));
    EAX_630_0500 = ld9207497;
    goto L_bb_492;
L_bb_490:
    ld9213498 = frame0.var_m8;
    goto L_bb_491;
L_bb_491:
    add9214499 = ld9213498 + 0x2A;
    frame0.var_m8 = add9214499;
    EAX_630_0500 = add9214499;
    goto L_bb_492;
L_bb_485_phi_bb_492:
    EAX_630_0500 = 0;
    goto L_bb_492;
L_bb_492:
    if (((unsigned)EAX_630_0500 != 0)) {
        goto L_bb_492_phi_bb_495;
    } else {
        goto L_bb_493;
    }
L_bb_493:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9225501 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_496;
L_bb_494:
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_121_0490 + 0x6C)))) = 100;
    EAX_632_0502 = 100;
    goto L_bb_495;
L_bb_492_phi_bb_495:
    EAX_632_0502 = EAX_630_0500;
    goto L_bb_495;
L_bb_495:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_632_0502;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9246503 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_496;
L_bb_496:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7440U);
    call9260504 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7440U));
    frame0.var_m8 = 0;
    ld9280505 = frame0.var_m10;
    if (((unsigned)ld9280505 == 0)) {
        goto L_bb_504;
    } else {
        goto L_bb_497;
    }
L_bb_497:
    if (((unsigned)ld9280505 != 1)) {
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
    ld9308506 = frame0.var_m8;
    EAX_640_0507 = ld9308506;
    goto L_bb_502;
L_bb_497_phi_bb_502:
    EAX_640_0507 = 0;
    goto L_bb_502;
L_bb_502:
    if (((unsigned)EAX_640_0507 != 2)) {
        goto L_bb_502_phi_bb_505;
    } else {
        goto L_bb_503;
    }
L_bb_503:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9327508 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_506;
L_bb_504:
    frame0.var_m8 = 100;
    EAX_643_0509 = 100;
    goto L_bb_505;
L_bb_502_phi_bb_505:
    EAX_643_0509 = EAX_640_0507;
    goto L_bb_505;
L_bb_505:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_643_0509;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9348510 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_506;
L_bb_506:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7450U);
    call9361511 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7450U));
    frame0.var_m8 = 0;
    ld9382512 = frame0.var_m10;
    if (((unsigned)ld9382512 == 0)) {
        goto L_bb_521;
    } else {
        goto L_bb_507;
    }
L_bb_507:
    if (((unsigned)ld9382512 != 1)) {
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
    ld9399513 = frame0.var_m8;
    EAX_661_0520 = ld9399513;
    goto L_bb_519;
L_bb_513:
    __try {
        ld9407514 = *((uint32_t volatile*)(&frame0.var_m8));
        add9408515 = ld9407514 + 10;
        frame0.var_m8 = add9408515;
        goto L_bb_514;
L_bb_514:
        add9415516 = add9408515 + 2;
        frame0.var_m8 = add9415516;
        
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
    ld9426517 = frame0.var_m8;
    EAX_659_0518 = (ld9426517 + 0x14);
    goto L_bb_518;
L_seh_try_end_70_3:
    __try {
        EAX_659_0518 = add9415516;
        goto L_bb_518;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_516;
    }
L_bb_518:
    add9429519 = EAX_659_0518 + 3;
    frame0.var_m8 = add9429519;
    EAX_661_0520 = add9429519;
    goto L_bb_519;
L_bb_507_phi_bb_519:
    EAX_661_0520 = 0;
    goto L_bb_519;
L_bb_519:
    if (((unsigned)EAX_661_0520 != 0)) {
        goto L_bb_519_phi_bb_522;
    } else {
        goto L_bb_520;
    }
L_bb_520:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9439521 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_523;
L_bb_521:
    frame0.var_m8 = 100;
    EAX_663_0522 = 100;
    goto L_bb_522;
L_bb_519_phi_bb_522:
    EAX_663_0522 = EAX_661_0520;
    goto L_bb_522;
L_bb_522:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_663_0522;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9460523 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_523;
L_bb_523:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7460U);
    call9474524 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7460U));
    frame0.var_m8 = 0;
    ld9494525 = frame0.var_m10;
    if (((unsigned)ld9494525 == 0)) {
        goto L_bb_533;
    } else {
        goto L_bb_524;
    }
L_bb_524:
    if (((unsigned)ld9494525 != 1)) {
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
        ld9529_local_unwind526 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9529_local_unwind526 + 2);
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
    ld9523527 = frame0.var_m8;
    EAX_671_0528 = ld9523527;
    goto L_bb_530;
L_bb_524_phi_bb_530:
    EAX_671_0528 = 0;
    goto L_bb_530;
L_bb_530:
    if (((unsigned)EAX_671_0528 != 6)) {
        goto L_bb_530_phi_bb_534;
    } else {
        goto L_bb_531;
    }
L_bb_531:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9542529 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_535;
L_bb_533:
    frame0.var_m8 = 100;
    EAX_674_0530 = 100;
    goto L_bb_534;
L_bb_530_phi_bb_534:
    EAX_674_0530 = EAX_671_0528;
    goto L_bb_534;
L_bb_534:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_674_0530;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9576531 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_535;
L_bb_535:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7470U);
    call9589532 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7470U));
    frame0.var_m8 = 0;
    ld9610533 = frame0.var_m10;
    if (((unsigned)ld9610533 == 0)) {
        goto L_bb_545;
    } else {
        goto L_bb_536;
    }
L_bb_536:
    if (((unsigned)ld9610533 != 1)) {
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
seh_cleanup980:
            goto seh_cleanup981;
seh_cleanup981:
            ld9643801 = frame0.var_m8;
            goto seh_cleanup982;
seh_cleanup982:
            add9644802 = ld9643801 + 2;
            frame0.var_m8 = add9644802;
            EAX_687_0536 = add9644802;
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
    ld9643_normal534 = frame0.var_m8;
    goto L_bb_541_normal;
L_bb_541_normal:
    add9644_normal535 = ld9643_normal534 + 2;
    frame0.var_m8 = add9644_normal535;
    EAX_687_0536 = add9644_normal535;
    goto L_bb_542;
L_bb_542:
    EAX_688_0537 = EAX_687_0536;
    goto L_bb_543;
L_bb_536_phi_bb_543:
    EAX_688_0537 = 0;
    goto L_bb_543;
L_bb_543:
    if (((unsigned)EAX_688_0537 != 3)) {
        goto L_bb_543_phi_bb_546;
    } else {
        goto L_bb_544;
    }
L_bb_544:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9655538 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_547;
L_bb_545:
    frame0.var_m8 = 100;
    EAX_690_0539 = 100;
    goto L_bb_546;
L_bb_543_phi_bb_546:
    EAX_690_0539 = EAX_688_0537;
    goto L_bb_546;
L_bb_546:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_690_0539;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9676540 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_547;
L_bb_547:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7480U);
    call9690541 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7480U));
    frame0.var_m8 = 0;
    ld9710542 = frame0.var_m10;
    if (((unsigned)ld9710542 == 0)) {
        goto L_bb_560;
    } else {
        goto L_bb_548;
    }
L_bb_548:
    if (((unsigned)ld9710542 != 1)) {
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
seh_cleanup984:
                goto seh_cleanup985;
seh_cleanup985:
                ld9743822 = frame0.var_m8;
                goto seh_cleanup986;
seh_cleanup986:
                frame0.var_m8 = (ld9743822 + 2);
                EBP_139_0544 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
        ld9743_normal543 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_554_normal;
L_bb_554_normal:
        frame0.var_m8 = (ld9743_normal543 + 2);
        EBP_139_0544 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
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
    ld9769545 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_139_0544 + 0x6C))));
    EAX_705_0546 = ld9769545;
    goto L_bb_558;
L_bb_548_phi_bb_558:
    EAX_705_0546 = 0;
    goto L_bb_558;
L_bb_558:
    if (((unsigned)EAX_705_0546 != 8)) {
        goto L_bb_558_phi_bb_561;
    } else {
        goto L_bb_559;
    }
L_bb_559:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9788547 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_562;
L_bb_560:
    frame0.var_m8 = 100;
    EAX_707_0548 = 100;
    goto L_bb_561;
L_bb_558_phi_bb_561:
    EAX_707_0548 = EAX_705_0546;
    goto L_bb_561;
L_bb_561:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_707_0548;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9809549 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_562;
L_bb_562:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7490U);
    call9823550 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7490U));
    frame0.var_m8 = 0;
    ld9843551 = frame0.var_m10;
    if (((unsigned)ld9843551 == 0)) {
        goto L_bb_575;
    } else {
        goto L_bb_563;
    }
L_bb_563:
    if (((unsigned)ld9843551 != 1)) {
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
        ld9897_normal552 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9897_normal552 + 2);
        goto L_bb_567_finally_after;
L_bb_567_finally_after:
        ld9875553 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld9875553 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_570_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup990:
            goto seh_cleanup991;
seh_cleanup991:
            ld9910803 = frame0.var_m8;
            goto seh_cleanup992;
seh_cleanup992:
            add9911804 = ld9910803 + 5;
            frame0.var_m8 = add9911804;
            EAX_721_0556 = add9911804;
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
    ld9910_normal554 = frame0.var_m8;
    goto L_bb_571_normal;
L_bb_571_normal:
    add9911_normal555 = ld9910_normal554 + 5;
    frame0.var_m8 = add9911_normal555;
    EAX_721_0556 = add9911_normal555;
    goto L_bb_572;
L_bb_572:
    EAX_722_0557 = EAX_721_0556;
    goto L_bb_573;
L_bb_563_phi_bb_573:
    EAX_722_0557 = 0;
    goto L_bb_573;
L_bb_573:
    if (((unsigned)EAX_722_0557 != 0xC)) {
        goto L_bb_573_phi_bb_576;
    } else {
        goto L_bb_574;
    }
L_bb_574:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call9922558 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_577;
L_bb_575:
    frame0.var_m8 = 100;
    EAX_724_0559 = 100;
    goto L_bb_576;
L_bb_573_phi_bb_576:
    EAX_724_0559 = EAX_722_0557;
    goto L_bb_576;
L_bb_576:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_724_0559;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call9943560 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_577;
L_bb_577:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A0U);
    call9957561 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74A0U));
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
        call997813749562 = sub_401000(0);
        goto L_bb_578_seh_cont;
L_bb_578_seh_cont:
        frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call997813749562 != 0)) & 0x1))))) & 0x61) + 3);
        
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
seh_cleanup994:
            goto seh_cleanup995;
seh_cleanup995:
            ld10043805 = frame0.var_m8;
            if (((unsigned)frame0.var_m2C != 0)) {
                goto seh_cleanup996;
            } else {
                goto seh_cleanup998;
            }
seh_cleanup996:
            goto seh_cleanup997;
seh_cleanup997:
            goto seh_cleanup_done999;
seh_cleanup998:
            frame0.var_m8 = (ld10043805 + 5);
            goto seh_cleanup997;
seh_cleanup_done999:;
        }
    }
L_bb_582_normal:
    ld10043_normal563 = frame0.var_m8;
    if (((unsigned)frame0.var_m2C != 0)) {
        goto L_bb_579_finally_after;
    } else {
        goto L_bb_583_normal;
    }
L_bb_583_normal:
    frame0.var_m8 = (ld10043_normal563 + 5);
    goto L_bb_579_finally_after;
L_bb_579_finally_after:
    ld10015564 = frame0.var_m8;
    goto L_bb_580;
L_bb_580:
    if (((unsigned)ld10015564 == 8)) {
        goto L_bb_585;
    } else {
        goto L_bb_581;
    }
L_bb_581:
    *(uint32_t *)((char*)&frame0 + 36) = ld10015564;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10028565 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_586;
L_bb_585:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10062566 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_586;
L_bb_586:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B0U);
    call10075567 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74B0U));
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
        EDI_15_0568 = 0;
        ESI_64_0569 = 0;
        neverd_seh_normal = 1;
        goto L_bb_588;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1001:
            goto seh_cleanup1002;
seh_cleanup1002:
            ld10187806 = frame0.var_m8;
            if (((unsigned)frame0.var_m30 != 0)) {
                goto seh_cleanup1003;
            } else {
                goto seh_cleanup1005;
            }
seh_cleanup1003:
            goto seh_cleanup1004;
seh_cleanup1004:
            goto seh_cleanup_done1006;
seh_cleanup1005:
            frame0.var_m8 = (ld10187806 + 5);
            goto seh_cleanup1004;
seh_cleanup_done1006:;
        }
    }
L_bb_588:
    neverd_seh_normal = 0;
    __try {
        if ((10 <= (unsigned)ESI_64_0569)) {
            goto L_bb_591;
        } else {
            goto L_bb_589;
        }
L_bb_589:
        *(uint32_t*)((char*)&frame0 + 36) = ESI_64_0569;
        call1010913750570 = sub_401000(ESI_64_0569);
        goto L_bb_589_seh_cont;
L_bb_589_seh_cont:
        if (((unsigned)call1010913750570 != (unsigned)ESI_64_0569)) {
            neverd_seh_normal = 1;
            goto L_bb_595;
        } else {
            goto L_bb_590;
        }
L_bb_590:
        frame0.var_m8 = (EDI_15_0568 + 3);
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
seh_cleanup1008:
            goto seh_cleanup1009;
seh_cleanup1009:
            ld10187806 = frame0.var_m8;
            if (((unsigned)frame0.var_m30 != 0)) {
                goto seh_cleanup1010;
            } else {
                goto seh_cleanup1012;
            }
seh_cleanup1010:
            goto seh_cleanup1011;
seh_cleanup1011:
            goto seh_cleanup_done1013;
seh_cleanup1012:
            frame0.var_m8 = (ld10187806 + 5);
            goto seh_cleanup1011;
seh_cleanup_done1013:;
        }
    }
L_bb_596_normal:
    ld10187_normal571 = frame0.var_m8;
    if (((unsigned)frame0.var_m30 != 0)) {
        goto L_bb_592_finally_after;
    } else {
        goto L_bb_597_normal;
    }
L_bb_597_normal:
    frame0.var_m8 = (ld10187_normal571 + 5);
    goto L_bb_592_finally_after;
L_bb_592_finally_after:
    ld10145572 = frame0.var_m8;
    goto L_bb_593;
L_bb_593:
    if (((unsigned)ld10145572 == 8)) {
        goto L_bb_599;
    } else {
        goto L_bb_594;
    }
L_bb_594:
    *(uint32_t *)((char*)&frame0 + 36) = ld10145572;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10158573 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_600;
L_bb_595:
    neverd_seh_normal = 0;
    __try {
        add10169574 = EDI_15_0568 + 100;
        frame0.var_m8 = add10169574;
        add10176575 = ESI_64_0569 + 1;
        frame0.var_mC = add10176575;
        EDI_15_0568 = add10169574;
        ESI_64_0569 = add10176575;
        neverd_seh_normal = 1;
        goto L_bb_588;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1014:
            goto seh_cleanup1015;
seh_cleanup1015:
            ld10187806 = frame0.var_m8;
            if (((unsigned)frame0.var_m30 != 0)) {
                goto seh_cleanup1016;
            } else {
                goto seh_cleanup1018;
            }
seh_cleanup1016:
            goto seh_cleanup1017;
seh_cleanup1017:
            goto seh_cleanup_done1019;
seh_cleanup1018:
            frame0.var_m8 = (ld10187806 + 5);
            goto seh_cleanup1017;
seh_cleanup_done1019:;
        }
    }
L_bb_599:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10206576 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_600;
L_bb_600:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C0U);
    call10219577 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74C0U));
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
        ld10244578 = *((uint32_t volatile*)(&frame0.var_m10));
        frame0.var_m8 = 100;
        if (((unsigned)ld10244578 != 1)) {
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
seh_cleanup1020:
            goto seh_cleanup1021;
seh_cleanup1021:
            ld10303807 = frame0.var_m8;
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
            frame0.var_m8 = (ld10303807 + 5);
            goto seh_cleanup1023;
seh_cleanup_done1025:;
        }
    }
L_bb_607_normal:
    ld10303_normal579 = frame0.var_m8;
    if (((unsigned)frame0.var_m34 != 0)) {
        goto L_bb_604_finally_after;
    } else {
        goto L_bb_608_normal;
    }
L_bb_608_normal:
    frame0.var_m8 = (ld10303_normal579 + 5);
    goto L_bb_604_finally_after;
L_bb_604_finally_after:
    ld10275580 = frame0.var_m8;
    goto L_bb_605;
L_bb_605:
    if (((unsigned)ld10275580 == 8)) {
        goto L_bb_610;
    } else {
        goto L_bb_606;
    }
L_bb_606:
    *(uint32_t *)((char*)&frame0 + 36) = ld10275580;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10288581 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_611;
L_bb_610:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10322582 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_611;
L_bb_611:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D0U);
    call10335583 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74D0U));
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
            call1036113751584 = sub_401000(0);
            goto L_bb_613_seh_cont;
L_bb_613_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1036113751584 != 0)) & 0x1))))) & 0x61) + 3);
            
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
seh_cleanup1027:
                goto seh_cleanup1028;
seh_cleanup1028:
                ld10424823 = frame0.var_m8;
                if (((unsigned)frame0.var_m38 != 0)) {
                    goto seh_cleanup1029;
                } else {
                    goto seh_cleanup1031;
                }
seh_cleanup1029:
                goto seh_cleanup1030;
seh_cleanup1030:
                goto seh_cleanup_done1032;
seh_cleanup1031:
                frame0.var_m8 = (ld10424823 + 5);
                goto seh_cleanup1030;
seh_cleanup_done1032:;
            }
        }
L_bb_617_normal:
        neverd_seh_normal = 0;
        ld10424_normal585 = *((uint32_t volatile*)(&frame0.var_m8));
        ld10430_normal586 = *((uint32_t volatile*)(&frame0.var_m38));
        if (((unsigned)ld10430_normal586 != 0)) {
            goto L_bb_614_finally_after;
        } else {
            goto L_bb_618_normal;
        }
L_bb_618_normal:
        frame0.var_m8 = (ld10424_normal585 + 5);
        goto L_bb_614_finally_after;
L_bb_614_finally_after:
        ld10398587 = *((uint32_t volatile*)(&frame0.var_m8));
        goto L_bb_615;
L_bb_615:
        *(uint32_t*)((char*)&frame0 + 36) = ld10398587;
        call1040513752588 = sub_401000(ld10398587);
        goto L_bb_615_seh_cont;
L_bb_615_seh_cont:
        if (((unsigned)call1040513752588 != (unsigned)ld10398587)) {
            goto L_bb_620;
        } else {
            goto L_bb_616;
        }
L_bb_616:
        ESI_69_0589 = (ld10398587 + 3);
        goto L_bb_621;
L_bb_620:
        ESI_69_0589 = (ld10398587 + 100);
        goto L_bb_621;
L_bb_621:
        frame0.var_m8 = ESI_69_0589;
        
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
seh_cleanup1034:
            goto seh_cleanup1035;
seh_cleanup1035:
            ld10493808 = frame0.var_m8;
            if (((unsigned)frame0.var_m3C != 0)) {
                goto seh_cleanup1036;
            } else {
                goto seh_cleanup1038;
            }
seh_cleanup1036:
            goto seh_cleanup1037;
seh_cleanup1037:
            goto seh_cleanup_done1039;
seh_cleanup1038:
            frame0.var_m8 = (ld10493808 + 5);
            goto seh_cleanup1037;
seh_cleanup_done1039:;
        }
    }
L_bb_625_normal:
    ld10493_normal590 = frame0.var_m8;
    if (((unsigned)frame0.var_m3C != 0)) {
        goto L_bb_622_finally_after;
    } else {
        goto L_bb_626_normal;
    }
L_bb_626_normal:
    frame0.var_m8 = (ld10493_normal590 + 5);
    goto L_bb_622_finally_after;
L_bb_622_finally_after:
    ld10465591 = frame0.var_m8;
    goto L_bb_623;
L_bb_623:
    if (((unsigned)ld10465591 == 0x10)) {
        goto L_bb_628;
    } else {
        goto L_bb_624;
    }
L_bb_624:
    *(uint32_t *)((char*)&frame0 + 36) = ld10465591;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10478592 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_629;
L_bb_628:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10512593 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_629;
L_bb_629:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E0U);
    call10525594 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74E0U));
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
            call1055113753595 = sub_401000(0);
            goto L_bb_631_seh_cont;
L_bb_631_seh_cont:
            frame0.var_m8 = (((0 - (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)call1055113753595 != 0)) & 0x1))))) & 0x61) + 3);
            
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
seh_cleanup1041:
                goto seh_cleanup1042;
seh_cleanup1042:
                if (((unsigned)frame0.var_m40 != 0)) {
                    goto seh_cleanup1043;
                } else {
                    goto seh_cleanup1044;
                }
seh_cleanup1043:
                goto seh_cleanup_done1045;
seh_cleanup1044:
                frame0.var_m8 += 5;
                neverd_seh_normal = 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_640;
                #endif
seh_cleanup_done1045:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_638_normal:
        neverd_seh_normal = 0;
        ld10648_normal596 = *((uint32_t volatile*)(&frame0.var_m40));
        if (((unsigned)ld10648_normal596 != 0)) {
            goto L_bb_633;
        } else {
            goto L_bb_639_normal;
        }
L_bb_639_normal:
        ld10656_normal597 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10656_normal597 + 5);
        neverd_seh_normal = 1;
        goto L_bb_640;
L_bb_633:
        ld10589598 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10589598 + 100);
        neverd_seh_normal = 1;
        goto L_bb_634;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1048:
            goto seh_cleanup1049;
seh_cleanup1049:
            ld10670809 = frame0.var_m8;
            if (((unsigned)frame0.var_m44 != 0)) {
                goto seh_cleanup1050;
            } else {
                goto seh_cleanup1052;
            }
seh_cleanup1050:
            goto seh_cleanup1051;
seh_cleanup1051:
            goto seh_cleanup_done1053;
seh_cleanup1052:
            frame0.var_m8 = (ld10670809 + 5);
            goto seh_cleanup1051;
seh_cleanup_done1053:;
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
seh_cleanup1055:
            goto seh_cleanup1056;
seh_cleanup1056:
            ld10670809 = frame0.var_m8;
            if (((unsigned)frame0.var_m44 != 0)) {
                goto seh_cleanup1057;
            } else {
                goto seh_cleanup1059;
            }
seh_cleanup1057:
            goto seh_cleanup1058;
seh_cleanup1058:
            goto seh_cleanup_done1060;
seh_cleanup1059:
            frame0.var_m8 = (ld10670809 + 5);
            goto seh_cleanup1058;
seh_cleanup_done1060:;
        }
    }
L_bb_642_normal:
    ld10670_normal599 = frame0.var_m8;
    if (((unsigned)frame0.var_m44 != 0)) {
        goto L_bb_635_finally_after;
    } else {
        goto L_bb_643_normal;
    }
L_bb_643_normal:
    frame0.var_m8 = (ld10670_normal599 + 5);
    goto L_bb_635_finally_after;
L_bb_635_finally_after:
    ld10619600 = frame0.var_m8;
    goto L_bb_636;
L_bb_636:
    if (((unsigned)ld10619600 == 0xD)) {
        goto L_bb_645;
    } else {
        goto L_bb_637;
    }
L_bb_637:
    *(uint32_t *)((char*)&frame0 + 36) = ld10619600;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10632601 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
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
seh_cleanup1061:
            goto seh_cleanup1062;
seh_cleanup1062:
            ld10670809 = frame0.var_m8;
            if (((unsigned)frame0.var_m44 != 0)) {
                goto seh_cleanup1063;
            } else {
                goto seh_cleanup1065;
            }
seh_cleanup1063:
            goto seh_cleanup1064;
seh_cleanup1064:
            goto seh_cleanup_done1066;
seh_cleanup1065:
            frame0.var_m8 = (ld10670809 + 5);
            goto seh_cleanup1064;
seh_cleanup_done1066:;
        }
    }
L_bb_645:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10689602 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_646;
L_bb_646:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F0U);
    call10702603 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x74F0U));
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
        ld10737604 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld10742605 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld10747606 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld10737604, ld10742605, (const uintptr_t *)(uintptr_t)(ld10747606));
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
    ld10772608 = frame0.var_m8;
    EAX_805_0612 = ld10772608;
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
        ld10791609 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10791609 + 3);
        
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
seh_cleanup1067:
            goto seh_cleanup1068;
seh_cleanup1068:
            ld10846810 = frame0.var_m8;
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
            frame0.var_m8 = (ld10846810 + 5);
            goto seh_cleanup1070;
seh_cleanup_done1072:;
        }
    }
L_bb_656_normal:
    ld10846_normal610 = frame0.var_m8;
    if (((unsigned)frame0.var_m48 != 0)) {
        goto L_bb_652_finally_after;
    } else {
        goto L_bb_657_normal;
    }
L_bb_657_normal:
    frame0.var_m8 = (ld10846_normal610 + 5);
    goto L_bb_652_finally_after;
L_bb_652_finally_after:
    ld10816611 = frame0.var_m8;
    goto L_bb_653;
L_bb_653:
    EAX_805_0612 = ld10816611;
    goto L_bb_654;
L_bb_654:
    if (((unsigned)EAX_805_0612 == 9)) {
        goto L_bb_659;
    } else {
        goto L_bb_655;
    }
L_bb_655:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_805_0612;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10831613 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_660;
L_bb_659:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call10865614 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_660;
L_bb_660:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7500U);
    call10878615 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7500U));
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
seh_cleanup1074:
            goto seh_cleanup1075;
seh_cleanup1075:
            if (((unsigned)frame0.var_m4C != 0)) {
                goto seh_cleanup1076;
            } else {
                goto seh_cleanup1078;
            }
seh_cleanup1076:
            goto seh_cleanup1077;
seh_cleanup1077:
            goto seh_cleanup_done1085;
seh_cleanup1078:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            seh_inner_normal849 = 0;
            __try {
                frame0.var_m50 = 1;
                ld10960812 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld10960812 + 3);
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal849 = 1;
            } __finally {
                if (!seh_inner_normal849) {
seh_cleanup1087:
                    goto seh_cleanup1088;
seh_cleanup1088:
                    ld10991_nested811 = frame0.var_m8;
                    if (((unsigned)frame0.var_m50 != 0)) {
                        goto seh_cleanup1089;
                    } else {
                        goto seh_cleanup1091;
                    }
seh_cleanup1089:
                    goto seh_cleanup1090;
seh_cleanup1090:
                    goto seh_cleanup_done1092;
seh_cleanup1091:
                    frame0.var_m8 = (ld10991_nested811 + 5);
                    goto seh_cleanup1090;
seh_cleanup_done1092:;
                }
            }
            goto seh_cleanup1079;
seh_cleanup1079:
            frame0.var_m50 = 0;
            goto seh_cleanup1080;
seh_cleanup1080:
            ld10991_normal813 = frame0.var_m8;
            if (((unsigned)frame0.var_m50 != 0)) {
                goto seh_cleanup1081;
            } else {
                goto seh_cleanup1084;
            }
seh_cleanup1081:
            goto seh_cleanup1082;
seh_cleanup1082:
            goto seh_cleanup1083;
seh_cleanup1083:
            goto seh_cleanup1077;
seh_cleanup1084:
            frame0.var_m8 = (ld10991_normal813 + 5);
            goto seh_cleanup1082;
seh_cleanup_done1085:;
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
        ld10960_normal616 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld10960_normal616 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_668_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1095:
            goto seh_cleanup1096;
seh_cleanup1096:
            ld10991814 = frame0.var_m8;
            if (((unsigned)frame0.var_m50 != 0)) {
                goto seh_cleanup1097;
            } else {
                goto seh_cleanup1099;
            }
seh_cleanup1097:
            goto seh_cleanup1098;
seh_cleanup1098:
            goto seh_cleanup_done1100;
seh_cleanup1099:
            frame0.var_m8 = (ld10991814 + 5);
            goto seh_cleanup1098;
seh_cleanup_done1100:;
        }
    }
L_bb_668_normal:
    frame0.var_m50 = 0;
    goto L_bb_669_normal_normal;
L_bb_669_normal_normal:
    ld10991_normal_normal617 = frame0.var_m8;
    if (((unsigned)frame0.var_m50 != 0)) {
        goto L_bb_662_finally_after;
    } else {
        goto L_bb_670_normal_normal;
    }
L_bb_670_normal_normal:
    frame0.var_m8 = (ld10991_normal_normal617 + 5);
    goto L_bb_662_finally_after;
L_bb_662_finally_after:
    ld10919618 = frame0.var_m8;
    goto L_bb_663;
L_bb_663:
    if (((unsigned)ld10919618 == 9)) {
        goto L_bb_674;
    } else {
        goto L_bb_664;
    }
L_bb_664:
    *(uint32_t *)((char*)&frame0 + 36) = ld10919618;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call10932619 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_675;
L_bb_674:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11016620 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_675;
L_bb_675:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7510U);
    call11029621 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7510U));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call11042622 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7520U);
    call11055623 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7520U));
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
        ld11090624 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11095625 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11100626 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11090624, ld11095625, (const uintptr_t *)(uintptr_t)(ld11100626));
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
    ld11125628 = frame0.var_m8;
    EAX_838_0637 = ld11125628;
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
        ld11140629 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11140629 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11163630 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11168631 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11173632 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11163630, ld11168631, (const uintptr_t *)(uintptr_t)(ld11173632));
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
    ld11198634 = frame0.var_m8;
    EAX_837_0636 = ld11198634;
    goto L_bb_684;
L_bb_683:
    add11212635 = frame0.var_m8 + 5;
    frame0.var_m8 += 5;
    EAX_837_0636 = add11212635;
    goto L_bb_684;
L_bb_684:
    EAX_838_0637 = EAX_837_0636;
    goto L_bb_685;
L_bb_685:
    if (((unsigned)EAX_838_0637 == 9)) {
        goto L_bb_687;
    } else {
        goto L_bb_686;
    }
L_bb_686:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_838_0637;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11232638 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_688;
L_bb_687:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11245639 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_688;
L_bb_688:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7530U);
    call11258640 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7530U));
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
        ld11278641 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11278641 + 1);
        goto L_bb_694;
L_bb_694:
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11302642 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11307643 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11312644 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11302642, ld11307643, (const uintptr_t *)(uintptr_t)(ld11312644));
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
    ld11336646 = frame0.var_m8;
    EAX_850_0648 = ld11336646;
    goto L_bb_698;
L_bb_697:
    add11343647 = frame0.var_m8 + 3;
    frame0.var_m8 += 3;
    EAX_850_0648 = add11343647;
    goto L_bb_698;
L_bb_698:
    if (((unsigned)EAX_850_0648 == 3)) {
        goto L_bb_700;
    } else {
        goto L_bb_699;
    }
L_bb_699:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_850_0648;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11363649 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_701;
L_bb_700:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11376650 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_701;
L_bb_701:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7540U);
    call11389651 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7540U));
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call11402652 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_mF4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7550U);
    call11415653 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7550U));
    frame0.var_mF8 = 0;
    frame0.var_mFC = 0;
    frame0.var_m100 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    ld11437654 = 0;
    for (unsigned image_byte889 = 0; image_byte889 < 4; ++image_byte889)
        ((uint8_t*)&ld11437654)[image_byte889] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte889];
    call11442655 = _controlfp_s(((char*)&frame0 + 244), 0, 0);
    frame0.var_m104 = 0x8001F;
    and11461656 = (*(uint32_t *)((char*)&frame0 + 244)) & -5;
    frame0.var_m108 = and11461656;
    frame0.var_m10C = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11480657 = _controlfp_s(((char*)&frame0 + 244), and11461656, 0x8001F);
    frame0.var_m8 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_702;
L_bb_702:
    __try {
        memptr11499658 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 32))));
        *(uint64_t*)memptr11499658 = 0x7E444ECD0D33972B;
        call1150913758659 = sub_401010(0xD33972B, 0x7E444ECD);
        goto L_bb_702_seh_cont;
L_bb_702_seh_cont:
        x87_narrow660 = neverd_x87_narrow64((long double)call1150913758659);
        v661 = 0;
        { double bitcast_source890 = x87_narrow660;
            __builtin_memcpy(&v661, &bitcast_source890, 8);
        }
        *(uint64_t*)((char*)&frame0 + 116) = v661;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_703;
L_bb_703:
        __try {
            memptr11531662 = (void*)(uint64_t)((uint32_t)((uint32_t)(uintptr_t)(((char*)&frame0 + 32))));
            *(uint64_t*)memptr11531662 = 0x3FF0000000000000;
            call1154113759663 = sub_401010(0, 0x3FF00000);
            goto L_bb_703_seh_cont;
L_bb_703_seh_cont:
            x87_narrow11554664 = neverd_x87_narrow64((long double)call1154113759663);
            v665 = 0;
            { double bitcast_source891 = x87_narrow11554664;
                __builtin_memcpy(&v665, &bitcast_source891, 8);
            }
            *(uint64_t*)((char*)&frame0 + 116) = v665;
            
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
        ld11565666 = *((uint32_t volatile*)(&frame0.var_m8));
        add11567667 = ld11565666 + 3;
        frame0.var_m8 = add11567667;
        goto L_bb_706;
L_bb_706:
        ld11573668 = 0;
        for (unsigned image_byte892 = 0; image_byte892 < 4; ++image_byte892)
            ((uint8_t*)&ld11573668)[image_byte892] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte892];
        EDI_24_0669 = ld11573668;
        ESI_81_0670 = add11567667;
        goto L_bb_707;
L_seh_try_end_95_1:
        __try {
            EDI_24_0669 = ld11437654;
            ESI_81_0670 = 0;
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
    add11582671 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    goto L_bb_710;
L_bb_710:
    ld11588672 = 0;
    for (unsigned image_byte893 = 0; image_byte893 < 4; ++image_byte893)
        ((uint8_t*)&ld11588672)[image_byte893] = ((volatile uint8_t*)(unk_400000 + 28876))[image_byte893];
    EDI_26_0673 = ld11588672;
    ESI_84_0674 = add11582671;
    goto L_bb_711;
L_seh_try_end_94_2:
    __try {
        EDI_26_0673 = EDI_24_0669;
        ESI_84_0674 = ESI_81_0670;
        goto L_bb_711;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_709;
    }
L_bb_711:
    if (((unsigned)ESI_84_0674 == 1)) {
        goto L_bb_713;
    } else {
        goto L_bb_712;
    }
L_bb_712:
    *(uint32_t *)((char*)&frame0 + 36) = ESI_84_0674;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11603675 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_714;
L_bb_713:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11616676 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_714;
L_bb_714:
    *(uint32_t *)((char*)&frame0 + 36) = 0x8001F;
    ld11633677 = *(uint32_t *)((char*)&frame0 + 244);
    *(uint32_t *)((char*)&frame0 + 32) = ld11633677;
    frame0.var_mF4 = (uint32_t)(uintptr_t)(((char*)&frame0 + 244));
    call11651678 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t))(EDI_26_0673))((uint32_t)(uintptr_t)(((char*)&frame0 + 244)), ld11633677, 0x8001F);
    frame0.var_mF8 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7560U);
    call11664679 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7560U));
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
                ld11733824 = *(uint32_t *)((char*)&frame0 + 32);
                ld11738825 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld11733824, (const uintptr_t *)(uintptr_t)(ld11738825));
            }
        }
L_bb_719_normal:
        ld11706_normal680 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11706_normal680 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11728_normal681 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11733_normal682 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11738_normal683 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11728_normal681, ld11733_normal682, (const uintptr_t *)(uintptr_t)(ld11738_normal683));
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
    ld11699685 = frame0.var_m8;
    EAX_884_0687 = ld11699685;
    goto L_bb_722;
L_bb_721:
    add11764686 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    EAX_884_0687 = add11764686;
    goto L_bb_722;
L_bb_722:
    if (((unsigned)EAX_884_0687 == 10)) {
        goto L_bb_724;
    } else {
        goto L_bb_723;
    }
L_bb_723:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_884_0687;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11784688 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_725;
L_bb_724:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11797689 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_725;
L_bb_725:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7570U);
    call11810690 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7570U));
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
            ld11844691 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld11849692 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld11854693 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld11844691, ld11849692, (const uintptr_t *)(uintptr_t)(ld11854693));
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
                ld11923827 = *(uint32_t *)((char*)&frame0 + 32);
                ld11928828 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld11923827, (const uintptr_t *)(uintptr_t)(ld11928828));
            }
        }
L_bb_731_normal:
        ld11896_normal695 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld11896_normal695 + 3);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld11918_normal696 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld11923_normal697 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld11928_normal698 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld11918_normal696, ld11923_normal697, (const uintptr_t *)(uintptr_t)(ld11928_normal698));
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
    ld11889700 = frame0.var_m8;
    EAX_896_0702 = ld11889700;
    goto L_bb_734;
L_bb_733:
    add11954701 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    EAX_896_0702 = add11954701;
    goto L_bb_734;
L_bb_734:
    if (((unsigned)EAX_896_0702 == 10)) {
        goto L_bb_736;
    } else {
        goto L_bb_735;
    }
L_bb_735:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_896_0702;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call11974703 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_737;
L_bb_736:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call11987704 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_737;
L_bb_737:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7580U);
    call12000705 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7580U));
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
            goto L_bb_740;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m8 += 3;
                ld12060830 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12071831 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m18))) = (ld12071831 + ld12060830);
                frame0.var_m8 += 13;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_743;
    }
L_bb_740:
    ld12023706 = frame0.var_m18;
    goto L_bb_741_normal;
L_bb_741_normal:
    __try {
        ld12044_normal707 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12044_normal707 + 3);
        ld12056_normal708 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12060_normal709 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12056_normal708))));
        ld12066_normal710 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12071_normal711 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12066_normal710))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld12066_normal710)) = (ld12071_normal711 + ld12060_normal709);
        ld12082_normal712 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12082_normal712 + 0xD);
        goto L_bb_740_finally_after;
L_bb_740_finally_after:
        ld12038713 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12096714 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_744;
L_bb_744:
    ld12107715 = frame0.var_m18;
    ESI_90_0716 = ld12107715;
    EAX_913_0717 = add12096714;
    goto L_bb_745;
L_seh_try_end_100_3:
    __try {
        ESI_90_0716 = ld12023706;
        EAX_913_0717 = ld12038713;
        goto L_bb_745;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_743;
    }
L_bb_745:
    if (((unsigned)EAX_913_0717 == 10)) {
        goto L_bb_747;
    } else {
        goto L_bb_746;
    }
L_bb_746:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_913_0717;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12122718 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_748;
L_bb_747:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12135719 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_748;
L_bb_748:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7590U);
    call12148720 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7590U));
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
            ld12172721 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12176722 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12172721))));
            ld12180723 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_90_0716))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_90_0716)) = (ld12180723 + ld12176722);
            ld12191724 = *((uint32_t volatile*)(&frame0.var_m8));
            frame0.var_m8 = (ld12191724 + 0xD);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_752_normal;
        } __finally {
            if (!neverd_seh_normal) {
                ld12218832 = frame0.var_m18;
                frame0.var_m8 += 3;
                ld12240833 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12245834 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12218832)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12218832))) = (ld12245834 + ld12240833);
                frame0.var_m8 += 13;
            }
        }
L_bb_752_normal:
        ld12224_normal725 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12224_normal725 + 3);
        ld12236_normal726 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12240_normal727 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12236_normal726))));
        ld12245_normal728 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_90_0716))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_90_0716)) = (ld12245_normal728 + ld12240_normal727);
        ld12256_normal729 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12256_normal729 + 0xD);
        goto L_bb_751_finally_after;
L_bb_751_finally_after:
        ld12212730 = *((uint32_t volatile*)(&frame0.var_m8));
        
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
    add12270731 = frame0.var_m8 + 6;
    frame0.var_m8 += 6;
    goto L_bb_755;
L_bb_755:
    ld12281732 = frame0.var_m18;
    ESI_93_0733 = ld12281732;
    EAX_933_0734 = add12270731;
    goto L_bb_756;
L_seh_try_end_102_3:
    __try {
        ESI_93_0733 = ESI_90_0716;
        EAX_933_0734 = ld12212730;
        goto L_bb_756;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_754;
    }
L_bb_756:
    if (((unsigned)EAX_933_0734 == 10)) {
        goto L_bb_758;
    } else {
        goto L_bb_757;
    }
L_bb_757:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_933_0734;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12296735 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_759;
L_bb_758:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12309736 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_759;
L_bb_759:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A0U);
    call12322737 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75A0U));
    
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
            ld12338738 = *((uint32_t volatile*)(&frame0.var_m14));
            ld12342739 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12338738))));
            ld12346740 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_93_0733))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_93_0733)) = (ld12346740 + ld12342739);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_764_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1113:
                goto seh_cleanup1114;
seh_cleanup1114:
                ld12375836 = frame0.var_m18;
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal850 = 0;
                __try {
                    frame0.var_m8 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal850 = 1;
                } __finally {
                    if (!seh_inner_normal850) {
seh_cleanup1122:
                        goto seh_cleanup1123;
seh_cleanup1123:
                        ld12434_nested835 = frame0.var_m8;
                        if (((unsigned)ld12434_nested835 == 0)) {
                            goto seh_cleanup1124;
                        } else {
                            goto seh_cleanup1126;
                        }
seh_cleanup1124:
                        goto seh_cleanup1125;
seh_cleanup1125:
                        goto seh_cleanup_done1127;
seh_cleanup1126:
                        frame0.var_m8 = (ld12434_nested835 + 1);
                        goto seh_cleanup1125;
seh_cleanup_done1127:;
                    }
                }
                goto seh_cleanup1115;
seh_cleanup1115:
                goto seh_cleanup1116;
seh_cleanup1116:
                ld12434_normal839 = frame0.var_m8;
                if (((unsigned)ld12434_normal839 == 0)) {
                    goto seh_cleanup1117;
                } else {
                    goto seh_cleanup1120;
                }
seh_cleanup1117:
                goto seh_cleanup1118;
seh_cleanup1118:
                goto seh_cleanup1119;
seh_cleanup1119:
                frame0.var_m8 += 1;
                ld12410837 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m14)));
                ld12415838 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12375836)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld12375836))) = (ld12415838 + ld12410837);
                goto seh_cleanup_done1121;
seh_cleanup1120:
                frame0.var_m8 = (ld12434_normal839 + 1);
                goto seh_cleanup1118;
seh_cleanup_done1121:;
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
seh_cleanup1130:
                goto seh_cleanup1131;
seh_cleanup1131:
                ld12434840 = frame0.var_m8;
                if (((unsigned)ld12434840 == 0)) {
                    goto seh_cleanup1132;
                } else {
                    goto seh_cleanup1134;
                }
seh_cleanup1132:
                goto seh_cleanup1133;
seh_cleanup1133:
                goto seh_cleanup_done1135;
seh_cleanup1134:
                frame0.var_m8 = (ld12434840 + 1);
                goto seh_cleanup1133;
seh_cleanup_done1135:;
            }
        }
L_bb_766_finally_after_normal:
        ld12394_normal741 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12394_normal741 + 1);
        ld12406_normal742 = *((uint32_t volatile*)(&frame0.var_m14));
        ld12410_normal743 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld12406_normal742))));
        ld12415_normal744 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ESI_93_0733))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ESI_93_0733)) = (ld12415_normal744 + ld12410_normal743);
        goto L_bb_762_finally_after;
L_bb_767_normal_normal:
        ld12428_normal_normal745 = *((uint32_t volatile*)(&frame0.var_m18));
        ld12434_normal_normal746 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12434_normal_normal746 == 0)) {
            goto L_bb_766_finally_after_normal;
        } else {
            goto L_bb_768_normal_normal;
        }
L_bb_768_normal_normal:
        frame0.var_m8 = (ld12434_normal_normal746 + 1);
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
    ld12368747 = frame0.var_m8;
    EAX_954_0749 = ld12368747;
    goto L_bb_772;
L_bb_771:
    add12455748 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_954_0749 = add12455748;
    goto L_bb_772;
L_bb_772:
    if (((unsigned)EAX_954_0749 == 2)) {
        goto L_bb_774;
    } else {
        goto L_bb_773;
    }
L_bb_773:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_954_0749;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12475750 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_775;
L_bb_774:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12488751 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_775;
L_bb_775:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B0U);
    call12501752 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75B0U));
    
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
            ld12528753 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld12533754 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld12538755 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld12528753, ld12533754, (const uintptr_t *)(uintptr_t)(ld12538755));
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
seh_cleanup1136:
                goto seh_cleanup1137;
seh_cleanup1137:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal851 = 0;
                __try {
                    frame0.var_m8 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal851 = 1;
                } __finally {
                    if (!seh_inner_normal851) {
seh_cleanup1146:
                        goto seh_cleanup1147;
seh_cleanup1147:
                        ld12649_nested841 = frame0.var_m8;
                        if (((unsigned)ld12649_nested841 == 0)) {
                            goto seh_cleanup1148;
                        } else {
                            goto seh_cleanup1150;
                        }
seh_cleanup1148:
                        goto seh_cleanup1149;
seh_cleanup1149:
                        goto seh_cleanup_done1151;
seh_cleanup1150:
                        frame0.var_m8 = (ld12649_nested841 + 1);
                        goto seh_cleanup1149;
seh_cleanup_done1151:;
                    }
                }
                goto seh_cleanup1138;
seh_cleanup1138:
                goto seh_cleanup1139;
seh_cleanup1139:
                ld12649_normal845 = frame0.var_m8;
                if (((unsigned)ld12649_normal845 == 0)) {
                    goto seh_cleanup1140;
                } else {
                    goto seh_cleanup1144;
                }
seh_cleanup1140:
                goto seh_cleanup1141;
seh_cleanup1141:
                goto seh_cleanup1142;
seh_cleanup1142:
                frame0.var_m8 += 1;
                *(uint32_t *)((char*)&frame0 + 36) = 0;
                *(uint32_t *)((char*)&frame0 + 32) = 0;
                frame0.var_mF4 = 0;
                frame0.var_mF8 = -1073741675;
                ld12619842 = *(uint32_t *)((char*)&frame0 + 32);
                ld12624843 = *(uint32_t *)((char*)&frame0 + 36);
                RaiseException(-1073741675, frame0.var_mF4, ld12619842, (const uintptr_t *)(uintptr_t)(ld12624843));
                goto seh_cleanup1143;
seh_cleanup1143:
                goto seh_cleanup_done1145;
seh_cleanup1144:
                frame0.var_m8 = (ld12649_normal845 + 1);
                goto seh_cleanup1141;
seh_cleanup_done1145:;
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
seh_cleanup1154:
                goto seh_cleanup1155;
seh_cleanup1155:
                ld12649846 = frame0.var_m8;
                if (((unsigned)ld12649846 == 0)) {
                    goto seh_cleanup1156;
                } else {
                    goto seh_cleanup1158;
                }
seh_cleanup1156:
                goto seh_cleanup1157;
seh_cleanup1157:
                goto seh_cleanup_done1159;
seh_cleanup1158:
                frame0.var_m8 = (ld12649846 + 1);
                goto seh_cleanup1157;
seh_cleanup_done1159:;
            }
        }
L_bb_783_finally_after_normal:
        ld12592_normal757 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12592_normal757 + 1);
        *(uint32_t*)((char*)&frame0 + 36) = 0;
        *(uint32_t*)((char*)&frame0 + 32) = 0;
        frame0.var_mF4 = 0;
        frame0.var_mF8 = -1073741675;
        ld12614_normal758 = *((uint32_t volatile*)(&frame0.var_mF4));
        ld12619_normal759 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
        ld12624_normal760 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
        RaiseException(-1073741675, ld12614_normal758, ld12619_normal759, (const uintptr_t *)(uintptr_t)(ld12624_normal760));
        goto L_bb_779;
L_bb_784_normal_normal:
        ld12649_normal_normal762 = *((uint32_t volatile*)(&frame0.var_m8));
        if (((unsigned)ld12649_normal_normal762 == 0)) {
            goto L_bb_783_finally_after_normal;
        } else {
            goto L_bb_785_normal_normal;
        }
L_bb_785_normal_normal:
        frame0.var_m8 = (ld12649_normal_normal762 + 1);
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
    ld12572763 = frame0.var_m8;
    EAX_973_0765 = ld12572763;
    goto L_bb_789;
L_bb_788:
    add12670764 = frame0.var_m8 + 1;
    frame0.var_m8 += 1;
    EAX_973_0765 = add12670764;
    goto L_bb_789;
L_bb_789:
    if (((unsigned)EAX_973_0765 == 2)) {
        goto L_bb_791;
    } else {
        goto L_bb_790;
    }
L_bb_790:
    *(uint32_t *)((char*)&frame0 + 36) = EAX_973_0765;
    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U);
    call12690766 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_792;
L_bb_791:
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call12703767 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_792;
L_bb_792:
    call12714768 = sub_4046B0();
    call12724769 = sub_404B40();
    *(uint32_t *)((char*)&frame0 + 36) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75C0U);
    call12736770 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75C0U));
    goto L_bb_793;
L_bb_793:
    return 0;
L_bb_794:
    ld12776771 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))) = (ld12776771 + 1);
    *(uint32_t *)((char*)&frame0 + 36) = 1;
    add12787772 = EBP_57_0203 + -104;
    *(uint32_t *)((char*)&frame0 + 32) = add12787772;
    _longjmpex((int32_t *)(uintptr_t)(add12787772), 1);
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
        ld12802773 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))) = (ld12802773 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_798_normal;
    } __finally {
        if (!neverd_seh_normal) {
            ld12825791 = frame0.var_m8;
            frame0.var_m8 = (ld12825791 + 1);
            *(uint32_t *)((char*)&frame0 + 36) = 1;
            *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
            __builtin_unreachable();
        }
    }
L_bb_798_normal:
    ld12825_normal774 = frame0.var_m8;
    goto L_bb_799_normal;
L_bb_799_normal:
    frame0.var_m8 = (ld12825_normal774 + 1);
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
            ld12867775 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C)))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0203 + 0x6C))) = (ld12867775 + 1);
            *(uint32_t*)((char*)&frame0 + 36) = 0;
            *(uint32_t*)((char*)&frame0 + 32) = 0;
            frame0.var_mF4 = 0;
            frame0.var_mF8 = -1073741675;
            ld12889776 = *((uint32_t volatile*)(&frame0.var_mF4));
            ld12894777 = *((uint32_t volatile*)(((char*)&frame0 + 32)));
            ld12899778 = *((uint32_t volatile*)(((char*)&frame0 + 36)));
            RaiseException(-1073741675, ld12889776, ld12894777, (const uintptr_t *)(uintptr_t)(ld12899778));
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
        ld12935_normal780 = *((uint32_t volatile*)(&frame0.var_m8));
        frame0.var_m8 = (ld12935_normal780 + 1);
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
                ld12986781 = *((uint32_t volatile*)(&frame0.var_m8));
                frame0.var_m8 = (ld12986781 + 1);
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
    EBP_201_0783 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_912_0784 = (uint32_t)(uintptr_t)(((char*)&frame0 + 32));
    goto L_bb_813;
L_seh_try_begin_39_1:
    EBP_201_0783 = (uint32_t)(uintptr_t)(((char*)&frame0 + 156));
    ESP_912_0784 = (uint32_t)(uintptr_t)(((char*)&frame0 + 40));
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
                    ld13028785 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_201_0783 + 0x6C)))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_201_0783 + 0x6C))) = (ld13028785 + 1);
                    add13036786 = EBP_201_0783 + 0x6C;
                    sub13038787 = ESP_912_0784 - 4;
                    *(uint32_t*)(void*)sub13038787 = add13036786;
                    add13042788 = EBP_201_0783 + -104;
                    *(uint32_t*)(void*)(sub13038787 - 4) = add13042788;
                    call1305513768789 = sub_4011B0(add13042788, add13036786);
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
                    ld13081848 = frame0.var_m8;
                    frame0.var_m8 = (ld13081848 + 1);
                    *(uint32_t *)((char*)&frame0 + 36) = 1;
                    *(uint32_t *)((char*)&frame0 + 32) = (uint32_t)(uintptr_t)(((char*)&frame0 + 52));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 52)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_819_normal:
            neverd_seh_normal = 0;
            frame0.var_m8 = (call1305513768789 + 1);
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
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m4;
        uint8_t gap10[80];
    } frame0;

    frame0.var_m4 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75E8U);
    call0 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75E8U));
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403CD0, 0x403D7D) */
void sub_403CD0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld980;
    uint32_t ld112_normal1;
    uint32_t ld119_normal2;
    uint32_t ld126_normal3;
    uint32_t ld1526;
    uint32_t ld1617;
    uint32_t ld1198;
    uint32_t ld1269;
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
            ld980 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld980 + 1);
            frame0.var_m20 = 0;
L_seh_try_end_1_1:
        } __finally {
            if (AbnormalTermination()) {
                if (!(frame0.var_m20)) {
                    goto L_bb_9;
                }
                ld1198 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if ((unsigned)ld1198 != 1) {
                    ld1269 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld1269 + 1);
                    goto L_bb_9;
                }
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 2;
                goto seh_finally_end12; /* __finally */
L_bb_9:
                /* __finally */
seh_finally_end12:;
            }
        }
        ld112_normal1 = *((uint32_t volatile*)(&frame0.var_m20));
        if (!(ld112_normal1)) {
            goto L_seh_try_end_0_1;
        }
        ld119_normal2 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if ((unsigned)ld119_normal2 == 1) {
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 2;
            goto L_seh_try_end_0_1;
        }
        ld126_normal3 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld126_normal3 + 1);
        goto L_seh_try_end_0_1;
L_seh_try_end_0_1:
    } __except ((int32_t)sub_403CD0_seh_filter_4209986((void *)GetExceptionInformation(), &arg0_filter10, &frame0)) {
L_bb_13:
        ld1526 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
        if ((unsigned)ld1526 != 2) {
            ld1617 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
            *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld1617 + 1);
        }
        goto L_bb_17;
    }
L_bb_17:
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
    uint32_t ld1342;
    uint32_t ld155_normal3;
    uint32_t ld162_normal4;
    uint32_t ld199_normal5;
    uint32_t ld209_normal6;
    uint32_t ld218_normal7;
    uint32_t ld226_normal8;
    uint32_t ld209_local_unwind9;
    uint32_t ld218_local_unwind10;
    uint32_t ld226_local_unwind11;
    uint32_t ld25212;
    uint32_t ld21813;
    uint32_t ld22614;
    uint32_t ld16215;
    uint32_t ld19916;
    uint32_t arg0_filter17;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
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
                ld1342 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1342 + 1);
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
                    ld16215 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld16215 != 3)) {
                        goto seh_cleanup22;
                    } else {
                        goto seh_cleanup23;
                    }
seh_cleanup22:
                    ld19916 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld19916 + 1);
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
            ld155_normal3 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)ld155_normal3 == 0)) {
                goto L_bb_6;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld162_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld162_normal4 != 3)) {
                goto L_bb_13_normal;
            } else {
                goto L_bb_9_normal;
            }
L_bb_9_normal:
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 6;
            neverd_seh_normal = 1;
            goto L_bb_15_local_unwind;
L_bb_13_normal:
            ld199_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld199_normal5 + 1);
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
                ld21813 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld21813 != 6)) {
                    goto seh_cleanup30;
                } else {
                    goto seh_cleanup31;
                }
seh_cleanup30:
                ld22614 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld22614 + 1);
                goto seh_cleanup28;
seh_cleanup31:
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 9;
                goto seh_cleanup_done32;
seh_cleanup_done32:;
            }
        }
L_bb_15_normal:
        ld209_normal6 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld209_normal6 == 0)) {
            goto L_bb_26;
        } else {
            goto L_bb_16_normal;
        }
L_bb_16_normal:
        ld218_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld218_normal7 != 6)) {
            goto L_bb_18_normal;
        } else {
            goto L_bb_17_normal;
        }
L_bb_17_normal:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 9;
        goto L_bb_26;
L_bb_18_normal:
        ld226_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld226_normal8 + 1);
        goto L_bb_26;
L_bb_15_local_unwind:
        ld209_local_unwind9 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld209_local_unwind9 == 0)) {
            goto L_bb_12;
        } else {
            goto L_bb_16_local_unwind;
        }
L_bb_16_local_unwind:
        ld218_local_unwind10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld218_local_unwind10 != 6)) {
            goto L_bb_18_local_unwind;
        } else {
            goto L_bb_17_local_unwind;
        }
L_bb_17_local_unwind:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 9;
        goto L_bb_12;
L_bb_18_local_unwind:
        ld226_local_unwind11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld226_local_unwind11 + 1);
        goto L_bb_12;
    } __except ((int32_t)sub_403E30_seh_filter_4210431((void *)GetExceptionInformation(), &arg0_filter17, &frame0)) {
        goto L_bb_23;
    }
L_bb_12:
    return;
L_bb_23:
    ld25212 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld25212 + 1);
    goto L_bb_26;
L_bb_26:
    return;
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
    uint32_t ld1162;
    uint32_t ld137_normal3;
    uint32_t ld144_normal4;
    uint32_t ld151_normal5;
    uint32_t ld161_normal6;
    uint32_t ld170_normal7;
    uint32_t ld178_normal8;
    uint32_t ld2049;
    uint32_t ld17010;
    uint32_t ld17811;
    uint32_t ld14412;
    uint32_t ld15113;
    uint32_t arg0_filter14;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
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
                ld1162 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1162 + 1);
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
                    ld14412 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld14412 != 5)) {
                        goto seh_cleanup19;
                    } else {
                        goto seh_cleanup20;
                    }
seh_cleanup19:
                    ld15113 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld15113 + 1);
                    goto seh_cleanup17;
seh_cleanup20:
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 10;
                    goto seh_cleanup_done21;
seh_cleanup_done21:;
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
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 10;
            goto L_bb_6;
L_bb_10_normal:
            ld151_normal5 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld151_normal5 + 1);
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
                ld17010 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld17010 != 10)) {
                    goto seh_cleanup27;
                } else {
                    goto seh_cleanup28;
                }
seh_cleanup27:
                ld17811 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld17811 + 1);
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
        ld161_normal6 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld161_normal6 == 0)) {
            goto L_bb_25;
        } else {
            goto L_bb_13_normal;
        }
L_bb_13_normal:
        ld170_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld170_normal7 != 10)) {
            goto L_bb_15_normal;
        } else {
            goto L_bb_14_normal;
        }
L_bb_14_normal:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0xF;
        goto L_bb_25;
L_bb_15_normal:
        ld178_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld178_normal8 + 1);
        goto L_bb_25;
    } __except ((int32_t)sub_404050_seh_filter_4210943((void *)GetExceptionInformation(), &arg0_filter14, &frame0)) {
        goto L_bb_21;
    }
L_bb_21:
    ld2049 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld2049 + 1);
    goto L_bb_25;
L_bb_25:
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
    uint32_t ld1424;
    uint32_t ld158_normal5;
    uint32_t ld165_normal6;
    uint32_t ld173_normal7;
    uint32_t ld2038;
    uint32_t ld227_normal9;
    uint32_t ld236_normal10;
    uint32_t ld244_normal11;
    uint32_t ld27112;
    uint32_t ld23613;
    uint32_t ld24414;
    uint32_t ld16515;
    uint32_t ld17316;
    uint32_t arg0_filter31517;
    uint32_t arg0_filter18;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter31517 = arg0;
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
                    ld1424 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1424 + 1);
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
                        ld16515 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld16515 != 7)) {
                            goto seh_cleanup24;
                        } else {
                            goto seh_cleanup25;
                        }
seh_cleanup24:
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld16515 + 10);
                        goto seh_cleanup22;
seh_cleanup25:
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0xE;
                        ld17316 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld17316 + 1);
                        goto seh_cleanup_done26;
seh_cleanup_done26:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld158_normal5 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld158_normal5 == 0)) {
                    goto L_bb_16;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld165_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld165_normal6 != 7)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0xE;
                ld173_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld173_normal7 + 1);
                goto L_bb_16;
L_bb_10_normal:
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld165_normal6 + 10);
                goto L_bb_16;
            } __except ((int32_t)sub_404230_seh_filter_4211395((void *)GetExceptionInformation(), &arg0_filter18, &frame0)) {
                goto L_bb_13;
            }
L_bb_13:
            ld2038 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld2038 + 1);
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
                ld23613 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld23613 != 0x1C)) {
                    goto seh_cleanup32;
                } else {
                    goto seh_cleanup33;
                }
seh_cleanup32:
                ld24414 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld24414 + 1);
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
        ld227_normal9 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld227_normal9 == 0)) {
            goto L_bb_30;
        } else {
            goto L_bb_18_normal;
        }
L_bb_18_normal:
        ld236_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld236_normal10 != 0x1C)) {
            goto L_bb_20_normal;
        } else {
            goto L_bb_19_normal;
        }
L_bb_19_normal:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0x23;
        goto L_bb_30;
L_bb_20_normal:
        ld244_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld244_normal11 + 1);
        goto L_bb_30;
    } __except ((int32_t)sub_404230_seh_filter_4211481((void *)GetExceptionInformation(), &arg0_filter31517, &frame0)) {
        goto L_bb_26;
    }
L_bb_26:
    ld27112 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld27112 + 1);
    goto L_bb_30;
L_bb_30:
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
    uint32_t ld1424;
    uint32_t ld158_normal5;
    uint32_t ld165_normal6;
    uint32_t ld173_normal7;
    uint32_t ld2068;
    uint32_t ld230_normal9;
    uint32_t ld239_normal10;
    uint32_t ld247_normal11;
    uint32_t ld27112;
    uint32_t ld23913;
    uint32_t ld24714;
    uint32_t ld16515;
    uint32_t ld17316;
    uint32_t arg0_filter31317;
    uint32_t arg0_filter18;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap14[108];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter31317 = arg0;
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
                    ld1424 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1424 + 1);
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
                        ld16515 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld16515 != 9)) {
                            goto seh_cleanup24;
                        } else {
                            goto seh_cleanup25;
                        }
seh_cleanup24:
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld16515 + 10);
                        goto seh_cleanup22;
seh_cleanup25:
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = 0x12;
                        ld17316 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld17316 + 1);
                        goto seh_cleanup_done26;
seh_cleanup_done26:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld158_normal5 = *((uint32_t volatile*)(&frame0.var_m20));
                if (((unsigned)ld158_normal5 == 0)) {
                    goto L_bb_18;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld165_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld165_normal6 != 9)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0x12;
                ld173_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld173_normal7 + 1);
                goto L_bb_18;
L_bb_10_normal:
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld165_normal6 + 10);
                goto L_bb_18;
            } __except ((int32_t)sub_404470_seh_filter_4211971((void *)GetExceptionInformation(), &arg0_filter18, &frame0)) {
                goto L_bb_15;
            }
L_bb_15:
            ld2068 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld2068 + 1);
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
                ld23913 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld23913 != 0x24)) {
                    goto seh_cleanup32;
                } else {
                    goto seh_cleanup33;
                }
seh_cleanup32:
                ld24714 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld24714 + 1);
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
        ld230_normal9 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld230_normal9 == 0)) {
            goto L_bb_29;
        } else {
            goto L_bb_20_normal;
        }
L_bb_20_normal:
        ld239_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld239_normal10 != 0x24)) {
            goto L_bb_22_normal;
        } else {
            goto L_bb_21_normal;
        }
L_bb_21_normal:
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = 0x2D;
        goto L_bb_29;
L_bb_22_normal:
        ld247_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld247_normal11 + 1);
        goto L_bb_29;
    } __except ((int32_t)sub_404470_seh_filter_4212060((void *)GetExceptionInformation(), &arg0_filter31317, &frame0)) {
        goto L_bb_25;
    }
L_bb_25:
    ld27112 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld27112 + 1);
    goto L_bb_29;
L_bb_29:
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
    call1 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x75FCU));
    frame0.var_m20 = 0;
    goto L_bb_2;
L_bb_2:
    __try {
        frame0.var_m30 = 0;
        frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_403CD0((uint32_t)(uintptr_t)(&frame0.var_m20), 0);
        goto L_bb_6;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_4;
    }
L_bb_4:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU);
    call3953 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call4185 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_9;
L_bb_8:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call4246 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_9;
L_bb_9:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7624U);
    call4317 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7624U));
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
    call4609 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call48511 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_17;
L_bb_16:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call49112 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_17;
L_bb_17:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7634U);
    call49813 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7634U));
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
    call52715 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call55217 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_25;
L_bb_24:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call55818 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_25;
L_bb_25:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7644U);
    call56519 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7644U));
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
    call59421 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call61923 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_33;
L_bb_32:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call62524 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_33;
L_bb_33:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7654U);
    call63225 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7654U));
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
    call66127 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call68629 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_41;
L_bb_40:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call69230 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_41;
L_bb_41:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7664U);
    call69931 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7664U));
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
    call72833 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call75335 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_49;
L_bb_48:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call75936 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_49;
L_bb_49:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7674U);
    call76637 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7674U));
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
    call79539 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call82041 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_57;
L_bb_56:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call82642 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_57;
L_bb_57:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7684U);
    call83343 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7684U));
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
    call86245 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call88747 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_65;
L_bb_64:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call89348 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_65;
L_bb_65:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7694U);
    call90049 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7694U));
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
    call92951 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call95453 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_73;
L_bb_72:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call96054 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
    goto L_bb_73;
L_bb_73:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76A4U);
    call96755 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76A4U));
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
    call99657 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x760CU));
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
    call102159 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7154U));
    goto L_bb_80;
L_bb_80:
    return call102159;
L_bb_81:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U);
    call105160 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7168U));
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
    void* memptr46225;
    uint32_t call46326;
    uint32_t sub47427;
    uint32_t sel4955;
    uint32_t call50329;
    uint32_t call50930;
    uint32_t call52731;
    uint32_t sel5436;
    uint32_t call55032;
    uint32_t call55633;
    uint32_t ld58435;
    uint32_t call59736;
    uint32_t call60337;
    uint32_t call60938;
    uint32_t call61539;
    uint32_t call62140;
    uint32_t ld64942;
    uint32_t call66343;
    uint32_t call66944;
    uint32_t call67545;
    uint32_t call68146;
    uint32_t call68747;
    uint32_t call70548;
    uint32_t ld71549;
    uint32_t call73050;
    uint32_t call76051;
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
    call7 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76E0U));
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
    memptr46225 = (void*)(uint32_t)(uintptr_t)(&frame0.var_m5C);
    frame0.var_m5C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x774CU);
    call46326 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x774CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    sub47427 = (uint32_t)(uintptr_t)(&frame0.var_m5C) - 4;
    frame0.var_m60 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4050B0((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel4955 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 2) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m64 = sel4955;
    call50329 = sub_403C90(sel4955);
    frame0.var_m68 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x775CU);
    call50930 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x775CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m6C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call52731 = sub_405170((uint32_t)(uintptr_t)(&frame0.var_m20));
    sel5436 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 7) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7704U);
    frame0.var_m30 = sel5436;
    call55032 = sub_403C90(sel5436);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU);
    call55633 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x776CU));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4052E0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld58435 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld58435 == 4) {
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
        call60337 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU));
        goto L_bb_9;
    }
    frame0.var_m30 = ld58435;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
    call59736 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU));
L_bb_9:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7788U);
    call60938 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7788U));
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call61539 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7798U);
    call62140 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7798U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4053F0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld64942 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld64942 == 6) {
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
        call66944 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU));
        goto L_bb_12;
    }
    frame0.var_m30 = ld64942;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
    call66343 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU));
L_bb_12:
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A8U);
    call67545 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77A8U));
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U);
    call68146 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x7344U));
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77B8U);
    call68747 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x77B8U));
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call70548 = sub_405750((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld71549 = *(uint32_t *)&frame0.var_m20;
    if (ld71549) {
        frame0.var_m30 = ld71549;
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU);
        call73050 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x777CU));
        return call73050;
    }
    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU);
    call76051 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76FCU));
L_bb_16:
    return call76051;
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
    uint32_t ld1191;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_1;
L_bb_1:
    { uint32_t image_bits2 = 1;
        for (unsigned image_byte3 = 0; image_byte3 < 4; ++image_byte3)
            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte3] = ((const uint8_t*)&image_bits2)[image_byte3];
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
                        ((volatile uint8_t*)(unk_400000 + 37804))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
                }
            }
        }
L_bb_13_local_unwind:
        neverd_seh_normal = 0;
        { uint32_t image_bits4 = 0;
            for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
                ((volatile uint8_t*)(unk_400000 + 37804))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
        }
        neverd_seh_normal = 1;
        goto L_bb_18_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits17 = 10;
                for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
            }
        }
    }
L_bb_18_local_unwind:
    { uint32_t image_bits6 = 10;
        for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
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
                        ((volatile uint8_t*)(unk_400000 + 37804))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
                }
            }
        }
L_bb_13_local_unwind156:
        neverd_seh_normal = 0;
        { uint32_t image_bits8 = 0;
            for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
                ((volatile uint8_t*)(unk_400000 + 37804))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
        }
        goto L_bb_10;
L_bb_10:
        ld1191 = 0;
        for (unsigned image_byte10 = 0; image_byte10 < 4; ++image_byte10)
            ((uint8_t*)&ld1191)[image_byte10] = ((volatile uint8_t*)(unk_400000 + 37804))[image_byte10];
        EAX_3_00 = ld1191;
        neverd_seh_normal = 1;
        goto L_bb_2;
L_bb_13_normal:
        neverd_seh_normal = 0;
        { uint32_t image_bits11 = 0;
            for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
                ((volatile uint8_t*)(unk_400000 + 37804))[image_byte12] = ((const uint8_t*)&image_bits11)[image_byte12];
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
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
            }
        }
    }
L_bb_18_normal:
    { uint32_t image_bits13 = 10;
        for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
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
            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte3] = ((const uint8_t*)&image_bits2)[image_byte3];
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
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
                    }
                }
            }
L_bb_14_local_unwind:
            neverd_seh_normal = 0;
            { uint32_t image_bits4 = 0;
                for (unsigned image_byte5 = 0; image_byte5 < 4; ++image_byte5)
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte5] = ((const uint8_t*)&image_bits4)[image_byte5];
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
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
            }
        }
    }
L_bb_22_local_unwind:
    { uint32_t image_bits6 = 10;
        for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte7] = ((const uint8_t*)&image_bits6)[image_byte7];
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
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
                    }
                }
            }
L_bb_14_local_unwind170:
            neverd_seh_normal = 0;
            { uint32_t image_bits8 = 0;
                for (unsigned image_byte9 = 0; image_byte9 < 4; ++image_byte9)
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte9] = ((const uint8_t*)&image_bits8)[image_byte9];
            }
            goto L_bb_11;
L_bb_11:
            ld1221 = 0;
            for (unsigned image_byte10 = 0; image_byte10 < 4; ++image_byte10)
                ((uint8_t*)&ld1221)[image_byte10] = ((volatile uint8_t*)(unk_400000 + 37804))[image_byte10];
            EAX_3_00 = ld1221;
            neverd_seh_normal = 1;
            goto L_bb_3;
L_bb_14_normal:
            neverd_seh_normal = 0;
            { uint32_t image_bits11 = 0;
                for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte12] = ((const uint8_t*)&image_bits11)[image_byte12];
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
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
            }
        }
    }
L_bb_22_normal:
    { uint32_t image_bits13 = 10;
        for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte14] = ((const uint8_t*)&image_bits13)[image_byte14];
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
            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte43] = ((const uint8_t*)&image_bits42)[image_byte43];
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
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte58] = ((const uint8_t*)&image_bits57)[image_byte58];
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
                                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte60] = ((const uint8_t*)&image_bits59)[image_byte60];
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
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte45] = ((const uint8_t*)&image_bits44)[image_byte45];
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
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte62] = ((const uint8_t*)&image_bits61)[image_byte62];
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
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte47] = ((const uint8_t*)&image_bits46)[image_byte47];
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
                            ((uint8_t*)&ld19216)[image_byte48] = ((volatile uint8_t*)(unk_400000 + 37804))[image_byte48];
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
                                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte64] = ((const uint8_t*)&image_bits63)[image_byte64];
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
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte50] = ((const uint8_t*)&image_bits49)[image_byte50];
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
                    ((uint8_t*)&ld20020)[image_byte51] = ((volatile uint8_t*)(unk_400000 + 37804))[image_byte51];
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
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte53] = ((const uint8_t*)&image_bits52)[image_byte53];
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
                    ((uint8_t*)&ld20624)[image_byte54] = ((volatile uint8_t*)(unk_400000 + 37804))[image_byte54];
                ESI_2_04 = ESI_6_015;
                EAX_3_05 = ld20624;
                neverd_seh_normal = 1;
                goto L_bb_5;
            } __finally {
                if (!neverd_seh_normal) {
                    ld25836 = frame0->var_m20;
                    { uint32_t image_bits65 = 10;
                        for (unsigned image_byte66 = 0; image_byte66 < 4; ++image_byte66)
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte66] = ((const uint8_t*)&image_bits65)[image_byte66];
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
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte68] = ((const uint8_t*)&image_bits67)[image_byte68];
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
                            ((volatile uint8_t*)(unk_400000 + 37804))[image_byte70] = ((const uint8_t*)&image_bits69)[image_byte70];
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
                    ((volatile uint8_t*)(unk_400000 + 37804))[image_byte56] = ((const uint8_t*)&image_bits55)[image_byte56];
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
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) uint32_t sub_405849();
static uint32_t __fastcall neverd_startup_sub_405849(uint32_t neverd_startup_reg) __asm__("neverd_startup_sub_405849");
static __attribute__((used, noinline)) uint32_t __fastcall neverd_startup_sub_405849(uint32_t neverd_startup_reg);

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

/* sub_4014B0.seh_filter.4199829 */
static uint32_t sub_4014B0_seh_filter_4199829(void* exception_pointers, void* frame) {
    uint32_t ld3690_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3690_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld3690_filter0;
}

/* sub_4014B0.seh_filter.4199949 */
static uint32_t sub_4014B0_seh_filter_4199949(void* exception_pointers, void* frame) {
    uint32_t ld3817_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3817_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld3817_filter0;
}

/* sub_4014B0.seh_filter.4200069 */
static uint32_t sub_4014B0_seh_filter_4200069(void* exception_pointers, void* frame) {
    uint32_t ld3946_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld3946_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld3946_filter0;
}

/* sub_4014B0.seh_filter.4200171 */
static uint32_t sub_4014B0_seh_filter_4200171(void* exception_pointers, void* frame) {
    uint32_t ld4040_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4040_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld4040_filter0;
}

/* sub_4014B0.seh_filter.4200330 */
static uint32_t sub_4014B0_seh_filter_4200330(void* exception_pointers, void* frame) {
    uint32_t ld4210_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4210_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld4210_filter0;
}

/* sub_4014B0.seh_filter.4200491 */
static uint32_t sub_4014B0_seh_filter_4200491(void* exception_pointers, void* frame) {
    uint32_t ld4355_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld4355_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld4355_filter0;
}

/* sub_4014B0.seh_filter.4200617 */
static uint32_t sub_4014B0_seh_filter_4200617(void* exception_pointers, void* frame) {
    uint32_t ld4459_filter0;
    uint32_t ld4463_filter1;
    uint32_t ld4467_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4459_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4463_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4459_filter0)));
    ld4467_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4463_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x1C)))) = ld4467_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4467_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014B0.seh_filter.4200754 */
static uint32_t sub_4014B0_seh_filter_4200754(void* exception_pointers, void* frame) {
    uint32_t ld4587_filter0;
    uint32_t ld4591_filter1;
    uint32_t ld4595_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4587_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4591_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4587_filter0)));
    ld4595_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4591_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x18)))) = ld4595_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4595_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014B0.seh_filter.4200885 */
static uint32_t sub_4014B0_seh_filter_4200885(void* exception_pointers, void* frame) {
    uint32_t ld4711_filter0;
    uint32_t ld4715_filter1;
    uint32_t ld4719_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4711_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4715_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4711_filter0)));
    ld4719_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4715_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x14)))) = ld4719_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4719_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014B0.seh_filter.4201014 */
static uint32_t sub_4014B0_seh_filter_4201014(void* exception_pointers, void* frame) {
    uint32_t ld4842_filter0;
    uint32_t ld4846_filter1;
    uint32_t ld4850_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4842_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4846_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4842_filter0)));
    ld4850_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4846_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x10)))) = ld4850_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4850_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014B0.seh_filter.4201144 */
static uint32_t sub_4014B0_seh_filter_4201144(void* exception_pointers, void* frame) {
    uint32_t ld4955_filter0;
    uint32_t ld4959_filter1;
    uint32_t ld4963_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld4955_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld4959_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4955_filter0)));
    ld4963_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld4959_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0xC)))) = ld4963_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld4963_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014B0.seh_filter.4201203 */
static uint32_t sub_4014B0_seh_filter_4201203(void* exception_pointers, void* frame) {
    uint32_t ld5016_filter0;
    uint32_t ld5020_filter1;
    uint32_t ld5024_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5016_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5020_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5016_filter0)));
    ld5024_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5020_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 8)))) = ld5024_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5024_filter2 == 0)) & 0x1))));
}

/* sub_4014B0.seh_filter.4201376 */
static uint32_t sub_4014B0_seh_filter_4201376(void* exception_pointers, void* frame) {
    uint32_t ld5185_filter0;
    uint32_t ld5189_filter1;
    uint32_t ld5193_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5185_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5189_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5185_filter0)));
    ld5193_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5189_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 4)))) = ld5193_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5193_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014B0.seh_filter.4201435 */
static uint32_t sub_4014B0_seh_filter_4201435(void* exception_pointers, void* frame) {
    uint32_t ld5246_filter0;
    uint32_t ld5250_filter1;
    uint32_t ld5254_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5246_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5250_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5246_filter0)));
    ld5254_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5250_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116)))) = ld5254_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5254_filter2 == 0)) & 0x1))));
}

/* sub_4014B0.seh_filter.4201639 */
static uint32_t sub_4014B0_seh_filter_4201639(void* exception_pointers, void* frame) {
    uint32_t ld5435_filter0;
    uint32_t ld5439_filter1;
    uint32_t ld5443_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld5435_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld5439_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5435_filter0)));
    ld5443_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld5439_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -28)))) = ld5443_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld5443_filter2 - -1073741819 == 0)) & 0x1))));
}

/* sub_4014B0.seh_filter.4203351 */
static uint32_t sub_4014B0_seh_filter_4203351(void* exception_pointers, void* frame) {
    uint32_t registration_source_frame7128_filter2;
    uint32_t add7129_filter1;
    uint32_t ld7140_filter0;
    uint32_t call7151_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value4, 4);
    }
    registration_source_frame7128_filter2 = (uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116;
    add7129_filter1 = registration_source_frame7128_filter2 + 0x6C;
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -232) - 4)) = add7129_filter1;
    ld7140_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((registration_source_frame7128_filter2 + -20))));
    *(uint32_t *)((void*)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -232) - 4) - 4)) = ld7140_filter0;
    call7151_filter3 = sub_401360(ld7140_filter0, add7129_filter1);
    return call7151_filter3;
}

/* sub_4014B0.seh_filter.4203528 */
static uint32_t sub_4014B0_seh_filter_4203528(void* exception_pointers, void* frame) {
    uint32_t ld7288_filter0;
    uint32_t ld7292_filter1;
    uint32_t ld7296_filter2;

    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value3, 4);
    }
    ld7288_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -20))));
    ld7292_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld7288_filter0)));
    ld7296_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(ld7292_filter1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + -32)))) = ld7296_filter2;
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld7296_filter2 - -1073741675 == 0)) & 0x1))));
}

/* sub_4014B0.seh_filter.4207575 */
static uint32_t sub_4014B0_seh_filter_4207575(void* exception_pointers, void* frame) {
    uint32_t ld10778_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld10778_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld10778_filter0;
}

/* sub_4014B0.seh_filter.4207926 */
static uint32_t sub_4014B0_seh_filter_4207926(void* exception_pointers, void* frame) {
    uint32_t ld11131_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11131_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return ld11131_filter0;
}

/* sub_4014B0.seh_filter.4207975 */
static uint32_t sub_4014B0_seh_filter_4207975(void* exception_pointers, void* frame) {
    uint32_t ld11204_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x88U)), &memory_value1, 4);
    }
    ld11204_filter0 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x110U)))) + -116) + 0x6C))));
    return (ld11204_filter0 + -3);
}

/* sub_403CD0.seh_filter.4209986 */
static uint32_t sub_403CD0_seh_filter_4209986(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld135_filter1;
    uint32_t ld143_filter2;
    uint32_t call146_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value4, 4);
    }
    ld135_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld135_filter1 + 1);
    ld143_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld143_filter2 != 1) {
        return 0;
    }
    call146_filter3 = sub_403CB0();
    return call146_filter3;
}

/* sub_403D80.seh_filter.4210162 */
static uint32_t sub_403D80_seh_filter_4210162(void* exception_pointers, void* arg0, void* frame) {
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

/* sub_403E30.seh_filter.4210431 */
static uint32_t sub_403E30_seh_filter_4210431(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld235_filter1;
    uint32_t ld243_filter2;
    uint32_t call246_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    ld235_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld235_filter1 + 3);
    ld243_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld243_filter2 != 3) {
        return 0;
    }
    call246_filter3 = sub_403CB0();
    return call246_filter3;
}

/* sub_403F40.seh_filter.4210708 */
static uint32_t sub_403F40_seh_filter_4210708(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld242_filter1;
    uint32_t ld250_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    ld242_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld242_filter1 + 4);
    ld250_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld250_filter2 - 4 == 0)) & 0x1))));
}

/* sub_404050.seh_filter.4210943 */
static uint32_t sub_404050_seh_filter_4210943(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld187_filter1;
    uint32_t ld195_filter2;
    uint32_t call198_filter3;
    uint32_t EAX_9_04;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value5, 4);
    }
    ld187_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld187_filter1 + 5);
    ld195_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld195_filter2 != 5) {
        EAX_9_04 = 0;
        goto L_bb_20_filter;
    }
    call198_filter3 = sub_403CB0();
    EAX_9_04 = call198_filter3;
L_bb_20_filter:
    return EAX_9_04;
}

/* sub_404140.seh_filter.4211188 */
static uint32_t sub_404140_seh_filter_4211188(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld193_filter1;
    uint32_t ld201_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld193_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld193_filter1 + 6);
    ld201_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld201_filter2 - 6 == 0)) & 0x1))));
}

/* sub_404230.seh_filter.4211395 */
static uint32_t sub_404230_seh_filter_4211395(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld187_filter1;
    uint32_t ld195_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld187_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld187_filter1 + 7);
    ld195_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld195_filter2 - 7 == 0)) & 0x1))));
}

/* sub_404230.seh_filter.4211481 */
static uint32_t sub_404230_seh_filter_4211481(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld253_filter1;
    uint32_t ld261_filter2;
    uint32_t call264_filter3;
    uint32_t EAX_16_04;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value5, 4);
    }
    ld253_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld253_filter1 + 7);
    ld261_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld261_filter2 != 0x1C) {
        EAX_16_04 = 0;
        goto L_bb_25_filter;
    }
    call264_filter3 = sub_403CB0();
    EAX_16_04 = call264_filter3;
L_bb_25_filter:
    return EAX_16_04;
}

/* sub_404350.seh_filter.4211683 */
static uint32_t sub_404350_seh_filter_4211683(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld190_filter1;
    uint32_t ld198_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld190_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld190_filter1 + 8);
    ld198_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld198_filter2 - 8 == 0)) & 0x1))));
}

/* sub_404350.seh_filter.4211774 */
static uint32_t sub_404350_seh_filter_4211774(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld260_filter1;
    uint32_t ld268_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld260_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld260_filter1 + 8);
    ld268_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld268_filter2 - 0x20 == 0)) & 0x1))));
}

/* sub_404470.seh_filter.4211971 */
static uint32_t sub_404470_seh_filter_4211971(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld188_filter1;
    uint32_t ld196_filter2;
    uint32_t call199_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value4, 4);
    }
    ld188_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld188_filter1 + 9);
    ld196_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    if ((unsigned)ld196_filter2 != 9) {
        return 0;
    }
    call199_filter3 = sub_403CB0();
    return call199_filter3;
}

/* sub_404470.seh_filter.4212060 */
static uint32_t sub_404470_seh_filter_4212060(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld255_filter1;
    uint32_t ld263_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld255_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld255_filter1 + 9);
    ld263_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld263_filter2 - 0x24 == 0)) & 0x1))));
}

/* sub_404590.seh_filter.4212264 */
static uint32_t sub_404590_seh_filter_4212264(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld193_filter1;
    uint32_t ld201_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld193_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld193_filter1 + 10);
    ld201_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld201_filter2 - 10 == 0)) & 0x1))));
}

/* sub_404590.seh_filter.4212350 */
static uint32_t sub_404590_seh_filter_4212350(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld254_filter1;
    uint32_t ld262_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    ld254_filter1 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0))) = (ld254_filter1 + 10);
    ld262_filter2 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0_value0)));
    return (uint32_t)((uint8_t)((uint8_t)(((uint8_t)(((unsigned)ld262_filter2 - 0x28 == 0)) & 0x1))));
}

/* sub_404B40.seh_filter.4213659 */
static uint32_t sub_404B40_seh_filter_4213659(void* exception_pointers, void* frame) {
    uint32_t call291_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x58U)), &memory_value1, 4);
    }
    *(uint32_t *)((void*)(((uint32_t)((uint64_t)((uintptr_t)((void*)((uint8_t*)(frame) + 0x70U)))) + -44) - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F0U);
    call291_filter0 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76F0U));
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
    call118_filter2 = sub_403C90((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x76D4U));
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

/* sub_405849.seh_filter.4217200 */
static uint32_t sub_405849_seh_filter_4217200(void* exception_pointers, void* frame);

/* sub_405B19.seh_filter.4217726 */
static uint32_t sub_405B19_seh_filter_4217726(void* exception_pointers, void* frame);


uint8_t unk_400000[46884]={
#include "image.inc"
};
int _fltused;
void mainCRTStartup(void) { *(uint32_t*)(unk_400000+28876)=(uint32_t)&_controlfp_s; printf("enter\n");fflush(0);unsigned val=sub_4014B0();printf("done %x\n",val);fflush(0);ExitProcess(0); }
