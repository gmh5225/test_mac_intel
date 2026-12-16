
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
void sub_401110(uint32_t arg0, uint32_t arg1, uint32_t arg2);
uint32_t sub_4011A0(uint32_t arg0, uint32_t arg1);
void sub_401250(uint32_t arg0, uint32_t arg1);
uint32_t sub_401320(uint32_t arg0, uint32_t arg1);
uint32_t sub_401370(uint32_t arg0, uint32_t arg1);
uint32_t sub_4013F0(uint32_t arg0);
void sub_401490(uint32_t arg0);
uint32_t sub_401530(uint32_t arg0);
double sub_401540(uint32_t arg0, uint32_t arg1);
uint32_t sub_401580();
uint32_t sub_4045A0(uint32_t arg0, uint32_t arg1);
uint32_t sub_4045C0();
uint32_t sub_4045D0(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);
uint32_t sub_404600(uint32_t arg0, uint32_t arg1, ...);
uint32_t sub_404640();
void sub_404660(uint32_t arg0, uint32_t arg1);
void sub_404750(uint32_t arg0, uint32_t arg1);
void sub_404840(uint32_t arg0, uint32_t arg1);
void sub_404990(uint32_t arg0, uint32_t arg1);
void sub_404AE0(uint32_t arg0, uint32_t arg1);
void sub_404C20(uint32_t arg0, uint32_t arg1);
void sub_404D70(uint32_t arg0, uint32_t arg1);
void sub_404F10(uint32_t arg0, uint32_t arg1);
void sub_4050B0(uint32_t arg0, uint32_t arg1);
void sub_405250(uint32_t arg0, uint32_t arg1);
uint32_t sub_4053F0();
void sub_4058E0(uint32_t arg0, uint32_t arg1);
uint32_t sub_4059B0();
void sub_405A80(uint32_t arg0);
uint32_t sub_405B10();
void sub_405C10(uint32_t arg0);
uint32_t sub_405CF0(uint32_t arg0);
void sub_405ED0(uint32_t arg0);
void sub_406030(uint32_t arg0);
void sub_4062A0(uint32_t arg0);
void sub_406460(uint32_t arg0);
uint32_t sub_4065D0();
void sub_406900(uint32_t arg0);
uint32_t sub_406920(uint32_t arg0, uint32_t arg01);
uint32_t sub_406A50();
uint32_t sub_406B00(uint32_t arg0);
uint32_t sub_406B20(uint32_t arg0, uint32_t arg1);
uint32_t sub_406B50(uint32_t arg0);
uint32_t sub_406B75(uint32_t arg0, uint32_t arg1);
uint32_t sub_406B98();
uint32_t sub_406C43();
uint32_t sub_406C4B();
uint32_t sub_406C67();
uint32_t sub_406E49();
void sub_406E53(uint32_t arg0);
uint32_t sub_406E61(uint32_t arg0, uint32_t arg1);
uint32_t sub_406EA3(uint32_t arg0);
uint32_t sub_406EDD();
uint32_t sub_406F74(uint32_t arg0, uint32_t arg1, uint32_t arg2, void* arg3, uint32_t arg4, uint32_t arg5);
uint8_t sub_406FD8(uint32_t arg0);
uint8_t sub_407011(uint32_t arg0);
uint8_t sub_407098(uint32_t arg0);
uint32_t sub_40712F(uint32_t arg0);
uint8_t sub_40714C(uint32_t arg0, uint32_t arg1);
uint32_t sub_407174(uint32_t arg0);
uint32_t sub_4071A2(uint32_t arg0);
uint32_t sub_4071C5(uint32_t arg0);
uint32_t sub_4071DA();
void sub_407227();
uint32_t sub_407272();
uint32_t sub_407275();
uint32_t sub_407279();
uint32_t sub_40727C();
uint32_t sub_407282();
uint32_t sub_407285();
void sub_407288();
uint8_t sub_4072A0();
uint32_t sub_4072A3();
void sub_4072C4();
void sub_4072C7();
uint32_t sub_4072CA();
uint32_t sub_4072D0();
uint32_t sub_4072ED();
uint32_t sub_4072F9();
uint32_t sub_4072FF();
uint32_t sub_407305(uint32_t arg0);
uint32_t sub_40741A();
uint32_t sub_40744A();
uint32_t sub_40744F();
uint32_t sub_407452();
uint32_t sub_407494();
uint32_t sub_4074A0();
uint32_t sub_4074A3(uint32_t arg0);
void sub_4074F9();
void sub_407504();
void sub_407530();
void sub_407540(uint32_t arg0, uint32_t arg1);
uint32_t sub_407560(uint32_t arg0, uint32_t arg1);
void sub_4075B0();
uint32_t sub_4075C4(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg31);
void sub_4075F3();
uint32_t sub_4075F6(uint32_t arg0);
uint32_t sub_407600(uint32_t arg0);
uint32_t sub_40760A(uint32_t arg0, uint32_t arg1);
uint32_t sub_407617(uint32_t arg0);
uint32_t sub_407632(uint32_t arg0);
uint32_t sub_407654(uint32_t arg0);
uint32_t sub_40767A();
uint32_t sub_40768B(uint32_t arg0);
void sub_4076BF(uint32_t arg0);
uint32_t sub_4076DE(uint32_t arg0);
uint32_t sub_4076F9(uint32_t arg0);
uint32_t sub_407708(uint32_t arg0, uint32_t arg1, uint32_t arg2);
uint32_t sub_407735(uint32_t arg0, uint32_t arg1, uint32_t arg2);
uint32_t sub_407769(uint32_t arg0, uint32_t arg1, uint32_t arg2);
void sub_4077A5(uint32_t arg0, uint32_t arg1, uint32_t arg2);
void sub_4077D0();
uint32_t sub_4077EC(uint32_t arg0, uint32_t arg1, uint32_t arg2);
void sub_407818(uint32_t arg0);
uint32_t sub_40781D();
uint32_t sub_407B37();
void sub_407B43(uint32_t arg0);
uint32_t sub_407B51(uint32_t arg0);
uint32_t sub_407B79(void);
uint32_t sub_407C74();
uint32_t sub_407C81(uint32_t arg0);
uint32_t sub_407D51(uint32_t arg0, uint32_t arg1, uint32_t arg2);
uint8_t sub_407FC9();
uint8_t sub_407FCC();
uint8_t sub_407FCF();
uint8_t sub_407FD2();
uint8_t sub_407FD5();
uint32_t sub_407FD8();
uint32_t sub_407FDB(uint32_t arg0, uint32_t arg1);
void sub_408060();
void sub_408068();
uint32_t sub_408075(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);
extern void _longjmpex(int32_t *, int32_t);
static uint32_t sub_401250_seh_filter_4199065(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4013F0_seh_filter_4199493(void* exception_pointers, void* arg0, void* frame);
uint64_t _seh_longjmp_unwind(void);
extern __attribute__((returns_twice)) int32_t _setjmp3(int32_t *, int32_t, ...);
static uint32_t sub_401580_seh_filter_4200067(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4200193(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4200319(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4200442(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4200621(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4200812(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4200939(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4201106(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4201263(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4201423(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4201579(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4201664(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4201867(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4201952(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4202155(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4204603(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4204781(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4209976(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4210381(void* exception_pointers, void* frame);
static uint32_t sub_401580_seh_filter_4210433(void* exception_pointers, void* frame);
static uint32_t sub_404660_seh_filter_4212465(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404750_seh_filter_4212709(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404840_seh_filter_4213045(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404990_seh_filter_4213387(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404AE0_seh_filter_4213707(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404C20_seh_filter_4214032(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404D70_seh_filter_4214307(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404D70_seh_filter_4214456(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404F10_seh_filter_4214723(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_404F10_seh_filter_4214877(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4050B0_seh_filter_4215139(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4050B0_seh_filter_4215289(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_405250_seh_filter_4215560(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_405250_seh_filter_4215709(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4058E0_seh_filter_4217206(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_406030_seh_filter_4219246(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_406030_seh_filter_4219322(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4062A0_seh_filter_4219675(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4062A0_seh_filter_4219736(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4062A0_seh_filter_4219787(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4062A0_seh_filter_4219831(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_406460_seh_filter_4220287(void* exception_pointers, void* arg0, void* frame);
static uint32_t sub_4065D0_seh_filter_4220465(void* exception_pointers, void* frame);
uint32_t _CxxThrowException(uint32_t, uint32_t);
uint64_t __CxxLongjmpUnwind(void);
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
static uint32_t sub_406C67_seh_filter_4222353(void* exception_pointers, void* frame);
extern int32_t _seh_filter_dll(unsigned long, struct _EXCEPTION_POINTERS *);
extern int32_t _initialize_onexit_table(struct _onexit_table_t *);
static uint32_t sub_407098_seh_filter_4223232(void* exception_pointers, void* frame);
extern int32_t _crt_atexit(void (*)(void));
extern int32_t _register_onexit_function(struct _onexit_table_t *, int32_t (*)(void));
extern int32_t _crt_at_quick_exit(void (*)(void));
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
extern uint8_t unk_400000[59540];
/* neverd.image-code: 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x409124=sub_406B98 0x4091AC=sub_406B75 0x4091AC=sub_406B75 0x4091AC=sub_406B75 0x4091AC=sub_406B75 0x4091AC=sub_406B75 0x4091AC=sub_406B75 0x4091AC=sub_406B75 0x4091AC=sub_406B75 0x4091AC=sub_406B75 */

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
    call2 = sub_4045A0(arg1, 0);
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
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401090, 0x40110E) */
void sub_401090(uint32_t arg0, uint32_t arg1) {
    uint32_t var_m30;
    uint32_t var_m20;

L_frame_setup:
    __try {
        var_m20 = 1;
        var_m30 = arg0;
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
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401110, 0x401194) */
void sub_401110(uint32_t arg0, uint32_t arg1, uint32_t arg2) {
    void* memptr103_normal3;
    void* memptr1034;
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
        sub_401050(arg0, arg1, 0);
L_bb_2_seh_cont:
        var_m20 = 0;
    } __finally {
        if (AbnormalTermination()) {
            memptr1034 = (void*)arg2;
            if (!(var_m20)) {
                *(uint32_t *)memptr1034 = 100;
                goto L_bb_7;
            }
            *(uint32_t *)memptr1034 = 99;
L_bb_7:
            goto seh_finally_end7; /* __finally */
seh_finally_end7:;
        }
    }
    memptr103_normal3 = (void*)arg2;
    if (!(var_m20)) {
        *(uint32_t *)memptr103_normal3 = 100;
        goto L_bb_3_finally_after;
    }
    *(uint32_t *)memptr103_normal3 = 99;
L_bb_3_finally_after:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4011A0, 0x401245) */
uint32_t sub_4011A0(uint32_t arg0, uint32_t arg1) {
    void* memptr620;
    uint32_t ld631;
    uint32_t ld832;
    uint32_t ld883;
    uint32_t ld934;
    uint32_t ld108_normal6;
    void* memptr1187;
    void* memptr1078;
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
            memptr620 = (void*)arg1;
            ld631 = *((uint32_t volatile*)(memptr620));
            *(uint32_t*)memptr620 = (ld631 + 1);
            var_m2C = 0;
            var_m30 = 0;
            var_m34 = 0;
            var_m38 = -1073741675;
            ld832 = *((uint32_t volatile*)(&var_m34));
            ld883 = *((uint32_t volatile*)(&var_m30));
            ld934 = *((uint32_t volatile*)(&var_m2C));
            RaiseException(-1073741675, ld832, ld883, (const uintptr_t *)(uintptr_t)(ld934));
            neverd_seh_normal = 1;
            goto L_bb_5_normal;
        } __finally {
            if (!neverd_seh_normal) {
                memptr1078 = (void*)arg1;
                *(uint32_t *)memptr1078 += 1;
            }
        }
L_bb_5_normal:
        neverd_seh_normal = 0;
        ld108_normal6 = *((uint32_t volatile*)(memptr620));
        *(uint32_t*)memptr620 = (ld108_normal6 + 1);
        neverd_seh_normal = 1;
        goto L_bb_9_normal;
    } __finally {
        if (!neverd_seh_normal) {
            memptr1187 = (void*)arg1;
            *(uint32_t *)memptr1187 += 1;
            _longjmpex((int32_t *)(uintptr_t)(arg0), 1);
            __builtin_unreachable();
        }
    }
L_bb_9_normal:
    *(uint32_t *)memptr620 += 1;
    _longjmpex((int32_t *)(uintptr_t)(arg0), 1);
    __builtin_unreachable();
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401250, 0x401313) */
void sub_401250(uint32_t arg0, uint32_t arg1) {
    void* memptr1433;
    uint32_t ld1444;
    void* memptr165_normal5;
    void* memptr1656;
    uint32_t arg0_filter7;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m34;
        uint8_t gap10[128];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter7 = arg0;
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            frame0.var_m34 = arg0;
            sub_401030(arg0);
            neverd_seh_normal = 1;
            goto L_bb_12_normal;
        } __except ((int32_t)sub_401250_seh_filter_4199065((void *)GetExceptionInformation(), &arg0_filter7, &frame0)) {
            goto L_bb_8;
        }
L_bb_8:
        memptr1433 = (void*)arg1;
        ld1444 = *((uint32_t volatile*)(memptr1433));
        *(uint32_t*)memptr1433 = (ld1444 + 1);
        neverd_seh_normal = 1;
        goto L_bb_12_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            memptr1656 = (void*)arg1;
            *(uint32_t *)memptr1656 += 1;
        }
    }
L_bb_12_local_unwind:
    *(uint32_t *)memptr1433 += 1;
    goto L_bb_13;
L_bb_12_normal:
    memptr165_normal5 = (void*)arg1;
    *(uint32_t *)memptr165_normal5 += 1;
    goto L_bb_13;
L_bb_13:
    return;
}

uint32_t sub_401320(uint32_t arg0, uint32_t arg1) {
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

uint32_t sub_401370(uint32_t arg0, uint32_t arg1) {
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
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4013F0, 0x40148B) */
uint32_t sub_4013F0(uint32_t arg0) {
    void* memptr815;
    uint32_t ld820;
    uint32_t ld1021;
    uint32_t ld1072;
    uint32_t ld1123;
    void* memptr1437;
    void* memptr1538;
    uint32_t add1559;
    uint32_t arg0_filter10;
    _Alignas(16) struct {
        uint8_t gap0[8];
        uint32_t var_m38;
        uint32_t var_m34;
        uint32_t var_m30;
        uint32_t var_m2C;
        uint8_t gap18[120];
    } frame0;

L_frame_setup:
    arg0_filter10 = arg0;
    __try {
        memptr815 = (void*)arg0;
        ld820 = *((uint32_t volatile*)(memptr815));
        *(uint32_t*)memptr815 = (ld820 + 5);
        frame0.var_m2C = 0;
        frame0.var_m30 = 0;
        frame0.var_m34 = 0;
        frame0.var_m38 = -1073741675;
        ld1021 = *((uint32_t volatile*)(&frame0.var_m34));
        ld1072 = *((uint32_t volatile*)(&frame0.var_m30));
        ld1123 = *((uint32_t volatile*)(&frame0.var_m2C));
        RaiseException(-1073741675, ld1021, ld1072, (const uintptr_t *)(uintptr_t)(ld1123));
L_bb_2_seh_cont:
    } __except ((int32_t)sub_4013F0_seh_filter_4199493((void *)GetExceptionInformation(), &arg0_filter10, &frame0)) {
L_bb_4:
        memptr1437 = (void*)arg0;
        *(uint32_t *)memptr1437 += 7;
        goto L_bb_5;
    }
L_bb_5:
    memptr1538 = (void*)arg0;
    add1559 = (*(uint32_t *)memptr1538 += 9);
    return add1559;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401490, 0x40152D) */
void sub_401490(uint32_t arg0) {
    void* memptr690;
    uint32_t ld701;
    uint32_t ld81_normal2;
    void* memptr96_local_unwind3;
    void* memptr964;
    void* memptr805;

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
            memptr690 = (void*)arg0;
            ld701 = *((uint32_t volatile*)(memptr690));
            *(uint32_t*)memptr690 = (ld701 + 1);
            neverd_seh_normal = 1;
            goto L_bb_6_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup6:
                memptr805 = (void*)arg0;
                *(uint32_t *)memptr805 += 1;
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
        ld81_normal2 = *((uint32_t volatile*)(memptr690));
        *(uint32_t*)memptr690 = (ld81_normal2 + 1);
        neverd_seh_normal = 1;
        goto L_bb_12_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            memptr964 = (void*)arg0;
            *(uint32_t *)memptr964 += 1;
        }
    }
L_bb_12_local_unwind:
    memptr96_local_unwind3 = (void*)arg0;
    *(uint32_t *)memptr96_local_unwind3 += 1;
    return;
}

uint32_t sub_401530(uint32_t arg0) {
    return arg0;
}

double sub_401540(uint32_t arg0, uint32_t arg1) {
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
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401580, 0x40459A) */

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
uint32_t sub_401580() {
    uint32_t call38;
    uint32_t call456439;
    uint32_t ld458640;
    uint32_t ld463741;
    uint32_t call464742;
    uint32_t call465743;
    uint32_t call466744;
    uint32_t ld468545;
    uint32_t ld472846;
    uint32_t call473947;
    uint32_t call474948;
    uint32_t call475949;
    uint32_t ld477750;
    uint32_t ld479951;
    uint32_t ld480452;
    uint32_t ld480953;
    uint32_t ld486155;
    uint32_t call487256;
    uint32_t call488257;
    uint32_t call489258;
    uint32_t ld491059;
    uint32_t ld493260;
    uint32_t ld493761;
    uint32_t ld494262;
    uint32_t ld499564;
    uint32_t call500665;
    uint32_t call501666;
    uint32_t call502667;
    uint32_t ld504468;
    uint32_t ld505669;
    uint32_t ld506070;
    uint32_t ld506671;
    uint32_t ld507172;
    uint32_t ld507873;
    uint32_t ld511974;
    uint32_t call513075;
    uint32_t call514076;
    uint32_t call515077;
    uint32_t ld517278;
    uint32_t ld519479;
    uint32_t ld519980;
    uint32_t ld520481;
    uint32_t ld5238_normal83;
    uint32_t ld5249_normal84;
    uint32_t ld530085;
    uint32_t call531186;
    uint32_t call532187;
    uint32_t call533188;
    uint32_t ld535389;
    uint32_t ld536590;
    uint32_t ld536991;
    uint32_t ld537592;
    uint32_t ld538093;
    uint32_t ld538794;
    uint32_t ld5415_normal95;
    uint32_t ld5426_normal96;
    uint32_t ld547797;
    uint32_t call548898;
    uint32_t call549899;
    uint32_t call5508100;
    uint32_t ld5526101;
    uint32_t ld5616103;
    uint32_t call5627104;
    uint32_t call5637105;
    uint32_t call5647106;
    uint32_t ld5665107;
    uint32_t ld5679108;
    uint32_t ld5690109;
    uint32_t ld5783111;
    uint32_t call5794112;
    uint32_t call5804113;
    uint32_t call5814114;
    uint32_t ld5921116;
    uint32_t call5932117;
    uint32_t call5942118;
    uint32_t call5952119;
    uint32_t ld5977120;
    uint32_t ld5988121;
    uint32_t ld6084123;
    uint32_t call6095124;
    uint32_t call6105125;
    uint32_t call6115126;
    uint32_t ld6269129;
    uint32_t call6280130;
    uint32_t call6290131;
    uint32_t ld6326132;
    uint32_t call6337133;
    uint32_t call6347134;
    uint32_t call6357135;
    uint32_t ld6377136;
    uint32_t ld6388137;
    uint32_t ld6539140;
    uint32_t call6550141;
    uint32_t call6560142;
    uint32_t ld6596143;
    uint32_t call6607144;
    uint32_t call6617145;
    uint32_t call6627146;
    uint32_t ld6701148;
    uint32_t ld6754149;
    uint32_t call6765150;
    uint32_t call6775151;
    uint32_t call6785152;
    uint32_t ld6803153;
    uint32_t ld6822_normal154;
    uint32_t EBP_51_0155;
    uint32_t sub6831156;
    uint32_t ld6864157;
    uint32_t ld6875158;
    uint32_t call6886159;
    uint32_t call6896160;
    uint32_t call6906161;
    uint32_t ld6924162;
    uint32_t ld6949164;
    uint32_t ld6982_local_unwind165;
    uint32_t ld6982_normal166;
    uint32_t ld7026167;
    uint32_t call7037168;
    uint32_t call7047169;
    uint32_t call7057170;
    uint32_t ld7075171;
    uint32_t ld7094_normal172;
    uint32_t EBP_57_0173;
    uint32_t add7102174;
    uint32_t ld7128175;
    uint32_t ld7139176;
    uint32_t sub7141177;
    uint32_t call7151178;
    uint32_t call7161179;
    uint32_t call7171180;
    uint32_t ld7189181;
    uint32_t add7197182;
    uint32_t ld7243184;
    uint32_t ld7254185;
    uint32_t call7265186;
    uint32_t call7275187;
    uint32_t call7285188;
    uint32_t ld7303189;
    uint32_t add7311190;
    uint32_t ld7354192;
    uint32_t ld7365193;
    uint32_t call7376194;
    uint32_t call7386195;
    uint32_t call7396196;
    uint32_t add7410197;
    uint32_t ld7417198;
    uint32_t call7436199;
    uint32_t ld7452200;
    uint32_t add7462201;
    uint32_t ld7478202;
    uint32_t ld7490203;
    uint32_t ld7501204;
    uint32_t call7513205;
    uint32_t call7523206;
    uint32_t call7533207;
    uint32_t add7547208;
    uint32_t ld7554209;
    uint32_t call7573210;
    uint32_t ld7589211;
    uint32_t ld7637212;
    uint32_t ld7649213;
    uint32_t ld7660214;
    uint32_t call7671215;
    uint32_t call7681216;
    uint32_t call7691217;
    uint32_t add7705218;
    uint32_t ld7712219;
    uint32_t call773115986220;
    uint32_t ld7747221;
    uint32_t ld7759222;
    uint32_t ld7825223;
    uint32_t ld7836224;
    uint32_t call7847225;
    uint32_t call7857226;
    uint32_t call7867227;
    uint32_t add7881228;
    uint32_t ld7888229;
    uint32_t call7907230;
    uint32_t ld7923231;
    uint32_t ld7945232;
    uint32_t ld7950233;
    uint32_t ld7955234;
    uint32_t ld7985_normal236;
    uint32_t ld8022237;
    uint32_t ld8046238;
    uint32_t call8057239;
    uint32_t call8067240;
    uint32_t call8077241;
    uint32_t ld8098242;
    uint32_t call8118243;
    uint32_t ld8134244;
    uint32_t ld8156245;
    uint32_t ld8161246;
    uint32_t ld8166247;
    uint32_t ld8196_normal249;
    uint32_t ld8216_normal250;
    uint32_t ld8290251;
    uint32_t call8301252;
    uint32_t call8311253;
    uint32_t call8321254;
    uint32_t ld8342255;
    uint32_t call8361256;
    uint32_t ld8377257;
    uint32_t ld8427_normal259;
    uint32_t ld8447_normal260;
    uint32_t ld8495261;
    uint32_t call8506262;
    uint32_t call8516263;
    uint32_t call8526264;
    uint32_t ld8547265;
    uint32_t call8566266;
    uint32_t ld8582267;
    uint32_t ld8632_normal269;
    uint32_t ld8652_normal270;
    uint32_t ld8727271;
    uint32_t call8738272;
    uint32_t call8748273;
    uint32_t call8758274;
    uint32_t ld8776275;
    uint32_t ld8841277;
    uint32_t ld8878278;
    uint32_t call8889279;
    uint32_t call8899280;
    uint32_t call8909281;
    uint32_t ld8927282;
    uint32_t ld9031284;
    uint32_t call9042285;
    uint32_t call9052286;
    uint32_t call9062287;
    uint32_t call9073288;
    uint32_t call9084289;
    uint32_t ld9124290;
    uint32_t ld9132291;
    uint32_t add9133292;
    uint32_t ld9179293;
    uint32_t call9190294;
    uint32_t call9200295;
    uint32_t call9210296;
    uint32_t ld9251297;
    uint32_t ld9273298;
    uint32_t ld9333299;
    uint32_t call9345300;
    uint32_t call9355301;
    uint32_t call9365302;
    uint32_t ld9406303;
    uint32_t ld9415304;
    uint32_t add9416305;
    uint32_t ld9427306;
    uint32_t ld9440307;
    uint32_t add9453308;
    uint32_t ld9487309;
    uint32_t call9498310;
    uint32_t call9508311;
    uint32_t call9518312;
    uint32_t ld9559313;
    uint32_t ld9600_local_unwind314;
    uint32_t ld9581315;
    uint32_t ld9600_normal316;
    uint32_t ld9613317;
    uint32_t ld9671318;
    uint32_t call9683319;
    uint32_t call9693320;
    uint32_t call9703321;
    uint32_t ld9722322;
    uint32_t ld9743323;
    uint32_t ld9752324;
    uint32_t EBP_102_0325;
    uint32_t ld9799326;
    uint32_t call9810327;
    uint32_t call9820328;
    uint32_t call9830329;
    uint32_t ld9849330;
    uint32_t ld9870331;
    uint32_t ld9879332;
    uint32_t ld9903_normal333;
    uint32_t EBP_104_0334;
    uint32_t ld9950335;
    uint32_t call9961336;
    uint32_t call9971337;
    uint32_t call9981338;
    uint32_t ld10000339;
    uint32_t ld10021340;
    uint32_t ld10030341;
    uint32_t ld10054_normal342;
    uint32_t ld10066343;
    uint32_t EBP_108_0344;
    uint32_t ld10109345;
    uint32_t call10120346;
    uint32_t call10130347;
    uint32_t call10140348;
    uint32_t ld10180349;
    uint32_t ld10191350;
    uint32_t ld10239351;
    uint32_t call10250352;
    uint32_t call10260353;
    uint32_t call10270354;
    uint32_t ld10312355;
    uint32_t ld10333356;
    uint32_t ld10395357;
    uint32_t call10406358;
    uint32_t call10416359;
    uint32_t call10426360;
    uint32_t ld10466361;
    uint32_t ld10477362;
    uint32_t ld10489363;
    uint32_t ld10502364;
    uint32_t ld10550365;
    uint32_t call10561366;
    uint32_t call10571367;
    uint32_t call10581368;
    uint32_t ld10623369;
    uint32_t ld10670_local_unwind370;
    uint32_t ld10644371;
    uint32_t ld10670_normal372;
    uint32_t ld10682373;
    uint32_t ld10738374;
    uint32_t call10749375;
    uint32_t call10759376;
    uint32_t call10769377;
    uint32_t ld10799378;
    uint32_t ld10810379;
    uint32_t ld10853380;
    uint32_t call10864381;
    uint32_t call10874382;
    uint32_t call10884383;
    uint32_t ld10914384;
    uint32_t ld10925385;
    uint32_t ld10944_normal386;
    uint32_t ld10997387;
    uint32_t call11008388;
    uint32_t call11018389;
    uint32_t call11028390;
    uint32_t ld11058391;
    uint32_t ld11069392;
    uint32_t ld11089_normal393;
    uint32_t ld11101394;
    uint32_t ld11144395;
    uint32_t call11155396;
    uint32_t call11165397;
    uint32_t call11175398;
    uint32_t ld11243399;
    uint32_t ld11254400;
    uint32_t ld11302401;
    uint32_t call11313402;
    uint32_t call11323403;
    uint32_t call11333404;
    uint32_t ld11401405;
    uint32_t ld11425406;
    uint32_t ld11487407;
    uint32_t call11498408;
    uint32_t call11508409;
    uint32_t call11518410;
    uint32_t ld11586411;
    uint32_t ld11597412;
    uint32_t ld11609413;
    uint32_t ld11622414;
    uint32_t ld11670415;
    uint32_t call11681416;
    uint32_t call11691417;
    uint32_t call11701418;
    uint32_t ld11769419;
    uint32_t ld11815_local_unwind420;
    uint32_t ld11789421;
    uint32_t ld11815_normal422;
    uint32_t ld11827423;
    uint32_t ld11883424;
    uint32_t call11894425;
    uint32_t call11904426;
    uint32_t call11914427;
    uint32_t ld11982428;
    uint32_t ld11993429;
    uint32_t ld12038430;
    uint32_t call12049431;
    uint32_t call12059432;
    uint32_t call12069433;
    uint32_t ld12137434;
    uint32_t ld12148435;
    uint32_t ld12172_normal436;
    uint32_t ld12224437;
    uint32_t call12235438;
    uint32_t call12245439;
    uint32_t call12255440;
    uint32_t ld12323441;
    uint32_t ld12334442;
    uint32_t ld12354_normal443;
    uint32_t ld12366444;
    uint32_t ld12409445;
    uint32_t call12420446;
    uint32_t call12430447;
    uint32_t call12440448;
    uint32_t ld12462449;
    uint32_t call1247015996450;
    uint32_t ld12482451;
    uint32_t ld12490452;
    uint32_t ld12502453;
    uint32_t ld12561454;
    uint32_t call12572455;
    uint32_t call12582456;
    uint32_t call12592457;
    uint32_t ld12618458;
    uint32_t ld12631459;
    uint32_t ld12639460;
    uint32_t call1264715997461;
    uint32_t ld12657462;
    uint32_t ld12665463;
    uint32_t ld12677464;
    uint32_t ld12737465;
    uint32_t call12748466;
    uint32_t call12758467;
    uint32_t call12768468;
    uint32_t ld12790469;
    uint32_t ld12802470;
    uint32_t ld12813471;
    uint32_t ld12825472;
    uint32_t ld12885473;
    uint32_t call12896474;
    uint32_t call12906475;
    uint32_t call12916476;
    uint32_t ld12942477;
    uint32_t call1295015998478;
    uint32_t ld12962479;
    uint32_t ld12970480;
    uint32_t ld12982481;
    uint32_t ld13011_normal482;
    uint32_t ld13019_normal483;
    uint32_t ld13031484;
    uint32_t call1303915999485;
    uint32_t ld13051486;
    uint32_t ld13059487;
    uint32_t ld13071488;
    uint32_t ld13131489;
    uint32_t call13142490;
    uint32_t call13152491;
    uint32_t call13162492;
    uint32_t ld13188493;
    uint32_t call1319616000494;
    uint32_t ld13208495;
    uint32_t ld13216496;
    uint32_t ld13228497;
    uint32_t ld13257_normal498;
    uint32_t ld13265_normal499;
    uint32_t ld13279500;
    uint32_t ld13339501;
    uint32_t call13350502;
    uint32_t call13360503;
    uint32_t call13370504;
    uint32_t ld13388505;
    uint32_t ld13410506;
    uint32_t ld13415507;
    uint32_t ld13420508;
    uint32_t ld13455510;
    uint32_t ld13511511;
    uint32_t call13522512;
    uint32_t call13532513;
    uint32_t call13542514;
    uint32_t ld13564515;
    uint32_t ld13601_normal516;
    uint32_t ld13659517;
    uint32_t call13670518;
    uint32_t call13680519;
    uint32_t call13690520;
    uint32_t call13701521;
    uint32_t call13712522;
    uint32_t ld13730523;
    uint32_t ld13752524;
    uint32_t ld13757525;
    uint32_t ld13762526;
    uint32_t ld13793528;
    uint32_t ld13816529;
    uint32_t ld13821530;
    uint32_t ld13826531;
    uint32_t ld13879533;
    uint32_t call13890534;
    uint32_t call13900535;
    uint32_t call13910536;
    uint32_t ld13928537;
    uint32_t ld13951538;
    uint32_t ld13956539;
    uint32_t ld13961540;
    uint32_t ld14007542;
    uint32_t call14018543;
    uint32_t call14028544;
    uint32_t call14038545;
    uint32_t call14049546;
    uint32_t call14060547;
    uint32_t call14086548;
    uint32_t and14103549;
    uint32_t call14123550;
    double call1414916005551;
    double x87_narrow552;
    uint64_t v553;
    double call1417816006554;
    double x87_narrow14187555;
    uint64_t v556;
    uint32_t ld14198557;
    uint32_t ld14235558;
    uint32_t call14246559;
    uint32_t call14256560;
    uint32_t ld14271561;
    uint32_t call14291562;
    uint32_t call14302563;
    uint32_t ld14320564;
    uint32_t ld14343_normal565;
    uint32_t ld14365_normal566;
    uint32_t ld14370_normal567;
    uint32_t ld14375_normal568;
    uint32_t ld14421570;
    uint32_t call14432571;
    uint32_t call14442572;
    uint32_t call14452573;
    uint32_t ld14470574;
    uint32_t ld14492575;
    uint32_t ld14497576;
    uint32_t ld14502577;
    uint32_t ld14532_normal579;
    uint32_t ld14554_normal580;
    uint32_t ld14559_normal581;
    uint32_t ld14564_normal582;
    uint32_t ld14610584;
    uint32_t call14621585;
    uint32_t call14631586;
    uint32_t call14641587;
    uint32_t ld14659588;
    uint32_t ld14678_normal589;
    uint32_t ld14690_normal590;
    uint32_t ld14694_normal591;
    uint32_t ld14700_normal592;
    uint32_t ld14704_normal593;
    uint32_t ld14711_normal594;
    uint32_t ld14721_normal595;
    uint32_t ld14758596;
    uint32_t call14769597;
    uint32_t call14779598;
    uint32_t call14789599;
    uint32_t ld14807600;
    uint32_t ld14819601;
    uint32_t ld14823602;
    uint32_t ld14829603;
    uint32_t ld14834604;
    uint32_t ld14841605;
    uint32_t ld14851606;
    uint32_t ld14876_normal607;
    uint32_t ld14888_normal608;
    uint32_t ld14892_normal609;
    uint32_t ld14898_normal610;
    uint32_t ld14903_normal611;
    uint32_t ld14910_normal612;
    uint32_t ld14919_normal613;
    uint32_t ld14956614;
    uint32_t call14967615;
    uint32_t call14977616;
    uint32_t call14987617;
    uint32_t ld15001618;
    uint32_t ld15005619;
    uint32_t ld15011620;
    uint32_t ld15016621;
    uint32_t ld15023622;
    uint32_t ld15082_normal623;
    uint32_t ld15094_normal624;
    uint32_t ld15098_normal625;
    uint32_t ld15104_normal626;
    uint32_t ld15108_normal627;
    uint32_t ld15115_normal628;
    uint32_t ld15059_normal_normal629;
    uint32_t ld15070_normal_normal630;
    uint32_t ld15150631;
    uint32_t call15161632;
    uint32_t call15171633;
    uint32_t call15181634;
    uint32_t ld15205635;
    uint32_t ld15210636;
    uint32_t ld15215637;
    uint32_t ld15280_normal639;
    uint32_t ld15302_normal640;
    uint32_t ld15307_normal641;
    uint32_t ld15312_normal642;
    uint32_t ld15257_normal_normal644;
    uint32_t ld15268_normal_normal645;
    uint32_t ld15358646;
    uint32_t call15369647;
    uint32_t call15379648;
    uint32_t call15387649;
    uint32_t call15394650;
    uint32_t call15403651;
    uint32_t ld13601652;
    uint32_t ld14370653;
    uint32_t ld14375654;
    uint32_t ld14559656;
    uint32_t ld14564657;
    uint32_t ld14694659;
    uint32_t ld14704660;
    uint32_t ld14892661;
    uint32_t ld14903662;
    uint32_t ld15098663;
    uint32_t ld15108664;
    uint32_t ld15307665;
    uint32_t ld15312666;
    _Alignas(16) struct {
        uint8_t gap0[32];
        uint32_t var_m140;
        uint32_t var_m13C;
        uint8_t gap28[92];
        uint32_t var_mDC;
        uint32_t var_mD8;
        uint32_t var_mD4;
        uint32_t var_mD0;
        uint32_t var_mCC;
        uint32_t var_mC8;
        uint32_t var_mC4;
        uint32_t var_mC0;
        uint32_t var_mBC;
        uint32_t var_mB8;
        uint32_t var_mB4;
        uint8_t gapB0[40];
        uint32_t var_m88;
        uint32_t var_m84;
        uint32_t var_m80;
        uint32_t var_m7C;
        uint32_t var_m78;
        uint32_t var_m74;
        uint32_t var_m70;
        uint32_t var_m6C;
        uint32_t var_m68;
        uint32_t var_m64;
        uint8_t gap100[40];
        uint32_t var_m38;
        uint8_t gap12C[4];
        uint32_t var_m30;
        uint32_t var_m2C;
        uint32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap144[20];
        uint32_t var_m8;
        uint8_t gap15C[84];
    } frame0;

    volatile unsigned char neverd_seh_normal;
    volatile unsigned char seh_inner_normal668;
    volatile unsigned char seh_inner_normal669;
    volatile unsigned char seh_inner_normal670;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    frame0.var_m8 = -1;
    goto L_bb_1;
L_bb_1:
    frame0.var_m30 = 1;
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB000U);
    call38 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB000U), 0);
    frame0.var_m2C = 0;
    frame0.var_m38 = 0;
    frame0.var_m38 += 4095;
    frame0.var_m28 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB01CU);
    call456439 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB01CU), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_2;
L_bb_2:
    neverd_seh_normal = 0;
    __try {
        frame0.var_m80 = 1;
        ld458640 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld458640 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_3;
L_bb_3:
        frame0.var_m80 = 0;
        neverd_seh_normal = 1;
        goto L_bb_4_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup890:
            goto seh_cleanup891;
seh_cleanup891:
            if (((unsigned)frame0.var_m80 != 0)) {
                goto seh_cleanup892;
            } else {
                goto seh_cleanup894;
            }
seh_cleanup892:
            goto seh_cleanup893;
seh_cleanup893:
            goto seh_cleanup_done895;
seh_cleanup894:
            frame0.var_m20 += 1;
            goto seh_cleanup893;
seh_cleanup_done895:;
        }
    }
L_bb_4_normal:
    if (((unsigned)frame0.var_m80 != 0)) {
        goto L_bb_7;
    } else {
        goto L_bb_5_normal;
    }
L_bb_5_normal:
    frame0.var_m20 += 1;
    goto L_bb_7;
L_bb_7:
    if (((unsigned)frame0.var_m20 == 2)) {
        goto L_bb_9;
    } else {
        goto L_bb_8;
    }
L_bb_8:
    ld463741 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld463741;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB02CU);
    call464742 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB02CU), ld463741);
    goto L_bb_10;
L_bb_9:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB040U);
    call465743 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB040U), 0);
    goto L_bb_10;
L_bb_10:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB04CU);
    call466744 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB04CU), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_11;
L_bb_11:
    __try {
        ld468545 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld468545 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_14;
    } __except ((int32_t)sub_401580_seh_filter_4200067((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_13;
    }
L_bb_13:
    frame0.var_m20 += 1;
    goto L_bb_14;
L_bb_14:
    if (((unsigned)frame0.var_m20 == 1)) {
        goto L_bb_16;
    } else {
        goto L_bb_15;
    }
L_bb_15:
    ld472846 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld472846;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB05CU);
    call473947 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB05CU), ld472846);
    goto L_bb_17;
L_bb_16:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB070U);
    call474948 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB070U), 0);
    goto L_bb_17;
L_bb_17:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB07CU);
    call475949 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB07CU), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_18;
L_bb_18:
    __try {
        ld477750 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld477750 - 1);
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_m13C = 0;
        frame0.var_m140 = -1073741675;
        ld479951 = *((uint32_t volatile*)(&frame0.var_m13C));
        ld480452 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld480953 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld479951, ld480452, (const uintptr_t *)(uintptr_t)(ld480953));
        goto L_bb_18_seh_cont;
L_bb_18_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_21;
    } __except ((int32_t)sub_401580_seh_filter_4200193((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_20;
    }
L_bb_20:
    frame0.var_m20 -= 1;
    goto L_bb_21;
L_bb_21:
    if (((unsigned)frame0.var_m20 == (unsigned)-1)) {
        goto L_bb_23;
    } else {
        goto L_bb_22;
    }
L_bb_22:
    ld486155 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld486155;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB08CU);
    call487256 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB08CU), ld486155);
    goto L_bb_24;
L_bb_23:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0A0U);
    call488257 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0A0U), 0);
    goto L_bb_24;
L_bb_24:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0ACU);
    call489258 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0ACU), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_25;
L_bb_25:
    __try {
        ld491059 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld491059 + 1);
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_m13C = 0;
        frame0.var_m140 = -1073741675;
        ld493260 = *((uint32_t volatile*)(&frame0.var_m13C));
        ld493761 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld494262 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld493260, ld493761, (const uintptr_t *)(uintptr_t)(ld494262));
        goto L_bb_25_seh_cont;
L_bb_25_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_28;
    } __except ((int32_t)sub_401580_seh_filter_4200319((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_27;
    }
L_bb_27:
    frame0.var_m20 += 1;
    goto L_bb_28;
L_bb_28:
    if (((unsigned)frame0.var_m20 == 2)) {
        goto L_bb_30;
    } else {
        goto L_bb_29;
    }
L_bb_29:
    ld499564 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld499564;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0BCU);
    call500665 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0BCU), ld499564);
    goto L_bb_31;
L_bb_30:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0D0U);
    call501666 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0D0U), 0);
    goto L_bb_31;
