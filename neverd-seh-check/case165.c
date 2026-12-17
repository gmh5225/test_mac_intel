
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
void sub_401430(void*);
int32_t sub_4014B0(void);
int32_t sub_403C90(int32_t);
int32_t sub_403CB0(void);
void sub_403CD0(void*, void*);
void sub_403D80(void*, void*);
void sub_403E30(void*, void*);
void sub_403F40(void*, void*);
void sub_404050(void*, void*);
void sub_404140(void*, void*);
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
void sub_4059D5(int32_t);
int32_t sub_4059E3(void*, int32_t);
int32_t sub_405A27(void);
int8_t sub_405A59(int32_t);
int8_t sub_405A92(int32_t);
int8_t sub_405B19(int32_t);
int32_t sub_405BAD(int32_t);
int8_t sub_405BCA(int32_t, int32_t);
int32_t sub_405BF2(int32_t);
int32_t sub_405C1F(int32_t);
int32_t sub_405C34(void);
void sub_405C81(void);
int32_t sub_405CCC(void);
int32_t sub_405CCF(void);
int32_t sub_405CD3(void);
void sub_405CD9(void);
int8_t sub_405CE5(void);
int32_t sub_405CE8(void);
void sub_405D09(void);
int32_t sub_405D0C(void);
int32_t sub_405D12(void);
int32_t sub_405D2F(void);
int32_t sub_405D3B(void);
int32_t sub_405D41(void);
int32_t sub_405D47(int32_t);
int32_t sub_405E62(void);
int32_t sub_405E67(void);
int32_t sub_405EAA(void);
int32_t sub_405EB6(void*);
void sub_405F0C(void);
void sub_405F14(void);
void sub_405F40(void);
int32_t sub_405FB5(int32_t, void*, int32_t, int32_t, int32_t);
void sub_405FE4(int32_t);
int32_t sub_405FE9(void);
int32_t sub_4061BA(void);
void sub_4061C6(int32_t);
int32_t sub_4061D4(int32_t);
int32_t sub_4061FC(void);
int32_t sub_406308(void);
int32_t sub_406320(void);
int32_t sub_4063E0(int32_t, int32_t);
void sub_406460(void);
void sub_406468(void);
int32_t sub_406475(int32_t, int32_t, int32_t, int32_t);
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
extern void _longjmpex(int32_t *, int32_t);
extern int32_t _register_onexit_function(struct _onexit_table_t *, int32_t (*)(void));
extern void _register_thread_local_exe_atexit_callback(_tls_callback_type);
extern int32_t _seh_filter_exe(unsigned long, struct _EXCEPTION_POINTERS *);
extern int _seh_longjmp_unwind();
extern void _set_app_type(enum _crt_app_type);
extern int32_t _set_fmode(int32_t);
extern int32_t _set_new_mode(int32_t);
extern __attribute__((returns_twice)) int32_t _setjmp3(int32_t *, int32_t, ...);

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
extern void terminate(void) __attribute__((noreturn));

extern void *_imp___controlfp_s;

extern unsigned char __ImageBase[];
union g_405730_bytes_words { uintptr_t w[13]; unsigned char b[52]; };
extern union g_405730_bytes_words g_405730_bytes;
union g_407000_bytes_words { uintptr_t w[1899]; unsigned char b[7596]; };
extern union g_407000_bytes_words g_407000_bytes;
union g_409000_bytes_words { uintptr_t w[240]; unsigned char b[960]; };
extern union g_409000_bytes_words g_409000_bytes;
/* neverd.image: 0x405730 .. 0x405761 */
union g_405730_bytes_words g_405730_bytes = { .w = {
  0x405691u, 0x4056A4u, 0x4056ADu, 0x4056C0u, 0x4056D3u, 0x4056E6u, 0xCCCCCCCCu, 0xCCCCCCCCu,
  0xFFFE2BE8u, 0x244C8BFFu, 0x9048A104u, 0x1890040u, 0xC3u
} };
/* neverd.image: 0x407000 .. 0x408DAC */
union g_407000_bytes_words g_407000_bytes = { .w = {
  0x88A0u, 0x8D84u, 0x8D70u, 0x8D54u, 0x8D36u, 0x8D1Au, 0x8D06u, 0x8CF0u,
  0x8CD6u, 0x8CC0u, 0x8CAAu, 0x8C90u, 0x8D98u, 0, 0x892Cu, 0x8996u,
  0x88C0u, 0x8942u, 0x8958u, 0x896Eu, 0x890Au, 0x88F4u, 0x88E2u, 0x8916u,
  0x898Cu, 0x88CEu, 0, 0x8BE4u, 0x8B72u, 0, 0x8B5Cu, 0,
  0x8A18u, 0x8A54u, 0x89FEu, 0, 0x8B24u, 0x8A68u, 0x8B92u, 0x8B1Au,
  0x8BCAu, 0x8BD8u, 0x8AA4u, 0x8AFEu, 0x8A44u, 0x8A82u, 0x8AC6u, 0x8AE8u,
  0x8A32u, 0x8AE0u, 0x8BAEu, 0x89EEu, 0x8AD2u, 0x8B2Eu, 0x8B0Cu, 0,
  0x8AF0u, 0x89D4u, 0x89C2u, 0x8B82u, 0, 0x405D09u, 0, 0x405837u,
  0, 0, 0x405784u, 0x40582Fu, 0, 0, 0, 0,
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
  (uintptr_t)&g_409000_bytes.b[144], (uintptr_t)&g_409000_bytes.b[224], 0, 0x960F3523u, 0, 0xDu, 0x2B4u, 0x7A08u,
  0x6408u, 0, 0x960F3523u, 0, 0x10u, 0x24u, 0x7CBCu, 0x66BCu,
  0xBCu, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, (uintptr_t)&g_409000_bytes.b[24],
  (uintptr_t)&g_407000_bytes.b[2440], 0x3u, (uintptr_t)&g_407000_bytes.b[244], 0, 0, 0, 0x100u, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  (uintptr_t)&g_407000_bytes.b[2452], 0, 0, 0, 0, 0, (uintptr_t)&g_409000_bytes.b[132], 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, (uintptr_t)&g_409000_bytes.b[44], (uintptr_t)&g_407000_bytes.b[2388], 0, 0, 0x1u,
  (uintptr_t)&g_407000_bytes.b[2404], (uintptr_t)&g_407000_bytes.b[2412], 0, (uintptr_t)&g_409000_bytes.b[44], 0, 0, 0xFFFFFFFFu, 0,
  0x40u, (uintptr_t)&g_407000_bytes.b[2388], 0x5FB5u, 0x62FCu, 0x6475u, 0x18u, 0x80028002u, 0x79ACu,
  0x4Cu, 0x79F8u, 0x10u, 0x2341u, 0x2345u, 0x236Au, 0x2370u, 0x4F76u,
  0x4F8Bu, 0x50E9u, 0x50ECu, 0x526Cu, 0x526Fu, 0x52AAu, 0x52ADu, 0x532Eu,
  0x5331u, 0x544Fu, 0x5452u, 0x5490u, 0x54B4u, 0x54B9u, 0x1000u, 0x4761u,
  0x6460u, 0x21u, 0, 0x1000u, 0x5460u, 0x7865742Eu, 0x6E6D2474u, 0,
  0x6460u, 0x21u, 0x7865742Eu, 0x782474u, 0x7000u, 0xF4u, 0x6164692Eu, 0x35246174u,
  0, 0x70F4u, 0x4u, 0x6330302Eu, 0x6766u, 0x70F8u, 0x4u, 0x5452432Eu,
  0x41435824u, 0, 0x70FCu, 0x4u, 0x5452432Eu, 0x41435824u, 0x41u, 0x7100u,
  0x4u, 0x5452432Eu, 0x5A435824u, 0, 0x7104u, 0x4u, 0x5452432Eu, 0x41495824u,
  0, 0x7108u, 0x4u, 0x5452432Eu, 0x41495824u, 0x41u, 0x710Cu, 0x4u,
  0x5452432Eu, 0x41495824u, 0x43u, 0x7110u, 0x4u, 0x5452432Eu, 0x5A495824u, 0,
  0x7114u, 0x4u, 0x5452432Eu, 0x41505824u, 0, 0x7118u, 0x4u, 0x5452432Eu,
  0x5A505824u, 0, 0x711Cu, 0x4u, 0x5452432Eu, 0x41545824u, 0, 0x7120u,
  0x8u, 0x5452432Eu, 0x5A545824u, 0, 0x7128u, 0x818u, 0x6164722Eu, 0x6174u,
  0x7940u, 0x48u, 0x6164722Eu, 0x72246174u, 0, 0x7988u, 0xCu, 0x6164722Eu,
  0x73246174u, 0x74616478u, 0x61u, 0x7994u, 0x74u, 0x6164722Eu, 0x76246174u, 0x6D746C6Fu,
  0x64u, 0x7A08u, 0x2D8u, 0x6164722Eu, 0x7A246174u, 0x62647A7Au, 0x67u, 0x7CE0u,
  0x4u, 0x6374722Eu, 0x41414924u, 0, 0x7CE4u, 0x4u, 0x6374722Eu, 0x5A5A4924u,
  0, 0x7CE8u, 0x4u, 0x6374722Eu, 0x41415424u, 0, 0x7CECu, 0x4u,
  0x6374722Eu, 0x5A5A5424u, 0, 0x7CF0u, 0xA1Cu, 0x6164782Eu, 0x78246174u, 0,
  0x870Cu, 0x8Cu, 0x6164692Eu, 0x32246174u, 0, 0x8798u, 0x14u, 0x6164692Eu,
  0x33246174u, 0, 0x87ACu, 0xF4u, 0x6164692Eu, 0x34246174u, 0, 0x88A0u,
  0x50Cu, 0x6164692Eu, 0x36246174u, 0, 0x9000u, 0x20u, 0x7461642Eu, 0x61u,
  0x9020u, 0xCu, 0x7461642Eu, 0x722461u, 0x902Cu, 0x1Cu, 0x7461642Eu, 0x73722461u,
  0, 0x9048u, 0x378u, 0x7373622Eu, 0, 0xA000u, 0x60u, 0x7273722Eu,
  0x31302463u, 0, 0xA060u, 0x180u, 0x7273722Eu, 0x32302463u, 0, 0x20u,
  0x2DB7CE6Eu, 0x5116AC2Bu, 0xDBFD47D5u, 0xED691C34u, 0xE6761B9Fu, 0x68781371u, 0x7D32FFD6u, 0x960F3523u,
  0, 0, 0, 0, 0xFFFFFFFFu, 0, 0x401120u, 0,
  0xFFFFFFFFu, 0, 0x401195u, 0, 0xFFFFFFFFu, 0, 0x401217u, 0,
  0, 0x401211u, 0xFFFFFFFFu, 0, 0x4012DAu, 0, 0x4012A3u, 0x4012B3u,
  0xFFFFFFFFu, 0x401326u, 0x401335u, 0, 0xFFFFFFFFu, 0, 0x40149Eu, 0,
  0, 0x401477u, 0xFFFFFFFFu, 0, 0x401553u, 0xFFFFFFFFu, 0x401595u, 0x401599u,
  0xFFFFFFFFu, 0x40160Du, 0x401611u, 0xFFFFFFFFu, 0x401685u, 0x401689u, 0xFFFFFFFFu, 0x4016EBu,
  0x4016EFu, 0xFFFFFFFFu, 0x40178Au, 0x40178Eu, 0x5u, 0, 0x40177Cu, 0xFFFFFFFFu,
  0x40182Bu, 0x40182Fu, 0x7u, 0, 0x40181Du, 0xFFFFFFFFu, 0x4018A9u, 0x4018BFu,
  0xFFFFFFFFu, 0x401932u, 0x401948u, 0xFFFFFFFFu, 0x4019B5u, 0x4019CBu, 0xFFFFFFFFu, 0x401A36u,
  0x401A4Cu, 0xFFFFFFFFu, 0x401AB8u, 0x401ACEu, 0xFFFFFFFFu, 0x401AF3u, 0x401B05u, 0xFFFFFFFFu,
  0x401BA0u, 0x401BB6u, 0xFFFFFFFFu, 0x401BDBu, 0x401BEDu, 0xFFFFFFFFu, 0, 0x401CD7u,
  0x11u, 0x401CA7u, 0x401CBDu, 0xFFFFFFFFu, 0, 0x401D58u, 0x13u, 0,
  0x401D27u, 0xFFFFFFFFu, 0, 0x401E0Cu, 0x15u, 0, 0x401E04u, 0x16u,
  0x401DE4u, 0x401DEAu, 0xFFFFFFFFu, 0, 0x401E90u, 0x18u, 0, 0x401E5Cu,
  0xFFFFFFFFu, 0, 0x401EFBu, 0xFFFFFFFFu, 0, 0x401F60u, 0xFFFFFFFFu, 0,
  0x403B9Cu, 0xFFFFFFFFu, 0, 0x402088u, 0xFFFFFFFFu, 0x4020DBu, 0x4020E1u, 0x1Eu,
  0, 0x403BF1u, 0xFFFFFFFFu, 0x4021B5u, 0x4021BBu, 0x20u, 0, 0x4021A4u,
  0x21u, 0, 0x403BFFu, 0x22u, 0, 0x40219Cu, 0xFFFFFFFFu, 0x40224Eu,
  0x402254u, 0x24u, 0, 0x402246u, 0x25u, 0, 0x402228u, 0xFFFFFFFFu,
  0x4022DBu, 0x4022E1u, 0x27u, 0, 0x4022C9u, 0x28u, 0, 0x403C78u,
  0x29u, 0, 0x4022C1u, 0xFFFFFFFFu, 0x402387u, 0x40238Du, 0x2Bu, 0x402357u,
  0x402367u, 0xFFFFFFFFu, 0x402408u, 0x40241Eu, 0xFFFFFFFFu, 0x4024ABu, 0x4024B1u, 0xFFFFFFFFu,
  0, 0x40254Cu, 0xFFFFFFFFu, 0x4025F9u, 0x4025FFu, 0x30u, 0x4025CDu, 0x4025D3u,
  0xFFFFFFFFu, 0, 0x4026C5u, 0x32u, 0, 0x4026B8u, 0xFFFFFFFFu, 0,
  0x402732u, 0xFFFFFFFFu, 0, 0x4027CEu, 0x35u, 0, 0x4027ABu, 0xFFFFFFFFu,
  0, 0x40286Eu, 0x37u, 0, 0x402861u, 0xFFFFFFFFu, 0x4028FEu, 0x402904u,
  0xFFFFFFFFu, 0, 0x40299Fu, 0xFFFFFFFFu, 0x402A46u, 0x402A4Cu, 0x3Bu, 0x402A1Au,
  0x402A20u, 0xFFFFFFFFu, 0, 0x402B10u, 0x3Du, 0, 0x402B03u, 0xFFFFFFFFu,
  0, 0x402B56u, 0xFFFFFFFFu, 0, 0x402BFCu, 0x40u, 0, 0x402BC9u,
  0xFFFFFFFFu, 0, 0x402C72u, 0x42u, 0, 0x402C68u, 0xFFFFFFFFu, 0x402CDAu,
  0x402CE0u, 0xFFFFFFFFu, 0, 0x402D56u, 0xFFFFFFFFu, 0x402DEDu, 0x402DF3u, 0x46u,
  0x402DCBu, 0x402DD1u, 0xFFFFFFFFu, 0, 0x402EABu, 0x48u, 0, 0x402E74u,
  0xFFFFFFFFu, 0, 0x402F08u, 0xFFFFFFFFu, 0, 0x402FA3u, 0x4Bu, 0,
  0x402F83u, 0xFFFFFFFFu, 0, 0x40303Fu, 0x4Du, 0, 0x403035u, 0xFFFFFFFFu,
  0, 0x4030D8u, 0xFFFFFFFFu, 0, 0x403170u, 0xFFFFFFFFu, 0, 0x4031EFu,
  0xFFFFFFFFu, 0, 0x4032BAu, 0x52u, 0, 0x40327Bu, 0xFFFFFFFFu, 0,
  0x403379u, 0x54u, 0, 0x403361u, 0xFFFFFFFFu, 0x4033D7u, 0x4033DBu, 0xFFFFFFFFu,
  0, 0x403421u, 0xFFFFFFFFu, 0, 0x403491u, 0xFFFFFFFFu, 0, 0x4034C0u,
  0xFFFFFFFFu, 0x403536u, 0x40353Au, 0xFFFFFFFFu, 0x403567u, 0x40356Eu, 0xFFFFFFFFu, 0x403602u,
  0x403608u, 0x5Cu, 0x4035D1u, 0x4035D7u, 0xFFFFFFFFu, 0x4036FEu, 0x403704u, 0x5Eu,
  0x4036D5u, 0x4036DBu, 0xFFFFFFFFu, 0x4037ACu, 0x4037B2u, 0x60u, 0, 0x403791u,
  0xFFFFFFFFu, 0x403853u, 0x403859u, 0x62u, 0, 0x40383Du, 0xFFFFFFFFu, 0x4038EEu,
  0x4038F4u, 0x64u, 0, 0x4038D1u, 0xFFFFFFFFu, 0x40399Bu, 0x4039A1u, 0x66u,
  0, 0x40397Eu, 0xFFFFFFFFu, 0x403A4Fu, 0x403A55u, 0x68u, 0, 0x403A17u,
  0x68u, 0, 0x403A40u, 0xFFFFFFFFu, 0x403B0Cu, 0x403B12u, 0x6Bu, 0,
  0x403AD0u, 0x6Bu, 0, 0x403B00u, 0xFFFFFFFFu, 0x403D42u, 0x403D55u, 0,
  0, 0x403D25u, 0xFFFFFFFFu, 0x403DF2u, 0x403E03u, 0, 0, 0x403DD5u,
  0xFFFFFFFFu, 0x403EFFu, 0x403F13u, 0, 0, 0x403EE2u, 0x1u, 0,
  0x403EA6u, 0, 0xFFFFFFFFu, 0x404014u, 0x404025u, 0, 0, 0x403FF2u,
  0x1u, 0, 0x403FB6u, 0, 0xFFFFFFFFu, 0x4040FFu, 0x404114u, 0,
  0, 0x4040E1u, 0x1u, 0, 0x4040C6u, 0, 0xFFFFFFFFu, 0x4041F4u,
  0x404205u, 0, 0, 0x4041D1u, 0x1u, 0, 0x4041B6u, 0,
  0xFFFFFFFFu, 0x404319u, 0x40432Eu, 0, 0, 0x4042FBu, 0x1u, 0x4042C3u,
  0x4042D4u, 0x2u, 0, 0x4042A1u, 0xFFFFFFFFu, 0x40443Eu, 0x40444Fu, 0,
  0, 0x40441Bu, 0x1u, 0x4043E3u, 0x4043F4u, 0x2u, 0, 0x4043C1u,
  0xFFFFFFFFu, 0x40455Cu, 0x40456Du, 0, 0, 0x40453Eu, 0x1u, 0x404503u,
  0x404517u, 0x2u, 0, 0x4044E1u, 0xFFFFFFFFu, 0x40467Eu, 0x40468Fu, 0,
  0, 0x404660u, 0x1u, 0x404628u, 0x404639u, 0x2u, 0, 0x404601u,
  0xFFFFFFFFu, 0x404701u, 0x404707u, 0xFFFFFFFFu, 0x40476Eu, 0x404774u, 0xFFFFFFFFu, 0x4047DBu,
  0x4047E1u, 0xFFFFFFFFu, 0x404848u, 0x40484Eu, 0xFFFFFFFFu, 0x4048B5u, 0x4048BBu, 0xFFFFFFFFu,
  0x404922u, 0x404928u, 0xFFFFFFFFu, 0x40498Fu, 0x404995u, 0xFFFFFFFFu, 0x4049FCu, 0x404A02u,
  0xFFFFFFFFu, 0x404A69u, 0x404A6Fu, 0xFFFFFFFFu, 0x404AD6u, 0x404ADCu, 0xFFFFFFFFu, 0x404E4Du,
  0x404E62u, 0, 0, 0x404E3Du, 0x1u, 0, 0x404E2Au, 0,
  0xFFFFFFFFu, 0, 0x404F39u, 0, 0, 0x404F10u, 0xFFFFFFFFu, 0,
  0x404FC2u, 0, 0x404F95u, 0x404F9Bu, 0xFFFFFFFFu, 0, 0x40509Eu, 0,
  0x40506Fu, 0x405075u, 0x1u, 0, 0x405065u, 0, 0xFFFFFFFFu, 0,
  0x405156u, 0, 0x4050F6u, 0x4050FCu, 0, 0, 0x405125u, 0,
  0xFFFFFFFFu, 0, 0x4052DAu, 0, 0x4052B2u, 0x4052B8u, 0x1u, 0,
  0x405298u, 0x2u, 0x405272u, 0x405278u, 0x3u, 0, 0x40525Au, 0x4u,
  0x405206u, 0x40520Cu, 0xFFFFFFFFu, 0, 0x4053E8u, 0, 0x4053C4u, 0x4053CAu,
  0x1u, 0, 0x4053BEu, 0x2u, 0x405396u, 0x40539Cu, 0x3u, 0,
  0x405390u, 0x4u, 0x40533Fu, 0x405345u, 0x4u, 0, 0x40536Eu, 0,
  0xFFFFFFFFu, 0, 0x40553Du, 0, 0x405510u, 0x405516u, 0x1u, 0x4054FEu,
  0x405504u, 0x2u, 0x4054ECu, 0x4054F2u, 0x3u, 0x4054D8u, 0x4054E0u, 0x4u,
  0x4054C4u, 0x4054CCu, 0x5u, 0x4054A3u, 0x4054AEu, 0x6u, 0x405483u, 0x405497u,
  0xFFFFFFFFu, 0x404B9Bu, 0x404BAEu, 0, 0xFFFFFFFFu, 0x405704u, 0x40570Au, 0,
  0, 0x405680u, 0xFFFFFFFFu, 0x406460u, 0, 0x406468u, 0x19930522u, 0x2u,
  (uintptr_t)&g_407000_bytes.b[5736], 0, 0, 0, 0, 0, 0, 0,
  0, 0, (uintptr_t)&g_407000_bytes.b[5804], 0x1u, (uintptr_t)&g_407000_bytes.b[5812], 0x1u, (uintptr_t)&g_409000_bytes.b[32], 0,
  0xFFFFFFFFu, 0, 0x4u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFCCu, 0,
  0xFFFFFFFEu, 0x405970u, 0x405984u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0,
  0xFFFFFFFEu, 0x405B7Eu, 0x405B91u, 0x87ACu, 0, 0, 0x88B2u, 0x7000u,
  0x87E4u, 0, 0, 0x89B0u, 0x7038u, 0x888Cu, 0, 0,
  0x8BECu, 0x70E0u, 0x883Cu, 0, 0, 0x8C0Cu, 0x7090u, 0x882Cu,
  0, 0, 0x8C2Eu, 0x7080u, 0x8824u, 0, 0, 0x8C4Eu,
  0x7078u, 0x8818u, 0, 0, 0x8C70u, 0x706Cu, 0, 0,
  0, 0, 0, 0x88A0u, 0x8D84u, 0x8D70u, 0x8D54u, 0x8D36u,
  0x8D1Au, 0x8D06u, 0x8CF0u, 0x8CD6u, 0x8CC0u, 0x8CAAu, 0x8C90u, 0x8D98u,
  0, 0x892Cu, 0x8996u, 0x88C0u, 0x8942u, 0x8958u, 0x896Eu, 0x890Au,
  0x88F4u, 0x88E2u, 0x8916u, 0x898Cu, 0x88CEu, 0, 0x8BE4u, 0x8B72u,
  0, 0x8B5Cu, 0, 0x8A18u, 0x8A54u, 0x89FEu, 0, 0x8B24u,
  0x8A68u, 0x8B92u, 0x8B1Au, 0x8BCAu, 0x8BD8u, 0x8AA4u, 0x8AFEu, 0x8A44u,
  0x8A82u, 0x8AC6u, 0x8AE8u, 0x8A32u, 0x8AE0u, 0x8BAEu, 0x89EEu, 0x8AD2u,
  0x8B2Eu, 0x8B0Cu, 0, 0x8AF0u, 0x89D4u, 0x89C2u, 0x8B82u, 0,
  0x61520494u, 0x45657369u, 0x70656378u, 0x6E6F6974u, 0x454B0000u, 0x4C454E52u, 0x642E3233u, 0x6C6Cu,
  0x6C5F003Cu, 0x6A676E6Fu, 0x7865706Du, 0x340000u, 0x6378655Fu, 0x5F747065u, 0x646E6168u, 0x3372656Cu,
  0x3A0000u, 0x636F6C5Fu, 0x755F6C61u, 0x6E69776Eu, 0x3264u, 0x735F003Eu, 0x6C5F6865u, 0x6A676E6Fu,
  0x755F706Du, 0x6E69776Eu, 0x420064u, 0x7465735Fu, 0x33706D6Au, 0x10000u, 0x7878435Fu, 0x6F726854u,
  0x63784577u, 0x69747065u, 0x6E6Fu, 0x5F5F0010u, 0x46787843u, 0x656D6172u, 0x646E6148u, 0x3372656Cu,
  0x110000u, 0x78435F5Fu, 0x6E6F4C78u, 0x706D6A67u, 0x69776E55u, 0x646Eu, 0x5F5F001Cu, 0x72727563u,
  0x5F746E65u, 0x65637865u, 0x6F697470u, 0x1D006Eu, 0x75635F5Fu, 0x6E657272u, 0x78655F74u, 0x74706563u,
  0x5F6E6F69u, 0x746E6F63u, 0x747865u, 0x656D0048u, 0x7465736Du, 0x350000u, 0x6378655Fu, 0x5F747065u,
  0x646E6168u, 0x3472656Cu, 0x6D6F635Fu, 0x6E6F6Du, 0x55524356u, 0x4D49544Eu, 0x30343145u, 0x6C6C642Eu,
  0, 0x63615F5Fu, 0x695F7472u, 0x665F626Fu, 0x636E75u, 0x5F5F0003u, 0x69647473u, 0x6F635F6Fu,
  0x6E6F6D6Du, 0x7066765Fu, 0x746E6972u, 0x1D0066u, 0x6E6F635Fu, 0x6C6F7274u, 0x735F7066u, 0x660000u,
  0x62696C5Fu, 0x73735F6Du, 0x655F3265u, 0x705F7078u, 0x69636572u, 0x6573u, 0x6C5F0068u, 0x5F6D6269u,
  0x32657373u, 0x676F6C5Fu, 0x6572705Fu, 0x65736963u, 0x420000u, 0x6865735Fu, 0x6C69665Fu, 0x5F726574u,
  0x657865u, 0x735F0044u, 0x615F7465u, 0x745F7070u, 0x657079u, 0x5F5F002Eu, 0x75746573u, 0x6D726573u,
  0x65687461u, 0x7272u, 0x635F0019u, 0x69666E6Fu, 0x65727567u, 0x72616E5Fu, 0x5F776F72u, 0x76677261u,
  0x350000u, 0x696E695Fu, 0x6C616974u, 0x5F657A69u, 0x7272616Eu, 0x655F776Fu, 0x7269766Eu, 0x656D6E6Fu,
  0x746Eu, 0x675F002Au, 0x695F7465u, 0x6974696Eu, 0x6E5F6C61u, 0x6F727261u, 0x6E655F77u, 0x6F726976u,
  0x6E656D6Eu, 0x380074u, 0x696E695Fu, 0x72657474u, 0x39006Du, 0x696E695Fu, 0x72657474u, 0x655F6Du,
  0x78650058u, 0x7469u, 0x655F0025u, 0x746978u, 0x735F0054u, 0x665F7465u, 0x65646F6Du, 0x50000u,
  0x5F705F5Fu, 0x72615F5Fu, 0x6367u, 0x5F5F0006u, 0x5F5F5F70u, 0x76677261u, 0x170000u, 0x7865635Fu,
  0x7469u, 0x635F0016u, 0x6978655Fu, 0x3F0074u, 0x6765725Fu, 0x65747369u, 0x68745F72u, 0x64616572u,
  0x636F6C5Fu, 0x655F6C61u, 0x615F6578u, 0x69786574u, 0x61635F74u, 0x61626C6Cu, 0x6B63u, 0x635F0008u,
  0x69666E6Fu, 0x72687467u, 0x6C646165u, 0x6C61636Fu, 0x160065u, 0x7465735Fu, 0x77656E5Fu, 0x646F6D5Fu,
  0x10065u, 0x5F705F5Fu, 0x6D6F635Fu, 0x65646F6Du, 0x360000u, 0x696E695Fu, 0x6C616974u, 0x5F657A69u,
  0x78656E6Fu, 0x745F7469u, 0x656C6261u, 0x3E0000u, 0x6765725Fu, 0x65747369u, 0x6E6F5F72u, 0x74697865u,
  0x6E75665Fu, 0x6F697463u, 0x1F006Eu, 0x7472635Fu, 0x6574615Fu, 0x746978u, 0x6574006Au, 0x6E696D72u,
  0x657461u, 0x72660018u, 0x6565u, 0x2D697061u, 0x772D736Du, 0x632D6E69u, 0x732D7472u, 0x6F696474u,
  0x2D316C2Du, 0x2E302D31u, 0x6C6C64u, 0x2D697061u, 0x772D736Du, 0x632D6E69u, 0x722D7472u, 0x69746E75u,
  0x6C2D656Du, 0x2D312D31u, 0x6C642E30u, 0x7061006Cu, 0x736D2D69u, 0x6E69772Du, 0x7472632Du, 0x74616D2Du,
  0x316C2D68u, 0x302D312Du, 0x6C6C642Eu, 0x70610000u, 0x736D2D69u, 0x6E69772Du, 0x7472632Du, 0x636F6C2Du,
  0x2D656C61u, 0x312D316Cu, 0x642E302Du, 0x6C6Cu, 0x2D697061u, 0x772D736Du, 0x632D6E69u, 0x682D7472u,
  0x2D706165u, 0x312D316Cu, 0x642E302Du, 0x6C6Cu, 0x7551047Eu, 0x50797265u, 0x6F667265u, 0x6E616D72u,
  0x6F436563u, 0x65746E75u, 0x23C0072u, 0x43746547u, 0x65727275u, 0x7250746Eu, 0x7365636Fu, 0x644973u,
  0x65470240u, 0x72754374u, 0x746E6572u, 0x65726854u, 0x64496461u, 0x3130000u, 0x53746547u, 0x65747379u,
  0x6D69546Du, 0x46734165u, 0x54656C69u, 0x656D69u, 0x6E490391u, 0x61697469u, 0x657A696Cu, 0x73694C53u,
  0x61654874u, 0x3AD0064u, 0x65447349u, 0x67677562u, 0x72507265u, 0x6E657365u, 0x5EA0074u, 0x61686E55u,
  0x656C646Eu, 0x63784564u, 0x69747065u, 0x69466E6Fu, 0x7265746Cu, 0x5A80000u, 0x55746553u, 0x6E61686Eu,
  0x64656C64u, 0x65637845u, 0x6F697470u, 0x6C69466Eu, 0x726574u, 0x734903B5u, 0x636F7250u, 0x6F737365u,
  0x61654672u, 0x65727574u, 0x73657250u, 0x746E65u, 0x6547029Fu, 0x646F4D74u, 0x48656C75u, 0x6C646E61u,
  0x5765u, 0x6547023Bu, 0x72754374u, 0x746E6572u, 0x636F7250u, 0x737365u, 0x655405C8u, 0x6E696D72u,
  0x50657461u, 0x65636F72u, 0x7373u
} };
/* neverd.image: 0x409000 .. 0x4093C0 */
union g_409000_bytes_words g_409000_bytes = { .w = {
  0x9875u, 0xFFFFFFFFu, 0x1u, 0, 0x1u, 0x44BF19B1u, 0xBB40E64Eu, 0x1u,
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
 * registration.handler=0x4062FC, scope_table=0x407CF0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4010D6, remove=0x0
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
 * registration.handler=0x4062FC, scope_table=0x407D00, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x401146, remove=0x0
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
 * registration.handler=0x4062FC, scope_table=0x407D10, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4011C6, remove=0x0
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
 * registration.handler=0x4062FC, scope_table=0x407D28, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x401256, remove=0x0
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
 * registration.handler=0x4062FC, scope_table=0x407D40, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4012F6, remove=0x0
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
    uint32_t t25_4;
    uint32_t v26_0;

