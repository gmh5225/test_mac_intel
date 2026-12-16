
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
uint32_t sub_401000(uint32_t arg0, uint32_t arg1, uint32_t arg2);
void sub_401030(uint32_t arg0);
uint32_t sub_401050(uint32_t arg0, uint32_t arg1, uint32_t arg2);
void sub_401090(uint32_t arg0, uint32_t arg1);
void sub_401120(uint32_t arg0, uint32_t arg1, uint32_t arg2);
uint32_t sub_4011C0(uint32_t arg0, uint32_t arg1);
void sub_401280(uint32_t arg0, uint32_t arg1);
uint32_t sub_401360(uint32_t arg0, uint32_t arg1);
uint32_t sub_4013B0(uint32_t arg0, uint32_t arg1);
uint32_t sub_401430(uint32_t arg0);
void sub_4014E0(uint32_t arg0);
uint32_t sub_401590(uint32_t arg0);
double sub_4015A0(uint32_t arg0, uint32_t arg1);
uint32_t sub_4015E0();
uint32_t sub_4046F0(uint32_t arg0, uint32_t arg1);
uint32_t sub_404710();
uint32_t sub_404720(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);
uint32_t sub_404750(uint32_t arg0, uint32_t arg1, ...);
uint32_t sub_404790();
void sub_4047B0(uint32_t arg0, uint32_t arg1);
void sub_4048B0(uint32_t arg0, uint32_t arg1);
void sub_4049B0(uint32_t arg0, uint32_t arg1);
void sub_404B10(uint32_t arg0, uint32_t arg1);
void sub_404C70(uint32_t arg0, uint32_t arg1);
void sub_404DC0(uint32_t arg0, uint32_t arg1);
void sub_404F10(uint32_t arg0, uint32_t arg1);
void sub_4050C0(uint32_t arg0, uint32_t arg1);
void sub_405270(uint32_t arg0, uint32_t arg1);
void sub_405420(uint32_t arg0, uint32_t arg1);
uint32_t sub_4055D0();
void sub_405AE0(uint32_t arg0, uint32_t arg1);
uint32_t sub_405BC0();
void sub_405CA0(uint32_t arg0);
uint32_t sub_405D40();
void sub_405E50(uint32_t arg0);
uint32_t sub_405F40(uint32_t arg0);
void sub_406130(uint32_t arg0);
void sub_4062A0(uint32_t arg0);
void sub_406530(uint32_t arg0);
void sub_406700(uint32_t arg0);
uint32_t sub_406890();
void sub_406BD0(uint32_t arg0);
uint32_t sub_406BF0(uint32_t arg0, uint32_t arg01);
uint32_t sub_406D30();
uint32_t sub_406E00(uint32_t arg0);
uint32_t sub_406E20(uint32_t arg0, uint32_t arg1);
uint32_t sub_406E50(uint32_t arg0);
void sub_406E6E(uint32_t arg0);
uint32_t sub_406E7C(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg31);
uint32_t sub_406EB2(uint32_t arg0, uint32_t arg1);
uint32_t sub_406ED5();
uint32_t sub_406F80();
uint32_t sub_406F88();
uint32_t sub_406FA4();
uint32_t sub_407150(uint32_t arg0);
uint32_t sub_407186();
uint32_t sub_407190(uint32_t arg0);
uint32_t sub_4071B8(void);
uint32_t sub_4072B3();
uint32_t sub_4072C0(uint32_t arg0);
uint32_t sub_407390(uint32_t arg0, uint32_t arg1, uint32_t arg2);
void sub_4074AC(uint32_t arg0);
uint32_t sub_4074BA(uint32_t arg0, uint32_t arg1);
uint32_t sub_4074FC(uint32_t arg0);
uint32_t sub_407536();
uint32_t sub_4075CD(uint32_t arg0, uint32_t arg1, uint32_t arg2, void* arg3, uint32_t arg4, uint32_t arg5);
uint8_t sub_407631(uint32_t arg0);
uint8_t sub_40766A(uint32_t arg0);
uint8_t sub_4076F1(uint32_t arg0);
uint32_t sub_407788(uint32_t arg0);
uint8_t sub_4077A5(uint32_t arg0, uint32_t arg1);
uint32_t sub_4077CD(uint32_t arg0);
uint32_t sub_4077FB(uint32_t arg0);
uint32_t sub_40781E(uint32_t arg0);
uint32_t sub_407833();
void sub_407880();
uint32_t sub_4078CB();
uint32_t sub_4078CE();
uint32_t sub_4078D2();
uint32_t sub_4078D5();
uint32_t sub_4078DB();
uint32_t sub_4078DE();
void sub_4078E1();
uint8_t sub_4078F9();
uint32_t sub_4078FC();
void sub_40791D();
void sub_407920();
uint32_t sub_407923();
uint32_t sub_407929();
uint32_t sub_407946();
uint32_t sub_407952();
uint32_t sub_407958();
uint32_t sub_40795E(uint32_t arg0);
uint32_t sub_407A73();
uint32_t sub_407AA3();
uint32_t sub_407AA8();
uint32_t sub_407AAB();
uint32_t sub_407AED();
uint32_t sub_407AF9();
uint32_t sub_407AFC();
uint32_t sub_407B00();
void sub_407B52();
void sub_407B5D();
void sub_407B89();
uint32_t sub_407BC0(uint32_t arg0, uint32_t arg1);
void sub_407C10();
void sub_407C24();
uint32_t sub_407C27(uint32_t arg0);
uint32_t sub_407C31(uint32_t arg0);
uint32_t sub_407C3B(uint32_t arg0, uint32_t arg1);
uint32_t sub_407C48(uint32_t arg0);
uint32_t sub_407C63(uint32_t arg0);
uint32_t sub_407C85(uint32_t arg0);
uint32_t sub_407CAB();
uint32_t sub_407CBC(uint32_t arg0);
void sub_407CF0(uint32_t arg0);
uint32_t sub_407D0F(uint32_t arg0);
uint32_t sub_407D2A(uint32_t arg0);
uint32_t sub_407D39(uint32_t arg0, uint32_t arg1, uint32_t arg2);
uint32_t sub_407D66(uint32_t arg0, uint32_t arg1, uint32_t arg2);
uint32_t sub_407D9A(uint32_t arg0, uint32_t arg1, uint32_t arg2);
uint32_t sub_407DD6(uint32_t arg0, uint32_t arg1, uint32_t arg2);
uint32_t sub_407E1D(uint32_t arg0, uint32_t arg1, uint32_t arg2);
void sub_407E49(uint32_t arg0);
uint32_t sub_407E4E();
uint32_t sub_408168();
uint32_t sub_4082CA(uint32_t arg0, uint32_t arg1);
uint8_t sub_408341();
uint8_t sub_408344();
uint8_t sub_408347();
uint8_t sub_40834A();
uint8_t sub_40834D();
uint32_t sub_408350();
void sub_408360();
void sub_408368();
uint32_t sub_408375(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);
extern void _longjmpex(int32_t *, int32_t);
static uint32_t sub_401280_seh_filter_4199126(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_401430_seh_filter_4199570(void* exception_pointers, void* arg0, void* frame);
uint64_t _seh_longjmp_unwind4(void);
extern __attribute__((returns_twice)) int32_t _setjmp3(int32_t *, int32_t, ...);
static uint32_t sub_4015E0_seh_filter_4200188(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4200314(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4200440(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4200563(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4200751(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4200942(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4201069(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4201236(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4201393(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4201562(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4201727(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4201821(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4202033(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4202127(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4202339(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4204801(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4204979(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4210307(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4210712(void* exception_pointers, void* frame);
static uint32_t sub_4015E0_seh_filter_4210764(void* exception_pointers, void* frame);
static uint32_t sub_4047B0_seh_filter_4212814(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4048B0_seh_filter_4213074(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4049B0_seh_filter_4213431(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404B10_seh_filter_4213789(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404C70_seh_filter_4214120(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404DC0_seh_filter_4214461(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404F10_seh_filter_4214736(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404F10_seh_filter_4214885(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4050C0_seh_filter_4215168(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4050C0_seh_filter_4215322(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_405270_seh_filter_4215600(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_405270_seh_filter_4215750(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_405420_seh_filter_4216037(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_405420_seh_filter_4216186(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_405AE0_seh_filter_4217731(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4062A0_seh_filter_4219888(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4062A0_seh_filter_4219964(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_406530_seh_filter_4220344(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_406530_seh_filter_4220405(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_406530_seh_filter_4220456(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_406530_seh_filter_4220500(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_406700_seh_filter_4220977(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_406890_seh_filter_4221182(void* exception_pointers, void* frame);
uint32_t _CxxThrowException(uint32_t, uint32_t);
uint64_t __CxxLongjmpUnwind(void);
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
static uint32_t sub_406FA4_seh_filter_4223182(void* exception_pointers, void* frame);
extern int32_t _seh_filter_dll(unsigned long, struct _EXCEPTION_POINTERS *);
extern int32_t _initialize_onexit_table(struct _onexit_table_t *);
static uint32_t sub_4076F1_seh_filter_4224857(void* exception_pointers, void* frame);
extern int32_t _crt_atexit(void (*)(void));
extern int32_t _register_onexit_function(struct _onexit_table_t *, int32_t (*)(void));
extern int32_t _crt_at_quick_exit(void (*)(void));
extern int32_t _controlfp_s(uint32_t *, uint32_t, uint32_t);
extern void **__current_exception(void);
extern void **__current_exception_context(void);
extern void terminate(void);
uint32_t __CxxFrameHandler3(uint32_t, uint32_t, uint32_t, uint32_t);
extern __attribute__((stdcall)) void *GetCurrentProcess(void);
extern __attribute__((stdcall)) uint32_t GetCurrentProcessId(void);
extern __attribute__((stdcall)) uint32_t GetCurrentThreadId(void);
extern __attribute__((stdcall)) void *GetModuleHandleW(const uint16_t *);
extern __attribute__((stdcall)) void GetStartupInfoW(void *);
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
extern uint8_t unk_400000[59660];
/* neverd.image-code: 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x409120=sub_406ED5 0x4091AC=sub_406EB2 0x4091AC=sub_406EB2 0x4091AC=sub_406EB2 0x4091AC=sub_406EB2 0x4091AC=sub_406EB2 0x4091AC=sub_406EB2 0x4091AC=sub_406EB2 0x4091AC=sub_406EB2 0x4091AC=sub_406EB2 */

uint32_t sub_401000(uint32_t arg0, uint32_t arg1, uint32_t arg2) {
    uint32_t add391;

    RaiseException(-1073741675, 0, 0, 0);
    add391 = arg0 + arg1;
    *(uint32_t *)((void*)arg2) = add391;
    return add391;
}

void sub_401030(uint32_t arg0) {
    RaiseException(arg0, 0, 0, 0);
    return;
}

uint32_t sub_401050(uint32_t arg0, uint32_t arg1, uint32_t arg2) {
    uint32_t call2;
    void* memptr350;
    void* memptr421;
    uint32_t ld433;
    void* memptr46_sink4;
    uint32_t ld43_sink5;
    void* memptr42_sink6;
    uint32_t ld477;
    uint32_t add488;

    if (!((uint32_t)((uint8_t)(arg2)))) {
        memptr421 = (void*)arg0;
        ld433 = *(uint32_t *)memptr421;
        memptr46_sink4 = (void*)arg1;
        ld43_sink5 = ld433;
        memptr42_sink6 = memptr421;
        goto L_bb_3;
    }
    call2 = sub_4046F0(arg1, 0);
    memptr350 = (void*)arg0;
    memptr46_sink4 = memptr350;
    ld43_sink5 = call2;
    memptr42_sink6 = memptr350;
L_bb_3:
    ld477 = *(uint32_t *)memptr46_sink4;
    add488 = ld43_sink5 + ld477;
    *(uint32_t *)memptr42_sink6 = add488;
    return add488;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401090, 0x40111C) */
void sub_401090(uint32_t arg0, uint32_t arg1) {
    uint32_t var_m34;
    uint32_t var_m20;

L_frame_setup:
    __try {
        var_m20 = 1;
        var_m34 = arg0;
        sub_401030(arg0);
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
 * code=[0x401120, 0x4011B2) */
void sub_401120(uint32_t arg0, uint32_t arg1, uint32_t arg2) {
    void* memptr97_normal3;
    void* memptr974;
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
        sub_401050(arg0, arg1, 0);
L_bb_2_seh_cont:
        var_m20 = 0;
    } __finally {
        if (AbnormalTermination()) {
            memptr974 = (void*)arg2;
            if (!(var_m20)) {
                *(uint32_t *)memptr974 = 100;
                goto L_bb_7;
            }
            *(uint32_t *)memptr974 = 99;
L_bb_7:
            goto seh_finally_end7; /* __finally */
seh_finally_end7:;
        }
    }
    memptr97_normal3 = (void*)arg2;
    if (!(var_m20)) {
        *(uint32_t *)memptr97_normal3 = 100;
        goto L_bb_3_finally_after;
    }
    *(uint32_t *)memptr97_normal3 = 99;
L_bb_3_finally_after:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4011C0, 0x401273) */
uint32_t sub_4011C0(uint32_t arg0, uint32_t arg1) {
    void* memptr0;
    uint32_t ld551;
    uint32_t ld752;
    uint32_t ld803;
    uint32_t ld854;
    uint32_t ld100_normal6;
    void* memptr1107;
    void* memptr998;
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
            ld551 = *((uint32_t volatile*)(memptr0));
            *(uint32_t*)memptr0 = (ld551 + 1);
            var_m30 = 0;
            var_m34 = 0;
            var_m38 = 0;
            var_m3C = -1073741675;
            ld752 = *((uint32_t volatile*)(&var_m38));
            ld803 = *((uint32_t volatile*)(&var_m34));
            ld854 = *((uint32_t volatile*)(&var_m30));
            RaiseException(-1073741675, ld752, ld803, (const uintptr_t *)(uintptr_t)(ld854));
            neverd_seh_normal = 1;
            goto L_bb_5_normal;
        } __finally {
            if (!neverd_seh_normal) {
                memptr998 = (void*)arg1;
                *(uint32_t *)memptr998 += 1;
            }
        }
L_bb_5_normal:
        neverd_seh_normal = 0;
        ld100_normal6 = *((uint32_t volatile*)(memptr0));
        *(uint32_t*)memptr0 = (ld100_normal6 + 1);
        neverd_seh_normal = 1;
        goto L_bb_9_normal;
    } __finally {
        if (!neverd_seh_normal) {
            memptr1107 = (void*)arg1;
            *(uint32_t *)memptr1107 += 1;
            var_m30 = 1;
            var_m34 = arg0;
            _longjmpex((int32_t *)(uintptr_t)(arg0), 1);
            __builtin_unreachable();
        }
    }
L_bb_9_normal:
    *(uint32_t *)memptr0 += 1;
    var_m30 = 1;
    var_m34 = arg0;
    _longjmpex((int32_t *)(uintptr_t)(arg0), 1);
    __builtin_unreachable();
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401280, 0x401356) */
void sub_401280(uint32_t arg0, uint32_t arg1) {
    void* memptr1383;
    uint32_t ld1394;
    void* memptr161_normal_sink45;
    uint32_t ld162_normal6;
    void* memptr1617;
    uint32_t arg0_filter8;
    _Alignas(16) struct {
        uint8_t gap0[8];
        uint32_t var_m38;
        uint8_t gapC[132];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter8 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m38 = arg0;
            sub_401030(arg0);
            neverd_seh_normal = 1;
            goto L_bb_12_normal;
        } __except ((int32_t)sub_401280_seh_filter_4199126((void *)GetExceptionInformation(), &arg0_filter8, &frame0)) {
            goto L_bb_8;
        }
L_bb_8:
        memptr1383 = (void*)arg1;
        ld1394 = *((uint32_t volatile*)(memptr1383));
        *(uint32_t*)memptr1383 = (ld1394 + 1);
        memptr161_normal_sink45 = memptr1383;
        neverd_seh_normal = 1;
        goto L_bb_13;
    } __finally {
        if (!neverd_seh_normal) {
            memptr1617 = (void*)arg1;
            *(uint32_t *)memptr1617 += 1;
        }
    }
L_bb_12_normal:
    memptr161_normal_sink45 = (void*)arg1;
    goto L_bb_13;
L_bb_13:
    ld162_normal6 = *(uint32_t *)memptr161_normal_sink45;
    *(uint32_t *)memptr161_normal_sink45 = (ld162_normal6 + 1);
    return;
}

uint32_t sub_401360(uint32_t arg0, uint32_t arg1) {
    uint32_t ld0;
    uint32_t ld501;
    uint32_t ld622;
    uint32_t _sink3;
    uint32_t EAX_9_04;
    void* memptr755;
    uint32_t ld766;

    ld0 = *(uint32_t *)((void*)arg0);
    ld501 = *(uint32_t *)((void*)ld0);
    if ((unsigned)ld501 == (unsigned)-1073741823) {
        goto L_bb_1;
    } else {
        _sink3 = 0xD;
        EAX_9_04 = 0;
        goto L_bb_4;
    }
L_bb_1:
    ld622 = *(uint32_t *)((void*)(ld0 + 4));
    if (!((ld622 & 0x10))) {
        _sink3 = 0xB;
        EAX_9_04 = 1;
        goto L_bb_4;
    } else {
        _sink3 = 0xD;
        EAX_9_04 = 0;
        goto L_bb_4;
    }
L_bb_4:
    memptr755 = (void*)arg1;
    ld766 = *(uint32_t *)memptr755;
    *(uint32_t *)memptr755 = (ld766 + _sink3);
    return EAX_9_04;
}

uint32_t sub_4013B0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld0;
    uint32_t ld811;
    uint32_t ld932;
    void* memptr983;
    uint32_t ld1635;
    uint32_t _sink6;
    uint32_t EAX_14_07;
    void* memptr1788;
    uint32_t ld1799;

    ld0 = *(uint32_t *)((void*)arg0);
    ld811 = *(uint32_t *)((void*)ld0);
    switch ((uint32_t)(ld811)) {
    case 3221225621ULL: {
        goto L_bb_1;
    }
    case 3221225473ULL: {
        goto L_bb_4;
    }
    default: {
        _sink6 = 0x17;
        EAX_14_07 = 1;
        goto L_bb_7;
    }
    }
L_bb_1:
    ld932 = *(uint32_t *)((void*)(ld0 + 4));
    if (!((ld932 & 0x10))) {
        goto L_bb_2;
    } else {
        goto L_bb_3;
    }
L_bb_2:
    memptr983 = (void*)arg1;
    *(uint32_t *)memptr983 += 0x11;
    RaiseException(-1073741823, 0, 0, 0);
    _sink6 = 0x17;
    EAX_14_07 = 1;
    goto L_bb_7;
L_bb_3:
    if ((unsigned)ld811 == (unsigned)-1073741823) {
        goto L_bb_4;
    } else {
        _sink6 = 0x17;
        EAX_14_07 = 1;
        goto L_bb_7;
    }
L_bb_4:
    ld1635 = *(uint32_t *)((void*)(ld0 + 4));
    if (!((ld1635 & 0x10))) {
        _sink6 = 0x17;
        EAX_14_07 = 1;
        goto L_bb_7;
    } else {
        _sink6 = 0x13;
        EAX_14_07 = 0;
        goto L_bb_7;
    }
L_bb_7:
    memptr1788 = (void*)arg1;
    ld1799 = *(uint32_t *)memptr1788;
    *(uint32_t *)memptr1788 = (ld1799 + _sink6);
    return EAX_14_07;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401430, 0x4014D9) */
uint32_t sub_401430(uint32_t arg0) {
    void* memptr5;
    uint32_t ld750;
    uint32_t ld951;
    uint32_t ld1002;
    uint32_t ld1053;
    void* memptr1367;
    void* memptr1468;
    uint32_t add1489;
    uint32_t arg0_filter10;
    _Alignas(16) struct {
        uint8_t gap0[20];
        uint32_t var_m3C;
        uint32_t var_m38;
        uint32_t var_m34;
        uint32_t var_m30;
        uint8_t gap24[124];
    } frame0;

L_frame_setup:
    arg0_filter10 = arg0;
    __try {
        memptr5 = (void*)arg0;
        ld750 = *((uint32_t volatile*)(memptr5));
        *(uint32_t*)memptr5 = (ld750 + 5);
        frame0.var_m30 = 0;
        frame0.var_m34 = 0;
        frame0.var_m38 = 0;
        frame0.var_m3C = -1073741675;
        ld951 = *((uint32_t volatile*)(&frame0.var_m38));
        ld1002 = *((uint32_t volatile*)(&frame0.var_m34));
        ld1053 = *((uint32_t volatile*)(&frame0.var_m30));
        RaiseException(-1073741675, ld951, ld1002, (const uintptr_t *)(uintptr_t)(ld1053));
L_bb_2_seh_cont:
    } __except ((int32_t)sub_401430_seh_filter_4199570((void *)GetExceptionInformation(), &arg0_filter10, &frame0)) {
L_bb_4:
        memptr1367 = (void*)arg0;
        *(uint32_t *)memptr1367 += 7;
        goto L_bb_5;
    }
L_bb_5:
    memptr1468 = (void*)arg0;
    add1489 = (*(uint32_t *)memptr1468 += 9);
    return add1489;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4014E0, 0x401590) */
void sub_4014E0(uint32_t arg0) {
    void* memptr0;
    uint32_t ld641;
    uint32_t ld76_normal2;
    void* memptr92_local_unwind3;
    void* memptr924;
    void* memptr755;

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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_12_local_unwind;
        #endif
        __try {
            memptr0 = (void*)arg0;
            ld641 = *((uint32_t volatile*)(memptr0));
            *(uint32_t*)memptr0 = (ld641 + 1);
            neverd_seh_normal = 1;
            goto L_bb_6_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup6:
                memptr755 = (void*)arg0;
                *(uint32_t *)memptr755 += 1;
                neverd_seh_normal = 1;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_12_local_unwind;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_6_normal:
        neverd_seh_normal = 0;
        ld76_normal2 = *((uint32_t volatile*)(memptr0));
        *(uint32_t*)memptr0 = (ld76_normal2 + 1);
        neverd_seh_normal = 1;
        goto L_bb_12_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            memptr924 = (void*)arg0;
            *(uint32_t *)memptr924 += 1;
        }
    }
L_bb_12_local_unwind:
    memptr92_local_unwind3 = (void*)arg0;
    *(uint32_t *)memptr92_local_unwind3 += 1;
    return;
}

uint32_t sub_401590(uint32_t arg0) {
    return arg0;
}

double sub_4015A0(uint32_t arg0, uint32_t arg1) {
    double v1;
    double call2;
    double x87_narrow3;
    uint64_t ld420;
    double v4;
    double call565;

    v1 = 0;
    { uint64_t bitcast_source6 = (((uint64_t)((uint64_t)((uint32_t)(arg1)) << 0x20)) | (uint64_t)((uint32_t)(arg0)));
        __builtin_memcpy(&v1, &bitcast_source6, 8);
    }
    call2 = log(v1);
    x87_narrow3 = neverd_x87_narrow64((long double)call2);
    ld420 = 0;
    for (unsigned image_byte7 = 0; image_byte7 < 8; ++image_byte7)
        ((uint8_t*)&ld420)[image_byte7] = ((volatile uint8_t*)(unk_400000 + 37192))[image_byte7];
    v4 = 0;
    { uint64_t bitcast_source8 = ld420;
        __builtin_memcpy(&v4, &bitcast_source8, 8);
    }
    call565 = exp((x87_narrow3 * v4));
    return call565;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4015E0, 0x404710) */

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
uint32_t sub_4015E0() {
    uint32_t ld453738;
    uint32_t call39;
    uint32_t call459640;
    uint32_t ld461841;
    uint32_t ld466942;
    uint32_t call467943;
    uint32_t call468944;
    uint32_t call469945;
    uint32_t ld471746;
    uint32_t ld476047;
    uint32_t call477148;
    uint32_t call478149;
    uint32_t call479150;
    uint32_t ld480951;
    uint32_t ld483152;
    uint32_t ld483653;
    uint32_t ld484154;
    uint32_t ld489356;
    uint32_t call490457;
    uint32_t call491458;
    uint32_t call492459;
    uint32_t ld494260;
    uint32_t ld496461;
    uint32_t ld496962;
    uint32_t ld497463;
    uint32_t ld502765;
    uint32_t call503866;
    uint32_t call504867;
    uint32_t call505868;
    uint32_t ld507669;
    uint32_t ld508870;
    uint32_t ld509271;
    uint32_t ld509872;
    uint32_t ld510373;
    uint32_t ld511074;
    uint32_t ld515175;
    uint32_t call516276;
    uint32_t call517277;
    uint32_t call518278;
    uint32_t ld520479;
    uint32_t ld522680;
    uint32_t ld523181;
    uint32_t ld523682;
    uint32_t ld5270_normal84;
    uint32_t ld5281_normal85;
    uint32_t ld533286;
    uint32_t call534387;
    uint32_t call535388;
    uint32_t call536389;
    uint32_t ld538590;
    uint32_t ld539791;
    uint32_t ld540192;
    uint32_t ld540793;
    uint32_t ld541294;
    uint32_t ld541995;
    uint32_t ld5447_normal96;
    uint32_t ld5458_normal97;
    uint32_t ld550998;
    uint32_t call552099;
    uint32_t call5530100;
    uint32_t call5540101;
    uint32_t ld5558102;
    uint32_t ld5648104;
    uint32_t call5659105;
    uint32_t call5669106;
    uint32_t call5679107;
    uint32_t ld5697108;
    uint32_t ld5711109;
    uint32_t ld5722110;
    uint32_t ld5815112;
    uint32_t call5826113;
    uint32_t call5836114;
    uint32_t call5846115;
    uint32_t ld5953117;
    uint32_t call5964118;
    uint32_t call5974119;
    uint32_t call5984120;
    uint32_t ld6009121;
    uint32_t ld6020122;
    uint32_t ld6116124;
    uint32_t call6127125;
    uint32_t call6137126;
    uint32_t call6147127;
    uint32_t ld6301130;
    uint32_t call6312131;
    uint32_t call6322132;
    uint32_t ld6358133;
    uint32_t call6369134;
    uint32_t call6379135;
    uint32_t call6389136;
    uint32_t ld6409137;
    uint32_t ld6420138;
    uint32_t ld6571141;
    uint32_t call6582142;
    uint32_t call6592143;
    uint32_t ld6628144;
    uint32_t call6639145;
    uint32_t call6649146;
    uint32_t call6659147;
    uint32_t ld6733149;
    uint32_t ld6787150;
    uint32_t call6798151;
    uint32_t call6808152;
    uint32_t call6818153;
    uint32_t ld6836154;
    uint32_t ld6855_normal155;
    uint32_t EBP_51_0156;
    uint32_t add6879157;
    uint32_t ld6898158;
    uint32_t ld6909159;
    uint32_t sub6910160;
    uint32_t call6920161;
    uint32_t call6930162;
    uint32_t call6940163;
    uint32_t ld6958164;
    uint32_t ld6983166;
    uint32_t ld7017_local_unwind167;
    uint32_t ld7017_normal168;
    uint32_t ld7061169;
    uint32_t call7072170;
    uint32_t call7082171;
    uint32_t call7092172;
    uint32_t ld7110173;
    uint32_t ld7129_normal174;
    uint32_t EBP_57_0175;
    uint32_t add7137176;
    uint32_t ld7163177;
    uint32_t ld7174178;
    uint32_t sub7176179;
    uint32_t call7186180;
    uint32_t call7196181;
    uint32_t call7206182;
    uint32_t ld7224183;
    uint32_t add7232184;
    uint32_t ld7278186;
    uint32_t ld7289187;
    uint32_t call7300188;
    uint32_t call7310189;
    uint32_t call7320190;
    uint32_t ld7338191;
    uint32_t add7346192;
    uint32_t ld7389194;
    uint32_t ld7400195;
    uint32_t call7411196;
    uint32_t call7421197;
    uint32_t call7431198;
    uint32_t add7445199;
    uint32_t ld7454200;
    uint32_t call7474201;
    uint32_t ld7490202;
    uint32_t add7500203;
    uint32_t ld7516204;
    uint32_t ld7528205;
    uint32_t ld7539206;
    uint32_t call7551207;
    uint32_t call7561208;
    uint32_t call7571209;
    uint32_t add7585210;
    uint32_t ld7594211;
    uint32_t call7614212;
    uint32_t ld7630213;
    uint32_t ld7678214;
    uint32_t ld7690215;
    uint32_t ld7701216;
    uint32_t call7712217;
    uint32_t call7722218;
    uint32_t call7732219;
    uint32_t add7746220;
    uint32_t ld7755221;
    uint32_t call777516024222;
    uint32_t ld7791223;
    uint32_t ld7803224;
    uint32_t ld7869225;
    uint32_t ld7880226;
    uint32_t call7891227;
    uint32_t call7901228;
    uint32_t call7911229;
    uint32_t add7925230;
    uint32_t ld7934231;
    uint32_t call7954232;
    uint32_t ld7970233;
    uint32_t ld7992234;
    uint32_t ld7997235;
    uint32_t ld8002236;
    uint32_t ld8032_normal238;
    uint32_t ld8069239;
    uint32_t ld8093240;
    uint32_t call8104241;
    uint32_t call8114242;
    uint32_t call8124243;
    uint32_t ld8147244;
    uint32_t call8168245;
    uint32_t ld8184246;
    uint32_t ld8206247;
    uint32_t ld8211248;
    uint32_t ld8216249;
    uint32_t ld8246_normal251;
    uint32_t ld8266_normal252;
    uint32_t ld8340253;
    uint32_t call8351254;
    uint32_t call8361255;
    uint32_t call8371256;
    uint32_t ld8394257;
    uint32_t call8414258;
    uint32_t ld8430259;
    uint32_t ld8480_normal261;
    uint32_t ld8500_normal262;
    uint32_t ld8548263;
    uint32_t call8559264;
    uint32_t call8569265;
    uint32_t call8579266;
    uint32_t ld8602267;
    uint32_t call8622268;
    uint32_t ld8638269;
    uint32_t ld8688_normal271;
    uint32_t ld8708_normal272;
    uint32_t ld8783273;
    uint32_t call8794274;
    uint32_t call8804275;
    uint32_t call8814276;
    uint32_t ld8832277;
    uint32_t ld8897279;
    uint32_t ld8934280;
    uint32_t call8945281;
    uint32_t call8955282;
    uint32_t call8965283;
    uint32_t ld8983284;
    uint32_t ld9087286;
    uint32_t call9098287;
    uint32_t call9108288;
    uint32_t call9118289;
    uint32_t call9129290;
    uint32_t call9140291;
    uint32_t ld9180292;
    uint32_t ld9188293;
    uint32_t add9189294;
    uint32_t ld9235295;
    uint32_t call9246296;
    uint32_t call9256297;
    uint32_t call9266298;
    uint32_t ld9307299;
    uint32_t ld9330300;
    uint32_t ld9390301;
    uint32_t call9402302;
    uint32_t call9412303;
    uint32_t call9422304;
    uint32_t ld9463305;
    uint32_t ld9472306;
    uint32_t add9473307;
    uint32_t ld9484308;
    uint32_t ld9497309;
    uint32_t add9510310;
    uint32_t ld9544311;
    uint32_t call9555312;
    uint32_t call9565313;
    uint32_t call9575314;
    uint32_t ld9616315;
    uint32_t ld9658_local_unwind316;
    uint32_t ld9639317;
    uint32_t ld9658_normal318;
    uint32_t ld9671319;
    uint32_t ld9729320;
    uint32_t call9741321;
    uint32_t call9751322;
    uint32_t call9761323;
    uint32_t ld9780324;
    uint32_t ld9801325;
    uint32_t ld9810326;
    uint32_t EBP_102_0327;
    uint32_t ld9857328;
    uint32_t call9868329;
    uint32_t call9878330;
    uint32_t call9888331;
    uint32_t ld9907332;
    uint32_t ld9928333;
    uint32_t ld9937334;
    uint32_t ld9961_normal335;
    uint32_t EBP_104_0336;
    uint32_t ld10009337;
    uint32_t call10020338;
    uint32_t call10030339;
    uint32_t call10040340;
    uint32_t ld10059341;
    uint32_t ld10080342;
    uint32_t ld10089343;
    uint32_t ld10113_normal344;
    uint32_t ld10125345;
    uint32_t EBP_108_0346;
    uint32_t ld10168347;
    uint32_t call10179348;
    uint32_t call10189349;
    uint32_t call10199350;
    uint32_t ld10239351;
    uint32_t ld10250352;
    uint32_t ld10298353;
    uint32_t call10309354;
    uint32_t call10319355;
    uint32_t call10329356;
    uint32_t ld10371357;
    uint32_t ld10393358;
    uint32_t ld10455359;
    uint32_t call10466360;
    uint32_t call10476361;
    uint32_t call10486362;
    uint32_t ld10526363;
    uint32_t ld10537364;
    uint32_t ld10549365;
    uint32_t ld10562366;
    uint32_t ld10610367;
    uint32_t call10621368;
    uint32_t call10631369;
    uint32_t call10641370;
    uint32_t ld10683371;
    uint32_t ld10731_local_unwind372;
    uint32_t ld10705373;
    uint32_t ld10731_normal374;
    uint32_t ld10743375;
    uint32_t ld10799376;
    uint32_t call10810377;
    uint32_t call10820378;
    uint32_t call10830379;
    uint32_t ld10860380;
    uint32_t ld10871381;
    uint32_t ld10914382;
    uint32_t call10925383;
    uint32_t call10935384;
    uint32_t call10945385;
    uint32_t ld10975386;
    uint32_t ld10986387;
    uint32_t ld11005_normal388;
    uint32_t ld11059389;
    uint32_t call11070390;
    uint32_t call11080391;
    uint32_t call11090392;
    uint32_t ld11120393;
    uint32_t ld11131394;
    uint32_t ld11151_normal395;
    uint32_t ld11163396;
    uint32_t ld11206397;
    uint32_t call11217398;
    uint32_t call11227399;
    uint32_t call11237400;
    uint32_t ld11305401;
    uint32_t ld11316402;
    uint32_t ld11364403;
    uint32_t call11375404;
    uint32_t call11385405;
    uint32_t call11395406;
    uint32_t ld11463407;
    uint32_t ld11488408;
    uint32_t ld11550409;
    uint32_t call11561410;
    uint32_t call11571411;
    uint32_t call11581412;
    uint32_t ld11649413;
    uint32_t ld11660414;
    uint32_t ld11672415;
    uint32_t ld11685416;
    uint32_t ld11733417;
    uint32_t call11744418;
    uint32_t call11754419;
    uint32_t call11764420;
    uint32_t ld11832421;
    uint32_t ld11879_local_unwind422;
    uint32_t ld11853423;
    uint32_t ld11879_normal424;
    uint32_t ld11891425;
    uint32_t ld11947426;
    uint32_t call11958427;
    uint32_t call11968428;
    uint32_t call11978429;
    uint32_t ld12046430;
    uint32_t ld12057431;
    uint32_t ld12102432;
    uint32_t call12113433;
    uint32_t call12123434;
    uint32_t call12133435;
    uint32_t ld12201436;
    uint32_t ld12212437;
    uint32_t ld12236_normal438;
    uint32_t ld12289439;
    uint32_t call12300440;
    uint32_t call12310441;
    uint32_t call12320442;
    uint32_t ld12388443;
    uint32_t ld12399444;
    uint32_t ld12419_normal445;
    uint32_t ld12431446;
    uint32_t ld12474447;
    uint32_t call12485448;
    uint32_t call12495449;
    uint32_t call12505450;
    uint32_t ld12527451;
    uint32_t call1253516034452;
    uint32_t ld12547453;
    uint32_t ld12555454;
    uint32_t ld12567455;
    uint32_t ld12626456;
    uint32_t call12637457;
    uint32_t call12647458;
    uint32_t call12657459;
    uint32_t ld12683460;
    uint32_t ld12696461;
    uint32_t ld12704462;
    uint32_t call1271216035463;
    uint32_t ld12722464;
    uint32_t ld12730465;
    uint32_t ld12742466;
    uint32_t ld12802467;
    uint32_t call12813468;
    uint32_t call12823469;
    uint32_t call12833470;
    uint32_t ld12855471;
    uint32_t ld12867472;
    uint32_t ld12878473;
    uint32_t ld12890474;
    uint32_t ld12950475;
    uint32_t call12961476;
    uint32_t call12971477;
    uint32_t call12981478;
    uint32_t ld13007479;
    uint32_t call1301516036480;
    uint32_t ld13027481;
    uint32_t ld13035482;
    uint32_t ld13047483;
    uint32_t ld13076_normal484;
    uint32_t ld13084_normal485;
    uint32_t ld13096486;
    uint32_t call1310416037487;
    uint32_t ld13116488;
    uint32_t ld13124489;
    uint32_t ld13136490;
    uint32_t ld13196491;
    uint32_t call13207492;
    uint32_t call13217493;
    uint32_t call13227494;
    uint32_t ld13253495;
    uint32_t call1326116038496;
    uint32_t ld13273497;
    uint32_t ld13281498;
    uint32_t ld13293499;
    uint32_t ld13322_normal500;
    uint32_t ld13330_normal501;
    uint32_t ld13344502;
    uint32_t ld13404503;
    uint32_t call13415504;
    uint32_t call13425505;
    uint32_t call13435506;
    uint32_t ld13453507;
    uint32_t ld13475508;
    uint32_t ld13480509;
    uint32_t ld13485510;
    uint32_t ld13520512;
    uint32_t ld13576513;
    uint32_t call13587514;
    uint32_t call13597515;
    uint32_t call13607516;
    uint32_t ld13629517;
    uint32_t ld13666_normal518;
    uint32_t ld13724519;
    uint32_t call13735520;
    uint32_t call13745521;
    uint32_t call13755522;
    uint32_t call13766523;
    uint32_t call13777524;
    uint32_t ld13795525;
    uint32_t ld13817526;
    uint32_t ld13822527;
    uint32_t ld13827528;
    uint32_t ld13858530;
    uint32_t ld13881531;
    uint32_t ld13886532;
    uint32_t ld13891533;
    uint32_t ld13944535;
    uint32_t call13955536;
    uint32_t call13965537;
    uint32_t call13975538;
    uint32_t ld13993539;
    uint32_t ld14016540;
    uint32_t ld14021541;
    uint32_t ld14026542;
    uint32_t ld14072544;
    uint32_t call14083545;
    uint32_t call14093546;
    uint32_t call14103547;
    uint32_t call14114548;
    uint32_t call14125549;
    uint32_t call14151550;
    uint32_t and14168551;
    uint32_t call14188552;
    double call1421416043553;
    double x87_narrow554;
    uint64_t v555;
    double call1424316044556;
    double x87_narrow14252557;
    uint64_t v558;
    uint32_t ld14263559;
    uint32_t ld14300560;
    uint32_t call14311561;
    uint32_t call14321562;
    uint32_t ld14336563;
    uint32_t call14356564;
    uint32_t call14367565;
    uint32_t ld14385566;
    uint32_t ld14408_normal567;
    uint32_t ld14430_normal568;
    uint32_t ld14435_normal569;
    uint32_t ld14440_normal570;
    uint32_t ld14486572;
    uint32_t call14497573;
    uint32_t call14507574;
    uint32_t call14517575;
    uint32_t ld14535576;
    uint32_t ld14557577;
    uint32_t ld14562578;
    uint32_t ld14567579;
    uint32_t ld14597_normal581;
    uint32_t ld14619_normal582;
    uint32_t ld14624_normal583;
    uint32_t ld14629_normal584;
    uint32_t ld14675586;
    uint32_t call14686587;
    uint32_t call14696588;
    uint32_t call14706589;
    uint32_t ld14724590;
    uint32_t ld14743_normal591;
    uint32_t ld14755_normal592;
    uint32_t ld14759_normal593;
    uint32_t ld14765_normal594;
    uint32_t ld14769_normal595;
    uint32_t ld14776_normal596;
    uint32_t ld14786_normal597;
    uint32_t ld14823598;
    uint32_t call14834599;
    uint32_t call14844600;
    uint32_t call14854601;
    uint32_t ld14872602;
    uint32_t ld14884603;
    uint32_t ld14888604;
    uint32_t ld14894605;
    uint32_t ld14899606;
    uint32_t ld14906607;
    uint32_t ld14916608;
    uint32_t ld14941_normal609;
    uint32_t ld14953_normal610;
    uint32_t ld14957_normal611;
    uint32_t ld14963_normal612;
    uint32_t ld14968_normal613;
    uint32_t ld14975_normal614;
    uint32_t ld14984_normal615;
    uint32_t ld15021616;
    uint32_t call15032617;
    uint32_t call15042618;
    uint32_t call15052619;
    uint32_t ld15066620;
    uint32_t ld15070621;
    uint32_t ld15076622;
    uint32_t ld15081623;
    uint32_t ld15088624;
    uint32_t ld15147_normal625;
    uint32_t ld15159_normal626;
    uint32_t ld15163_normal627;
    uint32_t ld15169_normal628;
    uint32_t ld15173_normal629;
    uint32_t ld15180_normal630;
    uint32_t ld15124_normal_normal631;
    uint32_t ld15135_normal_normal632;
    uint32_t ld15215633;
    uint32_t call15226634;
    uint32_t call15236635;
    uint32_t call15246636;
    uint32_t ld15270637;
    uint32_t ld15275638;
    uint32_t ld15280639;
    uint32_t ld15345_normal641;
    uint32_t ld15367_normal642;
    uint32_t ld15372_normal643;
    uint32_t ld15377_normal644;
    uint32_t ld15322_normal_normal646;
    uint32_t ld15333_normal_normal647;
    uint32_t ld15423648;
    uint32_t call15434649;
    uint32_t call15444650;
    uint32_t call15452651;
    uint32_t call15459652;
    uint32_t call15468653;
    uint32_t ld13666655;
    uint32_t ld14435656;
    uint32_t ld14440657;
    uint32_t ld14624659;
    uint32_t ld14629660;
    uint32_t ld14759662;
    uint32_t ld14769663;
    uint32_t ld14957664;
    uint32_t ld14968665;
    uint32_t ld15163666;
    uint32_t ld15173667;
    uint32_t ld15372668;
    uint32_t ld15377669;
    _Alignas(16) struct {
        uint8_t gap0[36];
        uint32_t var_m14C;
        uint32_t var_m148;
        uint32_t var_m144;
        uint8_t gap30[32];
        uint32_t var_m120;
        uint32_t var_m11C;
        uint32_t var_m118;
        uint32_t var_m114;
        uint32_t var_m110;
        uint32_t var_m10C;
        uint32_t var_m108;
        uint32_t var_m104;
        uint32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        uint32_t var_mF4;
        uint8_t gap80[40];
        uint32_t var_mC8;
        uint32_t var_mC4;
        uint32_t var_mC0;
        uint32_t var_mBC;
        uint32_t var_mB8;
        uint32_t var_mB4;
        uint32_t var_mB0;
        uint32_t var_mAC;
        uint32_t var_mA8;
        uint8_t gapCC[40];
        uint32_t var_m7C;
        uint8_t gapF8[4];
        uint32_t var_m74;
        uint32_t var_m70;
        uint32_t var_m6C;
        uint32_t var_m68;
        uint32_t var_m64;
        uint8_t gap110[64];
        uint32_t var_m20;
        uint8_t gap154[20];
        uint32_t var_m8;
        uint8_t gap16C[84];
    } frame0;

    volatile unsigned char neverd_seh_normal;
    volatile unsigned char seh_inner_normal671;
    volatile unsigned char seh_inner_normal672;
    volatile unsigned char seh_inner_normal673;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    frame0.var_m8 = -2;
    ld453738 = 0;
    for (unsigned image_byte674 = 0; image_byte674 < 4; ++image_byte674)
        ((uint8_t*)&ld453738)[image_byte674] = ((volatile uint8_t*)(unk_400000 + 49600))[image_byte674];
    frame0.var_m20 = (ld453738 ^ (uint32_t)(uintptr_t)(((char*)&frame0 + 364)));
    goto L_bb_1;
L_bb_1:
    frame0.var_m74 = 1;
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB000U);
    call39 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB000U), 0);
    frame0.var_m70 = 0;
    frame0.var_m7C = 0;
    frame0.var_m7C += 4095;
    frame0.var_m6C = (uint32_t)(uintptr_t)(&frame0.var_m64);
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB01CU);
    call459640 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB01CU), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_2;
L_bb_2:
    neverd_seh_normal = 0;
    __try {
        frame0.var_mF4 = 1;
        ld461841 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld461841 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_3;
L_bb_3:
        frame0.var_mF4 = 0;
        neverd_seh_normal = 1;
        goto L_bb_4_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup895:
            goto seh_cleanup896;
seh_cleanup896:
            if (((unsigned)frame0.var_mF4 != 0)) {
                goto seh_cleanup897;
            } else {
                goto seh_cleanup899;
            }
seh_cleanup897:
            goto seh_cleanup898;
seh_cleanup898:
            goto seh_cleanup_done900;
seh_cleanup899:
            frame0.var_m64 += 1;
            goto seh_cleanup898;
seh_cleanup_done900:;
        }
    }
L_bb_4_normal:
    if (((unsigned)frame0.var_mF4 != 0)) {
        goto L_bb_7;
    } else {
        goto L_bb_5_normal;
    }
L_bb_5_normal:
    frame0.var_m64 += 1;
    goto L_bb_7;
L_bb_7:
    if (((unsigned)frame0.var_m64 == 2)) {
        goto L_bb_9;
    } else {
        goto L_bb_8;
    }
L_bb_8:
    ld466942 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld466942;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB02CU);
    call467943 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB02CU), ld466942);
    goto L_bb_10;
L_bb_9:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB040U);
    call468944 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB040U), 0);
    goto L_bb_10;
L_bb_10:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB04CU);
    call469945 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB04CU), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_11;
L_bb_11:
    __try {
        ld471746 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld471746 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_14;
    } __except ((int32_t)sub_4015E0_seh_filter_4200188((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_13;
    }
L_bb_13:
    frame0.var_m64 += 1;
    goto L_bb_14;
L_bb_14:
    if (((unsigned)frame0.var_m64 == 1)) {
        goto L_bb_16;
    } else {
        goto L_bb_15;
    }
L_bb_15:
    ld476047 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld476047;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB05CU);
    call477148 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB05CU), ld476047);
    goto L_bb_17;
L_bb_16:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB070U);
    call478149 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB070U), 0);
    goto L_bb_17;
L_bb_17:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB07CU);
    call479150 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB07CU), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_18;
L_bb_18:
    __try {
        ld480951 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld480951 - 1);
        *(uint32_t*)((char*)&frame0 + 52) = 0;
        *(uint32_t*)((char*)&frame0 + 48) = 0;
        frame0.var_m144 = 0;
        frame0.var_m148 = -1073741675;
        ld483152 = *((uint32_t volatile*)(&frame0.var_m144));
        ld483653 = *((uint32_t volatile*)(((char*)&frame0 + 48)));
        ld484154 = *((uint32_t volatile*)(((char*)&frame0 + 52)));
        RaiseException(-1073741675, ld483152, ld483653, (const uintptr_t *)(uintptr_t)(ld484154));
        goto L_bb_18_seh_cont;
L_bb_18_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_21;
    } __except ((int32_t)sub_4015E0_seh_filter_4200314((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_20;
    }
L_bb_20:
    frame0.var_m64 -= 1;
    goto L_bb_21;
L_bb_21:
    if (((unsigned)frame0.var_m64 == (unsigned)-1)) {
        goto L_bb_23;
    } else {
        goto L_bb_22;
    }
L_bb_22:
    ld489356 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld489356;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB08CU);
    call490457 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB08CU), ld489356);
    goto L_bb_24;
L_bb_23:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0A0U);
    call491458 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0A0U), 0);
    goto L_bb_24;
L_bb_24:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0ACU);
    call492459 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0ACU), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_25;
L_bb_25:
    __try {
        ld494260 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld494260 + 1);
        *(uint32_t*)((char*)&frame0 + 52) = 0;
        *(uint32_t*)((char*)&frame0 + 48) = 0;
        frame0.var_m144 = 0;
        frame0.var_m148 = -1073741675;
        ld496461 = *((uint32_t volatile*)(&frame0.var_m144));
        ld496962 = *((uint32_t volatile*)(((char*)&frame0 + 48)));
        ld497463 = *((uint32_t volatile*)(((char*)&frame0 + 52)));
        RaiseException(-1073741675, ld496461, ld496962, (const uintptr_t *)(uintptr_t)(ld497463));
        goto L_bb_25_seh_cont;
L_bb_25_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_28;
    } __except ((int32_t)sub_4015E0_seh_filter_4200440((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_27;
    }
L_bb_27:
    frame0.var_m64 += 1;
    goto L_bb_28;
L_bb_28:
    if (((unsigned)frame0.var_m64 == 2)) {
        goto L_bb_30;
    } else {
        goto L_bb_29;
    }
L_bb_29:
    ld502765 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld502765;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0BCU);
    call503866 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0BCU), ld502765);
    goto L_bb_31;
L_bb_30:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0D0U);
    call504867 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0D0U), 0);
    goto L_bb_31;
L_bb_31:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0DCU);
    call505868 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0DCU), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_32;
L_bb_32:
    __try {
        ld507669 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld507669 + 1);
        ld508870 = *((uint32_t volatile*)(&frame0.var_m6C));
        ld509271 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld508870))));
        ld509872 = *((uint32_t volatile*)(&frame0.var_m70));
        ld510373 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld509872))));
        ld511074 = *((uint32_t volatile*)(&frame0.var_m6C));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld511074)) = (ld509271 + ld510373);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_35;
    } __except ((int32_t)sub_4015E0_seh_filter_4200563((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_34;
    }
L_bb_34:
    frame0.var_m64 += 1;
    goto L_bb_35;
L_bb_35:
    if (((unsigned)frame0.var_m64 == 2)) {
        goto L_bb_37;
    } else {
        goto L_bb_36;
    }
L_bb_36:
    ld515175 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld515175;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0ECU);
    call516276 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0ECU), ld515175);
    goto L_bb_38;