L_bb_31:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0DCU);
    call502667 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0DCU), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_32;
L_bb_32:
    __try {
        ld504468 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld504468 + 1);
        ld505669 = *((uint32_t volatile*)(&frame0.var_m28));
        ld506070 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld505669))));
        ld506671 = *((uint32_t volatile*)(&frame0.var_m2C));
        ld507172 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld506671))));
        ld507873 = *((uint32_t volatile*)(&frame0.var_m28));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld507873)) = (ld506070 + ld507172);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_35;
    } __except ((int32_t)sub_401580_seh_filter_4200442((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_34;
    }
L_bb_34:
    frame0.var_m20 += 1;
    goto L_bb_35;
L_bb_35:
    if (((unsigned)frame0.var_m20 == 2)) {
        goto L_bb_37;
    } else {
        goto L_bb_36;
    }
L_bb_36:
    ld511974 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld511974;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0ECU);
    call513075 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB0ECU), ld511974);
    goto L_bb_38;
L_bb_37:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB100U);
    call514076 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB100U), 0);
    goto L_bb_38;
L_bb_38:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB10CU);
    call515077 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB10CU), 0);
    frame0.var_m20 = 0;
    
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
            frame0.var_m84 = 1;
            ld517278 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld517278 + 1);
            *(uint32_t*)((char*)&frame0 + 44) = 0;
            *(uint32_t*)((char*)&frame0 + 40) = 0;
            frame0.var_m13C = 0;
            frame0.var_m140 = -1073741675;
            ld519479 = *((uint32_t volatile*)(&frame0.var_m13C));
            ld519980 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            ld520481 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
            RaiseException(-1073741675, ld519479, ld519980, (const uintptr_t *)(uintptr_t)(ld520481));
            goto L_bb_40_seh_cont;
L_bb_40_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_41;
L_bb_41:
            frame0.var_m84 = 0;
            neverd_seh_normal = 1;
            goto L_bb_42_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup898:
                goto seh_cleanup899;
seh_cleanup899:
                if (((unsigned)frame0.var_m84 == 0)) {
                    goto seh_cleanup900;
                } else {
                    goto seh_cleanup902;
                }
seh_cleanup900:
                goto seh_cleanup901;
seh_cleanup901:
                goto seh_cleanup_done903;
seh_cleanup902:
                frame0.var_m20 += 1;
                goto seh_cleanup901;
seh_cleanup_done903:;
            }
        }
L_bb_42_normal:
        ld5238_normal83 = *((uint32_t volatile*)(&frame0.var_m84));
        if (((unsigned)ld5238_normal83 == 0)) {
            goto L_bb_45;
        } else {
            goto L_bb_43_normal;
        }
L_bb_43_normal:
        ld5249_normal84 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld5249_normal84 + 1);
        goto L_bb_45;
L_bb_45:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_50;
    } __except ((int32_t)sub_401580_seh_filter_4200621((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_47;
    }
L_bb_47:
    if (((unsigned)frame0.var_m20 != 2)) {
        goto L_bb_50;
    } else {
        goto L_bb_48;
    }
L_bb_48:
    frame0.var_m20 += 1;
    goto L_bb_50;
L_bb_50:
    if (((unsigned)frame0.var_m20 == 3)) {
        goto L_bb_52;
    } else {
        goto L_bb_51;
    }
L_bb_51:
    ld530085 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld530085;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB11CU);
    call531186 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB11CU), ld530085);
    goto L_bb_53;
L_bb_52:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB130U);
    call532187 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB130U), 0);
    goto L_bb_53;
L_bb_53:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB13CU);
    call533188 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB13CU), 0);
    frame0.var_m20 = 0;
    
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
            frame0.var_m88 = 1;
            ld535389 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld535389 + 1);
            ld536590 = *((uint32_t volatile*)(&frame0.var_m28));
            ld536991 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld536590))));
            ld537592 = *((uint32_t volatile*)(&frame0.var_m2C));
            ld538093 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld537592))));
            ld538794 = *((uint32_t volatile*)(&frame0.var_m28));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld538794)) = (ld536991 + ld538093);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_56;
L_bb_56:
            frame0.var_m88 = 0;
            neverd_seh_normal = 1;
            goto L_bb_57_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup906:
                goto seh_cleanup907;
seh_cleanup907:
                if (((unsigned)frame0.var_m88 == 0)) {
                    goto seh_cleanup908;
                } else {
                    goto seh_cleanup910;
                }
seh_cleanup908:
                goto seh_cleanup909;
seh_cleanup909:
                goto seh_cleanup_done911;
seh_cleanup910:
                frame0.var_m20 += 1;
                goto seh_cleanup909;
seh_cleanup_done911:;
            }
        }
L_bb_57_normal:
        ld5415_normal95 = *((uint32_t volatile*)(&frame0.var_m88));
        if (((unsigned)ld5415_normal95 == 0)) {
            goto L_bb_60;
        } else {
            goto L_bb_58_normal;
        }
L_bb_58_normal:
        ld5426_normal96 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld5426_normal96 + 1);
        goto L_bb_60;
L_bb_60:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_65;
    } __except ((int32_t)sub_401580_seh_filter_4200812((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_62;
    }
L_bb_62:
    if (((unsigned)frame0.var_m20 != 2)) {
        goto L_bb_65;
    } else {
        goto L_bb_63;
    }
L_bb_63:
    frame0.var_m20 += 1;
    goto L_bb_65;
L_bb_65:
    if (((unsigned)frame0.var_m20 == 3)) {
        goto L_bb_67;
    } else {
        goto L_bb_66;
    }
L_bb_66:
    ld547797 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld547797;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB14CU);
    call548898 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB14CU), ld547797);
    goto L_bb_68;
L_bb_67:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB160U);
    call549899 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB160U), 0);
    goto L_bb_68;
L_bb_68:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB16CU);
    call5508100 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB16CU), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_69;
L_bb_69:
    __try {
        ld5526101 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld5526101 + 1);
        *(uint32_t*)((char*)&frame0 + 44) = -1073741819;
        sub_401030(-1073741819);
        goto L_bb_69_seh_cont;
L_bb_69_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_75;
    } __except ((int32_t)sub_401580_seh_filter_4200939((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_74;
    }
L_bb_74:
    frame0.var_m20 += 1;
    goto L_bb_75;
L_bb_75:
    if (((unsigned)frame0.var_m20 == 2)) {
        goto L_bb_77;
    } else {
        goto L_bb_76;
    }
L_bb_76:
    ld5616103 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld5616103;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB17CU);
    call5627104 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB17CU), ld5616103);
    goto L_bb_78;
L_bb_77:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB190U);
    call5637105 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB190U), 0);
    goto L_bb_78;
L_bb_78:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB19CU);
    call5647106 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB19CU), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_79;
L_bb_79:
    __try {
        ld5665107 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld5665107 + 1);
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        ld5679108 = *((uint32_t volatile*)(&frame0.var_m2C));
        *(uint32_t*)((char*)&frame0 + 40) = ld5679108;
        ld5690109 = *((uint32_t volatile*)(&frame0.var_m28));
        frame0.var_m13C = ld5690109;
        sub_401050(ld5690109, ld5679108, 0);
        goto L_bb_79_seh_cont;
L_bb_79_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_85;
    } __except ((int32_t)sub_401580_seh_filter_4201106((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_84;
    }
L_bb_84:
    frame0.var_m20 += 1;
    goto L_bb_85;
L_bb_85:
    if (((unsigned)frame0.var_m20 == 2)) {
        goto L_bb_87;
    } else {
        goto L_bb_86;
    }
L_bb_86:
    ld5783111 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld5783111;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1ACU);
    call5794112 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1ACU), ld5783111);
    goto L_bb_88;
L_bb_87:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1C0U);
    call5804113 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1C0U), 0);
    goto L_bb_88;
L_bb_88:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1CCU);
    call5814114 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1CCU), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_89;
L_bb_89:
    __try {
        *(uint32_t*)((char*)&frame0 + 44) = (uint32_t)(uintptr_t)(&frame0.var_m20);
        *(uint32_t*)((char*)&frame0 + 40) = -1073741819;
        sub_401090(-1073741819, (uint32_t)(uintptr_t)(&frame0.var_m20));
        goto L_bb_89_seh_cont;
L_bb_89_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_95;
    } __except ((int32_t)sub_401580_seh_filter_4201263((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_94;
    }
L_bb_94:
    frame0.var_m20 -= 1;
    goto L_bb_95;
L_bb_95:
    if (((unsigned)frame0.var_m20 == 0x62)) {
        goto L_bb_97;
    } else {
        goto L_bb_96;
    }
L_bb_96:
    ld5921116 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld5921116;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1DCU);
    call5932117 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1DCU), ld5921116);
    goto L_bb_98;
L_bb_97:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1F0U);
    call5942118 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1F0U), 0);
    goto L_bb_98;
L_bb_98:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1FCU);
    call5952119 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB1FCU), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_99;
L_bb_99:
    __try {
        *(uint32_t*)((char*)&frame0 + 44) = (uint32_t)(uintptr_t)(&frame0.var_m20);
        ld5977120 = *((uint32_t volatile*)(&frame0.var_m2C));
        *(uint32_t*)((char*)&frame0 + 40) = ld5977120;
        ld5988121 = *((uint32_t volatile*)(&frame0.var_m28));
        frame0.var_m13C = ld5988121;
        sub_401110(ld5988121, ld5977120, (uint32_t)(uintptr_t)(&frame0.var_m20));
        goto L_bb_99_seh_cont;
L_bb_99_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_105;
    } __except ((int32_t)sub_401580_seh_filter_4201423((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_104;
    }
L_bb_104:
    frame0.var_m20 -= 1;
    goto L_bb_105;
L_bb_105:
    if (((unsigned)frame0.var_m20 == 0x62)) {
        goto L_bb_107;
    } else {
        goto L_bb_106;
    }
L_bb_106:
    ld6084123 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld6084123;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB20CU);
    call6095124 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB20CU), ld6084123);
    goto L_bb_108;
L_bb_107:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB220U);
    call6105125 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB220U), 0);
    goto L_bb_108;
L_bb_108:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB22CU);
    call6115126 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB22CU), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_109;
L_bb_109:
    __try {
        *(uint32_t*)((char*)&frame0 + 44) = -1073741819;
        sub_401030(-1073741819);
        goto L_bb_109_seh_cont;
L_bb_109_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_125;
    } __except ((int32_t)sub_401580_seh_filter_4201579((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_114;
    }
L_bb_114:
    frame0.var_m20 += 1;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_115;
L_bb_115:
    __try {
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        sub_401030(0);
        goto L_bb_115_seh_cont;
L_bb_115_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_125;
    } __except ((int32_t)sub_401580_seh_filter_4201664((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_120;
    }
L_bb_120:
    if (((unsigned)frame0.var_m20 == 1)) {
        goto L_bb_122;
    } else {
        goto L_bb_121;
    }
L_bb_121:
    ld6269129 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld6269129;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB23CU);
    call6280130 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB23CU), ld6269129);
    goto L_bb_123;
L_bb_122:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB250U);
    call6290131 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB250U), 0);
    goto L_bb_123;
L_bb_123:
    frame0.var_m20 += 1;
    goto L_bb_125;
L_bb_125:
    if (((unsigned)frame0.var_m20 == 2)) {
        goto L_bb_127;
    } else {
        goto L_bb_126;
    }
L_bb_126:
    ld6326132 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld6326132;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB260U);
    call6337133 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB260U), ld6326132);
    goto L_bb_128;
L_bb_127:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB274U);
    call6347134 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB274U), 0);
    goto L_bb_128;
L_bb_128:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB280U);
    call6357135 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB280U), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_129;
L_bb_129:
    __try {
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        ld6377136 = *((uint32_t volatile*)(&frame0.var_m2C));
        *(uint32_t*)((char*)&frame0 + 40) = ld6377136;
        ld6388137 = *((uint32_t volatile*)(&frame0.var_m28));
        frame0.var_m13C = ld6388137;
        sub_401050(ld6388137, ld6377136, 0);
        goto L_bb_129_seh_cont;
L_bb_129_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_145;
    } __except ((int32_t)sub_401580_seh_filter_4201867((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_134;
    }
L_bb_134:
    frame0.var_m20 += 1;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_135;
L_bb_135:
    __try {
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        sub_401030(0);
        goto L_bb_135_seh_cont;
L_bb_135_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_145;
    } __except ((int32_t)sub_401580_seh_filter_4201952((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_140;
    }
L_bb_140:
    if (((unsigned)frame0.var_m20 == 1)) {
        goto L_bb_142;
    } else {
        goto L_bb_141;
    }
L_bb_141:
    ld6539140 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld6539140;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB290U);
    call6550141 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB290U), ld6539140);
    goto L_bb_143;
L_bb_142:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2A4U);
    call6560142 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2A4U), 0);
    goto L_bb_143;
L_bb_143:
    frame0.var_m20 += 1;
    goto L_bb_145;
L_bb_145:
    if (((unsigned)frame0.var_m20 == 2)) {
        goto L_bb_147;
    } else {
        goto L_bb_146;
    }
L_bb_146:
    ld6596143 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld6596143;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2B4U);
    call6607144 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2B4U), ld6596143);
    goto L_bb_148;
L_bb_147:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2C8U);
    call6617145 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2C8U), 0);
    goto L_bb_148;
L_bb_148:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2D4U);
    call6627146 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2D4U), 0);
    frame0.var_m20 = 0;
    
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
            *(uint32_t*)((char*)&frame0 + 44) = -1073741819;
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
        } __except ((int32_t)sub_401580_seh_filter_4202155((void *)GetExceptionInformation(), &frame0)) {
            goto L_bb_155;
        }
L_bb_155:
        ld6701148 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld6701148 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_159_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m20 += 1;
        }
    }
L_bb_159_local_unwind:
    frame0.var_m20 += 1;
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
            frame0.var_m20 += 1;
        }
    }
L_bb_159_normal:
    frame0.var_m20 += 1;
    goto L_bb_160;
L_bb_160:
    if (((unsigned)frame0.var_m20 == 2)) {
        goto L_bb_162;
    } else {
        goto L_bb_161;
    }
L_bb_161:
    ld6754149 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld6754149;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2E4U);
    call6765150 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2E4U), ld6754149);
    goto L_bb_163;
L_bb_162:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2F8U);
    call6775151 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB2F8U), 0);
    goto L_bb_163;
L_bb_163:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB304U);
    call6785152 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB304U), 0);
    frame0.var_m20 = 0;
    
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
            ld6803153 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld6803153 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_168_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup915:
                goto seh_cleanup916;
seh_cleanup916:
                frame0.var_m20 += 1;
                EBP_51_0155 = (uint32_t)(uintptr_t)(((char*)&frame0 + 348));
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
        ld6822_normal154 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld6822_normal154 + 1);
        EBP_51_0155 = (uint32_t)(uintptr_t)(((char*)&frame0 + 348));
        goto L_bb_169;
L_bb_169:
        sub6831156 = (EBP_51_0155 + -300) - 4;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_174_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m20 += 1;
        }
    }
L_bb_174_local_unwind:
    frame0.var_m20 += 1;
    goto L_bb_175;
L_bb_175:
    ld6864157 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0155 + -28))));
    if (((unsigned)ld6864157 == 3)) {
        goto L_bb_177;
    } else {
        goto L_bb_176;
    }
L_bb_176:
    ld6875158 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0155 + -28))));
    *(uint32_t *)((void*)sub6831156) = ld6875158;
    *(uint32_t *)((void*)(sub6831156 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB314U);
    call6886159 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB314U), ld6875158);
    goto L_bb_178;
L_bb_177:
    *(uint32_t *)((void*)sub6831156) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB328U);
    call6896160 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB328U), 0);
    goto L_bb_178;
L_bb_178:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB334U);
    call6906161 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB334U), 0);
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_51_0155 + -28)))) = 0;
    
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
                ld6924162 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_51_0155 + -28)))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_51_0155 + -28))) = (ld6924162 + 1);
                *(uint32_t*)((char*)&frame0 + 44) = -1073741675;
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
            ld6949164 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld6949164 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_187_local_unwind;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m20 += 1;
            }
        }
L_bb_187_local_unwind:
        neverd_seh_normal = 0;
        ld6982_local_unwind165 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld6982_local_unwind165 + 1);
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
                frame0.var_m20 += 1;
            }
        }
L_bb_187_normal:
        neverd_seh_normal = 0;
        ld6982_normal166 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld6982_normal166 + 1);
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
            frame0.var_m20 += 1;
        }
    }
L_bb_190_normal:
    frame0.var_m20 += 1;
    goto L_bb_191;
L_bb_191:
    if (((unsigned)frame0.var_m20 == 4)) {
        goto L_bb_193;
    } else {
        goto L_bb_192;
    }
L_bb_192:
    ld7026167 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld7026167;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB344U);
    call7037168 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB344U), ld7026167);
    goto L_bb_194;
L_bb_193:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB358U);
    call7047169 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB358U), 0);
    goto L_bb_194;
L_bb_194:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB364U);
    call7057170 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB364U), 0);
    frame0.var_m20 = 0;
    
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
            ld7075171 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld7075171 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_199_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup922:
                goto seh_cleanup923;
seh_cleanup923:
                frame0.var_m20 += 1;
                EBP_57_0173 = (uint32_t)(uintptr_t)(((char*)&frame0 + 348));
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
        ld7094_normal172 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld7094_normal172 + 1);
        EBP_57_0173 = (uint32_t)(uintptr_t)(((char*)&frame0 + 348));
        goto L_bb_200;
L_bb_200:
        add7102174 = EBP_57_0173 + -300;
        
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
            frame0.var_m20 += 1;
        }
    }
L_bb_203_normal:
    frame0.var_m20 += 1;
    goto L_bb_204;
L_bb_204:
    ld7128175 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))));
    if (((unsigned)ld7128175 == 3)) {
        goto L_bb_206;
    } else {
        goto L_bb_205;
    }
L_bb_205:
    ld7139176 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))));
    sub7141177 = add7102174 - 4;
    *(uint32_t *)((void*)sub7141177) = ld7139176;
    *(uint32_t *)((void*)(sub7141177 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB374U);
    call7151178 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB374U), ld7139176);
    goto L_bb_207;
L_bb_206:
    *(uint32_t *)((void*)(add7102174 - 4)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB388U);
    call7161179 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB388U), 0);
    goto L_bb_207;
L_bb_207:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB394U);
    call7171180 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB394U), 0);
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_208;
L_bb_208:
    neverd_seh_normal = 0;
    __try {
        ld7189181 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))) = (ld7189181 + 1);
        add7197182 = EBP_57_0173 + -28;
        *(uint32_t*)((char*)&frame0 + 44) = add7197182;
        *(uint32_t*)((char*)&frame0 + 40) = -1073741819;
        sub_401250(-1073741819, add7197182);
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
            frame0.var_m20 += 1;
        }
    }
L_bb_210_normal:
    frame0.var_m20 += 1;
    goto L_bb_211;
L_bb_211:
    ld7243184 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))));
    if (((unsigned)ld7243184 == 4)) {
        goto L_bb_213;
    } else {
        goto L_bb_212;
    }
L_bb_212:
    ld7254185 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))));
    *(uint32_t *)((char*)&frame0 + 44) = ld7254185;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3A4U);
    call7265186 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3A4U), ld7254185);
    goto L_bb_214;
L_bb_213:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3B8U);
    call7275187 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3B8U), 0);
    goto L_bb_214;
L_bb_214:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3C4U);
    call7285188 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3C4U), 0);
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_215;
L_bb_215:
    neverd_seh_normal = 0;
    __try {
        ld7303189 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))) = (ld7303189 + 1);
        add7311190 = EBP_57_0173 + -28;
        *(uint32_t*)((char*)&frame0 + 44) = add7311190;
        sub_401490(add7311190);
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
            frame0.var_m20 += 1;
        }
    }
L_bb_217_normal:
    frame0.var_m20 += 1;
    goto L_bb_218;
L_bb_218:
    ld7354192 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))));
    if (((unsigned)ld7354192 == 5)) {
        goto L_bb_220;
    } else {
        goto L_bb_219;
    }
L_bb_219:
    ld7365193 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))));
    *(uint32_t *)((char*)&frame0 + 44) = ld7365193;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3D4U);
    call7376194 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3D4U), ld7365193);
    goto L_bb_221;
L_bb_220:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3E8U);
    call7386195 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3E8U), 0);
    goto L_bb_221;
L_bb_221:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3F4U);
    call7396196 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB3F4U), 0);
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28)))) = 0;
    add7410197 = EBP_57_0173 + -288;
    ld7417198 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -4))));
    *(uint32_t *)((char*)&frame0 + 44) = ld7417198;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_m13C = 2;
    frame0.var_m140 = add7410197;
    call7436199 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add7410197), 2, (uint32_t)(void*)_seh_longjmp_unwind, ld7417198);
    goto L_bb_222;
L_bb_222:
    if (((unsigned)call7436199 != 0)) {
        goto L_bb_224;
    } else {
        goto L_bb_223;
    }
L_bb_223:
    ld7452200 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28)))) = (ld7452200 + 1);
    *(uint32_t *)((char*)&frame0 + 44) = 1;
    add7462201 = EBP_57_0173 + -288;
    *(uint32_t *)((char*)&frame0 + 40) = add7462201;
    _longjmpex((int32_t *)(uintptr_t)(add7462201), 1);
    __builtin_unreachable();
L_bb_224:
    ld7478202 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28)))) = (ld7478202 + 1);
    ld7490203 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))));
    if (((unsigned)ld7490203 == 2)) {
        goto L_bb_226;
    } else {
        goto L_bb_225;
    }
L_bb_225:
    ld7501204 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))));
    *(uint32_t *)((char*)&frame0 + 44) = ld7501204;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB404U);
    call7513205 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB404U), ld7501204);
    goto L_bb_227;
L_bb_226:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB418U);
    call7523206 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB418U), 0);
    goto L_bb_227;
L_bb_227:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB424U);
    call7533207 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB424U), 0);
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28)))) = 0;
    add7547208 = EBP_57_0173 + -288;
    ld7554209 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -4))));
    *(uint32_t *)((char*)&frame0 + 44) = ld7554209;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_m13C = 2;
    frame0.var_m140 = add7547208;
    call7573210 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add7547208), 2, (uint32_t)(void*)_seh_longjmp_unwind, ld7554209);
    goto L_bb_228;
L_bb_228:
    if (((unsigned)call7573210 != 0)) {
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
        ld7589211 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))) = (ld7589211 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_233_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m20 += 1;
            *(uint32_t *)((char*)&frame0 + 44) = 1;
            *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 60));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 60)), 1);
            __builtin_unreachable();
        }
    }
L_bb_233_normal:
    frame0.var_m20 += 1;
    *(uint32_t *)((char*)&frame0 + 44) = 1;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 60));
    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 60)), 1);
    __builtin_unreachable();
L_bb_235:
    ld7637212 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28)))) = (ld7637212 + 1);
    goto L_bb_236;
L_bb_236:
    ld7649213 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))));
    if (((unsigned)ld7649213 == 3)) {
        goto L_bb_238;
    } else {
        goto L_bb_237;
    }
L_bb_237:
    ld7660214 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))));
    *(uint32_t *)((char*)&frame0 + 44) = ld7660214;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB434U);
    call7671215 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB434U), ld7660214);
    goto L_bb_239;
L_bb_238:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB448U);
    call7681216 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB448U), 0);
    goto L_bb_239;
L_bb_239:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB454U);
    call7691217 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB454U), 0);
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28)))) = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_240;
L_bb_240:
    neverd_seh_normal = 0;
    __try {
        add7705218 = EBP_57_0173 + -288;
        ld7712219 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -4)))));
        *(uint32_t*)((char*)&frame0 + 44) = ld7712219;
        *(uint32_t*)((char*)&frame0 + 40) = (uint32_t)(void*)_seh_longjmp_unwind;
        frame0.var_m13C = 2;
        frame0.var_m140 = add7705218;
        call773115986220 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add7705218), 2, (uint32_t)(void*)_seh_longjmp_unwind, ld7712219);
        goto L_bb_241;
L_bb_241:
        if (((unsigned)call773115986220 != 0)) {
            goto L_bb_243;
        } else {
            goto L_bb_242;
        }
L_bb_242:
        ld7747221 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))) = (ld7747221 + 1);
        goto L_bb_244;
L_bb_243:
        ld7759222 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28)))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))) = (ld7759222 + 1);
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
seh_cleanup931:
            goto seh_cleanup932;
seh_cleanup932:
            frame0.var_m20 += 1;
            if (((unsigned)frame0.var_m20 != 2)) {
                goto seh_cleanup933;
            } else {
                goto seh_cleanup934;
            }
seh_cleanup933:
            goto seh_cleanup_done935;
seh_cleanup934:
            frame0.var_m20 += 1;
            *(uint32_t *)((char*)&frame0 + 44) = 1;
            *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 60));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 60)), 1);
            __builtin_unreachable();
seh_cleanup_done935:;
        }
    }
L_bb_246_normal:
    frame0.var_m20 += 1;
    if (((unsigned)frame0.var_m20 != 2)) {
        goto L_bb_249;
    } else {
        goto L_bb_247_normal;
    }
L_bb_247_normal:
    frame0.var_m20 += 1;
    *(uint32_t *)((char*)&frame0 + 44) = 1;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 60));
    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 60)), 1);
    __builtin_unreachable();
L_bb_249:
    ld7825223 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))));
    if (((unsigned)ld7825223 == 5)) {
        goto L_bb_251;
    } else {
        goto L_bb_250;
    }
L_bb_250:
    ld7836224 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))));
    *(uint32_t *)((char*)&frame0 + 44) = ld7836224;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB464U);
    call7847225 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB464U), ld7836224);
    goto L_bb_252;
L_bb_251:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB478U);
    call7857226 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB478U), 0);
    goto L_bb_252;