    if ((uint8_t)arg2) {
        v26_0 = sub_401040((uintptr_t)arg1, 0);
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + v26_0;
        return v26_0;
    }
    t25_4 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + t25_4;
    return (uintptr_t)arg0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x401430 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401430, 0x4014A4)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x407D50, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x401446, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x40149E
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x401477
 * registration.state_store[0]: store=0x401456, end=0x40145D, level=0, width=4
 * registration.state_store[1]: store=0x40145D, end=0x401464, level=1, width=4
 * registration.state_store[2]: store=0x401469, end=0x401470, level=0, width=4
 */
void sub_401430(void* arg0) {
    uint32_t t17_2;
    uint32_t t17_4;
    uint32_t t17_9;

    __try {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) return;
        __try {
            t17_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_2 + 1;
        } __finally {
            /* finally handler @ 0x401477 */
            t17_4 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_4 + 1;
            __neverd_seh_restore(__neverd_seh_state, 1);
        }
    } __finally {
        /* finally handler @ 0x40149E */
        t17_9 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_9 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4014B0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4014B0, 0x403CD0)
 * highir.structured_regions=110, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x407D68, try_level_offset=-4, entry_level=-1, install=0x4014C4, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x401553
 * registration.scope[1]: except, enclosing=-1, filter=0x401595, handler=0x401599
 * registration.scope[2]: except, enclosing=-1, filter=0x40160D, handler=0x401611
 * registration.scope[3]: except, enclosing=-1, filter=0x401685, handler=0x401689
 * registration.scope[4]: except, enclosing=-1, filter=0x4016EB, handler=0x4016EF
 * registration.scope[5]: except, enclosing=-1, filter=0x40178A, handler=0x40178E
 * registration.scope[6]: finally, enclosing=5, filter=0x0, handler=0x40177C
 * registration.scope[7]: except, enclosing=-1, filter=0x40182B, handler=0x40182F
 * registration.scope[8]: finally, enclosing=7, filter=0x0, handler=0x40181D
 * registration.scope[9]: except, enclosing=-1, filter=0x4018A9, handler=0x4018BF
 * registration.scope[10]: except, enclosing=-1, filter=0x401932, handler=0x401948
 * registration.scope[11]: except, enclosing=-1, filter=0x4019B5, handler=0x4019CB
 * registration.scope[12]: except, enclosing=-1, filter=0x401A36, handler=0x401A4C
 * registration.scope[13]: except, enclosing=-1, filter=0x401AB8, handler=0x401ACE
 * registration.scope[14]: except, enclosing=-1, filter=0x401AF3, handler=0x401B05
 * registration.scope[15]: except, enclosing=-1, filter=0x401BA0, handler=0x401BB6
 * registration.scope[16]: except, enclosing=-1, filter=0x401BDB, handler=0x401BED
 * registration.scope[17]: finally, enclosing=-1, filter=0x0, handler=0x401CD7
 * registration.scope[18]: except, enclosing=17, filter=0x401CA7, handler=0x401CBD
 * registration.scope[19]: finally, enclosing=-1, filter=0x0, handler=0x401D58
 * registration.scope[20]: finally, enclosing=19, filter=0x0, handler=0x401D27
 * registration.scope[21]: finally, enclosing=-1, filter=0x0, handler=0x401E0C
 * registration.scope[22]: finally, enclosing=21, filter=0x0, handler=0x401E04
 * registration.scope[23]: except, enclosing=22, filter=0x401DE4, handler=0x401DEA
 * registration.scope[24]: finally, enclosing=-1, filter=0x0, handler=0x401E90
 * registration.scope[25]: finally, enclosing=24, filter=0x0, handler=0x401E5C
 * registration.scope[26]: finally, enclosing=-1, filter=0x0, handler=0x401EFB
 * registration.scope[27]: finally, enclosing=-1, filter=0x0, handler=0x401F60
 * registration.scope[28]: finally, enclosing=-1, filter=0x0, handler=0x403B9C
 * registration.scope[29]: finally, enclosing=-1, filter=0x0, handler=0x402088
 * registration.scope[30]: except, enclosing=-1, filter=0x4020DB, handler=0x4020E1
 * registration.scope[31]: finally, enclosing=30, filter=0x0, handler=0x403BF1
 * registration.scope[32]: except, enclosing=-1, filter=0x4021B5, handler=0x4021BB
 * registration.scope[33]: finally, enclosing=32, filter=0x0, handler=0x4021A4
 * registration.scope[34]: finally, enclosing=33, filter=0x0, handler=0x403BFF
 * registration.scope[35]: finally, enclosing=34, filter=0x0, handler=0x40219C
 * registration.scope[36]: except, enclosing=-1, filter=0x40224E, handler=0x402254
 * registration.scope[37]: finally, enclosing=36, filter=0x0, handler=0x402246
 * registration.scope[38]: finally, enclosing=37, filter=0x0, handler=0x402228
 * registration.scope[39]: except, enclosing=-1, filter=0x4022DB, handler=0x4022E1
 * registration.scope[40]: finally, enclosing=39, filter=0x0, handler=0x4022C9
 * registration.scope[41]: finally, enclosing=40, filter=0x0, handler=0x403C78
 * registration.scope[42]: finally, enclosing=41, filter=0x0, handler=0x4022C1
 * registration.scope[43]: except, enclosing=-1, filter=0x402387, handler=0x40238D
 * registration.scope[44]: except, enclosing=43, filter=0x402357, handler=0x402367
 * registration.scope[45]: except, enclosing=-1, filter=0x402408, handler=0x40241E
 * registration.scope[46]: except, enclosing=-1, filter=0x4024AB, handler=0x4024B1
 * registration.scope[47]: finally, enclosing=-1, filter=0x0, handler=0x40254C
 * registration.scope[48]: except, enclosing=-1, filter=0x4025F9, handler=0x4025FF
 * registration.scope[49]: except, enclosing=48, filter=0x4025CD, handler=0x4025D3
 * registration.scope[50]: finally, enclosing=-1, filter=0x0, handler=0x4026C5
 * registration.scope[51]: finally, enclosing=50, filter=0x0, handler=0x4026B8
 * registration.scope[52]: finally, enclosing=-1, filter=0x0, handler=0x402732
 * registration.scope[53]: finally, enclosing=-1, filter=0x0, handler=0x4027CE
 * registration.scope[54]: finally, enclosing=53, filter=0x0, handler=0x4027AB
 * registration.scope[55]: finally, enclosing=-1, filter=0x0, handler=0x40286E
 * registration.scope[56]: finally, enclosing=55, filter=0x0, handler=0x402861
 * registration.scope[57]: except, enclosing=-1, filter=0x4028FE, handler=0x402904
 * registration.scope[58]: finally, enclosing=-1, filter=0x0, handler=0x40299F
 * registration.scope[59]: except, enclosing=-1, filter=0x402A46, handler=0x402A4C
 * registration.scope[60]: except, enclosing=59, filter=0x402A1A, handler=0x402A20
 * registration.scope[61]: finally, enclosing=-1, filter=0x0, handler=0x402B10
 * registration.scope[62]: finally, enclosing=61, filter=0x0, handler=0x402B03
 * registration.scope[63]: finally, enclosing=-1, filter=0x0, handler=0x402B56
 * registration.scope[64]: finally, enclosing=-1, filter=0x0, handler=0x402BFC
 * registration.scope[65]: finally, enclosing=64, filter=0x0, handler=0x402BC9
 * registration.scope[66]: finally, enclosing=-1, filter=0x0, handler=0x402C72
 * registration.scope[67]: finally, enclosing=66, filter=0x0, handler=0x402C68
 * registration.scope[68]: except, enclosing=-1, filter=0x402CDA, handler=0x402CE0
 * registration.scope[69]: finally, enclosing=-1, filter=0x0, handler=0x402D56
 * registration.scope[70]: except, enclosing=-1, filter=0x402DED, handler=0x402DF3
 * registration.scope[71]: except, enclosing=70, filter=0x402DCB, handler=0x402DD1
 * registration.scope[72]: finally, enclosing=-1, filter=0x0, handler=0x402EAB
 * registration.scope[73]: finally, enclosing=72, filter=0x0, handler=0x402E74
 * registration.scope[74]: finally, enclosing=-1, filter=0x0, handler=0x402F08
 * registration.scope[75]: finally, enclosing=-1, filter=0x0, handler=0x402FA3
 * registration.scope[76]: finally, enclosing=75, filter=0x0, handler=0x402F83
 * registration.scope[77]: finally, enclosing=-1, filter=0x0, handler=0x40303F
 * registration.scope[78]: finally, enclosing=77, filter=0x0, handler=0x403035
 * registration.scope[79]: finally, enclosing=-1, filter=0x0, handler=0x4030D8
 * registration.scope[80]: finally, enclosing=-1, filter=0x0, handler=0x403170
 * registration.scope[81]: finally, enclosing=-1, filter=0x0, handler=0x4031EF
 * registration.scope[82]: finally, enclosing=-1, filter=0x0, handler=0x4032BA
 * registration.scope[83]: finally, enclosing=82, filter=0x0, handler=0x40327B
 * registration.scope[84]: finally, enclosing=-1, filter=0x0, handler=0x403379
 * registration.scope[85]: finally, enclosing=84, filter=0x0, handler=0x403361
 * registration.scope[86]: except, enclosing=-1, filter=0x4033D7, handler=0x4033DB
 * registration.scope[87]: finally, enclosing=-1, filter=0x0, handler=0x403421
 * registration.scope[88]: finally, enclosing=-1, filter=0x0, handler=0x403491
 * registration.scope[89]: finally, enclosing=-1, filter=0x0, handler=0x4034C0
 * registration.scope[90]: except, enclosing=-1, filter=0x403536, handler=0x40353A
 * registration.scope[91]: except, enclosing=-1, filter=0x403567, handler=0x40356E
 * registration.scope[92]: except, enclosing=-1, filter=0x403602, handler=0x403608
 * registration.scope[93]: except, enclosing=92, filter=0x4035D1, handler=0x4035D7
 * registration.scope[94]: except, enclosing=-1, filter=0x4036FE, handler=0x403704
 * registration.scope[95]: except, enclosing=94, filter=0x4036D5, handler=0x4036DB
 * registration.scope[96]: except, enclosing=-1, filter=0x4037AC, handler=0x4037B2
 * registration.scope[97]: finally, enclosing=96, filter=0x0, handler=0x403791
 * registration.scope[98]: except, enclosing=-1, filter=0x403853, handler=0x403859
 * registration.scope[99]: finally, enclosing=98, filter=0x0, handler=0x40383D
 * registration.scope[100]: except, enclosing=-1, filter=0x4038EE, handler=0x4038F4
 * registration.scope[101]: finally, enclosing=100, filter=0x0, handler=0x4038D1
 * registration.scope[102]: except, enclosing=-1, filter=0x40399B, handler=0x4039A1
 * registration.scope[103]: finally, enclosing=102, filter=0x0, handler=0x40397E
 * registration.scope[104]: except, enclosing=-1, filter=0x403A4F, handler=0x403A55
 * registration.scope[105]: finally, enclosing=104, filter=0x0, handler=0x403A17
 * registration.scope[106]: finally, enclosing=104, filter=0x0, handler=0x403A40
 * registration.scope[107]: except, enclosing=-1, filter=0x403B0C, handler=0x403B12
 * registration.scope[108]: finally, enclosing=107, filter=0x0, handler=0x403AD0
 * registration.scope[109]: finally, enclosing=107, filter=0x0, handler=0x403B00
 * registration.state_store[0]: store=0x401515, end=0x40151C, level=0, width=4
 * registration.state_store[1]: store=0x40152B, end=0x401532, level=-1, width=4
 * registration.state_store[2]: store=0x401583, end=0x40158A, level=1, width=4
 * registration.state_store[3]: store=0x4015A3, end=0x4015AA, level=-1, width=4
 * registration.state_store[4]: store=0x4015E1, end=0x4015E8, level=2, width=4
 * registration.state_store[5]: store=0x401601, end=0x401608, level=-1, width=4
 * registration.state_store[6]: store=0x40161B, end=0x401622, level=-1, width=4
 * registration.state_store[7]: store=0x401659, end=0x401660, level=3, width=4
 * registration.state_store[8]: store=0x401679, end=0x401680, level=-1, width=4
 * registration.state_store[9]: store=0x401693, end=0x40169A, level=-1, width=4
 * registration.state_store[10]: store=0x4016D1, end=0x4016D8, level=4, width=4
 * registration.state_store[11]: store=0x4016F9, end=0x401700, level=-1, width=4
 * registration.state_store[12]: store=0x401737, end=0x40173E, level=5, width=4
 * registration.state_store[13]: store=0x40173F, end=0x401746, level=6, width=4
 * registration.state_store[14]: store=0x401766, end=0x40176D, level=5, width=4
 * registration.state_store[15]: store=0x4017A2, end=0x4017A9, level=-1, width=4
 * registration.state_store[16]: store=0x4017E0, end=0x4017E7, level=7, width=4
 * registration.state_store[17]: store=0x4017E8, end=0x4017EF, level=8, width=4
 * registration.state_store[18]: store=0x401807, end=0x40180E, level=7, width=4
 * registration.state_store[19]: store=0x401843, end=0x40184A, level=-1, width=4
 * registration.state_store[20]: store=0x401881, end=0x401888, level=9, width=4
 * registration.state_store[21]: store=0x40189D, end=0x4018A4, level=-1, width=4
 * registration.state_store[22]: store=0x4018C9, end=0x4018D0, level=-1, width=4
 * registration.state_store[23]: store=0x401907, end=0x40190E, level=10, width=4
 * registration.state_store[24]: store=0x401926, end=0x40192D, level=-1, width=4
 * registration.state_store[25]: store=0x401952, end=0x401959, level=-1, width=4
 * registration.state_store[26]: store=0x401990, end=0x401997, level=11, width=4
 * registration.state_store[27]: store=0x4019A9, end=0x4019B0, level=-1, width=4
 * registration.state_store[28]: store=0x4019D5, end=0x4019DC, level=-1, width=4
 * registration.state_store[29]: store=0x401A13, end=0x401A1A, level=12, width=4
 * registration.state_store[30]: store=0x401A2A, end=0x401A31, level=-1, width=4
 * registration.state_store[31]: store=0x401A56, end=0x401A5D, level=-1, width=4
 * registration.state_store[32]: store=0x401A94, end=0x401A9B, level=13, width=4
 * registration.state_store[33]: store=0x401AA9, end=0x401AB0, level=-1, width=4
 * registration.state_store[34]: store=0x401AD5, end=0x401ADC, level=14, width=4
 * registration.state_store[35]: store=0x401AE7, end=0x401AEE, level=-1, width=4
 * registration.state_store[36]: store=0x401B34, end=0x401B3B, level=-1, width=4
 * registration.state_store[37]: store=0x401B3B, end=0x401B42, level=-1, width=4
 * registration.state_store[38]: store=0x401B79, end=0x401B80, level=15, width=4
 * registration.state_store[39]: store=0x401B91, end=0x401B98, level=-1, width=4
 * registration.state_store[40]: store=0x401BBD, end=0x401BC4, level=16, width=4
 * registration.state_store[41]: store=0x401BCF, end=0x401BD6, level=-1, width=4
 * registration.state_store[42]: store=0x401C1C, end=0x401C23, level=-1, width=4
 * registration.state_store[43]: store=0x401C23, end=0x401C2A, level=-1, width=4
 * registration.state_store[44]: store=0x401C61, end=0x401C68, level=17, width=4
 * registration.state_store[45]: store=0x401C69, end=0x401C70, level=18, width=4
 * registration.state_store[46]: store=0x401C7E, end=0x401C85, level=17, width=4
 * registration.state_store[47]: store=0x401C86, end=0x401C8D, level=-1, width=4
 * registration.state_store[48]: store=0x401D01, end=0x401D08, level=19, width=4
 * registration.state_store[49]: store=0x401D09, end=0x401D10, level=20, width=4
 * registration.state_store[50]: store=0x401D19, end=0x401D20, level=19, width=4
 * registration.state_store[51]: store=0x401D82, end=0x401D89, level=21, width=4
 * registration.state_store[52]: store=0x401D8A, end=0x401D91, level=22, width=4
 * registration.state_store[53]: store=0x401D92, end=0x401D99, level=23, width=4
 * registration.state_store[54]: store=0x401DAE, end=0x401DB5, level=22, width=4
 * registration.state_store[55]: store=0x401DB6, end=0x401DBD, level=21, width=4
 * registration.state_store[56]: store=0x401DC3, end=0x401DCA, level=-1, width=4
 * registration.state_store[57]: store=0x401E36, end=0x401E3D, level=24, width=4
 * registration.state_store[58]: store=0x401E3E, end=0x401E45, level=25, width=4
 * registration.state_store[59]: store=0x401E4E, end=0x401E55, level=24, width=4
 * registration.state_store[60]: store=0x401E67, end=0x401E6E, level=24, width=4
 * registration.state_store[61]: store=0x401E6F, end=0x401E76, level=-1, width=4
 * registration.state_store[62]: store=0x401EBA, end=0x401EC1, level=26, width=4
 * registration.state_store[63]: store=0x401EDA, end=0x401EE1, level=-1, width=4
 * registration.state_store[64]: store=0x401F25, end=0x401F2C, level=27, width=4
 * registration.state_store[65]: store=0x40214D, end=0x402154, level=32, width=4
 * registration.state_store[66]: store=0x402155, end=0x40215C, level=33, width=4
 * registration.state_store[67]: store=0x40215D, end=0x402164, level=34, width=4
 * registration.state_store[68]: store=0x402165, end=0x40216C, level=35, width=4
 * registration.state_store[69]: store=0x40217E, end=0x402185, level=34, width=4
 * registration.state_store[70]: store=0x40218B, end=0x402192, level=33, width=4
 * registration.state_store[71]: store=0x402231, end=0x402238, level=36, width=4
 * registration.state_store[72]: store=0x4022D2, end=0x4022D9, level=-1, width=4
 * registration.state_store[73]: store=0x4022EB, end=0x4022F2, level=-1, width=4
 * registration.state_store[74]: store=0x402332, end=0x402339, level=43, width=4
 * registration.state_store[75]: store=0x40233A, end=0x402341, level=44, width=4
 * registration.state_store[76]: store=0x402373, end=0x40237A, level=43, width=4
 * registration.state_store[77]: store=0x40237B, end=0x402382, level=-1, width=4
 * registration.state_store[78]: store=0x402399, end=0x4023A0, level=-1, width=4
 * registration.state_store[79]: store=0x4023D7, end=0x4023DE, level=45, width=4
 * registration.state_store[80]: store=0x4023FC, end=0x402403, level=-1, width=4
 * registration.state_store[81]: store=0x402428, end=0x40242F, level=-1, width=4
 * registration.state_store[82]: store=0x402484, end=0x40248B, level=46, width=4
 * registration.state_store[83]: store=0x402491, end=0x402498, level=-1, width=4
 * registration.state_store[84]: store=0x4024A2, end=0x4024A9, level=-1, width=4
 * registration.state_store[85]: store=0x4024BA, end=0x4024C1, level=-1, width=4
 * registration.state_store[86]: store=0x402510, end=0x402517, level=47, width=4
 * registration.state_store[87]: store=0x402535, end=0x40253C, level=-1, width=4
 * registration.state_store[88]: store=0x40259E, end=0x4025A5, level=48, width=4
 * registration.state_store[89]: store=0x4025A6, end=0x4025AD, level=49, width=4
 * registration.state_store[90]: store=0x4025B3, end=0x4025BA, level=-1, width=4
 * registration.state_store[91]: store=0x4025C4, end=0x4025CB, level=48, width=4
 * registration.state_store[92]: store=0x4025DF, end=0x4025E6, level=48, width=4
 * registration.state_store[93]: store=0x4025F0, end=0x4025F7, level=-1, width=4
 * registration.state_store[94]: store=0x402608, end=0x40260F, level=-1, width=4
 * registration.state_store[95]: store=0x402661, end=0x402668, level=50, width=4
 * registration.state_store[96]: store=0x402669, end=0x402670, level=51, width=4
 * registration.state_store[97]: store=0x40268E, end=0x402695, level=50, width=4
 * registration.state_store[98]: store=0x4026A1, end=0x4026A8, level=-1, width=4
 * registration.state_store[99]: store=0x402713, end=0x40271A, level=52, width=4
 * registration.state_store[100]: store=0x402724, end=0x40272B, level=-1, width=4
 * registration.state_store[101]: store=0x402784, end=0x40278B, level=53, width=4
 * registration.state_store[102]: store=0x40278C, end=0x402793, level=54, width=4
 * registration.state_store[103]: store=0x40279D, end=0x4027A4, level=53, width=4
 * registration.state_store[104]: store=0x402827, end=0x40282E, level=55, width=4
 * registration.state_store[105]: store=0x40282F, end=0x402836, level=56, width=4
 * registration.state_store[106]: store=0x402840, end=0x402847, level=55, width=4
 * registration.state_store[107]: store=0x402853, end=0x40285A, level=-1, width=4
 * registration.state_store[108]: store=0x4028C2, end=0x4028C9, level=57, width=4
 * registration.state_store[109]: store=0x4028CF, end=0x4028D6, level=-1, width=4
 * registration.state_store[110]: store=0x4028F5, end=0x4028FC, level=-1, width=4
 * registration.state_store[111]: store=0x40290D, end=0x402914, level=-1, width=4
 * registration.state_store[112]: store=0x40294F, end=0x402956, level=58, width=4
 * registration.state_store[113]: store=0x402989, end=0x402990, level=-1, width=4
 * registration.state_store[114]: store=0x4029D8, end=0x4029DF, level=59, width=4
 * registration.state_store[115]: store=0x4029E0, end=0x4029E7, level=60, width=4
 * registration.state_store[116]: store=0x4029ED, end=0x4029F4, level=-1, width=4
 * registration.state_store[117]: store=0x402A11, end=0x402A18, level=59, width=4
 * registration.state_store[118]: store=0x402A2C, end=0x402A33, level=59, width=4
 * registration.state_store[119]: store=0x402A3D, end=0x402A44, level=-1, width=4
 * registration.state_store[120]: store=0x402A55, end=0x402A5C, level=-1, width=4
 * registration.state_store[121]: store=0x402A98, end=0x402A9F, level=61, width=4
 * registration.state_store[122]: store=0x402AA0, end=0x402AA7, level=62, width=4
 * registration.state_store[123]: store=0x402ADA, end=0x402AE1, level=61, width=4
 * registration.state_store[124]: store=0x402AED, end=0x402AF4, level=-1, width=4
 * registration.state_store[125]: store=0x402B40, end=0x402B47, level=63, width=4
 * registration.state_store[126]: store=0x402B48, end=0x402B4F, level=-1, width=4
 * registration.state_store[127]: store=0x402BA0, end=0x402BA7, level=64, width=4
 * registration.state_store[128]: store=0x402BA8, end=0x402BAF, level=65, width=4
 * registration.state_store[129]: store=0x402BBB, end=0x402BC2, level=64, width=4
 * registration.state_store[130]: store=0x402C37, end=0x402C3E, level=66, width=4
 * registration.state_store[131]: store=0x402C3F, end=0x402C46, level=67, width=4
 * registration.state_store[132]: store=0x402C47, end=0x402C4E, level=66, width=4
 * registration.state_store[133]: store=0x402C5A, end=0x402C61, level=-1, width=4
 * registration.state_store[134]: store=0x402CC6, end=0x402CCD, level=68, width=4
 * registration.state_store[135]: store=0x402CCE, end=0x402CD5, level=-1, width=4
 * registration.state_store[136]: store=0x402CE6, end=0x402CED, level=-1, width=4
 * registration.state_store[137]: store=0x402D3B, end=0x402D42, level=69, width=4
 * registration.state_store[138]: store=0x402DAF, end=0x402DB6, level=70, width=4
 * registration.state_store[139]: store=0x402DB7, end=0x402DBE, level=71, width=4
 * registration.state_store[140]: store=0x402DBF, end=0x402DC6, level=-1, width=4
 * registration.state_store[141]: store=0x402DDD, end=0x402DE4, level=70, width=4
 * registration.state_store[142]: store=0x402DFC, end=0x402E03, level=-1, width=4
 * registration.state_store[143]: store=0x402E51, end=0x402E58, level=72, width=4
 * registration.state_store[144]: store=0x402E59, end=0x402E60, level=73, width=4
 * registration.state_store[145]: store=0x402E85, end=0x402E8C, level=-1, width=4
 * registration.state_store[146]: store=0x402EEA, end=0x402EF1, level=74, width=4
 * registration.state_store[147]: store=0x402EFA, end=0x402F01, level=-1, width=4
 * registration.state_store[148]: store=0x402F5D, end=0x402F64, level=75, width=4
 * registration.state_store[149]: store=0x402F65, end=0x402F6C, level=76, width=4
 * registration.state_store[150]: store=0x402F75, end=0x402F7C, level=75, width=4
 * registration.state_store[151]: store=0x402FFC, end=0x403003, level=77, width=4
 * registration.state_store[152]: store=0x403004, end=0x40300B, level=78, width=4
 * registration.state_store[153]: store=0x403014, end=0x40301B, level=77, width=4
 * registration.state_store[154]: store=0x403027, end=0x40302E, level=-1, width=4
 * registration.state_store[155]: store=0x40308A, end=0x403091, level=79, width=4
 * registration.state_store[156]: store=0x4030B0, end=0x4030B7, level=-1, width=4
 * registration.state_store[157]: store=0x40310A, end=0x403111, level=80, width=4
 * registration.state_store[158]: store=0x40313C, end=0x403143, level=-1, width=4
 * registration.state_store[159]: store=0x4031A2, end=0x4031A9, level=81, width=4
 * registration.state_store[160]: store=0x4031C7, end=0x4031CE, level=-1, width=4
 * registration.state_store[161]: store=0x403221, end=0x403228, level=82, width=4
 * registration.state_store[162]: store=0x403230, end=0x403237, level=83, width=4
 * registration.state_store[163]: store=0x403256, end=0x40325D, level=82, width=4
 * registration.state_store[164]: store=0x403292, end=0x403299, level=-1, width=4
 * registration.state_store[165]: store=0x4032EC, end=0x4032F3, level=84, width=4
 * registration.state_store[166]: store=0x4032FB, end=0x403302, level=85, width=4
 * registration.state_store[167]: store=0x403321, end=0x403328, level=84, width=4
 * registration.state_store[168]: store=0x403339, end=0x403340, level=-1, width=4
 * registration.state_store[169]: store=0x40336F, end=0x403376, level=84, width=4
 * registration.state_store[170]: store=0x4033AB, end=0x4033B2, level=86, width=4
 * registration.state_store[171]: store=0x4033CB, end=0x4033D2, level=-1, width=4
 * registration.state_store[172]: store=0x4033DF, end=0x4033E6, level=87, width=4
 * registration.state_store[173]: store=0x4033F2, end=0x4033F9, level=-1, width=4
 * registration.state_store[174]: store=0x403405, end=0x40340C, level=-1, width=4
 * registration.state_store[175]: store=0x403453, end=0x40345A, level=88, width=4
 * registration.state_store[176]: store=0x403469, end=0x403470, level=-1, width=4
 * registration.state_store[177]: store=0x403498, end=0x40349F, level=89, width=4
 * registration.state_store[178]: store=0x4034AB, end=0x4034B2, level=-1, width=4
 * registration.state_store[179]: store=0x40350A, end=0x403511, level=90, width=4
 * registration.state_store[180]: store=0x40352A, end=0x403531, level=-1, width=4
 * registration.state_store[181]: store=0x40353E, end=0x403545, level=91, width=4
 * registration.state_store[182]: store=0x40355B, end=0x403562, level=-1, width=4
 * registration.state_store[183]: store=0x40357A, end=0x403581, level=-1, width=4
 * registration.state_store[184]: store=0x403581, end=0x403588, level=-1, width=4
 * registration.state_store[185]: store=0x4035BF, end=0x4035C6, level=92, width=4
 * registration.state_store[186]: store=0x4035C7, end=0x4035CE, level=93, width=4
 * registration.state_store[187]: store=0x4035DD, end=0x4035E4, level=92, width=4
 * registration.state_store[188]: store=0x4035F6, end=0x4035FD, level=-1, width=4
 * registration.state_store[189]: store=0x403614, end=0x40361B, level=-1, width=4
 * registration.state_store[190]: store=0x403686, end=0x40368D, level=94, width=4
 * registration.state_store[191]: store=0x4036A9, end=0x4036B0, level=95, width=4
 * registration.state_store[192]: store=0x4036CC, end=0x4036D3, level=94, width=4
 * registration.state_store[193]: store=0x4036E7, end=0x4036EE, level=94, width=4
 * registration.state_store[194]: store=0x4036F5, end=0x4036FC, level=-1, width=4
 * registration.state_store[195]: store=0x40370E, end=0x403715, level=-1, width=4
 * registration.state_store[196]: store=0x403760, end=0x403767, level=96, width=4
 * registration.state_store[197]: store=0x403768, end=0x40376F, level=97, width=4
 * registration.state_store[198]: store=0x403778, end=0x40377F, level=96, width=4
 * registration.state_store[199]: store=0x403785, end=0x40378C, level=-1, width=4
 * registration.state_store[200]: store=0x4037BE, end=0x4037C5, level=-1, width=4
 * registration.state_store[201]: store=0x4037FC, end=0x403803, level=98, width=4
 * registration.state_store[202]: store=0x403804, end=0x40380B, level=99, width=4
 * registration.state_store[203]: store=0x403824, end=0x40382B, level=98, width=4
 * registration.state_store[204]: store=0x403831, end=0x403838, level=-1, width=4
 * registration.state_store[205]: store=0x403865, end=0x40386C, level=-1, width=4
 * registration.state_store[206]: store=0x4038A3, end=0x4038AA, level=100, width=4
 * registration.state_store[207]: store=0x4038AB, end=0x4038B2, level=101, width=4
 * registration.state_store[208]: store=0x4038BB, end=0x4038C2, level=100, width=4
 * registration.state_store[209]: store=0x4038C8, end=0x4038CF, level=-1, width=4
 * registration.state_store[210]: store=0x403900, end=0x403907, level=-1, width=4
 * registration.state_store[211]: store=0x403941, end=0x403948, level=102, width=4
 * registration.state_store[212]: store=0x403949, end=0x403950, level=103, width=4
 * registration.state_store[213]: store=0x403968, end=0x40396F, level=102, width=4
 * registration.state_store[214]: store=0x403975, end=0x40397C, level=-1, width=4
 * registration.state_store[215]: store=0x4039AD, end=0x4039B4, level=-1, width=4
 * registration.state_store[216]: store=0x4039E7, end=0x4039EE, level=104, width=4
 * registration.state_store[217]: store=0x4039EF, end=0x4039F6, level=105, width=4
 * registration.state_store[218]: store=0x4039FE, end=0x403A05, level=104, width=4
 * registration.state_store[219]: store=0x403A0B, end=0x403A12, level=-1, width=4
 * registration.state_store[220]: store=0x403A1B, end=0x403A22, level=106, width=4
 * registration.state_store[221]: store=0x403A28, end=0x403A2F, level=104, width=4
 * registration.state_store[222]: store=0x403A5F, end=0x403A66, level=-1, width=4
 * registration.state_store[223]: store=0x403A96, end=0x403A9D, level=107, width=4
 * registration.state_store[224]: store=0x403A9E, end=0x403AA5, level=108, width=4
 * registration.state_store[225]: store=0x403AB7, end=0x403ABE, level=107, width=4
 * registration.state_store[226]: store=0x403AC4, end=0x403ACB, level=-1, width=4
 * registration.state_store[227]: store=0x403AD1, end=0x403AD8, level=109, width=4
 * registration.state_store[228]: store=0x403ADE, end=0x403AE5, level=107, width=4
 * registration.state_store[229]: store=0x403B1C, end=0x403B23, level=-1, width=4
 * registration.state_store[230]: store=0x403B7F, end=0x403B86, level=28, width=4
 * registration.state_store[231]: store=0x403B8E, end=0x403B95, level=-1, width=4
 * registration.state_store[232]: store=0x403BC1, end=0x403BC8, level=30, width=4
 * registration.state_store[233]: store=0x403BC9, end=0x403BD0, level=31, width=4
 * registration.state_store[234]: store=0x403BE5, end=0x403BEC, level=30, width=4
 * registration.state_store[235]: store=0x403C12, end=0x403C19, level=36, width=4
 * registration.state_store[236]: store=0x403C1A, end=0x403C21, level=37, width=4
 * registration.state_store[237]: store=0x403C22, end=0x403C29, level=38, width=4
 * registration.state_store[238]: store=0x403C3A, end=0x403C41, level=39, width=4
 * registration.state_store[239]: store=0x403C42, end=0x403C49, level=40, width=4
 * registration.state_store[240]: store=0x403C4A, end=0x403C51, level=41, width=4
 * registration.state_store[241]: store=0x403C52, end=0x403C59, level=42, width=4
 * registration.state_store[242]: store=0x403C6A, end=0x403C71, level=40, width=4
 */
#if defined(__clang__) && defined(_MSC_VER)
__attribute__((optnone))
#endif
int32_t sub_4014B0(void) {
    struct frame_4014B0 {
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
        uint32_t var_m54;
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
    uint8_t __neverd_frame[sizeof(struct frame_4014B0) + 15];
    struct frame_4014B0 *const stack_storage = (struct frame_4014B0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014B0 __neverd_frame;
    struct frame_4014B0 *const stack_storage = &__neverd_frame;
#endif
    int64_t t193;
    int64_t t193_2;
    int32_t t221;
    int32_t t57_107;
    uint32_t t57_17;
    uint32_t t57_200;
    uint32_t t57_201;
    uint32_t t57_204;
    uint32_t t57_21;
    uint32_t t57_211;
    uint32_t t57_212;
    uint32_t t57_215;
    int32_t t57_249;
    int32_t t57_25;
    int32_t t57_253;
    int32_t t57_256;
    int32_t t57_263;
    int32_t t57_266;
    uint32_t t57_27;
    int32_t t57_271;
    int32_t t57_277;
    uint32_t t57_28;
    uint32_t t57_287;
    uint32_t t57_289;
    uint32_t t57_291;
    uint32_t t57_293;
    uint32_t t57_295;
    uint32_t t57_3;
    uint32_t t57_301;
    uint32_t t57_307;
    uint32_t t57_312;
    int32_t t57_32;
    int32_t t57_327;
    int32_t t57_328;
    int32_t t57_332;
    int32_t t57_335;
    int32_t t57_336;
    uint32_t t57_348;
    int32_t t57_349;
    uint32_t t57_350;
    uint32_t t57_356;
    uint32_t t57_357;
    int32_t t57_359;
    uint32_t t57_362;
    uint32_t t57_363;
    uint32_t t57_369;
    uint32_t t57_370;
    int32_t t57_372;
    uint32_t t57_374;
    uint32_t t57_375;
    uint32_t t57_377;
    uint32_t t57_381;
    int32_t t57_77;
    int32_t t57_93;
    uint32_t v106;
    int32_t v107;
    uint32_t v117;
    int32_t v118;
    int32_t v12;
    uint32_t v130;
    int32_t v131;
    int32_t v132;
    uint32_t v14;
    uint32_t v146;
    int32_t v147;
    int32_t v148;
    int32_t v158;
    int32_t v176;
    int32_t v182;
    int32_t v191;
    int32_t v199;
    uint32_t v209;
    uint32_t v219;
    uint32_t v230;
    int32_t v232;
    uint32_t v250;
    int32_t v251;
    uint32_t v252;
    int32_t v263;
    uint32_t v27;
    uint32_t v274;
    int32_t v275;
    uint32_t v276;
    int32_t v28;
    uint32_t v288;
    int32_t v289;
    uint32_t v295;
    uint32_t v299;
    uint32_t v308;
    int32_t v309;
    uint32_t v313;
    uint32_t v320;
    uint32_t v326;
    int32_t v327;
    uint32_t v337;
    int32_t v338;
    uint32_t v346;
    int32_t v347;
    uint32_t v348;
    int8_t v349;
    uint32_t v352;
    uint32_t v353;
    int32_t v354;
    uint32_t v356;
    int32_t v357;
    uint32_t v358;
    uint32_t v359;
    uint32_t v363;
    uint32_t v364;
    uint32_t v365;
    int8_t v366;
    uint32_t v370;
    int32_t v371;
    uint32_t v372;
    uint32_t v376;
    int32_t v377;
    uint32_t v378;
    int8_t v379;
    uint32_t v382;
    uint32_t v383;
    int32_t v384;
    uint32_t v386;
    uint32_t v387;
    uint32_t v388;
    int32_t v389;
    uint32_t v391;
    int32_t v392;
    uint32_t v393;
    uint32_t v394;
    uint32_t v398;
    uint32_t v399;
    uint32_t v400;
    int8_t v401;
    uint32_t v407;
    int32_t v408;
    uint32_t v409;
    uint32_t v41;
    uint32_t v413;
    int32_t v414;
    uint32_t v415;
    int8_t v416;
    int32_t v42;
    uint32_t v421;
    uint32_t v425;
    int32_t v426;
    uint32_t v427;
    int8_t v428;
    uint32_t v434;
    uint32_t v438;
    int32_t v439;
    uint32_t v440;
    int8_t v441;
    uint32_t v448;
    int32_t v452;
    uint32_t v453;
    int32_t v454;
    uint32_t v455;
    int8_t v456;
    uint32_t v459;
    uint32_t v460;
    uint32_t v462;
    uint32_t v463;
    int32_t v464;
    uint32_t v468;
    uint32_t v469;
    int32_t v470;
    uint32_t v471;
    int8_t v472;
    uint32_t v474;
    uint32_t v476;
    int32_t v477;
    uint32_t v48;
    uint32_t v482;
    int32_t v483;
    uint32_t v484;
    int8_t v485;
    uint32_t v488;
    uint32_t v489;
    int32_t v49;
    int32_t v490;
    uint32_t v492;
    uint32_t v493;
    uint32_t v494;
    uint32_t v495;
    uint32_t v497;
    int32_t v498;
    uint32_t v502;
    uint32_t v503;
    int32_t v504;
    uint32_t v505;
    int8_t v506;
    uint32_t v51;
    uint32_t v510;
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
    uint32_t v605;
    int32_t v606;
    uint32_t v608;
    uint32_t v609;
    int32_t v611;
    int32_t v617;
    int32_t v623;
    uint32_t v625;
    int32_t v626;
    uint32_t v628;
    int32_t v630;
    int32_t v634;
    int32_t v639;
    int32_t v64;
    int32_t v65;
    int32_t v652;
    int32_t v661;
    int32_t v67;
    uint32_t v682;
    int32_t v683;
    int32_t v684;
    uint32_t v696;
    int32_t v697;
    _BitInt(80) v716;
    _BitInt(80) v717;
    int32_t v718;
    int32_t v719;
    uint32_t v721;
    int32_t v722;
    int32_t v723;
    uint32_t v725;
    int32_t v74;
    uint32_t v741;
    int32_t v742;
    int32_t v75;
    uint32_t v761;
    int32_t v762;
    int32_t v769;
    int32_t v77;
    int32_t v770;
    int32_t v771;
    uint32_t v773;
    int32_t v780;
    int32_t v781;
    int32_t v782;
    uint32_t v784;
    uint32_t v794;
    int32_t v795;
    int32_t v8;
    uint32_t v815;
    int32_t v816;
    uint32_t v85;
    int32_t v86;
    uint32_t v96;
    int32_t v97;

    stack_storage->var_m10 = 1;
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"Start of exception test\n";
    sub_403C90((int32_t)(uintptr_t)("Start of exception test\n"));
    stack_storage->var_m14 = 0;
    stack_storage->var_m54 = 0xFFF;
    stack_storage->var_m18 = (uintptr_t)&stack_storage->var_m8;
    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"    test1...";
    sub_403C90((int32_t)(uintptr_t)("    test1..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m20 = 1;
        stack_storage->var_m8 = 1;
        __asm { fwait };
        stack_storage->var_m20 = 0;
    } __finally {
        /* finally handler @ 0x401553 */
        t57_3 = stack_storage->var_m8;
        if (stack_storage->var_m20 == 0) {
            stack_storage->var_m8 = t57_3 + 1;
        }
    }
    v8 = (int32_t)stack_storage->var_m8;
    if (v8 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v8;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test2...";
    sub_403C90((int32_t)(uintptr_t)("    test2..."));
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
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test3...";
    sub_403C90((int32_t)(uintptr_t)("    test3..."));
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
        goto L_401622;
    }
    v28 = (int32_t)stack_storage->var_m8;
L_401622:
    ;
    if (v28 != 0xFFFFFFFF) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v28;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test4...";
    sub_403C90((int32_t)(uintptr_t)("    test4..."));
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
        goto L_40169A;
    }
    v42 = (int32_t)stack_storage->var_m8;
L_40169A:
    ;
    if (v42 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v42;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test5...";
    sub_403C90((int32_t)(uintptr_t)("    test5..."));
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
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test6...";
    sub_403C90((int32_t)(uintptr_t)("    test6..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m24 = 1;
            stack_storage->var_m8 = 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
            *(uint32_t *)&stack_storage->var_mF0 = 0;
            stack_storage->var_mF4 = 0;
            stack_storage->var_mF8 = 0xC0000095;
            RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
            __asm { fwait };
            stack_storage->var_m24 = 0;
        } __finally {
            /* finally handler @ 0x40177C */
            t57_21 = stack_storage->var_m8;
            if (stack_storage->var_m24) {
                stack_storage->var_m8 = t57_21 + 1;
            }
        }
        v64 = (int32_t)stack_storage->var_m8;
        __asm { fwait };
        v65 = v64;
    } __except ((int32_t)stack_storage->var_m8) {
        t57_25 = (int32_t)stack_storage->var_m8;
        v67 = (t57_25 == 2 ? (int32_t)3 : t57_25);
        stack_storage->var_m8 = v67;
        v65 = v67;
    }
    if (v65 != 3) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v65;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test7...";
    sub_403C90((int32_t)(uintptr_t)("    test7..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m28 = 1;
            stack_storage->var_m8 = 1;
            t57_27 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
            stack_storage->var_m8 = t57_27 + 1;
            __asm { fwait };
            stack_storage->var_m28 = 0;
        } __finally {
            /* finally handler @ 0x40181D */
            t57_28 = stack_storage->var_m8;
            if (stack_storage->var_m28) {
                stack_storage->var_m8 = t57_28 + 1;
            }
        }
        v74 = (int32_t)stack_storage->var_m8;
        __asm { fwait };
        v75 = v74;
    } __except ((int32_t)stack_storage->var_m8) {
        t57_32 = (int32_t)stack_storage->var_m8;
        v77 = (t57_32 == 2 ? (int32_t)3 : t57_32);
        stack_storage->var_m8 = v77;
        v75 = v77;
    }
    if (v75 != 3) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v75;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test8...";
    sub_403C90((int32_t)(uintptr_t)("    test8..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0xC0000005;
        sub_4013E0(0xC0000005);
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        v85 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v85;
        v86 = v85;
        goto L_4018D0;
    }
    v86 = (int32_t)stack_storage->var_m8;
L_4018D0:
    ;
    if (v86 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v86;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test9...";
    sub_403C90((int32_t)(uintptr_t)("    test9..."));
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
        v96 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v96;
        v97 = v96;
        goto L_401959;
    }
    v97 = (int32_t)stack_storage->var_m8;
L_401959:
    ;
    if (v97 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v97;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test10...";
    sub_403C90((int32_t)(uintptr_t)("    test10..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)&stack_storage->var_m8;
        *(uint32_t *)&stack_storage->var_mF0 = 0xC0000005;
        sub_4010C0(0xC0000005, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        v106 = stack_storage->var_m8 - 1;
        stack_storage->var_m8 = v106;
        v107 = v106;
        goto L_4019DC;
    }
    v107 = (int32_t)stack_storage->var_m8;
L_4019DC:
    ;
    if (v107 != 0x62) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v107;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test11...";
    sub_403C90((int32_t)(uintptr_t)("    test11..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)&stack_storage->var_m8;
        *(uint32_t *)&stack_storage->var_mF0 = 0;
        stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_m8;
        sub_401130((uintptr_t)&stack_storage->var_m8, 0, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        v117 = stack_storage->var_m8 - 1;
        stack_storage->var_m8 = v117;
        v118 = v117;
        goto L_401A5D;
    }
    v118 = (int32_t)stack_storage->var_m8;
L_401A5D:
    ;
    if (v118 != 0x62) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v118;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test12...";
    sub_403C90((int32_t)(uintptr_t)("    test12..."));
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
                sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
            } else {
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded...";
                sub_403C90((int32_t)(uintptr_t)("succeeded..."));
            }
            v130 = stack_storage->var_m8 + 1;
            stack_storage->var_m8 = v130;
            v131 = v130;
            goto L_401B3B;
        }
        v131 = (int32_t)stack_storage->var_m8;
L_401B3B:
        ;
        v132 = v131;
        goto L_401B42;
    }
    v132 = (int32_t)stack_storage->var_m8;
L_401B42:
    ;
    if (v132 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v132;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test13...";
    sub_403C90((int32_t)(uintptr_t)("    test13..."));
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
                sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
            } else {
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded...";
                sub_403C90((int32_t)(uintptr_t)("succeeded..."));
            }
            v146 = stack_storage->var_m8 + 1;
            stack_storage->var_m8 = v146;
            v147 = v146;
            goto L_401C23;
        }
        v147 = (int32_t)stack_storage->var_m8;
L_401C23:
        ;
        v148 = v147;
        goto L_401C2A;
    }
    v148 = (int32_t)stack_storage->var_m8;
L_401C2A:
    ;
    if (v148 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v148;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test14...";
    sub_403C90((int32_t)(uintptr_t)("    test14..."));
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
            goto L_401CD2;
        }
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401CD7 */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v158 = (int32_t)stack_storage->var_m8;
    while (1) {
        if (v158 != 2) {
            *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v158;
            *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
            sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
            break;
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
        break;
L_401CD2:
        ;
        v158 = (int32_t)stack_storage->var_m8;
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test15...";
    sub_403C90((int32_t)(uintptr_t)("    test15..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_401D33;
        #endif
        __try {
            stack_storage->var_m8 = 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x401D27 */
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_401D33;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_401D33:
        __asm { fwait };
        goto L_401D3D;
    } __finally {
        /* finally handler @ 0x401D58 */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
L_401D3D:
    ;
    t57_107 = (int32_t)stack_storage->var_m8;
    if (t57_107 != 3) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = t57_107;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test16...";
    sub_403C90((int32_t)(uintptr_t)("    test16..."));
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
                goto L_401DFF;
            }
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x401E04 */
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
        }
        while (1) {
            __asm { fwait };
            __leave;
L_401DFF:
            ;
        }
    } __finally {
        /* finally handler @ 0x401E0C */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v176 = (int32_t)stack_storage->var_m8;
    if (v176 != 4) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v176;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test17...";
    sub_403C90((int32_t)(uintptr_t)("    test17..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_401E63;
        #endif
        __try {
            stack_storage->var_m8 = 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x401E5C */
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_401E63;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_401E63:
        ;
        __asm { fwait };
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401E90 */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v182 = (int32_t)stack_storage->var_m8;
    if (v182 != 3) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v182;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test18...";
    sub_403C90((int32_t)(uintptr_t)("    test18..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)&stack_storage->var_m8;
        *(uint32_t *)&stack_storage->var_mF0 = 0xC0000005;
        sub_401240(0xC0000005, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401EFB */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v191 = (int32_t)stack_storage->var_m8;
    if (v191 != 4) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v191;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test19...";
    sub_403C90((int32_t)(uintptr_t)("    test19..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)&stack_storage->var_m8;
        sub_401430((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401F60 */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v199 = (int32_t)stack_storage->var_m8;
    if (v199 != 5) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v199;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test20...";
    sub_403C90((int32_t)(uintptr_t)("    test20..."));
    stack_storage->var_m8 = 0;
    *(uint32_t *)&stack_storage->var_mF0 = 0xFFFFFFFF;
    stack_storage->var_mF4 = (uint32_t)(uintptr_t)sub_406308;
    if (__neverd_eh3_setjmp((int32_t *)&stack_storage->var_mDC, 2, sub_406308, 0xFFFFFFFF)) {
        v209 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v209;
        if (v209 != 2) {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v209;
            *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
            sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
            sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
        }
    } else {
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
        *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mDC;
        _longjmpex((int32_t *)&stack_storage->var_mDC, 1);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test21...";
    sub_403C90((int32_t)(uintptr_t)("    test21..."));
    stack_storage->var_m8 = 0;
    *(uint32_t *)&stack_storage->var_mF0 = 0xFFFFFFFF;
    stack_storage->var_mF4 = (uint32_t)(uintptr_t)sub_406308;
    if (__neverd_eh3_setjmp((int32_t *)&stack_storage->var_mDC, 2, sub_406308, 0xFFFFFFFF)) {
        v219 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v219;
        if (v219 != 3) {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v219;
            *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
            sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
            sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
        }
    } else {
        __asm { fwait };
        __try {
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x403B9C */
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
            *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mDC;
            _longjmpex((int32_t *)&stack_storage->var_mDC, 1);
        }
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test22...";
    sub_403C90((int32_t)(uintptr_t)("    test22..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0x1D;
        *(uint32_t *)&stack_storage->var_mF0 = (uint32_t)(uintptr_t)sub_406308;
        stack_storage->var_mF4 = 2;
        stack_storage->var_mF8 = (uintptr_t)&stack_storage->var_mDC;
        __neverd_eh3_setjmp((int32_t *)&stack_storage->var_mDC, 2, sub_406308, 0x1D);
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x402088 */
        v230 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v230;
        if (v230 == 2) {
            stack_storage->var_m8 = 3;
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
            *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mDC;
            _longjmpex((int32_t *)&stack_storage->var_mDC, 1);
        }
    }
    v232 = (int32_t)stack_storage->var_m8;
    if (v232 != 5) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v232;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test23...";
    sub_403C90((int32_t)(uintptr_t)("    test23..."));
    stack_storage->var_m8 = 0;
    *(uint32_t *)&stack_storage->var_mF0 = 0xFFFFFFFF;
    stack_storage->var_mF4 = (uint32_t)(uintptr_t)sub_406308;
    if (__neverd_eh3_setjmp((int32_t *)&stack_storage->var_mDC, 2, sub_406308, 0xFFFFFFFF)) {
        while (1) {
            v252 = stack_storage->var_m8 + 1;
            stack_storage->var_m8 = v252;
            v251 = v252;
            while (1) {
                if (v251 != 3) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v251;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test24...";
                sub_403C90((int32_t)(uintptr_t)("    test24..."));
                stack_storage->var_m8 = 0;
                *(uint32_t *)&stack_storage->var_mF0 = 0xFFFFFFFF;
                stack_storage->var_mF4 = (uint32_t)(uintptr_t)sub_406308;
                v263 = __neverd_eh3_setjmp((int32_t *)&stack_storage->var_mDC, 2, sub_406308, 0xFFFFFFFF);
                if (v263 == 0) {
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                __asm { fwait };
                                __try {
                                    stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v263;
                                    *(int32_t *)&stack_storage->var_mF0 = v263;
                                    stack_storage->var_mF4 = v263;
                                    stack_storage->var_mF8 = 0xC0000095;
                                    RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                                    __asm { fwait };
                                } __finally {
                                    /* finally handler @ 0x40219C */
                                    stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                }
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x403BFF */
                                stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
                                *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mDC;
                                _longjmpex((int32_t *)&stack_storage->var_mDC, 1);
                            }
                        } __finally {
                            /* finally handler @ 0x4021A4 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        }
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v274 = stack_storage->var_m8 + 1;
                        stack_storage->var_m8 = v274;
                        v275 = v274;
                        goto L_4021D4;
                    }
                }
                v276 = stack_storage->var_m8 + 1;
                stack_storage->var_m8 = v276;
                v275 = v276;
L_4021D4:
                ;
                if (v275 != 5) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v275;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test25...";
                sub_403C90((int32_t)(uintptr_t)("    test25..."));
                stack_storage->var_m8 = 0;
                *(uint32_t *)&stack_storage->var_mF0 = 0xFFFFFFFF;
                stack_storage->var_mF4 = (uint32_t)(uintptr_t)sub_406308;
                if (__neverd_eh3_setjmp((int32_t *)&stack_storage->var_mDC, 2, sub_406308, 0xFFFFFFFF)) {
                    v288 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v288;
                    v289 = v288;
L_40226D:
                    ;
                    if (v289 != 7) {
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v289;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                        goto L_40228F;
                    }
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                    goto L_40228F;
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
                            v295 = (uintptr_t)&stack_storage->var_mF0;
                        } __finally {
                            /* finally handler @ 0x402228 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        }
                    } __finally {
                        /* finally handler @ 0x402246 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v299 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v299;
                    v289 = v299;
                    goto L_40226D;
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
                                        v313 = v295 - 4;
                                        *(int32_t *)(v295 - 4) = (uintptr_t)&stack_storage->var_m8;
                                        sub_4011B0((uintptr_t)&stack_storage->var_mDC, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
                                        __asm { fwait };
                                    } __finally {
                                        /* finally handler @ 0x4022C1 */
                                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                    }
                                } __finally {
                                    /* finally handler @ 0x403C78 */
                                    stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
                                    *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mDC;
                                    _longjmpex((int32_t *)&stack_storage->var_mDC, 1);
                                }
                            } __finally {
                                /* finally handler @ 0x4022C9 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 1;
                            }
                        }
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v320 = stack_storage->var_m8 + 1;
                        stack_storage->var_m8 = v320;
                        v309 = v320;
                        goto L_4022FB;
                    }
L_40228F:
                    ;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test26...";
                    sub_403C90((int32_t)(uintptr_t)("    test26..."));
                    stack_storage->var_m8 = 0;
                    *(uint32_t *)&stack_storage->var_mF0 = 0xFFFFFFFF;
                    stack_storage->var_mF4 = (uint32_t)(uintptr_t)sub_406308;
                    if (!__neverd_eh3_setjmp((int32_t *)&stack_storage->var_mDC, 2, sub_406308, 0xFFFFFFFF)) {
                        v295 = (uintptr_t)&stack_storage->var_mE8;
                        continue;
                    }
                    break;
                }
                v308 = stack_storage->var_m8 + 1;
                stack_storage->var_m8 = v308;
                v309 = v308;
L_4022FB:
                ;
                if (v309 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v309;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test27...";
                sub_403C90((int32_t)(uintptr_t)("    test27..."));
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
                    v326 = stack_storage->var_m8 + 3;
                    stack_storage->var_m8 = v326;
                    v327 = v326;
                    goto L_4023A0;
                }
                v327 = (int32_t)stack_storage->var_m8;
L_4023A0:
                ;
                if (v327 != 0x37) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v327;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test28...";
                sub_403C90((int32_t)(uintptr_t)("    test28..."));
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
                    v337 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v337;
                    v338 = v337;
                    goto L_40242F;
                }
                v338 = (int32_t)stack_storage->var_m8;
L_40242F:
                ;
                if (v338 != 2) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v338;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test29...";
                sub_403C90((int32_t)(uintptr_t)("    test29..."));
                *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"skipped\n";
                sub_403C90((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mF4 = (uintptr_t)"    test30...";
                sub_403C90((int32_t)(uintptr_t)("    test30..."));
                stack_storage->var_m8 = 0;
                v346 = 0;
                v347 = 0;
                v348 = 0;
                v349 = 0;
                while (1) {
                    stack_storage->var_mC = v347;
                    if (v348 >= 10) {
                        if (v346 != 0xF) {
                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v346;
                            *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                            sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                        } else {
                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                            sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                        }
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test31...";
                        sub_403C90((int32_t)(uintptr_t)("    test31..."));
                        stack_storage->var_m8 = 0;
                        v363 = 0;
                        v364 = 0;
                        v365 = 0;
                        v366 = 0;
                        while (1) {
                            stack_storage->var_mC = v364;
                            if (v365 >= 10) {
                                if (v363 != 0x28) {
                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v363;
                                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                                } else {
                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                                }
                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test32...";
                                sub_403C90((int32_t)(uintptr_t)("    test32..."));
                                stack_storage->var_m8 = 0;
                                v376 = 0;
                                v377 = 0;
                                v378 = 0;
                                v379 = 0;
                                while (1) {
                                    stack_storage->var_mC = v377;
                                    if (v378 >= 10) {
                                        if (v376 != 0x1E) {
                                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v376;
                                            *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                            sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                                        } else {
                                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                            sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                                        }
                                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test33...";
                                        sub_403C90((int32_t)(uintptr_t)("    test33..."));
                                        stack_storage->var_m8 = 0;
                                        v398 = 0;
                                        v399 = 0;
                                        v400 = 0;
                                        v401 = 0;
                                        while (1) {
                                            stack_storage->var_mC = v399;
                                            if (v400 >= 10) {
                                                if (v398 != 0x69) {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v398;
                                                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test34...";
                                                sub_403C90((int32_t)(uintptr_t)("    test34..."));
                                                v413 = 0;
                                                v414 = 0;
                                                v415 = 0;
                                                v416 = 0;
                                                while (1) {
                                                    stack_storage->var_mC = v414;
                                                    stack_storage->var_m8 = v413;
                                                    if (v415 < 10) {
                                                        __asm { fwait };
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        {
                                                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                                            int __neverd_seh_state[16];
                                                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40273E;
                                                        #endif
                                                        __try {
                                                            if ((uint8_t)(v416 & 1) == 0) {
                                                                stack_storage->var_m8 = v413 + 1;
                                                            }
                                                            __asm { fwait };
                                                        } __finally {
                                                            /* finally handler @ 0x402732 */
                                                            t57_200 = stack_storage->var_m8;
                                                            t57_201 = stack_storage->var_mC;
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            __neverd_seh_restore(__neverd_seh_state, 1);
                                                            #else
                                                            goto L_40273E;
                                                            #endif
                                                        }
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        }
                                                        #endif
L_40273E:
                                                        ;
                                                        v421 = t57_201 + 1;
                                                        v413 = t57_200 + 2;
                                                        v414 = v421;
                                                        v415 = v421;
                                                        v416 = v421;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v413 != 0x19) {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v413;
                                                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test35...";
                                                sub_403C90((int32_t)(uintptr_t)("    test35..."));
                                                stack_storage->var_m8 = 0;
                                                v425 = 0;
                                                v426 = 0;
                                                v427 = 0;
                                                v428 = 0;
                                                while (1) {
                                                    stack_storage->var_mC = v426;
                                                    if (v427 < 10) {
                                                        __asm { fwait };
                                                        __try {
                                                            __asm { fwait };
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            {
                                                                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                                                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                                                int __neverd_seh_state[16];
                                                                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4027BC;
                                                            #endif
                                                            __try {
                                                                if ((uint8_t)(v428 & 1) == 0) {
                                                                    stack_storage->var_m8 = v425 + 1;
                                                                }
                                                                __asm { fwait };
                                                            } __finally {
                                                                /* finally handler @ 0x4027AB */
                                                                t57_204 = stack_storage->var_mC;
                                                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                                                #if defined(__clang__) && defined(_MSC_VER)
                                                                __neverd_seh_restore(__neverd_seh_state, 1);
                                                                #else
                                                                goto L_4027BC;
                                                                #endif
                                                            }
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            }
                                                            #endif
L_4027BC:
                                                            __asm { fwait };
                                                            goto L_4027C9;
                                                        } __finally {
                                                            /* finally handler @ 0x4027CE */
                                                            stack_storage->var_m8 = stack_storage->var_m8 + 5;
                                                        }
L_4027C9:
                                                        ;
                                                        v434 = t57_204 + 1;
                                                        v425 = (int32_t)stack_storage->var_m8;
                                                        v426 = v434;
                                                        v427 = v434;
                                                        v428 = v434;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v425 != 0x4B) {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v425;
                                                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test36...";
                                                sub_403C90((int32_t)(uintptr_t)("    test36..."));
                                                v438 = 0;
                                                v439 = 0;
                                                v440 = 0;
                                                v441 = 0;
                                                while (1) {
                                                    stack_storage->var_mC = v439;
                                                    stack_storage->var_m8 = v438;
                                                    if (v440 < 10) {
                                                        __asm { fwait };
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        {
                                                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                                            int __neverd_seh_state[16];
                                                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40287A;
                                                        #endif
                                                        __try {
                                                            __asm { fwait };
                                                            __try {
                                                                if ((uint8_t)(v441 & 1) == 0) {
                                                                    stack_storage->var_m8 = v438 + 1;
                                                                }
                                                                __asm { fwait };
                                                            } __finally {
                                                                /* finally handler @ 0x402861 */
                                                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                                            }
                                                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                                                            __asm { fwait };
                                                        } __finally {
                                                            /* finally handler @ 0x40286E */
                                                            t57_211 = stack_storage->var_m8;
                                                            t57_212 = stack_storage->var_mC;
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            __neverd_seh_restore(__neverd_seh_state, 1);
                                                            #else
                                                            goto L_40287A;
                                                            #endif
                                                        }
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        }
                                                        #endif
L_40287A:
                                                        v448 = t57_212 + 1;
                                                        v438 = t57_211 + 5;
                                                        v439 = v448;
                                                        v440 = v448;
                                                        v441 = v448;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v438 != 0x73) {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v438;
                                                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test37...";
                                                sub_403C90((int32_t)(uintptr_t)("    test37..."));
                                                v452 = 0;
                                                v453 = 0;
                                                v454 = 0;
                                                v455 = 0;
                                                v456 = 0;
                                                while (1) {
                                                    stack_storage->var_mC = v454;
                                                    stack_storage->var_m8 = v452;
                                                    if (v455 < 10) {
                                                        __asm { fwait };
                                                        __try {
                                                            if (v456 & 1) {
                                                                __asm { fwait };
                                                                goto L_4028D6;
                                                            }
                                                            t57_215 = v453 + 1;
                                                            stack_storage->var_m8 = t57_215;
                                                            __asm { fwait };
                                                            v459 = t57_215;
                                                            v460 = v454;
                                                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                                                            v459 = stack_storage->var_m8 + 0x28;
                                                            v460 = (int32_t)stack_storage->var_mC;
                                                        }
                                                        v462 = v459 + 2;
                                                        v463 = v460 + 1;
                                                        v452 = v462;
                                                        v453 = v462;
                                                        v454 = v463;
                                                        v455 = v463;
                                                        v456 = v463;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                v464 = v452;
                                                goto L_4028D9;
                                            }
                                            __asm { fwait };
                                            __try {
                                                __asm { fwait };
                                                __try {
                                                    if ((uint8_t)(v401 & 1) == 0) {
                                                        __asm { fwait };
                                                        goto L_402684;
                                                    }
                                                    stack_storage->var_m8 = v398 + 1;
                                                    __asm { fwait };
                                                } __finally {
                                                    /* finally handler @ 0x4026B8 */
                                                    stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                                }
                                                stack_storage->var_m8 = stack_storage->var_m8 + 3;
                                                __asm { fwait };
                                            } __finally {
                                                /* finally handler @ 0x4026C5 */
                                                stack_storage->var_m8 = stack_storage->var_m8 + 4;
                                            }
                                            v407 = stack_storage->var_m8 + 5;
                                            stack_storage->var_m8 = v407;
                                            v408 = v407;
L_4026B3:
                                            v409 = v399 + 1;
                                            v398 = v408;
                                            v399 = v409;
                                            v400 = v409;
                                            v401 = v409;
                                        }
                                    }
                                    __asm { fwait };
                                    __try {
                                        __asm { fwait };
                                        __try {
                                            if ((uint8_t)(v379 & 1) == 0) {
                                                __asm { fwait };
                                                goto L_4025BA;
                                            }
                                            v382 = v376 + 1;
                                            stack_storage->var_m8 = v382;
                                            __asm { fwait };
                                            v383 = v382;
                                            v384 = v377;
                                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                                            v386 = stack_storage->var_m8 + 10;
                                            stack_storage->var_m8 = v386;
                                            v383 = v386;
                                            v384 = (int32_t)stack_storage->var_mC;
                                        }
                                        v387 = v383 + 2;
                                        stack_storage->var_m8 = v387;
                                        __asm { fwait };
                                        v388 = v387;
                                        v389 = v384;
                                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                                        v388 = stack_storage->var_m8 + 0x14;
                                        v389 = (int32_t)stack_storage->var_mC;
                                    }
                                    v391 = v388 + 3;
                                    stack_storage->var_m8 = v391;
                                    v392 = v391;
                                    v393 = v389;
L_402618:
                                    ;
                                    v394 = v393 + 1;
                                    v376 = v392;
                                    v377 = v394;
                                    v378 = v394;
                                    v379 = v394;
                                }
                            }
                            __asm { fwait };
                            __try {
                                if ((uint8_t)(v366 & 1) == 0) {
                                    __asm { fwait };
                                    goto L_40252B;
                                }
                                stack_storage->var_m8 = v363 + 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x40254C */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                            v370 = stack_storage->var_m8 + 3;
                            stack_storage->var_m8 = v370;
                            v371 = v370;
L_402547:
                            v372 = v364 + 1;
                            v363 = v371;
                            v364 = v372;
                            v365 = v372;
                            v366 = v372;
                        }
                    }
                    __asm { fwait };
                    __try {
                        if ((uint8_t)(v349 & 1) == 0) {
                            __asm { fwait };
                            goto L_402498;
                        }
                        v352 = v346 + 1;
                        stack_storage->var_m8 = v352;
                        __asm { fwait };
                        v353 = v352;
                        v354 = v347;
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v353 = stack_storage->var_m8 + 0x28;
                        v354 = (int32_t)stack_storage->var_mC;
                    }
                    v356 = v353 + 2;
                    stack_storage->var_m8 = v356;
                    v357 = v356;
                    v358 = v354;
L_4024CA:
                    ;
                    v359 = v358 + 1;
                    v346 = v357;
                    v347 = v359;
                    v348 = v359;
                    v349 = v359;
                }
L_402498:
                ;
                v357 = (int32_t)stack_storage->var_m8;
                v358 = v347;
                goto L_4024CA;
L_40252B:
                ;
                v371 = (int32_t)stack_storage->var_m8;
                goto L_402547;
L_4025BA:
                ;
                v392 = (int32_t)stack_storage->var_m8;
                v393 = v377;
                goto L_402618;
L_402684:
                ;
                v408 = (int32_t)stack_storage->var_m8;
                goto L_4026B3;
L_4028D6:
                ;
                v464 = (int32_t)stack_storage->var_m8;
L_4028D9:
                ;
                if (v464 != 3) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v464;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test38...";
                sub_403C90((int32_t)(uintptr_t)("    test38..."));
                v468 = 0;
                v469 = 0;
                v470 = 0;
                v471 = 0;
                v472 = 0;
                while (1) {
                    stack_storage->var_mC = v470;
                    stack_storage->var_m8 = v468;
                    if (v471 < 10) {
                        __asm { fwait };
                        __try {
                            if (v472 & 1) {
                                __asm { fwait };
                                goto L_40296A;
                            }
                            stack_storage->var_m8 = v469 + 1;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x40299F */
                            stack_storage->var_m8 = stack_storage->var_m8 + 2;
                        }
                        v474 = stack_storage->var_m8;
                        v476 = stack_storage->var_mC + 1;
                        v468 = v474 + 3;
                        v469 = v474 + 3;
                        v470 = v476;
                        v471 = v476;
                        v472 = v476;
                        continue;
                    }
                    v477 = v468;
                    goto L_40296D;
                }
L_40296A:
                ;
                v477 = (int32_t)stack_storage->var_m8;
L_40296D:
                ;
                if (v477 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v477;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test39...";
                sub_403C90((int32_t)(uintptr_t)("    test39..."));
                v482 = 0;
                v483 = 0;
                v484 = 0;
                v485 = 0;
                while (1) {
                    stack_storage->var_mC = v483;
                    stack_storage->var_m8 = v482;
                    if (v484 < 10) {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                if (v485 & 1) {
                                    __asm { fwait };
                                    goto L_4029F4;
                                }
                                v488 = v482 + 1;
                                stack_storage->var_m8 = v488;
                                __asm { fwait };
                                v489 = v488;
                                v490 = v483;
                            } __except (EXCEPTION_EXECUTE_HANDLER) {
                                v492 = stack_storage->var_m8 + 10;
                                stack_storage->var_m8 = v492;
                                v489 = v492;
                                v490 = (int32_t)stack_storage->var_mC;
                            }
                            v493 = v489 + 2;
                            stack_storage->var_m8 = v493;
                            __asm { fwait };
                            v494 = v493;
                            v495 = v490;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            v494 = stack_storage->var_m8 + 0x14;
                            v495 = (int32_t)stack_storage->var_mC;
                        }
                        v497 = v495 + 1;
                        v482 = v494 + 3;
                        v483 = v497;
                        v484 = v497;
                        v485 = v497;
                        continue;
                    }
                    v498 = v482;
                    goto L_4029F7;
                }
L_4029F4:
                ;
                v498 = (int32_t)stack_storage->var_m8;
L_4029F7:
                ;
                if (v498 != 6) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v498;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test40...";
                sub_403C90((int32_t)(uintptr_t)("    test40..."));
                v502 = 0;
                v503 = 0;
                v504 = 0;
                v505 = 0;
                v506 = 0;
                while (1) {
                    stack_storage->var_mC = v504;
                    stack_storage->var_m8 = v502;
                    if (v505 < 10) {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                if (v506 & 1) {
                                    __asm { fwait };
                                    goto L_402ABB;
                                }
                                stack_storage->var_m8 = v503 + 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x402B03 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x402B10 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                        }
                        v510 = stack_storage->var_m8;
                        v512 = stack_storage->var_mC + 1;
                        v502 = v510 + 5;
                        v503 = v510 + 5;
                        v504 = v512;
                        v505 = v512;
                        v506 = v512;
                        continue;
                    }
                    v513 = v502;
                    goto L_402ABE;
                }
L_402ABB:
                ;
                v513 = (int32_t)stack_storage->var_m8;
L_402ABE:
                ;
                if (v513 != 0x15) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v513;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test41...";
                sub_403C90((int32_t)(uintptr_t)("    test41..."));
                stack_storage->var_m8 = 0;
                stack_storage->var_mC = 0;
                __asm { fwait };
                #if defined(__clang__) && defined(_MSC_VER)
                {
                    extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                    extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                    int __neverd_seh_state[16];
                    if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402B5F;
                #endif
                __try {
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402B56 */
                    v519 = stack_storage->var_m8 + 2;
                    stack_storage->var_m8 = v519;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_402B5F;
                    #endif
                }
                #if defined(__clang__) && defined(_MSC_VER)
                }
                #endif
L_402B5F:
                ;
                if (v519 != 2) {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v519;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test42...";
                sub_403C90((int32_t)(uintptr_t)("    test42..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    #if defined(__clang__) && defined(_MSC_VER)
                    {
                        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                        int __neverd_seh_state[16];
                        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402BD7;
                    #endif
                    __try {
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x402BC9 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 2;
                        #if defined(__clang__) && defined(_MSC_VER)
                        __neverd_seh_restore(__neverd_seh_state, 1);
                        #else
                        goto L_402BD7;
                        #endif
                    }
                    #if defined(__clang__) && defined(_MSC_VER)
                    }
                    #endif
L_402BD7:
                    __asm { fwait };
                    goto L_402BE4;
                } __finally {
                    /* finally handler @ 0x402BFC */
                    stack_storage->var_m8 = stack_storage->var_m8 + 5;
                }
L_402BE4:
                ;
                v525 = (int32_t)stack_storage->var_m8;
                if (v525 != 7) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v525;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test43...";
                sub_403C90((int32_t)(uintptr_t)("    test43..."));
                stack_storage->var_m8 = 0;
                stack_storage->var_mC = 0;
                __asm { fwait };
                #if defined(__clang__) && defined(_MSC_VER)
                {
                    extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                    extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                    int __neverd_seh_state[16];
                    if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402C7B;
                #endif
                __try {
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x402C68 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 2;
                    }
                    stack_storage->var_m8 = stack_storage->var_m8 + 4;
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402C72 */
                    v534 = stack_storage->var_m8 + 5;
                    stack_storage->var_m8 = v534;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_402C7B;
                    #endif
                }
                #if defined(__clang__) && defined(_MSC_VER)
                }
                #endif
L_402C7B:
                ;
                if (v534 != 0xB) {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v534;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test44...";
                sub_403C90((int32_t)(uintptr_t)("    test44..."));
                stack_storage->var_m8 = 0;
                stack_storage->var_mC = 1;
                t57_249 = stack_storage->var_m10;
                if (t57_249) {
                    if (t57_249 != 1) {
                        v538 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            v540 = stack_storage->var_m8 + 0x2A;
                            stack_storage->var_m8 = v540;
                            v538 = v540;
                            goto L_402CF3;
                        }
                        v538 = (int32_t)stack_storage->var_m8;
                    }
L_402CF3:
                    ;
                    if (v538 == 0) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v542 = v538;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v542;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v542 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v542;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test45...";
                sub_403C90((int32_t)(uintptr_t)("    test45..."));
                stack_storage->var_m8 = 0;
                t57_253 = stack_storage->var_m10;
                if (t57_253) {
                    if (t57_253 != 1) {
                        v546 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            goto L_402D51;
                        } __finally {
                            /* finally handler @ 0x402D56 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 2;
                        }
L_402D51:
                        ;
                        v546 = (int32_t)stack_storage->var_m8;
                    }
                    if (v546 == 2) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v549 = v546;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v549;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v549 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v549;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test46...";
                sub_403C90((int32_t)(uintptr_t)("    test46..."));
                stack_storage->var_m8 = 0;
                t57_256 = stack_storage->var_m10;
                if (t57_256) {
                    if (t57_256 != 1) {
                        v552 = 0;
                        goto L_402E09;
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
                            goto L_402DFC;
                        }
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v556 = stack_storage->var_m8 + 0x14;
                        v557 = v556 + 3;
                        stack_storage->var_m8 = v557;
                        v552 = v557;
                        goto L_402E09;
                    }
                    v552 = (int32_t)stack_storage->var_m8;
                    goto L_402E09;
                } else {
                    stack_storage->var_m8 = 100;
                    v559 = 100;
                    goto L_402E24;
                }
L_402DFC:
                ;
                v557 = v556 + 3;
                stack_storage->var_m8 = v557;
                v552 = v557;
L_402E09:
                ;
                if (v552 == 0) {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                } else {
                    v559 = v552;
L_402E24:
                    ;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v559;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test47...";
                sub_403C90((int32_t)(uintptr_t)("    test47..."));
                stack_storage->var_m8 = 0;
                t57_263 = stack_storage->var_m10;
                if (t57_263) {
                    if (t57_263 != 1) {
                        v563 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                __asm { fwait };
                                goto L_402E6F;
                            } __finally {
                                /* finally handler @ 0x402E74 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                        } __finally {
                            /* finally handler @ 0x402EAB */
                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                        }
L_402E6F:
                        ;
                        v563 = (int32_t)stack_storage->var_m8;
                    }
                    if (v563 == 6) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v567 = v563;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v567;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v567 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v567;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test48...";
                sub_403C90((int32_t)(uintptr_t)("    test48..."));
                stack_storage->var_m8 = 0;
                t57_266 = stack_storage->var_m10;
                if (t57_266) {
                    if (t57_266 != 1) {
                        v570 = 0;
                    } else {
                        __asm { fwait };
                        #if defined(__clang__) && defined(_MSC_VER)
                        {
                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                            int __neverd_seh_state[16];
                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402F14;
                        #endif
                        __try {
                            stack_storage->var_m8 = 1;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x402F08 */
                            v572 = stack_storage->var_m8 + 2;
                            stack_storage->var_m8 = v572;
                            v570 = v572;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_402F14;
                            #endif
                        }
                        #if defined(__clang__) && defined(_MSC_VER)
                        }
                        #endif
                    }
L_402F14:
                    ;
                    if (v570 == 3) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v574 = v570;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v574;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v574 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v574;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test49...";
                sub_403C90((int32_t)(uintptr_t)("    test49..."));
                stack_storage->var_m8 = 0;
                t57_271 = stack_storage->var_m10;
                if (t57_271) {
                    if (t57_271 != 1) {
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
                                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402F91;
                            #endif
                            __try {
                                stack_storage->var_m8 = 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x402F83 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                #if defined(__clang__) && defined(_MSC_VER)
                                __neverd_seh_restore(__neverd_seh_state, 1);
                                #else
                                goto L_402F91;
                                #endif
                            }
                            #if defined(__clang__) && defined(_MSC_VER)
                            }
                            #endif
L_402F91:
                            __asm { fwait };
                            goto L_402F9E;
                        } __finally {
                            /* finally handler @ 0x402FA3 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 5;
                        }
L_402F9E:
                        ;
                        v578 = (int32_t)stack_storage->var_m8;
                    }
                    if (v578 == 8) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v582 = v578;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v582;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v582 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v582;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test50...";
                sub_403C90((int32_t)(uintptr_t)("    test50..."));
                stack_storage->var_m8 = 0;
                t57_277 = stack_storage->var_m10;
                if (t57_277) {
                    if (t57_277 != 1) {
                        v586 = 0;
                    } else {
                        __asm { fwait };
                        #if defined(__clang__) && defined(_MSC_VER)
                        {
                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                            int __neverd_seh_state[16];
                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40304B;
                        #endif
                        __try {
                            __asm { fwait };
                            __try {
                                stack_storage->var_m8 = 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x403035 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x40303F */
                            v590 = stack_storage->var_m8 + 5;
                            stack_storage->var_m8 = v590;
                            v586 = v590;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_40304B;
                            #endif
                        }
                        #if defined(__clang__) && defined(_MSC_VER)
                        }
                        #endif
                    }
L_40304B:
                    ;
                    if (v586 == 0xC) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v592 = v586;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v592;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v592 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v592;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test51...";
                sub_403C90((int32_t)(uintptr_t)("    test51..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m2C = 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                    v597 = sub_401000(0);
                    stack_storage->var_m8 = (0 - (uint32_t)(v597 != 0) & 0x61) + 3;
                    __asm { fwait };
                    stack_storage->var_m2C = 0;
                } __finally {
                    /* finally handler @ 0x4030D8 */
                    t57_287 = stack_storage->var_m8;
                    if (stack_storage->var_m2C == 0) {
                        stack_storage->var_m8 = t57_287 + 5;
                    }
                }
                v600 = (int32_t)stack_storage->var_m8;
                if (v600 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v600;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test52...";
                sub_403C90((int32_t)(uintptr_t)("    test52..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m30 = 1;
                    stack_storage->var_mC = 0;
                    v604 = 0;
                    v605 = 0;
                    while (1) {
                        if (v604 < 10) {
                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v604;
                            v606 = sub_401000(v604);
                            if (v606 == v604) {
                                stack_storage->var_m8 = v605 + 3;
                                __asm { fwait };
                                stack_storage->var_m30 = 0;
                                __leave;
                            }
                        } else {
                            __asm { fwait };
                            stack_storage->var_m30 = 0;
                            __leave;
                        }
                        v608 = v605 + 100;
                        stack_storage->var_m8 = v608;
                        v609 = v604 + 1;
                        stack_storage->var_mC = v609;
                        v604 = v609;
                        v605 = v608;
                    }
                } __finally {
                    /* finally handler @ 0x403170 */
                    t57_289 = stack_storage->var_m8;
                    if (stack_storage->var_m30 == 0) {
                        stack_storage->var_m8 = t57_289 + 5;
                    }
                }
                v611 = (int32_t)stack_storage->var_m8;
                if (v611 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v611;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test53...";
                sub_403C90((int32_t)(uintptr_t)("    test53..."));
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
                    /* finally handler @ 0x4031EF */
                    t57_291 = stack_storage->var_m8;
                    if (stack_storage->var_m34 == 0) {
                        stack_storage->var_m8 = t57_291 + 5;
                    }
                }
                v617 = (int32_t)stack_storage->var_m8;
                if (v617 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v617;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test54...";
                sub_403C90((int32_t)(uintptr_t)("    test54..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m3C = 1;
                    __asm { fwait };
                    __try {
                        stack_storage->var_m38 = 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        v623 = sub_401000(0);
                        stack_storage->var_m8 = (0 - (uint32_t)(v623 != 0) & 0x61) + 3;
                        __asm { fwait };
                        stack_storage->var_m38 = 0;
                    } __finally {
                        /* finally handler @ 0x40327B */
                        t57_293 = stack_storage->var_m8;
                        if (stack_storage->var_m38 == 0) {
                            stack_storage->var_m8 = t57_293 + 5;
                        }
                    }
                    v625 = stack_storage->var_m8;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v625;
                    v626 = sub_401000(v625);
                    if (v626 == v625) {
                        v628 = v625 + 3;
                    } else {
                        v628 = v625 + 100;
                    }
                    stack_storage->var_m8 = v628;
                    __asm { fwait };
                    stack_storage->var_m3C = 0;
                } __finally {
                    /* finally handler @ 0x4032BA */
                    t57_295 = stack_storage->var_m8;
                    if (stack_storage->var_m3C == 0) {
                        stack_storage->var_m8 = t57_295 + 5;
                    }
                }
                v630 = (int32_t)stack_storage->var_m8;
                if (v630 != 0x10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v630;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test55...";
                sub_403C90((int32_t)(uintptr_t)("    test55..."));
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
                        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40336E;
                    #endif
                    __try {
                        stack_storage->var_m40 = 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        v634 = sub_401000(0);
                        stack_storage->var_m8 = (0 - (uint32_t)(v634 != 0) & 0x61) + 3;
                        __asm { fwait };
                        stack_storage->var_m40 = 0;
                    } __finally {
                        /* finally handler @ 0x403361 */
                        if (stack_storage->var_m40 == 0) {
                            stack_storage->var_m8 = stack_storage->var_m8 + 5;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_40336E;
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
L_40336E:
                        __asm { fwait };
                    }
                } __finally {
                    /* finally handler @ 0x403379 */
                    t57_301 = stack_storage->var_m8;
                    if (stack_storage->var_m44 == 0) {
                        stack_storage->var_m8 = t57_301 + 5;
                    }
                }
                v639 = (int32_t)stack_storage->var_m8;
                if (v639 != 0xD) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v639;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test56...";
                sub_403C90((int32_t)(uintptr_t)("    test56..."));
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
                        stack_storage->var_m48 = 1;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        __asm { fwait };
                        stack_storage->var_m48 = 0;
                    } __finally {
                        /* finally handler @ 0x403421 */
                        t57_307 = stack_storage->var_m8;
                        if (stack_storage->var_m48 == 0) {
                            stack_storage->var_m8 = t57_307 + 5;
                        }
                    }
                    v652 = (int32_t)stack_storage->var_m8;
                    goto L_40340C;
                }
                v652 = (int32_t)stack_storage->var_m8;
L_40340C:
                ;
                if (v652 != 9) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v652;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test57...";
                sub_403C90((int32_t)(uintptr_t)("    test57..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m4C = 0;
                } __finally {
                    /* finally handler @ 0x403491 */
                    if (stack_storage->var_m4C == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m50 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m50 = 0;
                        } __finally {
                            /* finally handler @ 0x4034C0 */
                            t57_312 = stack_storage->var_m8;
                            if (stack_storage->var_m50 == 0) {
                                stack_storage->var_m8 = t57_312 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v661 = (int32_t)stack_storage->var_m8;
                if (v661 != 9) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v661;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test58...";
                sub_403C90((int32_t)(uintptr_t)("    test58..."));
                *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"skipped\n";
                sub_403C90((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mF4 = (uintptr_t)"    test59...";
                sub_403C90((int32_t)(uintptr_t)("    test59..."));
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
                        v682 = stack_storage->var_m8 + 5;
                        stack_storage->var_m8 = v682;
                        v683 = v682;
                        goto L_403581;
                    }
                    v683 = (int32_t)stack_storage->var_m8;
L_403581:
                    ;
                    v684 = v683;
                    goto L_403588;
                }
                v684 = (int32_t)stack_storage->var_m8;
L_403588:
                ;
                if (v684 != 9) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v684;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test60...";
                sub_403C90((int32_t)(uintptr_t)("    test60..."));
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
                    v696 = stack_storage->var_m8 + 3;
                    stack_storage->var_m8 = v696;
                    v697 = v696;
                    goto L_40361B;
                }
                v697 = (int32_t)stack_storage->var_m8;
L_40361B:
                ;
                if (v697 != 3) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v697;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test61...";
                sub_403C90((int32_t)(uintptr_t)("    test61..."));
                *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"skipped\n";
                sub_403C90((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mF4 = (uintptr_t)"    test62...";
                sub_403C90((int32_t)(uintptr_t)("    test62..."));
                stack_storage->var_mF8 = 0;
                stack_storage->var_mFC = 0;
                stack_storage->var_m100 = (uintptr_t)&stack_storage->var_m1C;
                t57_327 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
                _controlfp_s((uint32_t *)&stack_storage->var_m1C, 0, 0);
                stack_storage->var_m104 = 0x8001F;
                t57_328 = stack_storage->var_m1C;
                stack_storage->var_m108 = t57_328 & 0xFFFFFFFB;
                stack_storage->var_m10C = (uintptr_t)&stack_storage->var_m1C;
                ((uint32_t (*)())(uintptr_t)(t57_327))((uintptr_t)&stack_storage->var_m1C, t57_328 & 0xFFFFFFFB, 0x8001F);
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    t193 = 0x7E444ECD0D33972B;
                    stack_storage->var_mF0 = t193;
                    v716 = __builtin_bit_cast(unsigned _BitInt(80), (long double)(sub_401010((int32_t)t193, (int32_t)((uint64_t)t193 >> 32))));
                    *(uint64_t *)&stack_storage->var_m9C = __builtin_bit_cast(uint64_t, (double)(neverd_x87_narrow64(__builtin_bit_cast(long double, (unsigned _BitInt(80))(v716)))));
                    __asm { fwait };
                    __try {
                        t193_2 = 0x3FF0000000000000;
                        stack_storage->var_mF0 = t193_2;
                        v717 = __builtin_bit_cast(unsigned _BitInt(80), (long double)(sub_401010((int32_t)t193_2, (int32_t)((uint64_t)t193_2 >> 32))));
                        *(uint64_t *)&stack_storage->var_m9C = __builtin_bit_cast(uint64_t, (double)(neverd_x87_narrow64(__builtin_bit_cast(long double, (unsigned _BitInt(80))(v717)))));
                        __asm { fwait };
                        v718 = 0;
                        v719 = t57_327;
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v721 = stack_storage->var_m8 + 3;
                        stack_storage->var_m8 = v721;
                        t57_332 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
                        v718 = v721;
                        v719 = t57_332;
                    }
                    __asm { fwait };
                    v722 = v718;
                    v723 = v719;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v725 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v725;
                    t57_335 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
                    v722 = v725;
                    v723 = t57_335;
                }
                if (v722 != 1) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v722;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0x8001F;
                t57_336 = stack_storage->var_m1C;
                *(int32_t *)&stack_storage->var_mF0 = t57_336;
                stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_m1C;
                ((uint32_t (*)())(uintptr_t)(v723))((uintptr_t)&stack_storage->var_m1C, t57_336, 0x8001F);
                stack_storage->var_mF8 = (uintptr_t)"    test63...";
                sub_403C90((int32_t)(uintptr_t)("    test63..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403791 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v741 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v741;
                    v742 = v741;
                    goto L_4037C5;
                }
                v742 = (int32_t)stack_storage->var_m8;
L_4037C5:
                ;
                if (v742 != 10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v742;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test64...";
                sub_403C90((int32_t)(uintptr_t)("    test64..."));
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
                        /* finally handler @ 0x40383D */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v761 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v761;
                    v762 = v761;
                    goto L_40386C;
                }
                v762 = (int32_t)stack_storage->var_m8;
L_40386C:
                ;
                if (v762 != 10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v762;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test65...";
                sub_403C90((int32_t)(uintptr_t)("    test65..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t221 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4038D1 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_348 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_349 = stack_storage->var_m18;
                        t57_350 = *(uint32_t *)((uint32_t)t57_349);
                        *(int32_t *)((uint32_t)t57_349) = t57_350 + t57_348;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v769 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v770 = v769;
                    v771 = t221;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v773 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v773;
                    v770 = v773;
                    v771 = stack_storage->var_m18;
                }
                if (v770 != 10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v770;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test66...";
                sub_403C90((int32_t)(uintptr_t)("    test66..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t57_356 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_357 = *(uint32_t *)((uint32_t)v771);
                        *(int32_t *)((uint32_t)v771) = t57_357 + t57_356;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40397E */
                        t57_359 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_362 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_363 = *(uint32_t *)((uint32_t)t57_359);
                        *(int32_t *)((uint32_t)t57_359) = t57_363 + t57_362;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v780 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v781 = v780;
                    v782 = v771;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v784 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v784;
                    v781 = v784;
                    v782 = stack_storage->var_m18;
                }
                if (v781 != 10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v781;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test67...";
                sub_403C90((int32_t)(uintptr_t)("    test67..."));
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_369 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_370 = *(uint32_t *)((uint32_t)v782);
                        *(int32_t *)((uint32_t)v782) = t57_370 + t57_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A17 */
                        t57_372 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A40 */
                            t57_377 = stack_storage->var_m8;
                            if (t57_377) {
                                stack_storage->var_m8 = t57_377 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t57_374 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_375 = *(uint32_t *)((uint32_t)t57_372);
                        *(int32_t *)((uint32_t)t57_372) = t57_375 + t57_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v794 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v794;
                    v795 = v794;
                    goto L_403A66;
                }
                v795 = (int32_t)stack_storage->var_m8;
L_403A66:
                ;
                if (v795 != 2) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v795;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test68...";
                sub_403C90((int32_t)(uintptr_t)("    test68..."));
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
                        /* finally handler @ 0x403AD0 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B00 */
                            t57_381 = stack_storage->var_m8;
                            if (t57_381) {
                                stack_storage->var_m8 = t57_381 + 1;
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
                    v815 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v815;
                    v816 = v815;
                    goto L_403B23;
                }
                v816 = (int32_t)stack_storage->var_m8;
L_403B23:
                ;
                if (v816 != 2) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v816;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
                }
                sub_4046B0();
                sub_404B40();
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"End of exception test\n";
                sub_403C90((int32_t)(uintptr_t)("End of exception test\n"));
                return 0;
L_403BC0:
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
                        /* finally handler @ 0x403BF1 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
                        *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mDC;
                        _longjmpex((int32_t *)&stack_storage->var_mDC, 1);
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v250 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v250;
                    v251 = v250;
                    continue;
                }
                break;
            }
        }
    }
    goto L_403BC0;
}

/* neverd.entry: 0x403C90 */
int32_t sub_403C90(int32_t arg0) {if (!arg0) ExitProcess(49); int n = printf("%s",(const char*)arg0); fflush(0); return n;}

/* neverd.entry: 0x403CB0 */
int32_t sub_403CB0(void) {
    sub_403C90((int32_t)(uintptr_t)("filter entered..."));
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403CD0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403CD0, 0x403D7D)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x408290, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x403CE6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x403D42, handler=0x403D55
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x403D25
 * registration.state_store[0]: store=0x403CF6, end=0x403CFD, level=0, width=4
 * registration.state_store[1]: store=0x403CFD, end=0x403D04, level=1, width=4
 * registration.state_store[2]: store=0x403D10, end=0x403D17, level=0, width=4
 * registration.state_store[3]: store=0x403D65, end=0x403D6C, level=-1, width=4
 */
void sub_403CD0(void* arg0, void* arg1) {
    uint32_t var_m20;
    uint32_t t17_15;
    uint32_t t17_2;
    uint32_t t17_7;

    __try {
        __try {
            var_m20 = 1;
            t17_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_2 + 1;
            var_m20 = 0;
        } __finally {
            /* finally handler @ 0x403D25 */
            if (var_m20) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 1) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 2;
                } else {
                    t17_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_7 + 1;
                }
            }
        }
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 1) ? (sub_403CB0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 2) {
            t17_15 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_15 + 1;
        }
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403D80 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403D80, 0x403E23)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x4082A8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x403D96, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x403DF2, handler=0x403E03
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x403DD5
 * registration.state_store[0]: store=0x403DA6, end=0x403DAD, level=0, width=4
 * registration.state_store[1]: store=0x403DAD, end=0x403DB4, level=1, width=4
 * registration.state_store[2]: store=0x403DC0, end=0x403DC7, level=0, width=4
 * registration.state_store[3]: store=0x403E0B, end=0x403E12, level=-1, width=4
 */
void sub_403D80(void* arg0, void* arg1) {
    _Alignas(16) volatile uint32_t var_m20;
    uint32_t t17_13;
    uint32_t t17_2;
    uint32_t t17_7;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); goto L_403E08; }
        #endif
        __try {
            var_m20 = 1;
            t17_2 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_2 + 1;
            var_m20 = 0;
        } __finally {
            /* finally handler @ 0x403DD5 */printf("p403DD5 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m20) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 2) {
                    sub_403CB0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_403E08;
                    #endif
                }
                t17_7 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_7 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 2), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 2) {
        t17_13 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_13 + 1;
    }
L_403E08:
    ;
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403E30 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403E30, 0x403F33)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x4082C0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x403E46, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x403EFF, handler=0x403F13
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x403EE2
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x403EA6
 * registration.state_store[0]: store=0x403E56, end=0x403E5D, level=0, width=4
 * registration.state_store[1]: store=0x403E5D, end=0x403E64, level=1, width=4
 * registration.state_store[2]: store=0x403E6B, end=0x403E72, level=2, width=4
 * registration.state_store[3]: store=0x403E7E, end=0x403E85, level=1, width=4
 * registration.state_store[4]: store=0x403E91, end=0x403E98, level=0, width=4
 * registration.state_store[5]: store=0x403F1B, end=0x403F22, level=-1, width=4
 */
void sub_403E30(void* arg0, void* arg1) {
    _Alignas(16) volatile uint32_t var_m24;
    _Alignas(16) volatile uint32_t var_m20;
    uint32_t t21_10;
    uint32_t t21_15;
    uint32_t t21_2;
    uint32_t t21_21;

    __try {
        __try {
            var_m24 = 1;
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); return; }
            __try {
                var_m20 = 1;
                t21_2 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_2 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x403EA6 */printf("p403EA6 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
                if (var_m20) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 3) {
                        *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 6;
                        printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    }
                    t21_10 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_10 + 1;
                }
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x403EE2 */printf("p403EE2 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 6) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 9;
                } else {
                    t21_15 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_15 + 1;
                }
            }
        }
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 3), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 3) ? (sub_403CB0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t21_21 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_21 + 1;
    }
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403F40 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x403F40, 0x404045)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x4082E8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x403F56, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404014, handler=0x404025
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x403FF2
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x403FB6
 * registration.state_store[0]: store=0x403F66, end=0x403F6D, level=0, width=4
 * registration.state_store[1]: store=0x403F6D, end=0x403F74, level=1, width=4
 * registration.state_store[2]: store=0x403F7B, end=0x403F82, level=2, width=4
 * registration.state_store[3]: store=0x403F8E, end=0x403F95, level=1, width=4
 * registration.state_store[4]: store=0x403FA1, end=0x403FA8, level=0, width=4
 * registration.state_store[5]: store=0x40402D, end=0x404034, level=-1, width=4
 */
void sub_403F40(void* arg0, void* arg1) {
    _Alignas(16) volatile uint32_t var_m24;
    _Alignas(16) volatile uint32_t var_m20;
    uint32_t t21_10;
    uint32_t t21_15;
    uint32_t t21_2;
    uint32_t t21_22;

    __try {
        __try {
            var_m24 = 1;
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); return; }
            __try {
                var_m20 = 1;
                t21_2 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_2 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x403FB6 */printf("p403FB6 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
                if (var_m20) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 4) {
                        *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 8;
                        printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    }
                    t21_10 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_10 + 1;
                }
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x403FF2 */printf("p403FF2 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 8) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0xC;
                    sub_403CB0();
                } else {
                    t21_15 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_15 + 1;
                }
            }
        }
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 4), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 4) {
        t21_22 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_22 + 1;
    }
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404050 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404050, 0x404134)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x408310, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404066, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x4040FF, handler=0x404114
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4040E1
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x4040C6
 * registration.state_store[0]: store=0x404076, end=0x40407D, level=0, width=4
 * registration.state_store[1]: store=0x40407D, end=0x404084, level=1, width=4
 * registration.state_store[2]: store=0x40408B, end=0x404092, level=2, width=4
 * registration.state_store[3]: store=0x40409E, end=0x4040A5, level=1, width=4
 * registration.state_store[4]: store=0x4040B1, end=0x4040B8, level=0, width=4
 * registration.state_store[5]: store=0x40411C, end=0x404123, level=-1, width=4
 */
void sub_404050(void* arg0, void* arg1) {
    _Alignas(16) volatile uint32_t var_m24;
    _Alignas(16) volatile uint32_t var_m20;
    uint32_t t18_12;
    uint32_t t18_17;
    uint32_t t18_2;
    uint32_t t18_7;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); goto L_404119; }
        #endif
        __try {
            var_m24 = 1;
            __try {
                var_m20 = 1;
                t18_2 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_2 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x4040C6 */printf("p4040C6 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
                if (var_m20) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 5) {
                        *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 10;
                    } else {
                        t18_7 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_7 + 1;
                    }
                }
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x4040E1 */printf("p4040E1 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 10) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0xF;
                    #if defined(__clang__) && defined(_MSC_VER)
                    printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404119;
                    #endif
                }
                t18_12 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_12 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 5), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 5) ? (sub_403CB0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t18_17 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_17 + 1;
    }
L_404119:
    ;
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404140 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404140, 0x404225)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x408338, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404156, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x4041F4, handler=0x404205
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4041D1
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x4041B6
 * registration.state_store[0]: store=0x404166, end=0x40416D, level=0, width=4
 * registration.state_store[1]: store=0x40416D, end=0x404174, level=1, width=4
 * registration.state_store[2]: store=0x40417B, end=0x404182, level=2, width=4
 * registration.state_store[3]: store=0x40418E, end=0x404195, level=1, width=4
 * registration.state_store[4]: store=0x4041A1, end=0x4041A8, level=0, width=4
 * registration.state_store[5]: store=0x40420D, end=0x404214, level=-1, width=4
 */
void sub_404140(void* arg0, void* arg1) {
    _Alignas(16) volatile uint32_t var_m24;
    _Alignas(16) volatile uint32_t var_m20;
    uint32_t t18_12;
    uint32_t t18_18;
    uint32_t t18_2;
    uint32_t t18_7;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); goto L_40420A; }
        #endif
        __try {
            var_m24 = 1;
            __try {
                var_m20 = 1;
                t18_2 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_2 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x4041B6 */printf("p4041B6 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
                if (var_m20) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 6) {
                        *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0xC;
                    } else {
                        t18_7 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_7 + 1;
                    }
                }
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x4041D1 */printf("p4041D1 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0xC) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0x12;
                    sub_403CB0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_40420A;
                    #endif
                }
                t18_12 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_12 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 6), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 6) {
        t18_18 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_18 + 1;
    }
L_40420A:
    ;
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404230 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404230, 0x40434E)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x408360, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404246, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404319, handler=0x40432E
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4042FB
 * registration.scope[2]: except, enclosing=1, filter=0x4042C3, handler=0x4042D4
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x4042A1
 * registration.state_store[0]: store=0x404256, end=0x40425D, level=0, width=4
 * registration.state_store[1]: store=0x40425D, end=0x404264, level=1, width=4
 * registration.state_store[2]: store=0x40426B, end=0x404272, level=2, width=4
 * registration.state_store[3]: store=0x404272, end=0x404279, level=3, width=4
 * registration.state_store[4]: store=0x404285, end=0x40428C, level=2, width=4
 * registration.state_store[5]: store=0x404298, end=0x40429F, level=1, width=4
 * registration.state_store[6]: store=0x4042DC, end=0x4042E3, level=1, width=4
 * registration.state_store[7]: store=0x4042E6, end=0x4042ED, level=0, width=4
 * registration.state_store[8]: store=0x404336, end=0x40433D, level=-1, width=4
 */
void sub_404230(void* arg0, void* arg1) {
    _Alignas(16) volatile uint32_t var_m24;
    _Alignas(16) volatile uint32_t var_m20;
    uint32_t t18_14;
    uint32_t t18_2;
    uint32_t t18_20;
    uint32_t t18_25;
    uint32_t t18_6;
    uint32_t t18_7;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); goto L_404333; }
        #endif
        __try {
            var_m24 = 1;
            __try {
                __try {
                    var_m20 = 1;
                    t18_2 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_2 + 1;
                    var_m20 = 0;
                } __finally {
                    /* finally handler @ 0x4042A1 */printf("p4042A1 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
                    if (var_m20) {
                        t18_6 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        if (t18_6 == 7) {
                            *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0xE;
                            t18_7 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_7 + 1;
                        } else {
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_6 + 10;
                        }
                    }
                }
            } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 7), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 7) {
                t18_14 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_14 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x4042FB */printf("p4042FB st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0x23;
                    #if defined(__clang__) && defined(_MSC_VER)
                    printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404333;
                    #endif
                }
                t18_20 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_20 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 7), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) ? (sub_403CB0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t18_25 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_25 + 1;
    }
L_404333:
    ;
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404350 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404350, 0x40446F)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x408390, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404366, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x40443E, handler=0x40444F
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40441B
 * registration.scope[2]: except, enclosing=1, filter=0x4043E3, handler=0x4043F4
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x4043C1
 * registration.state_store[0]: store=0x404376, end=0x40437D, level=0, width=4
 * registration.state_store[1]: store=0x40437D, end=0x404384, level=1, width=4
 * registration.state_store[2]: store=0x40438B, end=0x404392, level=2, width=4
 * registration.state_store[3]: store=0x404392, end=0x404399, level=3, width=4
 * registration.state_store[4]: store=0x4043A5, end=0x4043AC, level=2, width=4
 * registration.state_store[5]: store=0x4043B8, end=0x4043BF, level=1, width=4
 * registration.state_store[6]: store=0x4043FC, end=0x404403, level=1, width=4
 * registration.state_store[7]: store=0x404406, end=0x40440D, level=0, width=4
 * registration.state_store[8]: store=0x404457, end=0x40445E, level=-1, width=4
 */
void sub_404350(void* arg0, void* arg1) {
    _Alignas(16) volatile uint32_t var_m24;
    _Alignas(16) volatile uint32_t var_m20;
    uint32_t t18_14;
    uint32_t t18_2;
    uint32_t t18_20;
    uint32_t t18_26;
    uint32_t t18_6;
    uint32_t t18_7;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); goto L_404454; }
        #endif
        __try {
            var_m24 = 1;
            __try {
                __try {
                    var_m20 = 1;
                    t18_2 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_2 + 1;
                    var_m20 = 0;
                } __finally {
                    /* finally handler @ 0x4043C1 */printf("p4043C1 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
                    if (var_m20) {
                        t18_6 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        if (t18_6 == 8) {
                            *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0x10;
                            t18_7 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_7 + 1;
                        } else {
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_6 + 10;
                        }
                    }
                }
            } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 8), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 8) {
                t18_14 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_14 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x40441B */printf("p40441B st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x20) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0x28;
                    sub_403CB0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404454;
                    #endif
                }
                t18_20 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_20 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 8), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 0x20) {
        t18_26 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_26 + 1;
    }
L_404454:
    ;
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404470 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404470, 0x40458D)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x4083C0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404486, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x40455C, handler=0x40456D
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40453E
 * registration.scope[2]: except, enclosing=1, filter=0x404503, handler=0x404517
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x4044E1
 * registration.state_store[0]: store=0x404496, end=0x40449D, level=0, width=4
 * registration.state_store[1]: store=0x40449D, end=0x4044A4, level=1, width=4
 * registration.state_store[2]: store=0x4044AB, end=0x4044B2, level=2, width=4
 * registration.state_store[3]: store=0x4044B2, end=0x4044B9, level=3, width=4
 * registration.state_store[4]: store=0x4044C5, end=0x4044CC, level=2, width=4
 * registration.state_store[5]: store=0x4044D8, end=0x4044DF, level=1, width=4
 * registration.state_store[6]: store=0x40451F, end=0x404526, level=1, width=4
 * registration.state_store[7]: store=0x404529, end=0x404530, level=0, width=4
 * registration.state_store[8]: store=0x404575, end=0x40457C, level=-1, width=4
 */
void sub_404470(void* arg0, void* arg1) {
    _Alignas(16) volatile uint32_t var_m24;
    _Alignas(16) volatile uint32_t var_m20;
    uint32_t t18_13;
    uint32_t t18_19;
    uint32_t t18_2;
    uint32_t t18_25;
    uint32_t t18_6;
    uint32_t t18_7;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); goto L_404572; }
        #endif
        __try {
            var_m24 = 1;
            __try {
                __try {
                    var_m20 = 1;
                    t18_2 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_2 + 1;
                    var_m20 = 0;
                } __finally {
                    /* finally handler @ 0x4044E1 */printf("p4044E1 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
                    if (var_m20) {
                        t18_6 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        if (t18_6 == 9) {
                            *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0x12;
                            t18_7 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_7 + 1;
                        } else {
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_6 + 10;
                        }
                    }
                }
            } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 9), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 9) ? (sub_403CB0()) : (EXCEPTION_CONTINUE_SEARCH)) {
                t18_13 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_13 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x40453E */printf("p40453E st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x24) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0x2D;
                    #if defined(__clang__) && defined(_MSC_VER)
                    printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404572;
                    #endif
                }
                t18_19 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_19 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 9), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 0x24) {
        t18_25 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_25 + 1;
    }
L_404572:
    ;
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404590 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404590, 0x4046AF)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x4083F0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4045A6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x40467E, handler=0x40468F
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404660
 * registration.scope[2]: except, enclosing=1, filter=0x404628, handler=0x404639
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x404601
 * registration.state_store[0]: store=0x4045B6, end=0x4045BD, level=0, width=4
 * registration.state_store[1]: store=0x4045BD, end=0x4045C4, level=1, width=4
 * registration.state_store[2]: store=0x4045CB, end=0x4045D2, level=2, width=4
 * registration.state_store[3]: store=0x4045D2, end=0x4045D9, level=3, width=4
 * registration.state_store[4]: store=0x4045E5, end=0x4045EC, level=2, width=4
 * registration.state_store[5]: store=0x4045F8, end=0x4045FF, level=1, width=4
 * registration.state_store[6]: store=0x404641, end=0x404648, level=1, width=4
 * registration.state_store[7]: store=0x40464B, end=0x404652, level=0, width=4
 * registration.state_store[8]: store=0x404697, end=0x40469E, level=-1, width=4
 */
void sub_404590(void* arg0, void* arg1) {
    _Alignas(16) volatile uint32_t var_m24;
    _Alignas(16) volatile uint32_t var_m20;
    uint32_t t18_14;
    uint32_t t18_2;
    uint32_t t18_20;
    uint32_t t18_26;
    uint32_t t18_6;
    uint32_t t18_7;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); goto L_404694; }
        #endif
        __try {
            var_m24 = 1;
            __try {
                __try {
                    var_m20 = 1;
                    t18_2 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_2 + 1;
                    var_m20 = 0;
                } __finally {
                    /* finally handler @ 0x404601 */printf("p404601 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
                    if (var_m20) {
                        t18_6 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        if (t18_6 == 10) {
                            *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0x14;
                            sub_403CB0();
                            t18_7 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_7 + 1;
                        } else {
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_6 + 10;
                        }
                    }
                }
            } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 10), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 10) {
                t18_14 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_14 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x404660 */printf("p404660 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x28) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0x32;
                    #if defined(__clang__) && defined(_MSC_VER)
                    printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404694;
                    #endif
                }
                t18_20 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_20 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 10), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 0x28) {
        t18_26 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_26 + 1;
    }