L_bb_37:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB100U);
    call517277 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB100U), 0);
    goto L_bb_38;
L_bb_38:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB10CU);
    call518278 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB10CU), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_39;
L_bb_39:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_40;
L_bb_40:
        neverd_seh_normal = 0;
        __try {
            frame0.var_mC4 = 1;
            ld520479 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld520479 + 1);
            *(uint32_t*)((char*)&frame0 + 52) = 0;
            *(uint32_t*)((char*)&frame0 + 48) = 0;
            frame0.var_m144 = 0;
            frame0.var_m148 = -1073741675;
            ld522680 = *((uint32_t volatile*)(&frame0.var_m144));
            ld523181 = *((uint32_t volatile*)(((char*)&frame0 + 48)));
            ld523682 = *((uint32_t volatile*)(((char*)&frame0 + 52)));
            RaiseException(-1073741675, ld522680, ld523181, (const uintptr_t *)(uintptr_t)(ld523682));
            goto L_bb_40_seh_cont;
L_bb_40_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_41;
L_bb_41:
            frame0.var_mC4 = 0;
            neverd_seh_normal = 1;
            goto L_bb_42_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup903:
                goto seh_cleanup904;
seh_cleanup904:
                if (((unsigned)frame0.var_mC4 == 0)) {
                    goto seh_cleanup905;
                } else {
                    goto seh_cleanup907;
                }
seh_cleanup905:
                goto seh_cleanup906;
seh_cleanup906:
                goto seh_cleanup_done908;
seh_cleanup907:
                frame0.var_m64 += 1;
                goto seh_cleanup906;
seh_cleanup_done908:;
            }
        }
L_bb_42_normal:
        ld5270_normal84 = *((uint32_t volatile*)(&frame0.var_mC4));
        if (((unsigned)ld5270_normal84 == 0)) {
            goto L_bb_45;
        } else {
            goto L_bb_43_normal;
        }
L_bb_43_normal:
        ld5281_normal85 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld5281_normal85 + 1);
        goto L_bb_45;
L_bb_45:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_50;
    } __except ((int32_t)sub_4015E0_seh_filter_4200751((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_47;
    }
L_bb_47:
    if (((unsigned)frame0.var_m64 != 2)) {
        goto L_bb_50;
    } else {
        goto L_bb_48;
    }
L_bb_48:
    frame0.var_m64 += 1;
    goto L_bb_50;
L_bb_50:
    if (((unsigned)frame0.var_m64 == 3)) {
        goto L_bb_52;
    } else {
        goto L_bb_51;
    }
L_bb_51:
    ld533286 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld533286;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB11CU);
    call534387 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB11CU), ld533286);
    goto L_bb_53;
L_bb_52:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB130U);
    call535388 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB130U), 0);
    goto L_bb_53;
L_bb_53:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB13CU);
    call536389 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB13CU), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_54;
L_bb_54:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_55;
L_bb_55:
        neverd_seh_normal = 0;
        __try {
            frame0.var_mC8 = 1;
            ld538590 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld538590 + 1);
            ld539791 = *((uint32_t volatile*)(&frame0.var_m6C));
            ld540192 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld539791))));
            ld540793 = *((uint32_t volatile*)(&frame0.var_m70));
            ld541294 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld540793))));
            ld541995 = *((uint32_t volatile*)(&frame0.var_m6C));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld541995)) = (ld540192 + ld541294);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_56;
L_bb_56:
            frame0.var_mC8 = 0;
            neverd_seh_normal = 1;
            goto L_bb_57_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup911:
                goto seh_cleanup912;
seh_cleanup912:
                if (((unsigned)frame0.var_mC8 == 0)) {
                    goto seh_cleanup913;
                } else {
                    goto seh_cleanup915;
                }
seh_cleanup913:
                goto seh_cleanup914;
seh_cleanup914:
                goto seh_cleanup_done916;
seh_cleanup915:
                frame0.var_m64 += 1;
                goto seh_cleanup914;
seh_cleanup_done916:;
            }
        }
L_bb_57_normal:
        ld5447_normal96 = *((uint32_t volatile*)(&frame0.var_mC8));
        if (((unsigned)ld5447_normal96 == 0)) {
            goto L_bb_60;
        } else {
            goto L_bb_58_normal;
        }
L_bb_58_normal:
        ld5458_normal97 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld5458_normal97 + 1);
        goto L_bb_60;
L_bb_60:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_65;
    } __except ((int32_t)sub_4015E0_seh_filter_4200942((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_62;
    }
L_bb_62:
    if (((unsigned)frame0.var_m64 != 2)) {
        goto L_bb_65;
    } else {
        goto L_bb_63;
    }
L_bb_63:
    frame0.var_m64 += 1;
    goto L_bb_65;
L_bb_65:
    if (((unsigned)frame0.var_m64 == 3)) {
        goto L_bb_67;
    } else {
        goto L_bb_66;
    }
L_bb_66:
    ld550998 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld550998;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB14CU);
    call552099 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB14CU), ld550998);
    goto L_bb_68;
L_bb_67:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB160U);
    call5530100 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB160U), 0);
    goto L_bb_68;
L_bb_68:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB16CU);
    call5540101 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB16CU), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_69;
L_bb_69:
    __try {
        ld5558102 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld5558102 + 1);
        *(uint32_t*)((char*)&frame0 + 52) = -1073741819;
        sub_401030(-1073741819);
        goto L_bb_69_seh_cont;
L_bb_69_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_75;
    } __except ((int32_t)sub_4015E0_seh_filter_4201069((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_74;
    }
L_bb_74:
    frame0.var_m64 += 1;
    goto L_bb_75;
L_bb_75:
    if (((unsigned)frame0.var_m64 == 2)) {
        goto L_bb_77;
    } else {
        goto L_bb_76;
    }
L_bb_76:
    ld5648104 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld5648104;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB17CU);
    call5659105 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB17CU), ld5648104);
    goto L_bb_78;
L_bb_77:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB190U);
    call5669106 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB190U), 0);
    goto L_bb_78;
L_bb_78:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB19CU);
    call5679107 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB19CU), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_79;
L_bb_79:
    __try {
        ld5697108 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld5697108 + 1);
        *(uint32_t*)((char*)&frame0 + 52) = 0;
        ld5711109 = *((uint32_t volatile*)(&frame0.var_m70));
        *(uint32_t*)((char*)&frame0 + 48) = ld5711109;
        ld5722110 = *((uint32_t volatile*)(&frame0.var_m6C));
        frame0.var_m144 = ld5722110;
        sub_401050(ld5722110, ld5711109, 0);
        goto L_bb_79_seh_cont;
L_bb_79_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_85;
    } __except ((int32_t)sub_4015E0_seh_filter_4201236((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_84;
    }
L_bb_84:
    frame0.var_m64 += 1;
    goto L_bb_85;
L_bb_85:
    if (((unsigned)frame0.var_m64 == 2)) {
        goto L_bb_87;
    } else {
        goto L_bb_86;
    }
L_bb_86:
    ld5815112 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld5815112;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1ACU);
    call5826113 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1ACU), ld5815112);
    goto L_bb_88;
L_bb_87:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1C0U);
    call5836114 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1C0U), 0);
    goto L_bb_88;
L_bb_88:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1CCU);
    call5846115 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1CCU), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_89;
L_bb_89:
    __try {
        *(uint32_t*)((char*)&frame0 + 52) = (uint32_t)(uintptr_t)(&frame0.var_m64);
        *(uint32_t*)((char*)&frame0 + 48) = -1073741819;
        sub_401090(-1073741819, (uint32_t)(uintptr_t)(&frame0.var_m64));
        goto L_bb_89_seh_cont;
L_bb_89_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_95;
    } __except ((int32_t)sub_4015E0_seh_filter_4201393((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_94;
    }
L_bb_94:
    frame0.var_m64 -= 1;
    goto L_bb_95;
L_bb_95:
    if (((unsigned)frame0.var_m64 == 0x62)) {
        goto L_bb_97;
    } else {
        goto L_bb_96;
    }
L_bb_96:
    ld5953117 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld5953117;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1DCU);
    call5964118 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1DCU), ld5953117);
    goto L_bb_98;
L_bb_97:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1F0U);
    call5974119 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1F0U), 0);
    goto L_bb_98;
L_bb_98:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1FCU);
    call5984120 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1FCU), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_99;
L_bb_99:
    __try {
        *(uint32_t*)((char*)&frame0 + 52) = (uint32_t)(uintptr_t)(&frame0.var_m64);
        ld6009121 = *((uint32_t volatile*)(&frame0.var_m70));
        *(uint32_t*)((char*)&frame0 + 48) = ld6009121;
        ld6020122 = *((uint32_t volatile*)(&frame0.var_m6C));
        frame0.var_m144 = ld6020122;
        sub_401120(ld6020122, ld6009121, (uint32_t)(uintptr_t)(&frame0.var_m64));
        goto L_bb_99_seh_cont;
L_bb_99_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_105;
    } __except ((int32_t)sub_4015E0_seh_filter_4201562((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_104;
    }
L_bb_104:
    frame0.var_m64 -= 1;
    goto L_bb_105;
L_bb_105:
    if (((unsigned)frame0.var_m64 == 0x62)) {
        goto L_bb_107;
    } else {
        goto L_bb_106;
    }
L_bb_106:
    ld6116124 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld6116124;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB20CU);
    call6127125 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB20CU), ld6116124);
    goto L_bb_108;
L_bb_107:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB220U);
    call6137126 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB220U), 0);
    goto L_bb_108;
L_bb_108:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB22CU);
    call6147127 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB22CU), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_109;
L_bb_109:
    __try {
        *(uint32_t*)((char*)&frame0 + 52) = -1073741819;
        sub_401030(-1073741819);
        goto L_bb_109_seh_cont;
L_bb_109_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_125;
    } __except ((int32_t)sub_4015E0_seh_filter_4201727((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_114;
    }
L_bb_114:
    frame0.var_m64 += 1;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_115;
L_bb_115:
    __try {
        *(uint32_t*)((char*)&frame0 + 52) = 0;
        sub_401030(0);
        goto L_bb_115_seh_cont;
L_bb_115_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_125;
    } __except ((int32_t)sub_4015E0_seh_filter_4201821((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_120;
    }
L_bb_120:
    if (((unsigned)frame0.var_m64 == 1)) {
        goto L_bb_122;
    } else {
        goto L_bb_121;
    }
L_bb_121:
    ld6301130 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld6301130;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB23CU);
    call6312131 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB23CU), ld6301130);
    goto L_bb_123;
L_bb_122:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB250U);
    call6322132 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB250U), 0);
    goto L_bb_123;
L_bb_123:
    frame0.var_m64 += 1;
    goto L_bb_125;
L_bb_125:
    if (((unsigned)frame0.var_m64 == 2)) {
        goto L_bb_127;
    } else {
        goto L_bb_126;
    }
L_bb_126:
    ld6358133 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld6358133;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB260U);
    call6369134 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB260U), ld6358133);
    goto L_bb_128;
L_bb_127:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB274U);
    call6379135 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB274U), 0);
    goto L_bb_128;
L_bb_128:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB280U);
    call6389136 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB280U), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_129;
L_bb_129:
    __try {
        *(uint32_t*)((char*)&frame0 + 52) = 0;
        ld6409137 = *((uint32_t volatile*)(&frame0.var_m70));
        *(uint32_t*)((char*)&frame0 + 48) = ld6409137;
        ld6420138 = *((uint32_t volatile*)(&frame0.var_m6C));
        frame0.var_m144 = ld6420138;
        sub_401050(ld6420138, ld6409137, 0);
        goto L_bb_129_seh_cont;
L_bb_129_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_145;
    } __except ((int32_t)sub_4015E0_seh_filter_4202033((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_134;
    }
L_bb_134:
    frame0.var_m64 += 1;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_135;
L_bb_135:
    __try {
        *(uint32_t*)((char*)&frame0 + 52) = 0;
        sub_401030(0);
        goto L_bb_135_seh_cont;
L_bb_135_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_145;
    } __except ((int32_t)sub_4015E0_seh_filter_4202127((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_140;
    }
L_bb_140:
    if (((unsigned)frame0.var_m64 == 1)) {
        goto L_bb_142;
    } else {
        goto L_bb_141;
    }
L_bb_141:
    ld6571141 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld6571141;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB290U);
    call6582142 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB290U), ld6571141);
    goto L_bb_143;
L_bb_142:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2A4U);
    call6592143 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2A4U), 0);
    goto L_bb_143;
L_bb_143:
    frame0.var_m64 += 1;
    goto L_bb_145;
L_bb_145:
    if (((unsigned)frame0.var_m64 == 2)) {
        goto L_bb_147;
    } else {
        goto L_bb_146;
    }
L_bb_146:
    ld6628144 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld6628144;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2B4U);
    call6639145 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2B4U), ld6628144);
    goto L_bb_148;
L_bb_147:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2C8U);
    call6649146 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2C8U), 0);
    goto L_bb_148;
L_bb_148:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2D4U);
    call6659147 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2D4U), 0);
    frame0.var_m64 = 0;
    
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
        __try {
            *(uint32_t*)((char*)&frame0 + 52) = -1073741819;
            sub_401030(-1073741819);
            goto L_bb_150_seh_cont;
L_bb_150_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_157;
        } __except ((int32_t)sub_4015E0_seh_filter_4202339((void *)GetExceptionInformation(), &frame0)) {
            goto L_bb_155;
        }
L_bb_155:
        ld6733149 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld6733149 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_159_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 1;
        }
    }
L_bb_159_local_unwind:
    frame0.var_m64 += 1;
    goto L_bb_160;
L_bb_157:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_159_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 1;
        }
    }
L_bb_159_normal:
    frame0.var_m64 += 1;
    goto L_bb_160;
L_bb_160:
    if (((unsigned)frame0.var_m64 == 2)) {
        goto L_bb_162;
    } else {
        goto L_bb_161;
    }
L_bb_161:
    ld6787150 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld6787150;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2E4U);
    call6798151 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2E4U), ld6787150);
    goto L_bb_163;
L_bb_162:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2F8U);
    call6808152 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2F8U), 0);
    goto L_bb_163;
L_bb_163:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB304U);
    call6818153 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB304U), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_164;
L_bb_164:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_165;
L_bb_165:
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_169;
        #endif
        __try {
            ld6836154 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld6836154 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_168_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup920:
                goto seh_cleanup921;
seh_cleanup921:
                frame0.var_m64 += 1;
                EBP_51_0156 = (uint32_t)(uintptr_t)(((char*)&frame0 + 364));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_169;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_168_normal:
        neverd_seh_normal = 0;
        ld6855_normal155 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld6855_normal155 + 1);
        EBP_51_0156 = (uint32_t)(uintptr_t)(((char*)&frame0 + 364));
        goto L_bb_169;
L_bb_169:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_174_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 1;
        }
    }
L_bb_174_local_unwind:
    frame0.var_m64 += 1;
    goto L_bb_170;
L_bb_170:
    add6879157 = ((((EBP_51_0156 + -308) - 4) - 4) - 4) + 0xC;
    goto L_bb_175;
L_bb_175:
    ld6898158 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0156 + -96))));
    if (((unsigned)ld6898158 == 3)) {
        goto L_bb_177;
    } else {
        goto L_bb_176;
    }
L_bb_176:
    ld6909159 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0156 + -96))));
    sub6910160 = add6879157 - 4;
    *(uint32_t *)((void*)sub6910160) = ld6909159;
    *(uint32_t *)((void*)(sub6910160 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB314U);
    call6920161 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB314U), ld6909159);
    goto L_bb_178;
L_bb_177:
    *(uint32_t *)((void*)(add6879157 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB328U);
    call6930162 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB328U), 0);
    goto L_bb_178;
L_bb_178:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB334U);
    call6940163 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB334U), 0);
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0156 + -96)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_179;
L_bb_179:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_180;
L_bb_180:
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_181;
L_bb_181:
            __try {
                ld6958164 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_51_0156 + -96)))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_51_0156 + -96))) = (ld6958164 + 1);
                *(uint32_t*)((char*)&frame0 + 52) = -1073741675;
                sub_401030(-1073741675);
                goto L_bb_181_seh_cont;
L_bb_181_seh_cont:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                neverd_seh_normal = 1;
                goto L_bb_185;
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                goto L_bb_183;
            }
L_bb_183:
            ld6983166 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld6983166 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_187_local_unwind;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 1;
            }
        }
L_bb_187_local_unwind:
        neverd_seh_normal = 0;
        ld7017_local_unwind167 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld7017_local_unwind167 + 1);
        goto L_bb_188;
L_bb_185:
        neverd_seh_normal = 0;
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_187_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 1;
            }
        }
L_bb_187_normal:
        neverd_seh_normal = 0;
        ld7017_normal168 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld7017_normal168 + 1);
        goto L_bb_188;
L_bb_188:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_190_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 1;
        }
    }
L_bb_190_normal:
    frame0.var_m64 += 1;
    goto L_bb_191;
L_bb_191:
    if (((unsigned)frame0.var_m64 == 4)) {
        goto L_bb_193;
    } else {
        goto L_bb_192;
    }
L_bb_192:
    ld7061169 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld7061169;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB344U);
    call7072170 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB344U), ld7061169);
    goto L_bb_194;
L_bb_193:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB358U);
    call7082171 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB358U), 0);
    goto L_bb_194;
L_bb_194:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB364U);
    call7092172 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB364U), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_195;
L_bb_195:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_196;
L_bb_196:
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_200;
        #endif
        __try {
            ld7110173 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld7110173 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_199_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup927:
                goto seh_cleanup928;
seh_cleanup928:
                frame0.var_m64 += 1;
                EBP_57_0175 = (uint32_t)(uintptr_t)(((char*)&frame0 + 364));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_200;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_199_normal:
        neverd_seh_normal = 0;
        ld7129_normal174 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld7129_normal174 + 1);
        EBP_57_0175 = (uint32_t)(uintptr_t)(((char*)&frame0 + 364));
        goto L_bb_200;
L_bb_200:
        add7137176 = EBP_57_0175 + -308;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_201;
L_bb_201:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_203_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 1;
        }
    }
L_bb_203_normal:
    frame0.var_m64 += 1;
    goto L_bb_204;
L_bb_204:
    ld7163177 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))));
    if (((unsigned)ld7163177 == 3)) {
        goto L_bb_206;
    } else {
        goto L_bb_205;
    }
L_bb_205:
    ld7174178 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))));
    sub7176179 = add7137176 - 4;
    *(uint32_t *)((void*)sub7176179) = ld7174178;
    *(uint32_t *)((void*)(sub7176179 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB374U);
    call7186180 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB374U), ld7174178);
    goto L_bb_207;
L_bb_206:
    *(uint32_t *)((void*)(add7137176 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB388U);
    call7196181 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB388U), 0);
    goto L_bb_207;
L_bb_207:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB394U);
    call7206182 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB394U), 0);
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_208;
L_bb_208:
    neverd_seh_normal = 0;
    __try {
        ld7224183 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))) = (ld7224183 + 1);
        add7232184 = EBP_57_0175 + -96;
        *(uint32_t*)((char*)&frame0 + 52) = add7232184;
        *(uint32_t*)((char*)&frame0 + 48) = -1073741819;
        sub_401280(-1073741819, add7232184);
        goto L_bb_208_seh_cont;
L_bb_208_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_210_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 1;
        }
    }
L_bb_210_normal:
    frame0.var_m64 += 1;
    goto L_bb_211;
L_bb_211:
    ld7278186 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))));
    if (((unsigned)ld7278186 == 4)) {
        goto L_bb_213;
    } else {
        goto L_bb_212;
    }
L_bb_212:
    ld7289187 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))));
    *(uint32_t *)((char*)&frame0 + 52) = ld7289187;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3A4U);
    call7300188 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3A4U), ld7289187);
    goto L_bb_214;
L_bb_213:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3B8U);
    call7310189 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3B8U), 0);
    goto L_bb_214;
L_bb_214:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3C4U);
    call7320190 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3C4U), 0);
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_215;
L_bb_215:
    neverd_seh_normal = 0;
    __try {
        ld7338191 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))) = (ld7338191 + 1);
        add7346192 = EBP_57_0175 + -96;
        *(uint32_t*)((char*)&frame0 + 52) = add7346192;
        sub_4014E0(add7346192);
        goto L_bb_215_seh_cont;
L_bb_215_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_217_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 1;
        }
    }
L_bb_217_normal:
    frame0.var_m64 += 1;
    goto L_bb_218;
L_bb_218:
    ld7389194 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))));
    if (((unsigned)ld7389194 == 5)) {
        goto L_bb_220;
    } else {
        goto L_bb_219;
    }
L_bb_219:
    ld7400195 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))));
    *(uint32_t *)((char*)&frame0 + 52) = ld7400195;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3D4U);
    call7411196 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3D4U), ld7400195);
    goto L_bb_221;
L_bb_220:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3E8U);
    call7421197 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3E8U), 0);
    goto L_bb_221;
L_bb_221:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3F4U);
    call7431198 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3F4U), 0);
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96)))) = 0;
    add7445199 = EBP_57_0175 + -92;
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC1C0U);
    ld7454200 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -4))));
    *(uint32_t *)((char*)&frame0 + 48) = ld7454200;
    frame0.var_m144 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m148 = 3;
    frame0.var_m14C = add7445199;
    call7474201 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add7445199), 3, (uint32_t)(void*)_seh_longjmp_unwind4, ld7454200, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC1C0U));
    goto L_bb_222;
L_bb_222:
    if (((unsigned)call7474201 != 0)) {
        goto L_bb_224;
    } else {
        goto L_bb_223;
    }
L_bb_223:
    ld7490202 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96)))) = (ld7490202 + 1);
    *(uint32_t *)((char*)&frame0 + 52) = 1;
    add7500203 = EBP_57_0175 + -92;
    *(uint32_t *)((char*)&frame0 + 48) = add7500203;
    _longjmpex((int32_t *)(uintptr_t)(add7500203), 1);
    __builtin_unreachable();
L_bb_224:
    ld7516204 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96)))) = (ld7516204 + 1);
    ld7528205 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))));
    if (((unsigned)ld7528205 == 2)) {
        goto L_bb_226;
    } else {
        goto L_bb_225;
    }
L_bb_225:
    ld7539206 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))));
    *(uint32_t *)((char*)&frame0 + 52) = ld7539206;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB404U);
    call7551207 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB404U), ld7539206);
    goto L_bb_227;
L_bb_226:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB418U);
    call7561208 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB418U), 0);
    goto L_bb_227;
L_bb_227:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB424U);
    call7571209 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB424U), 0);
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96)))) = 0;
    add7585210 = EBP_57_0175 + -92;
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC1C0U);
    ld7594211 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -4))));
    *(uint32_t *)((char*)&frame0 + 48) = ld7594211;
    frame0.var_m144 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m148 = 3;
    frame0.var_m14C = add7585210;
    call7614212 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add7585210), 3, (uint32_t)(void*)_seh_longjmp_unwind4, ld7594211, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC1C0U));
    goto L_bb_228;
L_bb_228:
    if (((unsigned)call7614212 != 0)) {
        goto L_bb_235;
    } else {
        goto L_bb_229;
    }
L_bb_229:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_230;
L_bb_230:
    neverd_seh_normal = 0;
    __try {
        ld7630213 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))) = (ld7630213 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_233_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 1;
            *(uint32_t *)((char*)&frame0 + 52) = 1;
            *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(uintptr_t)(((char*)&frame0 + 272));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 272)), 1);
            __builtin_unreachable();
        }
    }
L_bb_233_normal:
    frame0.var_m64 += 1;
    *(uint32_t *)((char*)&frame0 + 52) = 1;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(uintptr_t)(((char*)&frame0 + 272));
    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 272)), 1);
    __builtin_unreachable();
L_bb_235:
    ld7678214 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96)))) = (ld7678214 + 1);
    goto L_bb_236;
L_bb_236:
    ld7690215 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))));
    if (((unsigned)ld7690215 == 3)) {
        goto L_bb_238;
    } else {
        goto L_bb_237;
    }
L_bb_237:
    ld7701216 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))));
    *(uint32_t *)((char*)&frame0 + 52) = ld7701216;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB434U);
    call7712217 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB434U), ld7701216);
    goto L_bb_239;
L_bb_238:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB448U);
    call7722218 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB448U), 0);
    goto L_bb_239;
L_bb_239:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB454U);
    call7732219 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB454U), 0);
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_240;
L_bb_240:
    neverd_seh_normal = 0;
    __try {
        add7746220 = EBP_57_0175 + -92;
        *(uint32_t*)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC1C0U);
        ld7755221 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -4)))));
        *(uint32_t*)((char*)&frame0 + 48) = ld7755221;
        frame0.var_m144 = (uint32_t)(void*)_seh_longjmp_unwind4;
        frame0.var_m148 = 3;
        frame0.var_m14C = add7746220;
        call777516024222 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add7746220), 3, (uint32_t)(void*)_seh_longjmp_unwind4, ld7755221, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC1C0U));
        goto L_bb_241;
L_bb_241:
        if (((unsigned)call777516024222 != 0)) {
            goto L_bb_243;
        } else {
            goto L_bb_242;
        }
L_bb_242:
        ld7791223 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))) = (ld7791223 + 1);
        goto L_bb_244;
L_bb_243:
        ld7803224 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))) = (ld7803224 + 1);
        goto L_bb_244;
L_bb_244:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_246_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup936:
            goto seh_cleanup937;
seh_cleanup937:
            frame0.var_m64 += 1;
            if (((unsigned)frame0.var_m64 != 2)) {
                goto seh_cleanup938;
            } else {
                goto seh_cleanup939;
            }
seh_cleanup938:
            goto seh_cleanup_done940;
seh_cleanup939:
            frame0.var_m64 += 1;
            *(uint32_t *)((char*)&frame0 + 52) = 1;
            *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(uintptr_t)(((char*)&frame0 + 272));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 272)), 1);
            __builtin_unreachable();
seh_cleanup_done940:;
        }
    }