L_bb_252:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB484U);
    call7867227 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB484U), 0);
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28)))) = 0;
    add7881228 = EBP_57_0173 + -288;
    ld7888229 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -4))));
    *(uint32_t *)((char*)&frame0 + 44) = ld7888229;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_m13C = 2;
    frame0.var_m140 = add7881228;
    call7907230 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)((void*)add7881228), 2, (uint32_t)(void*)_seh_longjmp_unwind, ld7888229);
    goto L_bb_253;
L_bb_253:
    if (((unsigned)call7907230 != 0)) {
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
            ld7923231 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28)))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))) = (ld7923231 + 1);
            *(uint32_t*)((char*)&frame0 + 44) = 0;
            *(uint32_t*)((char*)&frame0 + 40) = 0;
            frame0.var_m13C = 0;
            frame0.var_m140 = -1073741675;
            ld7945232 = *((uint32_t volatile*)(&frame0.var_m13C));
            ld7950233 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            ld7955234 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
            RaiseException(-1073741675, ld7945232, ld7950233, (const uintptr_t *)(uintptr_t)(ld7955234));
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
                frame0.var_m20 += 1;
                *(uint32_t *)((char*)&frame0 + 44) = 1;
                *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 60));
                _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 60)), 1);
                __builtin_unreachable();
            }
        }
L_bb_259_normal:
        ld7985_normal236 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld7985_normal236 + 1);
        *(uint32_t*)((char*)&frame0 + 44) = 1;
        *(uint32_t*)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 60));
        _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 60)), 1);
        __builtin_unreachable();
L_bb_259_normal_seh_cont:
        __builtin_unreachable();
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_263;
    }
L_bb_263:
    frame0.var_m20 += 1;
    goto L_bb_265;
L_bb_264:
    ld8022237 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_57_0173 + -28)))) = (ld8022237 + 1);
    goto L_bb_265;
L_bb_265:
    if (((unsigned)frame0.var_m20 == 3)) {
        goto L_bb_267;
    } else {
        goto L_bb_266;
    }
L_bb_266:
    ld8046238 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld8046238;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB494U);
    call8057239 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB494U), ld8046238);
    goto L_bb_268;
L_bb_267:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4A8U);
    call8067240 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4A8U), 0);
    goto L_bb_268;
L_bb_268:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4B4U);
    call8077241 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4B4U), 0);
    frame0.var_m20 = 0;
    ld8098242 = frame0.var_m8;
    *(uint32_t *)((char*)&frame0 + 44) = ld8098242;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_m13C = 2;
    frame0.var_m140 = (uint32_t)(uintptr_t)(((char*)&frame0 + 60));
    call8118243 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 60)), 2, (uint32_t)(void*)_seh_longjmp_unwind, ld8098242);
    goto L_bb_269;
L_bb_269:
    if (((unsigned)call8118243 != 0)) {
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
                    ld8134244 = *((uint32_t volatile*)(&frame0.var_m20));
                    frame0.var_m20 = (ld8134244 + 1);
                    *(uint32_t*)((char*)&frame0 + 44) = 0;
                    *(uint32_t*)((char*)&frame0 + 40) = 0;
                    frame0.var_m13C = 0;
                    frame0.var_m140 = -1073741675;
                    ld8156245 = *((uint32_t volatile*)(&frame0.var_m13C));
                    ld8161246 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
                    ld8166247 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
                    RaiseException(-1073741675, ld8156245, ld8161246, (const uintptr_t *)(uintptr_t)(ld8166247));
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
                        frame0.var_m20 += 1;
                    }
                }
L_bb_276_normal:
                neverd_seh_normal = 0;
                ld8196_normal249 = *((uint32_t volatile*)(&frame0.var_m20));
                frame0.var_m20 = (ld8196_normal249 + 1);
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
                    frame0.var_m20 += 1;
                    *(uint32_t *)((char*)&frame0 + 44) = 1;
                    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 60));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 60)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_280_normal:
            neverd_seh_normal = 0;
            ld8216_normal250 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld8216_normal250 + 1);
            *(uint32_t*)((char*)&frame0 + 44) = 1;
            *(uint32_t*)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 60));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 60)), 1);
            __builtin_unreachable();
L_bb_280_normal_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m20 += 1;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_288;
    }
L_bb_288:
    frame0.var_m20 += 1;
    goto L_bb_290;
L_bb_289:
    frame0.var_m20 += 1;
    goto L_bb_290;
L_bb_290:
    if (((unsigned)frame0.var_m20 == 5)) {
        goto L_bb_292;
    } else {
        goto L_bb_291;
    }
L_bb_291:
    ld8290251 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld8290251;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4C4U);
    call8301252 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4C4U), ld8290251);
    goto L_bb_293;
L_bb_292:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4D8U);
    call8311253 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4D8U), 0);
    goto L_bb_293;
L_bb_293:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4E4U);
    call8321254 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4E4U), 0);
    frame0.var_m20 = 0;
    ld8342255 = frame0.var_m8;
    *(uint32_t *)((char*)&frame0 + 44) = ld8342255;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_m13C = 2;
    frame0.var_m140 = (uint32_t)(uintptr_t)(((char*)&frame0 + 60));
    call8361256 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 60)), 2, (uint32_t)(void*)_seh_longjmp_unwind, ld8342255);
    goto L_bb_294;
L_bb_294:
    if (((unsigned)call8361256 != 0)) {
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
                ld8377257 = *((uint32_t volatile*)(&frame0.var_m20));
                frame0.var_m20 = (ld8377257 + 1);
                *(uint32_t*)((char*)&frame0 + 44) = (uint32_t)(uintptr_t)(&frame0.var_m20);
                *(uint32_t*)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 60));
                sub_4011A0((uint32_t)(uintptr_t)(((char*)&frame0 + 60)), (uint32_t)(uintptr_t)(&frame0.var_m20));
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
                    frame0.var_m20 += 1;
                }
            }
L_bb_300_normal:
            neverd_seh_normal = 0;
            ld8427_normal259 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld8427_normal259 + 1);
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
                frame0.var_m20 += 1;
            }
        }
L_bb_303_normal:
        ld8447_normal260 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld8447_normal260 + 1);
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
    frame0.var_m20 += 1;
    goto L_bb_308;
L_bb_307:
    frame0.var_m20 += 1;
    goto L_bb_308;
L_bb_308:
    if (((unsigned)frame0.var_m20 == 7)) {
        goto L_bb_310;
    } else {
        goto L_bb_309;
    }
L_bb_309:
    ld8495261 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld8495261;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4F4U);
    call8506262 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB4F4U), ld8495261);
    goto L_bb_311;
L_bb_310:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB508U);
    call8516263 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB508U), 0);
    goto L_bb_311;
L_bb_311:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB514U);
    call8526264 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB514U), 0);
    frame0.var_m20 = 0;
    ld8547265 = frame0.var_m8;
    *(uint32_t *)((char*)&frame0 + 44) = ld8547265;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)_seh_longjmp_unwind;
    frame0.var_m13C = 2;
    frame0.var_m140 = (uint32_t)(uintptr_t)(((char*)&frame0 + 60));
    call8566266 = __neverd_eh3_setjmp((int32_t *)(uintptr_t)(((char*)&frame0 + 60)), 2, (uint32_t)(void*)_seh_longjmp_unwind, ld8547265);
    goto L_bb_312;
L_bb_312:
    if (((unsigned)call8566266 != 0)) {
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
                    ld8582267 = *((uint32_t volatile*)(&frame0.var_m20));
                    frame0.var_m20 = (ld8582267 + 1);
                    *(uint32_t*)((char*)&frame0 + 44) = (uint32_t)(uintptr_t)(&frame0.var_m20);
                    *(uint32_t*)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 60));
                    sub_4011A0((uint32_t)(uintptr_t)(((char*)&frame0 + 60)), (uint32_t)(uintptr_t)(&frame0.var_m20));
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
                        frame0.var_m20 += 1;
                    }
                }
L_bb_319_normal:
                neverd_seh_normal = 0;
                ld8632_normal269 = *((uint32_t volatile*)(&frame0.var_m20));
                frame0.var_m20 = (ld8632_normal269 + 1);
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
                    frame0.var_m20 += 1;
                    *(uint32_t *)((char*)&frame0 + 44) = 1;
                    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 60));
                    _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 60)), 1);
                    __builtin_unreachable();
                }
            }
L_bb_323_normal:
            neverd_seh_normal = 0;
            ld8652_normal270 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld8652_normal270 + 1);
            *(uint32_t*)((char*)&frame0 + 44) = 1;
            *(uint32_t*)((char*)&frame0 + 40) = (uint32_t)(uintptr_t)(((char*)&frame0 + 60));
            _longjmpex((int32_t *)(uintptr_t)(((char*)&frame0 + 60)), 1);
            __builtin_unreachable();
L_bb_323_normal_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m20 += 1;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_331;
    }
L_bb_331:
    frame0.var_m20 += 1;
    goto L_bb_333;
L_bb_332:
    frame0.var_m20 += 1;
    goto L_bb_333;
L_bb_333:
    if (((unsigned)frame0.var_m20 == 8)) {
        goto L_bb_335;
    } else {
        goto L_bb_334;
    }
L_bb_334:
    ld8727271 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld8727271;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB524U);
    call8738272 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB524U), ld8727271);
    goto L_bb_336;
L_bb_335:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB538U);
    call8748273 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB538U), 0);
    goto L_bb_336;
L_bb_336:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB544U);
    call8758274 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB544U), 0);
    frame0.var_m20 = 0;
    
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
            ld8776275 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld8776275 + 1);
            *(uint32_t*)((char*)&frame0 + 44) = (uint32_t)(uintptr_t)(&frame0.var_m20);
            sub_4013F0((uint32_t)(uintptr_t)(&frame0.var_m20));
            goto L_bb_338_seh_cont;
L_bb_338_seh_cont:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_341;
        } __except ((int32_t)sub_401580_seh_filter_4204603((void *)GetExceptionInformation(), &frame0)) {
            goto L_bb_340;
        }
L_bb_340:
        ld8841277 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld8841277 + 2);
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
    frame0.var_m20 += 3;
    goto L_bb_344;
L_bb_344:
    if (((unsigned)frame0.var_m20 == 0x37)) {
        goto L_bb_346;
    } else {
        goto L_bb_345;
    }
L_bb_345:
    ld8878278 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld8878278;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB554U);
    call8889279 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB554U), ld8878278);
    goto L_bb_347;
L_bb_346:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB568U);
    call8899280 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB568U), 0);
    goto L_bb_347;
L_bb_347:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB574U);
    call8909281 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB574U), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_348;
L_bb_348:
    __try {
        ld8927282 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld8927282 + 1);
        *(uint32_t*)((char*)&frame0 + 44) = (uint32_t)(uintptr_t)(&frame0.var_m20);
        *(uint32_t*)((char*)&frame0 + 40) = 0x10000;
        frame0.var_m13C = 0x7FFF0000;
        sub_401000(0x7FFF0000, 0x10000, (uint32_t)(uintptr_t)(&frame0.var_m20));
        goto L_bb_348_seh_cont;
L_bb_348_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_354;
    } __except ((int32_t)sub_401580_seh_filter_4204781((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_353;
    }
L_bb_353:
    frame0.var_m20 += 1;
    goto L_bb_354;
L_bb_354:
    if (((unsigned)frame0.var_m20 == 2)) {
        goto L_bb_356;
    } else {
        goto L_bb_355;
    }
L_bb_355:
    ld9031284 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld9031284;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB584U);
    call9042285 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB584U), ld9031284);
    goto L_bb_357;
L_bb_356:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB598U);
    call9052286 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB598U), 0);
    goto L_bb_357;
L_bb_357:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5A4U);
    call9062287 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5A4U), 0);
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5B4U);
    call9073288 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5B4U), 0);
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5C0U);
    call9084289 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5C0U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 0;
    goto L_bb_359;
L_bb_358:
    frame0.var_m24 += 1;
    goto L_bb_359;
L_bb_359:
    if ((10 <= (unsigned)frame0.var_m24)) {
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
        ld9124290 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)((ld9124290 & 1)) != 0)) {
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
        ld9132291 = *((uint32_t volatile*)(&frame0.var_m20));
        add9133292 = ld9132291 + 1;
        frame0.var_m20 = add9133292;
        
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
    frame0.var_m20 += 40;
    goto L_bb_366;
L_bb_366:
    frame0.var_m20 += 2;
    goto L_bb_358;
L_bb_367:
    if (((unsigned)frame0.var_m20 == 0xF)) {
        goto L_bb_369;
    } else {
        goto L_bb_368;
    }
L_bb_368:
    ld9179293 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld9179293;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5D0U);
    call9190294 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5D0U), ld9179293);
    goto L_bb_370;
L_bb_369:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5E4U);
    call9200295 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5E4U), 0);
    goto L_bb_370;
L_bb_370:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5F0U);
    call9210296 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB5F0U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 0;
    goto L_bb_372;
L_bb_371:
    frame0.var_m24 += 1;
    goto L_bb_372;
L_bb_372:
    if ((10 <= (unsigned)frame0.var_m24)) {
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
        ld9251297 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)((ld9251297 & 1)) != 0)) {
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
            frame0.var_m20 += 2;
        }
    }
L_bb_379_local_unwind:
    frame0.var_m20 += 2;
    goto L_bb_371;
L_bb_377:
    neverd_seh_normal = 0;
    __try {
        ld9273298 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld9273298 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_379_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m20 += 2;
        }
    }
L_bb_379_normal:
    frame0.var_m20 += 2;
    goto L_bb_380;
L_bb_380:
    frame0.var_m20 += 3;
    goto L_bb_371;
L_bb_381:
    if (((unsigned)frame0.var_m20 == 0x28)) {
        goto L_bb_383;
    } else {
        goto L_bb_382;
    }
L_bb_382:
    ld9333299 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld9333299;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB600U);
    call9345300 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB600U), ld9333299);
    goto L_bb_384;
L_bb_383:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB614U);
    call9355301 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB614U), 0);
    goto L_bb_384;
L_bb_384:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB620U);
    call9365302 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB620U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 0;
    goto L_bb_386;
L_bb_385:
    frame0.var_m24 += 1;
    goto L_bb_386;
L_bb_386:
    if ((10 <= (unsigned)frame0.var_m24)) {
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
            ld9406303 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)((ld9406303 & 1)) != 0)) {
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
            ld9415304 = *((uint32_t volatile*)(&frame0.var_m20));
            add9416305 = ld9415304 + 1;
            frame0.var_m20 = add9416305;
            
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
        ld9427306 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld9427306 + 10);
        goto L_bb_394;
L_bb_394:
        ld9440307 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld9440307 + 2);
        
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
    add9453308 = frame0.var_m20 + 0x14;
    frame0.var_m20 += 20;
    goto L_bb_397;
L_bb_397:
    frame0.var_m20 += 3;
    goto L_bb_385;
L_bb_398:
    if (((unsigned)frame0.var_m20 == 0x1E)) {
        goto L_bb_400;
    } else {
        goto L_bb_399;
    }
L_bb_399:
    ld9487309 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld9487309;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB630U);
    call9498310 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB630U), ld9487309);
    goto L_bb_401;
L_bb_400:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB644U);
    call9508311 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB644U), 0);
    goto L_bb_401;
L_bb_401:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB650U);
    call9518312 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB650U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 0;
    goto L_bb_403;
L_bb_402:
    frame0.var_m24 += 1;
    goto L_bb_403;
L_bb_403:
    if ((10 <= (unsigned)frame0.var_m24)) {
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
            ld9559313 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)((ld9559313 & 1)) != 0)) {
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
                frame0.var_m20 += 2;
            }
        }
L_bb_411_local_unwind:
        neverd_seh_normal = 0;
        ld9600_local_unwind314 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld9600_local_unwind314 + 2);
        neverd_seh_normal = 1;
        goto L_bb_414_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m20 += 4;
        }
    }
L_bb_414_local_unwind:
    frame0.var_m20 += 4;
    goto L_bb_402;
L_bb_409:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld9581315 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld9581315 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_411_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m20 += 2;
            }
        }
L_bb_411_normal:
        neverd_seh_normal = 0;
        ld9600_normal316 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld9600_normal316 + 2);
        goto L_bb_412;
L_bb_412:
        ld9613317 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld9613317 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_414_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m20 += 4;
        }
    }
L_bb_414_normal:
    frame0.var_m20 += 4;
    goto L_bb_415;
L_bb_415:
    frame0.var_m20 += 5;
    goto L_bb_402;
L_bb_416:
    if (((unsigned)frame0.var_m20 == 0x69)) {
        goto L_bb_418;
    } else {
        goto L_bb_417;
    }
L_bb_417:
    ld9671318 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld9671318;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB660U);
    call9683319 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB660U), ld9671318);
    goto L_bb_419;
L_bb_418:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB674U);
    call9693320 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB674U), 0);
    goto L_bb_419;
L_bb_419:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB680U);
    call9703321 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB680U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 0;
    goto L_bb_421;
L_bb_420:
    ld9722322 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_102_0325 + -32))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_102_0325 + -32)))) = (ld9722322 + 1);
    goto L_bb_421;
L_bb_421:
    if ((10 <= (unsigned)frame0.var_m24)) {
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
        ld9743323 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)((ld9743323 & 1)) != 0)) {
            goto L_bb_425;
        } else {
            goto L_bb_424;
        }
L_bb_424:
        ld9752324 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld9752324 + 1);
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
seh_cleanup955:
            goto seh_cleanup956;
seh_cleanup956:
            frame0.var_m20 += 2;
            EBP_102_0325 = (uint32_t)(uintptr_t)(((char*)&frame0 + 348));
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
    frame0.var_m20 += 2;
    EBP_102_0325 = (uint32_t)(uintptr_t)(((char*)&frame0 + 348));
    goto L_bb_420;
L_bb_431:
    if (((unsigned)frame0.var_m20 == 0x19)) {
        goto L_bb_433;
    } else {
        goto L_bb_432;
    }
L_bb_432:
    ld9799326 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld9799326;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB690U);
    call9810327 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB690U), ld9799326);
    goto L_bb_434;
L_bb_433:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6A4U);
    call9820328 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6A4U), 0);
    goto L_bb_434;
L_bb_434:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6B0U);
    call9830329 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6B0U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 0;
    goto L_bb_436;
L_bb_435:
    ld9849330 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_104_0334 + -32))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_104_0334 + -32)))) = (ld9849330 + 1);
    goto L_bb_436;
L_bb_436:
    if ((10 <= (unsigned)frame0.var_m24)) {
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
            ld9870331 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)((ld9870331 & 1)) != 0)) {
                goto L_bb_441;
            } else {
                goto L_bb_440;
            }
L_bb_440:
            ld9879332 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld9879332 + 1);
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
seh_cleanup959:
                goto seh_cleanup960;
seh_cleanup960:
                frame0.var_m20 += 2;
                EBP_104_0334 = (uint32_t)(uintptr_t)(((char*)&frame0 + 348));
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
        ld9903_normal333 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld9903_normal333 + 2);
        EBP_104_0334 = (uint32_t)(uintptr_t)(((char*)&frame0 + 348));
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
            frame0.var_m20 += 5;
        }
    }
L_bb_450_local_unwind:
    frame0.var_m20 += 5;
    goto L_bb_435;
L_bb_452:
    if (((unsigned)frame0.var_m20 == 0x4B)) {
        goto L_bb_454;
    } else {
        goto L_bb_453;
    }
L_bb_453:
    ld9950335 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld9950335;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6C0U);
    call9961336 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6C0U), ld9950335);
    goto L_bb_455;
L_bb_454:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6D4U);
    call9971337 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6D4U), 0);
    goto L_bb_455;
L_bb_455:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6E0U);
    call9981338 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6E0U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 0;
    goto L_bb_457;
L_bb_456:
    ld10000339 = *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_108_0344 + -32))));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)((EBP_108_0344 + -32)))) = (ld10000339 + 1);
    goto L_bb_457;
L_bb_457:
    if ((10 <= (unsigned)frame0.var_m24)) {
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
            ld10021340 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)((ld10021340 & 1)) != 0)) {
                goto L_bb_462;
            } else {
                goto L_bb_461;
            }
L_bb_461:
            ld10030341 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld10030341 + 1);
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
                frame0.var_m20 += 2;
            }
        }
L_bb_464_normal:
        neverd_seh_normal = 0;
        ld10054_normal342 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld10054_normal342 + 2);
        goto L_bb_465;
L_bb_465:
        ld10066343 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld10066343 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_468_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup965:
            goto seh_cleanup966;
seh_cleanup966:
            frame0.var_m20 += 5;
            EBP_108_0344 = (uint32_t)(uintptr_t)(((char*)&frame0 + 348));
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
    frame0.var_m20 += 5;
    EBP_108_0344 = (uint32_t)(uintptr_t)(((char*)&frame0 + 348));
    goto L_bb_456;
L_bb_471:
    if (((unsigned)frame0.var_m20 == 0x73)) {
        goto L_bb_473;
    } else {
        goto L_bb_472;
    }
L_bb_472:
    ld10109345 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld10109345;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6F0U);
    call10120346 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB6F0U), ld10109345);
    goto L_bb_474;
L_bb_473:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB704U);
    call10130347 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB704U), 0);
    goto L_bb_474;
L_bb_474:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB710U);
    call10140348 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB710U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 0;
    goto L_bb_476;
L_bb_475:
    frame0.var_m24 += 1;
    goto L_bb_476;
L_bb_476:
    if ((10 <= (unsigned)frame0.var_m24)) {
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
        ld10180349 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)((ld10180349 & 1)) == 0)) {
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
        ld10191350 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld10191350 + 1);
        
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
    frame0.var_m20 += 40;
    goto L_bb_483;
L_bb_483:
    frame0.var_m20 += 2;
    goto L_bb_475;
L_bb_484:
    if (((unsigned)frame0.var_m20 == 3)) {
        goto L_bb_486;
    } else {
        goto L_bb_485;
    }
L_bb_485:
    ld10239351 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld10239351;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB720U);
    call10250352 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB720U), ld10239351);
    goto L_bb_487;
L_bb_486:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB734U);
    call10260353 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB734U), 0);
    goto L_bb_487;
L_bb_487:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB740U);
    call10270354 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB740U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 0;
    goto L_bb_489;
L_bb_488:
    frame0.var_m24 += 1;
    goto L_bb_489;
L_bb_489:
    if ((10 <= (unsigned)frame0.var_m24)) {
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
        ld10312355 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)((ld10312355 & 1)) == 0)) {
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
            frame0.var_m20 += 2;
        }
    }
L_bb_496_local_unwind:
    frame0.var_m20 += 2;
    goto L_bb_498;
L_bb_494:
    neverd_seh_normal = 0;
    __try {
        ld10333356 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld10333356 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_496_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m20 += 2;
        }
    }
L_bb_496_normal:
    frame0.var_m20 += 2;
    goto L_bb_497;
L_bb_497:
    frame0.var_m20 += 3;
    goto L_bb_488;
L_bb_498:
    if (((unsigned)frame0.var_m20 == 8)) {
        goto L_bb_500;
    } else {
        goto L_bb_499;
    }
L_bb_499:
    ld10395357 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld10395357;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB750U);
    call10406358 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB750U), ld10395357);
    goto L_bb_501;
L_bb_500:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB764U);
    call10416359 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB764U), 0);
    goto L_bb_501;
L_bb_501:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB770U);
    call10426360 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB770U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 0;
    goto L_bb_503;
L_bb_502:
    frame0.var_m24 += 1;
    goto L_bb_503;
L_bb_503:
    if ((10 <= (unsigned)frame0.var_m24)) {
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
            ld10466361 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)((ld10466361 & 1)) == 0)) {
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
            ld10477362 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld10477362 + 1);
            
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
        ld10489363 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld10489363 + 10);
        goto L_bb_511;
L_bb_511:
        ld10502364 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld10502364 + 2);
        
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
    frame0.var_m20 += 20;
    goto L_bb_514;
L_bb_514:
    frame0.var_m20 += 3;
    goto L_bb_502;
L_bb_515:
    if (((unsigned)frame0.var_m20 == 6)) {
        goto L_bb_517;
    } else {
        goto L_bb_516;
    }
L_bb_516:
    ld10550365 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld10550365;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB780U);
    call10561366 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB780U), ld10550365);
    goto L_bb_518;
L_bb_517:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB794U);
    call10571367 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB794U), 0);
    goto L_bb_518;
L_bb_518:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7A0U);
    call10581368 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7A0U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 0;
    goto L_bb_520;
L_bb_519:
    frame0.var_m24 += 1;
    goto L_bb_520;
L_bb_520:
    if ((10 <= (unsigned)frame0.var_m24)) {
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
            ld10623369 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)((ld10623369 & 1)) == 0)) {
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
                frame0.var_m20 += 2;
            }
        }
L_bb_528_local_unwind:
        neverd_seh_normal = 0;
        ld10670_local_unwind370 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld10670_local_unwind370 + 2);
        neverd_seh_normal = 1;
        goto L_bb_531_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m20 += 4;
        }
    }
L_bb_531_local_unwind:
    frame0.var_m20 += 4;
    goto L_bb_533;
L_bb_526:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld10644371 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld10644371 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_528_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m20 += 2;
            }
        }
L_bb_528_normal:
        neverd_seh_normal = 0;
        ld10670_normal372 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld10670_normal372 + 2);
        goto L_bb_529;
L_bb_529:
        ld10682373 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld10682373 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_531_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m20 += 4;
        }
    }
L_bb_531_normal:
    frame0.var_m20 += 4;
    goto L_bb_532;
L_bb_532:
    frame0.var_m20 += 5;
    goto L_bb_519;
L_bb_533:
    if (((unsigned)frame0.var_m20 == 0x15)) {
        goto L_bb_535;
    } else {
        goto L_bb_534;
    }
L_bb_534:
    ld10738374 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld10738374;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7B0U);
    call10749375 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7B0U), ld10738374);
    goto L_bb_536;
L_bb_535:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7C4U);
    call10759376 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7C4U), 0);
    goto L_bb_536;
L_bb_536:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7D0U);
    call10769377 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7D0U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 0;
    goto L_bb_538;
L_bb_538:
    if ((10 <= (unsigned)frame0.var_m24)) {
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
        ld10799378 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)((ld10799378 & 1)) == 0)) {
            goto L_bb_542;
        } else {
            goto L_bb_541;
        }
L_bb_541:
        ld10810379 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld10810379 + 1);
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
seh_cleanup972:
            goto seh_cleanup973;
seh_cleanup973:
            frame0.var_m20 += 2;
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
    frame0.var_m20 += 2;
    goto L_bb_548;
L_bb_548:
    if (((unsigned)frame0.var_m20 == 2)) {
        goto L_bb_550;
    } else {
        goto L_bb_549;
    }
L_bb_549:
    ld10853380 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld10853380;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7E0U);
    call10864381 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7E0U), ld10853380);
    goto L_bb_551;
L_bb_550:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7F4U);
    call10874382 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB7F4U), 0);
    goto L_bb_551;
L_bb_551:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB800U);
    call10884383 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB800U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 0;
    goto L_bb_553;
L_bb_553:
    if ((10 <= (unsigned)frame0.var_m24)) {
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
            ld10914384 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)((ld10914384 & 1)) == 0)) {
                goto L_bb_558;
            } else {
                goto L_bb_557;
            }
L_bb_557:
            ld10925385 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld10925385 + 1);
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
seh_cleanup976:
                goto seh_cleanup977;
seh_cleanup977:
                frame0.var_m20 += 2;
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
        ld10944_normal386 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld10944_normal386 + 2);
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
            frame0.var_m20 += 5;
        }
    }
L_bb_567_local_unwind:
    frame0.var_m20 += 5;
    goto L_bb_569;
L_bb_569:
    if (((unsigned)frame0.var_m20 == 7)) {
        goto L_bb_571;
    } else {
        goto L_bb_570;
    }
L_bb_570:
    ld10997387 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld10997387;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB810U);
    call11008388 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB810U), ld10997387);
    goto L_bb_572;
L_bb_571:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB824U);
    call11018389 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB824U), 0);
    goto L_bb_572;
L_bb_572:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB830U);
    call11028390 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB830U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 0;
    goto L_bb_574;
L_bb_574:
    if ((10 <= (unsigned)frame0.var_m24)) {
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
            ld11058391 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)((ld11058391 & 1)) == 0)) {
                goto L_bb_579;
            } else {
                goto L_bb_578;
            }
L_bb_578:
            ld11069392 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld11069392 + 1);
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
                frame0.var_m20 += 2;
            }
        }
L_bb_581_normal:
        neverd_seh_normal = 0;
        ld11089_normal393 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld11089_normal393 + 2);
        goto L_bb_582;
L_bb_582:
        ld11101394 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld11101394 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_585_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup982:
            goto seh_cleanup983;
seh_cleanup983:
            frame0.var_m20 += 5;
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
    frame0.var_m20 += 5;
    goto L_bb_588;
L_bb_588:
    if (((unsigned)frame0.var_m20 == 0xB)) {
        goto L_bb_590;
    } else {
        goto L_bb_589;
    }
L_bb_589:
    ld11144395 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld11144395;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB840U);
    call11155396 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB840U), ld11144395);
    goto L_bb_591;
L_bb_590:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB854U);
    call11165397 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB854U), 0);
    goto L_bb_591;
L_bb_591:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB860U);
    call11175398 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB860U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 1;
    frame0.var_m64 = frame0.var_m30;
    if (((unsigned)frame0.var_m64 == 0)) {
        goto L_bb_593;
    } else {
        goto L_bb_592;
    }
L_bb_592:
    if (((unsigned)frame0.var_m64 == 1)) {
        goto L_bb_594;
    } else {
        goto L_bb_601;
    }
L_bb_593:
    frame0.var_m20 += 100;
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
        ld11243399 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)((ld11243399 & 1)) == 0)) {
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
        ld11254400 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld11254400 + 1);
        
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
    frame0.var_m20 += 40;
    goto L_bb_600;
L_bb_600:
    frame0.var_m20 += 2;
    goto L_bb_601;
L_bb_601:
    if (((unsigned)frame0.var_m20 == 0)) {
        goto L_bb_603;
    } else {
        goto L_bb_602;
    }
L_bb_602:
    ld11302401 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld11302401;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB870U);
    call11313402 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB870U), ld11302401);
    goto L_bb_604;
L_bb_603:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB884U);
    call11323403 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB884U), 0);
    goto L_bb_604;
L_bb_604:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB890U);
    call11333404 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB890U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 1;
    frame0.var_m68 = frame0.var_m30;
    if (((unsigned)frame0.var_m68 == 0)) {
        goto L_bb_606;
    } else {
        goto L_bb_605;
    }
L_bb_605:
    if (((unsigned)frame0.var_m68 == 1)) {
        goto L_bb_607;
    } else {
        goto L_bb_615;
    }
L_bb_606:
    frame0.var_m20 += 100;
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
        ld11401405 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)((ld11401405 & 1)) == 0)) {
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
            frame0.var_m20 += 2;
        }
    }
L_bb_613_local_unwind:
    frame0.var_m20 += 2;
    goto L_bb_615;
L_bb_611:
    neverd_seh_normal = 0;
    __try {
        ld11425406 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld11425406 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_613_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m20 += 2;
        }
    }
L_bb_613_normal:
    frame0.var_m20 += 2;
    goto L_bb_614;
L_bb_614:
    frame0.var_m20 += 3;
    goto L_bb_615;
L_bb_615:
    if (((unsigned)frame0.var_m20 == 2)) {
        goto L_bb_617;
    } else {
        goto L_bb_616;
    }
L_bb_616:
    ld11487407 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld11487407;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8A0U);
    call11498408 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8A0U), ld11487407);
    goto L_bb_618;
L_bb_617:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8B4U);
    call11508409 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8B4U), 0);
    goto L_bb_618;
L_bb_618:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8C0U);
    call11518410 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8C0U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 1;
    frame0.var_m6C = frame0.var_m30;
    if (((unsigned)frame0.var_m6C == 0)) {
        goto L_bb_620;
    } else {
        goto L_bb_619;
    }
L_bb_619:
    if (((unsigned)frame0.var_m6C == 1)) {
        goto L_bb_621;
    } else {
        goto L_bb_632;
    }
L_bb_620:
    frame0.var_m20 += 100;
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
            ld11586411 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)((ld11586411 & 1)) == 0)) {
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
            ld11597412 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld11597412 + 1);
            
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
        ld11609413 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld11609413 + 10);
        goto L_bb_628;
L_bb_628:
        ld11622414 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld11622414 + 2);
        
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
    frame0.var_m20 += 20;
    goto L_bb_631;
L_bb_631:
    frame0.var_m20 += 3;
    goto L_bb_632;
L_bb_632:
    if (((unsigned)frame0.var_m20 == 0)) {
        goto L_bb_634;
    } else {
        goto L_bb_633;
    }
L_bb_633:
    ld11670415 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld11670415;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8D0U);
    call11681416 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8D0U), ld11670415);
    goto L_bb_635;
L_bb_634:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8E4U);
    call11691417 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8E4U), 0);
    goto L_bb_635;
L_bb_635:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8F0U);
    call11701418 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB8F0U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 1;
    frame0.var_m70 = frame0.var_m30;
    if (((unsigned)frame0.var_m70 == 0)) {
        goto L_bb_637;
    } else {
        goto L_bb_636;
    }
L_bb_636:
    if (((unsigned)frame0.var_m70 == 1)) {
        goto L_bb_638;
    } else {
        goto L_bb_650;
    }
