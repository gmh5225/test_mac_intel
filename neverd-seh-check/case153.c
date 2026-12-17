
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
void sub_401490(void*);
int32_t sub_401530(void);
int32_t sub_403DA0(int32_t);
int32_t sub_403DC0(void);
void sub_403DE0(void*, void*);
void sub_403EA0(void*, void*);
void sub_403F60(void*, void*);
void sub_404080(void*, void*);
void sub_4041A0(void*, void*);
void sub_4042A0(void*, void*);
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
_Noreturn void sub_4058A0(void);
int32_t sub_4058C0(void*);
int32_t sub_4059E0(void*);
void sub_4059F1(int32_t);
int32_t sub_4059FF(int32_t, void*, int32_t, int32_t, int32_t);
int32_t sub_405A2E(void*, int32_t);
int32_t sub_405A51(void);
int32_t sub_405AFC(void);
int32_t sub_405B04(void);
int32_t sub_405B16(void);
int32_t sub_405CA2(int32_t);
int32_t sub_405CCA(void);
void sub_405DC4(int32_t);
int32_t sub_405DD2(void*, int32_t);
int32_t sub_405E16(void);
int8_t sub_405E48(int32_t);
int8_t sub_405E81(int32_t);
int8_t sub_405F08(int32_t);
int32_t sub_405F9C(int32_t);
int8_t sub_405FB9(int32_t, int32_t);
int32_t sub_405FE1(int32_t);
int32_t sub_40600E(int32_t);
int32_t sub_406023(void);
void sub_406070(void);
int32_t sub_4060BB(void);
int32_t sub_4060BE(void);
int32_t sub_4060C2(void);
void sub_4060C8(void);
int8_t sub_4060D4(void);
int32_t sub_4060D7(void);
void sub_4060F8(void);
int32_t sub_4060FB(void);
int32_t sub_406101(void);
int32_t sub_40611E(void);
int32_t sub_40612A(void);
int32_t sub_406130(void);
int32_t sub_406136(int32_t);
int32_t sub_406251(void);
int32_t sub_406256(void);
int32_t sub_406299(void);
int32_t sub_4062A5(void*);
void sub_4062FB(void);
void sub_406303(void);
void sub_40632F(void);
void sub_4063A5(int32_t);
int32_t sub_4063AA(void);
int32_t sub_40657B(void);
int32_t sub_406593(void);
int32_t sub_4065AB(void);
int32_t sub_40666B(int32_t, int32_t);
void sub_4066F0(void);
void sub_4066F8(void);
int32_t sub_406705(int32_t, void*, int32_t, int32_t);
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
extern void _longjmpex(int32_t *, int32_t);
extern int32_t _register_onexit_function(struct _onexit_table_t *, int32_t (*)(void));
extern void _register_thread_local_exe_atexit_callback(_tls_callback_type);
extern int32_t _seh_filter_exe(unsigned long, struct _EXCEPTION_POINTERS *);
extern int _seh_longjmp_unwind4();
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
union g_4059BC_bytes_words { uintptr_t w[29]; unsigned char b[116]; };
extern union g_4059BC_bytes_words g_4059BC_bytes;
union g_407000_bytes_words { uintptr_t w[2006]; unsigned char b[8024]; };
extern union g_407000_bytes_words g_407000_bytes;
union g_409000_bytes_words { uintptr_t w[244]; unsigned char b[976]; };
extern union g_409000_bytes_words g_409000_bytes;
/* neverd.image: 0x4059BC .. 0x405A2E */
union g_4059BC_bytes_words g_4059BC_bytes = { .w = {
  0x40591Eu, 0x405931u, 0x40593Au, 0x40594Du, 0x405960u, 0x405973u, 0xCCCCCCCCu, 0xCCCCCCCCu,
  0xCCCCCCCCu, 0xFFFE0BE8u, 0x244C8BFFu, 0x9050A104u, 0x1890040u, 0x40D3BC3u, 0x75004090u, 0xCBE9C301u,
  0x55000002u, 0x8B56EC8Bu, 0x36FF0875u, 0xC5EE8u, 0x1475FF00u, 0x75FF0689u, 0xC75FF10u, 0x59F16856u,
  0x4680040u, 0xE8004090u, 0xB89u, 0x5E1CC483u, 0xC35Du
} };
/* neverd.image: 0x407000 .. 0x408F56 */
union g_407000_bytes_words g_407000_bytes = { .w = {
  0x8A5Cu, 0x8F2Eu, 0x8F18u, 0x8EFEu, 0x8EE8u, 0x8ED2u, 0x8EB8u, 0x8E9Cu,
  0x8E88u, 0x8E74u, 0x8E56u, 0x8E3Au, 0x8F42u, 0, 0x8AD6u, 0x8A7Cu,
  0x8AECu, 0x8B02u, 0x8B1Cu, 0x8B32u, 0x8AC0u, 0x8AB4u, 0x8A9Cu, 0x8B50u,
  0x8A8Au, 0, 0x8D1Cu, 0x8D8Eu, 0, 0x8D06u, 0, 0x8BA8u,
  0x8BFEu, 0x8BC2u, 0, 0x8CD8u, 0x8C2Cu, 0x8D3Cu, 0x8D58u, 0x8CCEu,
  0x8D74u, 0x8D82u, 0x8CC4u, 0x8C12u, 0x8C70u, 0x8C4Eu, 0x8CA8u, 0x8C7Cu,
  0x8BEEu, 0x8BDCu, 0x8C92u, 0x8B98u, 0x8C8Au, 0x8CB6u, 0, 0x8C9Au,
  0x8B7Eu, 0x8B6Cu, 0x8D2Cu, 0, 0x4060F8u, 0, 0x405B04u, 0,
  0, 0x405A51u, 0x405AFCu, 0, 0, 0, 0, 0,
  0x72617453u, 0x666F2074u, 0x63786520u, 0x69747065u, 0x74206E6Fu, 0xA747365u, 0, 0x20202020u,
  0x74736574u, 0x2E2E2E31u, 0, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u,
  0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E2E32u, 0, 0x20202020u,
  0x74736574u, 0x2E2E2E33u, 0, 0x20202020u, 0x74736574u, 0x2E2E2E34u, 0, 0x20202020u,
  0x74736574u, 0x2E2E2E35u, 0, 0x20202020u, 0x74736574u, 0x2E2E2E36u, 0, 0x20202020u,
  0x74736574u, 0x2E2E2E37u, 0, 0x20202020u, 0x74736574u, 0x2E2E2E38u, 0, 0x20202020u,
  0x74736574u, 0x2E2E2E39u, 0, 0x20202020u, 0x74736574u, 0x2E2E3031u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3131u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3231u, 0x2Eu, 0x63637573u,
  0x65646565u, 0x2E2E2E64u, 0, 0x20202020u, 0x74736574u, 0x2E2E3331u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3431u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3531u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3631u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3731u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3831u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3931u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3032u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3132u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3232u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3332u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3432u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3532u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3632u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3732u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3832u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3932u, 0x2Eu, 0x70696B73u,
  0xA646570u, 0, 0x20202020u, 0x74736574u, 0x2E2E3033u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3133u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3233u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3333u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3433u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3533u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3633u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3733u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3833u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3933u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3034u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3134u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3234u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3334u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3434u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3534u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3634u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3734u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3834u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3934u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3035u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3135u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3235u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3335u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3435u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3535u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3635u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3735u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3835u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3935u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3036u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3136u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3236u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3336u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3436u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3536u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3636u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3736u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3836u, 0x2Eu, 0x20646E45u, 0x6520666Fu,
  0x70656378u, 0x6E6F6974u, 0x73657420u, 0xA74u, 0, 0x3FF00000u, 0xD33972Bu, 0x7E444ECDu,
  0x746C6966u, 0x65207265u, 0x7265746Eu, 0x2E2E6465u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3936u,
  0x2Eu, 0x78656E75u, 0x74636570u, 0x65206465u, 0x70656378u, 0x6E6F6974u, 0x2E2E2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3037u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3137u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3237u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3337u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3437u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3537u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3637u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3737u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3837u, 0x2Eu, 0x616E6966u, 0x20796C6Cu, 0x2E2E2E31u, 0, 0x616E6966u,
  0x20796C6Cu, 0x2E2E2E32u, 0, 0x746C6966u, 0x31207265u, 0x2E2E2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3937u, 0x2Eu, 0x746C6966u, 0x32207265u, 0x2E2E2Eu, 0x73736170u, 0xA6465u, 0x6C696166u,
  0xA6465u, 0x20202020u, 0x74736574u, 0x2E2E3038u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3138u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3238u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3338u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3438u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3538u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3638u, 0x2Eu, 0x6C696166u, 0x25206465u, 0xA64u,
  0x20202020u, 0x74736574u, 0x2E2E3738u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3838u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3938u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3039u, 0x2Eu,
  0x656D6F73u, 0x6E696874u, 0x61662067u, 0x64656C69u, 0xA21u, 0x20776F68u, 0x20646964u, 0x20756F79u,
  0x20746567u, 0x65726568u, 0xA3Fu, 0x74616877u, 0xA3F213Fu, 0, 0x20746F6Eu, 0x72726F63u,
  0xA746365u, 0, 0x6F727265u, 0xA2172u, (uintptr_t)&g_407000_bytes.b[2368], 0x405A2Eu, (uintptr_t)&g_409000_bytes.b[88], (uintptr_t)&g_409000_bytes.b[168],
  0, 0xE6A2EED5u, 0, 0xDu, 0x2B4u, 0x7A04u, 0x6604u, 0,
  0xE6A2EED5u, 0, 0x10u, 0x24u, 0x7CB8u, 0x68B8u, 0xBCu, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, (uintptr_t)&g_409000_bytes.b[4], (uintptr_t)&g_407000_bytes.b[2440], 0x2u,
  (uintptr_t)&g_407000_bytes.b[240], 0, 0, 0, 0x100u, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, (uintptr_t)&g_407000_bytes.b[2448], 0,
  0, 0, 0, 0, (uintptr_t)&g_409000_bytes.b[940], 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, (uintptr_t)&g_409000_bytes.b[52], (uintptr_t)&g_407000_bytes.b[2388], 0, 0, 0x1u,
  (uintptr_t)&g_407000_bytes.b[2404], (uintptr_t)&g_407000_bytes.b[2412], 0, (uintptr_t)&g_409000_bytes.b[52], 0, 0, 0xFFFFFFFFu, 0,
  0x40u, (uintptr_t)&g_407000_bytes.b[2388], 0x59FFu, 0x6705u, 0x18u, 0x80028002u, 0x79A8u, 0x4Cu,
  0x79F4u, 0x10u, 0x2411u, 0x2415u, 0x243Au, 0x2440u, 0x5163u, 0x5178u,
  0x5306u, 0x5309u, 0x54A4u, 0x54A7u, 0x54E2u, 0x54E5u, 0x557Bu, 0x557Eu,
  0x56BCu, 0x56BFu, 0x56FDu, 0x5721u, 0x5726u, 0x1000u, 0x49F1u, 0x66F0u,
  0x3Cu, 0, 0x1000u, 0x56F0u, 0x7865742Eu, 0x6E6D2474u, 0, 0x66F0u,
  0x3Cu, 0x7865742Eu, 0x782474u, 0x7000u, 0xF0u, 0x6164692Eu, 0x35246174u, 0,
  0x70F0u, 0x4u, 0x6330302Eu, 0x6766u, 0x70F4u, 0x4u, 0x5452432Eu, 0x41435824u,
  0, 0x70F8u, 0x4u, 0x5452432Eu, 0x41435824u, 0x41u, 0x70FCu, 0x4u,
  0x5452432Eu, 0x5A435824u, 0, 0x7100u, 0x4u, 0x5452432Eu, 0x41495824u, 0,
  0x7104u, 0x4u, 0x5452432Eu, 0x41495824u, 0x41u, 0x7108u, 0x4u, 0x5452432Eu,
  0x41495824u, 0x43u, 0x710Cu, 0x4u, 0x5452432Eu, 0x5A495824u, 0, 0x7110u,
  0x4u, 0x5452432Eu, 0x41505824u, 0, 0x7114u, 0x4u, 0x5452432Eu, 0x5A505824u,
  0, 0x7118u, 0x4u, 0x5452432Eu, 0x41545824u, 0, 0x711Cu, 0x4u,
  0x5452432Eu, 0x5A545824u, 0, 0x7120u, 0x820u, 0x6164722Eu, 0x6174u, 0x7940u,
  0x48u, 0x6164722Eu, 0x72246174u, 0, 0x7988u, 0x8u, 0x6164722Eu, 0x73246174u,
  0x74616478u, 0x61u, 0x7990u, 0x74u, 0x6164722Eu, 0x76246174u, 0x6D746C6Fu, 0x64u,
  0x7A04u, 0x2D8u, 0x6164722Eu, 0x7A246174u, 0x62647A7Au, 0x67u, 0x7CDCu, 0x4u,
  0x6374722Eu, 0x41414924u, 0, 0x7CE0u, 0x4u, 0x6374722Eu, 0x5A5A4924u, 0,
  0x7CE4u, 0x4u, 0x6374722Eu, 0x41415424u, 0, 0x7CE8u, 0x8u, 0x6374722Eu,
  0x5A5A5424u, 0, 0x7CF0u, 0xBDCu, 0x6164782Eu, 0x78246174u, 0, 0x88CCu,
  0x8Cu, 0x6164692Eu, 0x32246174u, 0, 0x8958u, 0x14u, 0x6164692Eu, 0x33246174u,
  0, 0x896Cu, 0xF0u, 0x6164692Eu, 0x34246174u, 0, 0x8A5Cu, 0x4FAu,
  0x6164692Eu, 0x36246174u, 0, 0x9000u, 0x28u, 0x7461642Eu, 0x61u, 0x9028u,
  0xCu, 0x7461642Eu, 0x722461u, 0x9034u, 0x1Cu, 0x7461642Eu, 0x73722461u, 0,
  0x9050u, 0x380u, 0x7373622Eu, 0, 0xA000u, 0x60u, 0x7273722Eu, 0x31302463u,
  0, 0xA060u, 0x180u, 0x7273722Eu, 0x32302463u, 0, 0x20u, 0xE8547316u,
  0x618ED9ACu, 0xE9C167ABu, 0x38581DBCu, 0x946EEBFCu, 0x6196CA9Du, 0x703B7555u, 0xE6A2EED5u, 0,
  0, 0, 0, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0,
  0xFFFFFFFEu, 0, 0x40112Eu, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0,
  0xFFFFFFFEu, 0, 0x4011B3u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0,
  0xFFFFFFFEu, 0, 0x401244u, 0, 0, 0x40123Eu, 0xFFFFFFFEu, 0,
  0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0, 0x40131Eu, 0, 0x4012E1u, 0x4012F1u,
  0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0x401383u, 0x401392u, 0,
  0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0, 0x401511u, 0,
  0, 0x4014E4u, 0x6Cu, 0, 0xFFFFFF84u, 0, 0xFFFFFFFEu, 0,
  0x4015E3u, 0xFFFFFFFEu, 0x401625u, 0x401629u, 0xFFFFFFFEu, 0x40169Du, 0x4016A1u, 0xFFFFFFFEu,
  0x401715u, 0x401719u, 0xFFFFFFFEu, 0x40177Bu, 0x40177Fu, 0xFFFFFFFEu, 0x40181Au, 0x40181Eu,
  0x5u, 0, 0x40180Cu, 0xFFFFFFFEu, 0x4018BBu, 0x4018BFu, 0x7u, 0,
  0x4018ADu, 0xFFFFFFFEu, 0x401939u, 0x40194Fu, 0xFFFFFFFEu, 0x4019C2u, 0x4019D8u, 0xFFFFFFFEu,
  0x401A45u, 0x401A5Bu, 0xFFFFFFFEu, 0x401AC6u, 0x401ADCu, 0xFFFFFFFEu, 0x401B48u, 0x401B5Eu,
  0xFFFFFFFEu, 0x401B83u, 0x401B95u, 0xFFFFFFFEu, 0x401C30u, 0x401C46u, 0xFFFFFFFEu, 0x401C6Bu,
  0x401C7Du, 0xFFFFFFFEu, 0, 0x401D6Cu, 0x11u, 0x401D37u, 0x401D4Du, 0xFFFFFFFEu,
  0, 0x401DF2u, 0x13u, 0, 0x401DBCu, 0xFFFFFFFEu, 0, 0x401EABu,
  0x15u, 0, 0x401EA3u, 0x16u, 0x401E7Eu, 0x401E84u, 0xFFFFFFFEu, 0,
  0x401F2Fu, 0x18u, 0, 0x401EFBu, 0xFFFFFFFEu, 0, 0x401F9Au, 0xFFFFFFFEu,
  0, 0x402001u, 0xFFFFFFFEu, 0, 0x403CA7u, 0xFFFFFFFEu, 0, 0x40213Au,
  0xFFFFFFFEu, 0x402192u, 0x402198u, 0x1Eu, 0, 0x403CFCu, 0xFFFFFFFEu, 0x402275u,
  0x40227Bu, 0x20u, 0, 0x402262u, 0x21u, 0, 0x403D0Au, 0x22u,
  0, 0x40225Au, 0xFFFFFFFEu, 0x402317u, 0x40231Du, 0x24u, 0, 0x40230Fu,
  0x25u, 0, 0x4022EFu, 0xFFFFFFFEu, 0x4023ABu, 0x4023B1u, 0x27u, 0,
  0x402399u, 0x28u, 0, 0x403D83u, 0x29u, 0, 0x402391u, 0xFFFFFFFEu,
  0x402457u, 0x40245Du, 0x2Bu, 0x402427u, 0x402437u, 0xFFFFFFFEu, 0x4024D8u, 0x4024EEu,
  0xFFFFFFFEu, 0x40257Bu, 0x402581u, 0xFFFFFFFEu, 0, 0x402621u, 0xFFFFFFFEu, 0x4026CEu,
  0x4026D4u, 0x30u, 0x4026A2u, 0x4026A8u, 0xFFFFFFFEu, 0, 0x40279Fu, 0x32u,
  0, 0x402792u, 0xFFFFFFFEu, 0, 0x40280Cu, 0xFFFFFFFEu, 0, 0x4028ADu,
  0x35u, 0, 0x402885u, 0xFFFFFFFEu, 0, 0x40294Du, 0x37u, 0,
  0x402940u, 0xFFFFFFFEu, 0x4029DDu, 0x4029E3u, 0xFFFFFFFEu, 0, 0x402A83u, 0xFFFFFFFEu,
  0x402B2Au, 0x402B30u, 0x3Bu, 0x402AFEu, 0x402B04u, 0xFFFFFFFEu, 0, 0x402BF9u,
  0x3Du, 0, 0x402BECu, 0xFFFFFFFEu, 0, 0x402C3Fu, 0xFFFFFFFEu, 0,
  0x402CEAu, 0x40u, 0, 0x402CB2u, 0xFFFFFFFEu, 0, 0x402D63u, 0x42u,
  0, 0x402D59u, 0xFFFFFFFEu, 0x402DCBu, 0x402DD1u, 0xFFFFFFFEu, 0, 0x402E4Cu,
  0xFFFFFFFEu, 0x402EE3u, 0x402EE9u, 0x46u, 0x402EC1u, 0x402EC7u, 0xFFFFFFFEu, 0,
  0x402FA6u, 0x48u, 0, 0x402F6Fu, 0xFFFFFFFEu, 0, 0x403003u, 0xFFFFFFFEu,
  0, 0x4030A3u, 0x4Bu, 0, 0x40307Eu, 0xFFFFFFFEu, 0, 0x40313Fu,
  0x4Du, 0, 0x403135u, 0xFFFFFFFEu, 0, 0x4031D8u, 0xFFFFFFFEu, 0,
  0x403270u, 0xFFFFFFFEu, 0, 0x4032EFu, 0xFFFFFFFEu, 0, 0x4033BAu, 0x52u,
  0, 0x40337Bu, 0xFFFFFFFEu, 0, 0x403479u, 0x54u, 0, 0x403461u,
  0xFFFFFFFEu, 0x4034D7u, 0x4034DBu, 0xFFFFFFFEu, 0, 0x403521u, 0xFFFFFFFEu, 0,
  0x403591u, 0xFFFFFFFEu, 0, 0x4035C0u, 0xFFFFFFFEu, 0x403636u, 0x40363Au, 0xFFFFFFFEu,
  0x403667u, 0x40366Eu, 0xFFFFFFFEu, 0x403702u, 0x403708u, 0x5Cu, 0x4036D1u, 0x4036D7u,
  0xFFFFFFFEu, 0x4037FEu, 0x403804u, 0x5Eu, 0x4037D5u, 0x4037DBu, 0xFFFFFFFEu, 0x4038ACu,
  0x4038B2u, 0x60u, 0, 0x403891u, 0xFFFFFFFEu, 0x403953u, 0x403959u, 0x62u,
  0, 0x40393Du, 0xFFFFFFFEu, 0x4039EEu, 0x4039F4u, 0x64u, 0, 0x4039D1u,
  0xFFFFFFFEu, 0x403A9Bu, 0x403AA1u, 0x66u, 0, 0x403A7Eu, 0xFFFFFFFEu, 0x403B4Fu,
  0x403B55u, 0x68u, 0, 0x403B17u, 0x68u, 0, 0x403B40u, 0xFFFFFFFEu,
  0x403C0Cu, 0x403C12u, 0x6Bu, 0, 0x403BD0u, 0x6Bu, 0, 0x403C00u,
  0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0x403E5Fu, 0x403E72u, 0,
  0, 0x403E42u, 0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0x403F1Fu,
  0x403F30u, 0, 0, 0x403F02u, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0,
  0xFFFFFFFEu, 0x404042u, 0x404056u, 0, 0, 0x404025u, 0x1u, 0,
  0x403FE3u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0x404167u,
  0x404178u, 0, 0, 0x404145u, 0x1u, 0, 0x404103u, 0,
  0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0x40425Cu, 0x404271u, 0,
  0, 0x40423Eu, 0x1u, 0, 0x404223u, 0, 0xFFFFFFFEu, 0,
  0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0x404361u, 0x404372u, 0, 0, 0x40433Eu,
  0x1u, 0, 0x404323u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0,
  0xFFFFFFFEu, 0x404496u, 0x4044ABu, 0, 0, 0x404478u, 0x1u, 0x404440u,
  0x404451u, 0x2u, 0, 0x40441Eu, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0,
  0xFFFFFFFEu, 0x4045CBu, 0x4045DCu, 0, 0, 0x4045A8u, 0x1u, 0x404570u,
  0x404581u, 0x2u, 0, 0x40454Eu, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0,
  0xFFFFFFFEu, 0x4046F9u, 0x40470Au, 0, 0, 0x4046DBu, 0x1u, 0x4046A0u,
  0x4046B4u, 0x2u, 0, 0x40467Eu, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0,
  0xFFFFFFFEu, 0x40482Bu, 0x40483Cu, 0, 0, 0x40480Du, 0x1u, 0x4047D5u,
  0x4047E6u, 0x2u, 0, 0x4047AEu, 0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0,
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
  0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0x405991u, 0x405997u, 0,
  0, 0x40590Du, 0xFFFFFFFFu, 0x4066F0u, 0, 0x4066F8u, 0x19930522u, 0x2u,
  (uintptr_t)&g_407000_bytes.b[6184], 0, 0, 0, 0, 0, 0, 0,
  0, 0, (uintptr_t)&g_407000_bytes.b[6252], 0x1u, (uintptr_t)&g_407000_bytes.b[6260], 0x1u, (uintptr_t)&g_409000_bytes.b[40], 0,
  0xFFFFFFFFu, 0, 0x4u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFCCu, 0,
  0xFFFFFFFEu, 0x405C3Du, 0x405C51u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0,
  0xFFFFFFFEu, 0x405F6Du, 0x405F80u, 0x896Cu, 0, 0, 0x8A6Eu, 0x7000u,
  0x89A4u, 0, 0, 0x8B5Au, 0x7038u, 0x8A48u, 0, 0,
  0x8D96u, 0x70DCu, 0x89F8u, 0, 0, 0x8DB6u, 0x708Cu, 0x89E8u,
  0, 0, 0x8DD8u, 0x707Cu, 0x89E0u, 0, 0, 0x8DF8u,
  0x7074u, 0x89D4u, 0, 0, 0x8E1Au, 0x7068u, 0, 0,
  0, 0, 0, 0x8A5Cu, 0x8F2Eu, 0x8F18u, 0x8EFEu, 0x8EE8u,
  0x8ED2u, 0x8EB8u, 0x8E9Cu, 0x8E88u, 0x8E74u, 0x8E56u, 0x8E3Au, 0x8F42u,
  0, 0x8AD6u, 0x8A7Cu, 0x8AECu, 0x8B02u, 0x8B1Cu, 0x8B32u, 0x8AC0u,
  0x8AB4u, 0x8A9Cu, 0x8B50u, 0x8A8Au, 0, 0x8D1Cu, 0x8D8Eu, 0,
  0x8D06u, 0, 0x8BA8u, 0x8BFEu, 0x8BC2u, 0, 0x8CD8u, 0x8C2Cu,
  0x8D3Cu, 0x8D58u, 0x8CCEu, 0x8D74u, 0x8D82u, 0x8CC4u, 0x8C12u, 0x8C70u,
  0x8C4Eu, 0x8CA8u, 0x8C7Cu, 0x8BEEu, 0x8BDCu, 0x8C92u, 0x8B98u, 0x8C8Au,
  0x8CB6u, 0, 0x8C9Au, 0x8B7Eu, 0x8B6Cu, 0x8D2Cu, 0, 0x61520494u,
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
/* neverd.image: 0x409000 .. 0x4093D0 */
union g_409000_bytes_words g_409000_bytes = { .w = {
  0x44BF19B1u, 0xBB40E64Eu, 0x9875u, 0xFFFFFFFFu, 0x1u, 0, 0, 0,
  0x1u, 0x1u, (uintptr_t)&g_407000_bytes.b[2068], 0, 0x482Eu, (uintptr_t)&g_407000_bytes.b[2068], 0, 0x56413F2Eu,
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
  0, 0, 0, 0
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
 * registration.handler=0x4059FF, scope_table=0x407CF0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4010EA, remove=0x0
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
 * registration.handler=0x4059FF, scope_table=0x407D10, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40116A, remove=0x0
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
 * registration.handler=0x4059FF, scope_table=0x407D30, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4011FA, remove=0x0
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
 * registration.handler=0x4059FF, scope_table=0x407D58, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40129A, remove=0x0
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
 * registration.handler=0x4059FF, scope_table=0x407D80, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40135A, remove=0x0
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
/* neverd.entry: 0x401490 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401490, 0x401517)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x407DA0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4014BA, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x401511
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4014E4
 * registration.state_store[0]: store=0x4014C3, end=0x4014CA, level=0, width=4
 * registration.state_store[1]: store=0x4014CA, end=0x4014D1, level=1, width=4
 * registration.state_store[2]: store=0x4014D6, end=0x4014DD, level=0, width=4
 */
void sub_401490(void* arg0) {
    uint32_t t19_12;
    uint32_t t19_5;
    uint32_t t19_7;

    __try {
        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
        int __neverd_seh_state[16];
        if (__neverd_seh_save(__neverd_seh_state, 0)) return;
        __try {
            t19_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_5 + 1;
        } __finally {
            /* finally handler @ 0x4014E4 */
            t19_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_7 + 1;
            __neverd_seh_restore(__neverd_seh_state, 1);
        }
    } __finally {
        /* finally handler @ 0x401511 */
        t19_12 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_12 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x401530 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401530, 0x403DE0)
 * highir.structured_regions=110, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x407DC8, try_level_offset=-4, entry_level=-2, install=0x401544, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x4015E3
 * registration.scope[1]: except, enclosing=-2, filter=0x401625, handler=0x401629
 * registration.scope[2]: except, enclosing=-2, filter=0x40169D, handler=0x4016A1
 * registration.scope[3]: except, enclosing=-2, filter=0x401715, handler=0x401719
 * registration.scope[4]: except, enclosing=-2, filter=0x40177B, handler=0x40177F
 * registration.scope[5]: except, enclosing=-2, filter=0x40181A, handler=0x40181E
 * registration.scope[6]: finally, enclosing=5, filter=0x0, handler=0x40180C
 * registration.scope[7]: except, enclosing=-2, filter=0x4018BB, handler=0x4018BF
 * registration.scope[8]: finally, enclosing=7, filter=0x0, handler=0x4018AD
 * registration.scope[9]: except, enclosing=-2, filter=0x401939, handler=0x40194F
 * registration.scope[10]: except, enclosing=-2, filter=0x4019C2, handler=0x4019D8
 * registration.scope[11]: except, enclosing=-2, filter=0x401A45, handler=0x401A5B
 * registration.scope[12]: except, enclosing=-2, filter=0x401AC6, handler=0x401ADC
 * registration.scope[13]: except, enclosing=-2, filter=0x401B48, handler=0x401B5E
 * registration.scope[14]: except, enclosing=-2, filter=0x401B83, handler=0x401B95
 * registration.scope[15]: except, enclosing=-2, filter=0x401C30, handler=0x401C46
 * registration.scope[16]: except, enclosing=-2, filter=0x401C6B, handler=0x401C7D
 * registration.scope[17]: finally, enclosing=-2, filter=0x0, handler=0x401D6C
 * registration.scope[18]: except, enclosing=17, filter=0x401D37, handler=0x401D4D
 * registration.scope[19]: finally, enclosing=-2, filter=0x0, handler=0x401DF2
 * registration.scope[20]: finally, enclosing=19, filter=0x0, handler=0x401DBC
 * registration.scope[21]: finally, enclosing=-2, filter=0x0, handler=0x401EAB
 * registration.scope[22]: finally, enclosing=21, filter=0x0, handler=0x401EA3
 * registration.scope[23]: except, enclosing=22, filter=0x401E7E, handler=0x401E84
 * registration.scope[24]: finally, enclosing=-2, filter=0x0, handler=0x401F2F
 * registration.scope[25]: finally, enclosing=24, filter=0x0, handler=0x401EFB
 * registration.scope[26]: finally, enclosing=-2, filter=0x0, handler=0x401F9A
 * registration.scope[27]: finally, enclosing=-2, filter=0x0, handler=0x402001
 * registration.scope[28]: finally, enclosing=-2, filter=0x0, handler=0x403CA7
 * registration.scope[29]: finally, enclosing=-2, filter=0x0, handler=0x40213A
 * registration.scope[30]: except, enclosing=-2, filter=0x402192, handler=0x402198
 * registration.scope[31]: finally, enclosing=30, filter=0x0, handler=0x403CFC
 * registration.scope[32]: except, enclosing=-2, filter=0x402275, handler=0x40227B
 * registration.scope[33]: finally, enclosing=32, filter=0x0, handler=0x402262
 * registration.scope[34]: finally, enclosing=33, filter=0x0, handler=0x403D0A
 * registration.scope[35]: finally, enclosing=34, filter=0x0, handler=0x40225A
 * registration.scope[36]: except, enclosing=-2, filter=0x402317, handler=0x40231D
 * registration.scope[37]: finally, enclosing=36, filter=0x0, handler=0x40230F
 * registration.scope[38]: finally, enclosing=37, filter=0x0, handler=0x4022EF
 * registration.scope[39]: except, enclosing=-2, filter=0x4023AB, handler=0x4023B1
 * registration.scope[40]: finally, enclosing=39, filter=0x0, handler=0x402399
 * registration.scope[41]: finally, enclosing=40, filter=0x0, handler=0x403D83
 * registration.scope[42]: finally, enclosing=41, filter=0x0, handler=0x402391
 * registration.scope[43]: except, enclosing=-2, filter=0x402457, handler=0x40245D
 * registration.scope[44]: except, enclosing=43, filter=0x402427, handler=0x402437
 * registration.scope[45]: except, enclosing=-2, filter=0x4024D8, handler=0x4024EE
 * registration.scope[46]: except, enclosing=-2, filter=0x40257B, handler=0x402581
 * registration.scope[47]: finally, enclosing=-2, filter=0x0, handler=0x402621
 * registration.scope[48]: except, enclosing=-2, filter=0x4026CE, handler=0x4026D4
 * registration.scope[49]: except, enclosing=48, filter=0x4026A2, handler=0x4026A8
 * registration.scope[50]: finally, enclosing=-2, filter=0x0, handler=0x40279F
 * registration.scope[51]: finally, enclosing=50, filter=0x0, handler=0x402792
 * registration.scope[52]: finally, enclosing=-2, filter=0x0, handler=0x40280C
 * registration.scope[53]: finally, enclosing=-2, filter=0x0, handler=0x4028AD
 * registration.scope[54]: finally, enclosing=53, filter=0x0, handler=0x402885
 * registration.scope[55]: finally, enclosing=-2, filter=0x0, handler=0x40294D
 * registration.scope[56]: finally, enclosing=55, filter=0x0, handler=0x402940
 * registration.scope[57]: except, enclosing=-2, filter=0x4029DD, handler=0x4029E3
 * registration.scope[58]: finally, enclosing=-2, filter=0x0, handler=0x402A83
 * registration.scope[59]: except, enclosing=-2, filter=0x402B2A, handler=0x402B30
 * registration.scope[60]: except, enclosing=59, filter=0x402AFE, handler=0x402B04
 * registration.scope[61]: finally, enclosing=-2, filter=0x0, handler=0x402BF9
 * registration.scope[62]: finally, enclosing=61, filter=0x0, handler=0x402BEC
 * registration.scope[63]: finally, enclosing=-2, filter=0x0, handler=0x402C3F
 * registration.scope[64]: finally, enclosing=-2, filter=0x0, handler=0x402CEA
 * registration.scope[65]: finally, enclosing=64, filter=0x0, handler=0x402CB2
 * registration.scope[66]: finally, enclosing=-2, filter=0x0, handler=0x402D63
 * registration.scope[67]: finally, enclosing=66, filter=0x0, handler=0x402D59
 * registration.scope[68]: except, enclosing=-2, filter=0x402DCB, handler=0x402DD1
 * registration.scope[69]: finally, enclosing=-2, filter=0x0, handler=0x402E4C
 * registration.scope[70]: except, enclosing=-2, filter=0x402EE3, handler=0x402EE9
 * registration.scope[71]: except, enclosing=70, filter=0x402EC1, handler=0x402EC7
 * registration.scope[72]: finally, enclosing=-2, filter=0x0, handler=0x402FA6
 * registration.scope[73]: finally, enclosing=72, filter=0x0, handler=0x402F6F
 * registration.scope[74]: finally, enclosing=-2, filter=0x0, handler=0x403003
 * registration.scope[75]: finally, enclosing=-2, filter=0x0, handler=0x4030A3
 * registration.scope[76]: finally, enclosing=75, filter=0x0, handler=0x40307E
 * registration.scope[77]: finally, enclosing=-2, filter=0x0, handler=0x40313F
 * registration.scope[78]: finally, enclosing=77, filter=0x0, handler=0x403135
 * registration.scope[79]: finally, enclosing=-2, filter=0x0, handler=0x4031D8
 * registration.scope[80]: finally, enclosing=-2, filter=0x0, handler=0x403270
 * registration.scope[81]: finally, enclosing=-2, filter=0x0, handler=0x4032EF
 * registration.scope[82]: finally, enclosing=-2, filter=0x0, handler=0x4033BA
 * registration.scope[83]: finally, enclosing=82, filter=0x0, handler=0x40337B
 * registration.scope[84]: finally, enclosing=-2, filter=0x0, handler=0x403479
 * registration.scope[85]: finally, enclosing=84, filter=0x0, handler=0x403461
 * registration.scope[86]: except, enclosing=-2, filter=0x4034D7, handler=0x4034DB
 * registration.scope[87]: finally, enclosing=-2, filter=0x0, handler=0x403521
 * registration.scope[88]: finally, enclosing=-2, filter=0x0, handler=0x403591
 * registration.scope[89]: finally, enclosing=-2, filter=0x0, handler=0x4035C0
 * registration.scope[90]: except, enclosing=-2, filter=0x403636, handler=0x40363A
 * registration.scope[91]: except, enclosing=-2, filter=0x403667, handler=0x40366E
 * registration.scope[92]: except, enclosing=-2, filter=0x403702, handler=0x403708
 * registration.scope[93]: except, enclosing=92, filter=0x4036D1, handler=0x4036D7
 * registration.scope[94]: except, enclosing=-2, filter=0x4037FE, handler=0x403804
 * registration.scope[95]: except, enclosing=94, filter=0x4037D5, handler=0x4037DB
 * registration.scope[96]: except, enclosing=-2, filter=0x4038AC, handler=0x4038B2
 * registration.scope[97]: finally, enclosing=96, filter=0x0, handler=0x403891
 * registration.scope[98]: except, enclosing=-2, filter=0x403953, handler=0x403959
 * registration.scope[99]: finally, enclosing=98, filter=0x0, handler=0x40393D
 * registration.scope[100]: except, enclosing=-2, filter=0x4039EE, handler=0x4039F4
 * registration.scope[101]: finally, enclosing=100, filter=0x0, handler=0x4039D1
 * registration.scope[102]: except, enclosing=-2, filter=0x403A9B, handler=0x403AA1
 * registration.scope[103]: finally, enclosing=102, filter=0x0, handler=0x403A7E
 * registration.scope[104]: except, enclosing=-2, filter=0x403B4F, handler=0x403B55
 * registration.scope[105]: finally, enclosing=104, filter=0x0, handler=0x403B17
 * registration.scope[106]: finally, enclosing=104, filter=0x0, handler=0x403B40
 * registration.scope[107]: except, enclosing=-2, filter=0x403C0C, handler=0x403C12
 * registration.scope[108]: finally, enclosing=107, filter=0x0, handler=0x403BD0
 * registration.scope[109]: finally, enclosing=107, filter=0x0, handler=0x403C00
 * registration.state_store[0]: store=0x4015A5, end=0x4015AC, level=0, width=4
 * registration.state_store[1]: store=0x4015BB, end=0x4015C2, level=-2, width=4
 * registration.state_store[2]: store=0x401613, end=0x40161A, level=1, width=4
 * registration.state_store[3]: store=0x401633, end=0x40163A, level=-2, width=4
 * registration.state_store[4]: store=0x401671, end=0x401678, level=2, width=4
 * registration.state_store[5]: store=0x401691, end=0x401698, level=-2, width=4
 * registration.state_store[6]: store=0x4016AB, end=0x4016B2, level=-2, width=4
 * registration.state_store[7]: store=0x4016E9, end=0x4016F0, level=3, width=4
 * registration.state_store[8]: store=0x401709, end=0x401710, level=-2, width=4
 * registration.state_store[9]: store=0x401723, end=0x40172A, level=-2, width=4
 * registration.state_store[10]: store=0x401761, end=0x401768, level=4, width=4
 * registration.state_store[11]: store=0x401789, end=0x401790, level=-2, width=4
 * registration.state_store[12]: store=0x4017C7, end=0x4017CE, level=5, width=4
 * registration.state_store[13]: store=0x4017CF, end=0x4017D6, level=6, width=4
 * registration.state_store[14]: store=0x4017F6, end=0x4017FD, level=5, width=4
 * registration.state_store[15]: store=0x401832, end=0x401839, level=-2, width=4
 * registration.state_store[16]: store=0x401870, end=0x401877, level=7, width=4
 * registration.state_store[17]: store=0x401878, end=0x40187F, level=8, width=4
 * registration.state_store[18]: store=0x401897, end=0x40189E, level=7, width=4
 * registration.state_store[19]: store=0x4018D3, end=0x4018DA, level=-2, width=4
 * registration.state_store[20]: store=0x401911, end=0x401918, level=9, width=4
 * registration.state_store[21]: store=0x40192D, end=0x401934, level=-2, width=4
 * registration.state_store[22]: store=0x401959, end=0x401960, level=-2, width=4
 * registration.state_store[23]: store=0x401997, end=0x40199E, level=10, width=4
 * registration.state_store[24]: store=0x4019B6, end=0x4019BD, level=-2, width=4
 * registration.state_store[25]: store=0x4019E2, end=0x4019E9, level=-2, width=4
 * registration.state_store[26]: store=0x401A20, end=0x401A27, level=11, width=4
 * registration.state_store[27]: store=0x401A39, end=0x401A40, level=-2, width=4
 * registration.state_store[28]: store=0x401A65, end=0x401A6C, level=-2, width=4
 * registration.state_store[29]: store=0x401AA3, end=0x401AAA, level=12, width=4
 * registration.state_store[30]: store=0x401ABA, end=0x401AC1, level=-2, width=4
 * registration.state_store[31]: store=0x401AE6, end=0x401AED, level=-2, width=4
 * registration.state_store[32]: store=0x401B24, end=0x401B2B, level=13, width=4
 * registration.state_store[33]: store=0x401B39, end=0x401B40, level=-2, width=4
 * registration.state_store[34]: store=0x401B65, end=0x401B6C, level=14, width=4
 * registration.state_store[35]: store=0x401B77, end=0x401B7E, level=-2, width=4
 * registration.state_store[36]: store=0x401BC4, end=0x401BCB, level=-2, width=4
 * registration.state_store[37]: store=0x401BCB, end=0x401BD2, level=-2, width=4
 * registration.state_store[38]: store=0x401C09, end=0x401C10, level=15, width=4
 * registration.state_store[39]: store=0x401C21, end=0x401C28, level=-2, width=4
 * registration.state_store[40]: store=0x401C4D, end=0x401C54, level=16, width=4
 * registration.state_store[41]: store=0x401C5F, end=0x401C66, level=-2, width=4
 * registration.state_store[42]: store=0x401CAC, end=0x401CB3, level=-2, width=4
 * registration.state_store[43]: store=0x401CB3, end=0x401CBA, level=-2, width=4
 * registration.state_store[44]: store=0x401CF1, end=0x401CF8, level=17, width=4
 * registration.state_store[45]: store=0x401CF9, end=0x401D00, level=18, width=4
 * registration.state_store[46]: store=0x401D0E, end=0x401D15, level=17, width=4
 * registration.state_store[47]: store=0x401D16, end=0x401D1D, level=-2, width=4
 * registration.state_store[48]: store=0x401D96, end=0x401D9D, level=19, width=4
 * registration.state_store[49]: store=0x401D9E, end=0x401DA5, level=20, width=4
 * registration.state_store[50]: store=0x401DAE, end=0x401DB5, level=19, width=4
 * registration.state_store[51]: store=0x401E1C, end=0x401E23, level=21, width=4
 * registration.state_store[52]: store=0x401E24, end=0x401E2B, level=22, width=4
 * registration.state_store[53]: store=0x401E2C, end=0x401E33, level=23, width=4
 * registration.state_store[54]: store=0x401E48, end=0x401E4F, level=22, width=4
 * registration.state_store[55]: store=0x401E50, end=0x401E57, level=21, width=4
 * registration.state_store[56]: store=0x401E5D, end=0x401E64, level=-2, width=4
 * registration.state_store[57]: store=0x401ED5, end=0x401EDC, level=24, width=4
 * registration.state_store[58]: store=0x401EDD, end=0x401EE4, level=25, width=4
 * registration.state_store[59]: store=0x401EED, end=0x401EF4, level=24, width=4
 * registration.state_store[60]: store=0x401F06, end=0x401F0D, level=24, width=4
 * registration.state_store[61]: store=0x401F0E, end=0x401F15, level=-2, width=4
 * registration.state_store[62]: store=0x401F59, end=0x401F60, level=26, width=4
 * registration.state_store[63]: store=0x401F79, end=0x401F80, level=-2, width=4
 * registration.state_store[64]: store=0x401FC4, end=0x401FCB, level=27, width=4
 * registration.state_store[65]: store=0x40220B, end=0x402212, level=32, width=4
 * registration.state_store[66]: store=0x402213, end=0x40221A, level=33, width=4
 * registration.state_store[67]: store=0x40221B, end=0x402222, level=34, width=4
 * registration.state_store[68]: store=0x402223, end=0x40222A, level=35, width=4
 * registration.state_store[69]: store=0x40223C, end=0x402243, level=34, width=4
 * registration.state_store[70]: store=0x402249, end=0x402250, level=33, width=4
 * registration.state_store[71]: store=0x4022F8, end=0x4022FF, level=36, width=4
 * registration.state_store[72]: store=0x4023A2, end=0x4023A9, level=-2, width=4
 * registration.state_store[73]: store=0x4023BB, end=0x4023C2, level=-2, width=4
 * registration.state_store[74]: store=0x402402, end=0x402409, level=43, width=4
 * registration.state_store[75]: store=0x40240A, end=0x402411, level=44, width=4
 * registration.state_store[76]: store=0x402443, end=0x40244A, level=43, width=4
 * registration.state_store[77]: store=0x40244B, end=0x402452, level=-2, width=4
 * registration.state_store[78]: store=0x402469, end=0x402470, level=-2, width=4
 * registration.state_store[79]: store=0x4024A7, end=0x4024AE, level=45, width=4
 * registration.state_store[80]: store=0x4024CC, end=0x4024D3, level=-2, width=4
 * registration.state_store[81]: store=0x4024F8, end=0x4024FF, level=-2, width=4
 * registration.state_store[82]: store=0x402554, end=0x40255B, level=46, width=4
 * registration.state_store[83]: store=0x402561, end=0x402568, level=-2, width=4
 * registration.state_store[84]: store=0x402572, end=0x402579, level=-2, width=4
 * registration.state_store[85]: store=0x40258A, end=0x402591, level=-2, width=4
 * registration.state_store[86]: store=0x4025E0, end=0x4025E7, level=47, width=4
 * registration.state_store[87]: store=0x40260A, end=0x402611, level=-2, width=4
 * registration.state_store[88]: store=0x402673, end=0x40267A, level=48, width=4
 * registration.state_store[89]: store=0x40267B, end=0x402682, level=49, width=4
 * registration.state_store[90]: store=0x402688, end=0x40268F, level=-2, width=4
 * registration.state_store[91]: store=0x402699, end=0x4026A0, level=48, width=4
 * registration.state_store[92]: store=0x4026B4, end=0x4026BB, level=48, width=4
 * registration.state_store[93]: store=0x4026C5, end=0x4026CC, level=-2, width=4
 * registration.state_store[94]: store=0x4026DD, end=0x4026E4, level=-2, width=4
 * registration.state_store[95]: store=0x402736, end=0x40273D, level=50, width=4
 * registration.state_store[96]: store=0x40273E, end=0x402745, level=51, width=4
 * registration.state_store[97]: store=0x402768, end=0x40276F, level=50, width=4
 * registration.state_store[98]: store=0x40277B, end=0x402782, level=-2, width=4
 * registration.state_store[99]: store=0x4027ED, end=0x4027F4, level=52, width=4
 * registration.state_store[100]: store=0x4027FE, end=0x402805, level=-2, width=4
 * registration.state_store[101]: store=0x40285E, end=0x402865, level=53, width=4
 * registration.state_store[102]: store=0x402866, end=0x40286D, level=54, width=4
 * registration.state_store[103]: store=0x402877, end=0x40287E, level=53, width=4
 * registration.state_store[104]: store=0x402906, end=0x40290D, level=55, width=4
 * registration.state_store[105]: store=0x40290E, end=0x402915, level=56, width=4
 * registration.state_store[106]: store=0x40291F, end=0x402926, level=55, width=4
 * registration.state_store[107]: store=0x402932, end=0x402939, level=-2, width=4
 * registration.state_store[108]: store=0x4029A1, end=0x4029A8, level=57, width=4
 * registration.state_store[109]: store=0x4029AE, end=0x4029B5, level=-2, width=4
 * registration.state_store[110]: store=0x4029D4, end=0x4029DB, level=-2, width=4
 * registration.state_store[111]: store=0x4029EC, end=0x4029F3, level=-2, width=4
 * registration.state_store[112]: store=0x402A2E, end=0x402A35, level=58, width=4
 * registration.state_store[113]: store=0x402A6D, end=0x402A74, level=-2, width=4
 * registration.state_store[114]: store=0x402ABC, end=0x402AC3, level=59, width=4
 * registration.state_store[115]: store=0x402AC4, end=0x402ACB, level=60, width=4
 * registration.state_store[116]: store=0x402AD1, end=0x402AD8, level=-2, width=4
 * registration.state_store[117]: store=0x402AF5, end=0x402AFC, level=59, width=4
 * registration.state_store[118]: store=0x402B10, end=0x402B17, level=59, width=4
 * registration.state_store[119]: store=0x402B21, end=0x402B28, level=-2, width=4
 * registration.state_store[120]: store=0x402B39, end=0x402B40, level=-2, width=4
 * registration.state_store[121]: store=0x402B7C, end=0x402B83, level=61, width=4
 * registration.state_store[122]: store=0x402B84, end=0x402B8B, level=62, width=4
 * registration.state_store[123]: store=0x402BC3, end=0x402BCA, level=61, width=4
 * registration.state_store[124]: store=0x402BD6, end=0x402BDD, level=-2, width=4
 * registration.state_store[125]: store=0x402C29, end=0x402C30, level=63, width=4
 * registration.state_store[126]: store=0x402C31, end=0x402C38, level=-2, width=4
 * registration.state_store[127]: store=0x402C89, end=0x402C90, level=64, width=4
 * registration.state_store[128]: store=0x402C91, end=0x402C98, level=65, width=4
 * registration.state_store[129]: store=0x402CA4, end=0x402CAB, level=64, width=4
 * registration.state_store[130]: store=0x402D28, end=0x402D2F, level=66, width=4
 * registration.state_store[131]: store=0x402D30, end=0x402D37, level=67, width=4
 * registration.state_store[132]: store=0x402D38, end=0x402D3F, level=66, width=4
 * registration.state_store[133]: store=0x402D4B, end=0x402D52, level=-2, width=4
 * registration.state_store[134]: store=0x402DB7, end=0x402DBE, level=68, width=4
 * registration.state_store[135]: store=0x402DBF, end=0x402DC6, level=-2, width=4
 * registration.state_store[136]: store=0x402DD7, end=0x402DDE, level=-2, width=4
 * registration.state_store[137]: store=0x402E2C, end=0x402E33, level=69, width=4
 * registration.state_store[138]: store=0x402EA5, end=0x402EAC, level=70, width=4
 * registration.state_store[139]: store=0x402EAD, end=0x402EB4, level=71, width=4
 * registration.state_store[140]: store=0x402EB5, end=0x402EBC, level=-2, width=4
 * registration.state_store[141]: store=0x402ED3, end=0x402EDA, level=70, width=4
 * registration.state_store[142]: store=0x402EF2, end=0x402EF9, level=-2, width=4
 * registration.state_store[143]: store=0x402F47, end=0x402F4E, level=72, width=4
 * registration.state_store[144]: store=0x402F4F, end=0x402F56, level=73, width=4
 * registration.state_store[145]: store=0x402F80, end=0x402F87, level=-2, width=4
 * registration.state_store[146]: store=0x402FE5, end=0x402FEC, level=74, width=4
 * registration.state_store[147]: store=0x402FF5, end=0x402FFC, level=-2, width=4
 * registration.state_store[148]: store=0x403058, end=0x40305F, level=75, width=4
 * registration.state_store[149]: store=0x403060, end=0x403067, level=76, width=4
 * registration.state_store[150]: store=0x403070, end=0x403077, level=75, width=4
 * registration.state_store[151]: store=0x4030FC, end=0x403103, level=77, width=4
 * registration.state_store[152]: store=0x403104, end=0x40310B, level=78, width=4
 * registration.state_store[153]: store=0x403114, end=0x40311B, level=77, width=4
 * registration.state_store[154]: store=0x403127, end=0x40312E, level=-2, width=4
 * registration.state_store[155]: store=0x40318A, end=0x403191, level=79, width=4
 * registration.state_store[156]: store=0x4031B0, end=0x4031B7, level=-2, width=4
 * registration.state_store[157]: store=0x40320A, end=0x403211, level=80, width=4
 * registration.state_store[158]: store=0x40323C, end=0x403243, level=-2, width=4
 * registration.state_store[159]: store=0x4032A2, end=0x4032A9, level=81, width=4
 * registration.state_store[160]: store=0x4032C7, end=0x4032CE, level=-2, width=4
 * registration.state_store[161]: store=0x403321, end=0x403328, level=82, width=4
 * registration.state_store[162]: store=0x403330, end=0x403337, level=83, width=4
 * registration.state_store[163]: store=0x403356, end=0x40335D, level=82, width=4
 * registration.state_store[164]: store=0x403392, end=0x403399, level=-2, width=4
 * registration.state_store[165]: store=0x4033EC, end=0x4033F3, level=84, width=4
 * registration.state_store[166]: store=0x4033FB, end=0x403402, level=85, width=4
 * registration.state_store[167]: store=0x403421, end=0x403428, level=84, width=4
 * registration.state_store[168]: store=0x403439, end=0x403440, level=-2, width=4
 * registration.state_store[169]: store=0x40346F, end=0x403476, level=84, width=4
 * registration.state_store[170]: store=0x4034AB, end=0x4034B2, level=86, width=4
 * registration.state_store[171]: store=0x4034CB, end=0x4034D2, level=-2, width=4
 * registration.state_store[172]: store=0x4034DF, end=0x4034E6, level=87, width=4
 * registration.state_store[173]: store=0x4034F2, end=0x4034F9, level=-2, width=4
 * registration.state_store[174]: store=0x403505, end=0x40350C, level=-2, width=4
 * registration.state_store[175]: store=0x403553, end=0x40355A, level=88, width=4
 * registration.state_store[176]: store=0x403569, end=0x403570, level=-2, width=4
 * registration.state_store[177]: store=0x403598, end=0x40359F, level=89, width=4
 * registration.state_store[178]: store=0x4035AB, end=0x4035B2, level=-2, width=4
 * registration.state_store[179]: store=0x40360A, end=0x403611, level=90, width=4
 * registration.state_store[180]: store=0x40362A, end=0x403631, level=-2, width=4
 * registration.state_store[181]: store=0x40363E, end=0x403645, level=91, width=4
 * registration.state_store[182]: store=0x40365B, end=0x403662, level=-2, width=4
 * registration.state_store[183]: store=0x40367A, end=0x403681, level=-2, width=4
 * registration.state_store[184]: store=0x403681, end=0x403688, level=-2, width=4
 * registration.state_store[185]: store=0x4036BF, end=0x4036C6, level=92, width=4
 * registration.state_store[186]: store=0x4036C7, end=0x4036CE, level=93, width=4
 * registration.state_store[187]: store=0x4036DD, end=0x4036E4, level=92, width=4
 * registration.state_store[188]: store=0x4036F6, end=0x4036FD, level=-2, width=4
 * registration.state_store[189]: store=0x403714, end=0x40371B, level=-2, width=4
 * registration.state_store[190]: store=0x403786, end=0x40378D, level=94, width=4
 * registration.state_store[191]: store=0x4037A9, end=0x4037B0, level=95, width=4
 * registration.state_store[192]: store=0x4037CC, end=0x4037D3, level=94, width=4
 * registration.state_store[193]: store=0x4037E7, end=0x4037EE, level=94, width=4
 * registration.state_store[194]: store=0x4037F5, end=0x4037FC, level=-2, width=4
 * registration.state_store[195]: store=0x40380E, end=0x403815, level=-2, width=4
 * registration.state_store[196]: store=0x403860, end=0x403867, level=96, width=4
 * registration.state_store[197]: store=0x403868, end=0x40386F, level=97, width=4
 * registration.state_store[198]: store=0x403878, end=0x40387F, level=96, width=4
 * registration.state_store[199]: store=0x403885, end=0x40388C, level=-2, width=4
 * registration.state_store[200]: store=0x4038BE, end=0x4038C5, level=-2, width=4
 * registration.state_store[201]: store=0x4038FC, end=0x403903, level=98, width=4
 * registration.state_store[202]: store=0x403904, end=0x40390B, level=99, width=4
 * registration.state_store[203]: store=0x403924, end=0x40392B, level=98, width=4
 * registration.state_store[204]: store=0x403931, end=0x403938, level=-2, width=4
 * registration.state_store[205]: store=0x403965, end=0x40396C, level=-2, width=4
 * registration.state_store[206]: store=0x4039A3, end=0x4039AA, level=100, width=4
 * registration.state_store[207]: store=0x4039AB, end=0x4039B2, level=101, width=4
 * registration.state_store[208]: store=0x4039BB, end=0x4039C2, level=100, width=4
 * registration.state_store[209]: store=0x4039C8, end=0x4039CF, level=-2, width=4
 * registration.state_store[210]: store=0x403A00, end=0x403A07, level=-2, width=4
 * registration.state_store[211]: store=0x403A41, end=0x403A48, level=102, width=4
 * registration.state_store[212]: store=0x403A49, end=0x403A50, level=103, width=4
 * registration.state_store[213]: store=0x403A68, end=0x403A6F, level=102, width=4
 * registration.state_store[214]: store=0x403A75, end=0x403A7C, level=-2, width=4
 * registration.state_store[215]: store=0x403AAD, end=0x403AB4, level=-2, width=4
 * registration.state_store[216]: store=0x403AE7, end=0x403AEE, level=104, width=4
 * registration.state_store[217]: store=0x403AEF, end=0x403AF6, level=105, width=4
 * registration.state_store[218]: store=0x403AFE, end=0x403B05, level=104, width=4
 * registration.state_store[219]: store=0x403B0B, end=0x403B12, level=-2, width=4
 * registration.state_store[220]: store=0x403B1B, end=0x403B22, level=106, width=4
 * registration.state_store[221]: store=0x403B28, end=0x403B2F, level=104, width=4
 * registration.state_store[222]: store=0x403B5F, end=0x403B66, level=-2, width=4
 * registration.state_store[223]: store=0x403B96, end=0x403B9D, level=107, width=4
 * registration.state_store[224]: store=0x403B9E, end=0x403BA5, level=108, width=4
 * registration.state_store[225]: store=0x403BB7, end=0x403BBE, level=107, width=4
 * registration.state_store[226]: store=0x403BC4, end=0x403BCB, level=-2, width=4
 * registration.state_store[227]: store=0x403BD1, end=0x403BD8, level=109, width=4
 * registration.state_store[228]: store=0x403BDE, end=0x403BE5, level=107, width=4
 * registration.state_store[229]: store=0x403C1C, end=0x403C23, level=-2, width=4
 * registration.state_store[230]: store=0x403C8A, end=0x403C91, level=28, width=4
 * registration.state_store[231]: store=0x403C99, end=0x403CA0, level=-2, width=4
 * registration.state_store[232]: store=0x403CCC, end=0x403CD3, level=30, width=4
 * registration.state_store[233]: store=0x403CD4, end=0x403CDB, level=31, width=4
 * registration.state_store[234]: store=0x403CF0, end=0x403CF7, level=30, width=4
 * registration.state_store[235]: store=0x403D1D, end=0x403D24, level=36, width=4
 * registration.state_store[236]: store=0x403D25, end=0x403D2C, level=37, width=4
 * registration.state_store[237]: store=0x403D2D, end=0x403D34, level=38, width=4
 * registration.state_store[238]: store=0x403D45, end=0x403D4C, level=39, width=4
 * registration.state_store[239]: store=0x403D4D, end=0x403D54, level=40, width=4
 * registration.state_store[240]: store=0x403D55, end=0x403D5C, level=41, width=4
 * registration.state_store[241]: store=0x403D5D, end=0x403D64, level=42, width=4
 * registration.state_store[242]: store=0x403D75, end=0x403D7C, level=40, width=4
 * registration.cookies: magic=0x0, gs=108, gs_xor=0, eh=-124, eh_xor=0
 */
#if defined(__clang__) && defined(_MSC_VER)
__attribute__((optnone))
#endif
int32_t sub_401530(void) {
    struct frame_401530 {
        uint8_t gap0[12];
        int32_t var_m114;
        int32_t var_m110;
        uint32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        int64_t var_mF8;
        uint8_t var_mF0[16];
        uint64_t var_mE0;
        uint8_t gap48[40];
        uint32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        int32_t var_mA4;
        int32_t var_mA0;
        int32_t var_m9C;
        int32_t var_m98;
        int32_t var_m94;
        int32_t var_m90;
        uint8_t gap94[8];
        int32_t var_m84;
        uint8_t gapA0[8];
        uint32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        int32_t var_m60;
        int32_t var_m5C;
        int32_t var_m58;
        int32_t var_m54;
        uint32_t var_m50;
        uint32_t var_m4C;
        uint8_t var_m48[64];
        int32_t var_m8;
        uint8_t gap11C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
    int64_t t210;
    int64_t t210_2;
    int32_t t238;
    int32_t t74_110;
    int32_t t74_2;
    uint32_t t74_20;
    uint32_t t74_203;
    uint32_t t74_204;
    uint32_t t74_207;
    uint32_t t74_214;
    uint32_t t74_215;
    uint32_t t74_218;
    uint32_t t74_24;
    int32_t t74_252;
    int32_t t74_256;
    int32_t t74_259;
    int32_t t74_266;
    int32_t t74_269;
    int32_t t74_274;
    int32_t t74_28;
    int32_t t74_280;
    uint32_t t74_290;
    uint32_t t74_292;
    uint32_t t74_294;
    uint32_t t74_296;
    uint32_t t74_298;
    uint32_t t74_30;
    uint32_t t74_304;
    uint32_t t74_31;
    uint32_t t74_310;
    uint32_t t74_315;
    int32_t t74_330;
    int32_t t74_331;
    int32_t t74_335;
    int32_t t74_338;
    int32_t t74_339;
    int32_t t74_35;
    uint32_t t74_351;
    int32_t t74_352;
    uint32_t t74_353;
    uint32_t t74_359;
    uint32_t t74_360;
    int32_t t74_362;
    uint32_t t74_365;
    uint32_t t74_366;
    uint32_t t74_372;
    uint32_t t74_373;
    int32_t t74_375;
    uint32_t t74_377;
    uint32_t t74_378;
    uint32_t t74_380;
    uint32_t t74_384;
    uint32_t t74_6;
    int32_t t74_80;
    int32_t t74_96;
    uint32_t v105;
    int32_t v106;
    int32_t v11;
    uint32_t v116;
    int32_t v117;
    uint32_t v129;
    uint32_t v13;
    int32_t v130;
    int32_t v131;
    uint32_t v145;
    int32_t v146;
    int32_t v147;
    int32_t v157;
    int32_t v175;
    int32_t v181;
    int32_t v190;
    int32_t v198;
    uint32_t v209;
    uint32_t v220;
    uint32_t v232;
    int32_t v234;
    uint32_t v253;
    int32_t v254;
    uint32_t v255;
    uint32_t v26;
    int32_t v267;
    int32_t v27;
    uint32_t v278;
    int32_t v279;
    uint32_t v280;
    uint32_t v293;
    int32_t v294;
    uint32_t v300;
    uint32_t v304;
    uint32_t v314;
    int32_t v315;
    uint32_t v319;
    uint32_t v326;
    uint32_t v332;
    int32_t v333;
    uint32_t v343;
    int32_t v344;
    uint32_t v352;
    int32_t v353;
    uint32_t v354;
    int8_t v355;
    uint32_t v358;
    uint32_t v359;
    int32_t v360;
    uint32_t v362;
    int32_t v363;
    uint32_t v364;
    uint32_t v365;
    uint32_t v369;
    uint32_t v370;
    uint32_t v371;
    int8_t v372;
    uint32_t v376;
    int32_t v377;
    uint32_t v378;
    uint32_t v382;
    int32_t v383;
    uint32_t v384;
    int8_t v385;
    uint32_t v388;
    uint32_t v389;
    int32_t v390;
    uint32_t v392;
    uint32_t v393;
    uint32_t v394;
    int32_t v395;
    uint32_t v397;
    int32_t v398;
    uint32_t v399;
    uint32_t v40;
    uint32_t v400;
    uint32_t v404;
    uint32_t v405;
    uint32_t v406;
    int8_t v407;
    int32_t v41;
    uint32_t v413;
    int32_t v414;
    uint32_t v415;
    uint32_t v419;
    int32_t v420;
    uint32_t v421;
    int8_t v422;
    uint32_t v427;
    uint32_t v431;
    uint32_t v432;
    int32_t v433;
    int8_t v434;
    uint32_t v440;
    uint32_t v444;
    int32_t v445;
    uint32_t v446;
    int8_t v447;
    uint32_t v454;
    int32_t v458;
    int32_t v459;
    uint32_t v460;
    uint32_t v461;
    int8_t v462;
    uint32_t v465;
    uint32_t v466;
    uint32_t v468;
    uint32_t v469;
    uint32_t v47;
    int32_t v470;
    uint32_t v474;
    int32_t v475;
    uint32_t v476;
    uint32_t v477;
    int8_t v478;
    int32_t v48;
    uint32_t v480;
    uint32_t v482;
    int32_t v483;
    uint32_t v488;
    int32_t v489;
    uint32_t v490;
    int8_t v491;
    uint32_t v494;
    uint32_t v495;
    int32_t v496;
    uint32_t v498;
    uint32_t v499;
    uint32_t v50;
    uint32_t v500;
    uint32_t v501;
    uint32_t v503;
    int32_t v504;
    uint32_t v508;
    int32_t v509;
    uint32_t v510;
    uint32_t v511;
    int8_t v512;
    uint32_t v516;
    uint32_t v518;
    int32_t v519;
    uint32_t v525;
    int32_t v531;
    uint32_t v540;
    int32_t v544;
    uint32_t v546;
    int32_t v548;
    int32_t v552;
    int32_t v555;
    int32_t v558;
    uint32_t v560;
    uint32_t v561;
    uint32_t v562;
    uint32_t v563;
    int32_t v565;
    int32_t v569;
    int32_t v573;
    int32_t v576;
    uint32_t v578;
    int32_t v580;
    int32_t v584;
    int32_t v588;
    int32_t v592;
    uint32_t v596;
    int32_t v598;
    int32_t v603;
    int32_t v606;
    uint32_t v610;
    uint32_t v611;
    int32_t v612;
    uint32_t v614;
    uint32_t v615;
    int32_t v617;
    int32_t v623;
    int32_t v629;
    int32_t v63;
    uint32_t v631;
    int32_t v632;
    uint32_t v634;
    int32_t v636;
    int32_t v64;
    int32_t v640;
    int32_t v645;
    int32_t v658;
    int32_t v66;
    int32_t v667;
    uint32_t v688;
    int32_t v689;
    int32_t v690;
    int32_t v7;
    uint32_t v702;
    int32_t v703;
    _BitInt(80) v722;
    _BitInt(80) v723;
    int32_t v724;
    int32_t v725;
    uint32_t v727;
    int32_t v728;
    int32_t v729;
    int32_t v73;
    uint32_t v731;
    int32_t v74;
    uint32_t v747;
    int32_t v748;
    int32_t v76;
    uint32_t v767;
    int32_t v768;
    int32_t v775;
    int32_t v776;
    int32_t v777;
    uint32_t v779;
    int32_t v786;
    int32_t v787;
    int32_t v788;
    uint32_t v790;
    uint32_t v800;
    int32_t v801;
    uint32_t v821;
    int32_t v822;
    uint32_t v84;
    int32_t v85;
    uint32_t v95;
    int32_t v96;

    t74_2 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[4]);
    stack_storage->var_m8 = t74_2 ^ (uintptr_t)&stack_storage->var_m74;
    stack_storage->var_m54 = 1;
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"Start of exception test\n";
    sub_403DA0((int32_t)(uintptr_t)("Start of exception test\n"));
    stack_storage->var_m58 = 0;
    stack_storage->var_mB0 = 0xFFF;
    stack_storage->var_m5C = (uintptr_t)&stack_storage->var_m4C;
    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"    test1...";
    sub_403DA0((int32_t)(uintptr_t)("    test1..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m64 = 1;
        stack_storage->var_m4C = 1;
        __asm { fwait };
        stack_storage->var_m64 = 0;
    } __finally {
        /* finally handler @ 0x4015E3 */
        t74_6 = stack_storage->var_m4C;
        if (stack_storage->var_m64 == 0) {
            stack_storage->var_m4C = t74_6 + 1;
        }
    }
    v7 = (int32_t)stack_storage->var_m4C;
    if (v7 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v7;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test2...";
    sub_403DA0((int32_t)(uintptr_t)("    test2..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m4C = 1;
        __asm { fwait };
        v11 = 1;
    } __except ((int32_t)stack_storage->var_m4C) {
        v13 = stack_storage->var_m4C + 1;
        stack_storage->var_m4C = v13;
        v11 = v13;
    }
    if (v11 != 1) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v11;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test3...";
    sub_403DA0((int32_t)(uintptr_t)("    test3..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m4C = 0xFFFFFFFF;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
        *(uint32_t *)&stack_storage->var_mF8 = 0;
        stack_storage->var_mFC = 0;
        stack_storage->var_m100 = 0xC0000095;
        RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m4C) {
        v26 = stack_storage->var_m4C - 1;
        stack_storage->var_m4C = v26;
        v27 = v26;
        goto L_4016B2;
    }
    v27 = (int32_t)stack_storage->var_m4C;
L_4016B2:
    ;
    if (v27 != 0xFFFFFFFF) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v27;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test4...";
    sub_403DA0((int32_t)(uintptr_t)("    test4..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m4C = 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
        *(uint32_t *)&stack_storage->var_mF8 = 0;
        stack_storage->var_mFC = 0;
        stack_storage->var_m100 = 0xC0000095;
        RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m4C) {
        v40 = stack_storage->var_m4C + 1;
        stack_storage->var_m4C = v40;
        v41 = v40;
        goto L_40172A;
    }
    v41 = (int32_t)stack_storage->var_m4C;
L_40172A:
    ;
    if (v41 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v41;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test5...";
    sub_403DA0((int32_t)(uintptr_t)("    test5..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m4C = 1;
        t74_20 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
        v47 = t74_20 + 1;
        stack_storage->var_m4C = v47;
        __asm { fwait };
        v48 = v47;
    } __except ((int32_t)stack_storage->var_m4C) {
        v50 = stack_storage->var_m4C + 1;
        stack_storage->var_m4C = v50;
        v48 = v50;
    }
    if (v48 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v48;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test6...";
    sub_403DA0((int32_t)(uintptr_t)("    test6..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m68 = 1;
            stack_storage->var_m4C = 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
            *(uint32_t *)&stack_storage->var_mF8 = 0;
            stack_storage->var_mFC = 0;
            stack_storage->var_m100 = 0xC0000095;
            RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
            __asm { fwait };
            stack_storage->var_m68 = 0;
        } __finally {
            /* finally handler @ 0x40180C */
            t74_24 = stack_storage->var_m4C;
            if (stack_storage->var_m68) {
                stack_storage->var_m4C = t74_24 + 1;
            }
        }
        v63 = (int32_t)stack_storage->var_m4C;
        __asm { fwait };
        v64 = v63;
    } __except ((int32_t)stack_storage->var_m4C) {
        t74_28 = (int32_t)stack_storage->var_m4C;
        v66 = (t74_28 == 2 ? (int32_t)3 : t74_28);
        stack_storage->var_m4C = v66;
        v64 = v66;
    }
    if (v64 != 3) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v64;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test7...";
    sub_403DA0((int32_t)(uintptr_t)("    test7..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m6C = 1;
            stack_storage->var_m4C = 1;
            t74_30 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
            stack_storage->var_m4C = t74_30 + 1;
            __asm { fwait };
            stack_storage->var_m6C = 0;
        } __finally {
            /* finally handler @ 0x4018AD */
            t74_31 = stack_storage->var_m4C;
            if (stack_storage->var_m6C) {
                stack_storage->var_m4C = t74_31 + 1;
            }
        }
        v73 = (int32_t)stack_storage->var_m4C;
        __asm { fwait };
        v74 = v73;
    } __except ((int32_t)stack_storage->var_m4C) {
        t74_35 = (int32_t)stack_storage->var_m4C;
        v76 = (t74_35 == 2 ? (int32_t)3 : t74_35);
        stack_storage->var_m4C = v76;
        v74 = v76;
    }
    if (v74 != 3) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v74;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test8...";
    sub_403DA0((int32_t)(uintptr_t)("    test8..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m4C = 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0xC0000005;
        sub_401440(0xC0000005);
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        v84 = stack_storage->var_m4C + 1;
        stack_storage->var_m4C = v84;
        v85 = v84;
        goto L_401960;
    }
    v85 = (int32_t)stack_storage->var_m4C;
L_401960:
    ;
    if (v85 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v85;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test9...";
    sub_403DA0((int32_t)(uintptr_t)("    test9..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m4C = 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
        *(uint32_t *)&stack_storage->var_mF8 = 0;
        stack_storage->var_mFC = (uintptr_t)&stack_storage->var_m4C;
        sub_401460((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m4C), (void*)(uintptr_t)(0), 0);
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        v95 = stack_storage->var_m4C + 1;
        stack_storage->var_m4C = v95;
        v96 = v95;
        goto L_4019E9;
    }
    v96 = (int32_t)stack_storage->var_m4C;
L_4019E9:
    ;
    if (v96 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v96;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test10...";
    sub_403DA0((int32_t)(uintptr_t)("    test10..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)&stack_storage->var_m4C;
        *(uint32_t *)&stack_storage->var_mF8 = 0xC0000005;
        sub_4010C0(0xC0000005, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m4C));
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        v105 = stack_storage->var_m4C - 1;
        stack_storage->var_m4C = v105;
        v106 = v105;
        goto L_401A6C;
    }
    v106 = (int32_t)stack_storage->var_m4C;
L_401A6C:
    ;
    if (v106 != 0x62) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v106;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test11...";
    sub_403DA0((int32_t)(uintptr_t)("    test11..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)&stack_storage->var_m4C;
        *(uint32_t *)&stack_storage->var_mF8 = 0;
        stack_storage->var_mFC = (uintptr_t)&stack_storage->var_m4C;
        sub_401140((uintptr_t)&stack_storage->var_m4C, 0, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m4C));
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        v116 = stack_storage->var_m4C - 1;
        stack_storage->var_m4C = v116;
        v117 = v116;
        goto L_401AED;
    }
    v117 = (int32_t)stack_storage->var_m4C;
L_401AED:
    ;
    if (v117 != 0x62) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v117;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test12...";
    sub_403DA0((int32_t)(uintptr_t)("    test12..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0xC0000005;
        sub_401440(0xC0000005);
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        stack_storage->var_m4C = stack_storage->var_m4C + 1;
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
            sub_401440(0);
            __asm { fwait };
        } __except (GetExceptionCode() == 0) {
            t74_80 = (int32_t)stack_storage->var_m4C;
            if (t74_80 != 1) {
                *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = t74_80;
                *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
            } else {
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded...";
                sub_403DA0((int32_t)(uintptr_t)("succeeded..."));
            }
            v129 = stack_storage->var_m4C + 1;
            stack_storage->var_m4C = v129;
            v130 = v129;
            goto L_401BCB;
        }
        v130 = (int32_t)stack_storage->var_m4C;
L_401BCB:
        ;
        v131 = v130;
        goto L_401BD2;
    }
    v131 = (int32_t)stack_storage->var_m4C;
L_401BD2:
    ;
    if (v131 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v131;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test13...";
    sub_403DA0((int32_t)(uintptr_t)("    test13..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
        *(uint32_t *)&stack_storage->var_mF8 = 0;
        stack_storage->var_mFC = (uintptr_t)&stack_storage->var_m4C;
        sub_401460((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m4C), (void*)(uintptr_t)(0), 0);
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        stack_storage->var_m4C = stack_storage->var_m4C + 1;
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
            sub_401440(0);
            __asm { fwait };
        } __except (GetExceptionCode() == 0) {
            t74_96 = (int32_t)stack_storage->var_m4C;
            if (t74_96 != 1) {
                *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = t74_96;
                *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
            } else {
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded...";
                sub_403DA0((int32_t)(uintptr_t)("succeeded..."));
            }
            v145 = stack_storage->var_m4C + 1;
            stack_storage->var_m4C = v145;
            v146 = v145;
            goto L_401CB3;
        }
        v146 = (int32_t)stack_storage->var_m4C;
L_401CB3:
        ;
        v147 = v146;
        goto L_401CBA;
    }
    v147 = (int32_t)stack_storage->var_m4C;
L_401CBA:
    ;
    if (v147 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v147;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test14...";
    sub_403DA0((int32_t)(uintptr_t)("    test14..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0xC0000005;
            sub_401440(0xC0000005);
            __asm { fwait };
        } __except (GetExceptionCode() == 0xC0000005) {
            stack_storage->var_m4C = stack_storage->var_m4C + 1;
            __asm { fwait };
            goto L_401D67;
        }
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401D6C */
        stack_storage->var_m4C = stack_storage->var_m4C + 1;
    }
    v157 = (int32_t)stack_storage->var_m4C;
    while (1) {
        if (v157 != 2) {
            *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v157;
            *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
            sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
            break;
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
        break;
L_401D67:
        ;
        v157 = (int32_t)stack_storage->var_m4C;
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test15...";
    sub_403DA0((int32_t)(uintptr_t)("    test15..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_401DC8;
        #endif
        __try {
            stack_storage->var_m4C = 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x401DBC */
            stack_storage->var_m4C = stack_storage->var_m4C + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_401DC8;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_401DC8:
        __asm { fwait };
        goto L_401DD7;
    } __finally {
        /* finally handler @ 0x401DF2 */
        stack_storage->var_m4C = stack_storage->var_m4C + 1;
    }
L_401DD7:
    ;
    t74_110 = (int32_t)stack_storage->var_m4C;
    if (t74_110 != 3) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = t74_110;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test16...";
    sub_403DA0((int32_t)(uintptr_t)("    test16..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            __asm { fwait };
            __try {
                stack_storage->var_m4C = 1;
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0xC0000095;
                sub_401440(0xC0000095);
                __asm { fwait };
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                stack_storage->var_m4C = stack_storage->var_m4C + 1;
                __asm { fwait };
                goto L_401E9E;
            }
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x401EA3 */
            stack_storage->var_m4C = stack_storage->var_m4C + 1;
        }
        while (1) {
            __asm { fwait };
            __leave;
L_401E9E:
            ;
        }
    } __finally {
        /* finally handler @ 0x401EAB */
        stack_storage->var_m4C = stack_storage->var_m4C + 1;
    }
    v175 = (int32_t)stack_storage->var_m4C;
    if (v175 != 4) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v175;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test17...";
    sub_403DA0((int32_t)(uintptr_t)("    test17..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_401F02;
        #endif
        __try {
            stack_storage->var_m4C = 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x401EFB */
            stack_storage->var_m4C = stack_storage->var_m4C + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_401F02;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_401F02:
        ;
        __asm { fwait };
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401F2F */
        stack_storage->var_m4C = stack_storage->var_m4C + 1;
    }
    v181 = (int32_t)stack_storage->var_m4C;
    if (v181 != 3) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v181;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test18...";
    sub_403DA0((int32_t)(uintptr_t)("    test18..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m4C = 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)&stack_storage->var_m4C;
        *(uint32_t *)&stack_storage->var_mF8 = 0xC0000005;
        sub_401270(0xC0000005, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m4C));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401F9A */
        stack_storage->var_m4C = stack_storage->var_m4C + 1;
    }
    v190 = (int32_t)stack_storage->var_m4C;
    if (v190 != 4) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v190;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test19...";
    sub_403DA0((int32_t)(uintptr_t)("    test19..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m4C = 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)&stack_storage->var_m4C;
        sub_401490((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m4C));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x402001 */
        stack_storage->var_m4C = stack_storage->var_m4C + 1;
    }
    v198 = (int32_t)stack_storage->var_m4C;
    if (v198 != 5) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v198;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test20...";
    sub_403DA0((int32_t)(uintptr_t)("    test20..."));
    stack_storage->var_m4C = 0;
    *(uint32_t *)&stack_storage->var_mF8 = (uint32_t)(uintptr_t)&g_409000_bytes.b[4];
    stack_storage->var_mFC = 0xFFFFFFFE;
    if (__neverd_eh4_setjmp((int32_t *)&stack_storage->var_m48, 3, sub_406593, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[4])) {
        v209 = stack_storage->var_m4C + 1;
        stack_storage->var_m4C = v209;
        if (v209 != 2) {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v209;
            *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
            sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
            sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
        }
    } else {
        stack_storage->var_m4C = stack_storage->var_m4C + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 1;
        *(int32_t *)&stack_storage->var_mF8 = (uintptr_t)&stack_storage->var_m48;
        _longjmpex((int32_t *)&stack_storage->var_m48, 1);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test21...";
    sub_403DA0((int32_t)(uintptr_t)("    test21..."));
    stack_storage->var_m4C = 0;
    *(uint32_t *)&stack_storage->var_mF8 = (uint32_t)(uintptr_t)&g_409000_bytes.b[4];
    stack_storage->var_mFC = 0xFFFFFFFE;
    if (__neverd_eh4_setjmp((int32_t *)&stack_storage->var_m48, 3, sub_406593, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[4])) {
        v220 = stack_storage->var_m4C + 1;
        stack_storage->var_m4C = v220;
        if (v220 != 3) {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v220;
            *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
            sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
            sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
        }
    } else {
        __asm { fwait };
        __try {
            stack_storage->var_m4C = stack_storage->var_m4C + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x403CA7 */
            stack_storage->var_m4C = stack_storage->var_m4C + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 1;
            *(int32_t *)&stack_storage->var_mF8 = (uintptr_t)&stack_storage->var_m48;
            _longjmpex((int32_t *)&stack_storage->var_m48, 1);
        }
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test22...";
    sub_403DA0((int32_t)(uintptr_t)("    test22..."));
    stack_storage->var_m4C = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uint32_t)(uintptr_t)&g_409000_bytes.b[4];
        *(uint32_t *)&stack_storage->var_mF8 = 0x1D;
        stack_storage->var_mFC = (uint32_t)(uintptr_t)sub_406593;
        stack_storage->var_m100 = 3;
        stack_storage->var_m104 = (uintptr_t)&stack_storage->var_m48;
        __neverd_eh4_setjmp((int32_t *)&stack_storage->var_m48, 3, sub_406593, 0x1D, (uint32_t)(uintptr_t)&g_409000_bytes.b[4]);
        stack_storage->var_m4C = stack_storage->var_m4C + 1;
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x40213A */
        v232 = stack_storage->var_m4C + 1;
        stack_storage->var_m4C = v232;
        if (v232 == 2) {
            stack_storage->var_m4C = 3;
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 1;
            *(int32_t *)&stack_storage->var_mF8 = (uintptr_t)&stack_storage->var_m48;
            _longjmpex((int32_t *)&stack_storage->var_m48, 1);
        }
    }
    v234 = (int32_t)stack_storage->var_m4C;
    if (v234 != 5) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v234;
        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test23...";
    sub_403DA0((int32_t)(uintptr_t)("    test23..."));
    stack_storage->var_m4C = 0;
    *(uint32_t *)&stack_storage->var_mF8 = (uint32_t)(uintptr_t)&g_409000_bytes.b[4];
    stack_storage->var_mFC = 0xFFFFFFFE;
    if (__neverd_eh4_setjmp((int32_t *)&stack_storage->var_m48, 3, sub_406593, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[4])) {
        while (1) {
            v255 = stack_storage->var_m4C + 1;
            stack_storage->var_m4C = v255;
            v254 = v255;
            while (1) {
                if (v254 != 3) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v254;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test24...";
                sub_403DA0((int32_t)(uintptr_t)("    test24..."));
                stack_storage->var_m4C = 0;
                *(uint32_t *)&stack_storage->var_mF8 = (uint32_t)(uintptr_t)&g_409000_bytes.b[4];
                stack_storage->var_mFC = 0xFFFFFFFE;
                v267 = __neverd_eh4_setjmp((int32_t *)&stack_storage->var_m48, 3, sub_406593, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[4]);
                if (v267 == 0) {
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                __asm { fwait };
                                __try {
                                    stack_storage->var_m4C = stack_storage->var_m4C + 1;
                                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v267;
                                    *(int32_t *)&stack_storage->var_mF8 = v267;
                                    stack_storage->var_mFC = v267;
                                    stack_storage->var_m100 = 0xC0000095;
                                    RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                                    __asm { fwait };
                                } __finally {
                                    /* finally handler @ 0x40225A */
                                    stack_storage->var_m4C = stack_storage->var_m4C + 1;
                                }
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x403D0A */
                                stack_storage->var_m4C = stack_storage->var_m4C + 1;
                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 1;
                                *(int32_t *)&stack_storage->var_mF8 = (uintptr_t)&stack_storage->var_m48;
                                _longjmpex((int32_t *)&stack_storage->var_m48, 1);
                            }
                        } __finally {
                            /* finally handler @ 0x402262 */
                            stack_storage->var_m4C = stack_storage->var_m4C + 1;
                        }
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v278 = stack_storage->var_m4C + 1;
                        stack_storage->var_m4C = v278;
                        v279 = v278;
                        goto L_402296;
                    }
                }
                v280 = stack_storage->var_m4C + 1;
                stack_storage->var_m4C = v280;
                v279 = v280;
L_402296:
                ;
                if (v279 != 5) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v279;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test25...";
                sub_403DA0((int32_t)(uintptr_t)("    test25..."));
                stack_storage->var_m4C = 0;
                *(uint32_t *)&stack_storage->var_mF8 = (uint32_t)(uintptr_t)&g_409000_bytes.b[4];
                stack_storage->var_mFC = 0xFFFFFFFE;
                if (__neverd_eh4_setjmp((int32_t *)&stack_storage->var_m48, 3, sub_406593, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[4])) {
                    v293 = stack_storage->var_m4C + 1;
                    stack_storage->var_m4C = v293;
                    v294 = v293;
L_402338:
                    ;
                    if (v294 != 7) {
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v294;
                        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                        goto L_40235A;
                    }
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                    goto L_40235A;
                } else {
                    __asm { fwait };
                }
                __try {
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m4C = stack_storage->var_m4C + 1;
                            *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)&stack_storage->var_m4C;
                            *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)&stack_storage->var_m48;
                            sub_4011D0((uintptr_t)&stack_storage->var_m48, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m4C));
                            v300 = (uintptr_t)&stack_storage->var_mF8;
                        } __finally {
                            /* finally handler @ 0x4022EF */
                            stack_storage->var_m4C = stack_storage->var_m4C + 1;
                        }
                    } __finally {
                        /* finally handler @ 0x40230F */
                        stack_storage->var_m4C = stack_storage->var_m4C + 1;
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v304 = stack_storage->var_m4C + 1;
                    stack_storage->var_m4C = v304;
                    v294 = v304;
                    goto L_402338;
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
                                        stack_storage->var_m4C = stack_storage->var_m4C + 1;
                                        v319 = v300 - 4;
                                        *(int32_t *)(v300 - 4) = (uintptr_t)&stack_storage->var_m4C;
                                        sub_4011D0((uintptr_t)&stack_storage->var_m48, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m4C));
                                        __asm { fwait };
                                    } __finally {
                                        /* finally handler @ 0x402391 */
                                        stack_storage->var_m4C = stack_storage->var_m4C + 1;
                                    }
                                } __finally {
                                    /* finally handler @ 0x403D83 */
                                    stack_storage->var_m4C = stack_storage->var_m4C + 1;
                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 1;
                                    *(int32_t *)&stack_storage->var_mF8 = (uintptr_t)&stack_storage->var_m48;
                                    _longjmpex((int32_t *)&stack_storage->var_m48, 1);
                                }
                            } __finally {
                                /* finally handler @ 0x402399 */
                                stack_storage->var_m4C = stack_storage->var_m4C + 1;
                            }
                        }
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v326 = stack_storage->var_m4C + 1;
                        stack_storage->var_m4C = v326;
                        v315 = v326;
                        goto L_4023CB;
                    }
L_40235A:
                    ;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test26...";
                    sub_403DA0((int32_t)(uintptr_t)("    test26..."));
                    stack_storage->var_m4C = 0;
                    *(uint32_t *)&stack_storage->var_mF8 = (uint32_t)(uintptr_t)&g_409000_bytes.b[4];
                    stack_storage->var_mFC = 0xFFFFFFFE;
                    if (!__neverd_eh4_setjmp((int32_t *)&stack_storage->var_m48, 3, sub_406593, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[4])) {
                        v300 = (uintptr_t)&stack_storage->var_mF0;
                        continue;
                    }
                    break;
                }
                v314 = stack_storage->var_m4C + 1;
                stack_storage->var_m4C = v314;
                v315 = v314;
L_4023CB:
                ;
                if (v315 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v315;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test27...";
                sub_403DA0((int32_t)(uintptr_t)("    test27..."));
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m4C = stack_storage->var_m4C + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)&stack_storage->var_m4C;
                        sub_401330((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m4C));
                        __asm { fwait };
                    } __except (sub_4013C0(GetExceptionInformation(), (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m4C))) {
                        stack_storage->var_m4C = stack_storage->var_m4C + 2;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v332 = stack_storage->var_m4C + 3;
                    stack_storage->var_m4C = v332;
                    v333 = v332;
                    goto L_402470;
                }
                v333 = (int32_t)stack_storage->var_m4C;
L_402470:
                ;
                if (v333 != 0x37) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v333;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test28...";
                sub_403DA0((int32_t)(uintptr_t)("    test28..."));
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)&stack_storage->var_m4C;
                    *(uint32_t *)&stack_storage->var_mF8 = 0x10000;
                    stack_storage->var_mFC = 0x7FFF0000;
                    sub_4010A0(0x7FFF0000, 0x10000, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m4C));
                    __asm { fwait };
                } __except (GetExceptionCode() == 0xC0000095) {
                    v343 = stack_storage->var_m4C + 1;
                    stack_storage->var_m4C = v343;
                    v344 = v343;
                    goto L_4024FF;
                }
                v344 = (int32_t)stack_storage->var_m4C;
L_4024FF:
                ;
                if (v344 != 2) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v344;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test29...";
                sub_403DA0((int32_t)(uintptr_t)("    test29..."));
                *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"skipped\n";
                sub_403DA0((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mFC = (uintptr_t)"    test30...";
                sub_403DA0((int32_t)(uintptr_t)("    test30..."));
                stack_storage->var_m4C = 0;
                v352 = 0;
                v353 = 0;
                v354 = 0;
                v355 = 0;
                while (1) {
                    stack_storage->var_m50 = v353;
                    if (v354 >= 10) {
                        if (v352 != 0xF) {
                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v352;
                            *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                            sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                        } else {
                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                            sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                        }
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test31...";
                        sub_403DA0((int32_t)(uintptr_t)("    test31..."));
                        stack_storage->var_m4C = 0;
                        v369 = 0;
                        v370 = 0;
                        v371 = 0;
                        v372 = 0;
                        while (1) {
                            stack_storage->var_m50 = v371;
                            if (v370 >= 10) {
                                if (v369 != 0x28) {
                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v369;
                                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                } else {
                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                                }
                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test32...";
                                sub_403DA0((int32_t)(uintptr_t)("    test32..."));
                                stack_storage->var_m4C = 0;
                                v382 = 0;
                                v383 = 0;
                                v384 = 0;
                                v385 = 0;
                                while (1) {
                                    stack_storage->var_m50 = v383;
                                    if (v384 >= 10) {
                                        if (v382 != 0x1E) {
                                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v382;
                                            *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                                            sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                        } else {
                                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                                            sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                                        }
                                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test33...";
                                        sub_403DA0((int32_t)(uintptr_t)("    test33..."));
                                        stack_storage->var_m4C = 0;
                                        v404 = 0;
                                        v405 = 0;
                                        v406 = 0;
                                        v407 = 0;
                                        while (1) {
                                            stack_storage->var_m50 = v406;
                                            if (v405 >= 10) {
                                                if (v404 != 0x69) {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v404;
                                                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                                                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test34...";
                                                sub_403DA0((int32_t)(uintptr_t)("    test34..."));
                                                v419 = 0;
                                                v420 = 0;
                                                v421 = 0;
                                                v422 = 0;
                                                while (1) {
                                                    stack_storage->var_m50 = v420;
                                                    stack_storage->var_m4C = v419;
                                                    if (v421 < 10) {
                                                        __asm { fwait };
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        {
                                                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                                            int __neverd_seh_state[16];
                                                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402818;
                                                        #endif
                                                        __try {
                                                            if ((uint8_t)(v422 & 1) == 0) {
                                                                stack_storage->var_m4C = v419 + 1;
                                                            }
                                                            __asm { fwait };
                                                        } __finally {
                                                            /* finally handler @ 0x40280C */
                                                            t74_203 = stack_storage->var_m4C;
                                                            t74_204 = stack_storage->var_m50;
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            __neverd_seh_restore(__neverd_seh_state, 1);
                                                            #else
                                                            goto L_402818;
                                                            #endif
                                                        }
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        }
                                                        #endif
L_402818:
                                                        ;
                                                        v427 = t74_204 + 1;
                                                        v419 = t74_203 + 2;
                                                        v420 = v427;
                                                        v421 = v427;
                                                        v422 = v427;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v419 != 0x19) {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v419;
                                                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                                                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test35...";
                                                sub_403DA0((int32_t)(uintptr_t)("    test35..."));
                                                stack_storage->var_m4C = 0;
                                                v431 = 0;
                                                v432 = 0;
                                                v433 = 0;
                                                v434 = 0;
                                                while (1) {
                                                    stack_storage->var_m50 = v433;
                                                    if (v432 < 10) {
                                                        __asm { fwait };
                                                        __try {
                                                            __asm { fwait };
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            {
                                                                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                                                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                                                int __neverd_seh_state[16];
                                                                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402896;
                                                            #endif
                                                            __try {
                                                                if ((uint8_t)(v434 & 1) == 0) {
                                                                    stack_storage->var_m4C = v431 + 1;
                                                                }
                                                                __asm { fwait };
                                                            } __finally {
                                                                /* finally handler @ 0x402885 */
                                                                t74_207 = stack_storage->var_m50;
                                                                stack_storage->var_m4C = stack_storage->var_m4C + 2;
                                                                #if defined(__clang__) && defined(_MSC_VER)
                                                                __neverd_seh_restore(__neverd_seh_state, 1);
                                                                #else
                                                                goto L_402896;
                                                                #endif
                                                            }
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            }
                                                            #endif
L_402896:
                                                            __asm { fwait };
                                                            goto L_4028A8;
                                                        } __finally {
                                                            /* finally handler @ 0x4028AD */
                                                            stack_storage->var_m4C = stack_storage->var_m4C + 5;
                                                        }
L_4028A8:
                                                        ;
                                                        v440 = t74_207 + 1;
                                                        v431 = (int32_t)stack_storage->var_m4C;
                                                        v432 = v440;
                                                        v433 = v440;
                                                        v434 = v440;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v431 != 0x4B) {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v431;
                                                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                                                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test36...";
                                                sub_403DA0((int32_t)(uintptr_t)("    test36..."));
                                                v444 = 0;
                                                v445 = 0;
                                                v446 = 0;
                                                v447 = 0;
                                                while (1) {
                                                    stack_storage->var_m50 = v445;
                                                    stack_storage->var_m4C = v444;
                                                    if (v446 < 10) {
                                                        __asm { fwait };
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        {
                                                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                                            int __neverd_seh_state[16];
                                                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402959;
                                                        #endif
                                                        __try {
                                                            __asm { fwait };
                                                            __try {
                                                                if ((uint8_t)(v447 & 1) == 0) {
                                                                    stack_storage->var_m4C = v444 + 1;
                                                                }
                                                                __asm { fwait };
                                                            } __finally {
                                                                /* finally handler @ 0x402940 */
                                                                stack_storage->var_m4C = stack_storage->var_m4C + 2;
                                                            }
                                                            stack_storage->var_m4C = stack_storage->var_m4C + 4;
                                                            __asm { fwait };
                                                        } __finally {
                                                            /* finally handler @ 0x40294D */
                                                            t74_214 = stack_storage->var_m4C;
                                                            t74_215 = stack_storage->var_m50;
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            __neverd_seh_restore(__neverd_seh_state, 1);
                                                            #else
                                                            goto L_402959;
                                                            #endif
                                                        }
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        }
                                                        #endif
L_402959:
                                                        v454 = t74_215 + 1;
                                                        v444 = t74_214 + 5;
                                                        v445 = v454;
                                                        v446 = v454;
                                                        v447 = v454;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v444 != 0x73) {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v444;
                                                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                                                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test37...";
                                                sub_403DA0((int32_t)(uintptr_t)("    test37..."));
                                                v458 = 0;
                                                v459 = 0;
                                                v460 = 0;
                                                v461 = 0;
                                                v462 = 0;
                                                while (1) {
                                                    stack_storage->var_m50 = v459;
                                                    stack_storage->var_m4C = v458;
                                                    if (v461 < 10) {
                                                        __asm { fwait };
                                                        __try {
                                                            if (v462 & 1) {
                                                                __asm { fwait };
                                                                goto L_4029B5;
                                                            }
                                                            t74_218 = v460 + 1;
                                                            stack_storage->var_m4C = t74_218;
                                                            __asm { fwait };
                                                            v465 = t74_218;
                                                            v466 = v459;
                                                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                                                            v465 = stack_storage->var_m4C + 0x28;
                                                            v466 = (int32_t)stack_storage->var_m50;
                                                        }
                                                        v468 = v465 + 2;
                                                        v469 = v466 + 1;
                                                        v458 = v468;
                                                        v459 = v469;
                                                        v460 = v468;
                                                        v461 = v469;
                                                        v462 = v469;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                v470 = v458;
                                                goto L_4029B8;
                                            }
                                            __asm { fwait };
                                            __try {
                                                __asm { fwait };
                                                __try {
                                                    if ((uint8_t)(v407 & 1) == 0) {
                                                        __asm { fwait };
                                                        goto L_40275E;
                                                    }
                                                    stack_storage->var_m4C = v404 + 1;
                                                    __asm { fwait };
                                                } __finally {
                                                    /* finally handler @ 0x402792 */
                                                    stack_storage->var_m4C = stack_storage->var_m4C + 2;
                                                }
                                                stack_storage->var_m4C = stack_storage->var_m4C + 3;
                                                __asm { fwait };
                                            } __finally {
                                                /* finally handler @ 0x40279F */
                                                stack_storage->var_m4C = stack_storage->var_m4C + 4;
                                            }
                                            v413 = stack_storage->var_m4C + 5;
                                            stack_storage->var_m4C = v413;
                                            v414 = v413;
L_40278D:
                                            v415 = v406 + 1;
                                            v404 = v414;
                                            v405 = v415;
                                            v406 = v415;
                                            v407 = v415;
                                        }
                                    }
                                    __asm { fwait };
                                    __try {
                                        __asm { fwait };
                                        __try {
                                            if ((uint8_t)(v385 & 1) == 0) {
                                                __asm { fwait };
                                                goto L_40268F;
                                            }
                                            v388 = v382 + 1;
                                            stack_storage->var_m4C = v388;
                                            __asm { fwait };
                                            v389 = v388;
                                            v390 = v383;
                                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                                            v392 = stack_storage->var_m4C + 10;
                                            stack_storage->var_m4C = v392;
                                            v389 = v392;
                                            v390 = (int32_t)stack_storage->var_m50;
                                        }
                                        v393 = v389 + 2;
                                        stack_storage->var_m4C = v393;
                                        __asm { fwait };
                                        v394 = v393;
                                        v395 = v390;
                                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                                        v394 = stack_storage->var_m4C + 0x14;
                                        v395 = (int32_t)stack_storage->var_m50;
                                    }
                                    v397 = v394 + 3;
                                    stack_storage->var_m4C = v397;
                                    v398 = v397;
                                    v399 = v395;
L_4026ED:
                                    ;
                                    v400 = v399 + 1;
                                    v382 = v398;
                                    v383 = v400;
                                    v384 = v400;
                                    v385 = v400;
                                }
                            }
                            __asm { fwait };
                            __try {
                                if ((uint8_t)(v372 & 1) == 0) {
                                    __asm { fwait };
                                    goto L_402600;
                                }
                                stack_storage->var_m4C = v369 + 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x402621 */
                                stack_storage->var_m4C = stack_storage->var_m4C + 2;
                            }
                            v376 = stack_storage->var_m4C + 3;
                            stack_storage->var_m4C = v376;
                            v377 = v376;
L_40261C:
                            v378 = v371 + 1;
                            v369 = v377;
                            v370 = v378;
                            v371 = v378;
                            v372 = v378;
                        }
                    }
                    __asm { fwait };
                    __try {
                        if ((uint8_t)(v355 & 1) == 0) {
                            __asm { fwait };
                            goto L_402568;
                        }
                        v358 = v352 + 1;
                        stack_storage->var_m4C = v358;
                        __asm { fwait };
                        v359 = v358;
                        v360 = v353;
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v359 = stack_storage->var_m4C + 0x28;
                        v360 = (int32_t)stack_storage->var_m50;
                    }
                    v362 = v359 + 2;
                    stack_storage->var_m4C = v362;
                    v363 = v362;
                    v364 = v360;
L_40259A:
                    ;
                    v365 = v364 + 1;
                    v352 = v363;
                    v353 = v365;
                    v354 = v365;
                    v355 = v365;
                }
L_402568:
                ;
                v363 = (int32_t)stack_storage->var_m4C;
                v364 = v353;
                goto L_40259A;
L_402600:
                ;
                v377 = (int32_t)stack_storage->var_m4C;
                goto L_40261C;
L_40268F:
                ;
                v398 = (int32_t)stack_storage->var_m4C;
                v399 = v383;
                goto L_4026ED;
L_40275E:
                ;
                v414 = (int32_t)stack_storage->var_m4C;
                goto L_40278D;
L_4029B5:
                ;
                v470 = (int32_t)stack_storage->var_m4C;
L_4029B8:
                ;
                if (v470 != 3) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v470;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test38...";
                sub_403DA0((int32_t)(uintptr_t)("    test38..."));
                v474 = 0;
                v475 = 0;
                v476 = 0;
                v477 = 0;
                v478 = 0;
                while (1) {
                    stack_storage->var_m50 = v475;
                    stack_storage->var_m4C = v474;
                    if (v477 < 10) {
                        __asm { fwait };
                        __try {
                            if (v478 & 1) {
                                __asm { fwait };
                                goto L_402A4E;
                            }
                            stack_storage->var_m4C = v476 + 1;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x402A83 */
                            stack_storage->var_m4C = stack_storage->var_m4C + 2;
                        }
                        v480 = stack_storage->var_m4C;
                        v482 = stack_storage->var_m50 + 1;
                        v474 = v480 + 3;
                        v475 = v482;
                        v476 = v480 + 3;
                        v477 = v482;
                        v478 = v482;
                        continue;
                    }
                    v483 = v474;
                    goto L_402A51;
                }
L_402A4E:
                ;
                v483 = (int32_t)stack_storage->var_m4C;
L_402A51:
                ;
                if (v483 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v483;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test39...";
                sub_403DA0((int32_t)(uintptr_t)("    test39..."));
                v488 = 0;
                v489 = 0;
                v490 = 0;
                v491 = 0;
                while (1) {
                    stack_storage->var_m50 = v489;
                    stack_storage->var_m4C = v488;
                    if (v490 < 10) {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                if (v491 & 1) {
                                    __asm { fwait };
                                    goto L_402AD8;
                                }
                                v494 = v488 + 1;
                                stack_storage->var_m4C = v494;
                                __asm { fwait };
                                v495 = v494;
                                v496 = v489;
                            } __except (EXCEPTION_EXECUTE_HANDLER) {
                                v498 = stack_storage->var_m4C + 10;
                                stack_storage->var_m4C = v498;
                                v495 = v498;
                                v496 = (int32_t)stack_storage->var_m50;
                            }
                            v499 = v495 + 2;
                            stack_storage->var_m4C = v499;
                            __asm { fwait };
                            v500 = v499;
                            v501 = v496;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            v500 = stack_storage->var_m4C + 0x14;
                            v501 = (int32_t)stack_storage->var_m50;
                        }
                        v503 = v501 + 1;
                        v488 = v500 + 3;
                        v489 = v503;
                        v490 = v503;
                        v491 = v503;
                        continue;
                    }
                    v504 = v488;
                    goto L_402ADB;
                }
L_402AD8:
                ;
                v504 = (int32_t)stack_storage->var_m4C;
L_402ADB:
                ;
                if (v504 != 6) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v504;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test40...";
                sub_403DA0((int32_t)(uintptr_t)("    test40..."));
                v508 = 0;
                v509 = 0;
                v510 = 0;
                v511 = 0;
                v512 = 0;
                while (1) {
                    stack_storage->var_m50 = v509;
                    stack_storage->var_m4C = v508;
                    if (v511 < 10) {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                if (v512 & 1) {
                                    __asm { fwait };
                                    goto L_402BA4;
                                }
                                stack_storage->var_m4C = v510 + 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x402BEC */
                                stack_storage->var_m4C = stack_storage->var_m4C + 2;
                            }
                            stack_storage->var_m4C = stack_storage->var_m4C + 3;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x402BF9 */
                            stack_storage->var_m4C = stack_storage->var_m4C + 4;
                        }
                        v516 = stack_storage->var_m4C;
                        v518 = stack_storage->var_m50 + 1;
                        v508 = v516 + 5;
                        v509 = v518;
                        v510 = v516 + 5;
                        v511 = v518;
                        v512 = v518;
                        continue;
                    }
                    v519 = v508;
                    goto L_402BA7;
                }
L_402BA4:
                ;
                v519 = (int32_t)stack_storage->var_m4C;
L_402BA7:
                ;
                if (v519 != 0x15) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v519;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test41...";
                sub_403DA0((int32_t)(uintptr_t)("    test41..."));
                stack_storage->var_m4C = 0;
                stack_storage->var_m50 = 0;
                __asm { fwait };
                #if defined(__clang__) && defined(_MSC_VER)
                {
                    extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                    extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                    int __neverd_seh_state[16];
                    if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402C48;
                #endif
                __try {
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402C3F */
                    v525 = stack_storage->var_m4C + 2;
                    stack_storage->var_m4C = v525;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_402C48;
                    #endif
                }
                #if defined(__clang__) && defined(_MSC_VER)
                }
                #endif
L_402C48:
                ;
                if (v525 != 2) {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v525;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test42...";
                sub_403DA0((int32_t)(uintptr_t)("    test42..."));
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    #if defined(__clang__) && defined(_MSC_VER)
                    {
                        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                        int __neverd_seh_state[16];
                        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402CC0;
                    #endif
                    __try {
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x402CB2 */
                        stack_storage->var_m4C = stack_storage->var_m4C + 2;
                        #if defined(__clang__) && defined(_MSC_VER)
                        __neverd_seh_restore(__neverd_seh_state, 1);
                        #else
                        goto L_402CC0;
                        #endif
                    }
                    #if defined(__clang__) && defined(_MSC_VER)
                    }
                    #endif
L_402CC0:
                    __asm { fwait };
                    goto L_402CD2;
                } __finally {
                    /* finally handler @ 0x402CEA */
                    stack_storage->var_m4C = stack_storage->var_m4C + 5;
                }
L_402CD2:
                ;
                v531 = (int32_t)stack_storage->var_m4C;
                if (v531 != 7) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v531;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test43...";
                sub_403DA0((int32_t)(uintptr_t)("    test43..."));
                stack_storage->var_m4C = 0;
                stack_storage->var_m50 = 0;
                __asm { fwait };
                #if defined(__clang__) && defined(_MSC_VER)
                {
                    extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                    extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                    int __neverd_seh_state[16];
                    if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402D6C;
                #endif
                __try {
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x402D59 */
                        stack_storage->var_m4C = stack_storage->var_m4C + 2;
                    }
                    stack_storage->var_m4C = stack_storage->var_m4C + 4;
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402D63 */
                    v540 = stack_storage->var_m4C + 5;
                    stack_storage->var_m4C = v540;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_402D6C;
                    #endif
                }
                #if defined(__clang__) && defined(_MSC_VER)
                }
                #endif
L_402D6C:
                ;
                if (v540 != 0xB) {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v540;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test44...";
                sub_403DA0((int32_t)(uintptr_t)("    test44..."));
                stack_storage->var_m4C = 0;
                stack_storage->var_m50 = 1;
                t74_252 = stack_storage->var_m54;
                if (t74_252) {
                    if (t74_252 != 1) {
                        v544 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            v546 = stack_storage->var_m4C + 0x2A;
                            stack_storage->var_m4C = v546;
                            v544 = v546;
                            goto L_402DE4;
                        }
                        v544 = (int32_t)stack_storage->var_m4C;
                    }
L_402DE4:
                    ;
                    if (v544 == 0) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v548 = v544;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v548;
                        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m4C = 100;
                    v548 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v548;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test45...";
                sub_403DA0((int32_t)(uintptr_t)("    test45..."));
                stack_storage->var_m4C = 0;
                t74_256 = stack_storage->var_m54;
                if (t74_256) {
                    if (t74_256 != 1) {
                        v552 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            goto L_402E47;
                        } __finally {
                            /* finally handler @ 0x402E4C */
                            stack_storage->var_m4C = stack_storage->var_m4C + 2;
                        }
L_402E47:
                        ;
                        v552 = (int32_t)stack_storage->var_m4C;
                    }
                    if (v552 == 2) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v555 = v552;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v555;
                        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m4C = 100;
                    v555 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v555;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test46...";
                sub_403DA0((int32_t)(uintptr_t)("    test46..."));
                stack_storage->var_m4C = 0;
                t74_259 = stack_storage->var_m54;
                if (t74_259) {
                    if (t74_259 != 1) {
                        v558 = 0;
                        goto L_402EFF;
                    }
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            v560 = stack_storage->var_m4C + 10;
                            stack_storage->var_m4C = v560;
                            v561 = v560 + 2;
                            stack_storage->var_m4C = v561;
                            __asm { fwait };
                            v562 = v561;
                            goto L_402EF2;
                        }
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v562 = stack_storage->var_m4C + 0x14;
                        v563 = v562 + 3;
                        stack_storage->var_m4C = v563;
                        v558 = v563;
                        goto L_402EFF;
                    }
                    v558 = (int32_t)stack_storage->var_m4C;
                    goto L_402EFF;
                } else {
                    stack_storage->var_m4C = 100;
                    v565 = 100;
                    goto L_402F1A;
                }
L_402EF2:
                ;
                v563 = v562 + 3;
                stack_storage->var_m4C = v563;
                v558 = v563;
L_402EFF:
                ;
                if (v558 == 0) {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                } else {
                    v565 = v558;
L_402F1A:
                    ;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v565;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test47...";
                sub_403DA0((int32_t)(uintptr_t)("    test47..."));
                stack_storage->var_m4C = 0;
                t74_266 = stack_storage->var_m54;
                if (t74_266) {
                    if (t74_266 != 1) {
                        v569 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                __asm { fwait };
                                goto L_402F6A;
                            } __finally {
                                /* finally handler @ 0x402F6F */
                                stack_storage->var_m4C = stack_storage->var_m4C + 2;
                            }
                        } __finally {
                            /* finally handler @ 0x402FA6 */
                            stack_storage->var_m4C = stack_storage->var_m4C + 4;
                        }
L_402F6A:
                        ;
                        v569 = (int32_t)stack_storage->var_m4C;
                    }
                    if (v569 == 6) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v573 = v569;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v573;
                        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m4C = 100;
                    v573 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v573;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test48...";
                sub_403DA0((int32_t)(uintptr_t)("    test48..."));
                stack_storage->var_m4C = 0;
                t74_269 = stack_storage->var_m54;
                if (t74_269) {
                    if (t74_269 != 1) {
                        v576 = 0;
                    } else {
                        __asm { fwait };
                        #if defined(__clang__) && defined(_MSC_VER)
                        {
                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                            int __neverd_seh_state[16];
                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40300F;
                        #endif
                        __try {
                            stack_storage->var_m4C = 1;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403003 */
                            v578 = stack_storage->var_m4C + 2;
                            stack_storage->var_m4C = v578;
                            v576 = v578;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_40300F;
                            #endif
                        }
                        #if defined(__clang__) && defined(_MSC_VER)
                        }
                        #endif
                    }
L_40300F:
                    ;
                    if (v576 == 3) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v580 = v576;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v580;
                        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m4C = 100;
                    v580 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v580;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test49...";
                sub_403DA0((int32_t)(uintptr_t)("    test49..."));
                stack_storage->var_m4C = 0;
                t74_274 = stack_storage->var_m54;
                if (t74_274) {
                    if (t74_274 != 1) {
                        v584 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            #if defined(__clang__) && defined(_MSC_VER)
                            {
                                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                int __neverd_seh_state[16];
                                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40308C;
                            #endif
                            __try {
                                stack_storage->var_m4C = 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x40307E */
                                stack_storage->var_m4C = stack_storage->var_m4C + 2;
                                #if defined(__clang__) && defined(_MSC_VER)
                                __neverd_seh_restore(__neverd_seh_state, 1);
                                #else
                                goto L_40308C;
                                #endif
                            }
                            #if defined(__clang__) && defined(_MSC_VER)
                            }
                            #endif
L_40308C:
                            __asm { fwait };
                            goto L_40309E;
                        } __finally {
                            /* finally handler @ 0x4030A3 */
                            stack_storage->var_m4C = stack_storage->var_m4C + 5;
                        }
L_40309E:
                        ;
                        v584 = (int32_t)stack_storage->var_m4C;
                    }
                    if (v584 == 8) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v588 = v584;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v588;
                        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m4C = 100;
                    v588 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v588;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test50...";
                sub_403DA0((int32_t)(uintptr_t)("    test50..."));
                stack_storage->var_m4C = 0;
                t74_280 = stack_storage->var_m54;
                if (t74_280) {
                    if (t74_280 != 1) {
                        v592 = 0;
                    } else {
                        __asm { fwait };
                        #if defined(__clang__) && defined(_MSC_VER)
                        {
                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                            int __neverd_seh_state[16];
                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40314B;
                        #endif
                        __try {
                            __asm { fwait };
                            __try {
                                stack_storage->var_m4C = 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x403135 */
                                stack_storage->var_m4C = stack_storage->var_m4C + 2;
                            }
                            stack_storage->var_m4C = stack_storage->var_m4C + 4;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x40313F */
                            v596 = stack_storage->var_m4C + 5;
                            stack_storage->var_m4C = v596;
                            v592 = v596;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_40314B;
                            #endif
                        }
                        #if defined(__clang__) && defined(_MSC_VER)
                        }
                        #endif
                    }
L_40314B:
                    ;
                    if (v592 == 0xC) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v598 = v592;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v598;
                        *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m4C = 100;
                    v598 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v598;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test51...";
                sub_403DA0((int32_t)(uintptr_t)("    test51..."));
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m70 = 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                    v603 = sub_401000(0);
                    stack_storage->var_m4C = (0 - (uint32_t)(v603 != 0) & 0x61) + 3;
                    __asm { fwait };
                    stack_storage->var_m70 = 0;
                } __finally {
                    /* finally handler @ 0x4031D8 */
                    t74_290 = stack_storage->var_m4C;
                    if (stack_storage->var_m70 == 0) {
                        stack_storage->var_m4C = t74_290 + 5;
                    }
                }
                v606 = (int32_t)stack_storage->var_m4C;
                if (v606 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v606;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test52...";
                sub_403DA0((int32_t)(uintptr_t)("    test52..."));
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m74 = 1;
                    stack_storage->var_m50 = 0;
                    v610 = 0;
                    v611 = 0;
                    while (1) {
                        if (v610 < 10) {
                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v610;
                            v612 = sub_401000(v610);
                            if (v612 == v610) {
                                stack_storage->var_m4C = v611 + 3;
                                __asm { fwait };
                                stack_storage->var_m74 = 0;
                                __leave;
                            }
                        } else {
                            __asm { fwait };
                            stack_storage->var_m74 = 0;
                            __leave;
                        }
                        v614 = v611 + 100;
                        stack_storage->var_m4C = v614;
                        v615 = v610 + 1;
                        stack_storage->var_m50 = v615;
                        v610 = v615;
                        v611 = v614;
                    }
                } __finally {
                    /* finally handler @ 0x403270 */
                    t74_292 = stack_storage->var_m4C;
                    if (stack_storage->var_m74 == 0) {
                        stack_storage->var_m4C = t74_292 + 5;
                    }
                }
                v617 = (int32_t)stack_storage->var_m4C;
                if (v617 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v617;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test53...";
                sub_403DA0((int32_t)(uintptr_t)("    test53..."));
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m90 = 1;
                    stack_storage->var_m4C = 100;
                    if (stack_storage->var_m54 == 1) {
                        stack_storage->var_m4C = 3;
                    }
                    __asm { fwait };
                    stack_storage->var_m90 = 0;
                } __finally {
                    /* finally handler @ 0x4032EF */
                    t74_294 = stack_storage->var_m4C;
                    if (stack_storage->var_m90 == 0) {
                        stack_storage->var_m4C = t74_294 + 5;
                    }
                }
                v623 = (int32_t)stack_storage->var_m4C;
                if (v623 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v623;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test54...";
                sub_403DA0((int32_t)(uintptr_t)("    test54..."));
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m98 = 1;
                    __asm { fwait };
                    __try {
                        stack_storage->var_m94 = 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                        v629 = sub_401000(0);
                        stack_storage->var_m4C = (0 - (uint32_t)(v629 != 0) & 0x61) + 3;
                        __asm { fwait };
                        stack_storage->var_m94 = 0;
                    } __finally {
                        /* finally handler @ 0x40337B */
                        t74_296 = stack_storage->var_m4C;
                        if (stack_storage->var_m94 == 0) {
                            stack_storage->var_m4C = t74_296 + 5;
                        }
                    }
                    v631 = stack_storage->var_m4C;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v631;
                    v632 = sub_401000(v631);
                    if (v632 == v631) {
                        v634 = v631 + 3;
                    } else {
                        v634 = v631 + 100;
                    }
                    stack_storage->var_m4C = v634;
                    __asm { fwait };
                    stack_storage->var_m98 = 0;
                } __finally {
                    /* finally handler @ 0x4033BA */
                    t74_298 = stack_storage->var_m4C;
                    if (stack_storage->var_m98 == 0) {
                        stack_storage->var_m4C = t74_298 + 5;
                    }
                }
                v636 = (int32_t)stack_storage->var_m4C;
                if (v636 != 0x10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v636;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test55...";
                sub_403DA0((int32_t)(uintptr_t)("    test55..."));
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_mA0 = 1;
                    __asm { fwait };
                    #if defined(__clang__) && defined(_MSC_VER)
                    {
                        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                        int __neverd_seh_state[16];
                        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40346E;
                    #endif
                    __try {
                        stack_storage->var_m9C = 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                        v640 = sub_401000(0);
                        stack_storage->var_m4C = (0 - (uint32_t)(v640 != 0) & 0x61) + 3;
                        __asm { fwait };
                        stack_storage->var_m9C = 0;
                    } __finally {
                        /* finally handler @ 0x403461 */
                        if (stack_storage->var_m9C == 0) {
                            stack_storage->var_m4C = stack_storage->var_m4C + 5;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_40346E;
                            #endif
                        }
                    }
                    #if defined(__clang__) && defined(_MSC_VER)
                    }
                    #endif
                    stack_storage->var_m4C = stack_storage->var_m4C + 100;
                    while (1) {
                        __asm { fwait };
                        stack_storage->var_mA0 = 0;
                        __leave;
L_40346E:
                        __asm { fwait };
                    }
                } __finally {
                    /* finally handler @ 0x403479 */
                    t74_304 = stack_storage->var_m4C;
                    if (stack_storage->var_mA0 == 0) {
                        stack_storage->var_m4C = t74_304 + 5;
                    }
                }
                v645 = (int32_t)stack_storage->var_m4C;
                if (v645 != 0xD) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v645;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test56...";
                sub_403DA0((int32_t)(uintptr_t)("    test56..."));
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                    *(uint32_t *)&stack_storage->var_mF8 = 0;
                    stack_storage->var_mFC = 0;
                    stack_storage->var_m100 = 0xC0000095;
                    RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                    __asm { fwait };
                } __except ((int32_t)stack_storage->var_m4C) {
                    __asm { fwait };
                    __try {
                        stack_storage->var_mA4 = 1;
                        stack_storage->var_m4C = stack_storage->var_m4C + 3;
                        __asm { fwait };
                        stack_storage->var_mA4 = 0;
                    } __finally {
                        /* finally handler @ 0x403521 */
                        t74_310 = stack_storage->var_m4C;
                        if (stack_storage->var_mA4 == 0) {
                            stack_storage->var_m4C = t74_310 + 5;
                        }
                    }
                    v658 = (int32_t)stack_storage->var_m4C;
                    goto L_40350C;
                }
                v658 = (int32_t)stack_storage->var_m4C;
L_40350C:
                ;
                if (v658 != 9) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v658;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test57...";
                sub_403DA0((int32_t)(uintptr_t)("    test57..."));
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_mA8 = 1;
                    stack_storage->var_m4C = 1;
                    __asm { fwait };
                    stack_storage->var_mA8 = 0;
                } __finally {
                    /* finally handler @ 0x403591 */
                    if (stack_storage->var_mA8 == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_mAC = 1;
                            stack_storage->var_m4C = stack_storage->var_m4C + 3;
                            __asm { fwait };
                            stack_storage->var_mAC = 0;
                        } __finally {
                            /* finally handler @ 0x4035C0 */
                            t74_315 = stack_storage->var_m4C;
                            if (stack_storage->var_mAC == 0) {
                                stack_storage->var_m4C = t74_315 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v667 = (int32_t)stack_storage->var_m4C;
                if (v667 != 9) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v667;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test58...";
                sub_403DA0((int32_t)(uintptr_t)("    test58..."));
                *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"skipped\n";
                sub_403DA0((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mFC = (uintptr_t)"    test59...";
                sub_403DA0((int32_t)(uintptr_t)("    test59..."));
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                    *(uint32_t *)&stack_storage->var_mF8 = 0;
                    stack_storage->var_mFC = 0;
                    stack_storage->var_m100 = 0xC0000095;
                    RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                    __asm { fwait };
                } __except ((int32_t)stack_storage->var_m4C) {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m4C = stack_storage->var_m4C + 3;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0;
                        stack_storage->var_m100 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                        __asm { fwait };
                    } __except (stack_storage->var_m4C - 3) {
                        v688 = stack_storage->var_m4C + 5;
                        stack_storage->var_m4C = v688;
                        v689 = v688;
                        goto L_403681;
                    }
                    v689 = (int32_t)stack_storage->var_m4C;
L_403681:
                    ;
                    v690 = v689;
                    goto L_403688;
                }
                v690 = (int32_t)stack_storage->var_m4C;
L_403688:
                ;
                if (v690 != 9) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v690;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test60...";
                sub_403DA0((int32_t)(uintptr_t)("    test60..."));
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        stack_storage->var_m4C = stack_storage->var_m4C + 1;
                    }
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                    *(uint32_t *)&stack_storage->var_mF8 = 0;
                    stack_storage->var_mFC = 0;
                    stack_storage->var_m100 = 0xC0000095;
                    RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v702 = stack_storage->var_m4C + 3;
                    stack_storage->var_m4C = v702;
                    v703 = v702;
                    goto L_40371B;
                }
                v703 = (int32_t)stack_storage->var_m4C;
L_40371B:
                ;
                if (v703 != 3) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v703;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test61...";
                sub_403DA0((int32_t)(uintptr_t)("    test61..."));
                *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"skipped\n";
                sub_403DA0((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mFC = (uintptr_t)"    test62...";
                sub_403DA0((int32_t)(uintptr_t)("    test62..."));
                stack_storage->var_m100 = 0;
                stack_storage->var_m104 = 0;
                stack_storage->var_m108 = (uintptr_t)&stack_storage->var_m60;
                t74_330 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
                _controlfp_s((uint32_t *)&stack_storage->var_m60, 0, 0);
                stack_storage->var_m10C = 0x8001F;
                t74_331 = stack_storage->var_m60;
                stack_storage->var_m110 = t74_331 & 0xFFFFFFFB;
                stack_storage->var_m114 = (uintptr_t)&stack_storage->var_m60;
                ((uint32_t (*)())(uintptr_t)(t74_330))((uintptr_t)&stack_storage->var_m60, t74_331 & 0xFFFFFFFB, 0x8001F);
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    t210 = 0x7E444ECD0D33972B;
                    stack_storage->var_mF8 = t210;
                    v722 = __builtin_bit_cast(unsigned _BitInt(80), (long double)(sub_401010((int32_t)t210, (int32_t)((uint64_t)t210 >> 32))));
                    stack_storage->var_mE0 = __builtin_bit_cast(uint64_t, (double)(neverd_x87_narrow64(__builtin_bit_cast(long double, (unsigned _BitInt(80))(v722)))));
                    __asm { fwait };
                    __try {
                        t210_2 = 0x3FF0000000000000;
                        stack_storage->var_mF8 = t210_2;
                        v723 = __builtin_bit_cast(unsigned _BitInt(80), (long double)(sub_401010((int32_t)t210_2, (int32_t)((uint64_t)t210_2 >> 32))));
                        stack_storage->var_mE0 = __builtin_bit_cast(uint64_t, (double)(neverd_x87_narrow64(__builtin_bit_cast(long double, (unsigned _BitInt(80))(v723)))));
                        __asm { fwait };
                        v724 = 0;
                        v725 = t74_330;
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v727 = stack_storage->var_m4C + 3;
                        stack_storage->var_m4C = v727;
                        t74_335 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
                        v724 = v727;
                        v725 = t74_335;
                    }
                    __asm { fwait };
                    v728 = v724;
                    v729 = v725;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v731 = stack_storage->var_m4C + 1;
                    stack_storage->var_m4C = v731;
                    t74_338 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[204]);
                    v728 = v731;
                    v729 = t74_338;
                }
                if (v728 != 1) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v728;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0x8001F;
                t74_339 = stack_storage->var_m60;
                *(int32_t *)&stack_storage->var_mF8 = t74_339;
                stack_storage->var_mFC = (uintptr_t)&stack_storage->var_m60;
                ((uint32_t (*)())(uintptr_t)(v729))((uintptr_t)&stack_storage->var_m60, t74_339, 0x8001F);
                stack_storage->var_m100 = (uintptr_t)"    test63...";
                sub_403DA0((int32_t)(uintptr_t)("    test63..."));
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m4C = 1;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403891 */
                        stack_storage->var_m4C = stack_storage->var_m4C + 3;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0;
                        RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v747 = stack_storage->var_m4C + 6;
                    stack_storage->var_m4C = v747;
                    v748 = v747;
                    goto L_4038C5;
                }
                v748 = (int32_t)stack_storage->var_m4C;
L_4038C5:
                ;
                if (v748 != 10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v748;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test64...";
                sub_403DA0((int32_t)(uintptr_t)("    test64..."));
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m4C = 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0;
                        stack_storage->var_m100 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40393D */
                        stack_storage->var_m4C = stack_storage->var_m4C + 3;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0;
                        RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v767 = stack_storage->var_m4C + 6;
                    stack_storage->var_m4C = v767;
                    v768 = v767;
                    goto L_40396C;
                }
                v768 = (int32_t)stack_storage->var_m4C;
L_40396C:
                ;
                if (v768 != 10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v768;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test65...";
                sub_403DA0((int32_t)(uintptr_t)("    test65..."));
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m4C = 1;
                        __asm { fwait };
                        t238 = stack_storage->var_m5C;
                    } __finally {
                        /* finally handler @ 0x4039D1 */
                        stack_storage->var_m4C = stack_storage->var_m4C + 3;
                        t74_351 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_352 = stack_storage->var_m5C;
                        t74_353 = *(uint32_t *)((uint32_t)t74_352);
                        *(int32_t *)((uint32_t)t74_352) = t74_353 + t74_351;
                        stack_storage->var_m4C = stack_storage->var_m4C + 0xD;
                    }
                    v775 = (int32_t)stack_storage->var_m4C;
                    __asm { fwait };
                    v776 = v775;
                    v777 = t238;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v779 = stack_storage->var_m4C + 6;
                    stack_storage->var_m4C = v779;
                    v776 = v779;
                    v777 = stack_storage->var_m5C;
                }
                if (v776 != 10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v776;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test66...";
                sub_403DA0((int32_t)(uintptr_t)("    test66..."));
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m4C = 1;
                        t74_359 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_360 = *(uint32_t *)((uint32_t)v777);
                        *(int32_t *)((uint32_t)v777) = t74_360 + t74_359;
                        stack_storage->var_m4C = stack_storage->var_m4C + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A7E */
                        t74_362 = stack_storage->var_m5C;
                        stack_storage->var_m4C = stack_storage->var_m4C + 3;
                        t74_365 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_366 = *(uint32_t *)((uint32_t)t74_362);
                        *(int32_t *)((uint32_t)t74_362) = t74_366 + t74_365;
                        stack_storage->var_m4C = stack_storage->var_m4C + 0xD;
                    }
                    v786 = (int32_t)stack_storage->var_m4C;
                    __asm { fwait };
                    v787 = v786;
                    v788 = v777;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v790 = stack_storage->var_m4C + 6;
                    stack_storage->var_m4C = v790;
                    v787 = v790;
                    v788 = stack_storage->var_m5C;
                }
                if (v787 != 10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v787;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test67...";
                sub_403DA0((int32_t)(uintptr_t)("    test67..."));
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t74_372 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_373 = *(uint32_t *)((uint32_t)v788);
                        *(int32_t *)((uint32_t)v788) = t74_373 + t74_372;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B17 */
                        t74_375 = stack_storage->var_m5C;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m4C = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B40 */
                            t74_380 = stack_storage->var_m4C;
                            if (t74_380) {
                                stack_storage->var_m4C = t74_380 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m4C = stack_storage->var_m4C + 1;
                        t74_377 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_378 = *(uint32_t *)((uint32_t)t74_375);
                        *(int32_t *)((uint32_t)t74_375) = t74_378 + t74_377;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v800 = stack_storage->var_m4C + 1;
                    stack_storage->var_m4C = v800;
                    v801 = v800;
                    goto L_403B66;
                }
                v801 = (int32_t)stack_storage->var_m4C;
L_403B66:
                ;
                if (v801 != 2) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v801;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"    test68...";
                sub_403DA0((int32_t)(uintptr_t)("    test68..."));
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0;
                        stack_storage->var_m100 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403BD0 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m4C = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403C00 */
                            t74_384 = stack_storage->var_m4C;
                            if (t74_384) {
                                stack_storage->var_m4C = t74_384 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m4C = stack_storage->var_m4C + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0;
                        RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v821 = stack_storage->var_m4C + 1;
                    stack_storage->var_m4C = v821;
                    v822 = v821;
                    goto L_403C23;
                }
                v822 = (int32_t)stack_storage->var_m4C;
L_403C23:
                ;
                if (v822 != 2) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = v822;
                    *(uint32_t *)&stack_storage->var_mF8 = (uintptr_t)"failed, count = %d\n";
                    sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"succeeded\n";
                    sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
                }
                sub_404860();
                sub_404D00();
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = (uintptr_t)"End of exception test\n";
                sub_403DA0((int32_t)(uintptr_t)("End of exception test\n"));
                sub_4059F1(stack_storage->var_m8 ^ (uintptr_t)&stack_storage->var_m74);
                return 0;
L_403CCB:
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m4C = stack_storage->var_m4C + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0;
                        stack_storage->var_m100 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403CFC */
                        stack_storage->var_m4C = stack_storage->var_m4C + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 1;
                        *(int32_t *)&stack_storage->var_mF8 = (uintptr_t)&stack_storage->var_m48;
                        _longjmpex((int32_t *)&stack_storage->var_m48, 1);
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v253 = stack_storage->var_m4C + 1;
                    stack_storage->var_m4C = v253;
                    v254 = v253;
                    continue;
                }
                break;
            }
        }
    }
    goto L_403CCB;
}

/* neverd.entry: 0x403DA0 */
int32_t sub_403DA0(int32_t arg0) {if (!arg0) ExitProcess(49); int n = printf("%s",(const char*)arg0); fflush(0); return n;}

/* neverd.entry: 0x403DC0 */
int32_t sub_403DC0(void) {
    sub_403DA0((int32_t)(uintptr_t)("filter entered..."));
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403DE0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403DE0, 0x403E9B)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x408300, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x403E0A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x403E5F, handler=0x403E72
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x403E42
 * registration.state_store[0]: store=0x403E13, end=0x403E1A, level=0, width=4
 * registration.state_store[1]: store=0x403E1A, end=0x403E21, level=1, width=4
 * registration.state_store[2]: store=0x403E2D, end=0x403E34, level=0, width=4
 * registration.state_store[3]: store=0x403E82, end=0x403E89, level=-2, width=4
 */
void sub_403DE0(void* arg0, void* arg1) {
    uint32_t var_m20;
    uint32_t t18_10;
    uint32_t t18_18;
    uint32_t t18_5;

    __try {
        __try {
            var_m20 = 1;
            t18_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_5 + 1;
            var_m20 = 0;
        } __finally {
            /* finally handler @ 0x403E42 */
            if (var_m20) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 1) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 2;
                } else {
                    t18_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_10 + 1;
                }
            }
        }
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 1) ? (sub_403DC0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 2) {
            t18_18 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_18 + 1;
        }
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403EA0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403EA0, 0x403F51)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x408328, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x403ECA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x403F1F, handler=0x403F30
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x403F02
 * registration.state_store[0]: store=0x403ED3, end=0x403EDA, level=0, width=4
 * registration.state_store[1]: store=0x403EDA, end=0x403EE1, level=1, width=4
 * registration.state_store[2]: store=0x403EED, end=0x403EF4, level=0, width=4
 * registration.state_store[3]: store=0x403F38, end=0x403F3F, level=-2, width=4
 */
void sub_403EA0(void* arg0, void* arg1) {
    volatile uint32_t var_m20;
    uint32_t t18_10;
    uint32_t t18_16;
    uint32_t t18_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); goto L_403F35; }
        #endif
        __try {
            var_m20 = 1;
            t18_5 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_5 + 1;
            var_m20 = 0;
        } __finally {
            /* finally handler @ 0x403F02 */printf("p403F02 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m20) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 2) {
                    sub_403DC0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_403F35;
                    #endif
                }
                t18_10 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_10 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 2), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 2) {
        t18_16 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_16 + 1;
    }
L_403F35:
    ;
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403F60 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403F60, 0x404077)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x408350, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x403F8A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404042, handler=0x404056
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404025
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x403FE3
 * registration.state_store[0]: store=0x403F93, end=0x403F9A, level=0, width=4
 * registration.state_store[1]: store=0x403F9A, end=0x403FA1, level=1, width=4
 * registration.state_store[2]: store=0x403FA8, end=0x403FAF, level=2, width=4
 * registration.state_store[3]: store=0x403FBB, end=0x403FC2, level=1, width=4
 * registration.state_store[4]: store=0x403FCE, end=0x403FD5, level=0, width=4
 * registration.state_store[5]: store=0x40405E, end=0x404065, level=-2, width=4
 */
void sub_403F60(void* arg0, void* arg1) {
    volatile uint32_t var_m24;
    volatile uint32_t var_m20;
    uint32_t t24_13;
    uint32_t t24_18;
    uint32_t t24_24;
    uint32_t t24_5;

    __try {
        __try {
            var_m24 = 1;
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); return; }
            __try {
                var_m20 = 1;
                t24_5 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t24_5 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x403FE3 */printf("p403FE3 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
                if (var_m20) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 3) {
                        *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 6;
                        printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    }
                    t24_13 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t24_13 + 1;
                }
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x404025 */printf("p404025 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 6) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 9;
                } else {
                    t24_18 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t24_18 + 1;
                }
            }
        }
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 3), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 3) ? (sub_403DC0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t24_24 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t24_24 + 1;
    }
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404080 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404080, 0x404199)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x408388, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4040AA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404167, handler=0x404178
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404145
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404103
 * registration.state_store[0]: store=0x4040B3, end=0x4040BA, level=0, width=4
 * registration.state_store[1]: store=0x4040BA, end=0x4040C1, level=1, width=4
 * registration.state_store[2]: store=0x4040C8, end=0x4040CF, level=2, width=4
 * registration.state_store[3]: store=0x4040DB, end=0x4040E2, level=1, width=4
 * registration.state_store[4]: store=0x4040EE, end=0x4040F5, level=0, width=4
 * registration.state_store[5]: store=0x404180, end=0x404187, level=-2, width=4
 */
void sub_404080(void* arg0, void* arg1) {
    volatile uint32_t var_m24;
    volatile uint32_t var_m20;
    uint32_t t24_13;
    uint32_t t24_18;
    uint32_t t24_25;
    uint32_t t24_5;

    __try {
        __try {
            var_m24 = 1;
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); return; }
            __try {
                var_m20 = 1;
                t24_5 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t24_5 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x404103 */printf("p404103 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
                if (var_m20) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 4) {
                        *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 8;
                        printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    }
                    t24_13 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t24_13 + 1;
                }
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x404145 */printf("p404145 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 8) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0xC;
                    sub_403DC0();
                } else {
                    t24_18 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t24_18 + 1;
                }
            }
        }
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 4), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 4) {
        t24_25 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t24_25 + 1;
    }
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4041A0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4041A0, 0x404292)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x4083C0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4041CA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x40425C, handler=0x404271
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40423E
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404223
 * registration.state_store[0]: store=0x4041D3, end=0x4041DA, level=0, width=4
 * registration.state_store[1]: store=0x4041DA, end=0x4041E1, level=1, width=4
 * registration.state_store[2]: store=0x4041E8, end=0x4041EF, level=2, width=4
 * registration.state_store[3]: store=0x4041FB, end=0x404202, level=1, width=4
 * registration.state_store[4]: store=0x40420E, end=0x404215, level=0, width=4
 * registration.state_store[5]: store=0x404279, end=0x404280, level=-2, width=4
 */
