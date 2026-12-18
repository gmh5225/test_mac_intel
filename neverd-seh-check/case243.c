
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

typedef union _LARGE_INTEGER _LARGE_INTEGER;
typedef struct _FILETIME _FILETIME;
typedef union _SLIST_HEADER _SLIST_HEADER;
typedef struct _EXCEPTION_POINTERS _EXCEPTION_POINTERS;
typedef struct _STARTUPINFOW _STARTUPINFOW;
typedef struct HINSTANCE__ HINSTANCE__;











#ifndef __cpuidex
extern void __cpuidex(int[4], int, int);
#endif

#define __int128 _BitInt(128)

// 23 types, from the program's local types.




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

struct _EXCEPTION_POINTERS;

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

#ifndef NEVERD_TYPE__SINGLE_LIST_ENTRY
#define NEVERD_TYPE__SINGLE_LIST_ENTRY
// _SINGLE_LIST_ENTRY: 0x4 (4) bytes
struct _SINGLE_LIST_ENTRY
{
    struct _SINGLE_LIST_ENTRY *Next;                            // 0x0
};
static_assert(sizeof(struct _SINGLE_LIST_ENTRY) == 0x4, "_SINGLE_LIST_ENTRY");
static_assert(offsetof(struct _SINGLE_LIST_ENTRY, Next) == 0x0, "_SINGLE_LIST_ENTRY.Next");
#endif

#ifndef NEVERD_TYPE_SLIST_ENTRY
#define NEVERD_TYPE_SLIST_ENTRY
typedef struct _SINGLE_LIST_ENTRY SLIST_ENTRY;
#endif

#ifndef NEVERD_TYPE_WORD
#define NEVERD_TYPE_WORD
typedef uint16_t WORD;
#endif

#ifndef NEVERD_TYPE__SLIST_HEADER
#define NEVERD_TYPE__SLIST_HEADER
// _SLIST_HEADER: 0x8 (8) bytes
union _SLIST_HEADER
{
    NEVERD_ALIGN8 uint64_t Alignment;                           // 0x0
    struct                                                      // 0x0
    {
        SLIST_ENTRY Next;                                       // 0x0
        WORD Depth;                                             // 0x4
        WORD Sequence;                                          // 0x6
    };
};
static_assert(sizeof(union _SLIST_HEADER) == 0x8, "_SLIST_HEADER");
static_assert(offsetof(union _SLIST_HEADER, Alignment) == 0x0, "_SLIST_HEADER.Alignment");
static_assert(offsetof(union _SLIST_HEADER, Next) == 0x0, "_SLIST_HEADER.Next");
static_assert(offsetof(union _SLIST_HEADER, Depth) == 0x4, "_SLIST_HEADER.Depth");
static_assert(offsetof(union _SLIST_HEADER, Sequence) == 0x6, "_SLIST_HEADER.Sequence");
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

#ifndef NEVERD_TYPE_LPWSTR
#define NEVERD_TYPE_LPWSTR
typedef uint16_t *LPWSTR;
#endif

#ifndef NEVERD_TYPE_BYTE
#define NEVERD_TYPE_BYTE
typedef uint8_t BYTE;
#endif

#ifndef NEVERD_TYPE_LPBYTE
#define NEVERD_TYPE_LPBYTE
typedef BYTE *LPBYTE;
#endif

#ifndef NEVERD_TYPE_HANDLE
#define NEVERD_TYPE_HANDLE
typedef void *HANDLE;
#endif

#ifndef NEVERD_TYPE__STARTUPINFOW
#define NEVERD_TYPE__STARTUPINFOW
// _STARTUPINFOW: 0x44 (68) bytes
struct _STARTUPINFOW
{
    DWORD cb;                                                   // 0x00
    LPWSTR lpReserved;                                          // 0x04
    LPWSTR lpDesktop;                                           // 0x08
    LPWSTR lpTitle;                                             // 0x0C
    DWORD dwX;                                                  // 0x10
    DWORD dwY;                                                  // 0x14
    DWORD dwXSize;                                              // 0x18
    DWORD dwYSize;                                              // 0x1C
    DWORD dwXCountChars;                                        // 0x20
    DWORD dwYCountChars;                                        // 0x24
    DWORD dwFillAttribute;                                      // 0x28
    DWORD dwFlags;                                              // 0x2C
    WORD wShowWindow;                                           // 0x30
    WORD cbReserved2;                                           // 0x32
    LPBYTE lpReserved2;                                         // 0x34
    HANDLE hStdInput;                                           // 0x38
    HANDLE hStdOutput;                                          // 0x3C
    HANDLE hStdError;                                           // 0x40
};
static_assert(sizeof(struct _STARTUPINFOW) == 0x44, "_STARTUPINFOW");
static_assert(offsetof(struct _STARTUPINFOW, cb) == 0x0, "_STARTUPINFOW.cb");
static_assert(offsetof(struct _STARTUPINFOW, lpReserved) == 0x4, "_STARTUPINFOW.lpReserved");
static_assert(offsetof(struct _STARTUPINFOW, lpDesktop) == 0x8, "_STARTUPINFOW.lpDesktop");
static_assert(offsetof(struct _STARTUPINFOW, lpTitle) == 0xC, "_STARTUPINFOW.lpTitle");
static_assert(offsetof(struct _STARTUPINFOW, dwX) == 0x10, "_STARTUPINFOW.dwX");
static_assert(offsetof(struct _STARTUPINFOW, dwY) == 0x14, "_STARTUPINFOW.dwY");
static_assert(offsetof(struct _STARTUPINFOW, dwXSize) == 0x18, "_STARTUPINFOW.dwXSize");
static_assert(offsetof(struct _STARTUPINFOW, dwYSize) == 0x1C, "_STARTUPINFOW.dwYSize");
static_assert(offsetof(struct _STARTUPINFOW, dwXCountChars) == 0x20, "_STARTUPINFOW.dwXCountChars");
static_assert(offsetof(struct _STARTUPINFOW, dwYCountChars) == 0x24, "_STARTUPINFOW.dwYCountChars");
static_assert(offsetof(struct _STARTUPINFOW, dwFillAttribute) == 0x28, "_STARTUPINFOW.dwFillAttribute");
static_assert(offsetof(struct _STARTUPINFOW, dwFlags) == 0x2C, "_STARTUPINFOW.dwFlags");
static_assert(offsetof(struct _STARTUPINFOW, wShowWindow) == 0x30, "_STARTUPINFOW.wShowWindow");
static_assert(offsetof(struct _STARTUPINFOW, cbReserved2) == 0x32, "_STARTUPINFOW.cbReserved2");
static_assert(offsetof(struct _STARTUPINFOW, lpReserved2) == 0x34, "_STARTUPINFOW.lpReserved2");
static_assert(offsetof(struct _STARTUPINFOW, hStdInput) == 0x38, "_STARTUPINFOW.hStdInput");
static_assert(offsetof(struct _STARTUPINFOW, hStdOutput) == 0x3C, "_STARTUPINFOW.hStdOutput");
static_assert(offsetof(struct _STARTUPINFOW, hStdError) == 0x40, "_STARTUPINFOW.hStdError");
#endif

#ifndef NEVERD_TYPE_WINBOOL
#define NEVERD_TYPE_WINBOOL
typedef int32_t WINBOOL;
#endif

#ifndef NEVERD_TYPE_ULONG_PTR
#define NEVERD_TYPE_ULONG_PTR
typedef uint32_t ULONG_PTR;
#endif

#ifndef NEVERD_TYPE_LPCWSTR
#define NEVERD_TYPE_LPCWSTR
typedef const uint16_t *LPCWSTR;
#endif

#ifndef NEVERD_TYPE_PSLIST_HEADER
#define NEVERD_TYPE_PSLIST_HEADER
typedef union _SLIST_HEADER *PSLIST_HEADER;
#endif

#ifndef NEVERD_TYPE_HINSTANCE
#define NEVERD_TYPE_HINSTANCE
typedef struct HINSTANCE__ *HINSTANCE;
#endif

#ifndef NEVERD_TYPE_HMODULE
#define NEVERD_TYPE_HMODULE
typedef HINSTANCE HMODULE;
#endif

#ifndef NEVERD_TYPE_LPFILETIME
#define NEVERD_TYPE_LPFILETIME
typedef struct _FILETIME *LPFILETIME;
#endif

#ifndef NEVERD_TYPE_PTOP_LEVEL_EXCEPTION_FILTER
#define NEVERD_TYPE_PTOP_LEVEL_EXCEPTION_FILTER
typedef int32_t (__stdcall *PTOP_LEVEL_EXCEPTION_FILTER)(struct _EXCEPTION_POINTERS *ExceptionInfo);
#endif

#ifndef NEVERD_TYPE_LPTOP_LEVEL_EXCEPTION_FILTER
#define NEVERD_TYPE_LPTOP_LEVEL_EXCEPTION_FILTER
typedef PTOP_LEVEL_EXCEPTION_FILTER LPTOP_LEVEL_EXCEPTION_FILTER;
#endif

#ifndef NEVERD_TYPE_LPSTARTUPINFOW
#define NEVERD_TYPE_LPSTARTUPINFOW
typedef struct _STARTUPINFOW *LPSTARTUPINFOW;
#endif


typedef struct _SINGLE_LIST_ENTRY _SINGLE_LIST_ENTRY;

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

/* EH view intrinsic: EBP supplied by the runtime to this unwind action:
 * the frame pointer of the parent invocation whose state it unwinds. */
extern uint32_t __neverd_x86_callback_ebp(uint32_t parent, uint32_t action);

int32_t sub_401000(int32_t, int32_t, void*);
void sub_401030(int32_t);
int32_t sub_401050(void*, void*, int32_t);
void sub_401090(int32_t, void*);
void sub_401120(int32_t, int32_t, void*);
int32_t sub_4011C0(int32_t, void*);
void sub_401280(int32_t, void*);
int32_t sub_401360(void*, void*);
int32_t sub_4013B0(void*, void*);
int32_t sub_401430(void*);
void sub_4014E0(void*);
int32_t sub_401590(int32_t);
double sub_4015A0(int32_t, int32_t);
int32_t sub_4015E0(void);
int32_t sub_4046F0(int32_t, int32_t);
int32_t sub_404710(void);
int32_t sub_404720(int32_t, int32_t, int32_t, int32_t);
int32_t sub_404750(int32_t, int32_t);
int32_t sub_404790(void);
void sub_4047B0(void*, void*);
void sub_4048B0(void*, void*);
void sub_4049B0(void*, void*);
void sub_404B10(void*, void*);
void sub_404C70(void*, void*);
void sub_404DC0(void*, void*);
void sub_404F10(void*, void*);
void sub_4050C0(void*, void*);
void sub_405270(void*, void*);
void sub_405420(void*, void*);
int32_t sub_4055D0(void);
void sub_405AE0(void*, void*);
int32_t sub_405BC0(void);
void sub_405CA0(void*);
int32_t sub_405D40(void);
void sub_405E50(void*);
int32_t sub_405F40(void*);
void sub_406130(void*);
void sub_406530(void*);
int32_t sub_406890(void);
_Noreturn void sub_406BD0(int32_t);
int32_t sub_406BF0(int32_t, void*);
int32_t sub_406D30(void);
int32_t sub_406E00(void*);
int32_t sub_406E20(int32_t, int32_t);
int32_t sub_406E50(int32_t);
void sub_406E70(int32_t);
int32_t sub_406EC0(void*, int32_t);
int32_t sub_406EF0(void);
int32_t sub_406FA0(void);
int32_t sub_406FB0(void);
int32_t sub_406FF0(void);
void sub_4072C0(int32_t);
int32_t sub_4072D0(void*, int32_t);
int32_t sub_407370(void);
int8_t sub_407510(int32_t);
int8_t sub_407550(int32_t);
int8_t sub_407600(int32_t);
int32_t sub_4076E0(int32_t);
int8_t sub_407700(int32_t, int32_t);
int32_t sub_4077A0(int32_t);
int32_t sub_407840(void);
int32_t sub_4078F0(void);
int32_t sub_407900(void);
int32_t sub_407910(void);
int32_t sub_407920(void);
int32_t sub_407930(void);
int32_t sub_407940(void);
void sub_407950(void);
int8_t sub_407970(void);
int32_t sub_407980(void);
void sub_4079B0(void);
void sub_4079C0(void);
int32_t sub_4079D0(void);
int32_t sub_4079E0(void);
int32_t sub_407A00(void);
int32_t sub_407A10(void);
int32_t sub_407A20(void);
_Noreturn void sub_407A30(int32_t);
int32_t sub_407A80(void);
int32_t sub_407A90(void);
int32_t sub_407AA0(void);
int32_t sub_407AF0(void);
int32_t sub_407B00(void);
int32_t sub_407B10(void*);
int32_t sub_407B80(void);
int32_t sub_407BB0(void);
void sub_407BE0(void);
void sub_407EC0(int32_t);
int32_t sub_407ED0(void);
int32_t sub_408200(void);
int32_t sub_408218(void);
int32_t sub_408230(void);
int32_t sub_408350(int32_t, int32_t);
int8_t sub_4083E0(void);
int8_t sub_408410(void);
void sub_408440(void);
void sub_408448(void);
int32_t sub_408455(int32_t, void*, int32_t, int32_t);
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
extern void __std_type_info_destroy_list(void *);
extern int32_t __stdio_common_vfprintf(uint64_t, FILE *, const char *, _locale_t, char *);
extern void _c_exit(void);
extern void _cexit(void);
extern int32_t _configthreadlocale(int32_t);
extern int32_t _configure_narrow_argv(enum _crt_argv_mode);
extern int32_t _controlfp_s(uint32_t *, uint32_t, uint32_t);
extern int32_t _crt_at_quick_exit(void (*)(void));
extern int32_t _crt_atexit(void (*)(void));
extern int _except_handler4_common();
extern int32_t _execute_onexit_table(struct _onexit_table_t *);
extern char **_get_initial_narrow_environment(void);
extern __attribute__((stdcall)) __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) _imp__GetCurrentProcessId();
extern __attribute__((stdcall)) __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) _imp__GetCurrentThreadId();
extern __attribute__((stdcall)) HINSTANCE__* _imp__GetModuleHandleW(uint16_t* lpModuleName);
extern __attribute__((stdcall)) void _imp__GetStartupInfoW(_STARTUPINFOW* lpStartupInfo);
extern __attribute__((stdcall)) void _imp__GetSystemTimeAsFileTime(_FILETIME* lpSystemTimeAsFileTime);
extern __attribute__((stdcall)) void _imp__InitializeSListHead(_SLIST_HEADER* ListHead);
extern __attribute__((stdcall)) int32_t _imp__IsProcessorFeaturePresent(__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) ProcessorFeature);
extern __attribute__((stdcall)) int32_t _imp__QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
extern __attribute__((stdcall)) void _imp__RaiseException(__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) dwExceptionCode, __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) dwExceptionFlags, __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) nNumberOfArguments, __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))* lpArguments);
extern __attribute__((stdcall)) __typeof__(__builtin_choose_expr(sizeof(long) == 4, (long)0, (int32_t)0)) (__attribute__((stdcall)) *_imp__SetUnhandledExceptionFilter(__typeof__(__builtin_choose_expr(sizeof(long) == 4, (long)0, (int32_t)0)) (__attribute__((stdcall)) *lpTopLevelExceptionFilter)(struct _EXCEPTION_POINTERS*)))(struct _EXCEPTION_POINTERS*);
extern int32_t _initialize_narrow_environment(void);
extern int32_t _initialize_onexit_table(struct _onexit_table_t *);
extern void _initterm(void (**)(void), void (**)(void));
extern int32_t _initterm_e(int32_t (**)(void), int32_t (**)(void));
extern int _local_unwind4();
extern void _longjmpex(int32_t *, int32_t) __attribute__((noreturn));
extern int32_t _register_onexit_function(struct _onexit_table_t *, int32_t (*)(void));
extern void _register_thread_local_exe_atexit_callback(_tls_callback_type);
extern int32_t _seh_filter_dll(unsigned long, struct _EXCEPTION_POINTERS *);
extern int32_t _seh_filter_exe(unsigned long, struct _EXCEPTION_POINTERS *);
extern int _seh_longjmp_unwind4();
extern void _set_app_type(enum _crt_app_type);
extern int32_t _set_fmode(int32_t);
extern int32_t _set_new_mode(int32_t);
extern __attribute__((returns_twice)) int32_t _setjmp3(int32_t *, int32_t, ...);
extern void terminate(void) __attribute__((noreturn));