L_bb_637:
    frame0.var_m20 += 100;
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
            ld11769419 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)((ld11769419 & 1)) == 0)) {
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
                frame0.var_m20 += 2;
            }
        }
L_bb_645_local_unwind:
        neverd_seh_normal = 0;
        ld11815_local_unwind420 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld11815_local_unwind420 + 2);
        neverd_seh_normal = 1;
        goto L_bb_648_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m20 += 4;
        }
    }
L_bb_648_local_unwind:
    frame0.var_m20 += 4;
    goto L_bb_650;
L_bb_643:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld11789421 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld11789421 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_645_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m20 += 2;
            }
        }
L_bb_645_normal:
        neverd_seh_normal = 0;
        ld11815_normal422 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld11815_normal422 + 2);
        goto L_bb_646;
L_bb_646:
        ld11827423 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld11827423 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_648_normal;
    } __finally {
        if (!neverd_seh_normal) {
            frame0.var_m20 += 4;
        }
    }
L_bb_648_normal:
    frame0.var_m20 += 4;
    goto L_bb_649;
L_bb_649:
    frame0.var_m20 += 5;
    goto L_bb_650;
L_bb_650:
    if (((unsigned)frame0.var_m20 == 6)) {
        goto L_bb_652;
    } else {
        goto L_bb_651;
    }
L_bb_651:
    ld11883424 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld11883424;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB900U);
    call11894425 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB900U), ld11883424);
    goto L_bb_653;
L_bb_652:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB914U);
    call11904426 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB914U), 0);
    goto L_bb_653;
L_bb_653:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB920U);
    call11914427 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB920U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 1;
    frame0.var_m74 = frame0.var_m30;
    if (((unsigned)frame0.var_m74 == 0)) {
        goto L_bb_655;
    } else {
        goto L_bb_654;
    }
L_bb_654:
    if (((unsigned)frame0.var_m74 == 1)) {
        goto L_bb_656;
    } else {
        goto L_bb_665;
    }
L_bb_655:
    frame0.var_m20 += 100;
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
        ld11982428 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)((ld11982428 & 1)) == 0)) {
            goto L_bb_659;
        } else {
            goto L_bb_658;
        }
L_bb_658:
        ld11993429 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld11993429 + 1);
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
seh_cleanup989:
            goto seh_cleanup990;
seh_cleanup990:
            frame0.var_m20 += 2;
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
    frame0.var_m20 += 2;
    goto L_bb_665;
L_bb_665:
    if (((unsigned)frame0.var_m20 == 3)) {
        goto L_bb_667;
    } else {
        goto L_bb_666;
    }
L_bb_666:
    ld12038430 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld12038430;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB930U);
    call12049431 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB930U), ld12038430);
    goto L_bb_668;
L_bb_667:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB944U);
    call12059432 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB944U), 0);
    goto L_bb_668;
L_bb_668:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB950U);
    call12069433 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB950U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 1;
    frame0.var_m78 = frame0.var_m30;
    if (((unsigned)frame0.var_m78 == 0)) {
        goto L_bb_670;
    } else {
        goto L_bb_669;
    }
L_bb_669:
    if (((unsigned)frame0.var_m78 == 1)) {
        goto L_bb_671;
    } else {
        goto L_bb_686;
    }
L_bb_670:
    frame0.var_m20 += 100;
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
            ld12137434 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)((ld12137434 & 1)) == 0)) {
                goto L_bb_675;
            } else {
                goto L_bb_674;
            }
L_bb_674:
            ld12148435 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld12148435 + 1);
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
seh_cleanup993:
                goto seh_cleanup994;
seh_cleanup994:
                frame0.var_m20 += 2;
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
        ld12172_normal436 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld12172_normal436 + 2);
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
            frame0.var_m20 += 5;
        }
    }
L_bb_684_local_unwind:
    frame0.var_m20 += 5;
    goto L_bb_686;
L_bb_686:
    if (((unsigned)frame0.var_m20 == 8)) {
        goto L_bb_688;
    } else {
        goto L_bb_687;
    }
L_bb_687:
    ld12224437 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld12224437;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB960U);
    call12235438 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB960U), ld12224437);
    goto L_bb_689;
L_bb_688:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB974U);
    call12245439 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB974U), 0);
    goto L_bb_689;
L_bb_689:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB980U);
    call12255440 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB980U), 0);
    frame0.var_m20 = 0;
    frame0.var_m24 = 1;
    frame0.var_m7C = frame0.var_m30;
    if (((unsigned)frame0.var_m7C == 0)) {
        goto L_bb_691;
    } else {
        goto L_bb_690;
    }
L_bb_690:
    if (((unsigned)frame0.var_m7C == 1)) {
        goto L_bb_692;
    } else {
        goto L_bb_705;
    }
L_bb_691:
    frame0.var_m20 += 100;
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
            ld12323441 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)((ld12323441 & 1)) == 0)) {
                goto L_bb_696;
            } else {
                goto L_bb_695;
            }
L_bb_695:
            ld12334442 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld12334442 + 1);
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
                frame0.var_m20 += 2;
            }
        }
L_bb_698_normal:
        neverd_seh_normal = 0;
        ld12354_normal443 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld12354_normal443 + 2);
        goto L_bb_699;
L_bb_699:
        ld12366444 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld12366444 + 4);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_702_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup999:
            goto seh_cleanup1000;
seh_cleanup1000:
            frame0.var_m20 += 5;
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
    frame0.var_m20 += 5;
    goto L_bb_705;
L_bb_705:
    if (((unsigned)frame0.var_m20 == 0xC)) {
        goto L_bb_707;
    } else {
        goto L_bb_706;
    }
L_bb_706:
    ld12409445 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld12409445;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB990U);
    call12420446 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB990U), ld12409445);
    goto L_bb_708;
L_bb_707:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9A4U);
    call12430447 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9A4U), 0);
    goto L_bb_708;
L_bb_708:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9B0U);
    call12440448 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9B0U), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_709;
L_bb_709:
    neverd_seh_normal = 0;
    __try {
        frame0.var_mB4 = 1;
        ld12462449 = *((uint32_t volatile*)(&frame0.var_m20));
        *(uint32_t*)((char*)&frame0 + 44) = ld12462449;
        call1247015996450 = sub_401530(ld12462449);
        goto L_bb_709_seh_cont;
L_bb_709_seh_cont:
        ld12482451 = *((uint32_t volatile*)(&frame0.var_m20));
        if (((unsigned)call1247015996450 != (unsigned)ld12482451)) {
            goto L_bb_711;
        } else {
            goto L_bb_710;
        }
L_bb_710:
        ld12490452 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld12490452 + 3);
        goto L_bb_712;
L_bb_711:
        ld12502453 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld12502453 + 100);
        goto L_bb_712;
L_bb_712:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_713;
L_bb_713:
        frame0.var_mB4 = 0;
        neverd_seh_normal = 1;
        goto L_bb_714_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1003:
            goto seh_cleanup1004;
seh_cleanup1004:
            if (((unsigned)frame0.var_mB4 != 0)) {
                goto seh_cleanup1005;
            } else {
                goto seh_cleanup1007;
            }
seh_cleanup1005:
            goto seh_cleanup1006;
seh_cleanup1006:
            goto seh_cleanup_done1008;
seh_cleanup1007:
            frame0.var_m20 += 5;
            goto seh_cleanup1006;
seh_cleanup_done1008:;
        }
    }
L_bb_714_normal:
    if (((unsigned)frame0.var_mB4 != 0)) {
        goto L_bb_717;
    } else {
        goto L_bb_715_normal;
    }
L_bb_715_normal:
    frame0.var_m20 += 5;
    goto L_bb_717;
L_bb_717:
    if (((unsigned)frame0.var_m20 == 8)) {
        goto L_bb_719;
    } else {
        goto L_bb_718;
    }
L_bb_718:
    ld12561454 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld12561454;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9C0U);
    call12572455 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9C0U), ld12561454);
    goto L_bb_720;
L_bb_719:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9D4U);
    call12582456 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9D4U), 0);
    goto L_bb_720;
L_bb_720:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9E0U);
    call12592457 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9E0U), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_721;
L_bb_721:
    neverd_seh_normal = 0;
    __try {
        frame0.var_mB8 = 1;
        frame0.var_m24 = 0;
        goto L_bb_723;
L_bb_722:
        ld12618458 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m24 = (ld12618458 + 1);
        goto L_bb_723;
L_bb_723:
        ld12631459 = *((uint32_t volatile*)(&frame0.var_m24));
        if ((10 <= (unsigned)ld12631459)) {
            goto L_bb_727;
        } else {
            goto L_bb_724;
        }
L_bb_724:
        ld12639460 = *((uint32_t volatile*)(&frame0.var_m24));
        *(uint32_t*)((char*)&frame0 + 44) = ld12639460;
        call1264715997461 = sub_401530(ld12639460);
        goto L_bb_724_seh_cont;
L_bb_724_seh_cont:
        ld12657462 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)call1264715997461 != (unsigned)ld12657462)) {
            goto L_bb_726;
        } else {
            goto L_bb_725;
        }
L_bb_725:
        ld12665463 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld12665463 + 3);
        goto L_bb_727;
L_bb_726:
        ld12677464 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld12677464 + 100);
        goto L_bb_722;
L_bb_727:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_728;
L_bb_728:
        frame0.var_mB8 = 0;
        neverd_seh_normal = 1;
        goto L_bb_729_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1011:
            goto seh_cleanup1012;
seh_cleanup1012:
            if (((unsigned)frame0.var_mB8 != 0)) {
                goto seh_cleanup1013;
            } else {
                goto seh_cleanup1015;
            }
seh_cleanup1013:
            goto seh_cleanup1014;
seh_cleanup1014:
            goto seh_cleanup_done1016;
seh_cleanup1015:
            frame0.var_m20 += 5;
            goto seh_cleanup1014;
seh_cleanup_done1016:;
        }
    }
L_bb_729_normal:
    if (((unsigned)frame0.var_mB8 != 0)) {
        goto L_bb_732;
    } else {
        goto L_bb_730_normal;
    }
L_bb_730_normal:
    frame0.var_m20 += 5;
    goto L_bb_732;
L_bb_732:
    if (((unsigned)frame0.var_m20 == 8)) {
        goto L_bb_734;
    } else {
        goto L_bb_733;
    }
L_bb_733:
    ld12737465 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld12737465;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9F0U);
    call12748466 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xB9F0U), ld12737465);
    goto L_bb_735;
L_bb_734:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA04U);
    call12758467 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA04U), 0);
    goto L_bb_735;
L_bb_735:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA10U);
    call12768468 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA10U), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_736;
L_bb_736:
    neverd_seh_normal = 0;
    __try {
        frame0.var_mC0 = 1;
        ld12790469 = *((uint32_t volatile*)(&frame0.var_m30));
        frame0.var_mBC = ld12790469;
        ld12802470 = *((uint32_t volatile*)(&frame0.var_mBC));
        if (((unsigned)ld12802470 == 1)) {
            goto L_bb_737;
        } else {
            goto L_bb_738;
        }
L_bb_737:
        ld12813471 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld12813471 + 3);
        goto L_bb_739;
L_bb_738:
        ld12825472 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld12825472 + 100);
        goto L_bb_739;
L_bb_739:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_740;
L_bb_740:
        frame0.var_mC0 = 0;
        neverd_seh_normal = 1;
        goto L_bb_741_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1019:
            goto seh_cleanup1020;
seh_cleanup1020:
            if (((unsigned)frame0.var_mC0 != 0)) {
                goto seh_cleanup1021;
            } else {
                goto seh_cleanup1023;
            }
seh_cleanup1021:
            goto seh_cleanup1022;
seh_cleanup1022:
            goto seh_cleanup_done1024;
seh_cleanup1023:
            frame0.var_m20 += 5;
            goto seh_cleanup1022;
seh_cleanup_done1024:;
        }
    }
L_bb_741_normal:
    if (((unsigned)frame0.var_mC0 != 0)) {
        goto L_bb_744;
    } else {
        goto L_bb_742_normal;
    }
L_bb_742_normal:
    frame0.var_m20 += 5;
    goto L_bb_744;
L_bb_744:
    if (((unsigned)frame0.var_m20 == 8)) {
        goto L_bb_746;
    } else {
        goto L_bb_745;
    }
L_bb_745:
    ld12885473 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld12885473;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA20U);
    call12896474 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA20U), ld12885473);
    goto L_bb_747;
L_bb_746:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA34U);
    call12906475 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA34U), 0);
    goto L_bb_747;
L_bb_747:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA40U);
    call12916476 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA40U), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_748;
L_bb_748:
    neverd_seh_normal = 0;
    __try {
        frame0.var_mC8 = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_749;
L_bb_749:
        __try {
            frame0.var_mC4 = 1;
            ld12942477 = *((uint32_t volatile*)(&frame0.var_m20));
            *(uint32_t*)((char*)&frame0 + 44) = ld12942477;
            call1295015998478 = sub_401530(ld12942477);
            goto L_bb_749_seh_cont;
L_bb_749_seh_cont:
            ld12962479 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)call1295015998478 != (unsigned)ld12962479)) {
                goto L_bb_751;
            } else {
                goto L_bb_750;
            }
L_bb_750:
            ld12970480 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld12970480 + 3);
            goto L_bb_752;
L_bb_751:
            ld12982481 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld12982481 + 100);
            goto L_bb_752;
L_bb_752:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_753;
L_bb_753:
            frame0.var_mC4 = 0;
            neverd_seh_normal = 1;
            goto L_bb_754_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1027:
                goto seh_cleanup1028;
seh_cleanup1028:
                if (((unsigned)frame0.var_mC4 != 0)) {
                    goto seh_cleanup1029;
                } else {
                    goto seh_cleanup1031;
                }
seh_cleanup1029:
                goto seh_cleanup1030;
seh_cleanup1030:
                goto seh_cleanup_done1032;
seh_cleanup1031:
                frame0.var_m20 += 5;
                goto seh_cleanup1030;
seh_cleanup_done1032:;
            }
        }
L_bb_754_normal:
        neverd_seh_normal = 0;
        ld13011_normal482 = *((uint32_t volatile*)(&frame0.var_mC4));
        if (((unsigned)ld13011_normal482 != 0)) {
            goto L_bb_757;
        } else {
            goto L_bb_755_normal;
        }
L_bb_755_normal:
        ld13019_normal483 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld13019_normal483 + 5);
        goto L_bb_757;
L_bb_757:
        ld13031484 = *((uint32_t volatile*)(&frame0.var_m20));
        *(uint32_t*)((char*)&frame0 + 44) = ld13031484;
        call1303915999485 = sub_401530(ld13031484);
        goto L_bb_757_seh_cont;
L_bb_757_seh_cont:
        ld13051486 = *((uint32_t volatile*)(&frame0.var_m20));
        if (((unsigned)call1303915999485 != (unsigned)ld13051486)) {
            goto L_bb_759;
        } else {
            goto L_bb_758;
        }
L_bb_758:
        ld13059487 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld13059487 + 3);
        goto L_bb_760;
L_bb_759:
        ld13071488 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld13071488 + 100);
        goto L_bb_760;
L_bb_760:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_761;
L_bb_761:
        frame0.var_mC8 = 0;
        neverd_seh_normal = 1;
        goto L_bb_762_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1035:
            goto seh_cleanup1036;
seh_cleanup1036:
            if (((unsigned)frame0.var_mC8 != 0)) {
                goto seh_cleanup1037;
            } else {
                goto seh_cleanup1039;
            }
seh_cleanup1037:
            goto seh_cleanup1038;
seh_cleanup1038:
            goto seh_cleanup_done1040;
seh_cleanup1039:
            frame0.var_m20 += 5;
            goto seh_cleanup1038;
seh_cleanup_done1040:;
        }
    }
L_bb_762_normal:
    if (((unsigned)frame0.var_mC8 != 0)) {
        goto L_bb_765;
    } else {
        goto L_bb_763_normal;
    }
L_bb_763_normal:
    frame0.var_m20 += 5;
    goto L_bb_765;
L_bb_765:
    if (((unsigned)frame0.var_m20 == 0x10)) {
        goto L_bb_767;
    } else {
        goto L_bb_766;
    }
L_bb_766:
    ld13131489 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld13131489;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA50U);
    call13142490 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA50U), ld13131489);
    goto L_bb_768;
L_bb_767:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA64U);
    call13152491 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA64U), 0);
    goto L_bb_768;
L_bb_768:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA70U);
    call13162492 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA70U), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_769;
L_bb_769:
    neverd_seh_normal = 0;
    __try {
        frame0.var_mD0 = 1;
        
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
            frame0.var_mCC = 1;
            ld13188493 = *((uint32_t volatile*)(&frame0.var_m20));
            *(uint32_t*)((char*)&frame0 + 44) = ld13188493;
            call1319616000494 = sub_401530(ld13188493);
            goto L_bb_770_seh_cont;
L_bb_770_seh_cont:
            ld13208495 = *((uint32_t volatile*)(&frame0.var_m20));
            if (((unsigned)call1319616000494 != (unsigned)ld13208495)) {
                goto L_bb_772;
            } else {
                goto L_bb_771;
            }
L_bb_771:
            ld13216496 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld13216496 + 3);
            goto L_bb_773;
L_bb_772:
            ld13228497 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld13228497 + 100);
            goto L_bb_773;
L_bb_773:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            goto L_bb_774;
L_bb_774:
            frame0.var_mCC = 0;
            neverd_seh_normal = 1;
            goto L_bb_775_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1043:
                goto seh_cleanup1044;
seh_cleanup1044:
                if (((unsigned)frame0.var_mCC != 0)) {
                    goto seh_cleanup1045;
                } else {
                    goto seh_cleanup1046;
                }
seh_cleanup1045:
                goto seh_cleanup_done1047;
seh_cleanup1046:
                frame0.var_m20 += 5;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_777;
                #endif
seh_cleanup_done1047:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_775_normal:
        neverd_seh_normal = 0;
        ld13257_normal498 = *((uint32_t volatile*)(&frame0.var_mCC));
        if (((unsigned)ld13257_normal498 != 0)) {
            goto L_bb_779;
        } else {
            goto L_bb_776_normal;
        }
L_bb_776_normal:
        ld13265_normal499 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld13265_normal499 + 5);
        goto L_bb_777;
L_bb_777:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_780;
L_bb_779:
        ld13279500 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld13279500 + 100);
        goto L_bb_780;
L_bb_780:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_781;
L_bb_781:
        frame0.var_mD0 = 0;
        neverd_seh_normal = 1;
        goto L_bb_782_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1050:
            goto seh_cleanup1051;
seh_cleanup1051:
            if (((unsigned)frame0.var_mD0 != 0)) {
                goto seh_cleanup1052;
            } else {
                goto seh_cleanup1054;
            }
seh_cleanup1052:
            goto seh_cleanup1053;
seh_cleanup1053:
            goto seh_cleanup_done1055;
seh_cleanup1054:
            frame0.var_m20 += 5;
            goto seh_cleanup1053;
seh_cleanup_done1055:;
        }
    }
L_bb_782_normal:
    if (((unsigned)frame0.var_mD0 != 0)) {
        goto L_bb_785;
    } else {
        goto L_bb_783_normal;
    }
L_bb_783_normal:
    frame0.var_m20 += 5;
    goto L_bb_785;
L_bb_785:
    if (((unsigned)frame0.var_m20 == 0xD)) {
        goto L_bb_787;
    } else {
        goto L_bb_786;
    }
L_bb_786:
    ld13339501 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld13339501;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA80U);
    call13350502 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA80U), ld13339501);
    goto L_bb_788;
L_bb_787:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA94U);
    call13360503 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBA94U), 0);
    goto L_bb_788;
L_bb_788:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAA0U);
    call13370504 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAA0U), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_789;
L_bb_789:
    __try {
        ld13388505 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld13388505 + 1);
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_m13C = 0;
        frame0.var_m140 = -1073741675;
        ld13410506 = *((uint32_t volatile*)(&frame0.var_m13C));
        ld13415507 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld13420508 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld13410506, ld13415507, (const uintptr_t *)(uintptr_t)(ld13420508));
        goto L_bb_789_seh_cont;
L_bb_789_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_798;
    } __except ((int32_t)sub_401580_seh_filter_4209976((void *)GetExceptionInformation(), &frame0)) {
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
        frame0.var_mD4 = 1;
        ld13455510 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld13455510 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_793;
L_bb_793:
        frame0.var_mD4 = 0;
        neverd_seh_normal = 1;
        goto L_bb_794_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1058:
            goto seh_cleanup1059;
seh_cleanup1059:
            if (((unsigned)frame0.var_mD4 != 0)) {
                goto seh_cleanup1060;
            } else {
                goto seh_cleanup1062;
            }
seh_cleanup1060:
            goto seh_cleanup1061;
seh_cleanup1061:
            goto seh_cleanup_done1063;
seh_cleanup1062:
            frame0.var_m20 += 5;
            goto seh_cleanup1061;
seh_cleanup_done1063:;
        }
    }
L_bb_794_normal:
    if (((unsigned)frame0.var_mD4 != 0)) {
        goto L_bb_798;
    } else {
        goto L_bb_795_normal;
    }
L_bb_795_normal:
    frame0.var_m20 += 5;
    goto L_bb_798;
L_bb_798:
    if (((unsigned)frame0.var_m20 == 9)) {
        goto L_bb_800;
    } else {
        goto L_bb_799;
    }
L_bb_799:
    ld13511511 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld13511511;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAB0U);
    call13522512 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAB0U), ld13511511);
    goto L_bb_801;
L_bb_800:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAC4U);
    call13532513 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAC4U), 0);
    goto L_bb_801;
L_bb_801:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAD0U);
    call13542514 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAD0U), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_802;
L_bb_802:
    neverd_seh_normal = 0;
    __try {
        frame0.var_mD8 = 1;
        ld13564515 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld13564515 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_803;
L_bb_803:
        frame0.var_mD8 = 0;
        neverd_seh_normal = 1;
        goto L_bb_804_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1066:
            goto seh_cleanup1067;
seh_cleanup1067:
            if (((unsigned)frame0.var_mD8 != 0)) {
                goto seh_cleanup1068;
            } else {
                goto seh_cleanup1070;
            }
seh_cleanup1068:
            goto seh_cleanup1069;
seh_cleanup1069:
            goto seh_cleanup_done1077;
seh_cleanup1070:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            seh_inner_normal668 = 0;
            __try {
                frame0.var_mDC = 1;
                ld13601652 = *((uint32_t volatile*)(&frame0.var_m20));
                frame0.var_m20 = (ld13601652 + 3);
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal668 = 1;
            } __finally {
                if (!seh_inner_normal668) {
seh_cleanup1079:
                    goto seh_cleanup1080;
seh_cleanup1080:
                    if (((unsigned)frame0.var_mDC != 0)) {
                        goto seh_cleanup1081;
                    } else {
                        goto seh_cleanup1083;
                    }
seh_cleanup1081:
                    goto seh_cleanup1082;
seh_cleanup1082:
                    goto seh_cleanup_done1084;
seh_cleanup1083:
                    frame0.var_m20 += 5;
                    goto seh_cleanup1082;
seh_cleanup_done1084:;
                }
            }
            goto seh_cleanup1071;
seh_cleanup1071:
            frame0.var_mDC = 0;
            goto seh_cleanup1072;
seh_cleanup1072:
            if (((unsigned)frame0.var_mDC != 0)) {
                goto seh_cleanup1073;
            } else {
                goto seh_cleanup1076;
            }
seh_cleanup1073:
            goto seh_cleanup1074;
seh_cleanup1074:
            goto seh_cleanup1075;
seh_cleanup1075:
            goto seh_cleanup1069;
seh_cleanup1076:
            frame0.var_m20 += 5;
            goto seh_cleanup1074;
seh_cleanup_done1077:;
        }
    }
L_bb_804_normal:
    if (((unsigned)frame0.var_mD8 != 0)) {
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
        frame0.var_mDC = 1;
        ld13601_normal516 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld13601_normal516 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        neverd_seh_normal = 1;
        goto L_bb_807_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1089:
            goto seh_cleanup1090;
seh_cleanup1090:
            if (((unsigned)frame0.var_mDC != 0)) {
                goto seh_cleanup1091;
            } else {
                goto seh_cleanup1093;
            }
seh_cleanup1091:
            goto seh_cleanup1092;
seh_cleanup1092:
            goto seh_cleanup_done1094;
seh_cleanup1093:
            frame0.var_m20 += 5;
            goto seh_cleanup1092;
seh_cleanup_done1094:;
        }
    }
L_bb_807_normal:
    frame0.var_mDC = 0;
    goto L_bb_808_normal_normal;
L_bb_808_normal_normal:
    if (((unsigned)frame0.var_mDC != 0)) {
        goto L_bb_812;
    } else {
        goto L_bb_809_normal_normal;
    }
L_bb_809_normal_normal:
    frame0.var_m20 += 5;
    goto L_bb_812;
L_bb_812:
    if (((unsigned)frame0.var_m20 == 9)) {
        goto L_bb_814;
    } else {
        goto L_bb_813;
    }
L_bb_813:
    ld13659517 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld13659517;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAE0U);
    call13670518 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAE0U), ld13659517);
    goto L_bb_815;
L_bb_814:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAF4U);
    call13680519 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBAF4U), 0);
    goto L_bb_815;
L_bb_815:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB00U);
    call13690520 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB00U), 0);
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB10U);
    call13701521 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB10U), 0);
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB1CU);
    call13712522 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB1CU), 0);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_816;
L_bb_816:
    __try {
        ld13730523 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld13730523 + 1);
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_m13C = 0;
        frame0.var_m140 = -1073741675;
        ld13752524 = *((uint32_t volatile*)(&frame0.var_m13C));
        ld13757525 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld13762526 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld13752524, ld13757525, (const uintptr_t *)(uintptr_t)(ld13762526));
        goto L_bb_816_seh_cont;
L_bb_816_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_823;
    } __except ((int32_t)sub_401580_seh_filter_4210381((void *)GetExceptionInformation(), &frame0)) {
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
        ld13793528 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld13793528 + 3);
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_m13C = 0;
        frame0.var_m140 = -1073741675;
        ld13816529 = *((uint32_t volatile*)(&frame0.var_m13C));
        ld13821530 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld13826531 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld13816529, ld13821530, (const uintptr_t *)(uintptr_t)(ld13826531));
        goto L_bb_819_seh_cont;
L_bb_819_seh_cont:
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_823;
    } __except ((int32_t)sub_401580_seh_filter_4210433((void *)GetExceptionInformation(), &frame0)) {
        goto L_bb_821;
    }
L_bb_821:
    frame0.var_m20 += 5;
    goto L_bb_823;
L_bb_823:
    if (((unsigned)frame0.var_m20 == 9)) {
        goto L_bb_825;
    } else {
        goto L_bb_824;
    }
L_bb_824:
    ld13879533 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld13879533;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB2CU);
    call13890534 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB2CU), ld13879533);
    goto L_bb_826;
L_bb_825:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB40U);
    call13900535 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB40U), 0);
    goto L_bb_826;
L_bb_826:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB4CU);
    call13910536 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB4CU), 0);
    frame0.var_m20 = 0;
    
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
        ld13928537 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld13928537 + 1);
        goto L_bb_831;
L_bb_831:
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_m13C = 0;
        frame0.var_m140 = -1073741675;
        ld13951538 = *((uint32_t volatile*)(&frame0.var_m13C));
        ld13956539 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld13961540 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld13951538, ld13956539, (const uintptr_t *)(uintptr_t)(ld13961540));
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
    frame0.var_m20 += 3;
    goto L_bb_834;
L_bb_834:
    if (((unsigned)frame0.var_m20 == 3)) {
        goto L_bb_836;
    } else {
        goto L_bb_835;
    }
L_bb_835:
    ld14007542 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld14007542;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB5CU);
    call14018543 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB5CU), ld14007542);
    goto L_bb_837;
L_bb_836:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB70U);
    call14028544 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB70U), 0);
    goto L_bb_837;
L_bb_837:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB7CU);
    call14038545 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB7CU), 0);
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB8CU);
    call14049546 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB8CU), 0);
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB98U);
    call14060547 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBB98U), 0);
    *(uint32_t *)((char*)&frame0 + 44) = 0;
    *(uint32_t *)((char*)&frame0 + 40) = 0;
    frame0.var_m13C = (uint32_t)(uintptr_t)(((char*)&frame0 + 300));
    call14086548 = _controlfp_s(((char*)&frame0 + 300), 0, 0);
    *(uint32_t *)((char*)&frame0 + 44) = 0x8001F;
    and14103549 = (*(uint32_t *)((char*)&frame0 + 300)) & -5;
    *(uint32_t *)((char*)&frame0 + 40) = and14103549;
    frame0.var_m13C = (uint32_t)(uintptr_t)(((char*)&frame0 + 300));
    call14123550 = _controlfp_s(((char*)&frame0 + 300), and14103549, 0x8001F);
    frame0.var_m20 = 0;
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_838;
L_bb_838:
    __try {
        *(uint64_t*)((char*)&frame0 + 40) = 0x7E444ECD0D33972B;
        call1414916005551 = sub_401540(0xD33972B, 0x7E444ECD);
        goto L_bb_838_seh_cont;
L_bb_838_seh_cont:
        x87_narrow552 = neverd_x87_narrow64((long double)call1414916005551);
        v553 = 0;
        { double bitcast_source874 = x87_narrow552;
            __builtin_memcpy(&v553, &bitcast_source874, 8);
        }
        *(uint64_t*)((char*)&frame0 + 124) = v553;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_839;
L_bb_839:
        __try {
            *(uint64_t*)((char*)&frame0 + 40) = 0x3FF0000000000000;
            call1417816006554 = sub_401540(0, 0x3FF00000);
            goto L_bb_839_seh_cont;
L_bb_839_seh_cont:
            x87_narrow14187555 = neverd_x87_narrow64((long double)call1417816006554);
            v556 = 0;
            { double bitcast_source875 = x87_narrow14187555;
                __builtin_memcpy(&v556, &bitcast_source875, 8);
            }
            *(uint64_t*)((char*)&frame0 + 124) = v556;
            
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
        ld14198557 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld14198557 + 3);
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
    frame0.var_m20 += 1;
    goto L_bb_845;
L_bb_845:
    if (((unsigned)frame0.var_m20 == 1)) {
        goto L_bb_847;
    } else {
        goto L_bb_846;
    }
L_bb_846:
    ld14235558 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld14235558;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBA8U);
    call14246559 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBA8U), ld14235558);
    goto L_bb_848;
L_bb_847:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBBCU);
    call14256560 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBBCU), 0);
    goto L_bb_848;
L_bb_848:
    *(uint32_t *)((char*)&frame0 + 44) = 0x8001F;
    ld14271561 = *(uint32_t *)((char*)&frame0 + 300);
    *(uint32_t *)((char*)&frame0 + 40) = ld14271561;
    frame0.var_m13C = (uint32_t)(uintptr_t)(((char*)&frame0 + 300));
    call14291562 = _controlfp_s(((char*)&frame0 + 300), ld14271561, 0x8001F);
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBC8U);
    call14302563 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBC8U), 0);
    frame0.var_m20 = 0;
    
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
            ld14320564 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld14320564 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_852_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m20 += 3;
                *(uint32_t *)((char*)&frame0 + 44) = 0;
                *(uint32_t *)((char*)&frame0 + 40) = 0;
                frame0.var_m13C = 0;
                frame0.var_m140 = -1073741675;
                ld14370653 = *(uint32_t *)((char*)&frame0 + 40);
                ld14375654 = *(uint32_t *)((char*)&frame0 + 44);
                RaiseException(-1073741675, frame0.var_m13C, ld14370653, (const uintptr_t *)(uintptr_t)(ld14375654));
            }
        }
L_bb_852_normal:
        ld14343_normal565 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld14343_normal565 + 3);
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_m13C = 0;
        frame0.var_m140 = -1073741675;
        ld14365_normal566 = *((uint32_t volatile*)(&frame0.var_m13C));
        ld14370_normal567 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld14375_normal568 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld14365_normal566, ld14370_normal567, (const uintptr_t *)(uintptr_t)(ld14375_normal568));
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
    frame0.var_m20 += 6;
    goto L_bb_856;
L_bb_856:
    if (((unsigned)frame0.var_m20 == 10)) {
        goto L_bb_858;
    } else {
        goto L_bb_857;
    }
L_bb_857:
    ld14421570 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld14421570;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBD8U);
    call14432571 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBD8U), ld14421570);
    goto L_bb_859;
L_bb_858:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBECU);
    call14442572 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBECU), 0);
    goto L_bb_859;
L_bb_859:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBF8U);
    call14452573 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBBF8U), 0);
    frame0.var_m20 = 0;
    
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
            ld14470574 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld14470574 + 1);
            *(uint32_t*)((char*)&frame0 + 44) = 0;
            *(uint32_t*)((char*)&frame0 + 40) = 0;
            frame0.var_m13C = 0;
            frame0.var_m140 = -1073741675;
            ld14492575 = *((uint32_t volatile*)(&frame0.var_m13C));
            ld14497576 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            ld14502577 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
            RaiseException(-1073741675, ld14492575, ld14497576, (const uintptr_t *)(uintptr_t)(ld14502577));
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
                frame0.var_m20 += 3;
                *(uint32_t *)((char*)&frame0 + 44) = 0;
                *(uint32_t *)((char*)&frame0 + 40) = 0;
                frame0.var_m13C = 0;
                frame0.var_m140 = -1073741675;
                ld14559656 = *(uint32_t *)((char*)&frame0 + 40);
                ld14564657 = *(uint32_t *)((char*)&frame0 + 44);
                RaiseException(-1073741675, frame0.var_m13C, ld14559656, (const uintptr_t *)(uintptr_t)(ld14564657));
            }
        }
