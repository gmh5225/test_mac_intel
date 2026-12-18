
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
void sub_401140(int32_t, int32_t, void*);
int32_t sub_4011D0(int32_t, void*);
void sub_401270(int32_t, void*);
void sub_401330(void*);
int32_t sub_4013C0(void*, void*);
int32_t sub_4013F0(void*, void*);
void sub_401440(int32_t);
int32_t sub_401460(void*, void*, int32_t);
void sub_4014A0(void*);
int32_t sub_401530(void);
int32_t sub_403DC0(int32_t);
int32_t sub_403DE0(void);
void sub_403E00(void*, void*);
void sub_403EC0(void*, void*);
void sub_403F80(void*, void*);
void sub_4040A0(void*, void*);
void sub_4041C0(void*, void*);
void sub_4042B0(void*, void*);
void sub_4043A0(void*, void*);
void sub_4044D0(void*, void*);
void sub_404600(void*, void*);
void sub_404730(void*, void*);
int32_t sub_404860(void);
int32_t sub_404D00(void);
void sub_404F90(void*, void*);
int32_t sub_405050(void);
void sub_405130(void*);
int32_t sub_4051C0(void);
void sub_4052C0(void*);
int32_t sub_405390(void*);
void sub_405520(void*);
void sub_405650(void*);
int32_t sub_4057C0(void*, int32_t);
void sub_4057E0(void);
int32_t sub_4057F0(void);
_Noreturn void sub_405890(void);
int32_t sub_4058B0(void*);
int32_t sub_4059D0(void*);
int32_t sub_4059E1(int32_t, void*, int32_t, int32_t, int32_t);
void sub_405A10(int32_t);
int32_t sub_405A1E(void*, int32_t);
int32_t sub_405A41(void);
int32_t sub_405AEC(void);
int32_t sub_405AF4(void);
int32_t sub_405B06(void);
int32_t sub_405C95(int32_t);
int32_t sub_405CBD(void);
int32_t sub_405CC0(void);
void sub_405DB8(int32_t);
int32_t sub_405DC6(void*, int32_t);
int32_t sub_405E08(void);
int8_t sub_405E3A(int32_t);
int8_t sub_405E73(int32_t);
int8_t sub_405EFA(int32_t);
int32_t sub_405F91(int32_t);
int8_t sub_405FAE(int32_t, int32_t);
int32_t sub_405FD6(int32_t);
int32_t sub_406004(int32_t);
int32_t sub_406019(void);
void sub_406066(void);
int32_t sub_4060B1(void);
int32_t sub_4060B4(void);
int32_t sub_4060B8(void);
void sub_4060BE(void);
int8_t sub_4060CA(void);
int32_t sub_4060CD(void);
void sub_4060EE(void);
int32_t sub_4060F1(void);
int32_t sub_4060F7(void);
int32_t sub_406114(void);
int32_t sub_406120(void);
int32_t sub_406126(void);
int32_t sub_40612C(int32_t);
int32_t sub_406241(void);
int32_t sub_406246(void);
int32_t sub_406288(void);
int32_t sub_406294(void*);
void sub_4062EA(void);
void sub_4062F5(void);
void sub_406321(void);
void sub_406395(int32_t);
int32_t sub_40639A(void);
int32_t sub_4066B4(void);
int32_t sub_4066CC(void);
int32_t sub_4066E4(void);
int32_t sub_4067A4(int32_t, int32_t);
void sub_406820(void);
void sub_406828(void);
int32_t sub_406835(int32_t, void*, int32_t, int32_t);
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
extern int _local_unwind4();
extern void _longjmpex(int32_t *, int32_t) __attribute__((noreturn));
extern int32_t _register_onexit_function(struct _onexit_table_t *, int32_t (*)(void));
extern void _register_thread_local_exe_atexit_callback(_tls_callback_type);
extern int32_t _seh_filter_exe(unsigned long, struct _EXCEPTION_POINTERS *);
extern int _seh_longjmp_unwind4();
extern void _set_app_type(enum _crt_app_type);
extern int32_t _set_fmode(int32_t);
extern int32_t _set_new_mode(int32_t);
extern __attribute__((returns_twice)) int32_t _setjmp3(int32_t *, int32_t, ...);
extern void terminate(void) __attribute__((noreturn));

extern void *_imp___controlfp_s;

