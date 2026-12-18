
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
int32_t sub_403D80(int32_t);
int32_t sub_403DA0(void);
void sub_403DC0(void*, void*);
void sub_403E80(void*, void*);
void sub_403F40(void*, void*);
void sub_404060(void*, void*);
void sub_404180(void*, void*);
void sub_404270(void*, void*);
void sub_404360(void*, void*);
void sub_404490(void*, void*);
void sub_4045C0(void*, void*);
void sub_4046F0(void*, void*);
int32_t sub_404820(void);
int32_t sub_404CC0(void);
void sub_404F50(void*, void*);
int32_t sub_405010(void);
void sub_4050F0(void*);
int32_t sub_405180(void);
void sub_405280(void*);
int32_t sub_405350(void*);
void sub_4054E0(void*);
void sub_405610(void*);
int32_t sub_405780(void*, int32_t);
void sub_4057A0(void);
int32_t sub_4057B0(void);
_Noreturn void sub_405850(void);
int32_t sub_405870(void*);
int32_t sub_405990(void*);
void sub_4059E0(int32_t);
int32_t sub_4059F0(void*, int32_t);
int32_t sub_405A20(void);
int32_t sub_405AD0(void);
int32_t sub_405AE0(void);
int32_t sub_405B00(void);
void sub_405D10(int32_t);
int32_t sub_405D20(void*, int32_t);
int32_t sub_405D70(void);
int8_t sub_405DB0(int32_t);
int8_t sub_405DF0(int32_t);
int8_t sub_405EA0(int32_t);
int32_t sub_405F80(int32_t);
int8_t sub_405FA0(int32_t, int32_t);
int32_t sub_405FE0(int32_t);
int32_t sub_406030(void);
int32_t sub_4060E0(void);
int32_t sub_4060F0(void);
int32_t sub_406100(void);
void sub_406110(void);
int8_t sub_406120(void);
int32_t sub_406130(void);
void sub_406160(void);
int32_t sub_406170(void);
int32_t sub_406180(void);
int32_t sub_4061A0(void);
int32_t sub_4061B0(void);
int32_t sub_4061C0(void);
_Noreturn void sub_4061D0(int32_t);
int32_t sub_4061E0(void);
int32_t sub_4061F0(void);
int32_t sub_406240(void);
int32_t sub_406250(void*);
int32_t sub_4062B0(void);
int32_t sub_4062E0(void);
void sub_406310(int32_t);
int32_t sub_406320(void);
int32_t sub_406650(void);
int32_t sub_406668(void);
int32_t sub_406680(void);
int32_t sub_406740(int32_t, int32_t);
void sub_4067D0(void);
void sub_4067D8(void);
int32_t sub_4067E5(int32_t, void*, int32_t, int32_t);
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
union g_40596C_bytes_words { uintptr_t w[17]; unsigned char b[68]; };
extern union g_40596C_bytes_words g_40596C_bytes;
union g_407000_bytes_words { uintptr_t w[1954]; unsigned char b[7816]; };
extern union g_407000_bytes_words g_407000_bytes;
union g_409000_bytes_words { uintptr_t w[58]; unsigned char b[232]; };
extern union g_409000_bytes_words g_409000_bytes;
/* neverd.image: 0x40596C .. 0x4059B0 */
union g_40596C_bytes_words g_40596C_bytes = { .w = {
  0x4058CEu, 0x4058E1u, 0x4058EAu, 0x4058FDu, 0x405910u, 0x405923u, 0xCCCCCCCCu, 0xCCCCCCCCu,
  0xCCCCCCCCu, 0xFFFE1BE8u, 0x244C8BFFu, 0x9088A104u, 0x1890040u, 0xCCCCCCC3u, 0xCCCCCCCCu, 0xCCCCCCCCu,
  0xCCCCCCCCu
} };
/* neverd.image: 0x407000 .. 0x408E88 */
union g_407000_bytes_words g_407000_bytes = { .w = {
  0x89F0u, 0x8E58u, 0x8E3Au, 0x8E24u, 0x8E0Au, 0x8DF4u, 0x8DDEu, 0x8DC4u,
  0x8E6Cu, 0, 0x8AC6u, 0x8A6Au, 0x8AB0u, 0x8A10u, 0x8A80u, 0x8A48u,
  0x8A30u, 0x8A1Eu, 0x8A54u, 0x8A96u, 0, 0x8D18u, 0x8CA6u, 0,
  0x8C90u, 0, 0x8B88u, 0x8B4Cu, 0x8B32u, 0, 0x8C4Eu, 0x8C58u,
  0x8C62u, 0x8C14u, 0x8BD8u, 0x8C06u, 0x8B78u, 0x8CC6u, 0x8CE2u, 0x8CFEu,
  0x8D0Cu, 0x8BB6u, 0x8C32u, 0x8C1Cu, 0x8B66u, 0x8BFAu, 0x8B22u, 0x8B9Cu,
  0x8C40u, 0, 0x8CB6u, 0x8B08u, 0x8AF6u, 0x8C24u, 0, 0x406160u,
  0, 0, 0x405AE0u, 0, 0, 0x405A20u, 0x405AD0u, 0,
  0, 0, 0, 0, 0x72617453u, 0x666F2074u, 0x63786520u, 0x69747065u,
  0x74206E6Fu, 0xA747365u, 0, 0x20202020u, 0x74736574u, 0x2E2E2E31u, 0, 0x6C696166u,
  0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u,
  0x74736574u, 0x2E2E2E32u, 0, 0x20202020u, 0x74736574u, 0x2E2E2E33u, 0, 0x20202020u,
  0x74736574u, 0x2E2E2E34u, 0, 0x20202020u, 0x74736574u, 0x2E2E2E35u, 0, 0x20202020u,
  0x74736574u, 0x2E2E2E36u, 0, 0x20202020u, 0x74736574u, 0x2E2E2E37u, 0, 0x20202020u,
  0x74736574u, 0x2E2E2E38u, 0, 0x20202020u, 0x74736574u, 0x2E2E2E39u, 0, 0x20202020u,
  0x74736574u, 0x2E2E3031u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3131u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3231u, 0x2Eu, 0x63637573u, 0x65646565u, 0x2E2E2E64u, 0, 0x20202020u,
  0x74736574u, 0x2E2E3331u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3431u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3531u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3631u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3731u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3831u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3931u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3032u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3132u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3232u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3332u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3432u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3532u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3632u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3732u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3832u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3932u, 0x2Eu, 0x70696B73u, 0xA646570u, 0, 0x20202020u, 0x74736574u,
  0x2E2E3033u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3133u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3233u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3333u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3433u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3533u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3633u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3733u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3833u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3933u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3034u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3134u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3234u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3334u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3434u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3534u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3634u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3734u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3834u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3934u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3035u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3135u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3235u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3335u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3435u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3535u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3635u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3735u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3835u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3935u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3036u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3136u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3236u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3336u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3436u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3536u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3636u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3736u, 0x2Eu, 0x20202020u, 0x74736574u,
  0x2E2E3836u, 0x2Eu, 0x20646E45u, 0x6520666Fu, 0x70656378u, 0x6E6F6974u, 0x73657420u, 0xA74u,
  0, 0x3FF00000u, 0xD33972Bu, 0x7E444ECDu, 0x746C6966u, 0x65207265u, 0x7265746Eu, 0x2E2E6465u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3936u, 0x2Eu, 0x78656E75u, 0x74636570u, 0x65206465u,
  0x70656378u, 0x6E6F6974u, 0x2E2E2Eu, 0x20202020u, 0x74736574u, 0x2E2E3037u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3137u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3237u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3337u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3437u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3537u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3637u, 0x2Eu, 0x20202020u,
  0x74736574u, 0x2E2E3737u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3837u, 0x2Eu, 0x616E6966u,
  0x20796C6Cu, 0x2E2E2E31u, 0, 0x616E6966u, 0x20796C6Cu, 0x2E2E2E32u, 0, 0x746C6966u,
  0x31207265u, 0x2E2E2Eu, 0x20202020u, 0x74736574u, 0x2E2E3937u, 0x2Eu, 0x746C6966u, 0x32207265u,
  0x2E2E2Eu, 0x73736170u, 0xA6465u, 0x6C696166u, 0xA6465u, 0x20202020u, 0x74736574u, 0x2E2E3038u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3138u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3238u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3338u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3438u,
  0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3538u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3638u,
  0x2Eu, 0x6C696166u, 0x25206465u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3738u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3838u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3938u, 0x2Eu,
  0x20202020u, 0x74736574u, 0x2E2E3039u, 0x2Eu, 0x656D6F73u, 0x6E696874u, 0x61662067u, 0x64656C69u,
  0xA21u, 0x20776F68u, 0x20646964u, 0x20756F79u, 0x20746567u, 0x65726568u, 0xA3Fu, 0x74616877u,
  0xA3F213Fu, 0, 0x20746F6Eu, 0x72726F63u, 0xA746365u, 0, 0x6F727265u, 0xA2172u,
  (uintptr_t)&g_407000_bytes.b[2304], 0x4059F0u, 0xC0u, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, (uintptr_t)&g_409000_bytes.b[0], (uintptr_t)&g_407000_bytes.b[2376], 0x2u, (uintptr_t)&g_407000_bytes.b[220], 0, 0, 0,
  0x100u, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, (uintptr_t)&g_407000_bytes.b[2384], 0, 0, 0, 0, 0,
  (uintptr_t)&g_407000_bytes.b[224], 0, 0, 0x99660674u, 0, 0xDu, 0x2B4u, 0x79ACu,
  0x67ACu, 0, 0x99660674u, 0, 0x10u, 0x24u, 0x7C60u, 0x6A60u,
  0, 0, 0, (uintptr_t)&g_409000_bytes.b[112], (uintptr_t)&g_407000_bytes.b[2324], 0, 0, 0x1u,
  (uintptr_t)&g_407000_bytes.b[2340], (uintptr_t)&g_407000_bytes.b[2348], 0, (uintptr_t)&g_409000_bytes.b[112], 0, 0, 0xFFFFFFFFu, 0,
  0x40u, (uintptr_t)&g_407000_bytes.b[2324], 0x59B0u, 0x67E5u, 0x18u, 0x80038003u, 0x7968u, 0x34u,
  0x799Cu, 0x10u, 0x6357u, 0x6396u, 0x6417u, 0x645Cu, 0x648Bu, 0x651Cu,
  0x651Fu, 0x6522u, 0x6525u, 0x6589u, 0x658Cu, 0x65F3u, 0x65F6u, 0x59B0u,
  0xCACu, 0x6740u, 0x90u, 0, 0x1000u, 0x57D0u, 0x7865742Eu, 0x6E6D2474u,
  0, 0x67D0u, 0x32u, 0x7865742Eu, 0x782474u, 0x7000u, 0xDCu, 0x6164692Eu,
  0x35246174u, 0, 0x70DCu, 0x8u, 0x6330302Eu, 0x6766u, 0x70E4u, 0x4u,
  0x5452432Eu, 0x41435824u, 0, 0x70E8u, 0x4u, 0x5452432Eu, 0x41435824u, 0x41u,
  0x70ECu, 0x4u, 0x5452432Eu, 0x5A435824u, 0, 0x70F0u, 0x4u, 0x5452432Eu,
  0x41495824u, 0, 0x70F4u, 0x4u, 0x5452432Eu, 0x41495824u, 0x41u, 0x70F8u,
  0x4u, 0x5452432Eu, 0x41495824u, 0x43u, 0x70FCu, 0x4u, 0x5452432Eu, 0x5A495824u,
  0, 0x7100u, 0x4u, 0x5452432Eu, 0x41505824u, 0, 0x7104u, 0x4u,
  0x5452432Eu, 0x5A505824u, 0, 0x7108u, 0x4u, 0x5452432Eu, 0x41545824u, 0,
  0x710Cu, 0x4u, 0x5452432Eu, 0x5A545824u, 0, 0x7110u, 0x7F0u, 0x6164722Eu,
  0x6174u, 0x7900u, 0x48u, 0x6164722Eu, 0x72246174u, 0, 0x7948u, 0x8u,
  0x6164722Eu, 0x73246174u, 0x74616478u, 0x61u, 0x7950u, 0x5Cu, 0x6164722Eu, 0x76246174u,
  0x6D746C6Fu, 0x64u, 0x79ACu, 0x2D8u, 0x6164722Eu, 0x7A246174u, 0x62647A7Au, 0x67u,
  0x7C84u, 0x4u, 0x6374722Eu, 0x41414924u, 0, 0x7C88u, 0x4u, 0x6374722Eu,
  0x5A5A4924u, 0, 0x7C8Cu, 0x4u, 0x6374722Eu, 0x41415424u, 0, 0x7C90u,
  0x8u, 0x6374722Eu, 0x5A5A5424u, 0, 0x7C98u, 0xBDCu, 0x6164782Eu, 0x78246174u,
  0, 0x8874u, 0x8Cu, 0x6164692Eu, 0x32246174u, 0, 0x8900u, 0x14u,
  0x6164692Eu, 0x33246174u, 0, 0x8914u, 0xDCu, 0x6164692Eu, 0x34246174u, 0,
  0x89F0u, 0x498u, 0x6164692Eu, 0x36246174u, 0, 0x9000u, 0x64u, 0x7461642Eu,
  0x61u, 0x9064u, 0xCu, 0x7461642Eu, 0x722461u, 0x9070u, 0x18u, 0x7461642Eu,
  0x73722461u, 0, 0x9088u, 0x60u, 0x7373622Eu, 0, 0xA000u, 0x60u,
  0x7273722Eu, 0x31302463u, 0, 0xA060u, 0x180u, 0x7273722Eu, 0x32302463u, 0,
  0x20u, 0xF4C77AABu, 0x428D6E0Du, 0x8793470Du, 0xA62BF09u, 0x210041E5u, 0x6114B0D8u, 0xD2E37840u,
  0x99660674u, 0, 0, 0, 0, 0, 0xFFFFFFFEu, 0,
  0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0, 0x40112Eu, 0, 0xFFFFFFFEu, 0,
  0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0, 0x4011B3u, 0, 0xFFFFFFFEu, 0,
  0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0, 0x401244u, 0, 0, 0x40123Eu,
  0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0, 0x40131Eu, 0,
  0x4012E1u, 0x4012F1u, 0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0x401383u,
  0x401392u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0,
  0x401521u, 0, 0, 0x4014F4u, 0xFFFFFFFEu, 0, 0xFFFFFF8Cu, 0,
  0xFFFFFFFEu, 0, 0x4015D9u, 0xFFFFFFFEu, 0x40161Bu, 0x40161Fu, 0xFFFFFFFEu, 0x401693u,
  0x401697u, 0xFFFFFFFEu, 0x40170Bu, 0x40170Fu, 0xFFFFFFFEu, 0x401771u, 0x401775u, 0xFFFFFFFEu,
  0x401810u, 0x401814u, 0x5u, 0, 0x401802u, 0xFFFFFFFEu, 0x4018B0u, 0x4018B4u,
  0x7u, 0, 0x4018A2u, 0xFFFFFFFEu, 0x40192Du, 0x401943u, 0xFFFFFFFEu, 0x4019B6u,
  0x4019CCu, 0xFFFFFFFEu, 0x401A39u, 0x401A4Fu, 0xFFFFFFFEu, 0x401ABAu, 0x401AD0u, 0xFFFFFFFEu,
  0x401B3Cu, 0x401B52u, 0xFFFFFFFEu, 0x401B77u, 0x401B89u, 0xFFFFFFFEu, 0x401C24u, 0x401C3Au,
  0xFFFFFFFEu, 0x401C5Fu, 0x401C71u, 0xFFFFFFFEu, 0, 0x401D60u, 0x11u, 0x401D2Bu,
  0x401D41u, 0xFFFFFFFEu, 0, 0x401DE6u, 0x13u, 0, 0x401DB0u, 0xFFFFFFFEu,
  0, 0x401E9Fu, 0x15u, 0, 0x401E97u, 0x16u, 0x401E72u, 0x401E78u,
  0xFFFFFFFEu, 0, 0x401F23u, 0x18u, 0, 0x401EEFu, 0xFFFFFFFEu, 0,
  0x401F8Eu, 0xFFFFFFFEu, 0, 0x401FF5u, 0xFFFFFFFEu, 0, 0x403C91u, 0xFFFFFFFEu,
  0, 0x40212Eu, 0xFFFFFFFEu, 0x402186u, 0x40218Cu, 0x1Eu, 0, 0x403CE6u,
  0xFFFFFFFEu, 0x402269u, 0x40226Fu, 0x20u, 0, 0x402256u, 0x21u, 0,
  0x403CF4u, 0x22u, 0, 0x40224Eu, 0xFFFFFFFEu, 0x40230Bu, 0x402311u, 0x24u,
  0, 0x402303u, 0x25u, 0, 0x4022E3u, 0xFFFFFFFEu, 0x40239Fu, 0x4023A5u,
  0x27u, 0, 0x40238Du, 0x28u, 0, 0x403D6Du, 0x29u, 0,
  0x402385u, 0xFFFFFFFEu, 0x40244Bu, 0x402451u, 0x2Bu, 0x40241Bu, 0x40242Bu, 0xFFFFFFFEu,
  0x4024CCu, 0x4024E2u, 0xFFFFFFFEu, 0x40256Fu, 0x402575u, 0xFFFFFFFEu, 0, 0x402615u,
  0xFFFFFFFEu, 0x4026C2u, 0x4026C8u, 0x30u, 0x402696u, 0x40269Cu, 0xFFFFFFFEu, 0,
  0x402793u, 0x32u, 0, 0x402786u, 0xFFFFFFFEu, 0, 0x402800u, 0xFFFFFFFEu,
  0, 0x4028A1u, 0x35u, 0, 0x402879u, 0xFFFFFFFEu, 0, 0x402941u,
  0x37u, 0, 0x402934u, 0xFFFFFFFEu, 0x4029D1u, 0x4029D7u, 0xFFFFFFFEu, 0,
  0x402A77u, 0xFFFFFFFEu, 0x402B1Eu, 0x402B24u, 0x3Bu, 0x402AF2u, 0x402AF8u, 0xFFFFFFFEu,
  0, 0x402BEDu, 0x3Du, 0, 0x402BE0u, 0xFFFFFFFEu, 0, 0x402C33u,
  0xFFFFFFFEu, 0, 0x402CDEu, 0x40u, 0, 0x402CA6u, 0xFFFFFFFEu, 0,
  0x402D57u, 0x42u, 0, 0x402D4Du, 0xFFFFFFFEu, 0x402DBFu, 0x402DC5u, 0xFFFFFFFEu,
  0, 0x402E40u, 0xFFFFFFFEu, 0x402ED7u, 0x402EDDu, 0x46u, 0x402EB5u, 0x402EBBu,
  0xFFFFFFFEu, 0, 0x402F9Au, 0x48u, 0, 0x402F63u, 0xFFFFFFFEu, 0,
  0x402FF7u, 0xFFFFFFFEu, 0, 0x403097u, 0x4Bu, 0, 0x403072u, 0xFFFFFFFEu,
  0, 0x403133u, 0x4Du, 0, 0x403129u, 0xFFFFFFFEu, 0, 0x4031CCu,
  0xFFFFFFFEu, 0, 0x403264u, 0xFFFFFFFEu, 0, 0x4032E3u, 0xFFFFFFFEu, 0,
  0x4033AEu, 0x52u, 0, 0x40336Fu, 0xFFFFFFFEu, 0, 0x40346Du, 0x54u,
  0, 0x403455u, 0xFFFFFFFEu, 0x4034CBu, 0x4034CFu, 0xFFFFFFFEu, 0, 0x403515u,
  0xFFFFFFFEu, 0, 0x403585u, 0xFFFFFFFEu, 0, 0x4035B4u, 0xFFFFFFFEu, 0x40362Au,
  0x40362Eu, 0xFFFFFFFEu, 0x40365Bu, 0x403662u, 0xFFFFFFFEu, 0x4036F6u, 0x4036FCu, 0x5Cu,
  0x4036C5u, 0x4036CBu, 0xFFFFFFFEu, 0x4037F2u, 0x4037F8u, 0x5Eu, 0x4037C9u, 0x4037CFu,
  0xFFFFFFFEu, 0x4038A0u, 0x4038A6u, 0x60u, 0, 0x403885u, 0xFFFFFFFEu, 0x403947u,
  0x40394Du, 0x62u, 0, 0x403931u, 0xFFFFFFFEu, 0x4039E2u, 0x4039E8u, 0x64u,
  0, 0x4039C5u, 0xFFFFFFFEu, 0x403A8Fu, 0x403A95u, 0x66u, 0, 0x403A72u,
  0xFFFFFFFEu, 0x403B43u, 0x403B49u, 0x68u, 0, 0x403B0Bu, 0x68u, 0,
  0x403B34u, 0xFFFFFFFEu, 0x403C00u, 0x403C06u, 0x6Bu, 0, 0x403BC4u, 0x6Bu,
  0, 0x403BF4u, 0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0x403E3Bu,
  0x403E4Eu, 0, 0, 0x403E22u, 0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0,
  0xFFFFFFFEu, 0x403EFFu, 0x403F10u, 0, 0, 0x403EE2u, 0xFFFFFFFEu, 0,
  0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0x40401Cu, 0x404030u, 0, 0, 0x404002u,
  0x1u, 0, 0x403FC3u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0,
  0xFFFFFFFEu, 0x404141u, 0x404152u, 0, 0, 0x404122u, 0x1u, 0,
  0x4040E3u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0x404236u,
  0x40424Bu, 0, 0, 0x40421Bu, 0x1u, 0, 0x404203u, 0,
  0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0x40432Bu, 0x40433Cu, 0,
  0, 0x40430Bu, 0x1u, 0, 0x4042F3u, 0, 0xFFFFFFFEu, 0,
  0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0x40444Cu, 0x404461u, 0, 0, 0x404431u,
  0x1u, 0x4043F9u, 0x40440Au, 0x2u, 0, 0x4043DEu, 0xFFFFFFFEu, 0,
  0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0x404581u, 0x404592u, 0, 0, 0x404561u,
  0x1u, 0x404529u, 0x40453Au, 0x2u, 0, 0x40450Eu, 0xFFFFFFFEu, 0,
  0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0x4046AFu, 0x4046C0u, 0, 0, 0x404694u,
  0x1u, 0x404659u, 0x40466Du, 0x2u, 0, 0x40463Eu, 0xFFFFFFFEu, 0,
  0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0x4047E1u, 0x4047F2u, 0, 0, 0x4047C6u,
  0x1u, 0x40478Eu, 0x40479Fu, 0x2u, 0, 0x40476Eu, 0xFFFFFFFEu, 0,
  0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0x40487Eu, 0x404884u, 0xFFFFFFFEu, 0x4048EBu, 0x4048F1u,
  0xFFFFFFFEu, 0x404958u, 0x40495Eu, 0xFFFFFFFEu, 0x4049C5u, 0x4049CBu, 0xFFFFFFFEu, 0x404A32u,
  0x404A38u, 0xFFFFFFFEu, 0x404A9Fu, 0x404AA5u, 0xFFFFFFFEu, 0x404B0Cu, 0x404B12u, 0xFFFFFFFEu,
  0x404B79u, 0x404B7Fu, 0xFFFFFFFEu, 0x404BE6u, 0x404BECu, 0xFFFFFFFEu, 0x404C53u, 0x404C59u,
  0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0x404FDAu, 0x404FEFu, 0,
  0, 0x404FCAu, 0x1u, 0, 0x404FB7u, 0, 0xFFFFFFFEu, 0,
  0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0, 0x4050E2u, 0, 0, 0x4050B8u,
  0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0, 0x405170u, 0,
  0x405142u, 0x405148u, 0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0,
  0x405267u, 0, 0x405237u, 0x40523Du, 0x1u, 0, 0x40522Du, 0,
  0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0, 0x40533Au, 0,
  0x4052D3u, 0x4052D9u, 0, 0, 0x405308u, 0, 0xFFFFFFFEu, 0,
  0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0, 0x4054D2u, 0, 0x4054AAu, 0x4054B0u,
  0x1u, 0, 0x405490u, 0x2u, 0x40546Au, 0x405470u, 0x3u, 0,
  0x405452u, 0x4u, 0x4053F9u, 0x4053FFu, 0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0,
  0xFFFFFFFEu, 0, 0x4055FBu, 0, 0x4055D7u, 0x4055DDu, 0x1u, 0,
  0x4055D1u, 0x2u, 0x4055A9u, 0x4055AFu, 0x3u, 0, 0x4055A3u, 0x4u,
  0x40554Cu, 0x405552u, 0x4u, 0, 0x405581u, 0, 0xFFFFFFFEu, 0,
  0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0, 0x40576Bu, 0, 0x40573Du, 0x405743u,
  0x1u, 0x40572Bu, 0x405731u, 0x2u, 0x405719u, 0x40571Fu, 0x3u, 0x405705u,
  0x40570Du, 0x4u, 0x4056F1u, 0x4056F9u, 0x5u, 0x4056D0u, 0x4056DBu, 0x6u,
  0x4056B0u, 0x4056C4u, 0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0x404D28u,
  0x404D3Bu, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0x405941u,
  0x405947u, 0, 0, 0x4058BDu, 0xFFFFFFFFu, 0x4067D0u, 0, 0x4067D8u,
  0x19930522u, 0x2u, (uintptr_t)&g_407000_bytes.b[6096], 0, 0, 0, 0, 0,
  0, 0, 0, 0, (uintptr_t)&g_407000_bytes.b[6164], 0x1u, (uintptr_t)&g_407000_bytes.b[6172], 0x1u,
  (uintptr_t)&g_409000_bytes.b[100], 0, 0xFFFFFFFFu, 0, 0x4u, 0, 0xFFFFFFFEu, 0,
  0xFFFFFFCCu, 0, 0xFFFFFFFEu, 0x405C83u, 0x405C98u, 0, 0xFFFFFFFEu, 0,
  0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0x405F42u, 0x405F55u, 0x8914u, 0, 0,
  0x8A02u, 0x7000u, 0x893Cu, 0, 0, 0x8AE4u, 0x7028u, 0x89DCu,
  0, 0, 0x8D20u, 0x70C8u, 0x898Cu, 0, 0, 0x8D40u,
  0x7078u, 0x897Cu, 0, 0, 0x8D62u, 0x7068u, 0x8974u, 0,
  0, 0x8D82u, 0x7060u, 0x8968u, 0, 0, 0x8DA4u, 0x7054u,
  0, 0, 0, 0, 0, 0x89F0u, 0x8E58u, 0x8E3Au,
  0x8E24u, 0x8E0Au, 0x8DF4u, 0x8DDEu, 0x8DC4u, 0x8E6Cu, 0, 0x8AC6u,
  0x8A6Au, 0x8AB0u, 0x8A10u, 0x8A80u, 0x8A48u, 0x8A30u, 0x8A1Eu, 0x8A54u,
  0x8A96u, 0, 0x8D18u, 0x8CA6u, 0, 0x8C90u, 0, 0x8B88u,
  0x8B4Cu, 0x8B32u, 0, 0x8C4Eu, 0x8C58u, 0x8C62u, 0x8C14u, 0x8BD8u,
  0x8C06u, 0x8B78u, 0x8CC6u, 0x8CE2u, 0x8CFEu, 0x8D0Cu, 0x8BB6u, 0x8C32u,
  0x8C1Cu, 0x8B66u, 0x8BFAu, 0x8B22u, 0x8B9Cu, 0x8C40u, 0, 0x8CB6u,
  0x8B08u, 0x8AF6u, 0x8C24u, 0, 0x61520494u, 0x45657369u, 0x70656378u, 0x6E6F6974u,
  0x454B0000u, 0x4C454E52u, 0x642E3233u, 0x6C6Cu, 0x6C5F003Cu, 0x6A676E6Fu, 0x7865706Du, 0x3B0000u,
  0x636F6C5Fu, 0x755F6C61u, 0x6E69776Eu, 0x3464u, 0x735F003Fu, 0x6C5F6865u, 0x6A676E6Fu, 0x755F706Du,
  0x6E69776Eu, 0x3464u, 0x735F0042u, 0x6D6A7465u, 0x3370u, 0x435F0001u, 0x68547878u, 0x45776F72u,
  0x70656378u, 0x6E6F6974u, 0x100000u, 0x78435F5Fu, 0x61724678u, 0x6148656Du, 0x656C646Eu, 0x3372u,
  0x5F5F0011u, 0x4C787843u, 0x6A676E6Fu, 0x6E55706Du, 0x646E6977u, 0x350000u, 0x6378655Fu, 0x5F747065u,
  0x646E6168u, 0x3472656Cu, 0x6D6F635Fu, 0x6E6F6Du, 0x5F5F001Cu, 0x72727563u, 0x5F746E65u, 0x65637865u,
  0x6F697470u, 0x1D006Eu, 0x75635F5Fu, 0x6E657272u, 0x78655F74u, 0x74706563u, 0x5F6E6F69u, 0x746E6F63u,
  0x747865u, 0x55524356u, 0x4D49544Eu, 0x30343145u, 0x6C6C642Eu, 0, 0x63615F5Fu, 0x695F7472u,
  0x665F626Fu, 0x636E75u, 0x5F5F0003u, 0x69647473u, 0x6F635F6Fu, 0x6E6F6D6Du, 0x7066765Fu, 0x746E6972u,
  0x1D0066u, 0x6E6F635Fu, 0x6C6F7274u, 0x735F7066u, 0x660000u, 0x62696C5Fu, 0x73735F6Du, 0x655F3265u,
  0x705F7078u, 0x69636572u, 0x6573u, 0x6C5F0068u, 0x5F6D6269u, 0x32657373u, 0x676F6C5Fu, 0x6572705Fu,
  0x65736963u, 0x420000u, 0x6865735Fu, 0x6C69665Fu, 0x5F726574u, 0x657865u, 0x735F0044u, 0x615F7465u,
  0x745F7070u, 0x657079u, 0x5F5F002Eu, 0x75746573u, 0x6D726573u, 0x65687461u, 0x7272u, 0x635F0019u,
  0x69666E6Fu, 0x65727567u, 0x72616E5Fu, 0x5F776F72u, 0x76677261u, 0x350000u, 0x696E695Fu, 0x6C616974u,
  0x5F657A69u, 0x7272616Eu, 0x655F776Fu, 0x7269766Eu, 0x656D6E6Fu, 0x746Eu, 0x675F002Au, 0x695F7465u,
  0x6974696Eu, 0x6E5F6C61u, 0x6F727261u, 0x6E655F77u, 0x6F726976u, 0x6E656D6Eu, 0x380074u, 0x696E695Fu,
  0x72657474u, 0x39006Du, 0x696E695Fu, 0x72657474u, 0x655F6Du, 0x78650058u, 0x7469u, 0x655F0025u,
  0x746978u, 0x735F0054u, 0x665F7465u, 0x65646F6Du, 0x50000u, 0x5F705F5Fu, 0x72615F5Fu, 0x6367u,
  0x5F5F0006u, 0x5F5F5F70u, 0x76677261u, 0x170000u, 0x7865635Fu, 0x7469u, 0x635F0016u, 0x6978655Fu,
  0x3F0074u, 0x6765725Fu, 0x65747369u, 0x68745F72u, 0x64616572u, 0x636F6C5Fu, 0x655F6C61u, 0x615F6578u,
  0x69786574u, 0x61635F74u, 0x61626C6Cu, 0x6B63u, 0x635F0008u, 0x69666E6Fu, 0x72687467u, 0x6C646165u,
  0x6C61636Fu, 0x160065u, 0x7465735Fu, 0x77656E5Fu, 0x646F6D5Fu, 0x10065u, 0x5F705F5Fu, 0x6D6F635Fu,
  0x65646F6Du, 0x360000u, 0x696E695Fu, 0x6C616974u, 0x5F657A69u, 0x78656E6Fu, 0x745F7469u, 0x656C6261u,
  0x3E0000u, 0x6765725Fu, 0x65747369u, 0x6E6F5F72u, 0x74697865u, 0x6E75665Fu, 0x6F697463u, 0x1F006Eu,
  0x7472635Fu, 0x6574615Fu, 0x746978u, 0x6574006Au, 0x6E696D72u, 0x657461u, 0x72660018u, 0x6565u,
  0x2D697061u, 0x772D736Du, 0x632D6E69u, 0x732D7472u, 0x6F696474u, 0x2D316C2Du, 0x2E302D31u, 0x6C6C64u,
  0x2D697061u, 0x772D736Du, 0x632D6E69u, 0x722D7472u, 0x69746E75u, 0x6C2D656Du, 0x2D312D31u, 0x6C642E30u,
  0x7061006Cu, 0x736D2D69u, 0x6E69772Du, 0x7472632Du, 0x74616D2Du, 0x316C2D68u, 0x302D312Du, 0x6C6C642Eu,
  0x70610000u, 0x736D2D69u, 0x6E69772Du, 0x7472632Du, 0x636F6C2Du, 0x2D656C61u, 0x312D316Cu, 0x642E302Du,
  0x6C6Cu, 0x2D697061u, 0x772D736Du, 0x632D6E69u, 0x682D7472u, 0x2D706165u, 0x312D316Cu, 0x642E302Du,
  0x6C6Cu, 0x7551047Eu, 0x50797265u, 0x6F667265u, 0x6E616D72u, 0x6F436563u, 0x65746E75u, 0x23C0072u,
  0x43746547u, 0x65727275u, 0x7250746Eu, 0x7365636Fu, 0x644973u, 0x65470240u, 0x72754374u, 0x746E6572u,
  0x65726854u, 0x64496461u, 0x3130000u, 0x53746547u, 0x65747379u, 0x6D69546Du, 0x46734165u, 0x54656C69u,
  0x656D69u, 0x6E490391u, 0x61697469u, 0x657A696Cu, 0x73694C53u, 0x61654874u, 0x5A80064u, 0x55746553u,
  0x6E61686Eu, 0x64656C64u, 0x65637845u, 0x6F697470u, 0x6C69466Eu, 0x726574u, 0x6547029Fu, 0x646F4D74u,
  0x48656C75u, 0x6C646E61u, 0x5765u, 0x734903B5u, 0x636F7250u, 0x6F737365u, 0x61654672u, 0x65727574u,
  0x73657250u, 0x746E65u
} };
/* neverd.image: 0x409000 .. 0x4090E8 */
union g_409000_bytes_words g_409000_bytes = { .w = {
  0xBB40E64Eu, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0x44BF19B1u, 0x9875u, 0xFFFFFFFFu, 0x1u, 0x1u, 0, 0xFFFFFFFFu, 0xFFFFFFFFu,
  0x1u, (uintptr_t)&g_407000_bytes.b[2052], 0, 0x482Eu, (uintptr_t)&g_407000_bytes.b[2052], 0, 0x56413F2Eu, 0x65707974u,
  0x666E695Fu, 0x40406Fu, 0, 0, 0, 0, 0, 0,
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
 * registration.handler=0x4059B0, scope_table=0x407C98, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4010EA, remove=0x0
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
 * registration.handler=0x4059B0, scope_table=0x407CB8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40116A, remove=0x0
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
 * registration.handler=0x4059B0, scope_table=0x407CD8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4011FA, remove=0x0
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
 * registration.handler=0x4059B0, scope_table=0x407D00, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40129A, remove=0x0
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
 * registration.handler=0x4059B0, scope_table=0x407D28, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40135A, remove=0x0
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
 * registration.handler=0x4059B0, scope_table=0x407D48, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4014CA, remove=0x0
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
 * code=[0x401530, 0x403DC0)
 * highir.structured_regions=110, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x407D70, try_level_offset=-4, entry_level=-2, install=0x401544, remove=0x0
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
 * registration.scope[28]: finally, enclosing=-2, filter=0x0, handler=0x403C91
 * registration.scope[29]: finally, enclosing=-2, filter=0x0, handler=0x40212E
 * registration.scope[30]: except, enclosing=-2, filter=0x402186, handler=0x40218C
 * registration.scope[31]: finally, enclosing=30, filter=0x0, handler=0x403CE6
 * registration.scope[32]: except, enclosing=-2, filter=0x402269, handler=0x40226F
 * registration.scope[33]: finally, enclosing=32, filter=0x0, handler=0x402256
 * registration.scope[34]: finally, enclosing=33, filter=0x0, handler=0x403CF4
 * registration.scope[35]: finally, enclosing=34, filter=0x0, handler=0x40224E
 * registration.scope[36]: except, enclosing=-2, filter=0x40230B, handler=0x402311
 * registration.scope[37]: finally, enclosing=36, filter=0x0, handler=0x402303
 * registration.scope[38]: finally, enclosing=37, filter=0x0, handler=0x4022E3
 * registration.scope[39]: except, enclosing=-2, filter=0x40239F, handler=0x4023A5
 * registration.scope[40]: finally, enclosing=39, filter=0x0, handler=0x40238D
 * registration.scope[41]: finally, enclosing=40, filter=0x0, handler=0x403D6D
 * registration.scope[42]: finally, enclosing=41, filter=0x0, handler=0x402385
 * registration.scope[43]: except, enclosing=-2, filter=0x40244B, handler=0x402451
 * registration.scope[44]: except, enclosing=43, filter=0x40241B, handler=0x40242B
 * registration.scope[45]: except, enclosing=-2, filter=0x4024CC, handler=0x4024E2
 * registration.scope[46]: except, enclosing=-2, filter=0x40256F, handler=0x402575
 * registration.scope[47]: finally, enclosing=-2, filter=0x0, handler=0x402615
 * registration.scope[48]: except, enclosing=-2, filter=0x4026C2, handler=0x4026C8
 * registration.scope[49]: except, enclosing=48, filter=0x402696, handler=0x40269C
 * registration.scope[50]: finally, enclosing=-2, filter=0x0, handler=0x402793
 * registration.scope[51]: finally, enclosing=50, filter=0x0, handler=0x402786
 * registration.scope[52]: finally, enclosing=-2, filter=0x0, handler=0x402800
 * registration.scope[53]: finally, enclosing=-2, filter=0x0, handler=0x4028A1
 * registration.scope[54]: finally, enclosing=53, filter=0x0, handler=0x402879
 * registration.scope[55]: finally, enclosing=-2, filter=0x0, handler=0x402941
 * registration.scope[56]: finally, enclosing=55, filter=0x0, handler=0x402934
 * registration.scope[57]: except, enclosing=-2, filter=0x4029D1, handler=0x4029D7
 * registration.scope[58]: finally, enclosing=-2, filter=0x0, handler=0x402A77
 * registration.scope[59]: except, enclosing=-2, filter=0x402B1E, handler=0x402B24
 * registration.scope[60]: except, enclosing=59, filter=0x402AF2, handler=0x402AF8
 * registration.scope[61]: finally, enclosing=-2, filter=0x0, handler=0x402BED
 * registration.scope[62]: finally, enclosing=61, filter=0x0, handler=0x402BE0
 * registration.scope[63]: finally, enclosing=-2, filter=0x0, handler=0x402C33
 * registration.scope[64]: finally, enclosing=-2, filter=0x0, handler=0x402CDE
 * registration.scope[65]: finally, enclosing=64, filter=0x0, handler=0x402CA6
 * registration.scope[66]: finally, enclosing=-2, filter=0x0, handler=0x402D57
 * registration.scope[67]: finally, enclosing=66, filter=0x0, handler=0x402D4D
 * registration.scope[68]: except, enclosing=-2, filter=0x402DBF, handler=0x402DC5
 * registration.scope[69]: finally, enclosing=-2, filter=0x0, handler=0x402E40
 * registration.scope[70]: except, enclosing=-2, filter=0x402ED7, handler=0x402EDD
 * registration.scope[71]: except, enclosing=70, filter=0x402EB5, handler=0x402EBB
 * registration.scope[72]: finally, enclosing=-2, filter=0x0, handler=0x402F9A
 * registration.scope[73]: finally, enclosing=72, filter=0x0, handler=0x402F63
 * registration.scope[74]: finally, enclosing=-2, filter=0x0, handler=0x402FF7
 * registration.scope[75]: finally, enclosing=-2, filter=0x0, handler=0x403097
 * registration.scope[76]: finally, enclosing=75, filter=0x0, handler=0x403072
 * registration.scope[77]: finally, enclosing=-2, filter=0x0, handler=0x403133
 * registration.scope[78]: finally, enclosing=77, filter=0x0, handler=0x403129
 * registration.scope[79]: finally, enclosing=-2, filter=0x0, handler=0x4031CC
 * registration.scope[80]: finally, enclosing=-2, filter=0x0, handler=0x403264
 * registration.scope[81]: finally, enclosing=-2, filter=0x0, handler=0x4032E3
 * registration.scope[82]: finally, enclosing=-2, filter=0x0, handler=0x4033AE
 * registration.scope[83]: finally, enclosing=82, filter=0x0, handler=0x40336F
 * registration.scope[84]: finally, enclosing=-2, filter=0x0, handler=0x40346D
 * registration.scope[85]: finally, enclosing=84, filter=0x0, handler=0x403455
 * registration.scope[86]: except, enclosing=-2, filter=0x4034CB, handler=0x4034CF
 * registration.scope[87]: finally, enclosing=-2, filter=0x0, handler=0x403515
 * registration.scope[88]: finally, enclosing=-2, filter=0x0, handler=0x403585
 * registration.scope[89]: finally, enclosing=-2, filter=0x0, handler=0x4035B4
 * registration.scope[90]: except, enclosing=-2, filter=0x40362A, handler=0x40362E
 * registration.scope[91]: except, enclosing=-2, filter=0x40365B, handler=0x403662
 * registration.scope[92]: except, enclosing=-2, filter=0x4036F6, handler=0x4036FC
 * registration.scope[93]: except, enclosing=92, filter=0x4036C5, handler=0x4036CB
 * registration.scope[94]: except, enclosing=-2, filter=0x4037F2, handler=0x4037F8
 * registration.scope[95]: except, enclosing=94, filter=0x4037C9, handler=0x4037CF
 * registration.scope[96]: except, enclosing=-2, filter=0x4038A0, handler=0x4038A6
 * registration.scope[97]: finally, enclosing=96, filter=0x0, handler=0x403885
 * registration.scope[98]: except, enclosing=-2, filter=0x403947, handler=0x40394D
 * registration.scope[99]: finally, enclosing=98, filter=0x0, handler=0x403931
 * registration.scope[100]: except, enclosing=-2, filter=0x4039E2, handler=0x4039E8
 * registration.scope[101]: finally, enclosing=100, filter=0x0, handler=0x4039C5
 * registration.scope[102]: except, enclosing=-2, filter=0x403A8F, handler=0x403A95
 * registration.scope[103]: finally, enclosing=102, filter=0x0, handler=0x403A72
 * registration.scope[104]: except, enclosing=-2, filter=0x403B43, handler=0x403B49
 * registration.scope[105]: finally, enclosing=104, filter=0x0, handler=0x403B0B
 * registration.scope[106]: finally, enclosing=104, filter=0x0, handler=0x403B34
 * registration.scope[107]: except, enclosing=-2, filter=0x403C00, handler=0x403C06
 * registration.scope[108]: finally, enclosing=107, filter=0x0, handler=0x403BC4
 * registration.scope[109]: finally, enclosing=107, filter=0x0, handler=0x403BF4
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
 * registration.state_store[82]: store=0x402548, end=0x40254F, level=46, width=4
 * registration.state_store[83]: store=0x402555, end=0x40255C, level=-2, width=4
 * registration.state_store[84]: store=0x402566, end=0x40256D, level=-2, width=4
 * registration.state_store[85]: store=0x40257E, end=0x402585, level=-2, width=4
 * registration.state_store[86]: store=0x4025D4, end=0x4025DB, level=47, width=4
 * registration.state_store[87]: store=0x4025FE, end=0x402605, level=-2, width=4
 * registration.state_store[88]: store=0x402667, end=0x40266E, level=48, width=4
 * registration.state_store[89]: store=0x40266F, end=0x402676, level=49, width=4
 * registration.state_store[90]: store=0x40267C, end=0x402683, level=-2, width=4
 * registration.state_store[91]: store=0x40268D, end=0x402694, level=48, width=4
 * registration.state_store[92]: store=0x4026A8, end=0x4026AF, level=48, width=4
 * registration.state_store[93]: store=0x4026B9, end=0x4026C0, level=-2, width=4
 * registration.state_store[94]: store=0x4026D1, end=0x4026D8, level=-2, width=4
 * registration.state_store[95]: store=0x40272A, end=0x402731, level=50, width=4
 * registration.state_store[96]: store=0x402732, end=0x402739, level=51, width=4
 * registration.state_store[97]: store=0x40275C, end=0x402763, level=50, width=4
 * registration.state_store[98]: store=0x40276F, end=0x402776, level=-2, width=4
 * registration.state_store[99]: store=0x4027E1, end=0x4027E8, level=52, width=4
 * registration.state_store[100]: store=0x4027F2, end=0x4027F9, level=-2, width=4
 * registration.state_store[101]: store=0x402852, end=0x402859, level=53, width=4
 * registration.state_store[102]: store=0x40285A, end=0x402861, level=54, width=4
 * registration.state_store[103]: store=0x40286B, end=0x402872, level=53, width=4
 * registration.state_store[104]: store=0x4028FA, end=0x402901, level=55, width=4
 * registration.state_store[105]: store=0x402902, end=0x402909, level=56, width=4
 * registration.state_store[106]: store=0x402913, end=0x40291A, level=55, width=4
 * registration.state_store[107]: store=0x402926, end=0x40292D, level=-2, width=4
 * registration.state_store[108]: store=0x402995, end=0x40299C, level=57, width=4
 * registration.state_store[109]: store=0x4029A2, end=0x4029A9, level=-2, width=4
 * registration.state_store[110]: store=0x4029C8, end=0x4029CF, level=-2, width=4
 * registration.state_store[111]: store=0x4029E0, end=0x4029E7, level=-2, width=4
 * registration.state_store[112]: store=0x402A22, end=0x402A29, level=58, width=4
 * registration.state_store[113]: store=0x402A61, end=0x402A68, level=-2, width=4
 * registration.state_store[114]: store=0x402AB0, end=0x402AB7, level=59, width=4
 * registration.state_store[115]: store=0x402AB8, end=0x402ABF, level=60, width=4
 * registration.state_store[116]: store=0x402AC5, end=0x402ACC, level=-2, width=4
 * registration.state_store[117]: store=0x402AE9, end=0x402AF0, level=59, width=4
 * registration.state_store[118]: store=0x402B04, end=0x402B0B, level=59, width=4
 * registration.state_store[119]: store=0x402B15, end=0x402B1C, level=-2, width=4
 * registration.state_store[120]: store=0x402B2D, end=0x402B34, level=-2, width=4
 * registration.state_store[121]: store=0x402B70, end=0x402B77, level=61, width=4
 * registration.state_store[122]: store=0x402B78, end=0x402B7F, level=62, width=4
 * registration.state_store[123]: store=0x402BB7, end=0x402BBE, level=61, width=4
 * registration.state_store[124]: store=0x402BCA, end=0x402BD1, level=-2, width=4
 * registration.state_store[125]: store=0x402C1D, end=0x402C24, level=63, width=4
 * registration.state_store[126]: store=0x402C25, end=0x402C2C, level=-2, width=4
 * registration.state_store[127]: store=0x402C7D, end=0x402C84, level=64, width=4
 * registration.state_store[128]: store=0x402C85, end=0x402C8C, level=65, width=4
 * registration.state_store[129]: store=0x402C98, end=0x402C9F, level=64, width=4
 * registration.state_store[130]: store=0x402D1C, end=0x402D23, level=66, width=4
 * registration.state_store[131]: store=0x402D24, end=0x402D2B, level=67, width=4
 * registration.state_store[132]: store=0x402D2C, end=0x402D33, level=66, width=4
 * registration.state_store[133]: store=0x402D3F, end=0x402D46, level=-2, width=4
 * registration.state_store[134]: store=0x402DAB, end=0x402DB2, level=68, width=4
 * registration.state_store[135]: store=0x402DB3, end=0x402DBA, level=-2, width=4
 * registration.state_store[136]: store=0x402DCB, end=0x402DD2, level=-2, width=4
 * registration.state_store[137]: store=0x402E20, end=0x402E27, level=69, width=4
 * registration.state_store[138]: store=0x402E99, end=0x402EA0, level=70, width=4
 * registration.state_store[139]: store=0x402EA1, end=0x402EA8, level=71, width=4
 * registration.state_store[140]: store=0x402EA9, end=0x402EB0, level=-2, width=4
 * registration.state_store[141]: store=0x402EC7, end=0x402ECE, level=70, width=4
 * registration.state_store[142]: store=0x402EE6, end=0x402EED, level=-2, width=4
 * registration.state_store[143]: store=0x402F3B, end=0x402F42, level=72, width=4
 * registration.state_store[144]: store=0x402F43, end=0x402F4A, level=73, width=4
 * registration.state_store[145]: store=0x402F74, end=0x402F7B, level=-2, width=4
 * registration.state_store[146]: store=0x402FD9, end=0x402FE0, level=74, width=4
 * registration.state_store[147]: store=0x402FE9, end=0x402FF0, level=-2, width=4
 * registration.state_store[148]: store=0x40304C, end=0x403053, level=75, width=4
 * registration.state_store[149]: store=0x403054, end=0x40305B, level=76, width=4
 * registration.state_store[150]: store=0x403064, end=0x40306B, level=75, width=4
 * registration.state_store[151]: store=0x4030F0, end=0x4030F7, level=77, width=4
 * registration.state_store[152]: store=0x4030F8, end=0x4030FF, level=78, width=4
 * registration.state_store[153]: store=0x403108, end=0x40310F, level=77, width=4
 * registration.state_store[154]: store=0x40311B, end=0x403122, level=-2, width=4
 * registration.state_store[155]: store=0x40317E, end=0x403185, level=79, width=4
 * registration.state_store[156]: store=0x4031A4, end=0x4031AB, level=-2, width=4
 * registration.state_store[157]: store=0x4031FE, end=0x403205, level=80, width=4
 * registration.state_store[158]: store=0x403230, end=0x403237, level=-2, width=4
 * registration.state_store[159]: store=0x403296, end=0x40329D, level=81, width=4
 * registration.state_store[160]: store=0x4032BB, end=0x4032C2, level=-2, width=4
 * registration.state_store[161]: store=0x403315, end=0x40331C, level=82, width=4
 * registration.state_store[162]: store=0x403324, end=0x40332B, level=83, width=4
 * registration.state_store[163]: store=0x40334A, end=0x403351, level=82, width=4
 * registration.state_store[164]: store=0x403386, end=0x40338D, level=-2, width=4
 * registration.state_store[165]: store=0x4033E0, end=0x4033E7, level=84, width=4
 * registration.state_store[166]: store=0x4033EF, end=0x4033F6, level=85, width=4
 * registration.state_store[167]: store=0x403415, end=0x40341C, level=84, width=4
 * registration.state_store[168]: store=0x40342D, end=0x403434, level=-2, width=4
 * registration.state_store[169]: store=0x403463, end=0x40346A, level=84, width=4
 * registration.state_store[170]: store=0x40349F, end=0x4034A6, level=86, width=4
 * registration.state_store[171]: store=0x4034BF, end=0x4034C6, level=-2, width=4
 * registration.state_store[172]: store=0x4034D3, end=0x4034DA, level=87, width=4
 * registration.state_store[173]: store=0x4034E6, end=0x4034ED, level=-2, width=4
 * registration.state_store[174]: store=0x4034F9, end=0x403500, level=-2, width=4
 * registration.state_store[175]: store=0x403547, end=0x40354E, level=88, width=4
 * registration.state_store[176]: store=0x40355D, end=0x403564, level=-2, width=4
 * registration.state_store[177]: store=0x40358C, end=0x403593, level=89, width=4
 * registration.state_store[178]: store=0x40359F, end=0x4035A6, level=-2, width=4
 * registration.state_store[179]: store=0x4035FE, end=0x403605, level=90, width=4
 * registration.state_store[180]: store=0x40361E, end=0x403625, level=-2, width=4
 * registration.state_store[181]: store=0x403632, end=0x403639, level=91, width=4
 * registration.state_store[182]: store=0x40364F, end=0x403656, level=-2, width=4
 * registration.state_store[183]: store=0x40366E, end=0x403675, level=-2, width=4
 * registration.state_store[184]: store=0x403675, end=0x40367C, level=-2, width=4
 * registration.state_store[185]: store=0x4036B3, end=0x4036BA, level=92, width=4
 * registration.state_store[186]: store=0x4036BB, end=0x4036C2, level=93, width=4
 * registration.state_store[187]: store=0x4036D1, end=0x4036D8, level=92, width=4
 * registration.state_store[188]: store=0x4036EA, end=0x4036F1, level=-2, width=4
 * registration.state_store[189]: store=0x403708, end=0x40370F, level=-2, width=4
 * registration.state_store[190]: store=0x40377A, end=0x403781, level=94, width=4
 * registration.state_store[191]: store=0x40379D, end=0x4037A4, level=95, width=4
 * registration.state_store[192]: store=0x4037C0, end=0x4037C7, level=94, width=4
 * registration.state_store[193]: store=0x4037DB, end=0x4037E2, level=94, width=4
 * registration.state_store[194]: store=0x4037E9, end=0x4037F0, level=-2, width=4
 * registration.state_store[195]: store=0x403802, end=0x403809, level=-2, width=4
 * registration.state_store[196]: store=0x403854, end=0x40385B, level=96, width=4
 * registration.state_store[197]: store=0x40385C, end=0x403863, level=97, width=4
 * registration.state_store[198]: store=0x40386C, end=0x403873, level=96, width=4
 * registration.state_store[199]: store=0x403879, end=0x403880, level=-2, width=4
 * registration.state_store[200]: store=0x4038B2, end=0x4038B9, level=-2, width=4
 * registration.state_store[201]: store=0x4038F0, end=0x4038F7, level=98, width=4
 * registration.state_store[202]: store=0x4038F8, end=0x4038FF, level=99, width=4
 * registration.state_store[203]: store=0x403918, end=0x40391F, level=98, width=4
 * registration.state_store[204]: store=0x403925, end=0x40392C, level=-2, width=4
 * registration.state_store[205]: store=0x403959, end=0x403960, level=-2, width=4
 * registration.state_store[206]: store=0x403997, end=0x40399E, level=100, width=4
 * registration.state_store[207]: store=0x40399F, end=0x4039A6, level=101, width=4
 * registration.state_store[208]: store=0x4039AF, end=0x4039B6, level=100, width=4
 * registration.state_store[209]: store=0x4039BC, end=0x4039C3, level=-2, width=4
 * registration.state_store[210]: store=0x4039F4, end=0x4039FB, level=-2, width=4
 * registration.state_store[211]: store=0x403A35, end=0x403A3C, level=102, width=4
 * registration.state_store[212]: store=0x403A3D, end=0x403A44, level=103, width=4
 * registration.state_store[213]: store=0x403A5C, end=0x403A63, level=102, width=4
 * registration.state_store[214]: store=0x403A69, end=0x403A70, level=-2, width=4
 * registration.state_store[215]: store=0x403AA1, end=0x403AA8, level=-2, width=4
 * registration.state_store[216]: store=0x403ADB, end=0x403AE2, level=104, width=4
 * registration.state_store[217]: store=0x403AE3, end=0x403AEA, level=105, width=4
 * registration.state_store[218]: store=0x403AF2, end=0x403AF9, level=104, width=4
 * registration.state_store[219]: store=0x403AFF, end=0x403B06, level=-2, width=4
 * registration.state_store[220]: store=0x403B0F, end=0x403B16, level=106, width=4
 * registration.state_store[221]: store=0x403B1C, end=0x403B23, level=104, width=4
 * registration.state_store[222]: store=0x403B53, end=0x403B5A, level=-2, width=4
 * registration.state_store[223]: store=0x403B8A, end=0x403B91, level=107, width=4
 * registration.state_store[224]: store=0x403B92, end=0x403B99, level=108, width=4
 * registration.state_store[225]: store=0x403BAB, end=0x403BB2, level=107, width=4
 * registration.state_store[226]: store=0x403BB8, end=0x403BBF, level=-2, width=4
 * registration.state_store[227]: store=0x403BC5, end=0x403BCC, level=109, width=4
 * registration.state_store[228]: store=0x403BD2, end=0x403BD9, level=107, width=4
 * registration.state_store[229]: store=0x403C10, end=0x403C17, level=-2, width=4
 * registration.state_store[230]: store=0x403C74, end=0x403C7B, level=28, width=4
 * registration.state_store[231]: store=0x403C83, end=0x403C8A, level=-2, width=4
 * registration.state_store[232]: store=0x403CB6, end=0x403CBD, level=30, width=4
 * registration.state_store[233]: store=0x403CBE, end=0x403CC5, level=31, width=4
 * registration.state_store[234]: store=0x403CDA, end=0x403CE1, level=30, width=4
 * registration.state_store[235]: store=0x403D07, end=0x403D0E, level=36, width=4
 * registration.state_store[236]: store=0x403D0F, end=0x403D16, level=37, width=4
 * registration.state_store[237]: store=0x403D17, end=0x403D1E, level=38, width=4
 * registration.state_store[238]: store=0x403D2F, end=0x403D36, level=39, width=4
 * registration.state_store[239]: store=0x403D37, end=0x403D3E, level=40, width=4
 * registration.state_store[240]: store=0x403D3F, end=0x403D46, level=41, width=4
 * registration.state_store[241]: store=0x403D47, end=0x403D4E, level=42, width=4
 * registration.state_store[242]: store=0x403D5F, end=0x403D66, level=40, width=4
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
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[16];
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
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
    int64_t t193;
    int64_t t193_2;
    int32_t t221;
    int32_t t57_110;
    uint32_t t57_20;
    uint32_t t57_203;
    uint32_t t57_204;
    uint32_t t57_207;
    uint32_t t57_214;
    uint32_t t57_215;
    uint32_t t57_218;
    uint32_t t57_24;
    int32_t t57_252;
    int32_t t57_256;
    int32_t t57_259;
    int32_t t57_266;
    int32_t t57_269;
    int32_t t57_274;
    int32_t t57_28;
    int32_t t57_280;
    uint32_t t57_290;
    uint32_t t57_292;
    uint32_t t57_294;
    uint32_t t57_296;
    uint32_t t57_298;
    uint32_t t57_30;
    uint32_t t57_304;
    uint32_t t57_31;
    uint32_t t57_310;
    uint32_t t57_315;
    int32_t t57_330;
    int32_t t57_331;
    int32_t t57_335;
    int32_t t57_338;
    int32_t t57_339;
    int32_t t57_35;
    uint32_t t57_351;
    int32_t t57_352;
    uint32_t t57_353;
    uint32_t t57_359;
    uint32_t t57_360;
    int32_t t57_362;
    uint32_t t57_365;
    uint32_t t57_366;
    uint32_t t57_372;
    uint32_t t57_373;
    int32_t t57_375;
    uint32_t t57_377;
    uint32_t t57_378;
    uint32_t t57_380;
    uint32_t t57_384;
    uint32_t t57_6;
    int32_t t57_80;
    int32_t t57_96;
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
    uint32_t v404;
    int8_t v405;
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
    int32_t v431;
    int8_t v432;
    uint32_t v438;
    uint32_t v442;
    int32_t v443;
    uint32_t v444;
    int8_t v445;
    uint32_t v452;
    int32_t v456;
    int32_t v457;
    uint32_t v458;
    uint32_t v459;
    int8_t v460;
    uint32_t v463;
    uint32_t v464;
    uint32_t v466;
    uint32_t v467;
    int32_t v468;
    uint32_t v47;
    uint32_t v472;
    int32_t v473;
    uint32_t v474;
    uint32_t v475;
    int8_t v476;
    uint32_t v478;
    int32_t v48;
    uint32_t v480;
    int32_t v481;
    uint32_t v486;
    int32_t v487;
    uint32_t v488;
    int8_t v489;
    uint32_t v492;
    uint32_t v493;
    int32_t v494;
    uint32_t v496;
    uint32_t v497;
    uint32_t v498;
    uint32_t v499;
    uint32_t v50;
    uint32_t v501;
    int32_t v502;
    uint32_t v506;
    int32_t v507;
    uint32_t v508;
    uint32_t v509;
    int8_t v510;
    uint32_t v514;
    uint32_t v516;
    int32_t v517;
    uint32_t v523;
    int32_t v529;
    uint32_t v538;
    int32_t v542;
    uint32_t v544;
    int32_t v546;
    int32_t v550;
    int32_t v553;
    int32_t v556;
    uint32_t v558;
    uint32_t v559;
    uint32_t v560;
    uint32_t v561;
    int32_t v563;
    int32_t v567;
    int32_t v571;
    int32_t v574;
    uint32_t v576;
    int32_t v578;
    int32_t v582;
    int32_t v586;
    int32_t v590;
    uint32_t v594;
    int32_t v596;
    int32_t v601;
    int32_t v604;
    uint32_t v608;
    uint32_t v609;
    int32_t v610;
    uint32_t v612;
    uint32_t v613;
    int32_t v615;
    int32_t v621;
    int32_t v627;
    uint32_t v629;
    int32_t v63;
    int32_t v630;
    uint32_t v632;
    int32_t v634;
    int32_t v638;
    int32_t v64;
    int32_t v643;
    int32_t v656;
    int32_t v665;
    uint32_t v686;
    int32_t v687;
    int32_t v688;
    int32_t v7;
    uint32_t v700;
    int32_t v701;
    int32_t v72;
    _BitInt(80) v720;
    _BitInt(80) v721;
    int32_t v722;
    int32_t v723;
    uint32_t v725;
    int32_t v726;
    int32_t v727;
    uint32_t v729;
    int32_t v73;
    uint32_t v745;
    int32_t v746;
    uint32_t v765;
    int32_t v766;
    int32_t v773;
    int32_t v774;
    int32_t v775;
    uint32_t v777;
    int32_t v784;
    int32_t v785;
    int32_t v786;
    uint32_t v788;
    uint32_t v798;
    int32_t v799;
    uint32_t v819;
    uint32_t v82;
    int32_t v820;
    int32_t v83;
    uint32_t v93;
    int32_t v94;