extern unsigned char __ImageBase[];
union g_406D10_bytes_words { uintptr_t w[8]; unsigned char b[32]; };
extern union g_406D10_bytes_words g_406D10_bytes;
union g_409000_bytes_words { uintptr_t w[1683]; unsigned char b[6732]; };
extern union g_409000_bytes_words g_409000_bytes;
union g_40B000_bytes_words { uintptr_t w[1196]; unsigned char b[4784]; };
extern union g_40B000_bytes_words g_40B000_bytes;
/* neverd.image: 0x406D10 .. 0x406D30 */
union g_406D10_bytes_words g_406D10_bytes = { .w = { 0x406C67u, 0x406C7Du, 0x406C86u, 0x406C9Cu, 0x406CB2u, 0x406CC8u, 0xCCCCCCCCu, 0xCCCCCCCCu } };
/* neverd.image: 0x409000 .. 0x40AA4C */
union g_409000_bytes_words g_409000_bytes = { .w = {
  0xA560u, 0xAA1Cu, 0xAA0Au, 0xA9ECu, 0xA9D6u, 0xA9BCu, 0xA9A6u, 0xA990u,
  0xA976u, 0xAA30u, 0, 0xA656u, 0xA674u, 0xA5DAu, 0xA640u, 0xA620u,
  0xA580u, 0xA5F0u, 0xA5B8u, 0xA5A0u, 0xA58Eu, 0xA5C4u, 0xA606u, 0,
  0xA8CAu, 0xA818u, 0, 0xA802u, 0, 0xA6FAu, 0xA6D2u, 0xA6CCu,
  0, 0xA7C0u, 0xA7CAu, 0xA7D4u, 0xA786u, 0xA74Au, 0xA778u, 0xA6EAu,
  0xA84Au, 0xA866u, 0xA882u, 0xA89Au, 0xA8A8u, 0xA8BEu, 0xA728u, 0xA7A4u,
  0xA838u, 0xA78Eu, 0xA6D8u, 0xA76Cu, 0xA6BCu, 0xA70Eu, 0xA7B2u, 0,
  0xA828u, 0xA6A2u, 0xA690u, 0xA796u, 0, 0x407BE0u, 0x407BE0u, 0,
  0, 0x406FB0u, 0, 0, 0x406EF0u, 0x406FA0u, 0, 0,
  0, 0, 0, 0, 0, 0x3FF00000u, 0, 0x40000000u,
  0xD33972Bu, 0x7E444ECDu, 0x656D6F73u, 0x6E696874u, 0x61662067u, 0x64656C69u, 0xA21u, 0x20776F68u,
  0x20646964u, 0x20756F79u, 0x20746567u, 0x65726568u, 0xA3Fu, 0x74616877u, 0xA3F213Fu, 0,
  0x20746F6Eu, 0x72726F63u, 0xA746365u, 0, 0x6F727265u, 0xA2172u, (uintptr_t)&g_409000_bytes.b[832], 0x406EC0u,
  0xC0u, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, (uintptr_t)&g_40B000_bytes.b[4544],
  (uintptr_t)&g_409000_bytes.b[904], 0x2u, (uintptr_t)&g_409000_bytes.b[244], 0, 0, 0, 0x100u, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  (uintptr_t)&g_409000_bytes.b[912], 0, 0, 0, 0, 0, (uintptr_t)&g_409000_bytes.b[252], 0,
  0, 0xF203E656u, 0, 0xDu, 0x2FCu, 0x9410u, 0x7E10u, 0,
  0xF203E656u, 0, 0x10u, 0x24u, 0x970Cu, 0x810Cu, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, (uintptr_t)&g_40B000_bytes.b[4656], (uintptr_t)&g_409000_bytes.b[852], 0, 0, 0x1u,
  (uintptr_t)&g_409000_bytes.b[868], (uintptr_t)&g_409000_bytes.b[876], 0, (uintptr_t)&g_40B000_bytes.b[4656], 0, 0, 0xFFFFFFFFu, 0,
  0x40u, (uintptr_t)&g_409000_bytes.b[852], 0x6E80u, 0x8455u, 0x18u, 0x80038003u, 0x93A8u, 0x58u,
  0x9400u, 0x10u, 0x7BF6u, 0x7C06u, 0x7C9Cu, 0x7CB3u, 0x7CEDu, 0x7D14u,
  0x7E1Eu, 0x7E5Fu, 0x7EA0u, 0x7F07u, 0x7F46u, 0x7FC7u, 0x800Cu, 0x803Bu,
  0x80CCu, 0x80CFu, 0x80D2u, 0x80D5u, 0x8139u, 0x813Cu, 0x81A3u, 0x81A6u,
  0x6E70u, 0x139Cu, 0x8350u, 0xF0u, 0, 0x1000u, 0x7440u, 0x7865742Eu,
  0x6E6D2474u, 0, 0x8440u, 0x3Cu, 0x7865742Eu, 0x782474u, 0x9000u, 0xF4u,
  0x6164692Eu, 0x35246174u, 0, 0x90F4u, 0xCu, 0x6330302Eu, 0x6766u, 0x9100u,
  0x4u, 0x5452432Eu, 0x41435824u, 0, 0x9104u, 0x4u, 0x5452432Eu, 0x41435824u,
  0x41u, 0x9108u, 0x4u, 0x5452432Eu, 0x5A435824u, 0, 0x910Cu, 0x4u,
  0x5452432Eu, 0x41495824u, 0, 0x9110u, 0x4u, 0x5452432Eu, 0x41495824u, 0x41u,
  0x9114u, 0x4u, 0x5452432Eu, 0x41495824u, 0x43u, 0x9118u, 0x4u, 0x5452432Eu,
  0x5A495824u, 0, 0x911Cu, 0x4u, 0x5452432Eu, 0x41505824u, 0, 0x9120u,
  0x4u, 0x5452432Eu, 0x5A505824u, 0, 0x9124u, 0x4u, 0x5452432Eu, 0x41545824u,
  0, 0x9128u, 0x8u, 0x5452432Eu, 0x5A545824u, 0, 0x9130u, 0x190u,
  0x6164722Eu, 0x6174u, 0x92C0u, 0x40u, 0x6164722Eu, 0x43246174u, 0x47747361u, 0x64726175u,
  0x61746656u, 0x73656C62u, 0x41u, 0x9300u, 0x40u, 0x6164722Eu, 0x43246174u, 0x47747361u,
  0x64726175u, 0x61746656u, 0x73656C62u, 0x43u, 0x9340u, 0x48u, 0x6164722Eu, 0x72246174u,
  0, 0x9388u, 0x8u, 0x6164722Eu, 0x73246174u, 0x74616478u, 0x61u, 0x9390u,
  0x80u, 0x6164722Eu, 0x76246174u, 0x6D746C6Fu, 0x64u, 0x9410u, 0x320u, 0x6164722Eu,
  0x7A246174u, 0x62647A7Au, 0x67u, 0x9730u, 0x4u, 0x6374722Eu, 0x41414924u, 0,
  0x9734u, 0x4u, 0x6374722Eu, 0x5A5A4924u, 0, 0x9738u, 0x4u, 0x6374722Eu,
  0x41415424u, 0, 0x973Cu, 0x4u, 0x6374722Eu, 0x5A5A5424u, 0, 0x9740u,
  0xC8Cu, 0x6164782Eu, 0x78246174u, 0, 0xA3CCu, 0x8Cu, 0x6164692Eu, 0x32246174u,
  0, 0xA458u, 0x14u, 0x6164692Eu, 0x33246174u, 0, 0xA46Cu, 0xF4u,
  0x6164692Eu, 0x34246174u, 0, 0xA560u, 0x4ECu, 0x6164692Eu, 0x36246174u, 0,
  0xB000u, 0x1224u, 0x7461642Eu, 0x61u, 0xC224u, 0xCu, 0x7461642Eu, 0x722461u,
  0xC230u, 0x18u, 0x7461642Eu, 0x73722461u, 0, 0xC248u, 0x68u, 0x7373622Eu,
  0, 0xD000u, 0x60u, 0x7273722Eu, 0x31302463u, 0, 0xD060u, 0x180u,
  0x7273722Eu, 0x32302463u, 0, 0x20u, 0x65A1CC0Fu, 0x9ECA21A2u, 0x6018FA71u, 0xD0DFB2F6u,
  0x4806AF6Cu, 0x368934A6u, 0xDD979CC2u, 0xF203E656u, 0, 0, 0, 0,
  0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0x401492u, 0x4014A3u, 0,
  0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0, 0x401185u, 0,
  0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0, 0x4010EFu, 0,
  0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0, 0x401570u, 0,
  0, 0x40153Cu, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0,
  0x401336u, 0, 0x4012D6u, 0x4012FCu, 0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0,
  0xFFFFFFFEu, 0, 0x401247u, 0, 0, 0x40122Bu, 0xFFFFFFE4u, 0,
  0xFFFFFECCu, 0, 0xFFFFFFFEu, 0, 0x401694u, 0xFFFFFFFEu, 0x4016FCu, 0x401700u,
  0xFFFFFFFEu, 0x40177Au, 0x40177Eu, 0xFFFFFFFEu, 0x4017F8u, 0x4017FCu, 0xFFFFFFFEu, 0x401873u,
  0x401877u, 0xFFFFFFFEu, 0x40192Fu, 0x401933u, 0x5u, 0, 0x401912u, 0xFFFFFFFEu,
  0x4019EEu, 0x4019F2u, 0x7u, 0, 0x4019D1u, 0xFFFFFFFEu, 0x401A6Du, 0x401A9Au,
  0xFFFFFFFEu, 0x401B14u, 0x401B41u, 0xFFFFFFFEu, 0x401BB1u, 0x401BE7u, 0xFFFFFFFEu, 0x401C5Au,
  0x401C90u, 0xFFFFFFFEu, 0x401CFFu, 0x401D35u, 0xFFFFFFFEu, 0x401D5Du, 0x401D90u, 0xFFFFFFFEu,
  0x401E31u, 0x401E67u, 0xFFFFFFFEu, 0x401E8Fu, 0x401EC2u, 0xFFFFFFFEu, 0, 0x401FD1u,
  0x11u, 0x401F63u, 0x401F99u, 0xFFFFFFFEu, 0, 0x40206Fu, 0x13u, 0,
  0x40203Du, 0xFFFFFFFEu, 0, 0x402142u, 0x15u, 0, 0x402129u, 0x16u,
  0x4020EBu, 0x4020F1u, 0xFFFFFFFEu, 0, 0x4021D4u, 0x18u, 0, 0x4021AEu,
  0xFFFFFFFEu, 0, 0x402249u, 0xFFFFFFFEu, 0, 0x4022B9u, 0xFFFFFFFEu, 0,
  0x4023BDu, 0xFFFFFFFEu, 0, 0x402466u, 0xFFFFFFFEu, 0x402542u, 0x402548u, 0x1Eu,
  0, 0x402522u, 0xFFFFFFFEu, 0x402663u, 0x402669u, 0x20u, 0, 0x40264Fu,
  0x21u, 0, 0x40262Au, 0x22u, 0, 0x402611u, 0xFFFFFFFEu, 0x402755u,
  0x40275Bu, 0x24u, 0, 0x402741u, 0x25u, 0, 0x402728u, 0xFFFFFFFEu,
  0x402874u, 0x40287Au, 0x27u, 0, 0x402860u, 0x28u, 0, 0x40283Bu,
  0x29u, 0, 0x402822u, 0xFFFFFFFEu, 0x40292Fu, 0x402935u, 0x2Bu, 0x402901u,
  0x402912u, 0xFFFFFFFEu, 0x4029B3u, 0x4029E9u, 0xFFFFFFFEu, 0x402A97u, 0x402A9Du, 0xFFFFFFFEu,
  0, 0x402B4Du, 0xFFFFFFFEu, 0x402C1Bu, 0x402C21u, 0x30u, 0x402BEFu, 0x402BF5u,
  0xFFFFFFFEu, 0, 0x402D02u, 0x32u, 0, 0x402CE0u, 0xFFFFFFFEu, 0,
  0x402D94u, 0xFFFFFFFEu, 0, 0x402E6Fu, 0x35u, 0, 0x402E34u, 0xFFFFFFFEu,
  0, 0x402F2Bu, 0x37u, 0, 0x402F09u, 0xFFFFFFFEu, 0x402FC6u, 0x402FCCu,
  0xFFFFFFFEu, 0, 0x40307Cu, 0xFFFFFFFEu, 0x40314Au, 0x403150u, 0x3Bu, 0x40311Eu,
  0x403124u, 0xFFFFFFFEu, 0, 0x403231u, 0x3Du, 0, 0x40320Fu, 0xFFFFFFFEu,
  0, 0x4032C3u, 0xFFFFFFFEu, 0, 0x40339Eu, 0x40u, 0, 0x403363u,
  0xFFFFFFFEu, 0, 0x40345Au, 0x42u, 0, 0x403438u, 0xFFFFFFFEu, 0x40350Cu,
  0x403512u, 0xFFFFFFFEu, 0, 0x4035D7u, 0xFFFFFFFEu, 0x4036BCu, 0x4036C2u, 0x46u,
  0x403690u, 0x403696u, 0xFFFFFFFEu, 0, 0x4037B4u, 0x48u, 0, 0x403792u,
  0xFFFFFFFEu, 0, 0x403858u, 0xFFFFFFFEu, 0, 0x403947u, 0x4Bu, 0,
  0x40390Cu, 0xFFFFFFFEu, 0, 0x403A15u, 0x4Du, 0, 0x4039F3u, 0xFFFFFFFEu,
  0, 0x403AB9u, 0xFFFFFFFEu, 0, 0x403B70u, 0xFFFFFFFEu, 0, 0x403C12u,
  0xFFFFFFFEu, 0, 0x403D16u, 0x52u, 0, 0x403CC3u, 0xFFFFFFFEu, 0,
  0x403E09u, 0x54u, 0, 0x403DC7u, 0xFFFFFFFEu, 0x403E83u, 0x403E87u, 0xFFFFFFFEu,
  0, 0x403EBEu, 0xFFFFFFFEu, 0, 0x403F46u, 0xFFFFFFFEu, 0, 0x403F83u,
  0xFFFFFFFEu, 0x404018u, 0x40401Cu, 0xFFFFFFFEu, 0x40404Cu, 0x404053u, 0xFFFFFFFEu, 0x404100u,
  0x404106u, 0x5Cu, 0x4040CBu, 0x4040D1u, 0xFFFFFFFEu, 0x404210u, 0x404216u, 0x5Eu,
  0x4041EDu, 0x4041F3u, 0xFFFFFFFEu, 0x4042C7u, 0x4042CDu, 0x60u, 0, 0x4042A1u,
  0xFFFFFFFEu, 0x40437Au, 0x404380u, 0x62u, 0, 0x404354u, 0xFFFFFFFEu, 0x404421u,
  0x404427u, 0x64u, 0, 0x4043F5u, 0xFFFFFFFEu, 0x4044E0u, 0x4044E6u, 0x66u,
  0, 0x4044B4u, 0xFFFFFFFEu, 0x4045ABu, 0x4045B1u, 0x68u, 0, 0x40455Au,
  0x68u, 0, 0x404578u, 0xFFFFFFFEu, 0x40467Cu, 0x404682u, 0x6Bu, 0,
  0x404628u, 0x6Bu, 0, 0x404646u, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0,
  0xFFFFFFFEu, 0x404952u, 0x40497Bu, 0, 0, 0x40491Au, 0xFFFFFFFEu, 0,
  0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0x40484Eu, 0x404878u, 0, 0, 0x40481Au,
  0xFFFFFFFEu, 0, 0xFFFFFFCCu, 0, 0xFFFFFFFEu, 0x404EBDu, 0x404EE6u, 0,
  0, 0x404E78u, 0x1u, 0, 0x404E38u, 0, 0xFFFFFFFEu, 0,
  0xFFFFFFCCu, 0, 0xFFFFFFFEu, 0x404D68u, 0x404D92u, 0, 0, 0x404D28u,
  0x1u, 0, 0x404CE8u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFCCu, 0,
  0xFFFFFFFEu, 0x404C1Du, 0x404C46u, 0, 0, 0x404BE3u, 0x1u, 0,
  0x404B88u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFCCu, 0, 0xFFFFFFFEu, 0x404AB7u,
  0x404AE1u, 0, 0, 0x404A83u, 0x1u, 0, 0x404A28u, 0,
  0xFFFFFFFEu, 0, 0xFFFFFFC8u, 0, 0xFFFFFFFEu, 0x40557Au, 0x4055A3u, 0,
  0, 0x40553Au, 0x1u, 0x4054E5u, 0x40550Eu, 0x2u, 0, 0x40549Fu,
  0xFFFFFFFEu, 0, 0xFFFFFFC8u, 0, 0xFFFFFFFEu, 0x4053C6u, 0x4053EFu, 0,
  0, 0x405386u, 0x1u, 0x405330u, 0x40535Au, 0x2u, 0, 0x4052EFu,
  0xFFFFFFFEu, 0, 0xFFFFFFC8u, 0, 0xFFFFFFFEu, 0x40521Au, 0x405243u, 0,
  0, 0x4051D5u, 0x1u, 0x405180u, 0x4051A9u, 0x2u, 0, 0x40513Fu,
  0xFFFFFFFEu, 0, 0xFFFFFFC8u, 0, 0xFFFFFFFEu, 0x405065u, 0x40508Fu, 0,
  0, 0x405025u, 0x1u, 0x404FD0u, 0x404FF9u, 0x2u, 0, 0x404F8Fu,
  0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0x40563Eu, 0x405644u, 0xFFFFFFFEu,
  0x4056B5u, 0x4056BBu, 0xFFFFFFFEu, 0x40572Cu, 0x405732u, 0xFFFFFFFEu, 0x4057A3u, 0x4057A9u,
  0xFFFFFFFEu, 0x40581Au, 0x405820u, 0xFFFFFFFEu, 0x405891u, 0x405897u, 0xFFFFFFFEu, 0x405908u,
  0x40590Eu, 0xFFFFFFFEu, 0x40597Fu, 0x405985u, 0xFFFFFFFEu, 0x4059F6u, 0x4059FCu, 0xFFFFFFFEu,
  0x405A6Du, 0x405A73u, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0x4068FEu,
  0x406911u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0,
  0x405D1Eu, 0, 0x405CF7u, 0x405CFDu, 0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0,
  0xFFFFFFFEu, 0, 0x405C80u, 0, 0, 0x405C65u, 0xFFFFFFFEu, 0,
  0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0, 0x405F12u, 0, 0x405EB5u, 0x405EBBu,
  0, 0, 0x405EE8u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0,
  0xFFFFFFFEu, 0, 0x405E2Cu, 0, 0x405E05u, 0x405E0Bu, 0x1u, 0,
  0x405DEFu, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0x405B83u,
  0x405BA0u, 0, 0, 0x405B6Cu, 0x1u, 0, 0x405B43u, 0,
  0xFFFFFFFEu, 0, 0xFFFFFFC4u, 0, 0xFFFFFFFEu, 0x406831u, 0x40685Au, 0,
  0, 0x406807u, 0x1u, 0, 0x4067C3u, 0x2u, 0, 0x40679Au,
  0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0, 0x406108u, 0,
  0x4060D0u, 0x4060D6u, 0x1u, 0, 0x4060A2u, 0x2u, 0x406069u, 0x40606Fu,
  0x3u, 0, 0x40603Bu, 0x4u, 0x405FFCu, 0x406002u, 0xFFFFFFFEu, 0,
  0xFFFFFFB8u, 0, 0xFFFFFFFEu, 0, 0x4064F5u, 0, 0x40643Cu, 0x406465u,
  0x1u, 0x4063F0u, 0x406419u, 0x2u, 0, 0x4063C6u, 0x3u, 0,
  0x40636Bu, 0x4u, 0, 0x406342u, 0, 0, 0x4064ADu, 0,
  0xFFFFFFFEu, 0, 0xFFFFFFD4u, 0, 0xFFFFFFFEu, 0, 0x40627Fu, 0,
  0x406258u, 0x40625Eu, 0x1u, 0, 0x406241u, 0x2u, 0x40621Au, 0x406220u,
  0x3u, 0, 0x406203u, 0x4u, 0x4061AAu, 0x4061B0u, 0x4u, 0,
  0x4061E0u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0, 0xFFFFFFFEu, 0,
  0x4066D9u, 0, 0x4066B2u, 0x4066B8u, 0x1u, 0x406699u, 0x40669Fu, 0x2u,
  0x406680u, 0x406686u, 0x3u, 0x406654u, 0x406664u, 0x4u, 0x406628u, 0x406638u,
  0x5u, 0x4065F5u, 0x406608u, 0x6u, 0x4065B8u, 0x4065E2u, 0xFFFFFFFFu, 0x408440u,
  0, 0x408448u, 0x19930522u, 0x2u, (uintptr_t)&g_409000_bytes.b[4856], 0, 0, 0,
  0, 0, 0, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD0u, 0,
  0xFFFFFFFEu, 0x406CE6u, 0x406CECu, 0, 0, 0x406C4Fu, 0, 0,
  0, (uintptr_t)&g_409000_bytes.b[4968], 0x1u, (uintptr_t)&g_409000_bytes.b[4976], 0x1u, (uintptr_t)&g_40B000_bytes.b[4644], 0, 0xFFFFFFFFu,
  0, 0x4u, 0, 0, 0xFFFFFFFEu, 0, 0xFFFFFFCCu, 0,
  0xFFFFFFFEu, 0x407173u, 0x407188u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0,
  0xFFFFFFFEu, 0x4076A2u, 0x4076B5u, 0xA46Cu, 0, 0, 0xA572u, 0x9000u,
  0xA498u, 0, 0, 0xA67Eu, 0x902Cu, 0xA54Cu, 0, 0,
  0xA8D2u, 0x90E0u, 0xA4F0u, 0, 0, 0xA8F2u, 0x9084u, 0xA4E0u,
  0, 0, 0xA914u, 0x9074u, 0xA4D8u, 0, 0, 0xA934u,
  0x906Cu, 0xA4CCu, 0, 0, 0xA956u, 0x9060u, 0, 0,
  0, 0, 0, 0xA560u, 0xAA1Cu, 0xAA0Au, 0xA9ECu, 0xA9D6u,
  0xA9BCu, 0xA9A6u, 0xA990u, 0xA976u, 0xAA30u, 0, 0xA656u, 0xA674u,
  0xA5DAu, 0xA640u, 0xA620u, 0xA580u, 0xA5F0u, 0xA5B8u, 0xA5A0u, 0xA58Eu,
  0xA5C4u, 0xA606u, 0, 0xA8CAu, 0xA818u, 0, 0xA802u, 0,
  0xA6FAu, 0xA6D2u, 0xA6CCu, 0, 0xA7C0u, 0xA7CAu, 0xA7D4u, 0xA786u,
  0xA74Au, 0xA778u, 0xA6EAu, 0xA84Au, 0xA866u, 0xA882u, 0xA89Au, 0xA8A8u,
  0xA8BEu, 0xA728u, 0xA7A4u, 0xA838u, 0xA78Eu, 0xA6D8u, 0xA76Cu, 0xA6BCu,
  0xA70Eu, 0xA7B2u, 0, 0xA828u, 0xA6A2u, 0xA690u, 0xA796u, 0,
  0x61520494u, 0x45657369u, 0x70656378u, 0x6E6F6974u, 0x454B0000u, 0x4C454E52u, 0x642E3233u, 0x6C6Cu,
  0x6C5F003Cu, 0x6A676E6Fu, 0x7865706Du, 0x3B0000u, 0x636F6C5Fu, 0x755F6C61u, 0x6E69776Eu, 0x3464u,
  0x735F003Fu, 0x6C5F6865u, 0x6A676E6Fu, 0x755F706Du, 0x6E69776Eu, 0x3464u, 0x735F0042u, 0x6D6A7465u,
  0x3370u, 0x435F0001u, 0x68547878u, 0x45776F72u, 0x70656378u, 0x6E6F6974u, 0x100000u, 0x78435F5Fu,
  0x61724678u, 0x6148656Du, 0x656C646Eu, 0x3372u, 0x5F5F0011u, 0x4C787843u, 0x6A676E6Fu, 0x6E55706Du,
  0x646E6977u, 0x350000u, 0x6378655Fu, 0x5F747065u, 0x646E6168u, 0x3472656Cu, 0x6D6F635Fu, 0x6E6F6Du,
  0x5F5F0025u, 0x5F647473u, 0x65707974u, 0x666E695Fu, 0x65645F6Fu, 0x6F727473u, 0x696C5F79u, 0x7473u,
  0x5F5F001Cu, 0x72727563u, 0x5F746E65u, 0x65637865u, 0x6F697470u, 0x1D006Eu, 0x75635F5Fu, 0x6E657272u,
  0x78655F74u, 0x74706563u, 0x5F6E6F69u, 0x746E6F63u, 0x747865u, 0x656D0048u, 0x7465736Du, 0x43560000u,
  0x544E5552u, 0x31454D49u, 0x642E3034u, 0x6C6Cu, 0x5F5F0000u, 0x74726361u, 0x626F695Fu, 0x6E75665Fu,
  0x30063u, 0x74735F5Fu, 0x5F6F6964u, 0x6D6D6F63u, 0x765F6E6Fu, 0x69727066u, 0x66746Eu, 0x635F001Du,
  0x72746E6Fu, 0x70666C6Fu, 0x735Fu, 0x786500D5u, 0xFA0070u, 0x676F6Cu, 0x735F0042u, 0x665F6865u,
  0x65746C69u, 0x78655F72u, 0x440065u, 0x7465735Fu, 0x7070615Fu, 0x7079745Fu, 0x2E0065u, 0x65735F5Fu,
  0x65737574u, 0x74616D72u, 0x72726568u, 0x190000u, 0x6E6F635Fu, 0x75676966u, 0x6E5F6572u, 0x6F727261u,
  0x72615F77u, 0x7667u, 0x695F0035u, 0x6974696Eu, 0x7A696C61u, 0x616E5F65u, 0x776F7272u, 0x766E655Fu,
  0x6E6F7269u, 0x746E656Du, 0x2A0000u, 0x7465675Fu, 0x696E695Fu, 0x6C616974u, 0x72616E5Fu, 0x5F776F72u,
  0x69766E65u, 0x6D6E6F72u, 0x746E65u, 0x695F0038u, 0x7474696Eu, 0x6D7265u, 0x695F0039u, 0x7474696Eu,
  0x5F6D7265u, 0x580065u, 0x74697865u, 0x250000u, 0x6978655Fu, 0x540074u, 0x7465735Fu, 0x6F6D665Fu,
  0x6564u, 0x5F5F0005u, 0x5F5F5F70u, 0x63677261u, 0x60000u, 0x5F705F5Fu, 0x72615F5Fu, 0x7667u,
  0x635F0017u, 0x74697865u, 0x160000u, 0x655F635Fu, 0x746978u, 0x725F003Fu, 0x73696765u, 0x5F726574u,
  0x65726874u, 0x6C5F6461u, 0x6C61636Fu, 0x6578655Fu, 0x6574615Fu, 0x5F746978u, 0x6C6C6163u, 0x6B636162u,
  0x80000u, 0x6E6F635Fu, 0x74676966u, 0x61657268u, 0x636F6C64u, 0x656C61u, 0x735F0016u, 0x6E5F7465u,
  0x6D5F7765u, 0x65646Fu, 0x5F5F0001u, 0x635F5F70u, 0x6F6D6D6Fu, 0x6564u, 0x735F0041u, 0x665F6865u,
  0x65746C69u, 0x6C645F72u, 0x36006Cu, 0x696E695Fu, 0x6C616974u, 0x5F657A69u, 0x78656E6Fu, 0x745F7469u,
  0x656C6261u, 0x3E0000u, 0x6765725Fu, 0x65747369u, 0x6E6F5F72u, 0x74697865u, 0x6E75665Fu, 0x6F697463u,
  0x24006Eu, 0x6578655Fu, 0x65747563u, 0x656E6F5Fu, 0x5F746978u, 0x6C626174u, 0x1F0065u, 0x7472635Fu,
  0x6574615Fu, 0x746978u, 0x635F001Eu, 0x615F7472u, 0x75715F74u, 0x5F6B6369u, 0x74697865u, 0x6A0000u,
  0x6D726574u, 0x74616E69u, 0x180065u, 0x65657266u, 0x70610000u, 0x736D2D69u, 0x6E69772Du, 0x7472632Du,
  0x6474732Du, 0x6C2D6F69u, 0x2D312D31u, 0x6C642E30u, 0x7061006Cu, 0x736D2D69u, 0x6E69772Du, 0x7472632Du,
  0x6E75722Du, 0x656D6974u, 0x2D316C2Du, 0x2E302D31u, 0x6C6C64u, 0x2D697061u, 0x772D736Du, 0x632D6E69u,
  0x6D2D7472u, 0x2D687461u, 0x312D316Cu, 0x642E302Du, 0x6C6Cu, 0x2D697061u, 0x772D736Du, 0x632D6E69u,
  0x6C2D7472u, 0x6C61636Fu, 0x316C2D65u, 0x302D312Du, 0x6C6C642Eu, 0x70610000u, 0x736D2D69u, 0x6E69772Du,
  0x7472632Du, 0x6165682Du, 0x316C2D70u, 0x302D312Du, 0x6C6C642Eu, 0x47E0000u, 0x72657551u, 0x72655079u,
  0x6D726F66u, 0x65636E61u, 0x6E756F43u, 0x726574u, 0x6547023Cu, 0x72754374u, 0x746E6572u, 0x636F7250u,
  0x49737365u, 0x2400064u, 0x43746547u, 0x65727275u, 0x6854746Eu, 0x64616572u, 0x6449u, 0x65470313u,
  0x73795374u, 0x546D6574u, 0x41656D69u, 0x6C694673u, 0x6D695465u, 0x3910065u, 0x74696E49u, 0x696C6169u,
  0x4C53657Au, 0x48747369u, 0x646165u, 0x655305A8u, 0x686E5574u, 0x6C646E61u, 0x78456465u, 0x74706563u,
  0x466E6F69u, 0x65746C69u, 0x2FA0072u, 0x53746547u, 0x74726174u, 0x6E497075u, 0x576F66u, 0x6547029Fu,
  0x646F4D74u, 0x48656C75u, 0x6C646E61u, 0x5765u, 0x734903B5u, 0x636F7250u, 0x6F737365u, 0x61654672u,
  0x65727574u, 0x73657250u, 0x746E65u
} };
/* neverd.image: 0x40B000 .. 0x40C2B0 */
union g_40B000_bytes_words g_40B000_bytes = { .w = {
  0x72617453u, 0x666F2074u, 0x63786520u, 0x69747065u, 0x74206E6Fu, 0xA747365u, 0, 0x20202020u,
  0x74736574u, 0x2E2E2E31u, 0, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u,
  0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E2E32u, 0, 0x6C696166u,
  0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u,
  0x74736574u, 0x2E2E2E33u, 0, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u,
  0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E2E34u, 0, 0x6C696166u,
  0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u,
  0x74736574u, 0x2E2E2E35u, 0, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u,
  0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E2E36u, 0, 0x6C696166u,
  0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u,
  0x74736574u, 0x2E2E2E37u, 0, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u,
  0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E2E38u, 0, 0x6C696166u,
  0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u,
  0x74736574u, 0x2E2E2E39u, 0, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u,
  0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3031u, 0x2Eu, 0x6C696166u,
  0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u,
  0x74736574u, 0x2E2E3131u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u,
  0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3231u, 0x2Eu, 0x6C696166u,
  0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0x2E2E2E64u, 0,
  0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u,
  0x20202020u, 0x74736574u, 0x2E2E3331u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u,
  0xA6425u, 0x63637573u, 0x65646565u, 0x2E2E2E64u, 0, 0x6C696166u, 0x202C6465u, 0x6E756F63u,
  0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3431u,
  0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u,
  0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3531u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u,
  0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3631u,
  0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u,
  0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3731u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u,
  0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3831u,
  0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u,
  0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3931u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u,
  0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3032u,
  0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u,
  0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3132u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u,
  0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3232u,
  0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u,
  0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3332u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u,
  0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3432u,
  0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u,
  0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3532u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u,
  0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3632u,
  0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u,
  0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3732u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u,
  0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3832u,
  0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u,
  0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3932u, 0x2Eu, 0x70696B73u, 0xA646570u, 0,
  0x20202020u, 0x74736574u, 0x2E2E3033u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u,
  0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3133u, 0x2Eu,
  0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u,
  0x20202020u, 0x74736574u, 0x2E2E3233u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u,
  0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3333u, 0x2Eu,
  0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u,
  0x20202020u, 0x74736574u, 0x2E2E3433u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u,
  0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3533u, 0x2Eu,
  0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u,
  0x20202020u, 0x74736574u, 0x2E2E3633u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u,
  0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3733u, 0x2Eu,
  0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u,
  0x20202020u, 0x74736574u, 0x2E2E3833u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u,
  0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3933u, 0x2Eu,
  0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u,
  0x20202020u, 0x74736574u, 0x2E2E3034u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u,
  0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3134u, 0x2Eu,
  0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u,
  0x20202020u, 0x74736574u, 0x2E2E3234u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u,
  0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3334u, 0x2Eu,
  0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u,
  0x20202020u, 0x74736574u, 0x2E2E3434u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u,
  0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3534u, 0x2Eu,
  0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u,
  0x20202020u, 0x74736574u, 0x2E2E3634u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u,
  0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3734u, 0x2Eu,
  0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u,
  0x20202020u, 0x74736574u, 0x2E2E3834u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u,
  0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3934u, 0x2Eu,
  0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u,
  0x20202020u, 0x74736574u, 0x2E2E3035u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u,
  0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3135u, 0x2Eu,
  0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u,
  0x20202020u, 0x74736574u, 0x2E2E3235u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u,
  0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3335u, 0x2Eu,
  0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u,
  0x20202020u, 0x74736574u, 0x2E2E3435u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u,
  0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3535u, 0x2Eu,
  0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u,
  0x20202020u, 0x74736574u, 0x2E2E3635u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u,
  0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3735u, 0x2Eu,
  0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u,
  0x20202020u, 0x74736574u, 0x2E2E3835u, 0x2Eu, 0x70696B73u, 0xA646570u, 0, 0x20202020u,
  0x74736574u, 0x2E2E3935u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u,
  0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3036u, 0x2Eu, 0x6C696166u,
  0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u,
  0x74736574u, 0x2E2E3136u, 0x2Eu, 0x70696B73u, 0xA646570u, 0, 0x20202020u, 0x74736574u,
  0x2E2E3236u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u,
  0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3336u, 0x2Eu, 0x6C696166u, 0x202C6465u,
  0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u,
  0x2E2E3436u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u,
  0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3536u, 0x2Eu, 0x6C696166u, 0x202C6465u,
  0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u,
  0x2E2E3636u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u,
  0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3736u, 0x2Eu, 0x6C696166u, 0x202C6465u,
  0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u,
  0x2E2E3836u, 0x2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u,
  0x65646565u, 0xA64u, 0x20646E45u, 0x6520666Fu, 0x70656378u, 0x6E6F6974u, 0x73657420u, 0xA74u,
  0x746C6966u, 0x65207265u, 0x7265746Eu, 0x2E2E6465u, 0x2Eu, 0x20202020u, 0x74736574u, 0x2E2E3936u,
  0x2Eu, 0x78656E75u, 0x74636570u, 0x65206465u, 0x70656378u, 0x6E6F6974u, 0x2E2E2Eu, 0x6C696166u,
  0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u,
  0x74736574u, 0x2E2E3037u, 0x2Eu, 0x78656E75u, 0x74636570u, 0x65206465u, 0x70656378u, 0x6E6F6974u,
  0x2E2E2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u,
  0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3137u, 0x2Eu, 0x78656E75u, 0x74636570u, 0x65206465u,
  0x70656378u, 0x6E6F6974u, 0x2E2E2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u,
  0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3237u, 0x2Eu, 0x78656E75u,
  0x74636570u, 0x65206465u, 0x70656378u, 0x6E6F6974u, 0x2E2E2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u,
  0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3337u,
  0x2Eu, 0x78656E75u, 0x74636570u, 0x65206465u, 0x70656378u, 0x6E6F6974u, 0x2E2E2Eu, 0x6C696166u,
  0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u,
  0x74736574u, 0x2E2E3437u, 0x2Eu, 0x78656E75u, 0x74636570u, 0x65206465u, 0x70656378u, 0x6E6F6974u,
  0x2E2E2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u,
  0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3537u, 0x2Eu, 0x78656E75u, 0x74636570u, 0x65206465u,
  0x70656378u, 0x6E6F6974u, 0x2E2E2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u,
  0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3637u, 0x2Eu, 0x78656E75u,
  0x74636570u, 0x65206465u, 0x70656378u, 0x6E6F6974u, 0x2E2E2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u,
  0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u, 0x74736574u, 0x2E2E3737u,
  0x2Eu, 0x78656E75u, 0x74636570u, 0x65206465u, 0x70656378u, 0x6E6F6974u, 0x2E2E2Eu, 0x6C696166u,
  0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u, 0xA64u, 0x20202020u,
  0x74736574u, 0x2E2E3837u, 0x2Eu, 0x78656E75u, 0x74636570u, 0x65206465u, 0x70656378u, 0x6E6F6974u,
  0x2E2E2Eu, 0x6C696166u, 0x202C6465u, 0x6E756F63u, 0x203D2074u, 0xA6425u, 0x63637573u, 0x65646565u,
  0xA64u, 0x616E6966u, 0x20796C6Cu, 0x2E2E2E31u, 0, 0x616E6966u, 0x20796C6Cu, 0x2E2E2E32u,
  0, 0x746C6966u, 0x31207265u, 0x2E2E2Eu, 0x20202020u, 0x74736574u, 0x2E2E3937u, 0x2Eu,
  0x746C6966u, 0x32207265u, 0x2E2E2Eu, 0x73736170u, 0xA6465u, 0x6C696166u, 0xA6465u, 0x20202020u,
  0x74736574u, 0x2E2E3038u, 0x2Eu, 0x6C696166u, 0xA6465u, 0x73736170u, 0xA6465u, 0x20202020u,
  0x74736574u, 0x2E2E3138u, 0x2Eu, 0x6C696166u, 0xA6465u, 0x73736170u, 0xA6465u, 0x20202020u,
  0x74736574u, 0x2E2E3238u, 0x2Eu, 0x6C696166u, 0xA6465u, 0x73736170u, 0xA6465u, 0x20202020u,
  0x74736574u, 0x2E2E3338u, 0x2Eu, 0x6C696166u, 0xA6465u, 0x73736170u, 0xA6465u, 0x20202020u,
  0x74736574u, 0x2E2E3438u, 0x2Eu, 0x6C696166u, 0xA6465u, 0x73736170u, 0xA6465u, 0x20202020u,
  0x74736574u, 0x2E2E3538u, 0x2Eu, 0x6C696166u, 0xA6465u, 0x73736170u, 0xA6465u, 0x20202020u,
  0x74736574u, 0x2E2E3638u, 0x2Eu, 0x6C696166u, 0x25206465u, 0xA64u, 0x73736170u, 0xA6465u,
  0x20202020u, 0x74736574u, 0x2E2E3738u, 0x2Eu, 0x70696B73u, 0xA646570u, 0, 0x20202020u,
  0x74736574u, 0x2E2E3838u, 0x2Eu, 0x6C696166u, 0x25206465u, 0xA64u, 0x73736170u, 0xA6465u,
  0x20202020u, 0x74736574u, 0x2E2E3938u, 0x2Eu, 0x70696B73u, 0xA646570u, 0, 0x20202020u,
  0x74736574u, 0x2E2E3039u, 0x2Eu, 0x6C696166u, 0x25206465u, 0xA64u, 0x73736170u, 0xA6465u,
  0, 0, 0, 0, 0, 0, 0, 0,
  0xBB40E64Eu, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0x44BF19B1u, 0x9875u, 0xFFFFFFFFu, 0x1u, 0x1u, 0, 0xFFFFFFFFu, 0xFFFFFFFFu,
  0x1u, (uintptr_t)&g_409000_bytes.b[412], 0, 0x482Eu, (uintptr_t)&g_409000_bytes.b[412], 0, 0x56413F2Eu, 0x65707974u,
  0x666E695Fu, 0x40406Fu, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0
} };