L_bb_246_normal:
    frame0.var_m64 += 1;
    if (((unsigned)frame0.var_m64 != 2)) {
        goto L_bb_249;
    } else {
        goto L_bb_247_normal;
    }
L_bb_247_normal:
    frame0.var_m64 += 1;
    *(uint32_t *)((char*)&frame0 + 52) = 1;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(uintptr_t)(((char*)&frame0 + 272));
    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 272)), 1);
    __builtin_unreachable();
L_bb_249:
    ld7869225 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))));
    if (((unsigned)ld7869225 == 5)) {
        goto L_bb_251;
    } else {
        goto L_bb_250;
    }
L_bb_250:
    ld7880226 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))));
    *(uint32_t *)((char*)&frame0 + 52) = ld7880226;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB464U);
    call7891227 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB464U), ld7880226);
    goto L_bb_252;
L_bb_251:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB478U);
    call7901228 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB478U), 0);
    goto L_bb_252;
L_bb_252:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB484U);
    call7911229 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB484U), 0);
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96)))) = 0;
    add7925230 = EBP_57_0175 + -92;
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC1C0U);
    ld7934231 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -4))));
    *(uint32_t *)((char*)&frame0 + 48) = ld7934231;
    frame0.var_m144 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m148 = 3;
    frame0.var_m14C = add7925230;
    call7954232 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)((void*)add7925230), 3, (uint32_t)(void*)_seh_longjmp_unwind4, ld7934231, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC1C0U));
    goto L_bb_253;
L_bb_253:
    if (((unsigned)call7954232 != 0)) {
        goto L_bb_264;
    } else {
        goto L_bb_254;
    }
L_bb_254:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_255;
L_bb_255:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_256;
L_bb_256:
        neverd_seh_normal = 0;
        __try {
            ld7970233 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96)))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))) = (ld7970233 + 1);
            *(uint32_t*)((char*)&frame0 + 52) = 0;
            *(uint32_t*)((char*)&frame0 + 48) = 0;
            frame0.var_m144 = 0;
            frame0.var_m148 = -1073741675;
            ld7992234 = *((uint32_t volatile*)(&frame0.var_m144));
            ld7997235 = *((uint32_t volatile*)(((char*)&frame0 + 48)));
            ld8002236 = *((uint32_t volatile*)(((char*)&frame0 + 52)));
            RaiseException(-1073741675, ld7992234, ld7997235, (const uintptr_t *)(uintptr_t)(ld8002236));
            goto L_bb_256_seh_cont;
L_bb_256_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_259_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 1;
                *(uint32_t *)((char*)&frame0 + 52) = 1;
                *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(uintptr_t)(((char*)&frame0 + 272));
                _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 272)), 1);
                __builtin_unreachable();
            }
        }
L_bb_259_normal:
        ld8032_normal238 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld8032_normal238 + 1);
        *(uint32_t*)((char*)&frame0 + 52) = 1;
        *(uint32_t*)((char*)&frame0 + 48) = (uint32_t)(uintptr_t)(((char*)&frame0 + 272));
        _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 272)), 1);
        __builtin_unreachable();
L_bb_259_normal_seh_cont:
        __builtin_unreachable();
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_263;
    }
L_bb_263:
    frame0.var_m64 += 1;
    goto L_bb_265;
L_bb_264:
    ld8069239 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0175 + -96)))) = (ld8069239 + 1);
    goto L_bb_265;
L_bb_265:
    if (((unsigned)frame0.var_m64 == 3)) {
        goto L_bb_267;
    } else {
        goto L_bb_266;
    }
L_bb_266:
    ld8093240 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld8093240;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB494U);
    call8104241 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB494U), ld8093240);
    goto L_bb_268;
L_bb_267:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4A8U);
    call8114242 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4A8U), 0);
    goto L_bb_268;
L_bb_268:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4B4U);
    call8124243 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4B4U), 0);
    frame0.var_m64 = 0;
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC1C0U);
    ld8147244 = frame0.var_m8;
    *(uint32_t *)((char*)&frame0 + 48) = ld8147244;
    frame0.var_m144 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m148 = 3;
    frame0.var_m14C = (uint32_t)(uintptr_t)(((char*)&frame0 + 272));
    call8168245 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 272)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, ld8147244, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC1C0U));
    goto L_bb_269;
L_bb_269:
    if (((unsigned)call8168245 != 0)) {
        goto L_bb_289;
    } else {
        goto L_bb_270;
    }
L_bb_270:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_271;
L_bb_271:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_272;
L_bb_272:
        neverd_seh_normal = 0;
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_273;
L_bb_273:
            __try {
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                goto L_bb_274;
L_bb_274:
                __try {
                    ld8184246 = *((uint32_t volatile*)(&frame0.var_m64));
                    frame0.var_m64 = (ld8184246 + 1);
                    *(uint32_t*)((char*)&frame0 + 52) = 0;
                    *(uint32_t*)((char*)&frame0 + 48) = 0;
                    frame0.var_m144 = 0;
                    frame0.var_m148 = -1073741675;
                    ld8206247 = *((uint32_t volatile*)(&frame0.var_m144));
                    ld8211248 = *((uint32_t volatile*)(((char*)&frame0 + 48)));
                    ld8216249 = *((uint32_t volatile*)(((char*)&frame0 + 52)));
                    RaiseException(-1073741675, ld8206247, ld8211248, (const uintptr_t *)(uintptr_t)(ld8216249));
                    goto L_bb_274_seh_cont;
L_bb_274_seh_cont:
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    neverd_seh_normal = 1;
                    goto L_bb_276_normal;
                } __finally {
                    if (!neverd_seh_normal) {
                        frame0.var_m64 += 1;
                    }
                }
L_bb_276_normal:
                neverd_seh_normal = 0;
                ld8246_normal251 = *((uint32_t volatile*)(&frame0.var_m64));
                frame0.var_m64 = (ld8246_normal251 + 1);
                goto L_bb_277;
L_bb_277:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                neverd_seh_normal = 1;
                goto L_bb_280_normal;
            } __finally {
                if (!neverd_seh_normal) {
                    frame0.var_m64 += 1;
                    *(uint32_t *)((char*)&frame0 + 52) = 1;
                    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(uintptr_t)(((char*)&frame0 + 272));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 272)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_280_normal:
            neverd_seh_normal = 0;
            ld8266_normal252 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld8266_normal252 + 1);
            *(uint32_t*)((char*)&frame0 + 52) = 1;
            *(uint32_t*)((char*)&frame0 + 48) = (uint32_t)(uintptr_t)(((char*)&frame0 + 272));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 272)), 1);
            __builtin_unreachable();
L_bb_280_normal_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 1;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_288;
    }
L_bb_288:
    frame0.var_m64 += 1;
    goto L_bb_290;
L_bb_289:
    frame0.var_m64 += 1;
    goto L_bb_290;
L_bb_290:
    if (((unsigned)frame0.var_m64 == 5)) {
        goto L_bb_292;
    } else {
        goto L_bb_291;
    }
L_bb_291:
    ld8340253 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld8340253;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4C4U);
    call8351254 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4C4U), ld8340253);
    goto L_bb_293;
L_bb_292:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4D8U);
    call8361255 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4D8U), 0);
    goto L_bb_293;
L_bb_293:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4E4U);
    call8371256 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4E4U), 0);
    frame0.var_m64 = 0;
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC1C0U);
    ld8394257 = frame0.var_m8;
    *(uint32_t *)((char*)&frame0 + 48) = ld8394257;
    frame0.var_m144 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m148 = 3;
    frame0.var_m14C = (uint32_t)(uintptr_t)(((char*)&frame0 + 272));
    call8414258 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 272)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, ld8394257, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC1C0U));
    goto L_bb_294;
L_bb_294:
    if (((unsigned)call8414258 != 0)) {
        goto L_bb_307;
    } else {
        goto L_bb_295;
    }
L_bb_295:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_296;
L_bb_296:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_297;
L_bb_297:
        neverd_seh_normal = 0;
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_298;
L_bb_298:
            __try {
                ld8430259 = *((uint32_t volatile*)(&frame0.var_m64));
                frame0.var_m64 = (ld8430259 + 1);
                *(uint32_t*)((char*)&frame0 + 52) = (uint32_t)(uintptr_t)(&frame0.var_m64);
                *(uint32_t*)((char*)&frame0 + 48) = (uint32_t)(uintptr_t)(((char*)&frame0 + 272));
                sub_4011C0((uint32_t)(uintptr_t)(((char*)&frame0 + 272)), (uint32_t)(uintptr_t)(&frame0.var_m64));
                goto L_bb_298_seh_cont;
L_bb_298_seh_cont:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                neverd_seh_normal = 1;
                goto L_bb_300_normal;
            } __finally {
                if (!neverd_seh_normal) {
                    frame0.var_m64 += 1;
                }
            }
L_bb_300_normal:
            neverd_seh_normal = 0;
            ld8480_normal261 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld8480_normal261 + 1);
            goto L_bb_301;
L_bb_301:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_303_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 1;
            }
        }
L_bb_303_normal:
        ld8500_normal262 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld8500_normal262 + 1);
        goto L_bb_304;
L_bb_304:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_308;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_306;
    }
L_bb_306:
    frame0.var_m64 += 1;
    goto L_bb_308;
L_bb_307:
    frame0.var_m64 += 1;
    goto L_bb_308;
L_bb_308:
    if (((unsigned)frame0.var_m64 == 7)) {
        goto L_bb_310;
    } else {
        goto L_bb_309;
    }
L_bb_309:
    ld8548263 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld8548263;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4F4U);
    call8559264 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4F4U), ld8548263);
    goto L_bb_311;
L_bb_310:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB508U);
    call8569265 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB508U), 0);
    goto L_bb_311;
L_bb_311:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB514U);
    call8579266 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB514U), 0);
    frame0.var_m64 = 0;
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC1C0U);
    ld8602267 = frame0.var_m8;
    *(uint32_t *)((char*)&frame0 + 48) = ld8602267;
    frame0.var_m144 = (uint32_t)(void*)_seh_longjmp_unwind4;
    frame0.var_m148 = 3;
    frame0.var_m14C = (uint32_t)(uintptr_t)(((char*)&frame0 + 272));
    call8622268 = __neverd_eh4_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 272)), 3, (uint32_t)(void*)_seh_longjmp_unwind4, ld8602267, (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC1C0U));
    goto L_bb_312;
L_bb_312:
    if (((unsigned)call8622268 != 0)) {
        goto L_bb_332;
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
L_bb_314:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_315;
L_bb_315:
        neverd_seh_normal = 0;
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_316;
L_bb_316:
            __try {
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                goto L_bb_317;
L_bb_317:
                __try {
                    ld8638269 = *((uint32_t volatile*)(&frame0.var_m64));
                    frame0.var_m64 = (ld8638269 + 1);
                    *(uint32_t*)((char*)&frame0 + 52) = (uint32_t)(uintptr_t)(&frame0.var_m64);
                    *(uint32_t*)((char*)&frame0 + 48) = (uint32_t)(uintptr_t)(((char*)&frame0 + 272));
                    sub_4011C0((uint32_t)(uintptr_t)(((char*)&frame0 + 272)), (uint32_t)(uintptr_t)(&frame0.var_m64));
                    goto L_bb_317_seh_cont;
L_bb_317_seh_cont:
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    neverd_seh_normal = 1;
                    goto L_bb_319_normal;
                } __finally {
                    if (!neverd_seh_normal) {
                        frame0.var_m64 += 1;
                    }
                }
L_bb_319_normal:
                neverd_seh_normal = 0;
                ld8688_normal271 = *((uint32_t volatile*)(&frame0.var_m64));
                frame0.var_m64 = (ld8688_normal271 + 1);
                goto L_bb_320;
L_bb_320:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                neverd_seh_normal = 1;
                goto L_bb_323_normal;
            } __finally {
                if (!neverd_seh_normal) {
                    frame0.var_m64 += 1;
                    *(uint32_t *)((char*)&frame0 + 52) = 1;
                    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(uintptr_t)(((char*)&frame0 + 272));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 272)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_323_normal:
            neverd_seh_normal = 0;
            ld8708_normal272 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld8708_normal272 + 1);
            *(uint32_t*)((char*)&frame0 + 52) = 1;
            *(uint32_t*)((char*)&frame0 + 48) = (uint32_t)(uintptr_t)(((char*)&frame0 + 272));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 272)), 1);
            __builtin_unreachable();
L_bb_323_normal_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 1;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_331;
    }
L_bb_331:
    frame0.var_m64 += 1;
    goto L_bb_333;
L_bb_332:
    frame0.var_m64 += 1;
    goto L_bb_333;
L_bb_333:
    if (((unsigned)frame0.var_m64 == 8)) {
        goto L_bb_335;
    } else {
        goto L_bb_334;
    }
L_bb_334:
    ld8783273 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld8783273;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB524U);
    call8794274 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB524U), ld8783273);
    goto L_bb_336;
L_bb_335:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB538U);
    call8804275 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB538U), 0);
    goto L_bb_336;
L_bb_336:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB544U);
    call8814276 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB544U), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_337;
L_bb_337:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_338;
L_bb_338:
        __try {
            ld8832277 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld8832277 + 1);
            *(uint32_t*)((char*)&frame0 + 52) = (uint32_t)(uintptr_t)(&frame0.var_m64);
            sub_401430((uint32_t)(uintptr_t)(&frame0.var_m64));
            goto L_bb_338_seh_cont;
L_bb_338_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_341;
        } __except ((int32_t)sub_4015E0_seh_filter_4204801((void *)GetExceptionInformation(), &frame0)) {
            goto L_bb_340;
        }
L_bb_340:
        ld8897279 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld8897279 + 2);
        goto L_bb_341;
L_bb_341:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_344;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_343;
    }
L_bb_343:
    frame0.var_m64 += 3;
    goto L_bb_344;
L_bb_344:
    if (((unsigned)frame0.var_m64 == 0x37)) {
        goto L_bb_346;
    } else {
        goto L_bb_345;
    }
L_bb_345:
    ld8934280 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld8934280;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB554U);
    call8945281 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB554U), ld8934280);
    goto L_bb_347;
L_bb_346:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB568U);
    call8955282 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB568U), 0);
    goto L_bb_347;
L_bb_347:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB574U);
    call8965283 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB574U), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_348;
L_bb_348:
    __try {
        ld8983284 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld8983284 + 1);
        *(uint32_t*)((char*)&frame0 + 52) = (uint32_t)(uintptr_t)(&frame0.var_m64);
        *(uint32_t*)((char*)&frame0 + 48) = 0x10000;
        frame0.var_m144 = 0x7FFF0000;
        sub_401000(0x7FFF0000, 0x10000, (uint32_t)(uintptr_t)(&frame0.var_m64));
        goto L_bb_348_seh_cont;
L_bb_348_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_354;
    } __except ((int32_t)sub_4015E0_seh_filter_4204979((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_353;
    }
L_bb_353:
    frame0.var_m64 += 1;
    goto L_bb_354;
L_bb_354:
    if (((unsigned)frame0.var_m64 == 2)) {
        goto L_bb_356;
    } else {
        goto L_bb_355;
    }
L_bb_355:
    ld9087286 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld9087286;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB584U);
    call9098287 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB584U), ld9087286);
    goto L_bb_357;
L_bb_356:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB598U);
    call9108288 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB598U), 0);
    goto L_bb_357;
L_bb_357:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5A4U);
    call9118289 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5A4U), 0);
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5B4U);
    call9129290 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5B4U), 0);
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5C0U);
    call9140291 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5C0U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 0;
    goto L_bb_359;
L_bb_358:
    frame0.var_m68 += 1;
    goto L_bb_359;
L_bb_359:
    if ((10 <= (unsigned)frame0.var_m68)) {
        goto L_bb_367;
    } else {
        goto L_bb_360;
    }
L_bb_360:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_361;
L_bb_361:
    __try {
        ld9180292 = *((uint32_t volatile*)(&frame0.var_m68));
        if (((unsigned)((ld9180292 & 1)) != 0)) {
            goto L_bb_363;
        } else {
            goto L_bb_362;
        }
L_bb_362:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_358;
L_bb_363:
        ld9188293 = *((uint32_t volatile*)(&frame0.var_m64));
        add9189294 = ld9188293 + 1;
        frame0.var_m64 = add9189294;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_366;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_365;
    }
L_bb_365:
    frame0.var_m64 += 40;
    goto L_bb_366;
L_bb_366:
    frame0.var_m64 += 2;
    goto L_bb_358;
L_bb_367:
    if (((unsigned)frame0.var_m64 == 0xF)) {
        goto L_bb_369;
    } else {
        goto L_bb_368;
    }
L_bb_368:
    ld9235295 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld9235295;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5D0U);
    call9246296 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5D0U), ld9235295);
    goto L_bb_370;
L_bb_369:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5E4U);
    call9256297 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5E4U), 0);
    goto L_bb_370;
L_bb_370:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5F0U);
    call9266298 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5F0U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 0;
    goto L_bb_372;
L_bb_371:
    frame0.var_m68 += 1;
    goto L_bb_372;
L_bb_372:
    if ((10 <= (unsigned)frame0.var_m68)) {
        goto L_bb_381;
    } else {
        goto L_bb_373;
    }
L_bb_373:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_374;
L_bb_374:
    neverd_seh_normal = 0;
    __try {
        ld9307299 = *((uint32_t volatile*)(&frame0.var_m68));
        if (((unsigned)((ld9307299 & 1)) != 0)) {
            neverd_seh_normal = 1;
            goto L_bb_377;
        } else {
            goto L_bb_375;
        }
L_bb_375:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_379_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 2;
        }
    }
L_bb_379_local_unwind:
    frame0.var_m64 += 2;
    goto L_bb_371;
L_bb_377:
    neverd_seh_normal = 0;
    __try {
        ld9330300 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld9330300 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_379_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 2;
        }
    }
L_bb_379_normal:
    frame0.var_m64 += 2;
    goto L_bb_380;
L_bb_380:
    frame0.var_m64 += 3;
    goto L_bb_371;
L_bb_381:
    if (((unsigned)frame0.var_m64 == 0x28)) {
        goto L_bb_383;
    } else {
        goto L_bb_382;
    }
L_bb_382:
    ld9390301 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld9390301;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB600U);
    call9402302 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB600U), ld9390301);
    goto L_bb_384;
L_bb_383:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB614U);
    call9412303 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB614U), 0);
    goto L_bb_384;
L_bb_384:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB620U);
    call9422304 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB620U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 0;
    goto L_bb_386;
L_bb_385:
    frame0.var_m68 += 1;
    goto L_bb_386;
L_bb_386:
    if ((10 <= (unsigned)frame0.var_m68)) {
        goto L_bb_398;
    } else {
        goto L_bb_387;
    }
L_bb_387:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_388;
L_bb_388:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_389;
L_bb_389:
        __try {
            ld9463305 = *((uint32_t volatile*)(&frame0.var_m68));
            if (((unsigned)((ld9463305 & 1)) != 0)) {
                goto L_bb_391;
            } else {
                goto L_bb_390;
            }
L_bb_390:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_385;
L_bb_391:
            ld9472306 = *((uint32_t volatile*)(&frame0.var_m64));
            add9473307 = ld9472306 + 1;
            frame0.var_m64 = add9473307;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_394;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_393;
        }
L_bb_393:
        ld9484308 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld9484308 + 10);
        goto L_bb_394;
L_bb_394:
        ld9497309 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld9497309 + 2);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_397;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_396;
    }
L_bb_396:
    add9510310 = frame0.var_m64 + 0x14;
    frame0.var_m64 += 20;
    goto L_bb_397;
L_bb_397:
    frame0.var_m64 += 3;
    goto L_bb_385;
L_bb_398:
    if (((unsigned)frame0.var_m64 == 0x1E)) {
        goto L_bb_400;
    } else {
        goto L_bb_399;
    }
L_bb_399:
    ld9544311 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld9544311;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB630U);
    call9555312 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB630U), ld9544311);
    goto L_bb_401;
L_bb_400:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB644U);
    call9565313 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB644U), 0);
    goto L_bb_401;
L_bb_401:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB650U);
    call9575314 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB650U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 0;
    goto L_bb_403;
L_bb_402:
    frame0.var_m68 += 1;
    goto L_bb_403;
L_bb_403:
    if ((10 <= (unsigned)frame0.var_m68)) {
        goto L_bb_416;
    } else {
        goto L_bb_404;
    }
L_bb_404:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_405;
L_bb_405:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_406;
L_bb_406:
        __try {
            ld9616315 = *((uint32_t volatile*)(&frame0.var_m68));
            if (((unsigned)((ld9616315 & 1)) != 0)) {
                neverd_seh_normal = 1;
                goto L_bb_409;
            } else {
                goto L_bb_407;
            }
L_bb_407:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_411_local_unwind;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 2;
            }
        }
L_bb_411_local_unwind:
        neverd_seh_normal = 0;
        ld9658_local_unwind316 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld9658_local_unwind316 + 2);
        neverd_seh_normal = 1;
        goto L_bb_414_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 4;
        }
    }
L_bb_414_local_unwind:
    frame0.var_m64 += 4;
    goto L_bb_402;
L_bb_409:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld9639317 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld9639317 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_411_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 2;
            }
        }
L_bb_411_normal:
        neverd_seh_normal = 0;
        ld9658_normal318 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld9658_normal318 + 2);
        goto L_bb_412;
L_bb_412:
        ld9671319 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld9671319 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_414_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 4;
        }
    }
L_bb_414_normal:
    frame0.var_m64 += 4;
    goto L_bb_415;
L_bb_415:
    frame0.var_m64 += 5;
    goto L_bb_402;
L_bb_416:
    if (((unsigned)frame0.var_m64 == 0x69)) {
        goto L_bb_418;
    } else {
        goto L_bb_417;
    }
L_bb_417:
    ld9729320 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld9729320;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB660U);
    call9741321 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB660U), ld9729320);
    goto L_bb_419;
L_bb_418:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB674U);
    call9751322 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB674U), 0);
    goto L_bb_419;
L_bb_419:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB680U);
    call9761323 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB680U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 0;
    goto L_bb_421;
L_bb_420:
    ld9780324 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_102_0327 + -100))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_102_0327 + -100)))) = (ld9780324 + 1);
    goto L_bb_421;
L_bb_421:
    if ((10 <= (unsigned)frame0.var_m68)) {
        goto L_bb_431;
    } else {
        goto L_bb_422;
    }
L_bb_422:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_423;
L_bb_423:
    neverd_seh_normal = 0;
    #if defined(__clang__) && defined(_MSC_VER)
    {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_420;
    #endif
    __try {
        ld9801325 = *((uint32_t volatile*)(&frame0.var_m68));
        if (((unsigned)((ld9801325 & 1)) != 0)) {
            goto L_bb_425;
        } else {
            goto L_bb_424;
        }
L_bb_424:
        ld9810326 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld9810326 + 1);
        goto L_bb_425;
L_bb_425:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_428_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup960:
            goto seh_cleanup961;
seh_cleanup961:
            frame0.var_m64 += 2;
            EBP_102_0327 = (uint32_t)(uintptr_t)(((char*)&frame0 + 364));
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_420;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_428_normal:
    frame0.var_m64 += 2;
    EBP_102_0327 = (uint32_t)(uintptr_t)(((char*)&frame0 + 364));
    goto L_bb_420;
L_bb_431:
    if (((unsigned)frame0.var_m64 == 0x19)) {
        goto L_bb_433;
    } else {
        goto L_bb_432;
    }
L_bb_432:
    ld9857328 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld9857328;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB690U);
    call9868329 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB690U), ld9857328);
    goto L_bb_434;
L_bb_433:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6A4U);
    call9878330 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6A4U), 0);
    goto L_bb_434;
L_bb_434:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6B0U);
    call9888331 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6B0U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 0;
    goto L_bb_436;
L_bb_435:
    ld9907332 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_104_0336 + -100))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_104_0336 + -100)))) = (ld9907332 + 1);
    goto L_bb_436;
L_bb_436:
    if ((10 <= (unsigned)frame0.var_m68)) {
        goto L_bb_452;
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
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_445;
        #endif
        __try {
            ld9928333 = *((uint32_t volatile*)(&frame0.var_m68));
            if (((unsigned)((ld9928333 & 1)) != 0)) {
                goto L_bb_441;
            } else {
                goto L_bb_440;
            }
L_bb_440:
            ld9937334 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld9937334 + 1);
            goto L_bb_441;
L_bb_441:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_444_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup964:
                goto seh_cleanup965;
seh_cleanup965:
                frame0.var_m64 += 2;
                EBP_104_0336 = (uint32_t)(uintptr_t)(((char*)&frame0 + 364));
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_445;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_444_normal:
        neverd_seh_normal = 0;
        ld9961_normal335 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld9961_normal335 + 2);
        EBP_104_0336 = (uint32_t)(uintptr_t)(((char*)&frame0 + 364));
        goto L_bb_445;
L_bb_445:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_450_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 5;
        }
    }
L_bb_450_local_unwind:
    frame0.var_m64 += 5;
    goto L_bb_435;
L_bb_452:
    if (((unsigned)frame0.var_m64 == 0x4B)) {
        goto L_bb_454;
    } else {
        goto L_bb_453;
    }
L_bb_453:
    ld10009337 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld10009337;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6C0U);
    call10020338 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6C0U), ld10009337);
    goto L_bb_455;
L_bb_454:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6D4U);
    call10030339 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6D4U), 0);
    goto L_bb_455;
L_bb_455:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6E0U);
    call10040340 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6E0U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 0;
    goto L_bb_457;
L_bb_456:
    ld10059341 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_108_0346 + -100))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_108_0346 + -100)))) = (ld10059341 + 1);
    goto L_bb_457;
L_bb_457:
    if ((10 <= (unsigned)frame0.var_m68)) {
        goto L_bb_471;
    } else {
        goto L_bb_458;
    }
L_bb_458:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_459;
L_bb_459:
    neverd_seh_normal = 0;
    #if defined(__clang__) && defined(_MSC_VER)
    {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_456;
    #endif
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_460;
L_bb_460:
        __try {
            ld10080342 = *((uint32_t volatile*)(&frame0.var_m68));
            if (((unsigned)((ld10080342 & 1)) != 0)) {
                goto L_bb_462;
            } else {
                goto L_bb_461;
            }
L_bb_461:
            ld10089343 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld10089343 + 1);
            goto L_bb_462;
L_bb_462:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_464_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 2;
            }
        }
L_bb_464_normal:
        neverd_seh_normal = 0;
        ld10113_normal344 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld10113_normal344 + 2);
        goto L_bb_465;
L_bb_465:
        ld10125345 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld10125345 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_468_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup970:
            goto seh_cleanup971;
seh_cleanup971:
            frame0.var_m64 += 5;
            EBP_108_0346 = (uint32_t)(uintptr_t)(((char*)&frame0 + 364));
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_456;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_468_normal:
    frame0.var_m64 += 5;
    EBP_108_0346 = (uint32_t)(uintptr_t)(((char*)&frame0 + 364));
    goto L_bb_456;
L_bb_471:
    if (((unsigned)frame0.var_m64 == 0x73)) {
        goto L_bb_473;
    } else {
        goto L_bb_472;
    }
L_bb_472:
    ld10168347 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld10168347;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6F0U);
    call10179348 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6F0U), ld10168347);
    goto L_bb_474;
L_bb_473:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB704U);
    call10189349 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB704U), 0);
    goto L_bb_474;
L_bb_474:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB710U);
    call10199350 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB710U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 0;
    goto L_bb_476;
L_bb_475:
    frame0.var_m68 += 1;
    goto L_bb_476;
L_bb_476:
    if ((10 <= (unsigned)frame0.var_m68)) {
        goto L_bb_484;
    } else {
        goto L_bb_477;
    }
L_bb_477:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_478;
L_bb_478:
    __try {
        ld10239351 = *((uint32_t volatile*)(&frame0.var_m68));
        if (((unsigned)((ld10239351 & 1)) == 0)) {
            goto L_bb_480;
        } else {
            goto L_bb_479;
        }
L_bb_479:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_484;
L_bb_480:
        ld10250352 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld10250352 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_483;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_482;
    }
L_bb_482:
    frame0.var_m64 += 40;
    goto L_bb_483;
L_bb_483:
    frame0.var_m64 += 2;
    goto L_bb_475;
L_bb_484:
    if (((unsigned)frame0.var_m64 == 3)) {
        goto L_bb_486;
    } else {
        goto L_bb_485;
    }
L_bb_485:
    ld10298353 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld10298353;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB720U);
    call10309354 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB720U), ld10298353);
    goto L_bb_487;
L_bb_486:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB734U);
    call10319355 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB734U), 0);
    goto L_bb_487;
L_bb_487:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB740U);
    call10329356 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB740U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 0;
    goto L_bb_489;
L_bb_488:
    frame0.var_m68 += 1;
    goto L_bb_489;
L_bb_489:
    if ((10 <= (unsigned)frame0.var_m68)) {
        goto L_bb_498;
    } else {
        goto L_bb_490;
    }
L_bb_490:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_491;
L_bb_491:
    neverd_seh_normal = 0;
    __try {
        ld10371357 = *((uint32_t volatile*)(&frame0.var_m68));
        if (((unsigned)((ld10371357 & 1)) == 0)) {
            neverd_seh_normal = 1;
            goto L_bb_494;
        } else {
            goto L_bb_492;
        }
L_bb_492:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_496_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 2;
        }
    }
L_bb_496_local_unwind:
    frame0.var_m64 += 2;
    goto L_bb_498;
L_bb_494:
    neverd_seh_normal = 0;
    __try {
        ld10393358 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld10393358 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_496_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 2;
        }
    }
L_bb_496_normal:
    frame0.var_m64 += 2;
    goto L_bb_497;
L_bb_497:
    frame0.var_m64 += 3;
    goto L_bb_488;
L_bb_498:
    if (((unsigned)frame0.var_m64 == 8)) {
        goto L_bb_500;
    } else {
        goto L_bb_499;
    }
L_bb_499:
    ld10455359 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld10455359;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB750U);
    call10466360 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB750U), ld10455359);
    goto L_bb_501;
L_bb_500:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB764U);
    call10476361 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB764U), 0);
    goto L_bb_501;
L_bb_501:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB770U);
    call10486362 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB770U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 0;
    goto L_bb_503;
L_bb_502:
    frame0.var_m68 += 1;
    goto L_bb_503;
L_bb_503:
    if ((10 <= (unsigned)frame0.var_m68)) {
        goto L_bb_515;
    } else {
        goto L_bb_504;
    }
L_bb_504:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_505;
L_bb_505:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_506;
L_bb_506:
        __try {
            ld10526363 = *((uint32_t volatile*)(&frame0.var_m68));
            if (((unsigned)((ld10526363 & 1)) == 0)) {
                goto L_bb_508;
            } else {
                goto L_bb_507;
            }
L_bb_507:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_515;
L_bb_508:
            ld10537364 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld10537364 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_511;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_510;
        }
L_bb_510:
        ld10549365 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld10549365 + 10);
        goto L_bb_511;
L_bb_511:
        ld10562366 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld10562366 + 2);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_514;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_513;
    }
L_bb_513:
    frame0.var_m64 += 20;
    goto L_bb_514;
L_bb_514:
    frame0.var_m64 += 3;
    goto L_bb_502;
L_bb_515:
    if (((unsigned)frame0.var_m64 == 6)) {
        goto L_bb_517;
    } else {
        goto L_bb_516;
    }
L_bb_516:
    ld10610367 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld10610367;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB780U);
    call10621368 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB780U), ld10610367);
    goto L_bb_518;
L_bb_517:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB794U);
    call10631369 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB794U), 0);
    goto L_bb_518;
L_bb_518:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7A0U);
    call10641370 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7A0U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 0;
    goto L_bb_520;
L_bb_519:
    frame0.var_m68 += 1;
    goto L_bb_520;
L_bb_520:
    if ((10 <= (unsigned)frame0.var_m68)) {
        goto L_bb_533;
    } else {
        goto L_bb_521;
    }
L_bb_521:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_522;
L_bb_522:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_523;
L_bb_523:
        __try {
            ld10683371 = *((uint32_t volatile*)(&frame0.var_m68));
            if (((unsigned)((ld10683371 & 1)) == 0)) {
                neverd_seh_normal = 1;
                goto L_bb_526;
            } else {
                goto L_bb_524;
            }
L_bb_524:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_528_local_unwind;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 2;
            }
        }
L_bb_528_local_unwind:
        neverd_seh_normal = 0;
        ld10731_local_unwind372 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld10731_local_unwind372 + 2);
        neverd_seh_normal = 1;
        goto L_bb_531_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 4;
        }
    }
L_bb_531_local_unwind:
    frame0.var_m64 += 4;
    goto L_bb_533;
L_bb_526:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld10705373 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld10705373 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_528_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 2;
            }
        }
L_bb_528_normal:
        neverd_seh_normal = 0;
        ld10731_normal374 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld10731_normal374 + 2);
        goto L_bb_529;
L_bb_529:
        ld10743375 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld10743375 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_531_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 4;
        }
    }
L_bb_531_normal:
    frame0.var_m64 += 4;
    goto L_bb_532;
L_bb_532:
    frame0.var_m64 += 5;
    goto L_bb_519;
L_bb_533:
    if (((unsigned)frame0.var_m64 == 0x15)) {
        goto L_bb_535;
    } else {
        goto L_bb_534;
    }
L_bb_534:
    ld10799376 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld10799376;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7B0U);
    call10810377 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7B0U), ld10799376);
    goto L_bb_536;
L_bb_535:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7C4U);
    call10820378 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7C4U), 0);
    goto L_bb_536;
L_bb_536:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7D0U);
    call10830379 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7D0U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 0;
    goto L_bb_538;
L_bb_538:
    if ((10 <= (unsigned)frame0.var_m68)) {
        goto L_bb_548;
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
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_548;
    #endif
    __try {
        ld10860380 = *((uint32_t volatile*)(&frame0.var_m68));
        if (((unsigned)((ld10860380 & 1)) == 0)) {
            goto L_bb_542;
        } else {
            goto L_bb_541;
        }
L_bb_541:
        ld10871381 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld10871381 + 1);
        goto L_bb_542;
L_bb_542:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_545_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup977:
            goto seh_cleanup978;
seh_cleanup978:
            frame0.var_m64 += 2;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_548;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_545_normal:
    frame0.var_m64 += 2;
    goto L_bb_548;
L_bb_548:
    if (((unsigned)frame0.var_m64 == 2)) {
        goto L_bb_550;
    } else {
        goto L_bb_549;
    }
L_bb_549:
    ld10914382 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld10914382;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7E0U);
    call10925383 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7E0U), ld10914382);
    goto L_bb_551;
L_bb_550:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7F4U);
    call10935384 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7F4U), 0);
    goto L_bb_551;
L_bb_551:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB800U);
    call10945385 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB800U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 0;
    goto L_bb_553;
L_bb_553:
    if ((10 <= (unsigned)frame0.var_m68)) {
        goto L_bb_569;
    } else {
        goto L_bb_554;
    }
L_bb_554:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_555;
L_bb_555:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_556;
L_bb_556:
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_562;
        #endif
        __try {
            ld10975386 = *((uint32_t volatile*)(&frame0.var_m68));
            if (((unsigned)((ld10975386 & 1)) == 0)) {
                goto L_bb_558;
            } else {
                goto L_bb_557;
            }
L_bb_557:
            ld10986387 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld10986387 + 1);
            goto L_bb_558;
L_bb_558:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_561_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup981:
                goto seh_cleanup982;
seh_cleanup982:
                frame0.var_m64 += 2;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_562;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_561_normal:
        neverd_seh_normal = 0;
        ld11005_normal388 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld11005_normal388 + 2);
        goto L_bb_562;
L_bb_562:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_567_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 5;
        }
    }
L_bb_567_local_unwind:
    frame0.var_m64 += 5;
    goto L_bb_569;
L_bb_569:
    if (((unsigned)frame0.var_m64 == 7)) {
        goto L_bb_571;
    } else {
        goto L_bb_570;
    }
L_bb_570:
    ld11059389 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld11059389;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB810U);
    call11070390 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB810U), ld11059389);
    goto L_bb_572;
L_bb_571:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB824U);
    call11080391 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB824U), 0);
    goto L_bb_572;
L_bb_572:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB830U);
    call11090392 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB830U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 0;
    goto L_bb_574;
L_bb_574:
    if ((10 <= (unsigned)frame0.var_m68)) {
        goto L_bb_588;
    } else {
        goto L_bb_575;
    }
L_bb_575:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_576;
L_bb_576:
    neverd_seh_normal = 0;
    #if defined(__clang__) && defined(_MSC_VER)
    {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_588;
    #endif
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_577;
L_bb_577:
        __try {
            ld11120393 = *((uint32_t volatile*)(&frame0.var_m68));
            if (((unsigned)((ld11120393 & 1)) == 0)) {
                goto L_bb_579;
            } else {
                goto L_bb_578;
            }
L_bb_578:
            ld11131394 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld11131394 + 1);
            goto L_bb_579;
L_bb_579:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_581_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 2;
            }
        }
L_bb_581_normal:
        neverd_seh_normal = 0;
        ld11151_normal395 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld11151_normal395 + 2);
        goto L_bb_582;
L_bb_582:
        ld11163396 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld11163396 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_585_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup987:
            goto seh_cleanup988;
seh_cleanup988:
            frame0.var_m64 += 5;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_588;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_585_normal:
    frame0.var_m64 += 5;
    goto L_bb_588;
L_bb_588:
    if (((unsigned)frame0.var_m64 == 0xB)) {
        goto L_bb_590;
    } else {
        goto L_bb_589;
    }
L_bb_589:
    ld11206397 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld11206397;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB840U);
    call11217398 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB840U), ld11206397);
    goto L_bb_591;
L_bb_590:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB854U);
    call11227399 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB854U), 0);
    goto L_bb_591;
L_bb_591:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB860U);
    call11237400 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB860U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 1;
    frame0.var_mA8 = frame0.var_m74;
    if (((unsigned)frame0.var_mA8 == 0)) {
        goto L_bb_593;
    } else {
        goto L_bb_592;
    }