void sub_4041A0(void* arg0, void* arg1) {
    volatile uint32_t var_m24;
    volatile uint32_t var_m20;
    uint32_t t19_10;
    uint32_t t19_15;
    uint32_t t19_20;
    uint32_t t19_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); goto L_404276; }
        #endif
        __try {
            var_m24 = 1;
            __try {
                var_m20 = 1;
                t19_5 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_5 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x404223 */printf("p404223 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
                if (var_m20) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 5) {
                        *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 10;
                    } else {
                        t19_10 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_10 + 1;
                    }
                }
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x40423E */printf("p40423E st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 10) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0xF;
                    #if defined(__clang__) && defined(_MSC_VER)
                    printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404276;
                    #endif
                }
                t19_15 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_15 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 5), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 5) ? (sub_403DC0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t19_20 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_20 + 1;
    }
L_404276:
    ;
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4042A0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4042A0, 0x404393)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x4083F8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4042CA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404361, handler=0x404372
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40433E
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404323
 * registration.state_store[0]: store=0x4042D3, end=0x4042DA, level=0, width=4
 * registration.state_store[1]: store=0x4042DA, end=0x4042E1, level=1, width=4
 * registration.state_store[2]: store=0x4042E8, end=0x4042EF, level=2, width=4
 * registration.state_store[3]: store=0x4042FB, end=0x404302, level=1, width=4
 * registration.state_store[4]: store=0x40430E, end=0x404315, level=0, width=4
 * registration.state_store[5]: store=0x40437A, end=0x404381, level=-2, width=4
 */