L_bb_863_normal:
        ld14532_normal579 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld14532_normal579 + 3);
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_m13C = 0;
        frame0.var_m140 = -1073741675;
        ld14554_normal580 = *((uint32_t volatile*)(&frame0.var_m13C));
        ld14559_normal581 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld14564_normal582 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld14554_normal580, ld14559_normal581, (const uintptr_t *)(uintptr_t)(ld14564_normal582));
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
    frame0.var_m20 += 6;
    goto L_bb_867;
L_bb_867:
    if (((unsigned)frame0.var_m20 == 10)) {
        goto L_bb_869;
    } else {
        goto L_bb_868;
    }
L_bb_868:
    ld14610584 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld14610584;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC08U);
    call14621585 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC08U), ld14610584);
    goto L_bb_870;
L_bb_869:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC1CU);
    call14631586 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC1CU), 0);
    goto L_bb_870;
L_bb_870:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC28U);
    call14641587 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC28U), 0);
    frame0.var_m20 = 0;
    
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
            ld14659588 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld14659588 + 1);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_874_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m20 += 3;
                ld14694659 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m28)));
                ld14704660 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m2C)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m28))) = (ld14694659 + ld14704660);
                frame0.var_m20 += 13;
            }
        }
L_bb_874_normal:
        ld14678_normal589 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld14678_normal589 + 3);
        ld14690_normal590 = *((uint32_t volatile*)(&frame0.var_m28));
        ld14694_normal591 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld14690_normal590))));
        ld14700_normal592 = *((uint32_t volatile*)(&frame0.var_m2C));
        ld14704_normal593 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld14700_normal592))));
        ld14711_normal594 = *((uint32_t volatile*)(&frame0.var_m28));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld14711_normal594)) = (ld14694_normal591 + ld14704_normal593);
        ld14721_normal595 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld14721_normal595 + 0xD);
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
    frame0.var_m20 += 6;
    goto L_bb_878;
L_bb_878:
    if (((unsigned)frame0.var_m20 == 10)) {
        goto L_bb_880;
    } else {
        goto L_bb_879;
    }
L_bb_879:
    ld14758596 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld14758596;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC38U);
    call14769597 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC38U), ld14758596);
    goto L_bb_881;
L_bb_880:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC4CU);
    call14779598 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC4CU), 0);
    goto L_bb_881;
L_bb_881:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC58U);
    call14789599 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC58U), 0);
    frame0.var_m20 = 0;
    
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
            ld14807600 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld14807600 + 1);
            ld14819601 = *((uint32_t volatile*)(&frame0.var_m28));
            ld14823602 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld14819601))));
            ld14829603 = *((uint32_t volatile*)(&frame0.var_m2C));
            ld14834604 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld14829603))));
            ld14841605 = *((uint32_t volatile*)(&frame0.var_m28));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld14841605)) = (ld14823602 + ld14834604);
            ld14851606 = *((uint32_t volatile*)(&frame0.var_m20));
            frame0.var_m20 = (ld14851606 + 0xD);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_885_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m20 += 3;
                ld14892661 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m28)));
                ld14903662 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m2C)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m28))) = (ld14892661 + ld14903662);
                frame0.var_m20 += 13;
            }
        }
L_bb_885_normal:
        ld14876_normal607 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld14876_normal607 + 3);
        ld14888_normal608 = *((uint32_t volatile*)(&frame0.var_m28));
        ld14892_normal609 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld14888_normal608))));
        ld14898_normal610 = *((uint32_t volatile*)(&frame0.var_m2C));
        ld14903_normal611 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld14898_normal610))));
        ld14910_normal612 = *((uint32_t volatile*)(&frame0.var_m28));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld14910_normal612)) = (ld14892_normal609 + ld14903_normal611);
        ld14919_normal613 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld14919_normal613 + 0xD);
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
    frame0.var_m20 += 6;
    goto L_bb_889;
L_bb_889:
    if (((unsigned)frame0.var_m20 == 10)) {
        goto L_bb_891;
    } else {
        goto L_bb_890;
    }
L_bb_890:
    ld14956614 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld14956614;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC68U);
    call14967615 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC68U), ld14956614);
    goto L_bb_892;
L_bb_891:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC7CU);
    call14977616 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC7CU), 0);
    goto L_bb_892;
L_bb_892:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC88U);
    call14987617 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC88U), 0);
    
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
            ld15001618 = *((uint32_t volatile*)(&frame0.var_m28));
            ld15005619 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld15001618))));
            ld15011620 = *((uint32_t volatile*)(&frame0.var_m2C));
            ld15016621 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld15011620))));
            ld15023622 = *((uint32_t volatile*)(&frame0.var_m28));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld15023622)) = (ld15005619 + ld15016621);
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_896_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1111:
                goto seh_cleanup1112;
seh_cleanup1112:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal669 = 0;
                __try {
                    frame0.var_m20 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal669 = 1;
                } __finally {
                    if (!seh_inner_normal669) {
seh_cleanup1121:
                        goto seh_cleanup1122;
seh_cleanup1122:
                        if (((unsigned)frame0.var_m20 == 0)) {
                            goto seh_cleanup1123;
                        } else {
                            goto seh_cleanup1125;
                        }
seh_cleanup1123:
                        goto seh_cleanup1124;
seh_cleanup1124:
                        goto seh_cleanup_done1126;
seh_cleanup1125:
                        frame0.var_m20 += 1;
                        goto seh_cleanup1124;
seh_cleanup_done1126:;
                    }
                }
                goto seh_cleanup1113;
seh_cleanup1113:
                goto seh_cleanup1114;
seh_cleanup1114:
                if (((unsigned)frame0.var_m20 == 0)) {
                    goto seh_cleanup1115;
                } else {
                    goto seh_cleanup1119;
                }
seh_cleanup1115:
                goto seh_cleanup1116;
seh_cleanup1116:
                goto seh_cleanup1117;
seh_cleanup1117:
                goto seh_cleanup1118;
seh_cleanup1118:
                frame0.var_m20 += 1;
                ld15098663 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m28)));
                ld15108664 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m2C)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(frame0.var_m28))) = (ld15098663 + ld15108664);
                goto seh_cleanup_done1120;
seh_cleanup1119:
                frame0.var_m20 += 1;
                goto seh_cleanup1116;
seh_cleanup_done1120:;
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
            frame0.var_m20 = 0;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_899_normal_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1135:
                goto seh_cleanup1136;
seh_cleanup1136:
                if (((unsigned)frame0.var_m20 == 0)) {
                    goto seh_cleanup1137;
                } else {
                    goto seh_cleanup1139;
                }
seh_cleanup1137:
                goto seh_cleanup1138;
seh_cleanup1138:
                goto seh_cleanup_done1140;
seh_cleanup1139:
                frame0.var_m20 += 1;
                goto seh_cleanup1138;
seh_cleanup_done1140:;
            }
        }
L_bb_902_normal:
        ld15082_normal623 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld15082_normal623 + 1);
        ld15094_normal624 = *((uint32_t volatile*)(&frame0.var_m28));
        ld15098_normal625 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld15094_normal624))));
        ld15104_normal626 = *((uint32_t volatile*)(&frame0.var_m2C));
        ld15108_normal627 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(ld15104_normal626))));
        ld15115_normal628 = *((uint32_t volatile*)(&frame0.var_m28));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(ld15115_normal628)) = (ld15098_normal625 + ld15108_normal627);
        goto L_bb_903;
L_bb_899_normal_normal:
        ld15059_normal_normal629 = *((uint32_t volatile*)(&frame0.var_m20));
        if (((unsigned)ld15059_normal_normal629 == 0)) {
            goto L_bb_902_normal;
        } else {
            goto L_bb_900_normal_normal;
        }
L_bb_900_normal_normal:
        ld15070_normal_normal630 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld15070_normal_normal630 + 1);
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
    frame0.var_m20 += 1;
    goto L_bb_906;
L_bb_906:
    if (((unsigned)frame0.var_m20 == 2)) {
        goto L_bb_908;
    } else {
        goto L_bb_907;
    }
L_bb_907:
    ld15150631 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld15150631;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC98U);
    call15161632 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBC98U), ld15150631);
    goto L_bb_909;
L_bb_908:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCACU);
    call15171633 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCACU), 0);
    goto L_bb_909;
L_bb_909:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCB8U);
    call15181634 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCB8U), 0);
    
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
            *(uint32_t*)((char*)&frame0 + 44) = 0;
            *(uint32_t*)((char*)&frame0 + 40) = 0;
            frame0.var_m13C = 0;
            frame0.var_m140 = -1073741675;
            ld15205635 = *((uint32_t volatile*)(&frame0.var_m13C));
            ld15210636 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
            ld15215637 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
            RaiseException(-1073741675, ld15205635, ld15210636, (const uintptr_t *)(uintptr_t)(ld15215637));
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
seh_cleanup1143:
                goto seh_cleanup1144;
seh_cleanup1144:
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal670 = 0;
                __try {
                    frame0.var_m20 = 0;
                    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                    seh_inner_normal670 = 1;
                } __finally {
                    if (!seh_inner_normal670) {
seh_cleanup1154:
                        goto seh_cleanup1155;
seh_cleanup1155:
                        if (((unsigned)frame0.var_m20 == 0)) {
                            goto seh_cleanup1156;
                        } else {
                            goto seh_cleanup1158;
                        }
seh_cleanup1156:
                        goto seh_cleanup1157;
seh_cleanup1157:
                        goto seh_cleanup_done1159;
seh_cleanup1158:
                        frame0.var_m20 += 1;
                        goto seh_cleanup1157;
seh_cleanup_done1159:;
                    }
                }
                goto seh_cleanup1145;
seh_cleanup1145:
                goto seh_cleanup1146;
seh_cleanup1146:
                if (((unsigned)frame0.var_m20 == 0)) {
                    goto seh_cleanup1147;
                } else {
                    goto seh_cleanup1152;
                }
seh_cleanup1147:
                goto seh_cleanup1148;
seh_cleanup1148:
                goto seh_cleanup1149;
seh_cleanup1149:
                goto seh_cleanup1150;
seh_cleanup1150:
                frame0.var_m20 += 1;
                *(uint32_t *)((char*)&frame0 + 44) = 0;
                *(uint32_t *)((char*)&frame0 + 40) = 0;
                frame0.var_m13C = 0;
                frame0.var_m140 = -1073741675;
                ld15307665 = *(uint32_t *)((char*)&frame0 + 40);
                ld15312666 = *(uint32_t *)((char*)&frame0 + 44);
                RaiseException(-1073741675, frame0.var_m13C, ld15307665, (const uintptr_t *)(uintptr_t)(ld15312666));
                goto seh_cleanup1151;
seh_cleanup1151:
                goto seh_cleanup_done1153;
seh_cleanup1152:
                frame0.var_m20 += 1;
                goto seh_cleanup1148;
seh_cleanup_done1153:;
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
            frame0.var_m20 = 0;
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            neverd_seh_normal = 1;
            goto L_bb_916_normal_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup1166:
                goto seh_cleanup1167;
seh_cleanup1167:
                if (((unsigned)frame0.var_m20 == 0)) {
                    goto seh_cleanup1168;
                } else {
                    goto seh_cleanup1170;
                }
seh_cleanup1168:
                goto seh_cleanup1169;
seh_cleanup1169:
                goto seh_cleanup_done1171;
seh_cleanup1170:
                frame0.var_m20 += 1;
                goto seh_cleanup1169;
seh_cleanup_done1171:;
            }
        }
L_bb_919_normal:
        ld15280_normal639 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld15280_normal639 + 1);
        *(uint32_t*)((char*)&frame0 + 44) = 0;
        *(uint32_t*)((char*)&frame0 + 40) = 0;
        frame0.var_m13C = 0;
        frame0.var_m140 = -1073741675;
        ld15302_normal640 = *((uint32_t volatile*)(&frame0.var_m13C));
        ld15307_normal641 = *((uint32_t volatile*)(((char*)&frame0 + 40)));
        ld15312_normal642 = *((uint32_t volatile*)(((char*)&frame0 + 44)));
        RaiseException(-1073741675, ld15302_normal640, ld15307_normal641, (const uintptr_t *)(uintptr_t)(ld15312_normal642));
        goto L_bb_920;
L_bb_916_normal_normal:
        ld15257_normal_normal644 = *((uint32_t volatile*)(&frame0.var_m20));
        if (((unsigned)ld15257_normal_normal644 == 0)) {
            goto L_bb_919_normal;
        } else {
            goto L_bb_917_normal_normal;
        }
L_bb_917_normal_normal:
        ld15268_normal_normal645 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld15268_normal_normal645 + 1);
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
    frame0.var_m20 += 1;
    goto L_bb_923;
L_bb_923:
    if (((unsigned)frame0.var_m20 == 2)) {
        goto L_bb_925;
    } else {
        goto L_bb_924;
    }
L_bb_924:
    ld15358646 = frame0.var_m20;
    *(uint32_t *)((char*)&frame0 + 44) = ld15358646;
    *(uint32_t *)((char*)&frame0 + 40) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCC8U);
    call15369647 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCC8U), ld15358646);
    goto L_bb_926;
L_bb_925:
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCDCU);
    call15379648 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCDCU), 0);
    goto L_bb_926;
L_bb_926:
    call15387649 = sub_4053F0();
    call15394650 = sub_4065D0();
    *(uint32_t *)((char*)&frame0 + 44) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCE8U);
    call15403651 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBCE8U), 0);
    goto L_bb_927;
L_bb_927:
    return 0;
}

uint32_t sub_4045A0(uint32_t arg0, uint32_t arg1) {
    uint32_t atomic_old0;

    atomic_old0 = ({ uint32_t neverd_atomic_value = (uint32_t)(uintptr_t)(arg1); __asm__ __volatile__("lock xaddl %0, (%1)" : "+r"(neverd_atomic_value) : "r"((uint32_t)(uintptr_t)((void*)arg0)) : "memory", "cc"); neverd_atomic_value; });
    return (atomic_old0 + arg1);
}

uint32_t sub_4045C0();

uint32_t sub_4045D0(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);

uint32_t sub_404600(uint32_t arg0, uint32_t arg1, ...) { if(!arg0)ExitProcess(49);
 int r=printf("%s",(const char*)arg0);fflush(0);return r;}

uint32_t sub_404640() {
    uint32_t call0;

    call0 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD00U), 0);
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404660, 0x40474B) */
void sub_404660(uint32_t arg0, uint32_t arg1) {
    void* memptr11611;
    uint32_t ld1170;
    uint32_t ld136_normal1;
    void* memptr142_normal12;
    uint32_t ld143_normal2;
    uint32_t ld148_normal3;
    uint32_t ld156_normal4;
    uint32_t ld20013;
    void* memptr20814;
    void* memptr14215;
    uint32_t ld14316;
    void* memptr15517;
    uint32_t arg0_filter18;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint8_t gap10[112];
    } frame0;

L_frame_setup:
    arg0_filter18 = arg0;
    __try {
L_seh_try_begin_1_0:
        __try {
L_bb_3:
            frame0.var_m24 = 1;
            memptr11611 = (void*)arg1;
            ld1170 = *((uint32_t volatile*)(memptr11611));
            *(uint32_t*)memptr11611 = (ld1170 + 1);
            frame0.var_m24 = 0;
        } __finally {
            if (AbnormalTermination()) {
                if (!(frame0.var_m24)) {
                    goto L_bb_9;
                }
                memptr14215 = (void*)arg0;
                ld14316 = *(uint32_t *)memptr14215;
                if ((unsigned)ld14316 == 1) {
                    *(uint32_t *)memptr14215 = (ld14316 + 1);
                } else {
                    memptr15517 = (void*)arg1;
                    *(uint32_t *)memptr15517 += 1;
                }
L_bb_9:
                goto seh_finally_end21; /* __finally */
seh_finally_end21:;
            }
        }
        ld136_normal1 = *((uint32_t volatile*)(&frame0.var_m24));
        if (!(ld136_normal1)) {
            goto L_bb_4_finally_after;
        }
        memptr142_normal12 = (void*)arg0;
        ld143_normal2 = *((uint32_t volatile*)(memptr142_normal12));
        if ((unsigned)ld143_normal2 == 1) {
            ld148_normal3 = *((uint32_t volatile*)(memptr142_normal12));
            *(uint32_t*)memptr142_normal12 = (ld148_normal3 + 1);
        } else {
            ld156_normal4 = *((uint32_t volatile*)(memptr11611));
            *(uint32_t*)memptr11611 = (ld156_normal4 + 1);
        }
L_bb_4_finally_after:
    } __except ((int32_t)sub_404660_seh_filter_4212465((void *)GetExceptionInformation(), &arg0_filter18, &frame0)) {
L_bb_15:
        ld20013 = *(uint32_t *)((void*)arg0);
        if ((unsigned)ld20013 != 2) {
            memptr20814 = (void*)arg1;
            *(uint32_t *)memptr20814 += 1;
        }
        goto L_bb_18;
    }
L_bb_18:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404750, 0x404836) */
void sub_404750(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1044;
    uint32_t ld124_normal5;
    uint32_t ld131_normal6;
    uint32_t ld140_normal8;
    uint32_t add1789;
    uint32_t ld13110;
    uint32_t ld14012;
    uint32_t arg0_filter13;
    _Alignas(16) struct {
        uint8_t gap0[12];
        uint32_t var_m24;
        uint8_t gap10[112];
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
            ld1044 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1044 + 1);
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
                ld13110 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld13110 != 2)) {
                    goto seh_cleanup19;
                } else {
                    goto seh_cleanup20;
                }
seh_cleanup19:
                ld14012 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld14012 + 1);
                goto seh_cleanup17;
seh_cleanup20:
                sub_404640();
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
        ld124_normal5 = *((uint32_t volatile*)(&frame0.var_m24));
        if (((unsigned)ld124_normal5 == 0)) {
            goto L_bb_18;
        } else {
            goto L_bb_6_normal;
        }
L_bb_6_normal:
        ld131_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld131_normal6 != 2)) {
            goto L_bb_9_normal;
        } else {
            goto L_bb_7_normal;
        }
L_bb_7_normal:
        sub_404640();
        goto L_bb_18;
L_bb_9_normal:
        ld140_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld140_normal8 + 1);
        goto L_bb_18;
    } __except ((int32_t)sub_404750_seh_filter_4212709((void *)GetExceptionInformation(), &arg0_filter13, &frame0)) {
        goto L_bb_16;
    }
L_bb_16:
    add1789 = (*(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)))) + 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = add1789;
    goto L_bb_18;
L_bb_18:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404840, 0x404987) */
void sub_404840(uint32_t arg0, uint32_t arg1) {
    void* memptr1486;
    uint32_t ld1497;
    uint32_t ld168_normal8;
    void* memptr174_normal9;
    uint32_t ld175_normal10;
    uint32_t ld180_normal11;
    uint32_t ld201_normal12;
    uint32_t ld220_local_unwind13;
    void* memptr228_local_unwind14;
    uint32_t ld229_local_unwind15;
    uint32_t ld235_local_unwind16;
    void* memptr242_local_unwind17;
    uint32_t ld243_local_unwind18;
    uint32_t ld220_normal19;
    void* memptr228_normal20;
    uint32_t ld229_normal21;
    uint32_t ld235_normal22;
    uint32_t ld243_normal23;
    void* memptr28524;
    void* memptr22825;
    uint32_t ld22926;
    void* memptr24227;
    void* memptr17428;
    uint32_t ld17529;
    void* memptr20030;
    uint32_t arg0_filter31;
    _Alignas(16) struct {
        uint8_t gap0[24];
        uint32_t var_m28;
        uint32_t var_m24;
        uint8_t gap20[112];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter31 = arg0;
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
                memptr1486 = (void*)arg1;
                ld1497 = *((uint32_t volatile*)(memptr1486));
                *(uint32_t*)memptr1486 = (ld1497 + 1);
                frame0.var_m24 = 0;
                neverd_seh_normal = 1;
                goto L_bb_6_normal;
            } __finally {
                if (!neverd_seh_normal) {
seh_cleanup32:
                    if (((unsigned)frame0.var_m24 == 0)) {
                        goto seh_cleanup33;
                    } else {
                        goto seh_cleanup35;
                    }
seh_cleanup33:
                    goto seh_cleanup34;
seh_cleanup34:
                    goto seh_cleanup_done38;
seh_cleanup35:
                    memptr17428 = (void*)arg0;
                    ld17529 = *(uint32_t *)memptr17428;
                    if (((unsigned)ld17529 == 3)) {
                        goto seh_cleanup36;
                    } else {
                        goto seh_cleanup37;
                    }
seh_cleanup36:
                    *(uint32_t *)memptr17428 = (ld17529 + 3);
                    neverd_seh_normal = 1;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_bb_15_local_unwind;
                    #endif
seh_cleanup37:
                    memptr20030 = (void*)arg1;
                    *(uint32_t *)memptr20030 += 1;
                    goto seh_cleanup34;
seh_cleanup_done38:;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
L_bb_6_normal:
            neverd_seh_normal = 0;
            ld168_normal8 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)ld168_normal8 == 0)) {
                goto L_bb_5_finally_after;
            } else {
                goto L_bb_7_normal;
            }
L_bb_7_normal:
            memptr174_normal9 = (void*)arg0;
            ld175_normal10 = *((uint32_t volatile*)(memptr174_normal9));
            if (((unsigned)ld175_normal10 == 3)) {
                goto L_bb_8_normal;
            } else {
                goto L_bb_11_normal;
            }
L_bb_8_normal:
            ld180_normal11 = *((uint32_t volatile*)(memptr174_normal9));
            *(uint32_t*)memptr174_normal9 = (ld180_normal11 + 3);
            neverd_seh_normal = 1;
            goto L_bb_15_local_unwind;
L_bb_11_normal:
            ld201_normal12 = *((uint32_t volatile*)(memptr1486));
            *(uint32_t*)memptr1486 = (ld201_normal12 + 1);
            goto L_bb_5_finally_after;
L_bb_5_finally_after:
            frame0.var_m28 = 0;
            neverd_seh_normal = 1;
            goto L_bb_15_normal;
        } __finally {
            if (!neverd_seh_normal) {
seh_cleanup40:
                if (((unsigned)frame0.var_m28 == 0)) {
                    goto seh_cleanup41;
                } else {
                    goto seh_cleanup43;
                }
seh_cleanup41:
                goto seh_cleanup42;
seh_cleanup42:
                goto seh_cleanup_done46;
seh_cleanup43:
                memptr22825 = (void*)arg0;
                ld22926 = *(uint32_t *)memptr22825;
                if (((unsigned)ld22926 == 6)) {
                    goto seh_cleanup44;
                } else {
                    goto seh_cleanup45;
                }
seh_cleanup44:
                *(uint32_t *)memptr22825 = (ld22926 + 3);
                goto seh_cleanup42;
seh_cleanup45:
                memptr24227 = (void*)arg1;
                *(uint32_t *)memptr24227 += 1;
                goto seh_cleanup42;
seh_cleanup_done46:;
            }
        }
L_bb_15_local_unwind:
        ld220_local_unwind13 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld220_local_unwind13 == 0)) {
            goto L_bb_26;
        } else {
            goto L_bb_16_local_unwind;
        }
L_bb_16_local_unwind:
        memptr228_local_unwind14 = (void*)arg0;
        ld229_local_unwind15 = *((uint32_t volatile*)(memptr228_local_unwind14));
        if (((unsigned)ld229_local_unwind15 == 6)) {
            goto L_bb_17_local_unwind;
        } else {
            goto L_bb_18_local_unwind;
        }
L_bb_17_local_unwind:
        ld235_local_unwind16 = *((uint32_t volatile*)(memptr228_local_unwind14));
        *(uint32_t*)memptr228_local_unwind14 = (ld235_local_unwind16 + 3);
        goto L_bb_26;
L_bb_18_local_unwind:
        memptr242_local_unwind17 = (void*)arg1;
        ld243_local_unwind18 = *((uint32_t volatile*)(memptr242_local_unwind17));
        *(uint32_t*)memptr242_local_unwind17 = (ld243_local_unwind18 + 1);
        goto L_bb_26;
L_bb_15_normal:
        ld220_normal19 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld220_normal19 == 0)) {
            goto L_bb_26;
        } else {
            goto L_bb_16_normal;
        }
L_bb_16_normal:
        memptr228_normal20 = (void*)arg0;
        ld229_normal21 = *((uint32_t volatile*)(memptr228_normal20));
        if (((unsigned)ld229_normal21 == 6)) {
            goto L_bb_17_normal;
        } else {
            goto L_bb_18_normal;
        }
L_bb_17_normal:
        ld235_normal22 = *((uint32_t volatile*)(memptr228_normal20));
        *(uint32_t*)memptr228_normal20 = (ld235_normal22 + 3);
        goto L_bb_26;
L_bb_18_normal:
        ld243_normal23 = *((uint32_t volatile*)(memptr1486));
        *(uint32_t*)memptr1486 = (ld243_normal23 + 1);
        goto L_bb_26;
    } __except ((int32_t)sub_404840_seh_filter_4213045((void *)GetExceptionInformation(), &arg0_filter31, &frame0)) {
        goto L_bb_25;
    }
L_bb_25:
    memptr28524 = (void*)arg1;
    *(uint32_t *)memptr28524 += 1;
    goto L_bb_26;
L_bb_26:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404990, 0x404ADC) */
void sub_404990(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1494;
    uint32_t ld168_normal5;
    uint32_t ld175_normal6;
    uint32_t ld180_normal7;
    uint32_t ld201_normal8;
    uint32_t ld221_local_unwind9;
    uint32_t ld230_local_unwind10;
    uint32_t ld236_local_unwind11;
    uint32_t ld248_local_unwind13;
    uint32_t ld221_normal14;
    uint32_t ld230_normal15;
    uint32_t ld236_normal16;
    uint32_t ld248_normal18;
    uint32_t ld28519;
    uint32_t ld23020;
    uint32_t ld23621;
    uint32_t ld24823;
    uint32_t ld17524;
    uint32_t ld18025;
    uint32_t ld20126;
    uint32_t arg0_filter27;
    _Alignas(16) struct {
        uint8_t gap0[24];
        uint32_t var_m28;
        uint32_t var_m24;
        uint8_t gap20[112];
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
                ld1494 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1494 + 1);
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
                    ld17524 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld17524 != 4)) {
                        goto seh_cleanup33;
                    } else {
                        goto seh_cleanup34;
                    }
seh_cleanup33:
                    ld20126 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld20126 + 1);
                    goto seh_cleanup31;
seh_cleanup34:
                    ld18025 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld18025 + 4);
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
            ld168_normal5 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)ld168_normal5 == 0)) {
                neverd_seh_normal = 1;
                goto L_bb_14;
            } else {
                goto L_bb_7_normal;
            }
L_bb_7_normal:
            ld175_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld175_normal6 != 4)) {
                goto L_bb_11_normal;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld180_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld180_normal7 + 4);
            neverd_seh_normal = 1;
            goto L_bb_15_local_unwind;
L_bb_11_normal:
            ld201_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld201_normal8 + 1);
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
                ld23020 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld23020 != 8)) {
                    goto seh_cleanup42;
                } else {
                    goto seh_cleanup43;
                }
seh_cleanup42:
                ld24823 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld24823 + 1);
                goto seh_cleanup40;
seh_cleanup43:
                ld23621 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld23621 + 4);
                sub_404640();
                goto seh_cleanup44;
seh_cleanup44:
                goto seh_cleanup40;
seh_cleanup_done45:;
            }
        }
L_bb_15_local_unwind:
        ld221_local_unwind9 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld221_local_unwind9 == 0)) {
            goto L_bb_27;
        } else {
            goto L_bb_16_local_unwind;
        }
L_bb_16_local_unwind:
        ld230_local_unwind10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld230_local_unwind10 != 8)) {
            goto L_bb_18_local_unwind;
        } else {
            goto L_bb_17_local_unwind;
        }
L_bb_17_local_unwind:
        ld236_local_unwind11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld236_local_unwind11 + 4);
        sub_404640();
        goto L_bb_27;
L_bb_18_local_unwind:
        ld248_local_unwind13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld248_local_unwind13 + 1);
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
                ld23020 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld23020 != 8)) {
                    goto seh_cleanup52;
                } else {
                    goto seh_cleanup53;
                }
seh_cleanup52:
                ld24823 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld24823 + 1);
                goto seh_cleanup50;
seh_cleanup53:
                ld23621 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld23621 + 4);
                sub_404640();
                goto seh_cleanup54;
seh_cleanup54:
                goto seh_cleanup50;
seh_cleanup_done55:;
            }
        }
L_bb_15_normal:
        ld221_normal14 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld221_normal14 == 0)) {
            goto L_bb_27;
        } else {
            goto L_bb_16_normal;
        }
L_bb_16_normal:
        ld230_normal15 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld230_normal15 != 8)) {
            goto L_bb_18_normal;
        } else {
            goto L_bb_17_normal;
        }
L_bb_17_normal:
        ld236_normal16 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld236_normal16 + 4);
        sub_404640();
        goto L_bb_27;
L_bb_18_normal:
        ld248_normal18 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld248_normal18 + 1);
        goto L_bb_27;
    } __except ((int32_t)sub_404990_seh_filter_4213387((void *)GetExceptionInformation(), &arg0_filter27, &frame0)) {
        goto L_bb_25;
    }
L_bb_25:
    ld28519 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld28519 + 1);
    goto L_bb_27;
L_bb_27:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404AE0, 0x404C1D) */
void sub_404AE0(uint32_t arg0, uint32_t arg1) {
    void* memptr1414;
    uint32_t ld1425;
    uint32_t ld161_normal6;
    void* memptr167_normal7;
    uint32_t ld168_normal8;
    uint32_t ld173_normal9;
    uint32_t ld181_normal10;
    uint32_t ld200_normal11;
    void* memptr208_normal12;
    uint32_t ld209_normal13;
    uint32_t ld215_normal14;
    uint32_t add216_normal15;
    uint32_t ld223_normal16;
    uint32_t add224_normal17;
    void* memptr26518;
    void* memptr20819;
    uint32_t ld20920;
    void* memptr22221;
    void* memptr16722;
    uint32_t ld16823;
    void* memptr18024;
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
                memptr1414 = (void*)arg1;
                ld1425 = *((uint32_t volatile*)(memptr1414));
                *(uint32_t*)memptr1414 = (ld1425 + 1);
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
                    memptr16722 = (void*)arg0;
                    ld16823 = *(uint32_t *)memptr16722;
                    if (((unsigned)ld16823 == 5)) {
                        goto seh_cleanup30;
                    } else {
                        goto seh_cleanup31;
                    }
seh_cleanup30:
                    *(uint32_t *)memptr16722 = (ld16823 + 5);
                    goto seh_cleanup28;
seh_cleanup31:
                    memptr18024 = (void*)arg1;
                    *(uint32_t *)memptr18024 += 1;
                    goto seh_cleanup28;
seh_cleanup_done32:;
                }
            }
L_bb_6_normal:
            neverd_seh_normal = 0;
            ld161_normal6 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)ld161_normal6 == 0)) {
                goto L_bb_5_finally_after;
            } else {
                goto L_bb_7_normal;
            }
L_bb_7_normal:
            memptr167_normal7 = (void*)arg0;
            ld168_normal8 = *((uint32_t volatile*)(memptr167_normal7));
            if (((unsigned)ld168_normal8 == 5)) {
                goto L_bb_8_normal;
            } else {
                goto L_bb_9_normal;
            }
L_bb_8_normal:
            ld173_normal9 = *((uint32_t volatile*)(memptr167_normal7));
            *(uint32_t*)memptr167_normal7 = (ld173_normal9 + 5);
            goto L_bb_5_finally_after;
L_bb_9_normal:
            ld181_normal10 = *((uint32_t volatile*)(memptr1414));
            *(uint32_t*)memptr1414 = (ld181_normal10 + 1);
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
                memptr20819 = (void*)arg0;
                ld20920 = *(uint32_t *)memptr20819;
                if (((unsigned)ld20920 == 10)) {
                    goto seh_cleanup38;
                } else {
                    goto seh_cleanup39;
                }
seh_cleanup38:
                *(uint32_t *)memptr20819 = 0xF;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_25;
                #endif
seh_cleanup39:
                memptr22221 = (void*)arg1;
                *(uint32_t *)memptr22221 += 1;
                goto seh_cleanup36;
seh_cleanup_done40:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_13_normal:
        ld200_normal11 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld200_normal11 == 0)) {
            goto L_bb_25;
        } else {
            goto L_bb_14_normal;
        }
L_bb_14_normal:
        memptr208_normal12 = (void*)arg0;
        ld209_normal13 = *((uint32_t volatile*)(memptr208_normal12));
        if (((unsigned)ld209_normal13 == 10)) {
            goto L_bb_15_normal;
        } else {
            goto L_bb_17_normal;
        }
L_bb_15_normal:
        ld215_normal14 = *((uint32_t volatile*)(memptr208_normal12));
        add216_normal15 = ld215_normal14 + 5;
        *(uint32_t*)memptr208_normal12 = add216_normal15;
        goto L_bb_25;