/* neverd.entry: 0x401000 */
int32_t sub_401000(int32_t arg0, int32_t arg1, void* arg2) {
    uint32_t v3;

    _imp__RaiseException(0xC0000095, 0, 0, 0);
    v3 = (uint32_t)arg0 + (uint32_t)arg1;
    *(uint32_t *)((uint32_t)((uintptr_t)arg2)) = v3;
    return v3;
}

/* neverd.entry: 0x401030 */
void sub_401030(int32_t arg0) {
    _imp__RaiseException(arg0, 0, 0, 0);
    return;
}

/* neverd.entry: 0x401050 */
int32_t sub_401050(void* arg0, void* arg1, int32_t arg2) {
    uint32_t t23_5;
    uint32_t v2;
    uint32_t v3;

    if ((uint8_t)arg2 == 0) {
        t23_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        v2 = t23_5 + *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = v2;
    } else {
        v3 = sub_4046F0((uintptr_t)arg1, 0);
        v2 = v3 + *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = v2;
    }
    return v2;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x401090 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401090, 0x40111C)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x409780, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4010BA, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x4010EF
 * registration.state_store[0]: store=0x4010C0, end=0x4010C7, level=0, width=4
 * registration.state_store[1]: store=0x4010DA, end=0x4010E1, level=-2, width=4
 */