L_bb_592:
    if (((unsigned)frame0.var_mA8 == 1)) {
        goto L_bb_594;
    } else {
        goto L_bb_601;
    }
L_bb_593:
    frame0.var_m64 += 100;
    goto L_bb_601;
L_bb_594:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_595;
L_bb_595:
    __try {
        ld11305401 = *((uint32_t volatile*)(&frame0.var_m68));
        if (((unsigned)((ld11305401 & 1)) == 0)) {
            goto L_bb_597;
        } else {
            goto L_bb_596;
        }
L_bb_596:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_601;
L_bb_597:
        ld11316402 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld11316402 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_600;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_599;
    }
L_bb_599:
    frame0.var_m64 += 40;
    goto L_bb_600;
L_bb_600:
    frame0.var_m64 += 2;
    goto L_bb_601;
L_bb_601:
    if (((unsigned)frame0.var_m64 == 0)) {
        goto L_bb_603;
    } else {
        goto L_bb_602;
    }
L_bb_602:
    ld11364403 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld11364403;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB870U);
    call11375404 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB870U), ld11364403);
    goto L_bb_604;
L_bb_603:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB884U);
    call11385405 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB884U), 0);
    goto L_bb_604;
L_bb_604:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB890U);
    call11395406 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB890U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 1;
    frame0.var_mAC = frame0.var_m74;
    if (((unsigned)frame0.var_mAC == 0)) {
        goto L_bb_606;
    } else {
        goto L_bb_605;
    }
L_bb_605:
    if (((unsigned)frame0.var_mAC == 1)) {
        goto L_bb_607;
    } else {
        goto L_bb_615;
    }
L_bb_606:
    frame0.var_m64 += 100;
    goto L_bb_615;
L_bb_607:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_608;
L_bb_608:
    neverd_seh_normal = 0;
    __try {
        ld11463407 = *((uint32_t volatile*)(&frame0.var_m68));
        if (((unsigned)((ld11463407 & 1)) == 0)) {
            neverd_seh_normal = 1;
            goto L_bb_611;
        } else {
            goto L_bb_609;
        }
L_bb_609:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_613_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 2;
        }
    }
L_bb_613_local_unwind:
    frame0.var_m64 += 2;
    goto L_bb_615;
L_bb_611:
    neverd_seh_normal = 0;
    __try {
        ld11488408 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld11488408 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_613_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 2;
        }
    }
L_bb_613_normal:
    frame0.var_m64 += 2;
    goto L_bb_614;
L_bb_614:
    frame0.var_m64 += 3;
    goto L_bb_615;
L_bb_615:
    if (((unsigned)frame0.var_m64 == 2)) {
        goto L_bb_617;
    } else {
        goto L_bb_616;
    }
L_bb_616:
    ld11550409 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld11550409;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8A0U);
    call11561410 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8A0U), ld11550409);
    goto L_bb_618;
L_bb_617:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8B4U);
    call11571411 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8B4U), 0);
    goto L_bb_618;
L_bb_618:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8C0U);
    call11581412 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8C0U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 1;
    frame0.var_mB0 = frame0.var_m74;
    if (((unsigned)frame0.var_mB0 == 0)) {
        goto L_bb_620;
    } else {
        goto L_bb_619;
    }
L_bb_619:
    if (((unsigned)frame0.var_mB0 == 1)) {
        goto L_bb_621;
    } else {
        goto L_bb_632;
    }
L_bb_620:
    frame0.var_m64 += 100;
    goto L_bb_632;
L_bb_621:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_622;
L_bb_622:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_623;
L_bb_623:
        __try {
            ld11649413 = *((uint32_t volatile*)(&frame0.var_m68));
            if (((unsigned)((ld11649413 & 1)) == 0)) {
                goto L_bb_625;
            } else {
                goto L_bb_624;
            }
L_bb_624:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_632;
L_bb_625:
            ld11660414 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld11660414 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_628;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_627;
        }
L_bb_627:
        ld11672415 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld11672415 + 10);
        goto L_bb_628;
L_bb_628:
        ld11685416 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld11685416 + 2);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_631;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_630;
    }
L_bb_630:
    frame0.var_m64 += 20;
    goto L_bb_631;
L_bb_631:
    frame0.var_m64 += 3;
    goto L_bb_632;
L_bb_632:
    if (((unsigned)frame0.var_m64 == 0)) {
        goto L_bb_634;
    } else {
        goto L_bb_633;
    }
L_bb_633:
    ld11733417 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld11733417;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8D0U);
    call11744418 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8D0U), ld11733417);
    goto L_bb_635;
L_bb_634:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8E4U);
    call11754419 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8E4U), 0);
    goto L_bb_635;
L_bb_635:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8F0U);
    call11764420 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8F0U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 1;
    frame0.var_mB4 = frame0.var_m74;
    if (((unsigned)frame0.var_mB4 == 0)) {
        goto L_bb_637;
    } else {
        goto L_bb_636;
    }
L_bb_636:
    if (((unsigned)frame0.var_mB4 == 1)) {
        goto L_bb_638;
    } else {
        goto L_bb_650;
    }
L_bb_637:
    frame0.var_m64 += 100;
    goto L_bb_650;
L_bb_638:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_639;
L_bb_639:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_640;
L_bb_640:
        __try {
            ld11832421 = *((uint32_t volatile*)(&frame0.var_m68));
            if (((unsigned)((ld11832421 & 1)) == 0)) {
                neverd_seh_normal = 1;
                goto L_bb_643;
            } else {
                goto L_bb_641;
            }
L_bb_641:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_645_local_unwind;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 2;
            }
        }
L_bb_645_local_unwind:
        neverd_seh_normal = 0;
        ld11879_local_unwind422 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld11879_local_unwind422 + 2);
        neverd_seh_normal = 1;
        goto L_bb_648_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 4;
        }
    }
L_bb_648_local_unwind:
    frame0.var_m64 += 4;
    goto L_bb_650;
L_bb_643:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld11853423 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld11853423 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_645_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 2;
            }
        }
L_bb_645_normal:
        neverd_seh_normal = 0;
        ld11879_normal424 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld11879_normal424 + 2);
        goto L_bb_646;
L_bb_646:
        ld11891425 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld11891425 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_648_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 4;
        }
    }
L_bb_648_normal:
    frame0.var_m64 += 4;
    goto L_bb_649;
L_bb_649:
    frame0.var_m64 += 5;
    goto L_bb_650;
L_bb_650:
    if (((unsigned)frame0.var_m64 == 6)) {
        goto L_bb_652;
    } else {
        goto L_bb_651;
    }
L_bb_651:
    ld11947426 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld11947426;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB900U);
    call11958427 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB900U), ld11947426);
    goto L_bb_653;
L_bb_652:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB914U);
    call11968428 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB914U), 0);
    goto L_bb_653;
L_bb_653:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB920U);
    call11978429 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB920U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 1;
    frame0.var_mB8 = frame0.var_m74;
    if (((unsigned)frame0.var_mB8 == 0)) {
        goto L_bb_655;
    } else {
        goto L_bb_654;
    }
L_bb_654:
    if (((unsigned)frame0.var_mB8 == 1)) {
        goto L_bb_656;
    } else {
        goto L_bb_665;
    }
L_bb_655:
    frame0.var_m64 += 100;
    goto L_bb_665;
L_bb_656:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_657;
L_bb_657:
    neverd_seh_normal = 0;
    #if defined(__clang__) && defined(_MSC_VER)
    {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_665;
    #endif
    __try {
        ld12046430 = *((uint32_t volatile*)(&frame0.var_m68));
        if (((unsigned)((ld12046430 & 1)) == 0)) {
            goto L_bb_659;
        } else {
            goto L_bb_658;
        }
L_bb_658:
        ld12057431 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld12057431 + 1);
        goto L_bb_659;
L_bb_659:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_662_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup994:
            goto seh_cleanup995;
seh_cleanup995:
            frame0.var_m64 += 2;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_665;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_662_normal:
    frame0.var_m64 += 2;
    goto L_bb_665;
L_bb_665:
    if (((unsigned)frame0.var_m64 == 3)) {
        goto L_bb_667;
    } else {
        goto L_bb_666;
    }
L_bb_666:
    ld12102432 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld12102432;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB930U);
    call12113433 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB930U), ld12102432);
    goto L_bb_668;
L_bb_667:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB944U);
    call12123434 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB944U), 0);
    goto L_bb_668;
L_bb_668:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB950U);
    call12133435 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB950U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 1;
    frame0.var_mBC = frame0.var_m74;
    if (((unsigned)frame0.var_mBC == 0)) {
        goto L_bb_670;
    } else {
        goto L_bb_669;
    }
L_bb_669:
    if (((unsigned)frame0.var_mBC == 1)) {
        goto L_bb_671;
    } else {
        goto L_bb_686;
    }
L_bb_670:
    frame0.var_m64 += 100;
    goto L_bb_686;
L_bb_671:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_672;
L_bb_672:
    neverd_seh_normal = 0;
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_673;
L_bb_673:
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_679;
        #endif
        __try {
            ld12201436 = *((uint32_t volatile*)(&frame0.var_m68));
            if (((unsigned)((ld12201436 & 1)) == 0)) {
                goto L_bb_675;
            } else {
                goto L_bb_674;
            }
L_bb_674:
            ld12212437 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld12212437 + 1);
            goto L_bb_675;
L_bb_675:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_678_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup998:
                goto seh_cleanup999;
seh_cleanup999:
                frame0.var_m64 += 2;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_679;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_678_normal:
        neverd_seh_normal = 0;
        ld12236_normal438 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld12236_normal438 + 2);
        goto L_bb_679;
L_bb_679:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_684_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m64 += 5;
        }
    }
L_bb_684_local_unwind:
    frame0.var_m64 += 5;
    goto L_bb_686;
L_bb_686:
    if (((unsigned)frame0.var_m64 == 8)) {
        goto L_bb_688;
    } else {
        goto L_bb_687;
    }
L_bb_687:
    ld12289439 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld12289439;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB960U);
    call12300440 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB960U), ld12289439);
    goto L_bb_689;
L_bb_688:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB974U);
    call12310441 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB974U), 0);
    goto L_bb_689;
L_bb_689:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB980U);
    call12320442 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB980U), 0);
    frame0.var_m64 = 0;
    frame0.var_m68 = 1;
    frame0.var_mC0 = frame0.var_m74;
    if (((unsigned)frame0.var_mC0 == 0)) {
        goto L_bb_691;
    } else {
        goto L_bb_690;
    }
L_bb_690:
    if (((unsigned)frame0.var_mC0 == 1)) {
        goto L_bb_692;
    } else {
        goto L_bb_705;
    }
L_bb_691:
    frame0.var_m64 += 100;
    goto L_bb_705;
L_bb_692:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_693;
L_bb_693:
    neverd_seh_normal = 0;
    #if defined(__clang__) && defined(_MSC_VER)
    {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_705;
    #endif
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_694;
L_bb_694:
        __try {
            ld12388443 = *((uint32_t volatile*)(&frame0.var_m68));
            if (((unsigned)((ld12388443 & 1)) == 0)) {
                goto L_bb_696;
            } else {
                goto L_bb_695;
            }
L_bb_695:
            ld12399444 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld12399444 + 1);
            goto L_bb_696;
L_bb_696:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_698_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 2;
            }
        }
L_bb_698_normal:
        neverd_seh_normal = 0;
        ld12419_normal445 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld12419_normal445 + 2);
        goto L_bb_699;
L_bb_699:
        ld12431446 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld12431446 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_702_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1004:
            goto seh_cleanup1005;
seh_cleanup1005:
            frame0.var_m64 += 5;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_bb_705;
            #endif
        }
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
L_bb_702_normal:
    frame0.var_m64 += 5;
    goto L_bb_705;
L_bb_705:
    if (((unsigned)frame0.var_m64 == 0xC)) {
        goto L_bb_707;
    } else {
        goto L_bb_706;
    }
L_bb_706:
    ld12474447 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld12474447;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB990U);
    call12485448 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB990U), ld12474447);
    goto L_bb_708;
L_bb_707:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9A4U);
    call12495449 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9A4U), 0);
    goto L_bb_708;
L_bb_708:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9B0U);
    call12505450 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9B0U), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_709;
L_bb_709:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m10C = 1;
        ld12527451 = *((uint32_t volatile*)(&frame0.var_m64));
        *(uint32_t*)((char*)&frame0 + 52) = ld12527451;
        call1253516034452 = sub_401590(ld12527451);
        goto L_bb_709_seh_cont;
L_bb_709_seh_cont:
        ld12547453 = *((uint32_t volatile*)(&frame0.var_m64));
        if (((unsigned)call1253516034452 != (unsigned)ld12547453)) {
            goto L_bb_711;
        } else {
            goto L_bb_710;
        }
L_bb_710:
        ld12555454 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld12555454 + 3);
        goto L_bb_712;
L_bb_711:
        ld12567455 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld12567455 + 100);
        goto L_bb_712;
L_bb_712:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_713;
L_bb_713:
        frame0.var_m10C = 0;
        neverd_seh_normal = 1;
        goto L_bb_714_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1008:
            goto seh_cleanup1009;
seh_cleanup1009:
            if (((unsigned)frame0.var_m10C != 0)) {
                goto seh_cleanup1010;
            } else {
                goto seh_cleanup1012;
            }
seh_cleanup1010:
            goto seh_cleanup1011;
seh_cleanup1011:
            goto seh_cleanup_done1013;
seh_cleanup1012:
            frame0.var_m64 += 5;
            goto seh_cleanup1011;
seh_cleanup_done1013:;
        }
    }
L_bb_714_normal:
    if (((unsigned)frame0.var_m10C != 0)) {
        goto L_bb_717;
    } else {
        goto L_bb_715_normal;
    }
L_bb_715_normal:
    frame0.var_m64 += 5;
    goto L_bb_717;
L_bb_717:
    if (((unsigned)frame0.var_m64 == 8)) {
        goto L_bb_719;
    } else {
        goto L_bb_718;
    }
L_bb_718:
    ld12626456 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld12626456;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9C0U);
    call12637457 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9C0U), ld12626456);
    goto L_bb_720;
L_bb_719:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9D4U);
    call12647458 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9D4U), 0);
    goto L_bb_720;
L_bb_720:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9E0U);
    call12657459 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9E0U), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_721;
L_bb_721:
    neverd_seh_normal = 0;
    __try {
        frame0.var_mF8 = 1;
        frame0.var_m68 = 0;
        goto L_bb_723;
L_bb_722:
        ld12683460 = *((uint32_t volatile*)(&frame0.var_m68));
        frame0.var_m68 = (ld12683460 + 1);
        goto L_bb_723;
L_bb_723:
        ld12696461 = *((uint32_t volatile*)(&frame0.var_m68));
        if ((10 <= (unsigned)ld12696461)) {
            goto L_bb_727;
        } else {
            goto L_bb_724;
        }
L_bb_724:
        ld12704462 = *((uint32_t volatile*)(&frame0.var_m68));
        *(uint32_t*)((char*)&frame0 + 52) = ld12704462;
        call1271216035463 = sub_401590(ld12704462);
        goto L_bb_724_seh_cont;
L_bb_724_seh_cont:
        ld12722464 = *((uint32_t volatile*)(&frame0.var_m68));
        if (((unsigned)call1271216035463 != (unsigned)ld12722464)) {
            goto L_bb_726;
        } else {
            goto L_bb_725;
        }
L_bb_725:
        ld12730465 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld12730465 + 3);
        goto L_bb_727;
L_bb_726:
        ld12742466 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld12742466 + 100);
        goto L_bb_722;
L_bb_727:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_728;
L_bb_728:
        frame0.var_mF8 = 0;
        neverd_seh_normal = 1;
        goto L_bb_729_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1016:
            goto seh_cleanup1017;
seh_cleanup1017:
            if (((unsigned)frame0.var_mF8 != 0)) {
                goto seh_cleanup1018;
            } else {
                goto seh_cleanup1020;
            }
seh_cleanup1018:
            goto seh_cleanup1019;
seh_cleanup1019:
            goto seh_cleanup_done1021;
seh_cleanup1020:
            frame0.var_m64 += 5;
            goto seh_cleanup1019;
seh_cleanup_done1021:;
        }
    }
L_bb_729_normal:
    if (((unsigned)frame0.var_mF8 != 0)) {
        goto L_bb_732;
    } else {
        goto L_bb_730_normal;
    }
L_bb_730_normal:
    frame0.var_m64 += 5;
    goto L_bb_732;
L_bb_732:
    if (((unsigned)frame0.var_m64 == 8)) {
        goto L_bb_734;
    } else {
        goto L_bb_733;
    }
L_bb_733:
    ld12802467 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld12802467;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9F0U);
    call12813468 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9F0U), ld12802467);
    goto L_bb_735;
L_bb_734:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA04U);
    call12823469 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA04U), 0);
    goto L_bb_735;
L_bb_735:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA10U);
    call12833470 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA10U), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_736;
L_bb_736:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m100 = 1;
        ld12855471 = *((uint32_t volatile*)(&frame0.var_m74));
        frame0.var_mFC = ld12855471;
        ld12867472 = *((uint32_t volatile*)(&frame0.var_mFC));
        if (((unsigned)ld12867472 == 1)) {
            goto L_bb_737;
        } else {
            goto L_bb_738;
        }
L_bb_737:
        ld12878473 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld12878473 + 3);
        goto L_bb_739;
L_bb_738:
        ld12890474 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld12890474 + 100);
        goto L_bb_739;
L_bb_739:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_740;
L_bb_740:
        frame0.var_m100 = 0;
        neverd_seh_normal = 1;
        goto L_bb_741_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1024:
            goto seh_cleanup1025;
seh_cleanup1025:
            if (((unsigned)frame0.var_m100 != 0)) {
                goto seh_cleanup1026;
            } else {
                goto seh_cleanup1028;
            }
seh_cleanup1026:
            goto seh_cleanup1027;
seh_cleanup1027:
            goto seh_cleanup_done1029;
seh_cleanup1028:
            frame0.var_m64 += 5;
            goto seh_cleanup1027;
seh_cleanup_done1029:;
        }
    }
L_bb_741_normal:
    if (((unsigned)frame0.var_m100 != 0)) {
        goto L_bb_744;
    } else {
        goto L_bb_742_normal;
    }
L_bb_742_normal:
    frame0.var_m64 += 5;
    goto L_bb_744;
L_bb_744:
    if (((unsigned)frame0.var_m64 == 8)) {
        goto L_bb_746;
    } else {
        goto L_bb_745;
    }
L_bb_745:
    ld12950475 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld12950475;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA20U);
    call12961476 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA20U), ld12950475);
    goto L_bb_747;
L_bb_746:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA34U);
    call12971477 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA34U), 0);
    goto L_bb_747;
L_bb_747:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA40U);
    call12981478 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA40U), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_748;
L_bb_748:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m108 = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_749;
L_bb_749:
        __try {
            frame0.var_m104 = 1;
            ld13007479 = *((uint32_t volatile*)(&frame0.var_m64));
            *(uint32_t*)((char*)&frame0 + 52) = ld13007479;
            call1301516036480 = sub_401590(ld13007479);
            goto L_bb_749_seh_cont;
L_bb_749_seh_cont:
            ld13027481 = *((uint32_t volatile*)(&frame0.var_m64));
            if (((unsigned)call1301516036480 != (unsigned)ld13027481)) {
                goto L_bb_751;
            } else {
                goto L_bb_750;
            }
L_bb_750:
            ld13035482 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld13035482 + 3);
            goto L_bb_752;
L_bb_751:
            ld13047483 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld13047483 + 100);
            goto L_bb_752;
L_bb_752:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_753;
L_bb_753:
            frame0.var_m104 = 0;
            neverd_seh_normal = 1;
            goto L_bb_754_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1032:
                goto seh_cleanup1033;
seh_cleanup1033:
                if (((unsigned)frame0.var_m104 != 0)) {
                    goto seh_cleanup1034;
                } else {
                    goto seh_cleanup1036;
                }
seh_cleanup1034:
                goto seh_cleanup1035;
seh_cleanup1035:
                goto seh_cleanup_done1037;
seh_cleanup1036:
                frame0.var_m64 += 5;
                goto seh_cleanup1035;
seh_cleanup_done1037:;
            }
        }
L_bb_754_normal:
        neverd_seh_normal = 0;
        ld13076_normal484 = *((uint32_t volatile*)(&frame0.var_m104));
        if (((unsigned)ld13076_normal484 != 0)) {
            goto L_bb_757;
        } else {
            goto L_bb_755_normal;
        }
L_bb_755_normal:
        ld13084_normal485 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld13084_normal485 + 5);
        goto L_bb_757;
L_bb_757:
        ld13096486 = *((uint32_t volatile*)(&frame0.var_m64));
        *(uint32_t*)((char*)&frame0 + 52) = ld13096486;
        call1310416037487 = sub_401590(ld13096486);
        goto L_bb_757_seh_cont;
L_bb_757_seh_cont:
        ld13116488 = *((uint32_t volatile*)(&frame0.var_m64));
        if (((unsigned)call1310416037487 != (unsigned)ld13116488)) {
            goto L_bb_759;
        } else {
            goto L_bb_758;
        }
L_bb_758:
        ld13124489 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld13124489 + 3);
        goto L_bb_760;
L_bb_759:
        ld13136490 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld13136490 + 100);
        goto L_bb_760;
L_bb_760:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_761;
L_bb_761:
        frame0.var_m108 = 0;
        neverd_seh_normal = 1;
        goto L_bb_762_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1040:
            goto seh_cleanup1041;
seh_cleanup1041:
            if (((unsigned)frame0.var_m108 != 0)) {
                goto seh_cleanup1042;
            } else {
                goto seh_cleanup1044;
            }
seh_cleanup1042:
            goto seh_cleanup1043;
seh_cleanup1043:
            goto seh_cleanup_done1045;
seh_cleanup1044:
            frame0.var_m64 += 5;
            goto seh_cleanup1043;
seh_cleanup_done1045:;
        }
    }
L_bb_762_normal:
    if (((unsigned)frame0.var_m108 != 0)) {
        goto L_bb_765;
    } else {
        goto L_bb_763_normal;
    }
L_bb_763_normal:
    frame0.var_m64 += 5;
    goto L_bb_765;
L_bb_765:
    if (((unsigned)frame0.var_m64 == 0x10)) {
        goto L_bb_767;
    } else {
        goto L_bb_766;
    }
L_bb_766:
    ld13196491 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld13196491;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA50U);
    call13207492 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA50U), ld13196491);
    goto L_bb_768;
L_bb_767:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA64U);
    call13217493 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA64U), 0);
    goto L_bb_768;
L_bb_768:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA70U);
    call13227494 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA70U), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_769;
L_bb_769:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m110 = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_770;
L_bb_770:
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_777;
        #endif
        __try {
            frame0.var_m120 = 1;
            ld13253495 = *((uint32_t volatile*)(&frame0.var_m64));
            *(uint32_t*)((char*)&frame0 + 52) = ld13253495;
            call1326116038496 = sub_401590(ld13253495);
            goto L_bb_770_seh_cont;
L_bb_770_seh_cont:
            ld13273497 = *((uint32_t volatile*)(&frame0.var_m64));
            if (((unsigned)call1326116038496 != (unsigned)ld13273497)) {
                goto L_bb_772;
            } else {
                goto L_bb_771;
            }
L_bb_771:
            ld13281498 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld13281498 + 3);
            goto L_bb_773;
L_bb_772:
            ld13293499 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld13293499 + 100);
            goto L_bb_773;
L_bb_773:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_774;
L_bb_774:
            frame0.var_m120 = 0;
            neverd_seh_normal = 1;
            goto L_bb_775_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1048:
                goto seh_cleanup1049;
seh_cleanup1049:
                if (((unsigned)frame0.var_m120 != 0)) {
                    goto seh_cleanup1050;
                } else {
                    goto seh_cleanup1051;
                }
seh_cleanup1050:
                goto seh_cleanup_done1052;
seh_cleanup1051:
                frame0.var_m64 += 5;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_777;
                #endif
seh_cleanup_done1052:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_775_normal:
        neverd_seh_normal = 0;
        ld13322_normal500 = *((uint32_t volatile*)(&frame0.var_m120));
        if (((unsigned)ld13322_normal500 != 0)) {
            goto L_bb_779;
        } else {
            goto L_bb_776_normal;
        }
L_bb_776_normal:
        ld13330_normal501 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld13330_normal501 + 5);
        goto L_bb_777;
L_bb_777:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_780;
L_bb_779:
        ld13344502 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld13344502 + 100);
        goto L_bb_780;
L_bb_780:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_781;
L_bb_781:
        frame0.var_m110 = 0;
        neverd_seh_normal = 1;
        goto L_bb_782_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1055:
            goto seh_cleanup1056;
seh_cleanup1056:
            if (((unsigned)frame0.var_m110 != 0)) {
                goto seh_cleanup1057;
            } else {
                goto seh_cleanup1059;
            }
seh_cleanup1057:
            goto seh_cleanup1058;
seh_cleanup1058:
            goto seh_cleanup_done1060;
seh_cleanup1059:
            frame0.var_m64 += 5;
            goto seh_cleanup1058;
seh_cleanup_done1060:;
        }
    }
L_bb_782_normal:
    if (((unsigned)frame0.var_m110 != 0)) {
        goto L_bb_785;
    } else {
        goto L_bb_783_normal;
    }
L_bb_783_normal:
    frame0.var_m64 += 5;
    goto L_bb_785;
L_bb_785:
    if (((unsigned)frame0.var_m64 == 0xD)) {
        goto L_bb_787;
    } else {
        goto L_bb_786;
    }
L_bb_786:
    ld13404503 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld13404503;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA80U);
    call13415504 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA80U), ld13404503);
    goto L_bb_788;
L_bb_787:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA94U);
    call13425505 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA94U), 0);
    goto L_bb_788;
L_bb_788:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAA0U);
    call13435506 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAA0U), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_789;
L_bb_789:
    __try {
        ld13453507 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld13453507 + 1);
        *(uint32_t*)((char*)&frame0 + 52) = 0;
        *(uint32_t*)((char*)&frame0 + 48) = 0;
        frame0.var_m144 = 0;
        frame0.var_m148 = -1073741675;
        ld13475508 = *((uint32_t volatile*)(&frame0.var_m144));
        ld13480509 = *((uint32_t volatile*)(((char*)&frame0 + 48)));
        ld13485510 = *((uint32_t volatile*)(((char*)&frame0 + 52)));
        RaiseException(-1073741675, ld13475508, ld13480509, (const uintptr_t *)(uintptr_t)(ld13485510));
        goto L_bb_789_seh_cont;
L_bb_789_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_798;
    } __except ((int32_t)sub_4015E0_seh_filter_4210307((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_791;
    }
L_bb_791:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_792;
L_bb_792:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m114 = 1;
        ld13520512 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld13520512 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_793;
L_bb_793:
        frame0.var_m114 = 0;
        neverd_seh_normal = 1;
        goto L_bb_794_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1063:
            goto seh_cleanup1064;
seh_cleanup1064:
            if (((unsigned)frame0.var_m114 != 0)) {
                goto seh_cleanup1065;
            } else {
                goto seh_cleanup1067;
            }
seh_cleanup1065:
            goto seh_cleanup1066;
seh_cleanup1066:
            goto seh_cleanup_done1068;
seh_cleanup1067:
            frame0.var_m64 += 5;
            goto seh_cleanup1066;
seh_cleanup_done1068:;
        }
    }
L_bb_794_normal:
    if (((unsigned)frame0.var_m114 != 0)) {
        goto L_bb_798;
    } else {
        goto L_bb_795_normal;
    }
L_bb_795_normal:
    frame0.var_m64 += 5;
    goto L_bb_798;
L_bb_798:
    if (((unsigned)frame0.var_m64 == 9)) {
        goto L_bb_800;
    } else {
        goto L_bb_799;
    }
L_bb_799:
    ld13576513 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld13576513;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAB0U);
    call13587514 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAB0U), ld13576513);
    goto L_bb_801;
L_bb_800:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAC4U);
    call13597515 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAC4U), 0);
    goto L_bb_801;
L_bb_801:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAD0U);
    call13607516 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAD0U), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_802;
L_bb_802:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m118 = 1;
        ld13629517 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld13629517 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_803;
L_bb_803:
        frame0.var_m118 = 0;
        neverd_seh_normal = 1;
        goto L_bb_804_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1071:
            goto seh_cleanup1072;
seh_cleanup1072:
            if (((unsigned)frame0.var_m118 != 0)) {
                goto seh_cleanup1073;
            } else {
                goto seh_cleanup1075;
            }
seh_cleanup1073:
            goto seh_cleanup1074;
seh_cleanup1074:
            goto seh_cleanup_done1082;
seh_cleanup1075:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            seh_inner_normal671 = 0;
            __try {
                frame0.var_m11C = 1;
                ld13666655 = *((uint32_t volatile*)(&frame0.var_m64));
                frame0.var_m64 = (ld13666655 + 3);
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal671 = 1;
            } __finally {
                if (!seh_inner_normal671) {
seh_cleanup1084:
                    goto seh_cleanup1085;
seh_cleanup1085:
                    if (((unsigned)frame0.var_m11C != 0)) {
                        goto seh_cleanup1086;
                    } else {
                        goto seh_cleanup1088;
                    }
seh_cleanup1086:
                    goto seh_cleanup1087;
seh_cleanup1087:
                    goto seh_cleanup_done1089;
seh_cleanup1088:
                    frame0.var_m64 += 5;
                    goto seh_cleanup1087;
seh_cleanup_done1089:;
                }
            }
            goto seh_cleanup1076;
seh_cleanup1076:
            frame0.var_m11C = 0;
            goto seh_cleanup1077;
seh_cleanup1077:
            if (((unsigned)frame0.var_m11C != 0)) {
                goto seh_cleanup1078;
            } else {
                goto seh_cleanup1081;
            }
seh_cleanup1078:
            goto seh_cleanup1079;
seh_cleanup1079:
            goto seh_cleanup1080;
seh_cleanup1080:
            goto seh_cleanup1074;
seh_cleanup1081:
            frame0.var_m64 += 5;
            goto seh_cleanup1079;
seh_cleanup_done1082:;
        }
    }
L_bb_804_normal:
    if (((unsigned)frame0.var_m118 != 0)) {
        goto L_bb_812;
    } else {
        goto L_bb_805_normal;
    }
L_bb_805_normal:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_806_normal;
L_bb_806_normal:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m11C = 1;
        ld13666_normal518 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld13666_normal518 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_807_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1094:
            goto seh_cleanup1095;
seh_cleanup1095:
            if (((unsigned)frame0.var_m11C != 0)) {
                goto seh_cleanup1096;
            } else {
                goto seh_cleanup1098;
            }
seh_cleanup1096:
            goto seh_cleanup1097;
seh_cleanup1097:
            goto seh_cleanup_done1099;
seh_cleanup1098:
            frame0.var_m64 += 5;
            goto seh_cleanup1097;
seh_cleanup_done1099:;
        }
    }
L_bb_807_normal:
    frame0.var_m11C = 0;
    goto L_bb_808_normal_normal;
L_bb_808_normal_normal:
    if (((unsigned)frame0.var_m11C != 0)) {
        goto L_bb_812;
    } else {
        goto L_bb_809_normal_normal;
    }
L_bb_809_normal_normal:
    frame0.var_m64 += 5;
    goto L_bb_812;
L_bb_812:
    if (((unsigned)frame0.var_m64 == 9)) {
        goto L_bb_814;
    } else {
        goto L_bb_813;
    }
L_bb_813:
    ld13724519 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld13724519;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAE0U);
    call13735520 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAE0U), ld13724519);
    goto L_bb_815;
L_bb_814:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAF4U);
    call13745521 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAF4U), 0);
    goto L_bb_815;
L_bb_815:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB00U);
    call13755522 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB00U), 0);
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB10U);
    call13766523 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB10U), 0);
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB1CU);
    call13777524 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB1CU), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_816;
L_bb_816:
    __try {
        ld13795525 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld13795525 + 1);
        *(uint32_t*)((char*)&frame0 + 52) = 0;
        *(uint32_t*)((char*)&frame0 + 48) = 0;
        frame0.var_m144 = 0;
        frame0.var_m148 = -1073741675;
        ld13817526 = *((uint32_t volatile*)(&frame0.var_m144));
        ld13822527 = *((uint32_t volatile*)(((char*)&frame0 + 48)));
        ld13827528 = *((uint32_t volatile*)(((char*)&frame0 + 52)));
        RaiseException(-1073741675, ld13817526, ld13822527, (const uintptr_t *)(uintptr_t)(ld13827528));
        goto L_bb_816_seh_cont;
L_bb_816_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_823;
    } __except ((int32_t)sub_4015E0_seh_filter_4210712((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_818;
    }
L_bb_818:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_819;
L_bb_819:
    __try {
        ld13858530 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld13858530 + 3);
        *(uint32_t*)((char*)&frame0 + 52) = 0;
        *(uint32_t*)((char*)&frame0 + 48) = 0;
        frame0.var_m144 = 0;
        frame0.var_m148 = -1073741675;
        ld13881531 = *((uint32_t volatile*)(&frame0.var_m144));
        ld13886532 = *((uint32_t volatile*)(((char*)&frame0 + 48)));
        ld13891533 = *((uint32_t volatile*)(((char*)&frame0 + 52)));
        RaiseException(-1073741675, ld13881531, ld13886532, (const uintptr_t *)(uintptr_t)(ld13891533));
        goto L_bb_819_seh_cont;
L_bb_819_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_823;
    } __except ((int32_t)sub_4015E0_seh_filter_4210764((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_821;
    }
L_bb_821:
    frame0.var_m64 += 5;
    goto L_bb_823;
L_bb_823:
    if (((unsigned)frame0.var_m64 == 9)) {
        goto L_bb_825;
    } else {
        goto L_bb_824;
    }
L_bb_824:
    ld13944535 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld13944535;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB2CU);
    call13955536 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB2CU), ld13944535);
    goto L_bb_826;
L_bb_825:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB40U);
    call13965537 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB40U), 0);
    goto L_bb_826;
L_bb_826:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB4CU);
    call13975538 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB4CU), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_827;
L_bb_827:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_828;
L_bb_828:
        __try {
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_831;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_830;
        }
L_bb_830:
        ld13993539 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld13993539 + 1);
        goto L_bb_831;
L_bb_831:
        *(uint32_t*)((char*)&frame0 + 52) = 0;
        *(uint32_t*)((char*)&frame0 + 48) = 0;
        frame0.var_m144 = 0;
        frame0.var_m148 = -1073741675;
        ld14016540 = *((uint32_t volatile*)(&frame0.var_m144));
        ld14021541 = *((uint32_t volatile*)(((char*)&frame0 + 48)));
        ld14026542 = *((uint32_t volatile*)(((char*)&frame0 + 52)));
        RaiseException(-1073741675, ld14016540, ld14021541, (const uintptr_t *)(uintptr_t)(ld14026542));
        goto L_bb_831_seh_cont;
L_bb_831_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_834;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_833;
    }
L_bb_833:
    frame0.var_m64 += 3;
    goto L_bb_834;
L_bb_834:
    if (((unsigned)frame0.var_m64 == 3)) {
        goto L_bb_836;
    } else {
        goto L_bb_835;
    }
L_bb_835:
    ld14072544 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld14072544;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB5CU);
    call14083545 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB5CU), ld14072544);
    goto L_bb_837;
L_bb_836:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB70U);
    call14093546 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB70U), 0);
    goto L_bb_837;
L_bb_837:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB7CU);
    call14103547 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB7CU), 0);
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB8CU);
    call14114548 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB8CU), 0);
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB98U);
    call14125549 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB98U), 0);
    *(uint32_t *)((char*)&frame0 + 52) = 0;
    *(uint32_t *)((char*)&frame0 + 48) = 0;
    frame0.var_m144 = (uint32_t)(uintptr_t)(((char*)&frame0 + 248));
    call14151550 = _controlfp_s(((char*)&frame0 + 248), 0, 0);
    *(uint32_t *)((char*)&frame0 + 52) = 0x8001F;
    and14168551 = (*(uint32_t *)((char*)&frame0 + 248)) & -5;
    *(uint32_t *)((char*)&frame0 + 48) = and14168551;
    frame0.var_m144 = (uint32_t)(uintptr_t)(((char*)&frame0 + 248));
    call14188552 = _controlfp_s(((char*)&frame0 + 248), and14168551, 0x8001F);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_838;
L_bb_838:
    __try {
        *(uint64_t*)((char*)&frame0 + 48) = 0x7E444ECD0D33972B;
        call1421416043553 = sub_4015A0(0xD33972B, 0x7E444ECD);
        goto L_bb_838_seh_cont;
L_bb_838_seh_cont:
        x87_narrow554 = neverd_x87_narrow64((long double)call1421416043553);
        v555 = 0;
        { double bitcast_source878 = x87_narrow554;
            __builtin_memcpy(&v555, &bitcast_source878, 8);
        }
        *(uint64_t*)((char*)&frame0 + 72) = v555;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_839;
L_bb_839:
        __try {
            *(uint64_t*)((char*)&frame0 + 48) = 0x3FF0000000000000;
            call1424316044556 = sub_4015A0(0, 0x3FF00000);
            goto L_bb_839_seh_cont;
L_bb_839_seh_cont:
            x87_narrow14252557 = neverd_x87_narrow64((long double)call1424316044556);
            v558 = 0;
            { double bitcast_source879 = x87_narrow14252557;
                __builtin_memcpy(&v558, &bitcast_source879, 8);
            }
            *(uint64_t*)((char*)&frame0 + 72) = v558;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_842;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_841;
        }
L_bb_841:
        ld14263559 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld14263559 + 3);
        goto L_bb_842;
L_bb_842:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_845;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_844;
    }
L_bb_844:
    frame0.var_m64 += 1;
    goto L_bb_845;