L_404694:
    ;
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4046B0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4046B0, 0x404B38)
 * highir.structured_regions=10, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x408420, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4046C6, remove=0x0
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
    sub_403C90((int32_t)(uintptr_t)("    test69..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403CD0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403C90((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 2) {
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403C90((int32_t)(uintptr_t)("    test70..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403D80((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403C90((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 2) {
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403C90((int32_t)(uintptr_t)("    test71..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403E30((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403C90((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 9) {
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403C90((int32_t)(uintptr_t)("    test72..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403F40((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403C90((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0xC) {
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403C90((int32_t)(uintptr_t)("    test73..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404050((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403C90((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0xF) {
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403C90((int32_t)(uintptr_t)("    test74..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404140((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403C90((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x12) {
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403C90((int32_t)(uintptr_t)("    test75..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404230((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403C90((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x23) {
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403C90((int32_t)(uintptr_t)("    test76..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404350((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403C90((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x28) {
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403C90((int32_t)(uintptr_t)("    test77..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404470((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403C90((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x2D) {
        sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403C90((int32_t)(uintptr_t)("    test78..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404590((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403C90((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x32) {
        return sub_403C90((int32_t)(uintptr_t)("failed, count = %d\n"));
    }
    return sub_403C90((int32_t)(uintptr_t)("succeeded\n"));
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404B40 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404B40, 0x404DC1)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x408640, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404B56, remove=0x0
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

    sub_403C90((int32_t)(uintptr_t)("    test79..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404DD0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (sub_403C90((int32_t)(uintptr_t)("filter 2...")), EXCEPTION_EXECUTE_HANDLER) {
        v7 = stack_storage.var_m20 + 1;
        stack_storage.var_m20 = v7;
        v8 = v7;
        goto L_404BBF;
    }
    v8 = (int32_t)stack_storage.var_m20;
L_404BBF:
    ;
    sub_403C90((v8 != 3 ? (int32_t)"failed\n" : (int32_t)"passed\n"));
    sub_403C90((int32_t)(uintptr_t)("    test80..."));
    v14 = sub_404E80();
    sub_403C90((v14 == 0 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403C90((int32_t)(uintptr_t)("    test81..."));
    stack_storage.var_m20 = 0;
    sub_404F50((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403C90(((int32_t)stack_storage.var_m20 == 1 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403C90((int32_t)(uintptr_t)("    test82..."));
    stack_storage.var_m20 = 1;
    sub_405640((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403C90(((int32_t)stack_storage.var_m20 == 0 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403C90((int32_t)(uintptr_t)("    test83..."));
    v31 = sub_404FD0();
    sub_403C90((v31 == 0 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403C90((int32_t)(uintptr_t)("    test84..."));
    stack_storage.var_m20 = 0;
    sub_4050B0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403C90(((int32_t)stack_storage.var_m20 == 2 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403C90((int32_t)(uintptr_t)("    test85..."));
    stack_storage.var_m20 = 0;
    sub_405170((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403C90(((int32_t)stack_storage.var_m20 == 7 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403C90((int32_t)(uintptr_t)("    test86..."));
    stack_storage.var_m20 = 0;
    sub_4052E0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 4) {
        sub_403C90((int32_t)(uintptr_t)("passed\n"));
    } else {
        sub_403C90((int32_t)(uintptr_t)("failed %d\n"));
    }
    sub_403C90((int32_t)(uintptr_t)("    test87..."));
    sub_403C90((int32_t)(uintptr_t)("skipped\n"));
    sub_403C90((int32_t)(uintptr_t)("    test88..."));
    stack_storage.var_m20 = 0;
    sub_4053F0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 6) {
        sub_403C90((int32_t)(uintptr_t)("passed\n"));
    } else {
        sub_403C90((int32_t)(uintptr_t)("failed %d\n"));
    }
    sub_403C90((int32_t)(uintptr_t)("    test89..."));
    sub_403C90((int32_t)(uintptr_t)("skipped\n"));
    sub_403C90((int32_t)(uintptr_t)("    test90..."));
    stack_storage.var_m20 = 0;
    sub_405750((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20) {
        return sub_403C90((int32_t)(uintptr_t)("failed %d\n"));
    }
    return sub_403C90((int32_t)(uintptr_t)("passed\n"));
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404DD0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404DD0, 0x404E7D)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x408498, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404DE6, remove=0x0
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
                sub_403C90((int32_t)(uintptr_t)("finally 1..."));
                t17_4 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_4 + 1;
            }
        } __finally {
            /* finally handler @ 0x404E3D */
            sub_403C90((int32_t)(uintptr_t)("finally 2..."));
        }
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), sub_403C90((int32_t)(uintptr_t)("filter 1...")), EXCEPTION_CONTINUE_SEARCH) {
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404E80 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404E80, 0x404F44)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x4084C0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404E96, remove=0x0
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

    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[940]) = 1;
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
                        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[940]) = 0;
                    }
                    v2 = 0;
                    continue;
                }
                __leave;
            }
L_404EFB:
            ;
            t19_4 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[940]);
            v2 = t19_4;
        }
    } __finally {
        /* finally handler @ 0x404F39 */
        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[940]) = 10;
    }
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404F50 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404F50, 0x404FC8)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x4084D8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404F66, remove=0x0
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
 * registration.handler=0x4062FC, scope_table=0x4084F0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404FE6, remove=0x0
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

    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[940]) = 1;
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
                                *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[940]) = 0;
                            }
                        }
                    } else {
                        __leave;
                    }
L_405050:
                    ;
                    t19_4 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[940]);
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
        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[940]) = 10;
    }
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4050B0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4050B0, 0x405162)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x408518, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4050C6, remove=0x0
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
 * registration.handler=0x4062FC, scope_table=0x408540, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405186, remove=0x0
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
    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[940]) = 1;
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
                                    if (*(int32_t *)(uintptr_t)(&g_409000_bytes.b[940]) == 1) {
                                        goto L_405233;
                                    }
                                } __finally {
                                    /* finally handler @ 0x40525A */
                                    t18_13 = var_m20;
                                    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[940]) = 0;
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
                            t18_11 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[940]);
                            v1 = t18_11;
                            v2 = v3;
                            continue;
                        }
                        v4 = v2;
                        __leave;
                    }
L_405233:
                    ;
                    t18_10 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[940]);
                    v1 = t18_10;
                    v2 = v3;
                }
            } __finally {
                /* finally handler @ 0x405298 */
                t18_21 = var_m20;
                *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[940]) = 10;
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
 * registration.handler=0x4062FC, scope_table=0x408588, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4052F6, remove=0x0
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
 * registration.handler=0x4062FC, scope_table=0x4085E0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405406, remove=0x0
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
 * registration.handler=0x406475, scope_table=0x408678, frame_offset=-12, try_level_offset=-4, entry_level=-1, install=0x405591, remove=0x0
 * registration.state_store[0]: store=0x4055A5, end=0x4055AC, level=0, width=4
 * registration.state_store[1]: store=0x4055DE, end=0x4055E5, level=-1, width=4
 * registration.state_store[2]: store=0x405605, end=0x405609, level=1, width=1
 * cxx.format=fh3, states=2, try_blocks=0, ip_states=0
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x406460
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x406468
 */
int32_t sub_405580(void);

/* neverd.entry: 0x405620 */
_Noreturn void sub_405620(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405640 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405640, 0x405761)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4062FC, scope_table=0x408650, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405656, remove=0x0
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
 * code=[0x405849, 0x4059CB)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x405FB5, scope_table=0x4086D0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x405850, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x405970, handler=0x405984
 * registration.state_store[0]: store=0x4058A5, end=0x4058AC, level=-2, width=4
 * registration.state_store[1]: store=0x405965, end=0x40596C, level=-2, width=4
 * registration.state_store[2]: store=0x40599B, end=0x4059A2, level=-2, width=4
 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) int32_t sub_405849(void);
static int32_t __fastcall neverd_startup_sub_405849(uint32_t neverd_startup_reg) __asm__("neverd_startup_sub_405849");
static __attribute__((used, noinline)) int32_t __fastcall neverd_startup_sub_405849(uint32_t neverd_startup_reg);

/* neverd.entry: 0x4059CB */
int32_t sub_4059CB(void);

/* neverd.entry: 0x4059D5 */
void sub_4059D5(int32_t arg0);

/* neverd.entry: 0x4059E3 */
int32_t sub_4059E3(void* arg0, int32_t arg1);

/* neverd.entry: 0x405A27 */
int32_t sub_405A27(void);

/* neverd.entry: 0x405A59 */
int8_t sub_405A59(int32_t arg0);

/* neverd.entry: 0x405A92 */
int8_t sub_405A92(int32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405B19 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405B19, 0x405BAD)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x405FB5, scope_table=0x4086F0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x405B20, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x405B7E, handler=0x405B91
 * registration.state_store[0]: store=0x405B73, end=0x405B7A, level=-2, width=4
 * registration.state_store[1]: store=0x405B94, end=0x405B9B, level=-2, width=4
 */
int8_t sub_405B19(int32_t arg0);

/* neverd.entry: 0x405BAD */
int32_t sub_405BAD(int32_t arg0);

/* neverd.entry: 0x405BCA */
int8_t sub_405BCA(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x405BF2 */
int32_t sub_405BF2(int32_t arg0);

/* neverd.entry: 0x405C1F */
int32_t sub_405C1F(int32_t arg0);

/* neverd.entry: 0x405C34 */
int32_t sub_405C34(void);

/* neverd.entry: 0x405C81 */
void sub_405C81(void);

/* neverd.entry: 0x405CCC */
int32_t sub_405CCC(void);

/* neverd.entry: 0x405CCF */
int32_t sub_405CCF(void);

/* neverd.entry: 0x405CD3 */
int32_t sub_405CD3(void);

/* neverd.entry: 0x405CD9 */
void sub_405CD9(void);

/* neverd.entry: 0x405CE5 */
int8_t sub_405CE5(void);

/* neverd.entry: 0x405CE8 */
int32_t sub_405CE8(void);

/* neverd.entry: 0x405D09 */
void sub_405D09(void);

/* neverd.entry: 0x405D0C */
int32_t sub_405D0C(void);

/* neverd.entry: 0x405D12 */
int32_t sub_405D12(void);

/* neverd.entry: 0x405D2F */
int32_t sub_405D2F(void);

/* neverd.entry: 0x405D3B */
int32_t sub_405D3B(void);

/* neverd.entry: 0x405D41 */
int32_t sub_405D41(void);

/* neverd.entry: 0x405D47 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) int32_t sub_405D47(int32_t arg0);

/* neverd.entry: 0x405E62 */
int32_t sub_405E62(void);

/* neverd.entry: 0x405E67 */
int32_t sub_405E67(void);

/* neverd.entry: 0x405EAA */
int32_t sub_405EAA(void);

/* neverd.entry: 0x405EB6 */
int32_t sub_405EB6(void* arg0);

/* neverd.entry: 0x405F0C */
void sub_405F0C(void);

/* neverd.entry: 0x405F14 */
void sub_405F14(void);

/* neverd.entry: 0x405F40 */
void sub_405F40(void);

/* neverd.entry: 0x405F50 */
void sub_405F50(int32_t arg0, int32_t arg1);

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

/* neverd.entry: 0x4061BA */
int32_t sub_4061BA(void);

/* neverd.entry: 0x4061C6 */
void sub_4061C6(int32_t arg0);

/* neverd.entry: 0x4061D4 */
int32_t sub_4061D4(int32_t arg0);

/* neverd.entry: 0x4061FC */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_4061FC(const uint32_t *saved);
__attribute__((naked)) int32_t sub_4061FC(void);

/* neverd.entry: 0x4062F6 */
_Noreturn void sub_4062F6(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4062FC */
int32_t sub_4062FC(void);

/* neverd.entry: 0x406302 */
int32_t sub_406302(void);

/* neverd.entry: 0x406308 */
int32_t sub_406308(void) {
    return (int32_t)_seh_longjmp_unwind();
}

/* neverd.entry: 0x40630E */
/* sub_40630E jumps to the import _setjmp3 through _imp___setjmp3,
   which receives every argument passed here, the variadic ones too.
   C cannot pass those on: the stub is the import, and a call to it
   is a call to _setjmp3. */

/* neverd.entry: 0x406314 */
_Noreturn void sub_406314(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x40631A */
int32_t sub_40631A(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

/* neverd.entry: 0x406320 */
int32_t sub_406320(void);

/* neverd.entry: 0x406326 */
int32_t sub_406326(void);

/* neverd.entry: 0x40632C */
int32_t sub_40632C(void);

/* neverd.entry: 0x406332 */
int32_t sub_406332(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x406338 */
int32_t sub_406338(void);

/* neverd.entry: 0x40633E */
int32_t sub_40633E(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x406344 */
neverd_xmm_libm_sse2_exp_precise __attribute__((vectorcall)) sub_406344(neverd_xmm_libm_sse2_exp_precise value);

/* neverd.entry: 0x40634A */
neverd_xmm_libm_sse2_log_precise __attribute__((vectorcall)) sub_40634A(neverd_xmm_libm_sse2_log_precise value);

/* neverd.entry: 0x406350 */
int32_t sub_406350(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x406356 */
void sub_406356(int32_t arg0);

/* neverd.entry: 0x40635C */
void sub_40635C(int32_t arg0);

/* neverd.entry: 0x406362 */
int32_t sub_406362(int32_t arg0);

/* neverd.entry: 0x406368 */
int32_t sub_406368(void);

/* neverd.entry: 0x40636E */
int32_t sub_40636E(void);

/* neverd.entry: 0x406374 */
void sub_406374(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x40637A */
int32_t sub_40637A(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x406380 */
_Noreturn void sub_406380(int32_t arg0);

/* neverd.entry: 0x406386 */
_Noreturn void sub_406386(int32_t arg0);

/* neverd.entry: 0x40638C */
int32_t sub_40638C(int32_t arg0);

/* neverd.entry: 0x406392 */
int32_t sub_406392(void);

/* neverd.entry: 0x406398 */
int32_t sub_406398(void);

/* neverd.entry: 0x40639E */
void sub_40639E(void);

/* neverd.entry: 0x4063A4 */
void sub_4063A4(void);

/* neverd.entry: 0x4063AA */
void sub_4063AA(int32_t arg0);

/* neverd.entry: 0x4063B0 */
int32_t sub_4063B0(int32_t arg0);

/* neverd.entry: 0x4063B6 */
int32_t sub_4063B6(int32_t arg0);

/* neverd.entry: 0x4063BC */
int32_t sub_4063BC(void);

/* neverd.entry: 0x4063C2 */
int32_t sub_4063C2(int32_t arg0);

/* neverd.entry: 0x4063C8 */
int32_t sub_4063C8(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4063CE */
int32_t sub_4063CE(int32_t arg0);

/* neverd.entry: 0x4063D4 */
_Noreturn void sub_4063D4(void);

/* neverd.entry: 0x4063DA */
void sub_4063DA(int32_t arg0);

/* neverd.entry: 0x4063E0 */
int32_t sub_4063E0(int32_t arg0, int32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406460 */
void sub_406460(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406468 */
void sub_406468(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406475 */
int32_t sub_406475(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

int _fltused;
void mainCRTStartup(void) { g_407000_bytes.w[51]=(uintptr_t)&_controlfp_s; unsigned val=sub_4014B0();fflush(0);ExitProcess(val); }
