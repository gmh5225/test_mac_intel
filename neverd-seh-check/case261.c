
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

// 3 types, from the program's local types.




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
int32_t sub_403CA0(int32_t);
int32_t sub_403CC0(void);
void sub_403CE0(void*, void*);
void sub_403D90(void*, void*);
void sub_403E40(void*, void*);
void sub_403F40(void*, void*);
void sub_404040(void*, void*);
void sub_404120(void*, void*);
void sub_404200(void*, void*);
void sub_404320(void*, void*);
void sub_404440(void*, void*);
void sub_404560(void*, void*);
int32_t sub_404680(void);
int32_t sub_404B10(void);
void sub_404DA0(void*, void*);
int32_t sub_404E50(void);
void sub_404F20(void*);
int32_t sub_404FA0(void);
void sub_405080(void*);
int32_t sub_405140(void*);
void sub_4052B0(void*);
void sub_4053C0(void*);
int32_t sub_405520(void*, int32_t);
void sub_405540(void);
int32_t sub_405550(void);
_Noreturn void sub_4055F0(void);
int32_t sub_405610(void*);
int32_t sub_405720(void*);
int32_t sub_405740(void*, int32_t);
int32_t sub_405770(void);
int32_t sub_405820(void);
int32_t sub_405830(void);
int32_t sub_405850(void);
void sub_405A50(int32_t);
int32_t sub_405A60(void*, int32_t);
int32_t sub_405AB0(void);
int8_t sub_405AF0(int32_t);
int8_t sub_405B30(int32_t);
int8_t sub_405BE0(int32_t);
int32_t sub_405CC0(int32_t);
int8_t sub_405CE0(int32_t, int32_t);
int32_t sub_405D10(int32_t);
int32_t sub_405D60(void);
int32_t sub_405E10(void);
int32_t sub_405E20(void);
int32_t sub_405E30(void);
void sub_405E40(void);
int8_t sub_405E50(void);
int32_t sub_405E60(void);
void sub_405E90(void);
int32_t sub_405EA0(void);
int32_t sub_405EB0(void);
int32_t sub_405ED0(void);
int32_t sub_405EE0(void);
int32_t sub_405EF0(void);
_Noreturn void sub_405F00(int32_t);
int32_t sub_405F10(void);
int32_t sub_405F20(void);
int32_t sub_405F70(void);
int32_t sub_405F80(void*);
int32_t sub_405FE0(void);
int32_t sub_406010(void);
void sub_406070(int32_t);
int32_t sub_406080(void);
int32_t sub_4063B0(void);
void sub_4063C0(int32_t);
int32_t sub_4063EA(void);
int32_t sub_406402(void);
int32_t sub_4064C0(int32_t, int32_t);
void sub_406550(void);
void sub_406558(void);
int32_t sub_406565(int32_t, int32_t, int32_t, int32_t);
extern __attribute__((stdcall)) __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) GetCurrentProcessId(void);
extern __attribute__((stdcall)) __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) GetCurrentThreadId(void);
extern __attribute__((stdcall)) struct HINSTANCE__ *GetModuleHandleW(const uint16_t *lpModuleName);
extern __attribute__((stdcall)) void GetSystemTimeAsFileTime(struct _FILETIME *lpSystemTimeAsFileTime);
extern __attribute__((stdcall)) void InitializeSListHead(union _SLIST_HEADER *ListHead);
extern __attribute__((stdcall)) int32_t IsProcessorFeaturePresent(__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) ProcessorFeature);
extern __attribute__((stdcall)) int32_t QueryPerformanceCounter(union _LARGE_INTEGER *lpPerformanceCount);
extern __attribute__((stdcall)) void RaiseException(__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) dwExceptionCode, __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) dwExceptionFlags, __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) nNumberOfArguments, const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *lpArguments);
extern __attribute__((stdcall)) __typeof__(__builtin_choose_expr(sizeof(long) == 4, (long)0, (int32_t)0)) (__stdcall *SetUnhandledExceptionFilter(__typeof__(__builtin_choose_expr(sizeof(long) == 4, (long)0, (int32_t)0)) (__stdcall *lpTopLevelExceptionFilter)(struct _EXCEPTION_POINTERS *ExceptionInfo)))(struct _EXCEPTION_POINTERS *ExceptionInfo);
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
union g_405700_bytes_words { uintptr_t w[16]; unsigned char b[64]; };
extern union g_405700_bytes_words g_405700_bytes;
union g_407000_bytes_words { uintptr_t w[1864]; unsigned char b[7456]; };
extern union g_407000_bytes_words g_407000_bytes;
union g_409000_bytes_words { uintptr_t w[72]; unsigned char b[288]; };
extern union g_409000_bytes_words g_409000_bytes;
/* neverd.image: 0x405700 .. 0x405740 */
union g_405700_bytes_words g_405700_bytes = { .w = {
  0x405661u, 0x405674u, 0x40567Du, 0x405690u, 0x4056A3u, 0x4056B6u, 0xCCCCCCCCu, 0xCCCCCCCCu,
  0xFFFE2BE8u, 0x244C8BFFu, 0x90C0A104u, 0x1890040u, 0xCCCCCCC3u, 0xCCCCCCCCu, 0xCCCCCCCCu, 0xCCCCCCCCu
} };
/* neverd.image: 0x407000 .. 0x408D1E */
union g_407000_bytes_words g_407000_bytes = { .w = {
  0x8874u, 0x8CEEu, 0x8CD0u, 0x8CBAu, 0x8CA0u, 0x8C8Au, 0x8C74u, 0x8C5Au,
  0x8D02u, 0, 0x8942u, 0x8960u, 0x88EAu, 0x892Cu, 0x8894u, 0x8900u,
  0x88C8u, 0x88B6u, 0x88A2u, 0x88DEu, 0x8916u, 0, 0x8BAEu, 0x8B3Cu,
  0, 0x8B26u, 0, 0x8A1Eu, 0x89E2u, 0x89C8u, 0, 0x8AE4u,
  0x8AEEu, 0x8AF8u, 0x8AAAu, 0x8A6Eu, 0x8A9Cu, 0x8A0Eu, 0x8B5Cu, 0x8B78u,
  0x8B94u, 0x8BA2u, 0x8A4Cu, 0x8AC8u, 0x8AB2u, 0x89FCu, 0x8A90u, 0x89B8u,
  0x8A32u, 0x8AD6u, 0, 0x8B4Cu, 0x899Eu, 0x898Cu, 0x8ABAu, 0,
  0x405E90u, 0, 0, 0x405830u, 0, 0, 0x405770u, 0x405820u,
  0, 0, 0, 0, 0, 0, 0x72617453u, 0x666F2074u,
  0x63786520u, 0x69747065u, 0x74206E6Fu, 0xA747365u, 0, 0x20202020u, 0x74736574u, 0x2E2E2E31u,
  0, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u,
  0xA64u, 0x20202020u, 0x74736574u, 0x2E2E2E32u, 0, 0x20202020u, 0x74736574u, 0x2E2E2E33u,
  0, 0x20202020u, 0x74736574u, 0x2E2E2E34u, 0, 0x20202020u, 0x74736574u, 0x2E2E2E35u,
  0, 0x20202020u, 0x74736574u, 0x2E2E2E36u, 0, 0x20202020u, 0x74736574u, 0x2E2E2E37u,
  0, 0x20202020u, 0x74736574u, 0x2E2E2E38u, 0, 0x20202020u, 0x74736574u, 0x2E2E2E39u,
  0, 0x20202020u, 0x74736574u, 0x2E2E3031u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3131u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3231u, 0x2Eu, 0x63637573u, 0x65646565u, 0x2E2E2E64u,
  0, 0x20202020u, 0x74736574u, 0x2E2E3331u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3431u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3531u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3631u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3731u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3831u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3931u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3032u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3132u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3232u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3332u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3432u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3532u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3632u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3732u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3832u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3932u, 0x2Eu, 0x70696B73u, 0xA646570u, 0,
  0x20202020u, 0x74736574u, 0x2E2E3033u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3133u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3233u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3333u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3433u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3533u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3633u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3733u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3833u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3933u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3034u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3134u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3234u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3334u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3434u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3534u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3634u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3734u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3834u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3934u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3035u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3135u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3235u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3335u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3435u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3535u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3635u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3735u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3835u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3935u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3036u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3136u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3236u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3336u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3436u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3536u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3636u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3736u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3836u, 0x2Eu, 0x20646E45u, 0x6520666Fu, 0x70656378u, 0x6E6F6974u,
  0x73657420u, 0xA74u, 0, 0x3FF00000u, 0xD33972Bu, 0x7E444ECDu, 0x746C6966u, 0x65207265u,
  0x7265746Eu, 0x2E2E6465u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3936u, 0x2Eu, 0x78656E75u,
  0x74636570u, 0x65206465u, 0x70656378u, 0x6E6F6974u, 0x2E2E2Eu, 0x20202020u, 0x74736574u, 0x2E2E3037u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3137u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3237u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3337u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3437u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3537u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3637u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3737u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3837u,
  0x2Eu, 0x616E6966u, 0x20796C6Cu, 0x2E2E2E31u, 0, 0x616E6966u, 0x20796C6Cu, 0x2E2E2E32u,
  0, 0x746C6966u, 0x31207265u, 0x2E2E2Eu, 0x20202020u, 0x74736574u, 0x2E2E3937u, 0x2Eu,
  0x746C6966u, 0x32207265u, 0x2E2E2Eu, 0x73736170u, 0xA6465u, 0x6C696166u, 0xA6465u, 0x20202020u,
  0x74736574u, 0x2E2E3038u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3138u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3238u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3338u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3438u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3538u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3638u, 0x2Eu, 0x6C696166u, 0x25206465u, 0xA64u, 0x20202020u, 0x74736574u,
  0x2E2E3738u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3838u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3938u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3039u, 0x2Eu, 0x656D6F73u, 0x6E696874u,
  0x61662067u, 0x64656C69u, 0xA21u, 0x20776F68u, 0x20646964u, 0x20756F79u, 0x20746567u, 0x65726568u,
  0xA3Fu, 0x74616877u, 0xA3F213Fu, 0, 0x20746F6Eu, 0x72726F63u, 0xA746365u, 0,
  0x6F727265u, 0xA2172u, (uintptr_t)&g_407000_bytes.b[2368], 0x405740u, 0xC0u, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, (uintptr_t)&g_409000_bytes.b[64], (uintptr_t)&g_407000_bytes.b[2440], 0x3u, (uintptr_t)&g_407000_bytes.b[224], 0,
  0, 0, 0x100u, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, (uintptr_t)&g_407000_bytes.b[2452], 0, 0, 0,
  0, 0, (uintptr_t)&g_407000_bytes.b[228], 0, 0, 0xC8872DB7u, 0, 0xDu,
  0x2B4u, 0x79F0u, 0x63F0u, 0, 0xC8872DB7u, 0, 0x10u, 0x24u,
  0x7CA4u, 0x66A4u, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, (uintptr_t)&g_409000_bytes.b[168], (uintptr_t)&g_407000_bytes.b[2388], 0, 0, 0x1u,
  (uintptr_t)&g_407000_bytes.b[2404], (uintptr_t)&g_407000_bytes.b[2412], 0, (uintptr_t)&g_409000_bytes.b[168], 0, 0, 0xFFFFFFFFu, 0,
  0x40u, (uintptr_t)&g_407000_bytes.b[2388], 0x6040u, 0x63DEu, 0x6565u, 0x18u, 0x80038003u, 0x79ACu,
  0x34u, 0x79E0u, 0x10u, 0x60B7u, 0x60F6u, 0x6177u, 0x61BCu, 0x61EBu,
  0x627Cu, 0x627Fu, 0x6282u, 0x6285u, 0x62E9u, 0x62ECu, 0x6353u, 0x6356u,
  0x5740u, 0xC98u, 0x64C0u, 0x90u, 0, 0x1000u, 0x5550u, 0x7865742Eu,
  0x6E6D2474u, 0, 0x6550u, 0x21u, 0x7865742Eu, 0x782474u, 0x7000u, 0xE0u,
  0x6164692Eu, 0x35246174u, 0, 0x70E0u, 0x8u, 0x6330302Eu, 0x6766u, 0x70E8u,
  0x4u, 0x5452432Eu, 0x41435824u, 0, 0x70ECu, 0x4u, 0x5452432Eu, 0x41435824u,
  0x41u, 0x70F0u, 0x4u, 0x5452432Eu, 0x5A435824u, 0, 0x70F4u, 0x4u,
  0x5452432Eu, 0x41495824u, 0, 0x70F8u, 0x4u, 0x5452432Eu, 0x41495824u, 0x41u,
  0x70FCu, 0x4u, 0x5452432Eu, 0x41495824u, 0x43u, 0x7100u, 0x4u, 0x5452432Eu,
  0x5A495824u, 0, 0x7104u, 0x4u, 0x5452432Eu, 0x41505824u, 0, 0x7108u,
  0x4u, 0x5452432Eu, 0x5A505824u, 0, 0x710Cu, 0x4u, 0x5452432Eu, 0x41545824u,
  0, 0x7110u, 0x8u, 0x5452432Eu, 0x5A545824u, 0, 0x7118u, 0x828u,
  0x6164722Eu, 0x6174u, 0x7940u, 0x48u, 0x6164722Eu, 0x72246174u, 0, 0x7988u,
  0xCu, 0x6164722Eu, 0x73246174u, 0x74616478u, 0x61u, 0x7994u, 0x5Cu, 0x6164722Eu,
  0x76246174u, 0x6D746C6Fu, 0x64u, 0x79F0u, 0x2D8u, 0x6164722Eu, 0x7A246174u, 0x62647A7Au,
  0x67u, 0x7CC8u, 0x4u, 0x6374722Eu, 0x41414924u, 0, 0x7CCCu, 0x4u,
  0x6374722Eu, 0x5A5A4924u, 0, 0x7CD0u, 0x4u, 0x6374722Eu, 0x41415424u, 0,
  0x7CD4u, 0x4u, 0x6374722Eu, 0x5A5A5424u, 0, 0x7CD8u, 0xA1Cu, 0x6164782Eu,
  0x78246174u, 0, 0x86F4u, 0x8Cu, 0x6164692Eu, 0x32246174u, 0, 0x8780u,
  0x14u, 0x6164692Eu, 0x33246174u, 0, 0x8794u, 0xE0u, 0x6164692Eu, 0x34246174u,
  0, 0x8874u, 0x4AAu, 0x6164692Eu, 0x36246174u, 0, 0x9000u, 0x9Cu,
  0x7461642Eu, 0x61u, 0x909Cu, 0xCu, 0x7461642Eu, 0x722461u, 0x90A8u, 0x18u,
  0x7461642Eu, 0x73722461u, 0, 0x90C0u, 0x60u, 0x7373622Eu, 0, 0xA000u,
  0x60u, 0x7273722Eu, 0x31302463u, 0, 0xA060u, 0x180u, 0x7273722Eu, 0x32302463u,
  0, 0x20u, 0xBB01AAE7u, 0xD04368D0u, 0x5403C784u, 0x9F63AEF7u, 0xF05B14u, 0xDA324565u,
  0x768E02B5u, 0xC8872DB7u, 0, 0, 0, 0, 0xFFFFFFFFu, 0,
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
  0xFFFFFFFFu, 0, 0x403BA9u, 0xFFFFFFFFu, 0, 0x40208Fu, 0xFFFFFFFFu, 0x4020E2u,
  0x4020E8u, 0x1Eu, 0, 0x403BFEu, 0xFFFFFFFFu, 0x4021BCu, 0x4021C2u, 0x20u,
  0, 0x4021ABu, 0x21u, 0, 0x403C0Cu, 0x22u, 0, 0x4021A3u,
  0xFFFFFFFFu, 0x402255u, 0x40225Bu, 0x24u, 0, 0x40224Du, 0x25u, 0,
  0x40222Fu, 0xFFFFFFFFu, 0x4022E2u, 0x4022E8u, 0x27u, 0, 0x4022D0u, 0x28u,
  0, 0x403C85u, 0x29u, 0, 0x4022C8u, 0xFFFFFFFFu, 0x40238Eu, 0x402394u,
  0x2Bu, 0x40235Eu, 0x40236Eu, 0xFFFFFFFFu, 0x40240Fu, 0x402425u, 0xFFFFFFFFu, 0x4024B2u,
  0x4024B8u, 0xFFFFFFFFu, 0, 0x402553u, 0xFFFFFFFFu, 0x402600u, 0x402606u, 0x30u,
  0x4025D4u, 0x4025DAu, 0xFFFFFFFFu, 0, 0x4026CCu, 0x32u, 0, 0x4026BFu,
  0xFFFFFFFFu, 0, 0x402739u, 0xFFFFFFFFu, 0, 0x4027D5u, 0x35u, 0,
  0x4027B2u, 0xFFFFFFFFu, 0, 0x402875u, 0x37u, 0, 0x402868u, 0xFFFFFFFFu,
  0x402905u, 0x40290Bu, 0xFFFFFFFFu, 0, 0x4029A6u, 0xFFFFFFFFu, 0x402A4Du, 0x402A53u,
  0x3Bu, 0x402A21u, 0x402A27u, 0xFFFFFFFFu, 0, 0x402B17u, 0x3Du, 0,
  0x402B0Au, 0xFFFFFFFFu, 0, 0x402B5Du, 0xFFFFFFFFu, 0, 0x402C03u, 0x40u,
  0, 0x402BD0u, 0xFFFFFFFFu, 0, 0x402C79u, 0x42u, 0, 0x402C6Fu,
  0xFFFFFFFFu, 0x402CE1u, 0x402CE7u, 0xFFFFFFFFu, 0, 0x402D5Du, 0xFFFFFFFFu, 0x402DF4u,
  0x402DFAu, 0x46u, 0x402DD2u, 0x402DD8u, 0xFFFFFFFFu, 0, 0x402EB2u, 0x48u,
  0, 0x402E7Bu, 0xFFFFFFFFu, 0, 0x402F0Fu, 0xFFFFFFFFu, 0, 0x402FAAu,
  0x4Bu, 0, 0x402F8Au, 0xFFFFFFFFu, 0, 0x403046u, 0x4Du, 0,
  0x40303Cu, 0xFFFFFFFFu, 0, 0x4030DFu, 0xFFFFFFFFu, 0, 0x40317Du, 0xFFFFFFFFu,
  0, 0x4031FCu, 0xFFFFFFFFu, 0, 0x4032C7u, 0x52u, 0, 0x403288u,
  0xFFFFFFFFu, 0, 0x403386u, 0x54u, 0, 0x40336Eu, 0xFFFFFFFFu, 0x4033E4u,
  0x4033E8u, 0xFFFFFFFFu, 0, 0x40342Eu, 0xFFFFFFFFu, 0, 0x40349Eu, 0xFFFFFFFFu,
  0, 0x4034CDu, 0xFFFFFFFFu, 0x403543u, 0x403547u, 0xFFFFFFFFu, 0x403574u, 0x40357Bu,
  0xFFFFFFFFu, 0x40360Fu, 0x403615u, 0x5Cu, 0x4035DEu, 0x4035E4u, 0xFFFFFFFFu, 0x40370Bu,
  0x403711u, 0x5Eu, 0x4036E2u, 0x4036E8u, 0xFFFFFFFFu, 0x4037B9u, 0x4037BFu, 0x60u,
  0, 0x40379Eu, 0xFFFFFFFFu, 0x403860u, 0x403866u, 0x62u, 0, 0x40384Au,
  0xFFFFFFFFu, 0x4038FBu, 0x403901u, 0x64u, 0, 0x4038DEu, 0xFFFFFFFFu, 0x4039A8u,
  0x4039AEu, 0x66u, 0, 0x40398Bu, 0xFFFFFFFFu, 0x403A5Cu, 0x403A62u, 0x68u,
  0, 0x403A24u, 0x68u, 0, 0x403A4Du, 0xFFFFFFFFu, 0x403B19u, 0x403B1Fu,
  0x6Bu, 0, 0x403ADDu, 0x6Bu, 0, 0x403B0Du, 0xFFFFFFFFu, 0x403D4Eu,
  0x403D61u, 0, 0, 0x403D35u, 0xFFFFFFFFu, 0x403E02u, 0x403E13u, 0,
  0, 0x403DE5u, 0xFFFFFFFFu, 0x403F09u, 0x403F1Du, 0, 0, 0x403EEFu,
  0x1u, 0, 0x403EB6u, 0, 0xFFFFFFFFu, 0x40400Eu, 0x40401Fu, 0,
  0, 0x403FEFu, 0x1u, 0, 0x403FB6u, 0, 0xFFFFFFFFu, 0x4040E9u,
  0x4040FEu, 0, 0, 0x4040CEu, 0x1u, 0, 0x4040B6u, 0,
  0xFFFFFFFFu, 0x4041CEu, 0x4041DFu, 0, 0, 0x4041AEu, 0x1u, 0,
  0x404196u, 0, 0xFFFFFFFFu, 0x4042DFu, 0x4042F4u, 0, 0, 0x4042C4u,
  0x1u, 0x40428Cu, 0x40429Du, 0x2u, 0, 0x404271u, 0xFFFFFFFFu, 0x404404u,
  0x404415u, 0, 0, 0x4043E4u, 0x1u, 0x4043ACu, 0x4043BDu, 0x2u,
  0, 0x404391u, 0xFFFFFFFFu, 0x404522u, 0x404533u, 0, 0, 0x404507u,
  0x1u, 0x4044CCu, 0x4044E0u, 0x2u, 0, 0x4044B1u, 0xFFFFFFFFu, 0x404644u,
  0x404655u, 0, 0, 0x404629u, 0x1u, 0x4045F1u, 0x404602u, 0x2u,
  0, 0x4045D1u, 0xFFFFFFFFu, 0x4046D1u, 0x4046D7u, 0xFFFFFFFFu, 0x40473Eu, 0x404744u,
  0xFFFFFFFFu, 0x4047ABu, 0x4047B1u, 0xFFFFFFFFu, 0x404818u, 0x40481Eu, 0xFFFFFFFFu, 0x404885u,
  0x40488Bu, 0xFFFFFFFFu, 0x4048F2u, 0x4048F8u, 0xFFFFFFFFu, 0x40495Fu, 0x404965u, 0xFFFFFFFFu,
  0x4049CCu, 0x4049D2u, 0xFFFFFFFFu, 0x404A39u, 0x404A3Fu, 0xFFFFFFFFu, 0x404AA6u, 0x404AACu,
  0xFFFFFFFFu, 0x404E1Du, 0x404E32u, 0, 0, 0x404E0Du, 0x1u, 0,
  0x404DFAu, 0, 0xFFFFFFFFu, 0, 0x404F09u, 0, 0, 0x404EE0u,
  0xFFFFFFFFu, 0, 0x404F92u, 0, 0x404F65u, 0x404F6Bu, 0xFFFFFFFFu, 0,
  0x40506Eu, 0, 0x40503Fu, 0x405045u, 0x1u, 0, 0x405035u, 0,
  0xFFFFFFFFu, 0, 0x405126u, 0, 0x4050C6u, 0x4050CCu, 0, 0,
  0x4050F5u, 0, 0xFFFFFFFFu, 0, 0x4052AAu, 0, 0x405282u, 0x405288u,
  0x1u, 0, 0x405268u, 0x2u, 0x405242u, 0x405248u, 0x3u, 0,
  0x40522Au, 0x4u, 0x4051D6u, 0x4051DCu, 0xFFFFFFFFu, 0, 0x4053B8u, 0,
  0x405394u, 0x40539Au, 0x1u, 0, 0x40538Eu, 0x2u, 0x405366u, 0x40536Cu,
  0x3u, 0, 0x405360u, 0x4u, 0x40530Fu, 0x405315u, 0x4u, 0,
  0x40533Eu, 0, 0xFFFFFFFFu, 0, 0x40550Du, 0, 0x4054E0u, 0x4054E6u,
  0x1u, 0x4054CEu, 0x4054D4u, 0x2u, 0x4054BCu, 0x4054C2u, 0x3u, 0x4054A8u,
  0x4054B0u, 0x4u, 0x405494u, 0x40549Cu, 0x5u, 0x405473u, 0x40547Eu, 0x6u,
  0x405453u, 0x405467u, 0xFFFFFFFFu, 0x404B6Bu, 0x404B7Eu, 0, 0xFFFFFFFFu, 0x4056D4u,
  0x4056DAu, 0, 0, 0x405650u, 0xFFFFFFFFu, 0x406550u, 0, 0x406558u,
  0x19930522u, 0x2u, (uintptr_t)&g_407000_bytes.b[5712], 0, 0, 0, 0, 0,
  0, 0, 0, 0, (uintptr_t)&g_407000_bytes.b[5780], 0x1u, (uintptr_t)&g_407000_bytes.b[5788], 0x1u,
  (uintptr_t)&g_409000_bytes.b[156], 0, 0xFFFFFFFFu, 0, 0x4u, 0, 0xFFFFFFFEu, 0,
  0xFFFFFFCCu, 0, 0xFFFFFFFEu, 0x4059D3u, 0x4059E8u, 0, 0xFFFFFFFEu, 0,
  0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0x405C82u, 0x405C95u, 0x8794u, 0, 0,
  0x8886u, 0x7000u, 0x87BCu, 0, 0, 0x897Au, 0x7028u, 0x8860u,
  0, 0, 0x8BB6u, 0x70CCu, 0x8810u, 0, 0, 0x8BD6u,
  0x707Cu, 0x8800u, 0, 0, 0x8BF8u, 0x706Cu, 0x87F8u, 0,
  0, 0x8C18u, 0x7064u, 0x87ECu, 0, 0, 0x8C3Au, 0x7058u,
  0, 0, 0, 0, 0, 0x8874u, 0x8CEEu, 0x8CD0u,
  0x8CBAu, 0x8CA0u, 0x8C8Au, 0x8C74u, 0x8C5Au, 0x8D02u, 0, 0x8942u,
  0x8960u, 0x88EAu, 0x892Cu, 0x8894u, 0x8900u, 0x88C8u, 0x88B6u, 0x88A2u,
  0x88DEu, 0x8916u, 0, 0x8BAEu, 0x8B3Cu, 0, 0x8B26u, 0,
  0x8A1Eu, 0x89E2u, 0x89C8u, 0, 0x8AE4u, 0x8AEEu, 0x8AF8u, 0x8AAAu,
  0x8A6Eu, 0x8A9Cu, 0x8A0Eu, 0x8B5Cu, 0x8B78u, 0x8B94u, 0x8BA2u, 0x8A4Cu,
  0x8AC8u, 0x8AB2u, 0x89FCu, 0x8A90u, 0x89B8u, 0x8A32u, 0x8AD6u, 0,
  0x8B4Cu, 0x899Eu, 0x898Cu, 0x8ABAu, 0, 0x61520494u, 0x45657369u, 0x70656378u,
  0x6E6F6974u, 0x454B0000u, 0x4C454E52u, 0x642E3233u, 0x6C6Cu, 0x6C5F003Cu, 0x6A676E6Fu, 0x7865706Du,
  0x340000u, 0x6378655Fu, 0x5F747065u, 0x646E6168u, 0x3372656Cu, 0x3A0000u, 0x636F6C5Fu, 0x755F6C61u,
  0x6E69776Eu, 0x3264u, 0x735F003Eu, 0x6C5F6865u, 0x6A676E6Fu, 0x755F706Du, 0x6E69776Eu, 0x420064u,
  0x7465735Fu, 0x33706D6Au, 0x10000u, 0x7878435Fu, 0x6F726854u, 0x63784577u, 0x69747065u, 0x6E6Fu,
  0x5F5F0010u, 0x46787843u, 0x656D6172u, 0x646E6148u, 0x3372656Cu, 0x110000u, 0x78435F5Fu, 0x6E6F4C78u,
  0x706D6A67u, 0x69776E55u, 0x646Eu, 0x5F5F001Cu, 0x72727563u, 0x5F746E65u, 0x65637865u, 0x6F697470u,
  0x1D006Eu, 0x75635F5Fu, 0x6E657272u, 0x78655F74u, 0x74706563u, 0x5F6E6F69u, 0x746E6F63u, 0x747865u,
  0x655F0035u, 0x70656378u, 0x61685F74u, 0x656C646Eu, 0x635F3472u, 0x6F6D6D6Fu, 0x4356006Eu, 0x544E5552u,
  0x31454D49u, 0x642E3034u, 0x6C6Cu, 0x5F5F0000u, 0x74726361u, 0x626F695Fu, 0x6E75665Fu, 0x30063u,
  0x74735F5Fu, 0x5F6F6964u, 0x6D6D6F63u, 0x765F6E6Fu, 0x69727066u, 0x66746Eu, 0x635F001Du, 0x72746E6Fu,
  0x70666C6Fu, 0x735Fu, 0x6C5F0066u, 0x5F6D6269u, 0x32657373u, 0x7078655Fu, 0x6572705Fu, 0x65736963u,
  0x680000u, 0x62696C5Fu, 0x73735F6Du, 0x6C5F3265u, 0x705F676Fu, 0x69636572u, 0x6573u, 0x735F0042u,
  0x665F6865u, 0x65746C69u, 0x78655F72u, 0x440065u, 0x7465735Fu, 0x7070615Fu, 0x7079745Fu, 0x2E0065u,
  0x65735F5Fu, 0x65737574u, 0x74616D72u, 0x72726568u, 0x190000u, 0x6E6F635Fu, 0x75676966u, 0x6E5F6572u,
  0x6F727261u, 0x72615F77u, 0x7667u, 0x695F0035u, 0x6974696Eu, 0x7A696C61u, 0x616E5F65u, 0x776F7272u,
  0x766E655Fu, 0x6E6F7269u, 0x746E656Du, 0x2A0000u, 0x7465675Fu, 0x696E695Fu, 0x6C616974u, 0x72616E5Fu,
  0x5F776F72u, 0x69766E65u, 0x6D6E6F72u, 0x746E65u, 0x695F0038u, 0x7474696Eu, 0x6D7265u, 0x695F0039u,
  0x7474696Eu, 0x5F6D7265u, 0x580065u, 0x74697865u, 0x250000u, 0x6978655Fu, 0x540074u, 0x7465735Fu,
  0x6F6D665Fu, 0x6564u, 0x5F5F0005u, 0x5F5F5F70u, 0x63677261u, 0x60000u, 0x5F705F5Fu, 0x72615F5Fu,
  0x7667u, 0x635F0017u, 0x74697865u, 0x160000u, 0x655F635Fu, 0x746978u, 0x725F003Fu, 0x73696765u,
  0x5F726574u, 0x65726874u, 0x6C5F6461u, 0x6C61636Fu, 0x6578655Fu, 0x6574615Fu, 0x5F746978u, 0x6C6C6163u,
  0x6B636162u, 0x80000u, 0x6E6F635Fu, 0x74676966u, 0x61657268u, 0x636F6C64u, 0x656C61u, 0x735F0016u,
  0x6E5F7465u, 0x6D5F7765u, 0x65646Fu, 0x5F5F0001u, 0x635F5F70u, 0x6F6D6D6Fu, 0x6564u, 0x695F0036u,
  0x6974696Eu, 0x7A696C61u, 0x6E6F5F65u, 0x74697865u, 0x6261745Fu, 0x656Cu, 0x725F003Eu, 0x73696765u,
  0x5F726574u, 0x78656E6Fu, 0x665F7469u, 0x74636E75u, 0x6E6F69u, 0x635F001Fu, 0x615F7472u, 0x69786574u,
  0x6A0074u, 0x6D726574u, 0x74616E69u, 0x180065u, 0x65657266u, 0x70610000u, 0x736D2D69u, 0x6E69772Du,
  0x7472632Du, 0x6474732Du, 0x6C2D6F69u, 0x2D312D31u, 0x6C642E30u, 0x7061006Cu, 0x736D2D69u, 0x6E69772Du,
  0x7472632Du, 0x6E75722Du, 0x656D6974u, 0x2D316C2Du, 0x2E302D31u, 0x6C6C64u, 0x2D697061u, 0x772D736Du,
  0x632D6E69u, 0x6D2D7472u, 0x2D687461u, 0x312D316Cu, 0x642E302Du, 0x6C6Cu, 0x2D697061u, 0x772D736Du,
  0x632D6E69u, 0x6C2D7472u, 0x6C61636Fu, 0x316C2D65u, 0x302D312Du, 0x6C6C642Eu, 0x70610000u, 0x736D2D69u,
  0x6E69772Du, 0x7472632Du, 0x6165682Du, 0x316C2D70u, 0x302D312Du, 0x6C6C642Eu, 0x47E0000u, 0x72657551u,
  0x72655079u, 0x6D726F66u, 0x65636E61u, 0x6E756F43u, 0x726574u, 0x6547023Cu, 0x72754374u, 0x746E6572u,
  0x636F7250u, 0x49737365u, 0x2400064u, 0x43746547u, 0x65727275u, 0x6854746Eu, 0x64616572u, 0x6449u,
  0x65470313u, 0x73795374u, 0x546D6574u, 0x41656D69u, 0x6C694673u, 0x6D695465u, 0x3910065u, 0x74696E49u,
  0x696C6169u, 0x4C53657Au, 0x48747369u, 0x646165u, 0x655305A8u, 0x686E5574u, 0x6C646E61u, 0x78456465u,
  0x74706563u, 0x466E6F69u, 0x65746C69u, 0x29F0072u, 0x4D746547u, 0x6C75646Fu, 0x6E614865u, 0x57656C64u,
  0x3B50000u, 0x72507349u, 0x7365636Fu, 0x46726F73u, 0x75746165u, 0x72506572u, 0x6E657365u, 0x74u
} };
/* neverd.image: 0x409000 .. 0x409120 */
union g_409000_bytes_words g_409000_bytes = { .w = {
  0x9875u, 0xFFFFFFFFu, 0x1u, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0xBB40E64Eu, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0x44BF19B1u, 0, 0x1u, 0, 0xFFFFFFFFu, 0xFFFFFFFFu, 0x1u, (uintptr_t)&g_407000_bytes.b[2060],
  0, 0x482Eu, (uintptr_t)&g_407000_bytes.b[2060], 0, 0x56413F2Eu, 0x65707974u, 0x666E695Fu, 0x40406Fu,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0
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
 * registration.handler=0x4063DE, scope_table=0x407CD8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4010D6, remove=0x0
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
 * registration.handler=0x4063DE, scope_table=0x407CE8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x401146, remove=0x0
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
 * registration.handler=0x4063DE, scope_table=0x407CF8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4011C6, remove=0x0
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
 * registration.handler=0x4063DE, scope_table=0x407D10, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x401256, remove=0x0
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
 * registration.handler=0x4063DE, scope_table=0x407D28, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4012F6, remove=0x0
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
 * registration.handler=0x4063DE, scope_table=0x407D38, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x401456, remove=0x0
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
 * code=[0x4014C0, 0x403CE0)
 * highir.structured_regions=110, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x407D50, try_level_offset=-4, entry_level=-1, install=0x4014D4, remove=0x0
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
 * registration.scope[28]: finally, enclosing=-1, filter=0x0, handler=0x403BA9
 * registration.scope[29]: finally, enclosing=-1, filter=0x0, handler=0x40208F
 * registration.scope[30]: except, enclosing=-1, filter=0x4020E2, handler=0x4020E8
 * registration.scope[31]: finally, enclosing=30, filter=0x0, handler=0x403BFE
 * registration.scope[32]: except, enclosing=-1, filter=0x4021BC, handler=0x4021C2
 * registration.scope[33]: finally, enclosing=32, filter=0x0, handler=0x4021AB
 * registration.scope[34]: finally, enclosing=33, filter=0x0, handler=0x403C0C
 * registration.scope[35]: finally, enclosing=34, filter=0x0, handler=0x4021A3
 * registration.scope[36]: except, enclosing=-1, filter=0x402255, handler=0x40225B
 * registration.scope[37]: finally, enclosing=36, filter=0x0, handler=0x40224D
 * registration.scope[38]: finally, enclosing=37, filter=0x0, handler=0x40222F
 * registration.scope[39]: except, enclosing=-1, filter=0x4022E2, handler=0x4022E8
 * registration.scope[40]: finally, enclosing=39, filter=0x0, handler=0x4022D0
 * registration.scope[41]: finally, enclosing=40, filter=0x0, handler=0x403C85
 * registration.scope[42]: finally, enclosing=41, filter=0x0, handler=0x4022C8
 * registration.scope[43]: except, enclosing=-1, filter=0x40238E, handler=0x402394
 * registration.scope[44]: except, enclosing=43, filter=0x40235E, handler=0x40236E
 * registration.scope[45]: except, enclosing=-1, filter=0x40240F, handler=0x402425
 * registration.scope[46]: except, enclosing=-1, filter=0x4024B2, handler=0x4024B8
 * registration.scope[47]: finally, enclosing=-1, filter=0x0, handler=0x402553
 * registration.scope[48]: except, enclosing=-1, filter=0x402600, handler=0x402606
 * registration.scope[49]: except, enclosing=48, filter=0x4025D4, handler=0x4025DA
 * registration.scope[50]: finally, enclosing=-1, filter=0x0, handler=0x4026CC
 * registration.scope[51]: finally, enclosing=50, filter=0x0, handler=0x4026BF
 * registration.scope[52]: finally, enclosing=-1, filter=0x0, handler=0x402739
 * registration.scope[53]: finally, enclosing=-1, filter=0x0, handler=0x4027D5
 * registration.scope[54]: finally, enclosing=53, filter=0x0, handler=0x4027B2
 * registration.scope[55]: finally, enclosing=-1, filter=0x0, handler=0x402875
 * registration.scope[56]: finally, enclosing=55, filter=0x0, handler=0x402868
 * registration.scope[57]: except, enclosing=-1, filter=0x402905, handler=0x40290B
 * registration.scope[58]: finally, enclosing=-1, filter=0x0, handler=0x4029A6
 * registration.scope[59]: except, enclosing=-1, filter=0x402A4D, handler=0x402A53
 * registration.scope[60]: except, enclosing=59, filter=0x402A21, handler=0x402A27
 * registration.scope[61]: finally, enclosing=-1, filter=0x0, handler=0x402B17
 * registration.scope[62]: finally, enclosing=61, filter=0x0, handler=0x402B0A
 * registration.scope[63]: finally, enclosing=-1, filter=0x0, handler=0x402B5D
 * registration.scope[64]: finally, enclosing=-1, filter=0x0, handler=0x402C03
 * registration.scope[65]: finally, enclosing=64, filter=0x0, handler=0x402BD0
 * registration.scope[66]: finally, enclosing=-1, filter=0x0, handler=0x402C79
 * registration.scope[67]: finally, enclosing=66, filter=0x0, handler=0x402C6F
 * registration.scope[68]: except, enclosing=-1, filter=0x402CE1, handler=0x402CE7
 * registration.scope[69]: finally, enclosing=-1, filter=0x0, handler=0x402D5D
 * registration.scope[70]: except, enclosing=-1, filter=0x402DF4, handler=0x402DFA
 * registration.scope[71]: except, enclosing=70, filter=0x402DD2, handler=0x402DD8
 * registration.scope[72]: finally, enclosing=-1, filter=0x0, handler=0x402EB2
 * registration.scope[73]: finally, enclosing=72, filter=0x0, handler=0x402E7B
 * registration.scope[74]: finally, enclosing=-1, filter=0x0, handler=0x402F0F
 * registration.scope[75]: finally, enclosing=-1, filter=0x0, handler=0x402FAA
 * registration.scope[76]: finally, enclosing=75, filter=0x0, handler=0x402F8A
 * registration.scope[77]: finally, enclosing=-1, filter=0x0, handler=0x403046
 * registration.scope[78]: finally, enclosing=77, filter=0x0, handler=0x40303C
 * registration.scope[79]: finally, enclosing=-1, filter=0x0, handler=0x4030DF
 * registration.scope[80]: finally, enclosing=-1, filter=0x0, handler=0x40317D
 * registration.scope[81]: finally, enclosing=-1, filter=0x0, handler=0x4031FC
 * registration.scope[82]: finally, enclosing=-1, filter=0x0, handler=0x4032C7
 * registration.scope[83]: finally, enclosing=82, filter=0x0, handler=0x403288
 * registration.scope[84]: finally, enclosing=-1, filter=0x0, handler=0x403386
 * registration.scope[85]: finally, enclosing=84, filter=0x0, handler=0x40336E
 * registration.scope[86]: except, enclosing=-1, filter=0x4033E4, handler=0x4033E8
 * registration.scope[87]: finally, enclosing=-1, filter=0x0, handler=0x40342E
 * registration.scope[88]: finally, enclosing=-1, filter=0x0, handler=0x40349E
 * registration.scope[89]: finally, enclosing=-1, filter=0x0, handler=0x4034CD
 * registration.scope[90]: except, enclosing=-1, filter=0x403543, handler=0x403547
 * registration.scope[91]: except, enclosing=-1, filter=0x403574, handler=0x40357B
 * registration.scope[92]: except, enclosing=-1, filter=0x40360F, handler=0x403615
 * registration.scope[93]: except, enclosing=92, filter=0x4035DE, handler=0x4035E4
 * registration.scope[94]: except, enclosing=-1, filter=0x40370B, handler=0x403711
 * registration.scope[95]: except, enclosing=94, filter=0x4036E2, handler=0x4036E8
 * registration.scope[96]: except, enclosing=-1, filter=0x4037B9, handler=0x4037BF
 * registration.scope[97]: finally, enclosing=96, filter=0x0, handler=0x40379E
 * registration.scope[98]: except, enclosing=-1, filter=0x403860, handler=0x403866
 * registration.scope[99]: finally, enclosing=98, filter=0x0, handler=0x40384A
 * registration.scope[100]: except, enclosing=-1, filter=0x4038FB, handler=0x403901
 * registration.scope[101]: finally, enclosing=100, filter=0x0, handler=0x4038DE
 * registration.scope[102]: except, enclosing=-1, filter=0x4039A8, handler=0x4039AE
 * registration.scope[103]: finally, enclosing=102, filter=0x0, handler=0x40398B
 * registration.scope[104]: except, enclosing=-1, filter=0x403A5C, handler=0x403A62
 * registration.scope[105]: finally, enclosing=104, filter=0x0, handler=0x403A24
 * registration.scope[106]: finally, enclosing=104, filter=0x0, handler=0x403A4D
 * registration.scope[107]: except, enclosing=-1, filter=0x403B19, handler=0x403B1F
 * registration.scope[108]: finally, enclosing=107, filter=0x0, handler=0x403ADD
 * registration.scope[109]: finally, enclosing=107, filter=0x0, handler=0x403B0D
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
 * registration.state_store[82]: store=0x40248B, end=0x402492, level=46, width=4
 * registration.state_store[83]: store=0x402498, end=0x40249F, level=-1, width=4
 * registration.state_store[84]: store=0x4024A9, end=0x4024B0, level=-1, width=4
 * registration.state_store[85]: store=0x4024C1, end=0x4024C8, level=-1, width=4
 * registration.state_store[86]: store=0x402517, end=0x40251E, level=47, width=4
 * registration.state_store[87]: store=0x40253C, end=0x402543, level=-1, width=4
 * registration.state_store[88]: store=0x4025A5, end=0x4025AC, level=48, width=4
 * registration.state_store[89]: store=0x4025AD, end=0x4025B4, level=49, width=4
 * registration.state_store[90]: store=0x4025BA, end=0x4025C1, level=-1, width=4
 * registration.state_store[91]: store=0x4025CB, end=0x4025D2, level=48, width=4
 * registration.state_store[92]: store=0x4025E6, end=0x4025ED, level=48, width=4
 * registration.state_store[93]: store=0x4025F7, end=0x4025FE, level=-1, width=4
 * registration.state_store[94]: store=0x40260F, end=0x402616, level=-1, width=4
 * registration.state_store[95]: store=0x402668, end=0x40266F, level=50, width=4
 * registration.state_store[96]: store=0x402670, end=0x402677, level=51, width=4
 * registration.state_store[97]: store=0x402695, end=0x40269C, level=50, width=4
 * registration.state_store[98]: store=0x4026A8, end=0x4026AF, level=-1, width=4
 * registration.state_store[99]: store=0x40271A, end=0x402721, level=52, width=4
 * registration.state_store[100]: store=0x40272B, end=0x402732, level=-1, width=4
 * registration.state_store[101]: store=0x40278B, end=0x402792, level=53, width=4
 * registration.state_store[102]: store=0x402793, end=0x40279A, level=54, width=4
 * registration.state_store[103]: store=0x4027A4, end=0x4027AB, level=53, width=4
 * registration.state_store[104]: store=0x40282E, end=0x402835, level=55, width=4
 * registration.state_store[105]: store=0x402836, end=0x40283D, level=56, width=4
 * registration.state_store[106]: store=0x402847, end=0x40284E, level=55, width=4
 * registration.state_store[107]: store=0x40285A, end=0x402861, level=-1, width=4
 * registration.state_store[108]: store=0x4028C9, end=0x4028D0, level=57, width=4
 * registration.state_store[109]: store=0x4028D6, end=0x4028DD, level=-1, width=4
 * registration.state_store[110]: store=0x4028FC, end=0x402903, level=-1, width=4
 * registration.state_store[111]: store=0x402914, end=0x40291B, level=-1, width=4
 * registration.state_store[112]: store=0x402956, end=0x40295D, level=58, width=4
 * registration.state_store[113]: store=0x402990, end=0x402997, level=-1, width=4
 * registration.state_store[114]: store=0x4029DF, end=0x4029E6, level=59, width=4
 * registration.state_store[115]: store=0x4029E7, end=0x4029EE, level=60, width=4
 * registration.state_store[116]: store=0x4029F4, end=0x4029FB, level=-1, width=4
 * registration.state_store[117]: store=0x402A18, end=0x402A1F, level=59, width=4
 * registration.state_store[118]: store=0x402A33, end=0x402A3A, level=59, width=4
 * registration.state_store[119]: store=0x402A44, end=0x402A4B, level=-1, width=4
 * registration.state_store[120]: store=0x402A5C, end=0x402A63, level=-1, width=4
 * registration.state_store[121]: store=0x402A9F, end=0x402AA6, level=61, width=4
 * registration.state_store[122]: store=0x402AA7, end=0x402AAE, level=62, width=4
 * registration.state_store[123]: store=0x402AE1, end=0x402AE8, level=61, width=4
 * registration.state_store[124]: store=0x402AF4, end=0x402AFB, level=-1, width=4
 * registration.state_store[125]: store=0x402B47, end=0x402B4E, level=63, width=4
 * registration.state_store[126]: store=0x402B4F, end=0x402B56, level=-1, width=4
 * registration.state_store[127]: store=0x402BA7, end=0x402BAE, level=64, width=4
 * registration.state_store[128]: store=0x402BAF, end=0x402BB6, level=65, width=4
 * registration.state_store[129]: store=0x402BC2, end=0x402BC9, level=64, width=4
 * registration.state_store[130]: store=0x402C3E, end=0x402C45, level=66, width=4
 * registration.state_store[131]: store=0x402C46, end=0x402C4D, level=67, width=4
 * registration.state_store[132]: store=0x402C4E, end=0x402C55, level=66, width=4
 * registration.state_store[133]: store=0x402C61, end=0x402C68, level=-1, width=4
 * registration.state_store[134]: store=0x402CCD, end=0x402CD4, level=68, width=4
 * registration.state_store[135]: store=0x402CD5, end=0x402CDC, level=-1, width=4
 * registration.state_store[136]: store=0x402CED, end=0x402CF4, level=-1, width=4
 * registration.state_store[137]: store=0x402D42, end=0x402D49, level=69, width=4
 * registration.state_store[138]: store=0x402DB6, end=0x402DBD, level=70, width=4
 * registration.state_store[139]: store=0x402DBE, end=0x402DC5, level=71, width=4
 * registration.state_store[140]: store=0x402DC6, end=0x402DCD, level=-1, width=4
 * registration.state_store[141]: store=0x402DE4, end=0x402DEB, level=70, width=4
 * registration.state_store[142]: store=0x402E03, end=0x402E0A, level=-1, width=4
 * registration.state_store[143]: store=0x402E58, end=0x402E5F, level=72, width=4
 * registration.state_store[144]: store=0x402E60, end=0x402E67, level=73, width=4
 * registration.state_store[145]: store=0x402E8C, end=0x402E93, level=-1, width=4
 * registration.state_store[146]: store=0x402EF1, end=0x402EF8, level=74, width=4
 * registration.state_store[147]: store=0x402F01, end=0x402F08, level=-1, width=4
 * registration.state_store[148]: store=0x402F64, end=0x402F6B, level=75, width=4
 * registration.state_store[149]: store=0x402F6C, end=0x402F73, level=76, width=4
 * registration.state_store[150]: store=0x402F7C, end=0x402F83, level=75, width=4
 * registration.state_store[151]: store=0x403003, end=0x40300A, level=77, width=4
 * registration.state_store[152]: store=0x40300B, end=0x403012, level=78, width=4
 * registration.state_store[153]: store=0x40301B, end=0x403022, level=77, width=4
 * registration.state_store[154]: store=0x40302E, end=0x403035, level=-1, width=4
 * registration.state_store[155]: store=0x403091, end=0x403098, level=79, width=4
 * registration.state_store[156]: store=0x4030B7, end=0x4030BE, level=-1, width=4
 * registration.state_store[157]: store=0x403111, end=0x403118, level=80, width=4
 * registration.state_store[158]: store=0x403149, end=0x403150, level=-1, width=4
 * registration.state_store[159]: store=0x4031AF, end=0x4031B6, level=81, width=4
 * registration.state_store[160]: store=0x4031D4, end=0x4031DB, level=-1, width=4
 * registration.state_store[161]: store=0x40322E, end=0x403235, level=82, width=4
 * registration.state_store[162]: store=0x40323D, end=0x403244, level=83, width=4
 * registration.state_store[163]: store=0x403263, end=0x40326A, level=82, width=4
 * registration.state_store[164]: store=0x40329F, end=0x4032A6, level=-1, width=4
 * registration.state_store[165]: store=0x4032F9, end=0x403300, level=84, width=4
 * registration.state_store[166]: store=0x403308, end=0x40330F, level=85, width=4
 * registration.state_store[167]: store=0x40332E, end=0x403335, level=84, width=4
 * registration.state_store[168]: store=0x403346, end=0x40334D, level=-1, width=4
 * registration.state_store[169]: store=0x40337C, end=0x403383, level=84, width=4
 * registration.state_store[170]: store=0x4033B8, end=0x4033BF, level=86, width=4
 * registration.state_store[171]: store=0x4033D8, end=0x4033DF, level=-1, width=4
 * registration.state_store[172]: store=0x4033EC, end=0x4033F3, level=87, width=4
 * registration.state_store[173]: store=0x4033FF, end=0x403406, level=-1, width=4
 * registration.state_store[174]: store=0x403412, end=0x403419, level=-1, width=4
 * registration.state_store[175]: store=0x403460, end=0x403467, level=88, width=4
 * registration.state_store[176]: store=0x403476, end=0x40347D, level=-1, width=4
 * registration.state_store[177]: store=0x4034A5, end=0x4034AC, level=89, width=4
 * registration.state_store[178]: store=0x4034B8, end=0x4034BF, level=-1, width=4
 * registration.state_store[179]: store=0x403517, end=0x40351E, level=90, width=4
 * registration.state_store[180]: store=0x403537, end=0x40353E, level=-1, width=4
 * registration.state_store[181]: store=0x40354B, end=0x403552, level=91, width=4
 * registration.state_store[182]: store=0x403568, end=0x40356F, level=-1, width=4
 * registration.state_store[183]: store=0x403587, end=0x40358E, level=-1, width=4
 * registration.state_store[184]: store=0x40358E, end=0x403595, level=-1, width=4
 * registration.state_store[185]: store=0x4035CC, end=0x4035D3, level=92, width=4
 * registration.state_store[186]: store=0x4035D4, end=0x4035DB, level=93, width=4
 * registration.state_store[187]: store=0x4035EA, end=0x4035F1, level=92, width=4
 * registration.state_store[188]: store=0x403603, end=0x40360A, level=-1, width=4
 * registration.state_store[189]: store=0x403621, end=0x403628, level=-1, width=4
 * registration.state_store[190]: store=0x403693, end=0x40369A, level=94, width=4
 * registration.state_store[191]: store=0x4036B6, end=0x4036BD, level=95, width=4
 * registration.state_store[192]: store=0x4036D9, end=0x4036E0, level=94, width=4
 * registration.state_store[193]: store=0x4036F4, end=0x4036FB, level=94, width=4
 * registration.state_store[194]: store=0x403702, end=0x403709, level=-1, width=4
 * registration.state_store[195]: store=0x40371B, end=0x403722, level=-1, width=4
 * registration.state_store[196]: store=0x40376D, end=0x403774, level=96, width=4
 * registration.state_store[197]: store=0x403775, end=0x40377C, level=97, width=4
 * registration.state_store[198]: store=0x403785, end=0x40378C, level=96, width=4
 * registration.state_store[199]: store=0x403792, end=0x403799, level=-1, width=4
 * registration.state_store[200]: store=0x4037CB, end=0x4037D2, level=-1, width=4
 * registration.state_store[201]: store=0x403809, end=0x403810, level=98, width=4
 * registration.state_store[202]: store=0x403811, end=0x403818, level=99, width=4
 * registration.state_store[203]: store=0x403831, end=0x403838, level=98, width=4
 * registration.state_store[204]: store=0x40383E, end=0x403845, level=-1, width=4
 * registration.state_store[205]: store=0x403872, end=0x403879, level=-1, width=4
 * registration.state_store[206]: store=0x4038B0, end=0x4038B7, level=100, width=4
 * registration.state_store[207]: store=0x4038B8, end=0x4038BF, level=101, width=4
 * registration.state_store[208]: store=0x4038C8, end=0x4038CF, level=100, width=4
 * registration.state_store[209]: store=0x4038D5, end=0x4038DC, level=-1, width=4
 * registration.state_store[210]: store=0x40390D, end=0x403914, level=-1, width=4
 * registration.state_store[211]: store=0x40394E, end=0x403955, level=102, width=4
 * registration.state_store[212]: store=0x403956, end=0x40395D, level=103, width=4
 * registration.state_store[213]: store=0x403975, end=0x40397C, level=102, width=4
 * registration.state_store[214]: store=0x403982, end=0x403989, level=-1, width=4
 * registration.state_store[215]: store=0x4039BA, end=0x4039C1, level=-1, width=4
 * registration.state_store[216]: store=0x4039F4, end=0x4039FB, level=104, width=4
 * registration.state_store[217]: store=0x4039FC, end=0x403A03, level=105, width=4
 * registration.state_store[218]: store=0x403A0B, end=0x403A12, level=104, width=4
 * registration.state_store[219]: store=0x403A18, end=0x403A1F, level=-1, width=4
 * registration.state_store[220]: store=0x403A28, end=0x403A2F, level=106, width=4
 * registration.state_store[221]: store=0x403A35, end=0x403A3C, level=104, width=4
 * registration.state_store[222]: store=0x403A6C, end=0x403A73, level=-1, width=4
 * registration.state_store[223]: store=0x403AA3, end=0x403AAA, level=107, width=4
 * registration.state_store[224]: store=0x403AAB, end=0x403AB2, level=108, width=4
 * registration.state_store[225]: store=0x403AC4, end=0x403ACB, level=107, width=4
 * registration.state_store[226]: store=0x403AD1, end=0x403AD8, level=-1, width=4
 * registration.state_store[227]: store=0x403ADE, end=0x403AE5, level=109, width=4
 * registration.state_store[228]: store=0x403AEB, end=0x403AF2, level=107, width=4
 * registration.state_store[229]: store=0x403B29, end=0x403B30, level=-1, width=4
 * registration.state_store[230]: store=0x403B8C, end=0x403B93, level=28, width=4
 * registration.state_store[231]: store=0x403B9B, end=0x403BA2, level=-1, width=4
 * registration.state_store[232]: store=0x403BCE, end=0x403BD5, level=30, width=4
 * registration.state_store[233]: store=0x403BD6, end=0x403BDD, level=31, width=4
 * registration.state_store[234]: store=0x403BF2, end=0x403BF9, level=30, width=4
 * registration.state_store[235]: store=0x403C1F, end=0x403C26, level=36, width=4
 * registration.state_store[236]: store=0x403C27, end=0x403C2E, level=37, width=4
 * registration.state_store[237]: store=0x403C2F, end=0x403C36, level=38, width=4
 * registration.state_store[238]: store=0x403C47, end=0x403C4E, level=39, width=4
 * registration.state_store[239]: store=0x403C4F, end=0x403C56, level=40, width=4
 * registration.state_store[240]: store=0x403C57, end=0x403C5E, level=41, width=4
 * registration.state_store[241]: store=0x403C5F, end=0x403C66, level=42, width=4
 * registration.state_store[242]: store=0x403C77, end=0x403C7E, level=40, width=4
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
        uint8_t gap0[8];
        int32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        uint32_t var_mF8;
        uint32_t var_mF4;
        int32_t var_mF0;
        uint8_t var_mEC[8];
        uint8_t var_mE4[12];
        uint8_t var_mD8[64];
        uint64_t var_m98;
        uint8_t gap80[12];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[36];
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
        int32_t var_m20;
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
    int64_t t192;
    int64_t t192_2;
    int32_t t220;
    int32_t t56_107;
    uint32_t t56_17;
    uint32_t t56_200;
    uint32_t t56_201;
    uint32_t t56_204;
    uint32_t t56_21;
    uint32_t t56_211;
    uint32_t t56_212;
    uint32_t t56_215;
    int32_t t56_249;
    int32_t t56_25;
    int32_t t56_253;
    int32_t t56_256;
    int32_t t56_263;
    int32_t t56_266;
    uint32_t t56_27;
    int32_t t56_271;
    int32_t t56_277;
    uint32_t t56_28;
    uint32_t t56_287;
    uint32_t t56_289;
    uint32_t t56_291;
    uint32_t t56_293;
    uint32_t t56_295;
    uint32_t t56_3;
    uint32_t t56_301;
    uint32_t t56_307;
    uint32_t t56_312;
    int32_t t56_32;
    int32_t t56_327;
    int32_t t56_328;
    int32_t t56_332;
    int32_t t56_335;
    int32_t t56_336;
    uint32_t t56_348;
    int32_t t56_349;
    uint32_t t56_350;
    uint32_t t56_356;
    uint32_t t56_357;
    int32_t t56_359;
    uint32_t t56_362;
    uint32_t t56_363;
    uint32_t t56_369;
    uint32_t t56_370;
    int32_t t56_372;
    uint32_t t56_374;
    uint32_t t56_375;
    uint32_t t56_377;
    uint32_t t56_381;
    int32_t t56_77;
    int32_t t56_93;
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
    uint32_t v398;
    int8_t v399;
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
    int32_t v424;
    uint32_t v425;
    int8_t v426;
    uint32_t v432;
    uint32_t v436;
    int32_t v437;
    uint32_t v438;
    int8_t v439;
    uint32_t v446;
    int32_t v450;
    uint32_t v451;
    int32_t v452;
    uint32_t v453;
    int8_t v454;
    uint32_t v457;
    uint32_t v458;
    uint32_t v460;
    uint32_t v461;
    int32_t v462;
    uint32_t v466;
    uint32_t v467;
    int32_t v468;
    uint32_t v469;
    int8_t v470;
    uint32_t v472;
    uint32_t v474;
    int32_t v475;
    uint32_t v48;
    uint32_t v480;
    int32_t v481;
    uint32_t v482;
    int8_t v483;
    uint32_t v486;
    uint32_t v487;
    int32_t v488;
    int32_t v49;
    uint32_t v490;
    uint32_t v491;
    uint32_t v492;
    uint32_t v493;
    uint32_t v495;
    int32_t v496;
    uint32_t v500;
    uint32_t v501;
    int32_t v502;
    uint32_t v503;
    int8_t v504;
    uint32_t v508;
    uint32_t v51;
    uint32_t v510;
    int32_t v511;
    uint32_t v517;
    int32_t v523;
    uint32_t v532;
    int32_t v536;
    uint32_t v538;
    int32_t v540;
    int32_t v544;
    int32_t v547;
    int32_t v550;
    uint32_t v552;
    uint32_t v553;
    uint32_t v554;
    uint32_t v555;
    int32_t v557;
    int32_t v561;
    int32_t v565;
    int32_t v568;
    uint32_t v570;
    int32_t v572;
    int32_t v576;
    int32_t v580;
    int32_t v584;
    uint32_t v588;
    int32_t v590;
    int32_t v595;
    int32_t v598;
    uint32_t v602;
    uint32_t v603;
    int32_t v604;
    uint32_t v606;
    uint32_t v607;
    int32_t v609;
    int32_t v615;
    int32_t v621;
    uint32_t v623;
    int32_t v624;
    uint32_t v626;
    int32_t v628;
    int32_t v632;
    int32_t v637;
    int32_t v64;
    int32_t v65;
    int32_t v650;
    int32_t v659;
    uint32_t v680;
    int32_t v681;
    int32_t v682;
    uint32_t v694;
    int32_t v695;
    _BitInt(80) v714;
    _BitInt(80) v715;
    int32_t v716;
    int32_t v717;
    uint32_t v719;
    int32_t v720;
    int32_t v721;
    uint32_t v723;
    int32_t v73;
    uint32_t v739;
    int32_t v74;
    int32_t v740;
    uint32_t v759;
    int32_t v760;
    int32_t v767;
    int32_t v768;
    int32_t v769;
    uint32_t v771;
    int32_t v778;
    int32_t v779;
    int32_t v780;
    uint32_t v782;
    uint32_t v792;
    int32_t v793;
    int32_t v8;
    uint32_t v813;
    int32_t v814;
    uint32_t v83;
    int32_t v84;
    uint32_t v94;
    int32_t v95;