L_bb_845:
    if (((unsigned)frame0.var_m64 == 1)) {
        goto L_bb_847;
    } else {
        goto L_bb_846;
    }
L_bb_846:
    ld14300560 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld14300560;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBA8U);
    call14311561 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBA8U), ld14300560);
    goto L_bb_848;
L_bb_847:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBBCU);
    call14321562 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBBCU), 0);
    goto L_bb_848;
L_bb_848:
    *(uint32_t *)((char*)&frame0 + 52) = 0x8001F;
    ld14336563 = *(uint32_t *)((char*)&frame0 + 248);
    *(uint32_t *)((char*)&frame0 + 48) = ld14336563;
    frame0.var_m144 = (uint32_t)(uintptr_t)(((char*)&frame0 + 248));
    call14356564 = _controlfp_s(((char*)&frame0 + 248), ld14336563, 0x8001F);
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBC8U);
    call14367565 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBC8U), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_849;
L_bb_849:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_850;
L_bb_850:
        neverd_seh_normal = 0;
        __try {
            ld14385566 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld14385566 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_852_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 3;
                *(uint32_t *)((char*)&frame0 + 52) = 0;
                *(uint32_t *)((char*)&frame0 + 48) = 0;
                frame0.var_m144 = 0;
                frame0.var_m148 = -1073741675;
                ld14435656 = *(uint32_t *)((char*)&frame0 + 48);
                ld14440657 = *(uint32_t *)((char*)&frame0 + 52);
                RaiseException(-1073741675, frame0.var_m144, ld14435656, (const uintptr_t *)(uintptr_t)(ld14440657));
            }
        }
L_bb_852_normal:
        ld14408_normal567 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld14408_normal567 + 3);
        *(uint32_t*)((char*)&frame0 + 52) = 0;
        *(uint32_t*)((char*)&frame0 + 48) = 0;
        frame0.var_m144 = 0;
        frame0.var_m148 = -1073741675;
        ld14430_normal568 = *((uint32_t volatile*)(&frame0.var_m144));
        ld14435_normal569 = *((uint32_t volatile*)(((char*)&frame0 + 48)));
        ld14440_normal570 = *((uint32_t volatile*)(((char*)&frame0 + 52)));
        RaiseException(-1073741675, ld14430_normal568, ld14435_normal569, (const uintptr_t *)(uintptr_t)(ld14440_normal570));
        goto L_bb_853;
L_bb_853:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_856;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_855;
    }
L_bb_855:
    frame0.var_m64 += 6;
    goto L_bb_856;
L_bb_856:
    if (((unsigned)frame0.var_m64 == 10)) {
        goto L_bb_858;
    } else {
        goto L_bb_857;
    }
L_bb_857:
    ld14486572 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld14486572;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBD8U);
    call14497573 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBD8U), ld14486572);
    goto L_bb_859;
L_bb_858:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBECU);
    call14507574 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBECU), 0);
    goto L_bb_859;
L_bb_859:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBF8U);
    call14517575 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBF8U), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_860;
L_bb_860:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_861;
L_bb_861:
        neverd_seh_normal = 0;
        __try {
            ld14535576 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld14535576 + 1);
            *(uint32_t*)((char*)&frame0 + 52) = 0;
            *(uint32_t*)((char*)&frame0 + 48) = 0;
            frame0.var_m144 = 0;
            frame0.var_m148 = -1073741675;
            ld14557577 = *((uint32_t volatile*)(&frame0.var_m144));
            ld14562578 = *((uint32_t volatile*)(((char*)&frame0 + 48)));
            ld14567579 = *((uint32_t volatile*)(((char*)&frame0 + 52)));
            RaiseException(-1073741675, ld14557577, ld14562578, (const uintptr_t *)(uintptr_t)(ld14567579));
            goto L_bb_861_seh_cont;
L_bb_861_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_863_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 3;
                *(uint32_t *)((char*)&frame0 + 52) = 0;
                *(uint32_t *)((char*)&frame0 + 48) = 0;
                frame0.var_m144 = 0;
                frame0.var_m148 = -1073741675;
                ld14624659 = *(uint32_t *)((char*)&frame0 + 48);
                ld14629660 = *(uint32_t *)((char*)&frame0 + 52);
                RaiseException(-1073741675, frame0.var_m144, ld14624659, (const uintptr_t *)(uintptr_t)(ld14629660));
            }
        }
L_bb_863_normal:
        ld14597_normal581 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld14597_normal581 + 3);
        *(uint32_t*)((char*)&frame0 + 52) = 0;
        *(uint32_t*)((char*)&frame0 + 48) = 0;
        frame0.var_m144 = 0;
        frame0.var_m148 = -1073741675;
        ld14619_normal582 = *((uint32_t volatile*)(&frame0.var_m144));
        ld14624_normal583 = *((uint32_t volatile*)(((char*)&frame0 + 48)));
        ld14629_normal584 = *((uint32_t volatile*)(((char*)&frame0 + 52)));
        RaiseException(-1073741675, ld14619_normal582, ld14624_normal583, (const uintptr_t *)(uintptr_t)(ld14629_normal584));
        goto L_bb_864;
L_bb_864:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_867;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_866;
    }
L_bb_866:
    frame0.var_m64 += 6;
    goto L_bb_867;
L_bb_867:
    if (((unsigned)frame0.var_m64 == 10)) {
        goto L_bb_869;
    } else {
        goto L_bb_868;
    }
L_bb_868:
    ld14675586 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld14675586;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC08U);
    call14686587 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC08U), ld14675586);
    goto L_bb_870;
L_bb_869:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC1CU);
    call14696588 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC1CU), 0);
    goto L_bb_870;
L_bb_870:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC28U);
    call14706589 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC28U), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_871;
L_bb_871:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_872;
L_bb_872:
        neverd_seh_normal = 0;
        __try {
            ld14724590 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld14724590 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_874_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 3;
                ld14759662 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m6C)));
                ld14769663 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m70)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m6C))) = (ld14759662 + ld14769663);
                frame0.var_m64 += 13;
            }
        }
L_bb_874_normal:
        ld14743_normal591 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld14743_normal591 + 3);
        ld14755_normal592 = *((uint32_t volatile*)(&frame0.var_m6C));
        ld14759_normal593 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld14755_normal592))));
        ld14765_normal594 = *((uint32_t volatile*)(&frame0.var_m70));
        ld14769_normal595 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld14765_normal594))));
        ld14776_normal596 = *((uint32_t volatile*)(&frame0.var_m6C));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld14776_normal596)) = (ld14759_normal593 + ld14769_normal595);
        ld14786_normal597 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld14786_normal597 + 0xD);
        goto L_bb_875;
L_bb_875:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_878;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_877;
    }
L_bb_877:
    frame0.var_m64 += 6;
    goto L_bb_878;
L_bb_878:
    if (((unsigned)frame0.var_m64 == 10)) {
        goto L_bb_880;
    } else {
        goto L_bb_879;
    }
L_bb_879:
    ld14823598 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld14823598;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC38U);
    call14834599 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC38U), ld14823598);
    goto L_bb_881;
L_bb_880:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC4CU);
    call14844600 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC4CU), 0);
    goto L_bb_881;
L_bb_881:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC58U);
    call14854601 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC58U), 0);
    frame0.var_m64 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_882;
L_bb_882:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_883;
L_bb_883:
        neverd_seh_normal = 0;
        __try {
            ld14872602 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld14872602 + 1);
            ld14884603 = *((uint32_t volatile*)(&frame0.var_m6C));
            ld14888604 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld14884603))));
            ld14894605 = *((uint32_t volatile*)(&frame0.var_m70));
            ld14899606 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld14894605))));
            ld14906607 = *((uint32_t volatile*)(&frame0.var_m6C));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld14906607)) = (ld14888604 + ld14899606);
            ld14916608 = *((uint32_t volatile*)(&frame0.var_m64));
            frame0.var_m64 = (ld14916608 + 0xD);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_885_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m64 += 3;
                ld14957664 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m6C)));
                ld14968665 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m70)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m6C))) = (ld14957664 + ld14968665);
                frame0.var_m64 += 13;
            }
        }
L_bb_885_normal:
        ld14941_normal609 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld14941_normal609 + 3);
        ld14953_normal610 = *((uint32_t volatile*)(&frame0.var_m6C));
        ld14957_normal611 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld14953_normal610))));
        ld14963_normal612 = *((uint32_t volatile*)(&frame0.var_m70));
        ld14968_normal613 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld14963_normal612))));
        ld14975_normal614 = *((uint32_t volatile*)(&frame0.var_m6C));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld14975_normal614)) = (ld14957_normal611 + ld14968_normal613);
        ld14984_normal615 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld14984_normal615 + 0xD);
        goto L_bb_886;
L_bb_886:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_889;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_888;
    }
L_bb_888:
    frame0.var_m64 += 6;
    goto L_bb_889;
L_bb_889:
    if (((unsigned)frame0.var_m64 == 10)) {
        goto L_bb_891;
    } else {
        goto L_bb_890;
    }
L_bb_890:
    ld15021616 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld15021616;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC68U);
    call15032617 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC68U), ld15021616);
    goto L_bb_892;
L_bb_891:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC7CU);
    call15042618 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC7CU), 0);
    goto L_bb_892;
L_bb_892:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC88U);
    call15052619 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC88U), 0);
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_893;
L_bb_893:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_894;
L_bb_894:
        neverd_seh_normal = 0;
        __try {
            ld15066620 = *((uint32_t volatile*)(&frame0.var_m6C));
            ld15070621 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld15066620))));
            ld15076622 = *((uint32_t volatile*)(&frame0.var_m70));
            ld15081623 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld15076622))));
            ld15088624 = *((uint32_t volatile*)(&frame0.var_m6C));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld15088624)) = (ld15070621 + ld15081623);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_896_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1116:
                goto seh_cleanup1117;
seh_cleanup1117:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal672 = 0;
                __try {
                    frame0.var_m64 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal672 = 1;
                } __finally {
                    if (!seh_inner_normal672) {
seh_cleanup1126:
                        goto seh_cleanup1127;
seh_cleanup1127:
                        if (((unsigned)frame0.var_m64 == 0)) {
                            goto seh_cleanup1128;
                        } else {
                            goto seh_cleanup1130;
                        }
seh_cleanup1128:
                        goto seh_cleanup1129;
seh_cleanup1129:
                        goto seh_cleanup_done1131;
seh_cleanup1130:
                        frame0.var_m64 += 1;
                        goto seh_cleanup1129;
seh_cleanup_done1131:;
                    }
                }
                goto seh_cleanup1118;
seh_cleanup1118:
                goto seh_cleanup1119;
seh_cleanup1119:
                if (((unsigned)frame0.var_m64 == 0)) {
                    goto seh_cleanup1120;
                } else {
                    goto seh_cleanup1124;
                }
seh_cleanup1120:
                goto seh_cleanup1121;
seh_cleanup1121:
                goto seh_cleanup1122;
seh_cleanup1122:
                goto seh_cleanup1123;
seh_cleanup1123:
                frame0.var_m64 += 1;
                ld15163666 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m6C)));
                ld15173667 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m70)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m6C))) = (ld15163666 + ld15173667);
                goto seh_cleanup_done1125;
seh_cleanup1124:
                frame0.var_m64 += 1;
                goto seh_cleanup1121;
seh_cleanup_done1125:;
            }
        }
L_bb_896_normal:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_897_normal;
L_bb_897_normal:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m64 = 0;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_899_normal_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1140:
                goto seh_cleanup1141;
seh_cleanup1141:
                if (((unsigned)frame0.var_m64 == 0)) {
                    goto seh_cleanup1142;
                } else {
                    goto seh_cleanup1144;
                }
seh_cleanup1142:
                goto seh_cleanup1143;
seh_cleanup1143:
                goto seh_cleanup_done1145;
seh_cleanup1144:
                frame0.var_m64 += 1;
                goto seh_cleanup1143;
seh_cleanup_done1145:;
            }
        }
L_bb_902_normal:
        ld15147_normal625 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld15147_normal625 + 1);
        ld15159_normal626 = *((uint32_t volatile*)(&frame0.var_m6C));
        ld15163_normal627 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld15159_normal626))));
        ld15169_normal628 = *((uint32_t volatile*)(&frame0.var_m70));
        ld15173_normal629 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld15169_normal628))));
        ld15180_normal630 = *((uint32_t volatile*)(&frame0.var_m6C));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld15180_normal630)) = (ld15163_normal627 + ld15173_normal629);
        goto L_bb_903;
L_bb_899_normal_normal:
        ld15124_normal_normal631 = *((uint32_t volatile*)(&frame0.var_m64));
        if (((unsigned)ld15124_normal_normal631 == 0)) {
            goto L_bb_902_normal;
        } else {
            goto L_bb_900_normal_normal;
        }
L_bb_900_normal_normal:
        ld15135_normal_normal632 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld15135_normal_normal632 + 1);
        goto L_bb_902_normal;
L_bb_903:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_906;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_905;
    }
L_bb_905:
    frame0.var_m64 += 1;
    goto L_bb_906;
L_bb_906:
    if (((unsigned)frame0.var_m64 == 2)) {
        goto L_bb_908;
    } else {
        goto L_bb_907;
    }
L_bb_907:
    ld15215633 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld15215633;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC98U);
    call15226634 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC98U), ld15215633);
    goto L_bb_909;
L_bb_908:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCACU);
    call15236635 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCACU), 0);
    goto L_bb_909;
L_bb_909:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCB8U);
    call15246636 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCB8U), 0);
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_910;
L_bb_910:
    __try {
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_911;
L_bb_911:
        neverd_seh_normal = 0;
        __try {
            *(uint32_t*)((char*)&frame0 + 52) = 0;
            *(uint32_t*)((char*)&frame0 + 48) = 0;
            frame0.var_m144 = 0;
            frame0.var_m148 = -1073741675;
            ld15270637 = *((uint32_t volatile*)(&frame0.var_m144));
            ld15275638 = *((uint32_t volatile*)(((char*)&frame0 + 48)));
            ld15280639 = *((uint32_t volatile*)(((char*)&frame0 + 52)));
            RaiseException(-1073741675, ld15270637, ld15275638, (const uintptr_t *)(uintptr_t)(ld15280639));
            goto L_bb_911_seh_cont;
L_bb_911_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_913_normal;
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
                seh_inner_normal673 = 0;
                __try {
                    frame0.var_m64 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal673 = 1;
                } __finally {
                    if (!seh_inner_normal673) {
seh_cleanup1159:
                        goto seh_cleanup1160;
seh_cleanup1160:
                        if (((unsigned)frame0.var_m64 == 0)) {
                            goto seh_cleanup1161;
                        } else {
                            goto seh_cleanup1163;
                        }
seh_cleanup1161:
                        goto seh_cleanup1162;
seh_cleanup1162:
                        goto seh_cleanup_done1164;
seh_cleanup1163:
                        frame0.var_m64 += 1;
                        goto seh_cleanup1162;
seh_cleanup_done1164:;
                    }
                }
                goto seh_cleanup1150;
seh_cleanup1150:
                goto seh_cleanup1151;
seh_cleanup1151:
                if (((unsigned)frame0.var_m64 == 0)) {
                    goto seh_cleanup1152;
                } else {
                    goto seh_cleanup1157;
                }
seh_cleanup1152:
                goto seh_cleanup1153;
seh_cleanup1153:
                goto seh_cleanup1154;
seh_cleanup1154:
                goto seh_cleanup1155;
seh_cleanup1155:
                frame0.var_m64 += 1;
                *(uint32_t *)((char*)&frame0 + 52) = 0;
                *(uint32_t *)((char*)&frame0 + 48) = 0;
                frame0.var_m144 = 0;
                frame0.var_m148 = -1073741675;
                ld15372668 = *(uint32_t *)((char*)&frame0 + 48);
                ld15377669 = *(uint32_t *)((char*)&frame0 + 52);
                RaiseException(-1073741675, frame0.var_m144, ld15372668, (const uintptr_t *)(uintptr_t)(ld15377669));
                goto seh_cleanup1156;
seh_cleanup1156:
                goto seh_cleanup_done1158;
seh_cleanup1157:
                frame0.var_m64 += 1;
                goto seh_cleanup1153;
seh_cleanup_done1158:;
            }
        }
L_bb_913_normal:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_914_normal;
L_bb_914_normal:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m64 = 0;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_916_normal_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1171:
                goto seh_cleanup1172;
seh_cleanup1172:
                if (((unsigned)frame0.var_m64 == 0)) {
                    goto seh_cleanup1173;
                } else {
                    goto seh_cleanup1175;
                }
seh_cleanup1173:
                goto seh_cleanup1174;
seh_cleanup1174:
                goto seh_cleanup_done1176;
seh_cleanup1175:
                frame0.var_m64 += 1;
                goto seh_cleanup1174;
seh_cleanup_done1176:;
            }
        }
L_bb_919_normal:
        ld15345_normal641 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld15345_normal641 + 1);
        *(uint32_t*)((char*)&frame0 + 52) = 0;
        *(uint32_t*)((char*)&frame0 + 48) = 0;
        frame0.var_m144 = 0;
        frame0.var_m148 = -1073741675;
        ld15367_normal642 = *((uint32_t volatile*)(&frame0.var_m144));
        ld15372_normal643 = *((uint32_t volatile*)(((char*)&frame0 + 48)));
        ld15377_normal644 = *((uint32_t volatile*)(((char*)&frame0 + 52)));
        RaiseException(-1073741675, ld15367_normal642, ld15372_normal643, (const uintptr_t *)(uintptr_t)(ld15377_normal644));
        goto L_bb_920;
L_bb_916_normal_normal:
        ld15322_normal_normal646 = *((uint32_t volatile*)(&frame0.var_m64));
        if (((unsigned)ld15322_normal_normal646 == 0)) {
            goto L_bb_919_normal;
        } else {
            goto L_bb_917_normal_normal;
        }
L_bb_917_normal_normal:
        ld15333_normal_normal647 = *((uint32_t volatile*)(&frame0.var_m64));
        frame0.var_m64 = (ld15333_normal_normal647 + 1);
        goto L_bb_919_normal;
L_bb_920:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_923;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_922;
    }
L_bb_922:
    frame0.var_m64 += 1;
    goto L_bb_923;
L_bb_923:
    if (((unsigned)frame0.var_m64 == 2)) {
        goto L_bb_925;
    } else {
        goto L_bb_924;
    }
L_bb_924:
    ld15423648 = frame0.var_m64;
    *(uint32_t *)((char*)&frame0 + 52) = ld15423648;
    *(uint32_t *)((char*)&frame0 + 48) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCC8U);
    call15434649 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCC8U), ld15423648);
    goto L_bb_926;
L_bb_925:
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCDCU);
    call15444650 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCDCU), 0);
    goto L_bb_926;
L_bb_926:
    call15452651 = sub_4055D0();
    call15459652 = sub_406890();
    *(uint32_t *)((char*)&frame0 + 52) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCE8U);
    call15468653 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCE8U), 0);
    goto L_bb_927;
L_bb_927:
    sub_406E6E((frame0.var_m20 ^ (uint32_t)(uintptr_t)(((char*)&frame0 + 364))));
    return 0;
}

uint32_t sub_4046F0(uint32_t arg0, uint32_t arg1) {
    uint32_t atomic_old0;

    atomic_old0 = ({ uint32_t neverd_atomic_value = (uint32_t)(uintptr_t)(arg1); __asm__ __volatile__("lock xaddl %0, (%1)" : "+r"(neverd_atomic_value) : "r"((uint32_t)(uintptr_t)((void*)arg0)) : "memory", "cc"); neverd_atomic_value; });
    return (atomic_old0 + arg1);
}

uint32_t sub_404710();

uint32_t sub_404720(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);

uint32_t sub_404750(uint32_t arg0, uint32_t arg1, ...) { if(!arg0)ExitProcess(49);
 int r=printf("%s",(const char*)arg0);fflush(0);return r;}

uint32_t sub_404790() {
    uint32_t call0;

    call0 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD00U), 0);
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4047B0, 0x4048A9) */
void sub_4047B0(uint32_t arg0, uint32_t arg1) {
    void* memptr1119;
    uint32_t ld1120;
    uint32_t ld131_normal1;
    void* memptr137_normal10;
    uint32_t ld138_normal2;
    uint32_t ld143_normal3;
    uint32_t ld151_normal4;
    uint32_t ld19511;
    void* memptr20312;
    void* memptr13713;
    uint32_t ld13814;
    void* memptr15015;
    uint32_t arg0_filter16;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint8_t gap20[112];
    } frame0;

L_frame_setup:
    arg0_filter16 = arg0;
    __try {
L_seh_try_begin_1_0:
        __try {
L_bb_3:
            frame0.var_m24 = 1;
            memptr1119 = (void*)arg1;
            ld1120 = *((uint32_t volatile*)(memptr1119));
            *(uint32_t*)memptr1119 = (ld1120 + 1);
            frame0.var_m24 = 0;
        } __finally {
            if (AbnormalTermination()) {
                if (!(frame0.var_m24)) {
                    goto L_bb_9;
                }
                memptr13713 = (void*)arg0;
                ld13814 = *(uint32_t *)memptr13713;
                if ((unsigned)ld13814 == 1) {
                    *(uint32_t *)memptr13713 = (ld13814 + 1);
                } else {
                    memptr15015 = (void*)arg1;
                    *(uint32_t *)memptr15015 += 1;
                }
L_bb_9:
                goto seh_finally_end19; /* __finally */
seh_finally_end19:;
            }
        }
        ld131_normal1 = *((uint32_t volatile*)(&frame0.var_m24));
        if (!(ld131_normal1)) {
            goto L_bb_4_finally_after;
        }
        memptr137_normal10 = (void*)arg0;
        ld138_normal2 = *((uint32_t volatile*)(memptr137_normal10));
        if ((unsigned)ld138_normal2 == 1) {
            ld143_normal3 = *((uint32_t volatile*)(memptr137_normal10));
            *(uint32_t*)memptr137_normal10 = (ld143_normal3 + 1);
        } else {
            ld151_normal4 = *((uint32_t volatile*)(memptr1119));
            *(uint32_t*)memptr1119 = (ld151_normal4 + 1);
        }
L_bb_4_finally_after:
    } __except ((int32_t)sub_4047B0_seh_filter_4212814((void *)GetExceptionInformation(), &arg0_filter16, &frame0)) {
L_bb_15:
        ld19511 = *(uint32_t *)((void*)arg0);
        if ((unsigned)ld19511 != 2) {
            memptr20312 = (void*)arg1;
            *(uint32_t *)memptr20312 += 1;
        }
        goto L_bb_18;
    }
L_bb_18:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4048B0, 0x4049A4) */
void sub_4048B0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld994;
    uint32_t ld119_normal5;
    uint32_t ld126_normal6;
    uint32_t ld135_normal8;
    uint32_t add1739;
    uint32_t ld12610;
    uint32_t ld13512;
    uint32_t arg0_filter13;
    _Alignas(16) struct {
        uint8_t gap0[28];
        uint32_t var_m24;
        uint8_t gap20[112];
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_18;
        #endif
        __try {
            frame0.var_m24 = 1;
            ld994 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld994 + 1);
            goto L_bb_4;
L_bb_4:
            frame0.var_m24 = 0;
            neverd_seh_normal = 1;
            goto L_bb_5_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup14:
                goto seh_cleanup15;
seh_cleanup15:
                if (((unsigned)frame0.var_m24 == 0)) {
                    goto seh_cleanup16;
                } else {
                    goto seh_cleanup18;
                }
seh_cleanup16:
                goto seh_cleanup17;
seh_cleanup17:
                goto seh_cleanup_done22;
seh_cleanup18:
                ld12610 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld12610 != 2)) {
                    goto seh_cleanup19;
                } else {
                    goto seh_cleanup20;
                }
seh_cleanup19:
                ld13512 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld13512 + 1);
                goto seh_cleanup17;
seh_cleanup20:
                sub_404790();
                goto seh_cleanup21;
seh_cleanup21:
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_18;
                #endif
seh_cleanup_done22:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_5_normal:
        ld119_normal5 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld119_normal5 == 0)) {
            goto L_bb_18;
        } else {
            goto L_bb_6_normal;
        }
L_bb_6_normal:
        ld126_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld126_normal6 != 2)) {
            goto L_bb_9_normal;
        } else {
            goto L_bb_7_normal;
        }
L_bb_7_normal:
        sub_404790();
        goto L_bb_18;
L_bb_9_normal:
        ld135_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld135_normal8 + 1);
        goto L_bb_18;
    } __except ((int32_t)sub_4048B0_seh_filter_4213074((void *)GetExceptionInformation(), &arg0_filter13, &frame0)) {
        goto L_bb_16;
    }
L_bb_16:
    add1739 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = add1739;
    goto L_bb_18;
L_bb_18:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4049B0, 0x404B0A) */
void sub_4049B0(uint32_t arg0, uint32_t arg1) {
    void* memptr1444;
    uint32_t ld1455;
    uint32_t ld164_normal6;
    void* memptr170_normal7;
    uint32_t ld171_normal8;
    uint32_t ld176_normal9;
    uint32_t ld198_normal10;
    uint32_t ld217_local_unwind11;
    void* memptr225_local_unwind12;
    uint32_t ld226_local_unwind13;
    uint32_t ld232_local_unwind14;
    void* memptr239_local_unwind15;
    uint32_t ld240_local_unwind16;
    uint32_t ld217_normal17;
    void* memptr225_normal18;
    uint32_t ld226_normal19;
    uint32_t ld232_normal20;
    uint32_t ld240_normal21;
    void* memptr28222;
    void* memptr22523;
    uint32_t ld22624;
    void* memptr23925;
    void* memptr17026;
    uint32_t ld17127;
    void* memptr19728;
    uint32_t arg0_filter29;
    _Alignas(16) struct {
        uint8_t gap0[40];
        uint32_t var_m28;
        uint32_t var_m24;
        uint8_t gap30[112];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter29 = arg0;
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
                frame0.var_m28 = 1;
                frame0.var_m24 = 1;
                memptr1444 = (void*)arg1;
                ld1455 = *((uint32_t volatile*)(memptr1444));
                *(uint32_t*)memptr1444 = (ld1455 + 1);
                frame0.var_m24 = 0;
                neverd_seh_normal = 1;
                goto L_bb_6_normal;
            } __finally {
                if (!neverd_seh_normal) {
seh_cleanup30:
                    if (((unsigned)frame0.var_m24 == 0)) {
                        goto seh_cleanup31;
                    } else {
                        goto seh_cleanup33;
                    }
seh_cleanup31:
                    goto seh_cleanup32;
seh_cleanup32:
                    goto seh_cleanup_done36;
seh_cleanup33:
                    memptr17026 = (void*)arg0;
                    ld17127 = *(uint32_t *)memptr17026;
                    if (((unsigned)ld17127 == 3)) {
                        goto seh_cleanup34;
                    } else {
                        goto seh_cleanup35;
                    }
seh_cleanup34:
                    *(uint32_t *)memptr17026 = (ld17127 + 3);
                    neverd_seh_normal = 1;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_bb_15_local_unwind;
                    #endif
seh_cleanup35:
                    memptr19728 = (void*)arg1;
                    *(uint32_t *)memptr19728 += 1;
                    goto seh_cleanup32;
seh_cleanup_done36:;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
L_bb_6_normal:
            neverd_seh_normal = 0;
            ld164_normal6 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)ld164_normal6 == 0)) {
                goto L_bb_5_finally_after;
            } else {
                goto L_bb_7_normal;
            }
L_bb_7_normal:
            memptr170_normal7 = (void*)arg0;
            ld171_normal8 = *((uint32_t volatile*)(memptr170_normal7));
            if (((unsigned)ld171_normal8 == 3)) {
                goto L_bb_8_normal;
            } else {
                goto L_bb_11_normal;
            }
L_bb_8_normal:
            ld176_normal9 = *((uint32_t volatile*)(memptr170_normal7));
            *(uint32_t*)memptr170_normal7 = (ld176_normal9 + 3);
            neverd_seh_normal = 1;
            goto L_bb_15_local_unwind;
L_bb_11_normal:
            ld198_normal10 = *((uint32_t volatile*)(memptr1444));
            *(uint32_t*)memptr1444 = (ld198_normal10 + 1);
            goto L_bb_5_finally_after;
L_bb_5_finally_after:
            frame0.var_m28 = 0;
            neverd_seh_normal = 1;
            goto L_bb_15_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup38:
                if (((unsigned)frame0.var_m28 == 0)) {
                    goto seh_cleanup39;
                } else {
                    goto seh_cleanup41;
                }
seh_cleanup39:
                goto seh_cleanup40;
seh_cleanup40:
                goto seh_cleanup_done44;
seh_cleanup41:
                memptr22523 = (void*)arg0;
                ld22624 = *(uint32_t *)memptr22523;
                if (((unsigned)ld22624 == 6)) {
                    goto seh_cleanup42;
                } else {
                    goto seh_cleanup43;
                }
seh_cleanup42:
                *(uint32_t *)memptr22523 = (ld22624 + 3);
                goto seh_cleanup40;
seh_cleanup43:
                memptr23925 = (void*)arg1;
                *(uint32_t *)memptr23925 += 1;
                goto seh_cleanup40;
seh_cleanup_done44:;
            }
        }
L_bb_15_local_unwind:
        ld217_local_unwind11 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld217_local_unwind11 == 0)) {
            goto L_bb_26;
        } else {
            goto L_bb_16_local_unwind;
        }
L_bb_16_local_unwind:
        memptr225_local_unwind12 = (void*)arg0;
        ld226_local_unwind13 = *((uint32_t volatile*)(memptr225_local_unwind12));
        if (((unsigned)ld226_local_unwind13 == 6)) {
            goto L_bb_17_local_unwind;
        } else {
            goto L_bb_18_local_unwind;
        }
L_bb_17_local_unwind:
        ld232_local_unwind14 = *((uint32_t volatile*)(memptr225_local_unwind12));
        *(uint32_t*)memptr225_local_unwind12 = (ld232_local_unwind14 + 3);
        goto L_bb_26;
L_bb_18_local_unwind:
        memptr239_local_unwind15 = (void*)arg1;
        ld240_local_unwind16 = *((uint32_t volatile*)(memptr239_local_unwind15));
        *(uint32_t*)memptr239_local_unwind15 = (ld240_local_unwind16 + 1);
        goto L_bb_26;
L_bb_15_normal:
        ld217_normal17 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld217_normal17 == 0)) {
            goto L_bb_26;
        } else {
            goto L_bb_16_normal;
        }
L_bb_16_normal:
        memptr225_normal18 = (void*)arg0;
        ld226_normal19 = *((uint32_t volatile*)(memptr225_normal18));
        if (((unsigned)ld226_normal19 == 6)) {
            goto L_bb_17_normal;
        } else {
            goto L_bb_18_normal;
        }
L_bb_17_normal:
        ld232_normal20 = *((uint32_t volatile*)(memptr225_normal18));
        *(uint32_t*)memptr225_normal18 = (ld232_normal20 + 3);
        goto L_bb_26;
L_bb_18_normal:
        ld240_normal21 = *((uint32_t volatile*)(memptr1444));
        *(uint32_t*)memptr1444 = (ld240_normal21 + 1);
        goto L_bb_26;
    } __except ((int32_t)sub_4049B0_seh_filter_4213431((void *)GetExceptionInformation(), &arg0_filter29, &frame0)) {
        goto L_bb_25;
    }
L_bb_25:
    memptr28222 = (void*)arg1;
    *(uint32_t *)memptr28222 += 1;
    goto L_bb_26;
L_bb_26:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404B10, 0x404C6F) */
void sub_404B10(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1454;
    uint32_t ld164_normal5;
    uint32_t ld171_normal6;
    uint32_t ld176_normal7;
    uint32_t ld198_normal8;
    uint32_t ld218_local_unwind9;
    uint32_t ld227_local_unwind10;
    uint32_t ld233_local_unwind11;
    uint32_t ld245_local_unwind13;
    uint32_t ld218_normal14;
    uint32_t ld227_normal15;
    uint32_t ld233_normal16;
    uint32_t ld245_normal18;
    uint32_t ld28219;
    uint32_t ld22720;
    uint32_t ld23321;
    uint32_t ld24523;
    uint32_t ld17124;
    uint32_t ld17625;
    uint32_t ld19826;
    uint32_t arg0_filter27;
    _Alignas(16) struct {
        uint8_t gap0[40];
        uint32_t var_m28;
        uint32_t var_m24;
        uint8_t gap30[112];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter27 = arg0;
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
                frame0.var_m28 = 1;
                goto L_bb_4;
L_bb_4:
                frame0.var_m24 = 1;
                ld1454 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1454 + 1);
                goto L_bb_5;
L_bb_5:
                frame0.var_m24 = 0;
                neverd_seh_normal = 1;
                goto L_bb_6_normal;
            } __finally {
                if (!neverd_seh_normal) {
seh_cleanup28:
                    goto seh_cleanup29;
seh_cleanup29:
                    if (((unsigned)frame0.var_m24 == 0)) {
                        goto seh_cleanup30;
                    } else {
                        goto seh_cleanup32;
                    }
seh_cleanup30:
                    goto seh_cleanup31;
seh_cleanup31:
                    goto seh_cleanup_done35;
seh_cleanup32:
                    ld17124 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld17124 != 4)) {
                        goto seh_cleanup33;
                    } else {
                        goto seh_cleanup34;
                    }
seh_cleanup33:
                    ld19826 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld19826 + 1);
                    goto seh_cleanup31;
seh_cleanup34:
                    ld17625 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld17625 + 4);
                    neverd_seh_normal = 1;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_bb_15_local_unwind;
                    #endif
seh_cleanup_done35:;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
L_bb_6_normal:
            neverd_seh_normal = 0;
            ld164_normal5 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)ld164_normal5 == 0)) {
                neverd_seh_normal = 1;
                goto L_bb_14;
            } else {
                goto L_bb_7_normal;
            }
L_bb_7_normal:
            ld171_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld171_normal6 != 4)) {
                goto L_bb_11_normal;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld176_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld176_normal7 + 4);
            neverd_seh_normal = 1;
            goto L_bb_15_local_unwind;
L_bb_11_normal:
            ld198_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld198_normal8 + 1);
            neverd_seh_normal = 1;
            goto L_bb_14;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup37:
                goto seh_cleanup38;
seh_cleanup38:
                if (((unsigned)frame0.var_m28 == 0)) {
                    goto seh_cleanup39;
                } else {
                    goto seh_cleanup41;
                }
seh_cleanup39:
                goto seh_cleanup40;
seh_cleanup40:
                goto seh_cleanup_done45;
seh_cleanup41:
                ld22720 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld22720 != 8)) {
                    goto seh_cleanup42;
                } else {
                    goto seh_cleanup43;
                }
seh_cleanup42:
                ld24523 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld24523 + 1);
                goto seh_cleanup40;
seh_cleanup43:
                ld23321 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld23321 + 4);
                sub_404790();
                goto seh_cleanup44;
seh_cleanup44:
                goto seh_cleanup40;
seh_cleanup_done45:;
            }
        }
L_bb_15_local_unwind:
        ld218_local_unwind9 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld218_local_unwind9 == 0)) {
            goto L_bb_27;
        } else {
            goto L_bb_16_local_unwind;
        }
L_bb_16_local_unwind:
        ld227_local_unwind10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld227_local_unwind10 != 8)) {
            goto L_bb_18_local_unwind;
        } else {
            goto L_bb_17_local_unwind;
        }
L_bb_17_local_unwind:
        ld233_local_unwind11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld233_local_unwind11 + 4);
        sub_404790();
        goto L_bb_27;
L_bb_18_local_unwind:
        ld245_local_unwind13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld245_local_unwind13 + 1);
        goto L_bb_27;
L_bb_14:
        neverd_seh_normal = 0;
        __try {
            frame0.var_m28 = 0;
            neverd_seh_normal = 1;
            goto L_bb_15_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup47:
                goto seh_cleanup48;
seh_cleanup48:
                if (((unsigned)frame0.var_m28 == 0)) {
                    goto seh_cleanup49;
                } else {
                    goto seh_cleanup51;
                }
seh_cleanup49:
                goto seh_cleanup50;
seh_cleanup50:
                goto seh_cleanup_done55;
seh_cleanup51:
                ld22720 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld22720 != 8)) {
                    goto seh_cleanup52;
                } else {
                    goto seh_cleanup53;
                }
seh_cleanup52:
                ld24523 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld24523 + 1);
                goto seh_cleanup50;
seh_cleanup53:
                ld23321 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld23321 + 4);
                sub_404790();
                goto seh_cleanup54;
seh_cleanup54:
                goto seh_cleanup50;
seh_cleanup_done55:;
            }
        }
L_bb_15_normal:
        ld218_normal14 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld218_normal14 == 0)) {
            goto L_bb_27;
        } else {
            goto L_bb_16_normal;
        }
L_bb_16_normal:
        ld227_normal15 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld227_normal15 != 8)) {
            goto L_bb_18_normal;
        } else {
            goto L_bb_17_normal;
        }
L_bb_17_normal:
        ld233_normal16 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld233_normal16 + 4);
        sub_404790();
        goto L_bb_27;
L_bb_18_normal:
        ld245_normal18 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld245_normal18 + 1);
        goto L_bb_27;
    } __except ((int32_t)sub_404B10_seh_filter_4213789((void *)GetExceptionInformation(), &arg0_filter27, &frame0)) {
        goto L_bb_25;
    }
L_bb_25:
    ld28219 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld28219 + 1);
    goto L_bb_27;