    stack_storage->var_m10 = 1;
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"Start of exception test\n";
    sub_403D80((int32_t)(uintptr_t)("Start of exception test\n"));
    stack_storage->var_m14 = 0;
    stack_storage->var_m18 = (uintptr_t)&stack_storage->var_m8;
    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"    test1...";
    sub_403D80((int32_t)(uintptr_t)("    test1..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m20 = 1;
        stack_storage->var_m8 = 1;
        __asm { fwait };
        stack_storage->var_m20 = 0;
    } __finally {
        /* finally handler @ 0x4015D9 */
        t57_6 = stack_storage->var_m8;
        if (stack_storage->var_m20 == 0) {
            stack_storage->var_m8 = t57_6 + 1;
        }
    }
    v7 = (int32_t)stack_storage->var_m8;
    if (v7 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v7;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test2...";
    sub_403D80((int32_t)(uintptr_t)("    test2..."));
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
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v11;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test3...";
    sub_403D80((int32_t)(uintptr_t)("    test3..."));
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
        v26 = stack_storage->var_m8 - 1;
        stack_storage->var_m8 = v26;
        v27 = v26;
        goto L_4016A8;
    }
    v27 = (int32_t)stack_storage->var_m8;
L_4016A8:
    ;
    if (v27 != 0xFFFFFFFF) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v27;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test4...";
    sub_403D80((int32_t)(uintptr_t)("    test4..."));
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
        v40 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v40;
        v41 = v40;
        goto L_401720;
    }
    v41 = (int32_t)stack_storage->var_m8;
L_401720:
    ;
    if (v41 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v41;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test5...";
    sub_403D80((int32_t)(uintptr_t)("    test5..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        t57_20 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
        v47 = t57_20 + 1;
        stack_storage->var_m8 = v47;
        __asm { fwait };
        v48 = v47;
    } __except ((int32_t)stack_storage->var_m8) {
        v50 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v50;
        v48 = v50;
    }
    if (v48 != 2) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v48;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test6...";
    sub_403D80((int32_t)(uintptr_t)("    test6..."));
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
            /* finally handler @ 0x401802 */
            t57_24 = stack_storage->var_m8;
            if (stack_storage->var_m24) {
                stack_storage->var_m8 = t57_24 + 1;
            }
        }
        v63 = (int32_t)stack_storage->var_m8;
        __asm { fwait };
        v64 = v63;
    } __except ((int32_t)stack_storage->var_m8) {
        t57_28 = (int32_t)stack_storage->var_m8;
        if (t57_28 != 2) {
            v64 = t57_28;
        } else {
            stack_storage->var_m8 = 3;
            v64 = 3;
        }
    }
    if (v64 != 3) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v64;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test7...";
    sub_403D80((int32_t)(uintptr_t)("    test7..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m28 = 1;
            stack_storage->var_m8 = 1;
            t57_30 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
            stack_storage->var_m8 = t57_30 + 1;
            __asm { fwait };
            stack_storage->var_m28 = 0;
        } __finally {
            /* finally handler @ 0x4018A2 */
            t57_31 = stack_storage->var_m8;
            if (stack_storage->var_m28) {
                stack_storage->var_m8 = t57_31 + 1;
            }
        }
        v72 = (int32_t)stack_storage->var_m8;
        __asm { fwait };
        v73 = v72;
    } __except ((int32_t)stack_storage->var_m8) {
        t57_35 = (int32_t)stack_storage->var_m8;
        if (t57_35 != 2) {
            v73 = t57_35;
        } else {
            stack_storage->var_m8 = 3;
            v73 = 3;
        }
    }
    if (v73 != 3) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v73;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test8...";
    sub_403D80((int32_t)(uintptr_t)("    test8..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0xC0000005;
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
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v83;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test9...";
    sub_403D80((int32_t)(uintptr_t)("    test9..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
        *(uint32_t *)&stack_storage->var_mF0 = 0;
        stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_m8;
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
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v94;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test10...";
    sub_403D80((int32_t)(uintptr_t)("    test10..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)&stack_storage->var_m8;
        *(uint32_t *)&stack_storage->var_mF0 = 0xC0000005;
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
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v104;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test11...";
    sub_403D80((int32_t)(uintptr_t)("    test11..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)&stack_storage->var_m8;
        *(uint32_t *)&stack_storage->var_mF0 = 0;
        stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_m8;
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
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v115;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test12...";
    sub_403D80((int32_t)(uintptr_t)("    test12..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0xC0000005;
        sub_401440(0xC0000005);
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
            sub_401440(0);
            __asm { fwait };
        } __except (GetExceptionCode() == 0) {
            t57_80 = (int32_t)stack_storage->var_m8;
            if (t57_80 != 1) {
                *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = t57_80;
                *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
            } else {
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded...";
                sub_403D80((int32_t)(uintptr_t)("succeeded..."));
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
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v129;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test13...";
    sub_403D80((int32_t)(uintptr_t)("    test13..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
        *(uint32_t *)&stack_storage->var_mF0 = 0;
        stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_m8;
        sub_401460((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8), (void*)(uintptr_t)(0), 0);
        __asm { fwait };
    } __except (GetExceptionCode() == 0xC0000005) {
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
            sub_401440(0);
            __asm { fwait };
        } __except (GetExceptionCode() == 0) {
            t57_96 = (int32_t)stack_storage->var_m8;
            if (t57_96 != 1) {
                *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = t57_96;
                *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
            } else {
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded...";
                sub_403D80((int32_t)(uintptr_t)("succeeded..."));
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
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v145;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test14...";
    sub_403D80((int32_t)(uintptr_t)("    test14..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0xC0000005;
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
            *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v155;
            *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
            sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
            break;
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
        break;
L_401D5B:
        ;
        v155 = (int32_t)stack_storage->var_m8;
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test15...";
    sub_403D80((int32_t)(uintptr_t)("    test15..."));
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
    t57_110 = (int32_t)stack_storage->var_m8;
    if (t57_110 != 3) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = t57_110;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test16...";
    sub_403D80((int32_t)(uintptr_t)("    test16..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            __asm { fwait };
            __try {
                stack_storage->var_m8 = 1;
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0xC0000095;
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
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v173;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test17...";
    sub_403D80((int32_t)(uintptr_t)("    test17..."));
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
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v179;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test18...";
    sub_403D80((int32_t)(uintptr_t)("    test18..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)&stack_storage->var_m8;
        *(uint32_t *)&stack_storage->var_mF0 = 0xC0000005;
        sub_401270(0xC0000005, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401F8E */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v188 = (int32_t)stack_storage->var_m8;
    if (v188 != 4) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v188;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test19...";
    sub_403D80((int32_t)(uintptr_t)("    test19..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m8 = 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)&stack_storage->var_m8;
        sub_4014A0((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401FF5 */
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
    }
    v196 = (int32_t)stack_storage->var_m8;
    if (v196 != 5) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v196;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test20...";
    sub_403D80((int32_t)(uintptr_t)("    test20..."));
    stack_storage->var_m8 = 0;
    *(uint32_t *)&stack_storage->var_mF0 = (uint32_t)(uintptr_t)&g_409000_bytes.b[0];
    stack_storage->var_mF4 = 0xFFFFFFFE;
    if (__neverd_eh4_setjmp((int32_t *)&stack_storage->var_mD8, 3, sub_406668, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[0])) {
        v207 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v207;
        if (v207 != 2) {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v207;
            *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
            sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
            sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
        }
    } else {
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
        *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mD8;
        __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mD8, 1);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test21...";
    sub_403D80((int32_t)(uintptr_t)("    test21..."));
    stack_storage->var_m8 = 0;
    *(uint32_t *)&stack_storage->var_mF0 = (uint32_t)(uintptr_t)&g_409000_bytes.b[0];
    stack_storage->var_mF4 = 0xFFFFFFFE;
    if (__neverd_eh4_setjmp((int32_t *)&stack_storage->var_mD8, 3, sub_406668, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[0])) {
        v218 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v218;
        if (v218 != 3) {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v218;
            *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
            sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
            sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
        }
    } else {
        __asm { fwait };
        __try {
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x403C91 */
            stack_storage->var_m8 = stack_storage->var_m8 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
            *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mD8;
            __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mD8, 1);
        }
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test22...";
    sub_403D80((int32_t)(uintptr_t)("    test22..."));
    stack_storage->var_m8 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uint32_t)(uintptr_t)&g_409000_bytes.b[0];
        *(uint32_t *)&stack_storage->var_mF0 = 0x1D;
        stack_storage->var_mF4 = (uint32_t)(uintptr_t)sub_406668;
        stack_storage->var_mF8 = 3;
        stack_storage->var_mFC = (uintptr_t)&stack_storage->var_mD8;
        __neverd_eh4_setjmp((int32_t *)&stack_storage->var_mD8, 3, sub_406668, 0x1D, (uint32_t)(uintptr_t)&g_409000_bytes.b[0]);
        stack_storage->var_m8 = stack_storage->var_m8 + 1;
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x40212E */
        v230 = stack_storage->var_m8 + 1;
        stack_storage->var_m8 = v230;
        if (v230 == 2) {
            stack_storage->var_m8 = 3;
            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
            *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mD8;
            __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mD8, 1);
        }
    }
    v232 = (int32_t)stack_storage->var_m8;
    if (v232 != 5) {
        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v232;
        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test23...";
    sub_403D80((int32_t)(uintptr_t)("    test23..."));
    stack_storage->var_m8 = 0;
    *(uint32_t *)&stack_storage->var_mF0 = (uint32_t)(uintptr_t)&g_409000_bytes.b[0];
    stack_storage->var_mF4 = 0xFFFFFFFE;
    if (__neverd_eh4_setjmp((int32_t *)&stack_storage->var_mD8, 3, sub_406668, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[0])) {
        while (1) {
            v253 = stack_storage->var_m8 + 1;
            stack_storage->var_m8 = v253;
            v252 = v253;
            while (1) {
                if (v252 != 3) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v252;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test24...";
                sub_403D80((int32_t)(uintptr_t)("    test24..."));
                stack_storage->var_m8 = 0;
                *(uint32_t *)&stack_storage->var_mF0 = (uint32_t)(uintptr_t)&g_409000_bytes.b[0];
                stack_storage->var_mF4 = 0xFFFFFFFE;
                v265 = __neverd_eh4_setjmp((int32_t *)&stack_storage->var_mD8, 3, sub_406668, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[0]);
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
                                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v265;
                                    *(int32_t *)&stack_storage->var_mF0 = v265;
                                    stack_storage->var_mF4 = v265;
                                    stack_storage->var_mF8 = 0xC0000095;
                                    RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                                    __asm { fwait };
                                } __finally {
                                    /* finally handler @ 0x40224E */
                                    stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                }
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x403CF4 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
                                *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mD8;
                                __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mD8, 1);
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
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v277;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test25...";
                sub_403D80((int32_t)(uintptr_t)("    test25..."));
                stack_storage->var_m8 = 0;
                *(uint32_t *)&stack_storage->var_mF0 = (uint32_t)(uintptr_t)&g_409000_bytes.b[0];
                stack_storage->var_mF4 = 0xFFFFFFFE;
                if (__neverd_eh4_setjmp((int32_t *)&stack_storage->var_mD8, 3, sub_406668, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[0])) {
                    v291 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v291;
                    v292 = v291;
L_40232C:
                    ;
                    if (v292 != 7) {
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v292;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                        goto L_40234E;
                    }
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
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
                            *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)&stack_storage->var_m8;
                            *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mD8;
                            sub_4011D0((uintptr_t)&stack_storage->var_mD8, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
                            v298 = (uintptr_t)&stack_storage->var_mF0;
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
                                        sub_4011D0((uintptr_t)&stack_storage->var_mD8, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m8));
                                        __asm { fwait };
                                    } __finally {
                                        /* finally handler @ 0x402385 */
                                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                    }
                                } __finally {
                                    /* finally handler @ 0x403D6D */
                                    stack_storage->var_m8 = stack_storage->var_m8 + 1;
                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
                                    *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mD8;
                                    __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mD8, 1);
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
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test26...";
                    sub_403D80((int32_t)(uintptr_t)("    test26..."));
                    stack_storage->var_m8 = 0;
                    *(uint32_t *)&stack_storage->var_mF0 = (uint32_t)(uintptr_t)&g_409000_bytes.b[0];
                    stack_storage->var_mF4 = 0xFFFFFFFE;
                    if (!__neverd_eh4_setjmp((int32_t *)&stack_storage->var_mD8, 3, sub_406668, 0xFFFFFFFE, (uint32_t)(uintptr_t)&g_409000_bytes.b[0])) {
                        v298 = (uintptr_t)&stack_storage->var_mE8;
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
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v313;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test27...";
                sub_403D80((int32_t)(uintptr_t)("    test27..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)&stack_storage->var_m8;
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
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v331;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test28...";
                sub_403D80((int32_t)(uintptr_t)("    test28..."));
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
                    v341 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v341;
                    v342 = v341;
                    goto L_4024F3;
                }
                v342 = (int32_t)stack_storage->var_m8;
L_4024F3:
                ;
                if (v342 != 2) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v342;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test29...";
                sub_403D80((int32_t)(uintptr_t)("    test29..."));
                *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"skipped\n";
                sub_403D80((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mF4 = (uintptr_t)"    test30...";
                sub_403D80((int32_t)(uintptr_t)("    test30..."));
                stack_storage->var_m8 = 0;
                v350 = 0;
                v351 = 0;
                v352 = 0;
                v353 = 0;
                while (1) {
                    stack_storage->var_mC = v351;
                    if (v352 >= 10) {
                        if (v350 != 0xF) {
                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v350;
                            *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                            sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                        } else {
                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                            sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                        }
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test31...";
                        sub_403D80((int32_t)(uintptr_t)("    test31..."));
                        stack_storage->var_m8 = 0;
                        v367 = 0;
                        v368 = 0;
                        v369 = 0;
                        v370 = 0;
                        while (1) {
                            stack_storage->var_mC = v369;
                            if (v368 >= 10) {
                                if (v367 != 0x28) {
                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v367;
                                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                                } else {
                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                                }
                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test32...";
                                sub_403D80((int32_t)(uintptr_t)("    test32..."));
                                stack_storage->var_m8 = 0;
                                v380 = 0;
                                v381 = 0;
                                v382 = 0;
                                v383 = 0;
                                while (1) {
                                    stack_storage->var_mC = v381;
                                    if (v382 >= 10) {
                                        if (v380 != 0x1E) {
                                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v380;
                                            *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                            sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                                        } else {
                                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                            sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                                        }
                                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test33...";
                                        sub_403D80((int32_t)(uintptr_t)("    test33..."));
                                        stack_storage->var_m8 = 0;
                                        v402 = 0;
                                        v403 = 0;
                                        v404 = 0;
                                        v405 = 0;
                                        while (1) {
                                            stack_storage->var_mC = v404;
                                            if (v403 >= 10) {
                                                if (v402 != 0x69) {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v402;
                                                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test34...";
                                                sub_403D80((int32_t)(uintptr_t)("    test34..."));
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
                                                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40280C;
                                                        #endif
                                                        __try {
                                                            if ((uint8_t)(v420 & 1) == 0) {
                                                                stack_storage->var_m8 = v417 + 1;
                                                            }
                                                            __asm { fwait };
                                                        } __finally {
                                                            /* finally handler @ 0x402800 */
                                                            t57_203 = stack_storage->var_m8;
                                                            t57_204 = stack_storage->var_mC;
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            __neverd_seh_restore(__neverd_seh_state, 1);
                                                            #else
                                                            goto L_40280C;
                                                            #endif
                                                        }
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        }
                                                        #endif
L_40280C:
                                                        ;
                                                        v425 = t57_204 + 1;
                                                        v417 = t57_203 + 2;
                                                        v418 = v425;
                                                        v419 = v425;
                                                        v420 = v425;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v417 != 0x19) {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v417;
                                                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test35...";
                                                sub_403D80((int32_t)(uintptr_t)("    test35..."));
                                                stack_storage->var_m8 = 0;
                                                v429 = 0;
                                                v430 = 0;
                                                v431 = 0;
                                                v432 = 0;
                                                while (1) {
                                                    stack_storage->var_mC = v431;
                                                    if (v430 < 10) {
                                                        __asm { fwait };
                                                        __try {
                                                            __asm { fwait };
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            {
                                                                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                                                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                                                int __neverd_seh_state[16];
                                                                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40288A;
                                                            #endif
                                                            __try {
                                                                if ((uint8_t)(v432 & 1) == 0) {
                                                                    stack_storage->var_m8 = v429 + 1;
                                                                }
                                                                __asm { fwait };
                                                            } __finally {
                                                                /* finally handler @ 0x402879 */
                                                                t57_207 = stack_storage->var_mC;
                                                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                                                #if defined(__clang__) && defined(_MSC_VER)
                                                                __neverd_seh_restore(__neverd_seh_state, 1);
                                                                #else
                                                                goto L_40288A;
                                                                #endif
                                                            }
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            }
                                                            #endif
L_40288A:
                                                            __asm { fwait };
                                                            goto L_40289C;
                                                        } __finally {
                                                            /* finally handler @ 0x4028A1 */
                                                            stack_storage->var_m8 = stack_storage->var_m8 + 5;
                                                        }
L_40289C:
                                                        ;
                                                        v438 = t57_207 + 1;
                                                        v429 = (int32_t)stack_storage->var_m8;
                                                        v430 = v438;
                                                        v431 = v438;
                                                        v432 = v438;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v429 != 0x4B) {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v429;
                                                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test36...";
                                                sub_403D80((int32_t)(uintptr_t)("    test36..."));
                                                v442 = 0;
                                                v443 = 0;
                                                v444 = 0;
                                                v445 = 0;
                                                while (1) {
                                                    stack_storage->var_mC = v443;
                                                    stack_storage->var_m8 = v442;
                                                    if (v444 < 10) {
                                                        __asm { fwait };
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        {
                                                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                                            int __neverd_seh_state[16];
                                                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40294D;
                                                        #endif
                                                        __try {
                                                            __asm { fwait };
                                                            __try {
                                                                if ((uint8_t)(v445 & 1) == 0) {
                                                                    stack_storage->var_m8 = v442 + 1;
                                                                }
                                                                __asm { fwait };
                                                            } __finally {
                                                                /* finally handler @ 0x402934 */
                                                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                                            }
                                                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                                                            __asm { fwait };
                                                        } __finally {
                                                            /* finally handler @ 0x402941 */
                                                            t57_214 = stack_storage->var_m8;
                                                            t57_215 = stack_storage->var_mC;
                                                            #if defined(__clang__) && defined(_MSC_VER)
                                                            __neverd_seh_restore(__neverd_seh_state, 1);
                                                            #else
                                                            goto L_40294D;
                                                            #endif
                                                        }
                                                        #if defined(__clang__) && defined(_MSC_VER)
                                                        }
                                                        #endif
L_40294D:
                                                        v452 = t57_215 + 1;
                                                        v442 = t57_214 + 5;
                                                        v443 = v452;
                                                        v444 = v452;
                                                        v445 = v452;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                if (v442 != 0x73) {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v442;
                                                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                                                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                                                } else {
                                                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                                                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                                                }
                                                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test37...";
                                                sub_403D80((int32_t)(uintptr_t)("    test37..."));
                                                v456 = 0;
                                                v457 = 0;
                                                v458 = 0;
                                                v459 = 0;
                                                v460 = 0;
                                                while (1) {
                                                    stack_storage->var_mC = v457;
                                                    stack_storage->var_m8 = v456;
                                                    if (v459 < 10) {
                                                        __asm { fwait };
                                                        __try {
                                                            if (v460 & 1) {
                                                                __asm { fwait };
                                                                goto L_4029A9;
                                                            }
                                                            t57_218 = v458 + 1;
                                                            stack_storage->var_m8 = t57_218;
                                                            __asm { fwait };
                                                            v463 = t57_218;
                                                            v464 = v457;
                                                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                                                            v463 = stack_storage->var_m8 + 0x28;
                                                            v464 = (int32_t)stack_storage->var_mC;
                                                        }
                                                        v466 = v463 + 2;
                                                        v467 = v464 + 1;
                                                        v456 = v466;
                                                        v457 = v467;
                                                        v458 = v466;
                                                        v459 = v467;
                                                        v460 = v467;
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                v468 = v456;
                                                goto L_4029AC;
                                            }
                                            __asm { fwait };
                                            __try {
                                                __asm { fwait };
                                                __try {
                                                    if ((uint8_t)(v405 & 1) == 0) {
                                                        __asm { fwait };
                                                        goto L_402752;
                                                    }
                                                    stack_storage->var_m8 = v402 + 1;
                                                    __asm { fwait };
                                                } __finally {
                                                    /* finally handler @ 0x402786 */
                                                    stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                                }
                                                stack_storage->var_m8 = stack_storage->var_m8 + 3;
                                                __asm { fwait };
                                            } __finally {
                                                /* finally handler @ 0x402793 */
                                                stack_storage->var_m8 = stack_storage->var_m8 + 4;
                                            }
                                            v411 = stack_storage->var_m8 + 5;
                                            stack_storage->var_m8 = v411;
                                            v412 = v411;
L_402781:
                                            v413 = v404 + 1;
                                            v402 = v412;
                                            v403 = v413;
                                            v404 = v413;
                                            v405 = v413;
                                        }
                                    }
                                    __asm { fwait };
                                    __try {
                                        __asm { fwait };
                                        __try {
                                            if ((uint8_t)(v383 & 1) == 0) {
                                                __asm { fwait };
                                                goto L_402683;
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
L_4026E1:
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
                                    goto L_4025F4;
                                }
                                stack_storage->var_m8 = v367 + 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x402615 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                            v374 = stack_storage->var_m8 + 3;
                            stack_storage->var_m8 = v374;
                            v375 = v374;
L_402610:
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
                            goto L_40255C;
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
L_40258E:
                    ;
                    v363 = v362 + 1;
                    v350 = v361;
                    v351 = v363;
                    v352 = v363;
                    v353 = v363;
                }
L_40255C:
                ;
                v361 = (int32_t)stack_storage->var_m8;
                v362 = v351;
                goto L_40258E;
L_4025F4:
                ;
                v375 = (int32_t)stack_storage->var_m8;
                goto L_402610;
L_402683:
                ;
                v396 = (int32_t)stack_storage->var_m8;
                v397 = v381;
                goto L_4026E1;
L_402752:
                ;
                v412 = (int32_t)stack_storage->var_m8;
                goto L_402781;
L_4029A9:
                ;
                v468 = (int32_t)stack_storage->var_m8;
L_4029AC:
                ;
                if (v468 != 3) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v468;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test38...";
                sub_403D80((int32_t)(uintptr_t)("    test38..."));
                v472 = 0;
                v473 = 0;
                v474 = 0;
                v475 = 0;
                v476 = 0;
                while (1) {
                    stack_storage->var_mC = v473;
                    stack_storage->var_m8 = v472;
                    if (v475 < 10) {
                        __asm { fwait };
                        __try {
                            if (v476 & 1) {
                                __asm { fwait };
                                goto L_402A42;
                            }
                            stack_storage->var_m8 = v474 + 1;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x402A77 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 2;
                        }
                        v478 = stack_storage->var_m8;
                        v480 = stack_storage->var_mC + 1;
                        v472 = v478 + 3;
                        v473 = v480;
                        v474 = v478 + 3;
                        v475 = v480;
                        v476 = v480;
                        continue;
                    }
                    v481 = v472;
                    goto L_402A45;
                }
L_402A42:
                ;
                v481 = (int32_t)stack_storage->var_m8;
L_402A45:
                ;
                if (v481 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v481;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test39...";
                sub_403D80((int32_t)(uintptr_t)("    test39..."));
                v486 = 0;
                v487 = 0;
                v488 = 0;
                v489 = 0;
                while (1) {
                    stack_storage->var_mC = v487;
                    stack_storage->var_m8 = v486;
                    if (v488 < 10) {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                if (v489 & 1) {
                                    __asm { fwait };
                                    goto L_402ACC;
                                }
                                v492 = v486 + 1;
                                stack_storage->var_m8 = v492;
                                __asm { fwait };
                                v493 = v492;
                                v494 = v487;
                            } __except (EXCEPTION_EXECUTE_HANDLER) {
                                v496 = stack_storage->var_m8 + 10;
                                stack_storage->var_m8 = v496;
                                v493 = v496;
                                v494 = (int32_t)stack_storage->var_mC;
                            }
                            v497 = v493 + 2;
                            stack_storage->var_m8 = v497;
                            __asm { fwait };
                            v498 = v497;
                            v499 = v494;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            v498 = stack_storage->var_m8 + 0x14;
                            v499 = (int32_t)stack_storage->var_mC;
                        }
                        v501 = v499 + 1;
                        v486 = v498 + 3;
                        v487 = v501;
                        v488 = v501;
                        v489 = v501;
                        continue;
                    }
                    v502 = v486;
                    goto L_402ACF;
                }
L_402ACC:
                ;
                v502 = (int32_t)stack_storage->var_m8;
L_402ACF:
                ;
                if (v502 != 6) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v502;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test40...";
                sub_403D80((int32_t)(uintptr_t)("    test40..."));
                v506 = 0;
                v507 = 0;
                v508 = 0;
                v509 = 0;
                v510 = 0;
                while (1) {
                    stack_storage->var_mC = v507;
                    stack_storage->var_m8 = v506;
                    if (v509 < 10) {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                if (v510 & 1) {
                                    __asm { fwait };
                                    goto L_402B98;
                                }
                                stack_storage->var_m8 = v508 + 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x402BE0 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x402BED */
                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                        }
                        v514 = stack_storage->var_m8;
                        v516 = stack_storage->var_mC + 1;
                        v506 = v514 + 5;
                        v507 = v516;
                        v508 = v514 + 5;
                        v509 = v516;
                        v510 = v516;
                        continue;
                    }
                    v517 = v506;
                    goto L_402B9B;
                }
L_402B98:
                ;
                v517 = (int32_t)stack_storage->var_m8;
L_402B9B:
                ;
                if (v517 != 0x15) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v517;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test41...";
                sub_403D80((int32_t)(uintptr_t)("    test41..."));
                stack_storage->var_m8 = 0;
                stack_storage->var_mC = 0;
                __asm { fwait };
                #if defined(__clang__) && defined(_MSC_VER)
                {
                    extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                    extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                    int __neverd_seh_state[16];
                    if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402C3C;
                #endif
                __try {
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402C33 */
                    v523 = stack_storage->var_m8 + 2;
                    stack_storage->var_m8 = v523;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_402C3C;
                    #endif
                }
                #if defined(__clang__) && defined(_MSC_VER)
                }
                #endif
L_402C3C:
                ;
                if (v523 != 2) {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v523;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test42...";
                sub_403D80((int32_t)(uintptr_t)("    test42..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    #if defined(__clang__) && defined(_MSC_VER)
                    {
                        extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                        extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                        int __neverd_seh_state[16];
                        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402CB4;
                    #endif
                    __try {
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x402CA6 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 2;
                        #if defined(__clang__) && defined(_MSC_VER)
                        __neverd_seh_restore(__neverd_seh_state, 1);
                        #else
                        goto L_402CB4;
                        #endif
                    }
                    #if defined(__clang__) && defined(_MSC_VER)
                    }
                    #endif
L_402CB4:
                    __asm { fwait };
                    goto L_402CC6;
                } __finally {
                    /* finally handler @ 0x402CDE */
                    stack_storage->var_m8 = stack_storage->var_m8 + 5;
                }
L_402CC6:
                ;
                v529 = (int32_t)stack_storage->var_m8;
                if (v529 != 7) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v529;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test43...";
                sub_403D80((int32_t)(uintptr_t)("    test43..."));
                stack_storage->var_m8 = 0;
                stack_storage->var_mC = 0;
                __asm { fwait };
                #if defined(__clang__) && defined(_MSC_VER)
                {
                    extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                    extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                    int __neverd_seh_state[16];
                    if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402D60;
                #endif
                __try {
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x402D4D */
                        stack_storage->var_m8 = stack_storage->var_m8 + 2;
                    }
                    stack_storage->var_m8 = stack_storage->var_m8 + 4;
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402D57 */
                    v538 = stack_storage->var_m8 + 5;
                    stack_storage->var_m8 = v538;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_402D60;
                    #endif
                }
                #if defined(__clang__) && defined(_MSC_VER)
                }
                #endif
L_402D60:
                ;
                if (v538 != 0xB) {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v538;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test44...";
                sub_403D80((int32_t)(uintptr_t)("    test44..."));
                stack_storage->var_m8 = 0;
                stack_storage->var_mC = 1;
                t57_252 = stack_storage->var_m10;
                if (t57_252) {
                    if (t57_252 != 1) {
                        v542 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            v544 = stack_storage->var_m8 + 0x2A;
                            stack_storage->var_m8 = v544;
                            v542 = v544;
                            goto L_402DD8;
                        }
                        v542 = (int32_t)stack_storage->var_m8;
                    }
L_402DD8:
                    ;
                    if (v542 == 0) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v546 = v542;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v546;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v546 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v546;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test45...";
                sub_403D80((int32_t)(uintptr_t)("    test45..."));
                stack_storage->var_m8 = 0;
                t57_256 = stack_storage->var_m10;
                if (t57_256) {
                    if (t57_256 != 1) {
                        v550 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            goto L_402E3B;
                        } __finally {
                            /* finally handler @ 0x402E40 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 2;
                        }
L_402E3B:
                        ;
                        v550 = (int32_t)stack_storage->var_m8;
                    }
                    if (v550 == 2) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v553 = v550;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v553;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v553 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v553;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test46...";
                sub_403D80((int32_t)(uintptr_t)("    test46..."));
                stack_storage->var_m8 = 0;
                t57_259 = stack_storage->var_m10;
                if (t57_259) {
                    if (t57_259 != 1) {
                        v556 = 0;
                        goto L_402EF3;
                    }
                    __asm { fwait };
                    __try {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            v558 = stack_storage->var_m8 + 10;
                            stack_storage->var_m8 = v558;
                            v559 = v558 + 2;
                            stack_storage->var_m8 = v559;
                            __asm { fwait };
                            v560 = v559;
                            goto L_402EE6;
                        }
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v560 = stack_storage->var_m8 + 0x14;
                        v561 = v560 + 3;
                        stack_storage->var_m8 = v561;
                        v556 = v561;
                        goto L_402EF3;
                    }
                    v556 = (int32_t)stack_storage->var_m8;
                    goto L_402EF3;
                } else {
                    stack_storage->var_m8 = 100;
                    v563 = 100;
                    goto L_402F0E;
                }
L_402EE6:
                ;
                v561 = v560 + 3;
                stack_storage->var_m8 = v561;
                v556 = v561;
L_402EF3:
                ;
                if (v556 == 0) {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                } else {
                    v563 = v556;
L_402F0E:
                    ;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v563;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test47...";
                sub_403D80((int32_t)(uintptr_t)("    test47..."));
                stack_storage->var_m8 = 0;
                t57_266 = stack_storage->var_m10;
                if (t57_266) {
                    if (t57_266 != 1) {
                        v567 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            __try {
                                __asm { fwait };
                                goto L_402F5E;
                            } __finally {
                                /* finally handler @ 0x402F63 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                        } __finally {
                            /* finally handler @ 0x402F9A */
                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                        }
L_402F5E:
                        ;
                        v567 = (int32_t)stack_storage->var_m8;
                    }
                    if (v567 == 6) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v571 = v567;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v571;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v571 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v571;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test48...";
                sub_403D80((int32_t)(uintptr_t)("    test48..."));
                stack_storage->var_m8 = 0;
                t57_269 = stack_storage->var_m10;
                if (t57_269) {
                    if (t57_269 != 1) {
                        v574 = 0;
                    } else {
                        __asm { fwait };
                        #if defined(__clang__) && defined(_MSC_VER)
                        {
                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                            int __neverd_seh_state[16];
                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403003;
                        #endif
                        __try {
                            stack_storage->var_m8 = 1;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x402FF7 */
                            v576 = stack_storage->var_m8 + 2;
                            stack_storage->var_m8 = v576;
                            v574 = v576;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_403003;
                            #endif
                        }
                        #if defined(__clang__) && defined(_MSC_VER)
                        }
                        #endif
                    }
L_403003:
                    ;
                    if (v574 == 3) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v578 = v574;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v578;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v578 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v578;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test49...";
                sub_403D80((int32_t)(uintptr_t)("    test49..."));
                stack_storage->var_m8 = 0;
                t57_274 = stack_storage->var_m10;
                if (t57_274) {
                    if (t57_274 != 1) {
                        v582 = 0;
                    } else {
                        __asm { fwait };
                        __try {
                            __asm { fwait };
                            #if defined(__clang__) && defined(_MSC_VER)
                            {
                                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                                int __neverd_seh_state[16];
                                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403080;
                            #endif
                            __try {
                                stack_storage->var_m8 = 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x403072 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                                #if defined(__clang__) && defined(_MSC_VER)
                                __neverd_seh_restore(__neverd_seh_state, 1);
                                #else
                                goto L_403080;
                                #endif
                            }
                            #if defined(__clang__) && defined(_MSC_VER)
                            }
                            #endif
L_403080:
                            __asm { fwait };
                            goto L_403092;
                        } __finally {
                            /* finally handler @ 0x403097 */
                            stack_storage->var_m8 = stack_storage->var_m8 + 5;
                        }
L_403092:
                        ;
                        v582 = (int32_t)stack_storage->var_m8;
                    }
                    if (v582 == 8) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v586 = v582;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v586;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v586 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v586;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test50...";
                sub_403D80((int32_t)(uintptr_t)("    test50..."));
                stack_storage->var_m8 = 0;
                t57_280 = stack_storage->var_m10;
                if (t57_280) {
                    if (t57_280 != 1) {
                        v590 = 0;
                    } else {
                        __asm { fwait };
                        #if defined(__clang__) && defined(_MSC_VER)
                        {
                            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                            int __neverd_seh_state[16];
                            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40313F;
                        #endif
                        __try {
                            __asm { fwait };
                            __try {
                                stack_storage->var_m8 = 1;
                                __asm { fwait };
                            } __finally {
                                /* finally handler @ 0x403129 */
                                stack_storage->var_m8 = stack_storage->var_m8 + 2;
                            }
                            stack_storage->var_m8 = stack_storage->var_m8 + 4;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403133 */
                            v594 = stack_storage->var_m8 + 5;
                            stack_storage->var_m8 = v594;
                            v590 = v594;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_40313F;
                            #endif
                        }
                        #if defined(__clang__) && defined(_MSC_VER)
                        }
                        #endif
                    }
L_40313F:
                    ;
                    if (v590 == 0xC) {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                    } else {
                        v596 = v590;
                        *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v596;
                        *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                    }
                } else {
                    stack_storage->var_m8 = 100;
                    v596 = 100;
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v596;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test51...";
                sub_403D80((int32_t)(uintptr_t)("    test51..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m2C = 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                    v601 = sub_401000(0);
                    stack_storage->var_m8 = (0 - (uint32_t)(v601 != 0) & 0x61) + 3;
                    __asm { fwait };
                    stack_storage->var_m2C = 0;
                } __finally {
                    /* finally handler @ 0x4031CC */
                    t57_290 = stack_storage->var_m8;
                    if (stack_storage->var_m2C == 0) {
                        stack_storage->var_m8 = t57_290 + 5;
                    }
                }
                v604 = (int32_t)stack_storage->var_m8;
                if (v604 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v604;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test52...";
                sub_403D80((int32_t)(uintptr_t)("    test52..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m30 = 1;
                    stack_storage->var_mC = 0;
                    v608 = 0;
                    v609 = 0;
                    while (1) {
                        if (v608 < 10) {
                            *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v608;
                            v610 = sub_401000(v608);
                            if (v610 == v608) {
                                stack_storage->var_m8 = v609 + 3;
                                __asm { fwait };
                                stack_storage->var_m30 = 0;
                                __leave;
                            }
                        } else {
                            __asm { fwait };
                            stack_storage->var_m30 = 0;
                            __leave;
                        }
                        v612 = v609 + 100;
                        stack_storage->var_m8 = v612;
                        v613 = v608 + 1;
                        stack_storage->var_mC = v613;
                        v608 = v613;
                        v609 = v612;
                    }
                } __finally {
                    /* finally handler @ 0x403264 */
                    t57_292 = stack_storage->var_m8;
                    if (stack_storage->var_m30 == 0) {
                        stack_storage->var_m8 = t57_292 + 5;
                    }
                }
                v615 = (int32_t)stack_storage->var_m8;
                if (v615 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v615;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test53...";
                sub_403D80((int32_t)(uintptr_t)("    test53..."));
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
                    /* finally handler @ 0x4032E3 */
                    t57_294 = stack_storage->var_m8;
                    if (stack_storage->var_m34 == 0) {
                        stack_storage->var_m8 = t57_294 + 5;
                    }
                }
                v621 = (int32_t)stack_storage->var_m8;
                if (v621 != 8) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v621;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test54...";
                sub_403D80((int32_t)(uintptr_t)("    test54..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m3C = 1;
                    __asm { fwait };
                    __try {
                        stack_storage->var_m38 = 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        v627 = sub_401000(0);
                        stack_storage->var_m8 = (0 - (uint32_t)(v627 != 0) & 0x61) + 3;
                        __asm { fwait };
                        stack_storage->var_m38 = 0;
                    } __finally {
                        /* finally handler @ 0x40336F */
                        t57_296 = stack_storage->var_m8;
                        if (stack_storage->var_m38 == 0) {
                            stack_storage->var_m8 = t57_296 + 5;
                        }
                    }
                    v629 = stack_storage->var_m8;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v629;
                    v630 = sub_401000(v629);
                    if (v630 == v629) {
                        v632 = v629 + 3;
                    } else {
                        v632 = v629 + 100;
                    }
                    stack_storage->var_m8 = v632;
                    __asm { fwait };
                    stack_storage->var_m3C = 0;
                } __finally {
                    /* finally handler @ 0x4033AE */
                    t57_298 = stack_storage->var_m8;
                    if (stack_storage->var_m3C == 0) {
                        stack_storage->var_m8 = t57_298 + 5;
                    }
                }
                v634 = (int32_t)stack_storage->var_m8;
                if (v634 != 0x10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v634;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test55...";
                sub_403D80((int32_t)(uintptr_t)("    test55..."));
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
                        if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403462;
                    #endif
                    __try {
                        stack_storage->var_m40 = 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        v638 = sub_401000(0);
                        stack_storage->var_m8 = (0 - (uint32_t)(v638 != 0) & 0x61) + 3;
                        __asm { fwait };
                        stack_storage->var_m40 = 0;
                    } __finally {
                        /* finally handler @ 0x403455 */
                        if (stack_storage->var_m40 == 0) {
                            stack_storage->var_m8 = stack_storage->var_m8 + 5;
                            #if defined(__clang__) && defined(_MSC_VER)
                            __neverd_seh_restore(__neverd_seh_state, 1);
                            #else
                            goto L_403462;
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
L_403462:
                        __asm { fwait };
                    }
                } __finally {
                    /* finally handler @ 0x40346D */
                    t57_304 = stack_storage->var_m8;
                    if (stack_storage->var_m44 == 0) {
                        stack_storage->var_m8 = t57_304 + 5;
                    }
                }
                v643 = (int32_t)stack_storage->var_m8;
                if (v643 != 0xD) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v643;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test56...";
                sub_403D80((int32_t)(uintptr_t)("    test56..."));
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
                        /* finally handler @ 0x403515 */
                        t57_310 = stack_storage->var_m8;
                        if (stack_storage->var_m48 == 0) {
                            stack_storage->var_m8 = t57_310 + 5;
                        }
                    }
                    v656 = (int32_t)stack_storage->var_m8;
                    goto L_403500;
                }
                v656 = (int32_t)stack_storage->var_m8;
L_403500:
                ;
                if (v656 != 9) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v656;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test57...";
                sub_403D80((int32_t)(uintptr_t)("    test57..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m4C = 0;
                } __finally {
                    /* finally handler @ 0x403585 */
                    if (stack_storage->var_m4C == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m50 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m50 = 0;
                        } __finally {
                            /* finally handler @ 0x4035B4 */
                            t57_315 = stack_storage->var_m8;
                            if (stack_storage->var_m50 == 0) {
                                stack_storage->var_m8 = t57_315 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v665 = (int32_t)stack_storage->var_m8;
                if (v665 != 9) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v665;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test58...";
                sub_403D80((int32_t)(uintptr_t)("    test58..."));
                *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"skipped\n";
                sub_403D80((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mF4 = (uintptr_t)"    test59...";
                sub_403D80((int32_t)(uintptr_t)("    test59..."));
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
                        v686 = stack_storage->var_m8 + 5;
                        stack_storage->var_m8 = v686;
                        v687 = v686;
                        goto L_403675;
                    }
                    v687 = (int32_t)stack_storage->var_m8;
L_403675:
                    ;
                    v688 = v687;
                    goto L_40367C;
                }
                v688 = (int32_t)stack_storage->var_m8;
L_40367C:
                ;
                if (v688 != 9) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v688;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test60...";
                sub_403D80((int32_t)(uintptr_t)("    test60..."));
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
                    v700 = stack_storage->var_m8 + 3;
                    stack_storage->var_m8 = v700;
                    v701 = v700;
                    goto L_40370F;
                }
                v701 = (int32_t)stack_storage->var_m8;
L_40370F:
                ;
                if (v701 != 3) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v701;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test61...";
                sub_403D80((int32_t)(uintptr_t)("    test61..."));
                *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"skipped\n";
                sub_403D80((int32_t)(uintptr_t)("skipped\n"));
                stack_storage->var_mF4 = (uintptr_t)"    test62...";
                sub_403D80((int32_t)(uintptr_t)("    test62..."));
                stack_storage->var_mF8 = 0;
                stack_storage->var_mFC = 0;
                stack_storage->var_m100 = (uintptr_t)&stack_storage->var_m1C;
                t57_330 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[184]);
                _controlfp_s((uint32_t *)&stack_storage->var_m1C, 0, 0);
                stack_storage->var_m104 = 0x8001F;
                t57_331 = stack_storage->var_m1C;
                stack_storage->var_m108 = t57_331 & 0xFFFFFFFB;
                stack_storage->var_m10C = (uintptr_t)&stack_storage->var_m1C;
                ((uint32_t (*)())(uintptr_t)(t57_330))((uintptr_t)&stack_storage->var_m1C, t57_331 & 0xFFFFFFFB, 0x8001F);
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    t193 = 0x7E444ECD0D33972B;
                    stack_storage->var_mF0 = t193;
                    v720 = __builtin_bit_cast(unsigned _BitInt(80), (long double)(sub_401010((int32_t)t193, (int32_t)((uint64_t)t193 >> 32))));
                    stack_storage->var_m98 = __builtin_bit_cast(uint64_t, (double)(neverd_x87_narrow64(__builtin_bit_cast(long double, (unsigned _BitInt(80))(v720)))));
                    __asm { fwait };
                    __try {
                        t193_2 = 0x3FF0000000000000;
                        stack_storage->var_mF0 = t193_2;
                        v721 = __builtin_bit_cast(unsigned _BitInt(80), (long double)(sub_401010((int32_t)t193_2, (int32_t)((uint64_t)t193_2 >> 32))));
                        stack_storage->var_m98 = __builtin_bit_cast(uint64_t, (double)(neverd_x87_narrow64(__builtin_bit_cast(long double, (unsigned _BitInt(80))(v721)))));
                        __asm { fwait };
                        v722 = 0;
                        v723 = t57_330;
                    } __except (EXCEPTION_EXECUTE_HANDLER) {
                        v725 = stack_storage->var_m8 + 3;
                        stack_storage->var_m8 = v725;
                        t57_335 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[184]);
                        v722 = v725;
                        v723 = t57_335;
                    }
                    __asm { fwait };
                    v726 = v722;
                    v727 = v723;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v729 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v729;
                    t57_338 = *(int32_t *)(uintptr_t)(&g_407000_bytes.b[184]);
                    v726 = v729;
                    v727 = t57_338;
                }
                if (v726 != 1) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v726;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0x8001F;
                t57_339 = stack_storage->var_m1C;
                *(int32_t *)&stack_storage->var_mF0 = t57_339;
                stack_storage->var_mF4 = (uintptr_t)&stack_storage->var_m1C;
                ((uint32_t (*)())(uintptr_t)(v727))((uintptr_t)&stack_storage->var_m1C, t57_339, 0x8001F);
                stack_storage->var_mF8 = (uintptr_t)"    test63...";
                sub_403D80((int32_t)(uintptr_t)("    test63..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403885 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v745 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v745;
                    v746 = v745;
                    goto L_4038B9;
                }
                v746 = (int32_t)stack_storage->var_m8;
L_4038B9:
                ;
                if (v746 != 10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v746;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test64...";
                sub_403D80((int32_t)(uintptr_t)("    test64..."));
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
                        /* finally handler @ 0x403931 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v765 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v765;
                    v766 = v765;
                    goto L_403960;
                }
                v766 = (int32_t)stack_storage->var_m8;
L_403960:
                ;
                if (v766 != 10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v766;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test65...";
                sub_403D80((int32_t)(uintptr_t)("    test65..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t221 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4039C5 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_351 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_352 = stack_storage->var_m18;
                        t57_353 = *(uint32_t *)((uint32_t)t57_352);
                        *(int32_t *)((uint32_t)t57_352) = t57_353 + t57_351;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v773 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v774 = v773;
                    v775 = t221;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v777 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v777;
                    v774 = v777;
                    v775 = stack_storage->var_m18;
                }
                if (v774 != 10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v774;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test66...";
                sub_403D80((int32_t)(uintptr_t)("    test66..."));
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t57_359 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_360 = *(uint32_t *)((uint32_t)v775);
                        *(int32_t *)((uint32_t)v775) = t57_360 + t57_359;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A72 */
                        t57_362 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_365 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_366 = *(uint32_t *)((uint32_t)t57_362);
                        *(int32_t *)((uint32_t)t57_362) = t57_366 + t57_365;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v784 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v785 = v784;
                    v786 = v775;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v788 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v788;
                    v785 = v788;
                    v786 = stack_storage->var_m18;
                }
                if (v785 != 10) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v785;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test67...";
                sub_403D80((int32_t)(uintptr_t)("    test67..."));
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_372 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_373 = *(uint32_t *)((uint32_t)v786);
                        *(int32_t *)((uint32_t)v786) = t57_373 + t57_372;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B0B */
                        t57_375 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B34 */
                            t57_380 = stack_storage->var_m8;
                            if (t57_380) {
                                stack_storage->var_m8 = t57_380 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t57_377 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_378 = *(uint32_t *)((uint32_t)t57_375);
                        *(int32_t *)((uint32_t)t57_375) = t57_378 + t57_377;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v798 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v798;
                    v799 = v798;
                    goto L_403B5A;
                }
                v799 = (int32_t)stack_storage->var_m8;
L_403B5A:
                ;
                if (v799 != 2) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v799;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"    test68...";
                sub_403D80((int32_t)(uintptr_t)("    test68..."));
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
                        /* finally handler @ 0x403BC4 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403BF4 */
                            t57_384 = stack_storage->var_m8;
                            if (t57_384) {
                                stack_storage->var_m8 = t57_384 + 1;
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
                    v819 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v819;
                    v820 = v819;
                    goto L_403C17;
                }
                v820 = (int32_t)stack_storage->var_m8;
L_403C17:
                ;
                if (v820 != 2) {
                    *(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = v820;
                    *(uint32_t *)&stack_storage->var_mF0 = (uintptr_t)"failed, count = %d\n";
                    sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
                } else {
                    *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"succeeded\n";
                    sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
                }
                sub_404820();
                sub_404CC0();
                *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = (uintptr_t)"End of exception test\n";
                sub_403D80((int32_t)(uintptr_t)("End of exception test\n"));
                return 0;
L_403CB5:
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
                        /* finally handler @ 0x403CE6 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 1;
                        *(int32_t *)&stack_storage->var_mF0 = (uintptr_t)&stack_storage->var_mD8;
                        __neverd_eh_resume_jump((int32_t *)&stack_storage->var_mD8, 1);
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
    goto L_403CB5;
}

/* neverd.entry: 0x403D80 */
int32_t sub_403D80(int32_t arg0) {if (!arg0) ExitProcess(49); int n = printf("%s",(const char*)arg0); fflush(0); return n;}

/* neverd.entry: 0x403DA0 */
int32_t sub_403DA0(void) {
    sub_403D80((int32_t)(uintptr_t)("filter entered..."));
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403DC0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403DC0, 0x403E77)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x4082A8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x403DEA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x403E3B, handler=0x403E4E
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x403E22
 * registration.state_store[0]: store=0x403DF3, end=0x403DFA, level=0, width=4
 * registration.state_store[1]: store=0x403DFA, end=0x403E01, level=1, width=4
 * registration.state_store[2]: store=0x403E0D, end=0x403E14, level=0, width=4
 * registration.state_store[3]: store=0x403E5E, end=0x403E65, level=-2, width=4
 */
void sub_403DC0(void* arg0, void* arg1) {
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
            /* finally handler @ 0x403E22 */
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
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 1) ? (sub_403DA0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 2) {
            t18_19 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_19 + 1;
        }
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403E80 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403E80, 0x403F31)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x4082D0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x403EAA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x403EFF, handler=0x403F10
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x403EE2
 * registration.state_store[0]: store=0x403EB3, end=0x403EBA, level=0, width=4
 * registration.state_store[1]: store=0x403EBA, end=0x403EC1, level=1, width=4
 * registration.state_store[2]: store=0x403ECD, end=0x403ED4, level=0, width=4
 * registration.state_store[3]: store=0x403F18, end=0x403F1F, level=-2, width=4
 */
void sub_403E80(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403F15;
        #endif
        __try {
            var_m20 = 1;
            t18_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_5 + 1;
            var_m20 = 0;
        } __finally {
            /* finally handler @ 0x403EE2 */
            if (var_m20) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 2) {
                    sub_403DA0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_403F15;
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
L_403F15:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x403F40 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x403F40, 0x404051)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x4082F8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x403F6A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x40401C, handler=0x404030
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404002
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x403FC3
 * registration.state_store[0]: store=0x403F73, end=0x403F7A, level=0, width=4
 * registration.state_store[1]: store=0x403F7A, end=0x403F81, level=1, width=4
 * registration.state_store[2]: store=0x403F88, end=0x403F8F, level=2, width=4
 * registration.state_store[3]: store=0x403F9B, end=0x403FA2, level=1, width=4
 * registration.state_store[4]: store=0x403FAE, end=0x403FB5, level=0, width=4
 * registration.state_store[5]: store=0x404038, end=0x40403F, level=-2, width=4
 */
void sub_403F40(void* arg0, void* arg1) {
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
                /* finally handler @ 0x403FC3 */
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
            /* finally handler @ 0x404002 */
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
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 3), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 3) ? (sub_403DA0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t24_26 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t24_26 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404060 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404060, 0x404173)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x408330, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40408A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404141, handler=0x404152
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404122
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x4040E3
 * registration.state_store[0]: store=0x404093, end=0x40409A, level=0, width=4
 * registration.state_store[1]: store=0x40409A, end=0x4040A1, level=1, width=4
 * registration.state_store[2]: store=0x4040A8, end=0x4040AF, level=2, width=4
 * registration.state_store[3]: store=0x4040BB, end=0x4040C2, level=1, width=4
 * registration.state_store[4]: store=0x4040CE, end=0x4040D5, level=0, width=4
 * registration.state_store[5]: store=0x40415A, end=0x404161, level=-2, width=4
 */
void sub_404060(void* arg0, void* arg1) {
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
                /* finally handler @ 0x4040E3 */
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
            /* finally handler @ 0x404122 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_cleaned) {
                __neverd_seh_cleaned = 1;
            #endif
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 8) {
                    t24_19 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t24_19 + 4;
                    sub_403DA0();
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
/* neverd.entry: 0x404180 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404180, 0x40426C)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x408368, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4041AA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404236, handler=0x40424B
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40421B
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404203
 * registration.state_store[0]: store=0x4041B3, end=0x4041BA, level=0, width=4
 * registration.state_store[1]: store=0x4041BA, end=0x4041C1, level=1, width=4
 * registration.state_store[2]: store=0x4041C8, end=0x4041CF, level=2, width=4
 * registration.state_store[3]: store=0x4041DB, end=0x4041E2, level=1, width=4
 * registration.state_store[4]: store=0x4041EE, end=0x4041F5, level=0, width=4
 * registration.state_store[5]: store=0x404253, end=0x40425A, level=-2, width=4
 */
void sub_404180(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404250;
        #endif
        __try {
            var_m24 = 1;
            __try {
                var_m20 = 1;
                t19_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_5 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x404203 */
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
            /* finally handler @ 0x40421B */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 10) {
                    t19_16 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_16 + 5;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404250;
                    #endif
                }
                t19_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_17 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 5), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 5) ? (sub_403DA0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t19_22 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_22 + 1;
    }
L_404250:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404270 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404270, 0x40435D)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x4083A0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40429A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x40432B, handler=0x40433C
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40430B
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x4042F3
 * registration.state_store[0]: store=0x4042A3, end=0x4042AA, level=0, width=4
 * registration.state_store[1]: store=0x4042AA, end=0x4042B1, level=1, width=4
 * registration.state_store[2]: store=0x4042B8, end=0x4042BF, level=2, width=4
 * registration.state_store[3]: store=0x4042CB, end=0x4042D2, level=1, width=4
 * registration.state_store[4]: store=0x4042DE, end=0x4042E5, level=0, width=4
 * registration.state_store[5]: store=0x404344, end=0x40434B, level=-2, width=4
 */
void sub_404270(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404341;
        #endif
        __try {
            var_m24 = 1;
            __try {
                var_m20 = 1;
                t19_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_5 + 1;
                var_m20 = 0;
            } __finally {
                /* finally handler @ 0x4042F3 */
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
            /* finally handler @ 0x40430B */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0xC) {
                    t19_16 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_16 + 6;
                    sub_403DA0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404341;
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
L_404341:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404360 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404360, 0x404482)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x4083D8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40438A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x40444C, handler=0x404461
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404431
 * registration.scope[2]: except, enclosing=1, filter=0x4043F9, handler=0x40440A
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x4043DE
 * registration.state_store[0]: store=0x404393, end=0x40439A, level=0, width=4
 * registration.state_store[1]: store=0x40439A, end=0x4043A1, level=1, width=4
 * registration.state_store[2]: store=0x4043A8, end=0x4043AF, level=2, width=4
 * registration.state_store[3]: store=0x4043AF, end=0x4043B6, level=3, width=4
 * registration.state_store[4]: store=0x4043C2, end=0x4043C9, level=2, width=4
 * registration.state_store[5]: store=0x4043D5, end=0x4043DC, level=1, width=4
 * registration.state_store[6]: store=0x404412, end=0x404419, level=1, width=4
 * registration.state_store[7]: store=0x40441C, end=0x404423, level=0, width=4
 * registration.state_store[8]: store=0x404469, end=0x404470, level=-2, width=4
 */
void sub_404360(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404466;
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
                    /* finally handler @ 0x4043DE */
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
            /* finally handler @ 0x404431 */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) {
                    t19_25 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_25 + 7;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404466;
                    #endif
                }
                t19_26 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_26 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 7), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) ? (sub_403DA0()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t19_31 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_31 + 1;
    }
L_404466:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404490 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404490, 0x4045B3)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x408418, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4044BA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404581, handler=0x404592
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404561
 * registration.scope[2]: except, enclosing=1, filter=0x404529, handler=0x40453A
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x40450E
 * registration.state_store[0]: store=0x4044C3, end=0x4044CA, level=0, width=4
 * registration.state_store[1]: store=0x4044CA, end=0x4044D1, level=1, width=4
 * registration.state_store[2]: store=0x4044D8, end=0x4044DF, level=2, width=4
 * registration.state_store[3]: store=0x4044DF, end=0x4044E6, level=3, width=4
 * registration.state_store[4]: store=0x4044F2, end=0x4044F9, level=2, width=4
 * registration.state_store[5]: store=0x404505, end=0x40450C, level=1, width=4
 * registration.state_store[6]: store=0x404542, end=0x404549, level=1, width=4
 * registration.state_store[7]: store=0x40454C, end=0x404553, level=0, width=4
 * registration.state_store[8]: store=0x40459A, end=0x4045A1, level=-2, width=4
 */
void sub_404490(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404597;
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
                    /* finally handler @ 0x40450E */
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
            /* finally handler @ 0x404561 */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x20) {
                    t19_25 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_25 + 8;
                    sub_403DA0();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404597;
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
L_404597:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4045C0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4045C0, 0x4046E1)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x408458, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4045EA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x4046AF, handler=0x4046C0
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404694
 * registration.scope[2]: except, enclosing=1, filter=0x404659, handler=0x40466D
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x40463E
 * registration.state_store[0]: store=0x4045F3, end=0x4045FA, level=0, width=4
 * registration.state_store[1]: store=0x4045FA, end=0x404601, level=1, width=4
 * registration.state_store[2]: store=0x404608, end=0x40460F, level=2, width=4
 * registration.state_store[3]: store=0x40460F, end=0x404616, level=3, width=4
 * registration.state_store[4]: store=0x404622, end=0x404629, level=2, width=4
 * registration.state_store[5]: store=0x404635, end=0x40463C, level=1, width=4
 * registration.state_store[6]: store=0x404675, end=0x40467C, level=1, width=4
 * registration.state_store[7]: store=0x40467F, end=0x404686, level=0, width=4
 * registration.state_store[8]: store=0x4046C8, end=0x4046CF, level=-2, width=4
 */
void sub_4045C0(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4046C5;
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
                    /* finally handler @ 0x40463E */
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
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 9), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 9) ? (sub_403DA0()) : (EXCEPTION_CONTINUE_SEARCH)) {
                t19_18 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_18 + 1;
            }
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x404694 */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x24) {
                    t19_24 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_24 + 9;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_4046C5;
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
L_4046C5:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4046F0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4046F0, 0x404813)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x408498, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40471A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x4047E1, handler=0x4047F2
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4047C6
 * registration.scope[2]: except, enclosing=1, filter=0x40478E, handler=0x40479F
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x40476E
 * registration.state_store[0]: store=0x404723, end=0x40472A, level=0, width=4
 * registration.state_store[1]: store=0x40472A, end=0x404731, level=1, width=4
 * registration.state_store[2]: store=0x404738, end=0x40473F, level=2, width=4
 * registration.state_store[3]: store=0x40473F, end=0x404746, level=3, width=4
 * registration.state_store[4]: store=0x404752, end=0x404759, level=2, width=4
 * registration.state_store[5]: store=0x404765, end=0x40476C, level=1, width=4
 * registration.state_store[6]: store=0x4047A7, end=0x4047AE, level=1, width=4
 * registration.state_store[7]: store=0x4047B1, end=0x4047B8, level=0, width=4
 * registration.state_store[8]: store=0x4047FA, end=0x404801, level=-2, width=4
 */
void sub_4046F0(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4047F7;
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
                    /* finally handler @ 0x40476E */
                    if (var_m20) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 10) {
                            t19_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_10 + 10;
                            sub_403DA0();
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
            /* finally handler @ 0x4047C6 */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x28) {
                    t19_25 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_25 + 10;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_4047F7;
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
L_4047F7:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404820 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404820, 0x404CB7)
 * highir.structured_regions=10, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x4084D8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40484A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x40487E, handler=0x404884
 * registration.scope[1]: except, enclosing=-2, filter=0x4048EB, handler=0x4048F1
 * registration.scope[2]: except, enclosing=-2, filter=0x404958, handler=0x40495E
 * registration.scope[3]: except, enclosing=-2, filter=0x4049C5, handler=0x4049CB
 * registration.scope[4]: except, enclosing=-2, filter=0x404A32, handler=0x404A38
 * registration.scope[5]: except, enclosing=-2, filter=0x404A9F, handler=0x404AA5
 * registration.scope[6]: except, enclosing=-2, filter=0x404B0C, handler=0x404B12
 * registration.scope[7]: except, enclosing=-2, filter=0x404B79, handler=0x404B7F
 * registration.scope[8]: except, enclosing=-2, filter=0x404BE6, handler=0x404BEC
 * registration.scope[9]: except, enclosing=-2, filter=0x404C53, handler=0x404C59
 * registration.state_store[0]: store=0x404867, end=0x40486E, level=0, width=4
 * registration.state_store[1]: store=0x404894, end=0x40489B, level=-2, width=4
 * registration.state_store[2]: store=0x4048D4, end=0x4048DB, level=1, width=4
 * registration.state_store[3]: store=0x404901, end=0x404908, level=-2, width=4
 * registration.state_store[4]: store=0x404941, end=0x404948, level=2, width=4
 * registration.state_store[5]: store=0x40496E, end=0x404975, level=-2, width=4
 * registration.state_store[6]: store=0x4049AE, end=0x4049B5, level=3, width=4
 * registration.state_store[7]: store=0x4049DB, end=0x4049E2, level=-2, width=4
 * registration.state_store[8]: store=0x404A1B, end=0x404A22, level=4, width=4
 * registration.state_store[9]: store=0x404A48, end=0x404A4F, level=-2, width=4
 * registration.state_store[10]: store=0x404A88, end=0x404A8F, level=5, width=4
 * registration.state_store[11]: store=0x404AB5, end=0x404ABC, level=-2, width=4
 * registration.state_store[12]: store=0x404AF5, end=0x404AFC, level=6, width=4
 * registration.state_store[13]: store=0x404B22, end=0x404B29, level=-2, width=4
 * registration.state_store[14]: store=0x404B62, end=0x404B69, level=7, width=4
 * registration.state_store[15]: store=0x404B8F, end=0x404B96, level=-2, width=4
 * registration.state_store[16]: store=0x404BCF, end=0x404BD6, level=8, width=4
 * registration.state_store[17]: store=0x404BFC, end=0x404C03, level=-2, width=4
 * registration.state_store[18]: store=0x404C3C, end=0x404C43, level=9, width=4
 * registration.state_store[19]: store=0x404C69, end=0x404C70, level=-2, width=4
 */
int32_t sub_404820(void) {
    _Alignas(16) struct frame_404820 {
        uint8_t gap0[12];
        uint8_t var_m34[4];
        uint8_t var_m30[16];
        int32_t var_m20;
        uint8_t gap24[8];
        int32_t var_m14;
        uint8_t gap30[48];
    } stack_storage;
    sub_403D80((int32_t)(uintptr_t)("    test69..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403DC0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403D80((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 2) {
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403D80((int32_t)(uintptr_t)("    test70..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403E80((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403D80((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 2) {
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403D80((int32_t)(uintptr_t)("    test71..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_403F40((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403D80((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 9) {
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403D80((int32_t)(uintptr_t)("    test72..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404060((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403D80((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0xC) {
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403D80((int32_t)(uintptr_t)("    test73..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404180((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403D80((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0xF) {
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403D80((int32_t)(uintptr_t)("    test74..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404270((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403D80((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x12) {
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403D80((int32_t)(uintptr_t)("    test75..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404360((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403D80((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x23) {
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403D80((int32_t)(uintptr_t)("    test76..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404490((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403D80((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x28) {
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403D80((int32_t)(uintptr_t)("    test77..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_4045C0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403D80((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x2D) {
        sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    } else {
        sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
    }
    sub_403D80((int32_t)(uintptr_t)("    test78..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_4046F0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_403D80((int32_t)(uintptr_t)("unexpected exception..."));
    }
    if (stack_storage.var_m20 != 0x32) {
        return sub_403D80((int32_t)(uintptr_t)("failed, count = %d\n"));
    }
    return sub_403D80((int32_t)(uintptr_t)("succeeded\n"));
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404CC0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404CC0, 0x404F50)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x408788, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x404CEA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404D28, handler=0x404D3B
 * registration.state_store[0]: store=0x404D07, end=0x404D0E, level=0, width=4
 * registration.state_store[1]: store=0x404D1C, end=0x404D23, level=-2, width=4
 * registration.state_store[2]: store=0x404D45, end=0x404D4C, level=-2, width=4
 */
int32_t sub_404CC0(void) {
    _Alignas(16) struct frame_404CC0 {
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

    sub_403D80((int32_t)(uintptr_t)("    test79..."));
    stack_storage.var_m20 = 0;
    __try {
        sub_404F50((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(0));
    } __except (sub_403D80((int32_t)(uintptr_t)("filter 2...")), EXCEPTION_EXECUTE_HANDLER) {
        v5 = stack_storage.var_m20 + 1;
        stack_storage.var_m20 = v5;
        v6 = v5;
        goto L_404D4C;
    }
    v6 = (int32_t)stack_storage.var_m20;
L_404D4C:
    ;
    sub_403D80((v6 != 3 ? (int32_t)"failed\n" : (int32_t)"passed\n"));
    sub_403D80((int32_t)(uintptr_t)("    test80..."));
    v12 = sub_405010();
    sub_403D80((v12 ? (int32_t)"failed\n" : (int32_t)"passed\n"));
    sub_403D80((int32_t)(uintptr_t)("    test81..."));
    stack_storage.var_m20 = 0;
    sub_4050F0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403D80(((int32_t)stack_storage.var_m20 == 1 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403D80((int32_t)(uintptr_t)("    test82..."));
    stack_storage.var_m20 = 1;
    sub_405870((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403D80(((int32_t)stack_storage.var_m20 == 0 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403D80((int32_t)(uintptr_t)("    test83..."));
    v29 = sub_405180();
    sub_403D80((v29 ? (int32_t)"failed\n" : (int32_t)"passed\n"));
    sub_403D80((int32_t)(uintptr_t)("    test84..."));
    stack_storage.var_m20 = 0;
    sub_405280((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403D80(((int32_t)stack_storage.var_m20 == 2 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403D80((int32_t)(uintptr_t)("    test85..."));
    stack_storage.var_m20 = 0;
    sub_405350((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    sub_403D80(((int32_t)stack_storage.var_m20 == 7 ? (int32_t)"passed\n" : (int32_t)"failed\n"));
    sub_403D80((int32_t)(uintptr_t)("    test86..."));
    stack_storage.var_m20 = 0;
    sub_4054E0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 4) {
        sub_403D80((int32_t)(uintptr_t)("passed\n"));
    } else {
        sub_403D80((int32_t)(uintptr_t)("failed %d\n"));
    }
    sub_403D80((int32_t)(uintptr_t)("    test87..."));
    sub_403D80((int32_t)(uintptr_t)("skipped\n"));
    sub_403D80((int32_t)(uintptr_t)("    test88..."));
    stack_storage.var_m20 = 0;
    sub_405610((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 6) {
        sub_403D80((int32_t)(uintptr_t)("passed\n"));
    } else {
        sub_403D80((int32_t)(uintptr_t)("failed %d\n"));
    }
    sub_403D80((int32_t)(uintptr_t)("    test89..."));
    sub_403D80((int32_t)(uintptr_t)("skipped\n"));
    sub_403D80((int32_t)(uintptr_t)("    test90..."));
    stack_storage.var_m20 = 0;
    sub_405990((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20) {
        return sub_403D80((int32_t)(uintptr_t)("failed %d\n"));
    }
    return sub_403D80((int32_t)(uintptr_t)("passed\n"));
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404F50 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404F50, 0x40500B)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x408560, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x404F7A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404FDA, handler=0x404FEF
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404FCA
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404FB7
 * registration.state_store[0]: store=0x404F83, end=0x404F8A, level=0, width=4
 * registration.state_store[1]: store=0x404F8A, end=0x404F91, level=1, width=4
 * registration.state_store[2]: store=0x404F91, end=0x404F98, level=2, width=4
 * registration.state_store[3]: store=0x404F9D, end=0x404FA4, level=1, width=4
 * registration.state_store[4]: store=0x404FA9, end=0x404FB0, level=0, width=4
 * registration.state_store[5]: store=0x404FF2, end=0x404FF9, level=-2, width=4
 */
void sub_404F50(void* arg0, void* arg1) {
    uint32_t t18_5;
    uint32_t t18_7;

    __try {
        __try {
            __try {
                t18_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_5 + 1;
            } __finally {
                /* finally handler @ 0x404FB7 */
                sub_403D80((int32_t)(uintptr_t)("finally 1..."));
                t18_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_7 + 1;
            }
        } __finally {
            /* finally handler @ 0x404FCA */
            sub_403D80((int32_t)(uintptr_t)("finally 2..."));
        }
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), sub_403D80((int32_t)(uintptr_t)("filter 1...")), EXCEPTION_CONTINUE_SEARCH) {
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405010 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405010, 0x4050ED)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x408598, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40503A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x4050E2
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4050B8
 * registration.state_store[0]: store=0x40504A, end=0x405051, level=0, width=4
 * registration.state_store[1]: store=0x405055, end=0x40505C, level=1, width=4
 * registration.state_store[2]: store=0x4050AA, end=0x4050B1, level=0, width=4
 * registration.state_store[3]: store=0x4050C2, end=0x4050C9, level=-2, width=4
 */
int32_t sub_405010(void) {
    int32_t t22_7;
    int32_t v1;

    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[208]) = 1;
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
                            goto L_4050A3;
                        }
                    } __finally {
                        /* finally handler @ 0x4050B8 */
                        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[208]) = 0;
                    }
                    v1 = 0;
                    continue;
                }
                __leave;
            }
L_4050A3:
            ;
            t22_7 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[208]);
            v1 = t22_7;
        }
    } __finally {
        /* finally handler @ 0x4050E2 */
        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[208]) = 10;
    }
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4050F0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4050F0, 0x405176)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x4085C0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40511A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x405170
 * registration.scope[1]: except, enclosing=0, filter=0x405142, handler=0x405148
 * registration.state_store[0]: store=0x40512A, end=0x405131, level=0, width=4
 * registration.state_store[1]: store=0x405131, end=0x405138, level=1, width=4
 * registration.state_store[2]: store=0x40514B, end=0x405152, level=0, width=4
 * registration.state_store[3]: store=0x405152, end=0x405159, level=-2, width=4
 */
void sub_4050F0(void* arg0) {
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
        /* finally handler @ 0x405170 */
        t16_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t16_8 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405180 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405180, 0x405272)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x4085E8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4051AA, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x405267
 * registration.scope[1]: except, enclosing=0, filter=0x405237, handler=0x40523D
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x40522D
 * registration.state_store[0]: store=0x4051BD, end=0x4051C4, level=0, width=4
 * registration.state_store[1]: store=0x4051CB, end=0x4051D2, level=2, width=4
 * registration.state_store[2]: store=0x40521F, end=0x405226, level=1, width=4
 * registration.state_store[3]: store=0x405240, end=0x405247, level=0, width=4
 * registration.state_store[4]: store=0x405247, end=0x40524E, level=-2, width=4
 */
int32_t sub_405180(void) {
    int32_t t22_7;
    int32_t v1;

    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[208]) = 1;
    v1 = 1;
    __try {
        __try {
            while (1) {
                while (1) {
                    if (v1) {
                        while (1) {
                            __try {
                                if (v1 != 1) {
                                    goto L_405226;
                                } else {
                                    goto L_405218;
                                }
                            } __finally {
                                /* finally handler @ 0x40522D */
                                *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[208]) = 0;
                            }
                        }
                    } else {
                        __leave;
                    }
L_405218:
                    ;
                    t22_7 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[208]);
                    v1 = t22_7;
                }
L_405226:
                ;
                v1 = 0;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x405267 */
        *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[208]) = 10;
    }
    return 0;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405280 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405280, 0x405346)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x408620, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4052AA, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x40533A
 * registration.scope[1]: except, enclosing=0, filter=0x4052D3, handler=0x4052D9
 * registration.scope[2]: finally, enclosing=0, filter=0x0, handler=0x405308
 * registration.state_store[0]: store=0x4052B5, end=0x4052B8, level=0, width=4
 * registration.state_store[1]: store=0x4052BF, end=0x4052C6, level=1, width=4
 * registration.state_store[2]: store=0x4052DC, end=0x4052E3, level=2, width=4
 * registration.state_store[3]: store=0x40530E, end=0x405315, level=0, width=4
 * registration.state_store[4]: store=0x405315, end=0x40531C, level=-2, width=4
 */
void sub_405280(void* arg0) {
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
                /* finally handler @ 0x405308 */
                t23_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t23_11 + 1;
            }
        }
        var_m20 = 0;
    } __finally {
        /* finally handler @ 0x40533A */
        if (var_m20) {
            t23_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t23_14 + 1;
        }
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405350 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405350, 0x4054D8)
 * highir.structured_regions=6, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x408658, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40537A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x4054D2
 * registration.scope[1]: except, enclosing=0, filter=0x4054AA, handler=0x4054B0
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x405490
 * registration.scope[3]: except, enclosing=2, filter=0x40546A, handler=0x405470
 * registration.scope[4]: finally, enclosing=3, filter=0x0, handler=0x405452
 * registration.scope[5]: except, enclosing=4, filter=0x4053F9, handler=0x4053FF
 * registration.state_store[0]: store=0x405398, end=0x40539F, level=2, width=4
 * registration.state_store[1]: store=0x4053AA, end=0x4053B1, level=3, width=4
 * registration.state_store[2]: store=0x4053B1, end=0x4053B8, level=4, width=4
 * registration.state_store[3]: store=0x4053E7, end=0x4053EE, level=5, width=4
 * registration.state_store[4]: store=0x4053F0, end=0x4053F7, level=4, width=4
 * registration.state_store[5]: store=0x405402, end=0x405409, level=4, width=4
 * registration.state_store[6]: store=0x405435, end=0x40543C, level=3, width=4
 * registration.state_store[7]: store=0x405441, end=0x405448, level=2, width=4
 * registration.state_store[8]: store=0x405478, end=0x40547F, level=2, width=4
 * registration.state_store[9]: store=0x405482, end=0x405489, level=1, width=4
 * registration.state_store[10]: store=0x4054B8, end=0x4054BF, level=0, width=4
 * registration.state_store[11]: store=0x4054C1, end=0x4054C8, level=-2, width=4
 */
int32_t sub_405350(void* arg0) {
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
    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[208]) = 1;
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
                                    if (*(int32_t *)(uintptr_t)(&g_409000_bytes.b[208]) == 1) {
                                        goto L_40542B;
                                    }
                                } __finally {
                                    /* finally handler @ 0x405452 */
                                    t20_16 = var_m20;
                                    *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[208]) = 0;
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
                            t20_14 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[208]);
                            v1 = t20_14;
                            v2 = v3;
                            continue;
                        }
                        v4 = v2;
                        __leave;
                    }
L_40542B:
                    ;
                    t20_13 = *(int32_t *)(uintptr_t)(&g_409000_bytes.b[208]);
                    v1 = t20_13;
                    v2 = v3;
                }
            } __finally {
                /* finally handler @ 0x405490 */
                t20_24 = var_m20;
                *(uint32_t *)(uintptr_t)(&g_409000_bytes.b[208]) = 10;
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
        /* finally handler @ 0x4054D2 */
        t20_32 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_32 + 1;
    }
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4054E0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4054E0, 0x405601)
 * highir.structured_regions=7, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x4086B0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40550A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x4055FB
 * registration.scope[1]: except, enclosing=0, filter=0x4055D7, handler=0x4055DD
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x4055D1
 * registration.scope[3]: except, enclosing=2, filter=0x4055A9, handler=0x4055AF
 * registration.scope[4]: finally, enclosing=3, filter=0x0, handler=0x4055A3
 * registration.scope[5]: except, enclosing=4, filter=0x40554C, handler=0x405552
 * registration.scope[6]: finally, enclosing=4, filter=0x0, handler=0x405581
 * registration.state_store[0]: store=0x405515, end=0x405518, level=0, width=4
 * registration.state_store[1]: store=0x405518, end=0x40551F, level=1, width=4
 * registration.state_store[2]: store=0x40551F, end=0x405526, level=2, width=4
 * registration.state_store[3]: store=0x405526, end=0x40552D, level=3, width=4
 * registration.state_store[4]: store=0x40552D, end=0x405534, level=4, width=4
 * registration.state_store[5]: store=0x405534, end=0x40553B, level=5, width=4
 * registration.state_store[6]: store=0x405540, end=0x405547, level=4, width=4
 * registration.state_store[7]: store=0x405555, end=0x40555C, level=6, width=4
 * registration.state_store[8]: store=0x405587, end=0x40558E, level=4, width=4
 * registration.state_store[9]: store=0x40558E, end=0x405595, level=3, width=4
 * registration.state_store[10]: store=0x40559A, end=0x4055A1, level=2, width=4
 * registration.state_store[11]: store=0x4055B2, end=0x4055B9, level=2, width=4
 * registration.state_store[12]: store=0x4055BC, end=0x4055C3, level=1, width=4
 * registration.state_store[13]: store=0x4055C8, end=0x4055CF, level=0, width=4
 * registration.state_store[14]: store=0x4055E0, end=0x4055E7, level=0, width=4
 * registration.state_store[15]: store=0x4055EA, end=0x4055F1, level=-2, width=4
 */
void sub_4054E0(void* arg0) {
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
                                goto L_40556C;
                            } __finally {
                                /* finally handler @ 0x405581 */
                                t19_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_10 + 1;
                            }
                        }
                    } __finally {
                        /* finally handler @ 0x4055A3 */
                        t19_12 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_12 + 1;
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                }
            } __finally {
                /* finally handler @ 0x4055D1 */
                t19_16 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_16 + 1;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x4055FB */
        t19_20 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_20 + 1;
    }
    goto L_40556F;
L_40556C:
    ;
L_40556F:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405610 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405610, 0x405771)
 * highir.structured_regions=8, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x408718, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40563A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x40576B
 * registration.scope[1]: except, enclosing=0, filter=0x40573D, handler=0x405743
 * registration.scope[2]: except, enclosing=1, filter=0x40572B, handler=0x405731
 * registration.scope[3]: except, enclosing=2, filter=0x405719, handler=0x40571F
 * registration.scope[4]: except, enclosing=3, filter=0x405705, handler=0x40570D
 * registration.scope[5]: except, enclosing=4, filter=0x4056F1, handler=0x4056F9
 * registration.scope[6]: except, enclosing=5, filter=0x4056D0, handler=0x4056DB
 * registration.scope[7]: except, enclosing=6, filter=0x4056B0, handler=0x4056C4
 * registration.state_store[0]: store=0x40564B, end=0x405652, level=1, width=4
 * registration.state_store[1]: store=0x405652, end=0x405659, level=2, width=4
 * registration.state_store[2]: store=0x405659, end=0x405660, level=3, width=4
 * registration.state_store[3]: store=0x405660, end=0x405667, level=4, width=4
 * registration.state_store[4]: store=0x405667, end=0x40566E, level=5, width=4
 * registration.state_store[5]: store=0x40566E, end=0x405675, level=6, width=4
 * registration.state_store[6]: store=0x405675, end=0x40567C, level=7, width=4
 * registration.state_store[7]: store=0x405681, end=0x405688, level=6, width=4
 * registration.state_store[8]: store=0x405688, end=0x40568F, level=5, width=4
 * registration.state_store[9]: store=0x40568F, end=0x405696, level=4, width=4
 * registration.state_store[10]: store=0x405696, end=0x40569D, level=3, width=4
 * registration.state_store[11]: store=0x40569D, end=0x4056A4, level=2, width=4
 * registration.state_store[12]: store=0x4056A4, end=0x4056AB, level=1, width=4
 * registration.state_store[13]: store=0x4056C7, end=0x4056CE, level=6, width=4
 * registration.state_store[14]: store=0x4056E8, end=0x4056EF, level=5, width=4
 * registration.state_store[15]: store=0x4056FC, end=0x405703, level=4, width=4
 * registration.state_store[16]: store=0x405710, end=0x405717, level=3, width=4
 * registration.state_store[17]: store=0x405722, end=0x405729, level=2, width=4
 * registration.state_store[18]: store=0x405734, end=0x40573B, level=1, width=4
 * registration.state_store[19]: store=0x405746, end=0x40574D, level=0, width=4
 * registration.state_store[20]: store=0x40574D, end=0x405754, level=-2, width=4
 */
void sub_405610(void* arg0) {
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
        /* finally handler @ 0x40576B */
        t17_27 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_27 + 1;
    }
    return;
}

/* neverd.entry: 0x405780 */
int32_t sub_405780(void* arg0, int32_t arg1);

/* neverd.entry: 0x4057A0 */
void sub_4057A0(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4057B0 */
/* neverd.exception: encoding=x86-cxx-funcinfo, status=complete, personality=__CxxFrameHandler3
 * code=[0x4057B0, 0x405870)
 * highir.structured_regions=0, fallback_regions=2
 * registration.handler=0x4067E5, scope_table=0x4087E0, frame_offset=-12, try_level_offset=-4, entry_level=-1, install=0x4057CF, remove=0x0
 * registration.state_store[0]: store=0x4057DF, end=0x4057E6, level=0, width=4
 * registration.state_store[1]: store=0x405818, end=0x40581F, level=-1, width=4
 * registration.state_store[2]: store=0x405840, end=0x405844, level=1, width=1
 * cxx.format=fh3, states=2, try_blocks=0, ip_states=0
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x4067D0
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x4067D8
 */
int32_t sub_4057B0(void);

/* neverd.entry: 0x405850 */
_Noreturn void sub_405850(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405870 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405870, 0x4059B0)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x4087A8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40589A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x405941, handler=0x405947
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4058BD
 * registration.state_store[0]: store=0x4058AA, end=0x4058B1, level=0, width=4
 * registration.state_store[1]: store=0x4058B1, end=0x4058B8, level=1, width=4
 * registration.state_store[2]: store=0x405938, end=0x40593F, level=-2, width=4
 * registration.state_store[3]: store=0x40594A, end=0x405951, level=-2, width=4
 */
int32_t sub_405870(void* arg0) {extern void Test82(long *); Test82((long *)arg0);return 0;}

/* neverd.entry: 0x405990 */
int32_t sub_405990(void* arg0) {extern void Test90(long *); Test90((long *)arg0);return 0;}

/* neverd.entry: 0x4059B0 */
int32_t sub_4059B0(int32_t arg0, void* arg1, int32_t arg2, int32_t arg3, int32_t arg4);

/* neverd.entry: 0x4059E0 */
void sub_4059E0(int32_t arg0);

/* neverd.entry: 0x4059F0 */
int32_t sub_4059F0(void* arg0, int32_t arg1);

/* neverd.entry: 0x405A20 */
int32_t sub_405A20(void);

/* neverd.entry: 0x405AD0 */
int32_t sub_405AD0(void);

/* neverd.entry: 0x405AE0 */
int32_t sub_405AE0(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405B00 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405B00, 0x405CF0)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x408838, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x405B2A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x405C83, handler=0x405C98
 * registration.state_store[0]: store=0x405B4A, end=0x405B51, level=0, width=4
 * registration.state_store[1]: store=0x405B8B, end=0x405B92, level=-2, width=4
 * registration.state_store[2]: store=0x405C68, end=0x405C6F, level=-2, width=4
 * registration.state_store[3]: store=0x405CAF, end=0x405CB6, level=-2, width=4
 */
int32_t sub_405B00(void);

/* neverd.entry: 0x405CF0 */
int32_t sub_405CF0(void);

/* neverd.entry: 0x405D10 */
void sub_405D10(int32_t arg0);

/* neverd.entry: 0x405D20 */
int32_t sub_405D20(void* arg0, int32_t arg1);

/* neverd.entry: 0x405D70 */
int32_t sub_405D70(void);

/* neverd.entry: 0x405DB0 */
int8_t sub_405DB0(int32_t arg0);

/* neverd.entry: 0x405DF0 */
int8_t sub_405DF0(int32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405EA0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405EA0, 0x405F73)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4059B0, scope_table=0x408858, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x405ECA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x405F42, handler=0x405F55
 * registration.state_store[0]: store=0x405ED3, end=0x405EDA, level=0, width=4
 * registration.state_store[1]: store=0x405F27, end=0x405F2E, level=-2, width=4
 * registration.state_store[2]: store=0x405F58, end=0x405F5F, level=-2, width=4
 */
int8_t sub_405EA0(int32_t arg0);

/* neverd.entry: 0x405F80 */
int32_t sub_405F80(int32_t arg0);

/* neverd.entry: 0x405FA0 */
int8_t sub_405FA0(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x405FE0 */
int32_t sub_405FE0(int32_t arg0);

/* neverd.entry: 0x406030 */
int32_t sub_406030(void);

/* neverd.entry: 0x4060E0 */
int32_t sub_4060E0(void);

/* neverd.entry: 0x4060F0 */
int32_t sub_4060F0(void);

/* neverd.entry: 0x406100 */
int32_t sub_406100(void);

/* neverd.entry: 0x406110 */
void sub_406110(void);

/* neverd.entry: 0x406120 */
int8_t sub_406120(void);

/* neverd.entry: 0x406130 */
int32_t sub_406130(void);

/* neverd.entry: 0x406160 */
void sub_406160(void);

/* neverd.entry: 0x406170 */
int32_t sub_406170(void);

/* neverd.entry: 0x406180 */
int32_t sub_406180(void);

/* neverd.entry: 0x4061A0 */
int32_t sub_4061A0(void);

/* neverd.entry: 0x4061B0 */
int32_t sub_4061B0(void);

/* neverd.entry: 0x4061C0 */
int32_t sub_4061C0(void);

/* neverd.entry: 0x4061D0 */
_Noreturn void sub_4061D0(int32_t arg0);

/* neverd.entry: 0x4061E0 */
int32_t sub_4061E0(void);

/* neverd.entry: 0x4061F0 */
int32_t sub_4061F0(void);

/* neverd.entry: 0x406240 */
int32_t sub_406240(void);

/* neverd.entry: 0x406250 */
int32_t sub_406250(void* arg0);

/* neverd.entry: 0x4062B0 */
int32_t sub_4062B0(void);

/* neverd.entry: 0x4062E0 */
int32_t sub_4062E0(void);

/* neverd.entry: 0x406310 */
void sub_406310(int32_t arg0);

/* neverd.entry: 0x406320 */
__attribute__((target("xsave")))
int32_t sub_406320(void);

/* neverd.entry: 0x406650 */
int32_t sub_406650(void);

/* neverd.entry: 0x40665C */
_Noreturn void sub_40665C(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x406662 */
int32_t sub_406662(void);

/* neverd.entry: 0x406668 */
int32_t sub_406668(void) {
    return (int32_t)_seh_longjmp_unwind4();
}

/* neverd.entry: 0x40666E */
/* sub_40666E jumps to the import _setjmp3 through _imp___setjmp3,
   which receives every argument passed here, the variadic ones too.
   C cannot pass those on: the stub is the import, and a call to it
   is a call to _setjmp3. */

/* neverd.entry: 0x406674 */
_Noreturn void sub_406674(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x40667A */
int32_t sub_40667A(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

/* neverd.entry: 0x406680 */
int32_t sub_406680(void);

/* neverd.entry: 0x406686 */
int32_t sub_406686(void);

/* neverd.entry: 0x40668C */
int32_t sub_40668C(void);

/* neverd.entry: 0x406692 */
int32_t sub_406692(void);

/* neverd.entry: 0x406698 */
int32_t sub_406698(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x40669E */
neverd_xmm_libm_sse2_exp_precise __attribute__((vectorcall)) sub_40669E(neverd_xmm_libm_sse2_exp_precise value);

/* neverd.entry: 0x4066A4 */
neverd_xmm_libm_sse2_log_precise __attribute__((vectorcall)) sub_4066A4(neverd_xmm_libm_sse2_log_precise value);

/* neverd.entry: 0x4066AA */
int32_t sub_4066AA(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4066B0 */
void sub_4066B0(int32_t arg0);

/* neverd.entry: 0x4066B6 */
void sub_4066B6(int32_t arg0);

/* neverd.entry: 0x4066BC */
int32_t sub_4066BC(int32_t arg0);

/* neverd.entry: 0x4066C2 */
int32_t sub_4066C2(void);

/* neverd.entry: 0x4066C8 */
int32_t sub_4066C8(void);

/* neverd.entry: 0x4066CE */
void sub_4066CE(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4066D4 */
int32_t sub_4066D4(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4066DA */
_Noreturn void sub_4066DA(int32_t arg0);

/* neverd.entry: 0x4066E0 */
_Noreturn void sub_4066E0(int32_t arg0);

/* neverd.entry: 0x4066E6 */
int32_t sub_4066E6(int32_t arg0);

/* neverd.entry: 0x4066EC */
int32_t sub_4066EC(void);

/* neverd.entry: 0x4066F2 */
int32_t sub_4066F2(void);

/* neverd.entry: 0x4066F8 */
void sub_4066F8(void);

/* neverd.entry: 0x4066FE */
void sub_4066FE(void);

/* neverd.entry: 0x406704 */
void sub_406704(int32_t arg0);

/* neverd.entry: 0x40670A */
int32_t sub_40670A(int32_t arg0);

/* neverd.entry: 0x406710 */
int32_t sub_406710(int32_t arg0);

/* neverd.entry: 0x406716 */
int32_t sub_406716(void);

/* neverd.entry: 0x40671C */
int32_t sub_40671C(int32_t arg0);

/* neverd.entry: 0x406722 */
int32_t sub_406722(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x406728 */
int32_t sub_406728(int32_t arg0);

/* neverd.entry: 0x40672E */
_Noreturn void sub_40672E(void);

/* neverd.entry: 0x406734 */
void sub_406734(int32_t arg0);

/* neverd.entry: 0x406740 */
int32_t sub_406740(int32_t arg0, int32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4067D0 */
void sub_4067D0(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4067D8 */
void sub_4067D8(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4067E5 */
int32_t sub_4067E5(int32_t arg0, void* arg1, int32_t arg2, int32_t arg3);

int _fltused;
void mainCRTStartup(void) { g_407000_bytes.w[46]=(uintptr_t)&_controlfp_s; unsigned val=sub_401530();fflush(0);ExitProcess(val); }