L_bb_17_normal:
        ld223_normal16 = *((uint32_t volatile*)(memptr1414));
        add224_normal17 = ld223_normal16 + 1;
        *(uint32_t*)memptr1414 = add224_normal17;
        goto L_bb_25;
    } __except ((int32_t)sub_404AE0_seh_filter_4213707((void *)GetExceptionInformation(), &arg0_filter25, &frame0)) {
        goto L_bb_24;
    }
L_bb_24:
    memptr26518 = (void*)arg1;
    *(uint32_t *)memptr26518 += 1;
    goto L_bb_25;
L_bb_25:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404C20, 0x404D61) */
void sub_404C20(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1424;
    uint32_t ld161_normal5;
    uint32_t ld168_normal6;
    uint32_t ld173_normal7;
    uint32_t ld181_normal8;
    uint32_t ld201_normal9;
    uint32_t ld210_normal10;
    uint32_t ld216_normal11;
    uint32_t ld228_normal13;
    uint32_t add229_normal14;
    uint32_t ld26515;
    uint32_t ld21016;
    uint32_t ld21617;
    uint32_t ld22819;
    uint32_t ld16820;
    uint32_t ld17321;
    uint32_t ld18122;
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
                ld1424 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1424 + 1);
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
                    ld16820 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    if (((unsigned)ld16820 != 6)) {
                        goto seh_cleanup29;
                    } else {
                        goto seh_cleanup30;
                    }
seh_cleanup29:
                    ld18122 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld18122 + 1);
                    goto seh_cleanup27;
seh_cleanup30:
                    ld17321 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld17321 + 6);
                    goto seh_cleanup27;
seh_cleanup_done31:;
                }
            }
L_bb_6_normal:
            neverd_seh_normal = 0;
            ld161_normal5 = *((uint32_t volatile*)(&frame0.var_m24));
            if (((unsigned)ld161_normal5 == 0)) {
                goto L_bb_12;
            } else {
                goto L_bb_7_normal;
            }
L_bb_7_normal:
            ld168_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            if (((unsigned)ld168_normal6 != 6)) {
                goto L_bb_9_normal;
            } else {
                goto L_bb_8_normal;
            }
L_bb_8_normal:
            ld173_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld173_normal7 + 6);
            goto L_bb_12;
L_bb_9_normal:
            ld181_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld181_normal8 + 1);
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
                ld21016 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld21016 != 0xC)) {
                    goto seh_cleanup38;
                } else {
                    goto seh_cleanup39;
                }
seh_cleanup38:
                ld22819 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld22819 + 1);
                goto seh_cleanup36;
seh_cleanup39:
                ld21617 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld21617 + 6);
                sub_404640();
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
        ld201_normal9 = *((uint32_t volatile*)(&frame0.var_m28));
        if (((unsigned)ld201_normal9 == 0)) {
            goto L_bb_26;
        } else {
            goto L_bb_14_normal;
        }
L_bb_14_normal:
        ld210_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld210_normal10 != 0xC)) {
            goto L_bb_17_normal;
        } else {
            goto L_bb_15_normal;
        }
L_bb_15_normal:
        ld216_normal11 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld216_normal11 + 6);
        sub_404640();
        goto L_bb_26;
L_bb_17_normal:
        ld228_normal13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        add229_normal14 = ld228_normal13 + 1;
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = add229_normal14;
        goto L_bb_26;
    } __except ((int32_t)sub_404C20_seh_filter_4214032((void *)GetExceptionInformation(), &arg0_filter23, &frame0)) {
        goto L_bb_24;
    }
L_bb_24:
    ld26515 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld26515 + 1);
    goto L_bb_26;
L_bb_26:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404D70, 0x404F0A) */
void sub_404D70(uint32_t arg0, uint32_t arg1) {
    void* memptr1694;
    uint32_t ld1705;
    uint32_t ld189_normal6;
    void* memptr195_normal7;
    uint32_t ld196_normal8;
    uint32_t ld201_normal9;
    uint32_t ld209_normal10;
    void* memptr25311;
    uint32_t ld25412;
    uint32_t ld278_normal13;
    void* memptr286_normal14;
    uint32_t ld287_normal15;
    uint32_t ld293_normal16;
    void* memptr300_normal17;
    uint32_t ld301_normal18;
    void* memptr34319;
    void* memptr28620;
    uint32_t ld28721;
    void* memptr30022;
    void* memptr19523;
    uint32_t ld19624;
    void* memptr20825;
    uint32_t arg0_filter39626;
    uint32_t arg0_filter27;
    _Alignas(16) struct {
        uint8_t gap0[20];
        uint32_t var_m2C;
        uint32_t var_m28;
        uint8_t gap1C[116];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter39626 = arg0;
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
                    memptr1694 = (void*)arg1;
                    ld1705 = *((uint32_t volatile*)(memptr1694));
                    *(uint32_t*)memptr1694 = (ld1705 + 1);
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
                        memptr19523 = (void*)arg0;
                        ld19624 = *(uint32_t *)memptr19523;
                        if (((unsigned)ld19624 == 7)) {
                            goto seh_cleanup32;
                        } else {
                            goto seh_cleanup33;
                        }
seh_cleanup32:
                        *(uint32_t *)memptr19523 = (ld19624 + 7);
                        memptr20825 = (void*)arg1;
                        *(uint32_t *)memptr20825 += 1;
                        goto seh_cleanup30;
seh_cleanup33:
                        *(uint32_t *)memptr19523 = (ld19624 + 10);
                        goto seh_cleanup30;
seh_cleanup_done34:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld189_normal6 = *((uint32_t volatile*)(&frame0.var_m28));
                if (((unsigned)ld189_normal6 == 0)) {
                    goto L_bb_18;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                memptr195_normal7 = (void*)arg0;
                ld196_normal8 = *((uint32_t volatile*)(memptr195_normal7));
                ld201_normal9 = *((uint32_t volatile*)(memptr195_normal7));
                if (((unsigned)ld196_normal8 == 7)) {
                    goto L_bb_9_normal;
                } else {
                    goto L_bb_10_normal;
                }
L_bb_9_normal:
                *(uint32_t*)memptr195_normal7 = (ld201_normal9 + 7);
                ld209_normal10 = *((uint32_t volatile*)(memptr1694));
                *(uint32_t*)memptr1694 = (ld209_normal10 + 1);
                goto L_bb_18;
L_bb_10_normal:
                *(uint32_t*)memptr195_normal7 = (ld201_normal9 + 10);
                goto L_bb_18;
            } __except ((int32_t)sub_404D70_seh_filter_4214307((void *)GetExceptionInformation(), &arg0_filter27, &frame0)) {
                goto L_bb_17;
            }
L_bb_17:
            memptr25311 = (void*)arg1;
            ld25412 = *((uint32_t volatile*)(memptr25311));
            *(uint32_t*)memptr25311 = (ld25412 + 1);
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
                memptr28620 = (void*)arg0;
                ld28721 = *(uint32_t *)memptr28620;
                if (((unsigned)ld28721 == 0x1C)) {
                    goto seh_cleanup40;
                } else {
                    goto seh_cleanup41;
                }
seh_cleanup40:
                *(uint32_t *)memptr28620 = (ld28721 + 7);
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_32;
                #endif
seh_cleanup41:
                memptr30022 = (void*)arg1;
                *(uint32_t *)memptr30022 += 1;
                goto seh_cleanup38;
seh_cleanup_done42:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_20_normal:
        ld278_normal13 = *((uint32_t volatile*)(&frame0.var_m2C));
        if (((unsigned)ld278_normal13 == 0)) {
            goto L_bb_32;
        } else {
            goto L_bb_21_normal;
        }
L_bb_21_normal:
        memptr286_normal14 = (void*)arg0;
        ld287_normal15 = *((uint32_t volatile*)(memptr286_normal14));
        if (((unsigned)ld287_normal15 == 0x1C)) {
            goto L_bb_22_normal;
        } else {
            goto L_bb_24_normal;
        }
L_bb_22_normal:
        ld293_normal16 = *((uint32_t volatile*)(memptr286_normal14));
        *(uint32_t*)memptr286_normal14 = (ld293_normal16 + 7);
        goto L_bb_32;
L_bb_24_normal:
        memptr300_normal17 = (void*)arg1;
        ld301_normal18 = *((uint32_t volatile*)(memptr300_normal17));
        *(uint32_t*)memptr300_normal17 = (ld301_normal18 + 1);
        goto L_bb_32;
    } __except ((int32_t)sub_404D70_seh_filter_4214456((void *)GetExceptionInformation(), &arg0_filter39626, &frame0)) {
        goto L_bb_31;
    }
L_bb_31:
    memptr34319 = (void*)arg1;
    *(uint32_t *)memptr34319 += 1;
    goto L_bb_32;
L_bb_32:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404F10, 0x4050AE) */
void sub_404F10(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1704;
    uint32_t ld189_normal5;
    uint32_t ld196_normal6;
    uint32_t ld201_normal7;
    uint32_t ld209_normal8;
    uint32_t ld217_normal9;
    uint32_t ld25410;
    uint32_t ld279_normal11;
    uint32_t ld288_normal12;
    uint32_t ld294_normal13;
    uint32_t ld306_normal15;
    uint32_t ld34316;
    uint32_t ld28817;
    uint32_t ld29418;
    uint32_t ld30620;
    uint32_t ld19621;
    uint32_t ld20122;
    uint32_t ld20923;
    uint32_t ld21724;
    uint32_t arg0_filter39225;
    uint32_t arg0_filter26;
    _Alignas(16) struct {
        uint8_t gap0[20];
        uint32_t var_m2C;
        uint32_t var_m28;
        uint8_t gap1C[116];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter39225 = arg0;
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
                    ld1704 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1704 + 1);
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
                        ld19621 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld19621 != 8)) {
                            goto seh_cleanup32;
                        } else {
                            goto seh_cleanup33;
                        }
seh_cleanup32:
                        ld21724 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld21724 + 10);
                        goto seh_cleanup30;
seh_cleanup33:
                        ld20122 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld20122 + 8);
                        ld20923 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld20923 + 1);
                        goto seh_cleanup30;
seh_cleanup_done34:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld189_normal5 = *((uint32_t volatile*)(&frame0.var_m28));
                if (((unsigned)ld189_normal5 == 0)) {
                    goto L_bb_19;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld196_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld196_normal6 != 8)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                ld201_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld201_normal7 + 8);
                ld209_normal8 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld209_normal8 + 1);
                goto L_bb_19;
L_bb_10_normal:
                ld217_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld217_normal9 + 10);
                goto L_bb_19;
            } __except ((int32_t)sub_404F10_seh_filter_4214723((void *)GetExceptionInformation(), &arg0_filter26, &frame0)) {
                goto L_bb_17;
            }
L_bb_17:
            ld25410 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld25410 + 1);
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
                ld28817 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld28817 != 0x20)) {
                    goto seh_cleanup41;
                } else {
                    goto seh_cleanup42;
                }
seh_cleanup41:
                ld30620 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld30620 + 1);
                goto seh_cleanup39;
seh_cleanup42:
                ld29418 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld29418 + 8);
                sub_404640();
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
        ld279_normal11 = *((uint32_t volatile*)(&frame0.var_m2C));
        if (((unsigned)ld279_normal11 == 0)) {
            goto L_bb_33;
        } else {
            goto L_bb_21_normal;
        }
L_bb_21_normal:
        ld288_normal12 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld288_normal12 != 0x20)) {
            goto L_bb_24_normal;
        } else {
            goto L_bb_22_normal;
        }
L_bb_22_normal:
        ld294_normal13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld294_normal13 + 8);
        sub_404640();
        goto L_bb_33;
L_bb_24_normal:
        ld306_normal15 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld306_normal15 + 1);
        goto L_bb_33;
    } __except ((int32_t)sub_404F10_seh_filter_4214877((void *)GetExceptionInformation(), &arg0_filter39225, &frame0)) {
        goto L_bb_31;
    }
L_bb_31:
    ld34316 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld34316 + 1);
    goto L_bb_33;
L_bb_33:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4050B0, 0x40524A) */
void sub_4050B0(uint32_t arg0, uint32_t arg1) {
    void* memptr1704;
    uint32_t ld1715;
    uint32_t ld190_normal6;
    void* memptr196_normal7;
    uint32_t ld197_normal8;
    uint32_t ld202_normal9;
    uint32_t ld210_normal10;
    void* memptr26011;
    uint32_t ld26112;
    uint32_t ld285_normal13;
    void* memptr293_normal14;
    uint32_t ld294_normal15;
    uint32_t ld300_normal16;
    void* memptr307_normal17;
    uint32_t ld308_normal18;
    void* memptr34419;
    void* memptr29320;
    uint32_t ld29421;
    void* memptr30722;
    void* memptr19623;
    uint32_t ld19724;
    void* memptr20925;
    uint32_t arg0_filter39726;
    uint32_t arg0_filter27;
    _Alignas(16) struct {
        uint8_t gap0[20];
        uint32_t var_m2C;
        uint32_t var_m28;
        uint8_t gap1C[116];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter39726 = arg0;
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
                    memptr1704 = (void*)arg1;
                    ld1715 = *((uint32_t volatile*)(memptr1704));
                    *(uint32_t*)memptr1704 = (ld1715 + 1);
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
                        memptr19623 = (void*)arg0;
                        ld19724 = *(uint32_t *)memptr19623;
                        if (((unsigned)ld19724 == 9)) {
                            goto seh_cleanup32;
                        } else {
                            goto seh_cleanup33;
                        }
seh_cleanup32:
                        *(uint32_t *)memptr19623 = (ld19724 + 9);
                        memptr20925 = (void*)arg1;
                        *(uint32_t *)memptr20925 += 1;
                        goto seh_cleanup30;
seh_cleanup33:
                        *(uint32_t *)memptr19623 = (ld19724 + 10);
                        goto seh_cleanup30;
seh_cleanup_done34:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld190_normal6 = *((uint32_t volatile*)(&frame0.var_m28));
                if (((unsigned)ld190_normal6 == 0)) {
                    goto L_bb_18;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                memptr196_normal7 = (void*)arg0;
                ld197_normal8 = *((uint32_t volatile*)(memptr196_normal7));
                ld202_normal9 = *((uint32_t volatile*)(memptr196_normal7));
                if (((unsigned)ld197_normal8 == 9)) {
                    goto L_bb_9_normal;
                } else {
                    goto L_bb_10_normal;
                }
L_bb_9_normal:
                *(uint32_t*)memptr196_normal7 = (ld202_normal9 + 9);
                ld210_normal10 = *((uint32_t volatile*)(memptr1704));
                *(uint32_t*)memptr1704 = (ld210_normal10 + 1);
                goto L_bb_18;
L_bb_10_normal:
                *(uint32_t*)memptr196_normal7 = (ld202_normal9 + 10);
                goto L_bb_18;
            } __except ((int32_t)sub_4050B0_seh_filter_4215139((void *)GetExceptionInformation(), &arg0_filter27, &frame0)) {
                goto L_bb_17;
            }
L_bb_17:
            memptr26011 = (void*)arg1;
            ld26112 = *((uint32_t volatile*)(memptr26011));
            *(uint32_t*)memptr26011 = (ld26112 + 1);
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
                memptr29320 = (void*)arg0;
                ld29421 = *(uint32_t *)memptr29320;
                if (((unsigned)ld29421 == 0x24)) {
                    goto seh_cleanup40;
                } else {
                    goto seh_cleanup41;
                }
seh_cleanup40:
                *(uint32_t *)memptr29320 = 0x2D;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_bb_32;
                #endif
seh_cleanup41:
                memptr30722 = (void*)arg1;
                *(uint32_t *)memptr30722 += 1;
                goto seh_cleanup38;
seh_cleanup_done42:;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_bb_20_normal:
        ld285_normal13 = *((uint32_t volatile*)(&frame0.var_m2C));
        if (((unsigned)ld285_normal13 == 0)) {
            goto L_bb_32;
        } else {
            goto L_bb_21_normal;
        }
L_bb_21_normal:
        memptr293_normal14 = (void*)arg0;
        ld294_normal15 = *((uint32_t volatile*)(memptr293_normal14));
        if (((unsigned)ld294_normal15 == 0x24)) {
            goto L_bb_22_normal;
        } else {
            goto L_bb_24_normal;
        }
L_bb_22_normal:
        ld300_normal16 = *((uint32_t volatile*)(memptr293_normal14));
        *(uint32_t*)memptr293_normal14 = (ld300_normal16 + 9);
        goto L_bb_32;
L_bb_24_normal:
        memptr307_normal17 = (void*)arg1;
        ld308_normal18 = *((uint32_t volatile*)(memptr307_normal17));
        *(uint32_t*)memptr307_normal17 = (ld308_normal18 + 1);
        goto L_bb_32;
    } __except ((int32_t)sub_4050B0_seh_filter_4215289((void *)GetExceptionInformation(), &arg0_filter39726, &frame0)) {
        goto L_bb_31;
    }
L_bb_31:
    memptr34419 = (void*)arg1;
    *(uint32_t *)memptr34419 += 1;
    goto L_bb_32;
L_bb_32:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405250, 0x4053EE) */
void sub_405250(uint32_t arg0, uint32_t arg1) {
    uint32_t ld1724;
    uint32_t ld192_normal5;
    uint32_t ld199_normal6;
    uint32_t ld204_normal7;
    uint32_t ld216_normal9;
    uint32_t ld224_normal10;
    uint32_t ld26111;
    uint32_t ld285_normal12;
    uint32_t ld294_normal13;
    uint32_t ld300_normal14;
    uint32_t ld308_normal15;
    uint32_t ld34516;
    uint32_t ld29417;
    uint32_t ld30018;
    uint32_t ld30819;
    uint32_t ld19920;
    uint32_t ld20421;
    uint32_t ld21623;
    uint32_t ld22424;
    uint32_t arg0_filter39525;
    uint32_t arg0_filter26;
    _Alignas(16) struct {
        uint8_t gap0[20];
        uint32_t var_m2C;
        uint32_t var_m28;
        uint8_t gap1C[116];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    arg0_filter39525 = arg0;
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
                    ld1724 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                    *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld1724 + 1);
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
                        ld19920 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        if (((unsigned)ld19920 != 10)) {
                            goto seh_cleanup32;
                        } else {
                            goto seh_cleanup33;
                        }
seh_cleanup32:
                        ld22424 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld22424 + 10);
                        goto seh_cleanup30;
seh_cleanup33:
                        ld20421 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld20421 + 10);
                        sub_404640();
                        goto seh_cleanup34;
seh_cleanup34:
                        ld21623 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                        *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld21623 + 1);
                        goto seh_cleanup30;
seh_cleanup_done35:;
                    }
                }
L_bb_7_normal:
                neverd_seh_normal = 0;
                ld192_normal5 = *((uint32_t volatile*)(&frame0.var_m28));
                if (((unsigned)ld192_normal5 == 0)) {
                    goto L_bb_19;
                } else {
                    goto L_bb_8_normal;
                }
L_bb_8_normal:
                ld199_normal6 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                if (((unsigned)ld199_normal6 != 10)) {
                    goto L_bb_10_normal;
                } else {
                    goto L_bb_9_normal;
                }
L_bb_9_normal:
                ld204_normal7 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld204_normal7 + 10);
                sub_404640();
                goto L_bb_9_normal_seh_cont;
L_bb_9_normal_seh_cont:
                ld216_normal9 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld216_normal9 + 1);
                goto L_bb_19;
L_bb_10_normal:
                ld224_normal10 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld224_normal10 + 10);
                goto L_bb_19;
            } __except ((int32_t)sub_405250_seh_filter_4215560((void *)GetExceptionInformation(), &arg0_filter26, &frame0)) {
                goto L_bb_17;
            }
L_bb_17:
            ld26111 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld26111 + 1);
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
                ld29417 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                if (((unsigned)ld29417 != 0x28)) {
                    goto seh_cleanup42;
                } else {
                    goto seh_cleanup43;
                }
seh_cleanup42:
                ld30819 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld30819 + 1);
                goto seh_cleanup40;
seh_cleanup43:
                ld30018 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0)));
                *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg0))) = (ld30018 + 10);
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
        ld285_normal12 = *((uint32_t volatile*)(&frame0.var_m2C));
        if (((unsigned)ld285_normal12 == 0)) {
            goto L_bb_33;
        } else {
            goto L_bb_21_normal;
        }
L_bb_21_normal:
        ld294_normal13 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        if (((unsigned)ld294_normal13 != 0x28)) {
            goto L_bb_24_normal;
        } else {
            goto L_bb_22_normal;
        }
L_bb_22_normal:
        ld300_normal14 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg0))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg0)) = (ld300_normal14 + 10);
        goto L_bb_33;
L_bb_24_normal:
        ld308_normal15 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
        *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld308_normal15 + 1);
        goto L_bb_33;
    } __except ((int32_t)sub_405250_seh_filter_4215709((void *)GetExceptionInformation(), &arg0_filter39525, &frame0)) {
        goto L_bb_31;
    }
L_bb_31:
    ld34516 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld34516 + 1);
    goto L_bb_33;
L_bb_33:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4053F0, 0x4058D4) */
uint32_t sub_4053F0() {
    uint32_t call0;
    uint32_t ld4441;
    uint32_t call4693;
    uint32_t ld4814;
    uint32_t call5015;
    uint32_t call5086;
    uint32_t call5167;
    uint32_t ld5318;
    uint32_t call55810;
    uint32_t ld57011;
    uint32_t call59212;
    uint32_t call59913;
    uint32_t call60714;
    uint32_t ld62215;
    uint32_t call64917;
    uint32_t ld66118;
    uint32_t call68319;
    uint32_t call69020;
    uint32_t call69821;
    uint32_t ld71322;
    uint32_t call74024;
    uint32_t ld75225;
    uint32_t call77426;
    uint32_t call78127;
    uint32_t call78928;
    uint32_t ld80429;
    uint32_t call83131;
    uint32_t ld84332;
    uint32_t call86533;
    uint32_t call87234;
    uint32_t call88035;
    uint32_t ld89536;
    uint32_t call92238;
    uint32_t ld93439;
    uint32_t call95640;
    uint32_t call96341;
    uint32_t call97142;
    uint32_t ld98643;
    uint32_t call101345;
    uint32_t ld102546;
    uint32_t call104747;
    uint32_t call105448;
    uint32_t call106249;
    uint32_t ld107750;
    uint32_t call110452;
    uint32_t ld111653;
    uint32_t call113854;
    uint32_t call114555;
    uint32_t call115356;
    uint32_t ld116857;
    uint32_t call119559;
    uint32_t ld120760;
    uint32_t call122961;
    uint32_t call123662;
    uint32_t call124463;
    uint32_t ld125964;
    uint32_t call128666;
    uint32_t ld129867;
    uint32_t call132068;
    uint32_t call132769;
    uint32_t EAX_90_070;
    _Alignas(16) struct {
        uint8_t gap0[8];
        uint32_t var_m38;
        uint32_t var_m34;
        uint8_t gap10[12];
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[108];
    } frame0;

L_frame_setup:
    frame0.var_m24 = 0;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD14U);
    call0 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD14U), 0);
    frame0.var_m20 = 0;
    goto L_bb_2;
L_bb_2:
    __try {
        ld4441 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m34 = ld4441;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404660((uint32_t)(uintptr_t)(&frame0.var_m20), ld4441);
        goto L_bb_5;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_4;
    }
L_bb_4:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD24U);
    call4693 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD24U), 0);
    goto L_bb_5;
L_bb_5:
    ld4814 = frame0.var_m20;
    if (((unsigned)ld4814 == 2)) {
        goto L_bb_7;
    } else {
        goto L_bb_6;
    }
L_bb_6:
    frame0.var_m34 = ld4814;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD3CU);
    call5015 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD3CU), ld4814);
    goto L_bb_8;
L_bb_7:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD50U);
    call5086 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD50U), 0);
    goto L_bb_8;
L_bb_8:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD5CU);
    call5167 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD5CU), 0);
    frame0.var_m20 = 0;
    goto L_bb_9;
L_bb_9:
    __try {
        ld5318 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m34 = ld5318;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404750((uint32_t)(uintptr_t)(&frame0.var_m20), ld5318);
        goto L_bb_12;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_11;
    }
L_bb_11:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD6CU);
    call55810 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD6CU), 0);
    goto L_bb_12;
L_bb_12:
    ld57011 = frame0.var_m20;
    if (((unsigned)ld57011 == 2)) {
        goto L_bb_14;
    } else {
        goto L_bb_13;
    }
L_bb_13:
    frame0.var_m34 = ld57011;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD84U);
    call59212 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD84U), ld57011);
    goto L_bb_15;
L_bb_14:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD98U);
    call59913 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBD98U), 0);
    goto L_bb_15;
L_bb_15:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDA4U);
    call60714 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDA4U), 0);
    frame0.var_m20 = 0;
    goto L_bb_16;
L_bb_16:
    __try {
        ld62215 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m34 = ld62215;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404840((uint32_t)(uintptr_t)(&frame0.var_m20), ld62215);
        goto L_bb_19;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_18;
    }
L_bb_18:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDB4U);
    call64917 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDB4U), 0);
    goto L_bb_19;
L_bb_19:
    ld66118 = frame0.var_m20;
    if (((unsigned)ld66118 == 9)) {
        goto L_bb_21;
    } else {
        goto L_bb_20;
    }
L_bb_20:
    frame0.var_m34 = ld66118;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDCCU);
    call68319 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDCCU), ld66118);
    goto L_bb_22;
L_bb_21:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDE0U);
    call69020 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDE0U), 0);
    goto L_bb_22;
L_bb_22:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDECU);
    call69821 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDECU), 0);
    frame0.var_m20 = 0;
    goto L_bb_23;
L_bb_23:
    __try {
        ld71322 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m34 = ld71322;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404990((uint32_t)(uintptr_t)(&frame0.var_m20), ld71322);
        goto L_bb_26;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_25;
    }
L_bb_25:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDFCU);
    call74024 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBDFCU), 0);
    goto L_bb_26;
L_bb_26:
    ld75225 = frame0.var_m20;
    if (((unsigned)ld75225 == 0xC)) {
        goto L_bb_28;
    } else {
        goto L_bb_27;
    }
L_bb_27:
    frame0.var_m34 = ld75225;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE14U);
    call77426 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE14U), ld75225);
    goto L_bb_29;
L_bb_28:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE28U);
    call78127 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE28U), 0);
    goto L_bb_29;
L_bb_29:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE34U);
    call78928 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE34U), 0);
    frame0.var_m20 = 0;
    goto L_bb_30;
L_bb_30:
    __try {
        ld80429 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m34 = ld80429;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404AE0((uint32_t)(uintptr_t)(&frame0.var_m20), ld80429);
        goto L_bb_33;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_32;
    }
L_bb_32:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE44U);
    call83131 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE44U), 0);
    goto L_bb_33;
L_bb_33:
    ld84332 = frame0.var_m20;
    if (((unsigned)ld84332 == 0xF)) {
        goto L_bb_35;
    } else {
        goto L_bb_34;
    }
L_bb_34:
    frame0.var_m34 = ld84332;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE5CU);
    call86533 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE5CU), ld84332);
    goto L_bb_36;
L_bb_35:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE70U);
    call87234 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE70U), 0);
    goto L_bb_36;
L_bb_36:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE7CU);
    call88035 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE7CU), 0);
    frame0.var_m20 = 0;
    goto L_bb_37;
L_bb_37:
    __try {
        ld89536 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m34 = ld89536;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404C20((uint32_t)(uintptr_t)(&frame0.var_m20), ld89536);
        goto L_bb_40;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_39;
    }
L_bb_39:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE8CU);
    call92238 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBE8CU), 0);
    goto L_bb_40;
L_bb_40:
    ld93439 = frame0.var_m20;
    if (((unsigned)ld93439 == 0x12)) {
        goto L_bb_42;
    } else {
        goto L_bb_41;
    }
L_bb_41:
    frame0.var_m34 = ld93439;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBEA4U);
    call95640 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBEA4U), ld93439);
    goto L_bb_43;
L_bb_42:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBEB8U);
    call96341 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBEB8U), 0);
    goto L_bb_43;
L_bb_43:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBEC4U);
    call97142 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBEC4U), 0);
    frame0.var_m20 = 0;
    goto L_bb_44;
L_bb_44:
    __try {
        ld98643 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m34 = ld98643;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404D70((uint32_t)(uintptr_t)(&frame0.var_m20), ld98643);
        goto L_bb_47;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_46;
    }
L_bb_46:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBED4U);
    call101345 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBED4U), 0);
    goto L_bb_47;
L_bb_47:
    ld102546 = frame0.var_m20;
    if (((unsigned)ld102546 == 0x23)) {
        goto L_bb_49;
    } else {
        goto L_bb_48;
    }
L_bb_48:
    frame0.var_m34 = ld102546;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBEECU);
    call104747 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBEECU), ld102546);
    goto L_bb_50;
L_bb_49:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF00U);
    call105448 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF00U), 0);
    goto L_bb_50;
L_bb_50:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF0CU);
    call106249 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF0CU), 0);
    frame0.var_m20 = 0;
    goto L_bb_51;
L_bb_51:
    __try {
        ld107750 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m34 = ld107750;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_404F10((uint32_t)(uintptr_t)(&frame0.var_m20), ld107750);
        goto L_bb_54;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_53;
    }
L_bb_53:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF1CU);
    call110452 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF1CU), 0);
    goto L_bb_54;
L_bb_54:
    ld111653 = frame0.var_m20;
    if (((unsigned)ld111653 == 0x28)) {
        goto L_bb_56;
    } else {
        goto L_bb_55;
    }
L_bb_55:
    frame0.var_m34 = ld111653;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF34U);
    call113854 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF34U), ld111653);
    goto L_bb_57;
L_bb_56:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF48U);
    call114555 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF48U), 0);
    goto L_bb_57;
L_bb_57:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF54U);
    call115356 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF54U), 0);
    frame0.var_m20 = 0;
    goto L_bb_58;
L_bb_58:
    __try {
        ld116857 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m34 = ld116857;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_4050B0((uint32_t)(uintptr_t)(&frame0.var_m20), ld116857);
        goto L_bb_61;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_60;
    }
L_bb_60:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF64U);
    call119559 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF64U), 0);
    goto L_bb_61;
L_bb_61:
    ld120760 = frame0.var_m20;
    if (((unsigned)ld120760 == 0x2D)) {
        goto L_bb_63;
    } else {
        goto L_bb_62;
    }
L_bb_62:
    frame0.var_m34 = ld120760;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF7CU);
    call122961 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF7CU), ld120760);
    goto L_bb_64;
L_bb_63:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF90U);
    call123662 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF90U), 0);
    goto L_bb_64;
L_bb_64:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF9CU);
    call124463 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBF9CU), 0);
    frame0.var_m20 = 0;
    goto L_bb_65;
L_bb_65:
    __try {
        ld125964 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m34 = ld125964;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_405250((uint32_t)(uintptr_t)(&frame0.var_m20), ld125964);
        goto L_bb_68;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        goto L_bb_67;
    }
L_bb_67:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFACU);
    call128666 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFACU), 0);
    goto L_bb_68;
L_bb_68:
    ld129867 = frame0.var_m20;
    if (((unsigned)ld129867 == 0x32)) {
        goto L_bb_70;
    } else {
        goto L_bb_69;
    }
L_bb_69:
    frame0.var_m34 = ld129867;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFC4U);
    call132068 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFC4U), ld129867);
    EAX_90_070 = call132068;
    goto L_bb_71;
L_bb_70:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFD8U);
    call132769 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFD8U), 0);
    EAX_90_070 = call132769;
    goto L_bb_71;
L_bb_71:
    return EAX_90_070;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4058E0, 0x4059AE) */
void sub_4058E0(uint32_t arg0, uint32_t arg1) {
    uint32_t ld842;
    uint32_t ld102_normal4;
    uint32_t ld1028;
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
                ld842 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
                *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld842 + 1);
                neverd_seh_normal = 1;
                goto L_bb_6_normal;
            } __finally {
                if (!neverd_seh_normal) {
                    frame0.var_m2C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFE4U);
                    sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFE4U), 0);
                    ld1028 = *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1)));
                    *(uint32_t *)((void*)(uint64_t)((uint32_t)(arg1))) = (ld1028 + 1);
                }
            }
L_bb_6_normal:
            neverd_seh_normal = 0;
            frame0.var_m2C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFE4U);
            sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFE4U), 0);
            goto L_bb_6_normal_seh_cont;
L_bb_6_normal_seh_cont:
            ld102_normal4 = *((uint32_t volatile*)((void*)(uint64_t)((uint32_t)(arg1))));
            *(uint32_t*)(void*)(uint64_t)((uint32_t)(arg1)) = (ld102_normal4 + 1);
            neverd_seh_normal = 1;
            goto L_bb_9_normal;
        } __finally {
            if (!neverd_seh_normal) {
                frame0.var_m2C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFF4U);
                sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFF4U), 0);
            }
        }
L_bb_9_normal:
        frame0.var_m2C = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFF4U);
        sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xBFF4U), 0);
        goto L_bb_14;
    } __except ((int32_t)sub_4058E0_seh_filter_4217206((void *)GetExceptionInformation(), &arg0_filter9, &frame0)) {
        goto L_bb_14;
    }