L_bb_27:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404C70, 0x404DBB) */
void sub_404C70(uint32_t arg0, uint32_t arg1) {
    void* memptr1364;
    uint32_t ld1375;
    uint32_t ld156_normal6;
    void* memptr162_normal7;
    uint32_t ld163_normal8;
    uint32_t ld168_normal9;
    uint32_t ld176_normal10;
    uint32_t ld195_normal11;
    void* memptr203_normal12;
    uint32_t ld204_normal13;
    uint32_t ld210_normal14;
    uint32_t add211_normal15;
    uint32_t ld218_normal16;
    uint32_t add219_normal17;
    void* memptr26018;
    void* memptr20319;
    uint32_t ld20420;
    void* memptr21721;
    void* memptr16222;
    uint32_t ld16323;
    void* memptr17524;
    uint32_t arg0_filter25;
    _Alignas(16) struct {
        uint8_t gap0[24];
        uint32_t var_m28;
        uint32_t var_m24;
        uint8_t gap20[112];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_25;
        #endif
        __try {
            __try {
                frame0.var_m28 = 1;
                frame0.var_m24 = 1;
                memptr1364 = (void*)arg1;
                ld1375 = *((uint32_t volatile*)(memptr1364));
                *(uint32_t*)memptr1364 = (ld1375 + 1);
                frame0.var_m24 = 0;
                neverd_seh_normal = 1;
                goto L_bb_6_normal;
            } __finally {
                if (!neverd_seh_normal) {
seh_cleanup26:
                    if (((unsigned)frame0.var_m24 == 0)) {
                        goto seh_cleanup27;
                    } else {
                        goto seh_cleanup29;
                    }
seh_cleanup27:
                    goto seh_cleanup28;
seh_cleanup28:
                    goto seh_cleanup_done32;
seh_cleanup29:
                    memptr16222 = (void*)arg0;
                    ld16323 = *(uint32_t *)memptr16222;
                    if (((unsigned)ld16323 == 5)) {
                        goto seh_cleanup30;
                    } else {
                        goto seh_cleanup31;
                    }
seh_cleanup30:
                    *(uint32_t *)memptr16222 = (ld16323 + 5);
                    goto seh_cleanup28;
seh_cleanup31:
                    memptr17524 = (void*)arg1;
                    *(uint32_t *)memptr17524 += 1;
                    goto seh_cleanup28;
seh_cleanup_done32:;
                }
            }
L_bb_6_normal:
            neverd_seh_normal = 0;
            ld156_normal6 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)ld156_normal6 == 0)) {
                goto L_bb_5_finally_after;
            } else {
                goto L_bb_7_normal;
            }
L_bb_7_normal:
            memptr162_normal7 = (void*)arg0;
            ld163_normal8 = *((uint32_t volatile*)(memptr162_normal7));
            if (((unsigned)ld163_normal8 == 5)) {
                goto L_bb_8_normal;
            } else {
                goto L_bb_9_normal;
            }
L_bb_8_normal:
            ld168_normal9 = *((uint32_t volatile*)(memptr162_normal7));
            *(uint32_t*)memptr162_normal7 = (ld168_normal9 + 5);
            goto L_bb_5_finally_after;
L_bb_9_normal:
            ld176_normal10 = *((uint32_t volatile*)(memptr1364));
            *(uint32_t*)memptr1364 = (ld176_normal10 + 1);
            goto L_bb_5_finally_after;
L_bb_5_finally_after:
            frame0.var_m28 = 0;
            neverd_seh_normal = 1;
            goto L_bb_13_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup34:
                if (((unsigned)frame0.var_m28 == 0)) {
                    goto seh_cleanup35;
                } else {
                    goto seh_cleanup37;
                }
seh_cleanup35:
                goto seh_cleanup36;
seh_cleanup36:
                goto seh_cleanup_done40;
seh_cleanup37:
                memptr20319 = (void*)arg0;
                ld20420 = *(uint32_t *)memptr20319;
                if (((unsigned)ld20420 == 10)) {
                    goto seh_cleanup38;
                } else {
                    goto seh_cleanup39;
                }
seh_cleanup38:
                *(uint32_t *)memptr20319 = 0xF;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_25;
                #endif
seh_cleanup39:
                memptr21721 = (void*)arg1;
                *(uint32_t *)memptr21721 += 1;
                goto seh_cleanup36;
seh_cleanup_done40:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_13_normal:
        ld195_normal11 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld195_normal11 == 0)) {
            goto L_bb_25;
        } else {
            goto L_bb_14_normal;
        }
L_bb_14_normal:
        memptr203_normal12 = (void*)arg0;
        ld204_normal13 = *((uint32_t volatile*)(memptr203_normal12));
        if (((unsigned)ld204_normal13 == 10)) {
            goto L_bb_15_normal;
        } else {
            goto L_bb_17_normal;
        }
L_bb_15_normal:
        ld210_normal14 = *((uint32_t volatile*)(memptr203_normal12));
        add211_normal15 = ld210_normal14 + 5;
        *(uint32_t*)memptr203_normal12 = add211_normal15;
        goto L_bb_25;
L_bb_17_normal:
        ld218_normal16 = *((uint32_t volatile*)(memptr1364));
        add219_normal17 = ld218_normal16 + 1;
        *(uint32_t*)memptr1364 = add219_normal17;
        goto L_bb_25;
    } __except ((int32_t)sub_404C70_seh_filter_4214120((void *)GetExceptionInformation(), &arg0_filter25, &frame0)) {
        goto L_bb_24;
    }
L_bb_24:
    memptr26018 = (void*)arg1;
    *(uint32_t *)memptr26018 += 1;
    goto L_bb_25;
L_bb_25:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404DC0, 0x404F0F) */
void sub_404DC0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1374;
    uint32_t ld156_normal5;
    uint32_t ld163_normal6;
    uint32_t ld168_normal7;
    uint32_t ld176_normal8;
    uint32_t ld196_normal9;
    uint32_t ld205_normal10;
    uint32_t ld211_normal11;
    uint32_t ld223_normal13;
    uint32_t add224_normal14;
    uint32_t ld26015;
    uint32_t ld20516;
    uint32_t ld21117;
    uint32_t ld22319;
    uint32_t ld16320;
    uint32_t ld16821;
    uint32_t ld17622;
    uint32_t arg0_filter23;
    _Alignas(16) struct {
        uint8_t gap0[24];
        uint32_t var_m28;
        uint32_t var_m24;
        uint8_t gap20[112];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter23 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_26;
        #endif
        __try {
            __try {
                frame0.var_m28 = 1;
                goto L_bb_4;
L_bb_4:
                frame0.var_m24 = 1;
                ld1374 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1374 + 1);
                goto L_bb_5;
L_bb_5:
                frame0.var_m24 = 0;
                neverd_seh_normal = 1;
                goto L_bb_6_normal;
            } __finally {
                if (!neverd_seh_normal) {
seh_cleanup24:
                    goto seh_cleanup25;
seh_cleanup25:
                    if (((unsigned)frame0.var_m24 == 0)) {
                        goto seh_cleanup26;
                    } else {
                        goto seh_cleanup28;
                    }
seh_cleanup26:
                    goto seh_cleanup27;
seh_cleanup27:
                    goto seh_cleanup_done31;
seh_cleanup28:
                    ld16320 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld16320 != 6)) {
                        goto seh_cleanup29;
                    } else {
                        goto seh_cleanup30;
                    }
seh_cleanup29:
                    ld17622 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld17622 + 1);
                    goto seh_cleanup27;
seh_cleanup30:
                    ld16821 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld16821 + 6);
                    goto seh_cleanup27;
seh_cleanup_done31:;
                }
            }
L_bb_6_normal:
            neverd_seh_normal = 0;
            ld156_normal5 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)ld156_normal5 == 0)) {
                goto L_bb_12;
            } else {
                goto L_bb_7_normal;
            }
L_bb_7_normal:
            ld163_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld163_normal6 != 6)) {
                goto L_bb_9_normal;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld168_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld168_normal7 + 6);
            goto L_bb_12;
L_bb_9_normal:
            ld176_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld176_normal8 + 1);
            goto L_bb_12;
L_bb_12:
            frame0.var_m28 = 0;
            neverd_seh_normal = 1;
            goto L_bb_13_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup33:
                goto seh_cleanup34;
seh_cleanup34:
                if (((unsigned)frame0.var_m28 == 0)) {
                    goto seh_cleanup35;
                } else {
                    goto seh_cleanup37;
                }
seh_cleanup35:
                goto seh_cleanup36;
seh_cleanup36:
                goto seh_cleanup_done41;
seh_cleanup37:
                ld20516 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld20516 != 0xC)) {
                    goto seh_cleanup38;
                } else {
                    goto seh_cleanup39;
                }
seh_cleanup38:
                ld22319 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld22319 + 1);
                goto seh_cleanup36;
seh_cleanup39:
                ld21117 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld21117 + 6);
                sub_404790();
                goto seh_cleanup40;
seh_cleanup40:
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_26;
                #endif
seh_cleanup_done41:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_13_normal:
        ld196_normal9 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld196_normal9 == 0)) {
            goto L_bb_26;
        } else {
            goto L_bb_14_normal;
        }
L_bb_14_normal:
        ld205_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld205_normal10 != 0xC)) {
            goto L_bb_17_normal;
        } else {
            goto L_bb_15_normal;
        }
L_bb_15_normal:
        ld211_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld211_normal11 + 6);
        sub_404790();
        goto L_bb_26;
L_bb_17_normal:
        ld223_normal13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        add224_normal14 = ld223_normal13 + 1;
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = add224_normal14;
        goto L_bb_26;
    } __except ((int32_t)sub_404DC0_seh_filter_4214461((void *)GetExceptionInformation(), &arg0_filter23, &frame0)) {
        goto L_bb_24;
    }
L_bb_24:
    ld26015 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld26015 + 1);
    goto L_bb_26;
L_bb_26:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404F10, 0x4050B8) */
void sub_404F10(uint32_t arg0, uint32_t arg1) {
    void* memptr1644;
    uint32_t ld1655;
    uint32_t ld184_normal6;
    void* memptr190_normal7;
    uint32_t ld191_normal8;
    uint32_t ld196_normal9;
    uint32_t ld204_normal10;
    void* memptr24811;
    uint32_t ld24912;
    uint32_t ld273_normal13;
    void* memptr281_normal14;
    uint32_t ld282_normal15;
    uint32_t ld288_normal16;
    void* memptr295_normal17;
    uint32_t ld296_normal18;
    void* memptr33819;
    void* memptr28120;
    uint32_t ld28221;
    void* memptr29522;
    void* memptr19023;
    uint32_t ld19124;
    void* memptr20325;
    uint32_t arg0_filter38026;
    uint32_t arg0_filter27;
    _Alignas(16) struct {
        uint8_t gap0[20];
        uint32_t var_m2C;
        uint32_t var_m28;
        uint8_t gap1C[116];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter38026 = arg0;
    arg0_filter27 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_32;
        #endif
        __try {
            __try {
                frame0.var_m2C = 1;
                goto L_bb_5;
L_bb_5:
                __try {
                    frame0.var_m28 = 1;
                    memptr1644 = (void*)arg1;
                    ld1655 = *((uint32_t volatile*)(memptr1644));
                    *(uint32_t*)memptr1644 = (ld1655 + 1);
                    frame0.var_m28 = 0;
                    neverd_seh_normal = 1;
                    goto L_bb_7_normal;
                } __finally {
                    if (!neverd_seh_normal) {
seh_cleanup28:
                        if (((unsigned)frame0.var_m28 == 0)) {
                            goto seh_cleanup29;
                        } else {
                            goto seh_cleanup31;
                        }
seh_cleanup29:
                        goto seh_cleanup30;
seh_cleanup30:
                        goto seh_cleanup_done34;
seh_cleanup31:
                        memptr19023 = (void*)arg0;
                        ld19124 = *(uint32_t *)memptr19023;
                        if (((unsigned)ld19124 == 7)) {
                            goto seh_cleanup32;
                        } else {
                            goto seh_cleanup33;
                        }
seh_cleanup32:
                        *(uint32_t *)memptr19023 = (ld19124 + 7);
                        memptr20325 = (void*)arg1;
                        *(uint32_t *)memptr20325 += 1;
                        goto seh_cleanup30;
seh_cleanup33:
                        *(uint32_t *)memptr19023 = (ld19124 + 10);
                        goto seh_cleanup30;
seh_cleanup_done34:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld184_normal6 = *((uint32_t volatile*)(&frame0.var_m28));
                if (((unsigned)ld184_normal6 == 0)) {
                    goto L_bb_18;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                memptr190_normal7 = (void*)arg0;
                ld191_normal8 = *((uint32_t volatile*)(memptr190_normal7));
                ld196_normal9 = *((uint32_t volatile*)(memptr190_normal7));
                if (((unsigned)ld191_normal8 == 7)) {
                    goto L_bb_9_normal;
                } else {
                    goto L_bb_10_normal;
                }
L_bb_9_normal:
                *(uint32_t*)memptr190_normal7 = (ld196_normal9 + 7);
                ld204_normal10 = *((uint32_t volatile*)(memptr1644));
                *(uint32_t*)memptr1644 = (ld204_normal10 + 1);
                goto L_bb_18;
L_bb_10_normal:
                *(uint32_t*)memptr190_normal7 = (ld196_normal9 + 10);
                goto L_bb_18;
            } __except ((int32_t)sub_404F10_seh_filter_4214736((void *)GetExceptionInformation(), &arg0_filter27, &frame0)) {
                goto L_bb_17;
            }
L_bb_17:
            memptr24811 = (void*)arg1;
            ld24912 = *((uint32_t volatile*)(memptr24811));
            *(uint32_t*)memptr24811 = (ld24912 + 1);
            goto L_bb_18;
L_bb_18:
            frame0.var_m2C = 0;
            neverd_seh_normal = 1;
            goto L_bb_20_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup36:
                if (((unsigned)frame0.var_m2C == 0)) {
                    goto seh_cleanup37;
                } else {
                    goto seh_cleanup39;
                }
seh_cleanup37:
                goto seh_cleanup38;
seh_cleanup38:
                goto seh_cleanup_done42;
seh_cleanup39:
                memptr28120 = (void*)arg0;
                ld28221 = *(uint32_t *)memptr28120;
                if (((unsigned)ld28221 == 0x1C)) {
                    goto seh_cleanup40;
                } else {
                    goto seh_cleanup41;
                }
seh_cleanup40:
                *(uint32_t *)memptr28120 = (ld28221 + 7);
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_32;
                #endif
seh_cleanup41:
                memptr29522 = (void*)arg1;
                *(uint32_t *)memptr29522 += 1;
                goto seh_cleanup38;
seh_cleanup_done42:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_20_normal:
        ld273_normal13 = *((uint32_t volatile*)(&frame0.var_m2C));
        if (((unsigned)ld273_normal13 == 0)) {
            goto L_bb_32;
        } else {
            goto L_bb_21_normal;
        }
L_bb_21_normal:
        memptr281_normal14 = (void*)arg0;
        ld282_normal15 = *((uint32_t volatile*)(memptr281_normal14));
        if (((unsigned)ld282_normal15 == 0x1C)) {
            goto L_bb_22_normal;
        } else {
            goto L_bb_24_normal;
        }
L_bb_22_normal:
        ld288_normal16 = *((uint32_t volatile*)(memptr281_normal14));
        *(uint32_t*)memptr281_normal14 = (ld288_normal16 + 7);
        goto L_bb_32;
L_bb_24_normal:
        memptr295_normal17 = (void*)arg1;
        ld296_normal18 = *((uint32_t volatile*)(memptr295_normal17));
        *(uint32_t*)memptr295_normal17 = (ld296_normal18 + 1);
        goto L_bb_32;
    } __except ((int32_t)sub_404F10_seh_filter_4214885((void *)GetExceptionInformation(), &arg0_filter38026, &frame0)) {
        goto L_bb_31;
    }
L_bb_31:
    memptr33819 = (void*)arg1;
    *(uint32_t *)memptr33819 += 1;
    goto L_bb_32;
L_bb_32:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4050C0, 0x40526C) */
void sub_4050C0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1654;
    uint32_t ld184_normal5;
    uint32_t ld191_normal6;
    uint32_t ld196_normal7;
    uint32_t ld204_normal8;
    uint32_t ld212_normal9;
    uint32_t ld24910;
    uint32_t ld274_normal11;
    uint32_t ld283_normal12;
    uint32_t ld289_normal13;
    uint32_t ld301_normal15;
    uint32_t ld33816;
    uint32_t ld28317;
    uint32_t ld28918;
    uint32_t ld30120;
    uint32_t ld19121;
    uint32_t ld19622;
    uint32_t ld20423;
    uint32_t ld21224;
    uint32_t arg0_filter37625;
    uint32_t arg0_filter26;
    _Alignas(16) struct {
        uint8_t gap0[20];
        uint32_t var_m2C;
        uint32_t var_m28;
        uint8_t gap1C[116];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter37625 = arg0;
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_33;
        #endif
        __try {
            __try {
                frame0.var_m2C = 1;
                goto L_bb_5;
L_bb_5:
                __try {
                    frame0.var_m28 = 1;
                    ld1654 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1654 + 1);
                    goto L_bb_6;
L_bb_6:
                    frame0.var_m28 = 0;
                    neverd_seh_normal = 1;
                    goto L_bb_7_normal;
                } __finally {
                    if (!neverd_seh_normal) {
seh_cleanup27:
                        goto seh_cleanup28;
seh_cleanup28:
                        if (((unsigned)frame0.var_m28 == 0)) {
                            goto seh_cleanup29;
                        } else {
                            goto seh_cleanup31;
                        }
seh_cleanup29:
                        goto seh_cleanup30;
seh_cleanup30:
                        goto seh_cleanup_done34;
seh_cleanup31:
                        ld19121 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld19121 != 8)) {
                            goto seh_cleanup32;
                        } else {
                            goto seh_cleanup33;
                        }
seh_cleanup32:
                        ld21224 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld21224 + 10);
                        goto seh_cleanup30;
seh_cleanup33:
                        ld19622 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld19622 + 8);
                        ld20423 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld20423 + 1);
                        goto seh_cleanup30;
seh_cleanup_done34:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld184_normal5 = *((uint32_t volatile*)(&frame0.var_m28));
                if (((unsigned)ld184_normal5 == 0)) {
                    goto L_bb_19;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld191_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld191_normal6 != 8)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                ld196_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld196_normal7 + 8);
                ld204_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld204_normal8 + 1);
                goto L_bb_19;
L_bb_10_normal:
                ld212_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld212_normal9 + 10);
                goto L_bb_19;
            } __except ((int32_t)sub_4050C0_seh_filter_4215168((void *)GetExceptionInformation(), &arg0_filter26, &frame0)) {
                goto L_bb_17;
            }
L_bb_17:
            ld24910 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld24910 + 1);
            goto L_bb_19;
L_bb_19:
            frame0.var_m2C = 0;
            neverd_seh_normal = 1;
            goto L_bb_20_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup36:
                goto seh_cleanup37;
seh_cleanup37:
                if (((unsigned)frame0.var_m2C == 0)) {
                    goto seh_cleanup38;
                } else {
                    goto seh_cleanup40;
                }
seh_cleanup38:
                goto seh_cleanup39;
seh_cleanup39:
                goto seh_cleanup_done44;
seh_cleanup40:
                ld28317 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld28317 != 0x20)) {
                    goto seh_cleanup41;
                } else {
                    goto seh_cleanup42;
                }
seh_cleanup41:
                ld30120 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld30120 + 1);
                goto seh_cleanup39;
seh_cleanup42:
                ld28918 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld28918 + 8);
                sub_404790();
                goto seh_cleanup43;
seh_cleanup43:
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_33;
                #endif
seh_cleanup_done44:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_20_normal:
        ld274_normal11 = *((uint32_t volatile*)(&frame0.var_m2C));
        if (((unsigned)ld274_normal11 == 0)) {
            goto L_bb_33;
        } else {
            goto L_bb_21_normal;
        }
L_bb_21_normal:
        ld283_normal12 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld283_normal12 != 0x20)) {
            goto L_bb_24_normal;
        } else {
            goto L_bb_22_normal;
        }
L_bb_22_normal:
        ld289_normal13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld289_normal13 + 8);
        sub_404790();
        goto L_bb_33;
L_bb_24_normal:
        ld301_normal15 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld301_normal15 + 1);
        goto L_bb_33;
    } __except ((int32_t)sub_4050C0_seh_filter_4215322((void *)GetExceptionInformation(), &arg0_filter37625, &frame0)) {
        goto L_bb_31;
    }
L_bb_31:
    ld33816 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld33816 + 1);
    goto L_bb_33;
L_bb_33:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405270, 0x405418) */
void sub_405270(uint32_t arg0, uint32_t arg1) {
    void* memptr1654;
    uint32_t ld1665;
    uint32_t ld185_normal6;
    void* memptr191_normal7;
    uint32_t ld192_normal8;
    uint32_t ld197_normal9;
    uint32_t ld205_normal10;
    void* memptr25511;
    uint32_t ld25612;
    uint32_t ld280_normal13;
    void* memptr288_normal14;
    uint32_t ld289_normal15;
    uint32_t ld295_normal16;
    void* memptr302_normal17;
    uint32_t ld303_normal18;
    void* memptr33919;
    void* memptr28820;
    uint32_t ld28921;
    void* memptr30222;
    void* memptr19123;
    uint32_t ld19224;
    void* memptr20425;
    uint32_t arg0_filter38126;
    uint32_t arg0_filter27;
    _Alignas(16) struct {
        uint8_t gap0[20];
        uint32_t var_m2C;
        uint32_t var_m28;
        uint8_t gap1C[116];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter38126 = arg0;
    arg0_filter27 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_32;
        #endif
        __try {
            __try {
                frame0.var_m2C = 1;
                goto L_bb_5;
L_bb_5:
                __try {
                    frame0.var_m28 = 1;
                    memptr1654 = (void*)arg1;
                    ld1665 = *((uint32_t volatile*)(memptr1654));
                    *(uint32_t*)memptr1654 = (ld1665 + 1);
                    frame0.var_m28 = 0;
                    neverd_seh_normal = 1;
                    goto L_bb_7_normal;
                } __finally {
                    if (!neverd_seh_normal) {
seh_cleanup28:
                        if (((unsigned)frame0.var_m28 == 0)) {
                            goto seh_cleanup29;
                        } else {
                            goto seh_cleanup31;
                        }
seh_cleanup29:
                        goto seh_cleanup30;
seh_cleanup30:
                        goto seh_cleanup_done34;
seh_cleanup31:
                        memptr19123 = (void*)arg0;
                        ld19224 = *(uint32_t *)memptr19123;
                        if (((unsigned)ld19224 == 9)) {
                            goto seh_cleanup32;
                        } else {
                            goto seh_cleanup33;
                        }
seh_cleanup32:
                        *(uint32_t *)memptr19123 = (ld19224 + 9);
                        memptr20425 = (void*)arg1;
                        *(uint32_t *)memptr20425 += 1;
                        goto seh_cleanup30;
seh_cleanup33:
                        *(uint32_t *)memptr19123 = (ld19224 + 10);
                        goto seh_cleanup30;
seh_cleanup_done34:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld185_normal6 = *((uint32_t volatile*)(&frame0.var_m28));
                if (((unsigned)ld185_normal6 == 0)) {
                    goto L_bb_18;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                memptr191_normal7 = (void*)arg0;
                ld192_normal8 = *((uint32_t volatile*)(memptr191_normal7));
                ld197_normal9 = *((uint32_t volatile*)(memptr191_normal7));
                if (((unsigned)ld192_normal8 == 9)) {
                    goto L_bb_9_normal;
                } else {
                    goto L_bb_10_normal;
                }
L_bb_9_normal:
                *(uint32_t*)memptr191_normal7 = (ld197_normal9 + 9);
                ld205_normal10 = *((uint32_t volatile*)(memptr1654));
                *(uint32_t*)memptr1654 = (ld205_normal10 + 1);
                goto L_bb_18;
L_bb_10_normal:
                *(uint32_t*)memptr191_normal7 = (ld197_normal9 + 10);
                goto L_bb_18;
            } __except ((int32_t)sub_405270_seh_filter_4215600((void *)GetExceptionInformation(), &arg0_filter27, &frame0)) {
                goto L_bb_17;
            }
L_bb_17:
            memptr25511 = (void*)arg1;
            ld25612 = *((uint32_t volatile*)(memptr25511));
            *(uint32_t*)memptr25511 = (ld25612 + 1);
            goto L_bb_18;
L_bb_18:
            frame0.var_m2C = 0;
            neverd_seh_normal = 1;
            goto L_bb_20_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup36:
                if (((unsigned)frame0.var_m2C == 0)) {
                    goto seh_cleanup37;
                } else {
                    goto seh_cleanup39;
                }
seh_cleanup37:
                goto seh_cleanup38;
seh_cleanup38:
                goto seh_cleanup_done42;
seh_cleanup39:
                memptr28820 = (void*)arg0;
                ld28921 = *(uint32_t *)memptr28820;
                if (((unsigned)ld28921 == 0x24)) {
                    goto seh_cleanup40;
                } else {
                    goto seh_cleanup41;
                }
seh_cleanup40:
                *(uint32_t *)memptr28820 = 0x2D;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_32;
                #endif
seh_cleanup41:
                memptr30222 = (void*)arg1;
                *(uint32_t *)memptr30222 += 1;
                goto seh_cleanup38;
seh_cleanup_done42:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_20_normal:
        ld280_normal13 = *((uint32_t volatile*)(&frame0.var_m2C));
        if (((unsigned)ld280_normal13 == 0)) {
            goto L_bb_32;
        } else {
            goto L_bb_21_normal;
        }
L_bb_21_normal:
        memptr288_normal14 = (void*)arg0;
        ld289_normal15 = *((uint32_t volatile*)(memptr288_normal14));
        if (((unsigned)ld289_normal15 == 0x24)) {
            goto L_bb_22_normal;
        } else {
            goto L_bb_24_normal;
        }
L_bb_22_normal:
        ld295_normal16 = *((uint32_t volatile*)(memptr288_normal14));
        *(uint32_t*)memptr288_normal14 = (ld295_normal16 + 9);
        goto L_bb_32;
L_bb_24_normal:
        memptr302_normal17 = (void*)arg1;
        ld303_normal18 = *((uint32_t volatile*)(memptr302_normal17));
        *(uint32_t*)memptr302_normal17 = (ld303_normal18 + 1);
        goto L_bb_32;
    } __except ((int32_t)sub_405270_seh_filter_4215750((void *)GetExceptionInformation(), &arg0_filter38126, &frame0)) {
        goto L_bb_31;
    }
L_bb_31:
    memptr33919 = (void*)arg1;
    *(uint32_t *)memptr33919 += 1;
    goto L_bb_32;
L_bb_32:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405420, 0x4055CC) */
void sub_405420(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1674;
    uint32_t ld187_normal5;
    uint32_t ld194_normal6;
    uint32_t ld199_normal7;
    uint32_t ld211_normal9;
    uint32_t ld219_normal10;
    uint32_t ld25611;
    uint32_t ld280_normal12;
    uint32_t ld289_normal13;
    uint32_t ld295_normal14;
    uint32_t ld303_normal15;
    uint32_t ld34016;
    uint32_t ld28917;
    uint32_t ld29518;
    uint32_t ld30319;
    uint32_t ld19420;
    uint32_t ld19921;
    uint32_t ld21123;
    uint32_t ld21924;
    uint32_t arg0_filter37925;
    uint32_t arg0_filter26;
    _Alignas(16) struct {
        uint8_t gap0[20];
        uint32_t var_m2C;
        uint32_t var_m28;
        uint8_t gap1C[116];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter37925 = arg0;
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_bb_33;
        #endif
        __try {
            __try {
                frame0.var_m2C = 1;
                goto L_bb_5;
L_bb_5:
                __try {
                    frame0.var_m28 = 1;
                    ld1674 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1674 + 1);
                    goto L_bb_6;
L_bb_6:
                    frame0.var_m28 = 0;
                    neverd_seh_normal = 1;
                    goto L_bb_7_normal;
                } __finally {
                    if (!neverd_seh_normal) {
seh_cleanup27:
                        goto seh_cleanup28;
seh_cleanup28:
                        if (((unsigned)frame0.var_m28 == 0)) {
                            goto seh_cleanup29;
                        } else {
                            goto seh_cleanup31;
                        }
seh_cleanup29:
                        goto seh_cleanup30;
seh_cleanup30:
                        goto seh_cleanup_done35;
seh_cleanup31:
                        ld19420 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld19420 != 10)) {
                            goto seh_cleanup32;
                        } else {
                            goto seh_cleanup33;
                        }
seh_cleanup32:
                        ld21924 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld21924 + 10);
                        goto seh_cleanup30;
seh_cleanup33:
                        ld19921 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld19921 + 10);
                        sub_404790();
                        goto seh_cleanup34;
seh_cleanup34:
                        ld21123 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld21123 + 1);
                        goto seh_cleanup30;
seh_cleanup_done35:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld187_normal5 = *((uint32_t volatile*)(&frame0.var_m28));
                if (((unsigned)ld187_normal5 == 0)) {
                    goto L_bb_19;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld194_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld194_normal6 != 10)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                ld199_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld199_normal7 + 10);
                sub_404790();
                goto L_bb_9_normal_seh_cont;
L_bb_9_normal_seh_cont:
                ld211_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld211_normal9 + 1);
                goto L_bb_19;
L_bb_10_normal:
                ld219_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld219_normal10 + 10);
                goto L_bb_19;
            } __except ((int32_t)sub_405420_seh_filter_4216037((void *)GetExceptionInformation(), &arg0_filter26, &frame0)) {
                goto L_bb_17;
            }
L_bb_17:
            ld25611 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld25611 + 1);
            goto L_bb_19;
L_bb_19:
            frame0.var_m2C = 0;
            neverd_seh_normal = 1;
            goto L_bb_20_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup37:
                goto seh_cleanup38;
seh_cleanup38:
                if (((unsigned)frame0.var_m2C == 0)) {
                    goto seh_cleanup39;
                } else {
                    goto seh_cleanup41;
                }
seh_cleanup39:
                goto seh_cleanup40;
seh_cleanup40:
                goto seh_cleanup_done44;
seh_cleanup41:
                ld28917 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld28917 != 0x28)) {
                    goto seh_cleanup42;
                } else {
                    goto seh_cleanup43;
                }
seh_cleanup42:
                ld30319 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld30319 + 1);
                goto seh_cleanup40;
seh_cleanup43:
                ld29518 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld29518 + 10);
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_33;
                #endif
seh_cleanup_done44:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_20_normal:
        ld280_normal12 = *((uint32_t volatile*)(&frame0.var_m2C));
        if (((unsigned)ld280_normal12 == 0)) {
            goto L_bb_33;
        } else {
            goto L_bb_21_normal;
        }
L_bb_21_normal:
        ld289_normal13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld289_normal13 != 0x28)) {
            goto L_bb_24_normal;
        } else {
            goto L_bb_22_normal;
        }
L_bb_22_normal:
        ld295_normal14 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld295_normal14 + 10);
        goto L_bb_33;
L_bb_24_normal:
        ld303_normal15 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld303_normal15 + 1);
        goto L_bb_33;
    } __except ((int32_t)sub_405420_seh_filter_4216186((void *)GetExceptionInformation(), &arg0_filter37925, &frame0)) {
        goto L_bb_31;
    }
L_bb_31:
    ld34016 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld34016 + 1);
    goto L_bb_33;
L_bb_33:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4055D0, 0x405AC2) */
uint32_t sub_4055D0() {
    uint32_t call0;
    uint32_t ld4401;
    uint32_t call4653;
    uint32_t ld4774;
    uint32_t call4975;
    uint32_t call5046;
    uint32_t call5127;
    uint32_t ld5278;
    uint32_t call55410;
    uint32_t ld56611;
    uint32_t call58812;
    uint32_t call59513;
    uint32_t call60314;
    uint32_t ld61815;
    uint32_t call64517;
    uint32_t ld65718;
    uint32_t call67919;
    uint32_t call68620;
    uint32_t call69421;
    uint32_t ld70922;
    uint32_t call73624;
    uint32_t ld74825;
    uint32_t call77026;
    uint32_t call77727;
    uint32_t call78528;
    uint32_t ld80029;
    uint32_t call82731;
    uint32_t ld83932;
    uint32_t call86133;
    uint32_t call86834;
    uint32_t call87635;
    uint32_t ld89136;
    uint32_t call91838;
    uint32_t ld93039;
    uint32_t call95240;
    uint32_t call95941;
    uint32_t call96742;
    uint32_t ld98243;
    uint32_t call100945;
    uint32_t ld102146;
    uint32_t call104347;
    uint32_t call105048;
    uint32_t call105849;
    uint32_t ld107350;
    uint32_t call110052;
    uint32_t ld111253;
    uint32_t call113454;
    uint32_t call114155;
    uint32_t call114956;
    uint32_t ld116457;
    uint32_t call119159;
    uint32_t ld120360;
    uint32_t call122561;
    uint32_t call123262;
    uint32_t call124063;
    uint32_t ld125564;
    uint32_t call128266;
    uint32_t ld129467;
    uint32_t call131668;
    uint32_t call132369;
    uint32_t EAX_93_070;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m3C;
        uint32_t var_m38;
        uint8_t gapC[16];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

L_frame_setup:
    frame0.var_m24 = 0;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD14U);
    call0 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD14U), 0);
    frame0.var_m20 = 0;
    goto L_bb_2;
L_bb_2:
    __try {
        ld4401 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m38 = ld4401;
        frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_4047B0((uint32_t)(uintptr_t)(&frame0.var_m20), ld4401);
        goto L_bb_5;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_4;
    }
L_bb_4:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD24U);
    call4653 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD24U), 0);
    goto L_bb_5;
L_bb_5:
    ld4774 = frame0.var_m20;
    if (((unsigned)ld4774 == 2)) {
        goto L_bb_7;
    } else {
        goto L_bb_6;
    }
L_bb_6:
    frame0.var_m38 = ld4774;
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD3CU);
    call4975 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD3CU), ld4774);
    goto L_bb_8;
L_bb_7:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD50U);
    call5046 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD50U), 0);
    goto L_bb_8;
L_bb_8:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD5CU);
    call5127 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD5CU), 0);
    frame0.var_m20 = 0;
    goto L_bb_9;
L_bb_9:
    __try {
        ld5278 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m38 = ld5278;
        frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_4048B0((uint32_t)(uintptr_t)(&frame0.var_m20), ld5278);
        goto L_bb_12;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_11;
    }
L_bb_11:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD6CU);
    call55410 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD6CU), 0);
    goto L_bb_12;
L_bb_12:
    ld56611 = frame0.var_m20;
    if (((unsigned)ld56611 == 2)) {
        goto L_bb_14;
    } else {
        goto L_bb_13;
    }
L_bb_13:
    frame0.var_m38 = ld56611;
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD84U);
    call58812 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD84U), ld56611);
    goto L_bb_15;
L_bb_14:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD98U);
    call59513 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD98U), 0);
    goto L_bb_15;
L_bb_15:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDA4U);
    call60314 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDA4U), 0);
    frame0.var_m20 = 0;
    goto L_bb_16;
L_bb_16:
    __try {
        ld61815 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m38 = ld61815;
        frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_4049B0((uint32_t)(uintptr_t)(&frame0.var_m20), ld61815);
        goto L_bb_19;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_18;
    }
L_bb_18:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDB4U);
    call64517 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDB4U), 0);
    goto L_bb_19;
L_bb_19:
    ld65718 = frame0.var_m20;
    if (((unsigned)ld65718 == 9)) {
        goto L_bb_21;
    } else {
        goto L_bb_20;
    }
L_bb_20:
    frame0.var_m38 = ld65718;
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDCCU);
    call67919 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDCCU), ld65718);
    goto L_bb_22;
L_bb_21:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDE0U);
    call68620 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDE0U), 0);
    goto L_bb_22;
L_bb_22:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDECU);
    call69421 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDECU), 0);
    frame0.var_m20 = 0;
    goto L_bb_23;
L_bb_23:
    __try {
        ld70922 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m38 = ld70922;
        frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404B10((uint32_t)(uintptr_t)(&frame0.var_m20), ld70922);
        goto L_bb_26;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_25;
    }
L_bb_25:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDFCU);
    call73624 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDFCU), 0);
    goto L_bb_26;
L_bb_26:
    ld74825 = frame0.var_m20;
    if (((unsigned)ld74825 == 0xC)) {
        goto L_bb_28;
    } else {
        goto L_bb_27;
    }
L_bb_27:
    frame0.var_m38 = ld74825;
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE14U);
    call77026 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE14U), ld74825);
    goto L_bb_29;
L_bb_28:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE28U);
    call77727 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE28U), 0);
    goto L_bb_29;
L_bb_29:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE34U);
    call78528 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE34U), 0);
    frame0.var_m20 = 0;
    goto L_bb_30;
L_bb_30:
    __try {
        ld80029 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m38 = ld80029;
        frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404C70((uint32_t)(uintptr_t)(&frame0.var_m20), ld80029);
        goto L_bb_33;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_32;
    }
L_bb_32:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE44U);
    call82731 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE44U), 0);
    goto L_bb_33;
L_bb_33:
    ld83932 = frame0.var_m20;
    if (((unsigned)ld83932 == 0xF)) {
        goto L_bb_35;
    } else {
        goto L_bb_34;
    }
L_bb_34:
    frame0.var_m38 = ld83932;
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE5CU);
    call86133 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE5CU), ld83932);
    goto L_bb_36;
L_bb_35:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE70U);
    call86834 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE70U), 0);
    goto L_bb_36;
L_bb_36:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE7CU);
    call87635 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE7CU), 0);
    frame0.var_m20 = 0;
    goto L_bb_37;
L_bb_37:
    __try {
        ld89136 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m38 = ld89136;
        frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404DC0((uint32_t)(uintptr_t)(&frame0.var_m20), ld89136);
        goto L_bb_40;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_39;
    }
L_bb_39:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE8CU);
    call91838 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE8CU), 0);
    goto L_bb_40;
L_bb_40:
    ld93039 = frame0.var_m20;
    if (((unsigned)ld93039 == 0x12)) {
        goto L_bb_42;
    } else {
        goto L_bb_41;
    }
L_bb_41:
    frame0.var_m38 = ld93039;
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBEA4U);
    call95240 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBEA4U), ld93039);
    goto L_bb_43;