void sub_401090(int32_t arg0, void* arg1) {
    uint32_t var_m20;
    __try {
        var_m20 = 1;
        sub_401030(arg0);
        var_m20 = 0;
    } __finally {
        /* finally handler @ 0x4010EF */
        if (var_m20 == 0) {
            *(uint32_t *)((uint32_t)((uintptr_t)arg1)) = 100;
        } else {
            *(uint32_t *)((uint32_t)((uintptr_t)arg1)) = 99;
        }
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x401120 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401120, 0x4011B2)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x409760, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40114A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x401185
 * registration.state_store[0]: store=0x401150, end=0x401157, level=0, width=4
 * registration.state_store[1]: store=0x401170, end=0x401177, level=-2, width=4
 */
void sub_401120(int32_t arg0, int32_t arg1, void* arg2) {
    uint32_t var_m20;
    __try {
        var_m20 = 1;
        sub_401050((void*)(uintptr_t)(arg0), (void*)(uintptr_t)(arg1), 0);
        var_m20 = 0;
    } __finally {
        /* finally handler @ 0x401185 */
        if (var_m20 == 0) {
            *(uint32_t *)((uint32_t)((uintptr_t)arg2)) = 100;
        } else {
            *(uint32_t *)((uint32_t)((uintptr_t)arg2)) = 99;
        }
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4011C0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4011C0, 0x401273)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x4097F0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4011EA, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x401247
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40122B
 * registration.state_store[0]: store=0x4011F0, end=0x4011F7, level=0, width=4
 * registration.state_store[1]: store=0x4011F7, end=0x4011FE, level=1, width=4
 * registration.state_store[2]: store=0x40121D, end=0x401224, level=0, width=4
 * registration.state_store[3]: store=0x401239, end=0x401240, level=-2, width=4
 */
int32_t sub_4011C0(int32_t arg0, void* arg1) {
    uint32_t var_m38;
    uint32_t var_m34;
    uint32_t var_m30;
    uint32_t t22_11;
    uint32_t t22_5;
    uint32_t t22_8;

    __try {
        __try {
            t22_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t22_5 + 1;
            var_m30 = 0;
            var_m34 = 0;
            var_m38 = 0;
            _imp__RaiseException(0xC0000095, var_m38, var_m34, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)var_m30);
        } __finally {
            /* finally handler @ 0x40122B */
            t22_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t22_8 + 1;
        }
    } __finally {
        /* finally handler @ 0x401247 */
        t22_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t22_11 + 1;
        var_m30 = 1;
        var_m34 = arg0;
        _longjmpex((int32_t *)arg0, 1);
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x401280 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401280, 0x401356)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x4097C8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4012AA, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x401336
 * registration.scope[1]: except, enclosing=0, filter=0x4012D6, handler=0x4012FC
 * registration.state_store[0]: store=0x4012B3, end=0x4012BA, level=0, width=4
 * registration.state_store[1]: store=0x4012BA, end=0x4012C1, level=1, width=4
 * registration.state_store[2]: store=0x4012CD, end=0x4012D4, level=0, width=4
 * registration.state_store[3]: store=0x401321, end=0x401328, level=0, width=4
 * registration.state_store[4]: store=0x401328, end=0x40132F, level=-2, width=4
 */
void sub_401280(int32_t arg0, void* arg1) {
    uint32_t t23_13;
    uint32_t t23_17;

    __try {
        __try {
            sub_401030(arg0);
        } __except ((GetExceptionCode() == arg0) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
            t23_13 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t23_13 + 1;
            goto L_40131F;
        }
    } __finally {
        /* finally handler @ 0x401336 */
        t23_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t23_17 + 1;
    }
    goto L_401344;
L_40131F:
    ;
L_401344:
    ;
    return;
}

/* neverd.entry: 0x401360 */
int32_t sub_401360(void* arg0, void* arg1) {
    int32_t t10_1;
    int32_t v0;

    t10_1 = *(int32_t *)((uint32_t)((uintptr_t)arg0));
    if (*(int32_t *)((uint32_t)t10_1) == 0xC0000001 && (*(int32_t *)((uint32_t)t10_1 + 4) & 0x10) == 0) {
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = *(uint32_t *)((uint32_t)((uintptr_t)arg1)) + 0xB;
        v0 = 1;
        return v0;
    }
    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = *(uint32_t *)((uint32_t)((uintptr_t)arg1)) + 0xD;
    v0 = 0;
    return v0;
}

/* neverd.entry: 0x4013B0 */
int32_t sub_4013B0(void* arg0, void* arg1) {
    uint32_t t14_1;
    uint32_t t14_17;
    int32_t v5;

    t14_1 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
    if (*(int32_t *)t14_1 == 0xC0000095 && (*(int32_t *)(t14_1 + 4) & 0x10) == 0) {
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = *(uint32_t *)((uint32_t)((uintptr_t)arg1)) + 0x11;
        _imp__RaiseException(0xC0000001, 0, 0, 0);
        t14_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t14_17 + 0x17;
        v5 = 1;
        return v5;
    }
    if (*(int32_t *)t14_1 == 0xC0000001 && *(int32_t *)(t14_1 + 4) & 0x10) {
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = *(uint32_t *)((uint32_t)((uintptr_t)arg1)) + 0x13;
        v5 = 0;
        return v5;
    }
    t14_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t14_17 + 0x17;
    v5 = 1;
    return v5;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x401430 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x401430, 0x4014D9)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x409740, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40145A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x401492, handler=0x4014A3
 * registration.state_store[0]: store=0x401463, end=0x40146A, level=0, width=4
 * registration.state_store[1]: store=0x401489, end=0x401490, level=-2, width=4
 * registration.state_store[2]: store=0x4014B3, end=0x4014BA, level=-2, width=4
 */
int32_t sub_401430(void* arg0) {
    uint32_t var_m38;
    uint32_t var_m34;
    uint32_t var_m30;
    uint32_t t23_11;
    uint32_t t23_14;
    uint32_t t23_5;
    uint32_t v6;

    __try {
        t23_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t23_5 + 5;
        var_m30 = 0;
        var_m34 = 0;
        var_m38 = 0;
        _imp__RaiseException(0xC0000095, var_m38, var_m34, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)var_m30);
    } __except (sub_4013B0(GetExceptionInformation(), (void*)(uintptr_t)(arg0))) {
        t23_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t23_11 + 7;
    }
    t23_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
    v6 = t23_14 + 9;
    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = v6;
    return v6;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4014E0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4014E0, 0x401590)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x4097A0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40150A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x401570
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40153C
 * registration.state_store[0]: store=0x401513, end=0x40151A, level=0, width=4
 * registration.state_store[1]: store=0x40151A, end=0x401521, level=1, width=4
 * registration.state_store[2]: store=0x40152E, end=0x401535, level=0, width=4
 * registration.state_store[3]: store=0x401562, end=0x401569, level=-2, width=4
 */
void sub_4014E0(void* arg0) {
    uint32_t t19_14;
    uint32_t t19_5;
    uint32_t t19_8;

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
            /* finally handler @ 0x40153C */
            t19_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_8 + 1;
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
        /* finally handler @ 0x401570 */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_cleaned) {
            __neverd_seh_cleaned = 1;
        #endif
        t19_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_14 + 1;
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
    return;
}

/* neverd.entry: 0x401590 */
int32_t sub_401590(int32_t arg0) {
    return arg0;
}

/* neverd.entry: 0x4015A0 */
double sub_4015A0(int32_t arg0, int32_t arg1) {
    uint64_t var_m14;
    uint64_t var_mC;
    int64_t t34;
    double v29_0;

    var_m14 = ((uint64_t)((uint32_t)(arg1)) << 32 | (uint64_t)((uint32_t)(arg0)));
    v29_0 = log(__builtin_bit_cast(double, (int64_t)(var_m14)));
    var_mC = __builtin_bit_cast(uint64_t, (double)(neverd_x87_narrow64(neverd_x87_extend64(v29_0))));
    t34 = __builtin_bit_cast(uint64_t, (double)(__builtin_bit_cast(double, (int64_t)(var_mC)) * 2.0));
    var_m14 = t34;
    return exp(__builtin_bit_cast(double, (int64_t)(t34)));
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4015E0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4015E0, 0x404710)
 * highir.structured_regions=110, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x409818, try_level_offset=-4, entry_level=-2, install=0x4015EF, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x401694
 * registration.scope[1]: except, enclosing=-2, filter=0x4016FC, handler=0x401700
 * registration.scope[2]: except, enclosing=-2, filter=0x40177A, handler=0x40177E
 * registration.scope[3]: except, enclosing=-2, filter=0x4017F8, handler=0x4017FC
 * registration.scope[4]: except, enclosing=-2, filter=0x401873, handler=0x401877
 * registration.scope[5]: except, enclosing=-2, filter=0x40192F, handler=0x401933
 * registration.scope[6]: finally, enclosing=5, filter=0x0, handler=0x401912
 * registration.scope[7]: except, enclosing=-2, filter=0x4019EE, handler=0x4019F2
 * registration.scope[8]: finally, enclosing=7, filter=0x0, handler=0x4019D1
 * registration.scope[9]: except, enclosing=-2, filter=0x401A6D, handler=0x401A9A
 * registration.scope[10]: except, enclosing=-2, filter=0x401B14, handler=0x401B41
 * registration.scope[11]: except, enclosing=-2, filter=0x401BB1, handler=0x401BE7
 * registration.scope[12]: except, enclosing=-2, filter=0x401C5A, handler=0x401C90
 * registration.scope[13]: except, enclosing=-2, filter=0x401CFF, handler=0x401D35
 * registration.scope[14]: except, enclosing=-2, filter=0x401D5D, handler=0x401D90
 * registration.scope[15]: except, enclosing=-2, filter=0x401E31, handler=0x401E67
 * registration.scope[16]: except, enclosing=-2, filter=0x401E8F, handler=0x401EC2
 * registration.scope[17]: finally, enclosing=-2, filter=0x0, handler=0x401FD1
 * registration.scope[18]: except, enclosing=17, filter=0x401F63, handler=0x401F99
 * registration.scope[19]: finally, enclosing=-2, filter=0x0, handler=0x40206F
 * registration.scope[20]: finally, enclosing=19, filter=0x0, handler=0x40203D
 * registration.scope[21]: finally, enclosing=-2, filter=0x0, handler=0x402142
 * registration.scope[22]: finally, enclosing=21, filter=0x0, handler=0x402129
 * registration.scope[23]: except, enclosing=22, filter=0x4020EB, handler=0x4020F1
 * registration.scope[24]: finally, enclosing=-2, filter=0x0, handler=0x4021D4
 * registration.scope[25]: finally, enclosing=24, filter=0x0, handler=0x4021AE
 * registration.scope[26]: finally, enclosing=-2, filter=0x0, handler=0x402249
 * registration.scope[27]: finally, enclosing=-2, filter=0x0, handler=0x4022B9
 * registration.scope[28]: finally, enclosing=-2, filter=0x0, handler=0x4023BD
 * registration.scope[29]: finally, enclosing=-2, filter=0x0, handler=0x402466
 * registration.scope[30]: except, enclosing=-2, filter=0x402542, handler=0x402548
 * registration.scope[31]: finally, enclosing=30, filter=0x0, handler=0x402522
 * registration.scope[32]: except, enclosing=-2, filter=0x402663, handler=0x402669
 * registration.scope[33]: finally, enclosing=32, filter=0x0, handler=0x40264F
 * registration.scope[34]: finally, enclosing=33, filter=0x0, handler=0x40262A
 * registration.scope[35]: finally, enclosing=34, filter=0x0, handler=0x402611
 * registration.scope[36]: except, enclosing=-2, filter=0x402755, handler=0x40275B
 * registration.scope[37]: finally, enclosing=36, filter=0x0, handler=0x402741
 * registration.scope[38]: finally, enclosing=37, filter=0x0, handler=0x402728
 * registration.scope[39]: except, enclosing=-2, filter=0x402874, handler=0x40287A
 * registration.scope[40]: finally, enclosing=39, filter=0x0, handler=0x402860
 * registration.scope[41]: finally, enclosing=40, filter=0x0, handler=0x40283B
 * registration.scope[42]: finally, enclosing=41, filter=0x0, handler=0x402822
 * registration.scope[43]: except, enclosing=-2, filter=0x40292F, handler=0x402935
 * registration.scope[44]: except, enclosing=43, filter=0x402901, handler=0x402912
 * registration.scope[45]: except, enclosing=-2, filter=0x4029B3, handler=0x4029E9
 * registration.scope[46]: except, enclosing=-2, filter=0x402A97, handler=0x402A9D
 * registration.scope[47]: finally, enclosing=-2, filter=0x0, handler=0x402B4D
 * registration.scope[48]: except, enclosing=-2, filter=0x402C1B, handler=0x402C21
 * registration.scope[49]: except, enclosing=48, filter=0x402BEF, handler=0x402BF5
 * registration.scope[50]: finally, enclosing=-2, filter=0x0, handler=0x402D02
 * registration.scope[51]: finally, enclosing=50, filter=0x0, handler=0x402CE0
 * registration.scope[52]: finally, enclosing=-2, filter=0x0, handler=0x402D94
 * registration.scope[53]: finally, enclosing=-2, filter=0x0, handler=0x402E6F
 * registration.scope[54]: finally, enclosing=53, filter=0x0, handler=0x402E34
 * registration.scope[55]: finally, enclosing=-2, filter=0x0, handler=0x402F2B
 * registration.scope[56]: finally, enclosing=55, filter=0x0, handler=0x402F09
 * registration.scope[57]: except, enclosing=-2, filter=0x402FC6, handler=0x402FCC
 * registration.scope[58]: finally, enclosing=-2, filter=0x0, handler=0x40307C
 * registration.scope[59]: except, enclosing=-2, filter=0x40314A, handler=0x403150
 * registration.scope[60]: except, enclosing=59, filter=0x40311E, handler=0x403124
 * registration.scope[61]: finally, enclosing=-2, filter=0x0, handler=0x403231
 * registration.scope[62]: finally, enclosing=61, filter=0x0, handler=0x40320F
 * registration.scope[63]: finally, enclosing=-2, filter=0x0, handler=0x4032C3
 * registration.scope[64]: finally, enclosing=-2, filter=0x0, handler=0x40339E
 * registration.scope[65]: finally, enclosing=64, filter=0x0, handler=0x403363
 * registration.scope[66]: finally, enclosing=-2, filter=0x0, handler=0x40345A
 * registration.scope[67]: finally, enclosing=66, filter=0x0, handler=0x403438
 * registration.scope[68]: except, enclosing=-2, filter=0x40350C, handler=0x403512
 * registration.scope[69]: finally, enclosing=-2, filter=0x0, handler=0x4035D7
 * registration.scope[70]: except, enclosing=-2, filter=0x4036BC, handler=0x4036C2
 * registration.scope[71]: except, enclosing=70, filter=0x403690, handler=0x403696
 * registration.scope[72]: finally, enclosing=-2, filter=0x0, handler=0x4037B4
 * registration.scope[73]: finally, enclosing=72, filter=0x0, handler=0x403792
 * registration.scope[74]: finally, enclosing=-2, filter=0x0, handler=0x403858
 * registration.scope[75]: finally, enclosing=-2, filter=0x0, handler=0x403947
 * registration.scope[76]: finally, enclosing=75, filter=0x0, handler=0x40390C
 * registration.scope[77]: finally, enclosing=-2, filter=0x0, handler=0x403A15
 * registration.scope[78]: finally, enclosing=77, filter=0x0, handler=0x4039F3
 * registration.scope[79]: finally, enclosing=-2, filter=0x0, handler=0x403AB9
 * registration.scope[80]: finally, enclosing=-2, filter=0x0, handler=0x403B70
 * registration.scope[81]: finally, enclosing=-2, filter=0x0, handler=0x403C12
 * registration.scope[82]: finally, enclosing=-2, filter=0x0, handler=0x403D16
 * registration.scope[83]: finally, enclosing=82, filter=0x0, handler=0x403CC3
 * registration.scope[84]: finally, enclosing=-2, filter=0x0, handler=0x403E09
 * registration.scope[85]: finally, enclosing=84, filter=0x0, handler=0x403DC7
 * registration.scope[86]: except, enclosing=-2, filter=0x403E83, handler=0x403E87
 * registration.scope[87]: finally, enclosing=-2, filter=0x0, handler=0x403EBE
 * registration.scope[88]: finally, enclosing=-2, filter=0x0, handler=0x403F46
 * registration.scope[89]: finally, enclosing=-2, filter=0x0, handler=0x403F83
 * registration.scope[90]: except, enclosing=-2, filter=0x404018, handler=0x40401C
 * registration.scope[91]: except, enclosing=-2, filter=0x40404C, handler=0x404053
 * registration.scope[92]: except, enclosing=-2, filter=0x404100, handler=0x404106
 * registration.scope[93]: except, enclosing=92, filter=0x4040CB, handler=0x4040D1
 * registration.scope[94]: except, enclosing=-2, filter=0x404210, handler=0x404216
 * registration.scope[95]: except, enclosing=94, filter=0x4041ED, handler=0x4041F3
 * registration.scope[96]: except, enclosing=-2, filter=0x4042C7, handler=0x4042CD
 * registration.scope[97]: finally, enclosing=96, filter=0x0, handler=0x4042A1
 * registration.scope[98]: except, enclosing=-2, filter=0x40437A, handler=0x404380
 * registration.scope[99]: finally, enclosing=98, filter=0x0, handler=0x404354
 * registration.scope[100]: except, enclosing=-2, filter=0x404421, handler=0x404427
 * registration.scope[101]: finally, enclosing=100, filter=0x0, handler=0x4043F5
 * registration.scope[102]: except, enclosing=-2, filter=0x4044E0, handler=0x4044E6
 * registration.scope[103]: finally, enclosing=102, filter=0x0, handler=0x4044B4
 * registration.scope[104]: except, enclosing=-2, filter=0x4045AB, handler=0x4045B1
 * registration.scope[105]: finally, enclosing=104, filter=0x0, handler=0x40455A
 * registration.scope[106]: finally, enclosing=104, filter=0x0, handler=0x404578
 * registration.scope[107]: except, enclosing=-2, filter=0x40467C, handler=0x404682
 * registration.scope[108]: finally, enclosing=107, filter=0x0, handler=0x404628
 * registration.scope[109]: finally, enclosing=107, filter=0x0, handler=0x404646
 * registration.state_store[0]: store=0x401661, end=0x401668, level=0, width=4
 * registration.state_store[1]: store=0x40167C, end=0x401683, level=-2, width=4
 * registration.state_store[2]: store=0x4016E2, end=0x4016E9, level=1, width=4
 * registration.state_store[3]: store=0x4016F3, end=0x4016FA, level=-2, width=4
 * registration.state_store[4]: store=0x40170C, end=0x401713, level=-2, width=4
 * registration.state_store[5]: store=0x40174E, end=0x401755, level=2, width=4
 * registration.state_store[6]: store=0x401771, end=0x401778, level=-2, width=4
 * registration.state_store[7]: store=0x40178A, end=0x401791, level=-2, width=4
 * registration.state_store[8]: store=0x4017CC, end=0x4017D3, level=3, width=4
 * registration.state_store[9]: store=0x4017EF, end=0x4017F6, level=-2, width=4
 * registration.state_store[10]: store=0x401808, end=0x40180F, level=-2, width=4
 * registration.state_store[11]: store=0x40184A, end=0x401851, level=4, width=4
 * registration.state_store[12]: store=0x40186A, end=0x401871, level=-2, width=4
 * registration.state_store[13]: store=0x401883, end=0x40188A, level=-2, width=4
 * registration.state_store[14]: store=0x4018C5, end=0x4018CC, level=5, width=4
 * registration.state_store[15]: store=0x4018CD, end=0x4018D4, level=6, width=4
 * registration.state_store[16]: store=0x4018FA, end=0x401901, level=5, width=4
 * registration.state_store[17]: store=0x401926, end=0x40192D, level=-2, width=4
 * registration.state_store[18]: store=0x401945, end=0x40194C, level=-2, width=4
 * registration.state_store[19]: store=0x401987, end=0x40198E, level=7, width=4
 * registration.state_store[20]: store=0x40198F, end=0x401996, level=8, width=4
 * registration.state_store[21]: store=0x4019B9, end=0x4019C0, level=7, width=4
 * registration.state_store[22]: store=0x4019E5, end=0x4019EC, level=-2, width=4
 * registration.state_store[23]: store=0x401A04, end=0x401A0B, level=-2, width=4
 * registration.state_store[24]: store=0x401A46, end=0x401A4D, level=9, width=4
 * registration.state_store[25]: store=0x401A64, end=0x401A6B, level=-2, width=4
 * registration.state_store[26]: store=0x401AA6, end=0x401AAD, level=-2, width=4
 * registration.state_store[27]: store=0x401AE8, end=0x401AEF, level=10, width=4
 * registration.state_store[28]: store=0x401B0B, end=0x401B12, level=-2, width=4
 * registration.state_store[29]: store=0x401B4D, end=0x401B54, level=-2, width=4
 * registration.state_store[30]: store=0x401B8F, end=0x401B96, level=11, width=4
 * registration.state_store[31]: store=0x401BA8, end=0x401BAF, level=-2, width=4
 * registration.state_store[32]: store=0x401BF3, end=0x401BFA, level=-2, width=4
 * registration.state_store[33]: store=0x401C35, end=0x401C3C, level=12, width=4
 * registration.state_store[34]: store=0x401C51, end=0x401C58, level=-2, width=4
 * registration.state_store[35]: store=0x401C9C, end=0x401CA3, level=-2, width=4
 * registration.state_store[36]: store=0x401CDE, end=0x401CE5, level=13, width=4
 * registration.state_store[37]: store=0x401CF3, end=0x401CFA, level=-2, width=4
 * registration.state_store[38]: store=0x401D42, end=0x401D49, level=14, width=4
 * registration.state_store[39]: store=0x401D54, end=0x401D5B, level=-2, width=4
 * registration.state_store[40]: store=0x401DC2, end=0x401DC9, level=-2, width=4
 * registration.state_store[41]: store=0x401DC9, end=0x401DD0, level=-2, width=4
 * registration.state_store[42]: store=0x401E0B, end=0x401E12, level=15, width=4
 * registration.state_store[43]: store=0x401E25, end=0x401E2C, level=-2, width=4
 * registration.state_store[44]: store=0x401E74, end=0x401E7B, level=16, width=4
 * registration.state_store[45]: store=0x401E86, end=0x401E8D, level=-2, width=4
 * registration.state_store[46]: store=0x401EF4, end=0x401EFB, level=-2, width=4
 * registration.state_store[47]: store=0x401EFB, end=0x401F02, level=-2, width=4
 * registration.state_store[48]: store=0x401F3D, end=0x401F44, level=17, width=4
 * registration.state_store[49]: store=0x401F45, end=0x401F4C, level=18, width=4
 * registration.state_store[50]: store=0x401F5A, end=0x401F61, level=17, width=4
 * registration.state_store[51]: store=0x401FBB, end=0x401FC2, level=17, width=4
 * registration.state_store[52]: store=0x401FC3, end=0x401FCA, level=-2, width=4
 * registration.state_store[53]: store=0x402016, end=0x40201D, level=19, width=4
 * registration.state_store[54]: store=0x40201E, end=0x402025, level=20, width=4
 * registration.state_store[55]: store=0x40202F, end=0x402036, level=19, width=4
 * registration.state_store[56]: store=0x402061, end=0x402068, level=-2, width=4
 * registration.state_store[57]: store=0x4020B4, end=0x4020BB, level=21, width=4
 * registration.state_store[58]: store=0x4020BC, end=0x4020C3, level=22, width=4
 * registration.state_store[59]: store=0x4020C4, end=0x4020CB, level=23, width=4
 * registration.state_store[60]: store=0x4020E2, end=0x4020E9, level=22, width=4
 * registration.state_store[61]: store=0x402113, end=0x40211A, level=22, width=4
 * registration.state_store[62]: store=0x40211B, end=0x402122, level=21, width=4
 * registration.state_store[63]: store=0x402134, end=0x40213B, level=-2, width=4
 * registration.state_store[64]: store=0x402187, end=0x40218E, level=24, width=4
 * registration.state_store[65]: store=0x40218F, end=0x402196, level=25, width=4
 * registration.state_store[66]: store=0x4021A0, end=0x4021A7, level=24, width=4
 * registration.state_store[67]: store=0x4021BB, end=0x4021C2, level=24, width=4
 * registration.state_store[68]: store=0x4021C6, end=0x4021CD, level=-2, width=4
 * registration.state_store[69]: store=0x402219, end=0x402220, level=26, width=4
 * registration.state_store[70]: store=0x40223B, end=0x402242, level=-2, width=4
 * registration.state_store[71]: store=0x40228E, end=0x402295, level=27, width=4
 * registration.state_store[72]: store=0x4022AB, end=0x4022B2, level=-2, width=4
 * registration.state_store[73]: store=0x40239E, end=0x4023A5, level=28, width=4
 * registration.state_store[74]: store=0x4023AF, end=0x4023B6, level=-2, width=4
 * registration.state_store[75]: store=0x402419, end=0x402420, level=29, width=4
 * registration.state_store[76]: store=0x402458, end=0x40245F, level=-2, width=4
 * registration.state_store[77]: store=0x4024E9, end=0x4024F0, level=30, width=4
 * registration.state_store[78]: store=0x4024F1, end=0x4024F8, level=31, width=4
 * registration.state_store[79]: store=0x402514, end=0x40251B, level=30, width=4
 * registration.state_store[80]: store=0x402539, end=0x402540, level=-2, width=4
 * registration.state_store[81]: store=0x402554, end=0x40255B, level=-2, width=4
 * registration.state_store[82]: store=0x4025C8, end=0x4025CF, level=32, width=4
 * registration.state_store[83]: store=0x4025D0, end=0x4025D7, level=33, width=4
 * registration.state_store[84]: store=0x4025D8, end=0x4025DF, level=34, width=4
 * registration.state_store[85]: store=0x4025E0, end=0x4025E7, level=35, width=4
 * registration.state_store[86]: store=0x402603, end=0x40260A, level=34, width=4
 * registration.state_store[87]: store=0x40261C, end=0x402623, level=33, width=4
 * registration.state_store[88]: store=0x402641, end=0x402648, level=32, width=4
 * registration.state_store[89]: store=0x40265A, end=0x402661, level=-2, width=4
 * registration.state_store[90]: store=0x402675, end=0x40267C, level=-2, width=4
 * registration.state_store[91]: store=0x4026E9, end=0x4026F0, level=36, width=4
 * registration.state_store[92]: store=0x4026F1, end=0x4026F8, level=37, width=4
 * registration.state_store[93]: store=0x4026F9, end=0x402700, level=38, width=4
 * registration.state_store[94]: store=0x40271A, end=0x402721, level=37, width=4
 * registration.state_store[95]: store=0x402733, end=0x40273A, level=36, width=4
 * registration.state_store[96]: store=0x40274C, end=0x402753, level=-2, width=4
 * registration.state_store[97]: store=0x402767, end=0x40276E, level=-2, width=4
 * registration.state_store[98]: store=0x4027DB, end=0x4027E2, level=39, width=4
 * registration.state_store[99]: store=0x4027E3, end=0x4027EA, level=40, width=4
 * registration.state_store[100]: store=0x4027EB, end=0x4027F2, level=41, width=4
 * registration.state_store[101]: store=0x4027F3, end=0x4027FA, level=42, width=4
 * registration.state_store[102]: store=0x402814, end=0x40281B, level=41, width=4
 * registration.state_store[103]: store=0x40282D, end=0x402834, level=40, width=4
 * registration.state_store[104]: store=0x402852, end=0x402859, level=39, width=4
 * registration.state_store[105]: store=0x40286B, end=0x402872, level=-2, width=4
 * registration.state_store[106]: store=0x402886, end=0x40288D, level=-2, width=4
 * registration.state_store[107]: store=0x4028D3, end=0x4028DA, level=43, width=4
 * registration.state_store[108]: store=0x4028DB, end=0x4028E2, level=44, width=4
 * registration.state_store[109]: store=0x4028F8, end=0x4028FF, level=43, width=4
 * registration.state_store[110]: store=0x40291E, end=0x402925, level=43, width=4
 * registration.state_store[111]: store=0x402926, end=0x40292D, level=-2, width=4
 * registration.state_store[112]: store=0x402941, end=0x402948, level=-2, width=4
 * registration.state_store[113]: store=0x402983, end=0x40298A, level=45, width=4
 * registration.state_store[114]: store=0x4029AA, end=0x4029B1, level=-2, width=4
 * registration.state_store[115]: store=0x4029F5, end=0x4029FC, level=-2, width=4
 * registration.state_store[116]: store=0x402A69, end=0x402A70, level=46, width=4
 * registration.state_store[117]: store=0x402A79, end=0x402A80, level=-2, width=4
 * registration.state_store[118]: store=0x402A8E, end=0x402A95, level=-2, width=4
 * registration.state_store[119]: store=0x402AA9, end=0x402AB0, level=-2, width=4
 * registration.state_store[120]: store=0x402B0E, end=0x402B15, level=47, width=4
 * registration.state_store[121]: store=0x402B3F, end=0x402B46, level=-2, width=4
 * registration.state_store[122]: store=0x402BB9, end=0x402BC0, level=48, width=4
 * registration.state_store[123]: store=0x402BC1, end=0x402BC8, level=49, width=4
 * registration.state_store[124]: store=0x402BD1, end=0x402BD8, level=-2, width=4
 * registration.state_store[125]: store=0x402BE6, end=0x402BED, level=48, width=4
 * registration.state_store[126]: store=0x402C01, end=0x402C08, level=48, width=4
 * registration.state_store[127]: store=0x402C12, end=0x402C19, level=-2, width=4
 * registration.state_store[128]: store=0x402C2D, end=0x402C34, level=-2, width=4
 * registration.state_store[129]: store=0x402C99, end=0x402CA0, level=50, width=4
 * registration.state_store[130]: store=0x402CA1, end=0x402CA8, level=51, width=4
 * registration.state_store[131]: store=0x402CD2, end=0x402CD9, level=50, width=4
 * registration.state_store[132]: store=0x402CF4, end=0x402CFB, level=-2, width=4
 * registration.state_store[133]: store=0x402D6D, end=0x402D74, level=52, width=4
 * registration.state_store[134]: store=0x402D86, end=0x402D8D, level=-2, width=4
 * registration.state_store[135]: store=0x402E05, end=0x402E0C, level=53, width=4
 * registration.state_store[136]: store=0x402E0D, end=0x402E14, level=54, width=4
 * registration.state_store[137]: store=0x402E26, end=0x402E2D, level=53, width=4
 * registration.state_store[138]: store=0x402E61, end=0x402E68, level=-2, width=4
 * registration.state_store[139]: store=0x402EDA, end=0x402EE1, level=55, width=4
 * registration.state_store[140]: store=0x402EE2, end=0x402EE9, level=56, width=4
 * registration.state_store[141]: store=0x402EFB, end=0x402F02, level=55, width=4
 * registration.state_store[142]: store=0x402F1D, end=0x402F24, level=-2, width=4
 * registration.state_store[143]: store=0x402F98, end=0x402F9F, level=57, width=4
 * registration.state_store[144]: store=0x402FA8, end=0x402FAF, level=-2, width=4
 * registration.state_store[145]: store=0x402FBD, end=0x402FC4, level=-2, width=4
 * registration.state_store[146]: store=0x402FD8, end=0x402FDF, level=-2, width=4
 * registration.state_store[147]: store=0x40303D, end=0x403044, level=58, width=4
 * registration.state_store[148]: store=0x40306E, end=0x403075, level=-2, width=4
 * registration.state_store[149]: store=0x4030E8, end=0x4030EF, level=59, width=4
 * registration.state_store[150]: store=0x4030F0, end=0x4030F7, level=60, width=4
 * registration.state_store[151]: store=0x403100, end=0x403107, level=-2, width=4
 * registration.state_store[152]: store=0x403115, end=0x40311C, level=59, width=4
 * registration.state_store[153]: store=0x403130, end=0x403137, level=59, width=4
 * registration.state_store[154]: store=0x403141, end=0x403148, level=-2, width=4
 * registration.state_store[155]: store=0x40315C, end=0x403163, level=-2, width=4
 * registration.state_store[156]: store=0x4031C8, end=0x4031CF, level=61, width=4
 * registration.state_store[157]: store=0x4031D0, end=0x4031D7, level=62, width=4
 * registration.state_store[158]: store=0x403201, end=0x403208, level=61, width=4
 * registration.state_store[159]: store=0x403223, end=0x40322A, level=-2, width=4
 * registration.state_store[160]: store=0x40329C, end=0x4032A3, level=63, width=4
 * registration.state_store[161]: store=0x4032B5, end=0x4032BC, level=-2, width=4
 * registration.state_store[162]: store=0x403334, end=0x40333B, level=64, width=4
 * registration.state_store[163]: store=0x40333C, end=0x403343, level=65, width=4
 * registration.state_store[164]: store=0x403355, end=0x40335C, level=64, width=4
 * registration.state_store[165]: store=0x403390, end=0x403397, level=-2, width=4
 * registration.state_store[166]: store=0x403409, end=0x403410, level=66, width=4
 * registration.state_store[167]: store=0x403411, end=0x403418, level=67, width=4
 * registration.state_store[168]: store=0x40342A, end=0x403431, level=66, width=4
 * registration.state_store[169]: store=0x40344C, end=0x403453, level=-2, width=4
 * registration.state_store[170]: store=0x4034DE, end=0x4034E5, level=68, width=4
 * registration.state_store[171]: store=0x4034EE, end=0x4034F5, level=-2, width=4
 * registration.state_store[172]: store=0x403503, end=0x40350A, level=-2, width=4
 * registration.state_store[173]: store=0x40351E, end=0x403525, level=-2, width=4
 * registration.state_store[174]: store=0x403598, end=0x40359F, level=69, width=4
 * registration.state_store[175]: store=0x4035C9, end=0x4035D0, level=-2, width=4
 * registration.state_store[176]: store=0x40365A, end=0x403661, level=70, width=4
 * registration.state_store[177]: store=0x403662, end=0x403669, level=71, width=4
 * registration.state_store[178]: store=0x403672, end=0x403679, level=-2, width=4
 * registration.state_store[179]: store=0x403687, end=0x40368E, level=70, width=4
 * registration.state_store[180]: store=0x4036A2, end=0x4036A9, level=70, width=4
 * registration.state_store[181]: store=0x4036B3, end=0x4036BA, level=-2, width=4
 * registration.state_store[182]: store=0x4036CE, end=0x4036D5, level=-2, width=4
 * registration.state_store[183]: store=0x40374B, end=0x403752, level=72, width=4
 * registration.state_store[184]: store=0x403753, end=0x40375A, level=73, width=4
 * registration.state_store[185]: store=0x403784, end=0x40378B, level=72, width=4
 * registration.state_store[186]: store=0x4037A6, end=0x4037AD, level=-2, width=4
 * registration.state_store[187]: store=0x403831, end=0x403838, level=74, width=4
 * registration.state_store[188]: store=0x40384A, end=0x403851, level=-2, width=4
 * registration.state_store[189]: store=0x4038DD, end=0x4038E4, level=75, width=4
 * registration.state_store[190]: store=0x4038E5, end=0x4038EC, level=76, width=4
 * registration.state_store[191]: store=0x4038FE, end=0x403905, level=75, width=4
 * registration.state_store[192]: store=0x403939, end=0x403940, level=-2, width=4
 * registration.state_store[193]: store=0x4039C4, end=0x4039CB, level=77, width=4
 * registration.state_store[194]: store=0x4039CC, end=0x4039D3, level=78, width=4
 * registration.state_store[195]: store=0x4039E5, end=0x4039EC, level=77, width=4
 * registration.state_store[196]: store=0x403A07, end=0x403A0E, level=-2, width=4
 * registration.state_store[197]: store=0x403A68, end=0x403A6F, level=79, width=4
 * registration.state_store[198]: store=0x403AA1, end=0x403AA8, level=-2, width=4
 * registration.state_store[199]: store=0x403B07, end=0x403B0E, level=80, width=4
 * registration.state_store[200]: store=0x403B58, end=0x403B5F, level=-2, width=4
 * registration.state_store[201]: store=0x403BBE, end=0x403BC5, level=81, width=4
 * registration.state_store[202]: store=0x403BFA, end=0x403C01, level=-2, width=4
 * registration.state_store[203]: store=0x403C60, end=0x403C67, level=82, width=4
 * registration.state_store[204]: store=0x403C72, end=0x403C79, level=83, width=4
 * registration.state_store[205]: store=0x403CAB, end=0x403CB2, level=82, width=4
 * registration.state_store[206]: store=0x403CFE, end=0x403D05, level=-2, width=4
 * registration.state_store[207]: store=0x403D64, end=0x403D6B, level=84, width=4
 * registration.state_store[208]: store=0x403D76, end=0x403D7D, level=85, width=4
 * registration.state_store[209]: store=0x403DAF, end=0x403DB6, level=84, width=4
 * registration.state_store[210]: store=0x403DDD, end=0x403DE4, level=84, width=4
 * registration.state_store[211]: store=0x403DF1, end=0x403DF8, level=-2, width=4
 * registration.state_store[212]: store=0x403E57, end=0x403E5E, level=86, width=4
 * registration.state_store[213]: store=0x403E7A, end=0x403E81, level=-2, width=4
 * registration.state_store[214]: store=0x403E8B, end=0x403E92, level=87, width=4
 * registration.state_store[215]: store=0x403EA6, end=0x403EAD, level=-2, width=4
 * registration.state_store[216]: store=0x403ED1, end=0x403ED8, level=-2, width=4
 * registration.state_store[217]: store=0x403F13, end=0x403F1A, level=88, width=4
 * registration.state_store[218]: store=0x403F2E, end=0x403F35, level=-2, width=4
 * registration.state_store[219]: store=0x403F50, end=0x403F57, level=89, width=4
 * registration.state_store[220]: store=0x403F6B, end=0x403F72, level=-2, width=4
 * registration.state_store[221]: store=0x403FEC, end=0x403FF3, level=90, width=4
 * registration.state_store[222]: store=0x40400F, end=0x404016, level=-2, width=4
 * registration.state_store[223]: store=0x404020, end=0x404027, level=91, width=4
 * registration.state_store[224]: store=0x404043, end=0x40404A, level=-2, width=4
 * registration.state_store[225]: store=0x40405F, end=0x404066, level=-2, width=4
 * registration.state_store[226]: store=0x404066, end=0x40406D, level=-2, width=4
 * registration.state_store[227]: store=0x4040A8, end=0x4040AF, level=92, width=4
 * registration.state_store[228]: store=0x4040B0, end=0x4040B7, level=93, width=4
 * registration.state_store[229]: store=0x4040B8, end=0x4040BF, level=92, width=4
 * registration.state_store[230]: store=0x4040C2, end=0x4040C9, level=92, width=4
 * registration.state_store[231]: store=0x4040DD, end=0x4040E4, level=92, width=4
 * registration.state_store[232]: store=0x4040F7, end=0x4040FE, level=-2, width=4
 * registration.state_store[233]: store=0x404112, end=0x404119, level=-2, width=4
 * registration.state_store[234]: store=0x404198, end=0x40419F, level=94, width=4
 * registration.state_store[235]: store=0x4041BE, end=0x4041C5, level=95, width=4
 * registration.state_store[236]: store=0x4041E4, end=0x4041EB, level=94, width=4
 * registration.state_store[237]: store=0x4041FF, end=0x404206, level=94, width=4
 * registration.state_store[238]: store=0x404207, end=0x40420E, level=-2, width=4
 * registration.state_store[239]: store=0x404222, end=0x404229, level=-2, width=4
 * registration.state_store[240]: store=0x40427A, end=0x404281, level=96, width=4
 * registration.state_store[241]: store=0x404282, end=0x404289, level=97, width=4
 * registration.state_store[242]: store=0x404293, end=0x40429A, level=96, width=4
 * registration.state_store[243]: store=0x4042BE, end=0x4042C5, level=-2, width=4
 * registration.state_store[244]: store=0x4042D9, end=0x4042E0, level=-2, width=4
 * registration.state_store[245]: store=0x40431B, end=0x404322, level=98, width=4
 * registration.state_store[246]: store=0x404323, end=0x40432A, level=99, width=4
 * registration.state_store[247]: store=0x404346, end=0x40434D, level=98, width=4
 * registration.state_store[248]: store=0x404371, end=0x404378, level=-2, width=4
 * registration.state_store[249]: store=0x40438C, end=0x404393, level=-2, width=4
 * registration.state_store[250]: store=0x4043CE, end=0x4043D5, level=100, width=4
 * registration.state_store[251]: store=0x4043D6, end=0x4043DD, level=101, width=4
 * registration.state_store[252]: store=0x4043E7, end=0x4043EE, level=100, width=4
 * registration.state_store[253]: store=0x404418, end=0x40441F, level=-2, width=4
 * registration.state_store[254]: store=0x404433, end=0x40443A, level=-2, width=4
 * registration.state_store[255]: store=0x404475, end=0x40447C, level=102, width=4
 * registration.state_store[256]: store=0x40447D, end=0x404484, level=103, width=4
 * registration.state_store[257]: store=0x4044A6, end=0x4044AD, level=102, width=4
 * registration.state_store[258]: store=0x4044D7, end=0x4044DE, level=-2, width=4
 * registration.state_store[259]: store=0x4044F2, end=0x4044F9, level=-2, width=4
 * registration.state_store[260]: store=0x40452D, end=0x404534, level=104, width=4
 * registration.state_store[261]: store=0x404535, end=0x40453C, level=105, width=4
 * registration.state_store[262]: store=0x40454C, end=0x404553, level=104, width=4
 * registration.state_store[263]: store=0x40455B, end=0x404562, level=106, width=4
 * registration.state_store[264]: store=0x40456A, end=0x404571, level=104, width=4
 * registration.state_store[265]: store=0x4045A2, end=0x4045A9, level=-2, width=4
 * registration.state_store[266]: store=0x4045BD, end=0x4045C4, level=-2, width=4
 * registration.state_store[267]: store=0x4045F8, end=0x4045FF, level=107, width=4
 * registration.state_store[268]: store=0x404600, end=0x404607, level=108, width=4
 * registration.state_store[269]: store=0x40461A, end=0x404621, level=107, width=4
 * registration.state_store[270]: store=0x404629, end=0x404630, level=109, width=4
 * registration.state_store[271]: store=0x404638, end=0x40463F, level=107, width=4
 * registration.state_store[272]: store=0x404673, end=0x40467A, level=-2, width=4
 * registration.state_store[273]: store=0x40468E, end=0x404695, level=-2, width=4
 * registration.cookies: magic=0x0, gs=-28, gs_xor=0, eh=-308, eh_xor=0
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
int32_t sub_4015E0(void) {
    struct frame_4015E0 {
        uint8_t gap0[40];
        uint32_t var_m148;
        int32_t var_m144;
        int64_t var_m140;
        uint8_t gap38[16];
        uint64_t var_m128;
        int32_t var_m120;
        int32_t var_m11C;
        int32_t var_m118;
        int32_t var_m114;
        int32_t var_m110;
        int32_t var_m10C;
        int32_t var_m108;
        int32_t var_m104;
        int32_t var_m100;
        int32_t var_mFC;
        int32_t var_mF8;
        int32_t var_mF4;
        uint8_t gap80[40];
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        int32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        uint8_t gapCC[40];
        uint32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        uint32_t var_m68;
        uint32_t var_m64;
        uint8_t var_m60[64];
        int32_t var_m20;
        uint8_t gap154[8];
        int32_t var_m14;
        uint8_t gap160[8];
        int32_t var_m8;
        uint8_t var_m4[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4015E0) + 15];
    struct frame_4015E0 *const stack_storage = (struct frame_4015E0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4015E0 __neverd_frame;
    struct frame_4015E0 *const stack_storage = &__neverd_frame;
#endif
    int64_t t184;
    int64_t t184_2;
    int32_t t81_1;
    int32_t t81_106;
    int32_t t81_121;
    int32_t t81_124;
    int32_t t81_125;
    int32_t t81_126;
    int32_t t81_141;
    int32_t t81_144;
    int32_t t81_155;
    int32_t t81_16;
    int32_t t81_161;
    int32_t t81_169;
    int32_t t81_175;
    int32_t t81_179;
    int32_t t81_183;
    int32_t t81_185;
    int32_t t81_190;
    int32_t t81_192;
    int32_t t81_196;
    int32_t t81_198;
    int32_t t81_202;
    int32_t t81_204;
    int32_t t81_22;
    int32_t t81_221;
    int32_t t81_223;
    int32_t t81_233;
    int32_t t81_235;
    int32_t t81_245;
    int32_t t81_247;
    int32_t t81_259;
    int32_t t81_269;
    int32_t t81_28;
    int32_t t81_280;
    uint32_t t81_281;
    int32_t t81_286;
    int32_t t81_294;
    uint32_t t81_299;
    int32_t t81_304;
    uint32_t t81_31;
    int32_t t81_313;
    int32_t t81_326;
    uint32_t t81_33;
    int32_t t81_334;
    int32_t t81_345;
    int32_t t81_354;
    int32_t t81_362;
    int32_t t81_372;
    int32_t t81_381;
    int32_t t81_39;
    int32_t t81_397;
    int32_t t81_406;
    int32_t t81_415;
    int32_t t81_426;
    int32_t t81_436;
    int32_t t81_451;
    int32_t t81_462;
    int32_t t81_474;
    int32_t t81_48;
    int32_t t81_486;
    int32_t t81_498;
    int32_t t81_499;
    int32_t t81_504;
    int32_t t81_506;
    uint32_t t81_51;
    int32_t t81_512;
    int32_t t81_518;
    int32_t t81_519;
    int32_t t81_523;
    int32_t t81_528;
    int32_t t81_529;
    uint32_t t81_53;
    int32_t t81_548;
    int32_t t81_558;
    int32_t t81_561;
    int32_t t81_574;
    int32_t t81_580;
    int32_t t81_582;
    int32_t t81_589;
    int32_t t81_590;
    int32_t t81_597;
    int32_t t81_603;
    uint32_t t81_607;
    uint32_t t81_609;
    int32_t t81_615;
    uint32_t t81_618;
    int32_t t81_62;
    uint32_t t81_620;
    uint32_t t81_625;
    uint32_t t81_627;
    int32_t t81_633;
    uint32_t t81_635;
    uint32_t t81_637;
    uint32_t t81_641;
    uint32_t t81_643;
    int32_t t81_650;
    int32_t t81_657;
    int32_t t81_72;
    int32_t t81_74;
    int32_t t81_75;
    int32_t t81_8;
    int32_t t81_84;
    int32_t t81_94;
    int32_t t81_96;
    int32_t t81_97;
    int32_t v435;
    int32_t v441;
    int32_t v454;
    int32_t v456;
    int32_t v462;
    _BitInt(80) v531;
    _BitInt(80) v532;

    t81_1 = *(int32_t *)(uintptr_t)(&g_40B000_bytes.b[4544]);
    stack_storage->var_m20 = t81_1 ^ (uintptr_t)&stack_storage->var_m4;
    stack_storage->var_m74 = 1;
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[0];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[0] /* "Start of exception test\n" */, 0);
    stack_storage->var_m70 = 0;
    stack_storage->var_m7C = 0;
    stack_storage->var_m7C = stack_storage->var_m7C + 0xFFF;
    stack_storage->var_m6C = (uintptr_t)&stack_storage->var_m64;
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[28];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[28] /* "    test1..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mF4 = 1;
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
        stack_storage->var_mF4 = 0;
    } __finally {
        /* finally handler @ 0x401694 */
        if (stack_storage->var_mF4 == 0) {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
        }
    }
    if ((int32_t)stack_storage->var_m64 != 2) {
        t81_8 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_8;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[44];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[44] /* "failed, count = %d\n" */, t81_8);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[64];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[64] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[76];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[76] /* "    test2..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m64) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }
    if ((int32_t)stack_storage->var_m64 != 1) {
        t81_16 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_16;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[92];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[92] /* "failed, count = %d\n" */, t81_16);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[112];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[112] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[124];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[124] /* "    test3..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m64 = stack_storage->var_m64 - 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
        *(uint32_t *)&stack_storage->var_m140 = 0;
        stack_storage->var_m144 = 0;
        stack_storage->var_m148 = 0xC0000095;
        _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m64) {
        stack_storage->var_m64 = stack_storage->var_m64 - 1;
    }
    if ((int32_t)stack_storage->var_m64 != 0xFFFFFFFF) {
        t81_22 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_22;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[140];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[140] /* "failed, count = %d\n" */, t81_22);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[160];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[160] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[172];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[172] /* "    test4..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
        *(uint32_t *)&stack_storage->var_m140 = 0;
        stack_storage->var_m144 = 0;
        stack_storage->var_m148 = 0xC0000095;
        _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m64) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }
    if ((int32_t)stack_storage->var_m64 != 2) {
        t81_28 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_28;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[188];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[188] /* "failed, count = %d\n" */, t81_28);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[208];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[208] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[220];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[220] /* "    test5..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        t81_31 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
        t81_33 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
        *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_31 + t81_33;
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m64) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }
    if ((int32_t)stack_storage->var_m64 != 2) {
        t81_39 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_39;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[236];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[236] /* "failed, count = %d\n" */, t81_39);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[256];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[256] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[268];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[268] /* "    test6..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_mC4 = 1;
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            stack_storage->var_m148 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
            __asm { fwait };
            stack_storage->var_mC4 = 0;
        } __finally {
            /* finally handler @ 0x401912 */
            if (stack_storage->var_mC4) {
                stack_storage->var_m64 = stack_storage->var_m64 + 1;
            }
        }
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m64) {
        if ((int32_t)stack_storage->var_m64 == 2) {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
        }
    }
    if ((int32_t)stack_storage->var_m64 != 3) {
        t81_48 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_48;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[284];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[284] /* "failed, count = %d\n" */, t81_48);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[304];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[304] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[316];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[316] /* "    test7..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_mC8 = 1;
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_51 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_53 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_51 + t81_53;
            __asm { fwait };
            stack_storage->var_mC8 = 0;
        } __finally {
            /* finally handler @ 0x4019D1 */
            if (stack_storage->var_mC8) {
                stack_storage->var_m64 = stack_storage->var_m64 + 1;
            }
        }
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m64) {
        if ((int32_t)stack_storage->var_m64 == 2) {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
        }
    }
    if ((int32_t)stack_storage->var_m64 != 3) {
        t81_62 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_62;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[332];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[332] /* "failed, count = %d\n" */, t81_62);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[352];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[352] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[364];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[364] /* "    test8..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0xC0000005;
        sub_401030(0xC0000005);
        __asm { fwait };
    } __except ((GetExceptionCode() == 0xC0000005) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }
    if ((int32_t)stack_storage->var_m64 != 2) {
        t81_72 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_72;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[380];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[380] /* "failed, count = %d\n" */, t81_72);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[400];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[400] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[412];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[412] /* "    test9..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
        t81_74 = stack_storage->var_m70;
        *(int32_t *)&stack_storage->var_m140 = t81_74;
        t81_75 = stack_storage->var_m6C;
        stack_storage->var_m144 = t81_75;
        sub_401050((void*)(uintptr_t)(t81_75), (void*)(uintptr_t)(t81_74), 0);
        __asm { fwait };
    } __except ((GetExceptionCode() == 0xC0000005) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }
    if ((int32_t)stack_storage->var_m64 != 2) {
        t81_84 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_84;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[428];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[428] /* "failed, count = %d\n" */, t81_84);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[448];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[448] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[460];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[460] /* "    test10..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uintptr_t)&stack_storage->var_m64;
        *(uint32_t *)&stack_storage->var_m140 = 0xC0000005;
        sub_401090(0xC0000005, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m64));
        __asm { fwait };
    } __except ((GetExceptionCode() == 0xC0000005) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        stack_storage->var_m64 = stack_storage->var_m64 - 1;
    }
    if ((int32_t)stack_storage->var_m64 != 0x62) {
        t81_94 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_94;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[476];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[476] /* "failed, count = %d\n" */, t81_94);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[496];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[496] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[508];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[508] /* "    test11..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uintptr_t)&stack_storage->var_m64;
        t81_96 = stack_storage->var_m70;
        *(int32_t *)&stack_storage->var_m140 = t81_96;
        t81_97 = stack_storage->var_m6C;
        stack_storage->var_m144 = t81_97;
        sub_401120(t81_97, t81_96, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m64));
        __asm { fwait };
    } __except ((GetExceptionCode() == 0xC0000005) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        stack_storage->var_m64 = stack_storage->var_m64 - 1;
    }
    if ((int32_t)stack_storage->var_m64 != 0x62) {
        t81_106 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_106;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[524];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[524] /* "failed, count = %d\n" */, t81_106);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[544];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[544] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[556];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[556] /* "    test12..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0xC0000005;
        sub_401030(0xC0000005);
        __asm { fwait };
    } __except ((GetExceptionCode() == 0xC0000005) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            sub_401030(0);
            __asm { fwait };
        } __except ((!GetExceptionCode()) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
            if ((int32_t)stack_storage->var_m64 != 1) {
                t81_121 = (int32_t)stack_storage->var_m64;
                *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_121;
                *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[572];
                sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[572] /* "failed, count = %d\n" */, t81_121);
            } else {
                *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[592];
                sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[592] /* "succeeded..." */, 0);
            }
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
        }
    }
    if ((int32_t)stack_storage->var_m64 != 2) {
        t81_124 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_124;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[608];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[608] /* "failed, count = %d\n" */, t81_124);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[628];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[628] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[640];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[640] /* "    test13..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
        t81_125 = stack_storage->var_m70;
        *(int32_t *)&stack_storage->var_m140 = t81_125;
        t81_126 = stack_storage->var_m6C;
        stack_storage->var_m144 = t81_126;
        sub_401050((void*)(uintptr_t)(t81_126), (void*)(uintptr_t)(t81_125), 0);
        __asm { fwait };
    } __except ((GetExceptionCode() == 0xC0000005) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            sub_401030(0);
            __asm { fwait };
        } __except ((!GetExceptionCode()) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
            if ((int32_t)stack_storage->var_m64 != 1) {
                t81_141 = (int32_t)stack_storage->var_m64;
                *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_141;
                *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[656];
                sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[656] /* "failed, count = %d\n" */, t81_141);
            } else {
                *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[676];
                sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[676] /* "succeeded..." */, 0);
            }
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
        }
    }
    if ((int32_t)stack_storage->var_m64 != 2) {
        t81_144 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_144;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[692];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[692] /* "failed, count = %d\n" */, t81_144);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[712];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[712] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[724];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[724] /* "    test14..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0xC0000005;
            sub_401030(0xC0000005);
            __asm { fwait };
        } __except ((GetExceptionCode() == 0xC0000005) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
            goto L_401FB9;
        }
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401FD1 */
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }
    goto L_401FDB;
