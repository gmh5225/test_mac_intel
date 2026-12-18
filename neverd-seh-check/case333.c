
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
extern double log(double); extern double exp(double);
#if defined(_MSC_VER) && !defined(__clang__)

#elif defined(__GNUC__) && !defined(__clang__)

#else

#endif

#if defined(__GNUC__) && !defined(__clang__) && !__has_builtin(__builtin_rotateleft32)
#define __builtin_rotateleft32(V, A) __extension__ ({ \
    __auto_type __neverd_rotate_value = (__UINT32_TYPE__)(V); \
    unsigned int __neverd_rotate_amount = (A) & 31u; \
    (__UINT32_TYPE__)(__neverd_rotate_amount ? ((__neverd_rotate_value << __neverd_rotate_amount) | (__neverd_rotate_value >> (32 - __neverd_rotate_amount))) : __neverd_rotate_value); })
#endif

typedef struct HINSTANCE__ HINSTANCE__;
typedef struct _FILETIME _FILETIME;
typedef union _SLIST_HEADER _SLIST_HEADER;
typedef union _LARGE_INTEGER _LARGE_INTEGER;
typedef struct _EXCEPTION_POINTERS _EXCEPTION_POINTERS;











#ifndef __cpuidex
extern void __cpuidex(int[4], int, int);
#endif

#define __int128 _BitInt(128)

// 4 types, from the program's local types.




#ifndef NEVERD_ALIGN8
#if !defined(_MSC_VER) && defined(__i386__)
#define NEVERD_ALIGN8 __attribute__((aligned(8)))
#else
#define NEVERD_ALIGN8
#endif
#endif

#if !defined(__cplusplus) && !defined(static_assert)
#define static_assert _Static_assert
#endif

#ifndef NEVERD_TYPE_DWORD
#define NEVERD_TYPE_DWORD
typedef uint32_t DWORD;
#endif

#ifndef NEVERD_TYPE__LARGE_INTEGER
#define NEVERD_TYPE__LARGE_INTEGER
// _LARGE_INTEGER: 0x8 (8) bytes
union _LARGE_INTEGER
{
    struct                                                      // 0x0
    {
        DWORD LowPart;                                          // 0x0
        int32_t HighPart;                                       // 0x4
    };
    struct
    {
        DWORD LowPart;                                          // 0x0
        int32_t HighPart;                                       // 0x4
    } u;                                                        // 0x0
    NEVERD_ALIGN8 int64_t QuadPart;                             // 0x0
};
static_assert(sizeof(union _LARGE_INTEGER) == 0x8, "_LARGE_INTEGER");
static_assert(offsetof(union _LARGE_INTEGER, LowPart) == 0x0, "_LARGE_INTEGER.LowPart");
static_assert(offsetof(union _LARGE_INTEGER, HighPart) == 0x4, "_LARGE_INTEGER.HighPart");
static_assert(offsetof(union _LARGE_INTEGER, u) == 0x0, "_LARGE_INTEGER.u");
static_assert(offsetof(union _LARGE_INTEGER, QuadPart) == 0x0, "_LARGE_INTEGER.QuadPart");
#endif

#ifndef NEVERD_TYPE_HINSTANCE__
#define NEVERD_TYPE_HINSTANCE__
// HINSTANCE__: 0x4 (4) bytes
struct HINSTANCE__
{
    int32_t unused;                                             // 0x0
};
static_assert(sizeof(struct HINSTANCE__) == 0x4, "HINSTANCE__");
static_assert(offsetof(struct HINSTANCE__, unused) == 0x0, "HINSTANCE__.unused");
#endif

#ifndef NEVERD_TYPE__FILETIME
#define NEVERD_TYPE__FILETIME
// _FILETIME: 0x8 (8) bytes
struct _FILETIME
{
    DWORD dwLowDateTime;                                        // 0x0
    DWORD dwHighDateTime;                                       // 0x4
};
static_assert(sizeof(struct _FILETIME) == 0x8, "_FILETIME");
static_assert(offsetof(struct _FILETIME, dwLowDateTime) == 0x0, "_FILETIME.dwLowDateTime");
static_assert(offsetof(struct _FILETIME, dwHighDateTime) == 0x4, "_FILETIME.dwHighDateTime");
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

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */

#if !defined(__clang__)

#endif

static inline uint32_t neverd_mem_load_fs_u32(uintptr_t address) {
    uint32_t value;
    __builtin_memcpy(&value, (const uint32_t __attribute__((address_space(257))) *)(uintptr_t)(address), sizeof(value));
    return value;
}

static inline uint32_t neverd_mem_store_fs_u32(uintptr_t address, uint32_t value) {
    __builtin_memcpy((uint32_t __attribute__((address_space(257))) *)(uintptr_t)(address), &value, sizeof(value));
    return value;
}

int32_t sub_401000(int32_t);
double sub_401010(int32_t, int32_t);
int32_t sub_401040(int32_t, int32_t);
int32_t sub_401060(void);
int32_t sub_401070(int32_t, int32_t, int32_t, int32_t);
int32_t sub_4010A0(int32_t, int32_t, void*);
void sub_4010C0(int32_t, void*);
void sub_401130(int32_t, int32_t, void*);
int32_t sub_4011B0(int32_t, void*);
void sub_401240(int32_t, void*);
void sub_4012E0(void*);
int32_t sub_401360(void*, void*);
int32_t sub_401390(void*, void*);
void sub_4013E0(int32_t);
int32_t sub_401400(void*, void*, int32_t);
void sub_401440(void*);
int32_t sub_4014C0(void);
int32_t sub_403CD0(int32_t);
int32_t sub_403CF0(void);
void sub_403D10(void*, void*);
void sub_403DC0(void*, void*);
void sub_403E70(void*, void*);
void sub_403F70(void*, void*);
void sub_404070(void*, void*);
void sub_404150(void*, void*);
void sub_404230(void*, void*);
void sub_404350(void*, void*);
void sub_404470(void*, void*);
void sub_404590(void*, void*);
int32_t sub_4046B0(void);
int32_t sub_404B40(void);
void sub_404DD0(void*, void*);
int32_t sub_404E80(void);
void sub_404F50(void*);
int32_t sub_404FD0(void);
void sub_4050B0(void*);
int32_t sub_405170(void*);
void sub_4052E0(void*);
void sub_4053F0(void*);
int32_t sub_405550(void*, int32_t);
void sub_405570(void);
int32_t sub_405580(void);
_Noreturn void sub_405620(void);
int32_t sub_405640(void*);
int32_t sub_405750(void*);
int32_t sub_405761(void*, int32_t);
int32_t sub_405784(void);
int32_t sub_40582F(void);
int32_t sub_405837(void);
int32_t sub_405849(void);
void sub_4059D8(int32_t);
int32_t sub_4059E6(void*, int32_t);
int32_t sub_405A28(void);
int8_t sub_405A5A(int32_t);
int8_t sub_405A93(int32_t);
int8_t sub_405B1A(int32_t);
int32_t sub_405BB1(int32_t);
int8_t sub_405BCE(int32_t, int32_t);
int32_t sub_405BF6(int32_t);
int32_t sub_405C24(int32_t);
int32_t sub_405C39(void);
void sub_405C86(void);
int32_t sub_405CD1(void);
int32_t sub_405CD4(void);
int32_t sub_405CD8(void);
void sub_405CDE(void);
int8_t sub_405CEA(void);
int32_t sub_405CED(void);
void sub_405D0E(void);
int32_t sub_405D11(void);
int32_t sub_405D17(void);
int32_t sub_405D34(void);
int32_t sub_405D40(void);
int32_t sub_405D46(void);
int32_t sub_405D4C(int32_t);
int32_t sub_405E61(void);
int32_t sub_405E66(void);
int32_t sub_405EA8(void);
int32_t sub_405EB4(void*);
void sub_405F0A(void);
void sub_405F15(void);
void sub_405F41(void);
int32_t sub_405FB5(int32_t, void*, int32_t, int32_t, int32_t);
void sub_405FE4(int32_t);
int32_t sub_405FE9(void);
int32_t sub_406303(void);
void sub_40630F(int32_t);
int32_t sub_40631D(int32_t);
int32_t sub_406345(void);
int32_t sub_406452(void);
int32_t sub_40646A(void);
int32_t sub_40652A(int32_t, int32_t);
void sub_4065B0(void);
void sub_4065B8(void);
int32_t sub_4065C5(int32_t, int32_t, int32_t, int32_t);
extern __attribute__((stdcall)) void *GetCurrentProcess(void);
extern __attribute__((stdcall)) __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) GetCurrentProcessId(void);
extern __attribute__((stdcall)) __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) GetCurrentThreadId(void);
extern __attribute__((stdcall)) struct HINSTANCE__ *GetModuleHandleW(const uint16_t *lpModuleName);
extern __attribute__((stdcall)) void GetSystemTimeAsFileTime(struct _FILETIME *lpSystemTimeAsFileTime);
extern __attribute__((stdcall)) void InitializeSListHead(union _SLIST_HEADER *ListHead);
extern __attribute__((stdcall)) int32_t IsDebuggerPresent(void);
extern __attribute__((stdcall)) int32_t IsProcessorFeaturePresent(__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) ProcessorFeature);
extern __attribute__((stdcall)) int32_t QueryPerformanceCounter(union _LARGE_INTEGER *lpPerformanceCount);
extern __attribute__((stdcall)) void RaiseException(__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) dwExceptionCode, __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) dwExceptionFlags, __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) nNumberOfArguments, const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *lpArguments);
extern __attribute__((stdcall)) __typeof__(__builtin_choose_expr(sizeof(long) == 4, (long)0, (int32_t)0)) (__stdcall *SetUnhandledExceptionFilter(__typeof__(__builtin_choose_expr(sizeof(long) == 4, (long)0, (int32_t)0)) (__stdcall *lpTopLevelExceptionFilter)(struct _EXCEPTION_POINTERS *ExceptionInfo)))(struct _EXCEPTION_POINTERS *ExceptionInfo);
extern __attribute__((stdcall)) int32_t TerminateProcess(void *hProcess, uint32_t uExitCode);
extern __attribute__((stdcall)) __typeof__(__builtin_choose_expr(sizeof(long) == 4, (long)0, (int32_t)0)) UnhandledExceptionFilter(struct _EXCEPTION_POINTERS *ExceptionInfo);
extern int _CxxThrowException(int32_t, int32_t) __attribute__((noreturn));
extern int __CxxFrameHandler3(int32_t, int32_t, int32_t, int32_t);
extern int __CxxLongjmpUnwind();
extern FILE *__acrt_iob_func(uint32_t);
extern void **__current_exception(void);
extern void **__current_exception_context(void);
extern int32_t *__p___argc(void);
extern char ***__p___argv(void);
extern int32_t *__p__commode(void);
extern void __setusermatherr(int32_t (*)(struct _exception *));
extern int32_t __stdio_common_vfprintf(uint64_t, FILE *, const char *, _locale_t, char *);
extern int32_t _builtin_return_address();
extern void _c_exit(void);
extern void _cexit(void);
extern int32_t _configthreadlocale(int32_t);
extern int32_t _configure_narrow_argv(enum _crt_argv_mode);
extern int32_t _controlfp_s(uint32_t *, uint32_t, uint32_t);
extern int32_t _crt_atexit(void (*)(void));
extern int _except_handler3();
extern int _except_handler4_common();
extern char **_get_initial_narrow_environment(void);
extern int32_t _initialize_narrow_environment(void);
extern int32_t _initialize_onexit_table(struct _onexit_table_t *);
extern void _initterm(void (**)(void), void (**)(void));
extern int32_t _initterm_e(int32_t (**)(void), int32_t (**)(void));
typedef uint64_t neverd_xmm_libm_sse2_exp_precise __attribute__((vector_size(16)));
extern neverd_xmm_libm_sse2_exp_precise __attribute__((vectorcall)) neverd_libm_sse2_exp_precise(neverd_xmm_libm_sse2_exp_precise) __asm__("__libm_sse2_exp_precise");
static inline unsigned _BitInt(128) _libm_sse2_exp_precise(unsigned _BitInt(128) bits) __asm__("_neverd_call_libm_sse2_exp_precise");
static inline unsigned _BitInt(128) _libm_sse2_exp_precise(unsigned _BitInt(128) bits) {
    return __builtin_bit_cast(unsigned _BitInt(128), neverd_libm_sse2_exp_precise(__builtin_bit_cast(neverd_xmm_libm_sse2_exp_precise, bits)));
}
typedef uint64_t neverd_xmm_libm_sse2_log_precise __attribute__((vector_size(16)));
extern neverd_xmm_libm_sse2_log_precise __attribute__((vectorcall)) neverd_libm_sse2_log_precise(neverd_xmm_libm_sse2_log_precise) __asm__("__libm_sse2_log_precise");
static inline unsigned _BitInt(128) _libm_sse2_log_precise(unsigned _BitInt(128) bits) __asm__("_neverd_call_libm_sse2_log_precise");
static inline unsigned _BitInt(128) _libm_sse2_log_precise(unsigned _BitInt(128) bits) {
    return __builtin_bit_cast(unsigned _BitInt(128), neverd_libm_sse2_log_precise(__builtin_bit_cast(neverd_xmm_libm_sse2_log_precise, bits)));
}
extern int _local_unwind2();
extern void _longjmpex(int32_t *, int32_t) __attribute__((noreturn));
extern int32_t _register_onexit_function(struct _onexit_table_t *, int32_t (*)(void));
extern void _register_thread_local_exe_atexit_callback(_tls_callback_type);
extern int32_t _seh_filter_exe(unsigned long, struct _EXCEPTION_POINTERS *);
extern int _seh_longjmp_unwind();
extern void _set_app_type(enum _crt_app_type);
extern int32_t _set_fmode(int32_t);
extern int32_t _set_new_mode(int32_t);
extern __attribute__((returns_twice)) int32_t _setjmp3(int32_t *, int32_t, ...);
extern void terminate(void) __attribute__((noreturn));

extern void *_imp___controlfp_s;