void sub_4042A0(void* arg0, void* arg1) {
    volatile uint32_t var_m24;
    volatile uint32_t var_m20;
    uint32_t t19_10;
    uint32_t t19_15;
    uint32_t t19_21;
    uint32_t t19_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); goto L_404377; }
        #endif
        __try {
            var_m24 = 1;
            __try {
                var_m20 = 1;
                t19_5 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_5 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x404323 */printf("p404323 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
                if (var_m20) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 6) {
                        *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0xC;
                    } else {
                        t19_10 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_10 + 1;
                    }
                }
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x40433E */printf("p40433E st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0xC) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0x12;
                    sub_403DC0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404377;
                    #endif
                }
                t19_15 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_15 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 6), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 6) {
        t19_21 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_21 + 1;
    }
L_404377:
    ;
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4043A0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4043A0, 0x4044CC)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x408430, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4043CA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404496, handler=0x4044AB
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404478
 * registration.scope[2]: except, enclosing=1, filter=0x404440, handler=0x404451
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x40441E
 * registration.state_store[0]: store=0x4043D3, end=0x4043DA, level=0, width=4
 * registration.state_store[1]: store=0x4043DA, end=0x4043E1, level=1, width=4
 * registration.state_store[2]: store=0x4043E8, end=0x4043EF, level=2, width=4
 * registration.state_store[3]: store=0x4043EF, end=0x4043F6, level=3, width=4
 * registration.state_store[4]: store=0x404402, end=0x404409, level=2, width=4
 * registration.state_store[5]: store=0x404415, end=0x40441C, level=1, width=4
 * registration.state_store[6]: store=0x404459, end=0x404460, level=1, width=4
 * registration.state_store[7]: store=0x404463, end=0x40446A, level=0, width=4
 * registration.state_store[8]: store=0x4044B3, end=0x4044BA, level=-2, width=4
 */