L_401FB9:
    ;
L_401FDB:
    ;
    if ((int32_t)stack_storage->var_m64 != 2) {
        t81_155 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_155;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[740];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[740] /* "failed, count = %d\n" */, t81_155);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[760];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[760] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[772];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[772] /* "    test15..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40204B;
        #endif
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40203D */
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_40204B;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_40204B:
        __asm { fwait };
        goto L_40205A;
    } __finally {
        /* finally handler @ 0x40206F */
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }
L_40205A:
    ;
    if ((int32_t)stack_storage->var_m64 != 3) {
        t81_161 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_161;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[788];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[788] /* "failed, count = %d\n" */, t81_161);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[808];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[808] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[820];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[820] /* "    test16..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            __asm { fwait };
            __try {
                stack_storage->var_m64 = stack_storage->var_m64 + 1;
                *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0xC0000095;
                sub_401030(0xC0000095);
                __asm { fwait };
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                stack_storage->var_m64 = stack_storage->var_m64 + 1;
                __asm { fwait };
                goto L_402111;
            }
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x402129 */
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
        }
        goto L_402133;
L_402111:
        ;
L_402133:
        ;
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x402142 */
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }
    if ((int32_t)stack_storage->var_m64 != 4) {
        t81_169 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_169;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[836];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[836] /* "failed, count = %d\n" */, t81_169);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[856];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[856] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[868];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[868] /* "    test17..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4021B7;
        #endif
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4021AE */
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_4021B7;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_4021B7:
        ;
        __asm { fwait };
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x4021D4 */
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }
    if ((int32_t)stack_storage->var_m64 != 3) {
        t81_175 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_175;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[884];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[884] /* "failed, count = %d\n" */, t81_175);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[904];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[904] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[916];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[916] /* "    test18..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uintptr_t)&stack_storage->var_m64;
        *(uint32_t *)&stack_storage->var_m140 = 0xC0000005;
        sub_401280(0xC0000005, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m64));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x402249 */
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }
    if ((int32_t)stack_storage->var_m64 != 4) {
        t81_179 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_179;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[932];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[932] /* "failed, count = %d\n" */, t81_179);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[952];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[952] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[964];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[964] /* "    test19..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uintptr_t)&stack_storage->var_m64;
        sub_4014E0((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m64));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x4022B9 */
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }
    if ((int32_t)stack_storage->var_m64 != 5) {
        t81_183 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_183;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[980];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[980] /* "failed, count = %d\n" */, t81_183);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1000];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1000] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1012];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1012] /* "    test20..." */, 0);
    stack_storage->var_m64 = 0;
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[4544];
    t81_185 = stack_storage->var_m8;
    *(int32_t *)&stack_storage->var_m140 = t81_185;
    stack_storage->var_m144 = (uint32_t)(uintptr_t)sub_408218;
    if (!__neverd_eh4_setjmp((int32_t *)&stack_storage->var_m60, 3, sub_408218, t81_185, (uint32_t)(uintptr_t)&g_40B000_bytes.b[4544])) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 1;
        *(uint32_t *)&stack_storage->var_m140 = (uintptr_t)&stack_storage->var_m60;
        __neverd_eh_resume_jump((int32_t *)&stack_storage->var_m60, 1);
    }
    stack_storage->var_m64 = stack_storage->var_m64 + 1;
    if ((int32_t)stack_storage->var_m64 != 2) {
        t81_190 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_190;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1028];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1028] /* "failed, count = %d\n" */, t81_190);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1048];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1048] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1060];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1060] /* "    test21..." */, 0);
    stack_storage->var_m64 = 0;
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[4544];
    t81_192 = stack_storage->var_m8;
    *(int32_t *)&stack_storage->var_m140 = t81_192;
    stack_storage->var_m144 = (uint32_t)(uintptr_t)sub_408218;
    if (!__neverd_eh4_setjmp((int32_t *)&stack_storage->var_m60, 3, sub_408218, t81_192, (uint32_t)(uintptr_t)&g_40B000_bytes.b[4544])) {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4023BD */
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 1;
            *(int32_t *)&stack_storage->var_m140 = (uintptr_t)&stack_storage->var_m60;
            __neverd_eh_resume_jump((int32_t *)&stack_storage->var_m60, 1);
        }
    }
    stack_storage->var_m64 = stack_storage->var_m64 + 1;
    if ((int32_t)stack_storage->var_m64 != 3) {
        t81_196 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_196;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1076];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1076] /* "failed, count = %d\n" */, t81_196);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1096];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1096] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1108];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1108] /* "    test22..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[4544];
        t81_198 = stack_storage->var_m8;
        *(int32_t *)&stack_storage->var_m140 = t81_198;
        stack_storage->var_m144 = (uint32_t)(uintptr_t)sub_408218;
        if (!__neverd_eh4_setjmp((int32_t *)&stack_storage->var_m60, 3, sub_408218, t81_198, (uint32_t)(uintptr_t)&g_40B000_bytes.b[4544])) {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
        } else {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
        }
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x402466 */
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        if ((int32_t)stack_storage->var_m64 == 2) {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 1;
            *(int32_t *)&stack_storage->var_m140 = (uintptr_t)&stack_storage->var_m60;
            __neverd_eh_resume_jump((int32_t *)&stack_storage->var_m60, 1);
        }
    }
    if ((int32_t)stack_storage->var_m64 != 5) {
        t81_202 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_202;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1124];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1124] /* "failed, count = %d\n" */, t81_202);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1144];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1144] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1156];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1156] /* "    test23..." */, 0);
    stack_storage->var_m64 = 0;
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[4544];
    t81_204 = stack_storage->var_m8;
    *(int32_t *)&stack_storage->var_m140 = t81_204;
    stack_storage->var_m144 = (uint32_t)(uintptr_t)sub_408218;
    if (!__neverd_eh4_setjmp((int32_t *)&stack_storage->var_m60, 3, sub_408218, t81_204, (uint32_t)(uintptr_t)&g_40B000_bytes.b[4544])) {
        __asm { fwait };
        __try {
            __asm { fwait };
            __try {
                stack_storage->var_m64 = stack_storage->var_m64 + 1;
                *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
                *(uint32_t *)&stack_storage->var_m140 = 0;
                stack_storage->var_m144 = 0;
                stack_storage->var_m148 = 0xC0000095;
                _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x402522 */
                stack_storage->var_m64 = stack_storage->var_m64 + 1;
                *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 1;
                *(int32_t *)&stack_storage->var_m140 = (uintptr_t)&stack_storage->var_m60;
                __neverd_eh_resume_jump((int32_t *)&stack_storage->var_m60, 1);
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            goto L_402566;
        }
    }
    stack_storage->var_m64 = stack_storage->var_m64 + 1;
L_402566:
    ;
    if ((int32_t)stack_storage->var_m64 != 3) {
        t81_221 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_221;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1172];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1172] /* "failed, count = %d\n" */, t81_221);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1192];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1192] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1204];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1204] /* "    test24..." */, 0);
    stack_storage->var_m64 = 0;
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[4544];
    t81_223 = stack_storage->var_m8;
    *(int32_t *)&stack_storage->var_m140 = t81_223;
    stack_storage->var_m144 = (uint32_t)(uintptr_t)sub_408218;
    if (!__neverd_eh4_setjmp((int32_t *)&stack_storage->var_m60, 3, sub_408218, t81_223, (uint32_t)(uintptr_t)&g_40B000_bytes.b[4544])) {
        __asm { fwait };
        __try {
            __asm { fwait };
            __try {
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m64 = stack_storage->var_m64 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_m140 = 0;
                        stack_storage->var_m144 = 0;
                        stack_storage->var_m148 = 0xC0000095;
                        _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x402611 */
                        stack_storage->var_m64 = stack_storage->var_m64 + 1;
                    }
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x40262A */
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 1;
                    *(int32_t *)&stack_storage->var_m140 = (uintptr_t)&stack_storage->var_m60;
                    __neverd_eh_resume_jump((int32_t *)&stack_storage->var_m60, 1);
                }
            } __finally {
                /* finally handler @ 0x40264F */
                stack_storage->var_m64 = stack_storage->var_m64 + 1;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            goto L_402687;
        }
    }
    stack_storage->var_m64 = stack_storage->var_m64 + 1;
L_402687:
    ;
    if ((int32_t)stack_storage->var_m64 != 5) {
        t81_233 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_233;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1220];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1220] /* "failed, count = %d\n" */, t81_233);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1240];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1240] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1252];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1252] /* "    test25..." */, 0);
    stack_storage->var_m64 = 0;
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[4544];
    t81_235 = stack_storage->var_m8;
    *(int32_t *)&stack_storage->var_m140 = t81_235;
    stack_storage->var_m144 = (uint32_t)(uintptr_t)sub_408218;
    if (__neverd_eh4_setjmp((int32_t *)&stack_storage->var_m60, 3, sub_408218, t81_235, (uint32_t)(uintptr_t)&g_40B000_bytes.b[4544])) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    } else {
        __asm { fwait };
        __try {
            __asm { fwait };
            __try {
                __asm { fwait };
                __try {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uintptr_t)&stack_storage->var_m64;
                    *(uint32_t *)&stack_storage->var_m140 = (uintptr_t)&stack_storage->var_m60;
                    sub_4011C0((uintptr_t)&stack_storage->var_m60, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m64));
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402728 */
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x402741 */
                stack_storage->var_m64 = stack_storage->var_m64 + 1;
            }
            __asm { fwait };
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
        }
    }
    if ((int32_t)stack_storage->var_m64 != 7) {
        t81_245 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_245;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1268];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1268] /* "failed, count = %d\n" */, t81_245);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1288];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1288] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1300];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1300] /* "    test26..." */, 0);
    stack_storage->var_m64 = 0;
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[4544];
    t81_247 = stack_storage->var_m8;
    *(int32_t *)&stack_storage->var_m140 = t81_247;
    stack_storage->var_m144 = (uint32_t)(uintptr_t)sub_408218;
    if (!__neverd_eh4_setjmp((int32_t *)&stack_storage->var_m60, 3, sub_408218, t81_247, (uint32_t)(uintptr_t)&g_40B000_bytes.b[4544])) {
        __asm { fwait };
        __try {
            __asm { fwait };
            __try {
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m64 = stack_storage->var_m64 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uintptr_t)&stack_storage->var_m64;
                        *(uint32_t *)&stack_storage->var_m140 = (uintptr_t)&stack_storage->var_m60;
                        sub_4011C0((uintptr_t)&stack_storage->var_m60, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m64));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x402822 */
                        stack_storage->var_m64 = stack_storage->var_m64 + 1;
                    }
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x40283B */
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 1;
                    *(uint32_t *)&stack_storage->var_m140 = (uintptr_t)&stack_storage->var_m60;
                    __neverd_eh_resume_jump((int32_t *)&stack_storage->var_m60, 1);
                }
            } __finally {
                /* finally handler @ 0x402860 */
                stack_storage->var_m64 = stack_storage->var_m64 + 1;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            goto L_402898;
        }
    }
    stack_storage->var_m64 = stack_storage->var_m64 + 1;
L_402898:
    ;
    if ((int32_t)stack_storage->var_m64 != 8) {
        t81_259 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_259;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1316];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1316] /* "failed, count = %d\n" */, t81_259);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1336];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1336] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1348];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1348] /* "    test27..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uintptr_t)&stack_storage->var_m64;
            sub_401430((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m64));
            __asm { fwait };
        } __except (sub_401360(GetExceptionInformation(), (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m64))) {
            stack_storage->var_m64 = stack_storage->var_m64 + 2;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 3;
    }
    if ((int32_t)stack_storage->var_m64 != 0x37) {
        t81_269 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_269;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1364];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1364] /* "failed, count = %d\n" */, t81_269);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1384];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1384] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1396];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1396] /* "    test28..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uintptr_t)&stack_storage->var_m64;
        *(uint32_t *)&stack_storage->var_m140 = 0x10000;
        stack_storage->var_m144 = 0x7FFF0000;
        sub_401000(0x7FFF0000, 0x10000, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m64));
        __asm { fwait };
    } __except ((GetExceptionCode() == 0xC0000095) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }
    if ((int32_t)stack_storage->var_m64 != 2) {
        t81_280 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_280;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1412];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1412] /* "failed, count = %d\n" */, t81_280);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1432];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1432] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1444];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1444] /* "    test29..." */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1460];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1460] /* "skipped\n" */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1472];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1472] /* "    test30..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 0;
    goto L_402A62;
    while (1) {
        t81_281 = stack_storage->var_m68;
        stack_storage->var_m68 = t81_281 + 1;
L_402A62:
        ;
        if (stack_storage->var_m68 < 10) {
            __asm { fwait };
            __try {
                if (((int32_t)stack_storage->var_m68 & 1) == 0) {
                    __asm { fwait };
                    continue;
                }
                stack_storage->var_m64 = stack_storage->var_m64 + 1;
                __asm { fwait };
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                stack_storage->var_m64 = stack_storage->var_m64 + 0x28;
            }
            stack_storage->var_m64 = stack_storage->var_m64 + 2;
            t81_281 = stack_storage->var_m68;
            stack_storage->var_m68 = t81_281 + 1;
            goto L_402A62;
        }
        break;
    }
    if ((int32_t)stack_storage->var_m64 != 0xF) {
        t81_286 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_286;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1488];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1488] /* "failed, count = %d\n" */, t81_286);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1508];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1508] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1520];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1520] /* "    test31..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 0;
    goto L_402B07;
L_402B31:
    ;
    while (1) {
        stack_storage->var_m68 = stack_storage->var_m68 + 1;
L_402B07:
        ;
        if (stack_storage->var_m68 < 10) {
            __asm { fwait };
            __try {
                if (((int32_t)stack_storage->var_m68 & 1) == 0) {
                    __asm { fwait };
                    goto L_402B31;
                }
                stack_storage->var_m64 = stack_storage->var_m64 + 1;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x402B4D */
                stack_storage->var_m64 = stack_storage->var_m64 + 2;
            }
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            continue;
        }
        if ((int32_t)stack_storage->var_m64 != 0x28) {
            t81_294 = (int32_t)stack_storage->var_m64;
            *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_294;
            *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1536];
            sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1536] /* "failed, count = %d\n" */, t81_294);
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1556];
            sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1556] /* "succeeded\n" */, 0);
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1568];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1568] /* "    test32..." */, 0);
        stack_storage->var_m64 = 0;
        stack_storage->var_m68 = 0;
        goto L_402BAE;
    }
    while (1) {
        t81_299 = stack_storage->var_m68;
        stack_storage->var_m68 = t81_299 + 1;
L_402BAE:
        ;
        if (stack_storage->var_m68 < 10) {
            __asm { fwait };
            __try {
                __asm { fwait };
                __try {
                    if (((int32_t)stack_storage->var_m68 & 1) == 0) {
                        __asm { fwait };
                        continue;
                    }
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 10;
                }
                stack_storage->var_m64 = stack_storage->var_m64 + 2;
                __asm { fwait };
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                stack_storage->var_m64 = stack_storage->var_m64 + 0x14;
            }
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_299 = stack_storage->var_m68;
            stack_storage->var_m68 = t81_299 + 1;
            goto L_402BAE;
        }
        break;
    }
    if ((int32_t)stack_storage->var_m64 != 0x1E) {
        t81_304 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_304;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1584];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1584] /* "failed, count = %d\n" */, t81_304);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1604];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1604] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1616];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1616] /* "    test33..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 0;
    goto L_402C8E;
L_402CC4:
    ;
    while (1) {
        stack_storage->var_m68 = stack_storage->var_m68 + 1;
L_402C8E:
        ;
        if (stack_storage->var_m68 < 10) {
            __asm { fwait };
            __try {
                __asm { fwait };
                __try {
                    if (((int32_t)stack_storage->var_m68 & 1) == 0) {
                        __asm { fwait };
                        goto L_402CC4;
                    }
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402CE0 */
                    stack_storage->var_m64 = stack_storage->var_m64 + 2;
                }
                stack_storage->var_m64 = stack_storage->var_m64 + 3;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x402D02 */
                stack_storage->var_m64 = stack_storage->var_m64 + 4;
            }
            stack_storage->var_m64 = stack_storage->var_m64 + 5;
            continue;
        }
        if ((int32_t)stack_storage->var_m64 != 0x69) {
            t81_313 = (int32_t)stack_storage->var_m64;
            *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_313;
            *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1632];
            sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1632] /* "failed, count = %d\n" */, t81_313);
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1652];
            sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1652] /* "succeeded\n" */, 0);
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1664];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1664] /* "    test34..." */, 0);
        stack_storage->var_m64 = 0;
        stack_storage->var_m68 = 0;
        goto L_402D66;
    }
L_402D5D:
    ;
    stack_storage->var_m68 = stack_storage->var_m68 + 1;
L_402D66:
    ;
    if (stack_storage->var_m68 < 10) {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402D5D;
        #endif
        __try {
            if (((int32_t)stack_storage->var_m68 & 1) == 0) {
                stack_storage->var_m64 = stack_storage->var_m64 + 1;
            }
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x402D94 */
            stack_storage->var_m64 = stack_storage->var_m64 + 2;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_402D5D;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    }
    if ((int32_t)stack_storage->var_m64 != 0x19) {
        t81_326 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_326;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1680];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1680] /* "failed, count = %d\n" */, t81_326);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1700];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1700] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1712];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1712] /* "    test35..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 0;
    goto L_402DFA;
    while (1) {
        stack_storage->var_m68 = stack_storage->var_m68 + 1;
L_402DFA:
        ;
        if (stack_storage->var_m68 < 10) {
            __asm { fwait };
            __try {
                __asm { fwait };
                #if defined(__clang__) && defined(_MSC_VER)
                {
                    extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                    extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                    int __neverd_seh_state[16];
                    if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402E42;
                #endif
                __try {
                    if (((int32_t)stack_storage->var_m68 & 1) == 0) {
                        stack_storage->var_m64 = stack_storage->var_m64 + 1;
                    }
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402E34 */
                    stack_storage->var_m64 = stack_storage->var_m64 + 2;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_402E42;
                    #endif
                }
                #if defined(__clang__) && defined(_MSC_VER)
                }
                #endif
L_402E42:
                __asm { fwait };
                continue;
            } __finally {
                /* finally handler @ 0x402E6F */
                stack_storage->var_m64 = stack_storage->var_m64 + 5;
            }
        }
        break;
    }
    if ((int32_t)stack_storage->var_m64 != 0x4B) {
        t81_334 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_334;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1728];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1728] /* "failed, count = %d\n" */, t81_334);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1748];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1748] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1760];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1760] /* "    test36..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 0;
    goto L_402ED3;
L_402ECA:
    ;
    stack_storage->var_m68 = stack_storage->var_m68 + 1;
L_402ED3:
    ;
    if (stack_storage->var_m68 < 10) {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402ECA;
        #endif
        __try {
            __asm { fwait };
            __try {
                if (((int32_t)stack_storage->var_m68 & 1) == 0) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x402F09 */
                stack_storage->var_m64 = stack_storage->var_m64 + 2;
            }
            stack_storage->var_m64 = stack_storage->var_m64 + 4;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x402F2B */
            stack_storage->var_m64 = stack_storage->var_m64 + 5;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_402ECA;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    }
    if ((int32_t)stack_storage->var_m64 != 0x73) {
        t81_345 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_345;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1776];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1776] /* "failed, count = %d\n" */, t81_345);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1796];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1796] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1808];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1808] /* "    test37..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 0;
    while (1) {
        if (stack_storage->var_m68 < 10) {
            __asm { fwait };
            __try {
                if ((int32_t)stack_storage->var_m68 & 1) {
                    __asm { fwait };
                    goto L_402FEA;
                }
                stack_storage->var_m64 = stack_storage->var_m64 + 1;
                __asm { fwait };
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                stack_storage->var_m64 = stack_storage->var_m64 + 0x28;
            }
            stack_storage->var_m64 = stack_storage->var_m64 + 2;
            stack_storage->var_m68 = stack_storage->var_m68 + 1;
            continue;
        }
        break;
    }
L_402FEA:
    ;
    if ((int32_t)stack_storage->var_m64 != 3) {
        t81_354 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_354;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1824];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1824] /* "failed, count = %d\n" */, t81_354);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1844];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1844] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1856];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1856] /* "    test38..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 0;
    while (1) {
        if (stack_storage->var_m68 < 10) {
            __asm { fwait };
            __try {
                if ((int32_t)stack_storage->var_m68 & 1) {
                    __asm { fwait };
                    goto L_403060;
                }
                stack_storage->var_m64 = stack_storage->var_m64 + 1;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40307C */
                stack_storage->var_m64 = stack_storage->var_m64 + 2;
            }
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            stack_storage->var_m68 = stack_storage->var_m68 + 1;
            continue;
        }
        break;
    }
L_403060:
    ;
    if ((int32_t)stack_storage->var_m64 != 8) {
        t81_362 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_362;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1872];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1872] /* "failed, count = %d\n" */, t81_362);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1892];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1892] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1904];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1904] /* "    test39..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 0;
    while (1) {
        if (stack_storage->var_m68 < 10) {
            __asm { fwait };
            __try {
                __asm { fwait };
                __try {
                    if ((int32_t)stack_storage->var_m68 & 1) {
                        __asm { fwait };
                        goto L_403171;
                    }
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 10;
                }
                stack_storage->var_m64 = stack_storage->var_m64 + 2;
                __asm { fwait };
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                stack_storage->var_m64 = stack_storage->var_m64 + 0x14;
            }
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            stack_storage->var_m68 = stack_storage->var_m68 + 1;
            continue;
        }
        break;
    }
L_403171:
    ;
    if ((int32_t)stack_storage->var_m64 != 6) {
        t81_372 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_372;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1920];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1920] /* "failed, count = %d\n" */, t81_372);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1940];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1940] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1952];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1952] /* "    test40..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 0;
    while (1) {
        if (stack_storage->var_m68 < 10) {
            __asm { fwait };
            __try {
                __asm { fwait };
                __try {
                    if ((int32_t)stack_storage->var_m68 & 1) {
                        __asm { fwait };
                        goto L_4031F3;
                    }
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x40320F */
                    stack_storage->var_m64 = stack_storage->var_m64 + 2;
                }
                stack_storage->var_m64 = stack_storage->var_m64 + 3;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x403231 */
                stack_storage->var_m64 = stack_storage->var_m64 + 4;
            }
            stack_storage->var_m64 = stack_storage->var_m64 + 5;
            stack_storage->var_m68 = stack_storage->var_m68 + 1;
            continue;
        }
        break;
    }
L_4031F3:
    ;
    if ((int32_t)stack_storage->var_m64 != 0x15) {
        t81_381 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_381;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1968];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1968] /* "failed, count = %d\n" */, t81_381);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1988];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[1988] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2000];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2000] /* "    test41..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 0;
    if (stack_storage->var_m68 < 10) {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4032CF;
        #endif
        __try {
            if ((int32_t)stack_storage->var_m68 & 1) {
                stack_storage->var_m64 = stack_storage->var_m64 + 1;
            }
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4032C3 */
            stack_storage->var_m64 = stack_storage->var_m64 + 2;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_4032CF;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_4032CF:
        ;
    }
    if ((int32_t)stack_storage->var_m64 != 2) {
        t81_397 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_397;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2016];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2016] /* "failed, count = %d\n" */, t81_397);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2036];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2036] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2048];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2048] /* "    test42..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 0;
    if (stack_storage->var_m68 < 10) {
        __asm { fwait };
        __try {
            __asm { fwait };
            #if defined(__clang__) && defined(_MSC_VER)
            {
                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                int __neverd_seh_state[16];
                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403371;
            #endif
            __try {
                if ((int32_t)stack_storage->var_m68 & 1) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x403363 */
                stack_storage->var_m64 = stack_storage->var_m64 + 2;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_403371;
                #endif
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
L_403371:
            __asm { fwait };
            goto L_403383;
        } __finally {
            /* finally handler @ 0x40339E */
            stack_storage->var_m64 = stack_storage->var_m64 + 5;
        }
L_403383:
        ;
    }
    if ((int32_t)stack_storage->var_m64 != 7) {
        t81_406 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_406;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2064];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2064] /* "failed, count = %d\n" */, t81_406);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2084];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2084] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2096];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2096] /* "    test43..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 0;
    if (stack_storage->var_m68 < 10) {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403466;
        #endif
        __try {
            __asm { fwait };
            __try {
                if ((int32_t)stack_storage->var_m68 & 1) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x403438 */
                stack_storage->var_m64 = stack_storage->var_m64 + 2;
            }
            stack_storage->var_m64 = stack_storage->var_m64 + 4;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40345A */
            stack_storage->var_m64 = stack_storage->var_m64 + 5;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_403466;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_403466:
        ;
    }
    if ((int32_t)stack_storage->var_m64 != 0xB) {
        t81_415 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_415;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2112];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2112] /* "failed, count = %d\n" */, t81_415);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2132];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2132] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2144];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2144] /* "    test44..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 1;
    stack_storage->var_mA8 = stack_storage->var_m74;
    if (stack_storage->var_mA8) {
        if (stack_storage->var_mA8 != 1) {
            goto L_40352E;
        }
    } else {
        stack_storage->var_m64 = stack_storage->var_m64 + 100;
        goto L_40352E;
    }
    __asm { fwait };
    __try {
        if ((int32_t)stack_storage->var_m68 & 1) {
            __asm { fwait };
            goto L_40352E;
        }
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 0x28;
    }
    stack_storage->var_m64 = stack_storage->var_m64 + 2;
L_40352E:
    ;
    if ((int32_t)stack_storage->var_m64) {
        t81_426 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_426;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2160];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2160] /* "failed, count = %d\n" */, t81_426);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2180];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2180] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2192];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2192] /* "    test45..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 1;
    stack_storage->var_mAC = stack_storage->var_m74;
    if (stack_storage->var_mAC) {
        if (stack_storage->var_mAC != 1) {
            goto L_4035EA;
        }
    } else {
        stack_storage->var_m64 = stack_storage->var_m64 + 100;
        goto L_4035EA;
    }
    __asm { fwait };
    __try {
        if ((int32_t)stack_storage->var_m68 & 1) {
            __asm { fwait };
            goto L_4035BB;
        }
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x4035D7 */
        stack_storage->var_m64 = stack_storage->var_m64 + 2;
    }
    stack_storage->var_m64 = stack_storage->var_m64 + 3;
L_4035EA:
    while (1) {
        if ((int32_t)stack_storage->var_m64 != 2) {
            t81_436 = (int32_t)stack_storage->var_m64;
            *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_436;
            *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2208];
            sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2208] /* "failed, count = %d\n" */, t81_436);
            break;
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2228];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2228] /* "succeeded\n" */, 0);
        break;