L_bb_14:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4059B0, 0x405A77) */
uint32_t sub_4059B0() {
    uint32_t ld750;
    uint32_t ld791;
    uint32_t ld922;
    uint32_t ld933;
    uint32_t EAX_10_04;
    uint32_t var_m20;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    { uint32_t image_bits5 = 1;
        for (unsigned image_byte6 = 0; image_byte6 < 4; ++image_byte6)
            ((volatile uint8_t*)(unk_400000 + 50596))[image_byte6] = ((const uint8_t*)&image_bits5)[image_byte6];
    }
    goto L_bb_2;
L_bb_2:
    neverd_seh_normal = 0;
    __try {
        ld750 = 0;
        for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
            ((uint8_t*)&ld750)[image_byte7] = ((volatile uint8_t*)(unk_400000 + 50596))[image_byte7];
        if (((unsigned)ld750 == 0)) {
            neverd_seh_normal = 1;
            goto L_bb_14;
        } else {
            goto L_bb_4;
        }
L_bb_4:
        __try {
            ld791 = 0;
            for (unsigned image_byte8 = 0; image_byte8 < 4; ++image_byte8)
                ((uint8_t*)&ld791)[image_byte8] = ((volatile uint8_t*)(unk_400000 + 50596))[image_byte8];
            if (((unsigned)ld791 == 10)) {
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
                        ((volatile uint8_t*)(unk_400000 + 50596))[image_byte19] = ((const uint8_t*)&image_bits18)[image_byte19];
                }
            }
        }
L_bb_12_local_unwind:
        neverd_seh_normal = 0;
        { uint32_t image_bits9 = 0;
            for (unsigned image_byte10 = 0; image_byte10 < 4; ++image_byte10)
                ((volatile uint8_t*)(unk_400000 + 50596))[image_byte10] = ((const uint8_t*)&image_bits9)[image_byte10];
        }
        neverd_seh_normal = 1;
        goto L_bb_15_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits20 = 10;
                for (unsigned image_byte21 = 0; image_byte21 < 4; ++image_byte21)
                    ((volatile uint8_t*)(unk_400000 + 50596))[image_byte21] = ((const uint8_t*)&image_bits20)[image_byte21];
            }
        }
    }
L_bb_15_local_unwind:
    { uint32_t image_bits11 = 10;
        for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
            ((volatile uint8_t*)(unk_400000 + 50596))[image_byte12] = ((const uint8_t*)&image_bits11)[image_byte12];
    }
    ld922 = var_m20;
    EAX_10_04 = ld922;
    goto L_bb_17;
L_bb_7:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld933 = 0;
            for (unsigned image_byte13 = 0; image_byte13 < 4; ++image_byte13)
                ((uint8_t*)&ld933)[image_byte13] = ((volatile uint8_t*)(unk_400000 + 50596))[image_byte13];
            if (((unsigned)ld933 == 1)) {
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
                        ((volatile uint8_t*)(unk_400000 + 50596))[image_byte23] = ((const uint8_t*)&image_bits22)[image_byte23];
                }
            }
        }
L_bb_2_backedge:
        neverd_seh_normal = 0;
        { uint32_t image_bits14 = 0;
            for (unsigned image_byte15 = 0; image_byte15 < 4; ++image_byte15)
                ((volatile uint8_t*)(unk_400000 + 50596))[image_byte15] = ((const uint8_t*)&image_bits14)[image_byte15];
        }
        neverd_seh_normal = 1;
        goto L_bb_2;
    } __finally {
        if (!neverd_seh_normal) {
            { uint32_t image_bits24 = 10;
                for (unsigned image_byte25 = 0; image_byte25 < 4; ++image_byte25)
                    ((volatile uint8_t*)(unk_400000 + 50596))[image_byte25] = ((const uint8_t*)&image_bits24)[image_byte25];
            }
        }
    }
L_bb_14:
    { uint32_t image_bits16 = 10;
        for (unsigned image_byte17 = 0; image_byte17 < 4; ++image_byte17)
            ((volatile uint8_t*)(unk_400000 + 50596))[image_byte17] = ((const uint8_t*)&image_bits16)[image_byte17];
    }
    EAX_10_04 = 0;
    goto L_bb_17;
L_bb_17:
    return EAX_10_04;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405A80, 0x405B10) */
void sub_405A80(uint32_t arg0) {
    uint32_t ld680;
    void* memptr79_normal1;
    void* memptr792;
    uint32_t var_m20;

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
            ld680 = *((uint32_t volatile*)(&var_m20));
            *(volatile uint8_t*)((void*)ld680) = 0;
            neverd_seh_normal = 1;
            goto L_bb_8_normal;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_8_normal;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr792 = (void*)arg0;
            *(uint32_t *)memptr792 += 1;
        }
    }
L_bb_8_normal:
    memptr79_normal1 = (void*)arg0;
    *(uint32_t *)memptr79_normal1 += 1;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405B10, 0x405C03) */
uint32_t sub_405B10() {
    uint32_t ld780;
    uint32_t ld821;
    uint32_t ld952;
    uint32_t ld963;
    uint32_t EAX_14_04;
    uint32_t var_m20;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    { uint32_t image_bits5 = 1;
        for (unsigned image_byte6 = 0; image_byte6 < 4; ++image_byte6)
            ((volatile uint8_t*)(unk_400000 + 50596))[image_byte6] = ((const uint8_t*)&image_bits5)[image_byte6];
    }
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        __try {
            ld780 = 0;
            for (unsigned image_byte7 = 0; image_byte7 < 4; ++image_byte7)
                ((uint8_t*)&ld780)[image_byte7] = ((volatile uint8_t*)(unk_400000 + 50596))[image_byte7];
            if (((unsigned)ld780 == 0)) {
                neverd_seh_normal = 1;
                goto L_bb_18;
            } else {
                goto L_bb_5;
            }
L_bb_5:
            __try {
                ld821 = 0;
                for (unsigned image_byte8 = 0; image_byte8 < 4; ++image_byte8)
                    ((uint8_t*)&ld821)[image_byte8] = ((volatile uint8_t*)(unk_400000 + 50596))[image_byte8];
                if (((unsigned)ld821 == 10)) {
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
                            ((volatile uint8_t*)(unk_400000 + 50596))[image_byte19] = ((const uint8_t*)&image_bits18)[image_byte19];
                    }
                }
            }
L_bb_13_local_unwind:
            neverd_seh_normal = 0;
            { uint32_t image_bits9 = 0;
                for (unsigned image_byte10 = 0; image_byte10 < 4; ++image_byte10)
                    ((volatile uint8_t*)(unk_400000 + 50596))[image_byte10] = ((const uint8_t*)&image_bits9)[image_byte10];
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
                    ((volatile uint8_t*)(unk_400000 + 50596))[image_byte21] = ((const uint8_t*)&image_bits20)[image_byte21];
            }
        }
    }
L_bb_19_local_unwind:
    { uint32_t image_bits11 = 10;
        for (unsigned image_byte12 = 0; image_byte12 < 4; ++image_byte12)
            ((volatile uint8_t*)(unk_400000 + 50596))[image_byte12] = ((const uint8_t*)&image_bits11)[image_byte12];
    }
    ld952 = var_m20;
    EAX_14_04 = ld952;
    goto L_bb_21;
L_bb_8:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                ld963 = 0;
                for (unsigned image_byte13 = 0; image_byte13 < 4; ++image_byte13)
                    ((uint8_t*)&ld963)[image_byte13] = ((volatile uint8_t*)(unk_400000 + 50596))[image_byte13];
                if (((unsigned)ld963 == 1)) {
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
                            ((volatile uint8_t*)(unk_400000 + 50596))[image_byte23] = ((const uint8_t*)&image_bits22)[image_byte23];
                    }
                }
            }
L_bb_3_backedge:
            neverd_seh_normal = 0;
            { uint32_t image_bits14 = 0;
                for (unsigned image_byte15 = 0; image_byte15 < 4; ++image_byte15)
                    ((volatile uint8_t*)(unk_400000 + 50596))[image_byte15] = ((const uint8_t*)&image_bits14)[image_byte15];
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
                    ((volatile uint8_t*)(unk_400000 + 50596))[image_byte25] = ((const uint8_t*)&image_bits24)[image_byte25];
            }
        }
    }
L_bb_18:
    { uint32_t image_bits16 = 10;
        for (unsigned image_byte17 = 0; image_byte17 < 4; ++image_byte17)
            ((volatile uint8_t*)(unk_400000 + 50596))[image_byte17] = ((const uint8_t*)&image_bits16)[image_byte17];
    }
    EAX_14_04 = 0;
    goto L_bb_21;
L_bb_21:
    return EAX_14_04;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405C10, 0x405CE5) */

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
void sub_405C10(uint32_t arg0) {
    uint32_t ld1004;
    uint32_t ld1055;
    uint32_t ld1126;
    void* memptr124_local_unwind7;
    uint32_t ld125_local_unwind8;
    void* memptr155_normal9;
    void* memptr15510;
    void* memptr12411;
    uint32_t var_m24;
    uint32_t var_m20;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    var_m20 = 0;
    goto L_bb_2;
L_bb_2:
    neverd_seh_normal = 0;
    __try {
        __try {
            var_m24 = 1;
            ld1004 = *((uint32_t volatile*)(&var_m20));
            ld1055 = __neverd_seh_load32((uint32_t volatile*)((void*)ld1004));
            ld1126 = *((uint32_t volatile*)(&var_m20));
            *(uint32_t*)(void*)ld1126 = (ld1055 + 1);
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
                memptr12411 = (void*)arg0;
                *(uint32_t *)memptr12411 += 1;
            }
        }
L_bb_8_local_unwind:
        neverd_seh_normal = 0;
        memptr124_local_unwind7 = (void*)arg0;
        ld125_local_unwind8 = __neverd_seh_load32((uint32_t volatile*)(memptr124_local_unwind7));
        *(uint32_t*)memptr124_local_unwind7 = (ld125_local_unwind8 + 1);
        neverd_seh_normal = 1;
        goto L_bb_11_local_unwind;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup14:
            if (((unsigned)var_m24 == 0)) {
                goto seh_cleanup15;
            } else {
                goto seh_cleanup17;
            }
seh_cleanup15:
            goto seh_cleanup16;
seh_cleanup16:
            goto seh_cleanup_done18;
seh_cleanup17:
            memptr15510 = (void*)arg0;
            *(uint32_t *)memptr15510 += 1;
            goto seh_cleanup16;
seh_cleanup_done18:;
        }
    }
L_bb_11_local_unwind:
    if (((unsigned)var_m24 == 0)) {
        goto L_bb_14;
    } else {
        goto L_bb_12_local_unwind;
    }
L_bb_12_local_unwind:
    *(uint32_t *)memptr124_local_unwind7 += 1;
    goto L_bb_14;
L_bb_10:
    neverd_seh_normal = 0;
    __try {
        var_m24 = 0;
        neverd_seh_normal = 1;
        goto L_bb_11_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup20:
            if (((unsigned)var_m24 == 0)) {
                goto seh_cleanup21;
            } else {
                goto seh_cleanup23;
            }
seh_cleanup21:
            goto seh_cleanup22;
seh_cleanup22:
            goto seh_cleanup_done24;
seh_cleanup23:
            memptr15510 = (void*)arg0;
            *(uint32_t *)memptr15510 += 1;
            goto seh_cleanup22;
seh_cleanup_done24:;
        }
    }
L_bb_11_normal:
    if (((unsigned)var_m24 == 0)) {
        goto L_bb_14;
    } else {
        goto L_bb_12_normal;
    }
L_bb_12_normal:
    memptr155_normal9 = (void*)arg0;
    *(uint32_t *)memptr155_normal9 += 1;
    goto L_bb_14;
L_bb_14:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405CF0, 0x405EC5) */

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
uint32_t sub_405CF0(uint32_t arg0) {
    void* memptr1710;
    void* memptr203_normal1;
    void* memptr203_local_unwind3722;
    uint32_t ld1503;
    uint32_t ld1544;
    void* memptr203_local_unwind5;
    uint32_t ld204_local_unwind6;
    uint32_t ld213_local_unwind7;
    uint32_t ld218_local_unwind8;
    uint32_t ld225_local_unwind9;
    uint32_t ld252_local_unwind10;
    uint32_t ld261_local_unwind11;
    uint32_t ld266_local_unwind12;
    uint32_t ld273_local_unwind13;
    uint32_t ld16814;
    uint32_t ld17215;
    uint32_t ld18116;
    uint32_t ld204_local_unwind37317;
    uint32_t ld213_local_unwind38818;
    uint32_t ld218_local_unwind39519;
    uint32_t ld225_local_unwind40520;
    uint32_t ld204_normal21;
    uint32_t ld213_normal22;
    uint32_t ld218_normal23;
    uint32_t ld225_normal24;
    void* memptr23225;
    uint32_t ld23326;
    void* memptr251_normal27;
    uint32_t ld252_normal28;
    uint32_t ld261_normal29;
    uint32_t ld266_normal30;
    uint32_t ld273_normal31;
    void* memptr28032;
    uint32_t ld28133;
    void* memptr29034;
    uint32_t ld29135;
    uint32_t EAX_33_036;
    void* memptr30437;
    void* memptr25138;
    void* memptr26539;
    void* memptr20340;
    void* memptr21741;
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
            ((volatile uint8_t*)(unk_400000 + 50596))[image_byte43] = ((const uint8_t*)&image_bits42)[image_byte43];
    }
    goto L_bb_4_sink_split_preheader;
L_bb_4_sink_split_preheader:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                memptr1710 = (void*)arg0;
                memptr203_normal1 = (void*)arg0;
                memptr203_local_unwind3722 = (void*)arg0;
                neverd_seh_normal = 1;
                goto L_bb_4;
            } __finally {
                if (!neverd_seh_normal) {
                    { uint32_t image_bits57 = 10;
                        for (unsigned image_byte58 = 0; image_byte58 < 4; ++image_byte58)
                            ((volatile uint8_t*)(unk_400000 + 50596))[image_byte58] = ((const uint8_t*)&image_bits57)[image_byte58];
                    }
                    memptr25138 = (void*)arg0;
                    *(uint32_t *)memptr25138 += 1;
                    memptr26539 = (void*)var_m20;
                    *(uint32_t *)memptr26539 += 1;
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_28;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr30437 = (void*)arg0;
            *(uint32_t *)memptr30437 += 1;
        }
    }
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                ld1503 = 0;
                for (unsigned image_byte44 = 0; image_byte44 < 4; ++image_byte44)
                    ((uint8_t*)&ld1503)[image_byte44] = ((volatile uint8_t*)(unk_400000 + 50596))[image_byte44];
                if (((unsigned)ld1503 == 0)) {
                    neverd_seh_normal = 1;
                    goto L_bb_25_normal;
                } else {
                    goto L_bb_7;
                }
L_bb_7:
                __try {
                    __try {
                        ld1544 = 0;
                        for (unsigned image_byte45 = 0; image_byte45 < 4; ++image_byte45)
                            ((uint8_t*)&ld1544)[image_byte45] = ((volatile uint8_t*)(unk_400000 + 50596))[image_byte45];
                        if (((unsigned)ld1544 == 10)) {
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
                                    ((volatile uint8_t*)(unk_400000 + 50596))[image_byte61] = ((const uint8_t*)&image_bits60)[image_byte61];
                            }
                            memptr20340 = (void*)arg0;
                            *(uint32_t *)memptr20340 += 1;
                            memptr21741 = (void*)var_m20;
                            *(uint32_t *)memptr21741 += 1;
                        }
                    }
L_bb_19_local_unwind:
                    neverd_seh_normal = 0;
                    { uint32_t image_bits46 = 0;
                        for (unsigned image_byte47 = 0; image_byte47 < 4; ++image_byte47)
                            ((volatile uint8_t*)(unk_400000 + 50596))[image_byte47] = ((const uint8_t*)&image_bits46)[image_byte47];
                    }
                    memptr203_local_unwind5 = (void*)arg0;
                    ld204_local_unwind6 = __neverd_seh_load32((uint32_t volatile*)(memptr203_local_unwind5));
                    *(uint32_t*)memptr203_local_unwind5 = (ld204_local_unwind6 + 1);
                    ld213_local_unwind7 = *((uint32_t volatile*)(&var_m20));
                    ld218_local_unwind8 = __neverd_seh_load32((uint32_t volatile*)((void*)ld213_local_unwind7));
                    ld225_local_unwind9 = *((uint32_t volatile*)(&var_m20));
                    *(uint32_t*)(void*)ld225_local_unwind9 = (ld218_local_unwind8 + 1);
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
                            ((volatile uint8_t*)(unk_400000 + 50596))[image_byte64] = ((const uint8_t*)&image_bits63)[image_byte64];
                    }
                    memptr25138 = (void*)arg0;
                    *(uint32_t *)memptr25138 += 1;
                    memptr26539 = (void*)var_m20;
                    *(uint32_t *)memptr26539 += 1;
                }
            }
L_bb_25_local_unwind:
            neverd_seh_normal = 0;
            { uint32_t image_bits48 = 10;
                for (unsigned image_byte49 = 0; image_byte49 < 4; ++image_byte49)
                    ((volatile uint8_t*)(unk_400000 + 50596))[image_byte49] = ((const uint8_t*)&image_bits48)[image_byte49];
            }
            ld252_local_unwind10 = __neverd_seh_load32((uint32_t volatile*)(memptr203_local_unwind5));
            *(uint32_t*)memptr203_local_unwind5 = (ld252_local_unwind10 + 1);
            ld261_local_unwind11 = *((uint32_t volatile*)(&var_m20));
            ld266_local_unwind12 = __neverd_seh_load32((uint32_t volatile*)((void*)ld261_local_unwind11));
            ld273_local_unwind13 = *((uint32_t volatile*)(&var_m20));
            *(uint32_t*)(void*)ld273_local_unwind13 = (ld266_local_unwind12 + 1);
            neverd_seh_normal = 1;
            goto L_bb_31_local_unwind;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_28;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr30437 = (void*)arg0;
            *(uint32_t *)memptr30437 += 1;
        }
    }
L_bb_31_local_unwind:
    *(uint32_t *)memptr203_local_unwind5 += 1;
    ld16814 = var_m24;
    EAX_33_036 = ld16814;
    goto L_bb_33;
L_bb_11:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                __try {
                    __try {
                        __try {
                            ld17215 = __neverd_seh_load32((uint32_t volatile*)(memptr1710));
                            *(uint32_t*)memptr1710 = (ld17215 + 1);
                            goto L_bb_14;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            goto L_bb_14;
                        }
L_bb_14:
                        ld18116 = 0;
                        for (unsigned image_byte50 = 0; image_byte50 < 4; ++image_byte50)
                            ((uint8_t*)&ld18116)[image_byte50] = ((volatile uint8_t*)(unk_400000 + 50596))[image_byte50];
                        if (((unsigned)ld18116 == 1)) {
                            neverd_seh_normal = 1;
                            goto L_bb_19_local_unwind367;
                        } else {
                            neverd_seh_normal = 1;
                            goto L_bb_19_normal;
                        }
                    } __finally {
                        if (!neverd_seh_normal) {
                            { uint32_t image_bits65 = 0;
                                for (unsigned image_byte66 = 0; image_byte66 < 4; ++image_byte66)
                                    ((volatile uint8_t*)(unk_400000 + 50596))[image_byte66] = ((const uint8_t*)&image_bits65)[image_byte66];
                            }
                            memptr20340 = (void*)arg0;
                            *(uint32_t *)memptr20340 += 1;
                            memptr21741 = (void*)var_m20;
                            *(uint32_t *)memptr21741 += 1;
                        }
                    }
L_bb_19_local_unwind367:
                    neverd_seh_normal = 0;
                    { uint32_t image_bits51 = 0;
                        for (unsigned image_byte52 = 0; image_byte52 < 4; ++image_byte52)
                            ((volatile uint8_t*)(unk_400000 + 50596))[image_byte52] = ((const uint8_t*)&image_bits51)[image_byte52];
                    }
                    ld204_local_unwind37317 = __neverd_seh_load32((uint32_t volatile*)(memptr203_local_unwind3722));
                    *(uint32_t*)memptr203_local_unwind3722 = (ld204_local_unwind37317 + 1);
                    ld213_local_unwind38818 = *((uint32_t volatile*)(&var_m20));
                    ld218_local_unwind39519 = __neverd_seh_load32((uint32_t volatile*)((void*)ld213_local_unwind38818));
                    ld225_local_unwind40520 = *((uint32_t volatile*)(&var_m20));
                    *(uint32_t*)(void*)ld225_local_unwind40520 = (ld218_local_unwind39519 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_4;
L_bb_19_normal:
                    neverd_seh_normal = 0;
                    { uint32_t image_bits53 = 0;
                        for (unsigned image_byte54 = 0; image_byte54 < 4; ++image_byte54)
                            ((volatile uint8_t*)(unk_400000 + 50596))[image_byte54] = ((const uint8_t*)&image_bits53)[image_byte54];
                    }
                    ld204_normal21 = __neverd_seh_load32((uint32_t volatile*)(memptr203_normal1));
                    *(uint32_t*)memptr203_normal1 = (ld204_normal21 + 1);
                    ld213_normal22 = *((uint32_t volatile*)(&var_m20));
                    ld218_normal23 = __neverd_seh_load32((uint32_t volatile*)((void*)ld213_normal22));
                    ld225_normal24 = *((uint32_t volatile*)(&var_m20));
                    *(uint32_t*)(void*)ld225_normal24 = (ld218_normal23 + 1);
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
                            ((volatile uint8_t*)(unk_400000 + 50596))[image_byte68] = ((const uint8_t*)&image_bits67)[image_byte68];
                    }
                    memptr25138 = (void*)arg0;
                    *(uint32_t *)memptr25138 += 1;
                    memptr26539 = (void*)var_m20;
                    *(uint32_t *)memptr26539 += 1;
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_28;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr30437 = (void*)arg0;
            *(uint32_t *)memptr30437 += 1;
        }
    }
L_bb_22:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                memptr23225 = (void*)arg0;
                ld23326 = __neverd_seh_load32((uint32_t volatile*)(memptr23225));
                *(uint32_t*)memptr23225 = (ld23326 + 1);
                neverd_seh_normal = 1;
                goto L_bb_25_normal;
            } __finally {
                if (!neverd_seh_normal) {
                    { uint32_t image_bits69 = 10;
                        for (unsigned image_byte70 = 0; image_byte70 < 4; ++image_byte70)
                            ((volatile uint8_t*)(unk_400000 + 50596))[image_byte70] = ((const uint8_t*)&image_bits69)[image_byte70];
                    }
                    memptr25138 = (void*)arg0;
                    *(uint32_t *)memptr25138 += 1;
                    memptr26539 = (void*)var_m20;
                    *(uint32_t *)memptr26539 += 1;
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_28;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr30437 = (void*)arg0;
            *(uint32_t *)memptr30437 += 1;
        }
    }
L_bb_25_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            { uint32_t image_bits55 = 10;
                for (unsigned image_byte56 = 0; image_byte56 < 4; ++image_byte56)
                    ((volatile uint8_t*)(unk_400000 + 50596))[image_byte56] = ((const uint8_t*)&image_bits55)[image_byte56];
            }
            memptr251_normal27 = (void*)arg0;
            ld252_normal28 = __neverd_seh_load32((uint32_t volatile*)(memptr251_normal27));
            *(uint32_t*)memptr251_normal27 = (ld252_normal28 + 1);
            ld261_normal29 = *((uint32_t volatile*)(&var_m20));
            ld266_normal30 = __neverd_seh_load32((uint32_t volatile*)((void*)ld261_normal29));
            ld273_normal31 = *((uint32_t volatile*)(&var_m20));
            *(uint32_t*)(void*)ld273_normal31 = (ld266_normal30 + 1);
            neverd_seh_normal = 1;
            goto L_bb_29;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_28;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr30437 = (void*)arg0;
            *(uint32_t *)memptr30437 += 1;
        }
    }
L_bb_28:
    neverd_seh_normal = 0;
    __try {
        memptr28032 = (void*)arg0;
        ld28133 = __neverd_seh_load32((uint32_t volatile*)(memptr28032));
        *(uint32_t*)memptr28032 = (ld28133 + 1);
        neverd_seh_normal = 1;
        goto L_bb_29;
    } __finally {
        if (!neverd_seh_normal) {
            memptr30437 = (void*)arg0;
            *(uint32_t *)memptr30437 += 1;
        }
    }
L_bb_29:
    neverd_seh_normal = 0;
    __try {
        memptr29034 = (void*)arg0;
        ld29135 = __neverd_seh_load32((uint32_t volatile*)(memptr29034));
        *(uint32_t*)memptr29034 = (ld29135 + 1);
        neverd_seh_normal = 1;
        goto L_bb_30;
    } __finally {
        if (!neverd_seh_normal) {
            memptr30437 = (void*)arg0;
            *(uint32_t *)memptr30437 += 1;
        }
    }
L_bb_30:
    *(uint32_t *)memptr29034 += 1;
    EAX_33_036 = 1;
    goto L_bb_33;
L_bb_33:
    return EAX_33_036;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405ED0, 0x40602C) */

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
void sub_405ED0(uint32_t arg0) {
    uint32_t ld1012;
    uint32_t ld1063;
    uint32_t ld1134;
    void* memptr124_local_unwind5;
    uint32_t ld125_local_unwind6;
    uint32_t ld141_local_unwind7;
    uint32_t ld158_local_unwind8;
    void* memptr140_normal9;
    uint32_t ld141_normal10;
    void* memptr157_normal11;
    uint32_t ld158_normal12;
    void* memptr174_normal13;
    void* memptr17414;
    void* memptr15715;
    void* memptr14016;
    void* memptr12417;
    uint32_t var_m20;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    var_m20 = 0;
    goto L_bb_7;
L_bb_7:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                __try {
                    __try {
                        __try {
                            ld1012 = *((uint32_t volatile*)(&var_m20));
                            ld1063 = __neverd_seh_load32((uint32_t volatile*)((void*)ld1012));
                            ld1134 = *((uint32_t volatile*)(&var_m20));
                            *(uint32_t*)(void*)ld1134 = (ld1063 + 1);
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
                                memptr12417 = (void*)arg0;
                                *(uint32_t *)memptr12417 += 1;
                            }
                        }
L_bb_12_local_unwind:
                        neverd_seh_normal = 0;
                        memptr124_local_unwind5 = (void*)arg0;
                        ld125_local_unwind6 = __neverd_seh_load32((uint32_t volatile*)(memptr124_local_unwind5));
                        *(uint32_t*)memptr124_local_unwind5 = (ld125_local_unwind6 + 1);
                        neverd_seh_normal = 1;
                        goto L_bb_15_local_unwind;
                    } __finally {
                        if (!neverd_seh_normal) {
                            memptr14016 = (void*)arg0;
                            *(uint32_t *)memptr14016 += 1;
                        }
                    }
L_bb_15_local_unwind:
                    neverd_seh_normal = 0;
                    ld141_local_unwind7 = __neverd_seh_load32((uint32_t volatile*)(memptr124_local_unwind5));
                    *(uint32_t*)memptr124_local_unwind5 = (ld141_local_unwind7 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_21_local_unwind;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_21_normal;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    memptr15715 = (void*)arg0;
                    *(uint32_t *)memptr15715 += 1;
                }
            }
L_bb_21_local_unwind:
            neverd_seh_normal = 0;
            ld158_local_unwind8 = __neverd_seh_load32((uint32_t volatile*)(memptr124_local_unwind5));
            *(uint32_t*)memptr124_local_unwind5 = (ld158_local_unwind8 + 1);
            neverd_seh_normal = 1;
            goto L_bb_27_local_unwind;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_26;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr17414 = (void*)arg0;
            *(uint32_t *)memptr17414 += 1;
        }
    }
L_bb_27_local_unwind:
    *(uint32_t *)memptr124_local_unwind5 += 1;
    goto L_bb_28;
L_bb_15_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            __try {
                __try {
                    memptr140_normal9 = (void*)arg0;
                    ld141_normal10 = __neverd_seh_load32((uint32_t volatile*)(memptr140_normal9));
                    *(uint32_t*)memptr140_normal9 = (ld141_normal10 + 1);
                    neverd_seh_normal = 1;
                    goto L_bb_21_normal;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    neverd_seh_normal = 1;
                    goto L_bb_21_normal;
                }
            } __finally {
                if (!neverd_seh_normal) {
                    memptr15715 = (void*)arg0;
                    *(uint32_t *)memptr15715 += 1;
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_26;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr17414 = (void*)arg0;
            *(uint32_t *)memptr17414 += 1;
        }
    }
L_bb_21_normal:
    neverd_seh_normal = 0;
    __try {
        __try {
            memptr157_normal11 = (void*)arg0;
            ld158_normal12 = __neverd_seh_load32((uint32_t volatile*)(memptr157_normal11));
            *(uint32_t*)memptr157_normal11 = (ld158_normal12 + 1);
            neverd_seh_normal = 1;
            goto L_bb_26;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            neverd_seh_normal = 1;
            goto L_bb_26;
        }
    } __finally {
        if (!neverd_seh_normal) {
            memptr17414 = (void*)arg0;
            *(uint32_t *)memptr17414 += 1;
        }
    }
L_bb_26:
    memptr174_normal13 = (void*)arg0;
    *(uint32_t *)memptr174_normal13 += 1;
    goto L_bb_28;
L_bb_28:
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x406030, 0x40629B) */
void sub_406030(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4062A0, 0x40645B) */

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
void sub_4062A0(uint32_t arg0) {
    uint32_t ld1320;
    uint32_t ld1371;
    uint32_t ld1442;
    uint32_t ld2013;
    uint32_t ld2064;
    uint32_t ld2135;
    void* memptr245_normal6;
    void* memptr2457;
    uint32_t arg0_filter3198;
    uint32_t arg0_filter3189;
    uint32_t arg0_filter31710;
    uint32_t arg0_filter11;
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
    arg0_filter3198 = arg0;
    arg0_filter3189 = arg0;
    arg0_filter31710 = arg0;
    arg0_filter11 = arg0;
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
                                    ld1320 = *((uint32_t volatile*)(&frame0->var_m20));
                                    ld1371 = __neverd_seh_load32((uint32_t volatile*)((void*)ld1320));
                                    ld1442 = *((uint32_t volatile*)(&frame0->var_m20));
                                    *(uint32_t*)(void*)ld1442 = (ld1371 + 1);
                                    neverd_seh_normal = 1;
                                    goto L_bb_34;
                                } __except ((int32_t)sub_4062A0_seh_filter_4219675((void *)GetExceptionInformation(), &arg0_filter11, &(*frame0))) {
                                    neverd_seh_normal = 1;
                                    goto L_bb_34;
                                }
                            } __except ((int32_t)sub_4062A0_seh_filter_4219736((void *)GetExceptionInformation(), &arg0_filter31710, &(*frame0))) {
                                goto L_bb_17;
                            }
L_bb_17:
                            ld2013 = *((uint32_t volatile*)(&frame0->var_m20));
                            ld2064 = __neverd_seh_load32((uint32_t volatile*)((void*)ld2013));
                            ld2135 = *((uint32_t volatile*)(&frame0->var_m20));
                            *(uint32_t*)(void*)ld2135 = (ld2064 + 2);
                            neverd_seh_normal = 1;
                            goto L_bb_34;
                        } __except ((int32_t)sub_4062A0_seh_filter_4219787((void *)GetExceptionInformation(), &arg0_filter3189, &(*frame0))) {
                            neverd_seh_normal = 1;
                            goto L_bb_34;
                        }
                    } __except ((int32_t)sub_4062A0_seh_filter_4219831((void *)GetExceptionInformation(), &arg0_filter3198, &(*frame0))) {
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
            memptr2457 = (void*)arg0;
            *(uint32_t *)memptr2457 += 1;
        }
    }
L_bb_34:
    memptr245_normal6 = (void*)arg0;
    *(uint32_t *)memptr245_normal6 += 1;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x406460, 0x4065D0) */
void sub_406460(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4065D0, 0x4068FC) */
uint32_t sub_4065D0() {
    uint32_t call11;
    uint32_t ld3070;
    uint32_t _1;
    uint32_t call36513;
    uint32_t call37214;
    uint32_t call37815;
    uint32_t _sink722;
    uint32_t call39516;
    uint32_t call40217;
    uint32_t _sink743;
    uint32_t call44819;
    uint32_t call45520;
    uint32_t call47821;
    uint32_t _sink764;
    uint32_t call50422;
    uint32_t call51123;
    uint32_t call51724;
    uint32_t _sink785;
    uint32_t call53625;
    uint32_t call54326;
    uint32_t _sink806;
    uint32_t call58928;
    uint32_t call59629;
    uint32_t call61630;
    uint32_t _sink827;
    uint32_t call64231;
    uint32_t call64932;
    uint32_t ld6808;
    uint32_t call70234;
    uint32_t call70935;
    uint32_t call71636;
    uint32_t call72437;
    uint32_t call73238;
    uint32_t ld7639;
    uint32_t call78540;
    uint32_t call79241;
    uint32_t call79942;
    uint32_t call80743;
    uint32_t call81544;
    uint32_t call83545;
    uint32_t ld84610;
    uint32_t call86846;
    uint32_t call87547;
    uint32_t EAX_62_048;
    _Alignas(16) struct {
        uint8_t gap0[8];
        uint32_t var_m38;
        uint32_t var_m34;
        uint8_t gap10[12];
        uint32_t var_m24;
        uint64_t var_m20;
        uint8_t gap28[104];
    } frame0;

L_frame_setup:
    frame0.var_m24 = 0;
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC010U);
    call11 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC010U), 0);
    *(uint32_t *)&frame0.var_m20 = 0;
    __try {
        ld3070 = *((uint32_t volatile*)(&frame0.var_m24));
        frame0.var_m34 = ld3070;
        frame0.var_m38 = (uint32_t)(uintptr_t)(&frame0.var_m20);
        sub_4058E0((uint32_t)(uintptr_t)(&frame0.var_m20), ld3070);
L_bb_2_seh_cont:
    } __except ((int32_t)sub_4065D0_seh_filter_4220465((void *)GetExceptionInformation(), &frame0)) {
L_bb_4:
        *(uint32_t *)&frame0.var_m20 += 1;
        goto L_bb_5;
    }