void sub_4043A0(void* arg0, void* arg1) {
    volatile uint32_t var_m24;
    volatile uint32_t var_m20;
    uint32_t t19_10;
    uint32_t t19_17;
    uint32_t t19_23;
    uint32_t t19_28;
    uint32_t t19_5;
    uint32_t t19_9;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); goto L_4044B0; }
        #endif
        __try {
            var_m24 = 1;
            __try {
                __try {
                    var_m20 = 1;
                    t19_5 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_5 + 1;
                    var_m20 = 0;
                } __finally {
                    /* finally handler @ 0x40441E */printf("p40441E st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
                    if (var_m20) {
                        t19_9 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        if (t19_9 == 7) {
                            *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0xE;
                            t19_10 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_10 + 1;
                        } else {
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_9 + 10;
                        }
                    }
                }
            } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 7), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 7) {
                t19_17 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_17 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x404478 */printf("p404478 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0x23;
                    #if defined(__clang__) && defined(_MSC_VER)
                    printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_4044B0;
                    #endif
                }
                t19_23 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_23 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 7), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) ? (sub_403DC0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t19_28 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_28 + 1;
    }
L_4044B0:
    ;
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4044D0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4044D0, 0x4045FD)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x408470, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4044FA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x4045CB, handler=0x4045DC
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4045A8
 * registration.scope[2]: except, enclosing=1, filter=0x404570, handler=0x404581
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x40454E
 * registration.state_store[0]: store=0x404503, end=0x40450A, level=0, width=4
 * registration.state_store[1]: store=0x40450A, end=0x404511, level=1, width=4
 * registration.state_store[2]: store=0x404518, end=0x40451F, level=2, width=4
 * registration.state_store[3]: store=0x40451F, end=0x404526, level=3, width=4
 * registration.state_store[4]: store=0x404532, end=0x404539, level=2, width=4
 * registration.state_store[5]: store=0x404545, end=0x40454C, level=1, width=4
 * registration.state_store[6]: store=0x404589, end=0x404590, level=1, width=4
 * registration.state_store[7]: store=0x404593, end=0x40459A, level=0, width=4
 * registration.state_store[8]: store=0x4045E4, end=0x4045EB, level=-2, width=4
 */