L_4035BB:
        ;
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2240];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2240] /* "    test46..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 1;
    stack_storage->var_mB0 = stack_storage->var_m74;
    if (stack_storage->var_mB0) {
        if (stack_storage->var_mB0 != 1) {
            goto L_4036DE;
        }
    } else {
        stack_storage->var_m64 = stack_storage->var_m64 + 100;
        goto L_4036DE;
    }
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            if ((int32_t)stack_storage->var_m68 & 1) {
                __asm { fwait };
                goto L_4036DE;
            }
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            stack_storage->var_m64 = stack_storage->var_m64 + 10;
        }
        stack_storage->var_m64 = stack_storage->var_m64 + 2;
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 0x14;
    }
    stack_storage->var_m64 = stack_storage->var_m64 + 3;
L_4036DE:
    ;
    if ((int32_t)stack_storage->var_m64) {
        t81_451 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_451;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2256];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2256] /* "failed, count = %d\n" */, t81_451);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2276];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2276] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2288];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2288] /* "    test47..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 1;
    stack_storage->var_mB4 = stack_storage->var_m74;
    if (stack_storage->var_mB4) {
        if (stack_storage->var_mB4 != 1) {
            goto L_4037C7;
        }
    } else {
        stack_storage->var_m64 = stack_storage->var_m64 + 100;
        goto L_4037C7;
    }
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            if ((int32_t)stack_storage->var_m68 & 1) {
                __asm { fwait };
                goto L_403776;
            }
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x403792 */
            stack_storage->var_m64 = stack_storage->var_m64 + 2;
        }
        stack_storage->var_m64 = stack_storage->var_m64 + 3;
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x4037B4 */
        stack_storage->var_m64 = stack_storage->var_m64 + 4;
    }
    stack_storage->var_m64 = stack_storage->var_m64 + 5;
L_4037C7:
    while (1) {
        if ((int32_t)stack_storage->var_m64 != 6) {
            t81_462 = (int32_t)stack_storage->var_m64;
            *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_462;
            *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2304];
            sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2304] /* "failed, count = %d\n" */, t81_462);
            break;
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2324];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2324] /* "succeeded\n" */, 0);
        break;
L_403776:
        ;
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2336];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2336] /* "    test48..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 1;
    stack_storage->var_mB8 = stack_storage->var_m74;
    if (stack_storage->var_mB8) {
        if (stack_storage->var_mB8 != 1) {
            goto L_403870;
        }
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403864;
        #endif
        __try {
            if ((int32_t)stack_storage->var_m68 & 1) {
                stack_storage->var_m64 = stack_storage->var_m64 + 1;
            }
            __asm { fwait };
            goto L_403851;
        } __finally {
            /* finally handler @ 0x403858 */
            stack_storage->var_m64 = stack_storage->var_m64 + 2;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_403864;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } else {
        stack_storage->var_m64 = stack_storage->var_m64 + 100;
L_403851:
        ;
L_403864:
        ;
L_403870:
        ;
        if ((int32_t)stack_storage->var_m64 != 3) {
            t81_474 = (int32_t)stack_storage->var_m64;
            *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_474;
            *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2352];
            sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2352] /* "failed, count = %d\n" */, t81_474);
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2372];
            sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2372] /* "succeeded\n" */, 0);
        }
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2384];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2384] /* "    test49..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 1;
    stack_storage->var_mBC = stack_storage->var_m74;
    if (stack_storage->var_mBC) {
        if (stack_storage->var_mBC != 1) {
            goto L_40395A;
        }
        __asm { fwait };
        __try {
            __asm { fwait };
            #if defined(__clang__) && defined(_MSC_VER)
            {
                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                int __neverd_seh_state[16];
                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40391A;
            #endif
            __try {
                if ((int32_t)stack_storage->var_m68 & 1) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40390C */
                stack_storage->var_m64 = stack_storage->var_m64 + 2;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_40391A;
                #endif
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
L_40391A:
            __asm { fwait };
            goto L_40392C;
        } __finally {
            /* finally handler @ 0x403947 */
            stack_storage->var_m64 = stack_storage->var_m64 + 5;
        }
    } else {
        stack_storage->var_m64 = stack_storage->var_m64 + 100;
        goto L_40395A;
L_40392C:
        ;
L_40395A:
        ;
        if ((int32_t)stack_storage->var_m64 != 8) {
            t81_486 = (int32_t)stack_storage->var_m64;
            *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_486;
            *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2400];
            sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2400] /* "failed, count = %d\n" */, t81_486);
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2420];
            sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2420] /* "succeeded\n" */, 0);
        }
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2432];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2432] /* "    test50..." */, 0);
    stack_storage->var_m64 = 0;
    stack_storage->var_m68 = 1;
    stack_storage->var_mC0 = stack_storage->var_m74;
    if (stack_storage->var_mC0) {
        if (stack_storage->var_mC0 != 1) {
            goto L_403A2D;
        }
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403A21;
        #endif
        __try {
            __asm { fwait };
            __try {
                if ((int32_t)stack_storage->var_m68 & 1) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4039F3 */
                stack_storage->var_m64 = stack_storage->var_m64 + 2;
            }
            stack_storage->var_m64 = stack_storage->var_m64 + 4;
            __asm { fwait };
            goto L_403A0E;
        } __finally {
            /* finally handler @ 0x403A15 */
            stack_storage->var_m64 = stack_storage->var_m64 + 5;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_403A21;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } else {
        stack_storage->var_m64 = stack_storage->var_m64 + 100;
L_403A0E:
        ;
L_403A21:
        ;
L_403A2D:
        ;
        if ((int32_t)stack_storage->var_m64 != 0xC) {
            t81_498 = (int32_t)stack_storage->var_m64;
            *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_498;
            *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2448];
            sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2448] /* "failed, count = %d\n" */, t81_498);
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2468];
            sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2468] /* "succeeded\n" */, 0);
        }
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2480];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2480] /* "    test51..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m10C = 1;
        t81_499 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_499;
        v435 = sub_401590(t81_499);
        if (v435 == (int32_t)stack_storage->var_m64) {
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
        } else {
            stack_storage->var_m64 = stack_storage->var_m64 + 100;
        }
        __asm { fwait };
        stack_storage->var_m10C = 0;
    } __finally {
        /* finally handler @ 0x403AB9 */
        if (stack_storage->var_m10C == 0) {
            stack_storage->var_m64 = stack_storage->var_m64 + 5;
        }
    }
    if ((int32_t)stack_storage->var_m64 != 8) {
        t81_504 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_504;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2496];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2496] /* "failed, count = %d\n" */, t81_504);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2516];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2516] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2528];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2528] /* "    test52..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mF8 = 1;
        stack_storage->var_m68 = 0;
        while (1) {
            if (stack_storage->var_m68 < 10) {
                t81_506 = (int32_t)stack_storage->var_m68;
                *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_506;
                v441 = sub_401590(t81_506);
                if (v441 == (int32_t)stack_storage->var_m68) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 3;
                    __asm { fwait };
                    stack_storage->var_mF8 = 0;
                    __leave;
                }
            } else {
                __asm { fwait };
                stack_storage->var_mF8 = 0;
                __leave;
            }
            stack_storage->var_m64 = stack_storage->var_m64 + 100;
            stack_storage->var_m68 = stack_storage->var_m68 + 1;
        }
    } __finally {
        /* finally handler @ 0x403B70 */
        if (stack_storage->var_mF8 == 0) {
            stack_storage->var_m64 = stack_storage->var_m64 + 5;
        }
    }
    if ((int32_t)stack_storage->var_m64 != 8) {
        t81_512 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_512;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2544];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2544] /* "failed, count = %d\n" */, t81_512);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2564];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2564] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2576];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2576] /* "    test53..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m100 = 1;
        stack_storage->var_mFC = stack_storage->var_m74;
        if (stack_storage->var_mFC == 1) {
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
        } else {
            stack_storage->var_m64 = stack_storage->var_m64 + 100;
        }
        __asm { fwait };
        stack_storage->var_m100 = 0;
    } __finally {
        /* finally handler @ 0x403C12 */
        if (stack_storage->var_m100 == 0) {
            stack_storage->var_m64 = stack_storage->var_m64 + 5;
        }
    }
    if ((int32_t)stack_storage->var_m64 != 8) {
        t81_518 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_518;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2592];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2592] /* "failed, count = %d\n" */, t81_518);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2612];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2612] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2624];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2624] /* "    test54..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m108 = 1;
        __asm { fwait };
        __try {
            stack_storage->var_m104 = 1;
            t81_519 = (int32_t)stack_storage->var_m64;
            *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_519;
            v454 = sub_401590(t81_519);
            if (v454 == (int32_t)stack_storage->var_m64) {
                stack_storage->var_m64 = stack_storage->var_m64 + 3;
            } else {
                stack_storage->var_m64 = stack_storage->var_m64 + 100;
            }
            __asm { fwait };
            stack_storage->var_m104 = 0;
        } __finally {
            /* finally handler @ 0x403CC3 */
            if (stack_storage->var_m104 == 0) {
                stack_storage->var_m64 = stack_storage->var_m64 + 5;
            }
        }
        t81_523 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_523;
        v456 = sub_401590(t81_523);
        if (v456 == (int32_t)stack_storage->var_m64) {
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
        } else {
            stack_storage->var_m64 = stack_storage->var_m64 + 100;
        }
        __asm { fwait };
        stack_storage->var_m108 = 0;
    } __finally {
        /* finally handler @ 0x403D16 */
        if (stack_storage->var_m108 == 0) {
            stack_storage->var_m64 = stack_storage->var_m64 + 5;
        }
    }
    if ((int32_t)stack_storage->var_m64 != 0x10) {
        t81_528 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_528;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2640];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2640] /* "failed, count = %d\n" */, t81_528);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2660];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2660] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2672];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2672] /* "    test55..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m110 = 1;
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403DDC;
        #endif
        __try {
            stack_storage->var_m120 = 1;
            t81_529 = (int32_t)stack_storage->var_m64;
            *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_529;
            v462 = sub_401590(t81_529);
            if (v462 == (int32_t)stack_storage->var_m64) {
                stack_storage->var_m64 = stack_storage->var_m64 + 3;
            } else {
                stack_storage->var_m64 = stack_storage->var_m64 + 100;
            }
            __asm { fwait };
            stack_storage->var_m120 = 0;
        } __finally {
            /* finally handler @ 0x403DC7 */
            if (stack_storage->var_m120 == 0) {
                stack_storage->var_m64 = stack_storage->var_m64 + 5;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_403DDC;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        stack_storage->var_m64 = stack_storage->var_m64 + 100;
        while (1) {
            __asm { fwait };
            stack_storage->var_m110 = 0;
            __leave;
L_403DDC:
            __asm { fwait };
        }
    } __finally {
        /* finally handler @ 0x403E09 */
        if (stack_storage->var_m110 == 0) {
            stack_storage->var_m64 = stack_storage->var_m64 + 5;
        }
    }
    if ((int32_t)stack_storage->var_m64 != 0xD) {
        t81_548 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_548;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2688];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2688] /* "failed, count = %d\n" */, t81_548);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2708];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2708] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2720];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2720] /* "    test56..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
        *(uint32_t *)&stack_storage->var_m140 = 0;
        stack_storage->var_m144 = 0;
        stack_storage->var_m148 = 0xC0000095;
        _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m64) {
        __asm { fwait };
        __try {
            stack_storage->var_m114 = 1;
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            __asm { fwait };
            stack_storage->var_m114 = 0;
        } __finally {
            /* finally handler @ 0x403EBE */
            if (stack_storage->var_m114 == 0) {
                stack_storage->var_m64 = stack_storage->var_m64 + 5;
            }
        }
    }
    if ((int32_t)stack_storage->var_m64 != 9) {
        t81_558 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_558;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2736];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2736] /* "failed, count = %d\n" */, t81_558);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2756];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2756] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2768];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2768] /* "    test57..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m118 = 1;
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
        stack_storage->var_m118 = 0;
    } __finally {
        /* finally handler @ 0x403F46 */
        if (stack_storage->var_m118 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_m11C = 1;
                stack_storage->var_m64 = stack_storage->var_m64 + 3;
                __asm { fwait };
                stack_storage->var_m11C = 0;
            } __finally {
                /* finally handler @ 0x403F83 */
                if (stack_storage->var_m11C == 0) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }
    if ((int32_t)stack_storage->var_m64 != 9) {
        t81_561 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_561;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2784];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2784] /* "failed, count = %d\n" */, t81_561);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2804];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2804] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2816];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2816] /* "    test58..." */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2832];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2832] /* "skipped\n" */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2844];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2844] /* "    test59..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
        *(uint32_t *)&stack_storage->var_m140 = 0;
        stack_storage->var_m144 = 0;
        stack_storage->var_m148 = 0xC0000095;
        _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m64) {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            stack_storage->var_m148 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
            __asm { fwait };
        } __except (stack_storage->var_m64 - 3) {
            stack_storage->var_m64 = stack_storage->var_m64 + 5;
        }
    }
    if ((int32_t)stack_storage->var_m64 != 9) {
        t81_574 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_574;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2860];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2860] /* "failed, count = %d\n" */, t81_574);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2880];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2880] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2892];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2892] /* "    test60..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            __asm { fwait };
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
        *(uint32_t *)&stack_storage->var_m140 = 0;
        stack_storage->var_m144 = 0;
        stack_storage->var_m148 = 0xC0000095;
        _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 3;
    }
    if ((int32_t)stack_storage->var_m64 != 3) {
        t81_580 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_580;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2908];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2908] /* "failed, count = %d\n" */, t81_580);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2928];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2928] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2940];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2940] /* "    test61..." */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2956];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2956] /* "skipped\n" */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2968];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2968] /* "    test62..." */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
    *(uint32_t *)&stack_storage->var_m140 = 0;
    stack_storage->var_m144 = (uintptr_t)&stack_storage->var_m78;
    _controlfp_s((uint32_t *)&stack_storage->var_m78, 0, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0x8001F;
    t81_582 = stack_storage->var_m78;
    *(int32_t *)&stack_storage->var_m140 = t81_582 & 0xFFFFFFFB;
    stack_storage->var_m144 = (uintptr_t)&stack_storage->var_m78;
    _controlfp_s((uint32_t *)&stack_storage->var_m78, t81_582 & 0xFFFFFFFB, 0x8001F);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        t184 = 0x7E444ECD0D33972B;
        stack_storage->var_m140 = t184;
        v531 = __builtin_bit_cast(unsigned _BitInt(80), (long double)(sub_4015A0((int32_t)t184, (int32_t)((uint64_t)t184 >> 32))));
        stack_storage->var_m128 = __builtin_bit_cast(uint64_t, (double)(neverd_x87_narrow64(__builtin_bit_cast(long double, (unsigned _BitInt(80))(v531)))));
        __asm { fwait };
        __try {
            t184_2 = 0x3FF0000000000000;
            stack_storage->var_m140 = t184_2;
            v532 = __builtin_bit_cast(unsigned _BitInt(80), (long double)(sub_4015A0((int32_t)t184_2, (int32_t)((uint64_t)t184_2 >> 32))));
            stack_storage->var_m128 = __builtin_bit_cast(uint64_t, (double)(neverd_x87_narrow64(__builtin_bit_cast(long double, (unsigned _BitInt(80))(v532)))));
            __asm { fwait };
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }
    if ((int32_t)stack_storage->var_m64 != 1) {
        t81_589 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_589;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2984];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[2984] /* "failed, count = %d\n" */, t81_589);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3004];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3004] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0x8001F;
    t81_590 = stack_storage->var_m78;
    *(int32_t *)&stack_storage->var_m140 = t81_590;
    stack_storage->var_m144 = (uintptr_t)&stack_storage->var_m78;
    _controlfp_s((uint32_t *)&stack_storage->var_m78, t81_590, 0x8001F);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3016];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3016] /* "    test63..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4042A1 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }
    if ((int32_t)stack_storage->var_m64 != 10) {
        t81_597 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_597;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3032];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3032] /* "failed, count = %d\n" */, t81_597);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3052];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3052] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3064];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3064] /* "    test64..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            stack_storage->var_m148 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404354 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }
    if ((int32_t)stack_storage->var_m64 != 10) {
        t81_603 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_603;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3080];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3080] /* "failed, count = %d\n" */, t81_603);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3100];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3100] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3112];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3112] /* "    test65..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043F5 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_607 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_609 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_607 + t81_609;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }
    if ((int32_t)stack_storage->var_m64 != 10) {
        t81_615 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_615;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3128];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3128] /* "failed, count = %d\n" */, t81_615);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3148];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3148] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3160];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3160] /* "    test66..." */, 0);
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_618 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_620 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_618 + t81_620;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044B4 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_625 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_627 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_625 + t81_627;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }
    if ((int32_t)stack_storage->var_m64 != 10) {
        t81_633 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_633;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3176];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3176] /* "failed, count = %d\n" */, t81_633);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3196];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3196] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3208];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3208] /* "    test67..." */, 0);
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t81_635 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_637 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_635 + t81_637;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40455A */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404578 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_641 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_643 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_641 + t81_643;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }
    if ((int32_t)stack_storage->var_m64 != 2) {
        t81_650 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_650;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3224];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3224] /* "failed, count = %d\n" */, t81_650);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3244];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3244] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3256];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3256] /* "    test68..." */, 0);
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            stack_storage->var_m148 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404628 */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404646 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }
    if ((int32_t)stack_storage->var_m64 != 2) {
        t81_657 = (int32_t)stack_storage->var_m64;
        *(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = t81_657;
        *(uint32_t *)&stack_storage->var_m140 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3272];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3272] /* "failed, count = %d\n" */, t81_657);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3292];
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3292] /* "succeeded\n" */, 0);
    }
    sub_4055D0();
    sub_406890();
    *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3304];
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3304] /* "End of exception test\n" */, 0);
    sub_406E70(stack_storage->var_m20 ^ (uintptr_t)&stack_storage->var_m4);
    return 0;
}

/* neverd.entry: 0x4046F0 */
int32_t sub_4046F0(int32_t arg0, int32_t arg1) {
    return (uint32_t)({ uint32_t neverd_atomic_value = (uint32_t)(uintptr_t)(arg1); __asm__ __volatile__("lock xaddl %0, (%1)" : "+r"(neverd_atomic_value) : "r"((uint32_t)(uintptr_t)((uint32_t)arg0)) : "memory", "cc"); neverd_atomic_value; }) + (uint32_t)arg1;
}

/* neverd.entry: 0x404710 */
int32_t sub_404710(void);

/* neverd.entry: 0x404720 */
int32_t sub_404720(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

/* neverd.entry: 0x404750 */
int32_t sub_404750(int32_t arg0, int32_t arg1) {if (!arg0) ExitProcess(49); int n = printf("%s",(const char*)arg0); fflush(0); return n;}

/* neverd.entry: 0x404790 */
int32_t sub_404790(void) {
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3328] /* "filter entered..." */, 0);
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4047B0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4047B0, 0x4048A9)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x409D78, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4047DA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x40484E, handler=0x404878
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40481A
 * registration.state_store[0]: store=0x4047E3, end=0x4047EA, level=0, width=4
 * registration.state_store[1]: store=0x4047EA, end=0x4047F1, level=1, width=4
 * registration.state_store[2]: store=0x404805, end=0x40480C, level=0, width=4
 * registration.state_store[3]: store=0x404845, end=0x40484C, level=-2, width=4
 * registration.state_store[4]: store=0x404890, end=0x404897, level=-2, width=4
 */
void sub_4047B0(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t t19_11;
    uint32_t t19_14;
    uint32_t t19_26;
    uint32_t t19_5;

    __try {
        __try {
            var_m24 = 1;
            t19_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_5 + 1;
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x40481A */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 1) {
                    t19_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_14 + 1;
                } else {
                    t19_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_11 + 1;
                }
            }
        }
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 1) ? (sub_404790()) : (EXCEPTION_CONTINUE_SEARCH)) {
        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 2) {
            t19_26 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_26 + 1;
        }
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4048B0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4048B0, 0x4049A4)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x409D50, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4048DA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404952, handler=0x40497B
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40491A
 * registration.state_store[0]: store=0x4048E3, end=0x4048EA, level=0, width=4
 * registration.state_store[1]: store=0x4048EA, end=0x4048F1, level=1, width=4
 * registration.state_store[2]: store=0x404905, end=0x40490C, level=0, width=4
 * registration.state_store[3]: store=0x404930, end=0x404937, level=-2, width=4
 * registration.state_store[4]: store=0x404949, end=0x404950, level=-2, width=4
 * registration.state_store[5]: store=0x40498B, end=0x404992, level=-2, width=4
 */
void sub_4048B0(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t t19_12;
    uint32_t t19_22;
    uint32_t t19_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404992;
        #endif
        __try {
            var_m24 = 1;
            t19_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_5 + 1;
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x40491A */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 2) {
                    sub_404790();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404992;
                    #endif
                }
                t19_12 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_12 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 2), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 2) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        t19_22 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(uint32_t *)((uint32_t)((uintptr_t)arg1)) = t19_22 + 1;
    }
L_404992:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4049B0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4049B0, 0x404B0A)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x409E48, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4049DA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404AB7, handler=0x404AE1
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404A83
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404A28
 * registration.state_store[0]: store=0x4049E3, end=0x4049EA, level=0, width=4
 * registration.state_store[1]: store=0x4049EA, end=0x4049F1, level=1, width=4
 * registration.state_store[2]: store=0x4049F8, end=0x4049FF, level=2, width=4
 * registration.state_store[3]: store=0x404A13, end=0x404A1A, level=1, width=4
 * registration.state_store[4]: store=0x404A6E, end=0x404A75, level=0, width=4
 * registration.state_store[5]: store=0x404AAE, end=0x404AB5, level=-2, width=4
 * registration.state_store[6]: store=0x404AF1, end=0x404AF8, level=-2, width=4
 */
void sub_4049B0(void* arg0, void* arg1) {
    uint32_t var_m28;
    uint32_t var_m24;
    uint32_t t23_11;
    uint32_t t23_16;
    uint32_t t23_22;
    uint32_t t23_25;
    uint32_t t23_35;
    uint32_t t23_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_cleaned = 0;
        #endif
        __try {
            var_m28 = 1;
            #if defined(__clang__) && defined(_MSC_VER)
            {
                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                int __neverd_seh_state[16];
                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404A59;
            #endif
            __try {
                var_m24 = 1;
                t23_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t23_5 + 1;
                var_m24 = 0;
            } __finally {
                /* finally handler @ 0x404A28 */
                if (var_m24) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 3) {
                        t23_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t23_11 + 3;
                        #if defined(__clang__) && defined(_MSC_VER)
                        __neverd_seh_restore(__neverd_seh_state, 1);
                        #else
                        goto L_404A59;
                        #endif
                    }
                    t23_16 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t23_16 + 1;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
            var_m28 = 0;
        } __finally {
            /* finally handler @ 0x404A83 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_cleaned) {
                __neverd_seh_cleaned = 1;
            #endif
            if (var_m28) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 6) {
                    t23_25 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t23_25 + 1;
                } else {
                    t23_22 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t23_22 + 3;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 3), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 3) ? (sub_404790()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t23_35 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t23_35 + 1;
        goto L_404AF8;
    }
    goto L_404AF8;
L_404A59:
    ;
L_404AF8:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404B10 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404B10, 0x404C6F)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x409E10, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x404B3A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404C1D, handler=0x404C46
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404BE3
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404B88
 * registration.state_store[0]: store=0x404B43, end=0x404B4A, level=0, width=4
 * registration.state_store[1]: store=0x404B4A, end=0x404B51, level=1, width=4
 * registration.state_store[2]: store=0x404B58, end=0x404B5F, level=2, width=4
 * registration.state_store[3]: store=0x404B73, end=0x404B7A, level=1, width=4
 * registration.state_store[4]: store=0x404BCE, end=0x404BD5, level=0, width=4
 * registration.state_store[5]: store=0x404C14, end=0x404C1B, level=-2, width=4
 * registration.state_store[6]: store=0x404C56, end=0x404C5D, level=-2, width=4
 */
void sub_404B10(void* arg0, void* arg1) {
    uint32_t var_m28;
    uint32_t var_m24;
    uint32_t t23_11;
    uint32_t t23_16;
    uint32_t t23_22;
    uint32_t t23_25;
    uint32_t t23_35;
    uint32_t t23_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        { volatile unsigned char __neverd_seh_cleaned = 0;
        #endif
        __try {
            var_m28 = 1;
            #if defined(__clang__) && defined(_MSC_VER)
            {
                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                int __neverd_seh_state[16];
                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404BB9;
            #endif
            __try {
                var_m24 = 1;
                t23_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t23_5 + 1;
                var_m24 = 0;
            } __finally {
                /* finally handler @ 0x404B88 */
                if (var_m24) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 4) {
                        t23_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t23_11 + 4;
                        #if defined(__clang__) && defined(_MSC_VER)
                        __neverd_seh_restore(__neverd_seh_state, 1);
                        #else
                        goto L_404BB9;
                        #endif
                    }
                    t23_16 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t23_16 + 1;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
            var_m28 = 0;
        } __finally {
            /* finally handler @ 0x404BE3 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_cleaned) {
                __neverd_seh_cleaned = 1;
            #endif
            if (var_m28) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 8) {
                    t23_25 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t23_25 + 1;
                } else {
                    t23_22 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t23_22 + 4;
                    sub_404790();
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 4), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 4) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        t23_35 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t23_35 + 1;
        goto L_404C5D;
    }
    goto L_404C5D;
L_404BB9:
    ;
L_404C5D:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404C70 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404C70, 0x404DBB)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x409DD8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x404C9A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404D68, handler=0x404D92
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404D28
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404CE8
 * registration.state_store[0]: store=0x404CA3, end=0x404CAA, level=0, width=4
 * registration.state_store[1]: store=0x404CAA, end=0x404CB1, level=1, width=4
 * registration.state_store[2]: store=0x404CB8, end=0x404CBF, level=2, width=4
 * registration.state_store[3]: store=0x404CD3, end=0x404CDA, level=1, width=4
 * registration.state_store[4]: store=0x404D13, end=0x404D1A, level=0, width=4
 * registration.state_store[5]: store=0x404D46, end=0x404D4D, level=-2, width=4
 * registration.state_store[6]: store=0x404D5F, end=0x404D66, level=-2, width=4
 * registration.state_store[7]: store=0x404DA2, end=0x404DA9, level=-2, width=4
 */
void sub_404C70(void* arg0, void* arg1) {
    uint32_t var_m28;
    uint32_t var_m24;
    uint32_t t20_11;
    uint32_t t20_14;
    uint32_t t20_20;
    uint32_t t20_24;
    uint32_t t20_34;
    uint32_t t20_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404DA9;
        #endif
        __try {
            var_m28 = 1;
            __try {
                var_m24 = 1;
                t20_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_5 + 1;
                var_m24 = 0;
            } __finally {
                /* finally handler @ 0x404CE8 */
                if (var_m24) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 5) {
                        t20_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_14 + 1;
                    } else {
                        t20_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_11 + 5;
                    }
                }
            }
            var_m28 = 0;
        } __finally {
            /* finally handler @ 0x404D28 */
            if (var_m28) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 10) {
                    t20_20 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = t20_20 + 5;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404DA9;
                    #endif
                }
                t20_24 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(uint32_t *)((uint32_t)((uintptr_t)arg1)) = t20_24 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 5), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 5) ? (sub_404790()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t20_34 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_34 + 1;
    }
L_404DA9:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404DC0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404DC0, 0x404F0F)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x409DA0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x404DEA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x404EBD, handler=0x404EE6
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404E78
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404E38
 * registration.state_store[0]: store=0x404DF3, end=0x404DFA, level=0, width=4
 * registration.state_store[1]: store=0x404DFA, end=0x404E01, level=1, width=4
 * registration.state_store[2]: store=0x404E08, end=0x404E0F, level=2, width=4
 * registration.state_store[3]: store=0x404E23, end=0x404E2A, level=1, width=4
 * registration.state_store[4]: store=0x404E63, end=0x404E6A, level=0, width=4
 * registration.state_store[5]: store=0x404E9B, end=0x404EA2, level=-2, width=4
 * registration.state_store[6]: store=0x404EB4, end=0x404EBB, level=-2, width=4
 * registration.state_store[7]: store=0x404EF6, end=0x404EFD, level=-2, width=4
 */
void sub_404DC0(void* arg0, void* arg1) {
    uint32_t var_m28;
    uint32_t var_m24;
    uint32_t t20_11;
    uint32_t t20_14;
    uint32_t t20_20;
    uint32_t t20_24;
    uint32_t t20_34;
    uint32_t t20_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404EFD;
        #endif
        __try {
            var_m28 = 1;
            __try {
                var_m24 = 1;
                t20_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_5 + 1;
                var_m24 = 0;
            } __finally {
                /* finally handler @ 0x404E38 */
                if (var_m24) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 6) {
                        t20_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_14 + 1;
                    } else {
                        t20_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_11 + 6;
                    }
                }
            }
            var_m28 = 0;
        } __finally {
            /* finally handler @ 0x404E78 */
            if (var_m28) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0xC) {
                    t20_20 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_20 + 6;
                    sub_404790();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404EFD;
                    #endif
                }
                t20_24 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(uint32_t *)((uint32_t)((uintptr_t)arg1)) = t20_24 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 6), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 6) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        t20_34 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_34 + 1;
    }