L_bb_42:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBEB8U);
    call95941 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBEB8U), 0);
    goto L_bb_43;
L_bb_43:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBEC4U);
    call96742 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBEC4U), 0);
    frame0.var_m20 = 0;
    goto L_bb_44;
L_bb_44:
    __try {
        ld98243 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m38 = ld98243;
        frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404F10((uint32_t)(uintptr_t)(&frame0.var_m20), ld98243);
        goto L_bb_47;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_46;
    }
L_bb_46:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBED4U);
    call100945 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBED4U), 0);
    goto L_bb_47;
L_bb_47:
    ld102146 = frame0.var_m20;
    if (((unsigned)ld102146 == 0x23)) {
        goto L_bb_49;
    } else {
        goto L_bb_48;
    }
L_bb_48:
    frame0.var_m38 = ld102146;
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBEECU);
    call104347 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBEECU), ld102146);
    goto L_bb_50;
L_bb_49:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF00U);
    call105048 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF00U), 0);
    goto L_bb_50;
L_bb_50:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF0CU);
    call105849 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF0CU), 0);
    frame0.var_m20 = 0;
    goto L_bb_51;
L_bb_51:
    __try {
        ld107350 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m38 = ld107350;
        frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_4050C0((uint32_t)(uintptr_t)(&frame0.var_m20), ld107350);
        goto L_bb_54;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_53;
    }
L_bb_53:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF1CU);
    call110052 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF1CU), 0);
    goto L_bb_54;
L_bb_54:
    ld111253 = frame0.var_m20;
    if (((unsigned)ld111253 == 0x28)) {
        goto L_bb_56;
    } else {
        goto L_bb_55;
    }
L_bb_55:
    frame0.var_m38 = ld111253;
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF34U);
    call113454 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF34U), ld111253);
    goto L_bb_57;
L_bb_56:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF48U);
    call114155 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF48U), 0);
    goto L_bb_57;
L_bb_57:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF54U);
    call114956 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF54U), 0);
    frame0.var_m20 = 0;
    goto L_bb_58;
L_bb_58:
    __try {
        ld116457 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m38 = ld116457;
        frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_405270((uint32_t)(uintptr_t)(&frame0.var_m20), ld116457);
        goto L_bb_61;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_60;
    }
L_bb_60:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF64U);
    call119159 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF64U), 0);
    goto L_bb_61;
L_bb_61:
    ld120360 = frame0.var_m20;
    if (((unsigned)ld120360 == 0x2D)) {
        goto L_bb_63;
    } else {
        goto L_bb_62;
    }
L_bb_62:
    frame0.var_m38 = ld120360;
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF7CU);
    call122561 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF7CU), ld120360);
    goto L_bb_64;
L_bb_63:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF90U);
    call123262 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF90U), 0);
    goto L_bb_64;
L_bb_64:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF9CU);
    call124063 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF9CU), 0);
    frame0.var_m20 = 0;
    goto L_bb_65;
L_bb_65:
    __try {
        ld125564 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m38 = ld125564;
        frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_405420((uint32_t)(uintptr_t)(&frame0.var_m20), ld125564);
        goto L_bb_68;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_67;
    }
L_bb_67:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFACU);
    call128266 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFACU), 0);
    goto L_bb_68;
L_bb_68:
    ld129467 = frame0.var_m20;
    if (((unsigned)ld129467 == 0x32)) {
        goto L_bb_70;
    } else {
        goto L_bb_69;
    }
L_bb_69:
    frame0.var_m38 = ld129467;
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFC4U);
    call131668 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFC4U), ld129467);
    EAX_93_070 = call131668;
    goto L_bb_71;
L_bb_70:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFD8U);
    call132369 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFD8U), 0);
    EAX_93_070 = call132369;
    goto L_bb_71;
L_bb_71:
    return EAX_93_070;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405AE0, 0x405BBC) */
void sub_405AE0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld772;
    uint32_t ld96_normal4;
    uint32_t ld968;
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
                ld772 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld772 + 1);
                neverd_seh_normal = 1;
                goto L_bb_6_normal;
            } __finally {
                if (!neverd_seh_normal) {
                    frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFE4U);
                    sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFE4U), 0);
                    ld968 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld968 + 1);
                }
            }
L_bb_6_normal:
            neverd_seh_normal = 0;
            frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFE4U);
            sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFE4U), 0);
            goto L_bb_6_normal_seh_cont;
L_bb_6_normal_seh_cont:
            ld96_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld96_normal4 + 1);
            neverd_seh_normal = 1;
            goto L_bb_9_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFF4U);
                sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFF4U), 0);
            }
        }
L_bb_9_normal:
        frame0.var_m30 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFF4U);
        sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFF4U), 0);
        goto L_bb_14;
    } __except ((int32_t)sub_405AE0_seh_filter_4217731((void *)GetExceptionInformation(), &arg0_filter9, &frame0.var_m30)) {
        goto L_bb_14;
    }
L_bb_14:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405BC0, 0x405C9F) */
uint32_t sub_405BC0() {
    uint32_t ld540;
    uint32_t ld581;
    uint32_t ld722;
    uint32_t ld733;
    uint32_t EAX_13_04;
    uint32_t var_m20;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    { uint32_t image_bits5 = 1;
        for (unsigned image_byte6 = 0; image_byte6 < 4; ++image_byte6)
            ((volatile uint8_t*)(unk_400000 + 50620))[image_byte6] = ((const uint8_t*)&image_bits5)[image_byte6];
    }
    goto L_bb_2;
L_bb_2:
    neverd_seh_normal = 0;
    __try {
        ld540 = 0;
        for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
            ((uint8_t*)&ld540)[image_byte7] = ((volatile uint8_t*)(unk_400000 + 50620))[image_byte7];
        if (((unsigned)ld540 == 0)) {
            neverd_seh_normal = 1;
            goto L_bb_14;
        } else {
            goto L_bb_4;
        }
L_bb_4:
        __try {
            ld581 = 0;
            for (unsigned image_byte8 = 0; image_byte8 < 4; ++image_byte8)
                ((uint8_t*)&ld581)[image_byte8] = ((volatile uint8_t*)(unk_400000 + 50620))[image_byte8];
            if (((unsigned)ld581 == 10)) {
                goto L_bb_5;
            } else {
                neverd_seh_normal = 1;
                goto L_bb_7;
            }
L_bb_5:
            var_m20 = 1;
            neverd_seh_normal = 1;
            goto L_bb_12_local_unwind;
        } __finally {
            if (!neverd_seh_normal) {
                { uint32_t image_bits18 = 0;
                    for (unsigned image_byte19 = 0; image_byte19 < 4; ++image_byte19)
                        ((volatile uint8_t*)(unk_400000 + 50620))[image_byte19] = ((const uint8_t*)&image_bits18)[image_byte19];
                }
            }
        }
L_bb_12_local_unwind:
        neverd_seh_normal = 0;
        { uint32_t image_bits9 = 0;
            for (unsigned image_byte10 = 0; image_byte10 < 4; ++image_byte10)
                ((volatile uint8_t*)(unk_400000 + 50620))[image_byte10] = ((const uint8_t*)&image_bits9)[image_byte10];
        }
        neverd_seh_normal = 1;
        goto L_bb_15_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits20 = 10;
                for (unsigned image_byte21 = 0; image_byte21 < 4; ++image_byte21)
                    ((volatile uint8_t*)(unk_400000 + 50620))[image_byte21] = ((const uint8_t*)&image_bits20)[image_byte21];
            }
        }
    }
L_bb_15_local_unwind:
    { uint32_t image_bits11 = 10;
        for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
            ((volatile uint8_t*)(unk_400000 + 50620))[image_byte12] = ((const uint8_t*)&image_bits11)[image_byte12];
    }
    ld722 = var_m20;
    EAX_13_04 = ld722;
    goto L_bb_17;
L_bb_7:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld733 = 0;
            for (unsigned image_byte13 = 0; image_byte13 < 4; ++image_byte13)
                ((uint8_t*)&ld733)[image_byte13] = ((volatile uint8_t*)(unk_400000 + 50620))[image_byte13];
            if (((unsigned)ld733 == 1)) {
                neverd_seh_normal = 1;
                goto L_bb_2_backedge;
            } else {
                neverd_seh_normal = 1;
                goto L_bb_2_backedge;
            }
        } __finally {
            if (!neverd_seh_normal) {
                { uint32_t image_bits22 = 0;
                    for (unsigned image_byte23 = 0; image_byte23 < 4; ++image_byte23)
                        ((volatile uint8_t*)(unk_400000 + 50620))[image_byte23] = ((const uint8_t*)&image_bits22)[image_byte23];
                }
            }
        }
L_bb_2_backedge:
        neverd_seh_normal = 0;
        { uint32_t image_bits14 = 0;
            for (unsigned image_byte15 = 0; image_byte15 < 4; ++image_byte15)
                ((volatile uint8_t*)(unk_400000 + 50620))[image_byte15] = ((const uint8_t*)&image_bits14)[image_byte15];
        }
        neverd_seh_normal = 1;
        goto L_bb_2;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits24 = 10;
                for (unsigned image_byte25 = 0; image_byte25 < 4; ++image_byte25)
                    ((volatile uint8_t*)(unk_400000 + 50620))[image_byte25] = ((const uint8_t*)&image_bits24)[image_byte25];
            }
        }
    }
L_bb_14:
    { uint32_t image_bits16 = 10;
        for (unsigned image_byte17 = 0; image_byte17 < 4; ++image_byte17)
            ((volatile uint8_t*)(unk_400000 + 50620))[image_byte17] = ((const uint8_t*)&image_bits16)[image_byte17];
    }
    EAX_13_04 = 0;
    goto L_bb_17;
L_bb_17:
    return EAX_13_04;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405CA0, 0x405D3E) */
void sub_405CA0(uint32_t arg0) {
    uint32_t ld430;
    void* memptr54_normal1;
    void* memptr542;
    uint32_t var_m20;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        var_m20 = 0;
        goto L_bb_3;
L_bb_3:
        __try {
            ld430 = *((uint32_t volatile*)(&var_m20));
            *(volatile uint8_t*)((void*)ld430) = 0;
            neverd_seh_normal = 1;
            goto L_bb_8_normal;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_8_normal;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr542 = (void*)arg0;
            *(uint32_t *)memptr542 += 1;
        }
    }
L_bb_8_normal:
    memptr54_normal1 = (void*)arg0;
    *(uint32_t *)memptr54_normal1 += 1;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405D40, 0x405E4B) */
uint32_t sub_405D40() {
    uint32_t ld570;
    uint32_t ld611;
    uint32_t ld752;
    uint32_t ld763;
    uint32_t EAX_17_04;
    uint32_t var_m20;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    { uint32_t image_bits5 = 1;
        for (unsigned image_byte6 = 0; image_byte6 < 4; ++image_byte6)
            ((volatile uint8_t*)(unk_400000 + 50620))[image_byte6] = ((const uint8_t*)&image_bits5)[image_byte6];
    }
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld570 = 0;
            for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
                ((uint8_t*)&ld570)[image_byte7] = ((volatile uint8_t*)(unk_400000 + 50620))[image_byte7];
            if (((unsigned)ld570 == 0)) {
                neverd_seh_normal = 1;
                goto L_bb_18;
            } else {
                goto L_bb_5;
            }
L_bb_5:
            __try {
                ld611 = 0;
                for (unsigned image_byte8 = 0; image_byte8 < 4; ++image_byte8)
                    ((uint8_t*)&ld611)[image_byte8] = ((volatile uint8_t*)(unk_400000 + 50620))[image_byte8];
                if (((unsigned)ld611 == 10)) {
                    goto L_bb_6;
                } else {
                    neverd_seh_normal = 1;
                    goto L_bb_8;
                }
L_bb_6:
                var_m20 = 1;
                neverd_seh_normal = 1;
                goto L_bb_13_local_unwind;
            } __finally {
                if (!neverd_seh_normal) {
                    { uint32_t image_bits18 = 0;
                        for (unsigned image_byte19 = 0; image_byte19 < 4; ++image_byte19)
                            ((volatile uint8_t*)(unk_400000 + 50620))[image_byte19] = ((const uint8_t*)&image_bits18)[image_byte19];
                    }
                }
            }
L_bb_13_local_unwind:
            neverd_seh_normal = 0;
            { uint32_t image_bits9 = 0;
                for (unsigned image_byte10 = 0; image_byte10 < 4; ++image_byte10)
                    ((volatile uint8_t*)(unk_400000 + 50620))[image_byte10] = ((const uint8_t*)&image_bits9)[image_byte10];
            }
            neverd_seh_normal = 1;
            goto L_bb_19_local_unwind;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_18;
        }
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits20 = 10;
                for (unsigned image_byte21 = 0; image_byte21 < 4; ++image_byte21)
                    ((volatile uint8_t*)(unk_400000 + 50620))[image_byte21] = ((const uint8_t*)&image_bits20)[image_byte21];
            }
        }
    }
L_bb_19_local_unwind:
    { uint32_t image_bits11 = 10;
        for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
            ((volatile uint8_t*)(unk_400000 + 50620))[image_byte12] = ((const uint8_t*)&image_bits11)[image_byte12];
    }
    ld752 = var_m20;
    EAX_17_04 = ld752;
    goto L_bb_21;
L_bb_8:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                ld763 = 0;
                for (unsigned image_byte13 = 0; image_byte13 < 4; ++image_byte13)
                    ((uint8_t*)&ld763)[image_byte13] = ((volatile uint8_t*)(unk_400000 + 50620))[image_byte13];
                if (((unsigned)ld763 == 1)) {
                    neverd_seh_normal = 1;
                    goto L_bb_3_backedge;
                } else {
                    neverd_seh_normal = 1;
                    goto L_bb_3_backedge;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    { uint32_t image_bits22 = 0;
                        for (unsigned image_byte23 = 0; image_byte23 < 4; ++image_byte23)
                            ((volatile uint8_t*)(unk_400000 + 50620))[image_byte23] = ((const uint8_t*)&image_bits22)[image_byte23];
                    }
                }
            }
L_bb_3_backedge:
            neverd_seh_normal = 0;
            { uint32_t image_bits14 = 0;
                for (unsigned image_byte15 = 0; image_byte15 < 4; ++image_byte15)
                    ((volatile uint8_t*)(unk_400000 + 50620))[image_byte15] = ((const uint8_t*)&image_bits14)[image_byte15];
            }
            neverd_seh_normal = 1;
            goto L_bb_3;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_18;
        }
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits24 = 10;
                for (unsigned image_byte25 = 0; image_byte25 < 4; ++image_byte25)
                    ((volatile uint8_t*)(unk_400000 + 50620))[image_byte25] = ((const uint8_t*)&image_bits24)[image_byte25];
            }
        }
    }
L_bb_18:
    { uint32_t image_bits16 = 10;
        for (unsigned image_byte17 = 0; image_byte17 < 4; ++image_byte17)
            ((volatile uint8_t*)(unk_400000 + 50620))[image_byte17] = ((const uint8_t*)&image_bits16)[image_byte17];
    }
    EAX_17_04 = 0;
    goto L_bb_21;
L_bb_21:
    return EAX_17_04;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405E50, 0x405F38) */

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
void sub_405E50(uint32_t arg0) {
    uint32_t ld962;
    uint32_t ld1013;
    uint32_t ld1084;
    void* memptr121_local_unwind5;
    uint32_t ld122_local_unwind6;
    void* memptr152_normal7;
    void* memptr1528;
    void* memptr1219;
    uint32_t var_m24;
    uint32_t var_m20;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        var_m20 = 0;
        goto L_bb_2;
L_bb_2:
        __try {
            var_m24 = 1;
            ld962 = *((uint32_t volatile*)(&var_m20));
            ld1013 = __neverd_seh_load32((uint32_t volatile*)((void*)ld962));
            ld1084 = *((uint32_t volatile*)(&var_m20));
            *(uint32_t*)(void*)ld1084 = (ld1013 + 1);
            neverd_seh_normal = 1;
            goto L_bb_10;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            goto L_bb_5;
        }
L_bb_5:
        __try {
            neverd_seh_normal = 1;
            goto L_bb_8_local_unwind;
        } __finally {
            if (!neverd_seh_normal) {
                memptr1219 = (void*)arg0;
                *(uint32_t *)memptr1219 += 1;
            }
        }
L_bb_8_local_unwind:
        neverd_seh_normal = 0;
        memptr121_local_unwind5 = (void*)arg0;
        ld122_local_unwind6 = __neverd_seh_load32((uint32_t volatile*)(memptr121_local_unwind5));
        *(uint32_t*)memptr121_local_unwind5 = (ld122_local_unwind6 + 1);
        neverd_seh_normal = 1;
        goto L_bb_11_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup12:
            if (((unsigned)var_m24 == 0)) {
                goto seh_cleanup13;
            } else {
                goto seh_cleanup15;
            }
seh_cleanup13:
            goto seh_cleanup14;
seh_cleanup14:
            goto seh_cleanup_done16;
seh_cleanup15:
            memptr1528 = (void*)arg0;
            *(uint32_t *)memptr1528 += 1;
            goto seh_cleanup14;
seh_cleanup_done16:;
        }
    }
L_bb_11_local_unwind:
    if (((unsigned)var_m24 == 0)) {
        goto L_bb_14;
    } else {
        goto L_bb_12_local_unwind;
    }
L_bb_12_local_unwind:
    *(uint32_t *)memptr121_local_unwind5 += 1;
    goto L_bb_14;
L_bb_10:
    neverd_seh_normal = 0;
    __try {
        var_m24 = 0;
        neverd_seh_normal = 1;
        goto L_bb_11_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup18:
            if (((unsigned)var_m24 == 0)) {
                goto seh_cleanup19;
            } else {
                goto seh_cleanup21;
            }
seh_cleanup19:
            goto seh_cleanup20;
seh_cleanup20:
            goto seh_cleanup_done22;
seh_cleanup21:
            memptr1528 = (void*)arg0;
            *(uint32_t *)memptr1528 += 1;
            goto seh_cleanup20;
seh_cleanup_done22:;
        }
    }
L_bb_11_normal:
    if (((unsigned)var_m24 == 0)) {
        goto L_bb_14;
    } else {
        goto L_bb_12_normal;
    }
L_bb_12_normal:
    memptr152_normal7 = (void*)arg0;
    *(uint32_t *)memptr152_normal7 += 1;
    goto L_bb_14;
L_bb_14:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405F40, 0x40612D) */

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
uint32_t sub_405F40(uint32_t arg0) {
    void* memptr1520;
    void* memptr185_normal1;
    void* memptr185_local_unwind3342;
    uint32_t ld1303;
    uint32_t ld1344;
    void* memptr185_local_unwind5;
    uint32_t ld186_local_unwind6;
    uint32_t ld195_local_unwind7;
    uint32_t ld200_local_unwind8;
    uint32_t ld207_local_unwind9;
    uint32_t ld234_local_unwind10;
    uint32_t ld243_local_unwind11;
    uint32_t ld248_local_unwind12;
    uint32_t ld255_local_unwind13;
    uint32_t ld14914;
    uint32_t ld15315;
    uint32_t ld16216;
    uint32_t ld186_local_unwind33517;
    uint32_t ld195_local_unwind35018;
    uint32_t ld200_local_unwind35719;
    uint32_t ld207_local_unwind36720;
    uint32_t ld186_normal21;
    uint32_t ld195_normal22;
    uint32_t ld200_normal23;
    uint32_t ld207_normal24;
    void* memptr21425;
    uint32_t ld21526;
    void* memptr233_normal27;
    uint32_t ld234_normal28;
    uint32_t ld243_normal29;
    uint32_t ld248_normal30;
    uint32_t ld255_normal31;
    void* memptr26232;
    uint32_t ld26333;
    void* memptr27234;
    uint32_t ld27335;
    uint32_t EAX_36_036;
    void* memptr28637;
    void* memptr23338;
    void* memptr24739;
    void* memptr18540;
    void* memptr19941;
    uint32_t var_m24;
    uint32_t var_m20;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    var_m20 = 0;
    { uint32_t image_bits42 = 1;
        for (unsigned image_byte43 = 0; image_byte43 < 4; ++image_byte43)
            ((volatile uint8_t*)(unk_400000 + 50620))[image_byte43] = ((const uint8_t*)&image_bits42)[image_byte43];
    }
    goto L_bb_4_sink_split_preheader;
L_bb_4_sink_split_preheader:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                memptr1520 = (void*)arg0;
                memptr185_normal1 = (void*)arg0;
                memptr185_local_unwind3342 = (void*)arg0;
                neverd_seh_normal = 1;
                goto L_bb_4;
            } __finally {
                if (!neverd_seh_normal) {
                    { uint32_t image_bits57 = 10;
                        for (unsigned image_byte58 = 0; image_byte58 < 4; ++image_byte58)
                            ((volatile uint8_t*)(unk_400000 + 50620))[image_byte58] = ((const uint8_t*)&image_bits57)[image_byte58];
                    }
                    memptr23338 = (void*)arg0;
                    *(uint32_t *)memptr23338 += 1;
                    memptr24739 = (void*)var_m20;
                    *(uint32_t *)memptr24739 += 1;
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_28;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr28637 = (void*)arg0;
            *(uint32_t *)memptr28637 += 1;
        }
    }
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                ld1303 = 0;
                for (unsigned image_byte44 = 0; image_byte44 < 4; ++image_byte44)
                    ((uint8_t*)&ld1303)[image_byte44] = ((volatile uint8_t*)(unk_400000 + 50620))[image_byte44];
                if (((unsigned)ld1303 == 0)) {
                    neverd_seh_normal = 1;
                    goto L_bb_25_normal;
                } else {
                    goto L_bb_7;
                }
L_bb_7:
                __try {
                    __try {
                        ld1344 = 0;
                        for (unsigned image_byte45 = 0; image_byte45 < 4; ++image_byte45)
                            ((uint8_t*)&ld1344)[image_byte45] = ((volatile uint8_t*)(unk_400000 + 50620))[image_byte45];
                        if (((unsigned)ld1344 == 10)) {
                            goto L_bb_8;
                        } else {
                            neverd_seh_normal = 1;
                            goto L_bb_11;
                        }
L_bb_8:
                        var_m24 = 1;
                        neverd_seh_normal = 1;
                        goto L_bb_19_local_unwind;
                    } __finally {
                        if (!neverd_seh_normal) {
                            { uint32_t image_bits60 = 0;
                                for (unsigned image_byte61 = 0; image_byte61 < 4; ++image_byte61)
                                    ((volatile uint8_t*)(unk_400000 + 50620))[image_byte61] = ((const uint8_t*)&image_bits60)[image_byte61];
                            }
                            memptr18540 = (void*)arg0;
                            *(uint32_t *)memptr18540 += 1;
                            memptr19941 = (void*)var_m20;
                            *(uint32_t *)memptr19941 += 1;
                        }
                    }
L_bb_19_local_unwind:
                    neverd_seh_normal = 0;
                    { uint32_t image_bits46 = 0;
                        for (unsigned image_byte47 = 0; image_byte47 < 4; ++image_byte47)
                            ((volatile uint8_t*)(unk_400000 + 50620))[image_byte47] = ((const uint8_t*)&image_bits46)[image_byte47];
                    }
                    memptr185_local_unwind5 = (void*)arg0;
                    ld186_local_unwind6 = __neverd_seh_load32((uint32_t volatile*)(memptr185_local_unwind5));
                    *(uint32_t*)memptr185_local_unwind5 = (ld186_local_unwind6 + 1);
                    ld195_local_unwind7 = *((uint32_t volatile*)(&var_m20));
                    ld200_local_unwind8 = __neverd_seh_load32((uint32_t volatile*)((void*)ld195_local_unwind7));
                    ld207_local_unwind9 = *((uint32_t volatile*)(&var_m20));
                    *(uint32_t*)(void*)ld207_local_unwind9 = (ld200_local_unwind8 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_25_local_unwind;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_22;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    { uint32_t image_bits63 = 10;
                        for (unsigned image_byte64 = 0; image_byte64 < 4; ++image_byte64)
                            ((volatile uint8_t*)(unk_400000 + 50620))[image_byte64] = ((const uint8_t*)&image_bits63)[image_byte64];
                    }
                    memptr23338 = (void*)arg0;
                    *(uint32_t *)memptr23338 += 1;
                    memptr24739 = (void*)var_m20;
                    *(uint32_t *)memptr24739 += 1;
                }
            }
L_bb_25_local_unwind:
            neverd_seh_normal = 0;
            { uint32_t image_bits48 = 10;
                for (unsigned image_byte49 = 0; image_byte49 < 4; ++image_byte49)
                    ((volatile uint8_t*)(unk_400000 + 50620))[image_byte49] = ((const uint8_t*)&image_bits48)[image_byte49];
            }
            ld234_local_unwind10 = __neverd_seh_load32((uint32_t volatile*)(memptr185_local_unwind5));
            *(uint32_t*)memptr185_local_unwind5 = (ld234_local_unwind10 + 1);
            ld243_local_unwind11 = *((uint32_t volatile*)(&var_m20));
            ld248_local_unwind12 = __neverd_seh_load32((uint32_t volatile*)((void*)ld243_local_unwind11));
            ld255_local_unwind13 = *((uint32_t volatile*)(&var_m20));
            *(uint32_t*)(void*)ld255_local_unwind13 = (ld248_local_unwind12 + 1);
            neverd_seh_normal = 1;
            goto L_bb_31_local_unwind;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_28;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr28637 = (void*)arg0;
            *(uint32_t *)memptr28637 += 1;
        }
    }
L_bb_31_local_unwind:
    *(uint32_t *)memptr185_local_unwind5 += 1;
    ld14914 = var_m24;
    EAX_36_036 = ld14914;
    goto L_bb_33;
L_bb_11:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                __try {
                    __try {
                        __try {
                            ld15315 = __neverd_seh_load32((uint32_t volatile*)(memptr1520));
                            *(uint32_t*)memptr1520 = (ld15315 + 1);
                            goto L_bb_14;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            goto L_bb_14;
                        }
L_bb_14:
                        ld16216 = 0;
                        for (unsigned image_byte50 = 0; image_byte50 < 4; ++image_byte50)
                            ((uint8_t*)&ld16216)[image_byte50] = ((volatile uint8_t*)(unk_400000 + 50620))[image_byte50];
                        if (((unsigned)ld16216 == 1)) {
                            neverd_seh_normal = 1;
                            goto L_bb_19_local_unwind329;
                        } else {
                            neverd_seh_normal = 1;
                            goto L_bb_19_normal;
                        }
                    } __finally {
                        if (!neverd_seh_normal) {
                            { uint32_t image_bits65 = 0;
                                for (unsigned image_byte66 = 0; image_byte66 < 4; ++image_byte66)
                                    ((volatile uint8_t*)(unk_400000 + 50620))[image_byte66] = ((const uint8_t*)&image_bits65)[image_byte66];
                            }
                            memptr18540 = (void*)arg0;
                            *(uint32_t *)memptr18540 += 1;
                            memptr19941 = (void*)var_m20;
                            *(uint32_t *)memptr19941 += 1;
                        }
                    }
L_bb_19_local_unwind329:
                    neverd_seh_normal = 0;
                    { uint32_t image_bits51 = 0;
                        for (unsigned image_byte52 = 0; image_byte52 < 4; ++image_byte52)
                            ((volatile uint8_t*)(unk_400000 + 50620))[image_byte52] = ((const uint8_t*)&image_bits51)[image_byte52];
                    }
                    ld186_local_unwind33517 = __neverd_seh_load32((uint32_t volatile*)(memptr185_local_unwind3342));
                    *(uint32_t*)memptr185_local_unwind3342 = (ld186_local_unwind33517 + 1);
                    ld195_local_unwind35018 = *((uint32_t volatile*)(&var_m20));
                    ld200_local_unwind35719 = __neverd_seh_load32((uint32_t volatile*)((void*)ld195_local_unwind35018));
                    ld207_local_unwind36720 = *((uint32_t volatile*)(&var_m20));
                    *(uint32_t*)(void*)ld207_local_unwind36720 = (ld200_local_unwind35719 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_4;
L_bb_19_normal:
                    neverd_seh_normal = 0;
                    { uint32_t image_bits53 = 0;
                        for (unsigned image_byte54 = 0; image_byte54 < 4; ++image_byte54)
                            ((volatile uint8_t*)(unk_400000 + 50620))[image_byte54] = ((const uint8_t*)&image_bits53)[image_byte54];
                    }
                    ld186_normal21 = __neverd_seh_load32((uint32_t volatile*)(memptr185_normal1));
                    *(uint32_t*)memptr185_normal1 = (ld186_normal21 + 1);
                    ld195_normal22 = *((uint32_t volatile*)(&var_m20));
                    ld200_normal23 = __neverd_seh_load32((uint32_t volatile*)((void*)ld195_normal22));
                    ld207_normal24 = *((uint32_t volatile*)(&var_m20));
                    *(uint32_t*)(void*)ld207_normal24 = (ld200_normal23 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_4;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_22;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    { uint32_t image_bits67 = 10;
                        for (unsigned image_byte68 = 0; image_byte68 < 4; ++image_byte68)
                            ((volatile uint8_t*)(unk_400000 + 50620))[image_byte68] = ((const uint8_t*)&image_bits67)[image_byte68];
                    }
                    memptr23338 = (void*)arg0;
                    *(uint32_t *)memptr23338 += 1;
                    memptr24739 = (void*)var_m20;
                    *(uint32_t *)memptr24739 += 1;
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_28;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr28637 = (void*)arg0;
            *(uint32_t *)memptr28637 += 1;
        }
    }
L_bb_22:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                memptr21425 = (void*)arg0;
                ld21526 = __neverd_seh_load32((uint32_t volatile*)(memptr21425));
                *(uint32_t*)memptr21425 = (ld21526 + 1);
                neverd_seh_normal = 1;
                goto L_bb_25_normal;
            } __finally {
                if (!neverd_seh_normal) {
                    { uint32_t image_bits69 = 10;
                        for (unsigned image_byte70 = 0; image_byte70 < 4; ++image_byte70)
                            ((volatile uint8_t*)(unk_400000 + 50620))[image_byte70] = ((const uint8_t*)&image_bits69)[image_byte70];
                    }
                    memptr23338 = (void*)arg0;
                    *(uint32_t *)memptr23338 += 1;
                    memptr24739 = (void*)var_m20;
                    *(uint32_t *)memptr24739 += 1;
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_28;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr28637 = (void*)arg0;
            *(uint32_t *)memptr28637 += 1;
        }
    }
L_bb_25_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            { uint32_t image_bits55 = 10;
                for (unsigned image_byte56 = 0; image_byte56 < 4; ++image_byte56)
                    ((volatile uint8_t*)(unk_400000 + 50620))[image_byte56] = ((const uint8_t*)&image_bits55)[image_byte56];
            }
            memptr233_normal27 = (void*)arg0;
            ld234_normal28 = __neverd_seh_load32((uint32_t volatile*)(memptr233_normal27));
            *(uint32_t*)memptr233_normal27 = (ld234_normal28 + 1);
            ld243_normal29 = *((uint32_t volatile*)(&var_m20));
            ld248_normal30 = __neverd_seh_load32((uint32_t volatile*)((void*)ld243_normal29));
            ld255_normal31 = *((uint32_t volatile*)(&var_m20));
            *(uint32_t*)(void*)ld255_normal31 = (ld248_normal30 + 1);
            neverd_seh_normal = 1;
            goto L_bb_29;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_28;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr28637 = (void*)arg0;
            *(uint32_t *)memptr28637 += 1;
        }
    }
L_bb_28:
    neverd_seh_normal = 0;
    __try {
        memptr26232 = (void*)arg0;
        ld26333 = __neverd_seh_load32((uint32_t volatile*)(memptr26232));
        *(uint32_t*)memptr26232 = (ld26333 + 1);
        neverd_seh_normal = 1;
        goto L_bb_29;
    } __finally {
        if (!neverd_seh_normal) {
            memptr28637 = (void*)arg0;
            *(uint32_t *)memptr28637 += 1;
        }
    }
L_bb_29:
    neverd_seh_normal = 0;
    __try {
        memptr27234 = (void*)arg0;
        ld27335 = __neverd_seh_load32((uint32_t volatile*)(memptr27234));
        *(uint32_t*)memptr27234 = (ld27335 + 1);
        neverd_seh_normal = 1;
        goto L_bb_30;
    } __finally {
        if (!neverd_seh_normal) {
            memptr28637 = (void*)arg0;
            *(uint32_t *)memptr28637 += 1;
        }
    }
L_bb_30:
    *(uint32_t *)memptr27234 += 1;
    EAX_36_036 = 1;
    goto L_bb_33;
L_bb_33:
    return EAX_36_036;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x406130, 0x40629F) */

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
void sub_406130(uint32_t arg0) {
    uint32_t ld962;
    uint32_t ld1013;
    uint32_t ld1084;
    void* memptr120_local_unwind5;
    uint32_t ld121_local_unwind6;
    uint32_t ld137_local_unwind7;
    uint32_t ld154_local_unwind8;
    void* memptr136_normal9;
    uint32_t ld137_normal10;
    void* memptr153_normal11;
    uint32_t ld154_normal12;
    void* memptr170_normal_sink413;
    uint32_t ld171_normal14;
    void* memptr17015;
    void* memptr15316;
    void* memptr13617;
    void* memptr12018;
    uint32_t var_m20;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_1;
L_bb_1:
    neverd_seh_normal = 0;
    __try {
        var_m20 = 0;
        goto L_bb_7;
L_bb_7:
        __try {
            __try {
                __try {
                    __try {
                        __try {
                            ld962 = *((uint32_t volatile*)(&var_m20));
                            ld1013 = __neverd_seh_load32((uint32_t volatile*)((void*)ld962));
                            ld1084 = *((uint32_t volatile*)(&var_m20));
                            *(uint32_t*)(void*)ld1084 = (ld1013 + 1);
                            neverd_seh_normal = 1;
                            goto L_bb_15_normal;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            goto L_bb_9;
                        }
L_bb_9:
                        __try {
                            neverd_seh_normal = 1;
                            goto L_bb_12_local_unwind;
                        } __finally {
                            if (!neverd_seh_normal) {
                                memptr12018 = (void*)arg0;
                                *(uint32_t *)memptr12018 += 1;
                            }
                        }
L_bb_12_local_unwind:
                        neverd_seh_normal = 0;
                        memptr120_local_unwind5 = (void*)arg0;
                        ld121_local_unwind6 = __neverd_seh_load32((uint32_t volatile*)(memptr120_local_unwind5));
                        *(uint32_t*)memptr120_local_unwind5 = (ld121_local_unwind6 + 1);
                        neverd_seh_normal = 1;
                        goto L_bb_15_local_unwind;
                    } __finally {
                        if (!neverd_seh_normal) {
                            memptr13617 = (void*)arg0;
                            *(uint32_t *)memptr13617 += 1;
                        }
                    }
L_bb_15_local_unwind:
                    neverd_seh_normal = 0;
                    ld137_local_unwind7 = __neverd_seh_load32((uint32_t volatile*)(memptr120_local_unwind5));
                    *(uint32_t*)memptr120_local_unwind5 = (ld137_local_unwind7 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_21_local_unwind;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_21_normal;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    memptr15316 = (void*)arg0;
                    *(uint32_t *)memptr15316 += 1;
                }
            }
L_bb_21_local_unwind:
            neverd_seh_normal = 0;
            ld154_local_unwind8 = __neverd_seh_load32((uint32_t volatile*)(memptr120_local_unwind5));
            *(uint32_t*)memptr120_local_unwind5 = (ld154_local_unwind8 + 1);
            goto L_seh_try_end_0_6;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_26;
        }
L_seh_try_end_0_6:
        memptr170_normal_sink413 = memptr120_local_unwind5;
        neverd_seh_normal = 1;
        goto L_bb_28;
L_bb_15_normal:
        neverd_seh_normal = 0;
        __try {
            __try {
                __try {
                    memptr136_normal9 = (void*)arg0;
                    ld137_normal10 = __neverd_seh_load32((uint32_t volatile*)(memptr136_normal9));
                    *(uint32_t*)memptr136_normal9 = (ld137_normal10 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_21_normal;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_21_normal;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    memptr15316 = (void*)arg0;
                    *(uint32_t *)memptr15316 += 1;
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_26;
        }
L_bb_21_normal:
        neverd_seh_normal = 0;
        __try {
            memptr153_normal11 = (void*)arg0;
            ld154_normal12 = __neverd_seh_load32((uint32_t volatile*)(memptr153_normal11));
            *(uint32_t*)memptr153_normal11 = (ld154_normal12 + 1);
            neverd_seh_normal = 1;
            goto L_bb_26;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_26;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr17015 = (void*)arg0;
            *(uint32_t *)memptr17015 += 1;
        }
    }
L_bb_26:
    memptr170_normal_sink413 = (void*)arg0;
    goto L_bb_28;
L_bb_28:
    ld171_normal14 = *(uint32_t *)memptr170_normal_sink413;
    *(uint32_t *)memptr170_normal_sink413 = (ld171_normal14 + 1);
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4062A0, 0x406528) */
void sub_4062A0(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x406530, 0x4066F9) */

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
void sub_406530(uint32_t arg0) {
    uint32_t ld1080;
    uint32_t ld1131;
    uint32_t ld1202;
    uint32_t ld1773;
    uint32_t ld1824;
    uint32_t ld1895;
    void* memptr221_normal6;
    void* memptr2217;
    uint32_t arg0_filter2728;
    uint32_t arg0_filter2719;
    uint32_t arg0_filter27010;
    uint32_t arg0_filter11;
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
    arg0_filter2728 = arg0;
    arg0_filter2719 = arg0;
    arg0_filter27010 = arg0;
    arg0_filter11 = arg0;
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
                                    ld1080 = *((uint32_t volatile*)(&frame0->var_m20));
                                    ld1131 = __neverd_seh_load32((uint32_t volatile*)((void*)ld1080));
                                    ld1202 = *((uint32_t volatile*)(&frame0->var_m20));
                                    *(uint32_t*)(void*)ld1202 = (ld1131 + 1);
                                    neverd_seh_normal = 1;
                                    goto L_bb_34;
                                } __except ((int32_t)sub_406530_seh_filter_4220344((void *)GetExceptionInformation(), &arg0_filter11, &(*frame0))) {
                                    neverd_seh_normal = 1;
                                    goto L_bb_34;
                                }
                            } __except ((int32_t)sub_406530_seh_filter_4220405((void *)GetExceptionInformation(), &arg0_filter27010, &(*frame0))) {
                                goto L_bb_17;
                            }
L_bb_17:
                            ld1773 = *((uint32_t volatile*)(&frame0->var_m20));
                            ld1824 = __neverd_seh_load32((uint32_t volatile*)((void*)ld1773));
                            ld1895 = *((uint32_t volatile*)(&frame0->var_m20));
                            *(uint32_t*)(void*)ld1895 = (ld1824 + 2);
                            neverd_seh_normal = 1;
                            goto L_bb_34;
                        } __except ((int32_t)sub_406530_seh_filter_4220456((void *)GetExceptionInformation(), &arg0_filter2719, &(*frame0))) {
                            neverd_seh_normal = 1;
                            goto L_bb_34;
                        }
                    } __except ((int32_t)sub_406530_seh_filter_4220500((void *)GetExceptionInformation(), &arg0_filter2728, &(*frame0))) {
                        neverd_seh_normal = 1;
                        goto L_bb_34;
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_34;
                }
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                neverd_seh_normal = 1;
                goto L_bb_34;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_34;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr2217 = (void*)arg0;
            *(uint32_t *)memptr2217 += 1;
        }
    }