void sub_4044D0(void* arg0, void* arg1) {
    volatile uint32_t var_m24;
    volatile uint32_t var_m20;
    uint32_t t19_10;
    uint32_t t19_17;
    uint32_t t19_23;
    uint32_t t19_29;
    uint32_t t19_5;
    uint32_t t19_9;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); goto L_4045E1; }
        #endif
        __try {
            var_m24 = 1;
            __try {
                __try {
                    var_m20 = 1;
                    t19_5 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_5 + 1;
                    var_m20 = 0;
                } __finally {
                    /* finally handler @ 0x40454E */printf("p40454E st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
                    if (var_m20) {
                        t19_9 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        if (t19_9 == 8) {
                            *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0x10;
                            t19_10 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_10 + 1;
                        } else {
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_9 + 10;
                        }
                    }
                }
            } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 8), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 8) {
                t19_17 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_17 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x4045A8 */printf("p4045A8 st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x20) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0x28;
                    sub_403DC0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_4045E1;
                    #endif
                }
                t19_23 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_23 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 8), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 0x20) {
        t19_29 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_29 + 1;
    }
L_4045E1:
    ;
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404600 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404600, 0x40472B)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x4084B0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40462A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x4046F9, handler=0x40470A
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4046DB
 * registration.scope[2]: except, enclosing=1, filter=0x4046A0, handler=0x4046B4
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x40467E
 * registration.state_store[0]: store=0x404633, end=0x40463A, level=0, width=4
 * registration.state_store[1]: store=0x40463A, end=0x404641, level=1, width=4
 * registration.state_store[2]: store=0x404648, end=0x40464F, level=2, width=4
 * registration.state_store[3]: store=0x40464F, end=0x404656, level=3, width=4
 * registration.state_store[4]: store=0x404662, end=0x404669, level=2, width=4
 * registration.state_store[5]: store=0x404675, end=0x40467C, level=1, width=4
 * registration.state_store[6]: store=0x4046BC, end=0x4046C3, level=1, width=4
 * registration.state_store[7]: store=0x4046C6, end=0x4046CD, level=0, width=4
 * registration.state_store[8]: store=0x404712, end=0x404719, level=-2, width=4
 */