L_404EFD:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404F10 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x404F10, 0x4050B8)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x409F40, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x404F3A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x405065, handler=0x40508F
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x405025
 * registration.scope[2]: except, enclosing=1, filter=0x404FD0, handler=0x404FF9
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x404F8F
 * registration.state_store[0]: store=0x404F43, end=0x404F4A, level=0, width=4
 * registration.state_store[1]: store=0x404F4A, end=0x404F51, level=1, width=4
 * registration.state_store[2]: store=0x404F58, end=0x404F5F, level=2, width=4
 * registration.state_store[3]: store=0x404F5F, end=0x404F66, level=3, width=4
 * registration.state_store[4]: store=0x404F7A, end=0x404F81, level=2, width=4
 * registration.state_store[5]: store=0x404FC7, end=0x404FCE, level=1, width=4
 * registration.state_store[6]: store=0x405009, end=0x405010, level=1, width=4
 * registration.state_store[7]: store=0x405010, end=0x405017, level=0, width=4
 * registration.state_store[8]: store=0x405043, end=0x40504A, level=-2, width=4
 * registration.state_store[9]: store=0x40505C, end=0x405063, level=-2, width=4
 * registration.state_store[10]: store=0x40509F, end=0x4050A6, level=-2, width=4
 */
void sub_404F10(void* arg0, void* arg1) {
    uint32_t var_m2C;
    uint32_t var_m28;
    uint32_t t21_11;
    uint32_t t21_14;
    uint32_t t21_17;
    uint32_t t21_27;
    uint32_t t21_33;
    uint32_t t21_37;
    uint32_t t21_47;
    uint32_t t21_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4050A6;
        #endif
        __try {
            var_m2C = 1;
            __try {
                __try {
                    var_m28 = 1;
                    t21_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_5 + 1;
                    var_m28 = 0;
                } __finally {
                    /* finally handler @ 0x404F8F */
                    if (var_m28) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 7) {
                            t21_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_17 + 10;
                        } else {
                            t21_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_11 + 7;
                            t21_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_14 + 1;
                        }
                    }
                }
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 7), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 7) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
                t21_27 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_27 + 1;
            }
            var_m2C = 0;
        } __finally {
            /* finally handler @ 0x405025 */
            if (var_m2C) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) {
                    t21_33 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_33 + 7;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_4050A6;
                    #endif
                }
                t21_37 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_37 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 7), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) ? (sub_404790()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t21_47 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_47 + 1;
    }
L_4050A6:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4050C0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4050C0, 0x40526C)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x409F00, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4050EA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x40521A, handler=0x405243
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4051D5
 * registration.scope[2]: except, enclosing=1, filter=0x405180, handler=0x4051A9
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x40513F
 * registration.state_store[0]: store=0x4050F3, end=0x4050FA, level=0, width=4
 * registration.state_store[1]: store=0x4050FA, end=0x405101, level=1, width=4
 * registration.state_store[2]: store=0x405108, end=0x40510F, level=2, width=4
 * registration.state_store[3]: store=0x40510F, end=0x405116, level=3, width=4
 * registration.state_store[4]: store=0x40512A, end=0x405131, level=2, width=4
 * registration.state_store[5]: store=0x405177, end=0x40517E, level=1, width=4
 * registration.state_store[6]: store=0x4051B9, end=0x4051C0, level=1, width=4
 * registration.state_store[7]: store=0x4051C0, end=0x4051C7, level=0, width=4
 * registration.state_store[8]: store=0x4051F8, end=0x4051FF, level=-2, width=4
 * registration.state_store[9]: store=0x405211, end=0x405218, level=-2, width=4
 * registration.state_store[10]: store=0x405253, end=0x40525A, level=-2, width=4
 */
void sub_4050C0(void* arg0, void* arg1) {
    uint32_t var_m2C;
    uint32_t var_m28;
    uint32_t t21_11;
    uint32_t t21_14;
    uint32_t t21_17;
    uint32_t t21_27;
    uint32_t t21_33;
    uint32_t t21_37;
    uint32_t t21_47;
    uint32_t t21_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40525A;
        #endif
        __try {
            var_m2C = 1;
            __try {
                __try {
                    var_m28 = 1;
                    t21_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_5 + 1;
                    var_m28 = 0;
                } __finally {
                    /* finally handler @ 0x40513F */
                    if (var_m28) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 8) {
                            t21_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_17 + 10;
                        } else {
                            t21_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_11 + 8;
                            t21_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_14 + 1;
                        }
                    }
                }
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 8), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 8) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
                t21_27 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_27 + 1;
            }
            var_m2C = 0;
        } __finally {
            /* finally handler @ 0x4051D5 */
            if (var_m2C) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x20) {
                    t21_33 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_33 + 8;
                    sub_404790();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_40525A;
                    #endif
                }
                t21_37 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_37 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 8), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x20) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        t21_47 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_47 + 1;
    }
L_40525A:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405270 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405270, 0x405418)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x409EC0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40529A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x4053C6, handler=0x4053EF
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x405386
 * registration.scope[2]: except, enclosing=1, filter=0x405330, handler=0x40535A
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x4052EF
 * registration.state_store[0]: store=0x4052A3, end=0x4052AA, level=0, width=4
 * registration.state_store[1]: store=0x4052AA, end=0x4052B1, level=1, width=4
 * registration.state_store[2]: store=0x4052B8, end=0x4052BF, level=2, width=4
 * registration.state_store[3]: store=0x4052BF, end=0x4052C6, level=3, width=4
 * registration.state_store[4]: store=0x4052DA, end=0x4052E1, level=2, width=4
 * registration.state_store[5]: store=0x405327, end=0x40532E, level=1, width=4
 * registration.state_store[6]: store=0x40536A, end=0x405371, level=1, width=4
 * registration.state_store[7]: store=0x405371, end=0x405378, level=0, width=4
 * registration.state_store[8]: store=0x4053A4, end=0x4053AB, level=-2, width=4
 * registration.state_store[9]: store=0x4053BD, end=0x4053C4, level=-2, width=4
 * registration.state_store[10]: store=0x4053FF, end=0x405406, level=-2, width=4
 */
void sub_405270(void* arg0, void* arg1) {
    uint32_t var_m2C;
    uint32_t var_m28;
    uint32_t t21_11;
    uint32_t t21_14;
    uint32_t t21_17;
    uint32_t t21_27;
    uint32_t t21_33;
    uint32_t t21_37;
    uint32_t t21_47;
    uint32_t t21_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_405406;
        #endif
        __try {
            var_m2C = 1;
            __try {
                __try {
                    var_m28 = 1;
                    t21_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_5 + 1;
                    var_m28 = 0;
                } __finally {
                    /* finally handler @ 0x4052EF */
                    if (var_m28) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 9) {
                            t21_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_17 + 10;
                        } else {
                            t21_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_11 + 9;
                            t21_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_14 + 1;
                        }
                    }
                }
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 9), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 9) ? (sub_404790()) : (EXCEPTION_CONTINUE_SEARCH)) {
                t21_27 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_27 + 1;
            }
            var_m2C = 0;
        } __finally {
            /* finally handler @ 0x405386 */
            if (var_m2C) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x24) {
                    t21_33 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_33 + 9;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_405406;
                    #endif
                }
                t21_37 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_37 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 9), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x24) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        t21_47 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_47 + 1;
    }
L_405406:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405420 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405420, 0x4055CC)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x409E80, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40544A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x40557A, handler=0x4055A3
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40553A
 * registration.scope[2]: except, enclosing=1, filter=0x4054E5, handler=0x40550E
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x40549F
 * registration.state_store[0]: store=0x405453, end=0x40545A, level=0, width=4
 * registration.state_store[1]: store=0x40545A, end=0x405461, level=1, width=4
 * registration.state_store[2]: store=0x405468, end=0x40546F, level=2, width=4
 * registration.state_store[3]: store=0x40546F, end=0x405476, level=3, width=4
 * registration.state_store[4]: store=0x40548A, end=0x405491, level=2, width=4
 * registration.state_store[5]: store=0x4054DC, end=0x4054E3, level=1, width=4
 * registration.state_store[6]: store=0x40551E, end=0x405525, level=1, width=4
 * registration.state_store[7]: store=0x405525, end=0x40552C, level=0, width=4
 * registration.state_store[8]: store=0x405558, end=0x40555F, level=-2, width=4
 * registration.state_store[9]: store=0x405571, end=0x405578, level=-2, width=4
 * registration.state_store[10]: store=0x4055B3, end=0x4055BA, level=-2, width=4
 */
void sub_405420(void* arg0, void* arg1) {
    uint32_t var_m2C;
    uint32_t var_m28;
    uint32_t t21_11;
    uint32_t t21_14;
    uint32_t t21_17;
    uint32_t t21_27;
    uint32_t t21_33;
    uint32_t t21_37;
    uint32_t t21_47;
    uint32_t t21_5;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4055BA;
        #endif
        __try {
            var_m2C = 1;
            __try {
                __try {
                    var_m28 = 1;
                    t21_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_5 + 1;
                    var_m28 = 0;
                } __finally {
                    /* finally handler @ 0x40549F */
                    if (var_m28) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 10) {
                            t21_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_17 + 10;
                        } else {
                            t21_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_11 + 10;
                            sub_404790();
                            t21_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_14 + 1;
                        }
                    }
                }
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 10), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 10) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
                t21_27 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_27 + 1;
            }
            var_m2C = 0;
        } __finally {
            /* finally handler @ 0x40553A */
            if (var_m2C) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x28) {
                    t21_33 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_33 + 10;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_4055BA;
                    #endif
                }
                t21_37 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_37 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 10), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x28) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        t21_47 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_47 + 1;
    }
L_4055BA:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4055D0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4055D0, 0x405AC2)
 * highir.structured_regions=10, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x409F80, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4055FA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x40563E, handler=0x405644
 * registration.scope[1]: except, enclosing=-2, filter=0x4056B5, handler=0x4056BB
 * registration.scope[2]: except, enclosing=-2, filter=0x40572C, handler=0x405732
 * registration.scope[3]: except, enclosing=-2, filter=0x4057A3, handler=0x4057A9
 * registration.scope[4]: except, enclosing=-2, filter=0x40581A, handler=0x405820
 * registration.scope[5]: except, enclosing=-2, filter=0x405891, handler=0x405897
 * registration.scope[6]: except, enclosing=-2, filter=0x405908, handler=0x40590E
 * registration.scope[7]: except, enclosing=-2, filter=0x40597F, handler=0x405985
 * registration.scope[8]: except, enclosing=-2, filter=0x4059F6, handler=0x4059FC
 * registration.scope[9]: except, enclosing=-2, filter=0x405A6D, handler=0x405A73
 * registration.state_store[0]: store=0x40561E, end=0x405625, level=0, width=4
 * registration.state_store[1]: store=0x405635, end=0x40563C, level=-2, width=4
 * registration.state_store[2]: store=0x405654, end=0x40565B, level=-2, width=4
 * registration.state_store[3]: store=0x405695, end=0x40569C, level=1, width=4
 * registration.state_store[4]: store=0x4056AC, end=0x4056B3, level=-2, width=4
 * registration.state_store[5]: store=0x4056CB, end=0x4056D2, level=-2, width=4
 * registration.state_store[6]: store=0x40570C, end=0x405713, level=2, width=4
 * registration.state_store[7]: store=0x405723, end=0x40572A, level=-2, width=4
 * registration.state_store[8]: store=0x405742, end=0x405749, level=-2, width=4
 * registration.state_store[9]: store=0x405783, end=0x40578A, level=3, width=4
 * registration.state_store[10]: store=0x40579A, end=0x4057A1, level=-2, width=4
 * registration.state_store[11]: store=0x4057B9, end=0x4057C0, level=-2, width=4
 * registration.state_store[12]: store=0x4057FA, end=0x405801, level=4, width=4
 * registration.state_store[13]: store=0x405811, end=0x405818, level=-2, width=4
 * registration.state_store[14]: store=0x405830, end=0x405837, level=-2, width=4
 * registration.state_store[15]: store=0x405871, end=0x405878, level=5, width=4
 * registration.state_store[16]: store=0x405888, end=0x40588F, level=-2, width=4
 * registration.state_store[17]: store=0x4058A7, end=0x4058AE, level=-2, width=4
 * registration.state_store[18]: store=0x4058E8, end=0x4058EF, level=6, width=4
 * registration.state_store[19]: store=0x4058FF, end=0x405906, level=-2, width=4
 * registration.state_store[20]: store=0x40591E, end=0x405925, level=-2, width=4
 * registration.state_store[21]: store=0x40595F, end=0x405966, level=7, width=4
 * registration.state_store[22]: store=0x405976, end=0x40597D, level=-2, width=4
 * registration.state_store[23]: store=0x405995, end=0x40599C, level=-2, width=4
 * registration.state_store[24]: store=0x4059D6, end=0x4059DD, level=8, width=4
 * registration.state_store[25]: store=0x4059ED, end=0x4059F4, level=-2, width=4
 * registration.state_store[26]: store=0x405A0C, end=0x405A13, level=-2, width=4
 * registration.state_store[27]: store=0x405A4D, end=0x405A54, level=9, width=4
 * registration.state_store[28]: store=0x405A64, end=0x405A6B, level=-2, width=4
 * registration.state_store[29]: store=0x405A83, end=0x405A8A, level=-2, width=4
 */
int32_t sub_4055D0(void) {
    _Alignas(16) struct frame_4055D0 {
        uint8_t gap0[8];
        uint8_t var_m38[4];
        uint8_t var_m34[16];
        int32_t var_m24;
        int32_t var_m20;
        uint8_t gap24[8];
        int32_t var_m14;
        uint8_t gap30[32];
    } stack_storage;
    int32_t v79;
    int32_t v80;
    int32_t v81;

    stack_storage.var_m24 = 0;
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3348] /* "    test69..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_4047B0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3364] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 2) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3388] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3408] /* "succeeded\n" */, 0);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3420] /* "    test70..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_4048B0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3436] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 2) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3460] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3480] /* "succeeded\n" */, 0);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3492] /* "    test71..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_4049B0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3508] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 9) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3532] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3552] /* "succeeded\n" */, 0);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3564] /* "    test72..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404B10((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3580] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0xC) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3604] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3624] /* "succeeded\n" */, 0);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3636] /* "    test73..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404C70((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3652] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0xF) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3676] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3696] /* "succeeded\n" */, 0);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3708] /* "    test74..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404DC0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3724] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0x12) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3748] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3768] /* "succeeded\n" */, 0);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3780] /* "    test75..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404F10((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3796] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0x23) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3820] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3840] /* "succeeded\n" */, 0);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3852] /* "    test76..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_4050C0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3868] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0x28) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3892] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3912] /* "succeeded\n" */, 0);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3924] /* "    test77..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_405270((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3940] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0x2D) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3964] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3984] /* "succeeded\n" */, 0);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[3996] /* "    test78..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_405420((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4012] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 == 0x32) {
        v79 = sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4056] /* "succeeded\n" */, 0);
        v80 = v79;
    } else {
        v81 = sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4036] /* "failed, count = %d\n" */, stack_storage.var_m20);
        v80 = v81;
    }
    return v80;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405AE0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405AE0, 0x405BBC)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x40A0E8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x405B0A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x405B83, handler=0x405BA0
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x405B6C
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x405B43
 * registration.state_store[0]: store=0x405B13, end=0x405B1A, level=0, width=4
 * registration.state_store[1]: store=0x405B1A, end=0x405B21, level=1, width=4
 * registration.state_store[2]: store=0x405B21, end=0x405B28, level=2, width=4
 * registration.state_store[3]: store=0x405B35, end=0x405B3C, level=1, width=4
 * registration.state_store[4]: store=0x405B5E, end=0x405B65, level=0, width=4
 * registration.state_store[5]: store=0x405B7A, end=0x405B81, level=-2, width=4
 * registration.state_store[6]: store=0x405BA3, end=0x405BAA, level=-2, width=4
 */
void sub_405AE0(void* arg0, void* arg1) {
    uint32_t t18_5;
    uint32_t t18_8;

    __try {
        __try {
            __try {
                t18_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_5 + 1;
            } __finally {
                /* finally handler @ 0x405B43 */
                sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4068] /* "finally 1..." */, 0);
                t18_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_8 + 1;
            }
        } __finally {
            /* finally handler @ 0x405B6C */
            sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4084] /* "finally 2..." */, 0);
        }
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4100] /* "filter 1..." */, 0), EXCEPTION_CONTINUE_SEARCH) {
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405BC0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405BC0, 0x405C9F)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x40A050, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x405BEA, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x405C80
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x405C65
 * registration.state_store[0]: store=0x405BFA, end=0x405C01, level=0, width=4
 * registration.state_store[1]: store=0x405C0A, end=0x405C11, level=1, width=4
 * registration.state_store[2]: store=0x405C57, end=0x405C5E, level=0, width=4
 * registration.state_store[3]: store=0x405C72, end=0x405C79, level=-2, width=4
 */
int32_t sub_405BC0(void) {
    uint32_t var_m20;
    int32_t v1;

    *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[4764]) = 1;
    __try {
        while (1) {
            while (1) {
                if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[4764])) {
                    __try {
                        if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[4764]) != 10) {
                            if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[4764]) != 1) {
                                goto L_405C5E;
                            } else {
                                goto L_405C55;
                            }
                        }
                        var_m20 = 1;
                        goto L_405C34;
                    } __finally {
                        /* finally handler @ 0x405C65 */
                        *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[4764]) = 0;
                    }
                }
                __leave;
L_405C55:
                ;
            }
L_405C5E:
            ;
        }
    } __finally {
        /* finally handler @ 0x405C80 */
        *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[4764]) = 10;
    }
    v1 = 0;
    while (1) {
        return v1;
L_405C34:
        ;
        v1 = var_m20;
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405CA0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405CA0, 0x405D3E)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x40A028, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x405CCA, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x405D1E
 * registration.scope[1]: except, enclosing=0, filter=0x405CF7, handler=0x405CFD
 * registration.state_store[0]: store=0x405CDA, end=0x405CE1, level=0, width=4
 * registration.state_store[1]: store=0x405CE1, end=0x405CE8, level=1, width=4
 * registration.state_store[2]: store=0x405CEE, end=0x405CF5, level=0, width=4
 * registration.state_store[3]: store=0x405D00, end=0x405D07, level=0, width=4
 * registration.state_store[4]: store=0x405D09, end=0x405D10, level=0, width=4
 * registration.state_store[5]: store=0x405D10, end=0x405D17, level=-2, width=4
 */
void sub_405CA0(void* arg0) {
    uint32_t var_m20;
    uint32_t t17_8;

#if defined(__clang__) && defined(_MSC_VER)
    __asm__ volatile ("" ::: "esi", "edi", "ebx");
#endif
    var_m20 = 0;
    __try {
        __try {
            *(uint8_t *)var_m20 = 0;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x405D1E */
        t17_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_8 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405D40 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405D40, 0x405E4B)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x40A0B0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x405D6A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x405E2C
 * registration.scope[1]: except, enclosing=0, filter=0x405E05, handler=0x405E0B
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x405DEF
 * registration.state_store[0]: store=0x405D7D, end=0x405D84, level=0, width=4
 * registration.state_store[1]: store=0x405D84, end=0x405D8B, level=1, width=4
 * registration.state_store[2]: store=0x405D94, end=0x405D9B, level=2, width=4
 * registration.state_store[3]: store=0x405DE1, end=0x405DE8, level=1, width=4
 * registration.state_store[4]: store=0x405DFC, end=0x405E03, level=0, width=4
 * registration.state_store[5]: store=0x405E0E, end=0x405E15, level=0, width=4
 * registration.state_store[6]: store=0x405E17, end=0x405E1E, level=0, width=4
 * registration.state_store[7]: store=0x405E1E, end=0x405E25, level=-2, width=4
 */
int32_t sub_405D40(void) {
    uint32_t var_m20;
    int32_t v1;

    *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[4764]) = 1;
    __try {
        __try {
            while (1) {
                while (1) {
                    if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[4764])) {
                        __try {
                            if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[4764]) != 10) {
                                if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[4764]) != 1) {
                                    goto L_405DE8;
                                } else {
                                    goto L_405DDF;
                                }
                            }
                            var_m20 = 1;
                            goto L_405DBE;
                        } __finally {
                            /* finally handler @ 0x405DEF */
                            *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[4764]) = 0;
                        }
                    }
                    __leave;
L_405DDF:
                    ;
                }
L_405DE8:
                ;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x405E2C */
        *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[4764]) = 10;
    }
    v1 = 0;
    while (1) {
        return v1;
L_405DBE:
        ;
        v1 = var_m20;
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405E50 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405E50, 0x405F38)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x40A078, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x405E7A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x405F12
 * registration.scope[1]: except, enclosing=0, filter=0x405EB5, handler=0x405EBB
 * registration.scope[2]: finally, enclosing=0, filter=0x0, handler=0x405EE8
 * registration.state_store[0]: store=0x405E8A, end=0x405E91, level=0, width=4
 * registration.state_store[1]: store=0x405E98, end=0x405E9F, level=1, width=4
 * registration.state_store[2]: store=0x405EAC, end=0x405EB3, level=0, width=4
 * registration.state_store[3]: store=0x405EBE, end=0x405EC5, level=2, width=4
 * registration.state_store[4]: store=0x405EDA, end=0x405EE1, level=0, width=4
 * registration.state_store[5]: store=0x405EF6, end=0x405EFD, level=0, width=4
 * registration.state_store[6]: store=0x405EFD, end=0x405F04, level=-2, width=4
 */
void sub_405E50(void* arg0) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t21_10;
    uint32_t t21_14;
    uint32_t t21_5;

    var_m20 = 0;
    __try {
        var_m24 = 1;
        __try {
            t21_5 = *(uint32_t *)var_m20;
            *(int32_t *)var_m20 = t21_5 + 1;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            __try {
                goto L_405ED8;
            } __finally {
                /* finally handler @ 0x405EE8 */
                t21_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_10 + 1;
            }
        }
        var_m24 = 0;
    } __finally {
        /* finally handler @ 0x405F12 */
        if (var_m24) {
            t21_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_14 + 1;
        }
    }
    goto L_405F26;
L_405ED8:
    ;
L_405F26:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405F40 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x405F40, 0x40612D)
 * highir.structured_regions=6, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x40A160, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x405F6A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x406108
 * registration.scope[1]: except, enclosing=0, filter=0x4060D0, handler=0x4060D6
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x4060A2
 * registration.scope[3]: except, enclosing=2, filter=0x406069, handler=0x40606F
 * registration.scope[4]: finally, enclosing=3, filter=0x0, handler=0x40603B
 * registration.scope[5]: except, enclosing=4, filter=0x405FFC, handler=0x406002
 * registration.state_store[0]: store=0x405F84, end=0x405F8B, level=0, width=4
 * registration.state_store[1]: store=0x405F8B, end=0x405F92, level=1, width=4
 * registration.state_store[2]: store=0x405F92, end=0x405F99, level=2, width=4
 * registration.state_store[3]: store=0x405FA6, end=0x405FAD, level=3, width=4
 * registration.state_store[4]: store=0x405FAD, end=0x405FB4, level=4, width=4
 * registration.state_store[5]: store=0x405FDF, end=0x405FE6, level=5, width=4
 * registration.state_store[6]: store=0x405FF3, end=0x405FFA, level=4, width=4
 * registration.state_store[7]: store=0x406005, end=0x40600C, level=4, width=4
 * registration.state_store[8]: store=0x40602D, end=0x406034, level=3, width=4
 * registration.state_store[9]: store=0x406060, end=0x406067, level=2, width=4
 * registration.state_store[10]: store=0x40607F, end=0x406086, level=2, width=4
 * registration.state_store[11]: store=0x406088, end=0x40608F, level=2, width=4
 * registration.state_store[12]: store=0x406094, end=0x40609B, level=1, width=4
 * registration.state_store[13]: store=0x4060C7, end=0x4060CE, level=0, width=4
 * registration.state_store[14]: store=0x4060E6, end=0x4060ED, level=0, width=4
 * registration.state_store[15]: store=0x4060FA, end=0x406101, level=-2, width=4
 */
int32_t sub_405F40(void* arg0) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t21_15;
    uint32_t t21_18;
    uint32_t t21_22;
    uint32_t t21_25;
    uint32_t t21_28;
    uint32_t t21_32;
    uint32_t t21_35;
    uint32_t t21_38;
    uint32_t t21_9;
    int32_t v4;

    var_m20 = 0;
    *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[4764]) = 1;
    __try {
        __try {
            __try {
                while (1) {
                    while (1) {
                        if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[4764])) {
                            __try {
                                __try {
                                    if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[4764]) != 10) {
                                        __try {
                                            t21_9 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_9 + 1;
                                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                                        }
                                    } else {
                                        var_m24 = 1;
                                        goto L_405FD7;
                                    }
                                    if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[4764]) == 1) {
                                        goto L_406028;
                                    }
                                } __finally {
                                    /* finally handler @ 0x40603B */
                                    *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[4764]) = 0;
                                    t21_15 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_15 + 1;
                                    t21_18 = *(uint32_t *)var_m20;
                                    *(int32_t *)var_m20 = t21_18 + 1;
                                }
                            } __except (EXCEPTION_EXECUTE_HANDLER) {
                                t21_22 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_22 + 1;
                                __leave;
                            }
                            continue;
                        }
                        __leave;
                    }
L_406028:
                    ;
                }
            } __finally {
                /* finally handler @ 0x4060A2 */
                *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[4764]) = 10;
                t21_25 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_25 + 1;
                t21_28 = *(uint32_t *)var_m20;
                *(int32_t *)var_m20 = t21_28 + 1;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            t21_32 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_32 + 1;
        }
        t21_35 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_35 + 1;
    } __finally {
        /* finally handler @ 0x406108 */
        t21_38 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_38 + 1;
    }
    v4 = 1;
    while (1) {
        return v4;
L_405FD7:
        ;
        v4 = var_m24;
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406130 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x406130, 0x40629F)
 * highir.structured_regions=7, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x40A220, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40615A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x40627F
 * registration.scope[1]: except, enclosing=0, filter=0x406258, handler=0x40625E
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x406241
 * registration.scope[3]: except, enclosing=2, filter=0x40621A, handler=0x406220
 * registration.scope[4]: finally, enclosing=3, filter=0x0, handler=0x406203
 * registration.scope[5]: except, enclosing=4, filter=0x4061AA, handler=0x4061B0
 * registration.scope[6]: finally, enclosing=4, filter=0x0, handler=0x4061E0
 * registration.state_store[0]: store=0x40616A, end=0x406171, level=0, width=4
 * registration.state_store[1]: store=0x406171, end=0x406178, level=1, width=4
 * registration.state_store[2]: store=0x406178, end=0x40617F, level=2, width=4
 * registration.state_store[3]: store=0x40617F, end=0x406186, level=3, width=4
 * registration.state_store[4]: store=0x406186, end=0x40618D, level=4, width=4
 * registration.state_store[5]: store=0x40618D, end=0x406194, level=5, width=4
 * registration.state_store[6]: store=0x4061A1, end=0x4061A8, level=4, width=4
 * registration.state_store[7]: store=0x4061B3, end=0x4061BA, level=6, width=4
 * registration.state_store[8]: store=0x4061D2, end=0x4061D9, level=4, width=4
 * registration.state_store[9]: store=0x4061EE, end=0x4061F5, level=4, width=4
 * registration.state_store[10]: store=0x4061F5, end=0x4061FC, level=3, width=4
 * registration.state_store[11]: store=0x406211, end=0x406218, level=2, width=4
 * registration.state_store[12]: store=0x406223, end=0x40622A, level=2, width=4
 * registration.state_store[13]: store=0x40622C, end=0x406233, level=2, width=4
 * registration.state_store[14]: store=0x406233, end=0x40623A, level=1, width=4
 * registration.state_store[15]: store=0x40624F, end=0x406256, level=0, width=4
 * registration.state_store[16]: store=0x406261, end=0x406268, level=0, width=4
 * registration.state_store[17]: store=0x40626A, end=0x406271, level=0, width=4
 * registration.state_store[18]: store=0x406271, end=0x406278, level=-2, width=4
 */