L_bb_5:
    _1 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 3) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC02CU) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC034U);
    frame0.var_m34 = _1;
    call36513 = sub_404600(_1, 0);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC03CU);
    call37214 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC03CU), 0);
    call37815 = sub_4059B0();
    _sink722 = ((unsigned)call37815 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC054U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC04CU);
    frame0.var_m34 = _sink722;
    call39516 = sub_404600(_sink722, 0);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC05CU);
    call40217 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC05CU), 0);
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405A80((uint32_t)(uintptr_t)(&frame0.var_m20));
    _sink743 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 1) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC074U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC06CU);
    frame0.var_m34 = _sink743;
    call44819 = sub_404600(_sink743, 0);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC07CU);
    call45520 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC07CU), 0);
    *(uint32_t *)&frame0.var_m20 = 1;
    frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call47821 = sub_406920((uint32_t)(uintptr_t)(&frame0.var_m20), (uint32_t)(uintptr_t)(&frame0.var_m20));
    _sink764 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC094U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC08CU);
    frame0.var_m34 = _sink764;
    call50422 = sub_404600(_sink764, 0);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC09CU);
    call51123 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC09CU), 0);
    call51724 = sub_405B10();
    _sink785 = ((unsigned)call51724 == 0) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0B4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0ACU);
    frame0.var_m34 = _sink785;
    call53625 = sub_404600(_sink785, 0);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0BCU);
    call54326 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0BCU), 0);
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405C10((uint32_t)(uintptr_t)(&frame0.var_m20));
    _sink806 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 2) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0D4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0CCU);
    frame0.var_m34 = _sink806;
    call58928 = sub_404600(_sink806, 0);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0DCU);
    call59629 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0DCU), 0);
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call61630 = sub_405CF0((uint32_t)(uintptr_t)(&frame0.var_m20));
    _sink827 = ((unsigned)*(uint32_t *)&frame0.var_m20 == 7) ? (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0F4U) : (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0ECU);
    frame0.var_m34 = _sink827;
    call64231 = sub_404600(_sink827, 0);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0FCU);
    call64932 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC0FCU), 0);
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_405ED0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld6808 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld6808 == 4) {
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC118U);
        call70935 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC118U), 0);
        goto L_bb_29;
    }
    frame0.var_m34 = ld6808;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC10CU);
    call70234 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC10CU), ld6808);
L_bb_29:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC120U);
    call71636 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC120U), 0);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC130U);
    call72437 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC130U), 0);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC13CU);
    call73238 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC13CU), 0);
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    sub_4062A0((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld7639 = *(uint32_t *)&frame0.var_m20;
    if ((unsigned)ld7639 == 6) {
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC158U);
        call79241 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC158U), 0);
        goto L_bb_32;
    }
    frame0.var_m34 = ld7639;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC14CU);
    call78540 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC14CU), ld7639);
L_bb_32:
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC160U);
    call79942 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC160U), 0);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC170U);
    call80743 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC170U), 0);
    frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC17CU);
    call81544 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC17CU), 0);
    *(uint32_t *)&frame0.var_m20 = 0;
    frame0.var_m34 = (uint32_t)(uintptr_t)(&frame0.var_m20);
    call83545 = sub_406B00((uint32_t)(uintptr_t)(&frame0.var_m20));
    ld84610 = *(uint32_t *)&frame0.var_m20;
    if (!(ld84610)) {
        frame0.var_m34 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC198U);
        call87547 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC198U), 0);
        EAX_62_048 = call87547;
        goto L_bb_35;
    }
    frame0.var_m34 = ld84610;
    frame0.var_m38 = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC18CU);
    call86846 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC18CU), ld84610);
    EAX_62_048 = call86846;
L_bb_35:
    return EAX_62_048;
}

void sub_406900(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x406920, 0x406A50) */
uint32_t sub_406920(uint32_t arg0, uint32_t arg01) {extern void Test82(long *); Test82((long *)arg0);return 0;}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-cxx-funcinfo, status=complete, personality=__CxxFrameHandler3
 * code=[0x406A50, 0x406AFB)
 * cxx.format=fh3, states=2, try_blocks=0, ip_states=0
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x408060
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x408068
 */
uint32_t sub_406A50();

uint32_t sub_406B00(uint32_t arg0) {extern void Test90(long *); Test90((long *)arg0);return 0;}

uint32_t sub_406B20(uint32_t arg0, uint32_t arg1);

uint32_t sub_406B50(uint32_t arg0);

uint32_t sub_406B75(uint32_t arg0, uint32_t arg1);

uint32_t sub_406B98();

uint32_t sub_406C43();

uint32_t sub_406C4B();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x406C67, 0x406DF9) */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) uint32_t sub_406C67();
static uint32_t __fastcall neverd_startup_sub_406C67(uint32_t neverd_startup_reg) __asm__("neverd_startup_sub_406C67");
static __attribute__((used, noinline)) uint32_t __fastcall neverd_startup_sub_406C67(uint32_t neverd_startup_reg);

uint32_t sub_406E49();

void sub_406E53(uint32_t arg0);

uint32_t sub_406E61(uint32_t arg0, uint32_t arg1);

uint32_t sub_406EA3(uint32_t arg0);

uint32_t sub_406EDD();

uint32_t sub_406F74(uint32_t arg0, uint32_t arg1, uint32_t arg2, void* arg3, uint32_t arg4, uint32_t arg5);

uint8_t sub_406FD8(uint32_t arg0);

uint8_t sub_407011(uint32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x407098, 0x40712F) */
uint8_t sub_407098(uint32_t arg0);

uint32_t sub_40712F(uint32_t arg0);

uint8_t sub_40714C(uint32_t arg0, uint32_t arg1);

uint32_t sub_407174(uint32_t arg0);

uint32_t sub_4071A2(uint32_t arg0);

uint32_t sub_4071C5(uint32_t arg0);

uint32_t sub_4071DA();

void sub_407227();

uint32_t sub_407272();

uint32_t sub_407275();

uint32_t sub_407279();

uint32_t sub_40727C();

uint32_t sub_407282();

uint32_t sub_407285();

void sub_407288();

uint8_t sub_4072A0();

uint32_t sub_4072A3();

void sub_4072C4();

void sub_4072C7();

uint32_t sub_4072CA();

uint32_t sub_4072D0();

uint32_t sub_4072ED();

uint32_t sub_4072F9();

uint32_t sub_4072FF();

extern uint8_t unk_400000[];
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) uint32_t sub_407305(uint32_t arg0);

uint32_t sub_40741A();

uint32_t sub_40744A();

uint32_t sub_40744F();

uint32_t sub_407452();

uint32_t sub_407494();

uint32_t sub_4074A0();

uint32_t sub_4074A3(uint32_t arg0);

void sub_4074F9();

void sub_407504();

void sub_407530();

void sub_407540(uint32_t arg0, uint32_t arg1);

#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,naked)) static void neverd_cookie4_sub_407560(void);
__attribute__((used,naked)) static uint32_t neverd_handler4_sub_407560(uint32_t record, uint32_t frame, uint32_t context, uint32_t dispatcher);
__attribute__((naked)) uint32_t sub_407560(uint32_t arg0, uint32_t arg1);

void sub_4075B0();

uint32_t sub_4075C4(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg31);

void sub_4075F3();

uint32_t sub_4075F6(uint32_t arg0);

uint32_t sub_407600(uint32_t arg0);

uint32_t sub_40760A(uint32_t arg0, uint32_t arg1);

uint32_t sub_407617(uint32_t arg0);

uint32_t sub_407632(uint32_t arg0);

uint32_t sub_407654(uint32_t arg0);

uint32_t sub_40767A();

uint32_t sub_40768B(uint32_t arg0);

void sub_4076BF(uint32_t arg0);

uint32_t sub_4076DE(uint32_t arg0);

uint32_t sub_4076F9(uint32_t arg0);

uint32_t sub_407708(uint32_t arg0, uint32_t arg1, uint32_t arg2);

uint32_t sub_407735(uint32_t arg0, uint32_t arg1, uint32_t arg2);

uint32_t sub_407769(uint32_t arg0, uint32_t arg1, uint32_t arg2);

void sub_4077A5(uint32_t arg0, uint32_t arg1, uint32_t arg2);

void sub_4077D0();

uint32_t sub_4077EC(uint32_t arg0, uint32_t arg1, uint32_t arg2);

void sub_407818(uint32_t arg0);

uint32_t sub_40781D();

uint32_t sub_407B37();

void sub_407B43(uint32_t arg0);

uint32_t sub_407B51(uint32_t arg0);

#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_407B79(const uint32_t *saved);
__attribute__((naked)) uint32_t sub_407B79(void);

uint32_t sub_407C74();

#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_407C81(const uint32_t *saved);
__attribute__((naked)) uint32_t sub_407C81(uint32_t arg0);

#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_407D51(const uint32_t *saved);
__attribute__((naked)) uint32_t sub_407D51(uint32_t arg0, uint32_t arg1, uint32_t arg2);

uint8_t sub_407FC9();

uint8_t sub_407FCC();

uint8_t sub_407FCF();

uint8_t sub_407FD2();

uint8_t sub_407FD5();

uint32_t sub_407FD8();

uint32_t sub_407FDB(uint32_t arg0, uint32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
void sub_408060();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
void sub_408068();

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
uint32_t sub_408075(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);

/* sub_401250.seh_filter.4199065 */
static uint32_t sub_401250_seh_filter_4199065(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld103_filter1;
    uint32_t ld107_filter2;
    uint32_t ld112_filter3;
    uint32_t ld137_filter4;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value5 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value5, 4);
    }
    ld103_filter1 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -24));
    ld107_filter2 = *(uint32_t *)((void*)ld103_filter1);
    ld112_filter3 = *(uint32_t *)((void*)ld107_filter2);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36)) = ld112_filter3;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = (uint32_t)(((uint8_t)(((unsigned)ld112_filter3 == (unsigned)arg0_value0)) & 0x1));
    ld137_filter4 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld137_filter4;
}

/* sub_4013F0.seh_filter.4199493 */
static uint32_t sub_4013F0_seh_filter_4199493(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    uint32_t ld126_filter1;
    uint32_t call136_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value3, 4);
    }
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -44)) = arg0_value0;
    ld126_filter1 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -24));
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -48)) = ld126_filter1;
    call136_filter2 = sub_401370(ld126_filter1, arg0_value0);
    return call136_filter2;
}

/* sub_401580.seh_filter.4200067 */
static uint32_t sub_401580_seh_filter_4200067(void* exception_pointers, void* frame) {
    uint32_t ld4697_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value1, 4);
    }
    ld4697_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -32));
    return ld4697_filter0;
}

/* sub_401580.seh_filter.4200193 */
static uint32_t sub_401580_seh_filter_4200193(void* exception_pointers, void* frame) {
    uint32_t ld4830_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value1, 4);
    }
    ld4830_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -32));
    return ld4830_filter0;
}

/* sub_401580.seh_filter.4200319 */
static uint32_t sub_401580_seh_filter_4200319(void* exception_pointers, void* frame) {
    uint32_t ld4964_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value1, 4);
    }
    ld4964_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -32));
    return ld4964_filter0;
}

/* sub_401580.seh_filter.4200442 */
static uint32_t sub_401580_seh_filter_4200442(void* exception_pointers, void* frame) {
    uint32_t ld5088_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value1, 4);
    }
    ld5088_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -32));
    return ld5088_filter0;
}

/* sub_401580.seh_filter.4200621 */
static uint32_t sub_401580_seh_filter_4200621(void* exception_pointers, void* frame) {
    uint32_t ld5261_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value1, 4);
    }
    ld5261_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -32));
    return ld5261_filter0;
}

/* sub_401580.seh_filter.4200812 */
static uint32_t sub_401580_seh_filter_4200812(void* exception_pointers, void* frame) {
    uint32_t ld5438_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value1, 4);
    }
    ld5438_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -32));
    return ld5438_filter0;
}

/* sub_401580.seh_filter.4200939 */
static uint32_t sub_401580_seh_filter_4200939(void* exception_pointers, void* frame) {
    uint32_t ld5549_filter0;
    uint32_t ld5553_filter1;
    uint32_t ld5558_filter2;
    uint32_t ld5585_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value4, 4);
    }
    ld5549_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -24));
    ld5553_filter1 = *(uint32_t *)((void*)ld5549_filter0);
    ld5558_filter2 = *(uint32_t *)((void*)ld5553_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -140)) = ld5558_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -60)) = (uint32_t)(((uint8_t)(((unsigned)ld5558_filter2 == (unsigned)-1073741819)) & 0x1));
    ld5585_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -60));
    return ld5585_filter3;
}

/* sub_401580.seh_filter.4201106 */
static uint32_t sub_401580_seh_filter_4201106(void* exception_pointers, void* frame) {
    uint32_t ld5716_filter0;
    uint32_t ld5720_filter1;
    uint32_t ld5724_filter2;
    uint32_t ld5752_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value4, 4);
    }
    ld5716_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -24));
    ld5720_filter1 = *(uint32_t *)((void*)ld5716_filter0);
    ld5724_filter2 = *(uint32_t *)((void*)ld5720_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -144)) = ld5724_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -64)) = (uint32_t)(((uint8_t)(((unsigned)ld5724_filter2 == (unsigned)-1073741819)) & 0x1));
    ld5752_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -64));
    return ld5752_filter3;
}

/* sub_401580.seh_filter.4201263 */
static uint32_t sub_401580_seh_filter_4201263(void* exception_pointers, void* frame) {
    uint32_t ld5854_filter0;
    uint32_t ld5858_filter1;
    uint32_t ld5862_filter2;
    uint32_t ld5890_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value4, 4);
    }
    ld5854_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -24));
    ld5858_filter1 = *(uint32_t *)((void*)ld5854_filter0);
    ld5862_filter2 = *(uint32_t *)((void*)ld5858_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -148)) = ld5862_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -68)) = (uint32_t)(((uint8_t)(((unsigned)ld5862_filter2 == (unsigned)-1073741819)) & 0x1));
    ld5890_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -68));
    return ld5890_filter3;
}

/* sub_401580.seh_filter.4201423 */
static uint32_t sub_401580_seh_filter_4201423(void* exception_pointers, void* frame) {
    uint32_t ld6017_filter0;
    uint32_t ld6022_filter1;
    uint32_t ld6026_filter2;
    uint32_t ld6053_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value4, 4);
    }
    ld6017_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -24));
    ld6022_filter1 = *(uint32_t *)((void*)ld6017_filter0);
    ld6026_filter2 = *(uint32_t *)((void*)ld6022_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -152)) = ld6026_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -72)) = (uint32_t)(((uint8_t)(((unsigned)ld6026_filter2 == (unsigned)-1073741819)) & 0x1));
    ld6053_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -72));
    return ld6053_filter3;
}

/* sub_401580.seh_filter.4201579 */
static uint32_t sub_401580_seh_filter_4201579(void* exception_pointers, void* frame) {
    uint32_t ld6144_filter0;
    uint32_t ld6148_filter1;
    uint32_t ld6153_filter2;
    uint32_t ld6180_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value4, 4);
    }
    ld6144_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -24));
    ld6148_filter1 = *(uint32_t *)((void*)ld6144_filter0);
    ld6153_filter2 = *(uint32_t *)((void*)ld6148_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -156)) = ld6153_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -76)) = (uint32_t)(((uint8_t)(((unsigned)ld6153_filter2 == (unsigned)-1073741819)) & 0x1));
    ld6180_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -76));
    return ld6180_filter3;
}

/* sub_401580.seh_filter.4201664 */
static uint32_t sub_401580_seh_filter_4201664(void* exception_pointers, void* frame) {
    uint32_t ld6213_filter0;
    uint32_t ld6218_filter1;
    uint32_t ld6222_filter2;
    uint32_t ld6249_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value4, 4);
    }
    ld6213_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -24));
    ld6218_filter1 = *(uint32_t *)((void*)ld6213_filter0);
    ld6222_filter2 = *(uint32_t *)((void*)ld6218_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -160)) = ld6222_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -80)) = (uint32_t)(((uint8_t)(((unsigned)ld6222_filter2 == 0)) & 0x1));
    ld6249_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -80));
    return ld6249_filter3;
}

/* sub_401580.seh_filter.4201867 */
static uint32_t sub_401580_seh_filter_4201867(void* exception_pointers, void* frame) {
    uint32_t ld6414_filter0;
    uint32_t ld6418_filter1;
    uint32_t ld6423_filter2;
    uint32_t ld6450_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value4, 4);
    }
    ld6414_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -24));
    ld6418_filter1 = *(uint32_t *)((void*)ld6414_filter0);
    ld6423_filter2 = *(uint32_t *)((void*)ld6418_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -164)) = ld6423_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -84)) = (uint32_t)(((uint8_t)(((unsigned)ld6423_filter2 == (unsigned)-1073741819)) & 0x1));
    ld6450_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -84));
    return ld6450_filter3;
}

/* sub_401580.seh_filter.4201952 */
static uint32_t sub_401580_seh_filter_4201952(void* exception_pointers, void* frame) {
    uint32_t ld6483_filter0;
    uint32_t ld6488_filter1;
    uint32_t ld6492_filter2;
    uint32_t ld6519_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value4, 4);
    }
    ld6483_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -24));
    ld6488_filter1 = *(uint32_t *)((void*)ld6483_filter0);
    ld6492_filter2 = *(uint32_t *)((void*)ld6488_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -168)) = ld6492_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -88)) = (uint32_t)(((uint8_t)(((unsigned)ld6492_filter2 == 0)) & 0x1));
    ld6519_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -88));
    return ld6519_filter3;
}

/* sub_401580.seh_filter.4202155 */
static uint32_t sub_401580_seh_filter_4202155(void* exception_pointers, void* frame) {
    uint32_t ld6656_filter0;
    uint32_t ld6661_filter1;
    uint32_t ld6665_filter2;
    uint32_t ld6692_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value4, 4);
    }
    ld6656_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -24));
    ld6661_filter1 = *(uint32_t *)((void*)ld6656_filter0);
    ld6665_filter2 = *(uint32_t *)((void*)ld6661_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -172)) = ld6665_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -92)) = (uint32_t)(((uint8_t)(((unsigned)ld6665_filter2 == (unsigned)-1073741819)) & 0x1));
    ld6692_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -92));
    return ld6692_filter3;
}

/* sub_401580.seh_filter.4204603 */
static uint32_t sub_401580_seh_filter_4204603(void* exception_pointers, void* frame) {
    uint32_t v0;
    uint32_t add8804_filter1;
    uint32_t ld8815_filter2;
    uint32_t call8827_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value4, 4);
    }
    v0 = (uint32_t)(void*)((uint8_t*)(frame) + 0x160U);
    add8804_filter1 = v0 + -32;
    *(uint32_t *)((void*)(v0 + -308)) = add8804_filter1;
    ld8815_filter2 = *(uint32_t *)((void*)(v0 + -24));
    *(uint32_t *)((void*)(v0 + -312)) = ld8815_filter2;
    call8827_filter3 = sub_401320(ld8815_filter2, add8804_filter1);
    return call8827_filter3;
}

/* sub_401580.seh_filter.4204781 */
static uint32_t sub_401580_seh_filter_4204781(void* exception_pointers, void* frame) {
    uint32_t ld8964_filter0;
    uint32_t ld8968_filter1;
    uint32_t ld8972_filter2;
    uint32_t ld9000_filter3;

    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value4, 4);
    }
    ld8964_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -24));
    ld8968_filter1 = *(uint32_t *)((void*)ld8964_filter0);
    ld8972_filter2 = *(uint32_t *)((void*)ld8968_filter1);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -176)) = ld8972_filter2;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -96)) = (uint32_t)(((uint8_t)(((unsigned)ld8972_filter2 == (unsigned)-1073741675)) & 0x1));
    ld9000_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -96));
    return ld9000_filter3;
}

/* sub_401580.seh_filter.4209976 */
static uint32_t sub_401580_seh_filter_4209976(void* exception_pointers, void* frame) {
    uint32_t ld13442_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value1, 4);
    }
    ld13442_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -32));
    return ld13442_filter0;
}

/* sub_401580.seh_filter.4210381 */
static uint32_t sub_401580_seh_filter_4210381(void* exception_pointers, void* frame) {
    uint32_t ld13784_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value1, 4);
    }
    ld13784_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -32));
    return ld13784_filter0;
}

/* sub_401580.seh_filter.4210433 */
static uint32_t sub_401580_seh_filter_4210433(void* exception_pointers, void* frame) {
    uint32_t ld13848_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x148U)), &memory_value1, 4);
    }
    ld13848_filter0 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x160U) + -32));
    return (ld13848_filter0 + -3);
}

/* sub_404660.seh_filter.4212465 */
static uint32_t sub_404660_seh_filter_4212465(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr165_filter1;
    uint32_t ld166_filter2;
    uint32_t call177_filter3;
    uint32_t _sink4;
    uint32_t ld194_filter5;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value6 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value6, 4);
    }
    memptr165_filter1 = (void*)arg0_value0;
    ld166_filter2 = *(uint32_t *)memptr165_filter1;
    *(uint32_t *)memptr165_filter1 = (ld166_filter2 + 1);
    if (!(ld166_filter2)) {
        goto L_bb_12_filter;
    } else {
        _sink4 = 0;
        goto L_bb_14_filter;
    }
L_bb_12_filter:
    call177_filter3 = sub_404640();
    _sink4 = call177_filter3;
L_bb_14_filter:
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x30U) + -32)) = _sink4;
    ld194_filter5 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x30U) + -32));
    return ld194_filter5;
}

/* sub_404750.seh_filter.4212709 */
static uint32_t sub_404750_seh_filter_4212709(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr148_filter1;
    uint32_t ld149_filter2;
    uint32_t ld172_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value4, 4);
    }
    memptr148_filter1 = (void*)arg0_value0;
    ld149_filter2 = *(uint32_t *)memptr148_filter1;
    *(uint32_t *)memptr148_filter1 = (ld149_filter2 + 2);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x30U) + -32)) = (uint32_t)(((uint8_t)(((unsigned)ld149_filter2 == 0)) & 0x1));
    ld172_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x30U) + -32));
    return ld172_filter3;
}

/* sub_404840.seh_filter.4213045 */
static uint32_t sub_404840_seh_filter_4213045(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr252_filter1;
    uint32_t ld253_filter2;
    uint32_t call264_filter3;
    uint32_t _sink4;
    uint32_t ld281_filter5;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value6 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value6, 4);
    }
    memptr252_filter1 = (void*)arg0_value0;
    ld253_filter2 = *(uint32_t *)memptr252_filter1;
    *(uint32_t *)memptr252_filter1 = (ld253_filter2 + 3);
    if (!(ld253_filter2)) {
        goto L_bb_22_filter;
    } else {
        _sink4 = 0;
        goto L_bb_24_filter;
    }
L_bb_22_filter:
    call264_filter3 = sub_404640();
    _sink4 = call264_filter3;
L_bb_24_filter:
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = _sink4;
    ld281_filter5 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld281_filter5;
}

/* sub_404990.seh_filter.4213387 */
static uint32_t sub_404990_seh_filter_4213387(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr256_filter1;
    uint32_t ld257_filter2;
    uint32_t ld280_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    memptr256_filter1 = (void*)arg0_value0;
    ld257_filter2 = *(uint32_t *)memptr256_filter1;
    *(uint32_t *)memptr256_filter1 = (ld257_filter2 + 4);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = (uint32_t)(((uint8_t)(((unsigned)ld257_filter2 == 0)) & 0x1));
    ld280_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld280_filter3;
}

/* sub_404AE0.seh_filter.4213707 */
static uint32_t sub_404AE0_seh_filter_4213707(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr232_filter1;
    uint32_t ld233_filter2;
    uint32_t call244_filter3;
    uint32_t _sink4;
    uint32_t ld261_filter5;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value6 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value6, 4);
    }
    memptr232_filter1 = (void*)arg0_value0;
    ld233_filter2 = *(uint32_t *)memptr232_filter1;
    *(uint32_t *)memptr232_filter1 = (ld233_filter2 + 5);
    if (!(ld233_filter2)) {
        goto L_bb_21_filter;
    } else {
        _sink4 = 0;
        goto L_bb_23_filter;
    }
L_bb_21_filter:
    call244_filter3 = sub_404640();
    _sink4 = call244_filter3;
L_bb_23_filter:
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = _sink4;
    ld261_filter5 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld261_filter5;
}

/* sub_404C20.seh_filter.4214032 */
static uint32_t sub_404C20_seh_filter_4214032(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr236_filter1;
    uint32_t ld237_filter2;
    uint32_t ld260_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    memptr236_filter1 = (void*)arg0_value0;
    ld237_filter2 = *(uint32_t *)memptr236_filter1;
    *(uint32_t *)memptr236_filter1 = (ld237_filter2 + 6);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = (uint32_t)(((uint8_t)(((unsigned)ld237_filter2 == 0)) & 0x1));
    ld260_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld260_filter3;
}

/* sub_404D70.seh_filter.4214307 */
static uint32_t sub_404D70_seh_filter_4214307(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr225_filter1;
    uint32_t ld226_filter2;
    uint32_t ld249_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    memptr225_filter1 = (void*)arg0_value0;
    ld226_filter2 = *(uint32_t *)memptr225_filter1;
    *(uint32_t *)memptr225_filter1 = (ld226_filter2 + 7);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = (uint32_t)(((uint8_t)(((unsigned)ld226_filter2 == 0)) & 0x1));
    ld249_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld249_filter3;
}

/* sub_404D70.seh_filter.4214456 */
static uint32_t sub_404D70_seh_filter_4214456(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr310_filter1;
    uint32_t add312_filter2;
    uint32_t call322_filter3;
    uint32_t _sink4;
    uint32_t ld339_filter5;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value6 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value6, 4);
    }
    memptr310_filter1 = (void*)arg0_value0;
    add312_filter2 = (*(uint32_t *)memptr310_filter1 += 7);
    if ((unsigned)add312_filter2 == 0x1C) {
        goto L_bb_28_filter;
    } else {
        _sink4 = 0;
        goto L_bb_30_filter;
    }
L_bb_28_filter:
    call322_filter3 = sub_404640();
    _sink4 = call322_filter3;
L_bb_30_filter:
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36)) = _sink4;
    ld339_filter5 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36));
    return ld339_filter5;
}

/* sub_404F10.seh_filter.4214723 */
static uint32_t sub_404F10_seh_filter_4214723(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr225_filter1;
    uint32_t ld226_filter2;
    uint32_t ld249_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    memptr225_filter1 = (void*)arg0_value0;
    ld226_filter2 = *(uint32_t *)memptr225_filter1;
    *(uint32_t *)memptr225_filter1 = (ld226_filter2 + 8);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = (uint32_t)(((uint8_t)(((unsigned)ld226_filter2 == 0)) & 0x1));
    ld249_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld249_filter3;
}

/* sub_404F10.seh_filter.4214877 */
static uint32_t sub_404F10_seh_filter_4214877(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr314_filter1;
    uint32_t add316_filter2;
    uint32_t ld338_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    memptr314_filter1 = (void*)arg0_value0;
    add316_filter2 = (*(uint32_t *)memptr314_filter1 += 8);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36)) = (uint32_t)(((uint8_t)(((unsigned)add316_filter2 == 0x20)) & 0x1));
    ld338_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36));
    return ld338_filter3;
}

/* sub_4050B0.seh_filter.4215139 */
static uint32_t sub_4050B0_seh_filter_4215139(void* exception_pointers, void* arg0, void* frame) {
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
    *(uint32_t *)memptr227_filter1 = (ld228_filter2 + 9);
    if (!(ld228_filter2)) {
        goto L_bb_14_filter;
    } else {
        _sink4 = 0;
        goto L_bb_16_filter;
    }
L_bb_14_filter:
    call239_filter3 = sub_404640();
    _sink4 = call239_filter3;
L_bb_16_filter:
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = _sink4;
    ld256_filter5 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld256_filter5;
}

/* sub_4050B0.seh_filter.4215289 */
static uint32_t sub_4050B0_seh_filter_4215289(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr316_filter1;
    uint32_t add318_filter2;
    uint32_t ld340_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    memptr316_filter1 = (void*)arg0_value0;
    add318_filter2 = (*(uint32_t *)memptr316_filter1 += 9);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36)) = (uint32_t)(((uint8_t)(((unsigned)add318_filter2 == 0x24)) & 0x1));
    ld340_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36));
    return ld340_filter3;
}

/* sub_405250.seh_filter.4215560 */
static uint32_t sub_405250_seh_filter_4215560(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr232_filter1;
    uint32_t ld233_filter2;
    uint32_t ld256_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    memptr232_filter1 = (void*)arg0_value0;
    ld233_filter2 = *(uint32_t *)memptr232_filter1;
    *(uint32_t *)memptr232_filter1 = (ld233_filter2 + 10);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32)) = (uint32_t)(((uint8_t)(((unsigned)ld233_filter2 == 0)) & 0x1));
    ld256_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -32));
    return ld256_filter3;
}

/* sub_405250.seh_filter.4215709 */
static uint32_t sub_405250_seh_filter_4215709(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr316_filter1;
    uint32_t add318_filter2;
    uint32_t ld340_filter3;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value4 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value4, 4);
    }
    memptr316_filter1 = (void*)arg0_value0;
    add318_filter2 = (*(uint32_t *)memptr316_filter1 += 10);
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36)) = (uint32_t)(((uint8_t)(((unsigned)add318_filter2 == 0x28)) & 0x1));
    ld340_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -36));
    return ld340_filter3;
}

/* sub_4058E0.seh_filter.4217206 */
static uint32_t sub_4058E0_seh_filter_4217206(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr121_filter1;
    uint32_t call129_filter2;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value3 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value3, 4);
    }
    memptr121_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr121_filter1 += 1;
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x30U) + -44)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC004U);
    call129_filter2 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC004U), 0);
    return 0;
}

/* sub_406030.seh_filter.4219246 */
static uint32_t sub_406030_seh_filter_4219246(void* exception_pointers, void* arg0, void* frame);

/* sub_406030.seh_filter.4219322 */
static uint32_t sub_406030_seh_filter_4219322(void* exception_pointers, void* arg0, void* frame);

/* sub_4062A0.seh_filter.4219675 */
static uint32_t sub_4062A0_seh_filter_4219675(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr151_filter1;
    uint32_t ld152_filter2;
    uint32_t ld165_filter3;
    uint32_t ld170_filter4;
    uint32_t _sink5;
    uint32_t ld186_filter6;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value7 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value7, 4);
    }
    memptr151_filter1 = (void*)arg0_value0;
    ld152_filter2 = *(uint32_t *)memptr151_filter1;
    *(uint32_t *)memptr151_filter1 = (ld152_filter2 + 1);
    if (!(ld152_filter2)) {
        goto L_bb_11_filter;
    } else {
        _sink5 = 0;
        goto L_bb_13_filter;
    }
L_bb_11_filter:
    ld165_filter3 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x30U) + -32));
    ld170_filter4 = *(uint32_t *)((void*)ld165_filter3);
    _sink5 = ld170_filter4;
L_bb_13_filter:
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x30U) + -36)) = _sink5;
    ld186_filter6 = *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x30U) + -36));
    return ld186_filter6;
}

/* sub_4062A0.seh_filter.4219736 */
static uint32_t sub_4062A0_seh_filter_4219736(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr190_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value2, 4);
    }
    memptr190_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr190_filter1 += 1;
    return 1;
}

/* sub_4062A0.seh_filter.4219787 */
static uint32_t sub_4062A0_seh_filter_4219787(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr220_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value2, 4);
    }
    memptr220_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr220_filter1 += 1;
    return 0;
}

/* sub_4062A0.seh_filter.4219831 */
static uint32_t sub_4062A0_seh_filter_4219831(void* exception_pointers, void* arg0, void* frame) {
    uint32_t arg0_value0;
    void* memptr228_filter1;

    arg0_value0 = *(uint32_t *)arg0;
    { void* memory_value2 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x18U)), &memory_value2, 4);
    }
    memptr228_filter1 = (void*)arg0_value0;
    *(uint32_t *)memptr228_filter1 += 1;
    return 0;
}

/* sub_406460.seh_filter.4220287 */
static uint32_t sub_406460_seh_filter_4220287(void* exception_pointers, void* arg0, void* frame);

/* sub_4065D0.seh_filter.4220465 */
static uint32_t sub_4065D0_seh_filter_4220465(void* exception_pointers, void* frame) {
    uint32_t call331_filter0;

    { void* memory_value1 = exception_pointers;
        __builtin_memcpy((void *)(uintptr_t)((void*)((uint8_t*)(frame) + 0x28U)), &memory_value1, 4);
    }
    *(uint32_t *)((void*)((uint32_t)(void*)((uint8_t*)(frame) + 0x40U) + -52)) = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC020U);
    call331_filter0 = sub_404600((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0xC020U), 0);
    return 1;
}

/* sub_406C67.seh_filter.4222353 */
static uint32_t sub_406C67_seh_filter_4222353(void* exception_pointers, void* frame);

/* sub_407098.seh_filter.4223232 */
static uint32_t sub_407098_seh_filter_4223232(void* exception_pointers, void* frame);


uint8_t unk_400000[59540]={
#include "image.inc"
};
int _fltused;
void mainCRTStartup(void) { *(uint32_t*)(unk_400000+37088)=(uint32_t)&_controlfp_s; printf("enter\n");fflush(0);unsigned val=sub_401580();printf("done %x\n",val);fflush(0);ExitProcess(0); }