void sub_404600(void* arg0, void* arg1) {
    volatile uint32_t var_m24;
    volatile uint32_t var_m20;
    uint32_t t19_10;
    uint32_t t19_16;
    uint32_t t19_22;
    uint32_t t19_28;
    uint32_t t19_5;
    uint32_t t19_9;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); goto L_40470F; }
        #endif
        __try {
            var_m24 = 1;
            __try {
                __try {
                    var_m20 = 1;
                    t19_5 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_5 + 1;
                    var_m20 = 0;
                } __finally {
                    /* finally handler @ 0x40467E */printf("p40467E st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
                    if (var_m20) {
                        t19_9 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        if (t19_9 == 9) {
                            *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0x12;
                            t19_10 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_10 + 1;
                        } else {
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_9 + 10;
                        }
                    }
                }
            } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 9), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 9) ? (sub_403DC0()) : (EXCEPTION_CONTINUE_SEARCH)) {
                t19_16 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_16 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x4046DB */printf("p4046DB st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x24) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0x2D;
                    #if defined(__clang__) && defined(_MSC_VER)
                    printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_40470F;
                    #endif
                }
                t19_22 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_22 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 9), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 0x24) {
        t19_28 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_28 + 1;
    }
L_40470F:
    ;
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404730 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404730, 0x40485D)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x4084F0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40475A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x40482B, handler=0x40483C
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40480D
 * registration.scope[2]: except, enclosing=1, filter=0x4047D5, handler=0x4047E6
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x4047AE
 * registration.state_store[0]: store=0x404763, end=0x40476A, level=0, width=4
 * registration.state_store[1]: store=0x40476A, end=0x404771, level=1, width=4
 * registration.state_store[2]: store=0x404778, end=0x40477F, level=2, width=4
 * registration.state_store[3]: store=0x40477F, end=0x404786, level=3, width=4
 * registration.state_store[4]: store=0x404792, end=0x404799, level=2, width=4
 * registration.state_store[5]: store=0x4047A5, end=0x4047AC, level=1, width=4
 * registration.state_store[6]: store=0x4047EE, end=0x4047F5, level=1, width=4
 * registration.state_store[7]: store=0x4047F8, end=0x4047FF, level=0, width=4
 * registration.state_store[8]: store=0x404844, end=0x40484B, level=-2, width=4
 */