L_bb_34:
    memptr221_normal6 = (void*)arg0;
    *(uint32_t *)memptr221_normal6 += 1;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x406700, 0x406883) */
void sub_406700(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x406890, 0x406BCA) */
uint32_t sub_406890() {
    uint32_t call11;
    uint32_t ld3030;
    uint32_t _1;
    uint32_t call36113;
    uint32_t call36814;
    uint32_t call37415;
    uint32_t _sink722;
    uint32_t call39116;
    uint32_t call39817;
    uint32_t _sink743;
    uint32_t call44419;
    uint32_t call45120;
    uint32_t call47421;
    uint32_t _sink764;
    uint32_t call50022;
    uint32_t call50723;
    uint32_t call51324;
    uint32_t _sink785;
    uint32_t call53225;
    uint32_t call53926;
    uint32_t _sink806;
    uint32_t call58528;
    uint32_t call59229;
    uint32_t call61230;
    uint32_t _sink827;
    uint32_t call63831;
    uint32_t call64532;
    uint32_t ld6768;
    uint32_t call69834;
    uint32_t call70535;
    uint32_t call71236;
    uint32_t call72037;
    uint32_t call72838;
    uint32_t ld7599;
    uint32_t call78140;
    uint32_t call78841;
    uint32_t call79542;
    uint32_t call80343;
    uint32_t call81144;
    uint32_t call83145;
    uint32_t ld84210;
    uint32_t call86446;
    uint32_t call87147;
    uint32_t EAX_65_048;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m3C;
        uint32_t var_m38;
        uint8_t gapC[16];
        uint32_t var_m24;
        uint64_t var_m20;
        uint8_t gap28[104];
    } frame0;

L_frame_setup:
    frame0.var_m24 = 0;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC010U);
    call11 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC010U), 0);
    *(uint32_t *)&frame0.var_m20 = 0;
    __try {
        ld3030 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m38 = ld3030;
        frame0.var_m3C = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_405AE0((uint32_t)(uintptr_t)(&frame0.var_m20), ld3030);
L_bb_2_seh_cont:
    } __except ((int32_t)sub_406890_seh_filter_4221182((void *)GetExceptionInformation(), &frame0)) {
L_bb_4:
        *(uint32_t *)&frame0.var_m20 += 1;
        goto L_bb_5;
    }
L_bb_5:
    _1 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 3) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC02CU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC034U);
    frame0.var_m38 = _1;
    call36113 = sub_404750(_1, 0);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC03CU);
    call36814 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC03CU), 0);
    call37415 = sub_405BC0();
    _sink722 = ((unsigned)call37415 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC054U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC04CU);
    frame0.var_m38 = _sink722;
    call39116 = sub_404750(_sink722, 0);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC05CU);
    call39817 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC05CU), 0);
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405CA0((uint32_t)(uintptr_t)(&frame0.var_m20));
    _sink743 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 1) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC074U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC06CU);
    frame0.var_m38 = _sink743;
    call44419 = sub_404750(_sink743, 0);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC07CU);
    call45120 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC07CU), 0);
    *(uint32_t *)&frame0.var_m20 = 1;
    frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call47421 = sub_406BF0((uint32_t)(uintptr_t)(&frame0.var_m20), (uint32_t)(uintptr_t)(&frame0.var_m20));
    _sink764 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC094U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC08CU);
    frame0.var_m38 = _sink764;
    call50022 = sub_404750(_sink764, 0);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC09CU);
    call50723 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC09CU), 0);
    call51324 = sub_405D40();
    _sink785 = ((unsigned)call51324 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0B4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0ACU);
    frame0.var_m38 = _sink785;
    call53225 = sub_404750(_sink785, 0);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0BCU);
    call53926 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0BCU), 0);
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405E50((uint32_t)(uintptr_t)(&frame0.var_m20));
    _sink806 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 2) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0D4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0CCU);
    frame0.var_m38 = _sink806;
    call58528 = sub_404750(_sink806, 0);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0DCU);
    call59229 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0DCU), 0);
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call61230 = sub_405F40((uint32_t)(uintptr_t)(&frame0.var_m20));
    _sink827 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 7) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0F4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0ECU);
    frame0.var_m38 = _sink827;
    call63831 = sub_404750(_sink827, 0);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0FCU);
    call64532 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0FCU), 0);
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_406130((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld6768 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld6768 == 4) {
        frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC118U);
        call70535 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC118U), 0);
        goto L_bb_29;
    }
    frame0.var_m38 = ld6768;
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC10CU);
    call69834 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC10CU), ld6768);
L_bb_29:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC120U);
    call71236 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC120U), 0);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC130U);
    call72037 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC130U), 0);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC13CU);
    call72838 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC13CU), 0);
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_406530((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld7599 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld7599 == 6) {
        frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC158U);
        call78841 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC158U), 0);
        goto L_bb_32;
    }
    frame0.var_m38 = ld7599;
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC14CU);
    call78140 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC14CU), ld7599);
L_bb_32:
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC160U);
    call79542 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC160U), 0);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC170U);
    call80343 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC170U), 0);
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC17CU);
    call81144 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC17CU), 0);
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call83145 = sub_406E00((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld84210 = *(uint32_t *)&frame0.var_m20;
    if (!(ld84210)) {
        frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC198U);
        call87147 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC198U), 0);
        EAX_65_048 = call87147;
        goto L_bb_35;
    }
    frame0.var_m38 = ld84210;
    frame0.var_m3C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC18CU);
    call86446 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC18CU), ld84210);
    EAX_65_048 = call86446;
L_bb_35:
    return EAX_65_048;
}

void sub_406BD0(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x406BF0, 0x406D30) */
uint32_t sub_406BF0(uint32_t arg0, uint32_t arg01) {extern void Test82(long *); Test82((long *)arg0);return 0;}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-cxx-funcinfo, status=complete, personality=__CxxFrameHandler3
 * code=[0x406D30, 0x406DF3)
 * cxx.format=fh3, states=2, try_blocks=0, ip_states=0
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x408360
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x408368
 */
uint32_t sub_406D30();

uint32_t sub_406E00(uint32_t arg0) {extern void Test90(long *); Test90((long *)arg0);return 0;}

uint32_t sub_406E20(uint32_t arg0, uint32_t arg1);

uint32_t sub_406E50(uint32_t arg0);

void sub_406E6E(uint32_t arg0) {
    uint32_t ld0;

    ld0 = 0;
    for (unsigned image_byte1 = 0; image_byte1 < 4; ++image_byte1)
        ((uint8_t*)&ld0)[image_byte1] = ((volatile uint8_t*)(unk_400000 + 49600))[image_byte1];
    if (arg0 == (unsigned)ld0) {
        goto L_bb_1;
    } else {
        goto L_bb_2;
    }
L_bb_1:
    return;
L_bb_2:
    sub_4071B8();
    __builtin_unreachable();
}

uint32_t sub_406E7C(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg31);

uint32_t sub_406EB2(uint32_t arg0, uint32_t arg1);

uint32_t sub_406ED5();

uint32_t sub_406F80();

uint32_t sub_406F88();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x406FA4, 0x407136) */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) uint32_t sub_406FA4();
static uint32_t __fastcall neverd_startup_sub_406FA4(uint32_t neverd_startup_reg) __asm__("neverd_startup_sub_406FA4");
static __attribute__((used, noinline)) uint32_t __fastcall neverd_startup_sub_406FA4(uint32_t neverd_startup_reg);

uint32_t sub_407150(uint32_t arg0);

uint32_t sub_407186();

uint32_t sub_407190(uint32_t arg0) {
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
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_4071B8(const uint32_t *saved) {
    typedef uint32_t word __attribute__((may_alias,aligned(1)));
    volatile word *eax = (volatile word *)(unk_400000 + 50008);
    volatile word *record = (volatile word *)(unk_400000 + 49752);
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
    frame[-2] = *(const volatile word *)(unk_400000 + 49600);
    frame[-1] = *(const volatile word *)(unk_400000 + 49664);
    return sub_407190((uint32_t)(uintptr_t)(unk_400000 + 37296));
}
__attribute__((naked)) uint32_t sub_4071B8(void) {
    __asm__("pushl %ebp\n\tmovl %esp, %ebp\n\tsubl $804, %esp\n\t"
            "pushl $23\n\tcalll _IsProcessorFeaturePresent@4\n\ttestl %eax, %eax\n\tje 1f\n\t"
            "pushl $2\n\tpopl %ecx\n\tint $0x29\n1:\n\t"
            "pushfl\n\tpushal\n\tpushl %esp\n\tcalll _neverd_context_sub_4071B8\n\tleave\n\tretl");
}

uint32_t sub_4072B3();

#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_4072C0(const uint32_t *saved);
__attribute__((naked)) uint32_t sub_4072C0(uint32_t arg0);

#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_407390(const uint32_t *saved);
__attribute__((naked)) uint32_t sub_407390(uint32_t arg0, uint32_t arg1, uint32_t arg2);

void sub_4074AC(uint32_t arg0);

uint32_t sub_4074BA(uint32_t arg0, uint32_t arg1);

uint32_t sub_4074FC(uint32_t arg0);

uint32_t sub_407536();

uint32_t sub_4075CD(uint32_t arg0, uint32_t arg1, uint32_t arg2, void* arg3, uint32_t arg4, uint32_t arg5);

uint8_t sub_407631(uint32_t arg0);

uint8_t sub_40766A(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4076F1, 0x407788) */
uint8_t sub_4076F1(uint32_t arg0);

uint32_t sub_407788(uint32_t arg0);

uint8_t sub_4077A5(uint32_t arg0, uint32_t arg1);

uint32_t sub_4077CD(uint32_t arg0);

uint32_t sub_4077FB(uint32_t arg0);

uint32_t sub_40781E(uint32_t arg0);

uint32_t sub_407833();

void sub_407880();

uint32_t sub_4078CB();

uint32_t sub_4078CE();

uint32_t sub_4078D2();

uint32_t sub_4078D5();

uint32_t sub_4078DB();

uint32_t sub_4078DE();

void sub_4078E1();

uint8_t sub_4078F9();

uint32_t sub_4078FC();

void sub_40791D();

void sub_407920();

uint32_t sub_407923();

uint32_t sub_407929();

uint32_t sub_407946();

uint32_t sub_407952();

uint32_t sub_407958();

extern uint8_t unk_400000[];
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) uint32_t sub_40795E(uint32_t arg0);

uint32_t sub_407A73();

uint32_t sub_407AA3();

uint32_t sub_407AA8();

uint32_t sub_407AAB();

uint32_t sub_407AED();

uint32_t sub_407AF9();

uint32_t sub_407AFC();

uint32_t sub_407B00();

void sub_407B52();

void sub_407B5D();

void sub_407B89();

#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,naked)) static void neverd_cookie4_sub_407BC0(void);
__attribute__((used,naked)) static uint32_t neverd_handler4_sub_407BC0(uint32_t record, uint32_t frame, uint32_t context, uint32_t dispatcher);
__attribute__((naked)) uint32_t sub_407BC0(uint32_t arg0, uint32_t arg1);

void sub_407C10();

void sub_407C24();

uint32_t sub_407C27(uint32_t arg0);

uint32_t sub_407C31(uint32_t arg0);

uint32_t sub_407C3B(uint32_t arg0, uint32_t arg1);

uint32_t sub_407C48(uint32_t arg0);

uint32_t sub_407C63(uint32_t arg0);

uint32_t sub_407C85(uint32_t arg0);

uint32_t sub_407CAB();

uint32_t sub_407CBC(uint32_t arg0);

void sub_407CF0(uint32_t arg0);

uint32_t sub_407D0F(uint32_t arg0);

uint32_t sub_407D2A(uint32_t arg0);

uint32_t sub_407D39(uint32_t arg0, uint32_t arg1, uint32_t arg2);

uint32_t sub_407D66(uint32_t arg0, uint32_t arg1, uint32_t arg2);

uint32_t sub_407D9A(uint32_t arg0, uint32_t arg1, uint32_t arg2);

uint32_t sub_407DD6(uint32_t arg0, uint32_t arg1, uint32_t arg2);

uint32_t sub_407E1D(uint32_t arg0, uint32_t arg1, uint32_t arg2);

void sub_407E49(uint32_t arg0);

uint32_t sub_407E4E();

uint32_t sub_408168();

uint32_t sub_4082CA(uint32_t arg0, uint32_t arg1);

uint8_t sub_408341();

uint8_t sub_408344();

uint8_t sub_408347();

uint8_t sub_40834A();

uint8_t sub_40834D();

uint32_t sub_408350();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
void sub_408360();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
void sub_408368();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
uint32_t sub_408375(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);

/* sub_401280.seh_filter.4199126 */
static uint32_t sub_401280_seh_filter_4199126(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld98_filter1;
    uint32_t ld102_filter2;
    uint32_t ld107_filter3;
    uint32_t ld132_filter4;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value5, 4);
    }
    ld98_filter1 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -24));
    ld102_filter2 = *(uint32_t *)((void*)ld98_filter1);
    ld107_filter3 = *(uint32_t *)((void*)ld102_filter2);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36)) = ld107_filter3;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = (uint32_t)(((uint8_t)(((unsigned)ld107_filter3 == (unsigned)arg0_value0)) & 0x1));
    ld132_filter4 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld132_filter4;
}

/* sub_401430.seh_filter.4199570 */
static uint32_t sub_401430_seh_filter_4199570(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld119_filter1;
    uint32_t call129_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x38U)), &memory_value3, 4);
    }
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x50U) + -48)) = arg0_value0;
    ld119_filter1 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x50U) + -24));
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x50U) + -52)) = ld119_filter1;
    call129_filter2 = sub_4013B0(ld119_filter1, arg0_value0);
    return call129_filter2;
}

/* sub_4015E0.seh_filter.4200188 */
static uint32_t sub_4015E0_seh_filter_4200188(void* exception_pointers, void* frame) {
    uint32_t ld4729_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value1, 4);
    }
    ld4729_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -100));
    return ld4729_filter0;
}

/* sub_4015E0.seh_filter.4200314 */
static uint32_t sub_4015E0_seh_filter_4200314(void* exception_pointers, void* frame) {
    uint32_t ld4862_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value1, 4);
    }
    ld4862_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -100));
    return ld4862_filter0;
}

/* sub_4015E0.seh_filter.4200440 */
static uint32_t sub_4015E0_seh_filter_4200440(void* exception_pointers, void* frame) {
    uint32_t ld4996_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value1, 4);
    }
    ld4996_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -100));
    return ld4996_filter0;
}

/* sub_4015E0.seh_filter.4200563 */
static uint32_t sub_4015E0_seh_filter_4200563(void* exception_pointers, void* frame) {
    uint32_t ld5120_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value1, 4);
    }
    ld5120_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -100));
    return ld5120_filter0;
}

/* sub_4015E0.seh_filter.4200751 */
static uint32_t sub_4015E0_seh_filter_4200751(void* exception_pointers, void* frame) {
    uint32_t ld5293_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value1, 4);
    }
    ld5293_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -100));
    return ld5293_filter0;
}

/* sub_4015E0.seh_filter.4200942 */
static uint32_t sub_4015E0_seh_filter_4200942(void* exception_pointers, void* frame) {
    uint32_t ld5470_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value1, 4);
    }
    ld5470_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -100));
    return ld5470_filter0;
}

/* sub_4015E0.seh_filter.4201069 */
static uint32_t sub_4015E0_seh_filter_4201069(void* exception_pointers, void* frame) {
    uint32_t ld5581_filter0;
    uint32_t ld5585_filter1;
    uint32_t ld5590_filter2;
    uint32_t ld5617_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value4, 4);
    }
    ld5581_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -24));
    ld5585_filter1 = *(uint32_t *)((void*)ld5581_filter0);
    ld5590_filter2 = *(uint32_t *)((void*)ld5585_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -204)) = ld5590_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -128)) = (uint32_t)(((uint8_t)(((unsigned)ld5590_filter2 == (unsigned)-1073741819)) & 0x1));
    ld5617_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -128));
    return ld5617_filter3;
}

/* sub_4015E0.seh_filter.4201236 */
static uint32_t sub_4015E0_seh_filter_4201236(void* exception_pointers, void* frame) {
    uint32_t ld5748_filter0;
    uint32_t ld5752_filter1;
    uint32_t ld5756_filter2;
    uint32_t ld5784_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value4, 4);
    }
    ld5748_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -24));
    ld5752_filter1 = *(uint32_t *)((void*)ld5748_filter0);
    ld5756_filter2 = *(uint32_t *)((void*)ld5752_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -208)) = ld5756_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -132)) = (uint32_t)(((uint8_t)(((unsigned)ld5756_filter2 == (unsigned)-1073741819)) & 0x1));
    ld5784_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -132));
    return ld5784_filter3;
}

/* sub_4015E0.seh_filter.4201393 */
static uint32_t sub_4015E0_seh_filter_4201393(void* exception_pointers, void* frame) {
    uint32_t ld5886_filter0;
    uint32_t ld5890_filter1;
    uint32_t ld5894_filter2;
    uint32_t ld5922_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value4, 4);
    }
    ld5886_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -24));
    ld5890_filter1 = *(uint32_t *)((void*)ld5886_filter0);
    ld5894_filter2 = *(uint32_t *)((void*)ld5890_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -212)) = ld5894_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -136)) = (uint32_t)(((uint8_t)(((unsigned)ld5894_filter2 == (unsigned)-1073741819)) & 0x1));
    ld5922_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -136));
    return ld5922_filter3;
}

/* sub_4015E0.seh_filter.4201562 */
static uint32_t sub_4015E0_seh_filter_4201562(void* exception_pointers, void* frame) {
    uint32_t ld6049_filter0;
    uint32_t ld6054_filter1;
    uint32_t ld6058_filter2;
    uint32_t ld6085_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value4, 4);
    }
    ld6049_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -24));
    ld6054_filter1 = *(uint32_t *)((void*)ld6049_filter0);
    ld6058_filter2 = *(uint32_t *)((void*)ld6054_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -216)) = ld6058_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -140)) = (uint32_t)(((uint8_t)(((unsigned)ld6058_filter2 == (unsigned)-1073741819)) & 0x1));
    ld6085_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -140));
    return ld6085_filter3;
}

/* sub_4015E0.seh_filter.4201727 */
static uint32_t sub_4015E0_seh_filter_4201727(void* exception_pointers, void* frame) {
    uint32_t ld6176_filter0;
    uint32_t ld6180_filter1;
    uint32_t ld6185_filter2;
    uint32_t ld6212_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value4, 4);
    }
    ld6176_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -24));
    ld6180_filter1 = *(uint32_t *)((void*)ld6176_filter0);
    ld6185_filter2 = *(uint32_t *)((void*)ld6180_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -220)) = ld6185_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -144)) = (uint32_t)(((uint8_t)(((unsigned)ld6185_filter2 == (unsigned)-1073741819)) & 0x1));
    ld6212_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -144));
    return ld6212_filter3;
}

/* sub_4015E0.seh_filter.4201821 */
static uint32_t sub_4015E0_seh_filter_4201821(void* exception_pointers, void* frame) {
    uint32_t ld6245_filter0;
    uint32_t ld6250_filter1;
    uint32_t ld6254_filter2;
    uint32_t ld6281_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value4, 4);
    }
    ld6245_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -24));
    ld6250_filter1 = *(uint32_t *)((void*)ld6245_filter0);
    ld6254_filter2 = *(uint32_t *)((void*)ld6250_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -224)) = ld6254_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -148)) = (uint32_t)(((uint8_t)(((unsigned)ld6254_filter2 == 0)) & 0x1));
    ld6281_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -148));
    return ld6281_filter3;
}

/* sub_4015E0.seh_filter.4202033 */
static uint32_t sub_4015E0_seh_filter_4202033(void* exception_pointers, void* frame) {
    uint32_t ld6446_filter0;
    uint32_t ld6450_filter1;
    uint32_t ld6455_filter2;
    uint32_t ld6482_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value4, 4);
    }
    ld6446_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -24));
    ld6450_filter1 = *(uint32_t *)((void*)ld6446_filter0);
    ld6455_filter2 = *(uint32_t *)((void*)ld6450_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -228)) = ld6455_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -152)) = (uint32_t)(((uint8_t)(((unsigned)ld6455_filter2 == (unsigned)-1073741819)) & 0x1));
    ld6482_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -152));
    return ld6482_filter3;
}

/* sub_4015E0.seh_filter.4202127 */
static uint32_t sub_4015E0_seh_filter_4202127(void* exception_pointers, void* frame) {
    uint32_t ld6515_filter0;
    uint32_t ld6520_filter1;
    uint32_t ld6524_filter2;
    uint32_t ld6551_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value4, 4);
    }
    ld6515_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -24));
    ld6520_filter1 = *(uint32_t *)((void*)ld6515_filter0);
    ld6524_filter2 = *(uint32_t *)((void*)ld6520_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -232)) = ld6524_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -156)) = (uint32_t)(((uint8_t)(((unsigned)ld6524_filter2 == 0)) & 0x1));
    ld6551_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -156));
    return ld6551_filter3;
}

/* sub_4015E0.seh_filter.4202339 */
static uint32_t sub_4015E0_seh_filter_4202339(void* exception_pointers, void* frame) {
    uint32_t ld6688_filter0;
    uint32_t ld6693_filter1;
    uint32_t ld6697_filter2;
    uint32_t ld6724_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value4, 4);
    }
    ld6688_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -24));
    ld6693_filter1 = *(uint32_t *)((void*)ld6688_filter0);
    ld6697_filter2 = *(uint32_t *)((void*)ld6693_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -236)) = ld6697_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -160)) = (uint32_t)(((uint8_t)(((unsigned)ld6697_filter2 == (unsigned)-1073741819)) & 0x1));
    ld6724_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -160));
    return ld6724_filter3;
}

/* sub_4015E0.seh_filter.4204801 */
static uint32_t sub_4015E0_seh_filter_4204801(void* exception_pointers, void* frame) {
    uint32_t v0;
    uint32_t add8860_filter1;
    uint32_t ld8871_filter2;
    uint32_t call8883_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value4, 4);
    }
    v0 = (uint32_t)(void*)((uint8_t*)(frame) + 0x170U);
    add8860_filter1 = v0 + -100;
    *(uint32_t *)((void*)(v0 + -316)) = add8860_filter1;
    ld8871_filter2 = *(uint32_t *)((void*)(v0 + -24));
    *(uint32_t *)((void*)(v0 + -320)) = ld8871_filter2;
    call8883_filter3 = sub_401360(ld8871_filter2, add8860_filter1);
    return call8883_filter3;
}

/* sub_4015E0.seh_filter.4204979 */
static uint32_t sub_4015E0_seh_filter_4204979(void* exception_pointers, void* frame) {
    uint32_t ld9020_filter0;
    uint32_t ld9024_filter1;
    uint32_t ld9028_filter2;
    uint32_t ld9056_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value4, 4);
    }
    ld9020_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -24));
    ld9024_filter1 = *(uint32_t *)((void*)ld9020_filter0);
    ld9028_filter2 = *(uint32_t *)((void*)ld9024_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -240)) = ld9028_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -164)) = (uint32_t)(((uint8_t)(((unsigned)ld9028_filter2 == (unsigned)-1073741675)) & 0x1));
    ld9056_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -164));
    return ld9056_filter3;
}

/* sub_4015E0.seh_filter.4210307 */
static uint32_t sub_4015E0_seh_filter_4210307(void* exception_pointers, void* frame) {
    uint32_t ld13507_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value1, 4);
    }
    ld13507_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -100));
    return ld13507_filter0;
}

/* sub_4015E0.seh_filter.4210712 */
static uint32_t sub_4015E0_seh_filter_4210712(void* exception_pointers, void* frame) {
    uint32_t ld13849_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value1, 4);
    }
    ld13849_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -100));
    return ld13849_filter0;
}

/* sub_4015E0.seh_filter.4210764 */
static uint32_t sub_4015E0_seh_filter_4210764(void* exception_pointers, void* frame) {
    uint32_t ld13913_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x158U)), &memory_value1, 4);
    }
    ld13913_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x170U) + -100));
    return (ld13913_filter0 + -3);
}

/* sub_4047B0.seh_filter.4212814 */
static uint32_t sub_4047B0_seh_filter_4212814(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr160_filter1;
    uint32_t ld161_filter2;
    uint32_t call172_filter3;
    uint32_t _sink4;
    uint32_t ld189_filter5;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value6 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value6, 4);
    }
    memptr160_filter1 = (void*)arg0_value0;
    ld161_filter2 = *(uint32_t *)memptr160_filter1;
    *(uint32_t *)memptr160_filter1 = (ld161_filter2 + 1);
    if (!(ld161_filter2)) {
        goto L_bb_12_filter;
    } else {
        _sink4 = 0;
        goto L_bb_14_filter;
    }
L_bb_12_filter:
    call172_filter3 = sub_404790();
    _sink4 = call172_filter3;
L_bb_14_filter:
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = _sink4;
    ld189_filter5 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld189_filter5;
}

/* sub_4048B0.seh_filter.4213074 */
static uint32_t sub_4048B0_seh_filter_4213074(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr143_filter1;
    uint32_t ld144_filter2;
    uint32_t ld167_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    memptr143_filter1 = (void*)arg0_value0;
    ld144_filter2 = *(uint32_t *)memptr143_filter1;
    *(uint32_t *)memptr143_filter1 = (ld144_filter2 + 2);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = (uint32_t)(((uint8_t)(((unsigned)ld144_filter2 == 0)) & 0x1));
    ld167_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld167_filter3;
}

/* sub_4049B0.seh_filter.4213431 */
static uint32_t sub_4049B0_seh_filter_4213431(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr249_filter1;
    uint32_t ld250_filter2;
    uint32_t call261_filter3;
    uint32_t _sink4;
    uint32_t ld278_filter5;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value6 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x38U)), &memory_value6, 4);
    }
    memptr249_filter1 = (void*)arg0_value0;
    ld250_filter2 = *(uint32_t *)memptr249_filter1;
    *(uint32_t *)memptr249_filter1 = (ld250_filter2 + 3);
    if (!(ld250_filter2)) {
        goto L_bb_22_filter;
    } else {
        _sink4 = 0;
        goto L_bb_24_filter;
    }
L_bb_22_filter:
    call261_filter3 = sub_404790();
    _sink4 = call261_filter3;
L_bb_24_filter:
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x50U) + -32)) = _sink4;
    ld278_filter5 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x50U) + -32));
    return ld278_filter5;
}

/* sub_404B10.seh_filter.4213789 */
static uint32_t sub_404B10_seh_filter_4213789(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr253_filter1;
    uint32_t ld254_filter2;
    uint32_t ld277_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x38U)), &memory_value4, 4);
    }
    memptr253_filter1 = (void*)arg0_value0;
    ld254_filter2 = *(uint32_t *)memptr253_filter1;
    *(uint32_t *)memptr253_filter1 = (ld254_filter2 + 4);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x50U) + -32)) = (uint32_t)(((uint8_t)(((unsigned)ld254_filter2 == 0)) & 0x1));
    ld277_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x50U) + -32));
    return ld277_filter3;
}

/* sub_404C70.seh_filter.4214120 */
static uint32_t sub_404C70_seh_filter_4214120(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr227_filter1;
    uint32_t ld228_filter2;
    uint32_t call239_filter3;
    uint32_t _sink4;
    uint32_t ld256_filter5;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value6 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value6, 4);
    }
    memptr227_filter1 = (void*)arg0_value0;
    ld228_filter2 = *(uint32_t *)memptr227_filter1;
    *(uint32_t *)memptr227_filter1 = (ld228_filter2 + 5);
    if (!(ld228_filter2)) {
        goto L_bb_21_filter;
    } else {
        _sink4 = 0;
        goto L_bb_23_filter;
    }
L_bb_21_filter:
    call239_filter3 = sub_404790();
    _sink4 = call239_filter3;
L_bb_23_filter:
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = _sink4;
    ld256_filter5 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld256_filter5;
}

/* sub_404DC0.seh_filter.4214461 */
static uint32_t sub_404DC0_seh_filter_4214461(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr231_filter1;
    uint32_t ld232_filter2;
    uint32_t ld255_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    memptr231_filter1 = (void*)arg0_value0;
    ld232_filter2 = *(uint32_t *)memptr231_filter1;
    *(uint32_t *)memptr231_filter1 = (ld232_filter2 + 6);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = (uint32_t)(((uint8_t)(((unsigned)ld232_filter2 == 0)) & 0x1));
    ld255_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld255_filter3;
}

/* sub_404F10.seh_filter.4214736 */
static uint32_t sub_404F10_seh_filter_4214736(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr220_filter1;
    uint32_t ld221_filter2;
    uint32_t ld244_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    memptr220_filter1 = (void*)arg0_value0;
    ld221_filter2 = *(uint32_t *)memptr220_filter1;
    *(uint32_t *)memptr220_filter1 = (ld221_filter2 + 7);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = (uint32_t)(((uint8_t)(((unsigned)ld221_filter2 == 0)) & 0x1));
    ld244_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld244_filter3;
}

/* sub_404F10.seh_filter.4214885 */
static uint32_t sub_404F10_seh_filter_4214885(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr305_filter1;
    uint32_t add307_filter2;
    uint32_t call317_filter3;
    uint32_t _sink4;
    uint32_t ld334_filter5;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value6 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value6, 4);
    }
    memptr305_filter1 = (void*)arg0_value0;
    add307_filter2 = (*(uint32_t *)memptr305_filter1 += 7);
    if ((unsigned)add307_filter2 == 0x1C) {
        goto L_bb_28_filter;
    } else {
        _sink4 = 0;
        goto L_bb_30_filter;
    }
L_bb_28_filter:
    call317_filter3 = sub_404790();
    _sink4 = call317_filter3;
L_bb_30_filter:
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36)) = _sink4;
    ld334_filter5 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36));
    return ld334_filter5;
}

/* sub_4050C0.seh_filter.4215168 */
static uint32_t sub_4050C0_seh_filter_4215168(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr220_filter1;
    uint32_t ld221_filter2;
    uint32_t ld244_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    memptr220_filter1 = (void*)arg0_value0;
    ld221_filter2 = *(uint32_t *)memptr220_filter1;
    *(uint32_t *)memptr220_filter1 = (ld221_filter2 + 8);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = (uint32_t)(((uint8_t)(((unsigned)ld221_filter2 == 0)) & 0x1));
    ld244_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld244_filter3;
}

/* sub_4050C0.seh_filter.4215322 */
static uint32_t sub_4050C0_seh_filter_4215322(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr309_filter1;
    uint32_t add311_filter2;
    uint32_t ld333_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    memptr309_filter1 = (void*)arg0_value0;
    add311_filter2 = (*(uint32_t *)memptr309_filter1 += 8);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36)) = (uint32_t)(((uint8_t)(((unsigned)add311_filter2 == 0x20)) & 0x1));
    ld333_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36));
    return ld333_filter3;
}

/* sub_405270.seh_filter.4215600 */
static uint32_t sub_405270_seh_filter_4215600(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr222_filter1;
    uint32_t ld223_filter2;
    uint32_t call234_filter3;
    uint32_t _sink4;
    uint32_t ld251_filter5;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value6 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value6, 4);
    }
    memptr222_filter1 = (void*)arg0_value0;
    ld223_filter2 = *(uint32_t *)memptr222_filter1;
    *(uint32_t *)memptr222_filter1 = (ld223_filter2 + 9);
    if (!(ld223_filter2)) {
        goto L_bb_14_filter;
    } else {
        _sink4 = 0;
        goto L_bb_16_filter;
    }
L_bb_14_filter:
    call234_filter3 = sub_404790();
    _sink4 = call234_filter3;
L_bb_16_filter:
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = _sink4;
    ld251_filter5 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld251_filter5;
}

/* sub_405270.seh_filter.4215750 */
static uint32_t sub_405270_seh_filter_4215750(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr311_filter1;
    uint32_t add313_filter2;
    uint32_t ld335_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    memptr311_filter1 = (void*)arg0_value0;
    add313_filter2 = (*(uint32_t *)memptr311_filter1 += 9);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36)) = (uint32_t)(((uint8_t)(((unsigned)add313_filter2 == 0x24)) & 0x1));
    ld335_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36));
    return ld335_filter3;
}

/* sub_405420.seh_filter.4216037 */
static uint32_t sub_405420_seh_filter_4216037(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr227_filter1;
    uint32_t ld228_filter2;
    uint32_t ld251_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    memptr227_filter1 = (void*)arg0_value0;
    ld228_filter2 = *(uint32_t *)memptr227_filter1;
    *(uint32_t *)memptr227_filter1 = (ld228_filter2 + 10);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = (uint32_t)(((uint8_t)(((unsigned)ld228_filter2 == 0)) & 0x1));
    ld251_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld251_filter3;
}

/* sub_405420.seh_filter.4216186 */
static uint32_t sub_405420_seh_filter_4216186(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr311_filter1;
    uint32_t add313_filter2;
    uint32_t ld335_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    memptr311_filter1 = (void*)arg0_value0;
    add313_filter2 = (*(uint32_t *)memptr311_filter1 += 10);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36)) = (uint32_t)(((uint8_t)(((unsigned)add313_filter2 == 0x28)) & 0x1));
    ld335_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36));
    return ld335_filter3;
}

/* sub_405AE0.seh_filter.4217731 */
static uint32_t sub_405AE0_seh_filter_4217731(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr115_filter1;
    uint32_t call123_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr115_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr115_filter1 += 1;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x30U) + -48)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC004U);
    call123_filter2 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC004U), 0);
    return 0;
}

/* sub_4062A0.seh_filter.4219888 */
static uint32_t sub_4062A0_seh_filter_4219888(void* exception_pointers, void* arg0, void* frame);

/* sub_4062A0.seh_filter.4219964 */
static uint32_t sub_4062A0_seh_filter_4219964(void* exception_pointers, void* arg0, void* frame);

/* sub_406530.seh_filter.4220344 */
static uint32_t sub_406530_seh_filter_4220344(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr127_filter1;
    uint32_t ld128_filter2;
    uint32_t ld141_filter3;
    uint32_t ld146_filter4;
    uint32_t _sink5;
    uint32_t ld162_filter6;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value7 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value7, 4);
    }
    memptr127_filter1 = (void*)arg0_value0;
    ld128_filter2 = *(uint32_t *)memptr127_filter1;
    *(uint32_t *)memptr127_filter1 = (ld128_filter2 + 1);
    if (!(ld128_filter2)) {
        goto L_bb_11_filter;
    } else {
        _sink5 = 0;
        goto L_bb_13_filter;
    }
L_bb_11_filter:
    ld141_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    ld146_filter4 = *(uint32_t *)((void*)ld141_filter3);
    _sink5 = ld146_filter4;
L_bb_13_filter:
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36)) = _sink5;
    ld162_filter6 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36));
    return ld162_filter6;
}

/* sub_406530.seh_filter.4220405 */
static uint32_t sub_406530_seh_filter_4220405(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr166_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value2, 4);
    }
    memptr166_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr166_filter1 += 1;
    return 1;
}

/* sub_406530.seh_filter.4220456 */
static uint32_t sub_406530_seh_filter_4220456(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr196_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value2, 4);
    }
    memptr196_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr196_filter1 += 1;
    return 0;
}

/* sub_406530.seh_filter.4220500 */
static uint32_t sub_406530_seh_filter_4220500(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr204_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value2, 4);
    }
    memptr204_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr204_filter1 += 1;
    return 0;
}

/* sub_406700.seh_filter.4220977 */
static uint32_t sub_406700_seh_filter_4220977(void* exception_pointers, void* arg0, void* frame);

/* sub_406890.seh_filter.4221182 */
static uint32_t sub_406890_seh_filter_4221182(void* exception_pointers, void* frame) {
    uint32_t call327_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value1, 4);
    }
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -56)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC020U);
    call327_filter0 = sub_404750((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC020U), 0);
    return 1;
}

/* sub_406FA4.seh_filter.4223182 */
static uint32_t sub_406FA4_seh_filter_4223182(void* exception_pointers, void* frame);

/* sub_4076F1.seh_filter.4224857 */
static uint32_t sub_4076F1_seh_filter_4224857(void* exception_pointers, void* frame);


uint8_t unk_400000[59660]={
#include "image.inc"
};
int _fltused;
void mainCRTStartup(void) { *(uint32_t*)(unk_400000+37088)=(uint32_t)&_controlfp_s; printf("enter\n");fflush(0);unsigned val=sub_4015E0();printf("done %x\n",val);fflush(0);ExitProcess(0); }