extern unsigned char __ImageBase[];
union g_4059AC_bytes_words { uintptr_t w[29]; unsigned char b[116]; };
extern union g_4059AC_bytes_words g_4059AC_bytes;
union g_407000_bytes_words { uintptr_t w[2022]; unsigned char b[8088]; };
extern union g_407000_bytes_words g_407000_bytes;
union g_409000_bytes_words { uintptr_t w[258]; unsigned char b[1032]; };
extern union g_409000_bytes_words g_409000_bytes;
/* neverd.image: 0x4059AC .. 0x405A1E */
union g_4059AC_bytes_words g_4059AC_bytes = { .w = {
  0x40590Eu, 0x405921u, 0x40592Au, 0x40593Du, 0x405950u, 0x405963u, 0xCCCCCCCCu, 0xCCCCCCCCu,
  0xCCCCCCCCu, 0xFFFE1BE8u, 0x244C8BFFu, 0x9088A104u, 0x1890040u, 0xEC8B55C3u, 0x8758B56u, 0xB5E836FFu,
  0xFF00000Du, 0x6891475u, 0xFF1075FFu, 0x68560C75u, 0x405A10u, 0x40900068u, 0xCE0E800u, 0xC4830000u,
  0xC35D5E1Cu, 0x90000D3Bu, 0x1750040u, 0x29FE9C3u, 0
} };
/* neverd.image: 0x407000 .. 0x408F96 */
union g_407000_bytes_words g_407000_bytes = { .w = {
  0x8A9Cu, 0x8F6Eu, 0x8F58u, 0x8F3Eu, 0x8F28u, 0x8F12u, 0x8EF8u, 0x8EDCu,
  0x8EC8u, 0x8EB4u, 0x8E96u, 0x8E7Au, 0x8F82u, 0, 0x8B16u, 0x8ABCu,
  0x8B2Cu, 0x8B42u, 0x8B5Cu, 0x8B72u, 0x8B00u, 0x8AF4u, 0x8ADCu, 0x8B90u,
  0x8ACAu, 0, 0x8D5Cu, 0x8DCEu, 0, 0x8D46u, 0, 0x8BE8u,
  0x8C3Eu, 0x8C02u, 0, 0x8D18u, 0x8C6Cu, 0x8D7Cu, 0x8D98u, 0x8D0Eu,
  0x8DB4u, 0x8DC2u, 0x8D04u, 0x8C52u, 0x8CB0u, 0x8C8Eu, 0x8CE8u, 0x8CBCu,
  0x8C2Eu, 0x8C1Cu, 0x8CD2u, 0x8BD8u, 0x8CCAu, 0x8CF6u, 0, 0x8CDAu,
  0x8BBEu, 0x8BACu, 0x8D6Cu, 0, 0x4060EEu, 0, 0, 0x405AF4u,
  0, 0, 0x405A41u, 0x405AECu, 0, 0, 0, 0,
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
  0x20746F6Eu, 0x72726F63u, 0xA746365u, 0, 0x6F727265u, 0xA2172u, (uintptr_t)&g_407000_bytes.b[2368], 0x405A1Eu,
  (uintptr_t)&g_409000_bytes.b[144], (uintptr_t)&g_409000_bytes.b[224], 0xC0u, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, (uintptr_t)&g_409000_bytes.b[0], (uintptr_t)&g_407000_bytes.b[2440], 0x2u, (uintptr_t)&g_407000_bytes.b[240], 0, 0, 0,
  0x100u, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, (uintptr_t)&g_407000_bytes.b[2448], 0, 0, 0, 0, 0,
  (uintptr_t)&g_407000_bytes.b[244], 0, 0, 0xA443C28Du, 0, 0xDu, 0x2B4u, 0x7A48u,
  0x6848u, 0, 0xA443C28Du, 0, 0x10u, 0x24u, 0x7CFCu, 0x6AFCu,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, (uintptr_t)&g_409000_bytes.b[108], (uintptr_t)&g_407000_bytes.b[2388], 0, 0, 0x1u,
  (uintptr_t)&g_407000_bytes.b[2404], (uintptr_t)&g_407000_bytes.b[2412], 0, (uintptr_t)&g_409000_bytes.b[108], 0, 0, 0xFFFFFFFFu, 0,
  0x40u, (uintptr_t)&g_407000_bytes.b[2388], 0x59E1u, 0x6835u, 0x18u, 0x80038003u, 0x79A8u, 0x88u,
  0x7A30u, 0x18u, 0x2405u, 0x2409u, 0x242Eu, 0x2434u, 0x5163u, 0x5178u,
  0x5306u, 0x5309u, 0x54A4u, 0x54A7u, 0x54E2u, 0x54E5u, 0x557Bu, 0x557Eu,
  0x56BCu, 0x56BFu, 0x56FDu, 0x5721u, 0x5726u, 0x5D97u, 0x5DA7u, 0x63D1u,
  0x640Cu, 0x6478u, 0x64B4u, 0x64DFu, 0x6567u, 0x656Cu, 0x656Fu, 0x6572u,
  0x65DDu, 0x65E5u, 0x664Du, 0x6655u, 0x1000u, 0x5350u, 0x6395u, 0x32Bu,
  0x67A4u, 0xAEu, 0, 0x1000u, 0x5820u, 0x7865742Eu, 0x6E6D2474u, 0,
  0x6820u, 0x32u, 0x7865742Eu, 0x782474u, 0x7000u, 0xF0u, 0x6164692Eu, 0x35246174u,
  0, 0x70F0u, 0x8u, 0x6330302Eu, 0x6766u, 0x70F8u, 0x4u, 0x5452432Eu,
  0x41435824u, 0, 0x70FCu, 0x4u, 0x5452432Eu, 0x41435824u, 0x41u, 0x7100u,
  0x4u, 0x5452432Eu, 0x5A435824u, 0, 0x7104u, 0x4u, 0x5452432Eu, 0x41495824u,
  0, 0x7108u, 0x4u, 0x5452432Eu, 0x41495824u, 0x41u, 0x710Cu, 0x4u,
  0x5452432Eu, 0x41495824u, 0x43u, 0x7110u, 0x4u, 0x5452432Eu, 0x5A495824u, 0,
  0x7114u, 0x4u, 0x5452432Eu, 0x41505824u, 0, 0x7118u, 0x4u, 0x5452432Eu,
  0x5A505824u, 0, 0x711Cu, 0x4u, 0x5452432Eu, 0x41545824u, 0, 0x7120u,
  0x8u, 0x5452432Eu, 0x5A545824u, 0, 0x7128u, 0x818u, 0x6164722Eu, 0x6174u,
  0x7940u, 0x48u, 0x6164722Eu, 0x72246174u, 0, 0x7988u, 0x8u, 0x6164722Eu,
  0x73246174u, 0x74616478u, 0x61u, 0x7990u, 0xB8u, 0x6164722Eu, 0x76246174u, 0x6D746C6Fu,
  0x64u, 0x7A48u, 0x2D8u, 0x6164722Eu, 0x7A246174u, 0x62647A7Au, 0x67u, 0x7D20u,
  0x4u, 0x6374722Eu, 0x41414924u, 0, 0x7D24u, 0x4u, 0x6374722Eu, 0x5A5A4924u,
  0, 0x7D28u, 0x4u, 0x6374722Eu, 0x41415424u, 0, 0x7D2Cu, 0x4u,
  0x6374722Eu, 0x5A5A5424u, 0, 0x7D30u, 0xBDCu, 0x6164782Eu, 0x78246174u, 0,
  0x890Cu, 0x8Cu, 0x6164692Eu, 0x32246174u, 0, 0x8998u, 0x14u, 0x6164692Eu,
  0x33246174u, 0, 0x89ACu, 0xF0u, 0x6164692Eu, 0x34246174u, 0, 0x8A9Cu,
  0x4FAu, 0x6164692Eu, 0x36246174u, 0, 0x9000u, 0x60u, 0x7461642Eu, 0x61u,
  0x9060u, 0xCu, 0x7461642Eu, 0x722461u, 0x906Cu, 0x1Cu, 0x7461642Eu, 0x73722461u,
  0, 0x9088u, 0x380u, 0x7373622Eu, 0, 0xA000u, 0x60u, 0x7273722Eu,
  0x31302463u, 0, 0xA060u, 0x180u, 0x7273722Eu, 0x32302463u, 0, 0x20u,
  0x467D3D83u, 0x71F33605u, 0x85B33F66u, 0x929B0408u, 0xB2BC76F2u, 0x1039DCFAu, 0x70D083DDu, 0xA443C28Du,
  0, 0, 0, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0,
  0xFFFFFFFEu, 0, 0x40112Eu, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0,
  0xFFFFFFFEu, 0, 0x4011B3u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0,
  0xFFFFFFFEu, 0, 0x401244u, 0, 0, 0x40123Eu, 0xFFFFFFFEu, 0,
  0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0, 0x40131Eu, 0, 0x4012E1u, 0x4012F1u,
  0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0x401383u, 0x401392u, 0,
  0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0, 0x401521u, 0,
  0, 0x4014F4u, 0xFFFFFFFEu, 0, 0xFFFFFF88u, 0, 0xFFFFFFFEu, 0,
  0x4015D9u, 0xFFFFFFFEu, 0x40161Bu, 0x40161Fu, 0xFFFFFFFEu, 0x401693u, 0x401697u, 0xFFFFFFFEu,
  0x40170Bu, 0x40170Fu, 0xFFFFFFFEu, 0x401771u, 0x401775u, 0xFFFFFFFEu, 0x401810u, 0x401814u,
  0x5u, 0, 0x401802u, 0xFFFFFFFEu, 0x4018B0u, 0x4018B4u, 0x7u, 0,
  0x4018A2u, 0xFFFFFFFEu, 0x40192Du, 0x401943u, 0xFFFFFFFEu, 0x4019B6u, 0x4019CCu, 0xFFFFFFFEu,
  0x401A39u, 0x401A4Fu, 0xFFFFFFFEu, 0x401ABAu, 0x401AD0u, 0xFFFFFFFEu, 0x401B3Cu, 0x401B52u,
  0xFFFFFFFEu, 0x401B77u, 0x401B89u, 0xFFFFFFFEu, 0x401C24u, 0x401C3Au, 0xFFFFFFFEu, 0x401C5Fu,
  0x401C71u, 0xFFFFFFFEu, 0, 0x401D60u, 0x11u, 0x401D2Bu, 0x401D41u, 0xFFFFFFFEu,
  0, 0x401DE6u, 0x13u, 0, 0x401DB0u, 0xFFFFFFFEu, 0, 0x401E9Fu,
  0x15u, 0, 0x401E97u, 0x16u, 0x401E72u, 0x401E78u, 0xFFFFFFFEu, 0,
  0x401F23u, 0x18u, 0, 0x401EEFu, 0xFFFFFFFEu, 0, 0x401F8Eu, 0xFFFFFFFEu,
  0, 0x401FF5u, 0xFFFFFFFEu, 0, 0x403CC3u, 0xFFFFFFFEu, 0, 0x40212Eu,
  0xFFFFFFFEu, 0x402186u, 0x40218Cu, 0x1Eu, 0, 0x403D18u, 0xFFFFFFFEu, 0x402269u,
  0x40226Fu, 0x20u, 0, 0x402256u, 0x21u, 0, 0x403D26u, 0x22u,
  0, 0x40224Eu, 0xFFFFFFFEu, 0x40230Bu, 0x402311u, 0x24u, 0, 0x402303u,
  0x25u, 0, 0x4022E3u, 0xFFFFFFFEu, 0x40239Fu, 0x4023A5u, 0x27u, 0,
  0x40238Du, 0x28u, 0, 0x403D9Fu, 0x29u, 0, 0x402385u, 0xFFFFFFFEu,
  0x40244Bu, 0x402451u, 0x2Bu, 0x40241Bu, 0x40242Bu, 0xFFFFFFFEu, 0x4024CCu, 0x4024E2u,
  0xFFFFFFFEu, 0x402571u, 0x402577u, 0xFFFFFFFEu, 0, 0x40261Du, 0xFFFFFFFEu, 0x4026CAu,
  0x4026D0u, 0x30u, 0x40269Eu, 0x4026A4u, 0xFFFFFFFEu, 0, 0x4027A2u, 0x32u,
  0, 0x402798u, 0xFFFFFFFEu, 0, 0x40280Eu, 0xFFFFFFFEu, 0, 0x4028B2u,
  0x35u, 0, 0x40288Du, 0xFFFFFFFEu, 0, 0x402952u, 0x37u, 0,
  0x402948u, 0xFFFFFFFEu, 0x4029E7u, 0x4029EDu, 0xFFFFFFFEu, 0, 0x402A93u, 0xFFFFFFFEu,
  0x402B3Au, 0x402B40u, 0x3Bu, 0x402B0Eu, 0x402B14u, 0xFFFFFFFEu, 0, 0x402C0Cu,
  0x3Du, 0, 0x402C02u, 0xFFFFFFFEu, 0, 0x402C4Fu, 0xFFFFFFFEu, 0,
  0x402CFCu, 0x40u, 0, 0x402CC4u, 0xFFFFFFFEu, 0, 0x402D77u, 0x42u,
  0, 0x402D6Du, 0xFFFFFFFEu, 0x402DDFu, 0x402DE5u, 0xFFFFFFFEu, 0, 0x402E60u,
  0xFFFFFFFEu, 0x402EF7u, 0x402EFDu, 0x46u, 0x402ED5u, 0x402EDBu, 0xFFFFFFFEu, 0,
  0x402FBAu, 0x48u, 0, 0x402F83u, 0xFFFFFFFEu, 0, 0x403017u, 0xFFFFFFFEu,
  0, 0x4030B7u, 0x4Bu, 0, 0x403092u, 0xFFFFFFFEu, 0, 0x403153u,
  0x4Du, 0, 0x403149u, 0xFFFFFFFEu, 0, 0x4031ECu, 0xFFFFFFFEu, 0,
  0x403296u, 0xFFFFFFFEu, 0, 0x403315u, 0xFFFFFFFEu, 0, 0x4033E0u, 0x52u,
  0, 0x4033A1u, 0xFFFFFFFEu, 0, 0x40349Fu, 0x54u, 0, 0x403487u,
  0xFFFFFFFEu, 0x4034FDu, 0x403501u, 0xFFFFFFFEu, 0, 0x403547u, 0xFFFFFFFEu, 0,
  0x4035B7u, 0xFFFFFFFEu, 0, 0x4035E6u, 0xFFFFFFFEu, 0x40365Cu, 0x403660u, 0xFFFFFFFEu,
  0x40368Du, 0x403694u, 0xFFFFFFFEu, 0x403728u, 0x40372Eu, 0x5Cu, 0x4036F7u, 0x4036FDu,
  0xFFFFFFFEu, 0x403824u, 0x40382Au, 0x5Eu, 0x4037FBu, 0x403801u, 0xFFFFFFFEu, 0x4038D2u,
  0x4038D8u, 0x60u, 0, 0x4038B7u, 0xFFFFFFFEu, 0x403979u, 0x40397Fu, 0x62u,
  0, 0x403963u, 0xFFFFFFFEu, 0x403A14u, 0x403A1Au, 0x64u, 0, 0x4039F7u,
  0xFFFFFFFEu, 0x403AC1u, 0x403AC7u, 0x66u, 0, 0x403AA4u, 0xFFFFFFFEu, 0x403B75u,
  0x403B7Bu, 0x68u, 0, 0x403B3Du, 0x68u, 0, 0x403B66u, 0xFFFFFFFEu,
  0x403C32u, 0x403C38u, 0x6Bu, 0, 0x403BF6u, 0x6Bu, 0, 0x403C26u,
  0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0x403E7Bu, 0x403E8Eu, 0,
  0, 0x403E62u, 0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0x403F3Fu,
  0x403F50u, 0, 0, 0x403F22u, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0,
  0xFFFFFFFEu, 0x40405Cu, 0x404070u, 0, 0, 0x404042u, 0x1u, 0,
  0x404003u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0x404181u,
  0x404192u, 0, 0, 0x404162u, 0x1u, 0, 0x404123u, 0,
  0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0x404276u, 0x40428Bu, 0,
  0, 0x40425Bu, 0x1u, 0, 0x404243u, 0, 0xFFFFFFFEu, 0,
  0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0x40436Bu, 0x40437Cu, 0, 0, 0x40434Bu,
  0x1u, 0, 0x404333u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0,
  0xFFFFFFFEu, 0x40448Cu, 0x4044A1u, 0, 0, 0x404471u, 0x1u, 0x404439u,
  0x40444Au, 0x2u, 0, 0x40441Eu, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0,
  0xFFFFFFFEu, 0x4045C1u, 0x4045D2u, 0, 0, 0x4045A1u, 0x1u, 0x404569u,
  0x40457Au, 0x2u, 0, 0x40454Eu, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0,
  0xFFFFFFFEu, 0x4046EFu, 0x404700u, 0, 0, 0x4046D4u, 0x1u, 0x404699u,
  0x4046ADu, 0x2u, 0, 0x40467Eu, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0,
  0xFFFFFFFEu, 0x404821u, 0x404832u, 0, 0, 0x404806u, 0x1u, 0x4047CEu,
  0x4047DFu, 0x2u, 0, 0x4047AEu, 0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0,
  0xFFFFFFFEu, 0x4048BEu, 0x4048C4u, 0xFFFFFFFEu, 0x40492Bu, 0x404931u, 0xFFFFFFFEu, 0x404998u,
  0x40499Eu, 0xFFFFFFFEu, 0x404A05u, 0x404A0Bu, 0xFFFFFFFEu, 0x404A72u, 0x404A78u, 0xFFFFFFFEu,
  0x404ADFu, 0x404AE5u, 0xFFFFFFFEu, 0x404B4Cu, 0x404B52u, 0xFFFFFFFEu, 0x404BB9u, 0x404BBFu,
  0xFFFFFFFEu, 0x404C26u, 0x404C2Cu, 0xFFFFFFFEu, 0x404C93u, 0x404C99u, 0xFFFFFFFEu, 0,
  0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0x40501Au, 0x40502Fu, 0, 0, 0x40500Au,
  0x1u, 0, 0x404FF7u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0,
  0xFFFFFFFEu, 0, 0x405122u, 0, 0, 0x4050F8u, 0xFFFFFFFEu, 0,
  0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0, 0x4051B0u, 0, 0x405182u, 0x405188u,
  0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0, 0x4052A7u, 0,
  0x405277u, 0x40527Du, 0x1u, 0, 0x40526Du, 0, 0xFFFFFFFEu, 0,
  0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0, 0x40537Au, 0, 0x405313u, 0x405319u,
  0, 0, 0x405348u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0,
  0xFFFFFFFEu, 0, 0x405512u, 0, 0x4054EAu, 0x4054F0u, 0x1u, 0,
  0x4054D0u, 0x2u, 0x4054AAu, 0x4054B0u, 0x3u, 0, 0x405492u, 0x4u,
  0x405439u, 0x40543Fu, 0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0,
  0x40563Bu, 0, 0x405617u, 0x40561Du, 0x1u, 0, 0x405611u, 0x2u,
  0x4055E9u, 0x4055EFu, 0x3u, 0, 0x4055E3u, 0x4u, 0x40558Cu, 0x405592u,
  0x4u, 0, 0x4055C1u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0,
  0xFFFFFFFEu, 0, 0x4057ABu, 0, 0x40577Du, 0x405783u, 0x1u, 0x40576Bu,
  0x405771u, 0x2u, 0x405759u, 0x40575Fu, 0x3u, 0x405745u, 0x40574Du, 0x4u,
  0x405731u, 0x405739u, 0x5u, 0x405710u, 0x40571Bu, 0x6u, 0x4056F0u, 0x405704u,
  0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0x404D68u, 0x404D7Bu, 0,
  0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0x405981u, 0x405987u, 0,
  0, 0x4058FDu, 0xFFFFFFFFu, 0x406820u, 0, 0x406828u, 0x19930522u, 0x2u,
  (uintptr_t)&g_407000_bytes.b[6248], 0, 0, 0, 0, 0, 0, 0,
  0, 0, (uintptr_t)&g_407000_bytes.b[6316], 0x1u, (uintptr_t)&g_407000_bytes.b[6324], 0x1u, (uintptr_t)&g_409000_bytes.b[96], 0,
  0xFFFFFFFFu, 0, 0x4u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFCCu, 0,
  0xFFFFFFFEu, 0x405C30u, 0x405C44u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0,
  0xFFFFFFFEu, 0x405F62u, 0x405F75u, 0x89ACu, 0, 0, 0x8AAEu, 0x7000u,
  0x89E4u, 0, 0, 0x8B9Au, 0x7038u, 0x8A88u, 0, 0,
  0x8DD6u, 0x70DCu, 0x8A38u, 0, 0, 0x8DF6u, 0x708Cu, 0x8A28u,
  0, 0, 0x8E18u, 0x707Cu, 0x8A20u, 0, 0, 0x8E38u,
  0x7074u, 0x8A14u, 0, 0, 0x8E5Au, 0x7068u, 0, 0,
  0, 0, 0, 0x8A9Cu, 0x8F6Eu, 0x8F58u, 0x8F3Eu, 0x8F28u,
  0x8F12u, 0x8EF8u, 0x8EDCu, 0x8EC8u, 0x8EB4u, 0x8E96u, 0x8E7Au, 0x8F82u,
  0, 0x8B16u, 0x8ABCu, 0x8B2Cu, 0x8B42u, 0x8B5Cu, 0x8B72u, 0x8B00u,
  0x8AF4u, 0x8ADCu, 0x8B90u, 0x8ACAu, 0, 0x8D5Cu, 0x8DCEu, 0,
  0x8D46u, 0, 0x8BE8u, 0x8C3Eu, 0x8C02u, 0, 0x8D18u, 0x8C6Cu,
  0x8D7Cu, 0x8D98u, 0x8D0Eu, 0x8DB4u, 0x8DC2u, 0x8D04u, 0x8C52u, 0x8CB0u,
  0x8C8Eu, 0x8CE8u, 0x8CBCu, 0x8C2Eu, 0x8C1Cu, 0x8CD2u, 0x8BD8u, 0x8CCAu,
  0x8CF6u, 0, 0x8CDAu, 0x8BBEu, 0x8BACu, 0x8D6Cu, 0, 0x61520494u,
  0x45657369u, 0x70656378u, 0x6E6F6974u, 0x454B0000u, 0x4C454E52u, 0x642E3233u, 0x6C6Cu, 0x6C5F003Cu,
  0x6A676E6Fu, 0x7865706Du, 0x3B0000u, 0x636F6C5Fu, 0x755F6C61u, 0x6E69776Eu, 0x3464u, 0x735F003Fu,
  0x6C5F6865u, 0x6A676E6Fu, 0x755F706Du, 0x6E69776Eu, 0x3464u, 0x735F0042u, 0x6D6A7465u, 0x3370u,
  0x435F0001u, 0x68547878u, 0x45776F72u, 0x70656378u, 0x6E6F6974u, 0x100000u, 0x78435F5Fu, 0x61724678u,
  0x6148656Du, 0x656C646Eu, 0x3372u, 0x5F5F0011u, 0x4C787843u, 0x6A676E6Fu, 0x6E55706Du, 0x646E6977u,
  0x350000u, 0x6378655Fu, 0x5F747065u, 0x646E6168u, 0x3472656Cu, 0x6D6F635Fu, 0x6E6F6Du, 0x5F5F001Cu,
  0x72727563u, 0x5F746E65u, 0x65637865u, 0x6F697470u, 0x1D006Eu, 0x75635F5Fu, 0x6E657272u, 0x78655F74u,
  0x74706563u, 0x5F6E6F69u, 0x746E6F63u, 0x747865u, 0x656D0048u, 0x7465736Du, 0x43560000u, 0x544E5552u,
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
  0x6E69772Du, 0x7472632Du, 0x6165682Du, 0x316C2D70u, 0x302D312Du, 0x6C6C642Eu, 0x5EA0000u, 0x61686E55u,
  0x656C646Eu, 0x63784564u, 0x69747065u, 0x69466E6Fu, 0x7265746Cu, 0x5A80000u, 0x55746553u, 0x6E61686Eu,
  0x64656C64u, 0x65637845u, 0x6F697470u, 0x6C69466Eu, 0x726574u, 0x6547023Bu, 0x72754374u, 0x746E6572u,
  0x636F7250u, 0x737365u, 0x655405C8u, 0x6E696D72u, 0x50657461u, 0x65636F72u, 0x7373u, 0x734903B5u,
  0x636F7250u, 0x6F737365u, 0x61654672u, 0x65727574u, 0x73657250u, 0x746E65u, 0x7551047Eu, 0x50797265u,
  0x6F667265u, 0x6E616D72u, 0x6F436563u, 0x65746E75u, 0x23C0072u, 0x43746547u, 0x65727275u, 0x7250746Eu,
  0x7365636Fu, 0x644973u, 0x65470240u, 0x72754374u, 0x746E6572u, 0x65726854u, 0x64496461u, 0x3130000u,
  0x53746547u, 0x65747379u, 0x6D69546Du, 0x46734165u, 0x54656C69u, 0x656D69u, 0x6E490391u, 0x61697469u,
  0x657A696Cu, 0x73694C53u, 0x61654874u, 0x3AD0064u, 0x65447349u, 0x67677562u, 0x72507265u, 0x6E657365u,
  0x29F0074u, 0x4D746547u, 0x6C75646Fu, 0x6E614865u, 0x57656C64u, 0
} };
/* neverd.image: 0x409000 .. 0x409408 */
union g_409000_bytes_words g_409000_bytes = { .w = {
  0xBB40E64Eu, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0x44BF19B1u, 0x9875u, 0xFFFFFFFFu, 0x1u, 0xFFFFFFFFu, 0xFFFFFFFFu, 0x1u, 0x1u,
  (uintptr_t)&g_407000_bytes.b[2076], 0, 0x482Eu, (uintptr_t)&g_407000_bytes.b[2076], 0, 0x56413F2Eu, 0x65707974u, 0x666E695Fu,
  0x40406Fu, 0, 0, 0, 0, 0, 0, 0,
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
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4010C0, 0x40113E)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x407D30, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4010EA, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x40112E
 * registration.state_store[0]: store=0x4010F0, end=0x4010F7, level=0, width=4
 * registration.state_store[1]: store=0x401109, end=0x401110, level=-2, width=4
 */
void sub_4010C0(int32_t arg0, void* arg1) {
    uint32_t var_m20;
    __try {
        var_m20 = 1;
        sub_401440(arg0);
        var_m20 = 0;
    } __finally {
        /* finally handler @ 0x40112E */
        *(uint32_t *)((uint32_t)((uintptr_t)arg1)) = (0 - (uint32_t)(var_m20 != 0)) + 100;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x401140 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401140, 0x4011C3)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x407D50, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40116A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x4011B3
 * registration.state_store[0]: store=0x401170, end=0x401177, level=0, width=4
 * registration.state_store[1]: store=0x40118E, end=0x401195, level=-2, width=4
 */
void sub_401140(int32_t arg0, int32_t arg1, void* arg2) {
    uint32_t var_m20;
    __try {
        var_m20 = 1;
        sub_401460((void*)(uintptr_t)(arg0), (void*)(uintptr_t)(arg1), 0);
        var_m20 = 0;
    } __finally {
        /* finally handler @ 0x4011B3 */
        *(uint32_t *)((uint32_t)((uintptr_t)arg2)) = (0 - (uint32_t)(var_m20 != 0)) + 100;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4011D0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4011D0, 0x401265)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x407D70, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4011FA, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x401244
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40123E
 * registration.state_store[0]: store=0x401200, end=0x401207, level=0, width=4
 * registration.state_store[1]: store=0x401207, end=0x40120E, level=1, width=4
 * registration.state_store[2]: store=0x401224, end=0x40122B, level=0, width=4
 * registration.state_store[3]: store=0x401230, end=0x401237, level=-2, width=4
 */
int32_t sub_4011D0(int32_t arg0, void* arg1) {
    uint32_t var_m38;
    uint32_t var_m34;
    uint32_t var_m30;
    uint32_t t22_5;
    uint32_t t22_7;
    uint32_t t22_9;

    __try {
        __try {
            t22_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t22_5 + 1;
            var_m30 = 0;
            var_m34 = 0;
            var_m38 = 0;
            RaiseException(0xC0000095, var_m38, var_m34, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m30);
        } __finally {
            /* finally handler @ 0x40123E */
            t22_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t22_7 + 1;
        }
    } __finally {
        /* finally handler @ 0x401244 */
        t22_9 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t22_9 + 1;
        var_m30 = 1;
        var_m34 = arg0;
        _longjmpex((int32_t *)arg0, 1);
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x401270 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401270, 0x401324)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x407D98, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40129A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x40131E
 * registration.scope[1]: except, enclosing=0, filter=0x4012E1, handler=0x4012F1
 * registration.state_store[0]: store=0x4012A3, end=0x4012AA, level=0, width=4
 * registration.state_store[1]: store=0x4012AA, end=0x4012B1, level=1, width=4
 * registration.state_store[2]: store=0x4012BC, end=0x4012C3, level=0, width=4
 * registration.state_store[3]: store=0x4012C3, end=0x4012CA, level=-2, width=4
 */
void sub_401270(int32_t arg0, void* arg1) {
    uint32_t t20_13;
    uint32_t t20_17;

    __try {
        __try {
            sub_401440(arg0);
        } __except (GetExceptionCode() == arg0) {
            t20_13 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_13 + 1;
            return;
        }
    } __finally {
        /* finally handler @ 0x40131E */
        t20_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_17 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x401330 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401330, 0x4013B7)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x407DC0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40135A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x401383, handler=0x401392
 * registration.state_store[0]: store=0x401363, end=0x40136A, level=0, width=4
 * registration.state_store[1]: store=0x40139B, end=0x4013A2, level=-2, width=4
 */
void sub_401330(void* arg0) {
    uint32_t var_m38;
    uint32_t var_m34;
    uint32_t var_m30;
    uint32_t t23_10;
    uint32_t t23_11;
    uint32_t t23_5;
    int32_t v7;

    __try {
        t23_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t23_5 + 5;
        var_m30 = 0;
        var_m34 = 0;
        var_m38 = 0;
        RaiseException(0xC0000095, var_m38, var_m34, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)var_m30);
        v7 = (uintptr_t)arg0;
    } __except (sub_4013F0(GetExceptionInformation(), (void*)(uintptr_t)(arg0))) {
        t23_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t23_10 + 7;
        v7 = (uintptr_t)arg0;
    }
    t23_11 = *(uint32_t *)((uint32_t)v7);
    *(int32_t *)((uint32_t)v7) = t23_11 + 9;
    return;
}

/* neverd.entry: 0x4013C0 */
int32_t sub_4013C0(void* arg0, void* arg1) {
    uint32_t t5_1;

    t5_1 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
    if (*(int32_t *)t5_1 == 0xC0000001 && (uint8_t)(*(int8_t *)(t5_1 + 4) & 0x10) == 0) {
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = *(uint32_t *)((uint32_t)((uintptr_t)arg1)) + 0xB;
        return 1;
    }
    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = *(uint32_t *)((uint32_t)((uintptr_t)arg1)) + 0xD;
    return 0;
}

/* neverd.entry: 0x4013F0 */
int32_t sub_4013F0(void* arg0, void* arg1) {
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

/* neverd.entry: 0x401440 */
void sub_401440(int32_t arg0) {
    RaiseException(arg0, 0, 0, 0);
    return;
}

/* neverd.entry: 0x401460 */
int32_t sub_401460(void* arg0, void* arg1, int32_t arg2) {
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
/* neverd.entry: 0x4014A0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4014A0, 0x401527)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x407DE0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4014CA, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x401521
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4014F4
 * registration.state_store[0]: store=0x4014D3, end=0x4014DA, level=0, width=4
 * registration.state_store[1]: store=0x4014DA, end=0x4014E1, level=1, width=4
 * registration.state_store[2]: store=0x4014E6, end=0x4014ED, level=0, width=4
 */
void sub_4014A0(void* arg0) {
    uint32_t t19_12;
    uint32_t t19_5;
    uint32_t t19_7;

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
            t19_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_5 + 1;
        } __finally {
            /* finally handler @ 0x4014F4 */
            t19_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_7 + 1;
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
        /* finally handler @ 0x401521 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_cleaned) {
            __neverd_seh_cleaned = 1;
        #endif
        t19_12 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_12 + 1;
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
/* neverd.entry: 0x401530 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401530, 0x403E00)
 * highir.structured_regions=110, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x407E08, try_level_offset=-4, entry_level=-2, install=0x401544, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x4015D9
 * registration.scope[1]: except, enclosing=-2, filter=0x40161B, handler=0x40161F
 * registration.scope[2]: except, enclosing=-2, filter=0x401693, handler=0x401697
 * registration.scope[3]: except, enclosing=-2, filter=0x40170B, handler=0x40170F
 * registration.scope[4]: except, enclosing=-2, filter=0x401771, handler=0x401775
 * registration.scope[5]: except, enclosing=-2, filter=0x401810, handler=0x401814
 * registration.scope[6]: finally, enclosing=5, filter=0x0, handler=0x401802
 * registration.scope[7]: except, enclosing=-2, filter=0x4018B0, handler=0x4018B4
 * registration.scope[8]: finally, enclosing=7, filter=0x0, handler=0x4018A2
 * registration.scope[9]: except, enclosing=-2, filter=0x40192D, handler=0x401943
 * registration.scope[10]: except, enclosing=-2, filter=0x4019B6, handler=0x4019CC
 * registration.scope[11]: except, enclosing=-2, filter=0x401A39, handler=0x401A4F
 * registration.scope[12]: except, enclosing=-2, filter=0x401ABA, handler=0x401AD0
 * registration.scope[13]: except, enclosing=-2, filter=0x401B3C, handler=0x401B52
 * registration.scope[14]: except, enclosing=-2, filter=0x401B77, handler=0x401B89
 * registration.scope[15]: except, enclosing=-2, filter=0x401C24, handler=0x401C3A
 * registration.scope[16]: except, enclosing=-2, filter=0x401C5F, handler=0x401C71
 * registration.scope[17]: finally, enclosing=-2, filter=0x0, handler=0x401D60
 * registration.scope[18]: except, enclosing=17, filter=0x401D2B, handler=0x401D41
 * registration.scope[19]: finally, enclosing=-2, filter=0x0, handler=0x401DE6
 * registration.scope[20]: finally, enclosing=19, filter=0x0, handler=0x401DB0
 * registration.scope[21]: finally, enclosing=-2, filter=0x0, handler=0x401E9F
 * registration.scope[22]: finally, enclosing=21, filter=0x0, handler=0x401E97
 * registration.scope[23]: except, enclosing=22, filter=0x401E72, handler=0x401E78
 * registration.scope[24]: finally, enclosing=-2, filter=0x0, handler=0x401F23
 * registration.scope[25]: finally, enclosing=24, filter=0x0, handler=0x401EEF
 * registration.scope[26]: finally, enclosing=-2, filter=0x0, handler=0x401F8E
 * registration.scope[27]: finally, enclosing=-2, filter=0x0, handler=0x401FF5
 * registration.scope[28]: finally, enclosing=-2, filter=0x0, handler=0x403CC3
 * registration.scope[29]: finally, enclosing=-2, filter=0x0, handler=0x40212E
 * registration.scope[30]: except, enclosing=-2, filter=0x402186, handler=0x40218C
 * registration.scope[31]: finally, enclosing=30, filter=0x0, handler=0x403D18
 * registration.scope[32]: except, enclosing=-2, filter=0x402269, handler=0x40226F
 * registration.scope[33]: finally, enclosing=32, filter=0x0, handler=0x402256
 * registration.scope[34]: finally, enclosing=33, filter=0x0, handler=0x403D26
 * registration.scope[35]: finally, enclosing=34, filter=0x0, handler=0x40224E
 * registration.scope[36]: except, enclosing=-2, filter=0x40230B, handler=0x402311
 * registration.scope[37]: finally, enclosing=36, filter=0x0, handler=0x402303
 * registration.scope[38]: finally, enclosing=37, filter=0x0, handler=0x4022E3
 * registration.scope[39]: except, enclosing=-2, filter=0x40239F, handler=0x4023A5
 * registration.scope[40]: finally, enclosing=39, filter=0x0, handler=0x40238D
 * registration.scope[41]: finally, enclosing=40, filter=0x0, handler=0x403D9F
 * registration.scope[42]: finally, enclosing=41, filter=0x0, handler=0x402385
 * registration.scope[43]: except, enclosing=-2, filter=0x40244B, handler=0x402451
 * registration.scope[44]: except, enclosing=43, filter=0x40241B, handler=0x40242B
 * registration.scope[45]: except, enclosing=-2, filter=0x4024CC, handler=0x4024E2
 * registration.scope[46]: except, enclosing=-2, filter=0x402571, handler=0x402577
 * registration.scope[47]: finally, enclosing=-2, filter=0x0, handler=0x40261D
 * registration.scope[48]: except, enclosing=-2, filter=0x4026CA, handler=0x4026D0
 * registration.scope[49]: except, enclosing=48, filter=0x40269E, handler=0x4026A4
 * registration.scope[50]: finally, enclosing=-2, filter=0x0, handler=0x4027A2
 * registration.scope[51]: finally, enclosing=50, filter=0x0, handler=0x402798
 * registration.scope[52]: finally, enclosing=-2, filter=0x0, handler=0x40280E
 * registration.scope[53]: finally, enclosing=-2, filter=0x0, handler=0x4028B2
 * registration.scope[54]: finally, enclosing=53, filter=0x0, handler=0x40288D
 * registration.scope[55]: finally, enclosing=-2, filter=0x0, handler=0x402952
 * registration.scope[56]: finally, enclosing=55, filter=0x0, handler=0x402948
 * registration.scope[57]: except, enclosing=-2, filter=0x4029E7, handler=0x4029ED
 * registration.scope[58]: finally, enclosing=-2, filter=0x0, handler=0x402A93
 * registration.scope[59]: except, enclosing=-2, filter=0x402B3A, handler=0x402B40
 * registration.scope[60]: except, enclosing=59, filter=0x402B0E, handler=0x402B14
 * registration.scope[61]: finally, enclosing=-2, filter=0x0, handler=0x402C0C
 * registration.scope[62]: finally, enclosing=61, filter=0x0, handler=0x402C02
 * registration.scope[63]: finally, enclosing=-2, filter=0x0, handler=0x402C4F
 * registration.scope[64]: finally, enclosing=-2, filter=0x0, handler=0x402CFC
 * registration.scope[65]: finally, enclosing=64, filter=0x0, handler=0x402CC4
 * registration.scope[66]: finally, enclosing=-2, filter=0x0, handler=0x402D77
 * registration.scope[67]: finally, enclosing=66, filter=0x0, handler=0x402D6D
 * registration.scope[68]: except, enclosing=-2, filter=0x402DDF, handler=0x402DE5
 * registration.scope[69]: finally, enclosing=-2, filter=0x0, handler=0x402E60
 * registration.scope[70]: except, enclosing=-2, filter=0x402EF7, handler=0x402EFD
 * registration.scope[71]: except, enclosing=70, filter=0x402ED5, handler=0x402EDB
 * registration.scope[72]: finally, enclosing=-2, filter=0x0, handler=0x402FBA
 * registration.scope[73]: finally, enclosing=72, filter=0x0, handler=0x402F83
 * registration.scope[74]: finally, enclosing=-2, filter=0x0, handler=0x403017
 * registration.scope[75]: finally, enclosing=-2, filter=0x0, handler=0x4030B7
 * registration.scope[76]: finally, enclosing=75, filter=0x0, handler=0x403092
 * registration.scope[77]: finally, enclosing=-2, filter=0x0, handler=0x403153
 * registration.scope[78]: finally, enclosing=77, filter=0x0, handler=0x403149
 * registration.scope[79]: finally, enclosing=-2, filter=0x0, handler=0x4031EC
 * registration.scope[80]: finally, enclosing=-2, filter=0x0, handler=0x403296
 * registration.scope[81]: finally, enclosing=-2, filter=0x0, handler=0x403315
 * registration.scope[82]: finally, enclosing=-2, filter=0x0, handler=0x4033E0
 * registration.scope[83]: finally, enclosing=82, filter=0x0, handler=0x4033A1
 * registration.scope[84]: finally, enclosing=-2, filter=0x0, handler=0x40349F
 * registration.scope[85]: finally, enclosing=84, filter=0x0, handler=0x403487
 * registration.scope[86]: except, enclosing=-2, filter=0x4034FD, handler=0x403501
 * registration.scope[87]: finally, enclosing=-2, filter=0x0, handler=0x403547
 * registration.scope[88]: finally, enclosing=-2, filter=0x0, handler=0x4035B7
 * registration.scope[89]: finally, enclosing=-2, filter=0x0, handler=0x4035E6
 * registration.scope[90]: except, enclosing=-2, filter=0x40365C, handler=0x403660
 * registration.scope[91]: except, enclosing=-2, filter=0x40368D, handler=0x403694
 * registration.scope[92]: except, enclosing=-2, filter=0x403728, handler=0x40372E
 * registration.scope[93]: except, enclosing=92, filter=0x4036F7, handler=0x4036FD
 * registration.scope[94]: except, enclosing=-2, filter=0x403824, handler=0x40382A
 * registration.scope[95]: except, enclosing=94, filter=0x4037FB, handler=0x403801
 * registration.scope[96]: except, enclosing=-2, filter=0x4038D2, handler=0x4038D8
 * registration.scope[97]: finally, enclosing=96, filter=0x0, handler=0x4038B7
 * registration.scope[98]: except, enclosing=-2, filter=0x403979, handler=0x40397F
 * registration.scope[99]: finally, enclosing=98, filter=0x0, handler=0x403963
 * registration.scope[100]: except, enclosing=-2, filter=0x403A14, handler=0x403A1A
 * registration.scope[101]: finally, enclosing=100, filter=0x0, handler=0x4039F7
 * registration.scope[102]: except, enclosing=-2, filter=0x403AC1, handler=0x403AC7
 * registration.scope[103]: finally, enclosing=102, filter=0x0, handler=0x403AA4
 * registration.scope[104]: except, enclosing=-2, filter=0x403B75, handler=0x403B7B
 * registration.scope[105]: finally, enclosing=104, filter=0x0, handler=0x403B3D
 * registration.scope[106]: finally, enclosing=104, filter=0x0, handler=0x403B66
 * registration.scope[107]: except, enclosing=-2, filter=0x403C32, handler=0x403C38
 * registration.scope[108]: finally, enclosing=107, filter=0x0, handler=0x403BF6
 * registration.scope[109]: finally, enclosing=107, filter=0x0, handler=0x403C26
 * registration.state_store[0]: store=0x40159B, end=0x4015A2, level=0, width=4
 * registration.state_store[1]: store=0x4015B1, end=0x4015B8, level=-2, width=4
 * registration.state_store[2]: store=0x401609, end=0x401610, level=1, width=4
 * registration.state_store[3]: store=0x401629, end=0x401630, level=-2, width=4
 * registration.state_store[4]: store=0x401667, end=0x40166E, level=2, width=4
 * registration.state_store[5]: store=0x401687, end=0x40168E, level=-2, width=4
 * registration.state_store[6]: store=0x4016A1, end=0x4016A8, level=-2, width=4
 * registration.state_store[7]: store=0x4016DF, end=0x4016E6, level=3, width=4
 * registration.state_store[8]: store=0x4016FF, end=0x401706, level=-2, width=4
 * registration.state_store[9]: store=0x401719, end=0x401720, level=-2, width=4
 * registration.state_store[10]: store=0x401757, end=0x40175E, level=4, width=4
 * registration.state_store[11]: store=0x40177F, end=0x401786, level=-2, width=4
 * registration.state_store[12]: store=0x4017BD, end=0x4017C4, level=5, width=4
 * registration.state_store[13]: store=0x4017C5, end=0x4017CC, level=6, width=4
 * registration.state_store[14]: store=0x4017EC, end=0x4017F3, level=5, width=4
 * registration.state_store[15]: store=0x401827, end=0x40182E, level=-2, width=4
 * registration.state_store[16]: store=0x401865, end=0x40186C, level=7, width=4
 * registration.state_store[17]: store=0x40186D, end=0x401874, level=8, width=4
 * registration.state_store[18]: store=0x40188C, end=0x401893, level=7, width=4
 * registration.state_store[19]: store=0x4018C7, end=0x4018CE, level=-2, width=4
 * registration.state_store[20]: store=0x401905, end=0x40190C, level=9, width=4
 * registration.state_store[21]: store=0x401921, end=0x401928, level=-2, width=4
 * registration.state_store[22]: store=0x40194D, end=0x401954, level=-2, width=4
 * registration.state_store[23]: store=0x40198B, end=0x401992, level=10, width=4
 * registration.state_store[24]: store=0x4019AA, end=0x4019B1, level=-2, width=4
 * registration.state_store[25]: store=0x4019D6, end=0x4019DD, level=-2, width=4
 * registration.state_store[26]: store=0x401A14, end=0x401A1B, level=11, width=4
 * registration.state_store[27]: store=0x401A2D, end=0x401A34, level=-2, width=4
 * registration.state_store[28]: store=0x401A59, end=0x401A60, level=-2, width=4
 * registration.state_store[29]: store=0x401A97, end=0x401A9E, level=12, width=4
 * registration.state_store[30]: store=0x401AAE, end=0x401AB5, level=-2, width=4
 * registration.state_store[31]: store=0x401ADA, end=0x401AE1, level=-2, width=4
 * registration.state_store[32]: store=0x401B18, end=0x401B1F, level=13, width=4
 * registration.state_store[33]: store=0x401B2D, end=0x401B34, level=-2, width=4
 * registration.state_store[34]: store=0x401B59, end=0x401B60, level=14, width=4
 * registration.state_store[35]: store=0x401B6B, end=0x401B72, level=-2, width=4
 * registration.state_store[36]: store=0x401BB8, end=0x401BBF, level=-2, width=4
 * registration.state_store[37]: store=0x401BBF, end=0x401BC6, level=-2, width=4
 * registration.state_store[38]: store=0x401BFD, end=0x401C04, level=15, width=4
 * registration.state_store[39]: store=0x401C15, end=0x401C1C, level=-2, width=4
 * registration.state_store[40]: store=0x401C41, end=0x401C48, level=16, width=4
 * registration.state_store[41]: store=0x401C53, end=0x401C5A, level=-2, width=4
 * registration.state_store[42]: store=0x401CA0, end=0x401CA7, level=-2, width=4
 * registration.state_store[43]: store=0x401CA7, end=0x401CAE, level=-2, width=4
 * registration.state_store[44]: store=0x401CE5, end=0x401CEC, level=17, width=4
 * registration.state_store[45]: store=0x401CED, end=0x401CF4, level=18, width=4
 * registration.state_store[46]: store=0x401D02, end=0x401D09, level=17, width=4
 * registration.state_store[47]: store=0x401D0A, end=0x401D11, level=-2, width=4
 * registration.state_store[48]: store=0x401D8A, end=0x401D91, level=19, width=4
 * registration.state_store[49]: store=0x401D92, end=0x401D99, level=20, width=4
 * registration.state_store[50]: store=0x401DA2, end=0x401DA9, level=19, width=4
 * registration.state_store[51]: store=0x401E10, end=0x401E17, level=21, width=4
 * registration.state_store[52]: store=0x401E18, end=0x401E1F, level=22, width=4
 * registration.state_store[53]: store=0x401E20, end=0x401E27, level=23, width=4
 * registration.state_store[54]: store=0x401E3C, end=0x401E43, level=22, width=4
 * registration.state_store[55]: store=0x401E44, end=0x401E4B, level=21, width=4
 * registration.state_store[56]: store=0x401E51, end=0x401E58, level=-2, width=4
 * registration.state_store[57]: store=0x401EC9, end=0x401ED0, level=24, width=4
 * registration.state_store[58]: store=0x401ED1, end=0x401ED8, level=25, width=4
 * registration.state_store[59]: store=0x401EE1, end=0x401EE8, level=24, width=4
 * registration.state_store[60]: store=0x401EFA, end=0x401F01, level=24, width=4
 * registration.state_store[61]: store=0x401F02, end=0x401F09, level=-2, width=4
 * registration.state_store[62]: store=0x401F4D, end=0x401F54, level=26, width=4
 * registration.state_store[63]: store=0x401F6D, end=0x401F74, level=-2, width=4
 * registration.state_store[64]: store=0x401FB8, end=0x401FBF, level=27, width=4
 * registration.state_store[65]: store=0x4021FF, end=0x402206, level=32, width=4
 * registration.state_store[66]: store=0x402207, end=0x40220E, level=33, width=4
 * registration.state_store[67]: store=0x40220F, end=0x402216, level=34, width=4
 * registration.state_store[68]: store=0x402217, end=0x40221E, level=35, width=4
 * registration.state_store[69]: store=0x402230, end=0x402237, level=34, width=4
 * registration.state_store[70]: store=0x40223D, end=0x402244, level=33, width=4
 * registration.state_store[71]: store=0x4022EC, end=0x4022F3, level=36, width=4
 * registration.state_store[72]: store=0x402396, end=0x40239D, level=-2, width=4
 * registration.state_store[73]: store=0x4023AF, end=0x4023B6, level=-2, width=4
 * registration.state_store[74]: store=0x4023F6, end=0x4023FD, level=43, width=4
 * registration.state_store[75]: store=0x4023FE, end=0x402405, level=44, width=4
 * registration.state_store[76]: store=0x402437, end=0x40243E, level=43, width=4
 * registration.state_store[77]: store=0x40243F, end=0x402446, level=-2, width=4
 * registration.state_store[78]: store=0x40245D, end=0x402464, level=-2, width=4
 * registration.state_store[79]: store=0x40249B, end=0x4024A2, level=45, width=4
 * registration.state_store[80]: store=0x4024C0, end=0x4024C7, level=-2, width=4
 * registration.state_store[81]: store=0x4024EC, end=0x4024F3, level=-2, width=4
 * registration.state_store[82]: store=0x40254A, end=0x402551, level=46, width=4
 * registration.state_store[83]: store=0x402557, end=0x40255E, level=-2, width=4
 * registration.state_store[84]: store=0x402568, end=0x40256F, level=-2, width=4
 * registration.state_store[85]: store=0x402580, end=0x402587, level=-2, width=4
 * registration.state_store[86]: store=0x4025DA, end=0x4025E1, level=47, width=4
 * registration.state_store[87]: store=0x402604, end=0x40260B, level=-2, width=4
 * registration.state_store[88]: store=0x40266F, end=0x402676, level=48, width=4
 * registration.state_store[89]: store=0x402677, end=0x40267E, level=49, width=4
 * registration.state_store[90]: store=0x402684, end=0x40268B, level=-2, width=4
 * registration.state_store[91]: store=0x402695, end=0x40269C, level=48, width=4
 * registration.state_store[92]: store=0x4026B0, end=0x4026B7, level=48, width=4
 * registration.state_store[93]: store=0x4026C1, end=0x4026C8, level=-2, width=4
 * registration.state_store[94]: store=0x4026D9, end=0x4026E0, level=-2, width=4
 * registration.state_store[95]: store=0x402736, end=0x40273D, level=50, width=4
 * registration.state_store[96]: store=0x40273E, end=0x402745, level=51, width=4
 * registration.state_store[97]: store=0x402768, end=0x40276F, level=50, width=4
 * registration.state_store[98]: store=0x40277B, end=0x402782, level=-2, width=4
 * registration.state_store[99]: store=0x4027EF, end=0x4027F6, level=52, width=4
 * registration.state_store[100]: store=0x402800, end=0x402807, level=-2, width=4
 * registration.state_store[101]: store=0x402866, end=0x40286D, level=53, width=4
 * registration.state_store[102]: store=0x40286E, end=0x402875, level=54, width=4
 * registration.state_store[103]: store=0x40287F, end=0x402886, level=53, width=4
 * registration.state_store[104]: store=0x40290E, end=0x402915, level=55, width=4
 * registration.state_store[105]: store=0x402916, end=0x40291D, level=56, width=4
 * registration.state_store[106]: store=0x402927, end=0x40292E, level=55, width=4
 * registration.state_store[107]: store=0x40293A, end=0x402941, level=-2, width=4
 * registration.state_store[108]: store=0x4029AB, end=0x4029B2, level=57, width=4
 * registration.state_store[109]: store=0x4029B8, end=0x4029BF, level=-2, width=4
 * registration.state_store[110]: store=0x4029DE, end=0x4029E5, level=-2, width=4
 * registration.state_store[111]: store=0x4029F6, end=0x4029FD, level=-2, width=4
 * registration.state_store[112]: store=0x402A3C, end=0x402A43, level=58, width=4
 * registration.state_store[113]: store=0x402A7B, end=0x402A82, level=-2, width=4
 * registration.state_store[114]: store=0x402ACC, end=0x402AD3, level=59, width=4
 * registration.state_store[115]: store=0x402AD4, end=0x402ADB, level=60, width=4
 * registration.state_store[116]: store=0x402AE1, end=0x402AE8, level=-2, width=4
 * registration.state_store[117]: store=0x402B05, end=0x402B0C, level=59, width=4
 * registration.state_store[118]: store=0x402B20, end=0x402B27, level=59, width=4
 * registration.state_store[119]: store=0x402B31, end=0x402B38, level=-2, width=4
 * registration.state_store[120]: store=0x402B49, end=0x402B50, level=-2, width=4
 * registration.state_store[121]: store=0x402B8C, end=0x402B93, level=61, width=4
 * registration.state_store[122]: store=0x402B94, end=0x402B9B, level=62, width=4
 * registration.state_store[123]: store=0x402BD3, end=0x402BDA, level=61, width=4
 * registration.state_store[124]: store=0x402BE6, end=0x402BED, level=-2, width=4
 * registration.state_store[125]: store=0x402C39, end=0x402C40, level=63, width=4
 * registration.state_store[126]: store=0x402C41, end=0x402C48, level=-2, width=4
 * registration.state_store[127]: store=0x402C9B, end=0x402CA2, level=64, width=4
 * registration.state_store[128]: store=0x402CA3, end=0x402CAA, level=65, width=4
 * registration.state_store[129]: store=0x402CB6, end=0x402CBD, level=64, width=4
 * registration.state_store[130]: store=0x402D3C, end=0x402D43, level=66, width=4
 * registration.state_store[131]: store=0x402D44, end=0x402D4B, level=67, width=4
 * registration.state_store[132]: store=0x402D4C, end=0x402D53, level=66, width=4
 * registration.state_store[133]: store=0x402D5F, end=0x402D66, level=-2, width=4
 * registration.state_store[134]: store=0x402DCB, end=0x402DD2, level=68, width=4
 * registration.state_store[135]: store=0x402DD3, end=0x402DDA, level=-2, width=4
 * registration.state_store[136]: store=0x402DEB, end=0x402DF2, level=-2, width=4
 * registration.state_store[137]: store=0x402E40, end=0x402E47, level=69, width=4
 * registration.state_store[138]: store=0x402EB9, end=0x402EC0, level=70, width=4
 * registration.state_store[139]: store=0x402EC1, end=0x402EC8, level=71, width=4
 * registration.state_store[140]: store=0x402EC9, end=0x402ED0, level=-2, width=4
 * registration.state_store[141]: store=0x402EE7, end=0x402EEE, level=70, width=4
 * registration.state_store[142]: store=0x402F06, end=0x402F0D, level=-2, width=4
 * registration.state_store[143]: store=0x402F5B, end=0x402F62, level=72, width=4
 * registration.state_store[144]: store=0x402F63, end=0x402F6A, level=73, width=4
 * registration.state_store[145]: store=0x402F94, end=0x402F9B, level=-2, width=4
 * registration.state_store[146]: store=0x402FF9, end=0x403000, level=74, width=4
 * registration.state_store[147]: store=0x403009, end=0x403010, level=-2, width=4
 * registration.state_store[148]: store=0x40306C, end=0x403073, level=75, width=4
 * registration.state_store[149]: store=0x403074, end=0x40307B, level=76, width=4
 * registration.state_store[150]: store=0x403084, end=0x40308B, level=75, width=4
 * registration.state_store[151]: store=0x403110, end=0x403117, level=77, width=4
 * registration.state_store[152]: store=0x403118, end=0x40311F, level=78, width=4
 * registration.state_store[153]: store=0x403128, end=0x40312F, level=77, width=4
 * registration.state_store[154]: store=0x40313B, end=0x403142, level=-2, width=4
 * registration.state_store[155]: store=0x40319E, end=0x4031A5, level=79, width=4
 * registration.state_store[156]: store=0x4031C4, end=0x4031CB, level=-2, width=4
 * registration.state_store[157]: store=0x40321E, end=0x403225, level=80, width=4
 * registration.state_store[158]: store=0x403259, end=0x403260, level=-2, width=4
 * registration.state_store[159]: store=0x4032C8, end=0x4032CF, level=81, width=4
 * registration.state_store[160]: store=0x4032ED, end=0x4032F4, level=-2, width=4
 * registration.state_store[161]: store=0x403347, end=0x40334E, level=82, width=4
 * registration.state_store[162]: store=0x403356, end=0x40335D, level=83, width=4
 * registration.state_store[163]: store=0x40337C, end=0x403383, level=82, width=4
 * registration.state_store[164]: store=0x4033B8, end=0x4033BF, level=-2, width=4
 * registration.state_store[165]: store=0x403412, end=0x403419, level=84, width=4
 * registration.state_store[166]: store=0x403421, end=0x403428, level=85, width=4
 * registration.state_store[167]: store=0x403447, end=0x40344E, level=84, width=4
 * registration.state_store[168]: store=0x40345F, end=0x403466, level=-2, width=4
 * registration.state_store[169]: store=0x403495, end=0x40349C, level=84, width=4
 * registration.state_store[170]: store=0x4034D1, end=0x4034D8, level=86, width=4
 * registration.state_store[171]: store=0x4034F1, end=0x4034F8, level=-2, width=4
 * registration.state_store[172]: store=0x403505, end=0x40350C, level=87, width=4
 * registration.state_store[173]: store=0x403518, end=0x40351F, level=-2, width=4
 * registration.state_store[174]: store=0x40352B, end=0x403532, level=-2, width=4
 * registration.state_store[175]: store=0x403579, end=0x403580, level=88, width=4
 * registration.state_store[176]: store=0x40358F, end=0x403596, level=-2, width=4
 * registration.state_store[177]: store=0x4035BE, end=0x4035C5, level=89, width=4
 * registration.state_store[178]: store=0x4035D1, end=0x4035D8, level=-2, width=4
 * registration.state_store[179]: store=0x403630, end=0x403637, level=90, width=4
 * registration.state_store[180]: store=0x403650, end=0x403657, level=-2, width=4
 * registration.state_store[181]: store=0x403664, end=0x40366B, level=91, width=4
 * registration.state_store[182]: store=0x403681, end=0x403688, level=-2, width=4
 * registration.state_store[183]: store=0x4036A0, end=0x4036A7, level=-2, width=4
 * registration.state_store[184]: store=0x4036A7, end=0x4036AE, level=-2, width=4
 * registration.state_store[185]: store=0x4036E5, end=0x4036EC, level=92, width=4
 * registration.state_store[186]: store=0x4036ED, end=0x4036F4, level=93, width=4
 * registration.state_store[187]: store=0x403703, end=0x40370A, level=92, width=4
 * registration.state_store[188]: store=0x40371C, end=0x403723, level=-2, width=4
 * registration.state_store[189]: store=0x40373A, end=0x403741, level=-2, width=4
 * registration.state_store[190]: store=0x4037AC, end=0x4037B3, level=94, width=4
 * registration.state_store[191]: store=0x4037CF, end=0x4037D6, level=95, width=4
 * registration.state_store[192]: store=0x4037F2, end=0x4037F9, level=94, width=4
 * registration.state_store[193]: store=0x40380D, end=0x403814, level=94, width=4
 * registration.state_store[194]: store=0x40381B, end=0x403822, level=-2, width=4
 * registration.state_store[195]: store=0x403834, end=0x40383B, level=-2, width=4
 * registration.state_store[196]: store=0x403886, end=0x40388D, level=96, width=4
 * registration.state_store[197]: store=0x40388E, end=0x403895, level=97, width=4
 * registration.state_store[198]: store=0x40389E, end=0x4038A5, level=96, width=4
 * registration.state_store[199]: store=0x4038AB, end=0x4038B2, level=-2, width=4
 * registration.state_store[200]: store=0x4038E4, end=0x4038EB, level=-2, width=4
 * registration.state_store[201]: store=0x403922, end=0x403929, level=98, width=4
 * registration.state_store[202]: store=0x40392A, end=0x403931, level=99, width=4
 * registration.state_store[203]: store=0x40394A, end=0x403951, level=98, width=4
 * registration.state_store[204]: store=0x403957, end=0x40395E, level=-2, width=4
 * registration.state_store[205]: store=0x40398B, end=0x403992, level=-2, width=4
 * registration.state_store[206]: store=0x4039C9, end=0x4039D0, level=100, width=4
 * registration.state_store[207]: store=0x4039D1, end=0x4039D8, level=101, width=4
 * registration.state_store[208]: store=0x4039E1, end=0x4039E8, level=100, width=4
 * registration.state_store[209]: store=0x4039EE, end=0x4039F5, level=-2, width=4
 * registration.state_store[210]: store=0x403A26, end=0x403A2D, level=-2, width=4
 * registration.state_store[211]: store=0x403A67, end=0x403A6E, level=102, width=4
 * registration.state_store[212]: store=0x403A6F, end=0x403A76, level=103, width=4
 * registration.state_store[213]: store=0x403A8E, end=0x403A95, level=102, width=4
 * registration.state_store[214]: store=0x403A9B, end=0x403AA2, level=-2, width=4
 * registration.state_store[215]: store=0x403AD3, end=0x403ADA, level=-2, width=4
 * registration.state_store[216]: store=0x403B0D, end=0x403B14, level=104, width=4
 * registration.state_store[217]: store=0x403B15, end=0x403B1C, level=105, width=4
 * registration.state_store[218]: store=0x403B24, end=0x403B2B, level=104, width=4
 * registration.state_store[219]: store=0x403B31, end=0x403B38, level=-2, width=4
 * registration.state_store[220]: store=0x403B41, end=0x403B48, level=106, width=4
 * registration.state_store[221]: store=0x403B4E, end=0x403B55, level=104, width=4
 * registration.state_store[222]: store=0x403B85, end=0x403B8C, level=-2, width=4
 * registration.state_store[223]: store=0x403BBC, end=0x403BC3, level=107, width=4
 * registration.state_store[224]: store=0x403BC4, end=0x403BCB, level=108, width=4
 * registration.state_store[225]: store=0x403BDD, end=0x403BE4, level=107, width=4
 * registration.state_store[226]: store=0x403BEA, end=0x403BF1, level=-2, width=4
 * registration.state_store[227]: store=0x403BF7, end=0x403BFE, level=109, width=4
 * registration.state_store[228]: store=0x403C04, end=0x403C0B, level=107, width=4
 * registration.state_store[229]: store=0x403C42, end=0x403C49, level=-2, width=4
 * registration.state_store[230]: store=0x403CA6, end=0x403CAD, level=28, width=4
 * registration.state_store[231]: store=0x403CB5, end=0x403CBC, level=-2, width=4
 * registration.state_store[232]: store=0x403CE8, end=0x403CEF, level=30, width=4
 * registration.state_store[233]: store=0x403CF0, end=0x403CF7, level=31, width=4
 * registration.state_store[234]: store=0x403D0C, end=0x403D13, level=30, width=4
 * registration.state_store[235]: store=0x403D39, end=0x403D40, level=36, width=4
 * registration.state_store[236]: store=0x403D41, end=0x403D48, level=37, width=4
 * registration.state_store[237]: store=0x403D49, end=0x403D50, level=38, width=4
 * registration.state_store[238]: store=0x403D61, end=0x403D68, level=39, width=4
 * registration.state_store[239]: store=0x403D69, end=0x403D70, level=40, width=4
 * registration.state_store[240]: store=0x403D71, end=0x403D78, level=41, width=4
 * registration.state_store[241]: store=0x403D79, end=0x403D80, level=42, width=4
 * registration.state_store[242]: store=0x403D91, end=0x403D98, level=40, width=4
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
int32_t sub_401530(void) {
    struct frame_401530 {
        int32_t var_m110;
        int32_t var_m10C;
        uint32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        uint32_t var_mFC;
        int32_t var_mF8;
        uint8_t var_mF4[8];
        uint8_t var_mEC[16];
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
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
    int64_t t195;
    int64_t t195_2;
    int32_t t223;
    int32_t t58_110;
    uint32_t t58_20;
    uint32_t t58_202;
    uint32_t t58_203;
    uint32_t t58_212;
    uint32_t t58_216;
    uint32_t t58_24;
    int32_t t58_249;
    int32_t t58_253;
    int32_t t58_256;
    int32_t t58_263;
    int32_t t58_266;
    int32_t t58_271;
    int32_t t58_277;
    int32_t t58_28;
    uint32_t t58_283;
    uint32_t t58_289;
    uint32_t t58_291;
    uint32_t t58_293;
    uint32_t t58_295;
    uint32_t t58_297;
    uint32_t t58_30;
    uint32_t t58_303;
    uint32_t t58_309;
    uint32_t t58_31;
    uint32_t t58_314;
    int32_t t58_329;
    int32_t t58_330;
    int32_t t58_334;
    int32_t t58_337;
    int32_t t58_338;
    int32_t t58_35;
    uint32_t t58_350;
    int32_t t58_351;
    uint32_t t58_352;
    uint32_t t58_358;
    uint32_t t58_359;
    int32_t t58_361;
    uint32_t t58_364;
    uint32_t t58_365;
    uint32_t t58_371;
    uint32_t t58_372;
    int32_t t58_374;
    uint32_t t58_376;
    uint32_t t58_377;
    uint32_t t58_379;
    uint32_t t58_383;
    uint32_t t58_6;
    int32_t t58_80;
    int32_t t58_96;
    uint32_t v103;
    int32_t v104;
    int32_t v11;
    uint32_t v114;
    int32_t v115;
    uint32_t v127;
    int32_t v128;
    int32_t v129;
    uint32_t v13;
    uint32_t v143;
    int32_t v144;
    int32_t v145;
    int32_t v155;
    int32_t v173;
    int32_t v179;
    int32_t v188;
    int32_t v196;
    uint32_t v207;
    uint32_t v218;
    uint32_t v230;
    int32_t v232;
    uint32_t v251;
    int32_t v252;
    uint32_t v253;
    uint32_t v26;
    int32_t v265;
    int32_t v27;
    uint32_t v276;
    int32_t v277;
    uint32_t v278;
    uint32_t v291;
    int32_t v292;
    uint32_t v298;
    uint32_t v302;
    uint32_t v312;
    int32_t v313;
    uint32_t v317;
    uint32_t v324;
    uint32_t v330;
    int32_t v331;
    uint32_t v341;
    int32_t v342;
    uint32_t v350;
    int32_t v351;
    uint32_t v352;
    int8_t v353;
    uint32_t v356;
    uint32_t v357;
    int32_t v358;
    uint32_t v360;
    int32_t v361;
    uint32_t v362;
    uint32_t v363;
    uint32_t v367;
    uint32_t v368;
    uint32_t v369;
    int8_t v370;
    uint32_t v374;
    int32_t v375;
    uint32_t v376;
    uint32_t v380;
    int32_t v381;
    uint32_t v382;
    int8_t v383;
    uint32_t v386;
    uint32_t v387;
    int32_t v388;
    uint32_t v390;
    uint32_t v391;
    uint32_t v392;
    int32_t v393;
    uint32_t v395;
    int32_t v396;
    uint32_t v397;
    uint32_t v398;
    uint32_t v40;
    uint32_t v402;
    uint32_t v403;
    int8_t v404;
    int32_t v41;
    uint32_t v411;
    int32_t v412;
    uint32_t v413;
    uint32_t v417;
    int32_t v418;
    uint32_t v419;
    int8_t v420;
    uint32_t v425;
    uint32_t v429;
    uint32_t v430;
    int8_t v431;
    uint32_t v437;
    uint32_t v441;
    uint32_t v442;
    int8_t v443;
    uint32_t v450;
    int32_t v454;
    int32_t v455;
    uint32_t v456;
    uint32_t v457;
    int8_t v458;
    uint32_t v461;
    uint32_t v462;
    uint32_t v464;
    uint32_t v465;
    int32_t v466;
    uint32_t v47;
    uint32_t v470;
    int32_t v471;
    uint32_t v472;
    uint32_t v473;
    int8_t v474;
    uint32_t v476;
    uint32_t v478;
    int32_t v479;
    int32_t v48;
    uint32_t v484;
    int32_t v485;
    uint32_t v486;
    int8_t v487;
    uint32_t v490;
    uint32_t v491;
    int32_t v492;
    uint32_t v494;
    uint32_t v495;
    uint32_t v496;
    uint32_t v497;
    uint32_t v499;
    uint32_t v50;
    int32_t v500;
    uint32_t v504;
    uint32_t v505;
    uint32_t v506;
    int8_t v507;
    uint32_t v511;
    uint32_t v512;
    int32_t v513;
    uint32_t v519;
    int32_t v525;
    uint32_t v534;
    int32_t v538;
    uint32_t v540;
    int32_t v542;
    int32_t v546;
    int32_t v549;
    int32_t v552;
    uint32_t v554;
    uint32_t v555;
    uint32_t v556;
    uint32_t v557;
    int32_t v559;
    int32_t v563;
    int32_t v567;
    int32_t v570;
    uint32_t v572;
    int32_t v574;
    int32_t v578;
    int32_t v582;
    int32_t v586;
    uint32_t v590;
    int32_t v592;
    int32_t v597;
    int32_t v600;
    uint32_t v604;
    int32_t v605;
    uint32_t v606;
    int32_t v607;
    uint32_t v608;
    int32_t v609;
    uint32_t v611;
    int32_t v613;
    int32_t v619;
    int32_t v625;
    uint32_t v627;
    int32_t v628;
    int32_t v63;
    uint32_t v630;
    int32_t v632;
    int32_t v636;
    int32_t v64;
    int32_t v641;
    int32_t v654;
    int32_t v663;
    uint32_t v684;
    int32_t v685;
    int32_t v686;
    uint32_t v698;
    int32_t v699;
    int32_t v7;
    _BitInt(80) v718;
    _BitInt(80) v719;
    int32_t v72;
    int32_t v720;
    int32_t v721;
    uint32_t v723;
    int32_t v724;
    int32_t v725;
    uint32_t v727;
    int32_t v73;
    uint32_t v743;
    int32_t v744;
    uint32_t v763;
    int32_t v764;
    int32_t v771;
    int32_t v772;
    int32_t v773;
    uint32_t v775;
    int32_t v782;
    int32_t v783;
    int32_t v784;
    uint32_t v786;
    uint32_t v796;
    int32_t v797;
    uint32_t v817;
    int32_t v818;
    uint32_t v82;
    int32_t v83;
    uint32_t v93;
    int32_t v94;

    stack_storage->var_m10 = 1;
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"Start of exception test\n";
    sub_403DC0((int32_t)(uintptr_t)("Start of exception test\n"));
    stack_storage->var_m14 = 0;
    stack_storage->var_m18 = (uintptr_t)&stack_storage->var_m8;
    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"    test1...";
    sub_403DC0((int32_t)(uintptr_t)("    test1..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m24 = 1;
        stack_storage->var_m8 = 1;
        __asm { fwait };
        stack_storage->var_m24 = 0;
    } __finally {
        /* finally handler @ 0x4015D9 */
        t58_6 = stack_storage->var_m8;
        if (stack_storage->var_m24 == 0) {
            stack_storage->var_m8 = t58_6 + 1;
        }
    }
    v7 = (int32_t)stack_storage->var_m8;
    if (v7 != 2) {
        *(int32_t *)&stack_storage->var_mF4[4] = v7;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test2...";
    sub_403DC0((int32_t)(uintptr_t)("    test2..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        __asm { fwait };
        v11 = 1;
    } __except ((int32_t)stack_storage->var_m8) {
        v13 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v13;
        v11 = v13;
    }
    if (v11 != 1) {
        *(int32_t *)&stack_storage->var_mF4[4] = v11;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test3...";
    sub_403DC0((int32_t)(uintptr_t)("    test3..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 0xFFFFFFFF;
        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
        *(uint32_t *)&stack_storage->var_mF4 = 0;
        stack_storage->var_mF8 = 0;
        stack_storage->var_mFC = 0xC0000095;
        RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m8) {
        v26 = stack_storage->var_m8 - 1;
        stack_storage->var_m8 = v26;
        v27 = v26;
        goto L_4016A8;
    }
    v27 = (int32_t)stack_storage->var_m8;
L_4016A8:
    ;
    if (v27 != 0xFFFFFFFF) {
        *(int32_t *)&stack_storage->var_mF4[4] = v27;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test4...";
    sub_403DC0((int32_t)(uintptr_t)("    test4..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
        *(uint32_t *)&stack_storage->var_mF4 = 0;
        stack_storage->var_mF8 = 0;
        stack_storage->var_mFC = 0xC0000095;
        RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m8) {
        v40 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v40;
        v41 = v40;
        goto L_401720;
    }
    v41 = (int32_t)stack_storage->var_m8;
L_401720:
    ;
    if (v41 != 2) {
        *(int32_t *)&stack_storage->var_mF4[4] = v41;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test5...";
    sub_403DC0((int32_t)(uintptr_t)("    test5..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        t58_20 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
        v47 = t58_20 + 1;
        stack_storage->var_m8 = v47;
        __asm { fwait };
        v48 = v47;
    } __except ((int32_t)stack_storage->var_m8) {
        v50 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v50;
        v48 = v50;
    }
    if (v48 != 2) {
        *(int32_t *)&stack_storage->var_mF4[4] = v48;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test6...";
    sub_403DC0((int32_t)(uintptr_t)("    test6..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m28 = 1;
            stack_storage->var_m8 = 1;
            *(uint32_t *)&stack_storage->var_mF4[4] = 0;
            *(uint32_t *)&stack_storage->var_mF4 = 0;
            stack_storage->var_mF8 = 0;
            stack_storage->var_mFC = 0xC0000095;
            RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
            __asm { fwait };
            stack_storage->var_m28 = 0;
        } __finally {
            /* finally handler @ 0x401802 */
            t58_24 = stack_storage->var_m8;
            if (stack_storage->var_m28) {
                stack_storage->var_m8 = t58_24 + 1;
            }
        }
        v63 = (int32_t)stack_storage->var_m8;
        __asm { fwait };
        v64 = v63;
    } __except ((int32_t)stack_storage->var_m8) {
        t58_28 = (int32_t)stack_storage->var_m8;
        if (t58_28 != 2) {
            v64 = t58_28;
        } else {
            stack_storage->var_m8 = 3;
            v64 = 3;
        }
    }
    if (v64 != 3) {
        *(int32_t *)&stack_storage->var_mF4[4] = v64;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test7...";
    sub_403DC0((int32_t)(uintptr_t)("    test7..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m2C = 1;
            stack_storage->var_m8 = 1;
            t58_30 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
            stack_storage->var_m8 = t58_30 + 1;
            __asm { fwait };
            stack_storage->var_m2C = 0;
        } __finally {
            /* finally handler @ 0x4018A2 */
            t58_31 = stack_storage->var_m8;
            if (stack_storage->var_m2C) {
                stack_storage->var_m8 = t58_31 + 1;
            }
        }
        v72 = (int32_t)stack_storage->var_m8;
        __asm { fwait };
        v73 = v72;
    } __except ((int32_t)stack_storage->var_m8) {
        t58_35 = (int32_t)stack_storage->var_m8;
        if (t58_35 != 2) {
            v73 = t58_35;
        } else {
            stack_storage->var_m8 = 3;
            v73 = 3;
        }
    }
    if (v73 != 3) {
        *(int32_t *)&stack_storage->var_mF4[4] = v73;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test8...";
    sub_403DC0((int32_t)(uintptr_t)("    test8..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)&stack_storage->var_mF4[4] = 0xC0000005;
        sub_401440(0xC0000005);
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        v82 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v82;
        v83 = v82;
        goto L_401954;
    }
    v83 = (int32_t)stack_storage->var_m8;
L_401954:
    ;
    if (v83 != 2) {
        *(int32_t *)&stack_storage->var_mF4[4] = v83;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test9...";
    sub_403DC0((int32_t)(uintptr_t)("    test9..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
        *(uint32_t *)&stack_storage->var_mF4 = 0;
        stack_storage->var_mF8 = (uintptr_t)&stack_storage->var_m8;
        sub_401460((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8), (void*)(uintptr_t)(0), 0);
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        v93 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v93;
        v94 = v93;
        goto L_4019DD;
    }
    v94 = (int32_t)stack_storage->var_m8;
L_4019DD:
    ;
    if (v94 != 2) {
        *(int32_t *)&stack_storage->var_mF4[4] = v94;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test10...";
    sub_403DC0((int32_t)(uintptr_t)("    test10..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)&stack_storage->var_m8;
        *(uint32_t *)&stack_storage->var_mF4 = 0xC0000005;
        sub_4010C0(0xC0000005, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        v103 = stack_storage->var_m8 - 1;
        stack_storage->var_m8 = v103;
        v104 = v103;
        goto L_401A60;
    }
    v104 = (int32_t)stack_storage->var_m8;
L_401A60:
    ;
    if (v104 != 0x62) {
        *(int32_t *)&stack_storage->var_mF4[4] = v104;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test11...";
    sub_403DC0((int32_t)(uintptr_t)("    test11..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)&stack_storage->var_m8;
        *(uint32_t *)&stack_storage->var_mF4 = 0;
        stack_storage->var_mF8 = (uintptr_t)&stack_storage->var_m8;
        sub_401140((uintptr_t)&stack_storage->var_m8, 0, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        v114 = stack_storage->var_m8 - 1;
        stack_storage->var_m8 = v114;
        v115 = v114;
        goto L_401AE1;
    }
    v115 = (int32_t)stack_storage->var_m8;
L_401AE1:
    ;
    if (v115 != 0x62) {
        *(int32_t *)&stack_storage->var_mF4[4] = v115;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test12...";
    sub_403DC0((int32_t)(uintptr_t)("    test12..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)&stack_storage->var_mF4[4] = 0xC0000005;
        sub_401440(0xC0000005);
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        __asm { fwait };
        __try {
            *(uint32_t *)&stack_storage->var_mF4[4] = 0;
            sub_401440(0);
            __asm { fwait };
        } __except (GetExceptionCode() == 0) {
            t58_80 = (int32_t)stack_storage->var_m8;
            if (t58_80 != 1) {
                *(int32_t *)&stack_storage->var_mF4[4] = t58_80;
                *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
            } else {
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded...";
                sub_403DC0((int32_t)(uintptr_t)("succeeded..."));
            }
            v127 = stack_storage->var_m8 + 1;
            stack_storage->var_m8 = v127;
            v128 = v127;
            goto L_401BBF;
        }
        v128 = (int32_t)stack_storage->var_m8;
L_401BBF:
        ;
        v129 = v128;
        goto L_401BC6;
    }
    v129 = (int32_t)stack_storage->var_m8;
L_401BC6:
    ;
    if (v129 != 2) {
        *(int32_t *)&stack_storage->var_mF4[4] = v129;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test13...";
    sub_403DC0((int32_t)(uintptr_t)("    test13..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
        *(uint32_t *)&stack_storage->var_mF4 = 0;
        stack_storage->var_mF8 = (uintptr_t)&stack_storage->var_m8;
        sub_401460((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8), (void*)(uintptr_t)(0), 0);
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        __asm { fwait };
        __try {
            *(uint32_t *)&stack_storage->var_mF4[4] = 0;
            sub_401440(0);
            __asm { fwait };
        } __except (GetExceptionCode() == 0) {
            t58_96 = (int32_t)stack_storage->var_m8;
            if (t58_96 != 1) {
                *(int32_t *)&stack_storage->var_mF4[4] = t58_96;
                *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
            } else {
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded...";
                sub_403DC0((int32_t)(uintptr_t)("succeeded..."));
            }
            v143 = stack_storage->var_m8 + 1;
            stack_storage->var_m8 = v143;
            v144 = v143;
            goto L_401CA7;
        }
        v144 = (int32_t)stack_storage->var_m8;
L_401CA7:
        ;
        v145 = v144;
        goto L_401CAE;
    }
    v145 = (int32_t)stack_storage->var_m8;
L_401CAE:
    ;
    if (v145 != 2) {
        *(int32_t *)&stack_storage->var_mF4[4] = v145;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test14...";
    sub_403DC0((int32_t)(uintptr_t)("    test14..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)&stack_storage->var_mF4[4] = 0xC0000005;
            sub_401440(0xC0000005);
            __asm { fwait };
        } __except (GetExceptionCode() == 0xC0000005) {
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            __asm { fwait };
            goto L_401D5B;
        }
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401D60 */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v155 = (int32_t)stack_storage->var_m8;
    while (1) {
        if (v155 != 2) {
            *(int32_t *)&stack_storage->var_mF4[4] = v155;
            *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
            sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
            break;
        }
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
        break;
L_401D5B:
        ;
        v155 = (int32_t)stack_storage->var_m8;
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test15...";
    sub_403DC0((int32_t)(uintptr_t)("    test15..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_401DBC;
        #endif
        __try {
            stack_storage->var_m8 = 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x401DB0 */
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_401DBC;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_401DBC:
        __asm { fwait };
        goto L_401DCB;
    } __finally {
        /* finally handler @ 0x401DE6 */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
L_401DCB:
    ;
    t58_110 = (int32_t)stack_storage->var_m8;
    if (t58_110 != 3) {
        *(int32_t *)&stack_storage->var_mF4[4] = t58_110;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test16...";
    sub_403DC0((int32_t)(uintptr_t)("    test16..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            __asm { fwait };
            __try {
                stack_storage->var_m8 = 1;
                *(uint32_t *)&stack_storage->var_mF4[4] = 0xC0000095;
                sub_401440(0xC0000095);
                __asm { fwait };
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                stack_storage->var_m8 = stack_storage->var_m8 + 1;
                __asm { fwait };
                goto L_401E92;
            }
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x401E97 */
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
        }
        while (1) {
            __asm { fwait };
            __leave;
L_401E92:
            ;
        }
    } __finally {
        /* finally handler @ 0x401E9F */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v173 = (int32_t)stack_storage->var_m8;
    if (v173 != 4) {
        *(int32_t *)&stack_storage->var_mF4[4] = v173;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test17...";
    sub_403DC0((int32_t)(uintptr_t)("    test17..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_401EF6;
        #endif
        __try {
            stack_storage->var_m8 = 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x401EEF */
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_401EF6;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_401EF6:
        ;
        __asm { fwait };
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401F23 */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v179 = (int32_t)stack_storage->var_m8;
    if (v179 != 3) {
        *(int32_t *)&stack_storage->var_mF4[4] = v179;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test18...";
    sub_403DC0((int32_t)(uintptr_t)("    test18..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)&stack_storage->var_m8;
        *(uint32_t *)&stack_storage->var_mF4 = 0xC0000005;
        sub_401270(0xC0000005, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401F8E */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v188 = (int32_t)stack_storage->var_m8;
    if (v188 != 4) {
        *(int32_t *)&stack_storage->var_mF4[4] = v188;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test19...";
    sub_403DC0((int32_t)(uintptr_t)("    test19..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)&stack_storage->var_m8;
        sub_4014A0((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401FF5 */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v196 = (int32_t)stack_storage->var_m8;
    if (v196 != 5) {
        *(int32_t *)&stack_storage->var_mF4[4] = v196;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test20...";
    sub_403DC0((int32_t)(uintptr_t)("    test20..."));
    stack_storage->var_m8 = 0;
    *(uint32_t *)&stack_storage->var_mF4 = (uint32_t)(uintptr_t)&g_409000_bytes.b[0];
    stack_storage->var_mF8 = 0xFFFFFFFE;
    if (__neverd_eh4_setjmp((int32_t *)&stack_storage->var_mDC, 3, sub_4066CC, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[0])) {
        v207 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v207;
        if (v207 != 2) {
            *(uint32_t *)&stack_storage->var_mF4[4] = v207;
            *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
            sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
        } else {
            *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
            sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
        }
    } else {
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        *(uint32_t *)&stack_storage->var_mF4[4] = 1;
        *(int32_t *)&stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_mDC;
        __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mDC, 1);
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test21...";
    sub_403DC0((int32_t)(uintptr_t)("    test21..."));
    stack_storage->var_m8 = 0;
    *(uint32_t *)&stack_storage->var_mF4 = (uint32_t)(uintptr_t)&g_409000_bytes.b[0];
    stack_storage->var_mF8 = 0xFFFFFFFE;
    if (__neverd_eh4_setjmp((int32_t *)&stack_storage->var_mDC, 3, sub_4066CC, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[0])) {
        v218 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v218;
        if (v218 != 3) {
            *(uint32_t *)&stack_storage->var_mF4[4] = v218;
            *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
            sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
        } else {
            *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
            sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
        }
    } else {
        __asm { fwait };
        __try {
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x403CC3 */
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            *(uint32_t *)&stack_storage->var_mF4[4] = 1;
            *(int32_t *)&stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_mDC;
            __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mDC, 1);
        }
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test22...";
    sub_403DC0((int32_t)(uintptr_t)("    test22..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uint32_t)(uintptr_t)&g_409000_bytes.b[0];
        *(uint32_t *)&stack_storage->var_mF4 = 0x1D;
        stack_storage->var_mF8 = (uint32_t)(uintptr_t)sub_4066CC;
        stack_storage->var_mFC = 3;
        stack_storage->var_m100 = (uintptr_t)&stack_storage->var_mDC;
        __neverd_eh4_setjmp((int32_t *)&stack_storage->var_mDC, 3, sub_4066CC, 0x1D, (uint32_t)(uintptr_t)&g_409000_bytes.b[0]);
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x40212E */
        v230 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v230;
        if (v230 == 2) {
            stack_storage->var_m8 = 3;
            *(uint32_t *)&stack_storage->var_mF4[4] = 1;
            *(int32_t *)&stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_mDC;
            __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mDC, 1);
        }
    }
    v232 = (int32_t)stack_storage->var_m8;
    if (v232 != 5) {
        *(int32_t *)&stack_storage->var_mF4[4] = v232;
        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test23...";
    sub_403DC0((int32_t)(uintptr_t)("    test23..."));
    stack_storage->var_m8 = 0;
    *(uint32_t *)&stack_storage->var_mF4 = (uint32_t)(uintptr_t)&g_409000_bytes.b[0];
    stack_storage->var_mF8 = 0xFFFFFFFE;
    if (__neverd_eh4_setjmp((int32_t *)&stack_storage->var_mDC, 3, sub_4066CC, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[0])) {
        while (1) {
            v253 = stack_storage->var_m8 + 1;
            stack_storage->var_m8 = v253;
            v252 = v253;
            while (1) {
                if (v252 != 3) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v252;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test24...";
                sub_403DC0((int32_t)(uintptr_t)("    test24..."));
                stack_storage->var_m8 = 0;
                *(uint32_t *)&stack_storage->var_mF4 = (uint32_t)(uintptr_t)&g_409000_bytes.b[0];
                stack_storage->var_mF8 = 0xFFFFFFFE;
                v265 = __neverd_eh4_setjmp((int32_t *)&stack_storage->var_mDC, 3, sub_4066CC, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[0]);
                if (v265 == 0) {
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                __asm { fwait };
                                __try {
                                    stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                    *(int32_t *)&stack_storage->var_mF4[4] = v265;
                                    *(int32_t *)&stack_storage->var_mF4 = v265;
                                    stack_storage->var_mF8 = v265;
                                    stack_storage->var_mFC = 0xC0000095;
                                    RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                                    __asm { fwait };
                                } __finally {
                                    /* finally handler @ 0x40224E */
                                    stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                }
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x403D26 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                *(uint32_t *)&stack_storage->var_mF4[4] = 1;
                                *(int32_t *)&stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_mDC;
                                __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mDC, 1);
                            }
                        } __finally {
                            /* finally handler @ 0x402256 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        }
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v276 = stack_storage->var_m8 + 1;
                        stack_storage->var_m8 = v276;
                        v277 = v276;
                        goto L_40228A;
                    }
                }
                v278 = stack_storage->var_m8 + 1;
                stack_storage->var_m8 = v278;
                v277 = v278;
L_40228A:
                ;
                if (v277 != 5) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v277;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test25...";
                sub_403DC0((int32_t)(uintptr_t)("    test25..."));
                stack_storage->var_m8 = 0;
                *(uint32_t *)&stack_storage->var_mF4 = (uint32_t)(uintptr_t)&g_409000_bytes.b[0];
                stack_storage->var_mF8 = 0xFFFFFFFE;
                if (__neverd_eh4_setjmp((int32_t *)&stack_storage->var_mDC, 3, sub_4066CC, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[0])) {
                    v291 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v291;
                    v292 = v291;
L_40232C:
                    ;
                    if (v292 != 7) {
                        *(int32_t *)&stack_storage->var_mF4[4] = v292;
                        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                        goto L_40234E;
                    }
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                    goto L_40234E;
                } else {
                    __asm { fwait };
                }
                __try {
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = stack_storage->var_m8 + 1;
                            *(int32_t *)&stack_storage->var_mF4[4] = (uintptr_t)&stack_storage->var_m8;
                            *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_mDC;
                            sub_4011D0((uintptr_t)&stack_storage->var_mDC, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
                            v298 = (uintptr_t)&stack_storage->var_mF4;
                        } __finally {
                            /* finally handler @ 0x4022E3 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        }
                    } __finally {
                        /* finally handler @ 0x402303 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v302 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v302;
                    v292 = v302;
                    goto L_40232C;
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
                                        v317 = v298 - 4;
                                        *(int32_t *)(v298 - 4) = (uintptr_t)&stack_storage->var_m8;
                                        sub_4011D0((uintptr_t)&stack_storage->var_mDC, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
                                        __asm { fwait };
                                    } __finally {
                                        /* finally handler @ 0x402385 */
                                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                    }
                                } __finally {
                                    /* finally handler @ 0x403D9F */
                                    stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                    *(uint32_t *)&stack_storage->var_mF4[4] = 1;
                                    *(int32_t *)&stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_mDC;
                                    __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mDC, 1);
                                }
                            } __finally {
                                /* finally handler @ 0x40238D */
                                stack_storage->var_m8 = stack_storage->var_m8 + 1;
                            }
                        }
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v324 = stack_storage->var_m8 + 1;
                        stack_storage->var_m8 = v324;
                        v313 = v324;
                        goto L_4023BF;
                    }
L_40234E:
                    ;
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test26...";
                    sub_403DC0((int32_t)(uintptr_t)("    test26..."));
                    stack_storage->var_m8 = 0;
                    *(uint32_t *)&stack_storage->var_mF4 = (uint32_t)(uintptr_t)&g_409000_bytes.b[0];
                    stack_storage->var_mF8 = 0xFFFFFFFE;
                    if (!__neverd_eh4_setjmp((int32_t *)&stack_storage->var_mDC, 3, sub_4066CC, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[0])) {
                        v298 = (uintptr_t)&stack_storage->var_mEC;
                        continue;
                    }
                    break;
                }
                v312 = stack_storage->var_m8 + 1;
                stack_storage->var_m8 = v312;
                v313 = v312;
L_4023BF:
                ;
                if (v313 != 8) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v313;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test27...";
                sub_403DC0((int32_t)(uintptr_t)("    test27..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)&stack_storage->var_m8;
                        sub_401330((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
                        __asm { fwait };
                    } __except (sub_4013C0(GetExceptionInformation(), (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8))) {
                        stack_storage->var_m8 = stack_storage->var_m8 + 2;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v330 = stack_storage->var_m8 + 3;
                    stack_storage->var_m8 = v330;
                    v331 = v330;
                    goto L_402464;
                }
                v331 = (int32_t)stack_storage->var_m8;
L_402464:
                ;
                if (v331 != 0x37) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v331;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test28...";
                sub_403DC0((int32_t)(uintptr_t)("    test28..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m8 = 1;
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)&stack_storage->var_m8;
                    *(uint32_t *)&stack_storage->var_mF4 = 0x10000;
                    stack_storage->var_mF8 = 0x7FFF0000;
                    sub_4010A0(0x7FFF0000, 0x10000, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
                    __asm { fwait };
                } __except (GetExceptionCode() == 0xC0000095) {
                    v341 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v341;
                    v342 = v341;
                    goto L_4024F3;
                }
                v342 = (int32_t)stack_storage->var_m8;
L_4024F3:
                ;
                if (v342 != 2) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v342;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test29...";
                sub_403DC0((int32_t)(uintptr_t)("    test29..."));
                *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"skipped\n";
                sub_403DC0((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mF8 = (uintptr_t)"    test30...";
                sub_403DC0((int32_t)(uintptr_t)("    test30..."));
                stack_storage->var_m8 = 0;
                v350 = 0;
                v351 = 0;
                v352 = 0;
                v353 = 0;
                while (1) {
                    stack_storage->var_mC = v351;
                    if (v352 >= 10) {
                        if (v350 != 0xF) {
                            *(uint32_t *)&stack_storage->var_mF4[4] = v350;
                            *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                            sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                        } else {
                            *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                            sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                        }
                        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test31...";
                        sub_403DC0((int32_t)(uintptr_t)("    test31..."));
                        stack_storage->var_m8 = 0;
                        v367 = 0;
                        v368 = 0;
                        v369 = 0;
                        v370 = 0;
                        while (1) {
                            stack_storage->var_mC = v369;
                            if (v368 >= 10) {
                                if (v367 != 0x28) {
                                    *(uint32_t *)&stack_storage->var_mF4[4] = v367;
                                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                } else {
                                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                                }
                                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test32...";
                                sub_403DC0((int32_t)(uintptr_t)("    test32..."));
                                stack_storage->var_m8 = 0;
                                v380 = 0;
                                v381 = 0;
                                v382 = 0;
                                v383 = 0;
                                while (1) {
                                    stack_storage->var_mC = v381;
                                    if (v382 >= 10) {
                                        if (v380 != 0x1E) {
                                            *(uint32_t *)&stack_storage->var_mF4[4] = v380;
                                            *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                                            sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                        } else {
                                            *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                                            sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                                        }
                                        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test33...";
                                        sub_403DC0((int32_t)(uintptr_t)("    test33..."));
                                        stack_storage->var_m8 = 0;
                                        stack_storage->var_mC = 0;
                                        v402 = 0;
                                        v403 = 0;
                                        v404 = 0;
                                        while (1) {
                                            if (v402 >= 10) {
                                                if (v403 != 0x69) {
                                                    *(uint32_t *)&stack_storage->var_mF4[4] = v403;
                                                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                                                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test34...";
                                                sub_403DC0((int32_t)(uintptr_t)("    test34..."));
                                                v417 = 0;
                                                v418 = 0;
                                                v419 = 0;
                                                v420 = 0;
                                                while (1) {
                                                    stack_storage->var_mC = v418;
                                                    stack_storage->var_m8 = v417;
                                                    if (v419 < 10) {
                                                        __asm { fwait };
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        {
                                                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                                            int __neverd_seh_state[16];
                                                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40281A;
                                                        #endif
                                                        __try {
                                                            if ((uint8_t)(v420 & 1) == 0) {
                                                                stack_storage->var_m8 = v417 + 1;
                                                            }
                                                            __asm { fwait };
                                                        } __finally {
                                                            /* finally handler @ 0x40280E */
                                                            t58_202 = stack_storage->var_m8;
                                                            t58_203 = stack_storage->var_mC;
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            __neverd_seh_restore(__neverd_seh_state, 1);
                                                            #else
                                                            goto L_40281A;
                                                            #endif
                                                        }
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        }
                                                        #endif
L_40281A:
                                                        ;
                                                        v425 = t58_203 + 1;
                                                        v417 = t58_202 + 2;
                                                        v418 = v425;
                                                        v419 = v425;
                                                        v420 = v425;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v417 != 0x19) {
                                                    *(uint32_t *)&stack_storage->var_mF4[4] = v417;
                                                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                                                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test35...";
                                                sub_403DC0((int32_t)(uintptr_t)("    test35..."));
                                                stack_storage->var_m8 = 0;
                                                stack_storage->var_mC = 0;
                                                v429 = 0;
                                                v430 = 0;
                                                v431 = 0;
                                                while (1) {
                                                    if (v429 < 10) {
                                                        __asm { fwait };
                                                        __try {
                                                            __asm { fwait };
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            {
                                                                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                                                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                                                int __neverd_seh_state[16];
                                                                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40289B;
                                                            #endif
                                                            __try {
                                                                if ((uint8_t)(v431 & 1) == 0) {
                                                                    stack_storage->var_m8 = v430 + 1;
                                                                }
                                                                __asm { fwait };
                                                            } __finally {
                                                                /* finally handler @ 0x40288D */
                                                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                                                #if defined(__clang__) && defined(_MSC_VER)
                                                                __neverd_seh_restore(__neverd_seh_state, 1);
                                                                #else
                                                                goto L_40289B;
                                                                #endif
                                                            }
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            }
                                                            #endif
L_40289B:
                                                            __asm { fwait };
                                                            goto L_4028AD;
                                                        } __finally {
                                                            /* finally handler @ 0x4028B2 */
                                                            stack_storage->var_m8 = stack_storage->var_m8 + 5;
                                                        }
L_4028AD:
                                                        ;
                                                        v437 = stack_storage->var_mC + 1;
                                                        stack_storage->var_mC = v437;
                                                        v429 = v437;
                                                        v430 = (int32_t)stack_storage->var_m8;
                                                        v431 = v437;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v430 != 0x4B) {
                                                    *(uint32_t *)&stack_storage->var_mF4[4] = v430;
                                                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                                                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test36...";
                                                sub_403DC0((int32_t)(uintptr_t)("    test36..."));
                                                stack_storage->var_mC = 0;
                                                v441 = 0;
                                                v442 = 0;
                                                v443 = 0;
                                                while (1) {
                                                    stack_storage->var_m8 = v442;
                                                    if (v441 < 10) {
                                                        __asm { fwait };
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        {
                                                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                                            int __neverd_seh_state[16];
                                                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40295B;
                                                        #endif
                                                        __try {
                                                            __asm { fwait };
                                                            __try {
                                                                if ((uint8_t)(v443 & 1) == 0) {
                                                                    stack_storage->var_m8 = v442 + 1;
                                                                }
                                                                __asm { fwait };
                                                            } __finally {
                                                                /* finally handler @ 0x402948 */
                                                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                                            }
                                                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                                                            __asm { fwait };
                                                        } __finally {
                                                            /* finally handler @ 0x402952 */
                                                            t58_212 = stack_storage->var_m8;
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            __neverd_seh_restore(__neverd_seh_state, 1);
                                                            #else
                                                            goto L_40295B;
                                                            #endif
                                                        }
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        }
                                                        #endif
L_40295B:
                                                        ;
                                                        v450 = stack_storage->var_mC + 1;
                                                        stack_storage->var_mC = v450;
                                                        v441 = v450;
                                                        v442 = t58_212 + 5;
                                                        v443 = v450;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v442 != 0x73) {
                                                    *(uint32_t *)&stack_storage->var_mF4[4] = v442;
                                                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                                                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test37...";
                                                sub_403DC0((int32_t)(uintptr_t)("    test37..."));
                                                v454 = 0;
                                                v455 = 0;
                                                v456 = 0;
                                                v457 = 0;
                                                v458 = 0;
                                                while (1) {
                                                    stack_storage->var_mC = v455;
                                                    stack_storage->var_m8 = v454;
                                                    if (v457 < 10) {
                                                        __asm { fwait };
                                                        __try {
                                                            if (v458 & 1) {
                                                                __asm { fwait };
                                                                goto L_4029BF;
                                                            }
                                                            t58_216 = v456 + 1;
                                                            stack_storage->var_m8 = t58_216;
                                                            __asm { fwait };
                                                            v461 = t58_216;
                                                            v462 = v455;
                                                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                                                            v461 = stack_storage->var_m8 + 0x28;
                                                            v462 = (int32_t)stack_storage->var_mC;
                                                        }
                                                        v464 = v461 + 2;
                                                        v465 = v462 + 1;
                                                        v454 = v464;
                                                        v455 = v465;
                                                        v456 = v464;
                                                        v457 = v465;
                                                        v458 = v465;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                v466 = v454;
                                                goto L_4029C2;
                                            }
                                            __asm { fwait };
                                            __try {
                                                __asm { fwait };
                                                __try {
                                                    if ((uint8_t)(v404 & 1) == 0) {
                                                        __asm { fwait };
                                                        goto L_40275E;
                                                    }
                                                    stack_storage->var_m8 = v403 + 1;
                                                    __asm { fwait };
                                                } __finally {
                                                    /* finally handler @ 0x402798 */
                                                    stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                                }
                                                stack_storage->var_m8 = stack_storage->var_m8 + 3;
                                                __asm { fwait };
                                            } __finally {
                                                /* finally handler @ 0x4027A2 */
                                                stack_storage->var_m8 = stack_storage->var_m8 + 4;
                                            }
                                            v411 = stack_storage->var_m8 + 5;
                                            stack_storage->var_m8 = v411;
                                            v412 = v411;
L_40278D:
                                            ;
                                            v413 = stack_storage->var_mC + 1;
                                            stack_storage->var_mC = v413;
                                            v402 = v413;
                                            v403 = v412;
                                            v404 = v413;
                                        }
                                    }
                                    __asm { fwait };
                                    __try {
                                        __asm { fwait };
                                        __try {
                                            if ((uint8_t)(v383 & 1) == 0) {
                                                __asm { fwait };
                                                goto L_40268B;
                                            }
                                            v386 = v380 + 1;
                                            stack_storage->var_m8 = v386;
                                            __asm { fwait };
                                            v387 = v386;
                                            v388 = v381;
                                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                                            v390 = stack_storage->var_m8 + 10;
                                            stack_storage->var_m8 = v390;
                                            v387 = v390;
                                            v388 = (int32_t)stack_storage->var_mC;
                                        }
                                        v391 = v387 + 2;
                                        stack_storage->var_m8 = v391;
                                        __asm { fwait };
                                        v392 = v391;
                                        v393 = v388;
                                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                                        v392 = stack_storage->var_m8 + 0x14;
                                        v393 = (int32_t)stack_storage->var_mC;
                                    }
                                    v395 = v392 + 3;
                                    stack_storage->var_m8 = v395;
                                    v396 = v395;
                                    v397 = v393;
L_4026E9:
                                    ;
                                    v398 = v397 + 1;
                                    v380 = v396;
                                    v381 = v398;
                                    v382 = v398;
                                    v383 = v398;
                                }
                            }
                            __asm { fwait };
                            __try {
                                if ((uint8_t)(v370 & 1) == 0) {
                                    __asm { fwait };
                                    goto L_4025FA;
                                }
                                stack_storage->var_m8 = v367 + 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x40261D */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                            v374 = stack_storage->var_m8 + 3;
                            stack_storage->var_m8 = v374;
                            v375 = v374;
L_402616:
                            v376 = v369 + 1;
                            v367 = v375;
                            v368 = v376;
                            v369 = v376;
                            v370 = v376;
                        }
                    }
                    __asm { fwait };
                    __try {
                        if ((uint8_t)(v353 & 1) == 0) {
                            __asm { fwait };
                            goto L_40255E;
                        }
                        v356 = v350 + 1;
                        stack_storage->var_m8 = v356;
                        __asm { fwait };
                        v357 = v356;
                        v358 = v351;
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v357 = stack_storage->var_m8 + 0x28;
                        v358 = (int32_t)stack_storage->var_mC;
                    }
                    v360 = v357 + 2;
                    stack_storage->var_m8 = v360;
                    v361 = v360;
                    v362 = v358;
L_402590:
                    ;
                    v363 = v362 + 1;
                    v350 = v361;
                    v351 = v363;
                    v352 = v363;
                    v353 = v363;
                }
L_40255E:
                ;
                v361 = (int32_t)stack_storage->var_m8;
                v362 = v351;
                goto L_402590;
L_4025FA:
                ;
                v375 = (int32_t)stack_storage->var_m8;
                goto L_402616;
L_40268B:
                ;
                v396 = (int32_t)stack_storage->var_m8;
                v397 = v381;
                goto L_4026E9;
L_40275E:
                ;
                v412 = (int32_t)stack_storage->var_m8;
                goto L_40278D;
L_4029BF:
                ;
                v466 = (int32_t)stack_storage->var_m8;
L_4029C2:
                ;
                if (v466 != 3) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v466;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test38...";
                sub_403DC0((int32_t)(uintptr_t)("    test38..."));
                v470 = 0;
                v471 = 0;
                v472 = 0;
                v473 = 0;
                v474 = 0;
                while (1) {
                    stack_storage->var_mC = v471;
                    stack_storage->var_m8 = v470;
                    if (v473 < 10) {
                        __asm { fwait };
                        __try {
                            if (v474 & 1) {
                                __asm { fwait };
                                goto L_402A5C;
                            }
                            stack_storage->var_m8 = v472 + 1;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x402A93 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 2;
                        }
                        v476 = stack_storage->var_m8;
                        v478 = stack_storage->var_mC + 1;
                        v470 = v476 + 3;
                        v471 = v478;
                        v472 = v476 + 3;
                        v473 = v478;
                        v474 = v478;
                        continue;
                    }
                    v479 = v470;
                    goto L_402A5F;
                }
L_402A5C:
                ;
                v479 = (int32_t)stack_storage->var_m8;
L_402A5F:
                ;
                if (v479 != 8) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v479;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test39...";
                sub_403DC0((int32_t)(uintptr_t)("    test39..."));
                v484 = 0;
                v485 = 0;
                v486 = 0;
                v487 = 0;
                while (1) {
                    stack_storage->var_mC = v485;
                    stack_storage->var_m8 = v484;
                    if (v486 < 10) {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                if (v487 & 1) {
                                    __asm { fwait };
                                    goto L_402AE8;
                                }
                                v490 = v484 + 1;
                                stack_storage->var_m8 = v490;
                                __asm { fwait };
                                v491 = v490;
                                v492 = v485;
                            } __except (EXCEPTION_EXECUTE_HANDLER) {
                                v494 = stack_storage->var_m8 + 10;
                                stack_storage->var_m8 = v494;
                                v491 = v494;
                                v492 = (int32_t)stack_storage->var_mC;
                            }
                            v495 = v491 + 2;
                            stack_storage->var_m8 = v495;
                            __asm { fwait };
                            v496 = v495;
                            v497 = v492;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            v496 = stack_storage->var_m8 + 0x14;
                            v497 = (int32_t)stack_storage->var_mC;
                        }
                        v499 = v497 + 1;
                        v484 = v496 + 3;
                        v485 = v499;
                        v486 = v499;
                        v487 = v499;
                        continue;
                    }
                    v500 = v484;
                    goto L_402AEB;
                }
L_402AE8:
                ;
                v500 = (int32_t)stack_storage->var_m8;
L_402AEB:
                ;
                if (v500 != 6) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v500;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test40...";
                sub_403DC0((int32_t)(uintptr_t)("    test40..."));
                stack_storage->var_mC = 0;
                v504 = 0;
                v505 = 0;
                v506 = 0;
                v507 = 0;
                while (1) {
                    stack_storage->var_m8 = v505;
                    if (v504 < 10) {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                if (v507 & 1) {
                                    __asm { fwait };
                                    goto L_402BB4;
                                }
                                stack_storage->var_m8 = v506 + 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x402C02 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x402C0C */
                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                        }
                        v511 = stack_storage->var_m8;
                        v512 = stack_storage->var_mC + 1;
                        stack_storage->var_mC = v512;
                        v504 = v512;
                        v505 = v511 + 5;
                        v506 = v511 + 5;
                        v507 = v512;
                        continue;
                    }
                    v513 = v505;
                    goto L_402BB7;
                }
L_402BB4:
                ;
                v513 = (int32_t)stack_storage->var_m8;
L_402BB7:
                ;
                if (v513 != 0x15) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v513;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test41...";
                sub_403DC0((int32_t)(uintptr_t)("    test41..."));
                stack_storage->var_m8 = 0;
                stack_storage->var_mC = 0;
                __asm { fwait };
                #if defined(__clang__) && defined(_MSC_VER)
                {
                    extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                    extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                    int __neverd_seh_state[16];
                    if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402C58;
                #endif
                __try {
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402C4F */
                    v519 = stack_storage->var_m8 + 2;
                    stack_storage->var_m8 = v519;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_402C58;
                    #endif
                }
                #if defined(__clang__) && defined(_MSC_VER)
                }
                #endif
L_402C58:
                ;
                if (v519 != 2) {
                    *(uint32_t *)&stack_storage->var_mF4[4] = v519;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test42...";
                sub_403DC0((int32_t)(uintptr_t)("    test42..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    #if defined(__clang__) && defined(_MSC_VER)
                    {
                        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                        int __neverd_seh_state[16];
                        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402CD2;
                    #endif
                    __try {
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x402CC4 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 2;
                        #if defined(__clang__) && defined(_MSC_VER)
                        __neverd_seh_restore(__neverd_seh_state, 1);
                        #else
                        goto L_402CD2;
                        #endif
                    }
                    #if defined(__clang__) && defined(_MSC_VER)
                    }
                    #endif
L_402CD2:
                    __asm { fwait };
                    goto L_402CE4;
                } __finally {
                    /* finally handler @ 0x402CFC */
                    stack_storage->var_m8 = stack_storage->var_m8 + 5;
                }
L_402CE4:
                ;
                v525 = (int32_t)stack_storage->var_m8;
                if (v525 != 7) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v525;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test43...";
                sub_403DC0((int32_t)(uintptr_t)("    test43..."));
                stack_storage->var_m8 = 0;
                stack_storage->var_mC = 0;
                __asm { fwait };
                #if defined(__clang__) && defined(_MSC_VER)
                {
                    extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                    extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                    int __neverd_seh_state[16];
                    if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402D80;
                #endif
                __try {
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x402D6D */
                        stack_storage->var_m8 = stack_storage->var_m8 + 2;
                    }
                    stack_storage->var_m8 = stack_storage->var_m8 + 4;
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402D77 */
                    v534 = stack_storage->var_m8 + 5;
                    stack_storage->var_m8 = v534;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_402D80;
                    #endif
                }
                #if defined(__clang__) && defined(_MSC_VER)
                }
                #endif
L_402D80:
                ;
                if (v534 != 0xB) {
                    *(uint32_t *)&stack_storage->var_mF4[4] = v534;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test44...";
                sub_403DC0((int32_t)(uintptr_t)("    test44..."));
                stack_storage->var_m8 = 0;
                stack_storage->var_mC = 1;
                t58_249 = stack_storage->var_m10;
                if (t58_249) {
                    if (t58_249 != 1) {
                        v538 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            v540 = stack_storage->var_m8 + 0x2A;
                            stack_storage->var_m8 = v540;
                            v538 = v540;
                            goto L_402DF8;
                        }
                        v538 = (int32_t)stack_storage->var_m8;
                    }
L_402DF8:
                    ;
                    if (v538 == 0) {
                        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v542 = v538;
                        *(int32_t *)&stack_storage->var_mF4[4] = v542;
                        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v542 = 100;
                    *(int32_t *)&stack_storage->var_mF4[4] = v542;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test45...";
                sub_403DC0((int32_t)(uintptr_t)("    test45..."));
                stack_storage->var_m8 = 0;
                t58_253 = stack_storage->var_m10;
                if (t58_253) {
                    if (t58_253 != 1) {
                        v546 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            goto L_402E5B;
                        } __finally {
                            /* finally handler @ 0x402E60 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 2;
                        }
L_402E5B:
                        ;
                        v546 = (int32_t)stack_storage->var_m8;
                    }
                    if (v546 == 2) {
                        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v549 = v546;
                        *(int32_t *)&stack_storage->var_mF4[4] = v549;
                        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v549 = 100;
                    *(int32_t *)&stack_storage->var_mF4[4] = v549;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test46...";
                sub_403DC0((int32_t)(uintptr_t)("    test46..."));
                stack_storage->var_m8 = 0;
                t58_256 = stack_storage->var_m10;
                if (t58_256) {
                    if (t58_256 != 1) {
                        v552 = 0;
                        goto L_402F13;
                    }
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            v554 = stack_storage->var_m8 + 10;
                            stack_storage->var_m8 = v554;
                            v555 = v554 + 2;
                            stack_storage->var_m8 = v555;
                            __asm { fwait };
                            v556 = v555;
                            goto L_402F06;
                        }
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v556 = stack_storage->var_m8 + 0x14;
                        v557 = v556 + 3;
                        stack_storage->var_m8 = v557;
                        v552 = v557;
                        goto L_402F13;
                    }
                    v552 = (int32_t)stack_storage->var_m8;
                    goto L_402F13;
                } else {
                    stack_storage->var_m8 = 100;
                    v559 = 100;
                    goto L_402F2E;
                }
L_402F06:
                ;
                v557 = v556 + 3;
                stack_storage->var_m8 = v557;
                v552 = v557;
L_402F13:
                ;
                if (v552 == 0) {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                } else {
                    v559 = v552;
L_402F2E:
                    ;
                    *(int32_t *)&stack_storage->var_mF4[4] = v559;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test47...";
                sub_403DC0((int32_t)(uintptr_t)("    test47..."));
                stack_storage->var_m8 = 0;
                t58_263 = stack_storage->var_m10;
                if (t58_263) {
                    if (t58_263 != 1) {
                        v563 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                __asm { fwait };
                                goto L_402F7E;
                            } __finally {
                                /* finally handler @ 0x402F83 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                        } __finally {
                            /* finally handler @ 0x402FBA */
                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                        }
L_402F7E:
                        ;
                        v563 = (int32_t)stack_storage->var_m8;
                    }
                    if (v563 == 6) {
                        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v567 = v563;
                        *(int32_t *)&stack_storage->var_mF4[4] = v567;
                        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v567 = 100;
                    *(int32_t *)&stack_storage->var_mF4[4] = v567;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test48...";
                sub_403DC0((int32_t)(uintptr_t)("    test48..."));
                stack_storage->var_m8 = 0;
                t58_266 = stack_storage->var_m10;
                if (t58_266) {
                    if (t58_266 != 1) {
                        v570 = 0;
                    } else {
                        __asm { fwait };
                        #if defined(__clang__) && defined(_MSC_VER)
                        {
                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                            int __neverd_seh_state[16];
                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403023;
                        #endif
                        __try {
                            stack_storage->var_m8 = 1;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403017 */
                            v572 = stack_storage->var_m8 + 2;
                            stack_storage->var_m8 = v572;
                            v570 = v572;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_403023;
                            #endif
                        }
                        #if defined(__clang__) && defined(_MSC_VER)
                        }
                        #endif
                    }
L_403023:
                    ;
                    if (v570 == 3) {
                        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v574 = v570;
                        *(int32_t *)&stack_storage->var_mF4[4] = v574;
                        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v574 = 100;
                    *(int32_t *)&stack_storage->var_mF4[4] = v574;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test49...";
                sub_403DC0((int32_t)(uintptr_t)("    test49..."));
                stack_storage->var_m8 = 0;
                t58_271 = stack_storage->var_m10;
                if (t58_271) {
                    if (t58_271 != 1) {
                        v578 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            #if defined(__clang__) && defined(_MSC_VER)
                            {
                                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                int __neverd_seh_state[16];
                                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4030A0;
                            #endif
                            __try {
                                stack_storage->var_m8 = 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x403092 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                #if defined(__clang__) && defined(_MSC_VER)
                                __neverd_seh_restore(__neverd_seh_state, 1);
                                #else
                                goto L_4030A0;
                                #endif
                            }
                            #if defined(__clang__) && defined(_MSC_VER)
                            }
                            #endif
L_4030A0:
                            __asm { fwait };
                            goto L_4030B2;
                        } __finally {
                            /* finally handler @ 0x4030B7 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 5;
                        }
L_4030B2:
                        ;
                        v578 = (int32_t)stack_storage->var_m8;
                    }
                    if (v578 == 8) {
                        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v582 = v578;
                        *(int32_t *)&stack_storage->var_mF4[4] = v582;
                        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v582 = 100;
                    *(int32_t *)&stack_storage->var_mF4[4] = v582;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test50...";
                sub_403DC0((int32_t)(uintptr_t)("    test50..."));
                stack_storage->var_m8 = 0;
                t58_277 = stack_storage->var_m10;
                if (t58_277) {
                    if (t58_277 != 1) {
                        v586 = 0;
                    } else {
                        __asm { fwait };
                        #if defined(__clang__) && defined(_MSC_VER)
                        {
                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                            int __neverd_seh_state[16];
                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40315F;
                        #endif
                        __try {
                            __asm { fwait };
                            __try {
                                stack_storage->var_m8 = 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x403149 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403153 */
                            v590 = stack_storage->var_m8 + 5;
                            stack_storage->var_m8 = v590;
                            v586 = v590;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_40315F;
                            #endif
                        }
                        #if defined(__clang__) && defined(_MSC_VER)
                        }
                        #endif
                    }
L_40315F:
                    ;
                    if (v586 == 0xC) {
                        *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v592 = v586;
                        *(int32_t *)&stack_storage->var_mF4[4] = v592;
                        *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v592 = 100;
                    *(int32_t *)&stack_storage->var_mF4[4] = v592;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test51...";
                sub_403DC0((int32_t)(uintptr_t)("    test51..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m30 = 1;
                    *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                    v597 = sub_401000(0);
                    stack_storage->var_m8 = (0 - (uint32_t)(v597 != 0) & 0x61) + 3;
                    __asm { fwait };
                    stack_storage->var_m30 = 0;
                } __finally {
                    /* finally handler @ 0x4031EC */
                    t58_289 = stack_storage->var_m8;
                    if (stack_storage->var_m30 == 0) {
                        stack_storage->var_m8 = t58_289 + 5;
                    }
                }
                v600 = (int32_t)stack_storage->var_m8;
                if (v600 != 8) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v600;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test52...";
                sub_403DC0((int32_t)(uintptr_t)("    test52..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m34 = 1;
                    stack_storage->var_mC = 0;
                    v604 = 0;
                    v605 = 0;
                    v606 = 0;
                    v607 = 0;
                    v608 = 0;
                    while (1) {
                        stack_storage->var_m20 = v604;
                        if (v604 < 10) {
                            *(int32_t *)&stack_storage->var_mF4[4] = v605;
                            v609 = sub_401000(v605);
                            if (v609 == v607) {
                                stack_storage->var_m8 = v606 + 3;
                                __asm { fwait };
                                stack_storage->var_m34 = 0;
                                __leave;
                            }
                        } else {
                            __asm { fwait };
                            stack_storage->var_m34 = 0;
                            __leave;
                        }
                        t58_283 = v608 + 100;
                        stack_storage->var_m8 = t58_283;
                        v611 = stack_storage->var_m20 + 1;
                        stack_storage->var_mC = v611;
                        v604 = v611;
                        v605 = v611;
                        v606 = t58_283;
                        v607 = v611;
                        v608 = t58_283;
                    }
                } __finally {
                    /* finally handler @ 0x403296 */
                    t58_291 = stack_storage->var_m8;
                    if (stack_storage->var_m34 == 0) {
                        stack_storage->var_m8 = t58_291 + 5;
                    }
                }
                v613 = (int32_t)stack_storage->var_m8;
                if (v613 != 8) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v613;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test53...";
                sub_403DC0((int32_t)(uintptr_t)("    test53..."));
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
                    /* finally handler @ 0x403315 */
                    t58_293 = stack_storage->var_m8;
                    if (stack_storage->var_m38 == 0) {
                        stack_storage->var_m8 = t58_293 + 5;
                    }
                }
                v619 = (int32_t)stack_storage->var_m8;
                if (v619 != 8) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v619;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test54...";
                sub_403DC0((int32_t)(uintptr_t)("    test54..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m40 = 1;
                    __asm { fwait };
                    __try {
                        stack_storage->var_m3C = 1;
                        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                        v625 = sub_401000(0);
                        stack_storage->var_m8 = (0 - (uint32_t)(v625 != 0) & 0x61) + 3;
                        __asm { fwait };
                        stack_storage->var_m3C = 0;
                    } __finally {
                        /* finally handler @ 0x4033A1 */
                        t58_295 = stack_storage->var_m8;
                        if (stack_storage->var_m3C == 0) {
                            stack_storage->var_m8 = t58_295 + 5;
                        }
                    }
                    v627 = stack_storage->var_m8;
                    *(uint32_t *)&stack_storage->var_mF4[4] = v627;
                    v628 = sub_401000(v627);
                    if (v628 == v627) {
                        v630 = v627 + 3;
                    } else {
                        v630 = v627 + 100;
                    }
                    stack_storage->var_m8 = v630;
                    __asm { fwait };
                    stack_storage->var_m40 = 0;
                } __finally {
                    /* finally handler @ 0x4033E0 */
                    t58_297 = stack_storage->var_m8;
                    if (stack_storage->var_m40 == 0) {
                        stack_storage->var_m8 = t58_297 + 5;
                    }
                }
                v632 = (int32_t)stack_storage->var_m8;
                if (v632 != 0x10) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v632;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test55...";
                sub_403DC0((int32_t)(uintptr_t)("    test55..."));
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
                        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403494;
                    #endif
                    __try {
                        stack_storage->var_m44 = 1;
                        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                        v636 = sub_401000(0);
                        stack_storage->var_m8 = (0 - (uint32_t)(v636 != 0) & 0x61) + 3;
                        __asm { fwait };
                        stack_storage->var_m44 = 0;
                    } __finally {
                        /* finally handler @ 0x403487 */
                        if (stack_storage->var_m44 == 0) {
                            stack_storage->var_m8 = stack_storage->var_m8 + 5;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_403494;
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
L_403494:
                        __asm { fwait };
                    }
                } __finally {
                    /* finally handler @ 0x40349F */
                    t58_303 = stack_storage->var_m8;
                    if (stack_storage->var_m48 == 0) {
                        stack_storage->var_m8 = t58_303 + 5;
                    }
                }
                v641 = (int32_t)stack_storage->var_m8;
                if (v641 != 0xD) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v641;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test56...";
                sub_403DC0((int32_t)(uintptr_t)("    test56..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m8 = 1;
                    *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                    *(uint32_t *)&stack_storage->var_mF4 = 0;
                    stack_storage->var_mF8 = 0;
                    stack_storage->var_mFC = 0xC0000095;
                    RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                    __asm { fwait };
                } __except ((int32_t)stack_storage->var_m8) {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m4C = 1;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        __asm { fwait };
                        stack_storage->var_m4C = 0;
                    } __finally {
                        /* finally handler @ 0x403547 */
                        t58_309 = stack_storage->var_m8;
                        if (stack_storage->var_m4C == 0) {
                            stack_storage->var_m8 = t58_309 + 5;
                        }
                    }
                    v654 = (int32_t)stack_storage->var_m8;
                    goto L_403532;
                }
                v654 = (int32_t)stack_storage->var_m8;
L_403532:
                ;
                if (v654 != 9) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v654;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test57...";
                sub_403DC0((int32_t)(uintptr_t)("    test57..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m50 = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m50 = 0;
                } __finally {
                    /* finally handler @ 0x4035B7 */
                    if (stack_storage->var_m50 == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m54 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m54 = 0;
                        } __finally {
                            /* finally handler @ 0x4035E6 */
                            t58_314 = stack_storage->var_m8;
                            if (stack_storage->var_m54 == 0) {
                                stack_storage->var_m8 = t58_314 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v663 = (int32_t)stack_storage->var_m8;
                if (v663 != 9) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v663;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test58...";
                sub_403DC0((int32_t)(uintptr_t)("    test58..."));
                *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"skipped\n";
                sub_403DC0((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mF8 = (uintptr_t)"    test59...";
                sub_403DC0((int32_t)(uintptr_t)("    test59..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m8 = 1;
                    *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                    *(uint32_t *)&stack_storage->var_mF4 = 0;
                    stack_storage->var_mF8 = 0;
                    stack_storage->var_mFC = 0xC0000095;
                    RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                    __asm { fwait };
                } __except ((int32_t)stack_storage->var_m8) {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                        *(uint32_t *)&stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                        __asm { fwait };
                    } __except (stack_storage->var_m8 - 3) {
                        v684 = stack_storage->var_m8 + 5;
                        stack_storage->var_m8 = v684;
                        v685 = v684;
                        goto L_4036A7;
                    }
                    v685 = (int32_t)stack_storage->var_m8;
L_4036A7:
                    ;
                    v686 = v685;
                    goto L_4036AE;
                }
                v686 = (int32_t)stack_storage->var_m8;
L_4036AE:
                ;
                if (v686 != 9) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v686;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test60...";
                sub_403DC0((int32_t)(uintptr_t)("    test60..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                    }
                    *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                    *(uint32_t *)&stack_storage->var_mF4 = 0;
                    stack_storage->var_mF8 = 0;
                    stack_storage->var_mFC = 0xC0000095;
                    RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v698 = stack_storage->var_m8 + 3;
                    stack_storage->var_m8 = v698;
                    v699 = v698;
                    goto L_403741;
                }
                v699 = (int32_t)stack_storage->var_m8;
L_403741:
                ;
                if (v699 != 3) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v699;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test61...";
                sub_403DC0((int32_t)(uintptr_t)("    test61..."));
                *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"skipped\n";
                sub_403DC0((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mF8 = (uintptr_t)"    test62...";
                sub_403DC0((int32_t)(uintptr_t)("    test62..."));
                stack_storage->var_mFC = 0;
                stack_storage->var_m100 = 0;
                stack_storage->var_m104 = (uintptr_t)&stack_storage->var_m1C;
                t58_329 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
                _controlfp_s((uint32_t *)&stack_storage->var_m1C, 0, 0);
                stack_storage->var_m108 = 0x8001F;
                t58_330 = stack_storage->var_m1C;
                stack_storage->var_m10C = t58_330 & 0xFFFFFFFB;
                stack_storage->var_m110 = (uintptr_t)&stack_storage->var_m1C;
                ((uint32_t (*)())(uintptr_t)(t58_329))((uintptr_t)&stack_storage->var_m1C, t58_330 & 0xFFFFFFFB, 0x8001F);
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    t195 = 0x7E444ECD0D33972B;
                    *(int64_t *)&stack_storage->var_mF4 = t195;
                    v718 = __builtin_bit_cast(unsigned _BitInt(80), (long double)(sub_401010((int32_t)t195, (int32_t)((uint64_t)t195 >> 32))));
                    *(uint64_t *)&stack_storage->var_m9C = __builtin_bit_cast(uint64_t, (double)(neverd_x87_narrow64(__builtin_bit_cast(long double, (unsigned _BitInt(80))(v718)))));
                    __asm { fwait };
                    __try {
                        t195_2 = 0x3FF0000000000000;
                        *(int64_t *)&stack_storage->var_mF4 = t195_2;
                        v719 = __builtin_bit_cast(unsigned _BitInt(80), (long double)(sub_401010((int32_t)t195_2, (int32_t)((uint64_t)t195_2 >> 32))));
                        *(uint64_t *)&stack_storage->var_m9C = __builtin_bit_cast(uint64_t, (double)(neverd_x87_narrow64(__builtin_bit_cast(long double, (unsigned _BitInt(80))(v719)))));
                        __asm { fwait };
                        v720 = 0;
                        v721 = t58_329;
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v723 = stack_storage->var_m8 + 3;
                        stack_storage->var_m8 = v723;
                        t58_334 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
                        v720 = v723;
                        v721 = t58_334;
                    }
                    __asm { fwait };
                    v724 = v720;
                    v725 = v721;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v727 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v727;
                    t58_337 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
                    v724 = v727;
                    v725 = t58_337;
                }
                if (v724 != 1) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v724;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = 0x8001F;
                t58_338 = stack_storage->var_m1C;
                *(int32_t *)&stack_storage->var_mF4 = t58_338;
                stack_storage->var_mF8 = (uintptr_t)&stack_storage->var_m1C;
                ((uint32_t (*)())(uintptr_t)(v725))((uintptr_t)&stack_storage->var_m1C, t58_338, 0x8001F);
                stack_storage->var_mFC = (uintptr_t)"    test63...";
                sub_403DC0((int32_t)(uintptr_t)("    test63..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x4038B7 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                        *(uint32_t *)&stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v743 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v743;
                    v744 = v743;
                    goto L_4038EB;
                }
                v744 = (int32_t)stack_storage->var_m8;
L_4038EB:
                ;
                if (v744 != 10) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v744;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test64...";
                sub_403DC0((int32_t)(uintptr_t)("    test64..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                        *(uint32_t *)&stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403963 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                        *(uint32_t *)&stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v763 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v763;
                    v764 = v763;
                    goto L_403992;
                }
                v764 = (int32_t)stack_storage->var_m8;
L_403992:
                ;
                if (v764 != 10) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v764;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test65...";
                sub_403DC0((int32_t)(uintptr_t)("    test65..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t223 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4039F7 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t58_350 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_351 = stack_storage->var_m18;
                        t58_352 = *(uint32_t *)((uint32_t)t58_351);
                        *(int32_t *)((uint32_t)t58_351) = t58_352 + t58_350;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v771 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v772 = v771;
                    v773 = t223;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v775 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v775;
                    v772 = v775;
                    v773 = stack_storage->var_m18;
                }
                if (v772 != 10) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v772;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test66...";
                sub_403DC0((int32_t)(uintptr_t)("    test66..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t58_358 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_359 = *(uint32_t *)((uint32_t)v773);
                        *(int32_t *)((uint32_t)v773) = t58_359 + t58_358;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403AA4 */
                        t58_361 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t58_364 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_365 = *(uint32_t *)((uint32_t)t58_361);
                        *(int32_t *)((uint32_t)t58_361) = t58_365 + t58_364;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v782 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v783 = v782;
                    v784 = v773;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v786 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v786;
                    v783 = v786;
                    v784 = stack_storage->var_m18;
                }
                if (v783 != 10) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v783;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test67...";
                sub_403DC0((int32_t)(uintptr_t)("    test67..."));
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t58_371 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_372 = *(uint32_t *)((uint32_t)v784);
                        *(int32_t *)((uint32_t)v784) = t58_372 + t58_371;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B3D */
                        t58_374 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B66 */
                            t58_379 = stack_storage->var_m8;
                            if (t58_379) {
                                stack_storage->var_m8 = t58_379 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t58_376 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_377 = *(uint32_t *)((uint32_t)t58_374);
                        *(int32_t *)((uint32_t)t58_374) = t58_377 + t58_376;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v796 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v796;
                    v797 = v796;
                    goto L_403B8C;
                }
                v797 = (int32_t)stack_storage->var_m8;
L_403B8C:
                ;
                if (v797 != 2) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v797;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"    test68...";
                sub_403DC0((int32_t)(uintptr_t)("    test68..."));
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                        *(uint32_t *)&stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403BF6 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403C26 */
                            t58_383 = stack_storage->var_m8;
                            if (t58_383) {
                                stack_storage->var_m8 = t58_383 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                        *(uint32_t *)&stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v817 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v817;
                    v818 = v817;
                    goto L_403C49;
                }
                v818 = (int32_t)stack_storage->var_m8;
L_403C49:
                ;
                if (v818 != 2) {
                    *(int32_t *)&stack_storage->var_mF4[4] = v818;
                    *(uint32_t *)&stack_storage->var_mF4 = (uintptr_t)"failed, count = %d\n";
                    sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"succeeded\n";
                    sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
                }
                sub_404860();
                sub_404D00();
                *(uint32_t *)&stack_storage->var_mF4[4] = (uintptr_t)"End of exception test\n";
                sub_403DC0((int32_t)(uintptr_t)("End of exception test\n"));
                return 0;
L_403CE7:
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                        *(uint32_t *)&stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403D18 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)&stack_storage->var_mF4[4] = 1;
                        *(int32_t *)&stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_mDC;
                        __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mDC, 1);
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v251 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v251;
                    v252 = v251;
                    continue;
                }
                break;
            }
        }
    }
    goto L_403CE7;
}

/* neverd.entry: 0x403DC0 */
int32_t sub_403DC0(int32_t arg0) {if (!arg0) ExitProcess(49); int n = printf("%s",(const char*)arg0); fflush(0); return n;}

/* neverd.entry: 0x403DE0 */
int32_t sub_403DE0(void) {
    sub_403DC0((int32_t)(uintptr_t)("filter entered..."));
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403E00 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403E00, 0x403EB7)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x408340, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x403E2A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x403E7B, handler=0x403E8E
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x403E62
 * registration.state_store[0]: store=0x403E33, end=0x403E3A, level=0, width=4
 * registration.state_store[1]: store=0x403E3A, end=0x403E41, level=1, width=4
 * registration.state_store[2]: store=0x403E4D, end=0x403E54, level=0, width=4
 * registration.state_store[3]: store=0x403E9E, end=0x403EA5, level=-2, width=4
 */
void sub_403E00(void* arg0, void* arg1) {
    uint32_t var_m20;
    uint32_t t18_10;
    uint32_t t18_11;
    uint32_t t18_19;
    uint32_t t18_5;

    __try {
        __try {
            var_m20 = 1;
            t18_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_5 + 1;
            var_m20 = 0;
        } __finally {
            /* finally handler @ 0x403E62 */
            if (var_m20) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 1) {
                    t18_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_10 + 1;
                } else {
                    t18_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_11 + 1;
                }
            }
        }
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 1) ? (sub_403DE0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 2) {
            t18_19 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_19 + 1;
        }
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403EC0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403EC0, 0x403F71)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x408368, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x403EEA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x403F3F, handler=0x403F50
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x403F22
 * registration.state_store[0]: store=0x403EF3, end=0x403EFA, level=0, width=4
 * registration.state_store[1]: store=0x403EFA, end=0x403F01, level=1, width=4
 * registration.state_store[2]: store=0x403F0D, end=0x403F14, level=0, width=4
 * registration.state_store[3]: store=0x403F58, end=0x403F5F, level=-2, width=4
 */
void sub_403EC0(void* arg0, void* arg1) {
    uint32_t var_m20;
    uint32_t t18_10;
    uint32_t t18_16;
    uint32_t t18_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403F55;
        #endif
        __try {
            var_m20 = 1;
            t18_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_5 + 1;
            var_m20 = 0;
        } __finally {
            /* finally handler @ 0x403F22 */
            if (var_m20) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 2) {
                    sub_403DE0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_403F55;
                    #endif
                }
                t18_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_10 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 2), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 2) {
        t18_16 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_16 + 1;
    }
L_403F55:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403F80 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403F80, 0x404091)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x408390, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x403FAA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x40405C, handler=0x404070
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404042
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404003
 * registration.state_store[0]: store=0x403FB3, end=0x403FBA, level=0, width=4
 * registration.state_store[1]: store=0x403FBA, end=0x403FC1, level=1, width=4
 * registration.state_store[2]: store=0x403FC8, end=0x403FCF, level=2, width=4
 * registration.state_store[3]: store=0x403FDB, end=0x403FE2, level=1, width=4
 * registration.state_store[4]: store=0x403FEE, end=0x403FF5, level=0, width=4
 * registration.state_store[5]: store=0x404078, end=0x40407F, level=-2, width=4
 */
void sub_403F80(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t24_10;
    uint32_t t24_14;
    uint32_t t24_19;
    uint32_t t24_20;
    uint32_t t24_26;
    uint32_t t24_5;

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
                t24_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t24_5 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x404003 */
                if (var_m20) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 3) {
                        t24_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t24_10 + 3;
                        #if defined(__clang__) && defined(_MSC_VER)
                        __neverd_seh_restore(__neverd_seh_state, 1);
                        #else
                        return;
                        #endif
                    }
                    t24_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t24_14 + 1;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x404042 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_cleaned) {
                __neverd_seh_cleaned = 1;
            #endif
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 6) {
                    t24_19 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t24_19 + 3;
                } else {
                    t24_20 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t24_20 + 1;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 3), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 3) ? (sub_403DE0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t24_26 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t24_26 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4040A0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4040A0, 0x4041B3)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x4083C8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4040CA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404181, handler=0x404192
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404162
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404123
 * registration.state_store[0]: store=0x4040D3, end=0x4040DA, level=0, width=4
 * registration.state_store[1]: store=0x4040DA, end=0x4040E1, level=1, width=4
 * registration.state_store[2]: store=0x4040E8, end=0x4040EF, level=2, width=4
 * registration.state_store[3]: store=0x4040FB, end=0x404102, level=1, width=4
 * registration.state_store[4]: store=0x40410E, end=0x404115, level=0, width=4
 * registration.state_store[5]: store=0x40419A, end=0x4041A1, level=-2, width=4
 */
void sub_4040A0(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t24_10;
    uint32_t t24_14;
    uint32_t t24_19;
    uint32_t t24_20;
    uint32_t t24_27;
    uint32_t t24_5;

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
                t24_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t24_5 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x404123 */
                if (var_m20) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 4) {
                        t24_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t24_10 + 4;
                        #if defined(__clang__) && defined(_MSC_VER)
                        __neverd_seh_restore(__neverd_seh_state, 1);
                        #else
                        return;
                        #endif
                    }
                    t24_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t24_14 + 1;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x404162 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_cleaned) {
                __neverd_seh_cleaned = 1;
            #endif
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 8) {
                    t24_19 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t24_19 + 4;
                    sub_403DE0();
                } else {
                    t24_20 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t24_20 + 1;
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
        t24_27 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t24_27 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4041C0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4041C0, 0x4042AC)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x408400, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4041EA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404276, handler=0x40428B
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40425B
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404243
 * registration.state_store[0]: store=0x4041F3, end=0x4041FA, level=0, width=4
 * registration.state_store[1]: store=0x4041FA, end=0x404201, level=1, width=4
 * registration.state_store[2]: store=0x404208, end=0x40420F, level=2, width=4
 * registration.state_store[3]: store=0x40421B, end=0x404222, level=1, width=4
 * registration.state_store[4]: store=0x40422E, end=0x404235, level=0, width=4
 * registration.state_store[5]: store=0x404293, end=0x40429A, level=-2, width=4
 */
void sub_4041C0(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t19_10;
    uint32_t t19_11;
    uint32_t t19_16;
    uint32_t t19_17;
    uint32_t t19_22;
    uint32_t t19_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404290;
        #endif
        __try {
            var_m24 = 1;
            __try {
                var_m20 = 1;
                t19_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_5 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x404243 */
                if (var_m20) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 5) {
                        t19_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_10 + 5;
                    } else {
                        t19_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_11 + 1;
                    }
                }
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x40425B */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 10) {
                    t19_16 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_16 + 5;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404290;
                    #endif
                }
                t19_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_17 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 5), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 5) ? (sub_403DE0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t19_22 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_22 + 1;
    }
L_404290:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4042B0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4042B0, 0x40439D)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x408438, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4042DA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x40436B, handler=0x40437C
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40434B
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404333
 * registration.state_store[0]: store=0x4042E3, end=0x4042EA, level=0, width=4
 * registration.state_store[1]: store=0x4042EA, end=0x4042F1, level=1, width=4
 * registration.state_store[2]: store=0x4042F8, end=0x4042FF, level=2, width=4
 * registration.state_store[3]: store=0x40430B, end=0x404312, level=1, width=4
 * registration.state_store[4]: store=0x40431E, end=0x404325, level=0, width=4
 * registration.state_store[5]: store=0x404384, end=0x40438B, level=-2, width=4
 */
void sub_4042B0(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t19_10;
    uint32_t t19_11;
    uint32_t t19_16;
    uint32_t t19_17;
    uint32_t t19_23;
    uint32_t t19_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404381;
        #endif
        __try {
            var_m24 = 1;
            __try {
                var_m20 = 1;
                t19_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_5 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x404333 */
                if (var_m20) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 6) {
                        t19_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_10 + 6;
                    } else {
                        t19_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_11 + 1;
                    }
                }
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x40434B */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0xC) {
                    t19_16 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_16 + 6;
                    sub_403DE0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404381;
                    #endif
                }
                t19_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_17 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 6), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 6) {
        t19_23 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_23 + 1;
    }
L_404381:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4043A0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4043A0, 0x4044C2)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x408470, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4043CA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x40448C, handler=0x4044A1
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404471
 * registration.scope[2]: except, enclosing=1, filter=0x404439, handler=0x40444A
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x40441E
 * registration.state_store[0]: store=0x4043D3, end=0x4043DA, level=0, width=4
 * registration.state_store[1]: store=0x4043DA, end=0x4043E1, level=1, width=4
 * registration.state_store[2]: store=0x4043E8, end=0x4043EF, level=2, width=4
 * registration.state_store[3]: store=0x4043EF, end=0x4043F6, level=3, width=4
 * registration.state_store[4]: store=0x404402, end=0x404409, level=2, width=4
 * registration.state_store[5]: store=0x404415, end=0x40441C, level=1, width=4
 * registration.state_store[6]: store=0x404452, end=0x404459, level=1, width=4
 * registration.state_store[7]: store=0x40445C, end=0x404463, level=0, width=4
 * registration.state_store[8]: store=0x4044A9, end=0x4044B0, level=-2, width=4
 */
void sub_4043A0(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t19_10;
    uint32_t t19_11;
    uint32_t t19_12;
    uint32_t t19_19;
    uint32_t t19_25;
    uint32_t t19_26;
    uint32_t t19_31;
    uint32_t t19_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4044A6;
        #endif
        __try {
            var_m24 = 1;
            __try {
                __try {
                    var_m20 = 1;
                    t19_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_5 + 1;
                    var_m20 = 0;
                } __finally {
                    /* finally handler @ 0x40441E */
                    if (var_m20) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 7) {
                            t19_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_10 + 7;
                            t19_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_11 + 1;
                        } else {
                            t19_12 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_12 + 10;
                        }
                    }
                }
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 7), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 7) {
                t19_19 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_19 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x404471 */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) {
                    t19_25 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_25 + 7;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_4044A6;
                    #endif
                }
                t19_26 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_26 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 7), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) ? (sub_403DE0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t19_31 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_31 + 1;
    }
L_4044A6:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4044D0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4044D0, 0x4045F3)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x4084B0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4044FA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x4045C1, handler=0x4045D2
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4045A1
 * registration.scope[2]: except, enclosing=1, filter=0x404569, handler=0x40457A
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x40454E
 * registration.state_store[0]: store=0x404503, end=0x40450A, level=0, width=4
 * registration.state_store[1]: store=0x40450A, end=0x404511, level=1, width=4
 * registration.state_store[2]: store=0x404518, end=0x40451F, level=2, width=4
 * registration.state_store[3]: store=0x40451F, end=0x404526, level=3, width=4
 * registration.state_store[4]: store=0x404532, end=0x404539, level=2, width=4
 * registration.state_store[5]: store=0x404545, end=0x40454C, level=1, width=4
 * registration.state_store[6]: store=0x404582, end=0x404589, level=1, width=4
 * registration.state_store[7]: store=0x40458C, end=0x404593, level=0, width=4
 * registration.state_store[8]: store=0x4045DA, end=0x4045E1, level=-2, width=4
 */
void sub_4044D0(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t19_10;
    uint32_t t19_11;
    uint32_t t19_12;
    uint32_t t19_19;
    uint32_t t19_25;
    uint32_t t19_26;
    uint32_t t19_32;
    uint32_t t19_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4045D7;
        #endif
        __try {
            var_m24 = 1;
            __try {
                __try {
                    var_m20 = 1;
                    t19_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_5 + 1;
                    var_m20 = 0;
                } __finally {
                    /* finally handler @ 0x40454E */
                    if (var_m20) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 8) {
                            t19_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_10 + 8;
                            t19_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_11 + 1;
                        } else {
                            t19_12 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_12 + 10;
                        }
                    }
                }
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 8), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 8) {
                t19_19 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_19 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x4045A1 */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x20) {
                    t19_25 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_25 + 8;
                    sub_403DE0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_4045D7;
                    #endif
                }
                t19_26 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_26 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 8), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 0x20) {
        t19_32 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_32 + 1;
    }
L_4045D7:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404600 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404600, 0x404721)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x4084F0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40462A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x4046EF, handler=0x404700
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4046D4
 * registration.scope[2]: except, enclosing=1, filter=0x404699, handler=0x4046AD
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x40467E
 * registration.state_store[0]: store=0x404633, end=0x40463A, level=0, width=4
 * registration.state_store[1]: store=0x40463A, end=0x404641, level=1, width=4
 * registration.state_store[2]: store=0x404648, end=0x40464F, level=2, width=4
 * registration.state_store[3]: store=0x40464F, end=0x404656, level=3, width=4
 * registration.state_store[4]: store=0x404662, end=0x404669, level=2, width=4
 * registration.state_store[5]: store=0x404675, end=0x40467C, level=1, width=4
 * registration.state_store[6]: store=0x4046B5, end=0x4046BC, level=1, width=4
 * registration.state_store[7]: store=0x4046BF, end=0x4046C6, level=0, width=4
 * registration.state_store[8]: store=0x404708, end=0x40470F, level=-2, width=4
 */
void sub_404600(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t19_10;
    uint32_t t19_11;
    uint32_t t19_12;
    uint32_t t19_18;
    uint32_t t19_24;
    uint32_t t19_25;
    uint32_t t19_31;
    uint32_t t19_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404705;
        #endif
        __try {
            var_m24 = 1;
            __try {
                __try {
                    var_m20 = 1;
                    t19_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_5 + 1;
                    var_m20 = 0;
                } __finally {
                    /* finally handler @ 0x40467E */
                    if (var_m20) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 9) {
                            t19_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_10 + 9;
                            t19_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_11 + 1;
                        } else {
                            t19_12 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_12 + 10;
                        }
                    }
                }
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 9), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 9) ? (sub_403DE0()) : (EXCEPTION_CONTINUE_SEARCH)) {
                t19_18 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_18 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x4046D4 */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x24) {
                    t19_24 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_24 + 9;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404705;
                    #endif
                }
                t19_25 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_25 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 9), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 0x24) {
        t19_31 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_31 + 1;
    }
L_404705:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404730 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404730, 0x404853)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x408530, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40475A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404821, handler=0x404832
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404806
 * registration.scope[2]: except, enclosing=1, filter=0x4047CE, handler=0x4047DF
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x4047AE
 * registration.state_store[0]: store=0x404763, end=0x40476A, level=0, width=4
 * registration.state_store[1]: store=0x40476A, end=0x404771, level=1, width=4
 * registration.state_store[2]: store=0x404778, end=0x40477F, level=2, width=4
 * registration.state_store[3]: store=0x40477F, end=0x404786, level=3, width=4
 * registration.state_store[4]: store=0x404792, end=0x404799, level=2, width=4
 * registration.state_store[5]: store=0x4047A5, end=0x4047AC, level=1, width=4
 * registration.state_store[6]: store=0x4047E7, end=0x4047EE, level=1, width=4
 * registration.state_store[7]: store=0x4047F1, end=0x4047F8, level=0, width=4
 * registration.state_store[8]: store=0x40483A, end=0x404841, level=-2, width=4
 */
void sub_404730(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t19_10;
    uint32_t t19_11;
    uint32_t t19_12;
    uint32_t t19_19;
    uint32_t t19_25;
    uint32_t t19_26;
    uint32_t t19_32;
    uint32_t t19_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404837;
        #endif
        __try {
            var_m24 = 1;
            __try {
                __try {
                    var_m20 = 1;
                    t19_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_5 + 1;
                    var_m20 = 0;
                } __finally {
                    /* finally handler @ 0x4047AE */
                    if (var_m20) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 10) {
                            t19_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_10 + 10;
                            sub_403DE0();
                            t19_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_11 + 1;
                        } else {
                            t19_12 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_12 + 10;
                        }
                    }
                }
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 10), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 10) {
                t19_19 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_19 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x404806 */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x28) {
                    t19_25 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_25 + 10;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404837;
                    #endif
                }
                t19_26 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_26 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 10), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 0x28) {
        t19_32 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_32 + 1;
    }
L_404837:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404860 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404860, 0x404CF7)
 * highir.structured_regions=10, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x408570, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40488A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x4048BE, handler=0x4048C4
 * registration.scope[1]: except, enclosing=-2, filter=0x40492B, handler=0x404931
 * registration.scope[2]: except, enclosing=-2, filter=0x404998, handler=0x40499E
 * registration.scope[3]: except, enclosing=-2, filter=0x404A05, handler=0x404A0B
 * registration.scope[4]: except, enclosing=-2, filter=0x404A72, handler=0x404A78
 * registration.scope[5]: except, enclosing=-2, filter=0x404ADF, handler=0x404AE5
 * registration.scope[6]: except, enclosing=-2, filter=0x404B4C, handler=0x404B52
 * registration.scope[7]: except, enclosing=-2, filter=0x404BB9, handler=0x404BBF
 * registration.scope[8]: except, enclosing=-2, filter=0x404C26, handler=0x404C2C
 * registration.scope[9]: except, enclosing=-2, filter=0x404C93, handler=0x404C99
 * registration.state_store[0]: store=0x4048A7, end=0x4048AE, level=0, width=4
 * registration.state_store[1]: store=0x4048D4, end=0x4048DB, level=-2, width=4
 * registration.state_store[2]: store=0x404914, end=0x40491B, level=1, width=4
 * registration.state_store[3]: store=0x404941, end=0x404948, level=-2, width=4
 * registration.state_store[4]: store=0x404981, end=0x404988, level=2, width=4
 * registration.state_store[5]: store=0x4049AE, end=0x4049B5, level=-2, width=4
 * registration.state_store[6]: store=0x4049EE, end=0x4049F5, level=3, width=4
 * registration.state_store[7]: store=0x404A1B, end=0x404A22, level=-2, width=4
 * registration.state_store[8]: store=0x404A5B, end=0x404A62, level=4, width=4
 * registration.state_store[9]: store=0x404A88, end=0x404A8F, level=-2, width=4
 * registration.state_store[10]: store=0x404AC8, end=0x404ACF, level=5, width=4
 * registration.state_store[11]: store=0x404AF5, end=0x404AFC, level=-2, width=4
 * registration.state_store[12]: store=0x404B35, end=0x404B3C, level=6, width=4
 * registration.state_store[13]: store=0x404B62, end=0x404B69, level=-2, width=4
 * registration.state_store[14]: store=0x404BA2, end=0x404BA9, level=7, width=4
 * registration.state_store[15]: store=0x404BCF, end=0x404BD6, level=-2, width=4
 * registration.state_store[16]: store=0x404C0F, end=0x404C16, level=8, width=4
 * registration.state_store[17]: store=0x404C3C, end=0x404C43, level=-2, width=4
 * registration.state_store[18]: store=0x404C7C, end=0x404C83, level=9, width=4
 * registration.state_store[19]: store=0x404CA9, end=0x404CB0, level=-2, width=4
 */
int32_t sub_404860(void) {
    _Alignas(16) struct frame_404860 {
        uint8_t gap0[12];
        uint8_t var_m34[4];
        uint8_t var_m30[16];
        int32_t var_m20;
        uint8_t gap24[8];
        int32_t var_m14;
        uint8_t gap30[48];
    } stack_storage;
    sub_403DC0((int32_t)(uintptr_t)("    test69..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403E00((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DC0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 2) {
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DC0((int32_t)(uintptr_t)("    test70..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403EC0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DC0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 2) {
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DC0((int32_t)(uintptr_t)("    test71..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403F80((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DC0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 9) {
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DC0((int32_t)(uintptr_t)("    test72..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_4040A0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DC0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0xC) {
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DC0((int32_t)(uintptr_t)("    test73..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_4041C0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DC0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0xF) {
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DC0((int32_t)(uintptr_t)("    test74..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_4042B0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DC0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x12) {
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DC0((int32_t)(uintptr_t)("    test75..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_4043A0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DC0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x23) {
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DC0((int32_t)(uintptr_t)("    test76..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_4044D0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DC0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x28) {
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DC0((int32_t)(uintptr_t)("    test77..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404600((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DC0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x2D) {
        sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DC0((int32_t)(uintptr_t)("    test78..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404730((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DC0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x32) {
        return sub_403DC0((int32_t)(uintptr_t)("failed, count = %d\n"));
    }
    return sub_403DC0((int32_t)(uintptr_t)("succeeded\n"));
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404D00 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404D00, 0x404F90)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x408820, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x404D2A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404D68, handler=0x404D7B
 * registration.state_store[0]: store=0x404D47, end=0x404D4E, level=0, width=4
 * registration.state_store[1]: store=0x404D5C, end=0x404D63, level=-2, width=4
 * registration.state_store[2]: store=0x404D85, end=0x404D8C, level=-2, width=4
 */
int32_t sub_404D00(void) {
    _Alignas(16) struct frame_404D00 {
        uint8_t gap0[60];
        uint8_t var_m34[20];
        uint32_t var_m20;
        uint8_t gap54[8];
        int32_t var_m14;
        uint8_t gap60[48];
    } stack_storage;
    int32_t v12;
    int32_t v29;
    uint32_t v5;
    int32_t v6;

    sub_403DC0((int32_t)(uintptr_t)("    test79..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404F90((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (sub_403DC0((int32_t)(uintptr_t)("filter 2...")), EXCEPTION_EXECUTE_HANDLER) {
        v5 = stack_storage.var_m20 + 1;
        stack_storage.var_m20 = v5;
        v6 = v5;
        goto L_404D8C;
    }
    v6 = (int32_t)stack_storage.var_m20;
L_404D8C:
    ;
    sub_403DC0((v6 != 3 ? (int32_t)"failed\n" : (int32_t)"passed\n"));
    sub_403DC0((int32_t)(uintptr_t)("    test80..."));
    v12 = sub_405050();
    sub_403DC0((v12 ? (int32_t)"failed\n" : (int32_t)"passed\n"));
    sub_403DC0((int32_t)(uintptr_t)("    test81..."));
    stack_storage.var_m20 = 0;
    sub_405130((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403DC0(((int32_t)stack_storage.var_m20 == 1 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403DC0((int32_t)(uintptr_t)("    test82..."));
    stack_storage.var_m20 = 1;
    sub_4058B0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403DC0(((int32_t)stack_storage.var_m20 == 0 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403DC0((int32_t)(uintptr_t)("    test83..."));
    v29 = sub_4051C0();
    sub_403DC0((v29 ? (int32_t)"failed\n" : (int32_t)"passed\n"));
    sub_403DC0((int32_t)(uintptr_t)("    test84..."));
    stack_storage.var_m20 = 0;
    sub_4052C0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403DC0(((int32_t)stack_storage.var_m20 == 2 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403DC0((int32_t)(uintptr_t)("    test85..."));
    stack_storage.var_m20 = 0;
    sub_405390((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403DC0(((int32_t)stack_storage.var_m20 == 7 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403DC0((int32_t)(uintptr_t)("    test86..."));
    stack_storage.var_m20 = 0;
    sub_405520((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 4) {
        sub_403DC0((int32_t)(uintptr_t)("passed\n"));
    } else {
        sub_403DC0((int32_t)(uintptr_t)("failed %d\n"));
    }
    sub_403DC0((int32_t)(uintptr_t)("    test87..."));
    sub_403DC0((int32_t)(uintptr_t)("skipped\n"));
    sub_403DC0((int32_t)(uintptr_t)("    test88..."));
    stack_storage.var_m20 = 0;
    sub_405650((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 6) {
        sub_403DC0((int32_t)(uintptr_t)("passed\n"));
    } else {
        sub_403DC0((int32_t)(uintptr_t)("failed %d\n"));
    }
    sub_403DC0((int32_t)(uintptr_t)("    test89..."));
    sub_403DC0((int32_t)(uintptr_t)("skipped\n"));
    sub_403DC0((int32_t)(uintptr_t)("    test90..."));
    stack_storage.var_m20 = 0;
    sub_4059D0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20) {
        return sub_403DC0((int32_t)(uintptr_t)("failed %d\n"));
    }
    return sub_403DC0((int32_t)(uintptr_t)("passed\n"));
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404F90 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404F90, 0x40504B)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x4085F8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x404FBA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x40501A, handler=0x40502F
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40500A
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404FF7
 * registration.state_store[0]: store=0x404FC3, end=0x404FCA, level=0, width=4
 * registration.state_store[1]: store=0x404FCA, end=0x404FD1, level=1, width=4
 * registration.state_store[2]: store=0x404FD1, end=0x404FD8, level=2, width=4
 * registration.state_store[3]: store=0x404FDD, end=0x404FE4, level=1, width=4
 * registration.state_store[4]: store=0x404FE9, end=0x404FF0, level=0, width=4
 * registration.state_store[5]: store=0x405032, end=0x405039, level=-2, width=4
 */
void sub_404F90(void* arg0, void* arg1) {
    uint32_t t18_5;
    uint32_t t18_7;

    __try {
        __try {
            __try {
                t18_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_5 + 1;
            } __finally {
                /* finally handler @ 0x404FF7 */
                sub_403DC0((int32_t)(uintptr_t)("finally 1..."));
                t18_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_7 + 1;
            }
        } __finally {
            /* finally handler @ 0x40500A */
            sub_403DC0((int32_t)(uintptr_t)("finally 2..."));
        }
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), sub_403DC0((int32_t)(uintptr_t)("filter 1...")), EXCEPTION_CONTINUE_SEARCH) {
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405050 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405050, 0x40512D)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x408630, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40507A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x405122
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4050F8
 * registration.state_store[0]: store=0x40508A, end=0x405091, level=0, width=4
 * registration.state_store[1]: store=0x405095, end=0x40509C, level=1, width=4
 * registration.state_store[2]: store=0x4050EA, end=0x4050F1, level=0, width=4
 * registration.state_store[3]: store=0x405102, end=0x405109, level=-2, width=4
 */
int32_t sub_405050(void) {
    int32_t t22_7;
    int32_t v1;

    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1008]) = 1;
    v1 = 1;
    __try {
        while (1) {
            while (1) {
                if (v1) {
                    __try {
                        if (v1 == 10) {
                            return 1;
                        }
                        if (v1 == 1) {
                            goto L_4050E3;
                        }
                    } __finally {
                        /* finally handler @ 0x4050F8 */
                        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1008]) = 0;
                    }
                    v1 = 0;
                    continue;
                }
                __leave;
            }
L_4050E3:
            ;
            t22_7 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[1008]);
            v1 = t22_7;
        }
    } __finally {
        /* finally handler @ 0x405122 */
        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1008]) = 10;
    }
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405130 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405130, 0x4051B6)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x408658, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40515A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x4051B0
 * registration.scope[1]: except, enclosing=0, filter=0x405182, handler=0x405188
 * registration.state_store[0]: store=0x40516A, end=0x405171, level=0, width=4
 * registration.state_store[1]: store=0x405171, end=0x405178, level=1, width=4
 * registration.state_store[2]: store=0x40518B, end=0x405192, level=0, width=4
 * registration.state_store[3]: store=0x405192, end=0x405199, level=-2, width=4
 */
void sub_405130(void* arg0) {
    uint32_t var_m20;
    int32_t t16_4;
    uint32_t t16_8;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    var_m20 = 0;
    __try {
        __try {
            t16_4 = var_m20;
            *(int8_t *)((uint32_t)t16_4) = t16_4;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x4051B0 */
        t16_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t16_8 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4051C0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4051C0, 0x4052B2)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x408680, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4051EA, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x4052A7
 * registration.scope[1]: except, enclosing=0, filter=0x405277, handler=0x40527D
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x40526D
 * registration.state_store[0]: store=0x4051FD, end=0x405204, level=0, width=4
 * registration.state_store[1]: store=0x40520B, end=0x405212, level=2, width=4
 * registration.state_store[2]: store=0x40525F, end=0x405266, level=1, width=4
 * registration.state_store[3]: store=0x405280, end=0x405287, level=0, width=4
 * registration.state_store[4]: store=0x405287, end=0x40528E, level=-2, width=4
 */
int32_t sub_4051C0(void) {
    int32_t t22_7;
    int32_t v1;

    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1008]) = 1;
    v1 = 1;
    __try {
        __try {
            while (1) {
                while (1) {
                    if (v1) {
                        while (1) {
                            __try {
                                if (v1 != 1) {
                                    goto L_405266;
                                } else {
                                    goto L_405258;
                                }
                            } __finally {
                                /* finally handler @ 0x40526D */
                                *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1008]) = 0;
                            }
                        }
                    } else {
                        __leave;
                    }
L_405258:
                    ;
                    t22_7 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[1008]);
                    v1 = t22_7;
                }
L_405266:
                ;
                v1 = 0;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x4052A7 */
        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1008]) = 10;
    }
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4052C0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4052C0, 0x405386)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x4086B8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4052EA, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x40537A
 * registration.scope[1]: except, enclosing=0, filter=0x405313, handler=0x405319
 * registration.scope[2]: finally, enclosing=0, filter=0x0, handler=0x405348
 * registration.state_store[0]: store=0x4052F5, end=0x4052F8, level=0, width=4
 * registration.state_store[1]: store=0x4052FF, end=0x405306, level=1, width=4
 * registration.state_store[2]: store=0x40531C, end=0x405323, level=2, width=4
 * registration.state_store[3]: store=0x40534E, end=0x405355, level=0, width=4
 * registration.state_store[4]: store=0x405355, end=0x40535C, level=-2, width=4
 */
void sub_4052C0(void* arg0) {
    uint32_t var_m20;
    uint32_t t23_11;
    uint32_t t23_14;
    uint32_t t23_4;

    __try {
        var_m20 = 1;
        __try {
            t23_4 = *(uint32_t *)0;
            *(int32_t *)0 = t23_4 + 1;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            __try {
                return;
            } __finally {
                /* finally handler @ 0x405348 */
                t23_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t23_11 + 1;
            }
        }
        var_m20 = 0;
    } __finally {
        /* finally handler @ 0x40537A */
        if (var_m20) {
            t23_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t23_14 + 1;
        }
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405390 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405390, 0x405518)
 * highir.structured_regions=6, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x4086F0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4053BA, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x405512
 * registration.scope[1]: except, enclosing=0, filter=0x4054EA, handler=0x4054F0
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x4054D0
 * registration.scope[3]: except, enclosing=2, filter=0x4054AA, handler=0x4054B0
 * registration.scope[4]: finally, enclosing=3, filter=0x0, handler=0x405492
 * registration.scope[5]: except, enclosing=4, filter=0x405439, handler=0x40543F
 * registration.state_store[0]: store=0x4053D8, end=0x4053DF, level=2, width=4
 * registration.state_store[1]: store=0x4053EA, end=0x4053F1, level=3, width=4
 * registration.state_store[2]: store=0x4053F1, end=0x4053F8, level=4, width=4
 * registration.state_store[3]: store=0x405427, end=0x40542E, level=5, width=4
 * registration.state_store[4]: store=0x405430, end=0x405437, level=4, width=4
 * registration.state_store[5]: store=0x405442, end=0x405449, level=4, width=4
 * registration.state_store[6]: store=0x405475, end=0x40547C, level=3, width=4
 * registration.state_store[7]: store=0x405481, end=0x405488, level=2, width=4
 * registration.state_store[8]: store=0x4054B8, end=0x4054BF, level=2, width=4
 * registration.state_store[9]: store=0x4054C2, end=0x4054C9, level=1, width=4
 * registration.state_store[10]: store=0x4054F8, end=0x4054FF, level=0, width=4
 * registration.state_store[11]: store=0x405501, end=0x405508, level=-2, width=4
 */
int32_t sub_405390(void* arg0) {
    uint32_t var_m20;
    int32_t t20_13;
    int32_t t20_14;
    int32_t t20_16;
    uint32_t t20_17;
    uint32_t t20_18;
    uint32_t t20_21;
    int32_t t20_24;
    uint32_t t20_25;
    uint32_t t20_26;
    uint32_t t20_29;
    uint32_t t20_30;
    uint32_t t20_32;
    uint32_t t20_6;
    int32_t v1;
    int32_t v2;
    int32_t v3;
    int32_t v4;
    int32_t v5;

    var_m20 = 0;
    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1008]) = 1;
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
                                            t20_6 = *(uint32_t *)((uint32_t)v2);
                                            *(int32_t *)((uint32_t)v2) = t20_6 + 1;
                                            v3 = v2;
                                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                                            v3 = (uintptr_t)arg0;
                                        }
                                    } else {
                                        return 1;
                                    }
                                    if (*(int32_t *)(uintptr_t)(&g_409000_bytes.b[1008]) == 1) {
                                        goto L_40546B;
                                    }
                                } __finally {
                                    /* finally handler @ 0x405492 */
                                    t20_16 = var_m20;
                                    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1008]) = 0;
                                    t20_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_17 + 1;
                                    t20_18 = *(uint32_t *)((uint32_t)t20_16);
                                    *(int32_t *)((uint32_t)t20_16) = t20_18 + 1;
                                }
                            } __except (EXCEPTION_EXECUTE_HANDLER) {
                                t20_21 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_21 + 1;
                                v4 = (uintptr_t)arg0;
                                __leave;
                            }
                            t20_14 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[1008]);
                            v1 = t20_14;
                            v2 = v3;
                            continue;
                        }
                        v4 = v2;
                        __leave;
                    }
L_40546B:
                    ;
                    t20_13 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[1008]);
                    v1 = t20_13;
                    v2 = v3;
                }
            } __finally {
                /* finally handler @ 0x4054D0 */
                t20_24 = var_m20;
                *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[1008]) = 10;
                t20_25 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_25 + 1;
                t20_26 = *(uint32_t *)((uint32_t)t20_24);
                *(int32_t *)((uint32_t)t20_24) = t20_26 + 1;
            }
            v5 = v4;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            t20_29 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_29 + 1;
            v5 = (uintptr_t)arg0;
        }
        t20_30 = *(uint32_t *)((uint32_t)v5);
        *(int32_t *)((uint32_t)v5) = t20_30 + 1;
    } __finally {
        /* finally handler @ 0x405512 */
        t20_32 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_32 + 1;
    }
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405520 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405520, 0x405641)
 * highir.structured_regions=7, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x408748, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40554A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x40563B
 * registration.scope[1]: except, enclosing=0, filter=0x405617, handler=0x40561D
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x405611
 * registration.scope[3]: except, enclosing=2, filter=0x4055E9, handler=0x4055EF
 * registration.scope[4]: finally, enclosing=3, filter=0x0, handler=0x4055E3
 * registration.scope[5]: except, enclosing=4, filter=0x40558C, handler=0x405592
 * registration.scope[6]: finally, enclosing=4, filter=0x0, handler=0x4055C1
 * registration.state_store[0]: store=0x405555, end=0x405558, level=0, width=4
 * registration.state_store[1]: store=0x405558, end=0x40555F, level=1, width=4
 * registration.state_store[2]: store=0x40555F, end=0x405566, level=2, width=4
 * registration.state_store[3]: store=0x405566, end=0x40556D, level=3, width=4
 * registration.state_store[4]: store=0x40556D, end=0x405574, level=4, width=4
 * registration.state_store[5]: store=0x405574, end=0x40557B, level=5, width=4
 * registration.state_store[6]: store=0x405580, end=0x405587, level=4, width=4
 * registration.state_store[7]: store=0x405595, end=0x40559C, level=6, width=4
 * registration.state_store[8]: store=0x4055C7, end=0x4055CE, level=4, width=4
 * registration.state_store[9]: store=0x4055CE, end=0x4055D5, level=3, width=4
 * registration.state_store[10]: store=0x4055DA, end=0x4055E1, level=2, width=4
 * registration.state_store[11]: store=0x4055F2, end=0x4055F9, level=2, width=4
 * registration.state_store[12]: store=0x4055FC, end=0x405603, level=1, width=4
 * registration.state_store[13]: store=0x405608, end=0x40560F, level=0, width=4
 * registration.state_store[14]: store=0x405620, end=0x405627, level=0, width=4
 * registration.state_store[15]: store=0x40562A, end=0x405631, level=-2, width=4
 */
void sub_405520(void* arg0) {
    uint32_t t19_10;
    uint32_t t19_12;
    uint32_t t19_16;
    uint32_t t19_20;
    uint32_t t19_4;

    __try {
        __try {
            __try {
                __try {
                    __try {
                        __try {
                            t19_4 = *(uint32_t *)0;
                            *(int32_t *)0 = t19_4 + 1;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            __try {
                                goto L_4055AC;
                            } __finally {
                                /* finally handler @ 0x4055C1 */
                                t19_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_10 + 1;
                            }
                        }
                    } __finally {
                        /* finally handler @ 0x4055E3 */
                        t19_12 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_12 + 1;
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                }
            } __finally {
                /* finally handler @ 0x405611 */
                t19_16 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_16 + 1;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x40563B */
        t19_20 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_20 + 1;
    }
    goto L_4055AF;
L_4055AC:
    ;
L_4055AF:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405650 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405650, 0x4057B1)
 * highir.structured_regions=8, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x4087B0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40567A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x4057AB
 * registration.scope[1]: except, enclosing=0, filter=0x40577D, handler=0x405783
 * registration.scope[2]: except, enclosing=1, filter=0x40576B, handler=0x405771
 * registration.scope[3]: except, enclosing=2, filter=0x405759, handler=0x40575F
 * registration.scope[4]: except, enclosing=3, filter=0x405745, handler=0x40574D
 * registration.scope[5]: except, enclosing=4, filter=0x405731, handler=0x405739
 * registration.scope[6]: except, enclosing=5, filter=0x405710, handler=0x40571B
 * registration.scope[7]: except, enclosing=6, filter=0x4056F0, handler=0x405704
 * registration.state_store[0]: store=0x40568B, end=0x405692, level=1, width=4
 * registration.state_store[1]: store=0x405692, end=0x405699, level=2, width=4
 * registration.state_store[2]: store=0x405699, end=0x4056A0, level=3, width=4
 * registration.state_store[3]: store=0x4056A0, end=0x4056A7, level=4, width=4
 * registration.state_store[4]: store=0x4056A7, end=0x4056AE, level=5, width=4
 * registration.state_store[5]: store=0x4056AE, end=0x4056B5, level=6, width=4
 * registration.state_store[6]: store=0x4056B5, end=0x4056BC, level=7, width=4
 * registration.state_store[7]: store=0x4056C1, end=0x4056C8, level=6, width=4
 * registration.state_store[8]: store=0x4056C8, end=0x4056CF, level=5, width=4
 * registration.state_store[9]: store=0x4056CF, end=0x4056D6, level=4, width=4
 * registration.state_store[10]: store=0x4056D6, end=0x4056DD, level=3, width=4
 * registration.state_store[11]: store=0x4056DD, end=0x4056E4, level=2, width=4
 * registration.state_store[12]: store=0x4056E4, end=0x4056EB, level=1, width=4
 * registration.state_store[13]: store=0x405707, end=0x40570E, level=6, width=4
 * registration.state_store[14]: store=0x405728, end=0x40572F, level=5, width=4
 * registration.state_store[15]: store=0x40573C, end=0x405743, level=4, width=4
 * registration.state_store[16]: store=0x405750, end=0x405757, level=3, width=4
 * registration.state_store[17]: store=0x405762, end=0x405769, level=2, width=4
 * registration.state_store[18]: store=0x405774, end=0x40577B, level=1, width=4
 * registration.state_store[19]: store=0x405786, end=0x40578D, level=0, width=4
 * registration.state_store[20]: store=0x40578D, end=0x405794, level=-2, width=4
 */
void sub_405650(void* arg0) {
    uint32_t var_m20;
    int32_t t17_14;
    uint32_t t17_15;
    uint32_t t17_27;
    uint32_t t17_4;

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
                                    t17_4 = *(uint32_t *)0;
                                    *(int32_t *)0 = t17_4 + 1;
                                } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 1) ? (*(int32_t *)var_m20) : (EXCEPTION_CONTINUE_SEARCH)) {
                                }
                            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), EXCEPTION_EXECUTE_HANDLER) {
                                t17_14 = var_m20;
                                t17_15 = *(uint32_t *)((uint32_t)t17_14);
                                *(int32_t *)((uint32_t)t17_14) = t17_15 + 2;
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
        /* finally handler @ 0x4057AB */
        t17_27 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_27 + 1;
    }
    return;
}

/* neverd.entry: 0x4057C0 */
int32_t sub_4057C0(void* arg0, int32_t arg1);

/* neverd.entry: 0x4057E0 */
void sub_4057E0(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4057F0 */
/* neverd.exception: encoding=x86-cxx-funcinfo, status=complete, personality=__CxxFrameHandler3
 * code=[0x4057F0, 0x4058B0)
 * highir.structured_regions=0, fallback_regions=2
 * registration.handler=0x406835, scope_table=0x408878, frame_offset=-12, try_level_offset=-4, entry_level=-1, install=0x40580F, remove=0x0
 * registration.state_store[0]: store=0x40581F, end=0x405826, level=0, width=4
 * registration.state_store[1]: store=0x405858, end=0x40585F, level=-1, width=4
 * registration.state_store[2]: store=0x405880, end=0x405884, level=1, width=1
 * cxx.format=fh3, states=2, try_blocks=0, ip_states=0
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x406820
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x406828
 */
int32_t sub_4057F0(void);

/* neverd.entry: 0x405890 */
_Noreturn void sub_405890(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4058B0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4058B0, 0x405A1E)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x408840, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4058DA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x405981, handler=0x405987
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4058FD
 * registration.state_store[0]: store=0x4058EA, end=0x4058F1, level=0, width=4
 * registration.state_store[1]: store=0x4058F1, end=0x4058F8, level=1, width=4
 * registration.state_store[2]: store=0x405978, end=0x40597F, level=-2, width=4
 * registration.state_store[3]: store=0x40598A, end=0x405991, level=-2, width=4
 */
int32_t sub_4058B0(void* arg0) {extern void Test82(long *); Test82((long *)arg0);return 0;}

/* neverd.entry: 0x4059D0 */
int32_t sub_4059D0(void* arg0) {extern void Test90(long *); Test90((long *)arg0);return 0;}

/* neverd.entry: 0x4059E1 */
int32_t sub_4059E1(int32_t arg0, void* arg1, int32_t arg2, int32_t arg3, int32_t arg4);

/* neverd.entry: 0x405A10 */
void sub_405A10(int32_t arg0);

/* neverd.entry: 0x405A1E */
int32_t sub_405A1E(void* arg0, int32_t arg1);

/* neverd.entry: 0x405A41 */
int32_t sub_405A41(void);

/* neverd.entry: 0x405AEC */
int32_t sub_405AEC(void);

/* neverd.entry: 0x405AF4 */
int32_t sub_405AF4(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405B06 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405B06, 0x405C8B)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x4088D0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x405B0D, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x405C30, handler=0x405C44
 * registration.state_store[0]: store=0x405B27, end=0x405B2E, level=0, width=4
 * registration.state_store[1]: store=0x405B65, end=0x405B6C, level=-2, width=4
 * registration.state_store[2]: store=0x405C25, end=0x405C2C, level=-2, width=4
 * registration.state_store[3]: store=0x405C5B, end=0x405C62, level=-2, width=4
 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) int32_t sub_405B06(void);
static int32_t __fastcall neverd_startup_sub_405B06(uint32_t neverd_startup_reg) __asm__("neverd_startup_sub_405B06");
static __attribute__((used, noinline)) int32_t __fastcall neverd_startup_sub_405B06(uint32_t neverd_startup_reg);

/* neverd.entry: 0x405C8B */
int32_t sub_405C8B(void);

/* neverd.entry: 0x405C95 */
int32_t sub_405C95(int32_t arg0);

/* neverd.entry: 0x405CBD */
__attribute__((naked)) int32_t sub_405CBD(void);

/* neverd.entry: 0x405CC0 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_405CC0(const uint32_t *saved);
__attribute__((naked)) int32_t sub_405CC0(void);

/* neverd.entry: 0x405DB8 */
void sub_405DB8(int32_t arg0);

/* neverd.entry: 0x405DC6 */
int32_t sub_405DC6(void* arg0, int32_t arg1);

/* neverd.entry: 0x405E08 */
int32_t sub_405E08(void);

/* neverd.entry: 0x405E3A */
int8_t sub_405E3A(int32_t arg0);

/* neverd.entry: 0x405E73 */
int8_t sub_405E73(int32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405EFA */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405EFA, 0x405F91)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4059E1, scope_table=0x4088F0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x405F01, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x405F62, handler=0x405F75
 * registration.state_store[0]: store=0x405F06, end=0x405F0D, level=0, width=4
 * registration.state_store[1]: store=0x405F57, end=0x405F5E, level=-2, width=4
 * registration.state_store[2]: store=0x405F78, end=0x405F7F, level=-2, width=4
 */
int8_t sub_405EFA(int32_t arg0);

/* neverd.entry: 0x405F91 */
int32_t sub_405F91(int32_t arg0);

/* neverd.entry: 0x405FAE */
int8_t sub_405FAE(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x405FD6 */
int32_t sub_405FD6(int32_t arg0);

/* neverd.entry: 0x406004 */
int32_t sub_406004(int32_t arg0);

/* neverd.entry: 0x406019 */
int32_t sub_406019(void);

/* neverd.entry: 0x406066 */
void sub_406066(void);

/* neverd.entry: 0x4060B1 */
int32_t sub_4060B1(void);

/* neverd.entry: 0x4060B4 */
int32_t sub_4060B4(void);

/* neverd.entry: 0x4060B8 */
int32_t sub_4060B8(void);

/* neverd.entry: 0x4060BE */
void sub_4060BE(void);

/* neverd.entry: 0x4060CA */
int8_t sub_4060CA(void);

/* neverd.entry: 0x4060CD */
int32_t sub_4060CD(void);

/* neverd.entry: 0x4060EE */
void sub_4060EE(void);

/* neverd.entry: 0x4060F1 */
int32_t sub_4060F1(void);

/* neverd.entry: 0x4060F7 */
int32_t sub_4060F7(void);

/* neverd.entry: 0x406114 */
int32_t sub_406114(void);

/* neverd.entry: 0x406120 */
int32_t sub_406120(void);

/* neverd.entry: 0x406126 */
int32_t sub_406126(void);

/* neverd.entry: 0x40612C */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) int32_t sub_40612C(int32_t arg0);

/* neverd.entry: 0x406241 */
int32_t sub_406241(void);

/* neverd.entry: 0x406246 */
int32_t sub_406246(void);

/* neverd.entry: 0x406288 */
int32_t sub_406288(void);

/* neverd.entry: 0x406294 */
int32_t sub_406294(void* arg0);

/* neverd.entry: 0x4062EA */
void sub_4062EA(void);

/* neverd.entry: 0x4062F5 */
void sub_4062F5(void);

/* neverd.entry: 0x406321 */
void sub_406321(void);

/* neverd.entry: 0x406350 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,naked)) static void neverd_cookie4_sub_406350(void);
__attribute__((used,naked)) static uint32_t neverd_handler4_sub_406350(uint32_t record, uint32_t frame, uint32_t context, uint32_t dispatcher);
__attribute__((naked)) int32_t sub_406350(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x406395 */
void sub_406395(int32_t arg0);

/* neverd.entry: 0x40639A */
__attribute__((target("xsave")))
int32_t sub_40639A(void);

/* neverd.entry: 0x4066B4 */
int32_t sub_4066B4(void);

/* neverd.entry: 0x4066C0 */
_Noreturn void sub_4066C0(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4066C6 */
int32_t sub_4066C6(void);

/* neverd.entry: 0x4066CC */
int32_t sub_4066CC(void) {
    return (int32_t)_seh_longjmp_unwind4();
}

/* neverd.entry: 0x4066D2 */
/* sub_4066D2 jumps to the import _setjmp3 through _imp___setjmp3,
   which receives every argument passed here, the variadic ones too.
   C cannot pass those on: the stub is the import, and a call to it
   is a call to _setjmp3. */

/* neverd.entry: 0x4066D8 */
_Noreturn void sub_4066D8(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4066DE */
int32_t sub_4066DE(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

/* neverd.entry: 0x4066E4 */
int32_t sub_4066E4(void);

/* neverd.entry: 0x4066EA */
int32_t sub_4066EA(void);

/* neverd.entry: 0x4066F0 */
int32_t sub_4066F0(void);

/* neverd.entry: 0x4066F6 */
int32_t sub_4066F6(void);

/* neverd.entry: 0x4066FC */
int32_t sub_4066FC(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x406702 */
int32_t sub_406702(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x406708 */
neverd_xmm_libm_sse2_exp_precise __attribute__((vectorcall)) sub_406708(neverd_xmm_libm_sse2_exp_precise value);

/* neverd.entry: 0x40670E */
neverd_xmm_libm_sse2_log_precise __attribute__((vectorcall)) sub_40670E(neverd_xmm_libm_sse2_log_precise value);

/* neverd.entry: 0x406714 */
int32_t sub_406714(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x40671A */
void sub_40671A(int32_t arg0);

/* neverd.entry: 0x406720 */
void sub_406720(int32_t arg0);

/* neverd.entry: 0x406726 */
int32_t sub_406726(int32_t arg0);

/* neverd.entry: 0x40672C */
int32_t sub_40672C(void);

/* neverd.entry: 0x406732 */
int32_t sub_406732(void);

/* neverd.entry: 0x406738 */
void sub_406738(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x40673E */
int32_t sub_40673E(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x406744 */
_Noreturn void sub_406744(int32_t arg0);

/* neverd.entry: 0x40674A */
_Noreturn void sub_40674A(int32_t arg0);

/* neverd.entry: 0x406750 */
int32_t sub_406750(int32_t arg0);

/* neverd.entry: 0x406756 */
int32_t sub_406756(void);

/* neverd.entry: 0x40675C */
int32_t sub_40675C(void);

/* neverd.entry: 0x406762 */
void sub_406762(void);

/* neverd.entry: 0x406768 */
void sub_406768(void);

/* neverd.entry: 0x40676E */
void sub_40676E(int32_t arg0);

/* neverd.entry: 0x406774 */
int32_t sub_406774(int32_t arg0);

/* neverd.entry: 0x40677A */
int32_t sub_40677A(int32_t arg0);

/* neverd.entry: 0x406780 */
int32_t sub_406780(void);

/* neverd.entry: 0x406786 */
int32_t sub_406786(int32_t arg0);

/* neverd.entry: 0x40678C */
int32_t sub_40678C(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x406792 */
int32_t sub_406792(int32_t arg0);

/* neverd.entry: 0x406798 */
_Noreturn void sub_406798(void);

/* neverd.entry: 0x40679E */
void sub_40679E(int32_t arg0);

/* neverd.entry: 0x4067A4 */
int32_t sub_4067A4(int32_t arg0, int32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406820 */
void sub_406820(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406828 */
void sub_406828(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406835 */
int32_t sub_406835(int32_t arg0, void* arg1, int32_t arg2, int32_t arg3);

int _fltused;
void mainCRTStartup(void) { g_407000_bytes.w[51]=(uintptr_t)&_controlfp_s; unsigned val=sub_401530();fflush(0);ExitProcess(val); }