    stack_storage->var_m10 = 1;
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"Start of exception test\n";
    sub_403CA0((int32_t)(uintptr_t)("Start of exception test\n"));
    stack_storage->var_m14 = 0;
    stack_storage->var_m18 = (uintptr_t)&stack_storage->var_m8;
    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"    test1...";
    sub_403CA0((int32_t)(uintptr_t)("    test1..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m20 = 1;
        stack_storage->var_m8 = 1;
        __asm { fwait };
        stack_storage->var_m20 = 0;
    } __finally {
        /* finally handler @ 0x40155C */
        t56_3 = stack_storage->var_m8;
        if (stack_storage->var_m20 == 0) {
            stack_storage->var_m8 = t56_3 + 1;
        }
    }
    v8 = (int32_t)stack_storage->var_m8;
    if (v8 != 2) {
        *(int32_t *)&stack_storage->var_mEC[4] = v8;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test2...";
    sub_403CA0((int32_t)(uintptr_t)("    test2..."));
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
        *(int32_t *)&stack_storage->var_mEC[4] = v12;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test3...";
    sub_403CA0((int32_t)(uintptr_t)("    test3..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 0xFFFFFFFF;
        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
        *(uint32_t *)&stack_storage->var_mEC = 0;
        stack_storage->var_mF0 = 0;
        stack_storage->var_mF4 = 0xC0000095;
        RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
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
        *(int32_t *)&stack_storage->var_mEC[4] = v28;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test4...";
    sub_403CA0((int32_t)(uintptr_t)("    test4..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
        *(uint32_t *)&stack_storage->var_mEC = 0;
        stack_storage->var_mF0 = 0;
        stack_storage->var_mF4 = 0xC0000095;
        RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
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
        *(int32_t *)&stack_storage->var_mEC[4] = v42;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test5...";
    sub_403CA0((int32_t)(uintptr_t)("    test5..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        t56_17 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
        v48 = t56_17 + 1;
        stack_storage->var_m8 = v48;
        __asm { fwait };
        v49 = v48;
    } __except ((int32_t)stack_storage->var_m8) {
        v51 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v51;
        v49 = v51;
    }
    if (v49 != 2) {
        *(int32_t *)&stack_storage->var_mEC[4] = v49;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test6...";
    sub_403CA0((int32_t)(uintptr_t)("    test6..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m24 = 1;
            stack_storage->var_m8 = 1;
            *(uint32_t *)&stack_storage->var_mEC[4] = 0;
            *(uint32_t *)&stack_storage->var_mEC = 0;
            stack_storage->var_mF0 = 0;
            stack_storage->var_mF4 = 0xC0000095;
            RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
            __asm { fwait };
            stack_storage->var_m24 = 0;
        } __finally {
            /* finally handler @ 0x401785 */
            t56_21 = stack_storage->var_m8;
            if (stack_storage->var_m24) {
                stack_storage->var_m8 = t56_21 + 1;
            }
        }
        v64 = (int32_t)stack_storage->var_m8;
        __asm { fwait };
        v65 = v64;
    } __except ((int32_t)stack_storage->var_m8) {
        t56_25 = (int32_t)stack_storage->var_m8;
        if (t56_25 != 2) {
            v65 = t56_25;
        } else {
            stack_storage->var_m8 = 3;
            v65 = 3;
        }
    }
    if (v65 != 3) {
        *(int32_t *)&stack_storage->var_mEC[4] = v65;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test7...";
    sub_403CA0((int32_t)(uintptr_t)("    test7..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m28 = 1;
            stack_storage->var_m8 = 1;
            t56_27 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
            stack_storage->var_m8 = t56_27 + 1;
            __asm { fwait };
            stack_storage->var_m28 = 0;
        } __finally {
            /* finally handler @ 0x401825 */
            t56_28 = stack_storage->var_m8;
            if (stack_storage->var_m28) {
                stack_storage->var_m8 = t56_28 + 1;
            }
        }
        v73 = (int32_t)stack_storage->var_m8;
        __asm { fwait };
        v74 = v73;
    } __except ((int32_t)stack_storage->var_m8) {
        t56_32 = (int32_t)stack_storage->var_m8;
        if (t56_32 != 2) {
            v74 = t56_32;
        } else {
            stack_storage->var_m8 = 3;
            v74 = 3;
        }
    }
    if (v74 != 3) {
        *(int32_t *)&stack_storage->var_mEC[4] = v74;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test8...";
    sub_403CA0((int32_t)(uintptr_t)("    test8..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)&stack_storage->var_mEC[4] = 0xC0000005;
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
        *(int32_t *)&stack_storage->var_mEC[4] = v84;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test9...";
    sub_403CA0((int32_t)(uintptr_t)("    test9..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
        *(uint32_t *)&stack_storage->var_mEC = 0;
        stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_m8;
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
        *(int32_t *)&stack_storage->var_mEC[4] = v95;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test10...";
    sub_403CA0((int32_t)(uintptr_t)("    test10..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)&stack_storage->var_m8;
        *(uint32_t *)&stack_storage->var_mEC = 0xC0000005;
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
        *(int32_t *)&stack_storage->var_mEC[4] = v105;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test11...";
    sub_403CA0((int32_t)(uintptr_t)("    test11..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)&stack_storage->var_m8;
        *(uint32_t *)&stack_storage->var_mEC = 0;
        stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_m8;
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
        *(int32_t *)&stack_storage->var_mEC[4] = v116;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test12...";
    sub_403CA0((int32_t)(uintptr_t)("    test12..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)&stack_storage->var_mEC[4] = 0xC0000005;
        sub_4013E0(0xC0000005);
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        __asm { fwait };
        __try {
            *(uint32_t *)&stack_storage->var_mEC[4] = 0;
            sub_4013E0(0);
            __asm { fwait };
        } __except (GetExceptionCode() == 0) {
            t56_77 = (int32_t)stack_storage->var_m8;
            if (t56_77 != 1) {
                *(int32_t *)&stack_storage->var_mEC[4] = t56_77;
                *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
            } else {
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded...";
                sub_403CA0((int32_t)(uintptr_t)("succeeded..."));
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
        *(int32_t *)&stack_storage->var_mEC[4] = v130;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test13...";
    sub_403CA0((int32_t)(uintptr_t)("    test13..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
        *(uint32_t *)&stack_storage->var_mEC = 0;
        stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_m8;
        sub_401400((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8), (void*)(uintptr_t)(0), 0);
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        __asm { fwait };
        __try {
            *(uint32_t *)&stack_storage->var_mEC[4] = 0;
            sub_4013E0(0);
            __asm { fwait };
        } __except (GetExceptionCode() == 0) {
            t56_93 = (int32_t)stack_storage->var_m8;
            if (t56_93 != 1) {
                *(int32_t *)&stack_storage->var_mEC[4] = t56_93;
                *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
            } else {
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded...";
                sub_403CA0((int32_t)(uintptr_t)("succeeded..."));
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
        *(int32_t *)&stack_storage->var_mEC[4] = v146;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test14...";
    sub_403CA0((int32_t)(uintptr_t)("    test14..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)&stack_storage->var_mEC[4] = 0xC0000005;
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
            *(int32_t *)&stack_storage->var_mEC[4] = v156;
            *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
            sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
            break;
        }
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
        break;
L_401CD9:
        ;
        v156 = (int32_t)stack_storage->var_m8;
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test15...";
    sub_403CA0((int32_t)(uintptr_t)("    test15..."));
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
    t56_107 = (int32_t)stack_storage->var_m8;
    if (t56_107 != 3) {
        *(int32_t *)&stack_storage->var_mEC[4] = t56_107;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test16...";
    sub_403CA0((int32_t)(uintptr_t)("    test16..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            __asm { fwait };
            __try {
                stack_storage->var_m8 = 1;
                *(uint32_t *)&stack_storage->var_mEC[4] = 0xC0000095;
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
        *(int32_t *)&stack_storage->var_mEC[4] = v174;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test17...";
    sub_403CA0((int32_t)(uintptr_t)("    test17..."));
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
        *(int32_t *)&stack_storage->var_mEC[4] = v180;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test18...";
    sub_403CA0((int32_t)(uintptr_t)("    test18..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)&stack_storage->var_m8;
        *(uint32_t *)&stack_storage->var_mEC = 0xC0000005;
        sub_401240(0xC0000005, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401F02 */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v189 = (int32_t)stack_storage->var_m8;
    if (v189 != 4) {
        *(int32_t *)&stack_storage->var_mEC[4] = v189;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test19...";
    sub_403CA0((int32_t)(uintptr_t)("    test19..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)&stack_storage->var_m8;
        sub_401440((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401F67 */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v197 = (int32_t)stack_storage->var_m8;
    if (v197 != 5) {
        *(int32_t *)&stack_storage->var_mEC[4] = v197;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test20...";
    sub_403CA0((int32_t)(uintptr_t)("    test20..."));
    stack_storage->var_m8 = 0;
    *(uint32_t *)&stack_storage->var_mEC = 0xFFFFFFFF;
    stack_storage->var_mF0 = (uint32_t)(uintptr_t)sub_4063EA;
    if (__neverd_eh3_setjmp((int32_t *)&stack_storage->var_mD8, 2, sub_4063EA, 0xFFFFFFFF)) {
        v207 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v207;
        if (v207 != 2) {
            *(uint32_t *)&stack_storage->var_mEC[4] = v207;
            *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
            sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
        } else {
            *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
            sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
        }
    } else {
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        *(uint32_t *)&stack_storage->var_mEC[4] = 1;
        *(int32_t *)&stack_storage->var_mEC = (uintptr_t)&stack_storage->var_mD8;
        __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mD8, 1);
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test21...";
    sub_403CA0((int32_t)(uintptr_t)("    test21..."));
    stack_storage->var_m8 = 0;
    *(uint32_t *)&stack_storage->var_mEC = 0xFFFFFFFF;
    stack_storage->var_mF0 = (uint32_t)(uintptr_t)sub_4063EA;
    if (__neverd_eh3_setjmp((int32_t *)&stack_storage->var_mD8, 2, sub_4063EA, 0xFFFFFFFF)) {
        v217 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v217;
        if (v217 != 3) {
            *(uint32_t *)&stack_storage->var_mEC[4] = v217;
            *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
            sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
        } else {
            *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
            sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
        }
    } else {
        __asm { fwait };
        __try {
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x403BA9 */
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            *(uint32_t *)&stack_storage->var_mEC[4] = 1;
            *(int32_t *)&stack_storage->var_mEC = (uintptr_t)&stack_storage->var_mD8;
            __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mD8, 1);
        }
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test22...";
    sub_403CA0((int32_t)(uintptr_t)("    test22..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)&stack_storage->var_mEC[4] = 0x1D;
        *(uint32_t *)&stack_storage->var_mEC = (uint32_t)(uintptr_t)sub_4063EA;
        stack_storage->var_mF0 = 2;
        stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_mD8;
        __neverd_eh3_setjmp((int32_t *)&stack_storage->var_mD8, 2, sub_4063EA, 0x1D);
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x40208F */
        v228 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v228;
        if (v228 == 2) {
            stack_storage->var_m8 = 3;
            *(uint32_t *)&stack_storage->var_mEC[4] = 1;
            *(int32_t *)&stack_storage->var_mEC = (uintptr_t)&stack_storage->var_mD8;
            __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mD8, 1);
        }
    }
    v230 = (int32_t)stack_storage->var_m8;
    if (v230 != 5) {
        *(int32_t *)&stack_storage->var_mEC[4] = v230;
        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test23...";
    sub_403CA0((int32_t)(uintptr_t)("    test23..."));
    stack_storage->var_m8 = 0;
    *(uint32_t *)&stack_storage->var_mEC = 0xFFFFFFFF;
    stack_storage->var_mF0 = (uint32_t)(uintptr_t)sub_4063EA;
    if (__neverd_eh3_setjmp((int32_t *)&stack_storage->var_mD8, 2, sub_4063EA, 0xFFFFFFFF)) {
        while (1) {
            v250 = stack_storage->var_m8 + 1;
            stack_storage->var_m8 = v250;
            v249 = v250;
            while (1) {
                if (v249 != 3) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v249;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test24...";
                sub_403CA0((int32_t)(uintptr_t)("    test24..."));
                stack_storage->var_m8 = 0;
                *(uint32_t *)&stack_storage->var_mEC = 0xFFFFFFFF;
                stack_storage->var_mF0 = (uint32_t)(uintptr_t)sub_4063EA;
                v261 = __neverd_eh3_setjmp((int32_t *)&stack_storage->var_mD8, 2, sub_4063EA, 0xFFFFFFFF);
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
                                    *(int32_t *)&stack_storage->var_mEC[4] = v261;
                                    *(int32_t *)&stack_storage->var_mEC = v261;
                                    stack_storage->var_mF0 = v261;
                                    stack_storage->var_mF4 = 0xC0000095;
                                    RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                                    __asm { fwait };
                                } __finally {
                                    /* finally handler @ 0x4021A3 */
                                    stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                }
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x403C0C */
                                stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                *(uint32_t *)&stack_storage->var_mEC[4] = 1;
                                *(int32_t *)&stack_storage->var_mEC = (uintptr_t)&stack_storage->var_mD8;
                                __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mD8, 1);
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
                    *(int32_t *)&stack_storage->var_mEC[4] = v273;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test25...";
                sub_403CA0((int32_t)(uintptr_t)("    test25..."));
                stack_storage->var_m8 = 0;
                *(uint32_t *)&stack_storage->var_mEC = 0xFFFFFFFF;
                stack_storage->var_mF0 = (uint32_t)(uintptr_t)sub_4063EA;
                if (__neverd_eh3_setjmp((int32_t *)&stack_storage->var_mD8, 2, sub_4063EA, 0xFFFFFFFF)) {
                    v286 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v286;
                    v287 = v286;
L_402274:
                    ;
                    if (v287 != 7) {
                        *(int32_t *)&stack_storage->var_mEC[4] = v287;
                        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                        goto L_402296;
                    }
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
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
                            *(int32_t *)&stack_storage->var_mEC[4] = (uintptr_t)&stack_storage->var_m8;
                            *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)&stack_storage->var_mD8;
                            sub_4011B0((uintptr_t)&stack_storage->var_mD8, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
                            v293 = (uintptr_t)&stack_storage->var_mEC;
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
                                        sub_4011B0((uintptr_t)&stack_storage->var_mD8, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
                                        __asm { fwait };
                                    } __finally {
                                        /* finally handler @ 0x4022C8 */
                                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                    }
                                } __finally {
                                    /* finally handler @ 0x403C85 */
                                    stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                    *(uint32_t *)&stack_storage->var_mEC[4] = 1;
                                    *(int32_t *)&stack_storage->var_mEC = (uintptr_t)&stack_storage->var_mD8;
                                    __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mD8, 1);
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
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test26...";
                    sub_403CA0((int32_t)(uintptr_t)("    test26..."));
                    stack_storage->var_m8 = 0;
                    *(uint32_t *)&stack_storage->var_mEC = 0xFFFFFFFF;
                    stack_storage->var_mF0 = (uint32_t)(uintptr_t)sub_4063EA;
                    if (!__neverd_eh3_setjmp((int32_t *)&stack_storage->var_mD8, 2, sub_4063EA, 0xFFFFFFFF)) {
                        v293 = (uintptr_t)&stack_storage->var_mE4;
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
                    *(int32_t *)&stack_storage->var_mEC[4] = v307;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test27...";
                sub_403CA0((int32_t)(uintptr_t)("    test27..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)&stack_storage->var_m8;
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
                    *(int32_t *)&stack_storage->var_mEC[4] = v325;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test28...";
                sub_403CA0((int32_t)(uintptr_t)("    test28..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m8 = 1;
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)&stack_storage->var_m8;
                    *(uint32_t *)&stack_storage->var_mEC = 0x10000;
                    stack_storage->var_mF0 = 0x7FFF0000;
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
                    *(int32_t *)&stack_storage->var_mEC[4] = v336;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test29...";
                sub_403CA0((int32_t)(uintptr_t)("    test29..."));
                *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"skipped\n";
                sub_403CA0((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mF0 = (uintptr_t)"    test30...";
                sub_403CA0((int32_t)(uintptr_t)("    test30..."));
                stack_storage->var_m8 = 0;
                v344 = 0;
                v345 = 0;
                v346 = 0;
                v347 = 0;
                while (1) {
                    stack_storage->var_mC = v345;
                    if (v346 >= 10) {
                        if (v344 != 0xF) {
                            *(uint32_t *)&stack_storage->var_mEC[4] = v344;
                            *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                            sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                        } else {
                            *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                            sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                        }
                        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test31...";
                        sub_403CA0((int32_t)(uintptr_t)("    test31..."));
                        stack_storage->var_m8 = 0;
                        v361 = 0;
                        v362 = 0;
                        v363 = 0;
                        v364 = 0;
                        while (1) {
                            stack_storage->var_mC = v362;
                            if (v363 >= 10) {
                                if (v361 != 0x28) {
                                    *(uint32_t *)&stack_storage->var_mEC[4] = v361;
                                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                } else {
                                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                                }
                                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test32...";
                                sub_403CA0((int32_t)(uintptr_t)("    test32..."));
                                stack_storage->var_m8 = 0;
                                v374 = 0;
                                v375 = 0;
                                v376 = 0;
                                v377 = 0;
                                while (1) {
                                    stack_storage->var_mC = v375;
                                    if (v376 >= 10) {
                                        if (v374 != 0x1E) {
                                            *(uint32_t *)&stack_storage->var_mEC[4] = v374;
                                            *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                                            sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                        } else {
                                            *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                                            sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                                        }
                                        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test33...";
                                        sub_403CA0((int32_t)(uintptr_t)("    test33..."));
                                        stack_storage->var_m8 = 0;
                                        v396 = 0;
                                        v397 = 0;
                                        v398 = 0;
                                        v399 = 0;
                                        while (1) {
                                            stack_storage->var_mC = v397;
                                            if (v398 >= 10) {
                                                if (v396 != 0x69) {
                                                    *(uint32_t *)&stack_storage->var_mEC[4] = v396;
                                                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                                                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                                                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test34...";
                                                sub_403CA0((int32_t)(uintptr_t)("    test34..."));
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
                                                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402745;
                                                        #endif
                                                        __try {
                                                            if ((uint8_t)(v414 & 1) == 0) {
                                                                stack_storage->var_m8 = v411 + 1;
                                                            }
                                                            __asm { fwait };
                                                        } __finally {
                                                            /* finally handler @ 0x402739 */
                                                            t56_200 = stack_storage->var_m8;
                                                            t56_201 = stack_storage->var_mC;
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            __neverd_seh_restore(__neverd_seh_state, 1);
                                                            #else
                                                            goto L_402745;
                                                            #endif
                                                        }
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        }
                                                        #endif
L_402745:
                                                        ;
                                                        v419 = t56_201 + 1;
                                                        v411 = t56_200 + 2;
                                                        v412 = v419;
                                                        v413 = v419;
                                                        v414 = v419;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v411 != 0x19) {
                                                    *(uint32_t *)&stack_storage->var_mEC[4] = v411;
                                                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                                                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                                                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test35...";
                                                sub_403CA0((int32_t)(uintptr_t)("    test35..."));
                                                stack_storage->var_m8 = 0;
                                                v423 = 0;
                                                v424 = 0;
                                                v425 = 0;
                                                v426 = 0;
                                                while (1) {
                                                    stack_storage->var_mC = v424;
                                                    if (v425 < 10) {
                                                        __asm { fwait };
                                                        __try {
                                                            __asm { fwait };
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            {
                                                                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                                                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                                                int __neverd_seh_state[16];
                                                                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4027C3;
                                                            #endif
                                                            __try {
                                                                if ((uint8_t)(v426 & 1) == 0) {
                                                                    stack_storage->var_m8 = v423 + 1;
                                                                }
                                                                __asm { fwait };
                                                            } __finally {
                                                                /* finally handler @ 0x4027B2 */
                                                                t56_204 = stack_storage->var_mC;
                                                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                                                #if defined(__clang__) && defined(_MSC_VER)
                                                                __neverd_seh_restore(__neverd_seh_state, 1);
                                                                #else
                                                                goto L_4027C3;
                                                                #endif
                                                            }
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            }
                                                            #endif
L_4027C3:
                                                            __asm { fwait };
                                                            goto L_4027D0;
                                                        } __finally {
                                                            /* finally handler @ 0x4027D5 */
                                                            stack_storage->var_m8 = stack_storage->var_m8 + 5;
                                                        }
L_4027D0:
                                                        ;
                                                        v432 = t56_204 + 1;
                                                        v423 = (int32_t)stack_storage->var_m8;
                                                        v424 = v432;
                                                        v425 = v432;
                                                        v426 = v432;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v423 != 0x4B) {
                                                    *(uint32_t *)&stack_storage->var_mEC[4] = v423;
                                                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                                                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                                                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test36...";
                                                sub_403CA0((int32_t)(uintptr_t)("    test36..."));
                                                v436 = 0;
                                                v437 = 0;
                                                v438 = 0;
                                                v439 = 0;
                                                while (1) {
                                                    stack_storage->var_mC = v437;
                                                    stack_storage->var_m8 = v436;
                                                    if (v438 < 10) {
                                                        __asm { fwait };
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        {
                                                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                                            int __neverd_seh_state[16];
                                                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402881;
                                                        #endif
                                                        __try {
                                                            __asm { fwait };
                                                            __try {
                                                                if ((uint8_t)(v439 & 1) == 0) {
                                                                    stack_storage->var_m8 = v436 + 1;
                                                                }
                                                                __asm { fwait };
                                                            } __finally {
                                                                /* finally handler @ 0x402868 */
                                                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                                            }
                                                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                                                            __asm { fwait };
                                                        } __finally {
                                                            /* finally handler @ 0x402875 */
                                                            t56_211 = stack_storage->var_m8;
                                                            t56_212 = stack_storage->var_mC;
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            __neverd_seh_restore(__neverd_seh_state, 1);
                                                            #else
                                                            goto L_402881;
                                                            #endif
                                                        }
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        }
                                                        #endif
L_402881:
                                                        v446 = t56_212 + 1;
                                                        v436 = t56_211 + 5;
                                                        v437 = v446;
                                                        v438 = v446;
                                                        v439 = v446;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v436 != 0x73) {
                                                    *(uint32_t *)&stack_storage->var_mEC[4] = v436;
                                                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                                                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                                                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test37...";
                                                sub_403CA0((int32_t)(uintptr_t)("    test37..."));
                                                v450 = 0;
                                                v451 = 0;
                                                v452 = 0;
                                                v453 = 0;
                                                v454 = 0;
                                                while (1) {
                                                    stack_storage->var_mC = v452;
                                                    stack_storage->var_m8 = v450;
                                                    if (v453 < 10) {
                                                        __asm { fwait };
                                                        __try {
                                                            if (v454 & 1) {
                                                                __asm { fwait };
                                                                goto L_4028DD;
                                                            }
                                                            t56_215 = v451 + 1;
                                                            stack_storage->var_m8 = t56_215;
                                                            __asm { fwait };
                                                            v457 = t56_215;
                                                            v458 = v452;
                                                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                                                            v457 = stack_storage->var_m8 + 0x28;
                                                            v458 = (int32_t)stack_storage->var_mC;
                                                        }
                                                        v460 = v457 + 2;
                                                        v461 = v458 + 1;
                                                        v450 = v460;
                                                        v451 = v460;
                                                        v452 = v461;
                                                        v453 = v461;
                                                        v454 = v461;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                v462 = v450;
                                                goto L_4028E0;
                                            }
                                            __asm { fwait };
                                            __try {
                                                __asm { fwait };
                                                __try {
                                                    if ((uint8_t)(v399 & 1) == 0) {
                                                        __asm { fwait };
                                                        goto L_40268B;
                                                    }
                                                    stack_storage->var_m8 = v396 + 1;
                                                    __asm { fwait };
                                                } __finally {
                                                    /* finally handler @ 0x4026BF */
                                                    stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                                }
                                                stack_storage->var_m8 = stack_storage->var_m8 + 3;
                                                __asm { fwait };
                                            } __finally {
                                                /* finally handler @ 0x4026CC */
                                                stack_storage->var_m8 = stack_storage->var_m8 + 4;
                                            }
                                            v405 = stack_storage->var_m8 + 5;
                                            stack_storage->var_m8 = v405;
                                            v406 = v405;
L_4026BA:
                                            v407 = v397 + 1;
                                            v396 = v406;
                                            v397 = v407;
                                            v398 = v407;
                                            v399 = v407;
                                        }
                                    }
                                    __asm { fwait };
                                    __try {
                                        __asm { fwait };
                                        __try {
                                            if ((uint8_t)(v377 & 1) == 0) {
                                                __asm { fwait };
                                                goto L_4025C1;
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
L_40261F:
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
                                    goto L_402532;
                                }
                                stack_storage->var_m8 = v361 + 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x402553 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                            v368 = stack_storage->var_m8 + 3;
                            stack_storage->var_m8 = v368;
                            v369 = v368;
L_40254E:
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
                            goto L_40249F;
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
L_4024D1:
                    ;
                    v357 = v356 + 1;
                    v344 = v355;
                    v345 = v357;
                    v346 = v357;
                    v347 = v357;
                }
L_40249F:
                ;
                v355 = (int32_t)stack_storage->var_m8;
                v356 = v345;
                goto L_4024D1;
L_402532:
                ;
                v369 = (int32_t)stack_storage->var_m8;
                goto L_40254E;
L_4025C1:
                ;
                v390 = (int32_t)stack_storage->var_m8;
                v391 = v375;
                goto L_40261F;
L_40268B:
                ;
                v406 = (int32_t)stack_storage->var_m8;
                goto L_4026BA;
L_4028DD:
                ;
                v462 = (int32_t)stack_storage->var_m8;
L_4028E0:
                ;
                if (v462 != 3) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v462;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test38...";
                sub_403CA0((int32_t)(uintptr_t)("    test38..."));
                v466 = 0;
                v467 = 0;
                v468 = 0;
                v469 = 0;
                v470 = 0;
                while (1) {
                    stack_storage->var_mC = v468;
                    stack_storage->var_m8 = v466;
                    if (v469 < 10) {
                        __asm { fwait };
                        __try {
                            if (v470 & 1) {
                                __asm { fwait };
                                goto L_402971;
                            }
                            stack_storage->var_m8 = v467 + 1;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x4029A6 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 2;
                        }
                        v472 = stack_storage->var_m8;
                        v474 = stack_storage->var_mC + 1;
                        v466 = v472 + 3;
                        v467 = v472 + 3;
                        v468 = v474;
                        v469 = v474;
                        v470 = v474;
                        continue;
                    }
                    v475 = v466;
                    goto L_402974;
                }
L_402971:
                ;
                v475 = (int32_t)stack_storage->var_m8;
L_402974:
                ;
                if (v475 != 8) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v475;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test39...";
                sub_403CA0((int32_t)(uintptr_t)("    test39..."));
                v480 = 0;
                v481 = 0;
                v482 = 0;
                v483 = 0;
                while (1) {
                    stack_storage->var_mC = v481;
                    stack_storage->var_m8 = v480;
                    if (v482 < 10) {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                if (v483 & 1) {
                                    __asm { fwait };
                                    goto L_4029FB;
                                }
                                v486 = v480 + 1;
                                stack_storage->var_m8 = v486;
                                __asm { fwait };
                                v487 = v486;
                                v488 = v481;
                            } __except (EXCEPTION_EXECUTE_HANDLER) {
                                v490 = stack_storage->var_m8 + 10;
                                stack_storage->var_m8 = v490;
                                v487 = v490;
                                v488 = (int32_t)stack_storage->var_mC;
                            }
                            v491 = v487 + 2;
                            stack_storage->var_m8 = v491;
                            __asm { fwait };
                            v492 = v491;
                            v493 = v488;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            v492 = stack_storage->var_m8 + 0x14;
                            v493 = (int32_t)stack_storage->var_mC;
                        }
                        v495 = v493 + 1;
                        v480 = v492 + 3;
                        v481 = v495;
                        v482 = v495;
                        v483 = v495;
                        continue;
                    }
                    v496 = v480;
                    goto L_4029FE;
                }
L_4029FB:
                ;
                v496 = (int32_t)stack_storage->var_m8;
L_4029FE:
                ;
                if (v496 != 6) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v496;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test40...";
                sub_403CA0((int32_t)(uintptr_t)("    test40..."));
                v500 = 0;
                v501 = 0;
                v502 = 0;
                v503 = 0;
                v504 = 0;
                while (1) {
                    stack_storage->var_mC = v502;
                    stack_storage->var_m8 = v500;
                    if (v503 < 10) {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                if (v504 & 1) {
                                    __asm { fwait };
                                    goto L_402AC2;
                                }
                                stack_storage->var_m8 = v501 + 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x402B0A */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x402B17 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                        }
                        v508 = stack_storage->var_m8;
                        v510 = stack_storage->var_mC + 1;
                        v500 = v508 + 5;
                        v501 = v508 + 5;
                        v502 = v510;
                        v503 = v510;
                        v504 = v510;
                        continue;
                    }
                    v511 = v500;
                    goto L_402AC5;
                }
L_402AC2:
                ;
                v511 = (int32_t)stack_storage->var_m8;
L_402AC5:
                ;
                if (v511 != 0x15) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v511;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test41...";
                sub_403CA0((int32_t)(uintptr_t)("    test41..."));
                stack_storage->var_m8 = 0;
                stack_storage->var_mC = 0;
                __asm { fwait };
                #if defined(__clang__) && defined(_MSC_VER)
                {
                    extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                    extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                    int __neverd_seh_state[16];
                    if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402B66;
                #endif
                __try {
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402B5D */
                    v517 = stack_storage->var_m8 + 2;
                    stack_storage->var_m8 = v517;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_402B66;
                    #endif
                }
                #if defined(__clang__) && defined(_MSC_VER)
                }
                #endif
L_402B66:
                ;
                if (v517 != 2) {
                    *(uint32_t *)&stack_storage->var_mEC[4] = v517;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test42...";
                sub_403CA0((int32_t)(uintptr_t)("    test42..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    #if defined(__clang__) && defined(_MSC_VER)
                    {
                        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                        int __neverd_seh_state[16];
                        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402BDE;
                    #endif
                    __try {
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x402BD0 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 2;
                        #if defined(__clang__) && defined(_MSC_VER)
                        __neverd_seh_restore(__neverd_seh_state, 1);
                        #else
                        goto L_402BDE;
                        #endif
                    }
                    #if defined(__clang__) && defined(_MSC_VER)
                    }
                    #endif
L_402BDE:
                    __asm { fwait };
                    goto L_402BEB;
                } __finally {
                    /* finally handler @ 0x402C03 */
                    stack_storage->var_m8 = stack_storage->var_m8 + 5;
                }
L_402BEB:
                ;
                v523 = (int32_t)stack_storage->var_m8;
                if (v523 != 7) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v523;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test43...";
                sub_403CA0((int32_t)(uintptr_t)("    test43..."));
                stack_storage->var_m8 = 0;
                stack_storage->var_mC = 0;
                __asm { fwait };
                #if defined(__clang__) && defined(_MSC_VER)
                {
                    extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                    extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                    int __neverd_seh_state[16];
                    if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402C82;
                #endif
                __try {
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x402C6F */
                        stack_storage->var_m8 = stack_storage->var_m8 + 2;
                    }
                    stack_storage->var_m8 = stack_storage->var_m8 + 4;
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402C79 */
                    v532 = stack_storage->var_m8 + 5;
                    stack_storage->var_m8 = v532;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_402C82;
                    #endif
                }
                #if defined(__clang__) && defined(_MSC_VER)
                }
                #endif
L_402C82:
                ;
                if (v532 != 0xB) {
                    *(uint32_t *)&stack_storage->var_mEC[4] = v532;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test44...";
                sub_403CA0((int32_t)(uintptr_t)("    test44..."));
                stack_storage->var_m8 = 0;
                stack_storage->var_mC = 1;
                t56_249 = stack_storage->var_m10;
                if (t56_249) {
                    if (t56_249 != 1) {
                        v536 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            v538 = stack_storage->var_m8 + 0x2A;
                            stack_storage->var_m8 = v538;
                            v536 = v538;
                            goto L_402CFA;
                        }
                        v536 = (int32_t)stack_storage->var_m8;
                    }
L_402CFA:
                    ;
                    if (v536 == 0) {
                        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v540 = v536;
                        *(int32_t *)&stack_storage->var_mEC[4] = v540;
                        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v540 = 100;
                    *(int32_t *)&stack_storage->var_mEC[4] = v540;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test45...";
                sub_403CA0((int32_t)(uintptr_t)("    test45..."));
                stack_storage->var_m8 = 0;
                t56_253 = stack_storage->var_m10;
                if (t56_253) {
                    if (t56_253 != 1) {
                        v544 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            goto L_402D58;
                        } __finally {
                            /* finally handler @ 0x402D5D */
                            stack_storage->var_m8 = stack_storage->var_m8 + 2;
                        }
L_402D58:
                        ;
                        v544 = (int32_t)stack_storage->var_m8;
                    }
                    if (v544 == 2) {
                        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v547 = v544;
                        *(int32_t *)&stack_storage->var_mEC[4] = v547;
                        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v547 = 100;
                    *(int32_t *)&stack_storage->var_mEC[4] = v547;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test46...";
                sub_403CA0((int32_t)(uintptr_t)("    test46..."));
                stack_storage->var_m8 = 0;
                t56_256 = stack_storage->var_m10;
                if (t56_256) {
                    if (t56_256 != 1) {
                        v550 = 0;
                        goto L_402E10;
                    }
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            v552 = stack_storage->var_m8 + 10;
                            stack_storage->var_m8 = v552;
                            v553 = v552 + 2;
                            stack_storage->var_m8 = v553;
                            __asm { fwait };
                            v554 = v553;
                            goto L_402E03;
                        }
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v554 = stack_storage->var_m8 + 0x14;
                        v555 = v554 + 3;
                        stack_storage->var_m8 = v555;
                        v550 = v555;
                        goto L_402E10;
                    }
                    v550 = (int32_t)stack_storage->var_m8;
                    goto L_402E10;
                } else {
                    stack_storage->var_m8 = 100;
                    v557 = 100;
                    goto L_402E2B;
                }
L_402E03:
                ;
                v555 = v554 + 3;
                stack_storage->var_m8 = v555;
                v550 = v555;
L_402E10:
                ;
                if (v550 == 0) {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                } else {
                    v557 = v550;
L_402E2B:
                    ;
                    *(int32_t *)&stack_storage->var_mEC[4] = v557;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test47...";
                sub_403CA0((int32_t)(uintptr_t)("    test47..."));
                stack_storage->var_m8 = 0;
                t56_263 = stack_storage->var_m10;
                if (t56_263) {
                    if (t56_263 != 1) {
                        v561 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                __asm { fwait };
                                goto L_402E76;
                            } __finally {
                                /* finally handler @ 0x402E7B */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                        } __finally {
                            /* finally handler @ 0x402EB2 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                        }
L_402E76:
                        ;
                        v561 = (int32_t)stack_storage->var_m8;
                    }
                    if (v561 == 6) {
                        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v565 = v561;
                        *(int32_t *)&stack_storage->var_mEC[4] = v565;
                        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v565 = 100;
                    *(int32_t *)&stack_storage->var_mEC[4] = v565;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test48...";
                sub_403CA0((int32_t)(uintptr_t)("    test48..."));
                stack_storage->var_m8 = 0;
                t56_266 = stack_storage->var_m10;
                if (t56_266) {
                    if (t56_266 != 1) {
                        v568 = 0;
                    } else {
                        __asm { fwait };
                        #if defined(__clang__) && defined(_MSC_VER)
                        {
                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                            int __neverd_seh_state[16];
                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402F1B;
                        #endif
                        __try {
                            stack_storage->var_m8 = 1;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x402F0F */
                            v570 = stack_storage->var_m8 + 2;
                            stack_storage->var_m8 = v570;
                            v568 = v570;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_402F1B;
                            #endif
                        }
                        #if defined(__clang__) && defined(_MSC_VER)
                        }
                        #endif
                    }
L_402F1B:
                    ;
                    if (v568 == 3) {
                        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v572 = v568;
                        *(int32_t *)&stack_storage->var_mEC[4] = v572;
                        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v572 = 100;
                    *(int32_t *)&stack_storage->var_mEC[4] = v572;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test49...";
                sub_403CA0((int32_t)(uintptr_t)("    test49..."));
                stack_storage->var_m8 = 0;
                t56_271 = stack_storage->var_m10;
                if (t56_271) {
                    if (t56_271 != 1) {
                        v576 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            #if defined(__clang__) && defined(_MSC_VER)
                            {
                                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                int __neverd_seh_state[16];
                                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402F98;
                            #endif
                            __try {
                                stack_storage->var_m8 = 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x402F8A */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                #if defined(__clang__) && defined(_MSC_VER)
                                __neverd_seh_restore(__neverd_seh_state, 1);
                                #else
                                goto L_402F98;
                                #endif
                            }
                            #if defined(__clang__) && defined(_MSC_VER)
                            }
                            #endif
L_402F98:
                            __asm { fwait };
                            goto L_402FA5;
                        } __finally {
                            /* finally handler @ 0x402FAA */
                            stack_storage->var_m8 = stack_storage->var_m8 + 5;
                        }
L_402FA5:
                        ;
                        v576 = (int32_t)stack_storage->var_m8;
                    }
                    if (v576 == 8) {
                        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v580 = v576;
                        *(int32_t *)&stack_storage->var_mEC[4] = v580;
                        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v580 = 100;
                    *(int32_t *)&stack_storage->var_mEC[4] = v580;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test50...";
                sub_403CA0((int32_t)(uintptr_t)("    test50..."));
                stack_storage->var_m8 = 0;
                t56_277 = stack_storage->var_m10;
                if (t56_277) {
                    if (t56_277 != 1) {
                        v584 = 0;
                    } else {
                        __asm { fwait };
                        #if defined(__clang__) && defined(_MSC_VER)
                        {
                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                            int __neverd_seh_state[16];
                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403052;
                        #endif
                        __try {
                            __asm { fwait };
                            __try {
                                stack_storage->var_m8 = 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x40303C */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403046 */
                            v588 = stack_storage->var_m8 + 5;
                            stack_storage->var_m8 = v588;
                            v584 = v588;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_403052;
                            #endif
                        }
                        #if defined(__clang__) && defined(_MSC_VER)
                        }
                        #endif
                    }
L_403052:
                    ;
                    if (v584 == 0xC) {
                        *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v590 = v584;
                        *(int32_t *)&stack_storage->var_mEC[4] = v590;
                        *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v590 = 100;
                    *(int32_t *)&stack_storage->var_mEC[4] = v590;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test51...";
                sub_403CA0((int32_t)(uintptr_t)("    test51..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m2C = 1;
                    *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                    v595 = sub_401000(0);
                    stack_storage->var_m8 = (0 - (uint32_t)(v595 != 0) & 0x61) + 3;
                    __asm { fwait };
                    stack_storage->var_m2C = 0;
                } __finally {
                    /* finally handler @ 0x4030DF */
                    t56_287 = stack_storage->var_m8;
                    if (stack_storage->var_m2C == 0) {
                        stack_storage->var_m8 = t56_287 + 5;
                    }
                }
                v598 = (int32_t)stack_storage->var_m8;
                if (v598 != 8) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v598;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test52...";
                sub_403CA0((int32_t)(uintptr_t)("    test52..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m30 = 1;
                    stack_storage->var_mC = 0;
                    v602 = 0;
                    v603 = 0;
                    while (1) {
                        if (v602 < 10) {
                            *(uint32_t *)&stack_storage->var_mEC[4] = v602;
                            v604 = sub_401000(v602);
                            if (v604 == v602) {
                                stack_storage->var_m8 = v603 + 3;
                                __asm { fwait };
                                stack_storage->var_m30 = 0;
                                __leave;
                            }
                        } else {
                            __asm { fwait };
                            stack_storage->var_m30 = 0;
                            __leave;
                        }
                        v606 = v603 + 100;
                        stack_storage->var_m8 = v606;
                        v607 = v602 + 1;
                        stack_storage->var_mC = v607;
                        v602 = v607;
                        v603 = v606;
                    }
                } __finally {
                    /* finally handler @ 0x40317D */
                    t56_289 = stack_storage->var_m8;
                    if (stack_storage->var_m30 == 0) {
                        stack_storage->var_m8 = t56_289 + 5;
                    }
                }
                v609 = (int32_t)stack_storage->var_m8;
                if (v609 != 8) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v609;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test53...";
                sub_403CA0((int32_t)(uintptr_t)("    test53..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m34 = 1;
                    stack_storage->var_m8 = 100;
                    if (stack_storage->var_m10 == 1) {
                        stack_storage->var_m8 = 3;
                    }
                    __asm { fwait };
                    stack_storage->var_m34 = 0;
                } __finally {
                    /* finally handler @ 0x4031FC */
                    t56_291 = stack_storage->var_m8;
                    if (stack_storage->var_m34 == 0) {
                        stack_storage->var_m8 = t56_291 + 5;
                    }
                }
                v615 = (int32_t)stack_storage->var_m8;
                if (v615 != 8) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v615;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test54...";
                sub_403CA0((int32_t)(uintptr_t)("    test54..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m3C = 1;
                    __asm { fwait };
                    __try {
                        stack_storage->var_m38 = 1;
                        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                        v621 = sub_401000(0);
                        stack_storage->var_m8 = (0 - (uint32_t)(v621 != 0) & 0x61) + 3;
                        __asm { fwait };
                        stack_storage->var_m38 = 0;
                    } __finally {
                        /* finally handler @ 0x403288 */
                        t56_293 = stack_storage->var_m8;
                        if (stack_storage->var_m38 == 0) {
                            stack_storage->var_m8 = t56_293 + 5;
                        }
                    }
                    v623 = stack_storage->var_m8;
                    *(uint32_t *)&stack_storage->var_mEC[4] = v623;
                    v624 = sub_401000(v623);
                    if (v624 == v623) {
                        v626 = v623 + 3;
                    } else {
                        v626 = v623 + 100;
                    }
                    stack_storage->var_m8 = v626;
                    __asm { fwait };
                    stack_storage->var_m3C = 0;
                } __finally {
                    /* finally handler @ 0x4032C7 */
                    t56_295 = stack_storage->var_m8;
                    if (stack_storage->var_m3C == 0) {
                        stack_storage->var_m8 = t56_295 + 5;
                    }
                }
                v628 = (int32_t)stack_storage->var_m8;
                if (v628 != 0x10) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v628;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test55...";
                sub_403CA0((int32_t)(uintptr_t)("    test55..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m44 = 1;
                    __asm { fwait };
                    #if defined(__clang__) && defined(_MSC_VER)
                    {
                        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                        int __neverd_seh_state[16];
                        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40337B;
                    #endif
                    __try {
                        stack_storage->var_m40 = 1;
                        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                        v632 = sub_401000(0);
                        stack_storage->var_m8 = (0 - (uint32_t)(v632 != 0) & 0x61) + 3;
                        __asm { fwait };
                        stack_storage->var_m40 = 0;
                    } __finally {
                        /* finally handler @ 0x40336E */
                        if (stack_storage->var_m40 == 0) {
                            stack_storage->var_m8 = stack_storage->var_m8 + 5;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_40337B;
                            #endif
                        }
                    }
                    #if defined(__clang__) && defined(_MSC_VER)
                    }
                    #endif
                    stack_storage->var_m8 = stack_storage->var_m8 + 100;
                    while (1) {
                        __asm { fwait };
                        stack_storage->var_m44 = 0;
                        __leave;
L_40337B:
                        __asm { fwait };
                    }
                } __finally {
                    /* finally handler @ 0x403386 */
                    t56_301 = stack_storage->var_m8;
                    if (stack_storage->var_m44 == 0) {
                        stack_storage->var_m8 = t56_301 + 5;
                    }
                }
                v637 = (int32_t)stack_storage->var_m8;
                if (v637 != 0xD) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v637;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test56...";
                sub_403CA0((int32_t)(uintptr_t)("    test56..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m8 = 1;
                    *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                    *(uint32_t *)&stack_storage->var_mEC = 0;
                    stack_storage->var_mF0 = 0;
                    stack_storage->var_mF4 = 0xC0000095;
                    RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                    __asm { fwait };
                } __except ((int32_t)stack_storage->var_m8) {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m48 = 1;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        __asm { fwait };
                        stack_storage->var_m48 = 0;
                    } __finally {
                        /* finally handler @ 0x40342E */
                        t56_307 = stack_storage->var_m8;
                        if (stack_storage->var_m48 == 0) {
                            stack_storage->var_m8 = t56_307 + 5;
                        }
                    }
                    v650 = (int32_t)stack_storage->var_m8;
                    goto L_403419;
                }
                v650 = (int32_t)stack_storage->var_m8;
L_403419:
                ;
                if (v650 != 9) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v650;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test57...";
                sub_403CA0((int32_t)(uintptr_t)("    test57..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m4C = 0;
                } __finally {
                    /* finally handler @ 0x40349E */
                    if (stack_storage->var_m4C == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m50 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m50 = 0;
                        } __finally {
                            /* finally handler @ 0x4034CD */
                            t56_312 = stack_storage->var_m8;
                            if (stack_storage->var_m50 == 0) {
                                stack_storage->var_m8 = t56_312 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v659 = (int32_t)stack_storage->var_m8;
                if (v659 != 9) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v659;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test58...";
                sub_403CA0((int32_t)(uintptr_t)("    test58..."));
                *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"skipped\n";
                sub_403CA0((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mF0 = (uintptr_t)"    test59...";
                sub_403CA0((int32_t)(uintptr_t)("    test59..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m8 = 1;
                    *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                    *(uint32_t *)&stack_storage->var_mEC = 0;
                    stack_storage->var_mF0 = 0;
                    stack_storage->var_mF4 = 0xC0000095;
                    RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                    __asm { fwait };
                } __except ((int32_t)stack_storage->var_m8) {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                        *(uint32_t *)&stack_storage->var_mEC = 0;
                        stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                        __asm { fwait };
                    } __except (stack_storage->var_m8 - 3) {
                        v680 = stack_storage->var_m8 + 5;
                        stack_storage->var_m8 = v680;
                        v681 = v680;
                        goto L_40358E;
                    }
                    v681 = (int32_t)stack_storage->var_m8;
L_40358E:
                    ;
                    v682 = v681;
                    goto L_403595;
                }
                v682 = (int32_t)stack_storage->var_m8;
L_403595:
                ;
                if (v682 != 9) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v682;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test60...";
                sub_403CA0((int32_t)(uintptr_t)("    test60..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                    }
                    *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                    *(uint32_t *)&stack_storage->var_mEC = 0;
                    stack_storage->var_mF0 = 0;
                    stack_storage->var_mF4 = 0xC0000095;
                    RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v694 = stack_storage->var_m8 + 3;
                    stack_storage->var_m8 = v694;
                    v695 = v694;
                    goto L_403628;
                }
                v695 = (int32_t)stack_storage->var_m8;
L_403628:
                ;
                if (v695 != 3) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v695;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test61...";
                sub_403CA0((int32_t)(uintptr_t)("    test61..."));
                *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"skipped\n";
                sub_403CA0((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mF0 = (uintptr_t)"    test62...";
                sub_403CA0((int32_t)(uintptr_t)("    test62..."));
                stack_storage->var_mF4 = 0;
                stack_storage->var_mF8 = 0;
                stack_storage->var_mFC = (uintptr_t)&stack_storage->var_m1C;
                t56_327 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[188]);
                _controlfp_s((uint32_t *)&stack_storage->var_m1C, 0, 0);
                stack_storage->var_m100 = 0x8001F;
                t56_328 = stack_storage->var_m1C;
                stack_storage->var_m104 = t56_328 & 0xFFFFFFFB;
                stack_storage->var_m108 = (uintptr_t)&stack_storage->var_m1C;
                ((uint32_t (*)())(uintptr_t)(t56_327))((uintptr_t)&stack_storage->var_m1C, t56_328 & 0xFFFFFFFB, 0x8001F);
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    t192 = 0x7E444ECD0D33972B;
                    *(int64_t *)&stack_storage->var_mEC = t192;
                    v714 = __builtin_bit_cast(unsigned _BitInt(80), (long double)(sub_401010((int32_t)t192, (int32_t)((uint64_t)t192 >> 32))));
                    stack_storage->var_m98 = __builtin_bit_cast(uint64_t, (double)(neverd_x87_narrow64(__builtin_bit_cast(long double, (unsigned _BitInt(80))(v714)))));
                    __asm { fwait };
                    __try {
                        t192_2 = 0x3FF0000000000000;
                        *(int64_t *)&stack_storage->var_mEC = t192_2;
                        v715 = __builtin_bit_cast(unsigned _BitInt(80), (long double)(sub_401010((int32_t)t192_2, (int32_t)((uint64_t)t192_2 >> 32))));
                        stack_storage->var_m98 = __builtin_bit_cast(uint64_t, (double)(neverd_x87_narrow64(__builtin_bit_cast(long double, (unsigned _BitInt(80))(v715)))));
                        __asm { fwait };
                        v716 = 0;
                        v717 = t56_327;
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v719 = stack_storage->var_m8 + 3;
                        stack_storage->var_m8 = v719;
                        t56_332 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[188]);
                        v716 = v719;
                        v717 = t56_332;
                    }
                    __asm { fwait };
                    v720 = v716;
                    v721 = v717;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v723 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v723;
                    t56_335 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[188]);
                    v720 = v723;
                    v721 = t56_335;
                }
                if (v720 != 1) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v720;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = 0x8001F;
                t56_336 = stack_storage->var_m1C;
                *(int32_t *)&stack_storage->var_mEC = t56_336;
                stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_m1C;
                ((uint32_t (*)())(uintptr_t)(v721))((uintptr_t)&stack_storage->var_m1C, t56_336, 0x8001F);
                stack_storage->var_mF4 = (uintptr_t)"    test63...";
                sub_403CA0((int32_t)(uintptr_t)("    test63..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40379E */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                        *(uint32_t *)&stack_storage->var_mEC = 0;
                        stack_storage->var_mF0 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v739 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v739;
                    v740 = v739;
                    goto L_4037D2;
                }
                v740 = (int32_t)stack_storage->var_m8;
L_4037D2:
                ;
                if (v740 != 10) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v740;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test64...";
                sub_403CA0((int32_t)(uintptr_t)("    test64..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                        *(uint32_t *)&stack_storage->var_mEC = 0;
                        stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40384A */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                        *(uint32_t *)&stack_storage->var_mEC = 0;
                        stack_storage->var_mF0 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v759 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v759;
                    v760 = v759;
                    goto L_403879;
                }
                v760 = (int32_t)stack_storage->var_m8;
L_403879:
                ;
                if (v760 != 10) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v760;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test65...";
                sub_403CA0((int32_t)(uintptr_t)("    test65..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t220 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4038DE */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t56_348 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_349 = stack_storage->var_m18;
                        t56_350 = *(uint32_t *)((uint32_t)t56_349);
                        *(int32_t *)((uint32_t)t56_349) = t56_350 + t56_348;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v767 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v768 = v767;
                    v769 = t220;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v771 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v771;
                    v768 = v771;
                    v769 = stack_storage->var_m18;
                }
                if (v768 != 10) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v768;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test66...";
                sub_403CA0((int32_t)(uintptr_t)("    test66..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t56_356 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_357 = *(uint32_t *)((uint32_t)v769);
                        *(int32_t *)((uint32_t)v769) = t56_357 + t56_356;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40398B */
                        t56_359 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t56_362 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_363 = *(uint32_t *)((uint32_t)t56_359);
                        *(int32_t *)((uint32_t)t56_359) = t56_363 + t56_362;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v778 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v779 = v778;
                    v780 = v769;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v782 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v782;
                    v779 = v782;
                    v780 = stack_storage->var_m18;
                }
                if (v779 != 10) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v779;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test67...";
                sub_403CA0((int32_t)(uintptr_t)("    test67..."));
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t56_369 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_370 = *(uint32_t *)((uint32_t)v780);
                        *(int32_t *)((uint32_t)v780) = t56_370 + t56_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A24 */
                        t56_372 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A4D */
                            t56_377 = stack_storage->var_m8;
                            if (t56_377) {
                                stack_storage->var_m8 = t56_377 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t56_374 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_375 = *(uint32_t *)((uint32_t)t56_372);
                        *(int32_t *)((uint32_t)t56_372) = t56_375 + t56_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v792 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v792;
                    v793 = v792;
                    goto L_403A73;
                }
                v793 = (int32_t)stack_storage->var_m8;
L_403A73:
                ;
                if (v793 != 2) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v793;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"    test68...";
                sub_403CA0((int32_t)(uintptr_t)("    test68..."));
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                        *(uint32_t *)&stack_storage->var_mEC = 0;
                        stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403ADD */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B0D */
                            t56_381 = stack_storage->var_m8;
                            if (t56_381) {
                                stack_storage->var_m8 = t56_381 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                        *(uint32_t *)&stack_storage->var_mEC = 0;
                        stack_storage->var_mF0 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v813 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v813;
                    v814 = v813;
                    goto L_403B30;
                }
                v814 = (int32_t)stack_storage->var_m8;
L_403B30:
                ;
                if (v814 != 2) {
                    *(int32_t *)&stack_storage->var_mEC[4] = v814;
                    *(uint32_t *)&stack_storage->var_mEC = (uintptr_t)"failed, count = %d\n";
                    sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"succeeded\n";
                    sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                sub_404680();
                sub_404B10();
                *(uint32_t *)&stack_storage->var_mEC[4] = (uintptr_t)"End of exception test\n";
                sub_403CA0((int32_t)(uintptr_t)("End of exception test\n"));
                return 0;
L_403BCD:
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                        *(uint32_t *)&stack_storage->var_mEC = 0;
                        stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403BFE */
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)&stack_storage->var_mEC[4] = 1;
                        *(int32_t *)&stack_storage->var_mEC = (uintptr_t)&stack_storage->var_mD8;
                        __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mD8, 1);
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
    goto L_403BCD;
}

/* neverd.entry: 0x403CA0 */
int32_t sub_403CA0(int32_t arg0) {if (!arg0) ExitProcess(49); int n = printf("%s",(const char*)arg0); fflush(0); return n;}

/* neverd.entry: 0x403CC0 */
int32_t sub_403CC0(void) {
    sub_403CA0((int32_t)(uintptr_t)("filter entered..."));
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403CE0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403CE0, 0x403D89)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x408278, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x403CF6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x403D4E, handler=0x403D61
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x403D35
 * registration.state_store[0]: store=0x403D06, end=0x403D0D, level=0, width=4
 * registration.state_store[1]: store=0x403D0D, end=0x403D14, level=1, width=4
 * registration.state_store[2]: store=0x403D20, end=0x403D27, level=0, width=4
 * registration.state_store[3]: store=0x403D71, end=0x403D78, level=-1, width=4
 */
void sub_403CE0(void* arg0, void* arg1) {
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
            /* finally handler @ 0x403D35 */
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
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 1) ? (sub_403CC0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 2) {
            t17_16 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_16 + 1;
        }
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403D90 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403D90, 0x403E33)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x408290, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x403DA6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x403E02, handler=0x403E13
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x403DE5
 * registration.state_store[0]: store=0x403DB6, end=0x403DBD, level=0, width=4
 * registration.state_store[1]: store=0x403DBD, end=0x403DC4, level=1, width=4
 * registration.state_store[2]: store=0x403DD0, end=0x403DD7, level=0, width=4
 * registration.state_store[3]: store=0x403E1B, end=0x403E22, level=-1, width=4
 */
void sub_403D90(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403E18;
        #endif
        __try {
            var_m20 = 1;
            t17_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_2 + 1;
            var_m20 = 0;
        } __finally {
            /* finally handler @ 0x403DE5 */
            if (var_m20) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 2) {
                    sub_403CC0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_403E18;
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
L_403E18:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403E40 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403E40, 0x403F3D)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x4082A8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x403E56, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x403F09, handler=0x403F1D
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x403EEF
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x403EB6
 * registration.state_store[0]: store=0x403E66, end=0x403E6D, level=0, width=4
 * registration.state_store[1]: store=0x403E6D, end=0x403E74, level=1, width=4
 * registration.state_store[2]: store=0x403E7B, end=0x403E82, level=2, width=4
 * registration.state_store[3]: store=0x403E8E, end=0x403E95, level=1, width=4
 * registration.state_store[4]: store=0x403EA1, end=0x403EA8, level=0, width=4
 * registration.state_store[5]: store=0x403F25, end=0x403F2C, level=-1, width=4
 */
void sub_403E40(void* arg0, void* arg1) {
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
                /* finally handler @ 0x403EB6 */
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
            /* finally handler @ 0x403EEF */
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
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 3), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 3) ? (sub_403CC0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t21_23 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_23 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403F40 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403F40, 0x40403F)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x4082D0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x403F56, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x40400E, handler=0x40401F
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x403FEF
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x403FB6
 * registration.state_store[0]: store=0x403F66, end=0x403F6D, level=0, width=4
 * registration.state_store[1]: store=0x403F6D, end=0x403F74, level=1, width=4
 * registration.state_store[2]: store=0x403F7B, end=0x403F82, level=2, width=4
 * registration.state_store[3]: store=0x403F8E, end=0x403F95, level=1, width=4
 * registration.state_store[4]: store=0x403FA1, end=0x403FA8, level=0, width=4
 * registration.state_store[5]: store=0x404027, end=0x40402E, level=-1, width=4
 */
void sub_403F40(void* arg0, void* arg1) {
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
                /* finally handler @ 0x403FB6 */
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
            /* finally handler @ 0x403FEF */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_cleaned) {
                __neverd_seh_cleaned = 1;
            #endif
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 8) {
                    t21_16 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_16 + 4;
                    sub_403CC0();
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
/* neverd.entry: 0x404040 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404040, 0x40411E)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x4082F8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404056, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x4040E9, handler=0x4040FE
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4040CE
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x4040B6
 * registration.state_store[0]: store=0x404066, end=0x40406D, level=0, width=4
 * registration.state_store[1]: store=0x40406D, end=0x404074, level=1, width=4
 * registration.state_store[2]: store=0x40407B, end=0x404082, level=2, width=4
 * registration.state_store[3]: store=0x40408E, end=0x404095, level=1, width=4
 * registration.state_store[4]: store=0x4040A1, end=0x4040A8, level=0, width=4
 * registration.state_store[5]: store=0x404106, end=0x40410D, level=-1, width=4
 */
void sub_404040(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404103;
        #endif
        __try {
            var_m24 = 1;
            __try {
                var_m20 = 1;
                t18_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_2 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x4040B6 */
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
            /* finally handler @ 0x4040CE */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 10) {
                    t18_13 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_13 + 5;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404103;
                    #endif
                }
                t18_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_14 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 5), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 5) ? (sub_403CC0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t18_19 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_19 + 1;
    }
L_404103:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404120 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404120, 0x4041FF)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x408320, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404136, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x4041CE, handler=0x4041DF
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4041AE
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404196
 * registration.state_store[0]: store=0x404146, end=0x40414D, level=0, width=4
 * registration.state_store[1]: store=0x40414D, end=0x404154, level=1, width=4
 * registration.state_store[2]: store=0x40415B, end=0x404162, level=2, width=4
 * registration.state_store[3]: store=0x40416E, end=0x404175, level=1, width=4
 * registration.state_store[4]: store=0x404181, end=0x404188, level=0, width=4
 * registration.state_store[5]: store=0x4041E7, end=0x4041EE, level=-1, width=4
 */
void sub_404120(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4041E4;
        #endif
        __try {
            var_m24 = 1;
            __try {
                var_m20 = 1;
                t18_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_2 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x404196 */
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
            /* finally handler @ 0x4041AE */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0xC) {
                    t18_13 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_13 + 6;
                    sub_403CC0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_4041E4;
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
L_4041E4:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404200 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404200, 0x404314)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x408348, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404216, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x4042DF, handler=0x4042F4
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4042C4
 * registration.scope[2]: except, enclosing=1, filter=0x40428C, handler=0x40429D
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x404271
 * registration.state_store[0]: store=0x404226, end=0x40422D, level=0, width=4
 * registration.state_store[1]: store=0x40422D, end=0x404234, level=1, width=4
 * registration.state_store[2]: store=0x40423B, end=0x404242, level=2, width=4
 * registration.state_store[3]: store=0x404242, end=0x404249, level=3, width=4
 * registration.state_store[4]: store=0x404255, end=0x40425C, level=2, width=4
 * registration.state_store[5]: store=0x404268, end=0x40426F, level=1, width=4
 * registration.state_store[6]: store=0x4042A5, end=0x4042AC, level=1, width=4
 * registration.state_store[7]: store=0x4042AF, end=0x4042B6, level=0, width=4
 * registration.state_store[8]: store=0x4042FC, end=0x404303, level=-1, width=4
 */
void sub_404200(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4042F9;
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
                    /* finally handler @ 0x404271 */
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
            /* finally handler @ 0x4042C4 */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) {
                    t18_22 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_22 + 7;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_4042F9;
                    #endif
                }
                t18_23 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_23 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 7), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) ? (sub_403CC0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t18_28 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_28 + 1;
    }
L_4042F9:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404320 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404320, 0x404435)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x408378, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404336, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404404, handler=0x404415
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4043E4
 * registration.scope[2]: except, enclosing=1, filter=0x4043AC, handler=0x4043BD
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x404391
 * registration.state_store[0]: store=0x404346, end=0x40434D, level=0, width=4
 * registration.state_store[1]: store=0x40434D, end=0x404354, level=1, width=4
 * registration.state_store[2]: store=0x40435B, end=0x404362, level=2, width=4
 * registration.state_store[3]: store=0x404362, end=0x404369, level=3, width=4
 * registration.state_store[4]: store=0x404375, end=0x40437C, level=2, width=4
 * registration.state_store[5]: store=0x404388, end=0x40438F, level=1, width=4
 * registration.state_store[6]: store=0x4043C5, end=0x4043CC, level=1, width=4
 * registration.state_store[7]: store=0x4043CF, end=0x4043D6, level=0, width=4
 * registration.state_store[8]: store=0x40441D, end=0x404424, level=-1, width=4
 */
void sub_404320(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40441A;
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
                    /* finally handler @ 0x404391 */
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
            /* finally handler @ 0x4043E4 */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x20) {
                    t18_22 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_22 + 8;
                    sub_403CC0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_40441A;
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
L_40441A:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404440 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404440, 0x404553)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x4083A8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404456, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404522, handler=0x404533
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404507
 * registration.scope[2]: except, enclosing=1, filter=0x4044CC, handler=0x4044E0
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x4044B1
 * registration.state_store[0]: store=0x404466, end=0x40446D, level=0, width=4
 * registration.state_store[1]: store=0x40446D, end=0x404474, level=1, width=4
 * registration.state_store[2]: store=0x40447B, end=0x404482, level=2, width=4
 * registration.state_store[3]: store=0x404482, end=0x404489, level=3, width=4
 * registration.state_store[4]: store=0x404495, end=0x40449C, level=2, width=4
 * registration.state_store[5]: store=0x4044A8, end=0x4044AF, level=1, width=4
 * registration.state_store[6]: store=0x4044E8, end=0x4044EF, level=1, width=4
 * registration.state_store[7]: store=0x4044F2, end=0x4044F9, level=0, width=4
 * registration.state_store[8]: store=0x40453B, end=0x404542, level=-1, width=4
 */
void sub_404440(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404538;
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
                    /* finally handler @ 0x4044B1 */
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
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 9), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 9) ? (sub_403CC0()) : (EXCEPTION_CONTINUE_SEARCH)) {
                t18_15 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_15 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x404507 */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x24) {
                    t18_21 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_21 + 9;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404538;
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
L_404538:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404560 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404560, 0x404675)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x4083D8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404576, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404644, handler=0x404655
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404629
 * registration.scope[2]: except, enclosing=1, filter=0x4045F1, handler=0x404602
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x4045D1
 * registration.state_store[0]: store=0x404586, end=0x40458D, level=0, width=4
 * registration.state_store[1]: store=0x40458D, end=0x404594, level=1, width=4
 * registration.state_store[2]: store=0x40459B, end=0x4045A2, level=2, width=4
 * registration.state_store[3]: store=0x4045A2, end=0x4045A9, level=3, width=4
 * registration.state_store[4]: store=0x4045B5, end=0x4045BC, level=2, width=4
 * registration.state_store[5]: store=0x4045C8, end=0x4045CF, level=1, width=4
 * registration.state_store[6]: store=0x40460A, end=0x404611, level=1, width=4
 * registration.state_store[7]: store=0x404614, end=0x40461B, level=0, width=4
 * registration.state_store[8]: store=0x40465D, end=0x404664, level=-1, width=4
 */
void sub_404560(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40465A;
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
                    /* finally handler @ 0x4045D1 */
                    if (var_m20) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 10) {
                            t18_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_7 + 10;
                            sub_403CC0();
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
            /* finally handler @ 0x404629 */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x28) {
                    t18_22 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_22 + 10;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_40465A;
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
L_40465A:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404680 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404680, 0x404B08)
 * highir.structured_regions=10, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x408408, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404696, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x4046D1, handler=0x4046D7
 * registration.scope[1]: except, enclosing=-1, filter=0x40473E, handler=0x404744
 * registration.scope[2]: except, enclosing=-1, filter=0x4047AB, handler=0x4047B1
 * registration.scope[3]: except, enclosing=-1, filter=0x404818, handler=0x40481E
 * registration.scope[4]: except, enclosing=-1, filter=0x404885, handler=0x40488B
 * registration.scope[5]: except, enclosing=-1, filter=0x4048F2, handler=0x4048F8
 * registration.scope[6]: except, enclosing=-1, filter=0x40495F, handler=0x404965
 * registration.scope[7]: except, enclosing=-1, filter=0x4049CC, handler=0x4049D2
 * registration.scope[8]: except, enclosing=-1, filter=0x404A39, handler=0x404A3F
 * registration.scope[9]: except, enclosing=-1, filter=0x404AA6, handler=0x404AAC
 * registration.state_store[0]: store=0x4046BA, end=0x4046C1, level=0, width=4
 * registration.state_store[1]: store=0x4046E7, end=0x4046EE, level=-1, width=4
 * registration.state_store[2]: store=0x404727, end=0x40472E, level=1, width=4
 * registration.state_store[3]: store=0x404754, end=0x40475B, level=-1, width=4
 * registration.state_store[4]: store=0x404794, end=0x40479B, level=2, width=4
 * registration.state_store[5]: store=0x4047C1, end=0x4047C8, level=-1, width=4
 * registration.state_store[6]: store=0x404801, end=0x404808, level=3, width=4
 * registration.state_store[7]: store=0x40482E, end=0x404835, level=-1, width=4
 * registration.state_store[8]: store=0x40486E, end=0x404875, level=4, width=4
 * registration.state_store[9]: store=0x40489B, end=0x4048A2, level=-1, width=4
 * registration.state_store[10]: store=0x4048DB, end=0x4048E2, level=5, width=4
 * registration.state_store[11]: store=0x404908, end=0x40490F, level=-1, width=4
 * registration.state_store[12]: store=0x404948, end=0x40494F, level=6, width=4
 * registration.state_store[13]: store=0x404975, end=0x40497C, level=-1, width=4
 * registration.state_store[14]: store=0x4049B5, end=0x4049BC, level=7, width=4
 * registration.state_store[15]: store=0x4049E2, end=0x4049E9, level=-1, width=4
 * registration.state_store[16]: store=0x404A22, end=0x404A29, level=8, width=4
 * registration.state_store[17]: store=0x404A4F, end=0x404A56, level=-1, width=4
 * registration.state_store[18]: store=0x404A8F, end=0x404A96, level=9, width=4
 * registration.state_store[19]: store=0x404ABC, end=0x404AC3, level=-1, width=4
 */
int32_t sub_404680(void) {
    _Alignas(16) struct frame_404680 {
        uint8_t gap0[16];
        uint8_t var_m30[4];
        uint8_t var_m2C[12];
        int32_t var_m20;
        uint8_t gap24[8];
        int32_t var_m14;
        uint8_t gap30[32];
    } stack_storage;
    sub_403CA0((int32_t)(uintptr_t)("    test69..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403CE0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 2) {
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CA0((int32_t)(uintptr_t)("    test70..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403D90((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 2) {
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CA0((int32_t)(uintptr_t)("    test71..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403E40((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 9) {
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CA0((int32_t)(uintptr_t)("    test72..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403F40((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0xC) {
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CA0((int32_t)(uintptr_t)("    test73..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404040((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0xF) {
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CA0((int32_t)(uintptr_t)("    test74..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404120((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x12) {
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CA0((int32_t)(uintptr_t)("    test75..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404200((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x23) {
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CA0((int32_t)(uintptr_t)("    test76..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404320((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x28) {
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CA0((int32_t)(uintptr_t)("    test77..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404440((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x2D) {
        sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403CA0((int32_t)(uintptr_t)("    test78..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404560((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403CA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x32) {
        return sub_403CA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    }
    return sub_403CA0((int32_t)(uintptr_t)("succeeded\n"));
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404B10 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404B10, 0x404D91)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x408628, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404B26, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404B6B, handler=0x404B7E
 * registration.state_store[0]: store=0x404B4A, end=0x404B51, level=0, width=4
 * registration.state_store[1]: store=0x404B5F, end=0x404B66, level=-1, width=4
 * registration.state_store[2]: store=0x404B88, end=0x404B8F, level=-1, width=4
 */
int32_t sub_404B10(void) {
    _Alignas(16) struct frame_404B10 {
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

    sub_403CA0((int32_t)(uintptr_t)("    test79..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404DA0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (sub_403CA0((int32_t)(uintptr_t)("filter 2...")), EXCEPTION_EXECUTE_HANDLER) {
        v7 = stack_storage.var_m20 + 1;
        stack_storage.var_m20 = v7;
        v8 = v7;
        goto L_404B8F;
    }
    v8 = (int32_t)stack_storage.var_m20;
L_404B8F:
    ;
    sub_403CA0((v8 != 3 ? (int32_t)"failed\n" : (int32_t)"passed\n"));
    sub_403CA0((int32_t)(uintptr_t)("    test80..."));
    v14 = sub_404E50();
    sub_403CA0((v14 ? (int32_t)"failed\n" : (int32_t)"passed\n"));
    sub_403CA0((int32_t)(uintptr_t)("    test81..."));
    stack_storage.var_m20 = 0;
    sub_404F20((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403CA0(((int32_t)stack_storage.var_m20 == 1 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403CA0((int32_t)(uintptr_t)("    test82..."));
    stack_storage.var_m20 = 1;
    sub_405610((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403CA0(((int32_t)stack_storage.var_m20 == 0 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403CA0((int32_t)(uintptr_t)("    test83..."));
    v31 = sub_404FA0();
    sub_403CA0((v31 ? (int32_t)"failed\n" : (int32_t)"passed\n"));
    sub_403CA0((int32_t)(uintptr_t)("    test84..."));
    stack_storage.var_m20 = 0;
    sub_405080((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403CA0(((int32_t)stack_storage.var_m20 == 2 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403CA0((int32_t)(uintptr_t)("    test85..."));
    stack_storage.var_m20 = 0;
    sub_405140((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403CA0(((int32_t)stack_storage.var_m20 == 7 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403CA0((int32_t)(uintptr_t)("    test86..."));
    stack_storage.var_m20 = 0;
    sub_4052B0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 4) {
        sub_403CA0((int32_t)(uintptr_t)("passed\n"));
    } else {
        sub_403CA0((int32_t)(uintptr_t)("failed %d\n"));
    }
    sub_403CA0((int32_t)(uintptr_t)("    test87..."));
    sub_403CA0((int32_t)(uintptr_t)("skipped\n"));
    sub_403CA0((int32_t)(uintptr_t)("    test88..."));
    stack_storage.var_m20 = 0;
    sub_4053C0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 6) {
        sub_403CA0((int32_t)(uintptr_t)("passed\n"));
    } else {
        sub_403CA0((int32_t)(uintptr_t)("failed %d\n"));
    }
    sub_403CA0((int32_t)(uintptr_t)("    test89..."));
    sub_403CA0((int32_t)(uintptr_t)("skipped\n"));
    sub_403CA0((int32_t)(uintptr_t)("    test90..."));
    stack_storage.var_m20 = 0;
    sub_405720((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20) {
        return sub_403CA0((int32_t)(uintptr_t)("failed %d\n"));
    }
    return sub_403CA0((int32_t)(uintptr_t)("passed\n"));
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404DA0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404DA0, 0x404E4D)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x408480, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404DB6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404E1D, handler=0x404E32
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404E0D
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404DFA
 * registration.state_store[0]: store=0x404DC6, end=0x404DCD, level=0, width=4
 * registration.state_store[1]: store=0x404DCD, end=0x404DD4, level=1, width=4
 * registration.state_store[2]: store=0x404DD4, end=0x404DDB, level=2, width=4
 * registration.state_store[3]: store=0x404DE0, end=0x404DE7, level=1, width=4
 * registration.state_store[4]: store=0x404DEC, end=0x404DF3, level=0, width=4
 * registration.state_store[5]: store=0x404E35, end=0x404E3C, level=-1, width=4
 */
void sub_404DA0(void* arg0, void* arg1) {
    uint32_t t17_2;
    uint32_t t17_4;

    __try {
        __try {
            __try {
                t17_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_2 + 1;
            } __finally {
                /* finally handler @ 0x404DFA */
                sub_403CA0((int32_t)(uintptr_t)("finally 1..."));
                t17_4 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_4 + 1;
            }
        } __finally {
            /* finally handler @ 0x404E0D */
            sub_403CA0((int32_t)(uintptr_t)("finally 2..."));
        }
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), sub_403CA0((int32_t)(uintptr_t)("filter 1...")), EXCEPTION_CONTINUE_SEARCH) {
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404E50 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404E50, 0x404F14)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x4084A8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404E66, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x404F09
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404EE0
 * registration.state_store[0]: store=0x404E7D, end=0x404E84, level=0, width=4
 * registration.state_store[1]: store=0x404E88, end=0x404E8F, level=1, width=4
 * registration.state_store[2]: store=0x404ED2, end=0x404ED9, level=0, width=4
 * registration.state_store[3]: store=0x404EEA, end=0x404EF1, level=-1, width=4
 */
int32_t sub_404E50(void) {
    int32_t t19_4;
    int32_t v2;

    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[264]) = 1;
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
                            goto L_404ECB;
                        }
                    } __finally {
                        /* finally handler @ 0x404EE0 */
                        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[264]) = 0;
                    }
                    v2 = 0;
                    continue;
                }
                __leave;
            }
L_404ECB:
            ;
            t19_4 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[264]);
            v2 = t19_4;
        }
    } __finally {
        /* finally handler @ 0x404F09 */
        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[264]) = 10;
    }
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404F20 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404F20, 0x404F98)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x4084C0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404F36, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x404F92
 * registration.scope[1]: except, enclosing=0, filter=0x404F65, handler=0x404F6B
 * registration.state_store[0]: store=0x404F4D, end=0x404F54, level=0, width=4
 * registration.state_store[1]: store=0x404F54, end=0x404F5B, level=1, width=4
 * registration.state_store[2]: store=0x404F6E, end=0x404F75, level=0, width=4
 * registration.state_store[3]: store=0x404F75, end=0x404F7C, level=-1, width=4
 */
void sub_404F20(void* arg0) {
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
        /* finally handler @ 0x404F92 */
        t15_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t15_5 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404FA0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404FA0, 0x405079)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x4084D8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404FB6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x40506E
 * registration.scope[1]: except, enclosing=0, filter=0x40503F, handler=0x405045
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x405035
 * registration.state_store[0]: store=0x404FD0, end=0x404FD7, level=0, width=4
 * registration.state_store[1]: store=0x404FDE, end=0x404FE5, level=2, width=4
 * registration.state_store[2]: store=0x405027, end=0x40502E, level=1, width=4
 * registration.state_store[3]: store=0x405048, end=0x40504F, level=0, width=4
 * registration.state_store[4]: store=0x40504F, end=0x405056, level=-1, width=4
 */
int32_t sub_404FA0(void) {
    int32_t t19_4;
    int32_t v1;

    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[264]) = 1;
    v1 = 1;
    __try {
        __try {
            while (1) {
                while (1) {
                    if (v1) {
                        while (1) {
                            __try {
                                if (v1 != 1) {
                                    goto L_40502E;
                                } else {
                                    goto L_405020;
                                }
                            } __finally {
                                /* finally handler @ 0x405035 */
                                *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[264]) = 0;
                            }
                        }
                    } else {
                        __leave;
                    }
L_405020:
                    ;
                    t19_4 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[264]);
                    v1 = t19_4;
                }
L_40502E:
                ;
                v1 = 0;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x40506E */
        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[264]) = 10;
    }
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405080 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405080, 0x405132)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x408500, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405096, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x405126
 * registration.scope[1]: except, enclosing=0, filter=0x4050C6, handler=0x4050CC
 * registration.scope[2]: finally, enclosing=0, filter=0x0, handler=0x4050F5
 * registration.state_store[0]: store=0x4050A8, end=0x4050AB, level=0, width=4
 * registration.state_store[1]: store=0x4050B2, end=0x4050B9, level=1, width=4
 * registration.state_store[2]: store=0x4050CF, end=0x4050D6, level=2, width=4
 * registration.state_store[3]: store=0x4050FB, end=0x405102, level=0, width=4
 * registration.state_store[4]: store=0x405102, end=0x405109, level=-1, width=4
 */
void sub_405080(void* arg0) {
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
                /* finally handler @ 0x4050F5 */
                t20_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_8 + 1;
            }
        }
        var_m20 = 0;
    } __finally {
        /* finally handler @ 0x405126 */
        if (var_m20) {
            t20_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_11 + 1;
        }
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405140 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405140, 0x4052B0)
 * highir.structured_regions=6, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x408528, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405156, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x4052AA
 * registration.scope[1]: except, enclosing=0, filter=0x405282, handler=0x405288
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x405268
 * registration.scope[3]: except, enclosing=2, filter=0x405242, handler=0x405248
 * registration.scope[4]: finally, enclosing=3, filter=0x0, handler=0x40522A
 * registration.scope[5]: except, enclosing=4, filter=0x4051D6, handler=0x4051DC
 * registration.state_store[0]: store=0x40517B, end=0x405182, level=2, width=4
 * registration.state_store[1]: store=0x40518D, end=0x405194, level=3, width=4
 * registration.state_store[2]: store=0x405194, end=0x40519B, level=4, width=4
 * registration.state_store[3]: store=0x4051C4, end=0x4051CB, level=5, width=4
 * registration.state_store[4]: store=0x4051CD, end=0x4051D4, level=4, width=4
 * registration.state_store[5]: store=0x4051DF, end=0x4051E6, level=4, width=4
 * registration.state_store[6]: store=0x40520D, end=0x405214, level=3, width=4
 * registration.state_store[7]: store=0x405219, end=0x405220, level=2, width=4
 * registration.state_store[8]: store=0x405250, end=0x405257, level=2, width=4
 * registration.state_store[9]: store=0x40525A, end=0x405261, level=1, width=4
 * registration.state_store[10]: store=0x405290, end=0x405297, level=0, width=4
 * registration.state_store[11]: store=0x405299, end=0x4052A0, level=-1, width=4
 */
int32_t sub_405140(void* arg0) {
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
    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[264]) = 1;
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
                                    if (*(int32_t *)(uintptr_t)(&g_409000_bytes.b[264]) == 1) {
                                        goto L_405203;
                                    }
                                } __finally {
                                    /* finally handler @ 0x40522A */
                                    t18_13 = var_m20;
                                    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[264]) = 0;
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
                            t18_11 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[264]);
                            v1 = t18_11;
                            v2 = v3;
                            continue;
                        }
                        v4 = v2;
                        __leave;
                    }
L_405203:
                    ;
                    t18_10 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[264]);
                    v1 = t18_10;
                    v2 = v3;
                }
            } __finally {
                /* finally handler @ 0x405268 */
                t18_21 = var_m20;
                *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[264]) = 10;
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
        /* finally handler @ 0x4052AA */
        t18_29 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_29 + 1;
    }
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4052B0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4052B0, 0x4053BE)
 * highir.structured_regions=7, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x408570, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4052C6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x4053B8
 * registration.scope[1]: except, enclosing=0, filter=0x405394, handler=0x40539A
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x40538E
 * registration.scope[3]: except, enclosing=2, filter=0x405366, handler=0x40536C
 * registration.scope[4]: finally, enclosing=3, filter=0x0, handler=0x405360
 * registration.scope[5]: except, enclosing=4, filter=0x40530F, handler=0x405315
 * registration.scope[6]: finally, enclosing=4, filter=0x0, handler=0x40533E
 * registration.state_store[0]: store=0x4052D8, end=0x4052DB, level=0, width=4
 * registration.state_store[1]: store=0x4052DB, end=0x4052E2, level=1, width=4
 * registration.state_store[2]: store=0x4052E2, end=0x4052E9, level=2, width=4
 * registration.state_store[3]: store=0x4052E9, end=0x4052F0, level=3, width=4
 * registration.state_store[4]: store=0x4052F0, end=0x4052F7, level=4, width=4
 * registration.state_store[5]: store=0x4052F7, end=0x4052FE, level=5, width=4
 * registration.state_store[6]: store=0x405303, end=0x40530A, level=4, width=4
 * registration.state_store[7]: store=0x405318, end=0x40531F, level=6, width=4
 * registration.state_store[8]: store=0x405344, end=0x40534B, level=4, width=4
 * registration.state_store[9]: store=0x40534B, end=0x405352, level=3, width=4
 * registration.state_store[10]: store=0x405357, end=0x40535E, level=2, width=4
 * registration.state_store[11]: store=0x40536F, end=0x405376, level=2, width=4
 * registration.state_store[12]: store=0x405379, end=0x405380, level=1, width=4
 * registration.state_store[13]: store=0x405385, end=0x40538C, level=0, width=4
 * registration.state_store[14]: store=0x40539D, end=0x4053A4, level=0, width=4
 * registration.state_store[15]: store=0x4053A7, end=0x4053AE, level=-1, width=4
 */
void sub_4052B0(void* arg0) {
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
                                goto L_40532A;
                            } __finally {
                                /* finally handler @ 0x40533E */
                                t17_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_7 + 1;
                            }
                        }
                    } __finally {
                        /* finally handler @ 0x405360 */
                        t17_9 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_9 + 1;
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                }
            } __finally {
                /* finally handler @ 0x40538E */
                t17_13 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_13 + 1;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x4053B8 */
        t17_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_17 + 1;
    }
    goto L_40532D;
L_40532A:
    ;
L_40532D:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4053C0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4053C0, 0x405513)
 * highir.structured_regions=8, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x4085C8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4053D6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x40550D
 * registration.scope[1]: except, enclosing=0, filter=0x4054E0, handler=0x4054E6
 * registration.scope[2]: except, enclosing=1, filter=0x4054CE, handler=0x4054D4
 * registration.scope[3]: except, enclosing=2, filter=0x4054BC, handler=0x4054C2
 * registration.scope[4]: except, enclosing=3, filter=0x4054A8, handler=0x4054B0
 * registration.scope[5]: except, enclosing=4, filter=0x405494, handler=0x40549C
 * registration.scope[6]: except, enclosing=5, filter=0x405473, handler=0x40547E
 * registration.scope[7]: except, enclosing=6, filter=0x405453, handler=0x405467
 * registration.state_store[0]: store=0x4053EE, end=0x4053F5, level=1, width=4
 * registration.state_store[1]: store=0x4053F5, end=0x4053FC, level=2, width=4
 * registration.state_store[2]: store=0x4053FC, end=0x405403, level=3, width=4
 * registration.state_store[3]: store=0x405403, end=0x40540A, level=4, width=4
 * registration.state_store[4]: store=0x40540A, end=0x405411, level=5, width=4
 * registration.state_store[5]: store=0x405411, end=0x405418, level=6, width=4
 * registration.state_store[6]: store=0x405418, end=0x40541F, level=7, width=4
 * registration.state_store[7]: store=0x405424, end=0x40542B, level=6, width=4
 * registration.state_store[8]: store=0x40542B, end=0x405432, level=5, width=4
 * registration.state_store[9]: store=0x405432, end=0x405439, level=4, width=4
 * registration.state_store[10]: store=0x405439, end=0x405440, level=3, width=4
 * registration.state_store[11]: store=0x405440, end=0x405447, level=2, width=4
 * registration.state_store[12]: store=0x405447, end=0x40544E, level=1, width=4
 * registration.state_store[13]: store=0x40546A, end=0x405471, level=6, width=4
 * registration.state_store[14]: store=0x40548B, end=0x405492, level=5, width=4
 * registration.state_store[15]: store=0x40549F, end=0x4054A6, level=4, width=4
 * registration.state_store[16]: store=0x4054B3, end=0x4054BA, level=3, width=4
 * registration.state_store[17]: store=0x4054C5, end=0x4054CC, level=2, width=4
 * registration.state_store[18]: store=0x4054D7, end=0x4054DE, level=1, width=4
 * registration.state_store[19]: store=0x4054E9, end=0x4054F0, level=0, width=4
 * registration.state_store[20]: store=0x4054F0, end=0x4054F7, level=-1, width=4
 */
void sub_4053C0(void* arg0) {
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
        /* finally handler @ 0x40550D */
        t16_24 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t16_24 + 1;
    }
    return;
}

/* neverd.entry: 0x405520 */
int32_t sub_405520(void* arg0, int32_t arg1);

/* neverd.entry: 0x405540 */
void sub_405540(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405550 */
/* neverd.exception: encoding=x86-cxx-funcinfo, status=complete, personality=__CxxFrameHandler3
 * code=[0x405550, 0x405610)
 * highir.structured_regions=0, fallback_regions=2
 * registration.handler=0x406565, scope_table=0x408660, frame_offset=-12, try_level_offset=-4, entry_level=-1, install=0x405561, remove=0x0
 * registration.state_store[0]: store=0x405575, end=0x40557C, level=0, width=4
 * registration.state_store[1]: store=0x4055AE, end=0x4055B5, level=-1, width=4
 * registration.state_store[2]: store=0x4055D5, end=0x4055D9, level=1, width=1
 * cxx.format=fh3, states=2, try_blocks=0, ip_states=0
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x406550
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x406558
 */
int32_t sub_405550(void);

/* neverd.entry: 0x4055F0 */
_Noreturn void sub_4055F0(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405610 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405610, 0x405740)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4063DE, scope_table=0x408638, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405626, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x4056D4, handler=0x4056DA
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x405650
 * registration.state_store[0]: store=0x40563D, end=0x405644, level=0, width=4
 * registration.state_store[1]: store=0x405644, end=0x40564B, level=1, width=4
 * registration.state_store[2]: store=0x4056CB, end=0x4056D2, level=-1, width=4
 * registration.state_store[3]: store=0x4056DD, end=0x4056E4, level=-1, width=4
 */
int32_t sub_405610(void* arg0) {extern void Test82(long *); Test82((long *)arg0);return 0;}

/* neverd.entry: 0x405720 */
int32_t sub_405720(void* arg0) {extern void Test90(long *); Test90((long *)arg0);return 0;}

/* neverd.entry: 0x405740 */
int32_t sub_405740(void* arg0, int32_t arg1);

/* neverd.entry: 0x405770 */
int32_t sub_405770(void);

/* neverd.entry: 0x405820 */
int32_t sub_405820(void);

/* neverd.entry: 0x405830 */
int32_t sub_405830(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405850 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405850, 0x405A40)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x406040, scope_table=0x4086B8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40587A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x4059D3, handler=0x4059E8
 * registration.state_store[0]: store=0x40589A, end=0x4058A1, level=0, width=4
 * registration.state_store[1]: store=0x4058DB, end=0x4058E2, level=-2, width=4
 * registration.state_store[2]: store=0x4059B8, end=0x4059BF, level=-2, width=4
 * registration.state_store[3]: store=0x4059FF, end=0x405A06, level=-2, width=4
 */
int32_t sub_405850(void);

/* neverd.entry: 0x405A40 */
int32_t sub_405A40(void);

/* neverd.entry: 0x405A50 */
void sub_405A50(int32_t arg0);

/* neverd.entry: 0x405A60 */
int32_t sub_405A60(void* arg0, int32_t arg1);

/* neverd.entry: 0x405AB0 */
int32_t sub_405AB0(void);

/* neverd.entry: 0x405AF0 */
int8_t sub_405AF0(int32_t arg0);

/* neverd.entry: 0x405B30 */
int8_t sub_405B30(int32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405BE0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405BE0, 0x405CB3)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x406040, scope_table=0x4086D8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x405C0A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x405C82, handler=0x405C95
 * registration.state_store[0]: store=0x405C13, end=0x405C1A, level=0, width=4
 * registration.state_store[1]: store=0x405C67, end=0x405C6E, level=-2, width=4
 * registration.state_store[2]: store=0x405C98, end=0x405C9F, level=-2, width=4
 */
int8_t sub_405BE0(int32_t arg0);

/* neverd.entry: 0x405CC0 */
int32_t sub_405CC0(int32_t arg0);

/* neverd.entry: 0x405CE0 */
int8_t sub_405CE0(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x405D10 */
int32_t sub_405D10(int32_t arg0);

/* neverd.entry: 0x405D60 */
int32_t sub_405D60(void);

/* neverd.entry: 0x405E10 */
int32_t sub_405E10(void);

/* neverd.entry: 0x405E20 */
int32_t sub_405E20(void);

/* neverd.entry: 0x405E30 */
int32_t sub_405E30(void);

/* neverd.entry: 0x405E40 */
void sub_405E40(void);

/* neverd.entry: 0x405E50 */
int8_t sub_405E50(void);

/* neverd.entry: 0x405E60 */
int32_t sub_405E60(void);

/* neverd.entry: 0x405E90 */
void sub_405E90(void);

/* neverd.entry: 0x405EA0 */
int32_t sub_405EA0(void);

/* neverd.entry: 0x405EB0 */
int32_t sub_405EB0(void);

/* neverd.entry: 0x405ED0 */
int32_t sub_405ED0(void);

/* neverd.entry: 0x405EE0 */
int32_t sub_405EE0(void);

/* neverd.entry: 0x405EF0 */
int32_t sub_405EF0(void);

/* neverd.entry: 0x405F00 */
_Noreturn void sub_405F00(int32_t arg0);

/* neverd.entry: 0x405F10 */
int32_t sub_405F10(void);

/* neverd.entry: 0x405F20 */
int32_t sub_405F20(void);

/* neverd.entry: 0x405F70 */
int32_t sub_405F70(void);

/* neverd.entry: 0x405F80 */
int32_t sub_405F80(void* arg0);

/* neverd.entry: 0x405FE0 */
int32_t sub_405FE0(void);

/* neverd.entry: 0x406010 */
int32_t sub_406010(void);

/* neverd.entry: 0x406040 */
int32_t sub_406040(int32_t arg0, void* arg1, int32_t arg2, int32_t arg3, int32_t arg4);

/* neverd.entry: 0x406070 */
void sub_406070(int32_t arg0);

/* neverd.entry: 0x406080 */
__attribute__((target("xsave")))
int32_t sub_406080(void);

/* neverd.entry: 0x4063B0 */
int32_t sub_4063B0(void);

/* neverd.entry: 0x4063C0 */
void sub_4063C0(int32_t arg0);

/* neverd.entry: 0x4063D8 */
_Noreturn void sub_4063D8(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4063DE */
int32_t sub_4063DE(void);

/* neverd.entry: 0x4063E4 */
int32_t sub_4063E4(void);

/* neverd.entry: 0x4063EA */
int32_t sub_4063EA(void) {
    return (int32_t)_seh_longjmp_unwind();
}

/* neverd.entry: 0x4063F0 */
/* sub_4063F0 jumps to the import _setjmp3 through _imp___setjmp3,
   which receives every argument passed here, the variadic ones too.
   C cannot pass those on: the stub is the import, and a call to it
   is a call to _setjmp3. */

/* neverd.entry: 0x4063F6 */
_Noreturn void sub_4063F6(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4063FC */
int32_t sub_4063FC(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

/* neverd.entry: 0x406402 */
int32_t sub_406402(void);

/* neverd.entry: 0x406408 */
int32_t sub_406408(void);

/* neverd.entry: 0x40640E */
int32_t sub_40640E(void);

/* neverd.entry: 0x406414 */
int32_t sub_406414(void);

/* neverd.entry: 0x40641A */
int32_t sub_40641A(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x406420 */
neverd_xmm_libm_sse2_exp_precise __attribute__((vectorcall)) sub_406420(neverd_xmm_libm_sse2_exp_precise value);

/* neverd.entry: 0x406426 */
neverd_xmm_libm_sse2_log_precise __attribute__((vectorcall)) sub_406426(neverd_xmm_libm_sse2_log_precise value);

/* neverd.entry: 0x40642C */
int32_t sub_40642C(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x406432 */
void sub_406432(int32_t arg0);

/* neverd.entry: 0x406438 */
void sub_406438(int32_t arg0);

/* neverd.entry: 0x40643E */
int32_t sub_40643E(int32_t arg0);

/* neverd.entry: 0x406444 */
int32_t sub_406444(void);

/* neverd.entry: 0x40644A */
int32_t sub_40644A(void);

/* neverd.entry: 0x406450 */
void sub_406450(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x406456 */
int32_t sub_406456(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x40645C */
_Noreturn void sub_40645C(int32_t arg0);

/* neverd.entry: 0x406462 */
_Noreturn void sub_406462(int32_t arg0);

/* neverd.entry: 0x406468 */
int32_t sub_406468(int32_t arg0);

/* neverd.entry: 0x40646E */
int32_t sub_40646E(void);

/* neverd.entry: 0x406474 */
int32_t sub_406474(void);

/* neverd.entry: 0x40647A */
void sub_40647A(void);

/* neverd.entry: 0x406480 */
void sub_406480(void);

/* neverd.entry: 0x406486 */
void sub_406486(int32_t arg0);

/* neverd.entry: 0x40648C */
int32_t sub_40648C(int32_t arg0);

/* neverd.entry: 0x406492 */
int32_t sub_406492(int32_t arg0);

/* neverd.entry: 0x406498 */
int32_t sub_406498(void);

/* neverd.entry: 0x40649E */
int32_t sub_40649E(int32_t arg0);

/* neverd.entry: 0x4064A4 */
int32_t sub_4064A4(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4064AA */
int32_t sub_4064AA(int32_t arg0);

/* neverd.entry: 0x4064B0 */
_Noreturn void sub_4064B0(void);

/* neverd.entry: 0x4064B6 */
void sub_4064B6(int32_t arg0);

/* neverd.entry: 0x4064C0 */
int32_t sub_4064C0(int32_t arg0, int32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406550 */
void sub_406550(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406558 */
void sub_406558(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406565 */
int32_t sub_406565(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

int _fltused;
void mainCRTStartup(void) { g_407000_bytes.w[47]=(uintptr_t)&_controlfp_s; unsigned val=sub_4014C0();fflush(0);ExitProcess(val); }