void sub_406130(void* arg0) {
    uint32_t var_m20;
    uint32_t t20_10;
    uint32_t t20_13;
    uint32_t t20_17;
    uint32_t t20_21;
    uint32_t t20_5;

    var_m20 = 0;
    __try {
        __try {
            __try {
                __try {
                    __try {
                        __try {
                            t20_5 = *(uint32_t *)var_m20;
                            *(int32_t *)var_m20 = t20_5 + 1;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            __try {
                                goto L_4061CD;
                            } __finally {
                                /* finally handler @ 0x4061E0 */
                                t20_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_10 + 1;
                            }
                        }
                    } __finally {
                        /* finally handler @ 0x406203 */
                        t20_13 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_13 + 1;
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                }
            } __finally {
                /* finally handler @ 0x406241 */
                t20_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_17 + 1;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x40627F */
        t20_21 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_21 + 1;
    }
    goto L_40628D;
L_4061CD:
    ;
L_40628D:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4062A0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x4062A0, 0x406528)
 * highir.structured_regions=7, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x40A1B8, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4062CA, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x4064F5
 * registration.scope[1]: except, enclosing=0, filter=0x40643C, handler=0x406465
 * registration.scope[2]: except, enclosing=1, filter=0x4063F0, handler=0x406419
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x4063C6
 * registration.scope[4]: finally, enclosing=3, filter=0x0, handler=0x40636B
 * registration.scope[5]: finally, enclosing=4, filter=0x0, handler=0x406342
 * registration.scope[6]: finally, enclosing=0, filter=0x0, handler=0x4064AD
 * registration.state_store[0]: store=0x4062DA, end=0x4062E1, level=0, width=4
 * registration.state_store[1]: store=0x4062E8, end=0x4062EF, level=1, width=4
 * registration.state_store[2]: store=0x4062EF, end=0x4062F6, level=2, width=4
 * registration.state_store[3]: store=0x4062F6, end=0x4062FD, level=3, width=4
 * registration.state_store[4]: store=0x406304, end=0x40630B, level=4, width=4
 * registration.state_store[5]: store=0x40631F, end=0x406326, level=5, width=4
 * registration.state_store[6]: store=0x40632D, end=0x406334, level=4, width=4
 * registration.state_store[7]: store=0x406356, end=0x40635D, level=3, width=4
 * registration.state_store[8]: store=0x4063B1, end=0x4063B8, level=2, width=4
 * registration.state_store[9]: store=0x4063E7, end=0x4063EE, level=1, width=4
 * registration.state_store[10]: store=0x406429, end=0x406430, level=1, width=4
 * registration.state_store[11]: store=0x406430, end=0x406437, level=0, width=4
 * registration.state_store[12]: store=0x406468, end=0x40646F, level=6, width=4
 * registration.state_store[13]: store=0x406498, end=0x40649F, level=0, width=4
 * registration.state_store[14]: store=0x4064D9, end=0x4064E0, level=0, width=4
 * registration.state_store[15]: store=0x4064E0, end=0x4064E7, level=-2, width=4
 */
void sub_4062A0(void* arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406530 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x406530, 0x4066F9)
 * highir.structured_regions=8, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x40A288, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40655A, remove=0x0
 * registration.scope[0]: finally, enclosing=-2, filter=0x0, handler=0x4066D9
 * registration.scope[1]: except, enclosing=0, filter=0x4066B2, handler=0x4066B8
 * registration.scope[2]: except, enclosing=1, filter=0x406699, handler=0x40669F
 * registration.scope[3]: except, enclosing=2, filter=0x406680, handler=0x406686
 * registration.scope[4]: except, enclosing=3, filter=0x406654, handler=0x406664
 * registration.scope[5]: except, enclosing=4, filter=0x406628, handler=0x406638
 * registration.scope[6]: except, enclosing=5, filter=0x4065F5, handler=0x406608
 * registration.scope[7]: except, enclosing=6, filter=0x4065B8, handler=0x4065E2
 * registration.state_store[0]: store=0x40656A, end=0x406571, level=0, width=4
 * registration.state_store[1]: store=0x406571, end=0x406578, level=1, width=4
 * registration.state_store[2]: store=0x406578, end=0x40657F, level=2, width=4
 * registration.state_store[3]: store=0x40657F, end=0x406586, level=3, width=4
 * registration.state_store[4]: store=0x406586, end=0x40658D, level=4, width=4
 * registration.state_store[5]: store=0x40658D, end=0x406594, level=5, width=4
 * registration.state_store[6]: store=0x406594, end=0x40659B, level=6, width=4
 * registration.state_store[7]: store=0x40659B, end=0x4065A2, level=7, width=4
 * registration.state_store[8]: store=0x4065AF, end=0x4065B6, level=6, width=4
 * registration.state_store[9]: store=0x4065E5, end=0x4065EC, level=6, width=4
 * registration.state_store[10]: store=0x4065EC, end=0x4065F3, level=5, width=4
 * registration.state_store[11]: store=0x406618, end=0x40661F, level=5, width=4
 * registration.state_store[12]: store=0x40661F, end=0x406626, level=4, width=4
 * registration.state_store[13]: store=0x40663B, end=0x406642, level=4, width=4
 * registration.state_store[14]: store=0x406644, end=0x40664B, level=4, width=4
 * registration.state_store[15]: store=0x40664B, end=0x406652, level=3, width=4
 * registration.state_store[16]: store=0x406667, end=0x40666E, level=3, width=4
 * registration.state_store[17]: store=0x406670, end=0x406677, level=3, width=4
 * registration.state_store[18]: store=0x406677, end=0x40667E, level=2, width=4
 * registration.state_store[19]: store=0x406689, end=0x406690, level=2, width=4
 * registration.state_store[20]: store=0x406690, end=0x406697, level=1, width=4
 * registration.state_store[21]: store=0x4066A2, end=0x4066A9, level=1, width=4
 * registration.state_store[22]: store=0x4066A9, end=0x4066B0, level=0, width=4
 * registration.state_store[23]: store=0x4066BB, end=0x4066C2, level=0, width=4
 * registration.state_store[24]: store=0x4066C4, end=0x4066CB, level=0, width=4
 * registration.state_store[25]: store=0x4066CB, end=0x4066D2, level=-2, width=4
 */
void sub_406530(void* arg0) {
    uint32_t var_m20;
    uint32_t t18_21;
    uint32_t t18_36;
    uint32_t t18_5;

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
                                    t18_5 = *(uint32_t *)var_m20;
                                    *(int32_t *)var_m20 = t18_5 + 1;
                                } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 1) ? (*(int32_t *)var_m20) : (EXCEPTION_CONTINUE_SEARCH)) {
                                }
                            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), EXCEPTION_EXECUTE_HANDLER) {
                                t18_21 = *(uint32_t *)var_m20;
                                *(int32_t *)var_m20 = t18_21 + 2;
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
        /* finally handler @ 0x4066D9 */
        t18_36 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_36 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406700 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x406700, 0x406883)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x40A120, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40672A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x406831, handler=0x40685A
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x406807
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x4067C3
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x40679A
 * registration.state_store[0]: store=0x40673A, end=0x406741, level=0, width=4
 * registration.state_store[1]: store=0x406741, end=0x406748, level=1, width=4
 * registration.state_store[2]: store=0x40674F, end=0x406756, level=2, width=4
 * registration.state_store[3]: store=0x40676A, end=0x406771, level=3, width=4
 * registration.state_store[4]: store=0x406785, end=0x40678C, level=2, width=4
 * registration.state_store[5]: store=0x4067AE, end=0x4067B5, level=1, width=4
 * registration.state_store[6]: store=0x4067F2, end=0x4067F9, level=0, width=4
 * registration.state_store[7]: store=0x406828, end=0x40682F, level=-2, width=4
 * registration.state_store[8]: store=0x40686A, end=0x406871, level=-2, width=4
 */
void sub_406700(void* arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406890 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x406890, 0x406BCA)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x40A008, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x4068BA, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x4068FE, handler=0x406911
 * registration.state_store[0]: store=0x4068DE, end=0x4068E5, level=0, width=4
 * registration.state_store[1]: store=0x4068F5, end=0x4068FC, level=-2, width=4
 * registration.state_store[2]: store=0x40691D, end=0x406924, level=-2, width=4
 */
int32_t sub_406890(void) {
    _Alignas(16) struct frame_406890 {
        uint8_t gap0[8];
        uint8_t var_m38[4];
        uint8_t var_m34[16];
        int32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[8];
        int32_t var_m14;
        uint8_t gap30[32];
    } stack_storage;
    int32_t v63;
    int32_t v64;
    int32_t v65;

    stack_storage.var_m24 = 0;
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4112] /* "    test79..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_405AE0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4128] /* "filter 2..." */, 0), EXCEPTION_EXECUTE_HANDLER) {
        stack_storage.var_m20 = stack_storage.var_m20 + 1;
    }
    if ((int32_t)stack_storage.var_m20 != 3) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4148] /* "failed\n" */, 0);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4140] /* "passed\n" */, 0);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4156] /* "    test80..." */, 0);
    if (sub_405BC0()) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4172] /* "failed\n" */, 0);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4180] /* "passed\n" */, 0);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4188] /* "    test81..." */, 0);
    stack_storage.var_m20 = 0;
    sub_405CA0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 1) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4212] /* "passed\n" */, 0);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4204] /* "failed\n" */, 0);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4220] /* "    test82..." */, 0);
    stack_storage.var_m20 = 1;
    sub_406BF0((uintptr_t)&stack_storage.var_m20, (void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 0) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4244] /* "passed\n" */, 0);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4236] /* "failed\n" */, 0);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4252] /* "    test83..." */, 0);
    if (sub_405D40()) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4268] /* "failed\n" */, 0);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4276] /* "passed\n" */, 0);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4284] /* "    test84..." */, 0);
    stack_storage.var_m20 = 0;
    sub_405E50((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 2) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4308] /* "passed\n" */, 0);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4300] /* "failed\n" */, 0);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4316] /* "    test85..." */, 0);
    stack_storage.var_m20 = 0;
    sub_405F40((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 7) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4340] /* "passed\n" */, 0);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4332] /* "failed\n" */, 0);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4348] /* "    test86..." */, 0);
    stack_storage.var_m20 = 0;
    sub_406130((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 4) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4376] /* "passed\n" */, 0);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4364] /* "failed %d\n" */, (int32_t)stack_storage.var_m20);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4384] /* "    test87..." */, 0);
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4400] /* "skipped\n" */, 0);
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4412] /* "    test88..." */, 0);
    stack_storage.var_m20 = 0;
    sub_406530((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 6) {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4440] /* "passed\n" */, 0);
    } else {
        sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4428] /* "failed %d\n" */, (int32_t)stack_storage.var_m20);
    }
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4448] /* "    test89..." */, 0);
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4464] /* "skipped\n" */, 0);
    sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4476] /* "    test90..." */, 0);
    stack_storage.var_m20 = 0;
    sub_406E00((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 0) {
        v63 = sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4504] /* "passed\n" */, 0);
        v64 = v63;
    } else {
        v65 = sub_404750((uint32_t)(uintptr_t)&g_40B000_bytes.b[4492] /* "failed %d\n" */, (int32_t)stack_storage.var_m20);
        v64 = v65;
    }
    return v64;
}

/* neverd.entry: 0x406BD0 */
_Noreturn void sub_406BD0(int32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406BF0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x406BF0, 0x406D30)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x40A330, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x406C1A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x406CE6, handler=0x406CEC
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x406C4F
 * registration.state_store[0]: store=0x406C2A, end=0x406C31, level=0, width=4
 * registration.state_store[1]: store=0x406C31, end=0x406C38, level=1, width=4
 * registration.state_store[2]: store=0x406C3E, end=0x406C45, level=0, width=4
 * registration.state_store[3]: store=0x406CDD, end=0x406CE4, level=-2, width=4
 * registration.state_store[4]: store=0x406CEF, end=0x406CF6, level=-2, width=4
 */
int32_t sub_406BF0(int32_t arg0, void* arg1) {extern void Test82(long *); Test82((long *)arg0);return 0;}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406D30 */
/* neverd.exception: encoding=x86-cxx-funcinfo, status=complete, personality=__CxxFrameHandler3
 * code=[0x406D30, 0x406DF3)
 * highir.structured_regions=0, fallback_regions=2
 * registration.handler=0x408455, scope_table=0x40A308, frame_offset=-12, try_level_offset=-4, entry_level=-1, install=0x406D52, remove=0x0
 * registration.state_store[0]: store=0x406D62, end=0x406D69, level=0, width=4
 * registration.state_store[1]: store=0x406D98, end=0x406D9C, level=1, width=1
 * registration.state_store[2]: store=0x406DA8, end=0x406DAC, level=0, width=1
 * registration.state_store[3]: store=0x406DCA, end=0x406DD1, level=-1, width=4
 * cxx.format=fh3, states=2, try_blocks=0, ip_states=0
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x408440
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x408448
 */
int32_t sub_406D30(void);

/* neverd.entry: 0x406E00 */
int32_t sub_406E00(void* arg0) {extern void Test90(long *); Test90((long *)arg0);return 0;}

/* neverd.entry: 0x406E20 */
int32_t sub_406E20(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x406E50 */
int32_t sub_406E50(int32_t arg0);

/* neverd.entry: 0x406E68 */
/* neverd.prototype: windows-user-x86: VOID __stdcall RaiseException(DWORD dwExceptionCode, DWORD dwExceptionFlags, DWORD nNumberOfArguments, const ULONG_PTR *lpArguments) */
__attribute__((stdcall)) void RaiseException(DWORD dwExceptionCode, DWORD dwExceptionFlags, DWORD nNumberOfArguments, __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))* lpArguments);

/* neverd.entry: 0x406E70 */
void sub_406E70(int32_t arg0) {
    if (arg0 == *(int32_t *)(uintptr_t)(&g_40B000_bytes.b[4544])) {
        return;
    }
    __fastfail(2);
}

/* neverd.entry: 0x406E80 */
int32_t sub_406E80(int32_t arg0, void* arg1, int32_t arg2, int32_t arg3, int32_t arg4);

/* neverd.entry: 0x406EB0 */
void sub_406EB0(void* arg0);

/* neverd.entry: 0x406EC0 */
int32_t sub_406EC0(void* arg0, int32_t arg1);

/* neverd.entry: 0x406EF0 */
int32_t sub_406EF0(void);

/* neverd.entry: 0x406FA0 */
int32_t sub_406FA0(void);

/* neverd.entry: 0x406FB0 */
int32_t sub_406FB0(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406FF0 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x406FF0, 0x4071EF)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x40A390, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40701A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x407173, handler=0x407188
 * registration.state_store[0]: store=0x40703A, end=0x407041, level=0, width=4
 * registration.state_store[1]: store=0x40707B, end=0x407082, level=-2, width=4
 * registration.state_store[2]: store=0x407158, end=0x40715F, level=-2, width=4
 * registration.state_store[3]: store=0x40719F, end=0x4071A6, level=-2, width=4
 */
int32_t sub_406FF0(void);

/* neverd.entry: 0x4071F0 */
int32_t sub_4071F0(void);

/* neverd.entry: 0x407200 */
int32_t sub_407200(void);

/* neverd.entry: 0x407240 */
int32_t sub_407240(void);

/* neverd.entry: 0x407270 */
int32_t sub_407270(void);

/* neverd.entry: 0x4072A0 */
_Noreturn void sub_4072A0(int32_t arg0);

/* neverd.entry: 0x4072B0 */
_Noreturn void sub_4072B0(int32_t arg0);

/* neverd.entry: 0x4072C0 */
void sub_4072C0(int32_t arg0);

/* neverd.entry: 0x4072D0 */
int32_t sub_4072D0(void* arg0, int32_t arg1);

/* neverd.entry: 0x407320 */
int32_t sub_407320(void* arg0);

/* neverd.entry: 0x407370 */
int32_t sub_407370(void);

/* neverd.entry: 0x407490 */
int32_t sub_407490(int32_t arg0, int32_t arg1, int32_t arg2, void* arg3, int32_t arg4, int32_t arg5);

/* neverd.entry: 0x407510 */
int8_t sub_407510(int32_t arg0);

/* neverd.entry: 0x407550 */
int8_t sub_407550(int32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x407600 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x407600, 0x4076D3)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x406E80, scope_table=0x40A3B0, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40762A, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x4076A2, handler=0x4076B5
 * registration.state_store[0]: store=0x407633, end=0x40763A, level=0, width=4
 * registration.state_store[1]: store=0x407687, end=0x40768E, level=-2, width=4
 * registration.state_store[2]: store=0x4076B8, end=0x4076BF, level=-2, width=4
 */
int8_t sub_407600(int32_t arg0);

/* neverd.entry: 0x4076E0 */
int32_t sub_4076E0(int32_t arg0);

/* neverd.entry: 0x407700 */
int8_t sub_407700(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407730 */
int32_t sub_407730(int32_t arg0);

/* neverd.entry: 0x407770 */
int32_t sub_407770(int32_t arg0);

/* neverd.entry: 0x4077A0 */
int32_t sub_4077A0(int32_t arg0);

/* neverd.entry: 0x4077F0 */
int32_t sub_4077F0(void);

/* neverd.entry: 0x407840 */
int32_t sub_407840(void);

/* neverd.entry: 0x4078F0 */
int32_t sub_4078F0(void);

/* neverd.entry: 0x407900 */
int32_t sub_407900(void);

/* neverd.entry: 0x407910 */
int32_t sub_407910(void);

/* neverd.entry: 0x407920 */
int32_t sub_407920(void);

/* neverd.entry: 0x407930 */
int32_t sub_407930(void);

/* neverd.entry: 0x407940 */
int32_t sub_407940(void);

/* neverd.entry: 0x407950 */
void sub_407950(void);

/* neverd.entry: 0x407970 */
int8_t sub_407970(void);

/* neverd.entry: 0x407980 */
int32_t sub_407980(void);

/* neverd.entry: 0x4079B0 */
void sub_4079B0(void);

/* neverd.entry: 0x4079C0 */
void sub_4079C0(void);

/* neverd.entry: 0x4079D0 */
int32_t sub_4079D0(void);

/* neverd.entry: 0x4079E0 */
int32_t sub_4079E0(void);

/* neverd.entry: 0x407A00 */
int32_t sub_407A00(void);

/* neverd.entry: 0x407A10 */
int32_t sub_407A10(void);

/* neverd.entry: 0x407A20 */
int32_t sub_407A20(void);

/* neverd.entry: 0x407A30 */
_Noreturn void sub_407A30(int32_t arg0);

/* neverd.entry: 0x407A40 */
int32_t sub_407A40(void);

/* neverd.entry: 0x407A80 */
int32_t sub_407A80(void);

/* neverd.entry: 0x407A90 */
int32_t sub_407A90(void);

/* neverd.entry: 0x407AA0 */
int32_t sub_407AA0(void);

/* neverd.entry: 0x407AF0 */
int32_t sub_407AF0(void);

/* neverd.entry: 0x407B00 */
int32_t sub_407B00(void);

/* neverd.entry: 0x407B10 */
int32_t sub_407B10(void* arg0);

/* neverd.entry: 0x407B80 */
int32_t sub_407B80(void);

/* neverd.entry: 0x407BB0 */
int32_t sub_407BB0(void);

/* neverd.entry: 0x407BE0 */
void sub_407BE0(void);

/* neverd.entry: 0x407BF0 */
int32_t sub_407BF0(void* arg0);

/* neverd.entry: 0x407C00 */
int32_t sub_407C00(void* arg0);

/* neverd.entry: 0x407C10 */
int32_t sub_407C10(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407C20 */
int32_t sub_407C20(int32_t arg0);

/* neverd.entry: 0x407C40 */
int32_t sub_407C40(int32_t arg0);

/* neverd.entry: 0x407C80 */
int32_t sub_407C80(int32_t arg0);

/* neverd.entry: 0x407CB0 */
int32_t sub_407CB0(void);

/* neverd.entry: 0x407CD0 */
int32_t sub_407CD0(int32_t arg0);

/* neverd.entry: 0x407D10 */
void sub_407D10(int32_t arg0);

/* neverd.entry: 0x407D40 */
int32_t sub_407D40(int32_t arg0);

/* neverd.entry: 0x407D60 */
int32_t sub_407D60(int32_t arg0);

/* neverd.entry: 0x407D70 */
int32_t sub_407D70(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x407DA0 */
int32_t sub_407DA0(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x407DF0 */
int32_t sub_407DF0(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x407E30 */
int32_t sub_407E30(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x407E80 */
int32_t sub_407E80(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x407EA0 */
int32_t sub_407EA0(void);

/* neverd.entry: 0x407EC0 */
void sub_407EC0(int32_t arg0);

/* neverd.entry: 0x407ED0 */
__attribute__((target("xsave")))
int32_t sub_407ED0(void);

/* neverd.entry: 0x408200 */
int32_t sub_408200(void);

/* neverd.entry: 0x40820C */
_Noreturn void sub_40820C(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x408212 */
int32_t sub_408212(void);

/* neverd.entry: 0x408218 */
int32_t sub_408218(void) {
    return (int32_t)_seh_longjmp_unwind4();
}

/* neverd.entry: 0x40821E */
/* sub_40821E jumps to the import _setjmp3 through _imp___setjmp3,
   which receives every argument passed here, the variadic ones too.
   C cannot pass those on: the stub is the import, and a call to it
   is a call to _setjmp3. */

/* neverd.entry: 0x408224 */
_Noreturn void sub_408224(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x40822A */
int32_t sub_40822A(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

/* neverd.entry: 0x408230 */
int32_t sub_408230(void);

/* neverd.entry: 0x408236 */
int32_t sub_408236(void);

/* neverd.entry: 0x40823C */
void sub_40823C(int32_t arg0);

/* neverd.entry: 0x408242 */
int32_t sub_408242(void);

/* neverd.entry: 0x408248 */
int32_t sub_408248(void);

/* neverd.entry: 0x40824E */
int32_t sub_40824E(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x408254 */
int32_t sub_408254(int32_t arg0);

/* neverd.entry: 0x40825A */
int32_t sub_40825A(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5);

/* neverd.entry: 0x408260 */
int32_t sub_408260(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x408266 */
double sub_408266(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x40826C */
double sub_40826C(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x408272 */
int32_t sub_408272(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x408278 */
void sub_408278(int32_t arg0);

/* neverd.entry: 0x40827E */
void sub_40827E(int32_t arg0);

/* neverd.entry: 0x408284 */
int32_t sub_408284(int32_t arg0);

/* neverd.entry: 0x40828A */
int32_t sub_40828A(void);

/* neverd.entry: 0x408290 */
int32_t sub_408290(void);

/* neverd.entry: 0x408296 */
void sub_408296(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x40829C */
int32_t sub_40829C(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4082A2 */
_Noreturn void sub_4082A2(int32_t arg0);

/* neverd.entry: 0x4082A8 */
_Noreturn void sub_4082A8(int32_t arg0);

/* neverd.entry: 0x4082AE */
int32_t sub_4082AE(int32_t arg0);

/* neverd.entry: 0x4082B4 */
int32_t sub_4082B4(void);

/* neverd.entry: 0x4082BA */
int32_t sub_4082BA(void);

/* neverd.entry: 0x4082C0 */
void sub_4082C0(void);

/* neverd.entry: 0x4082C6 */
void sub_4082C6(void);

/* neverd.entry: 0x4082CC */
void sub_4082CC(int32_t arg0);

/* neverd.entry: 0x4082D2 */
int32_t sub_4082D2(int32_t arg0);

/* neverd.entry: 0x4082D8 */
int32_t sub_4082D8(int32_t arg0);

/* neverd.entry: 0x4082DE */
int32_t sub_4082DE(void);

/* neverd.entry: 0x4082E4 */
int32_t sub_4082E4(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4082EA */
int32_t sub_4082EA(int32_t arg0);

/* neverd.entry: 0x4082F0 */
int32_t sub_4082F0(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4082F6 */
int32_t sub_4082F6(int32_t arg0);

/* neverd.entry: 0x4082FC */
int32_t sub_4082FC(int32_t arg0);

/* neverd.entry: 0x408302 */
int32_t sub_408302(int32_t arg0);

/* neverd.entry: 0x408308 */
_Noreturn void sub_408308(void);

/* neverd.entry: 0x40830E */
void sub_40830E(int32_t arg0);

/* neverd.entry: 0x408314 */
/* neverd.prototype: windows-user-x86: WINBOOL __stdcall QueryPerformanceCounter(LARGE_INTEGER *lpPerformanceCount) */
__attribute__((stdcall)) WINBOOL QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);

/* neverd.entry: 0x40831A */
/* neverd.prototype: windows-user-x86: DWORD __stdcall GetCurrentProcessId(void) */
__attribute__((stdcall)) DWORD GetCurrentProcessId(void);

/* neverd.entry: 0x408320 */
/* neverd.prototype: windows-user-x86: DWORD __stdcall GetCurrentThreadId(void) */
__attribute__((stdcall)) DWORD GetCurrentThreadId(void);

/* neverd.entry: 0x408326 */
/* neverd.prototype: windows-user-x86: VOID __stdcall GetSystemTimeAsFileTime(LPFILETIME lpSystemTimeAsFileTime) */
__attribute__((stdcall)) void GetSystemTimeAsFileTime(LPFILETIME lpSystemTimeAsFileTime);

/* neverd.entry: 0x40832C */
/* neverd.prototype: windows-user-x86: VOID __stdcall InitializeSListHead(PSLIST_HEADER ListHead) */
__attribute__((stdcall)) void InitializeSListHead(PSLIST_HEADER ListHead);

/* neverd.entry: 0x408332 */
/* neverd.prototype: windows-user-x86: LPTOP_LEVEL_EXCEPTION_FILTER __stdcall SetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER lpTopLevelExceptionFilter) */
__attribute__((stdcall)) LPTOP_LEVEL_EXCEPTION_FILTER SetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER lpTopLevelExceptionFilter);

/* neverd.entry: 0x408338 */
/* neverd.prototype: windows-user-x86: VOID __stdcall GetStartupInfoW(LPSTARTUPINFOW lpStartupInfo) */
__attribute__((stdcall)) void GetStartupInfoW(LPSTARTUPINFOW lpStartupInfo);

/* neverd.entry: 0x40833E */
/* neverd.prototype: windows-user-x86: HMODULE __stdcall GetModuleHandleW(LPCWSTR lpModuleName) */
__attribute__((stdcall)) HMODULE GetModuleHandleW(LPCWSTR lpModuleName);

/* neverd.entry: 0x408344 */
/* neverd.prototype: windows-user-x86: WINBOOL __stdcall IsProcessorFeaturePresent(DWORD ProcessorFeature) */
__attribute__((stdcall)) WINBOOL IsProcessorFeaturePresent(DWORD ProcessorFeature);

/* neverd.entry: 0x408350 */
int32_t sub_408350(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4083E0 */
int8_t sub_4083E0(void);

/* neverd.entry: 0x4083F0 */
int8_t sub_4083F0(void);

/* neverd.entry: 0x408400 */
int8_t sub_408400(void);

/* neverd.entry: 0x408410 */
int8_t sub_408410(void);

/* neverd.entry: 0x408420 */
int8_t sub_408420(void);

/* neverd.entry: 0x408430 */
int32_t sub_408430(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x408440 */
void sub_408440(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x408448 */
void sub_408448(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x408455 */
int32_t sub_408455(int32_t arg0, void* arg1, int32_t arg2, int32_t arg3);

int _fltused;
void mainCRTStartup(void) {  unsigned val=sub_4015E0();fflush(0);ExitProcess(val); }