extern unsigned char __ImageBase[];
union g_405730_bytes_words { uintptr_t w[13]; unsigned char b[52]; };
extern union g_405730_bytes_words g_405730_bytes;
union g_407000_bytes_words { uintptr_t w[1917]; unsigned char b[7668]; };
extern union g_407000_bytes_words g_407000_bytes;
union g_409000_bytes_words { uintptr_t w[266]; unsigned char b[1064]; };
extern union g_409000_bytes_words g_409000_bytes;
/* neverd.image: 0x405730 .. 0x405761 */
union g_405730_bytes_words g_405730_bytes = { .w = {
  0x405691u, 0x4056A4u, 0x4056ADu, 0x4056C0u, 0x4056D3u, 0x4056E6u, 0xCCCCCCCCu, 0xCCCCCCCCu,
  0xFFFE2BE8u, 0x244C8BFFu, 0x90B0A104u, 0x1890040u, 0xC3u
} };
/* neverd.image: 0x407000 .. 0x408DF4 */
union g_407000_bytes_words g_407000_bytes = { .w = {
  0x88E8u, 0x8DCCu, 0x8DB8u, 0x8D9Cu, 0x8D7Eu, 0x8D62u, 0x8D4Eu, 0x8D38u,
  0x8D1Eu, 0x8D08u, 0x8CF2u, 0x8CD8u, 0x8DE0u, 0, 0x8974u, 0x89DEu,
  0x8908u, 0x898Au, 0x89A0u, 0x89B6u, 0x8952u, 0x893Cu, 0x892Au, 0x895Eu,
  0x89D4u, 0x8916u, 0, 0x8C2Cu, 0x8BBAu, 0, 0x8BA4u, 0,
  0x8A60u, 0x8A9Cu, 0x8A46u, 0, 0x8B6Cu, 0x8AB0u, 0x8BDAu, 0x8B62u,
  0x8C12u, 0x8C20u, 0x8AECu, 0x8B46u, 0x8A8Cu, 0x8ACAu, 0x8B0Eu, 0x8B30u,
  0x8A7Au, 0x8B28u, 0x8BF6u, 0x8A36u, 0x8B1Au, 0x8B76u, 0x8B54u, 0,
  0x8B38u, 0x8A1Cu, 0x8A0Au, 0x8BCAu, 0, 0x405D0Eu, 0, 0,
  0x405837u, 0, 0, 0x405784u, 0x40582Fu, 0, 0, 0,
  0, 0, 0x72617453u, 0x666F2074u, 0x63786520u, 0x69747065u, 0x74206E6Fu, 0xA747365u,
  0, 0x20202020u, 0x74736574u, 0x2E2E2E31u, 0, 0x6C696166u, 0x202C6465u, 0x6E756F63u,
  0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E2E32u,
  0, 0x20202020u, 0x74736574u, 0x2E2E2E33u, 0, 0x20202020u, 0x74736574u, 0x2E2E2E34u,
  0, 0x20202020u, 0x74736574u, 0x2E2E2E35u, 0, 0x20202020u, 0x74736574u, 0x2E2E2E36u,
  0, 0x20202020u, 0x74736574u, 0x2E2E2E37u, 0, 0x20202020u, 0x74736574u, 0x2E2E2E38u,
  0, 0x20202020u, 0x74736574u, 0x2E2E2E39u, 0, 0x20202020u, 0x74736574u, 0x2E2E3031u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3131u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3231u,
  0x2Eu, 0x63637573u, 0x65646565u, 0x2E2E2E64u, 0, 0x20202020u, 0x74736574u, 0x2E2E3331u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3431u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3531u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3631u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3731u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3831u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3931u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3032u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3132u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3232u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3332u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3432u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3532u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3632u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3732u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3832u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3932u,
  0x2Eu, 0x70696B73u, 0xA646570u, 0, 0x20202020u, 0x74736574u, 0x2E2E3033u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3133u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3233u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3333u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3433u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3533u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3633u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3733u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3833u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3933u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3034u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3134u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3234u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3334u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3434u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3534u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3634u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3734u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3834u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3934u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3035u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3135u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3235u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3335u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3435u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3535u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3635u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3735u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3835u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3935u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3036u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3136u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3236u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3336u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3436u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3536u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3636u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3736u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3836u, 0x2Eu,
  0x20646E45u, 0x6520666Fu, 0x70656378u, 0x6E6F6974u, 0x73657420u, 0xA74u, 0, 0x3FF00000u,
  0xD33972Bu, 0x7E444ECDu, 0x746C6966u, 0x65207265u, 0x7265746Eu, 0x2E2E6465u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3936u, 0x2Eu, 0x78656E75u, 0x74636570u, 0x65206465u, 0x70656378u, 0x6E6F6974u,
  0x2E2E2Eu, 0x20202020u, 0x74736574u, 0x2E2E3037u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3137u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3237u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3337u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3437u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3537u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3637u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3737u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3837u, 0x2Eu, 0x616E6966u, 0x20796C6Cu, 0x2E2E2E31u,
  0, 0x616E6966u, 0x20796C6Cu, 0x2E2E2E32u, 0, 0x746C6966u, 0x31207265u, 0x2E2E2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3937u, 0x2Eu, 0x746C6966u, 0x32207265u, 0x2E2E2Eu, 0x73736170u,
  0xA6465u, 0x6C696166u, 0xA6465u, 0x20202020u, 0x74736574u, 0x2E2E3038u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3138u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3238u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3338u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3438u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3538u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3638u, 0x2Eu, 0x6C696166u,
  0x25206465u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3738u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3838u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3938u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3039u, 0x2Eu, 0x656D6F73u, 0x6E696874u, 0x61662067u, 0x64656C69u, 0xA21u, 0x20776F68u,
  0x20646964u, 0x20756F79u, 0x20746567u, 0x65726568u, 0xA3Fu, 0x74616877u, 0xA3F213Fu, 0,
  0x20746F6Eu, 0x72726F63u, 0xA746365u, 0, 0x6F727265u, 0xA2172u, (uintptr_t)&g_407000_bytes.b[2368], 0x405761u,
  (uintptr_t)&g_409000_bytes.b[248], (uintptr_t)&g_409000_bytes.b[328], 0xC0u, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, (uintptr_t)&g_409000_bytes.b[64], (uintptr_t)&g_407000_bytes.b[2440], 0x3u, (uintptr_t)&g_407000_bytes.b[244], 0, 0, 0,
  0x100u, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, (uintptr_t)&g_407000_bytes.b[2452], 0, 0, 0, 0, 0,
  (uintptr_t)&g_407000_bytes.b[248], 0, 0, 0xD4144EFFu, 0, 0xDu, 0x2B4u, 0x7A4Cu,
  0x644Cu, 0, 0xD4144EFFu, 0, 0x10u, 0x24u, 0x7D00u, 0x6700u,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, (uintptr_t)&g_409000_bytes.b[148], (uintptr_t)&g_407000_bytes.b[2388], 0, 0, 0x1u,
  (uintptr_t)&g_407000_bytes.b[2404], (uintptr_t)&g_407000_bytes.b[2412], 0, (uintptr_t)&g_409000_bytes.b[148], 0, 0, 0xFFFFFFFFu, 0,
  0x40u, (uintptr_t)&g_407000_bytes.b[2388], 0x5FB5u, 0x6446u, 0x65C5u, 0x18u, 0x80038003u, 0x79ACu,
  0x88u, 0x7A34u, 0x18u, 0x2348u, 0x234Cu, 0x2371u, 0x2377u, 0x4F76u,
  0x4F8Bu, 0x50E9u, 0x50ECu, 0x526Cu, 0x526Fu, 0x52AAu, 0x52ADu, 0x532Eu,
  0x5331u, 0x544Fu, 0x5452u, 0x5490u, 0x54B4u, 0x54B9u, 0x6020u, 0x605Bu,
  0x60C7u, 0x6103u, 0x612Eu, 0x61B6u, 0x61BBu, 0x61BEu, 0x61C1u, 0x622Cu,
  0x6234u, 0x629Cu, 0x62A4u, 0x641Fu, 0x642Fu, 0x1000u, 0x4F70u, 0x5FB5u,
  0x48Bu, 0x652Au, 0xA7u, 0, 0x1000u, 0x55B0u, 0x7865742Eu, 0x6E6D2474u,
  0, 0x65B0u, 0x21u, 0x7865742Eu, 0x782474u, 0x7000u, 0xF4u, 0x6164692Eu,
  0x35246174u, 0, 0x70F4u, 0x8u, 0x6330302Eu, 0x6766u, 0x70FCu, 0x4u,
  0x5452432Eu, 0x41435824u, 0, 0x7100u, 0x4u, 0x5452432Eu, 0x41435824u, 0x41u,
  0x7104u, 0x4u, 0x5452432Eu, 0x5A435824u, 0, 0x7108u, 0x4u, 0x5452432Eu,
  0x41495824u, 0, 0x710Cu, 0x4u, 0x5452432Eu, 0x41495824u, 0x41u, 0x7110u,
  0x4u, 0x5452432Eu, 0x41495824u, 0x43u, 0x7114u, 0x4u, 0x5452432Eu, 0x5A495824u,
  0, 0x7118u, 0x4u, 0x5452432Eu, 0x41505824u, 0, 0x711Cu, 0x4u,
  0x5452432Eu, 0x5A505824u, 0, 0x7120u, 0x4u, 0x5452432Eu, 0x41545824u, 0,
  0x7124u, 0x4u, 0x5452432Eu, 0x5A545824u, 0, 0x7128u, 0x818u, 0x6164722Eu,
  0x6174u, 0x7940u, 0x48u, 0x6164722Eu, 0x72246174u, 0, 0x7988u, 0xCu,
  0x6164722Eu, 0x73246174u, 0x74616478u, 0x61u, 0x7994u, 0xB8u, 0x6164722Eu, 0x76246174u,
  0x6D746C6Fu, 0x64u, 0x7A4Cu, 0x2D8u, 0x6164722Eu, 0x7A246174u, 0x62647A7Au, 0x67u,
  0x7D24u, 0x4u, 0x6374722Eu, 0x41414924u, 0, 0x7D28u, 0x4u, 0x6374722Eu,
  0x5A5A4924u, 0, 0x7D2Cu, 0x4u, 0x6374722Eu, 0x41415424u, 0, 0x7D30u,
  0x8u, 0x6374722Eu, 0x5A5A5424u, 0, 0x7D38u, 0xA1Cu, 0x6164782Eu, 0x78246174u,
  0, 0x8754u, 0x8Cu, 0x6164692Eu, 0x32246174u, 0, 0x87E0u, 0x14u,
  0x6164692Eu, 0x33246174u, 0, 0x87F4u, 0xF4u, 0x6164692Eu, 0x34246174u, 0,
  0x88E8u, 0x50Cu, 0x6164692Eu, 0x36246174u, 0, 0x9000u, 0x88u, 0x7461642Eu,
  0x61u, 0x9088u, 0xCu, 0x7461642Eu, 0x722461u, 0x9094u, 0x1Cu, 0x7461642Eu,
  0x73722461u, 0, 0x90B0u, 0x378u, 0x7373622Eu, 0, 0xA000u, 0x60u,
  0x7273722Eu, 0x31302463u, 0, 0xA060u, 0x180u, 0x7273722Eu, 0x32302463u, 0,
  0x20u, 0x812F32F8u, 0x411CD0D3u, 0x841883D5u, 0x329A5526u, 0xFB37FD9Fu, 0x6A269738u, 0xBC920704u,
  0xD4144EFFu, 0, 0, 0, 0, 0, 0xFFFFFFFFu, 0,
  0x401120u, 0, 0xFFFFFFFFu, 0, 0x401195u, 0, 0xFFFFFFFFu, 0,
  0x401217u, 0, 0, 0x401211u, 0xFFFFFFFFu, 0, 0x4012DAu, 0,
  0x4012A3u, 0x4012B3u, 0xFFFFFFFFu, 0x401326u, 0x401335u, 0, 0xFFFFFFFFu, 0,
  0x4014AEu, 0, 0, 0x401487u, 0xFFFFFFFFu, 0, 0x40155Cu, 0xFFFFFFFFu,
  0x40159Eu, 0x4015A2u, 0xFFFFFFFFu, 0x401616u, 0x40161Au, 0xFFFFFFFFu, 0x40168Eu, 0x401692u,
  0xFFFFFFFFu, 0x4016F4u, 0x4016F8u, 0xFFFFFFFFu, 0x401793u, 0x401797u, 0x5u, 0,
  0x401785u, 0xFFFFFFFFu, 0x401833u, 0x401837u, 0x7u, 0, 0x401825u, 0xFFFFFFFFu,
  0x4018B0u, 0x4018C6u, 0xFFFFFFFFu, 0x401939u, 0x40194Fu, 0xFFFFFFFFu, 0x4019BCu, 0x4019D2u,
  0xFFFFFFFFu, 0x401A3Du, 0x401A53u, 0xFFFFFFFFu, 0x401ABFu, 0x401AD5u, 0xFFFFFFFFu, 0x401AFAu,
  0x401B0Cu, 0xFFFFFFFFu, 0x401BA7u, 0x401BBDu, 0xFFFFFFFFu, 0x401BE2u, 0x401BF4u, 0xFFFFFFFFu,
  0, 0x401CDEu, 0x11u, 0x401CAEu, 0x401CC4u, 0xFFFFFFFFu, 0, 0x401D5Fu,
  0x13u, 0, 0x401D2Eu, 0xFFFFFFFFu, 0, 0x401E13u, 0x15u, 0,
  0x401E0Bu, 0x16u, 0x401DEBu, 0x401DF1u, 0xFFFFFFFFu, 0, 0x401E97u, 0x18u,
  0, 0x401E63u, 0xFFFFFFFFu, 0, 0x401F02u, 0xFFFFFFFFu, 0, 0x401F67u,
  0xFFFFFFFFu, 0, 0x403BD3u, 0xFFFFFFFFu, 0, 0x40208Fu, 0xFFFFFFFFu, 0x4020E2u,
  0x4020E8u, 0x1Eu, 0, 0x403C28u, 0xFFFFFFFFu, 0x4021BCu, 0x4021C2u, 0x20u,
  0, 0x4021ABu, 0x21u, 0, 0x403C36u, 0x22u, 0, 0x4021A3u,
  0xFFFFFFFFu, 0x402255u, 0x40225Bu, 0x24u, 0, 0x40224Du, 0x25u, 0,
  0x40222Fu, 0xFFFFFFFFu, 0x4022E2u, 0x4022E8u, 0x27u, 0, 0x4022D0u, 0x28u,
  0, 0x403CAFu, 0x29u, 0, 0x4022C8u, 0xFFFFFFFFu, 0x40238Eu, 0x402394u,
  0x2Bu, 0x40235Eu, 0x40236Eu, 0xFFFFFFFFu, 0x40240Fu, 0x402425u, 0xFFFFFFFFu, 0x4024B4u,
  0x4024BAu, 0xFFFFFFFFu, 0, 0x40255Bu, 0xFFFFFFFFu, 0x402608u, 0x40260Eu, 0x30u,
  0x4025DCu, 0x4025E2u, 0xFFFFFFFFu, 0, 0x4026DDu, 0x32u, 0, 0x4026D3u,
  0xFFFFFFFFu, 0, 0x402749u, 0xFFFFFFFFu, 0, 0x4027E4u, 0x35u, 0,
  0x4027C4u, 0xFFFFFFFFu, 0, 0x402884u, 0x37u, 0, 0x40287Au, 0xFFFFFFFFu,
  0x402919u, 0x40291Fu, 0xFFFFFFFFu, 0, 0x4029C0u, 0xFFFFFFFFu, 0x402A67u, 0x402A6Du,
  0x3Bu, 0x402A3Bu, 0x402A41u, 0xFFFFFFFFu, 0, 0x402B34u, 0x3Du, 0,
  0x402B2Au, 0xFFFFFFFFu, 0, 0x402B77u, 0xFFFFFFFFu, 0, 0x402C1Fu, 0x40u,
  0, 0x402BECu, 0xFFFFFFFFu, 0, 0x402C97u, 0x42u, 0, 0x402C8Du,
  0xFFFFFFFFu, 0x402CFFu, 0x402D05u, 0xFFFFFFFFu, 0, 0x402D7Bu, 0xFFFFFFFFu, 0x402E12u,
  0x402E18u, 0x46u, 0x402DF0u, 0x402DF6u, 0xFFFFFFFFu, 0, 0x402ED0u, 0x48u,
  0, 0x402E99u, 0xFFFFFFFFu, 0, 0x402F2Du, 0xFFFFFFFFu, 0, 0x402FC8u,
  0x4Bu, 0, 0x402FA8u, 0xFFFFFFFFu, 0, 0x403064u, 0x4Du, 0,
  0x40305Au, 0xFFFFFFFFu, 0, 0x4030FDu, 0xFFFFFFFFu, 0, 0x4031A7u, 0xFFFFFFFFu,
  0, 0x403226u, 0xFFFFFFFFu, 0, 0x4032F1u, 0x52u, 0, 0x4032B2u,
  0xFFFFFFFFu, 0, 0x4033B0u, 0x54u, 0, 0x403398u, 0xFFFFFFFFu, 0x40340Eu,
  0x403412u, 0xFFFFFFFFu, 0, 0x403458u, 0xFFFFFFFFu, 0, 0x4034C8u, 0xFFFFFFFFu,
  0, 0x4034F7u, 0xFFFFFFFFu, 0x40356Du, 0x403571u, 0xFFFFFFFFu, 0x40359Eu, 0x4035A5u,
  0xFFFFFFFFu, 0x403639u, 0x40363Fu, 0x5Cu, 0x403608u, 0x40360Eu, 0xFFFFFFFFu, 0x403735u,
  0x40373Bu, 0x5Eu, 0x40370Cu, 0x403712u, 0xFFFFFFFFu, 0x4037E3u, 0x4037E9u, 0x60u,
  0, 0x4037C8u, 0xFFFFFFFFu, 0x40388Au, 0x403890u, 0x62u, 0, 0x403874u,
  0xFFFFFFFFu, 0x403925u, 0x40392Bu, 0x64u, 0, 0x403908u, 0xFFFFFFFFu, 0x4039D2u,
  0x4039D8u, 0x66u, 0, 0x4039B5u, 0xFFFFFFFFu, 0x403A86u, 0x403A8Cu, 0x68u,
  0, 0x403A4Eu, 0x68u, 0, 0x403A77u, 0xFFFFFFFFu, 0x403B43u, 0x403B49u,
  0x6Bu, 0, 0x403B07u, 0x6Bu, 0, 0x403B37u, 0xFFFFFFFFu, 0x403D7Eu,
  0x403D91u, 0, 0, 0x403D65u, 0xFFFFFFFFu, 0x403E32u, 0x403E43u, 0,
  0, 0x403E15u, 0xFFFFFFFFu, 0x403F39u, 0x403F4Du, 0, 0, 0x403F1Fu,
  0x1u, 0, 0x403EE6u, 0, 0xFFFFFFFFu, 0x40403Eu, 0x40404Fu, 0,
  0, 0x40401Fu, 0x1u, 0, 0x403FE6u, 0, 0xFFFFFFFFu, 0x404119u,
  0x40412Eu, 0, 0, 0x4040FEu, 0x1u, 0, 0x4040E6u, 0,
  0xFFFFFFFFu, 0x4041FEu, 0x40420Fu, 0, 0, 0x4041DEu, 0x1u, 0,
  0x4041C6u, 0, 0xFFFFFFFFu, 0x40430Fu, 0x404324u, 0, 0, 0x4042F4u,
  0x1u, 0x4042BCu, 0x4042CDu, 0x2u, 0, 0x4042A1u, 0xFFFFFFFFu, 0x404434u,
  0x404445u, 0, 0, 0x404414u, 0x1u, 0x4043DCu, 0x4043EDu, 0x2u,
  0, 0x4043C1u, 0xFFFFFFFFu, 0x404552u, 0x404563u, 0, 0, 0x404537u,
  0x1u, 0x4044FCu, 0x404510u, 0x2u, 0, 0x4044E1u, 0xFFFFFFFFu, 0x404674u,
  0x404685u, 0, 0, 0x404659u, 0x1u, 0x404621u, 0x404632u, 0x2u,
  0, 0x404601u, 0xFFFFFFFFu, 0x404701u, 0x404707u, 0xFFFFFFFFu, 0x40476Eu, 0x404774u,
  0xFFFFFFFFu, 0x4047DBu, 0x4047E1u, 0xFFFFFFFFu, 0x404848u, 0x40484Eu, 0xFFFFFFFFu, 0x4048B5u,
  0x4048BBu, 0xFFFFFFFFu, 0x404922u, 0x404928u, 0xFFFFFFFFu, 0x40498Fu, 0x404995u, 0xFFFFFFFFu,
  0x4049FCu, 0x404A02u, 0xFFFFFFFFu, 0x404A69u, 0x404A6Fu, 0xFFFFFFFFu, 0x404AD6u, 0x404ADCu,
  0xFFFFFFFFu, 0x404E4Du, 0x404E62u, 0, 0, 0x404E3Du, 0x1u, 0,
  0x404E2Au, 0, 0xFFFFFFFFu, 0, 0x404F39u, 0, 0, 0x404F10u,
  0xFFFFFFFFu, 0, 0x404FC2u, 0, 0x404F95u, 0x404F9Bu, 0xFFFFFFFFu, 0,
  0x40509Eu, 0, 0x40506Fu, 0x405075u, 0x1u, 0, 0x405065u, 0,
  0xFFFFFFFFu, 0, 0x405156u, 0, 0x4050F6u, 0x4050FCu, 0, 0,
  0x405125u, 0, 0xFFFFFFFFu, 0, 0x4052DAu, 0, 0x4052B2u, 0x4052B8u,
  0x1u, 0, 0x405298u, 0x2u, 0x405272u, 0x405278u, 0x3u, 0,
  0x40525Au, 0x4u, 0x405206u, 0x40520Cu, 0xFFFFFFFFu, 0, 0x4053E8u, 0,
  0x4053C4u, 0x4053CAu, 0x1u, 0, 0x4053BEu, 0x2u, 0x405396u, 0x40539Cu,
  0x3u, 0, 0x405390u, 0x4u, 0x40533Fu, 0x405345u, 0x4u, 0,
  0x40536Eu, 0, 0xFFFFFFFFu, 0, 0x40553Du, 0, 0x405510u, 0x405516u,
  0x1u, 0x4054FEu, 0x405504u, 0x2u, 0x4054ECu, 0x4054F2u, 0x3u, 0x4054D8u,
  0x4054E0u, 0x4u, 0x4054C4u, 0x4054CCu, 0x5u, 0x4054A3u, 0x4054AEu, 0x6u,
  0x405483u, 0x405497u, 0xFFFFFFFFu, 0x404B9Bu, 0x404BAEu, 0, 0xFFFFFFFFu, 0x405704u,
  0x40570Au, 0, 0, 0x405680u, 0xFFFFFFFFu, 0x4065B0u, 0, 0x4065B8u,
  0x19930522u, 0x2u, (uintptr_t)&g_407000_bytes.b[5808], 0, 0, 0, 0, 0,
  0, 0, 0, 0, (uintptr_t)&g_407000_bytes.b[5876], 0x1u, (uintptr_t)&g_407000_bytes.b[5884], 0x1u,
  (uintptr_t)&g_409000_bytes.b[136], 0, 0xFFFFFFFFu, 0, 0x4u, 0, 0xFFFFFFFEu, 0,
  0xFFFFFFCCu, 0, 0xFFFFFFFEu, 0x405973u, 0x405987u, 0, 0xFFFFFFFEu, 0,
  0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0x405B82u, 0x405B95u, 0x87F4u, 0, 0,
  0x88FAu, 0x7000u, 0x882Cu, 0, 0, 0x89F8u, 0x7038u, 0x88D4u,
  0, 0, 0x8C34u, 0x70E0u, 0x8884u, 0, 0, 0x8C54u,
  0x7090u, 0x8874u, 0, 0, 0x8C76u, 0x7080u, 0x886Cu, 0,
  0, 0x8C96u, 0x7078u, 0x8860u, 0, 0, 0x8CB8u, 0x706Cu,
  0, 0, 0, 0, 0, 0x88E8u, 0x8DCCu, 0x8DB8u,
  0x8D9Cu, 0x8D7Eu, 0x8D62u, 0x8D4Eu, 0x8D38u, 0x8D1Eu, 0x8D08u, 0x8CF2u,
  0x8CD8u, 0x8DE0u, 0, 0x8974u, 0x89DEu, 0x8908u, 0x898Au, 0x89A0u,
  0x89B6u, 0x8952u, 0x893Cu, 0x892Au, 0x895Eu, 0x89D4u, 0x8916u, 0,
  0x8C2Cu, 0x8BBAu, 0, 0x8BA4u, 0, 0x8A60u, 0x8A9Cu, 0x8A46u,
  0, 0x8B6Cu, 0x8AB0u, 0x8BDAu, 0x8B62u, 0x8C12u, 0x8C20u, 0x8AECu,
  0x8B46u, 0x8A8Cu, 0x8ACAu, 0x8B0Eu, 0x8B30u, 0x8A7Au, 0x8B28u, 0x8BF6u,
  0x8A36u, 0x8B1Au, 0x8B76u, 0x8B54u, 0, 0x8B38u, 0x8A1Cu, 0x8A0Au,
  0x8BCAu, 0, 0x61520494u, 0x45657369u, 0x70656378u, 0x6E6F6974u, 0x454B0000u, 0x4C454E52u,
  0x642E3233u, 0x6C6Cu, 0x6C5F003Cu, 0x6A676E6Fu, 0x7865706Du, 0x340000u, 0x6378655Fu, 0x5F747065u,
  0x646E6168u, 0x3372656Cu, 0x3A0000u, 0x636F6C5Fu, 0x755F6C61u, 0x6E69776Eu, 0x3264u, 0x735F003Eu,
  0x6C5F6865u, 0x6A676E6Fu, 0x755F706Du, 0x6E69776Eu, 0x420064u, 0x7465735Fu, 0x33706D6Au, 0x10000u,
  0x7878435Fu, 0x6F726854u, 0x63784577u, 0x69747065u, 0x6E6Fu, 0x5F5F0010u, 0x46787843u, 0x656D6172u,
  0x646E6148u, 0x3372656Cu, 0x110000u, 0x78435F5Fu, 0x6E6F4C78u, 0x706D6A67u, 0x69776E55u, 0x646Eu,
  0x5F5F001Cu, 0x72727563u, 0x5F746E65u, 0x65637865u, 0x6F697470u, 0x1D006Eu, 0x75635F5Fu, 0x6E657272u,
  0x78655F74u, 0x74706563u, 0x5F6E6F69u, 0x746E6F63u, 0x747865u, 0x656D0048u, 0x7465736Du, 0x350000u,
  0x6378655Fu, 0x5F747065u, 0x646E6168u, 0x3472656Cu, 0x6D6F635Fu, 0x6E6F6Du, 0x55524356u, 0x4D49544Eu,
  0x30343145u, 0x6C6C642Eu, 0, 0x63615F5Fu, 0x695F7472u, 0x665F626Fu, 0x636E75u, 0x5F5F0003u,
  0x69647473u, 0x6F635F6Fu, 0x6E6F6D6Du, 0x7066765Fu, 0x746E6972u, 0x1D0066u, 0x6E6F635Fu, 0x6C6F7274u,
  0x735F7066u, 0x660000u, 0x62696C5Fu, 0x73735F6Du, 0x655F3265u, 0x705F7078u, 0x69636572u, 0x6573u,
  0x6C5F0068u, 0x5F6D6269u, 0x32657373u, 0x676F6C5Fu, 0x6572705Fu, 0x65736963u, 0x420000u, 0x6865735Fu,
  0x6C69665Fu, 0x5F726574u, 0x657865u, 0x735F0044u, 0x615F7465u, 0x745F7070u, 0x657079u, 0x5F5F002Eu,
  0x75746573u, 0x6D726573u, 0x65687461u, 0x7272u, 0x635F0019u, 0x69666E6Fu, 0x65727567u, 0x72616E5Fu,
  0x5F776F72u, 0x76677261u, 0x350000u, 0x696E695Fu, 0x6C616974u, 0x5F657A69u, 0x7272616Eu, 0x655F776Fu,
  0x7269766Eu, 0x656D6E6Fu, 0x746Eu, 0x675F002Au, 0x695F7465u, 0x6974696Eu, 0x6E5F6C61u, 0x6F727261u,
  0x6E655F77u, 0x6F726976u, 0x6E656D6Eu, 0x380074u, 0x696E695Fu, 0x72657474u, 0x39006Du, 0x696E695Fu,
  0x72657474u, 0x655F6Du, 0x78650058u, 0x7469u, 0x655F0025u, 0x746978u, 0x735F0054u, 0x665F7465u,
  0x65646F6Du, 0x50000u, 0x5F705F5Fu, 0x72615F5Fu, 0x6367u, 0x5F5F0006u, 0x5F5F5F70u, 0x76677261u,
  0x170000u, 0x7865635Fu, 0x7469u, 0x635F0016u, 0x6978655Fu, 0x3F0074u, 0x6765725Fu, 0x65747369u,
  0x68745F72u, 0x64616572u, 0x636F6C5Fu, 0x655F6C61u, 0x615F6578u, 0x69786574u, 0x61635F74u, 0x61626C6Cu,
  0x6B63u, 0x635F0008u, 0x69666E6Fu, 0x72687467u, 0x6C646165u, 0x6C61636Fu, 0x160065u, 0x7465735Fu,
  0x77656E5Fu, 0x646F6D5Fu, 0x10065u, 0x5F705F5Fu, 0x6D6F635Fu, 0x65646F6Du, 0x360000u, 0x696E695Fu,
  0x6C616974u, 0x5F657A69u, 0x78656E6Fu, 0x745F7469u, 0x656C6261u, 0x3E0000u, 0x6765725Fu, 0x65747369u,
  0x6E6F5F72u, 0x74697865u, 0x6E75665Fu, 0x6F697463u, 0x1F006Eu, 0x7472635Fu, 0x6574615Fu, 0x746978u,
  0x6574006Au, 0x6E696D72u, 0x657461u, 0x72660018u, 0x6565u, 0x2D697061u, 0x772D736Du, 0x632D6E69u,
  0x732D7472u, 0x6F696474u, 0x2D316C2Du, 0x2E302D31u, 0x6C6C64u, 0x2D697061u, 0x772D736Du, 0x632D6E69u,
  0x722D7472u, 0x69746E75u, 0x6C2D656Du, 0x2D312D31u, 0x6C642E30u, 0x7061006Cu, 0x736D2D69u, 0x6E69772Du,
  0x7472632Du, 0x74616D2Du, 0x316C2D68u, 0x302D312Du, 0x6C6C642Eu, 0x70610000u, 0x736D2D69u, 0x6E69772Du,
  0x7472632Du, 0x636F6C2Du, 0x2D656C61u, 0x312D316Cu, 0x642E302Du, 0x6C6Cu, 0x2D697061u, 0x772D736Du,
  0x632D6E69u, 0x682D7472u, 0x2D706165u, 0x312D316Cu, 0x642E302Du, 0x6C6Cu, 0x7551047Eu, 0x50797265u,
  0x6F667265u, 0x6E616D72u, 0x6F436563u, 0x65746E75u, 0x23C0072u, 0x43746547u, 0x65727275u, 0x7250746Eu,
  0x7365636Fu, 0x644973u, 0x65470240u, 0x72754374u, 0x746E6572u, 0x65726854u, 0x64496461u, 0x3130000u,
  0x53746547u, 0x65747379u, 0x6D69546Du, 0x46734165u, 0x54656C69u, 0x656D69u, 0x6E490391u, 0x61697469u,
  0x657A696Cu, 0x73694C53u, 0x61654874u, 0x3AD0064u, 0x65447349u, 0x67677562u, 0x72507265u, 0x6E657365u,
  0x5EA0074u, 0x61686E55u, 0x656C646Eu, 0x63784564u, 0x69747065u, 0x69466E6Fu, 0x7265746Cu, 0x5A80000u,
  0x55746553u, 0x6E61686Eu, 0x64656C64u, 0x65637845u, 0x6F697470u, 0x6C69466Eu, 0x726574u, 0x734903B5u,
  0x636F7250u, 0x6F737365u, 0x61654672u, 0x65727574u, 0x73657250u, 0x746E65u, 0x6547029Fu, 0x646F4D74u,
  0x48656C75u, 0x6C646E61u, 0x5765u, 0x6547023Bu, 0x72754374u, 0x746E6572u, 0x636F7250u, 0x737365u,
  0x655405C8u, 0x6E696D72u, 0x50657461u, 0x65636F72u, 0x7373u
} };
/* neverd.image: 0x409000 .. 0x409428 */
union g_409000_bytes_words g_409000_bytes = { .w = {
  0x9875u, 0xFFFFFFFFu, 0x1u, 0, 0xFFFFFFFFu, 0xFFFFFFFFu, 0x1u, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0xBB40E64Eu, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0x44BF19B1u, 0x1u, (uintptr_t)&g_407000_bytes.b[2076], 0, 0x482Eu, (uintptr_t)&g_407000_bytes.b[2076], 0, 0x56413F2Eu,
  0x65707974u, 0x666E695Fu, 0x40406Fu, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0
} };

/* neverd.entry: 0x401000 */
int32_t sub_401000(int32_t arg0) {
    return arg0;
}

/* neverd.entry: 0x401010 */
double sub_401010(int32_t arg0, int32_t arg1) {
    int64_t var_m8;
    __int128 v1;
    __int128 v2;

    v1 = _libm_sse2_log_precise((__int128)(uint64_t)((uint64_t)((uint32_t)(arg1)) << 32 | (uint64_t)((uint32_t)(arg0))));
    v2 = _libm_sse2_exp_precise(((unsigned __int128)((uint64_t)((int64_t)((unsigned __int128)v1 >> 64))) << 64 | (unsigned __int128)((uint64_t)(__builtin_bit_cast(uint64_t, (double)(__builtin_bit_cast(double, (uint64_t)((uint64_t)v1)) + __builtin_bit_cast(double, (uint64_t)((uint64_t)v1))))))));
    var_m8 = (int64_t)v2;
    return neverd_x87_narrow64(neverd_x87_extend64(__builtin_bit_cast(double, (int64_t)(var_m8))));
}

/* neverd.entry: 0x401040 */
int32_t sub_401040(int32_t arg0, int32_t arg1) {
    return (uint32_t)({ uint32_t neverd_atomic_value = (uint32_t)(uintptr_t)(arg1); __asm__ __volatile__("lock xaddl %0, (%1)" : "+r"(neverd_atomic_value) : "r"((uint32_t)(uintptr_t)((uint32_t)arg0)) : "memory", "cc"); neverd_atomic_value; }) + (uint32_t)arg1;
}

/* neverd.entry: 0x401060 */
int32_t sub_401060(void);