void sub_404730(void* arg0, void* arg1) {
    volatile uint32_t var_m24;
    volatile uint32_t var_m20;
    uint32_t t19_10;
    uint32_t t19_17;
    uint32_t t19_23;
    uint32_t t19_29;
    uint32_t t19_5;
    uint32_t t19_9;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) { printf("pret st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0); goto L_404841; }
        #endif
        __try {
            var_m24 = 1;
            __try {
                __try {
                    var_m20 = 1;
                    t19_5 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_5 + 1;
                    var_m20 = 0;
                } __finally {
                    /* finally handler @ 0x4047AE */printf("p4047AE st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
                    if (var_m20) {
                        t19_9 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        if (t19_9 == 10) {
                            *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0x14;
                            sub_403DC0();
                            t19_10 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_10 + 1;
                        } else {
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_9 + 10;
                        }
                    }
                }
            } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 10), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 10) {
                t19_17 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_17 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x40480D */printf("p40480D st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x28) {
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = 0x32;
                    #if defined(__clang__) && defined(_MSC_VER)
                    printf("pjump st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),__neverd_seh_state[7]);fflush(0);__neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404841;
                    #endif
                }
                t19_23 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_23 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((printf("filter %d\n",*(int*)arg0),fflush(0)), (*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 10), *(uint32_t *)((uint32_t)((uintptr_t)arg0)) == 0x28) {
        t19_29 = __neverd_seh_load32((uint32_t *)((uint32_t)((uintptr_t)arg1)));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_29 + 1;
    }
L_404841:
    ;
    printf("pexit st=%d lev=%d buff=%d\n",*(int*)arg0,__neverd_current_level(),0);fflush(0);return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404860 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404860, 0x404CF7)
 * highir.structured_regions=10, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x408530, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40488A, remove=0x0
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
    sub_403DA0((int32_t)(uintptr_t)("    test69..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403DE0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 2) {
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DA0((int32_t)(uintptr_t)("    test70..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403EA0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 2) {
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DA0((int32_t)(uintptr_t)("    test71..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403F60((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 9) {
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DA0((int32_t)(uintptr_t)("    test72..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404080((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0xC) {
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DA0((int32_t)(uintptr_t)("    test73..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_4041A0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0xF) {
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DA0((int32_t)(uintptr_t)("    test74..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_4042A0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x12) {
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DA0((int32_t)(uintptr_t)("    test75..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_4043A0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x23) {
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DA0((int32_t)(uintptr_t)("    test76..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_4044D0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x28) {
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DA0((int32_t)(uintptr_t)("    test77..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404600((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x2D) {
        sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403DA0((int32_t)(uintptr_t)("    test78..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404730((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403DA0((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x32) {
        return sub_403DA0((int32_t)(uintptr_t)("failed, count = %d\n"));
    }
    return sub_403DA0((int32_t)(uintptr_t)("succeeded\n"));
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404D00 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404D00, 0x404F90)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x4087E0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x404D2A, remove=0x0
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

    sub_403DA0((int32_t)(uintptr_t)("    test79..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404F90((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (sub_403DA0((int32_t)(uintptr_t)("filter 2...")), EXCEPTION_EXECUTE_HANDLER) {
        v5 = stack_storage.var_m20 + 1;
        stack_storage.var_m20 = v5;
        v6 = v5;
        goto L_404D8C;
    }
    v6 = (int32_t)stack_storage.var_m20;
L_404D8C:
    ;
    sub_403DA0((v6 != 3 ? (int32_t)"failed\n" : (int32_t)"passed\n"));
    sub_403DA0((int32_t)(uintptr_t)("    test80..."));
    v12 = sub_405050();
    sub_403DA0((v12 == 0 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403DA0((int32_t)(uintptr_t)("    test81..."));
    stack_storage.var_m20 = 0;
    sub_405130((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403DA0(((int32_t)stack_storage.var_m20 == 1 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403DA0((int32_t)(uintptr_t)("    test82..."));
    stack_storage.var_m20 = 1;
    sub_4058C0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403DA0(((int32_t)stack_storage.var_m20 == 0 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403DA0((int32_t)(uintptr_t)("    test83..."));
    v29 = sub_4051C0();
    sub_403DA0((v29 == 0 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403DA0((int32_t)(uintptr_t)("    test84..."));
    stack_storage.var_m20 = 0;
    sub_4052C0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403DA0(((int32_t)stack_storage.var_m20 == 2 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403DA0((int32_t)(uintptr_t)("    test85..."));
    stack_storage.var_m20 = 0;
    sub_405390((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403DA0(((int32_t)stack_storage.var_m20 == 7 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403DA0((int32_t)(uintptr_t)("    test86..."));
    stack_storage.var_m20 = 0;
    sub_405520((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 4) {
        sub_403DA0((int32_t)(uintptr_t)("passed\n"));
    } else {
        sub_403DA0((int32_t)(uintptr_t)("failed %d\n"));
    }
    sub_403DA0((int32_t)(uintptr_t)("    test87..."));
    sub_403DA0((int32_t)(uintptr_t)("skipped\n"));
    sub_403DA0((int32_t)(uintptr_t)("    test88..."));
    stack_storage.var_m20 = 0;
    sub_405650((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 6) {
        sub_403DA0((int32_t)(uintptr_t)("passed\n"));
    } else {
        sub_403DA0((int32_t)(uintptr_t)("failed %d\n"));
    }
    sub_403DA0((int32_t)(uintptr_t)("    test89..."));
    sub_403DA0((int32_t)(uintptr_t)("skipped\n"));
    sub_403DA0((int32_t)(uintptr_t)("    test90..."));
    stack_storage.var_m20 = 0;
    sub_4059E0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20) {
        return sub_403DA0((int32_t)(uintptr_t)("failed %d\n"));
    }
    return sub_403DA0((int32_t)(uintptr_t)("passed\n"));
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404F90 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404F90, 0x40504B)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x4085B8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x404FBA, remove=0x0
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
                sub_403DA0((int32_t)(uintptr_t)("finally 1..."));
                t18_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_7 + 1;
            }
        } __finally {
            /* finally handler @ 0x40500A */
            sub_403DA0((int32_t)(uintptr_t)("finally 2..."));
        }
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), sub_403DA0((int32_t)(uintptr_t)("filter 1...")), EXCEPTION_CONTINUE_SEARCH) {
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405050 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405050, 0x40512D)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x4085F0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40507A, remove=0x0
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

    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[952]) = 1;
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
                        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[952]) = 0;
                    }
                    v1 = 0;
                    continue;
                }
                __leave;
            }
L_4050E3:
            ;
            t22_7 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[952]);
            v1 = t22_7;
        }
    } __finally {
        /* finally handler @ 0x405122 */
        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[952]) = 10;
    }
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405130 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405130, 0x4051B6)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x408618, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40515A, remove=0x0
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
 * registration.handler=0x4059FF, scope_table=0x408640, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4051EA, remove=0x0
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

    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[952]) = 1;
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
                                *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[952]) = 0;
                            }
                        }
                    } else {
                        __leave;
                    }
L_405258:
                    ;
                    t22_7 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[952]);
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
        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[952]) = 10;
    }
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4052C0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4052C0, 0x405386)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x408678, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4052EA, remove=0x0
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
 * registration.handler=0x4059FF, scope_table=0x4086B0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4053BA, remove=0x0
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
    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[952]) = 1;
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
                                    if (*(int32_t *)(uintptr_t)(&g_409000_bytes.b[952]) == 1) {
                                        goto L_40546B;
                                    }
                                } __finally {
                                    /* finally handler @ 0x405492 */
                                    t20_16 = var_m20;
                                    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[952]) = 0;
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
                            t20_14 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[952]);
                            v1 = t20_14;
                            v2 = v3;
                            continue;
                        }
                        v4 = v2;
                        __leave;
                    }
L_40546B:
                    ;
                    t20_13 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[952]);
                    v1 = t20_13;
                    v2 = v3;
                }
            } __finally {
                /* finally handler @ 0x4054D0 */
                t20_24 = var_m20;
                *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[952]) = 10;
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
 * registration.handler=0x4059FF, scope_table=0x408708, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40554A, remove=0x0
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
 * registration.handler=0x4059FF, scope_table=0x408770, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40567A, remove=0x0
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
 * code=[0x4057F0, 0x4058C0)
 * highir.structured_regions=0, fallback_regions=2
 * registration.handler=0x406705, scope_table=0x408838, frame_offset=-12, try_level_offset=-4, entry_level=-1, install=0x405812, remove=0x0
 * registration.state_store[0]: store=0x405822, end=0x405829, level=0, width=4
 * registration.state_store[1]: store=0x40585B, end=0x405862, level=-1, width=4
 * registration.state_store[2]: store=0x40588D, end=0x405891, level=1, width=1
 * cxx.format=fh3, states=2, try_blocks=0, ip_states=0
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x4066F0
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x4066F8
 */
int32_t sub_4057F0(void);

/* neverd.entry: 0x4058A0 */
_Noreturn void sub_4058A0(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4058C0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4058C0, 0x405A2E)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x408800, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4058EA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x405991, handler=0x405997
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40590D
 * registration.state_store[0]: store=0x4058FA, end=0x405901, level=0, width=4
 * registration.state_store[1]: store=0x405901, end=0x405908, level=1, width=4
 * registration.state_store[2]: store=0x405988, end=0x40598F, level=-2, width=4
 * registration.state_store[3]: store=0x40599A, end=0x4059A1, level=-2, width=4
 */
int32_t sub_4058C0(void* arg0) {extern void Test82(long *); Test82((long *)arg0);return 0;}

/* neverd.entry: 0x4059E0 */
int32_t sub_4059E0(void* arg0) {extern void Test90(long *); Test90((long *)arg0);return 0;}

/* neverd.entry: 0x4059F1 */
void sub_4059F1(int32_t arg0) {
    if (arg0 == *(int32_t *)(uintptr_t)(&g_409000_bytes.b[4])) {
        return;
    }
    sub_405CCA();
}

/* neverd.entry: 0x4059FF */
int32_t sub_4059FF(int32_t arg0, void* arg1, int32_t arg2, int32_t arg3, int32_t arg4);

/* neverd.entry: 0x405A2E */
int32_t sub_405A2E(void* arg0, int32_t arg1);

/* neverd.entry: 0x405A51 */
int32_t sub_405A51(void);

/* neverd.entry: 0x405AFC */
int32_t sub_405AFC(void);

/* neverd.entry: 0x405B04 */
int32_t sub_405B04(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405B16 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405B16, 0x405C98)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x408890, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x405B1D, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x405C3D, handler=0x405C51
 * registration.state_store[0]: store=0x405B72, end=0x405B79, level=-2, width=4
 * registration.state_store[1]: store=0x405C32, end=0x405C39, level=-2, width=4
 * registration.state_store[2]: store=0x405C68, end=0x405C6F, level=-2, width=4
 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) int32_t sub_405B16(void);
static int32_t __fastcall neverd_startup_sub_405B16(uint32_t neverd_startup_reg) __asm__("neverd_startup_sub_405B16");
static __attribute__((used, noinline)) int32_t __fastcall neverd_startup_sub_405B16(uint32_t neverd_startup_reg);

/* neverd.entry: 0x405C98 */
int32_t sub_405C98(void);

/* neverd.entry: 0x405CA2 */
int32_t sub_405CA2(int32_t arg0) {
    uint32_t var_m8;
    void* CurrentProcess;

    var_m8 = 0;
    SetUnhandledExceptionFilter(0);
    var_m8 = arg0;
    UnhandledExceptionFilter((struct _EXCEPTION_POINTERS *)(uintptr_t)arg0);
    var_m8 = 0xC0000409;
    CurrentProcess = GetCurrentProcess();
    return TerminateProcess(CurrentProcess, var_m8);
}

/* neverd.entry: 0x405CCA */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_405CCA(const uint32_t *saved) {
    typedef uint32_t word __attribute__((may_alias,aligned(1)));
    volatile word *eax = (volatile word *)(&g_409000_bytes.b[344]);
    volatile word *record = (volatile word *)(&g_409000_bytes.b[88]);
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
    frame[-2] = *(const volatile word *)(&g_409000_bytes.b[4]);
    frame[-1] = *(const volatile word *)(&g_409000_bytes.b[0]);
    return sub_405CA2((int32_t)(uintptr_t)(&g_407000_bytes.b[2072]));
}
__attribute__((naked)) int32_t sub_405CCA(void) {
    __asm__("pushl %ebp\n\tmovl %esp, %ebp\n\tsubl $804, %esp\n\t"
            "pushl $23\n\tcalll _IsProcessorFeaturePresent@4\n\ttestl %eax, %eax\n\tje 1f\n\t"
            "pushl $2\n\tpopl %ecx\n\tint $0x29\n1:\n\t"
            "pushfl\n\tpushal\n\tpushl %esp\n\tcalll _neverd_context_sub_405CCA\n\tleave\n\tretl");
}

/* neverd.entry: 0x405DC4 */
void sub_405DC4(int32_t arg0);

/* neverd.entry: 0x405DD2 */
int32_t sub_405DD2(void* arg0, int32_t arg1);

/* neverd.entry: 0x405E16 */
int32_t sub_405E16(void);

/* neverd.entry: 0x405E48 */
int8_t sub_405E48(int32_t arg0);

/* neverd.entry: 0x405E81 */
int8_t sub_405E81(int32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405F08 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405F08, 0x405F9C)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4059FF, scope_table=0x4088B0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x405F0F, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x405F6D, handler=0x405F80
 * registration.state_store[0]: store=0x405F62, end=0x405F69, level=-2, width=4
 * registration.state_store[1]: store=0x405F83, end=0x405F8A, level=-2, width=4
 */
int8_t sub_405F08(int32_t arg0);

/* neverd.entry: 0x405F9C */
int32_t sub_405F9C(int32_t arg0);

/* neverd.entry: 0x405FB9 */
int8_t sub_405FB9(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x405FE1 */
int32_t sub_405FE1(int32_t arg0);

/* neverd.entry: 0x40600E */
int32_t sub_40600E(int32_t arg0);

/* neverd.entry: 0x406023 */
int32_t sub_406023(void);

/* neverd.entry: 0x406070 */
void sub_406070(void);

/* neverd.entry: 0x4060BB */
int32_t sub_4060BB(void);

/* neverd.entry: 0x4060BE */
int32_t sub_4060BE(void);

/* neverd.entry: 0x4060C2 */
int32_t sub_4060C2(void);

/* neverd.entry: 0x4060C8 */
void sub_4060C8(void);

/* neverd.entry: 0x4060D4 */
int8_t sub_4060D4(void);

/* neverd.entry: 0x4060D7 */
int32_t sub_4060D7(void);

/* neverd.entry: 0x4060F8 */
void sub_4060F8(void);

/* neverd.entry: 0x4060FB */
int32_t sub_4060FB(void);

/* neverd.entry: 0x406101 */
int32_t sub_406101(void);

/* neverd.entry: 0x40611E */
int32_t sub_40611E(void);

/* neverd.entry: 0x40612A */
int32_t sub_40612A(void);

/* neverd.entry: 0x406130 */
int32_t sub_406130(void);

/* neverd.entry: 0x406136 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) int32_t sub_406136(int32_t arg0);

/* neverd.entry: 0x406251 */
int32_t sub_406251(void);

/* neverd.entry: 0x406256 */
int32_t sub_406256(void);

/* neverd.entry: 0x406299 */
int32_t sub_406299(void);

/* neverd.entry: 0x4062A5 */
int32_t sub_4062A5(void* arg0);

/* neverd.entry: 0x4062FB */
void sub_4062FB(void);

/* neverd.entry: 0x406303 */
void sub_406303(void);

/* neverd.entry: 0x40632F */
void sub_40632F(void);

/* neverd.entry: 0x406360 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,naked)) static void neverd_cookie4_sub_406360(void);
__attribute__((used,naked)) static uint32_t neverd_handler4_sub_406360(uint32_t record, uint32_t frame, uint32_t context, uint32_t dispatcher);
__attribute__((naked)) int32_t sub_406360(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4063A5 */
void sub_4063A5(int32_t arg0);

/* neverd.entry: 0x4063AA */
__attribute__((target("xsave")))
int32_t sub_4063AA(void);

/* neverd.entry: 0x40657B */
int32_t sub_40657B(void);

/* neverd.entry: 0x406587 */
_Noreturn void sub_406587(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x40658D */
int32_t sub_40658D(void);

/* neverd.entry: 0x406593 */
int32_t sub_406593(void) {
    return (int32_t)_seh_longjmp_unwind4();
}

/* neverd.entry: 0x406599 */
/* sub_406599 jumps to the import _setjmp3 through _imp___setjmp3,
   which receives every argument passed here, the variadic ones too.
   C cannot pass those on: the stub is the import, and a call to it
   is a call to _setjmp3. */

/* neverd.entry: 0x40659F */
_Noreturn void sub_40659F(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4065A5 */
int32_t sub_4065A5(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

/* neverd.entry: 0x4065AB */
int32_t sub_4065AB(void);

/* neverd.entry: 0x4065B1 */
int32_t sub_4065B1(void);

/* neverd.entry: 0x4065B7 */
int32_t sub_4065B7(void);

/* neverd.entry: 0x4065BD */
int32_t sub_4065BD(void);

/* neverd.entry: 0x4065C3 */
int32_t sub_4065C3(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x4065C9 */
int32_t sub_4065C9(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x4065CF */
neverd_xmm_libm_sse2_exp_precise __attribute__((vectorcall)) sub_4065CF(neverd_xmm_libm_sse2_exp_precise value);

/* neverd.entry: 0x4065D5 */
neverd_xmm_libm_sse2_log_precise __attribute__((vectorcall)) sub_4065D5(neverd_xmm_libm_sse2_log_precise value);

/* neverd.entry: 0x4065DB */
int32_t sub_4065DB(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4065E1 */
void sub_4065E1(int32_t arg0);

/* neverd.entry: 0x4065E7 */
void sub_4065E7(int32_t arg0);

/* neverd.entry: 0x4065ED */
int32_t sub_4065ED(int32_t arg0);

/* neverd.entry: 0x4065F3 */
int32_t sub_4065F3(void);

/* neverd.entry: 0x4065F9 */
int32_t sub_4065F9(void);

/* neverd.entry: 0x4065FF */
void sub_4065FF(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x406605 */
int32_t sub_406605(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x40660B */
_Noreturn void sub_40660B(int32_t arg0);

/* neverd.entry: 0x406611 */
_Noreturn void sub_406611(int32_t arg0);

/* neverd.entry: 0x406617 */
int32_t sub_406617(int32_t arg0);

/* neverd.entry: 0x40661D */
int32_t sub_40661D(void);

/* neverd.entry: 0x406623 */
int32_t sub_406623(void);

/* neverd.entry: 0x406629 */
void sub_406629(void);

/* neverd.entry: 0x40662F */
void sub_40662F(void);

/* neverd.entry: 0x406635 */
void sub_406635(int32_t arg0);

/* neverd.entry: 0x40663B */
int32_t sub_40663B(int32_t arg0);

/* neverd.entry: 0x406641 */
int32_t sub_406641(int32_t arg0);

/* neverd.entry: 0x406647 */
int32_t sub_406647(void);

/* neverd.entry: 0x40664D */
int32_t sub_40664D(int32_t arg0);

/* neverd.entry: 0x406653 */
int32_t sub_406653(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x406659 */
int32_t sub_406659(int32_t arg0);

/* neverd.entry: 0x40665F */
_Noreturn void sub_40665F(void);

/* neverd.entry: 0x406665 */
void sub_406665(int32_t arg0);

/* neverd.entry: 0x40666B */
int32_t sub_40666B(int32_t arg0, int32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4066F0 */
void sub_4066F0(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4066F8 */
void sub_4066F8(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406705 */
int32_t sub_406705(int32_t arg0, void* arg1, int32_t arg2, int32_t arg3);

int _fltused;
void mainCRTStartup(void) { g_407000_bytes.w[51]=(uintptr_t)&_controlfp_s; unsigned val=sub_401530();fflush(0);ExitProcess(val); }