/* neverd.entry: 0x401070 */
int32_t sub_401070(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

/* neverd.entry: 0x4010A0 */
int32_t sub_4010A0(int32_t arg0, int32_t arg1, void* arg2) {
    RaiseException(0xC0000095, 0, 0, 0);
    *(int32_t *)((uint32_t)((uintptr_t)arg2)) = (uint32_t)arg1 + (uint32_t)arg0;
    return (uintptr_t)arg2;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4010C0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4010C0, 0x401130)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x407D38, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4010D6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x401120
 * registration.state_store[0]: store=0x4010E3, end=0x4010EA, level=0, width=4
 * registration.state_store[1]: store=0x4010FC, end=0x401103, level=-1, width=4
 */
void sub_4010C0(int32_t arg0, void* arg1) {
    uint32_t var_m20;
    __try {
        var_m20 = 1;
        sub_4013E0(arg0);
        var_m20 = 0;
    } __finally {
        /* finally handler @ 0x401120 */
        *(uint32_t *)((uint32_t)((uintptr_t)arg1)) = (0 - (uint32_t)(var_m20 != 0)) + 100;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x401130 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401130, 0x4011A5)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x407D48, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x401146, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x401195
 * registration.state_store[0]: store=0x401153, end=0x40115A, level=0, width=4
 * registration.state_store[1]: store=0x401171, end=0x401178, level=-1, width=4
 */
void sub_401130(int32_t arg0, int32_t arg1, void* arg2) {
    uint32_t var_m20;
    __try {
        var_m20 = 1;
        sub_401400((void*)(uintptr_t)(arg0), (void*)(uintptr_t)(arg1), 0);
        var_m20 = 0;
    } __finally {
        /* finally handler @ 0x401195 */
        *(uint32_t *)((uint32_t)((uintptr_t)arg2)) = (0 - (uint32_t)(var_m20 != 0)) + 100;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4011B0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4011B0, 0x401237)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x407D58, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4011C6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x401217
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x401211
 * registration.state_store[0]: store=0x4011D3, end=0x4011DA, level=0, width=4
 * registration.state_store[1]: store=0x4011DA, end=0x4011E1, level=1, width=4
 * registration.state_store[2]: store=0x4011F7, end=0x4011FE, level=0, width=4
 * registration.state_store[3]: store=0x401203, end=0x40120A, level=-1, width=4
 */
int32_t sub_4011B0(int32_t arg0, void* arg1) {
    uint32_t var_m34;
    uint32_t var_m30;
    uint32_t var_m2C;
    uint32_t t21_2;
    uint32_t t21_4;
    uint32_t t21_6;

    __try {
        __try {
            t21_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_2 + 1;
            var_m2C = 0;
            var_m30 = 0;
            var_m34 = 0;
            RaiseException(0xC0000095, var_m34, var_m30, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m2C);
        } __finally {
            /* finally handler @ 0x401211 */
            t21_4 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_4 + 1;
        }
    } __finally {
        /* finally handler @ 0x401217 */
        t21_6 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_6 + 1;
        _longjmpex((int32_t *)arg0, 1);
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x401240 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401240, 0x4012E0)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x407D70, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x401256, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x4012DA
 * registration.scope[1]: except, enclosing=0, filter=0x4012A3, handler=0x4012B3
 * registration.state_store[0]: store=0x401266, end=0x40126D, level=0, width=4
 * registration.state_store[1]: store=0x40126D, end=0x401274, level=1, width=4
 * registration.state_store[2]: store=0x40127F, end=0x401286, level=0, width=4
 * registration.state_store[3]: store=0x401286, end=0x40128D, level=-1, width=4
 */
void sub_401240(int32_t arg0, void* arg1) {
    uint32_t t18_10;
    uint32_t t18_14;

    __try {
        __try {
            sub_4013E0(arg0);
        } __except (GetExceptionCode() == arg0) {
            t18_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_10 + 1;
            return;
        }
    } __finally {
        /* finally handler @ 0x4012DA */
        t18_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_14 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4012E0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4012E0, 0x401359)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x407D88, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4012F6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x401326, handler=0x401335
 * registration.state_store[0]: store=0x401306, end=0x40130D, level=0, width=4
 * registration.state_store[1]: store=0x40133E, end=0x401345, level=-1, width=4
 */
void sub_4012E0(void* arg0) {
    uint32_t var_m34;
    uint32_t var_m30;
    uint32_t var_m2C;
    uint32_t t22_2;
    uint32_t t22_7;
    uint32_t t22_8;
    int32_t v8;

    __try {
        t22_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t22_2 + 5;
        var_m2C = 0;
        var_m30 = 0;
        var_m34 = 0;
        RaiseException(0xC0000095, var_m34, var_m30, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m2C);
        v8 = (uintptr_t)arg0;
    } __except (sub_401390(GetExceptionInformation(), (void*)(uintptr_t)(arg0))) {
        t22_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t22_7 + 7;
        v8 = (uintptr_t)arg0;
    }
    t22_8 = *(uint32_t *)((uint32_t)v8);
    *(int32_t *)((uint32_t)v8) = t22_8 + 9;
    return;
}

/* neverd.entry: 0x401360 */
int32_t sub_401360(void* arg0, void* arg1) {
    uint32_t t5_1;

    t5_1 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
    if (*(int32_t *)t5_1 == 0xC0000001 && (uint8_t)(*(int8_t *)(t5_1 + 4) & 0x10) == 0) {
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = *(uint32_t *)((uint32_t)((uintptr_t)arg1)) + 0xB;
        return 1;
    }
    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = *(uint32_t *)((uint32_t)((uintptr_t)arg1)) + 0xD;
    return 0;
}

/* neverd.entry: 0x401390 */
int32_t sub_401390(void* arg0, void* arg1) {
    uint32_t t10_2;
    int32_t t10_3;

    t10_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
    t10_3 = *(int32_t *)t10_2;
    if (t10_3 == 0xC0000095) {
        if ((uint8_t)(*(int8_t *)(t10_2 + 4) & 0x10) == 0) {
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = *(uint32_t *)((uint32_t)((uintptr_t)arg1)) + 0x11;
            RaiseException(0xC0000001, 0, 0, 0);
        }
    } else {
        if (t10_3 == 0xC0000001 && *(int8_t *)(t10_2 + 4) & 0x10) {
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = *(uint32_t *)((uint32_t)((uintptr_t)arg1)) + 0x13;
            return 0;
        }
    }
    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = *(uint32_t *)((uint32_t)((uintptr_t)arg1)) + 0x17;
    return 1;
}

/* neverd.entry: 0x4013E0 */
void sub_4013E0(int32_t arg0) {
    RaiseException(arg0, 0, 0, 0);
    return;
}

/* neverd.entry: 0x401400 */
int32_t sub_401400(void* arg0, void* arg1, int32_t arg2) {
    uint32_t t29_2;
    uint32_t t29_4;
    uint32_t v1;
    uint32_t v30_0;

    if ((uint8_t)arg2) {
        t29_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        v30_0 = sub_401040((uintptr_t)arg1, 0);
        v1 = v30_0 + t29_2;
        *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = v1;
        return v1;
    }
    t29_4 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + t29_4;
    return (uintptr_t)arg0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x401440 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401440, 0x4014B4)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x407D98, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x401456, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x4014AE
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x401487
 * registration.state_store[0]: store=0x401466, end=0x40146D, level=0, width=4
 * registration.state_store[1]: store=0x40146D, end=0x401474, level=1, width=4
 * registration.state_store[2]: store=0x401479, end=0x401480, level=0, width=4
 */
void sub_401440(void* arg0) {
    uint32_t t17_2;
    uint32_t t17_4;
    uint32_t t17_9;

    #if defined(__clang__) && defined(_MSC_VER)
    { volatile unsigned char __neverd_seh_cleaned = 0;
    #endif
    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) return;
        #endif
        __try {
            t17_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_2 + 1;
        } __finally {
            /* finally handler @ 0x401487 */
            t17_4 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_4 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            return;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __finally {
        /* finally handler @ 0x4014AE */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_cleaned) {
            __neverd_seh_cleaned = 1;
        #endif
        t17_9 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_9 + 1;
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4014C0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4014C0, 0x403D10)
 * highir.structured_regions=110, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x407DB0, try_level_offset=-4, entry_level=-1, install=0x4014D4, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x40155C
 * registration.scope[1]: except, enclosing=-1, filter=0x40159E, handler=0x4015A2
 * registration.scope[2]: except, enclosing=-1, filter=0x401616, handler=0x40161A
 * registration.scope[3]: except, enclosing=-1, filter=0x40168E, handler=0x401692
 * registration.scope[4]: except, enclosing=-1, filter=0x4016F4, handler=0x4016F8
 * registration.scope[5]: except, enclosing=-1, filter=0x401793, handler=0x401797
 * registration.scope[6]: finally, enclosing=5, filter=0x0, handler=0x401785
 * registration.scope[7]: except, enclosing=-1, filter=0x401833, handler=0x401837
 * registration.scope[8]: finally, enclosing=7, filter=0x0, handler=0x401825
 * registration.scope[9]: except, enclosing=-1, filter=0x4018B0, handler=0x4018C6
 * registration.scope[10]: except, enclosing=-1, filter=0x401939, handler=0x40194F
 * registration.scope[11]: except, enclosing=-1, filter=0x4019BC, handler=0x4019D2
 * registration.scope[12]: except, enclosing=-1, filter=0x401A3D, handler=0x401A53
 * registration.scope[13]: except, enclosing=-1, filter=0x401ABF, handler=0x401AD5
 * registration.scope[14]: except, enclosing=-1, filter=0x401AFA, handler=0x401B0C
 * registration.scope[15]: except, enclosing=-1, filter=0x401BA7, handler=0x401BBD
 * registration.scope[16]: except, enclosing=-1, filter=0x401BE2, handler=0x401BF4
 * registration.scope[17]: finally, enclosing=-1, filter=0x0, handler=0x401CDE
 * registration.scope[18]: except, enclosing=17, filter=0x401CAE, handler=0x401CC4
 * registration.scope[19]: finally, enclosing=-1, filter=0x0, handler=0x401D5F
 * registration.scope[20]: finally, enclosing=19, filter=0x0, handler=0x401D2E
 * registration.scope[21]: finally, enclosing=-1, filter=0x0, handler=0x401E13
 * registration.scope[22]: finally, enclosing=21, filter=0x0, handler=0x401E0B
 * registration.scope[23]: except, enclosing=22, filter=0x401DEB, handler=0x401DF1
 * registration.scope[24]: finally, enclosing=-1, filter=0x0, handler=0x401E97
 * registration.scope[25]: finally, enclosing=24, filter=0x0, handler=0x401E63
 * registration.scope[26]: finally, enclosing=-1, filter=0x0, handler=0x401F02
 * registration.scope[27]: finally, enclosing=-1, filter=0x0, handler=0x401F67
 * registration.scope[28]: finally, enclosing=-1, filter=0x0, handler=0x403BD3
 * registration.scope[29]: finally, enclosing=-1, filter=0x0, handler=0x40208F
 * registration.scope[30]: except, enclosing=-1, filter=0x4020E2, handler=0x4020E8
 * registration.scope[31]: finally, enclosing=30, filter=0x0, handler=0x403C28
 * registration.scope[32]: except, enclosing=-1, filter=0x4021BC, handler=0x4021C2
 * registration.scope[33]: finally, enclosing=32, filter=0x0, handler=0x4021AB
 * registration.scope[34]: finally, enclosing=33, filter=0x0, handler=0x403C36
 * registration.scope[35]: finally, enclosing=34, filter=0x0, handler=0x4021A3
 * registration.scope[36]: except, enclosing=-1, filter=0x402255, handler=0x40225B
 * registration.scope[37]: finally, enclosing=36, filter=0x0, handler=0x40224D
 * registration.scope[38]: finally, enclosing=37, filter=0x0, handler=0x40222F
 * registration.scope[39]: except, enclosing=-1, filter=0x4022E2, handler=0x4022E8
 * registration.scope[40]: finally, enclosing=39, filter=0x0, handler=0x4022D0
 * registration.scope[41]: finally, enclosing=40, filter=0x0, handler=0x403CAF
 * registration.scope[42]: finally, enclosing=41, filter=0x0, handler=0x4022C8
 * registration.scope[43]: except, enclosing=-1, filter=0x40238E, handler=0x402394
 * registration.scope[44]: except, enclosing=43, filter=0x40235E, handler=0x40236E
 * registration.scope[45]: except, enclosing=-1, filter=0x40240F, handler=0x402425
 * registration.scope[46]: except, enclosing=-1, filter=0x4024B4, handler=0x4024BA
 * registration.scope[47]: finally, enclosing=-1, filter=0x0, handler=0x40255B
 * registration.scope[48]: except, enclosing=-1, filter=0x402608, handler=0x40260E
 * registration.scope[49]: except, enclosing=48, filter=0x4025DC, handler=0x4025E2
 * registration.scope[50]: finally, enclosing=-1, filter=0x0, handler=0x4026DD
 * registration.scope[51]: finally, enclosing=50, filter=0x0, handler=0x4026D3
 * registration.scope[52]: finally, enclosing=-1, filter=0x0, handler=0x402749
 * registration.scope[53]: finally, enclosing=-1, filter=0x0, handler=0x4027E4
 * registration.scope[54]: finally, enclosing=53, filter=0x0, handler=0x4027C4
 * registration.scope[55]: finally, enclosing=-1, filter=0x0, handler=0x402884
 * registration.scope[56]: finally, enclosing=55, filter=0x0, handler=0x40287A
 * registration.scope[57]: except, enclosing=-1, filter=0x402919, handler=0x40291F
 * registration.scope[58]: finally, enclosing=-1, filter=0x0, handler=0x4029C0
 * registration.scope[59]: except, enclosing=-1, filter=0x402A67, handler=0x402A6D
 * registration.scope[60]: except, enclosing=59, filter=0x402A3B, handler=0x402A41
 * registration.scope[61]: finally, enclosing=-1, filter=0x0, handler=0x402B34
 * registration.scope[62]: finally, enclosing=61, filter=0x0, handler=0x402B2A
 * registration.scope[63]: finally, enclosing=-1, filter=0x0, handler=0x402B77
 * registration.scope[64]: finally, enclosing=-1, filter=0x0, handler=0x402C1F
 * registration.scope[65]: finally, enclosing=64, filter=0x0, handler=0x402BEC
 * registration.scope[66]: finally, enclosing=-1, filter=0x0, handler=0x402C97
 * registration.scope[67]: finally, enclosing=66, filter=0x0, handler=0x402C8D
 * registration.scope[68]: except, enclosing=-1, filter=0x402CFF, handler=0x402D05
 * registration.scope[69]: finally, enclosing=-1, filter=0x0, handler=0x402D7B
 * registration.scope[70]: except, enclosing=-1, filter=0x402E12, handler=0x402E18
 * registration.scope[71]: except, enclosing=70, filter=0x402DF0, handler=0x402DF6
 * registration.scope[72]: finally, enclosing=-1, filter=0x0, handler=0x402ED0
 * registration.scope[73]: finally, enclosing=72, filter=0x0, handler=0x402E99
 * registration.scope[74]: finally, enclosing=-1, filter=0x0, handler=0x402F2D
 * registration.scope[75]: finally, enclosing=-1, filter=0x0, handler=0x402FC8
 * registration.scope[76]: finally, enclosing=75, filter=0x0, handler=0x402FA8
 * registration.scope[77]: finally, enclosing=-1, filter=0x0, handler=0x403064
 * registration.scope[78]: finally, enclosing=77, filter=0x0, handler=0x40305A
 * registration.scope[79]: finally, enclosing=-1, filter=0x0, handler=0x4030FD
 * registration.scope[80]: finally, enclosing=-1, filter=0x0, handler=0x4031A7
 * registration.scope[81]: finally, enclosing=-1, filter=0x0, handler=0x403226
 * registration.scope[82]: finally, enclosing=-1, filter=0x0, handler=0x4032F1
 * registration.scope[83]: finally, enclosing=82, filter=0x0, handler=0x4032B2
 * registration.scope[84]: finally, enclosing=-1, filter=0x0, handler=0x4033B0
 * registration.scope[85]: finally, enclosing=84, filter=0x0, handler=0x403398
 * registration.scope[86]: except, enclosing=-1, filter=0x40340E, handler=0x403412
 * registration.scope[87]: finally, enclosing=-1, filter=0x0, handler=0x403458
 * registration.scope[88]: finally, enclosing=-1, filter=0x0, handler=0x4034C8
 * registration.scope[89]: finally, enclosing=-1, filter=0x0, handler=0x4034F7
 * registration.scope[90]: except, enclosing=-1, filter=0x40356D, handler=0x403571
 * registration.scope[91]: except, enclosing=-1, filter=0x40359E, handler=0x4035A5
 * registration.scope[92]: except, enclosing=-1, filter=0x403639, handler=0x40363F
 * registration.scope[93]: except, enclosing=92, filter=0x403608, handler=0x40360E
 * registration.scope[94]: except, enclosing=-1, filter=0x403735, handler=0x40373B
 * registration.scope[95]: except, enclosing=94, filter=0x40370C, handler=0x403712
 * registration.scope[96]: except, enclosing=-1, filter=0x4037E3, handler=0x4037E9
 * registration.scope[97]: finally, enclosing=96, filter=0x0, handler=0x4037C8
 * registration.scope[98]: except, enclosing=-1, filter=0x40388A, handler=0x403890
 * registration.scope[99]: finally, enclosing=98, filter=0x0, handler=0x403874
 * registration.scope[100]: except, enclosing=-1, filter=0x403925, handler=0x40392B
 * registration.scope[101]: finally, enclosing=100, filter=0x0, handler=0x403908
 * registration.scope[102]: except, enclosing=-1, filter=0x4039D2, handler=0x4039D8
 * registration.scope[103]: finally, enclosing=102, filter=0x0, handler=0x4039B5
 * registration.scope[104]: except, enclosing=-1, filter=0x403A86, handler=0x403A8C
 * registration.scope[105]: finally, enclosing=104, filter=0x0, handler=0x403A4E
 * registration.scope[106]: finally, enclosing=104, filter=0x0, handler=0x403A77
 * registration.scope[107]: except, enclosing=-1, filter=0x403B43, handler=0x403B49
 * registration.scope[108]: finally, enclosing=107, filter=0x0, handler=0x403B07
 * registration.scope[109]: finally, enclosing=107, filter=0x0, handler=0x403B37
 * registration.state_store[0]: store=0x40151E, end=0x401525, level=0, width=4
 * registration.state_store[1]: store=0x401534, end=0x40153B, level=-1, width=4
 * registration.state_store[2]: store=0x40158C, end=0x401593, level=1, width=4
 * registration.state_store[3]: store=0x4015AC, end=0x4015B3, level=-1, width=4
 * registration.state_store[4]: store=0x4015EA, end=0x4015F1, level=2, width=4
 * registration.state_store[5]: store=0x40160A, end=0x401611, level=-1, width=4
 * registration.state_store[6]: store=0x401624, end=0x40162B, level=-1, width=4
 * registration.state_store[7]: store=0x401662, end=0x401669, level=3, width=4
 * registration.state_store[8]: store=0x401682, end=0x401689, level=-1, width=4
 * registration.state_store[9]: store=0x40169C, end=0x4016A3, level=-1, width=4
 * registration.state_store[10]: store=0x4016DA, end=0x4016E1, level=4, width=4
 * registration.state_store[11]: store=0x401702, end=0x401709, level=-1, width=4
 * registration.state_store[12]: store=0x401740, end=0x401747, level=5, width=4
 * registration.state_store[13]: store=0x401748, end=0x40174F, level=6, width=4
 * registration.state_store[14]: store=0x40176F, end=0x401776, level=5, width=4
 * registration.state_store[15]: store=0x4017AA, end=0x4017B1, level=-1, width=4
 * registration.state_store[16]: store=0x4017E8, end=0x4017EF, level=7, width=4
 * registration.state_store[17]: store=0x4017F0, end=0x4017F7, level=8, width=4
 * registration.state_store[18]: store=0x40180F, end=0x401816, level=7, width=4
 * registration.state_store[19]: store=0x40184A, end=0x401851, level=-1, width=4
 * registration.state_store[20]: store=0x401888, end=0x40188F, level=9, width=4
 * registration.state_store[21]: store=0x4018A4, end=0x4018AB, level=-1, width=4
 * registration.state_store[22]: store=0x4018D0, end=0x4018D7, level=-1, width=4
 * registration.state_store[23]: store=0x40190E, end=0x401915, level=10, width=4
 * registration.state_store[24]: store=0x40192D, end=0x401934, level=-1, width=4
 * registration.state_store[25]: store=0x401959, end=0x401960, level=-1, width=4
 * registration.state_store[26]: store=0x401997, end=0x40199E, level=11, width=4
 * registration.state_store[27]: store=0x4019B0, end=0x4019B7, level=-1, width=4
 * registration.state_store[28]: store=0x4019DC, end=0x4019E3, level=-1, width=4
 * registration.state_store[29]: store=0x401A1A, end=0x401A21, level=12, width=4
 * registration.state_store[30]: store=0x401A31, end=0x401A38, level=-1, width=4
 * registration.state_store[31]: store=0x401A5D, end=0x401A64, level=-1, width=4
 * registration.state_store[32]: store=0x401A9B, end=0x401AA2, level=13, width=4
 * registration.state_store[33]: store=0x401AB0, end=0x401AB7, level=-1, width=4
 * registration.state_store[34]: store=0x401ADC, end=0x401AE3, level=14, width=4
 * registration.state_store[35]: store=0x401AEE, end=0x401AF5, level=-1, width=4
 * registration.state_store[36]: store=0x401B3B, end=0x401B42, level=-1, width=4
 * registration.state_store[37]: store=0x401B42, end=0x401B49, level=-1, width=4
 * registration.state_store[38]: store=0x401B80, end=0x401B87, level=15, width=4
 * registration.state_store[39]: store=0x401B98, end=0x401B9F, level=-1, width=4
 * registration.state_store[40]: store=0x401BC4, end=0x401BCB, level=16, width=4
 * registration.state_store[41]: store=0x401BD6, end=0x401BDD, level=-1, width=4
 * registration.state_store[42]: store=0x401C23, end=0x401C2A, level=-1, width=4
 * registration.state_store[43]: store=0x401C2A, end=0x401C31, level=-1, width=4
 * registration.state_store[44]: store=0x401C68, end=0x401C6F, level=17, width=4
 * registration.state_store[45]: store=0x401C70, end=0x401C77, level=18, width=4
 * registration.state_store[46]: store=0x401C85, end=0x401C8C, level=17, width=4
 * registration.state_store[47]: store=0x401C8D, end=0x401C94, level=-1, width=4
 * registration.state_store[48]: store=0x401D08, end=0x401D0F, level=19, width=4
 * registration.state_store[49]: store=0x401D10, end=0x401D17, level=20, width=4
 * registration.state_store[50]: store=0x401D20, end=0x401D27, level=19, width=4
 * registration.state_store[51]: store=0x401D89, end=0x401D90, level=21, width=4
 * registration.state_store[52]: store=0x401D91, end=0x401D98, level=22, width=4
 * registration.state_store[53]: store=0x401D99, end=0x401DA0, level=23, width=4
 * registration.state_store[54]: store=0x401DB5, end=0x401DBC, level=22, width=4
 * registration.state_store[55]: store=0x401DBD, end=0x401DC4, level=21, width=4
 * registration.state_store[56]: store=0x401DCA, end=0x401DD1, level=-1, width=4
 * registration.state_store[57]: store=0x401E3D, end=0x401E44, level=24, width=4
 * registration.state_store[58]: store=0x401E45, end=0x401E4C, level=25, width=4
 * registration.state_store[59]: store=0x401E55, end=0x401E5C, level=24, width=4
 * registration.state_store[60]: store=0x401E6E, end=0x401E75, level=24, width=4
 * registration.state_store[61]: store=0x401E76, end=0x401E7D, level=-1, width=4
 * registration.state_store[62]: store=0x401EC1, end=0x401EC8, level=26, width=4
 * registration.state_store[63]: store=0x401EE1, end=0x401EE8, level=-1, width=4
 * registration.state_store[64]: store=0x401F2C, end=0x401F33, level=27, width=4
 * registration.state_store[65]: store=0x402154, end=0x40215B, level=32, width=4
 * registration.state_store[66]: store=0x40215C, end=0x402163, level=33, width=4
 * registration.state_store[67]: store=0x402164, end=0x40216B, level=34, width=4
 * registration.state_store[68]: store=0x40216C, end=0x402173, level=35, width=4
 * registration.state_store[69]: store=0x402185, end=0x40218C, level=34, width=4
 * registration.state_store[70]: store=0x402192, end=0x402199, level=33, width=4
 * registration.state_store[71]: store=0x402238, end=0x40223F, level=36, width=4
 * registration.state_store[72]: store=0x4022D9, end=0x4022E0, level=-1, width=4
 * registration.state_store[73]: store=0x4022F2, end=0x4022F9, level=-1, width=4
 * registration.state_store[74]: store=0x402339, end=0x402340, level=43, width=4
 * registration.state_store[75]: store=0x402341, end=0x402348, level=44, width=4
 * registration.state_store[76]: store=0x40237A, end=0x402381, level=43, width=4
 * registration.state_store[77]: store=0x402382, end=0x402389, level=-1, width=4
 * registration.state_store[78]: store=0x4023A0, end=0x4023A7, level=-1, width=4
 * registration.state_store[79]: store=0x4023DE, end=0x4023E5, level=45, width=4
 * registration.state_store[80]: store=0x402403, end=0x40240A, level=-1, width=4
 * registration.state_store[81]: store=0x40242F, end=0x402436, level=-1, width=4
 * registration.state_store[82]: store=0x40248D, end=0x402494, level=46, width=4
 * registration.state_store[83]: store=0x40249A, end=0x4024A1, level=-1, width=4
 * registration.state_store[84]: store=0x4024AB, end=0x4024B2, level=-1, width=4
 * registration.state_store[85]: store=0x4024C3, end=0x4024CA, level=-1, width=4
 * registration.state_store[86]: store=0x40251D, end=0x402524, level=47, width=4
 * registration.state_store[87]: store=0x402542, end=0x402549, level=-1, width=4
 * registration.state_store[88]: store=0x4025AD, end=0x4025B4, level=48, width=4
 * registration.state_store[89]: store=0x4025B5, end=0x4025BC, level=49, width=4
 * registration.state_store[90]: store=0x4025C2, end=0x4025C9, level=-1, width=4
 * registration.state_store[91]: store=0x4025D3, end=0x4025DA, level=48, width=4
 * registration.state_store[92]: store=0x4025EE, end=0x4025F5, level=48, width=4
 * registration.state_store[93]: store=0x4025FF, end=0x402606, level=-1, width=4
 * registration.state_store[94]: store=0x402617, end=0x40261E, level=-1, width=4
 * registration.state_store[95]: store=0x402676, end=0x40267D, level=50, width=4
 * registration.state_store[96]: store=0x40267E, end=0x402685, level=51, width=4
 * registration.state_store[97]: store=0x4026A3, end=0x4026AA, level=50, width=4
 * registration.state_store[98]: store=0x4026B6, end=0x4026BD, level=-1, width=4
 * registration.state_store[99]: store=0x40272A, end=0x402731, level=52, width=4
 * registration.state_store[100]: store=0x40273B, end=0x402742, level=-1, width=4
 * registration.state_store[101]: store=0x40279D, end=0x4027A4, level=53, width=4
 * registration.state_store[102]: store=0x4027A5, end=0x4027AC, level=54, width=4
 * registration.state_store[103]: store=0x4027B6, end=0x4027BD, level=53, width=4
 * registration.state_store[104]: store=0x402840, end=0x402847, level=55, width=4
 * registration.state_store[105]: store=0x402848, end=0x40284F, level=56, width=4
 * registration.state_store[106]: store=0x402859, end=0x402860, level=55, width=4
 * registration.state_store[107]: store=0x40286C, end=0x402873, level=-1, width=4
 * registration.state_store[108]: store=0x4028DD, end=0x4028E4, level=57, width=4
 * registration.state_store[109]: store=0x4028EA, end=0x4028F1, level=-1, width=4
 * registration.state_store[110]: store=0x402910, end=0x402917, level=-1, width=4
 * registration.state_store[111]: store=0x402928, end=0x40292F, level=-1, width=4
 * registration.state_store[112]: store=0x40296E, end=0x402975, level=58, width=4
 * registration.state_store[113]: store=0x4029A8, end=0x4029AF, level=-1, width=4
 * registration.state_store[114]: store=0x4029F9, end=0x402A00, level=59, width=4
 * registration.state_store[115]: store=0x402A01, end=0x402A08, level=60, width=4
 * registration.state_store[116]: store=0x402A0E, end=0x402A15, level=-1, width=4
 * registration.state_store[117]: store=0x402A32, end=0x402A39, level=59, width=4
 * registration.state_store[118]: store=0x402A4D, end=0x402A54, level=59, width=4
 * registration.state_store[119]: store=0x402A5E, end=0x402A65, level=-1, width=4
 * registration.state_store[120]: store=0x402A76, end=0x402A7D, level=-1, width=4
 * registration.state_store[121]: store=0x402AB9, end=0x402AC0, level=61, width=4
 * registration.state_store[122]: store=0x402AC1, end=0x402AC8, level=62, width=4
 * registration.state_store[123]: store=0x402AFB, end=0x402B02, level=61, width=4
 * registration.state_store[124]: store=0x402B0E, end=0x402B15, level=-1, width=4
 * registration.state_store[125]: store=0x402B61, end=0x402B68, level=63, width=4
 * registration.state_store[126]: store=0x402B69, end=0x402B70, level=-1, width=4
 * registration.state_store[127]: store=0x402BC3, end=0x402BCA, level=64, width=4
 * registration.state_store[128]: store=0x402BCB, end=0x402BD2, level=65, width=4
 * registration.state_store[129]: store=0x402BDE, end=0x402BE5, level=64, width=4
 * registration.state_store[130]: store=0x402C5C, end=0x402C63, level=66, width=4
 * registration.state_store[131]: store=0x402C64, end=0x402C6B, level=67, width=4
 * registration.state_store[132]: store=0x402C6C, end=0x402C73, level=66, width=4
 * registration.state_store[133]: store=0x402C7F, end=0x402C86, level=-1, width=4
 * registration.state_store[134]: store=0x402CEB, end=0x402CF2, level=68, width=4
 * registration.state_store[135]: store=0x402CF3, end=0x402CFA, level=-1, width=4
 * registration.state_store[136]: store=0x402D0B, end=0x402D12, level=-1, width=4
 * registration.state_store[137]: store=0x402D60, end=0x402D67, level=69, width=4
 * registration.state_store[138]: store=0x402DD4, end=0x402DDB, level=70, width=4
 * registration.state_store[139]: store=0x402DDC, end=0x402DE3, level=71, width=4
 * registration.state_store[140]: store=0x402DE4, end=0x402DEB, level=-1, width=4
 * registration.state_store[141]: store=0x402E02, end=0x402E09, level=70, width=4
 * registration.state_store[142]: store=0x402E21, end=0x402E28, level=-1, width=4
 * registration.state_store[143]: store=0x402E76, end=0x402E7D, level=72, width=4
 * registration.state_store[144]: store=0x402E7E, end=0x402E85, level=73, width=4
 * registration.state_store[145]: store=0x402EAA, end=0x402EB1, level=-1, width=4
 * registration.state_store[146]: store=0x402F0F, end=0x402F16, level=74, width=4
 * registration.state_store[147]: store=0x402F1F, end=0x402F26, level=-1, width=4
 * registration.state_store[148]: store=0x402F82, end=0x402F89, level=75, width=4
 * registration.state_store[149]: store=0x402F8A, end=0x402F91, level=76, width=4
 * registration.state_store[150]: store=0x402F9A, end=0x402FA1, level=75, width=4
 * registration.state_store[151]: store=0x403021, end=0x403028, level=77, width=4
 * registration.state_store[152]: store=0x403029, end=0x403030, level=78, width=4
 * registration.state_store[153]: store=0x403039, end=0x403040, level=77, width=4
 * registration.state_store[154]: store=0x40304C, end=0x403053, level=-1, width=4
 * registration.state_store[155]: store=0x4030AF, end=0x4030B6, level=79, width=4
 * registration.state_store[156]: store=0x4030D5, end=0x4030DC, level=-1, width=4
 * registration.state_store[157]: store=0x40312F, end=0x403136, level=80, width=4
 * registration.state_store[158]: store=0x40316A, end=0x403171, level=-1, width=4
 * registration.state_store[159]: store=0x4031D9, end=0x4031E0, level=81, width=4
 * registration.state_store[160]: store=0x4031FE, end=0x403205, level=-1, width=4
 * registration.state_store[161]: store=0x403258, end=0x40325F, level=82, width=4
 * registration.state_store[162]: store=0x403267, end=0x40326E, level=83, width=4
 * registration.state_store[163]: store=0x40328D, end=0x403294, level=82, width=4
 * registration.state_store[164]: store=0x4032C9, end=0x4032D0, level=-1, width=4
 * registration.state_store[165]: store=0x403323, end=0x40332A, level=84, width=4
 * registration.state_store[166]: store=0x403332, end=0x403339, level=85, width=4
 * registration.state_store[167]: store=0x403358, end=0x40335F, level=84, width=4
 * registration.state_store[168]: store=0x403370, end=0x403377, level=-1, width=4
 * registration.state_store[169]: store=0x4033A6, end=0x4033AD, level=84, width=4
 * registration.state_store[170]: store=0x4033E2, end=0x4033E9, level=86, width=4
 * registration.state_store[171]: store=0x403402, end=0x403409, level=-1, width=4
 * registration.state_store[172]: store=0x403416, end=0x40341D, level=87, width=4
 * registration.state_store[173]: store=0x403429, end=0x403430, level=-1, width=4
 * registration.state_store[174]: store=0x40343C, end=0x403443, level=-1, width=4
 * registration.state_store[175]: store=0x40348A, end=0x403491, level=88, width=4
 * registration.state_store[176]: store=0x4034A0, end=0x4034A7, level=-1, width=4
 * registration.state_store[177]: store=0x4034CF, end=0x4034D6, level=89, width=4
 * registration.state_store[178]: store=0x4034E2, end=0x4034E9, level=-1, width=4
 * registration.state_store[179]: store=0x403541, end=0x403548, level=90, width=4
 * registration.state_store[180]: store=0x403561, end=0x403568, level=-1, width=4
 * registration.state_store[181]: store=0x403575, end=0x40357C, level=91, width=4
 * registration.state_store[182]: store=0x403592, end=0x403599, level=-1, width=4
 * registration.state_store[183]: store=0x4035B1, end=0x4035B8, level=-1, width=4
 * registration.state_store[184]: store=0x4035B8, end=0x4035BF, level=-1, width=4
 * registration.state_store[185]: store=0x4035F6, end=0x4035FD, level=92, width=4
 * registration.state_store[186]: store=0x4035FE, end=0x403605, level=93, width=4
 * registration.state_store[187]: store=0x403614, end=0x40361B, level=92, width=4
 * registration.state_store[188]: store=0x40362D, end=0x403634, level=-1, width=4
 * registration.state_store[189]: store=0x40364B, end=0x403652, level=-1, width=4
 * registration.state_store[190]: store=0x4036BD, end=0x4036C4, level=94, width=4
 * registration.state_store[191]: store=0x4036E0, end=0x4036E7, level=95, width=4
 * registration.state_store[192]: store=0x403703, end=0x40370A, level=94, width=4
 * registration.state_store[193]: store=0x40371E, end=0x403725, level=94, width=4
 * registration.state_store[194]: store=0x40372C, end=0x403733, level=-1, width=4
 * registration.state_store[195]: store=0x403745, end=0x40374C, level=-1, width=4
 * registration.state_store[196]: store=0x403797, end=0x40379E, level=96, width=4
 * registration.state_store[197]: store=0x40379F, end=0x4037A6, level=97, width=4
 * registration.state_store[198]: store=0x4037AF, end=0x4037B6, level=96, width=4
 * registration.state_store[199]: store=0x4037BC, end=0x4037C3, level=-1, width=4
 * registration.state_store[200]: store=0x4037F5, end=0x4037FC, level=-1, width=4
 * registration.state_store[201]: store=0x403833, end=0x40383A, level=98, width=4
 * registration.state_store[202]: store=0x40383B, end=0x403842, level=99, width=4
 * registration.state_store[203]: store=0x40385B, end=0x403862, level=98, width=4
 * registration.state_store[204]: store=0x403868, end=0x40386F, level=-1, width=4
 * registration.state_store[205]: store=0x40389C, end=0x4038A3, level=-1, width=4
 * registration.state_store[206]: store=0x4038DA, end=0x4038E1, level=100, width=4
 * registration.state_store[207]: store=0x4038E2, end=0x4038E9, level=101, width=4
 * registration.state_store[208]: store=0x4038F2, end=0x4038F9, level=100, width=4
 * registration.state_store[209]: store=0x4038FF, end=0x403906, level=-1, width=4
 * registration.state_store[210]: store=0x403937, end=0x40393E, level=-1, width=4
 * registration.state_store[211]: store=0x403978, end=0x40397F, level=102, width=4
 * registration.state_store[212]: store=0x403980, end=0x403987, level=103, width=4
 * registration.state_store[213]: store=0x40399F, end=0x4039A6, level=102, width=4
 * registration.state_store[214]: store=0x4039AC, end=0x4039B3, level=-1, width=4
 * registration.state_store[215]: store=0x4039E4, end=0x4039EB, level=-1, width=4
 * registration.state_store[216]: store=0x403A1E, end=0x403A25, level=104, width=4
 * registration.state_store[217]: store=0x403A26, end=0x403A2D, level=105, width=4
 * registration.state_store[218]: store=0x403A35, end=0x403A3C, level=104, width=4
 * registration.state_store[219]: store=0x403A42, end=0x403A49, level=-1, width=4
 * registration.state_store[220]: store=0x403A52, end=0x403A59, level=106, width=4
 * registration.state_store[221]: store=0x403A5F, end=0x403A66, level=104, width=4
 * registration.state_store[222]: store=0x403A96, end=0x403A9D, level=-1, width=4
 * registration.state_store[223]: store=0x403ACD, end=0x403AD4, level=107, width=4
 * registration.state_store[224]: store=0x403AD5, end=0x403ADC, level=108, width=4
 * registration.state_store[225]: store=0x403AEE, end=0x403AF5, level=107, width=4
 * registration.state_store[226]: store=0x403AFB, end=0x403B02, level=-1, width=4
 * registration.state_store[227]: store=0x403B08, end=0x403B0F, level=109, width=4
 * registration.state_store[228]: store=0x403B15, end=0x403B1C, level=107, width=4
 * registration.state_store[229]: store=0x403B53, end=0x403B5A, level=-1, width=4
 * registration.state_store[230]: store=0x403BB6, end=0x403BBD, level=28, width=4
 * registration.state_store[231]: store=0x403BC5, end=0x403BCC, level=-1, width=4
 * registration.state_store[232]: store=0x403BF8, end=0x403BFF, level=30, width=4
 * registration.state_store[233]: store=0x403C00, end=0x403C07, level=31, width=4
 * registration.state_store[234]: store=0x403C1C, end=0x403C23, level=30, width=4
 * registration.state_store[235]: store=0x403C49, end=0x403C50, level=36, width=4
 * registration.state_store[236]: store=0x403C51, end=0x403C58, level=37, width=4
 * registration.state_store[237]: store=0x403C59, end=0x403C60, level=38, width=4
 * registration.state_store[238]: store=0x403C71, end=0x403C78, level=39, width=4
 * registration.state_store[239]: store=0x403C79, end=0x403C80, level=40, width=4
 * registration.state_store[240]: store=0x403C81, end=0x403C88, level=41, width=4
 * registration.state_store[241]: store=0x403C89, end=0x403C90, level=42, width=4
 * registration.state_store[242]: store=0x403CA1, end=0x403CA8, level=40, width=4
 */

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
#if defined(__clang__) && defined(_MSC_VER) && defined(__i386__)
extern void __cdecl __neverd_eh_resume_jump(int32_t *, int32_t) __asm__("__longjmpex");
#else
#define __neverd_eh_resume_jump _longjmpex
#endif
#if defined(__clang__) && defined(_MSC_VER)
__attribute__((optnone))
#endif
int32_t sub_4014C0(void) {
    struct frame_4014C0 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[12];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        int32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        uint32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014C0) + 15];
    struct frame_4014C0 *const stack_storage = (struct frame_4014C0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014C0 __neverd_frame;
    struct frame_4014C0 *const stack_storage = &__neverd_frame;
#endif
    int64_t t193;
    int64_t t193_2;
    int32_t t221;
    int32_t t57_107;
    uint32_t t57_17;
    uint32_t t57_199;
    uint32_t t57_200;
    uint32_t t57_209;
    uint32_t t57_21;
    uint32_t t57_213;
    int32_t t57_246;
    int32_t t57_25;
    int32_t t57_250;
    int32_t t57_253;
    int32_t t57_260;
    int32_t t57_263;
    int32_t t57_268;
    uint32_t t57_27;
    int32_t t57_274;
    uint32_t t57_28;
    uint32_t t57_280;
    uint32_t t57_286;
    uint32_t t57_288;
    uint32_t t57_290;
    uint32_t t57_292;
    uint32_t t57_294;
    uint32_t t57_3;
    uint32_t t57_300;
    uint32_t t57_306;
    uint32_t t57_311;
    int32_t t57_32;
    int32_t t57_326;
    int32_t t57_327;
    int32_t t57_331;
    int32_t t57_334;
    int32_t t57_335;
    uint32_t t57_347;
    int32_t t57_348;
    uint32_t t57_349;
    uint32_t t57_355;
    uint32_t t57_356;
    int32_t t57_358;
    uint32_t t57_361;
    uint32_t t57_362;
    uint32_t t57_368;
    uint32_t t57_369;
    int32_t t57_371;
    uint32_t t57_373;
    uint32_t t57_374;
    uint32_t t57_376;
    uint32_t t57_380;
    int32_t t57_77;
    int32_t t57_93;
    uint32_t v104;
    int32_t v105;
    uint32_t v115;
    int32_t v116;
    int32_t v12;
    uint32_t v128;
    int32_t v129;
    int32_t v130;
    uint32_t v14;
    uint32_t v144;
    int32_t v145;
    int32_t v146;
    int32_t v156;
    int32_t v174;
    int32_t v180;
    int32_t v189;
    int32_t v197;
    uint32_t v207;
    uint32_t v217;
    uint32_t v228;
    int32_t v230;
    uint32_t v248;
    int32_t v249;
    uint32_t v250;
    int32_t v261;
    uint32_t v27;
    uint32_t v272;
    int32_t v273;
    uint32_t v274;
    int32_t v28;
    uint32_t v286;
    int32_t v287;
    uint32_t v293;
    uint32_t v297;
    uint32_t v306;
    int32_t v307;
    uint32_t v311;
    uint32_t v318;
    uint32_t v324;
    int32_t v325;
    uint32_t v335;
    int32_t v336;
    uint32_t v344;
    int32_t v345;
    uint32_t v346;
    int8_t v347;
    uint32_t v350;
    uint32_t v351;
    int32_t v352;
    uint32_t v354;
    int32_t v355;
    uint32_t v356;
    uint32_t v357;
    uint32_t v361;
    uint32_t v362;
    uint32_t v363;
    int8_t v364;
    uint32_t v368;
    int32_t v369;
    uint32_t v370;
    uint32_t v374;
    int32_t v375;
    uint32_t v376;
    int8_t v377;
    uint32_t v380;
    uint32_t v381;
    int32_t v382;
    uint32_t v384;
    uint32_t v385;
    uint32_t v386;
    int32_t v387;
    uint32_t v389;
    int32_t v390;
    uint32_t v391;
    uint32_t v392;
    uint32_t v396;
    uint32_t v397;
    int8_t v398;
    uint32_t v405;
    int32_t v406;
    uint32_t v407;
    uint32_t v41;
    uint32_t v411;
    int32_t v412;
    uint32_t v413;
    int8_t v414;
    uint32_t v419;
    int32_t v42;
    uint32_t v423;
    uint32_t v424;
    int8_t v425;
    uint32_t v431;
    uint32_t v435;
    uint32_t v436;
    int8_t v437;
    uint32_t v444;
    int32_t v448;
    uint32_t v449;
    int32_t v450;
    uint32_t v451;
    int8_t v452;
    uint32_t v455;
    uint32_t v456;
    uint32_t v458;
    uint32_t v459;
    int32_t v460;
    uint32_t v464;
    uint32_t v465;
    int32_t v466;
    uint32_t v467;
    int8_t v468;
    uint32_t v470;
    uint32_t v472;
    int32_t v473;
    uint32_t v478;
    int32_t v479;
    uint32_t v48;
    uint32_t v480;
    int8_t v481;
    uint32_t v484;
    uint32_t v485;
    int32_t v486;
    uint32_t v488;
    uint32_t v489;
    int32_t v49;
    uint32_t v490;
    uint32_t v491;
    uint32_t v493;
    int32_t v494;
    uint32_t v498;
    uint32_t v499;
    uint32_t v500;
    int8_t v501;
    uint32_t v505;
    uint32_t v506;
    int32_t v507;
    uint32_t v51;
    uint32_t v513;
    int32_t v519;
    uint32_t v528;
    int32_t v532;
    uint32_t v534;
    int32_t v536;
    int32_t v540;
    int32_t v543;
    int32_t v546;
    uint32_t v548;
    uint32_t v549;
    uint32_t v550;
    uint32_t v551;
    int32_t v553;
    int32_t v557;
    int32_t v561;
    int32_t v564;
    uint32_t v566;
    int32_t v568;
    int32_t v572;
    int32_t v576;
    int32_t v580;
    uint32_t v584;
    int32_t v586;
    int32_t v591;
    int32_t v594;
    uint32_t v598;
    int32_t v599;
    uint32_t v600;
    uint32_t v601;
    int32_t v602;
    int32_t v603;
    uint32_t v605;
    int32_t v607;
    int32_t v613;
    int32_t v619;
    uint32_t v621;
    int32_t v622;
    uint32_t v624;
    int32_t v626;
    int32_t v630;
    int32_t v635;
    int32_t v64;
    int32_t v648;
    int32_t v65;
    int32_t v657;
    uint32_t v678;
    int32_t v679;
    int32_t v680;
    uint32_t v692;
    int32_t v693;
    _BitInt(80) v712;
    _BitInt(80) v713;
    int32_t v714;
    int32_t v715;
    uint32_t v717;
    int32_t v718;
    int32_t v719;
    uint32_t v721;
    int32_t v73;
    uint32_t v737;
    int32_t v738;
    int32_t v74;
    uint32_t v757;
    int32_t v758;
    int32_t v765;
    int32_t v766;
    int32_t v767;
    uint32_t v769;
    int32_t v776;
    int32_t v777;
    int32_t v778;
    uint32_t v780;
    uint32_t v790;
    int32_t v791;
    int32_t v8;
    uint32_t v811;
    int32_t v812;
    uint32_t v83;
    int32_t v84;
    uint32_t v94;
    int32_t v95;

    stack_storage->var_m10 = 1;
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"Start of exception test\n";
    sub_403CD0((int32_t)(uintptr_t)("Start of exception test\n"));
    stack_storage->var_m14 = 0;
    stack_storage->var_m18 = (uintptr_t)&stack_storage->var_m8;
    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"    test1...";
    sub_403CD0((int32_t)(uintptr_t)("    test1..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m24 = 1;
        stack_storage->var_m8 = 1;
        __asm { fwait };
        stack_storage->var_m24 = 0;
    } __finally {
        /* finally handler @ 0x40155C */
        t57_3 = stack_storage->var_m8;
        if (stack_storage->var_m24 == 0) {
            stack_storage->var_m8 = t57_3 + 1;
        }
    }
    v8 = (int32_t)stack_storage->var_m8;
    if (v8 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v8;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test2...";
    sub_403CD0((int32_t)(uintptr_t)("    test2..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        __asm { fwait };
        v12 = 1;
    } __except ((int32_t)stack_storage->var_m8) {
        v14 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v14;
        v12 = v14;
    }
    if (v12 != 1) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v12;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test3...";
    sub_403CD0((int32_t)(uintptr_t)("    test3..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 0xFFFFFFFF;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
        *(uint32_t *)&stack_storage->var_mF0 = 0;
        stack_storage->var_mF4 = 0;
        stack_storage->var_mF8 = 0xC0000095;
        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m8) {
        v27 = stack_storage->var_m8 - 1;
        stack_storage->var_m8 = v27;
        v28 = v27;
        goto L_40162B;
    }
    v28 = (int32_t)stack_storage->var_m8;
L_40162B:
    ;
    if (v28 != 0xFFFFFFFF) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v28;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test4...";
    sub_403CD0((int32_t)(uintptr_t)("    test4..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
        *(uint32_t *)&stack_storage->var_mF0 = 0;
        stack_storage->var_mF4 = 0;
        stack_storage->var_mF8 = 0xC0000095;
        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m8) {
        v41 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v41;
        v42 = v41;
        goto L_4016A3;
    }
    v42 = (int32_t)stack_storage->var_m8;
L_4016A3:
    ;
    if (v42 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v42;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test5...";
    sub_403CD0((int32_t)(uintptr_t)("    test5..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        t57_17 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
        v48 = t57_17 + 1;
        stack_storage->var_m8 = v48;
        __asm { fwait };
        v49 = v48;
    } __except ((int32_t)stack_storage->var_m8) {
        v51 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v51;
        v49 = v51;
    }
    if (v49 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v49;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test6...";
    sub_403CD0((int32_t)(uintptr_t)("    test6..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m28 = 1;
            stack_storage->var_m8 = 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
            *(uint32_t *)&stack_storage->var_mF0 = 0;
            stack_storage->var_mF4 = 0;
            stack_storage->var_mF8 = 0xC0000095;
            RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
            __asm { fwait };
            stack_storage->var_m28 = 0;
        } __finally {
            /* finally handler @ 0x401785 */
            t57_21 = stack_storage->var_m8;
            if (stack_storage->var_m28) {
                stack_storage->var_m8 = t57_21 + 1;
            }
        }
        v64 = (int32_t)stack_storage->var_m8;
        __asm { fwait };
        v65 = v64;
    } __except ((int32_t)stack_storage->var_m8) {
        t57_25 = (int32_t)stack_storage->var_m8;
        if (t57_25 != 2) {
            v65 = t57_25;
        } else {
            stack_storage->var_m8 = 3;
            v65 = 3;
        }
    }
    if (v65 != 3) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v65;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test7...";
    sub_403CD0((int32_t)(uintptr_t)("    test7..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m2C = 1;
            stack_storage->var_m8 = 1;
            t57_27 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
            stack_storage->var_m8 = t57_27 + 1;
            __asm { fwait };
            stack_storage->var_m2C = 0;
        } __finally {
            /* finally handler @ 0x401825 */
            t57_28 = stack_storage->var_m8;
            if (stack_storage->var_m2C) {
                stack_storage->var_m8 = t57_28 + 1;
            }
        }
        v73 = (int32_t)stack_storage->var_m8;
        __asm { fwait };
        v74 = v73;
    } __except ((int32_t)stack_storage->var_m8) {
        t57_32 = (int32_t)stack_storage->var_m8;
        if (t57_32 != 2) {
            v74 = t57_32;
        } else {
            stack_storage->var_m8 = 3;
            v74 = 3;
        }
    }
    if (v74 != 3) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v74;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test8...";
    sub_403CD0((int32_t)(uintptr_t)("    test8..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0xC0000005;
        sub_4013E0(0xC0000005);
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        v83 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v83;
        v84 = v83;
        goto L_4018D7;
    }
    v84 = (int32_t)stack_storage->var_m8;
L_4018D7:
    ;
    if (v84 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v84;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test9...";
    sub_403CD0((int32_t)(uintptr_t)("    test9..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
        *(uint32_t *)&stack_storage->var_mF0 = 0;
        stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_m8;
        sub_401400((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8), (void*)(uintptr_t)(0), 0);
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        v94 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v94;
        v95 = v94;
        goto L_401960;
    }
    v95 = (int32_t)stack_storage->var_m8;
L_401960:
    ;
    if (v95 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v95;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test10...";
    sub_403CD0((int32_t)(uintptr_t)("    test10..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)&stack_storage->var_m8;
        *(uint32_t *)&stack_storage->var_mF0 = 0xC0000005;
        sub_4010C0(0xC0000005, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        v104 = stack_storage->var_m8 - 1;
        stack_storage->var_m8 = v104;
        v105 = v104;
        goto L_4019E3;
    }
    v105 = (int32_t)stack_storage->var_m8;
L_4019E3:
    ;
    if (v105 != 0x62) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v105;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test11...";
    sub_403CD0((int32_t)(uintptr_t)("    test11..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)&stack_storage->var_m8;
        *(uint32_t *)&stack_storage->var_mF0 = 0;
        stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_m8;
        sub_401130((uintptr_t)&stack_storage->var_m8, 0, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        v115 = stack_storage->var_m8 - 1;
        stack_storage->var_m8 = v115;
        v116 = v115;
        goto L_401A64;
    }
    v116 = (int32_t)stack_storage->var_m8;
L_401A64:
    ;
    if (v116 != 0x62) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v116;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test12...";
    sub_403CD0((int32_t)(uintptr_t)("    test12..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0xC0000005;
        sub_4013E0(0xC0000005);
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
            sub_4013E0(0);
            __asm { fwait };
        } __except (GetExceptionCode() == 0) {
            t57_77 = (int32_t)stack_storage->var_m8;
            if (t57_77 != 1) {
                *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = t57_77;
                *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
            } else {
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded...";
                sub_403CD0((int32_t)(uintptr_t)("succeeded..."));
            }
            v128 = stack_storage->var_m8 + 1;
            stack_storage->var_m8 = v128;
            v129 = v128;
            goto L_401B42;
        }
        v129 = (int32_t)stack_storage->var_m8;
L_401B42:
        ;
        v130 = v129;
        goto L_401B49;
    }
    v130 = (int32_t)stack_storage->var_m8;
L_401B49:
    ;
    if (v130 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v130;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test13...";
    sub_403CD0((int32_t)(uintptr_t)("    test13..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
        *(uint32_t *)&stack_storage->var_mF0 = 0;
        stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_m8;
        sub_401400((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8), (void*)(uintptr_t)(0), 0);
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
            sub_4013E0(0);
            __asm { fwait };
        } __except (GetExceptionCode() == 0) {
            t57_93 = (int32_t)stack_storage->var_m8;
            if (t57_93 != 1) {
                *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = t57_93;
                *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
            } else {
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded...";
                sub_403CD0((int32_t)(uintptr_t)("succeeded..."));
            }
            v144 = stack_storage->var_m8 + 1;
            stack_storage->var_m8 = v144;
            v145 = v144;
            goto L_401C2A;
        }
        v145 = (int32_t)stack_storage->var_m8;
L_401C2A:
        ;
        v146 = v145;
        goto L_401C31;
    }
    v146 = (int32_t)stack_storage->var_m8;
L_401C31:
    ;
    if (v146 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v146;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test14...";
    sub_403CD0((int32_t)(uintptr_t)("    test14..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0xC0000005;
            sub_4013E0(0xC0000005);
            __asm { fwait };
        } __except (GetExceptionCode() == 0xC0000005) {
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            __asm { fwait };
            goto L_401CD9;
        }
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401CDE */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v156 = (int32_t)stack_storage->var_m8;
    while (1) {
        if (v156 != 2) {
            *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v156;
            *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
            sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
            break;
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
        break;
L_401CD9:
        ;
        v156 = (int32_t)stack_storage->var_m8;
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test15...";
    sub_403CD0((int32_t)(uintptr_t)("    test15..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_401D3A;
        #endif
        __try {
            stack_storage->var_m8 = 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x401D2E */
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_401D3A;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_401D3A:
        __asm { fwait };
        goto L_401D44;
    } __finally {
        /* finally handler @ 0x401D5F */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
L_401D44:
    ;
    t57_107 = (int32_t)stack_storage->var_m8;
    if (t57_107 != 3) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = t57_107;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test16...";
    sub_403CD0((int32_t)(uintptr_t)("    test16..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            __asm { fwait };
            __try {
                stack_storage->var_m8 = 1;
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0xC0000095;
                sub_4013E0(0xC0000095);
                __asm { fwait };
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                stack_storage->var_m8 = stack_storage->var_m8 + 1;
                __asm { fwait };
                goto L_401E06;
            }
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x401E0B */
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
        }
        while (1) {
            __asm { fwait };
            __leave;
L_401E06:
            ;
        }
    } __finally {
        /* finally handler @ 0x401E13 */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v174 = (int32_t)stack_storage->var_m8;
    if (v174 != 4) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v174;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test17...";
    sub_403CD0((int32_t)(uintptr_t)("    test17..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_401E6A;
        #endif
        __try {
            stack_storage->var_m8 = 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x401E63 */
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_401E6A;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_401E6A:
        ;
        __asm { fwait };
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401E97 */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v180 = (int32_t)stack_storage->var_m8;
    if (v180 != 3) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v180;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test18...";
    sub_403CD0((int32_t)(uintptr_t)("    test18..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)&stack_storage->var_m8;
        *(uint32_t *)&stack_storage->var_mF0 = 0xC0000005;
        sub_401240(0xC0000005, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401F02 */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v189 = (int32_t)stack_storage->var_m8;
    if (v189 != 4) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v189;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test19...";
    sub_403CD0((int32_t)(uintptr_t)("    test19..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)&stack_storage->var_m8;
        sub_401440((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401F67 */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v197 = (int32_t)stack_storage->var_m8;
    if (v197 != 5) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v197;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test20...";
    sub_403CD0((int32_t)(uintptr_t)("    test20..."));
    stack_storage->var_m8 = 0;
    *(uint32_t *)&stack_storage->var_mF0 = 0xFFFFFFFF;
    stack_storage->var_mF4 = (uint32_t)(uintptr_t)sub_406452;
    if (__neverd_eh3_setjmp((int32_t *)&stack_storage->var_mDC, 2, sub_406452, 0xFFFFFFFF)) {
        v207 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v207;
        if (v207 != 2) {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v207;
            *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
            sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
            sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
        }
    } else {
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
        *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mDC;
        __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mDC, 1);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test21...";
    sub_403CD0((int32_t)(uintptr_t)("    test21..."));
    stack_storage->var_m8 = 0;
    *(uint32_t *)&stack_storage->var_mF0 = 0xFFFFFFFF;
    stack_storage->var_mF4 = (uint32_t)(uintptr_t)sub_406452;
    if (__neverd_eh3_setjmp((int32_t *)&stack_storage->var_mDC, 2, sub_406452, 0xFFFFFFFF)) {
        v217 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v217;
        if (v217 != 3) {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v217;
            *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
            sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
            sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
        }
    } else {
        __asm { fwait };
        __try {
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x403BD3 */
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
            *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mDC;
            __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mDC, 1);
        }
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test22...";
    sub_403CD0((int32_t)(uintptr_t)("    test22..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0x1D;
        *(uint32_t *)&stack_storage->var_mF0 = (uint32_t)(uintptr_t)sub_406452;
        stack_storage->var_mF4 = 2;
        stack_storage->var_mF8 = (uintptr_t)&stack_storage->var_mDC;
        __neverd_eh3_setjmp((int32_t *)&stack_storage->var_mDC, 2, sub_406452, 0x1D);
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x40208F */
        v228 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v228;
        if (v228 == 2) {
            stack_storage->var_m8 = 3;
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
            *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mDC;
            __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mDC, 1);
        }
    }
    v230 = (int32_t)stack_storage->var_m8;
    if (v230 != 5) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v230;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test23...";
    sub_403CD0((int32_t)(uintptr_t)("    test23..."));
    stack_storage->var_m8 = 0;
    *(uint32_t *)&stack_storage->var_mF0 = 0xFFFFFFFF;
    stack_storage->var_mF4 = (uint32_t)(uintptr_t)sub_406452;
    if (__neverd_eh3_setjmp((int32_t *)&stack_storage->var_mDC, 2, sub_406452, 0xFFFFFFFF)) {
        while (1) {
            v250 = stack_storage->var_m8 + 1;
            stack_storage->var_m8 = v250;
            v249 = v250;
            while (1) {
                if (v249 != 3) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v249;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test24...";
                sub_403CD0((int32_t)(uintptr_t)("    test24..."));
                stack_storage->var_m8 = 0;
                *(uint32_t *)&stack_storage->var_mF0 = 0xFFFFFFFF;
                stack_storage->var_mF4 = (uint32_t)(uintptr_t)sub_406452;
                v261 = __neverd_eh3_setjmp((int32_t *)&stack_storage->var_mDC, 2, sub_406452, 0xFFFFFFFF);
                if (v261 == 0) {
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                __asm { fwait };
                                __try {
                                    stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v261;
                                    *(int32_t *)&stack_storage->var_mF0 = v261;
                                    stack_storage->var_mF4 = v261;
                                    stack_storage->var_mF8 = 0xC0000095;
                                    RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                                    __asm { fwait };
                                } __finally {
                                    /* finally handler @ 0x4021A3 */
                                    stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                }
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x403C36 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
                                *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mDC;
                                __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mDC, 1);
                            }
                        } __finally {
                            /* finally handler @ 0x4021AB */
                            stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        }
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v272 = stack_storage->var_m8 + 1;
                        stack_storage->var_m8 = v272;
                        v273 = v272;
                        goto L_4021DB;
                    }
                }
                v274 = stack_storage->var_m8 + 1;
                stack_storage->var_m8 = v274;
                v273 = v274;
L_4021DB:
                ;
                if (v273 != 5) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v273;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test25...";
                sub_403CD0((int32_t)(uintptr_t)("    test25..."));
                stack_storage->var_m8 = 0;
                *(uint32_t *)&stack_storage->var_mF0 = 0xFFFFFFFF;
                stack_storage->var_mF4 = (uint32_t)(uintptr_t)sub_406452;
                if (__neverd_eh3_setjmp((int32_t *)&stack_storage->var_mDC, 2, sub_406452, 0xFFFFFFFF)) {
                    v286 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v286;
                    v287 = v286;
L_402274:
                    ;
                    if (v287 != 7) {
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v287;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                        goto L_402296;
                    }
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                    goto L_402296;
                } else {
                    __asm { fwait };
                }
                __try {
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = stack_storage->var_m8 + 1;
                            *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)&stack_storage->var_m8;
                            *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mDC;
                            sub_4011B0((uintptr_t)&stack_storage->var_mDC, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
                            v293 = (uintptr_t)&stack_storage->var_mF0;
                        } __finally {
                            /* finally handler @ 0x40222F */
                            stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        }
                    } __finally {
                        /* finally handler @ 0x40224D */
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v297 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v297;
                    v287 = v297;
                    goto L_402274;
                }
                while (1) {
                    __asm { fwait };
                    __try {
                        while (1) {
                            __asm { fwait };
                            __try {
                                __asm { fwait };
                                __try {
                                    __asm { fwait };
                                    __try {
                                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                        v311 = v293 - 4;
                                        *(int32_t *)(v293 - 4) = (uintptr_t)&stack_storage->var_m8;
                                        sub_4011B0((uintptr_t)&stack_storage->var_mDC, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
                                        __asm { fwait };
                                    } __finally {
                                        /* finally handler @ 0x4022C8 */
                                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                    }
                                } __finally {
                                    /* finally handler @ 0x403CAF */
                                    stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
                                    *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mDC;
                                    __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mDC, 1);
                                }
                            } __finally {
                                /* finally handler @ 0x4022D0 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 1;
                            }
                        }
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v318 = stack_storage->var_m8 + 1;
                        stack_storage->var_m8 = v318;
                        v307 = v318;
                        goto L_402302;
                    }
L_402296:
                    ;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test26...";
                    sub_403CD0((int32_t)(uintptr_t)("    test26..."));
                    stack_storage->var_m8 = 0;
                    *(uint32_t *)&stack_storage->var_mF0 = 0xFFFFFFFF;
                    stack_storage->var_mF4 = (uint32_t)(uintptr_t)sub_406452;
                    if (!__neverd_eh3_setjmp((int32_t *)&stack_storage->var_mDC, 2, sub_406452, 0xFFFFFFFF)) {
                        v293 = (uintptr_t)&stack_storage->var_mE8;
                        continue;
                    }
                    break;
                }
                v306 = stack_storage->var_m8 + 1;
                stack_storage->var_m8 = v306;
                v307 = v306;
L_402302:
                ;
                if (v307 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v307;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test27...";
                sub_403CD0((int32_t)(uintptr_t)("    test27..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)&stack_storage->var_m8;
                        sub_4012E0((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
                        __asm { fwait };
                    } __except (sub_401360(GetExceptionInformation(), (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8))) {
                        stack_storage->var_m8 = stack_storage->var_m8 + 2;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v324 = stack_storage->var_m8 + 3;
                    stack_storage->var_m8 = v324;
                    v325 = v324;
                    goto L_4023A7;
                }
                v325 = (int32_t)stack_storage->var_m8;
L_4023A7:
                ;
                if (v325 != 0x37) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v325;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test28...";
                sub_403CD0((int32_t)(uintptr_t)("    test28..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m8 = 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)&stack_storage->var_m8;
                    *(uint32_t *)&stack_storage->var_mF0 = 0x10000;
                    stack_storage->var_mF4 = 0x7FFF0000;
                    sub_4010A0(0x7FFF0000, 0x10000, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
                    __asm { fwait };
                } __except (GetExceptionCode() == 0xC0000095) {
                    v335 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v335;
                    v336 = v335;
                    goto L_402436;
                }
                v336 = (int32_t)stack_storage->var_m8;
L_402436:
                ;
                if (v336 != 2) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v336;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test29...";
                sub_403CD0((int32_t)(uintptr_t)("    test29..."));
                *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"skipped\n";
                sub_403CD0((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mF4 = (uintptr_t)"    test30...";
                sub_403CD0((int32_t)(uintptr_t)("    test30..."));
                stack_storage->var_m8 = 0;
                v344 = 0;
                v345 = 0;
                v346 = 0;
                v347 = 0;
                while (1) {
                    stack_storage->var_mC = v345;
                    if (v346 >= 10) {
                        if (v344 != 0xF) {
                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v344;
                            *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                            sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                        } else {
                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                            sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                        }
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test31...";
                        sub_403CD0((int32_t)(uintptr_t)("    test31..."));
                        stack_storage->var_m8 = 0;
                        v361 = 0;
                        v362 = 0;
                        v363 = 0;
                        v364 = 0;
                        while (1) {
                            stack_storage->var_mC = v362;
                            if (v363 >= 10) {
                                if (v361 != 0x28) {
                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v361;
                                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                } else {
                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                                }
                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test32...";
                                sub_403CD0((int32_t)(uintptr_t)("    test32..."));
                                stack_storage->var_m8 = 0;
                                v374 = 0;
                                v375 = 0;
                                v376 = 0;
                                v377 = 0;
                                while (1) {
                                    stack_storage->var_mC = v375;
                                    if (v376 >= 10) {
                                        if (v374 != 0x1E) {
                                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v374;
                                            *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                            sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                        } else {
                                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                            sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                                        }
                                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test33...";
                                        sub_403CD0((int32_t)(uintptr_t)("    test33..."));
                                        stack_storage->var_m8 = 0;
                                        stack_storage->var_mC = 0;
                                        v396 = 0;
                                        v397 = 0;
                                        v398 = 0;
                                        while (1) {
                                            if (v396 >= 10) {
                                                if (v397 != 0x69) {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v397;
                                                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test34...";
                                                sub_403CD0((int32_t)(uintptr_t)("    test34..."));
                                                v411 = 0;
                                                v412 = 0;
                                                v413 = 0;
                                                v414 = 0;
                                                while (1) {
                                                    stack_storage->var_mC = v412;
                                                    stack_storage->var_m8 = v411;
                                                    if (v413 < 10) {
                                                        __asm { fwait };
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        {
                                                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                                            int __neverd_seh_state[16];
                                                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402755;
                                                        #endif
                                                        __try {
                                                            if ((uint8_t)(v414 & 1) == 0) {
                                                                stack_storage->var_m8 = v411 + 1;
                                                            }
                                                            __asm { fwait };
                                                        } __finally {
                                                            /* finally handler @ 0x402749 */
                                                            t57_199 = stack_storage->var_m8;
                                                            t57_200 = stack_storage->var_mC;
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            __neverd_seh_restore(__neverd_seh_state, 1);
                                                            #else
                                                            goto L_402755;
                                                            #endif
                                                        }
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        }
                                                        #endif
L_402755:
                                                        ;
                                                        v419 = t57_200 + 1;
                                                        v411 = t57_199 + 2;
                                                        v412 = v419;
                                                        v413 = v419;
                                                        v414 = v419;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v411 != 0x19) {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v411;
                                                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test35...";
                                                sub_403CD0((int32_t)(uintptr_t)("    test35..."));
                                                stack_storage->var_m8 = 0;
                                                stack_storage->var_mC = 0;
                                                v423 = 0;
                                                v424 = 0;
                                                v425 = 0;
                                                while (1) {
                                                    if (v423 < 10) {
                                                        __asm { fwait };
                                                        __try {
                                                            __asm { fwait };
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            {
                                                                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                                                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                                                int __neverd_seh_state[16];
                                                                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4027D2;
                                                            #endif
                                                            __try {
                                                                if ((uint8_t)(v425 & 1) == 0) {
                                                                    stack_storage->var_m8 = v424 + 1;
                                                                }
                                                                __asm { fwait };
                                                            } __finally {
                                                                /* finally handler @ 0x4027C4 */
                                                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                                                #if defined(__clang__) && defined(_MSC_VER)
                                                                __neverd_seh_restore(__neverd_seh_state, 1);
                                                                #else
                                                                goto L_4027D2;
                                                                #endif
                                                            }
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            }
                                                            #endif
L_4027D2:
                                                            __asm { fwait };
                                                            goto L_4027DF;
                                                        } __finally {
                                                            /* finally handler @ 0x4027E4 */
                                                            stack_storage->var_m8 = stack_storage->var_m8 + 5;
                                                        }
L_4027DF:
                                                        ;
                                                        v431 = stack_storage->var_mC + 1;
                                                        stack_storage->var_mC = v431;
                                                        v423 = v431;
                                                        v424 = (int32_t)stack_storage->var_m8;
                                                        v425 = v431;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v424 != 0x4B) {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v424;
                                                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test36...";
                                                sub_403CD0((int32_t)(uintptr_t)("    test36..."));
                                                stack_storage->var_mC = 0;
                                                v435 = 0;
                                                v436 = 0;
                                                v437 = 0;
                                                while (1) {
                                                    stack_storage->var_m8 = v436;
                                                    if (v435 < 10) {
                                                        __asm { fwait };
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        {
                                                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                                            int __neverd_seh_state[16];
                                                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40288D;
                                                        #endif
                                                        __try {
                                                            __asm { fwait };
                                                            __try {
                                                                if ((uint8_t)(v437 & 1) == 0) {
                                                                    stack_storage->var_m8 = v436 + 1;
                                                                }
                                                                __asm { fwait };
                                                            } __finally {
                                                                /* finally handler @ 0x40287A */
                                                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                                            }
                                                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                                                            __asm { fwait };
                                                        } __finally {
                                                            /* finally handler @ 0x402884 */
                                                            t57_209 = stack_storage->var_m8;
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            __neverd_seh_restore(__neverd_seh_state, 1);
                                                            #else
                                                            goto L_40288D;
                                                            #endif
                                                        }
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        }
                                                        #endif
L_40288D:
                                                        ;
                                                        v444 = stack_storage->var_mC + 1;
                                                        stack_storage->var_mC = v444;
                                                        v435 = v444;
                                                        v436 = t57_209 + 5;
                                                        v437 = v444;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v436 != 0x73) {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v436;
                                                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test37...";
                                                sub_403CD0((int32_t)(uintptr_t)("    test37..."));
                                                v448 = 0;
                                                v449 = 0;
                                                v450 = 0;
                                                v451 = 0;
                                                v452 = 0;
                                                while (1) {
                                                    stack_storage->var_mC = v450;
                                                    stack_storage->var_m8 = v448;
                                                    if (v451 < 10) {
                                                        __asm { fwait };
                                                        __try {
                                                            if (v452 & 1) {
                                                                __asm { fwait };
                                                                goto L_4028F1;
                                                            }
                                                            t57_213 = v449 + 1;
                                                            stack_storage->var_m8 = t57_213;
                                                            __asm { fwait };
                                                            v455 = t57_213;
                                                            v456 = v450;
                                                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                                                            v455 = stack_storage->var_m8 + 0x28;
                                                            v456 = (int32_t)stack_storage->var_mC;
                                                        }
                                                        v458 = v455 + 2;
                                                        v459 = v456 + 1;
                                                        v448 = v458;
                                                        v449 = v458;
                                                        v450 = v459;
                                                        v451 = v459;
                                                        v452 = v459;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                v460 = v448;
                                                goto L_4028F4;
                                            }
                                            __asm { fwait };
                                            __try {
                                                __asm { fwait };
                                                __try {
                                                    if ((uint8_t)(v398 & 1) == 0) {
                                                        __asm { fwait };
                                                        goto L_402699;
                                                    }
                                                    stack_storage->var_m8 = v397 + 1;
                                                    __asm { fwait };
                                                } __finally {
                                                    /* finally handler @ 0x4026D3 */
                                                    stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                                }
                                                stack_storage->var_m8 = stack_storage->var_m8 + 3;
                                                __asm { fwait };
                                            } __finally {
                                                /* finally handler @ 0x4026DD */
                                                stack_storage->var_m8 = stack_storage->var_m8 + 4;
                                            }
                                            v405 = stack_storage->var_m8 + 5;
                                            stack_storage->var_m8 = v405;
                                            v406 = v405;
L_4026C8:
                                            ;
                                            v407 = stack_storage->var_mC + 1;
                                            stack_storage->var_mC = v407;
                                            v396 = v407;
                                            v397 = v406;
                                            v398 = v407;
                                        }
                                    }
                                    __asm { fwait };
                                    __try {
                                        __asm { fwait };
                                        __try {
                                            if ((uint8_t)(v377 & 1) == 0) {
                                                __asm { fwait };
                                                goto L_4025C9;
                                            }
                                            v380 = v374 + 1;
                                            stack_storage->var_m8 = v380;
                                            __asm { fwait };
                                            v381 = v380;
                                            v382 = v375;
                                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                                            v384 = stack_storage->var_m8 + 10;
                                            stack_storage->var_m8 = v384;
                                            v381 = v384;
                                            v382 = (int32_t)stack_storage->var_mC;
                                        }
                                        v385 = v381 + 2;
                                        stack_storage->var_m8 = v385;
                                        __asm { fwait };
                                        v386 = v385;
                                        v387 = v382;
                                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                                        v386 = stack_storage->var_m8 + 0x14;
                                        v387 = (int32_t)stack_storage->var_mC;
                                    }
                                    v389 = v386 + 3;
                                    stack_storage->var_m8 = v389;
                                    v390 = v389;
                                    v391 = v387;
L_402627:
                                    ;
                                    v392 = v391 + 1;
                                    v374 = v390;
                                    v375 = v392;
                                    v376 = v392;
                                    v377 = v392;
                                }
                            }
                            __asm { fwait };
                            __try {
                                if ((uint8_t)(v364 & 1) == 0) {
                                    __asm { fwait };
                                    goto L_402538;
                                }
                                stack_storage->var_m8 = v361 + 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x40255B */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                            v368 = stack_storage->var_m8 + 3;
                            stack_storage->var_m8 = v368;
                            v369 = v368;
L_402554:
                            v370 = v362 + 1;
                            v361 = v369;
                            v362 = v370;
                            v363 = v370;
                            v364 = v370;
                        }
                    }
                    __asm { fwait };
                    __try {
                        if ((uint8_t)(v347 & 1) == 0) {
                            __asm { fwait };
                            goto L_4024A1;
                        }
                        v350 = v344 + 1;
                        stack_storage->var_m8 = v350;
                        __asm { fwait };
                        v351 = v350;
                        v352 = v345;
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v351 = stack_storage->var_m8 + 0x28;
                        v352 = (int32_t)stack_storage->var_mC;
                    }
                    v354 = v351 + 2;
                    stack_storage->var_m8 = v354;
                    v355 = v354;
                    v356 = v352;
L_4024D3:
                    ;
                    v357 = v356 + 1;
                    v344 = v355;
                    v345 = v357;
                    v346 = v357;
                    v347 = v357;
                }
L_4024A1:
                ;
                v355 = (int32_t)stack_storage->var_m8;
                v356 = v345;
                goto L_4024D3;
L_402538:
                ;
                v369 = (int32_t)stack_storage->var_m8;
                goto L_402554;
L_4025C9:
                ;
                v390 = (int32_t)stack_storage->var_m8;
                v391 = v375;
                goto L_402627;
L_402699:
                ;
                v406 = (int32_t)stack_storage->var_m8;
                goto L_4026C8;
L_4028F1:
                ;
                v460 = (int32_t)stack_storage->var_m8;
L_4028F4:
                ;
                if (v460 != 3) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v460;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test38...";
                sub_403CD0((int32_t)(uintptr_t)("    test38..."));
                v464 = 0;
                v465 = 0;
                v466 = 0;
                v467 = 0;
                v468 = 0;
                while (1) {
                    stack_storage->var_mC = v466;
                    stack_storage->var_m8 = v464;
                    if (v467 < 10) {
                        __asm { fwait };
                        __try {
                            if (v468 & 1) {
                                __asm { fwait };
                                goto L_402989;
                            }
                            stack_storage->var_m8 = v465 + 1;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x4029C0 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 2;
                        }
                        v470 = stack_storage->var_m8;
                        v472 = stack_storage->var_mC + 1;
                        v464 = v470 + 3;
                        v465 = v470 + 3;
                        v466 = v472;
                        v467 = v472;
                        v468 = v472;
                        continue;
                    }
                    v473 = v464;
                    goto L_40298C;
                }
L_402989:
                ;
                v473 = (int32_t)stack_storage->var_m8;
L_40298C:
                ;
                if (v473 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v473;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test39...";
                sub_403CD0((int32_t)(uintptr_t)("    test39..."));
                v478 = 0;
                v479 = 0;
                v480 = 0;
                v481 = 0;
                while (1) {
                    stack_storage->var_mC = v479;
                    stack_storage->var_m8 = v478;
                    if (v480 < 10) {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                if (v481 & 1) {
                                    __asm { fwait };
                                    goto L_402A15;
                                }
                                v484 = v478 + 1;
                                stack_storage->var_m8 = v484;
                                __asm { fwait };
                                v485 = v484;
                                v486 = v479;
                            } __except (EXCEPTION_EXECUTE_HANDLER) {
                                v488 = stack_storage->var_m8 + 10;
                                stack_storage->var_m8 = v488;
                                v485 = v488;
                                v486 = (int32_t)stack_storage->var_mC;
                            }
                            v489 = v485 + 2;
                            stack_storage->var_m8 = v489;
                            __asm { fwait };
                            v490 = v489;
                            v491 = v486;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            v490 = stack_storage->var_m8 + 0x14;
                            v491 = (int32_t)stack_storage->var_mC;
                        }
                        v493 = v491 + 1;
                        v478 = v490 + 3;
                        v479 = v493;
                        v480 = v493;
                        v481 = v493;
                        continue;
                    }
                    v494 = v478;
                    goto L_402A18;
                }
L_402A15:
                ;
                v494 = (int32_t)stack_storage->var_m8;
L_402A18:
                ;
                if (v494 != 6) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v494;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test40...";
                sub_403CD0((int32_t)(uintptr_t)("    test40..."));
                stack_storage->var_mC = 0;
                v498 = 0;
                v499 = 0;
                v500 = 0;
                v501 = 0;
                while (1) {
                    stack_storage->var_m8 = v500;
                    if (v498 < 10) {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                if (v501 & 1) {
                                    __asm { fwait };
                                    goto L_402ADC;
                                }
                                stack_storage->var_m8 = v499 + 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x402B2A */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x402B34 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                        }
                        v505 = stack_storage->var_m8;
                        v506 = stack_storage->var_mC + 1;
                        stack_storage->var_mC = v506;
                        v498 = v506;
                        v499 = v505 + 5;
                        v500 = v505 + 5;
                        v501 = v506;
                        continue;
                    }
                    v507 = v500;
                    goto L_402ADF;
                }
L_402ADC:
                ;
                v507 = (int32_t)stack_storage->var_m8;
L_402ADF:
                ;
                if (v507 != 0x15) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v507;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test41...";
                sub_403CD0((int32_t)(uintptr_t)("    test41..."));
                stack_storage->var_m8 = 0;
                stack_storage->var_mC = 0;
                __asm { fwait };
                #if defined(__clang__) && defined(_MSC_VER)
                {
                    extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                    extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                    int __neverd_seh_state[16];
                    if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402B80;
                #endif
                __try {
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402B77 */
                    v513 = stack_storage->var_m8 + 2;
                    stack_storage->var_m8 = v513;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_402B80;
                    #endif
                }
                #if defined(__clang__) && defined(_MSC_VER)
                }
                #endif
L_402B80:
                ;
                if (v513 != 2) {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v513;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test42...";
                sub_403CD0((int32_t)(uintptr_t)("    test42..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    #if defined(__clang__) && defined(_MSC_VER)
                    {
                        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                        int __neverd_seh_state[16];
                        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402BFA;
                    #endif
                    __try {
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x402BEC */
                        stack_storage->var_m8 = stack_storage->var_m8 + 2;
                        #if defined(__clang__) && defined(_MSC_VER)
                        __neverd_seh_restore(__neverd_seh_state, 1);
                        #else
                        goto L_402BFA;
                        #endif
                    }
                    #if defined(__clang__) && defined(_MSC_VER)
                    }
                    #endif
L_402BFA:
                    __asm { fwait };
                    goto L_402C07;
                } __finally {
                    /* finally handler @ 0x402C1F */
                    stack_storage->var_m8 = stack_storage->var_m8 + 5;
                }
L_402C07:
                ;
                v519 = (int32_t)stack_storage->var_m8;
                if (v519 != 7) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v519;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test43...";
                sub_403CD0((int32_t)(uintptr_t)("    test43..."));
                stack_storage->var_m8 = 0;
                stack_storage->var_mC = 0;
                __asm { fwait };
                #if defined(__clang__) && defined(_MSC_VER)
                {
                    extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                    extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                    int __neverd_seh_state[16];
                    if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402CA0;
                #endif
                __try {
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x402C8D */
                        stack_storage->var_m8 = stack_storage->var_m8 + 2;
                    }
                    stack_storage->var_m8 = stack_storage->var_m8 + 4;
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402C97 */
                    v528 = stack_storage->var_m8 + 5;
                    stack_storage->var_m8 = v528;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_402CA0;
                    #endif
                }
                #if defined(__clang__) && defined(_MSC_VER)
                }
                #endif
L_402CA0:
                ;
                if (v528 != 0xB) {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v528;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test44...";
                sub_403CD0((int32_t)(uintptr_t)("    test44..."));
                stack_storage->var_m8 = 0;
                stack_storage->var_mC = 1;
                t57_246 = stack_storage->var_m10;
                if (t57_246) {
                    if (t57_246 != 1) {
                        v532 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            v534 = stack_storage->var_m8 + 0x2A;
                            stack_storage->var_m8 = v534;
                            v532 = v534;
                            goto L_402D18;
                        }
                        v532 = (int32_t)stack_storage->var_m8;
                    }
L_402D18:
                    ;
                    if (v532 == 0) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v536 = v532;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v536;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v536 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v536;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test45...";
                sub_403CD0((int32_t)(uintptr_t)("    test45..."));
                stack_storage->var_m8 = 0;
                t57_250 = stack_storage->var_m10;
                if (t57_250) {
                    if (t57_250 != 1) {
                        v540 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            goto L_402D76;
                        } __finally {
                            /* finally handler @ 0x402D7B */
                            stack_storage->var_m8 = stack_storage->var_m8 + 2;
                        }
L_402D76:
                        ;
                        v540 = (int32_t)stack_storage->var_m8;
                    }
                    if (v540 == 2) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v543 = v540;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v543;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v543 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v543;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test46...";
                sub_403CD0((int32_t)(uintptr_t)("    test46..."));
                stack_storage->var_m8 = 0;
                t57_253 = stack_storage->var_m10;
                if (t57_253) {
                    if (t57_253 != 1) {
                        v546 = 0;
                        goto L_402E2E;
                    }
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            v548 = stack_storage->var_m8 + 10;
                            stack_storage->var_m8 = v548;
                            v549 = v548 + 2;
                            stack_storage->var_m8 = v549;
                            __asm { fwait };
                            v550 = v549;
                            goto L_402E21;
                        }
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v550 = stack_storage->var_m8 + 0x14;
                        v551 = v550 + 3;
                        stack_storage->var_m8 = v551;
                        v546 = v551;
                        goto L_402E2E;
                    }
                    v546 = (int32_t)stack_storage->var_m8;
                    goto L_402E2E;
                } else {
                    stack_storage->var_m8 = 100;
                    v553 = 100;
                    goto L_402E49;
                }
L_402E21:
                ;
                v551 = v550 + 3;
                stack_storage->var_m8 = v551;
                v546 = v551;
L_402E2E:
                ;
                if (v546 == 0) {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                } else {
                    v553 = v546;
L_402E49:
                    ;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v553;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test47...";
                sub_403CD0((int32_t)(uintptr_t)("    test47..."));
                stack_storage->var_m8 = 0;
                t57_260 = stack_storage->var_m10;
                if (t57_260) {
                    if (t57_260 != 1) {
                        v557 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                __asm { fwait };
                                goto L_402E94;
                            } __finally {
                                /* finally handler @ 0x402E99 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                        } __finally {
                            /* finally handler @ 0x402ED0 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                        }
L_402E94:
                        ;
                        v557 = (int32_t)stack_storage->var_m8;
                    }
                    if (v557 == 6) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v561 = v557;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v561;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v561 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v561;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test48...";
                sub_403CD0((int32_t)(uintptr_t)("    test48..."));
                stack_storage->var_m8 = 0;
                t57_263 = stack_storage->var_m10;
                if (t57_263) {
                    if (t57_263 != 1) {
                        v564 = 0;
                    } else {
                        __asm { fwait };
                        #if defined(__clang__) && defined(_MSC_VER)
                        {
                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                            int __neverd_seh_state[16];
                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402F39;
                        #endif
                        __try {
                            stack_storage->var_m8 = 1;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x402F2D */
                            v566 = stack_storage->var_m8 + 2;
                            stack_storage->var_m8 = v566;
                            v564 = v566;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_402F39;
                            #endif
                        }
                        #if defined(__clang__) && defined(_MSC_VER)
                        }
                        #endif
                    }
L_402F39:
                    ;
                    if (v564 == 3) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v568 = v564;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v568;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v568 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v568;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test49...";
                sub_403CD0((int32_t)(uintptr_t)("    test49..."));
                stack_storage->var_m8 = 0;
                t57_268 = stack_storage->var_m10;
                if (t57_268) {
                    if (t57_268 != 1) {
                        v572 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            #if defined(__clang__) && defined(_MSC_VER)
                            {
                                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                int __neverd_seh_state[16];
                                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402FB6;
                            #endif
                            __try {
                                stack_storage->var_m8 = 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x402FA8 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                #if defined(__clang__) && defined(_MSC_VER)
                                __neverd_seh_restore(__neverd_seh_state, 1);
                                #else
                                goto L_402FB6;
                                #endif
                            }
                            #if defined(__clang__) && defined(_MSC_VER)
                            }
                            #endif
L_402FB6:
                            __asm { fwait };
                            goto L_402FC3;
                        } __finally {
                            /* finally handler @ 0x402FC8 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 5;
                        }
L_402FC3:
                        ;
                        v572 = (int32_t)stack_storage->var_m8;
                    }
                    if (v572 == 8) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v576 = v572;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v576;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v576 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v576;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test50...";
                sub_403CD0((int32_t)(uintptr_t)("    test50..."));
                stack_storage->var_m8 = 0;
                t57_274 = stack_storage->var_m10;
                if (t57_274) {
                    if (t57_274 != 1) {
                        v580 = 0;
                    } else {
                        __asm { fwait };
                        #if defined(__clang__) && defined(_MSC_VER)
                        {
                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                            int __neverd_seh_state[16];
                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403070;
                        #endif
                        __try {
                            __asm { fwait };
                            __try {
                                stack_storage->var_m8 = 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x40305A */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403064 */
                            v584 = stack_storage->var_m8 + 5;
                            stack_storage->var_m8 = v584;
                            v580 = v584;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_403070;
                            #endif
                        }
                        #if defined(__clang__) && defined(_MSC_VER)
                        }
                        #endif
                    }
L_403070:
                    ;
                    if (v580 == 0xC) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v586 = v580;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v586;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v586 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v586;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test51...";
                sub_403CD0((int32_t)(uintptr_t)("    test51..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m30 = 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                    v591 = sub_401000(0);
                    stack_storage->var_m8 = (0 - (uint32_t)(v591 != 0) & 0x61) + 3;
                    __asm { fwait };
                    stack_storage->var_m30 = 0;
                } __finally {
                    /* finally handler @ 0x4030FD */
                    t57_286 = stack_storage->var_m8;
                    if (stack_storage->var_m30 == 0) {
                        stack_storage->var_m8 = t57_286 + 5;
                    }
                }
                v594 = (int32_t)stack_storage->var_m8;
                if (v594 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v594;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test52...";
                sub_403CD0((int32_t)(uintptr_t)("    test52..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m34 = 1;
                    stack_storage->var_mC = 0;
                    v598 = 0;
                    v599 = 0;
                    v600 = 0;
                    v601 = 0;
                    v602 = 0;
                    while (1) {
                        stack_storage->var_m20 = v598;
                        if (v598 < 10) {
                            *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v602;
                            v603 = sub_401000(v602);
                            if (v603 == v599) {
                                stack_storage->var_m8 = v600 + 3;
                                __asm { fwait };
                                stack_storage->var_m34 = 0;
                                __leave;
                            }
                        } else {
                            __asm { fwait };
                            stack_storage->var_m34 = 0;
                            __leave;
                        }
                        t57_280 = v601 + 100;
                        stack_storage->var_m8 = t57_280;
                        v605 = stack_storage->var_m20 + 1;
                        stack_storage->var_mC = v605;
                        v598 = v605;
                        v599 = v605;
                        v600 = t57_280;
                        v601 = t57_280;
                        v602 = v605;
                    }
                } __finally {
                    /* finally handler @ 0x4031A7 */
                    t57_288 = stack_storage->var_m8;
                    if (stack_storage->var_m34 == 0) {
                        stack_storage->var_m8 = t57_288 + 5;
                    }
                }
                v607 = (int32_t)stack_storage->var_m8;
                if (v607 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v607;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test53...";
                sub_403CD0((int32_t)(uintptr_t)("    test53..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m38 = 1;
                    stack_storage->var_m8 = 100;
                    if (stack_storage->var_m10 == 1) {
                        stack_storage->var_m8 = 3;
                    }
                    __asm { fwait };
                    stack_storage->var_m38 = 0;
                } __finally {
                    /* finally handler @ 0x403226 */
                    t57_290 = stack_storage->var_m8;
                    if (stack_storage->var_m38 == 0) {
                        stack_storage->var_m8 = t57_290 + 5;
                    }
                }
                v613 = (int32_t)stack_storage->var_m8;
                if (v613 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v613;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test54...";
                sub_403CD0((int32_t)(uintptr_t)("    test54..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m40 = 1;
                    __asm { fwait };
                    __try {
                        stack_storage->var_m3C = 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        v619 = sub_401000(0);
                        stack_storage->var_m8 = (0 - (uint32_t)(v619 != 0) & 0x61) + 3;
                        __asm { fwait };
                        stack_storage->var_m3C = 0;
                    } __finally {
                        /* finally handler @ 0x4032B2 */
                        t57_292 = stack_storage->var_m8;
                        if (stack_storage->var_m3C == 0) {
                            stack_storage->var_m8 = t57_292 + 5;
                        }
                    }
                    v621 = stack_storage->var_m8;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v621;
                    v622 = sub_401000(v621);
                    if (v622 == v621) {
                        v624 = v621 + 3;
                    } else {
                        v624 = v621 + 100;
                    }
                    stack_storage->var_m8 = v624;
                    __asm { fwait };
                    stack_storage->var_m40 = 0;
                } __finally {
                    /* finally handler @ 0x4032F1 */
                    t57_294 = stack_storage->var_m8;
                    if (stack_storage->var_m40 == 0) {
                        stack_storage->var_m8 = t57_294 + 5;
                    }
                }
                v626 = (int32_t)stack_storage->var_m8;
                if (v626 != 0x10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v626;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test55...";
                sub_403CD0((int32_t)(uintptr_t)("    test55..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m48 = 1;
                    __asm { fwait };
                    #if defined(__clang__) && defined(_MSC_VER)
                    {
                        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                        int __neverd_seh_state[16];
                        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4033A5;
                    #endif
                    __try {
                        stack_storage->var_m44 = 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        v630 = sub_401000(0);
                        stack_storage->var_m8 = (0 - (uint32_t)(v630 != 0) & 0x61) + 3;
                        __asm { fwait };
                        stack_storage->var_m44 = 0;
                    } __finally {
                        /* finally handler @ 0x403398 */
                        if (stack_storage->var_m44 == 0) {
                            stack_storage->var_m8 = stack_storage->var_m8 + 5;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_4033A5;
                            #endif
                        }
                    }
                    #if defined(__clang__) && defined(_MSC_VER)
                    }
                    #endif
                    stack_storage->var_m8 = stack_storage->var_m8 + 100;
                    while (1) {
                        __asm { fwait };
                        stack_storage->var_m48 = 0;
                        __leave;
L_4033A5:
                        __asm { fwait };
                    }
                } __finally {
                    /* finally handler @ 0x4033B0 */
                    t57_300 = stack_storage->var_m8;
                    if (stack_storage->var_m48 == 0) {
                        stack_storage->var_m8 = t57_300 + 5;
                    }
                }
                v635 = (int32_t)stack_storage->var_m8;
                if (v635 != 0xD) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v635;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test56...";
                sub_403CD0((int32_t)(uintptr_t)("    test56..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m8 = 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                    *(uint32_t *)&stack_storage->var_mF0 = 0;
                    stack_storage->var_mF4 = 0;
                    stack_storage->var_mF8 = 0xC0000095;
                    RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    __asm { fwait };
                } __except ((int32_t)stack_storage->var_m8) {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m4C = 1;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        __asm { fwait };
                        stack_storage->var_m4C = 0;
                    } __finally {
                        /* finally handler @ 0x403458 */
                        t57_306 = stack_storage->var_m8;
                        if (stack_storage->var_m4C == 0) {
                            stack_storage->var_m8 = t57_306 + 5;
                        }
                    }
                    v648 = (int32_t)stack_storage->var_m8;
                    goto L_403443;
                }
                v648 = (int32_t)stack_storage->var_m8;
L_403443:
                ;
                if (v648 != 9) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v648;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test57...";
                sub_403CD0((int32_t)(uintptr_t)("    test57..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m50 = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m50 = 0;
                } __finally {
                    /* finally handler @ 0x4034C8 */
                    if (stack_storage->var_m50 == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m54 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m54 = 0;
                        } __finally {
                            /* finally handler @ 0x4034F7 */
                            t57_311 = stack_storage->var_m8;
                            if (stack_storage->var_m54 == 0) {
                                stack_storage->var_m8 = t57_311 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v657 = (int32_t)stack_storage->var_m8;
                if (v657 != 9) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v657;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test58...";
                sub_403CD0((int32_t)(uintptr_t)("    test58..."));
                *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"skipped\n";
                sub_403CD0((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mF4 = (uintptr_t)"    test59...";
                sub_403CD0((int32_t)(uintptr_t)("    test59..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m8 = 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                    *(uint32_t *)&stack_storage->var_mF0 = 0;
                    stack_storage->var_mF4 = 0;
                    stack_storage->var_mF8 = 0xC0000095;
                    RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    __asm { fwait };
                } __except ((int32_t)stack_storage->var_m8) {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                        __asm { fwait };
                    } __except (stack_storage->var_m8 - 3) {
                        v678 = stack_storage->var_m8 + 5;
                        stack_storage->var_m8 = v678;
                        v679 = v678;
                        goto L_4035B8;
                    }
                    v679 = (int32_t)stack_storage->var_m8;
L_4035B8:
                    ;
                    v680 = v679;
                    goto L_4035BF;
                }
                v680 = (int32_t)stack_storage->var_m8;
L_4035BF:
                ;
                if (v680 != 9) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v680;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test60...";
                sub_403CD0((int32_t)(uintptr_t)("    test60..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                    }
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                    *(uint32_t *)&stack_storage->var_mF0 = 0;
                    stack_storage->var_mF4 = 0;
                    stack_storage->var_mF8 = 0xC0000095;
                    RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v692 = stack_storage->var_m8 + 3;
                    stack_storage->var_m8 = v692;
                    v693 = v692;
                    goto L_403652;
                }
                v693 = (int32_t)stack_storage->var_m8;
L_403652:
                ;
                if (v693 != 3) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v693;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test61...";
                sub_403CD0((int32_t)(uintptr_t)("    test61..."));
                *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"skipped\n";
                sub_403CD0((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mF4 = (uintptr_t)"    test62...";
                sub_403CD0((int32_t)(uintptr_t)("    test62..."));
                stack_storage->var_mF8 = 0;
                stack_storage->var_mFC = 0;
                stack_storage->var_m100 = (uintptr_t)&stack_storage->var_m1C;
                t57_326 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
                _controlfp_s((uint32_t *)&stack_storage->var_m1C, 0, 0);
                stack_storage->var_m104 = 0x8001F;
                t57_327 = stack_storage->var_m1C;
                stack_storage->var_m108 = t57_327 & 0xFFFFFFFB;
                stack_storage->var_m10C = (uintptr_t)&stack_storage->var_m1C;
                ((uint32_t (*)())(uintptr_t)(t57_326))((uintptr_t)&stack_storage->var_m1C, t57_327 & 0xFFFFFFFB, 0x8001F);
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    t193 = 0x7E444ECD0D33972B;
                    stack_storage->var_mF0 = t193;
                    v712 = __builtin_bit_cast(unsigned _BitInt(80), (long double)(sub_401010((int32_t)t193, (int32_t)((uint64_t)t193 >> 32))));
                    *(uint64_t *)&stack_storage->var_m9C = __builtin_bit_cast(uint64_t, (double)(neverd_x87_narrow64(__builtin_bit_cast(long double, (unsigned _BitInt(80))(v712)))));
                    __asm { fwait };
                    __try {
                        t193_2 = 0x3FF0000000000000;
                        stack_storage->var_mF0 = t193_2;
                        v713 = __builtin_bit_cast(unsigned _BitInt(80), (long double)(sub_401010((int32_t)t193_2, (int32_t)((uint64_t)t193_2 >> 32))));
                        *(uint64_t *)&stack_storage->var_m9C = __builtin_bit_cast(uint64_t, (double)(neverd_x87_narrow64(__builtin_bit_cast(long double, (unsigned _BitInt(80))(v713)))));
                        __asm { fwait };
                        v714 = 0;
                        v715 = t57_326;
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v717 = stack_storage->var_m8 + 3;
                        stack_storage->var_m8 = v717;
                        t57_331 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
                        v714 = v717;
                        v715 = t57_331;
                    }
                    __asm { fwait };
                    v718 = v714;
                    v719 = v715;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v721 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v721;
                    t57_334 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
                    v718 = v721;
                    v719 = t57_334;
                }
                if (v718 != 1) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v718;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0x8001F;
                t57_335 = stack_storage->var_m1C;
                *(int32_t *)&stack_storage->var_mF0 = t57_335;
                stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_m1C;
                ((uint32_t (*)())(uintptr_t)(v719))((uintptr_t)&stack_storage->var_m1C, t57_335, 0x8001F);
                stack_storage->var_mF8 = (uintptr_t)"    test63...";
                sub_403CD0((int32_t)(uintptr_t)("    test63..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x4037C8 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v737 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v737;
                    v738 = v737;
                    goto L_4037FC;
                }
                v738 = (int32_t)stack_storage->var_m8;
L_4037FC:
                ;
                if (v738 != 10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v738;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test64...";
                sub_403CD0((int32_t)(uintptr_t)("    test64..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403874 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v757 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v757;
                    v758 = v757;
                    goto L_4038A3;
                }
                v758 = (int32_t)stack_storage->var_m8;
L_4038A3:
                ;
                if (v758 != 10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v758;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test65...";
                sub_403CD0((int32_t)(uintptr_t)("    test65..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t221 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x403908 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_347 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_348 = stack_storage->var_m18;
                        t57_349 = *(uint32_t *)((uint32_t)t57_348);
                        *(int32_t *)((uint32_t)t57_348) = t57_349 + t57_347;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v765 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v766 = v765;
                    v767 = t221;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v769 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v769;
                    v766 = v769;
                    v767 = stack_storage->var_m18;
                }
                if (v766 != 10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v766;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test66...";
                sub_403CD0((int32_t)(uintptr_t)("    test66..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t57_355 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_356 = *(uint32_t *)((uint32_t)v767);
                        *(int32_t *)((uint32_t)v767) = t57_356 + t57_355;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x4039B5 */
                        t57_358 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_361 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_362 = *(uint32_t *)((uint32_t)t57_358);
                        *(int32_t *)((uint32_t)t57_358) = t57_362 + t57_361;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v776 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v777 = v776;
                    v778 = v767;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v780 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v780;
                    v777 = v780;
                    v778 = stack_storage->var_m18;
                }
                if (v777 != 10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v777;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test67...";
                sub_403CD0((int32_t)(uintptr_t)("    test67..."));
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_368 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_369 = *(uint32_t *)((uint32_t)v778);
                        *(int32_t *)((uint32_t)v778) = t57_369 + t57_368;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A4E */
                        t57_371 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A77 */
                            t57_376 = stack_storage->var_m8;
                            if (t57_376) {
                                stack_storage->var_m8 = t57_376 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t57_373 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_374 = *(uint32_t *)((uint32_t)t57_371);
                        *(int32_t *)((uint32_t)t57_371) = t57_374 + t57_373;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v790 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v790;
                    v791 = v790;
                    goto L_403A9D;
                }
                v791 = (int32_t)stack_storage->var_m8;
L_403A9D:
                ;
                if (v791 != 2) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v791;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test68...";
                sub_403CD0((int32_t)(uintptr_t)("    test68..."));
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B07 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B37 */
                            t57_380 = stack_storage->var_m8;
                            if (t57_380) {
                                stack_storage->var_m8 = t57_380 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v811 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v811;
                    v812 = v811;
                    goto L_403B5A;
                }
                v812 = (int32_t)stack_storage->var_m8;
L_403B5A:
                ;
                if (v812 != 2) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v812;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
                }
                sub_4046B0();
                sub_404B40();
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"End of exception test\n";
                sub_403CD0((int32_t)(uintptr_t)("End of exception test\n"));
                return 0;
L_403BF7:
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403C28 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
                        *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mDC;
                        __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mDC, 1);
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v248 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v248;
                    v249 = v248;
                    continue;
                }
                break;
            }
        }
    }
    goto L_403BF7;
}

/* neverd.entry: 0x403CD0 */
int32_t sub_403CD0(int32_t arg0) {if (!arg0) ExitProcess(49); int n = printf("%s",(const char*)arg0); fflush(0); return n;}

/* neverd.entry: 0x403CF0 */
int32_t sub_403CF0(void) {
    sub_403CD0((int32_t)(uintptr_t)("filter entered..."));
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403D10 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403D10, 0x403DB9)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x4082D8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x403D26, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x403D7E, handler=0x403D91
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x403D65
 * registration.state_store[0]: store=0x403D36, end=0x403D3D, level=0, width=4
 * registration.state_store[1]: store=0x403D3D, end=0x403D44, level=1, width=4
 * registration.state_store[2]: store=0x403D50, end=0x403D57, level=0, width=4
 * registration.state_store[3]: store=0x403DA1, end=0x403DA8, level=-1, width=4
 */
void sub_403D10(void* arg0, void* arg1) {
    uint32_t var_m20;
    uint32_t t17_16;
    uint32_t t17_2;
    uint32_t t17_7;
    uint32_t t17_8;

    __try {
        __try {
            var_m20 = 1;
            t17_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_2 + 1;
            var_m20 = 0;
        } __finally {
            /* finally handler @ 0x403D65 */
            if (var_m20) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 1) {
                    t17_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_7 + 1;
                } else {
                    t17_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_8 + 1;
                }
            }
        }
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 1) ? (sub_403CF0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 2) {
            t17_16 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_16 + 1;
        }
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403DC0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403DC0, 0x403E63)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x4082F0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x403DD6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x403E32, handler=0x403E43
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x403E15
 * registration.state_store[0]: store=0x403DE6, end=0x403DED, level=0, width=4
 * registration.state_store[1]: store=0x403DED, end=0x403DF4, level=1, width=4
 * registration.state_store[2]: store=0x403E00, end=0x403E07, level=0, width=4
 * registration.state_store[3]: store=0x403E4B, end=0x403E52, level=-1, width=4
 */
void sub_403DC0(void* arg0, void* arg1) {
    uint32_t var_m20;
    uint32_t t17_13;
    uint32_t t17_2;
    uint32_t t17_7;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403E48;
        #endif
        __try {
            var_m20 = 1;
            t17_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_2 + 1;
            var_m20 = 0;
        } __finally {
            /* finally handler @ 0x403E15 */
            if (var_m20) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 2) {
                    sub_403CF0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_403E48;
                    #endif
                }
                t17_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_7 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 2), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 2) {
        t17_13 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_13 + 1;
    }
L_403E48:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403E70 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403E70, 0x403F6D)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x408308, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x403E86, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x403F39, handler=0x403F4D
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x403F1F
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x403EE6
 * registration.state_store[0]: store=0x403E96, end=0x403E9D, level=0, width=4
 * registration.state_store[1]: store=0x403E9D, end=0x403EA4, level=1, width=4
 * registration.state_store[2]: store=0x403EAB, end=0x403EB2, level=2, width=4
 * registration.state_store[3]: store=0x403EBE, end=0x403EC5, level=1, width=4
 * registration.state_store[4]: store=0x403ED1, end=0x403ED8, level=0, width=4
 * registration.state_store[5]: store=0x403F55, end=0x403F5C, level=-1, width=4
 */
void sub_403E70(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t21_11;
    uint32_t t21_16;
    uint32_t t21_17;
    uint32_t t21_2;
    uint32_t t21_23;
    uint32_t t21_7;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_cleaned = 0;
        #endif
        __try {
            var_m24 = 1;
            #if defined(__clang__) && defined(_MSC_VER)
            {
                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                int __neverd_seh_state[16];
                if (__neverd_seh_save(__neverd_seh_state, 0)) return;
            #endif
            __try {
                var_m20 = 1;
                t21_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_2 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x403EE6 */
                if (var_m20) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 3) {
                        t21_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_7 + 3;
                        #if defined(__clang__) && defined(_MSC_VER)
                        __neverd_seh_restore(__neverd_seh_state, 1);
                        #else
                        return;
                        #endif
                    }
                    t21_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_11 + 1;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x403F1F */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_cleaned) {
                __neverd_seh_cleaned = 1;
            #endif
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 6) {
                    t21_16 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_16 + 3;
                } else {
                    t21_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_17 + 1;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 3), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 3) ? (sub_403CF0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t21_23 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_23 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403F70 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403F70, 0x40406F)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x408330, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x403F86, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x40403E, handler=0x40404F
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40401F
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x403FE6
 * registration.state_store[0]: store=0x403F96, end=0x403F9D, level=0, width=4
 * registration.state_store[1]: store=0x403F9D, end=0x403FA4, level=1, width=4
 * registration.state_store[2]: store=0x403FAB, end=0x403FB2, level=2, width=4
 * registration.state_store[3]: store=0x403FBE, end=0x403FC5, level=1, width=4
 * registration.state_store[4]: store=0x403FD1, end=0x403FD8, level=0, width=4
 * registration.state_store[5]: store=0x404057, end=0x40405E, level=-1, width=4
 */
void sub_403F70(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t21_11;
    uint32_t t21_16;
    uint32_t t21_17;
    uint32_t t21_2;
    uint32_t t21_24;
    uint32_t t21_7;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_cleaned = 0;
        #endif
        __try {
            var_m24 = 1;
            #if defined(__clang__) && defined(_MSC_VER)
            {
                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                int __neverd_seh_state[16];
                if (__neverd_seh_save(__neverd_seh_state, 0)) return;
            #endif
            __try {
                var_m20 = 1;
                t21_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_2 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x403FE6 */
                if (var_m20) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 4) {
                        t21_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_7 + 4;
                        #if defined(__clang__) && defined(_MSC_VER)
                        __neverd_seh_restore(__neverd_seh_state, 1);
                        #else
                        return;
                        #endif
                    }
                    t21_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_11 + 1;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x40401F */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_cleaned) {
                __neverd_seh_cleaned = 1;
            #endif
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 8) {
                    t21_16 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_16 + 4;
                    sub_403CF0();
                } else {
                    t21_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_17 + 1;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 4), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 4) {
        t21_24 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_24 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404070 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404070, 0x40414E)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x408358, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404086, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404119, handler=0x40412E
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4040FE
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x4040E6
 * registration.state_store[0]: store=0x404096, end=0x40409D, level=0, width=4
 * registration.state_store[1]: store=0x40409D, end=0x4040A4, level=1, width=4
 * registration.state_store[2]: store=0x4040AB, end=0x4040B2, level=2, width=4
 * registration.state_store[3]: store=0x4040BE, end=0x4040C5, level=1, width=4
 * registration.state_store[4]: store=0x4040D1, end=0x4040D8, level=0, width=4
 * registration.state_store[5]: store=0x404136, end=0x40413D, level=-1, width=4
 */
void sub_404070(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t18_13;
    uint32_t t18_14;
    uint32_t t18_19;
    uint32_t t18_2;
    uint32_t t18_7;
    uint32_t t18_8;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404133;
        #endif
        __try {
            var_m24 = 1;
            __try {
                var_m20 = 1;
                t18_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_2 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x4040E6 */
                if (var_m20) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 5) {
                        t18_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_7 + 5;
                    } else {
                        t18_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_8 + 1;
                    }
                }
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x4040FE */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 10) {
                    t18_13 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_13 + 5;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404133;
                    #endif
                }
                t18_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_14 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 5), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 5) ? (sub_403CF0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t18_19 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_19 + 1;
    }
L_404133:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404150 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404150, 0x40422F)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x408380, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404166, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x4041FE, handler=0x40420F
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4041DE
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x4041C6
 * registration.state_store[0]: store=0x404176, end=0x40417D, level=0, width=4
 * registration.state_store[1]: store=0x40417D, end=0x404184, level=1, width=4
 * registration.state_store[2]: store=0x40418B, end=0x404192, level=2, width=4
 * registration.state_store[3]: store=0x40419E, end=0x4041A5, level=1, width=4
 * registration.state_store[4]: store=0x4041B1, end=0x4041B8, level=0, width=4
 * registration.state_store[5]: store=0x404217, end=0x40421E, level=-1, width=4
 */
void sub_404150(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t18_13;
    uint32_t t18_14;
    uint32_t t18_2;
    uint32_t t18_20;
    uint32_t t18_7;
    uint32_t t18_8;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404214;
        #endif
        __try {
            var_m24 = 1;
            __try {
                var_m20 = 1;
                t18_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_2 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x4041C6 */
                if (var_m20) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 6) {
                        t18_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_7 + 6;
                    } else {
                        t18_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_8 + 1;
                    }
                }
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x4041DE */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0xC) {
                    t18_13 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_13 + 6;
                    sub_403CF0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404214;
                    #endif
                }
                t18_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_14 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 6), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 6) {
        t18_20 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_20 + 1;
    }
L_404214:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404230 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404230, 0x404344)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x4083A8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404246, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x40430F, handler=0x404324
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4042F4
 * registration.scope[2]: except, enclosing=1, filter=0x4042BC, handler=0x4042CD
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x4042A1
 * registration.state_store[0]: store=0x404256, end=0x40425D, level=0, width=4
 * registration.state_store[1]: store=0x40425D, end=0x404264, level=1, width=4
 * registration.state_store[2]: store=0x40426B, end=0x404272, level=2, width=4
 * registration.state_store[3]: store=0x404272, end=0x404279, level=3, width=4
 * registration.state_store[4]: store=0x404285, end=0x40428C, level=2, width=4
 * registration.state_store[5]: store=0x404298, end=0x40429F, level=1, width=4
 * registration.state_store[6]: store=0x4042D5, end=0x4042DC, level=1, width=4
 * registration.state_store[7]: store=0x4042DF, end=0x4042E6, level=0, width=4
 * registration.state_store[8]: store=0x40432C, end=0x404333, level=-1, width=4
 */
void sub_404230(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t18_16;
    uint32_t t18_2;
    uint32_t t18_22;
    uint32_t t18_23;
    uint32_t t18_28;
    uint32_t t18_7;
    uint32_t t18_8;
    uint32_t t18_9;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404329;
        #endif
        __try {
            var_m24 = 1;
            __try {
                __try {
                    var_m20 = 1;
                    t18_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_2 + 1;
                    var_m20 = 0;
                } __finally {
                    /* finally handler @ 0x4042A1 */
                    if (var_m20) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 7) {
                            t18_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_7 + 7;
                            t18_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_8 + 1;
                        } else {
                            t18_9 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_9 + 10;
                        }
                    }
                }
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 7), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 7) {
                t18_16 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_16 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x4042F4 */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) {
                    t18_22 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_22 + 7;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404329;
                    #endif
                }
                t18_23 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_23 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 7), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) ? (sub_403CF0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t18_28 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_28 + 1;
    }
L_404329:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404350 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404350, 0x404465)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x4083D8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404366, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404434, handler=0x404445
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404414
 * registration.scope[2]: except, enclosing=1, filter=0x4043DC, handler=0x4043ED
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x4043C1
 * registration.state_store[0]: store=0x404376, end=0x40437D, level=0, width=4
 * registration.state_store[1]: store=0x40437D, end=0x404384, level=1, width=4
 * registration.state_store[2]: store=0x40438B, end=0x404392, level=2, width=4
 * registration.state_store[3]: store=0x404392, end=0x404399, level=3, width=4
 * registration.state_store[4]: store=0x4043A5, end=0x4043AC, level=2, width=4
 * registration.state_store[5]: store=0x4043B8, end=0x4043BF, level=1, width=4
 * registration.state_store[6]: store=0x4043F5, end=0x4043FC, level=1, width=4
 * registration.state_store[7]: store=0x4043FF, end=0x404406, level=0, width=4
 * registration.state_store[8]: store=0x40444D, end=0x404454, level=-1, width=4
 */
void sub_404350(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t18_16;
    uint32_t t18_2;
    uint32_t t18_22;
    uint32_t t18_23;
    uint32_t t18_29;
    uint32_t t18_7;
    uint32_t t18_8;
    uint32_t t18_9;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40444A;
        #endif
        __try {
            var_m24 = 1;
            __try {
                __try {
                    var_m20 = 1;
                    t18_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_2 + 1;
                    var_m20 = 0;
                } __finally {
                    /* finally handler @ 0x4043C1 */
                    if (var_m20) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 8) {
                            t18_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_7 + 8;
                            t18_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_8 + 1;
                        } else {
                            t18_9 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_9 + 10;
                        }
                    }
                }
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 8), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 8) {
                t18_16 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_16 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x404414 */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x20) {
                    t18_22 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_22 + 8;
                    sub_403CF0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_40444A;
                    #endif
                }
                t18_23 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_23 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 8), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 0x20) {
        t18_29 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_29 + 1;
    }
L_40444A:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404470 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404470, 0x404583)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x408408, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404486, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404552, handler=0x404563
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404537
 * registration.scope[2]: except, enclosing=1, filter=0x4044FC, handler=0x404510
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x4044E1
 * registration.state_store[0]: store=0x404496, end=0x40449D, level=0, width=4
 * registration.state_store[1]: store=0x40449D, end=0x4044A4, level=1, width=4
 * registration.state_store[2]: store=0x4044AB, end=0x4044B2, level=2, width=4
 * registration.state_store[3]: store=0x4044B2, end=0x4044B9, level=3, width=4
 * registration.state_store[4]: store=0x4044C5, end=0x4044CC, level=2, width=4
 * registration.state_store[5]: store=0x4044D8, end=0x4044DF, level=1, width=4
 * registration.state_store[6]: store=0x404518, end=0x40451F, level=1, width=4
 * registration.state_store[7]: store=0x404522, end=0x404529, level=0, width=4
 * registration.state_store[8]: store=0x40456B, end=0x404572, level=-1, width=4
 */
void sub_404470(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t18_15;
    uint32_t t18_2;
    uint32_t t18_21;
    uint32_t t18_22;
    uint32_t t18_28;
    uint32_t t18_7;
    uint32_t t18_8;
    uint32_t t18_9;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404568;
        #endif
        __try {
            var_m24 = 1;
            __try {
                __try {
                    var_m20 = 1;
                    t18_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_2 + 1;
                    var_m20 = 0;
                } __finally {
                    /* finally handler @ 0x4044E1 */
                    if (var_m20) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 9) {
                            t18_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_7 + 9;
                            t18_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_8 + 1;
                        } else {
                            t18_9 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_9 + 10;
                        }
                    }
                }
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 9), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 9) ? (sub_403CF0()) : (EXCEPTION_CONTINUE_SEARCH)) {
                t18_15 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_15 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x404537 */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x24) {
                    t18_21 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_21 + 9;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404568;
                    #endif
                }
                t18_22 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_22 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 9), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 0x24) {
        t18_28 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_28 + 1;
    }
L_404568:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404590 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404590, 0x4046A5)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x408438, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4045A6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404674, handler=0x404685
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404659
 * registration.scope[2]: except, enclosing=1, filter=0x404621, handler=0x404632
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x404601
 * registration.state_store[0]: store=0x4045B6, end=0x4045BD, level=0, width=4
 * registration.state_store[1]: store=0x4045BD, end=0x4045C4, level=1, width=4
 * registration.state_store[2]: store=0x4045CB, end=0x4045D2, level=2, width=4
 * registration.state_store[3]: store=0x4045D2, end=0x4045D9, level=3, width=4
 * registration.state_store[4]: store=0x4045E5, end=0x4045EC, level=2, width=4
 * registration.state_store[5]: store=0x4045F8, end=0x4045FF, level=1, width=4
 * registration.state_store[6]: store=0x40463A, end=0x404641, level=1, width=4
 * registration.state_store[7]: store=0x404644, end=0x40464B, level=0, width=4
 * registration.state_store[8]: store=0x40468D, end=0x404694, level=-1, width=4
 */
void sub_404590(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t18_16;
    uint32_t t18_2;
    uint32_t t18_22;
    uint32_t t18_23;
    uint32_t t18_29;
    uint32_t t18_7;
    uint32_t t18_8;
    uint32_t t18_9;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40468A;
        #endif
        __try {
            var_m24 = 1;
            __try {
                __try {
                    var_m20 = 1;
                    t18_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_2 + 1;
                    var_m20 = 0;
                } __finally {
                    /* finally handler @ 0x404601 */
                    if (var_m20) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 10) {
                            t18_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_7 + 10;
                            sub_403CF0();
                            t18_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_8 + 1;
                        } else {
                            t18_9 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_9 + 10;
                        }
                    }
                }
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 10), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 10) {
                t18_16 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_16 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x404659 */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x28) {
                    t18_22 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_22 + 10;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_40468A;
                    #endif
                }
                t18_23 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_23 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 10), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 0x28) {
        t18_29 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_29 + 1;
    }
L_40468A:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4046B0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4046B0, 0x404B38)
 * highir.structured_regions=10, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x408468, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4046C6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404701, handler=0x404707
 * registration.scope[1]: except, enclosing=-1, filter=0x40476E, handler=0x404774
 * registration.scope[2]: except, enclosing=-1, filter=0x4047DB, handler=0x4047E1
 * registration.scope[3]: except, enclosing=-1, filter=0x404848, handler=0x40484E
 * registration.scope[4]: except, enclosing=-1, filter=0x4048B5, handler=0x4048BB
 * registration.scope[5]: except, enclosing=-1, filter=0x404922, handler=0x404928
 * registration.scope[6]: except, enclosing=-1, filter=0x40498F, handler=0x404995
 * registration.scope[7]: except, enclosing=-1, filter=0x4049FC, handler=0x404A02
 * registration.scope[8]: except, enclosing=-1, filter=0x404A69, handler=0x404A6F
 * registration.scope[9]: except, enclosing=-1, filter=0x404AD6, handler=0x404ADC
 * registration.state_store[0]: store=0x4046EA, end=0x4046F1, level=0, width=4
 * registration.state_store[1]: store=0x404717, end=0x40471E, level=-1, width=4
 * registration.state_store[2]: store=0x404757, end=0x40475E, level=1, width=4
 * registration.state_store[3]: store=0x404784, end=0x40478B, level=-1, width=4
 * registration.state_store[4]: store=0x4047C4, end=0x4047CB, level=2, width=4
 * registration.state_store[5]: store=0x4047F1, end=0x4047F8, level=-1, width=4
 * registration.state_store[6]: store=0x404831, end=0x404838, level=3, width=4
 * registration.state_store[7]: store=0x40485E, end=0x404865, level=-1, width=4
 * registration.state_store[8]: store=0x40489E, end=0x4048A5, level=4, width=4
 * registration.state_store[9]: store=0x4048CB, end=0x4048D2, level=-1, width=4
 * registration.state_store[10]: store=0x40490B, end=0x404912, level=5, width=4
 * registration.state_store[11]: store=0x404938, end=0x40493F, level=-1, width=4
 * registration.state_store[12]: store=0x404978, end=0x40497F, level=6, width=4
 * registration.state_store[13]: store=0x4049A5, end=0x4049AC, level=-1, width=4
 * registration.state_store[14]: store=0x4049E5, end=0x4049EC, level=7, width=4
 * registration.state_store[15]: store=0x404A12, end=0x404A19, level=-1, width=4
 * registration.state_store[16]: store=0x404A52, end=0x404A59, level=8, width=4
 * registration.state_store[17]: store=0x404A7F, end=0x404A86, level=-1, width=4
 * registration.state_store[18]: store=0x404ABF, end=0x404AC6, level=9, width=4
 * registration.state_store[19]: store=0x404AEC, end=0x404AF3, level=-1, width=4
 */
int32_t sub_4046B0(void) {
    _Alignas(16) struct frame_4046B0 {
        uint8_t gap0[16];
        uint8_t var_m30[4];
        uint8_t var_m2C[12];
        int32_t var_m20;
        uint8_t gap24[8];
        int32_t var_m14;
        uint8_t gap30[32];
    } stack_storage;
    sub_403CD0((int32_t)(uintptr_t)("    test69..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403D10((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CD0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 2) {
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CD0((int32_t)(uintptr_t)("    test70..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403DC0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CD0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 2) {
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CD0((int32_t)(uintptr_t)("    test71..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403E70((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CD0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 9) {
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CD0((int32_t)(uintptr_t)("    test72..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403F70((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CD0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0xC) {
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CD0((int32_t)(uintptr_t)("    test73..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404070((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CD0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0xF) {
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CD0((int32_t)(uintptr_t)("    test74..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404150((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CD0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x12) {
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CD0((int32_t)(uintptr_t)("    test75..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404230((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CD0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x23) {
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CD0((int32_t)(uintptr_t)("    test76..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404350((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CD0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x28) {
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CD0((int32_t)(uintptr_t)("    test77..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404470((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CD0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x2D) {
        sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CD0((int32_t)(uintptr_t)("    test78..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404590((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CD0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x32) {
        return sub_403CD0((int32_t)(uintptr_t)("failed, count = %d\n"));
    }
    return sub_403CD0((int32_t)(uintptr_t)("succeeded\n"));
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404B40 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404B40, 0x404DC1)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x408688, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404B56, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404B9B, handler=0x404BAE
 * registration.state_store[0]: store=0x404B7A, end=0x404B81, level=0, width=4
 * registration.state_store[1]: store=0x404B8F, end=0x404B96, level=-1, width=4
 * registration.state_store[2]: store=0x404BB8, end=0x404BBF, level=-1, width=4
 */
int32_t sub_404B40(void) {
    _Alignas(16) struct frame_404B40 {
        uint8_t gap0[64];
        uint8_t var_m30[16];
        uint32_t var_m20;
        uint8_t gap54[8];
        int32_t var_m14;
        uint8_t gap60[32];
    } stack_storage;
    int32_t v14;
    int32_t v31;
    uint32_t v7;
    int32_t v8;

    sub_403CD0((int32_t)(uintptr_t)("    test79..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404DD0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (sub_403CD0((int32_t)(uintptr_t)("filter 2...")), EXCEPTION_EXECUTE_HANDLER) {
        v7 = stack_storage.var_m20 + 1;
        stack_storage.var_m20 = v7;
        v8 = v7;
        goto L_404BBF;
    }
    v8 = (int32_t)stack_storage.var_m20;
L_404BBF:
    ;
    sub_403CD0((v8 != 3 ? (int32_t)"failed\n" : (int32_t)"passed\n"));
    sub_403CD0((int32_t)(uintptr_t)("    test80..."));
    v14 = sub_404E80();
    sub_403CD0((v14 ? (int32_t)"failed\n" : (int32_t)"passed\n"));
    sub_403CD0((int32_t)(uintptr_t)("    test81..."));
    stack_storage.var_m20 = 0;
    sub_404F50((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403CD0(((int32_t)stack_storage.var_m20 == 1 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403CD0((int32_t)(uintptr_t)("    test82..."));
    stack_storage.var_m20 = 1;
    sub_405640((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403CD0(((int32_t)stack_storage.var_m20 == 0 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403CD0((int32_t)(uintptr_t)("    test83..."));
    v31 = sub_404FD0();
    sub_403CD0((v31 ? (int32_t)"failed\n" : (int32_t)"passed\n"));
    sub_403CD0((int32_t)(uintptr_t)("    test84..."));
    stack_storage.var_m20 = 0;
    sub_4050B0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403CD0(((int32_t)stack_storage.var_m20 == 2 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403CD0((int32_t)(uintptr_t)("    test85..."));
    stack_storage.var_m20 = 0;
    sub_405170((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403CD0(((int32_t)stack_storage.var_m20 == 7 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403CD0((int32_t)(uintptr_t)("    test86..."));
    stack_storage.var_m20 = 0;
    sub_4052E0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 4) {
        sub_403CD0((int32_t)(uintptr_t)("passed\n"));
    } else {
        sub_403CD0((int32_t)(uintptr_t)("failed %d\n"));
    }
    sub_403CD0((int32_t)(uintptr_t)("    test87..."));
    sub_403CD0((int32_t)(uintptr_t)("skipped\n"));
    sub_403CD0((int32_t)(uintptr_t)("    test88..."));
    stack_storage.var_m20 = 0;
    sub_4053F0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 6) {
        sub_403CD0((int32_t)(uintptr_t)("passed\n"));
    } else {
        sub_403CD0((int32_t)(uintptr_t)("failed %d\n"));
    }
    sub_403CD0((int32_t)(uintptr_t)("    test89..."));
    sub_403CD0((int32_t)(uintptr_t)("skipped\n"));
    sub_403CD0((int32_t)(uintptr_t)("    test90..."));
    stack_storage.var_m20 = 0;
    sub_405750((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20) {
        return sub_403CD0((int32_t)(uintptr_t)("failed %d\n"));
    }
    return sub_403CD0((int32_t)(uintptr_t)("passed\n"));
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404DD0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404DD0, 0x404E7D)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x4084E0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404DE6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404E4D, handler=0x404E62
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404E3D
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404E2A
 * registration.state_store[0]: store=0x404DF6, end=0x404DFD, level=0, width=4
 * registration.state_store[1]: store=0x404DFD, end=0x404E04, level=1, width=4
 * registration.state_store[2]: store=0x404E04, end=0x404E0B, level=2, width=4
 * registration.state_store[3]: store=0x404E10, end=0x404E17, level=1, width=4
 * registration.state_store[4]: store=0x404E1C, end=0x404E23, level=0, width=4
 * registration.state_store[5]: store=0x404E65, end=0x404E6C, level=-1, width=4
 */
void sub_404DD0(void* arg0, void* arg1) {
    uint32_t t17_2;
    uint32_t t17_4;

    __try {
        __try {
            __try {
                t17_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_2 + 1;
            } __finally {
                /* finally handler @ 0x404E2A */
                sub_403CD0((int32_t)(uintptr_t)("finally 1..."));
                t17_4 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_4 + 1;
            }
        } __finally {
            /* finally handler @ 0x404E3D */
            sub_403CD0((int32_t)(uintptr_t)("finally 2..."));
        }
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), sub_403CD0((int32_t)(uintptr_t)("filter 1...")), EXCEPTION_CONTINUE_SEARCH) {
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404E80 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404E80, 0x404F44)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x408508, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404E96, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x404F39
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404F10
 * registration.state_store[0]: store=0x404EAD, end=0x404EB4, level=0, width=4
 * registration.state_store[1]: store=0x404EB8, end=0x404EBF, level=1, width=4
 * registration.state_store[2]: store=0x404F02, end=0x404F09, level=0, width=4
 * registration.state_store[3]: store=0x404F1A, end=0x404F21, level=-1, width=4
 */
int32_t sub_404E80(void) {
    int32_t t19_4;
    int32_t v2;

    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1044]) = 1;
    v2 = 1;
    __try {
        while (1) {
            while (1) {
                if (v2) {
                    __try {
                        if (v2 == 10) {
                            return 1;
                        }
                        if (v2 == 1) {
                            goto L_404EFB;
                        }
                    } __finally {
                        /* finally handler @ 0x404F10 */
                        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1044]) = 0;
                    }
                    v2 = 0;
                    continue;
                }
                __leave;
            }
L_404EFB:
            ;
            t19_4 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[1044]);
            v2 = t19_4;
        }
    } __finally {
        /* finally handler @ 0x404F39 */
        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1044]) = 10;
    }
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404F50 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404F50, 0x404FC8)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x408520, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404F66, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x404FC2
 * registration.scope[1]: except, enclosing=0, filter=0x404F95, handler=0x404F9B
 * registration.state_store[0]: store=0x404F7D, end=0x404F84, level=0, width=4
 * registration.state_store[1]: store=0x404F84, end=0x404F8B, level=1, width=4
 * registration.state_store[2]: store=0x404F9E, end=0x404FA5, level=0, width=4
 * registration.state_store[3]: store=0x404FA5, end=0x404FAC, level=-1, width=4
 */
void sub_404F50(void* arg0) {
    uint32_t var_m20;
    int32_t t15_1;
    uint32_t t15_5;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    var_m20 = 0;
    __try {
        __try {
            t15_1 = var_m20;
            *(int8_t *)((uint32_t)t15_1) = t15_1;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x404FC2 */
        t15_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t15_5 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404FD0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404FD0, 0x4050A9)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x408538, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404FE6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x40509E
 * registration.scope[1]: except, enclosing=0, filter=0x40506F, handler=0x405075
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x405065
 * registration.state_store[0]: store=0x405000, end=0x405007, level=0, width=4
 * registration.state_store[1]: store=0x40500E, end=0x405015, level=2, width=4
 * registration.state_store[2]: store=0x405057, end=0x40505E, level=1, width=4
 * registration.state_store[3]: store=0x405078, end=0x40507F, level=0, width=4
 * registration.state_store[4]: store=0x40507F, end=0x405086, level=-1, width=4
 */
int32_t sub_404FD0(void) {
    int32_t t19_4;
    int32_t v1;

    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1044]) = 1;
    v1 = 1;
    __try {
        __try {
            while (1) {
                while (1) {
                    if (v1) {
                        while (1) {
                            __try {
                                if (v1 != 1) {
                                    goto L_40505E;
                                } else {
                                    goto L_405050;
                                }
                            } __finally {
                                /* finally handler @ 0x405065 */
                                *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1044]) = 0;
                            }
                        }
                    } else {
                        __leave;
                    }
L_405050:
                    ;
                    t19_4 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[1044]);
                    v1 = t19_4;
                }
L_40505E:
                ;
                v1 = 0;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x40509E */
        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1044]) = 10;
    }
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4050B0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4050B0, 0x405162)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x408560, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4050C6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x405156
 * registration.scope[1]: except, enclosing=0, filter=0x4050F6, handler=0x4050FC
 * registration.scope[2]: finally, enclosing=0, filter=0x0, handler=0x405125
 * registration.state_store[0]: store=0x4050D8, end=0x4050DB, level=0, width=4
 * registration.state_store[1]: store=0x4050E2, end=0x4050E9, level=1, width=4
 * registration.state_store[2]: store=0x4050FF, end=0x405106, level=2, width=4
 * registration.state_store[3]: store=0x40512B, end=0x405132, level=0, width=4
 * registration.state_store[4]: store=0x405132, end=0x405139, level=-1, width=4
 */
void sub_4050B0(void* arg0) {
    uint32_t var_m20;
    uint32_t t20_1;
    uint32_t t20_11;
    uint32_t t20_8;

    __try {
        var_m20 = 1;
        __try {
            t20_1 = *(uint32_t *)0;
            *(int32_t *)0 = t20_1 + 1;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            __try {
                return;
            } __finally {
                /* finally handler @ 0x405125 */
                t20_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_8 + 1;
            }
        }
        var_m20 = 0;
    } __finally {
        /* finally handler @ 0x405156 */
        if (var_m20) {
            t20_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_11 + 1;
        }
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405170 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405170, 0x4052E0)
 * highir.structured_regions=6, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x408588, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405186, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x4052DA
 * registration.scope[1]: except, enclosing=0, filter=0x4052B2, handler=0x4052B8
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x405298
 * registration.scope[3]: except, enclosing=2, filter=0x405272, handler=0x405278
 * registration.scope[4]: finally, enclosing=3, filter=0x0, handler=0x40525A
 * registration.scope[5]: except, enclosing=4, filter=0x405206, handler=0x40520C
 * registration.state_store[0]: store=0x4051AB, end=0x4051B2, level=2, width=4
 * registration.state_store[1]: store=0x4051BD, end=0x4051C4, level=3, width=4
 * registration.state_store[2]: store=0x4051C4, end=0x4051CB, level=4, width=4
 * registration.state_store[3]: store=0x4051F4, end=0x4051FB, level=5, width=4
 * registration.state_store[4]: store=0x4051FD, end=0x405204, level=4, width=4
 * registration.state_store[5]: store=0x40520F, end=0x405216, level=4, width=4
 * registration.state_store[6]: store=0x40523D, end=0x405244, level=3, width=4
 * registration.state_store[7]: store=0x405249, end=0x405250, level=2, width=4
 * registration.state_store[8]: store=0x405280, end=0x405287, level=2, width=4
 * registration.state_store[9]: store=0x40528A, end=0x405291, level=1, width=4
 * registration.state_store[10]: store=0x4052C0, end=0x4052C7, level=0, width=4
 * registration.state_store[11]: store=0x4052C9, end=0x4052D0, level=-1, width=4
 */
int32_t sub_405170(void* arg0) {
    uint32_t var_m20;
    int32_t t18_10;
    int32_t t18_11;
    int32_t t18_13;
    uint32_t t18_14;
    uint32_t t18_15;
    uint32_t t18_18;
    int32_t t18_21;
    uint32_t t18_22;
    uint32_t t18_23;
    uint32_t t18_26;
    uint32_t t18_27;
    uint32_t t18_29;
    uint32_t t18_3;
    int32_t v1;
    int32_t v2;
    int32_t v3;
    int32_t v4;
    int32_t v5;

    var_m20 = 0;
    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1044]) = 1;
    __try {
        __try {
            __try {
                v1 = 1;
                v2 = (uintptr_t)arg0;
                while (1) {
                    while (1) {
                        if (v1) {
                            __try {
                                __try {
                                    if (v1 != 10) {
                                        __try {
                                            t18_3 = *(uint32_t *)((uint32_t)v2);
                                            *(int32_t *)((uint32_t)v2) = t18_3 + 1;
                                            v3 = v2;
                                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                                            v3 = (uintptr_t)arg0;
                                        }
                                    } else {
                                        return 1;
                                    }
                                    if (*(int32_t *)(uintptr_t)(&g_409000_bytes.b[1044]) == 1) {
                                        goto L_405233;
                                    }
                                } __finally {
                                    /* finally handler @ 0x40525A */
                                    t18_13 = var_m20;
                                    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1044]) = 0;
                                    t18_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_14 + 1;
                                    t18_15 = *(uint32_t *)((uint32_t)t18_13);
                                    *(int32_t *)((uint32_t)t18_13) = t18_15 + 1;
                                }
                            } __except (EXCEPTION_EXECUTE_HANDLER) {
                                t18_18 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_18 + 1;
                                v4 = (uintptr_t)arg0;
                                __leave;
                            }
                            t18_11 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[1044]);
                            v1 = t18_11;
                            v2 = v3;
                            continue;
                        }
                        v4 = v2;
                        __leave;
                    }
L_405233:
                    ;
                    t18_10 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[1044]);
                    v1 = t18_10;
                    v2 = v3;
                }
            } __finally {
                /* finally handler @ 0x405298 */
                t18_21 = var_m20;
                *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1044]) = 10;
                t18_22 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_22 + 1;
                t18_23 = *(uint32_t *)((uint32_t)t18_21);
                *(int32_t *)((uint32_t)t18_21) = t18_23 + 1;
            }
            v5 = v4;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            t18_26 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_26 + 1;
            v5 = (uintptr_t)arg0;
        }
        t18_27 = *(uint32_t *)((uint32_t)v5);
        *(int32_t *)((uint32_t)v5) = t18_27 + 1;
    } __finally {
        /* finally handler @ 0x4052DA */
        t18_29 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_29 + 1;
    }
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4052E0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4052E0, 0x4053EE)
 * highir.structured_regions=7, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x4085D0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4052F6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x4053E8
 * registration.scope[1]: except, enclosing=0, filter=0x4053C4, handler=0x4053CA
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x4053BE
 * registration.scope[3]: except, enclosing=2, filter=0x405396, handler=0x40539C
 * registration.scope[4]: finally, enclosing=3, filter=0x0, handler=0x405390
 * registration.scope[5]: except, enclosing=4, filter=0x40533F, handler=0x405345
 * registration.scope[6]: finally, enclosing=4, filter=0x0, handler=0x40536E
 * registration.state_store[0]: store=0x405308, end=0x40530B, level=0, width=4
 * registration.state_store[1]: store=0x40530B, end=0x405312, level=1, width=4
 * registration.state_store[2]: store=0x405312, end=0x405319, level=2, width=4
 * registration.state_store[3]: store=0x405319, end=0x405320, level=3, width=4
 * registration.state_store[4]: store=0x405320, end=0x405327, level=4, width=4
 * registration.state_store[5]: store=0x405327, end=0x40532E, level=5, width=4
 * registration.state_store[6]: store=0x405333, end=0x40533A, level=4, width=4
 * registration.state_store[7]: store=0x405348, end=0x40534F, level=6, width=4
 * registration.state_store[8]: store=0x405374, end=0x40537B, level=4, width=4
 * registration.state_store[9]: store=0x40537B, end=0x405382, level=3, width=4
 * registration.state_store[10]: store=0x405387, end=0x40538E, level=2, width=4
 * registration.state_store[11]: store=0x40539F, end=0x4053A6, level=2, width=4
 * registration.state_store[12]: store=0x4053A9, end=0x4053B0, level=1, width=4
 * registration.state_store[13]: store=0x4053B5, end=0x4053BC, level=0, width=4
 * registration.state_store[14]: store=0x4053CD, end=0x4053D4, level=0, width=4
 * registration.state_store[15]: store=0x4053D7, end=0x4053DE, level=-1, width=4
 */
void sub_4052E0(void* arg0) {
    uint32_t t17_1;
    uint32_t t17_13;
    uint32_t t17_17;
    uint32_t t17_7;
    uint32_t t17_9;

    __try {
        __try {
            __try {
                __try {
                    __try {
                        __try {
                            t17_1 = *(uint32_t *)0;
                            *(int32_t *)0 = t17_1 + 1;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            __try {
                                goto L_40535A;
                            } __finally {
                                /* finally handler @ 0x40536E */
                                t17_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_7 + 1;
                            }
                        }
                    } __finally {
                        /* finally handler @ 0x405390 */
                        t17_9 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_9 + 1;
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                }
            } __finally {
                /* finally handler @ 0x4053BE */
                t17_13 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_13 + 1;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x4053E8 */
        t17_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_17 + 1;
    }
    goto L_40535D;
L_40535A:
    ;
L_40535D:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4053F0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4053F0, 0x405543)
 * highir.structured_regions=8, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x408628, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405406, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x40553D
 * registration.scope[1]: except, enclosing=0, filter=0x405510, handler=0x405516
 * registration.scope[2]: except, enclosing=1, filter=0x4054FE, handler=0x405504
 * registration.scope[3]: except, enclosing=2, filter=0x4054EC, handler=0x4054F2
 * registration.scope[4]: except, enclosing=3, filter=0x4054D8, handler=0x4054E0
 * registration.scope[5]: except, enclosing=4, filter=0x4054C4, handler=0x4054CC
 * registration.scope[6]: except, enclosing=5, filter=0x4054A3, handler=0x4054AE
 * registration.scope[7]: except, enclosing=6, filter=0x405483, handler=0x405497
 * registration.state_store[0]: store=0x40541E, end=0x405425, level=1, width=4
 * registration.state_store[1]: store=0x405425, end=0x40542C, level=2, width=4
 * registration.state_store[2]: store=0x40542C, end=0x405433, level=3, width=4
 * registration.state_store[3]: store=0x405433, end=0x40543A, level=4, width=4
 * registration.state_store[4]: store=0x40543A, end=0x405441, level=5, width=4
 * registration.state_store[5]: store=0x405441, end=0x405448, level=6, width=4
 * registration.state_store[6]: store=0x405448, end=0x40544F, level=7, width=4
 * registration.state_store[7]: store=0x405454, end=0x40545B, level=6, width=4
 * registration.state_store[8]: store=0x40545B, end=0x405462, level=5, width=4
 * registration.state_store[9]: store=0x405462, end=0x405469, level=4, width=4
 * registration.state_store[10]: store=0x405469, end=0x405470, level=3, width=4
 * registration.state_store[11]: store=0x405470, end=0x405477, level=2, width=4
 * registration.state_store[12]: store=0x405477, end=0x40547E, level=1, width=4
 * registration.state_store[13]: store=0x40549A, end=0x4054A1, level=6, width=4
 * registration.state_store[14]: store=0x4054BB, end=0x4054C2, level=5, width=4
 * registration.state_store[15]: store=0x4054CF, end=0x4054D6, level=4, width=4
 * registration.state_store[16]: store=0x4054E3, end=0x4054EA, level=3, width=4
 * registration.state_store[17]: store=0x4054F5, end=0x4054FC, level=2, width=4
 * registration.state_store[18]: store=0x405507, end=0x40550E, level=1, width=4
 * registration.state_store[19]: store=0x405519, end=0x405520, level=0, width=4
 * registration.state_store[20]: store=0x405520, end=0x405527, level=-1, width=4
 */
void sub_4053F0(void* arg0) {
    uint32_t var_m20;
    uint32_t t16_1;
    int32_t t16_11;
    uint32_t t16_12;
    uint32_t t16_24;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    var_m20 = 0;
    __try {
        __try {
            __try {
                __try {
                    __try {
                        __try {
                            __try {
                                __try {
                                    t16_1 = *(uint32_t *)0;
                                    *(int32_t *)0 = t16_1 + 1;
                                } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 1) ? (*(int32_t *)var_m20) : (EXCEPTION_CONTINUE_SEARCH)) {
                                }
                            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), EXCEPTION_EXECUTE_HANDLER) {
                                t16_11 = var_m20;
                                t16_12 = *(uint32_t *)((uint32_t)t16_11);
                                *(int32_t *)((uint32_t)t16_11) = t16_12 + 2;
                            }
                        } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), EXCEPTION_CONTINUE_SEARCH) {
                        }
                    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), EXCEPTION_CONTINUE_SEARCH) {
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                }
            } __except (EXCEPTION_EXECUTE_HANDLER) {
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x40553D */
        t16_24 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t16_24 + 1;
    }
    return;
}

/* neverd.entry: 0x405550 */
int32_t sub_405550(void* arg0, int32_t arg1);

/* neverd.entry: 0x405570 */
void sub_405570(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405580 */
/* neverd.exception: encoding=x86-cxx-funcinfo, status=complete, personality=__CxxFrameHandler3
 * code=[0x405580, 0x405640)
 * highir.structured_regions=0, fallback_regions=2
 * registration.handler=0x4065C5, scope_table=0x4086C0, frame_offset=-12, try_level_offset=-4, entry_level=-1, install=0x405591, remove=0x0
 * registration.state_store[0]: store=0x4055A5, end=0x4055AC, level=0, width=4
 * registration.state_store[1]: store=0x4055DE, end=0x4055E5, level=-1, width=4
 * registration.state_store[2]: store=0x405605, end=0x405609, level=1, width=1
 * cxx.format=fh3, states=2, try_blocks=0, ip_states=0
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x4065B0
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x4065B8
 */
int32_t sub_405580(void);

/* neverd.entry: 0x405620 */
_Noreturn void sub_405620(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405640 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405640, 0x405761)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x406446, scope_table=0x408698, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405656, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x405704, handler=0x40570A
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x405680
 * registration.state_store[0]: store=0x40566D, end=0x405674, level=0, width=4
 * registration.state_store[1]: store=0x405674, end=0x40567B, level=1, width=4
 * registration.state_store[2]: store=0x4056FB, end=0x405702, level=-1, width=4
 * registration.state_store[3]: store=0x40570D, end=0x405714, level=-1, width=4
 */
int32_t sub_405640(void* arg0) {extern void Test82(long *); Test82((long *)arg0);return 0;}

/* neverd.entry: 0x405750 */
int32_t sub_405750(void* arg0) {extern void Test90(long *); Test90((long *)arg0);return 0;}

/* neverd.entry: 0x405761 */
int32_t sub_405761(void* arg0, int32_t arg1);

/* neverd.entry: 0x405784 */
int32_t sub_405784(void);

/* neverd.entry: 0x40582F */
int32_t sub_40582F(void);

/* neverd.entry: 0x405837 */
int32_t sub_405837(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405849 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405849, 0x4059CE)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x405FB5, scope_table=0x408718, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x405850, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x405973, handler=0x405987
 * registration.state_store[0]: store=0x40586A, end=0x405871, level=0, width=4
 * registration.state_store[1]: store=0x4058A8, end=0x4058AF, level=-2, width=4
 * registration.state_store[2]: store=0x405968, end=0x40596F, level=-2, width=4
 * registration.state_store[3]: store=0x40599E, end=0x4059A5, level=-2, width=4
 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) int32_t sub_405849(void);
static int32_t __fastcall neverd_startup_sub_405849(uint32_t neverd_startup_reg) __asm__("neverd_startup_sub_405849");
static __attribute__((used, noinline)) int32_t __fastcall neverd_startup_sub_405849(uint32_t neverd_startup_reg);

/* neverd.entry: 0x4059CE */
int32_t sub_4059CE(void);

/* neverd.entry: 0x4059D8 */
void sub_4059D8(int32_t arg0);

/* neverd.entry: 0x4059E6 */
int32_t sub_4059E6(void* arg0, int32_t arg1);

/* neverd.entry: 0x405A28 */
int32_t sub_405A28(void);

/* neverd.entry: 0x405A5A */
int8_t sub_405A5A(int32_t arg0);

/* neverd.entry: 0x405A93 */
int8_t sub_405A93(int32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405B1A */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405B1A, 0x405BB1)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x405FB5, scope_table=0x408738, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x405B21, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x405B82, handler=0x405B95
 * registration.state_store[0]: store=0x405B26, end=0x405B2D, level=0, width=4
 * registration.state_store[1]: store=0x405B77, end=0x405B7E, level=-2, width=4
 * registration.state_store[2]: store=0x405B98, end=0x405B9F, level=-2, width=4
 */
int8_t sub_405B1A(int32_t arg0);

/* neverd.entry: 0x405BB1 */
int32_t sub_405BB1(int32_t arg0);

/* neverd.entry: 0x405BCE */
int8_t sub_405BCE(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x405BF6 */
int32_t sub_405BF6(int32_t arg0);

/* neverd.entry: 0x405C24 */
int32_t sub_405C24(int32_t arg0);

/* neverd.entry: 0x405C39 */
int32_t sub_405C39(void);

/* neverd.entry: 0x405C86 */
void sub_405C86(void);

/* neverd.entry: 0x405CD1 */
int32_t sub_405CD1(void);

/* neverd.entry: 0x405CD4 */
int32_t sub_405CD4(void);

/* neverd.entry: 0x405CD8 */
int32_t sub_405CD8(void);

/* neverd.entry: 0x405CDE */
void sub_405CDE(void);

/* neverd.entry: 0x405CEA */
int8_t sub_405CEA(void);

/* neverd.entry: 0x405CED */
int32_t sub_405CED(void);

/* neverd.entry: 0x405D0E */
void sub_405D0E(void);

/* neverd.entry: 0x405D11 */
int32_t sub_405D11(void);

/* neverd.entry: 0x405D17 */
int32_t sub_405D17(void);

/* neverd.entry: 0x405D34 */
int32_t sub_405D34(void);

/* neverd.entry: 0x405D40 */
int32_t sub_405D40(void);

/* neverd.entry: 0x405D46 */
int32_t sub_405D46(void);

/* neverd.entry: 0x405D4C */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) int32_t sub_405D4C(int32_t arg0);

/* neverd.entry: 0x405E61 */
int32_t sub_405E61(void);

/* neverd.entry: 0x405E66 */
int32_t sub_405E66(void);

/* neverd.entry: 0x405EA8 */
int32_t sub_405EA8(void);

/* neverd.entry: 0x405EB4 */
int32_t sub_405EB4(void* arg0);

/* neverd.entry: 0x405F0A */
void sub_405F0A(void);

/* neverd.entry: 0x405F15 */
void sub_405F15(void);

/* neverd.entry: 0x405F41 */
void sub_405F41(void);

/* neverd.entry: 0x405F70 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,naked)) static void neverd_cookie4_sub_405F70(void);
__attribute__((used,naked)) static uint32_t neverd_handler4_sub_405F70(uint32_t record, uint32_t frame, uint32_t context, uint32_t dispatcher);
__attribute__((naked)) int32_t sub_405F70(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x405FB5 */
int32_t sub_405FB5(int32_t arg0, void* arg1, int32_t arg2, int32_t arg3, int32_t arg4);

/* neverd.entry: 0x405FE4 */
void sub_405FE4(int32_t arg0);

/* neverd.entry: 0x405FE9 */
__attribute__((target("xsave")))
int32_t sub_405FE9(void);

/* neverd.entry: 0x406303 */
int32_t sub_406303(void);

/* neverd.entry: 0x40630F */
void sub_40630F(int32_t arg0);

/* neverd.entry: 0x40631D */
int32_t sub_40631D(int32_t arg0);

/* neverd.entry: 0x406345 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_406345(const uint32_t *saved);
__attribute__((naked)) int32_t sub_406345(void);

/* neverd.entry: 0x406440 */
_Noreturn void sub_406440(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x406446 */
int32_t sub_406446(void);

/* neverd.entry: 0x40644C */
int32_t sub_40644C(void);

/* neverd.entry: 0x406452 */
int32_t sub_406452(void) {
    return (int32_t)_seh_longjmp_unwind();
}

/* neverd.entry: 0x406458 */
/* sub_406458 jumps to the import _setjmp3 through _imp___setjmp3,
   which receives every argument passed here, the variadic ones too.
   C cannot pass those on: the stub is the import, and a call to it
   is a call to _setjmp3. */

/* neverd.entry: 0x40645E */
_Noreturn void sub_40645E(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x406464 */
int32_t sub_406464(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

/* neverd.entry: 0x40646A */
int32_t sub_40646A(void);

/* neverd.entry: 0x406470 */
int32_t sub_406470(void);

/* neverd.entry: 0x406476 */
int32_t sub_406476(void);

/* neverd.entry: 0x40647C */
int32_t sub_40647C(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x406482 */
int32_t sub_406482(void);

/* neverd.entry: 0x406488 */
int32_t sub_406488(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x40648E */
neverd_xmm_libm_sse2_exp_precise __attribute__((vectorcall)) sub_40648E(neverd_xmm_libm_sse2_exp_precise value);

/* neverd.entry: 0x406494 */
neverd_xmm_libm_sse2_log_precise __attribute__((vectorcall)) sub_406494(neverd_xmm_libm_sse2_log_precise value);

/* neverd.entry: 0x40649A */
int32_t sub_40649A(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4064A0 */
void sub_4064A0(int32_t arg0);

/* neverd.entry: 0x4064A6 */
void sub_4064A6(int32_t arg0);

/* neverd.entry: 0x4064AC */
int32_t sub_4064AC(int32_t arg0);

/* neverd.entry: 0x4064B2 */
int32_t sub_4064B2(void);

/* neverd.entry: 0x4064B8 */
int32_t sub_4064B8(void);

/* neverd.entry: 0x4064BE */
void sub_4064BE(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4064C4 */
int32_t sub_4064C4(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4064CA */
_Noreturn void sub_4064CA(int32_t arg0);

/* neverd.entry: 0x4064D0 */
_Noreturn void sub_4064D0(int32_t arg0);

/* neverd.entry: 0x4064D6 */
int32_t sub_4064D6(int32_t arg0);

/* neverd.entry: 0x4064DC */
int32_t sub_4064DC(void);

/* neverd.entry: 0x4064E2 */
int32_t sub_4064E2(void);

/* neverd.entry: 0x4064E8 */
void sub_4064E8(void);

/* neverd.entry: 0x4064EE */
void sub_4064EE(void);

/* neverd.entry: 0x4064F4 */
void sub_4064F4(int32_t arg0);

/* neverd.entry: 0x4064FA */
int32_t sub_4064FA(int32_t arg0);

/* neverd.entry: 0x406500 */
int32_t sub_406500(int32_t arg0);

/* neverd.entry: 0x406506 */
int32_t sub_406506(void);

/* neverd.entry: 0x40650C */
int32_t sub_40650C(int32_t arg0);

/* neverd.entry: 0x406512 */
int32_t sub_406512(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x406518 */
int32_t sub_406518(int32_t arg0);

/* neverd.entry: 0x40651E */
_Noreturn void sub_40651E(void);

/* neverd.entry: 0x406524 */
void sub_406524(int32_t arg0);

/* neverd.entry: 0x40652A */
int32_t sub_40652A(int32_t arg0, int32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4065B0 */
void sub_4065B0(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4065B8 */
void sub_4065B8(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4065C5 */
int32_t sub_4065C5(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

int _fltused;
void mainCRTStartup(void) { g_407000_bytes.w[51]=(uintptr_t)&_controlfp_s; unsigned val=sub_4014C0();fflush(0);ExitProcess(val); }
