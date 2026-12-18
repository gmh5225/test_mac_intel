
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

static inline int32_t neverd_mem_load_fs_i32(uintptr_t address) {
    int32_t value;
    __builtin_memcpy(&value, (const int32_t __attribute__((address_space(257))) *)(uintptr_t)(address), sizeof(value));
    return value;
}

static inline int32_t neverd_mem_store_fs_i32(uintptr_t address, int32_t value) {
    __builtin_memcpy((int32_t __attribute__((address_space(257))) *)(uintptr_t)(address), &value, sizeof(value));
    return value;
}

static inline uint32_t neverd_mem_load_fs_u32(uintptr_t address) {
    uint32_t value;
    __builtin_memcpy(&value, (const uint32_t __attribute__((address_space(257))) *)(uintptr_t)(address), sizeof(value));
    return value;
}

static inline uint32_t neverd_mem_store_fs_u32(uintptr_t address, uint32_t value) {
    __builtin_memcpy((uint32_t __attribute__((address_space(257))) *)(uintptr_t)(address), &value, sizeof(value));
    return value;
}

/* EH view intrinsic: EBP supplied by the runtime to this unwind action:
 * the frame pointer of the parent invocation whose state it unwinds. */
extern uint32_t __neverd_x86_callback_ebp(uint32_t parent, uint32_t action);

int32_t sub_401000(int32_t, int32_t, void*);
void sub_401030(int32_t);
int32_t sub_401050(void*, void*, int32_t);
void sub_401090(int32_t, void*);
void sub_401110(int32_t, int32_t, void*);
int32_t sub_4011A0(int32_t, void*);
void sub_401250(int32_t, void*);
int32_t sub_401320(void*, void*);
int32_t sub_401370(void*, void*);
int32_t sub_4013F0(void*);
void sub_401490(void*);
int32_t sub_401530(int32_t);
double sub_401540(int32_t, int32_t);
int32_t sub_401580(void);
int32_t sub_4045A0(int32_t, int32_t);
int32_t sub_4045C0(void);
int32_t sub_4045D0(int32_t, int32_t, int32_t, int32_t);
int32_t sub_404600(int32_t, int32_t);
int32_t sub_404640(void);
void sub_404660(void*, void*);
void sub_404750(void*, void*);
void sub_404840(void*, void*);
void sub_404990(void*, void*);
void sub_404AE0(void*, void*);
void sub_404C20(void*, void*);
void sub_404D70(void*, void*);
void sub_404F10(void*, void*);
void sub_4050B0(void*, void*);
void sub_405250(void*, void*);
int32_t sub_4053F0(void);
void sub_4058E0(void*, void*);
int32_t sub_4059B0(void);
void sub_405A80(void*);
int32_t sub_405B10(void);
void sub_405C10(void*);
int32_t sub_405CF0(void*);
void sub_405ED0(void*);
void sub_4062A0(void*);
int32_t sub_4065D0(void);
_Noreturn void sub_406900(int32_t);
int32_t sub_406920(int32_t, void*);
int32_t sub_406A50(void);
int32_t sub_406B00(void*);
int32_t sub_406B20(int32_t, int32_t);
int32_t sub_406B50(int32_t);
int32_t sub_406B75(void*, int32_t);
int32_t sub_406B98(void);
int32_t sub_406C43(void);
int32_t sub_406C4B(void);
int32_t sub_406C67(void);
void sub_406E53(int32_t);
int32_t sub_406E61(void*, int32_t);
int32_t sub_406EDD(void);
int8_t sub_406FD8(int32_t);
int8_t sub_407011(int32_t);
int8_t sub_407098(int32_t);
int32_t sub_40712F(int32_t);
int8_t sub_40714C(int32_t, int32_t);
int32_t sub_407174(int32_t);
int32_t sub_4071C5(int32_t);
int32_t sub_4071DA(void);
void sub_407227(void);
int32_t sub_407272(void);
int32_t sub_407275(void);
int32_t sub_407279(void);
int32_t sub_40727C(void);
int32_t sub_407282(void);
int32_t sub_407285(void);
void sub_407288(void);
int8_t sub_4072A0(void);
int32_t sub_4072A3(void);
void sub_4072C4(void);
void sub_4072C7(void);
int32_t sub_4072CA(void);
int32_t sub_4072D0(void);
int32_t sub_4072ED(void);
int32_t sub_4072F9(void);
int32_t sub_4072FF(void);
int32_t sub_407305(int32_t);
int32_t sub_40744A(void);
int32_t sub_40744F(void);
int32_t sub_407452(void);
int32_t sub_407494(void);
int32_t sub_4074A0(void);
int32_t sub_4074A3(void*);
void sub_4074F9(void);
void sub_407504(void);
void sub_407530(void);
int32_t sub_4075C4(int32_t, void*, int32_t, int32_t, int32_t);
void sub_4075F3(void);
void sub_4077D0(void);
void sub_407818(int32_t);
int32_t sub_40781D(void);
int32_t sub_407B37(void);
void sub_407B43(int32_t);
int32_t sub_407B51(int32_t);
int32_t sub_407B79(void);
int32_t sub_407C81(int32_t);
int32_t sub_407E7F(void);
int32_t sub_407E97(void);
int8_t sub_407FC9(void);
int8_t sub_407FD2(void);
int32_t sub_407FDB(int32_t, int32_t);
void sub_408060(void);
void sub_408068(void);
int32_t sub_408075(int32_t, int32_t, int32_t, int32_t);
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
extern int32_t _builtin_return_address();
extern void _c_exit(void);
extern void _cexit(void);
extern int32_t _configthreadlocale(int32_t);
extern int32_t _configure_narrow_argv(enum _crt_argv_mode);
extern int32_t _controlfp_s(uint32_t *, uint32_t, uint32_t);
extern int32_t _crt_at_quick_exit(void (*)(void));
extern int32_t _crt_atexit(void (*)(void));
extern int _except_handler3();
extern int _except_handler4_common();
extern int32_t _execute_onexit_table(struct _onexit_table_t *);
extern char **_get_initial_narrow_environment(void);
extern __attribute__((stdcall)) void* _imp__GetCurrentProcess();
extern __attribute__((stdcall)) __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) _imp__GetCurrentProcessId();
extern __attribute__((stdcall)) __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) _imp__GetCurrentThreadId();
extern __attribute__((stdcall)) HINSTANCE__* _imp__GetModuleHandleW(uint16_t* lpModuleName);
extern __attribute__((stdcall)) void _imp__GetStartupInfoW(_STARTUPINFOW* lpStartupInfo);
extern __attribute__((stdcall)) void _imp__GetSystemTimeAsFileTime(_FILETIME* lpSystemTimeAsFileTime);
extern __attribute__((stdcall)) void _imp__InitializeSListHead(_SLIST_HEADER* ListHead);
extern __attribute__((stdcall)) int32_t _imp__IsDebuggerPresent();
extern __attribute__((stdcall)) int32_t _imp__IsProcessorFeaturePresent(__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) ProcessorFeature);
extern __attribute__((stdcall)) int32_t _imp__QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
extern __attribute__((stdcall)) void _imp__RaiseException(__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) dwExceptionCode, __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) dwExceptionFlags, __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) nNumberOfArguments, __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))* lpArguments);
extern __attribute__((stdcall)) __typeof__(__builtin_choose_expr(sizeof(long) == 4, (long)0, (int32_t)0)) (__attribute__((stdcall)) *_imp__SetUnhandledExceptionFilter(__typeof__(__builtin_choose_expr(sizeof(long) == 4, (long)0, (int32_t)0)) (__attribute__((stdcall)) *lpTopLevelExceptionFilter)(struct _EXCEPTION_POINTERS*)))(struct _EXCEPTION_POINTERS*);
extern __attribute__((stdcall)) int32_t _imp__TerminateProcess(void* hProcess, uint32_t uExitCode);
extern __attribute__((stdcall)) __typeof__(__builtin_choose_expr(sizeof(long) == 4, (long)0, (int32_t)0)) _imp__UnhandledExceptionFilter(struct _EXCEPTION_POINTERS* ExceptionInfo);
extern int32_t _initialize_narrow_environment(void);
extern int32_t _initialize_onexit_table(struct _onexit_table_t *);
extern void _initterm(void (**)(void), void (**)(void));
extern int32_t _initterm_e(int32_t (**)(void), int32_t (**)(void));
extern int _local_unwind2();
extern void _longjmpex(int32_t *, int32_t) __attribute__((noreturn));
extern int32_t _register_onexit_function(struct _onexit_table_t *, int32_t (*)(void));
extern void _register_thread_local_exe_atexit_callback(_tls_callback_type);
extern int32_t _seh_filter_dll(unsigned long, struct _EXCEPTION_POINTERS *);
extern int32_t _seh_filter_exe(unsigned long, struct _EXCEPTION_POINTERS *);
extern int _seh_longjmp_unwind();
extern void _set_app_type(enum _crt_app_type);
extern int32_t _set_fmode(int32_t);
extern int32_t _set_new_mode(int32_t);
extern __attribute__((returns_twice)) int32_t _setjmp3(int32_t *, int32_t, ...);
extern void terminate(void) __attribute__((noreturn));

extern unsigned char __ImageBase[];
union g_406A34_bytes_words { uintptr_t w[7]; unsigned char b[28]; };
extern union g_406A34_bytes_words g_406A34_bytes;
union g_409000_bytes_words { uintptr_t w[1635]; unsigned char b[6540]; };
extern union g_409000_bytes_words g_409000_bytes;
union g_40B000_bytes_words { uintptr_t w[1390]; unsigned char b[5560]; };
extern union g_40B000_bytes_words g_40B000_bytes;
/* neverd.image: 0x406A34 .. 0x406A50 */
union g_406A34_bytes_words g_406A34_bytes = { .w = { 0x40698Au, 0x4069A0u, 0x4069A9u, 0x4069BFu, 0x4069D5u, 0x4069EBu, 0xCCCCCCCCu } };
/* neverd.image: 0x409000 .. 0x40A98A */
union g_409000_bytes_words g_409000_bytes = { .w = {
  0xA434u, 0xA962u, 0xA94Eu, 0xA932u, 0xA920u, 0xA902u, 0xA8E6u, 0xA8D2u,
  0xA8BCu, 0xA8A2u, 0xA88Cu, 0xA876u, 0xA85Cu, 0xA976u, 0, 0xA4C0u,
  0xA54Au, 0xA454u, 0xA4D6u, 0xA4ECu, 0xA50Cu, 0xA522u, 0xA49Eu, 0xA488u,
  0xA476u, 0xA4AAu, 0xA540u, 0xA462u, 0, 0xA7B0u, 0xA6FEu, 0,
  0xA6E8u, 0, 0xA5B8u, 0xA5E0u, 0xA5B2u, 0, 0xA6B0u, 0xA5F4u,
  0xA71Eu, 0xA730u, 0xA6A6u, 0xA768u, 0xA780u, 0xA78Eu, 0xA7A4u, 0xA630u,
  0xA68Au, 0xA5D0u, 0xA60Eu, 0xA652u, 0xA674u, 0xA5BEu, 0xA66Cu, 0xA74Cu,
  0xA5A2u, 0xA65Eu, 0xA6BAu, 0xA698u, 0, 0xA67Cu, 0xA588u, 0xA576u,
  0xA70Eu, 0, 0x4075F3u, 0x4075F3u, 0, 0, 0x406C4Bu, 0,
  0, 0x406B98u, 0x406C43u, 0, 0, 0, 0, 0,
  0, 0x3FF00000u, 0, 0x40000000u, 0xD33972Bu, 0x7E444ECDu, 0x656D6F73u, 0x6E696874u,
  0x61662067u, 0x64656C69u, 0xA21u, 0x20776F68u, 0x20646964u, 0x20756F79u, 0x20746567u, 0x65726568u,
  0xA3Fu, 0x74616877u, 0xA3F213Fu, 0, 0x20746F6Eu, 0x72726F63u, 0xA746365u, 0,
  0x6F727265u, 0xA2172u, (uintptr_t)&g_409000_bytes.b[832], 0x406B75u, (uintptr_t)&g_40B000_bytes.b[4744], (uintptr_t)&g_40B000_bytes.b[4824], 0xC0u, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, (uintptr_t)&g_40B000_bytes.b[4544], (uintptr_t)&g_409000_bytes.b[904], 0x3u,
  (uintptr_t)&g_409000_bytes.b[264], 0, 0, 0, 0x100u, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, (uintptr_t)&g_409000_bytes.b[916], 0,
  0, 0, 0, 0, (uintptr_t)&g_409000_bytes.b[272], 0, 0, 0x4FC6CEEFu,
  0, 0xDu, 0x2FCu, 0x94B8u, 0x7AB8u, 0, 0x4FC6CEEFu, 0,
  0x10u, 0x24u, 0x97B4u, 0x7DB4u, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, (uintptr_t)&g_40B000_bytes.b[4628], (uintptr_t)&g_409000_bytes.b[852], 0, 0, 0x1u,
  (uintptr_t)&g_409000_bytes.b[868], (uintptr_t)&g_409000_bytes.b[876], 0, (uintptr_t)&g_40B000_bytes.b[4628], 0, 0, 0xFFFFFFFFu, 0,
  0x40u, (uintptr_t)&g_409000_bytes.b[852], 0x75C4u, 0x7E73u, 0x8075u, 0x18u, 0x80038003u, 0x93ACu,
  0xECu, 0x9498u, 0x20u, 0x281Cu, 0x2822u, 0x284Fu, 0x2855u, 0x5AA6u,
  0x5ABBu, 0x5C55u, 0x5C5Du, 0x5DEEu, 0x5DF6u, 0x5E55u, 0x5E5Du, 0x5F2Au,
  0x5F32u, 0x6098u, 0x60A0u, 0x60CEu, 0x60D6u, 0x6124u, 0x612Cu, 0x615Au,
  0x6162u, 0x619Du, 0x61A5u, 0x6308u, 0x6310u, 0x6333u, 0x6371u, 0x6379u,
  0x64B3u, 0x64BBu, 0x64CEu, 0x64D6u, 0x656Bu, 0x6573u, 0x75FCu, 0x7606u,
  0x766Cu, 0x767Du, 0x76A4u, 0x76C3u, 0x7794u, 0x77D1u, 0x7806u, 0x7854u,
  0x788Fu, 0x78FBu, 0x7937u, 0x7962u, 0x79EAu, 0x79EFu, 0x79F2u, 0x79F5u,
  0x7A60u, 0x7A68u, 0x7AD0u, 0x7AD8u, 0x7C53u, 0x7C63u, 0x1000u, 0x5B68u,
  0x6B6Eu, 0x9F2u, 0x75C4u, 0x8A9u, 0x7FC9u, 0xB8u, 0, 0x1000u,
  0x7060u, 0x7865742Eu, 0x6E6D2474u, 0, 0x8060u, 0x21u, 0x7865742Eu, 0x782474u,
  0x9000u, 0x108u, 0x6164692Eu, 0x35246174u, 0, 0x9108u, 0xCu, 0x6330302Eu,
  0x6766u, 0x9114u, 0x4u, 0x5452432Eu, 0x41435824u, 0, 0x9118u, 0x4u,
  0x5452432Eu, 0x41435824u, 0x41u, 0x911Cu, 0x4u, 0x5452432Eu, 0x5A435824u, 0,
  0x9120u, 0x4u, 0x5452432Eu, 0x41495824u, 0, 0x9124u, 0x4u, 0x5452432Eu,
  0x41495824u, 0x41u, 0x9128u, 0x4u, 0x5452432Eu, 0x41495824u, 0x43u, 0x912Cu,
  0x4u, 0x5452432Eu, 0x5A495824u, 0, 0x9130u, 0x4u, 0x5452432Eu, 0x41505824u,
  0, 0x9134u, 0x4u, 0x5452432Eu, 0x5A505824u, 0, 0x9138u, 0x4u,
  0x5452432Eu, 0x41545824u, 0, 0x913Cu, 0x4u, 0x5452432Eu, 0x5A545824u, 0,
  0x9140u, 0x180u, 0x6164722Eu, 0x6174u, 0x92C0u, 0x40u, 0x6164722Eu, 0x43246174u,
  0x47747361u, 0x64726175u, 0x61746656u, 0x73656C62u, 0x41u, 0x9300u, 0x40u, 0x6164722Eu,
  0x43246174u, 0x47747361u, 0x64726175u, 0x61746656u, 0x73656C62u, 0x43u, 0x9340u, 0x48u,
  0x6164722Eu, 0x72246174u, 0, 0x9388u, 0xCu, 0x6164722Eu, 0x73246174u, 0x74616478u,
  0x61u, 0x9394u, 0x124u, 0x6164722Eu, 0x76246174u, 0x6D746C6Fu, 0x64u, 0x94B8u,
  0x320u, 0x6164722Eu, 0x7A246174u, 0x62647A7Au, 0x67u, 0x97D8u, 0x4u, 0x6374722Eu,
  0x41414924u, 0, 0x97DCu, 0x4u, 0x6374722Eu, 0x5A5A4924u, 0, 0x97E0u,
  0x4u, 0x6374722Eu, 0x41415424u, 0, 0x97E4u, 0x4u, 0x6374722Eu, 0x5A5A5424u,
  0, 0x97E8u, 0xAA4u, 0x6164782Eu, 0x78246174u, 0, 0xA28Cu, 0x8Cu,
  0x6164692Eu, 0x32246174u, 0, 0xA318u, 0x14u, 0x6164692Eu, 0x33246174u, 0,
  0xA32Cu, 0x108u, 0x6164692Eu, 0x34246174u, 0, 0xA434u, 0x556u, 0x6164692Eu,
  0x36246174u, 0, 0xB000u, 0x1208u, 0x7461642Eu, 0x61u, 0xC208u, 0xCu,
  0x7461642Eu, 0x722461u, 0xC214u, 0x1Cu, 0x7461642Eu, 0x73722461u, 0, 0xC230u,
  0x388u, 0x7373622Eu, 0, 0xD000u, 0x60u, 0x7273722Eu, 0x31302463u, 0,
  0xD060u, 0x180u, 0x7273722Eu, 0x32302463u, 0, 0x20u, 0x567C2957u, 0x38D1BA5u,
  0xF98930F3u, 0x9BC8B3E3u, 0xCECB3B8Eu, 0xD0803A3Cu, 0xB1715E06u, 0x4FC6CEEFu, 0, 0,
  0, 0, 0xFFFFFFFFu, 0x401445u, 0x401456u, 0, 0xFFFFFFFFu, 0,
  0x401168u, 0, 0xFFFFFFFFu, 0, 0x4010E2u, 0, 0xFFFFFFFFu, 0,
  0x40150Eu, 0, 0, 0x4014DFu, 0xFFFFFFFFu, 0, 0x4012F4u, 0,
  0x401299u, 0x4012BFu, 0xFFFFFFFFu, 0, 0x40121Au, 0, 0, 0x4011FEu,
  0xFFFFFFFFu, 0, 0x40161Eu, 0xFFFFFFFFu, 0x401683u, 0x401687u, 0xFFFFFFFFu, 0x401701u,
  0x401705u, 0xFFFFFFFFu, 0x40177Fu, 0x401783u, 0xFFFFFFFFu, 0x4017FAu, 0x4017FEu, 0xFFFFFFFFu,
  0x4018ADu, 0x4018B1u, 0x5u, 0, 0x401893u, 0xFFFFFFFFu, 0x40196Cu, 0x401970u,
  0x7u, 0, 0x40194Fu, 0xFFFFFFFFu, 0x4019EBu, 0x401A18u, 0xFFFFFFFFu, 0x401A92u,
  0x401ABFu, 0xFFFFFFFFu, 0x401B2Fu, 0x401B5Cu, 0xFFFFFFFFu, 0x401BCFu, 0x401BFCu, 0xFFFFFFFFu,
  0x401C6Bu, 0x401C98u, 0xFFFFFFFFu, 0x401CC0u, 0x401CEAu, 0xFFFFFFFFu, 0x401D8Bu, 0x401DB8u,
  0xFFFFFFFFu, 0x401DE0u, 0x401E0Au, 0xFFFFFFFFu, 0, 0x401F0Bu, 0x11u, 0x401EABu,
  0x401ED8u, 0xFFFFFFFFu, 0, 0x401FA4u, 0x13u, 0, 0x401F77u, 0xFFFFFFFFu,
  0, 0x402072u, 0x15u, 0, 0x402059u, 0x16u, 0x402020u, 0x402026u,
  0xFFFFFFFFu, 0, 0x402104u, 0x18u, 0, 0x4020DEu, 0xFFFFFFFFu, 0,
  0x402179u, 0xFFFFFFFFu, 0, 0x4021E9u, 0xFFFFFFFFu, 0, 0x4022ECu, 0xFFFFFFFFu,
  0, 0x402396u, 0xFFFFFFFFu, 0x402476u, 0x40247Cu, 0x1Eu, 0, 0x402453u,
  0xFFFFFFFFu, 0x402598u, 0x40259Eu, 0x20u, 0, 0x402584u, 0x21u, 0,
  0x40255Cu, 0x22u, 0, 0x402543u, 0xFFFFFFFFu, 0x40268Bu, 0x402691u, 0x24u,
  0, 0x402677u, 0x25u, 0, 0x40265Eu, 0xFFFFFFFFu, 0x4027AEu, 0x4027B4u,
  0x27u, 0, 0x40279Au, 0x28u, 0, 0x402772u, 0x29u, 0,
  0x402759u, 0xFFFFFFFFu, 0x402869u, 0x40286Fu, 0x2Bu, 0x40283Bu, 0x40284Cu, 0xFFFFFFFFu,
  0x4028EDu, 0x40291Au, 0xFFFFFFFFu, 0x4029C8u, 0x4029CEu, 0xFFFFFFFFu, 0, 0x402A79u,
  0xFFFFFFFFu, 0x402B47u, 0x402B4Du, 0x30u, 0x402B1Bu, 0x402B21u, 0xFFFFFFFFu, 0,
  0x402C25u, 0x32u, 0, 0x402C03u, 0xFFFFFFFFu, 0, 0x402CB7u, 0xFFFFFFFFu,
  0, 0x402D89u, 0x35u, 0, 0x402D53u, 0xFFFFFFFFu, 0, 0x402E45u,
  0x37u, 0, 0x402E23u, 0xFFFFFFFFu, 0x402EE0u, 0x402EE6u, 0xFFFFFFFFu, 0,
  0x402F91u, 0xFFFFFFFFu, 0x40305Fu, 0x403065u, 0x3Bu, 0x403033u, 0x403039u, 0xFFFFFFFFu,
  0, 0x40313Du, 0x3Du, 0, 0x40311Bu, 0xFFFFFFFFu, 0, 0x4031CFu,
  0xFFFFFFFFu, 0, 0x4032A1u, 0x40u, 0, 0x40326Bu, 0xFFFFFFFFu, 0,
  0x40335Du, 0x42u, 0, 0x40333Bu, 0xFFFFFFFFu, 0x403406u, 0x40340Cu, 0xFFFFFFFFu,
  0, 0x4034C3u, 0xFFFFFFFFu, 0x40359Fu, 0x4035A5u, 0x46u, 0x403573u, 0x403579u,
  0xFFFFFFFFu, 0, 0x403689u, 0x48u, 0, 0x403667u, 0xFFFFFFFFu, 0,
  0x403724u, 0xFFFFFFFFu, 0, 0x403805u, 0x4Bu, 0, 0x4037CFu, 0xFFFFFFFFu,
  0, 0x4038CAu, 0x4Du, 0, 0x4038A8u, 0xFFFFFFFFu, 0, 0x40396Eu,
  0xFFFFFFFFu, 0, 0x403A25u, 0xFFFFFFFFu, 0, 0x403AC7u, 0xFFFFFFFFu, 0,
  0x403BCBu, 0x52u, 0, 0x403B78u, 0xFFFFFFFFu, 0, 0x403CBEu, 0x54u,
  0, 0x403C7Cu, 0xFFFFFFFFu, 0x403D38u, 0x403D3Cu, 0xFFFFFFFFu, 0, 0x403D73u,
  0xFFFFFFFFu, 0, 0x403DFBu, 0xFFFFFFFFu, 0, 0x403E38u, 0xFFFFFFFFu, 0x403ECDu,
  0x403ED1u, 0xFFFFFFFFu, 0x403F01u, 0x403F08u, 0xFFFFFFFFu, 0x403FB5u, 0x403FBBu, 0x5Cu,
  0x403F80u, 0x403F86u, 0xFFFFFFFFu, 0x4040C5u, 0x4040CBu, 0x5Eu, 0x4040A2u, 0x4040A8u,
  0xFFFFFFFFu, 0x40417Cu, 0x404182u, 0x60u, 0, 0x404156u, 0xFFFFFFFFu, 0x40422Fu,
  0x404235u, 0x62u, 0, 0x404209u, 0xFFFFFFFFu, 0x4042D6u, 0x4042DCu, 0x64u,
  0, 0x4042AAu, 0xFFFFFFFFu, 0x404395u, 0x40439Bu, 0x66u, 0, 0x404369u,
  0xFFFFFFFFu, 0x404460u, 0x404466u, 0x68u, 0, 0x40440Fu, 0x68u, 0,
  0x40442Du, 0xFFFFFFFFu, 0x404531u, 0x404537u, 0x6Bu, 0, 0x4044DDu, 0x6Bu,
  0, 0x4044FBu, 0xFFFFFFFFu, 0x4047E5u, 0x40480Eu, 0, 0, 0x4047ADu,
  0xFFFFFFFFu, 0x4046F1u, 0x40471Bu, 0, 0, 0x4046BDu, 0xFFFFFFFFu, 0x404D10u,
  0x404D39u, 0, 0, 0x404CCBu, 0x1u, 0, 0x404C8Bu, 0,
  0xFFFFFFFFu, 0x404BCBu, 0x404BF5u, 0, 0, 0x404B8Bu, 0x1u, 0,
  0x404B4Bu, 0, 0xFFFFFFFFu, 0x404A8Bu, 0x404AB4u, 0, 0, 0x404A51u,
  0x1u, 0, 0x4049FBu, 0, 0xFFFFFFFFu, 0x404935u, 0x40495Fu, 0,
  0, 0x404901u, 0x1u, 0, 0x4048ABu, 0, 0xFFFFFFFFu, 0x40539Du,
  0x4053C6u, 0, 0, 0x40535Du, 0x1u, 0x405308u, 0x405331u, 0x2u,
  0, 0x4052C2u, 0xFFFFFFFFu, 0x4051F9u, 0x405222u, 0, 0, 0x4051B9u,
  0x1u, 0x405163u, 0x40518Du, 0x2u, 0, 0x405122u, 0xFFFFFFFFu, 0x40505Du,
  0x405086u, 0, 0, 0x405018u, 0x1u, 0x404FC3u, 0x404FECu, 0x2u,
  0, 0x404F82u, 0xFFFFFFFFu, 0x404EB8u, 0x404EE2u, 0, 0, 0x404E78u,
  0x1u, 0x404E23u, 0x404E4Cu, 0x2u, 0, 0x404DE2u, 0xFFFFFFFFu, 0x405451u,
  0x405457u, 0xFFFFFFFFu, 0x4054C8u, 0x4054CEu, 0xFFFFFFFFu, 0x40553Fu, 0x405545u, 0xFFFFFFFFu,
  0x4055B6u, 0x4055BCu, 0xFFFFFFFFu, 0x40562Du, 0x405633u, 0xFFFFFFFFu, 0x4056A4u, 0x4056AAu,
  0xFFFFFFFFu, 0x40571Bu, 0x405721u, 0xFFFFFFFFu, 0x405792u, 0x405798u, 0xFFFFFFFFu, 0x405809u,
  0x40580Fu, 0xFFFFFFFFu, 0x405880u, 0x405886u, 0xFFFFFFFFu, 0x406631u, 0x406644u, 0,
  0xFFFFFFFFu, 0, 0x405AF1u, 0, 0x405ACAu, 0x405AD0u, 0xFFFFFFFFu, 0,
  0x405A59u, 0, 0, 0x405A3Eu, 0xFFFFFFFFu, 0, 0x405CC0u, 0,
  0x405C68u, 0x405C6Eu, 0, 0, 0x405C96u, 0, 0xFFFFFFFFu, 0,
  0x405BE5u, 0, 0x405BBEu, 0x405BC4u, 0x1u, 0, 0x405BA8u, 0,
  0xFFFFFFFFu, 0x405976u, 0x405993u, 0, 0, 0x40595Fu, 0x1u, 0,
  0x405936u, 0, 0xFFFFFFFFu, 0x40657Fu, 0x4065A8u, 0, 0, 0x406555u,
  0x1u, 0, 0x406516u, 0x2u, 0, 0x4064EDu, 0xFFFFFFFFu, 0,
  0x405EA1u, 0, 0x405E69u, 0x405E6Fu, 0x1u, 0, 0x405E3Bu, 0x2u,
  0x405E02u, 0x405E08u, 0x3u, 0, 0x405DD4u, 0x4u, 0x405D9Au, 0x405DA0u,
  0xFFFFFFFFu, 0, 0x406269u, 0, 0x4061BAu, 0x4061E3u, 0x1u, 0x40616Eu,
  0x406197u, 0x2u, 0, 0x406144u, 0x3u, 0, 0x4060EEu, 0x4u,
  0, 0x4060C5u, 0, 0, 0x406226u, 0, 0xFFFFFFFFu, 0,
  0x40600Du, 0, 0x405FE6u, 0x405FECu, 0x1u, 0, 0x405FCFu, 0x2u,
  0x405FA8u, 0x405FAEu, 0x3u, 0, 0x405F91u, 0x4u, 0x405F3Du, 0x405F43u,
  0x4u, 0, 0x405F6Eu, 0, 0xFFFFFFFFu, 0, 0x40643Cu, 0,
  0x406415u, 0x40641Bu, 0x1u, 0x4063FCu, 0x406402u, 0x2u, 0x4063E3u, 0x4063E9u,
  0x3u, 0x4063B7u, 0x4063C7u, 0x4u, 0x40638Bu, 0x40639Bu, 0x5u, 0x406358u,
  0x40636Bu, 0x6u, 0x40631Bu, 0x406345u, 0xFFFFFFFFu, 0x408060u, 0, 0x408068u,
  0xFFFFFFFFu, 0x406A09u, 0x406A0Fu, 0, 0, 0x406972u, 0x19930522u, 0x2u,
  (uintptr_t)&g_409000_bytes.b[4560], 0, 0, 0, 0, 0, 0, 0,
  0, 0, (uintptr_t)&g_409000_bytes.b[4652], 0x1u, (uintptr_t)&g_409000_bytes.b[4660], 0x1u, (uintptr_t)&g_40B000_bytes.b[4616], 0,
  0xFFFFFFFFu, 0, 0x4u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFCCu, 0,
  0xFFFFFFFEu, 0x406D91u, 0x406DA5u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0,
  0xFFFFFFFEu, 0x407100u, 0x407113u, 0xA32Cu, 0, 0, 0xA446u, 0x9000u,
  0xA368u, 0, 0, 0xA564u, 0x903Cu, 0xA420u, 0, 0,
  0xA7B8u, 0x90F4u, 0xA3C4u, 0, 0, 0xA7D8u, 0x9098u, 0xA3B4u,
  0, 0, 0xA7FAu, 0x9088u, 0xA3ACu, 0, 0, 0xA81Au,
  0x9080u, 0xA3A0u, 0, 0, 0xA83Cu, 0x9074u, 0, 0,
  0, 0, 0, 0xA434u, 0xA962u, 0xA94Eu, 0xA932u, 0xA920u,
  0xA902u, 0xA8E6u, 0xA8D2u, 0xA8BCu, 0xA8A2u, 0xA88Cu, 0xA876u, 0xA85Cu,
  0xA976u, 0, 0xA4C0u, 0xA54Au, 0xA454u, 0xA4D6u, 0xA4ECu, 0xA50Cu,
  0xA522u, 0xA49Eu, 0xA488u, 0xA476u, 0xA4AAu, 0xA540u, 0xA462u, 0,
  0xA7B0u, 0xA6FEu, 0, 0xA6E8u, 0, 0xA5B8u, 0xA5E0u, 0xA5B2u,
  0, 0xA6B0u, 0xA5F4u, 0xA71Eu, 0xA730u, 0xA6A6u, 0xA768u, 0xA780u,
  0xA78Eu, 0xA7A4u, 0xA630u, 0xA68Au, 0xA5D0u, 0xA60Eu, 0xA652u, 0xA674u,
  0xA5BEu, 0xA66Cu, 0xA74Cu, 0xA5A2u, 0xA65Eu, 0xA6BAu, 0xA698u, 0,
  0xA67Cu, 0xA588u, 0xA576u, 0xA70Eu, 0, 0x61520494u, 0x45657369u, 0x70656378u,
  0x6E6F6974u, 0x454B0000u, 0x4C454E52u, 0x642E3233u, 0x6C6Cu, 0x6C5F003Cu, 0x6A676E6Fu, 0x7865706Du,
  0x340000u, 0x6378655Fu, 0x5F747065u, 0x646E6168u, 0x3372656Cu, 0x3A0000u, 0x636F6C5Fu, 0x755F6C61u,
  0x6E69776Eu, 0x3264u, 0x735F003Eu, 0x6C5F6865u, 0x6A676E6Fu, 0x755F706Du, 0x6E69776Eu, 0x420064u,
  0x7465735Fu, 0x33706D6Au, 0x10000u, 0x7878435Fu, 0x6F726854u, 0x63784577u, 0x69747065u, 0x6E6Fu,
  0x5F5F0010u, 0x46787843u, 0x656D6172u, 0x646E6148u, 0x3372656Cu, 0x110000u, 0x78435F5Fu, 0x6E6F4C78u,
  0x706D6A67u, 0x69776E55u, 0x646Eu, 0x5F5F0025u, 0x5F647473u, 0x65707974u, 0x666E695Fu, 0x65645F6Fu,
  0x6F727473u, 0x696C5F79u, 0x7473u, 0x5F5F001Cu, 0x72727563u, 0x5F746E65u, 0x65637865u, 0x6F697470u,
  0x1D006Eu, 0x75635F5Fu, 0x6E657272u, 0x78655F74u, 0x74706563u, 0x5F6E6F69u, 0x746E6F63u, 0x747865u,
  0x656D0048u, 0x7465736Du, 0x350000u, 0x6378655Fu, 0x5F747065u, 0x646E6168u, 0x3472656Cu, 0x6D6F635Fu,
  0x6E6F6Du, 0x55524356u, 0x4D49544Eu, 0x30343145u, 0x6C6C642Eu, 0, 0x63615F5Fu, 0x695F7472u,
  0x665F626Fu, 0x636E75u, 0x5F5F0003u, 0x69647473u, 0x6F635F6Fu, 0x6E6F6D6Du, 0x7066765Fu, 0x746E6972u,
  0x1D0066u, 0x6E6F635Fu, 0x6C6F7274u, 0x735F7066u, 0xD50000u, 0x707865u, 0x6F6C00FAu, 0x420067u,
  0x6865735Fu, 0x6C69665Fu, 0x5F726574u, 0x657865u, 0x735F0044u, 0x615F7465u, 0x745F7070u, 0x657079u,
  0x5F5F002Eu, 0x75746573u, 0x6D726573u, 0x65687461u, 0x7272u, 0x635F0019u, 0x69666E6Fu, 0x65727567u,
  0x72616E5Fu, 0x5F776F72u, 0x76677261u, 0x350000u, 0x696E695Fu, 0x6C616974u, 0x5F657A69u, 0x7272616Eu,
  0x655F776Fu, 0x7269766Eu, 0x656D6E6Fu, 0x746Eu, 0x675F002Au, 0x695F7465u, 0x6974696Eu, 0x6E5F6C61u,
  0x6F727261u, 0x6E655F77u, 0x6F726976u, 0x6E656D6Eu, 0x380074u, 0x696E695Fu, 0x72657474u, 0x39006Du,
  0x696E695Fu, 0x72657474u, 0x655F6Du, 0x78650058u, 0x7469u, 0x655F0025u, 0x746978u, 0x735F0054u,
  0x665F7465u, 0x65646F6Du, 0x50000u, 0x5F705F5Fu, 0x72615F5Fu, 0x6367u, 0x5F5F0006u, 0x5F5F5F70u,
  0x76677261u, 0x170000u, 0x7865635Fu, 0x7469u, 0x635F0016u, 0x6978655Fu, 0x3F0074u, 0x6765725Fu,
  0x65747369u, 0x68745F72u, 0x64616572u, 0x636F6C5Fu, 0x655F6C61u, 0x615F6578u, 0x69786574u, 0x61635F74u,
  0x61626C6Cu, 0x6B63u, 0x635F0008u, 0x69666E6Fu, 0x72687467u, 0x6C646165u, 0x6C61636Fu, 0x160065u,
  0x7465735Fu, 0x77656E5Fu, 0x646F6D5Fu, 0x10065u, 0x5F705F5Fu, 0x6D6F635Fu, 0x65646F6Du, 0x410000u,
  0x6865735Fu, 0x6C69665Fu, 0x5F726574u, 0x6C6C64u, 0x695F0036u, 0x6974696Eu, 0x7A696C61u, 0x6E6F5F65u,
  0x74697865u, 0x6261745Fu, 0x656Cu, 0x725F003Eu, 0x73696765u, 0x5F726574u, 0x78656E6Fu, 0x665F7469u,
  0x74636E75u, 0x6E6F69u, 0x655F0024u, 0x75636578u, 0x6F5F6574u, 0x6978656Eu, 0x61745F74u, 0x656C62u,
  0x635F001Fu, 0x615F7472u, 0x69786574u, 0x1E0074u, 0x7472635Fu, 0x5F74615Fu, 0x63697571u, 0x78655F6Bu,
  0x7469u, 0x6574006Au, 0x6E696D72u, 0x657461u, 0x72660018u, 0x6565u, 0x2D697061u, 0x772D736Du,
  0x632D6E69u, 0x732D7472u, 0x6F696474u, 0x2D316C2Du, 0x2E302D31u, 0x6C6C64u, 0x2D697061u, 0x772D736Du,
  0x632D6E69u, 0x722D7472u, 0x69746E75u, 0x6C2D656Du, 0x2D312D31u, 0x6C642E30u, 0x7061006Cu, 0x736D2D69u,
  0x6E69772Du, 0x7472632Du, 0x74616D2Du, 0x316C2D68u, 0x302D312Du, 0x6C6C642Eu, 0x70610000u, 0x736D2D69u,
  0x6E69772Du, 0x7472632Du, 0x636F6C2Du, 0x2D656C61u, 0x312D316Cu, 0x642E302Du, 0x6C6Cu, 0x2D697061u,
  0x772D736Du, 0x632D6E69u, 0x682D7472u, 0x2D706165u, 0x312D316Cu, 0x642E302Du, 0x6C6Cu, 0x7551047Eu,
  0x50797265u, 0x6F667265u, 0x6E616D72u, 0x6F436563u, 0x65746E75u, 0x23C0072u, 0x43746547u, 0x65727275u,
  0x7250746Eu, 0x7365636Fu, 0x644973u, 0x65470240u, 0x72754374u, 0x746E6572u, 0x65726854u, 0x64496461u,
  0x3130000u, 0x53746547u, 0x65747379u, 0x6D69546Du, 0x46734165u, 0x54656C69u, 0x656D69u, 0x6E490391u,
  0x61697469u, 0x657A696Cu, 0x73694C53u, 0x61654874u, 0x3AD0064u, 0x65447349u, 0x67677562u, 0x72507265u,
  0x6E657365u, 0x5EA0074u, 0x61686E55u, 0x656C646Eu, 0x63784564u, 0x69747065u, 0x69466E6Fu, 0x7265746Cu,
  0x5A80000u, 0x55746553u, 0x6E61686Eu, 0x64656C64u, 0x65637845u, 0x6F697470u, 0x6C69466Eu, 0x726574u,
  0x654702FAu, 0x61745374u, 0x70757472u, 0x6F666E49u, 0x3B50057u, 0x72507349u, 0x7365636Fu, 0x46726F73u,
  0x75746165u, 0x72506572u, 0x6E657365u, 0x29F0074u, 0x4D746547u, 0x6C75646Fu, 0x6E614865u, 0x57656C64u,
  0x23B0000u, 0x43746547u, 0x65727275u, 0x7250746Eu, 0x7365636Fu, 0x5C80073u, 0x6D726554u, 0x74616E69u,
  0x6F725065u, 0x73736563u, 0
} };
/* neverd.image: 0x40B000 .. 0x40C5B8 */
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
  0x9875u, 0xFFFFFFFFu, 0x1u, 0, 0xFFFFFFFFu, 0xFFFFFFFFu, 0x1u, 0,
  0xBB40E64Eu, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0x44BF19B1u, 0x1u, (uintptr_t)&g_409000_bytes.b[428], 0, 0x482Eu, (uintptr_t)&g_409000_bytes.b[428], 0, 0x56413F2Eu,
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
  0, 0, 0, 0, 0, 0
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
        v3 = sub_4045A0((uintptr_t)arg1, 0);
        v2 = v3 + *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = v2;
    }
    return v2;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x401090 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401090, 0x40110E)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409808, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4010A6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x4010E2
 * registration.state_store[0]: store=0x4010B3, end=0x4010BA, level=0, width=4
 * registration.state_store[1]: store=0x4010CD, end=0x4010D4, level=-1, width=4
 */
void sub_401090(int32_t arg0, void* arg1) {
    uint32_t var_m20;
    __try {
        var_m20 = 1;
        sub_401030(arg0);
        var_m20 = 0;
    } __finally {
        /* finally handler @ 0x4010E2 */
        if (var_m20 == 0) {
            *(uint32_t *)((uint32_t)((uintptr_t)arg1)) = 100;
        } else {
            *(uint32_t *)((uint32_t)((uintptr_t)arg1)) = 99;
        }
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x401110 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401110, 0x401194)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x4097F8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x401126, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x401168
 * registration.state_store[0]: store=0x401133, end=0x40113A, level=0, width=4
 * registration.state_store[1]: store=0x401153, end=0x40115A, level=-1, width=4
 */
void sub_401110(int32_t arg0, int32_t arg1, void* arg2) {
    uint32_t var_m20;
    __try {
        var_m20 = 1;
        sub_401050((void*)(uintptr_t)(arg0), (void*)(uintptr_t)(arg1), 0);
        var_m20 = 0;
    } __finally {
        /* finally handler @ 0x401168 */
        if (var_m20 == 0) {
            *(uint32_t *)((uint32_t)((uintptr_t)arg2)) = 100;
        } else {
            *(uint32_t *)((uint32_t)((uintptr_t)arg2)) = 99;
        }
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4011A0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4011A0, 0x401245)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409848, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4011B6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x40121A
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4011FE
 * registration.state_store[0]: store=0x4011C3, end=0x4011CA, level=0, width=4
 * registration.state_store[1]: store=0x4011CA, end=0x4011D1, level=1, width=4
 * registration.state_store[2]: store=0x4011F0, end=0x4011F7, level=0, width=4
 * registration.state_store[3]: store=0x40120C, end=0x401213, level=-1, width=4
 */
int32_t sub_4011A0(int32_t arg0, void* arg1) {
    uint32_t var_m34;
    uint32_t var_m30;
    uint32_t var_m2C;
    uint32_t t21_2;
    uint32_t t21_5;
    uint32_t t21_8;

    __try {
        __try {
            t21_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_2 + 1;
            var_m2C = 0;
            var_m30 = 0;
            var_m34 = 0;
            _imp__RaiseException(0xC0000095, var_m34, var_m30, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)var_m2C);
        } __finally {
            /* finally handler @ 0x4011FE */
            t21_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_5 + 1;
        }
    } __finally {
        /* finally handler @ 0x40121A */
        t21_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_8 + 1;
        _longjmpex((int32_t *)arg0, 1);
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x401250 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401250, 0x401313)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409830, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x401266, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x4012F4
 * registration.scope[1]: except, enclosing=0, filter=0x401299, handler=0x4012BF
 * registration.state_store[0]: store=0x401276, end=0x40127D, level=0, width=4
 * registration.state_store[1]: store=0x40127D, end=0x401284, level=1, width=4
 * registration.state_store[2]: store=0x401290, end=0x401297, level=0, width=4
 * registration.state_store[3]: store=0x4012DF, end=0x4012E6, level=0, width=4
 * registration.state_store[4]: store=0x4012E6, end=0x4012ED, level=-1, width=4
 */
void sub_401250(int32_t arg0, void* arg1) {
    uint32_t t21_10;
    uint32_t t21_14;

    __try {
        __try {
            sub_401030(arg0);
        } __except ((GetExceptionCode() == arg0) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
            t21_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_10 + 1;
            goto L_4012DD;
        }
    } __finally {
        /* finally handler @ 0x4012F4 */
        t21_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_14 + 1;
    }
    goto L_401302;
L_4012DD:
    ;
L_401302:
    ;
    return;
}

/* neverd.entry: 0x401320 */
int32_t sub_401320(void* arg0, void* arg1) {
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

/* neverd.entry: 0x401370 */
int32_t sub_401370(void* arg0, void* arg1) {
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
/* neverd.entry: 0x4013F0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4013F0, 0x40148B)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x4097E8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x401406, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x401445, handler=0x401456
 * registration.state_store[0]: store=0x401416, end=0x40141D, level=0, width=4
 * registration.state_store[1]: store=0x40143C, end=0x401443, level=-1, width=4
 * registration.state_store[2]: store=0x401466, end=0x40146D, level=-1, width=4
 */
int32_t sub_4013F0(void* arg0) {
    uint32_t var_m34;
    uint32_t var_m30;
    uint32_t var_m2C;
    uint32_t t22_11;
    uint32_t t22_2;
    uint32_t t22_8;
    uint32_t v7;

    __try {
        t22_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t22_2 + 5;
        var_m2C = 0;
        var_m30 = 0;
        var_m34 = 0;
        _imp__RaiseException(0xC0000095, var_m34, var_m30, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)var_m2C);
    } __except (sub_401370(GetExceptionInformation(), (void*)(uintptr_t)(arg0))) {
        t22_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t22_8 + 7;
    }
    t22_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
    v7 = t22_11 + 9;
    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = v7;
    return v7;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x401490 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401490, 0x40152D)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409818, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4014A6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x40150E
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4014DF
 * registration.state_store[0]: store=0x4014B6, end=0x4014BD, level=0, width=4
 * registration.state_store[1]: store=0x4014BD, end=0x4014C4, level=1, width=4
 * registration.state_store[2]: store=0x4014D1, end=0x4014D8, level=0, width=4
 * registration.state_store[3]: store=0x401500, end=0x401507, level=-1, width=4
 */
void sub_401490(void* arg0) {
    uint32_t t17_11;
    uint32_t t17_2;
    uint32_t t17_5;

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
            /* finally handler @ 0x4014DF */
            t17_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_5 + 1;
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
        /* finally handler @ 0x40150E */
        #if defined(__clang__) && defined(_MSC_VER)
        if (!__neverd_seh_cleaned) {
            __neverd_seh_cleaned = 1;
        #endif
        t17_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_11 + 1;
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    }
    #if defined(__clang__) && defined(_MSC_VER)
    }
    #endif
    return;
}

/* neverd.entry: 0x401530 */
int32_t sub_401530(int32_t arg0) {
    return arg0;
}

/* neverd.entry: 0x401540 */
double sub_401540(int32_t arg0, int32_t arg1) {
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
/* neverd.entry: 0x401580 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x401580, 0x40459A)
 * highir.structured_regions=110, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409860, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x401596, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x40161E
 * registration.scope[1]: except, enclosing=-1, filter=0x401683, handler=0x401687
 * registration.scope[2]: except, enclosing=-1, filter=0x401701, handler=0x401705
 * registration.scope[3]: except, enclosing=-1, filter=0x40177F, handler=0x401783
 * registration.scope[4]: except, enclosing=-1, filter=0x4017FA, handler=0x4017FE
 * registration.scope[5]: except, enclosing=-1, filter=0x4018AD, handler=0x4018B1
 * registration.scope[6]: finally, enclosing=5, filter=0x0, handler=0x401893
 * registration.scope[7]: except, enclosing=-1, filter=0x40196C, handler=0x401970
 * registration.scope[8]: finally, enclosing=7, filter=0x0, handler=0x40194F
 * registration.scope[9]: except, enclosing=-1, filter=0x4019EB, handler=0x401A18
 * registration.scope[10]: except, enclosing=-1, filter=0x401A92, handler=0x401ABF
 * registration.scope[11]: except, enclosing=-1, filter=0x401B2F, handler=0x401B5C
 * registration.scope[12]: except, enclosing=-1, filter=0x401BCF, handler=0x401BFC
 * registration.scope[13]: except, enclosing=-1, filter=0x401C6B, handler=0x401C98
 * registration.scope[14]: except, enclosing=-1, filter=0x401CC0, handler=0x401CEA
 * registration.scope[15]: except, enclosing=-1, filter=0x401D8B, handler=0x401DB8
 * registration.scope[16]: except, enclosing=-1, filter=0x401DE0, handler=0x401E0A
 * registration.scope[17]: finally, enclosing=-1, filter=0x0, handler=0x401F0B
 * registration.scope[18]: except, enclosing=17, filter=0x401EAB, handler=0x401ED8
 * registration.scope[19]: finally, enclosing=-1, filter=0x0, handler=0x401FA4
 * registration.scope[20]: finally, enclosing=19, filter=0x0, handler=0x401F77
 * registration.scope[21]: finally, enclosing=-1, filter=0x0, handler=0x402072
 * registration.scope[22]: finally, enclosing=21, filter=0x0, handler=0x402059
 * registration.scope[23]: except, enclosing=22, filter=0x402020, handler=0x402026
 * registration.scope[24]: finally, enclosing=-1, filter=0x0, handler=0x402104
 * registration.scope[25]: finally, enclosing=24, filter=0x0, handler=0x4020DE
 * registration.scope[26]: finally, enclosing=-1, filter=0x0, handler=0x402179
 * registration.scope[27]: finally, enclosing=-1, filter=0x0, handler=0x4021E9
 * registration.scope[28]: finally, enclosing=-1, filter=0x0, handler=0x4022EC
 * registration.scope[29]: finally, enclosing=-1, filter=0x0, handler=0x402396
 * registration.scope[30]: except, enclosing=-1, filter=0x402476, handler=0x40247C
 * registration.scope[31]: finally, enclosing=30, filter=0x0, handler=0x402453
 * registration.scope[32]: except, enclosing=-1, filter=0x402598, handler=0x40259E
 * registration.scope[33]: finally, enclosing=32, filter=0x0, handler=0x402584
 * registration.scope[34]: finally, enclosing=33, filter=0x0, handler=0x40255C
 * registration.scope[35]: finally, enclosing=34, filter=0x0, handler=0x402543
 * registration.scope[36]: except, enclosing=-1, filter=0x40268B, handler=0x402691
 * registration.scope[37]: finally, enclosing=36, filter=0x0, handler=0x402677
 * registration.scope[38]: finally, enclosing=37, filter=0x0, handler=0x40265E
 * registration.scope[39]: except, enclosing=-1, filter=0x4027AE, handler=0x4027B4
 * registration.scope[40]: finally, enclosing=39, filter=0x0, handler=0x40279A
 * registration.scope[41]: finally, enclosing=40, filter=0x0, handler=0x402772
 * registration.scope[42]: finally, enclosing=41, filter=0x0, handler=0x402759
 * registration.scope[43]: except, enclosing=-1, filter=0x402869, handler=0x40286F
 * registration.scope[44]: except, enclosing=43, filter=0x40283B, handler=0x40284C
 * registration.scope[45]: except, enclosing=-1, filter=0x4028ED, handler=0x40291A
 * registration.scope[46]: except, enclosing=-1, filter=0x4029C8, handler=0x4029CE
 * registration.scope[47]: finally, enclosing=-1, filter=0x0, handler=0x402A79
 * registration.scope[48]: except, enclosing=-1, filter=0x402B47, handler=0x402B4D
 * registration.scope[49]: except, enclosing=48, filter=0x402B1B, handler=0x402B21
 * registration.scope[50]: finally, enclosing=-1, filter=0x0, handler=0x402C25
 * registration.scope[51]: finally, enclosing=50, filter=0x0, handler=0x402C03
 * registration.scope[52]: finally, enclosing=-1, filter=0x0, handler=0x402CB7
 * registration.scope[53]: finally, enclosing=-1, filter=0x0, handler=0x402D89
 * registration.scope[54]: finally, enclosing=53, filter=0x0, handler=0x402D53
 * registration.scope[55]: finally, enclosing=-1, filter=0x0, handler=0x402E45
 * registration.scope[56]: finally, enclosing=55, filter=0x0, handler=0x402E23
 * registration.scope[57]: except, enclosing=-1, filter=0x402EE0, handler=0x402EE6
 * registration.scope[58]: finally, enclosing=-1, filter=0x0, handler=0x402F91
 * registration.scope[59]: except, enclosing=-1, filter=0x40305F, handler=0x403065
 * registration.scope[60]: except, enclosing=59, filter=0x403033, handler=0x403039
 * registration.scope[61]: finally, enclosing=-1, filter=0x0, handler=0x40313D
 * registration.scope[62]: finally, enclosing=61, filter=0x0, handler=0x40311B
 * registration.scope[63]: finally, enclosing=-1, filter=0x0, handler=0x4031CF
 * registration.scope[64]: finally, enclosing=-1, filter=0x0, handler=0x4032A1
 * registration.scope[65]: finally, enclosing=64, filter=0x0, handler=0x40326B
 * registration.scope[66]: finally, enclosing=-1, filter=0x0, handler=0x40335D
 * registration.scope[67]: finally, enclosing=66, filter=0x0, handler=0x40333B
 * registration.scope[68]: except, enclosing=-1, filter=0x403406, handler=0x40340C
 * registration.scope[69]: finally, enclosing=-1, filter=0x0, handler=0x4034C3
 * registration.scope[70]: except, enclosing=-1, filter=0x40359F, handler=0x4035A5
 * registration.scope[71]: except, enclosing=70, filter=0x403573, handler=0x403579
 * registration.scope[72]: finally, enclosing=-1, filter=0x0, handler=0x403689
 * registration.scope[73]: finally, enclosing=72, filter=0x0, handler=0x403667
 * registration.scope[74]: finally, enclosing=-1, filter=0x0, handler=0x403724
 * registration.scope[75]: finally, enclosing=-1, filter=0x0, handler=0x403805
 * registration.scope[76]: finally, enclosing=75, filter=0x0, handler=0x4037CF
 * registration.scope[77]: finally, enclosing=-1, filter=0x0, handler=0x4038CA
 * registration.scope[78]: finally, enclosing=77, filter=0x0, handler=0x4038A8
 * registration.scope[79]: finally, enclosing=-1, filter=0x0, handler=0x40396E
 * registration.scope[80]: finally, enclosing=-1, filter=0x0, handler=0x403A25
 * registration.scope[81]: finally, enclosing=-1, filter=0x0, handler=0x403AC7
 * registration.scope[82]: finally, enclosing=-1, filter=0x0, handler=0x403BCB
 * registration.scope[83]: finally, enclosing=82, filter=0x0, handler=0x403B78
 * registration.scope[84]: finally, enclosing=-1, filter=0x0, handler=0x403CBE
 * registration.scope[85]: finally, enclosing=84, filter=0x0, handler=0x403C7C
 * registration.scope[86]: except, enclosing=-1, filter=0x403D38, handler=0x403D3C
 * registration.scope[87]: finally, enclosing=-1, filter=0x0, handler=0x403D73
 * registration.scope[88]: finally, enclosing=-1, filter=0x0, handler=0x403DFB
 * registration.scope[89]: finally, enclosing=-1, filter=0x0, handler=0x403E38
 * registration.scope[90]: except, enclosing=-1, filter=0x403ECD, handler=0x403ED1
 * registration.scope[91]: except, enclosing=-1, filter=0x403F01, handler=0x403F08
 * registration.scope[92]: except, enclosing=-1, filter=0x403FB5, handler=0x403FBB
 * registration.scope[93]: except, enclosing=92, filter=0x403F80, handler=0x403F86
 * registration.scope[94]: except, enclosing=-1, filter=0x4040C5, handler=0x4040CB
 * registration.scope[95]: except, enclosing=94, filter=0x4040A2, handler=0x4040A8
 * registration.scope[96]: except, enclosing=-1, filter=0x40417C, handler=0x404182
 * registration.scope[97]: finally, enclosing=96, filter=0x0, handler=0x404156
 * registration.scope[98]: except, enclosing=-1, filter=0x40422F, handler=0x404235
 * registration.scope[99]: finally, enclosing=98, filter=0x0, handler=0x404209
 * registration.scope[100]: except, enclosing=-1, filter=0x4042D6, handler=0x4042DC
 * registration.scope[101]: finally, enclosing=100, filter=0x0, handler=0x4042AA
 * registration.scope[102]: except, enclosing=-1, filter=0x404395, handler=0x40439B
 * registration.scope[103]: finally, enclosing=102, filter=0x0, handler=0x404369
 * registration.scope[104]: except, enclosing=-1, filter=0x404460, handler=0x404466
 * registration.scope[105]: finally, enclosing=104, filter=0x0, handler=0x40440F
 * registration.scope[106]: finally, enclosing=104, filter=0x0, handler=0x40442D
 * registration.scope[107]: except, enclosing=-1, filter=0x404531, handler=0x404537
 * registration.scope[108]: finally, enclosing=107, filter=0x0, handler=0x4044DD
 * registration.scope[109]: finally, enclosing=107, filter=0x0, handler=0x4044FB
 * registration.state_store[0]: store=0x4015F1, end=0x4015F8, level=0, width=4
 * registration.state_store[1]: store=0x401609, end=0x401610, level=-1, width=4
 * registration.state_store[2]: store=0x401669, end=0x401670, level=1, width=4
 * registration.state_store[3]: store=0x40167A, end=0x401681, level=-1, width=4
 * registration.state_store[4]: store=0x401693, end=0x40169A, level=-1, width=4
 * registration.state_store[5]: store=0x4016D5, end=0x4016DC, level=2, width=4
 * registration.state_store[6]: store=0x4016F8, end=0x4016FF, level=-1, width=4
 * registration.state_store[7]: store=0x401711, end=0x401718, level=-1, width=4
 * registration.state_store[8]: store=0x401753, end=0x40175A, level=3, width=4
 * registration.state_store[9]: store=0x401776, end=0x40177D, level=-1, width=4
 * registration.state_store[10]: store=0x40178F, end=0x401796, level=-1, width=4
 * registration.state_store[11]: store=0x4017D1, end=0x4017D8, level=4, width=4
 * registration.state_store[12]: store=0x4017F1, end=0x4017F8, level=-1, width=4
 * registration.state_store[13]: store=0x40180A, end=0x401811, level=-1, width=4
 * registration.state_store[14]: store=0x40184C, end=0x401853, level=5, width=4
 * registration.state_store[15]: store=0x401854, end=0x40185B, level=6, width=4
 * registration.state_store[16]: store=0x40187E, end=0x401885, level=5, width=4
 * registration.state_store[17]: store=0x4018A4, end=0x4018AB, level=-1, width=4
 * registration.state_store[18]: store=0x4018C3, end=0x4018CA, level=-1, width=4
 * registration.state_store[19]: store=0x401905, end=0x40190C, level=7, width=4
 * registration.state_store[20]: store=0x40190D, end=0x401914, level=8, width=4
 * registration.state_store[21]: store=0x401937, end=0x40193E, level=7, width=4
 * registration.state_store[22]: store=0x401963, end=0x40196A, level=-1, width=4
 * registration.state_store[23]: store=0x401982, end=0x401989, level=-1, width=4
 * registration.state_store[24]: store=0x4019C4, end=0x4019CB, level=9, width=4
 * registration.state_store[25]: store=0x4019E2, end=0x4019E9, level=-1, width=4
 * registration.state_store[26]: store=0x401A24, end=0x401A2B, level=-1, width=4
 * registration.state_store[27]: store=0x401A66, end=0x401A6D, level=10, width=4
 * registration.state_store[28]: store=0x401A89, end=0x401A90, level=-1, width=4
 * registration.state_store[29]: store=0x401ACB, end=0x401AD2, level=-1, width=4
 * registration.state_store[30]: store=0x401B0D, end=0x401B14, level=11, width=4
 * registration.state_store[31]: store=0x401B26, end=0x401B2D, level=-1, width=4
 * registration.state_store[32]: store=0x401B68, end=0x401B6F, level=-1, width=4
 * registration.state_store[33]: store=0x401BAA, end=0x401BB1, level=12, width=4
 * registration.state_store[34]: store=0x401BC6, end=0x401BCD, level=-1, width=4
 * registration.state_store[35]: store=0x401C08, end=0x401C0F, level=-1, width=4
 * registration.state_store[36]: store=0x401C4A, end=0x401C51, level=13, width=4
 * registration.state_store[37]: store=0x401C5F, end=0x401C66, level=-1, width=4
 * registration.state_store[38]: store=0x401CA5, end=0x401CAC, level=14, width=4
 * registration.state_store[39]: store=0x401CB7, end=0x401CBE, level=-1, width=4
 * registration.state_store[40]: store=0x401D1C, end=0x401D23, level=-1, width=4
 * registration.state_store[41]: store=0x401D23, end=0x401D2A, level=-1, width=4
 * registration.state_store[42]: store=0x401D65, end=0x401D6C, level=15, width=4
 * registration.state_store[43]: store=0x401D7F, end=0x401D86, level=-1, width=4
 * registration.state_store[44]: store=0x401DC5, end=0x401DCC, level=16, width=4
 * registration.state_store[45]: store=0x401DD7, end=0x401DDE, level=-1, width=4
 * registration.state_store[46]: store=0x401E3C, end=0x401E43, level=-1, width=4
 * registration.state_store[47]: store=0x401E43, end=0x401E4A, level=-1, width=4
 * registration.state_store[48]: store=0x401E85, end=0x401E8C, level=17, width=4
 * registration.state_store[49]: store=0x401E8D, end=0x401E94, level=18, width=4
 * registration.state_store[50]: store=0x401EA2, end=0x401EA9, level=17, width=4
 * registration.state_store[51]: store=0x401EF5, end=0x401EFC, level=17, width=4
 * registration.state_store[52]: store=0x401EFD, end=0x401F04, level=-1, width=4
 * registration.state_store[53]: store=0x401F50, end=0x401F57, level=19, width=4
 * registration.state_store[54]: store=0x401F58, end=0x401F5F, level=20, width=4
 * registration.state_store[55]: store=0x401F69, end=0x401F70, level=19, width=4
 * registration.state_store[56]: store=0x401F96, end=0x401F9D, level=-1, width=4
 * registration.state_store[57]: store=0x401FE9, end=0x401FF0, level=21, width=4
 * registration.state_store[58]: store=0x401FF1, end=0x401FF8, level=22, width=4
 * registration.state_store[59]: store=0x401FF9, end=0x402000, level=23, width=4
 * registration.state_store[60]: store=0x402017, end=0x40201E, level=22, width=4
 * registration.state_store[61]: store=0x402043, end=0x40204A, level=22, width=4
 * registration.state_store[62]: store=0x40204B, end=0x402052, level=21, width=4
 * registration.state_store[63]: store=0x402064, end=0x40206B, level=-1, width=4
 * registration.state_store[64]: store=0x4020B7, end=0x4020BE, level=24, width=4
 * registration.state_store[65]: store=0x4020BF, end=0x4020C6, level=25, width=4
 * registration.state_store[66]: store=0x4020D0, end=0x4020D7, level=24, width=4
 * registration.state_store[67]: store=0x4020EB, end=0x4020F2, level=24, width=4
 * registration.state_store[68]: store=0x4020F6, end=0x4020FD, level=-1, width=4
 * registration.state_store[69]: store=0x402149, end=0x402150, level=26, width=4
 * registration.state_store[70]: store=0x40216B, end=0x402172, level=-1, width=4
 * registration.state_store[71]: store=0x4021BE, end=0x4021C5, level=27, width=4
 * registration.state_store[72]: store=0x4021DB, end=0x4021E2, level=-1, width=4
 * registration.state_store[73]: store=0x4022CD, end=0x4022D4, level=28, width=4
 * registration.state_store[74]: store=0x4022DE, end=0x4022E5, level=-1, width=4
 * registration.state_store[75]: store=0x40234B, end=0x402352, level=29, width=4
 * registration.state_store[76]: store=0x402388, end=0x40238F, level=-1, width=4
 * registration.state_store[77]: store=0x40241A, end=0x402421, level=30, width=4
 * registration.state_store[78]: store=0x402422, end=0x402429, level=31, width=4
 * registration.state_store[79]: store=0x402445, end=0x40244C, level=30, width=4
 * registration.state_store[80]: store=0x40246D, end=0x402474, level=-1, width=4
 * registration.state_store[81]: store=0x402488, end=0x40248F, level=-1, width=4
 * registration.state_store[82]: store=0x4024FA, end=0x402501, level=32, width=4
 * registration.state_store[83]: store=0x402502, end=0x402509, level=33, width=4
 * registration.state_store[84]: store=0x40250A, end=0x402511, level=34, width=4
 * registration.state_store[85]: store=0x402512, end=0x402519, level=35, width=4
 * registration.state_store[86]: store=0x402535, end=0x40253C, level=34, width=4
 * registration.state_store[87]: store=0x40254E, end=0x402555, level=33, width=4
 * registration.state_store[88]: store=0x402576, end=0x40257D, level=32, width=4
 * registration.state_store[89]: store=0x40258F, end=0x402596, level=-1, width=4
 * registration.state_store[90]: store=0x4025AA, end=0x4025B1, level=-1, width=4
 * registration.state_store[91]: store=0x40261C, end=0x402623, level=36, width=4
 * registration.state_store[92]: store=0x402624, end=0x40262B, level=37, width=4
 * registration.state_store[93]: store=0x40262C, end=0x402633, level=38, width=4
 * registration.state_store[94]: store=0x402650, end=0x402657, level=37, width=4
 * registration.state_store[95]: store=0x402669, end=0x402670, level=36, width=4
 * registration.state_store[96]: store=0x402682, end=0x402689, level=-1, width=4
 * registration.state_store[97]: store=0x40269D, end=0x4026A4, level=-1, width=4
 * registration.state_store[98]: store=0x40270F, end=0x402716, level=39, width=4
 * registration.state_store[99]: store=0x402717, end=0x40271E, level=40, width=4
 * registration.state_store[100]: store=0x40271F, end=0x402726, level=41, width=4
 * registration.state_store[101]: store=0x402727, end=0x40272E, level=42, width=4
 * registration.state_store[102]: store=0x40274B, end=0x402752, level=41, width=4
 * registration.state_store[103]: store=0x402764, end=0x40276B, level=40, width=4
 * registration.state_store[104]: store=0x40278C, end=0x402793, level=39, width=4
 * registration.state_store[105]: store=0x4027A5, end=0x4027AC, level=-1, width=4
 * registration.state_store[106]: store=0x4027C0, end=0x4027C7, level=-1, width=4
 * registration.state_store[107]: store=0x40280D, end=0x402814, level=43, width=4
 * registration.state_store[108]: store=0x402815, end=0x40281C, level=44, width=4
 * registration.state_store[109]: store=0x402832, end=0x402839, level=43, width=4
 * registration.state_store[110]: store=0x402858, end=0x40285F, level=43, width=4
 * registration.state_store[111]: store=0x402860, end=0x402867, level=-1, width=4
 * registration.state_store[112]: store=0x40287B, end=0x402882, level=-1, width=4
 * registration.state_store[113]: store=0x4028BD, end=0x4028C4, level=45, width=4
 * registration.state_store[114]: store=0x4028E4, end=0x4028EB, level=-1, width=4
 * registration.state_store[115]: store=0x402926, end=0x40292D, level=-1, width=4
 * registration.state_store[116]: store=0x40299A, end=0x4029A1, level=46, width=4
 * registration.state_store[117]: store=0x4029AA, end=0x4029B1, level=-1, width=4
 * registration.state_store[118]: store=0x4029BF, end=0x4029C6, level=-1, width=4
 * registration.state_store[119]: store=0x4029DA, end=0x4029E1, level=-1, width=4
 * registration.state_store[120]: store=0x402A3F, end=0x402A46, level=47, width=4
 * registration.state_store[121]: store=0x402A6B, end=0x402A72, level=-1, width=4
 * registration.state_store[122]: store=0x402AE5, end=0x402AEC, level=48, width=4
 * registration.state_store[123]: store=0x402AED, end=0x402AF4, level=49, width=4
 * registration.state_store[124]: store=0x402AFD, end=0x402B04, level=-1, width=4
 * registration.state_store[125]: store=0x402B12, end=0x402B19, level=48, width=4
 * registration.state_store[126]: store=0x402B2D, end=0x402B34, level=48, width=4
 * registration.state_store[127]: store=0x402B3E, end=0x402B45, level=-1, width=4
 * registration.state_store[128]: store=0x402B59, end=0x402B60, level=-1, width=4
 * registration.state_store[129]: store=0x402BC1, end=0x402BC8, level=50, width=4
 * registration.state_store[130]: store=0x402BC9, end=0x402BD0, level=51, width=4
 * registration.state_store[131]: store=0x402BF5, end=0x402BFC, level=50, width=4
 * registration.state_store[132]: store=0x402C17, end=0x402C1E, level=-1, width=4
 * registration.state_store[133]: store=0x402C90, end=0x402C97, level=52, width=4
 * registration.state_store[134]: store=0x402CA9, end=0x402CB0, level=-1, width=4
 * registration.state_store[135]: store=0x402D24, end=0x402D2B, level=53, width=4
 * registration.state_store[136]: store=0x402D2C, end=0x402D33, level=54, width=4
 * registration.state_store[137]: store=0x402D45, end=0x402D4C, level=53, width=4
 * registration.state_store[138]: store=0x402D7B, end=0x402D82, level=-1, width=4
 * registration.state_store[139]: store=0x402DF4, end=0x402DFB, level=55, width=4
 * registration.state_store[140]: store=0x402DFC, end=0x402E03, level=56, width=4
 * registration.state_store[141]: store=0x402E15, end=0x402E1C, level=55, width=4
 * registration.state_store[142]: store=0x402E37, end=0x402E3E, level=-1, width=4
 * registration.state_store[143]: store=0x402EB2, end=0x402EB9, level=57, width=4
 * registration.state_store[144]: store=0x402EC2, end=0x402EC9, level=-1, width=4
 * registration.state_store[145]: store=0x402ED7, end=0x402EDE, level=-1, width=4
 * registration.state_store[146]: store=0x402EF2, end=0x402EF9, level=-1, width=4
 * registration.state_store[147]: store=0x402F57, end=0x402F5E, level=58, width=4
 * registration.state_store[148]: store=0x402F83, end=0x402F8A, level=-1, width=4
 * registration.state_store[149]: store=0x402FFD, end=0x403004, level=59, width=4
 * registration.state_store[150]: store=0x403005, end=0x40300C, level=60, width=4
 * registration.state_store[151]: store=0x403015, end=0x40301C, level=-1, width=4
 * registration.state_store[152]: store=0x40302A, end=0x403031, level=59, width=4
 * registration.state_store[153]: store=0x403045, end=0x40304C, level=59, width=4
 * registration.state_store[154]: store=0x403056, end=0x40305D, level=-1, width=4
 * registration.state_store[155]: store=0x403071, end=0x403078, level=-1, width=4
 * registration.state_store[156]: store=0x4030D9, end=0x4030E0, level=61, width=4
 * registration.state_store[157]: store=0x4030E1, end=0x4030E8, level=62, width=4
 * registration.state_store[158]: store=0x40310D, end=0x403114, level=61, width=4
 * registration.state_store[159]: store=0x40312F, end=0x403136, level=-1, width=4
 * registration.state_store[160]: store=0x4031A8, end=0x4031AF, level=63, width=4
 * registration.state_store[161]: store=0x4031C1, end=0x4031C8, level=-1, width=4
 * registration.state_store[162]: store=0x40323C, end=0x403243, level=64, width=4
 * registration.state_store[163]: store=0x403244, end=0x40324B, level=65, width=4
 * registration.state_store[164]: store=0x40325D, end=0x403264, level=64, width=4
 * registration.state_store[165]: store=0x403293, end=0x40329A, level=-1, width=4
 * registration.state_store[166]: store=0x40330C, end=0x403313, level=66, width=4
 * registration.state_store[167]: store=0x403314, end=0x40331B, level=67, width=4
 * registration.state_store[168]: store=0x40332D, end=0x403334, level=66, width=4
 * registration.state_store[169]: store=0x40334F, end=0x403356, level=-1, width=4
 * registration.state_store[170]: store=0x4033D8, end=0x4033DF, level=68, width=4
 * registration.state_store[171]: store=0x4033E8, end=0x4033EF, level=-1, width=4
 * registration.state_store[172]: store=0x4033FD, end=0x403404, level=-1, width=4
 * registration.state_store[173]: store=0x403418, end=0x40341F, level=-1, width=4
 * registration.state_store[174]: store=0x403489, end=0x403490, level=69, width=4
 * registration.state_store[175]: store=0x4034B5, end=0x4034BC, level=-1, width=4
 * registration.state_store[176]: store=0x40353D, end=0x403544, level=70, width=4
 * registration.state_store[177]: store=0x403545, end=0x40354C, level=71, width=4
 * registration.state_store[178]: store=0x403555, end=0x40355C, level=-1, width=4
 * registration.state_store[179]: store=0x40356A, end=0x403571, level=70, width=4
 * registration.state_store[180]: store=0x403585, end=0x40358C, level=70, width=4
 * registration.state_store[181]: store=0x403596, end=0x40359D, level=-1, width=4
 * registration.state_store[182]: store=0x4035B1, end=0x4035B8, level=-1, width=4
 * registration.state_store[183]: store=0x403625, end=0x40362C, level=72, width=4
 * registration.state_store[184]: store=0x40362D, end=0x403634, level=73, width=4
 * registration.state_store[185]: store=0x403659, end=0x403660, level=72, width=4
 * registration.state_store[186]: store=0x40367B, end=0x403682, level=-1, width=4
 * registration.state_store[187]: store=0x4036FD, end=0x403704, level=74, width=4
 * registration.state_store[188]: store=0x403716, end=0x40371D, level=-1, width=4
 * registration.state_store[189]: store=0x4037A0, end=0x4037A7, level=75, width=4
 * registration.state_store[190]: store=0x4037A8, end=0x4037AF, level=76, width=4
 * registration.state_store[191]: store=0x4037C1, end=0x4037C8, level=75, width=4
 * registration.state_store[192]: store=0x4037F7, end=0x4037FE, level=-1, width=4
 * registration.state_store[193]: store=0x403879, end=0x403880, level=77, width=4
 * registration.state_store[194]: store=0x403881, end=0x403888, level=78, width=4
 * registration.state_store[195]: store=0x40389A, end=0x4038A1, level=77, width=4
 * registration.state_store[196]: store=0x4038BC, end=0x4038C3, level=-1, width=4
 * registration.state_store[197]: store=0x40391D, end=0x403924, level=79, width=4
 * registration.state_store[198]: store=0x403956, end=0x40395D, level=-1, width=4
 * registration.state_store[199]: store=0x4039BC, end=0x4039C3, level=80, width=4
 * registration.state_store[200]: store=0x403A0D, end=0x403A14, level=-1, width=4
 * registration.state_store[201]: store=0x403A73, end=0x403A7A, level=81, width=4
 * registration.state_store[202]: store=0x403AAF, end=0x403AB6, level=-1, width=4
 * registration.state_store[203]: store=0x403B15, end=0x403B1C, level=82, width=4
 * registration.state_store[204]: store=0x403B27, end=0x403B2E, level=83, width=4
 * registration.state_store[205]: store=0x403B60, end=0x403B67, level=82, width=4
 * registration.state_store[206]: store=0x403BB3, end=0x403BBA, level=-1, width=4
 * registration.state_store[207]: store=0x403C19, end=0x403C20, level=84, width=4
 * registration.state_store[208]: store=0x403C2B, end=0x403C32, level=85, width=4
 * registration.state_store[209]: store=0x403C64, end=0x403C6B, level=84, width=4
 * registration.state_store[210]: store=0x403C92, end=0x403C99, level=84, width=4
 * registration.state_store[211]: store=0x403CA6, end=0x403CAD, level=-1, width=4
 * registration.state_store[212]: store=0x403D0C, end=0x403D13, level=86, width=4
 * registration.state_store[213]: store=0x403D2F, end=0x403D36, level=-1, width=4
 * registration.state_store[214]: store=0x403D40, end=0x403D47, level=87, width=4
 * registration.state_store[215]: store=0x403D5B, end=0x403D62, level=-1, width=4
 * registration.state_store[216]: store=0x403D86, end=0x403D8D, level=-1, width=4
 * registration.state_store[217]: store=0x403DC8, end=0x403DCF, level=88, width=4
 * registration.state_store[218]: store=0x403DE3, end=0x403DEA, level=-1, width=4
 * registration.state_store[219]: store=0x403E05, end=0x403E0C, level=89, width=4
 * registration.state_store[220]: store=0x403E20, end=0x403E27, level=-1, width=4
 * registration.state_store[221]: store=0x403EA1, end=0x403EA8, level=90, width=4
 * registration.state_store[222]: store=0x403EC4, end=0x403ECB, level=-1, width=4
 * registration.state_store[223]: store=0x403ED5, end=0x403EDC, level=91, width=4
 * registration.state_store[224]: store=0x403EF8, end=0x403EFF, level=-1, width=4
 * registration.state_store[225]: store=0x403F14, end=0x403F1B, level=-1, width=4
 * registration.state_store[226]: store=0x403F1B, end=0x403F22, level=-1, width=4
 * registration.state_store[227]: store=0x403F5D, end=0x403F64, level=92, width=4
 * registration.state_store[228]: store=0x403F65, end=0x403F6C, level=93, width=4
 * registration.state_store[229]: store=0x403F6D, end=0x403F74, level=92, width=4
 * registration.state_store[230]: store=0x403F77, end=0x403F7E, level=92, width=4
 * registration.state_store[231]: store=0x403F92, end=0x403F99, level=92, width=4
 * registration.state_store[232]: store=0x403FAC, end=0x403FB3, level=-1, width=4
 * registration.state_store[233]: store=0x403FC7, end=0x403FCE, level=-1, width=4
 * registration.state_store[234]: store=0x40404D, end=0x404054, level=94, width=4
 * registration.state_store[235]: store=0x404073, end=0x40407A, level=95, width=4
 * registration.state_store[236]: store=0x404099, end=0x4040A0, level=94, width=4
 * registration.state_store[237]: store=0x4040B4, end=0x4040BB, level=94, width=4
 * registration.state_store[238]: store=0x4040BC, end=0x4040C3, level=-1, width=4
 * registration.state_store[239]: store=0x4040D7, end=0x4040DE, level=-1, width=4
 * registration.state_store[240]: store=0x40412F, end=0x404136, level=96, width=4
 * registration.state_store[241]: store=0x404137, end=0x40413E, level=97, width=4
 * registration.state_store[242]: store=0x404148, end=0x40414F, level=96, width=4
 * registration.state_store[243]: store=0x404173, end=0x40417A, level=-1, width=4
 * registration.state_store[244]: store=0x40418E, end=0x404195, level=-1, width=4
 * registration.state_store[245]: store=0x4041D0, end=0x4041D7, level=98, width=4
 * registration.state_store[246]: store=0x4041D8, end=0x4041DF, level=99, width=4
 * registration.state_store[247]: store=0x4041FB, end=0x404202, level=98, width=4
 * registration.state_store[248]: store=0x404226, end=0x40422D, level=-1, width=4
 * registration.state_store[249]: store=0x404241, end=0x404248, level=-1, width=4
 * registration.state_store[250]: store=0x404283, end=0x40428A, level=100, width=4
 * registration.state_store[251]: store=0x40428B, end=0x404292, level=101, width=4
 * registration.state_store[252]: store=0x40429C, end=0x4042A3, level=100, width=4
 * registration.state_store[253]: store=0x4042CD, end=0x4042D4, level=-1, width=4
 * registration.state_store[254]: store=0x4042E8, end=0x4042EF, level=-1, width=4
 * registration.state_store[255]: store=0x40432A, end=0x404331, level=102, width=4
 * registration.state_store[256]: store=0x404332, end=0x404339, level=103, width=4
 * registration.state_store[257]: store=0x40435B, end=0x404362, level=102, width=4
 * registration.state_store[258]: store=0x40438C, end=0x404393, level=-1, width=4
 * registration.state_store[259]: store=0x4043A7, end=0x4043AE, level=-1, width=4
 * registration.state_store[260]: store=0x4043E2, end=0x4043E9, level=104, width=4
 * registration.state_store[261]: store=0x4043EA, end=0x4043F1, level=105, width=4
 * registration.state_store[262]: store=0x404401, end=0x404408, level=104, width=4
 * registration.state_store[263]: store=0x404410, end=0x404417, level=106, width=4
 * registration.state_store[264]: store=0x40441F, end=0x404426, level=104, width=4
 * registration.state_store[265]: store=0x404457, end=0x40445E, level=-1, width=4
 * registration.state_store[266]: store=0x404472, end=0x404479, level=-1, width=4
 * registration.state_store[267]: store=0x4044AD, end=0x4044B4, level=107, width=4
 * registration.state_store[268]: store=0x4044B5, end=0x4044BC, level=108, width=4
 * registration.state_store[269]: store=0x4044CF, end=0x4044D6, level=107, width=4
 * registration.state_store[270]: store=0x4044DE, end=0x4044E5, level=109, width=4
 * registration.state_store[271]: store=0x4044ED, end=0x4044F4, level=107, width=4
 * registration.state_store[272]: store=0x404528, end=0x40452F, level=-1, width=4
 * registration.state_store[273]: store=0x404543, end=0x40454A, level=-1, width=4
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
int32_t sub_401580(void) {
    struct frame_401580 {
        uint8_t gap0[32];
        uint32_t var_m140;
        int32_t var_m13C;
        int64_t var_m138;
        uint8_t gap30[12];
        uint8_t var_m124[64];
        uint8_t var_mE4[8];
        int32_t var_mDC;
        int32_t var_mD8;
        int32_t var_mD4;
        int32_t var_mD0;
        int32_t var_mCC;
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        uint8_t gapB0[40];
        int32_t var_m88;
        int32_t var_m84;
        int32_t var_m80;
        int32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        uint8_t gap100[40];
        uint32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap144[8];
        int32_t var_m14;
        uint8_t gap150[8];
        int32_t var_m8;
        uint8_t gap15C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401580) + 15];
    struct frame_401580 *const stack_storage = (struct frame_401580 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401580 __neverd_frame;
    struct frame_401580 *const stack_storage = &__neverd_frame;
#endif
    int64_t t184;
    int64_t t184_2;
    int32_t t79_103;
    int32_t t79_118;
    int32_t t79_121;
    int32_t t79_122;
    int32_t t79_123;
    int32_t t79_13;
    int32_t t79_138;
    int32_t t79_141;
    int32_t t79_152;
    int32_t t79_158;
    int32_t t79_166;
    int32_t t79_172;
    int32_t t79_176;
    int32_t t79_180;
    int32_t t79_182;
    int32_t t79_187;
    int32_t t79_189;
    int32_t t79_19;
    int32_t t79_193;
    int32_t t79_195;
    int32_t t79_199;
    int32_t t79_201;
    int32_t t79_218;
    int32_t t79_220;
    int32_t t79_230;
    int32_t t79_232;
    int32_t t79_242;
    int32_t t79_244;
    int32_t t79_25;
    int32_t t79_256;
    int32_t t79_266;
    int32_t t79_277;
    uint32_t t79_278;
    uint32_t t79_28;
    int32_t t79_283;
    int32_t t79_291;
    uint32_t t79_296;
    uint32_t t79_30;
    int32_t t79_301;
    int32_t t79_310;
    int32_t t79_323;
    int32_t t79_331;
    int32_t t79_342;
    int32_t t79_351;
    int32_t t79_359;
    int32_t t79_36;
    int32_t t79_369;
    int32_t t79_378;
    int32_t t79_394;
    int32_t t79_403;
    int32_t t79_412;
    int32_t t79_423;
    int32_t t79_433;
    int32_t t79_448;
    int32_t t79_45;
    int32_t t79_459;
    int32_t t79_471;
    uint32_t t79_48;
    int32_t t79_483;
    int32_t t79_495;
    int32_t t79_496;
    int32_t t79_5;
    uint32_t t79_50;
    int32_t t79_501;
    int32_t t79_503;
    int32_t t79_509;
    int32_t t79_515;
    int32_t t79_516;
    int32_t t79_520;
    int32_t t79_525;
    int32_t t79_526;
    int32_t t79_545;
    int32_t t79_555;
    int32_t t79_558;
    int32_t t79_571;
    int32_t t79_577;
    int32_t t79_579;
    int32_t t79_586;
    int32_t t79_587;
    int32_t t79_59;
    int32_t t79_594;
    int32_t t79_600;
    uint32_t t79_604;
    uint32_t t79_606;
    int32_t t79_612;
    uint32_t t79_615;
    uint32_t t79_617;
    uint32_t t79_622;
    uint32_t t79_624;
    int32_t t79_630;
    uint32_t t79_632;
    uint32_t t79_634;
    uint32_t t79_638;
    uint32_t t79_640;
    int32_t t79_647;
    int32_t t79_654;
    int32_t t79_69;
    int32_t t79_71;
    int32_t t79_72;
    int32_t t79_81;
    int32_t t79_91;
    int32_t t79_93;
    int32_t t79_94;
    int32_t v429;
    int32_t v435;
    int32_t v448;
    int32_t v450;
    int32_t v456;
    _BitInt(80) v525;
    _BitInt(80) v526;

    stack_storage->var_m30 = 1;
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[0];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[0] /* "Start of exception test\n" */, 0);
    stack_storage->var_m2C = 0;
    stack_storage->var_m38 = 0;
    stack_storage->var_m38 = stack_storage->var_m38 + 0xFFF;
    stack_storage->var_m28 = (uintptr_t)&stack_storage->var_m20;
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[28];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[28] /* "    test1..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m80 = 1;
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
        stack_storage->var_m80 = 0;
    } __finally {
        /* finally handler @ 0x40161E */
        if (stack_storage->var_m80 == 0) {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_5 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_5;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[44];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[44] /* "failed, count = %d\n" */, t79_5);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[64];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[64] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[76];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[76] /* "    test2..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m20) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    if ((int32_t)stack_storage->var_m20 != 1) {
        t79_13 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_13;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[92];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[92] /* "failed, count = %d\n" */, t79_13);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[112];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[112] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[124];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[124] /* "    test3..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m20 = stack_storage->var_m20 - 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
        *(uint32_t *)&stack_storage->var_m138 = 0;
        stack_storage->var_m13C = 0;
        stack_storage->var_m140 = 0xC0000095;
        _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m20) {
        stack_storage->var_m20 = stack_storage->var_m20 - 1;
    }
    if ((int32_t)stack_storage->var_m20 != 0xFFFFFFFF) {
        t79_19 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_19;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[140];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[140] /* "failed, count = %d\n" */, t79_19);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[160];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[160] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[172];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[172] /* "    test4..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
        *(uint32_t *)&stack_storage->var_m138 = 0;
        stack_storage->var_m13C = 0;
        stack_storage->var_m140 = 0xC0000095;
        _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m20) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_25 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_25;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[188];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[188] /* "failed, count = %d\n" */, t79_25);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[208];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[208] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[220];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[220] /* "    test5..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        t79_28 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
        t79_30 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
        *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_28 + t79_30;
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m20) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_36 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_36;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[236];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[236] /* "failed, count = %d\n" */, t79_36);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[256];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[256] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[268];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[268] /* "    test6..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m84 = 1;
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            stack_storage->var_m140 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
            __asm { fwait };
            stack_storage->var_m84 = 0;
        } __finally {
            /* finally handler @ 0x401893 */
            if (stack_storage->var_m84) {
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
            }
        }
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m20) {
        if ((int32_t)stack_storage->var_m20 == 2) {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 3) {
        t79_45 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_45;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[284];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[284] /* "failed, count = %d\n" */, t79_45);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[304];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[304] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[316];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[316] /* "    test7..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m88 = 1;
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_48 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_50 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_48 + t79_50;
            __asm { fwait };
            stack_storage->var_m88 = 0;
        } __finally {
            /* finally handler @ 0x40194F */
            if (stack_storage->var_m88) {
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
            }
        }
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m20) {
        if ((int32_t)stack_storage->var_m20 == 2) {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 3) {
        t79_59 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_59;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[332];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[332] /* "failed, count = %d\n" */, t79_59);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[352];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[352] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[364];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[364] /* "    test8..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0xC0000005;
        sub_401030(0xC0000005);
        __asm { fwait };
    } __except ((GetExceptionCode() == 0xC0000005) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_69 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_69;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[380];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[380] /* "failed, count = %d\n" */, t79_69);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[400];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[400] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[412];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[412] /* "    test9..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
        t79_71 = stack_storage->var_m2C;
        *(int32_t *)&stack_storage->var_m138 = t79_71;
        t79_72 = stack_storage->var_m28;
        stack_storage->var_m13C = t79_72;
        sub_401050((void*)(uintptr_t)(t79_72), (void*)(uintptr_t)(t79_71), 0);
        __asm { fwait };
    } __except ((GetExceptionCode() == 0xC0000005) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_81 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_81;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[428];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[428] /* "failed, count = %d\n" */, t79_81);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[448];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[448] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[460];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[460] /* "    test10..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uintptr_t)&stack_storage->var_m20;
        *(uint32_t *)&stack_storage->var_m138 = 0xC0000005;
        sub_401090(0xC0000005, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m20));
        __asm { fwait };
    } __except ((GetExceptionCode() == 0xC0000005) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        stack_storage->var_m20 = stack_storage->var_m20 - 1;
    }
    if ((int32_t)stack_storage->var_m20 != 0x62) {
        t79_91 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_91;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[476];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[476] /* "failed, count = %d\n" */, t79_91);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[496];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[496] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[508];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[508] /* "    test11..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uintptr_t)&stack_storage->var_m20;
        t79_93 = stack_storage->var_m2C;
        *(int32_t *)&stack_storage->var_m138 = t79_93;
        t79_94 = stack_storage->var_m28;
        stack_storage->var_m13C = t79_94;
        sub_401110(t79_94, t79_93, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m20));
        __asm { fwait };
    } __except ((GetExceptionCode() == 0xC0000005) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        stack_storage->var_m20 = stack_storage->var_m20 - 1;
    }
    if ((int32_t)stack_storage->var_m20 != 0x62) {
        t79_103 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_103;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[524];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[524] /* "failed, count = %d\n" */, t79_103);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[544];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[544] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[556];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[556] /* "    test12..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0xC0000005;
        sub_401030(0xC0000005);
        __asm { fwait };
    } __except ((GetExceptionCode() == 0xC0000005) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            sub_401030(0);
            __asm { fwait };
        } __except ((!GetExceptionCode()) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
            if ((int32_t)stack_storage->var_m20 != 1) {
                t79_118 = (int32_t)stack_storage->var_m20;
                *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_118;
                *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[572];
                sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[572] /* "failed, count = %d\n" */, t79_118);
            } else {
                *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[592];
                sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[592] /* "succeeded..." */, 0);
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_121 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_121;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[608];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[608] /* "failed, count = %d\n" */, t79_121);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[628];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[628] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[640];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[640] /* "    test13..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
        t79_122 = stack_storage->var_m2C;
        *(int32_t *)&stack_storage->var_m138 = t79_122;
        t79_123 = stack_storage->var_m28;
        stack_storage->var_m13C = t79_123;
        sub_401050((void*)(uintptr_t)(t79_123), (void*)(uintptr_t)(t79_122), 0);
        __asm { fwait };
    } __except ((GetExceptionCode() == 0xC0000005) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            sub_401030(0);
            __asm { fwait };
        } __except ((!GetExceptionCode()) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
            if ((int32_t)stack_storage->var_m20 != 1) {
                t79_138 = (int32_t)stack_storage->var_m20;
                *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_138;
                *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[656];
                sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[656] /* "failed, count = %d\n" */, t79_138);
            } else {
                *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[676];
                sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[676] /* "succeeded..." */, 0);
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_141 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_141;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[692];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[692] /* "failed, count = %d\n" */, t79_141);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[712];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[712] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[724];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[724] /* "    test14..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0xC0000005;
            sub_401030(0xC0000005);
            __asm { fwait };
        } __except ((GetExceptionCode() == 0xC0000005) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
            goto L_401EF3;
        }
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401F0B */
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    goto L_401F15;
L_401EF3:
    ;
L_401F15:
    ;
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_152 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_152;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[740];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[740] /* "failed, count = %d\n" */, t79_152);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[760];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[760] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[772];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[772] /* "    test15..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_401F85;
        #endif
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x401F77 */
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_401F85;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_401F85:
        __asm { fwait };
        goto L_401F8F;
    } __finally {
        /* finally handler @ 0x401FA4 */
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
L_401F8F:
    ;
    if ((int32_t)stack_storage->var_m20 != 3) {
        t79_158 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_158;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[788];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[788] /* "failed, count = %d\n" */, t79_158);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[808];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[808] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[820];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[820] /* "    test16..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            __asm { fwait };
            __try {
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
                *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0xC0000095;
                sub_401030(0xC0000095);
                __asm { fwait };
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
                __asm { fwait };
                goto L_402041;
            }
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x402059 */
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
        }
        goto L_402063;
L_402041:
        ;
L_402063:
        ;
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x402072 */
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    if ((int32_t)stack_storage->var_m20 != 4) {
        t79_166 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_166;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[836];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[836] /* "failed, count = %d\n" */, t79_166);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[856];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[856] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[868];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[868] /* "    test17..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4020E7;
        #endif
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4020DE */
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_4020E7;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_4020E7:
        ;
        __asm { fwait };
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x402104 */
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    if ((int32_t)stack_storage->var_m20 != 3) {
        t79_172 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_172;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[884];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[884] /* "failed, count = %d\n" */, t79_172);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[904];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[904] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[916];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[916] /* "    test18..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uintptr_t)&stack_storage->var_m20;
        *(uint32_t *)&stack_storage->var_m138 = 0xC0000005;
        sub_401250(0xC0000005, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m20));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x402179 */
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    if ((int32_t)stack_storage->var_m20 != 4) {
        t79_176 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_176;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[932];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[932] /* "failed, count = %d\n" */, t79_176);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[952];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[952] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[964];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[964] /* "    test19..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uintptr_t)&stack_storage->var_m20;
        sub_401490((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m20));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x4021E9 */
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    if ((int32_t)stack_storage->var_m20 != 5) {
        t79_180 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_180;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[980];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[980] /* "failed, count = %d\n" */, t79_180);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1000];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1000] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1012];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1012] /* "    test20..." */, 0);
    stack_storage->var_m20 = 0;
    t79_182 = stack_storage->var_m8;
    *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_182;
    *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)sub_407E7F;
    stack_storage->var_m13C = 2;
    if (!__neverd_eh3_setjmp((int32_t *)&stack_storage->var_m124, 2, sub_407E7F, t79_182)) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 1;
        *(uint32_t *)&stack_storage->var_m138 = (uintptr_t)&stack_storage->var_m124;
        __neverd_eh_resume_jump((int32_t *)&stack_storage->var_m124, 1);
    }
    stack_storage->var_m20 = stack_storage->var_m20 + 1;
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_187 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_187;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1028];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1028] /* "failed, count = %d\n" */, t79_187);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1048];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1048] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1060];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1060] /* "    test21..." */, 0);
    stack_storage->var_m20 = 0;
    t79_189 = stack_storage->var_m8;
    *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_189;
    *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)sub_407E7F;
    stack_storage->var_m13C = 2;
    if (!__neverd_eh3_setjmp((int32_t *)&stack_storage->var_m124, 2, sub_407E7F, t79_189)) {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4022EC */
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 1;
            *(int32_t *)&stack_storage->var_m138 = (uintptr_t)&stack_storage->var_m124;
            __neverd_eh_resume_jump((int32_t *)&stack_storage->var_m124, 1);
        }
    }
    stack_storage->var_m20 = stack_storage->var_m20 + 1;
    if ((int32_t)stack_storage->var_m20 != 3) {
        t79_193 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_193;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1076];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1076] /* "failed, count = %d\n" */, t79_193);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1096];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1096] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1108];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1108] /* "    test22..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        t79_195 = stack_storage->var_m8;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_195;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)sub_407E7F;
        stack_storage->var_m13C = 2;
        if (!__neverd_eh3_setjmp((int32_t *)&stack_storage->var_m124, 2, sub_407E7F, t79_195)) {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
        } else {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
        }
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x402396 */
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        if ((int32_t)stack_storage->var_m20 == 2) {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 1;
            *(int32_t *)&stack_storage->var_m138 = (uintptr_t)&stack_storage->var_m124;
            __neverd_eh_resume_jump((int32_t *)&stack_storage->var_m124, 1);
        }
    }
    if ((int32_t)stack_storage->var_m20 != 5) {
        t79_199 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_199;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1124];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1124] /* "failed, count = %d\n" */, t79_199);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1144];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1144] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1156];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1156] /* "    test23..." */, 0);
    stack_storage->var_m20 = 0;
    t79_201 = stack_storage->var_m8;
    *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_201;
    *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)sub_407E7F;
    stack_storage->var_m13C = 2;
    if (!__neverd_eh3_setjmp((int32_t *)&stack_storage->var_m124, 2, sub_407E7F, t79_201)) {
        __asm { fwait };
        __try {
            __asm { fwait };
            __try {
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
                *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
                *(uint32_t *)&stack_storage->var_m138 = 0;
                stack_storage->var_m13C = 0;
                stack_storage->var_m140 = 0xC0000095;
                _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x402453 */
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
                *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 1;
                *(int32_t *)&stack_storage->var_m138 = (uintptr_t)&stack_storage->var_m124;
                __neverd_eh_resume_jump((int32_t *)&stack_storage->var_m124, 1);
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            goto L_40249A;
        }
    }
    stack_storage->var_m20 = stack_storage->var_m20 + 1;
L_40249A:
    ;
    if ((int32_t)stack_storage->var_m20 != 3) {
        t79_218 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_218;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1172];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1172] /* "failed, count = %d\n" */, t79_218);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1192];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1192] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1204];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1204] /* "    test24..." */, 0);
    stack_storage->var_m20 = 0;
    t79_220 = stack_storage->var_m8;
    *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_220;
    *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)sub_407E7F;
    stack_storage->var_m13C = 2;
    if (!__neverd_eh3_setjmp((int32_t *)&stack_storage->var_m124, 2, sub_407E7F, t79_220)) {
        __asm { fwait };
        __try {
            __asm { fwait };
            __try {
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m20 = stack_storage->var_m20 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_m138 = 0;
                        stack_storage->var_m13C = 0;
                        stack_storage->var_m140 = 0xC0000095;
                        _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x402543 */
                        stack_storage->var_m20 = stack_storage->var_m20 + 1;
                    }
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x40255C */
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 1;
                    *(int32_t *)&stack_storage->var_m138 = (uintptr_t)&stack_storage->var_m124;
                    __neverd_eh_resume_jump((int32_t *)&stack_storage->var_m124, 1);
                }
            } __finally {
                /* finally handler @ 0x402584 */
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            goto L_4025BC;
        }
    }
    stack_storage->var_m20 = stack_storage->var_m20 + 1;
L_4025BC:
    ;
    if ((int32_t)stack_storage->var_m20 != 5) {
        t79_230 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_230;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1220];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1220] /* "failed, count = %d\n" */, t79_230);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1240];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1240] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1252];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1252] /* "    test25..." */, 0);
    stack_storage->var_m20 = 0;
    t79_232 = stack_storage->var_m8;
    *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_232;
    *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)sub_407E7F;
    stack_storage->var_m13C = 2;
    if (__neverd_eh3_setjmp((int32_t *)&stack_storage->var_m124, 2, sub_407E7F, t79_232)) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    } else {
        __asm { fwait };
        __try {
            __asm { fwait };
            __try {
                __asm { fwait };
                __try {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uintptr_t)&stack_storage->var_m20;
                    *(uint32_t *)&stack_storage->var_m138 = (uintptr_t)&stack_storage->var_m124;
                    sub_4011A0((uintptr_t)&stack_storage->var_m124, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m20));
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x40265E */
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x402677 */
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
            }
            __asm { fwait };
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 7) {
        t79_242 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_242;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1268];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1268] /* "failed, count = %d\n" */, t79_242);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1288];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1288] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1300];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1300] /* "    test26..." */, 0);
    stack_storage->var_m20 = 0;
    t79_244 = stack_storage->var_m8;
    *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_244;
    *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)sub_407E7F;
    stack_storage->var_m13C = 2;
    if (!__neverd_eh3_setjmp((int32_t *)&stack_storage->var_m124, 2, sub_407E7F, t79_244)) {
        __asm { fwait };
        __try {
            __asm { fwait };
            __try {
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m20 = stack_storage->var_m20 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uintptr_t)&stack_storage->var_m20;
                        *(uint32_t *)&stack_storage->var_m138 = (uintptr_t)&stack_storage->var_m124;
                        sub_4011A0((uintptr_t)&stack_storage->var_m124, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m20));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x402759 */
                        stack_storage->var_m20 = stack_storage->var_m20 + 1;
                    }
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402772 */
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 1;
                    *(uint32_t *)&stack_storage->var_m138 = (uintptr_t)&stack_storage->var_m124;
                    __neverd_eh_resume_jump((int32_t *)&stack_storage->var_m124, 1);
                }
            } __finally {
                /* finally handler @ 0x40279A */
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            goto L_4027D2;
        }
    }
    stack_storage->var_m20 = stack_storage->var_m20 + 1;
L_4027D2:
    ;
    if ((int32_t)stack_storage->var_m20 != 8) {
        t79_256 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_256;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1316];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1316] /* "failed, count = %d\n" */, t79_256);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1336];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1336] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1348];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1348] /* "    test27..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uintptr_t)&stack_storage->var_m20;
            sub_4013F0((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m20));
            __asm { fwait };
        } __except (sub_401320(GetExceptionInformation(), (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m20))) {
            stack_storage->var_m20 = stack_storage->var_m20 + 2;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 3;
    }
    if ((int32_t)stack_storage->var_m20 != 0x37) {
        t79_266 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_266;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1364];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1364] /* "failed, count = %d\n" */, t79_266);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1384];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1384] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1396];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1396] /* "    test28..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uintptr_t)&stack_storage->var_m20;
        *(uint32_t *)&stack_storage->var_m138 = 0x10000;
        stack_storage->var_m13C = 0x7FFF0000;
        sub_401000(0x7FFF0000, 0x10000, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m20));
        __asm { fwait };
    } __except ((GetExceptionCode() == 0xC0000095) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_277 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_277;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1412];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1412] /* "failed, count = %d\n" */, t79_277);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1432];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1432] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1444];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1444] /* "    test29..." */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1460];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1460] /* "skipped\n" */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1472];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1472] /* "    test30..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    goto L_402993;
    while (1) {
        t79_278 = stack_storage->var_m24;
        stack_storage->var_m24 = t79_278 + 1;
L_402993:
        ;
        if (stack_storage->var_m24 < 10) {
            __asm { fwait };
            __try {
                if (((int32_t)stack_storage->var_m24 & 1) == 0) {
                    __asm { fwait };
                    continue;
                }
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
                __asm { fwait };
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                stack_storage->var_m20 = stack_storage->var_m20 + 0x28;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 2;
            t79_278 = stack_storage->var_m24;
            stack_storage->var_m24 = t79_278 + 1;
            goto L_402993;
        }
        break;
    }
    if ((int32_t)stack_storage->var_m20 != 0xF) {
        t79_283 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_283;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1488];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1488] /* "failed, count = %d\n" */, t79_283);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1508];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1508] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1520];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1520] /* "    test31..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    goto L_402A38;
L_402A5D:
    ;
    while (1) {
        stack_storage->var_m24 = stack_storage->var_m24 + 1;
L_402A38:
        ;
        if (stack_storage->var_m24 < 10) {
            __asm { fwait };
            __try {
                if (((int32_t)stack_storage->var_m24 & 1) == 0) {
                    __asm { fwait };
                    goto L_402A5D;
                }
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x402A79 */
                stack_storage->var_m20 = stack_storage->var_m20 + 2;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            continue;
        }
        if ((int32_t)stack_storage->var_m20 != 0x28) {
            t79_291 = (int32_t)stack_storage->var_m20;
            *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_291;
            *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1536];
            sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1536] /* "failed, count = %d\n" */, t79_291);
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1556];
            sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1556] /* "succeeded\n" */, 0);
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1568];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1568] /* "    test32..." */, 0);
        stack_storage->var_m20 = 0;
        stack_storage->var_m24 = 0;
        goto L_402ADA;
    }
    while (1) {
        t79_296 = stack_storage->var_m24;
        stack_storage->var_m24 = t79_296 + 1;
L_402ADA:
        ;
        if (stack_storage->var_m24 < 10) {
            __asm { fwait };
            __try {
                __asm { fwait };
                __try {
                    if (((int32_t)stack_storage->var_m24 & 1) == 0) {
                        __asm { fwait };
                        continue;
                    }
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 10;
                }
                stack_storage->var_m20 = stack_storage->var_m20 + 2;
                __asm { fwait };
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                stack_storage->var_m20 = stack_storage->var_m20 + 0x14;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_296 = stack_storage->var_m24;
            stack_storage->var_m24 = t79_296 + 1;
            goto L_402ADA;
        }
        break;
    }
    if ((int32_t)stack_storage->var_m20 != 0x1E) {
        t79_301 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_301;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1584];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1584] /* "failed, count = %d\n" */, t79_301);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1604];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1604] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1616];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1616] /* "    test33..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    goto L_402BBA;
L_402BE7:
    ;
    while (1) {
        stack_storage->var_m24 = stack_storage->var_m24 + 1;
L_402BBA:
        ;
        if (stack_storage->var_m24 < 10) {
            __asm { fwait };
            __try {
                __asm { fwait };
                __try {
                    if (((int32_t)stack_storage->var_m24 & 1) == 0) {
                        __asm { fwait };
                        goto L_402BE7;
                    }
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402C03 */
                    stack_storage->var_m20 = stack_storage->var_m20 + 2;
                }
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x402C25 */
                stack_storage->var_m20 = stack_storage->var_m20 + 4;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
            continue;
        }
        if ((int32_t)stack_storage->var_m20 != 0x69) {
            t79_310 = (int32_t)stack_storage->var_m20;
            *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_310;
            *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1632];
            sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1632] /* "failed, count = %d\n" */, t79_310);
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1652];
            sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1652] /* "succeeded\n" */, 0);
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1664];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1664] /* "    test34..." */, 0);
        stack_storage->var_m20 = 0;
        stack_storage->var_m24 = 0;
        goto L_402C89;
    }
L_402C80:
    ;
    stack_storage->var_m24 = stack_storage->var_m24 + 1;
L_402C89:
    ;
    if (stack_storage->var_m24 < 10) {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402C80;
        #endif
        __try {
            if (((int32_t)stack_storage->var_m24 & 1) == 0) {
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
            }
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x402CB7 */
            stack_storage->var_m20 = stack_storage->var_m20 + 2;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_402C80;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    }
    if ((int32_t)stack_storage->var_m20 != 0x19) {
        t79_323 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_323;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1680];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1680] /* "failed, count = %d\n" */, t79_323);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1700];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1700] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1712];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1712] /* "    test35..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    goto L_402D1D;
    while (1) {
        stack_storage->var_m24 = stack_storage->var_m24 + 1;
L_402D1D:
        ;
        if (stack_storage->var_m24 < 10) {
            __asm { fwait };
            __try {
                __asm { fwait };
                #if defined(__clang__) && defined(_MSC_VER)
                {
                    extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                    extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                    int __neverd_seh_state[16];
                    if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402D61;
                #endif
                __try {
                    if (((int32_t)stack_storage->var_m24 & 1) == 0) {
                        stack_storage->var_m20 = stack_storage->var_m20 + 1;
                    }
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402D53 */
                    stack_storage->var_m20 = stack_storage->var_m20 + 2;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_402D61;
                    #endif
                }
                #if defined(__clang__) && defined(_MSC_VER)
                }
                #endif
L_402D61:
                __asm { fwait };
                continue;
            } __finally {
                /* finally handler @ 0x402D89 */
                stack_storage->var_m20 = stack_storage->var_m20 + 5;
            }
        }
        break;
    }
    if ((int32_t)stack_storage->var_m20 != 0x4B) {
        t79_331 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_331;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1728];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1728] /* "failed, count = %d\n" */, t79_331);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1748];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1748] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1760];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1760] /* "    test36..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    goto L_402DED;
L_402DE4:
    ;
    stack_storage->var_m24 = stack_storage->var_m24 + 1;
L_402DED:
    ;
    if (stack_storage->var_m24 < 10) {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402DE4;
        #endif
        __try {
            __asm { fwait };
            __try {
                if (((int32_t)stack_storage->var_m24 & 1) == 0) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x402E23 */
                stack_storage->var_m20 = stack_storage->var_m20 + 2;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 4;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x402E45 */
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_402DE4;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    }
    if ((int32_t)stack_storage->var_m20 != 0x73) {
        t79_342 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_342;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1776];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1776] /* "failed, count = %d\n" */, t79_342);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1796];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1796] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1808];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1808] /* "    test37..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    while (1) {
        if (stack_storage->var_m24 < 10) {
            __asm { fwait };
            __try {
                if ((int32_t)stack_storage->var_m24 & 1) {
                    __asm { fwait };
                    goto L_402F04;
                }
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
                __asm { fwait };
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                stack_storage->var_m20 = stack_storage->var_m20 + 0x28;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 2;
            stack_storage->var_m24 = stack_storage->var_m24 + 1;
            continue;
        }
        break;
    }
L_402F04:
    ;
    if ((int32_t)stack_storage->var_m20 != 3) {
        t79_351 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_351;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1824];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1824] /* "failed, count = %d\n" */, t79_351);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1844];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1844] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1856];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1856] /* "    test38..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    while (1) {
        if (stack_storage->var_m24 < 10) {
            __asm { fwait };
            __try {
                if ((int32_t)stack_storage->var_m24 & 1) {
                    __asm { fwait };
                    goto L_402F75;
                }
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x402F91 */
                stack_storage->var_m20 = stack_storage->var_m20 + 2;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            stack_storage->var_m24 = stack_storage->var_m24 + 1;
            continue;
        }
        break;
    }
L_402F75:
    ;
    if ((int32_t)stack_storage->var_m20 != 8) {
        t79_359 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_359;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1872];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1872] /* "failed, count = %d\n" */, t79_359);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1892];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1892] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1904];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1904] /* "    test39..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    while (1) {
        if (stack_storage->var_m24 < 10) {
            __asm { fwait };
            __try {
                __asm { fwait };
                __try {
                    if ((int32_t)stack_storage->var_m24 & 1) {
                        __asm { fwait };
                        goto L_403086;
                    }
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 10;
                }
                stack_storage->var_m20 = stack_storage->var_m20 + 2;
                __asm { fwait };
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                stack_storage->var_m20 = stack_storage->var_m20 + 0x14;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            stack_storage->var_m24 = stack_storage->var_m24 + 1;
            continue;
        }
        break;
    }
L_403086:
    ;
    if ((int32_t)stack_storage->var_m20 != 6) {
        t79_369 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_369;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1920];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1920] /* "failed, count = %d\n" */, t79_369);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1940];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1940] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1952];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1952] /* "    test40..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    while (1) {
        if (stack_storage->var_m24 < 10) {
            __asm { fwait };
            __try {
                __asm { fwait };
                __try {
                    if ((int32_t)stack_storage->var_m24 & 1) {
                        __asm { fwait };
                        goto L_4030FF;
                    }
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x40311B */
                    stack_storage->var_m20 = stack_storage->var_m20 + 2;
                }
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40313D */
                stack_storage->var_m20 = stack_storage->var_m20 + 4;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
            stack_storage->var_m24 = stack_storage->var_m24 + 1;
            continue;
        }
        break;
    }
L_4030FF:
    ;
    if ((int32_t)stack_storage->var_m20 != 0x15) {
        t79_378 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_378;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1968];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1968] /* "failed, count = %d\n" */, t79_378);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[1988];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[1988] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2000];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2000] /* "    test41..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    if (stack_storage->var_m24 < 10) {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4031DB;
        #endif
        __try {
            if ((int32_t)stack_storage->var_m24 & 1) {
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
            }
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4031CF */
            stack_storage->var_m20 = stack_storage->var_m20 + 2;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_4031DB;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_4031DB:
        ;
    }
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_394 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_394;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2016];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2016] /* "failed, count = %d\n" */, t79_394);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2036];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2036] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2048];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2048] /* "    test42..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    if (stack_storage->var_m24 < 10) {
        __asm { fwait };
        __try {
            __asm { fwait };
            #if defined(__clang__) && defined(_MSC_VER)
            {
                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                int __neverd_seh_state[16];
                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403279;
            #endif
            __try {
                if ((int32_t)stack_storage->var_m24 & 1) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40326B */
                stack_storage->var_m20 = stack_storage->var_m20 + 2;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_403279;
                #endif
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
L_403279:
            __asm { fwait };
            goto L_403286;
        } __finally {
            /* finally handler @ 0x4032A1 */
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
        }
L_403286:
        ;
    }
    if ((int32_t)stack_storage->var_m20 != 7) {
        t79_403 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_403;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2064];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2064] /* "failed, count = %d\n" */, t79_403);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2084];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2084] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2096];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2096] /* "    test43..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    if (stack_storage->var_m24 < 10) {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403369;
        #endif
        __try {
            __asm { fwait };
            __try {
                if ((int32_t)stack_storage->var_m24 & 1) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40333B */
                stack_storage->var_m20 = stack_storage->var_m20 + 2;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 4;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40335D */
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_403369;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_403369:
        ;
    }
    if ((int32_t)stack_storage->var_m20 != 0xB) {
        t79_412 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_412;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2112];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2112] /* "failed, count = %d\n" */, t79_412);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2132];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2132] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2144];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2144] /* "    test44..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 1;
    stack_storage->var_m64 = stack_storage->var_m30;
    if (stack_storage->var_m64) {
        if (stack_storage->var_m64 != 1) {
            goto L_403428;
        }
    } else {
        stack_storage->var_m20 = stack_storage->var_m20 + 100;
        goto L_403428;
    }
    __asm { fwait };
    __try {
        if ((int32_t)stack_storage->var_m24 & 1) {
            __asm { fwait };
            goto L_403428;
        }
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 0x28;
    }
    stack_storage->var_m20 = stack_storage->var_m20 + 2;
L_403428:
    ;
    if ((int32_t)stack_storage->var_m20) {
        t79_423 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_423;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2160];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2160] /* "failed, count = %d\n" */, t79_423);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2180];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2180] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2192];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2192] /* "    test45..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 1;
    stack_storage->var_m68 = stack_storage->var_m30;
    if (stack_storage->var_m68) {
        if (stack_storage->var_m68 != 1) {
            goto L_4034D6;
        }
    } else {
        stack_storage->var_m20 = stack_storage->var_m20 + 100;
        goto L_4034D6;
    }
    __asm { fwait };
    __try {
        if ((int32_t)stack_storage->var_m24 & 1) {
            __asm { fwait };
            goto L_4034A7;
        }
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x4034C3 */
        stack_storage->var_m20 = stack_storage->var_m20 + 2;
    }
    stack_storage->var_m20 = stack_storage->var_m20 + 3;
L_4034D6:
    while (1) {
        if ((int32_t)stack_storage->var_m20 != 2) {
            t79_433 = (int32_t)stack_storage->var_m20;
            *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_433;
            *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2208];
            sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2208] /* "failed, count = %d\n" */, t79_433);
            break;
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2228];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2228] /* "succeeded\n" */, 0);
        break;
L_4034A7:
        ;
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2240];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2240] /* "    test46..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 1;
    stack_storage->var_m6C = stack_storage->var_m30;
    if (stack_storage->var_m6C) {
        if (stack_storage->var_m6C != 1) {
            goto L_4035C1;
        }
    } else {
        stack_storage->var_m20 = stack_storage->var_m20 + 100;
        goto L_4035C1;
    }
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            if ((int32_t)stack_storage->var_m24 & 1) {
                __asm { fwait };
                goto L_4035C1;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            stack_storage->var_m20 = stack_storage->var_m20 + 10;
        }
        stack_storage->var_m20 = stack_storage->var_m20 + 2;
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 0x14;
    }
    stack_storage->var_m20 = stack_storage->var_m20 + 3;
L_4035C1:
    ;
    if ((int32_t)stack_storage->var_m20) {
        t79_448 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_448;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2256];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2256] /* "failed, count = %d\n" */, t79_448);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2276];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2276] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2288];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2288] /* "    test47..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 1;
    stack_storage->var_m70 = stack_storage->var_m30;
    if (stack_storage->var_m70) {
        if (stack_storage->var_m70 != 1) {
            goto L_40369C;
        }
    } else {
        stack_storage->var_m20 = stack_storage->var_m20 + 100;
        goto L_40369C;
    }
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            if ((int32_t)stack_storage->var_m24 & 1) {
                __asm { fwait };
                goto L_40364B;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x403667 */
            stack_storage->var_m20 = stack_storage->var_m20 + 2;
        }
        stack_storage->var_m20 = stack_storage->var_m20 + 3;
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x403689 */
        stack_storage->var_m20 = stack_storage->var_m20 + 4;
    }
    stack_storage->var_m20 = stack_storage->var_m20 + 5;
L_40369C:
    while (1) {
        if ((int32_t)stack_storage->var_m20 != 6) {
            t79_459 = (int32_t)stack_storage->var_m20;
            *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_459;
            *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2304];
            sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2304] /* "failed, count = %d\n" */, t79_459);
            break;
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2324];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2324] /* "succeeded\n" */, 0);
        break;
L_40364B:
        ;
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2336];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2336] /* "    test48..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 1;
    stack_storage->var_m74 = stack_storage->var_m30;
    if (stack_storage->var_m74) {
        if (stack_storage->var_m74 != 1) {
            goto L_40373C;
        }
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403730;
        #endif
        __try {
            if ((int32_t)stack_storage->var_m24 & 1) {
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
            }
            __asm { fwait };
            goto L_40371D;
        } __finally {
            /* finally handler @ 0x403724 */
            stack_storage->var_m20 = stack_storage->var_m20 + 2;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_403730;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } else {
        stack_storage->var_m20 = stack_storage->var_m20 + 100;
L_40371D:
        ;
L_403730:
        ;
L_40373C:
        ;
        if ((int32_t)stack_storage->var_m20 != 3) {
            t79_471 = (int32_t)stack_storage->var_m20;
            *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_471;
            *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2352];
            sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2352] /* "failed, count = %d\n" */, t79_471);
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2372];
            sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2372] /* "succeeded\n" */, 0);
        }
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2384];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2384] /* "    test49..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 1;
    stack_storage->var_m78 = stack_storage->var_m30;
    if (stack_storage->var_m78) {
        if (stack_storage->var_m78 != 1) {
            goto L_403818;
        }
        __asm { fwait };
        __try {
            __asm { fwait };
            #if defined(__clang__) && defined(_MSC_VER)
            {
                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                int __neverd_seh_state[16];
                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4037DD;
            #endif
            __try {
                if ((int32_t)stack_storage->var_m24 & 1) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4037CF */
                stack_storage->var_m20 = stack_storage->var_m20 + 2;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_4037DD;
                #endif
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
L_4037DD:
            __asm { fwait };
            goto L_4037EA;
        } __finally {
            /* finally handler @ 0x403805 */
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
        }
    } else {
        stack_storage->var_m20 = stack_storage->var_m20 + 100;
        goto L_403818;
L_4037EA:
        ;
L_403818:
        ;
        if ((int32_t)stack_storage->var_m20 != 8) {
            t79_483 = (int32_t)stack_storage->var_m20;
            *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_483;
            *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2400];
            sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2400] /* "failed, count = %d\n" */, t79_483);
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2420];
            sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2420] /* "succeeded\n" */, 0);
        }
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2432];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2432] /* "    test50..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 1;
    stack_storage->var_m7C = stack_storage->var_m30;
    if (stack_storage->var_m7C) {
        if (stack_storage->var_m7C != 1) {
            goto L_4038E2;
        }
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4038D6;
        #endif
        __try {
            __asm { fwait };
            __try {
                if ((int32_t)stack_storage->var_m24 & 1) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4038A8 */
                stack_storage->var_m20 = stack_storage->var_m20 + 2;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 4;
            __asm { fwait };
            goto L_4038C3;
        } __finally {
            /* finally handler @ 0x4038CA */
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_4038D6;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } else {
        stack_storage->var_m20 = stack_storage->var_m20 + 100;
L_4038C3:
        ;
L_4038D6:
        ;
L_4038E2:
        ;
        if ((int32_t)stack_storage->var_m20 != 0xC) {
            t79_495 = (int32_t)stack_storage->var_m20;
            *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_495;
            *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2448];
            sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2448] /* "failed, count = %d\n" */, t79_495);
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2468];
            sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2468] /* "succeeded\n" */, 0);
        }
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2480];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2480] /* "    test51..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mB4 = 1;
        t79_496 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_496;
        v429 = sub_401530(t79_496);
        if (v429 == (int32_t)stack_storage->var_m20) {
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
        } else {
            stack_storage->var_m20 = stack_storage->var_m20 + 100;
        }
        __asm { fwait };
        stack_storage->var_mB4 = 0;
    } __finally {
        /* finally handler @ 0x40396E */
        if (stack_storage->var_mB4 == 0) {
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 8) {
        t79_501 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_501;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2496];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2496] /* "failed, count = %d\n" */, t79_501);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2516];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2516] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2528];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2528] /* "    test52..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mB8 = 1;
        stack_storage->var_m24 = 0;
        while (1) {
            if (stack_storage->var_m24 < 10) {
                t79_503 = (int32_t)stack_storage->var_m24;
                *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_503;
                v435 = sub_401530(t79_503);
                if (v435 == (int32_t)stack_storage->var_m24) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 3;
                    __asm { fwait };
                    stack_storage->var_mB8 = 0;
                    __leave;
                }
            } else {
                __asm { fwait };
                stack_storage->var_mB8 = 0;
                __leave;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 100;
            stack_storage->var_m24 = stack_storage->var_m24 + 1;
        }
    } __finally {
        /* finally handler @ 0x403A25 */
        if (stack_storage->var_mB8 == 0) {
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 8) {
        t79_509 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_509;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2544];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2544] /* "failed, count = %d\n" */, t79_509);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2564];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2564] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2576];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2576] /* "    test53..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mC0 = 1;
        stack_storage->var_mBC = stack_storage->var_m30;
        if (stack_storage->var_mBC == 1) {
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
        } else {
            stack_storage->var_m20 = stack_storage->var_m20 + 100;
        }
        __asm { fwait };
        stack_storage->var_mC0 = 0;
    } __finally {
        /* finally handler @ 0x403AC7 */
        if (stack_storage->var_mC0 == 0) {
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 8) {
        t79_515 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_515;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2592];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2592] /* "failed, count = %d\n" */, t79_515);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2612];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2612] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2624];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2624] /* "    test54..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mC8 = 1;
        __asm { fwait };
        __try {
            stack_storage->var_mC4 = 1;
            t79_516 = (int32_t)stack_storage->var_m20;
            *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_516;
            v448 = sub_401530(t79_516);
            if (v448 == (int32_t)stack_storage->var_m20) {
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
            } else {
                stack_storage->var_m20 = stack_storage->var_m20 + 100;
            }
            __asm { fwait };
            stack_storage->var_mC4 = 0;
        } __finally {
            /* finally handler @ 0x403B78 */
            if (stack_storage->var_mC4 == 0) {
                stack_storage->var_m20 = stack_storage->var_m20 + 5;
            }
        }
        t79_520 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_520;
        v450 = sub_401530(t79_520);
        if (v450 == (int32_t)stack_storage->var_m20) {
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
        } else {
            stack_storage->var_m20 = stack_storage->var_m20 + 100;
        }
        __asm { fwait };
        stack_storage->var_mC8 = 0;
    } __finally {
        /* finally handler @ 0x403BCB */
        if (stack_storage->var_mC8 == 0) {
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 0x10) {
        t79_525 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_525;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2640];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2640] /* "failed, count = %d\n" */, t79_525);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2660];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2660] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2672];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2672] /* "    test55..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mD0 = 1;
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403C91;
        #endif
        __try {
            stack_storage->var_mCC = 1;
            t79_526 = (int32_t)stack_storage->var_m20;
            *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_526;
            v456 = sub_401530(t79_526);
            if (v456 == (int32_t)stack_storage->var_m20) {
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
            } else {
                stack_storage->var_m20 = stack_storage->var_m20 + 100;
            }
            __asm { fwait };
            stack_storage->var_mCC = 0;
        } __finally {
            /* finally handler @ 0x403C7C */
            if (stack_storage->var_mCC == 0) {
                stack_storage->var_m20 = stack_storage->var_m20 + 5;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_403C91;
                #endif
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
        stack_storage->var_m20 = stack_storage->var_m20 + 100;
        while (1) {
            __asm { fwait };
            stack_storage->var_mD0 = 0;
            __leave;
L_403C91:
            __asm { fwait };
        }
    } __finally {
        /* finally handler @ 0x403CBE */
        if (stack_storage->var_mD0 == 0) {
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 0xD) {
        t79_545 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_545;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2688];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2688] /* "failed, count = %d\n" */, t79_545);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2708];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2708] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2720];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2720] /* "    test56..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
        *(uint32_t *)&stack_storage->var_m138 = 0;
        stack_storage->var_m13C = 0;
        stack_storage->var_m140 = 0xC0000095;
        _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m20) {
        __asm { fwait };
        __try {
            stack_storage->var_mD4 = 1;
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            __asm { fwait };
            stack_storage->var_mD4 = 0;
        } __finally {
            /* finally handler @ 0x403D73 */
            if (stack_storage->var_mD4 == 0) {
                stack_storage->var_m20 = stack_storage->var_m20 + 5;
            }
        }
    }
    if ((int32_t)stack_storage->var_m20 != 9) {
        t79_555 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_555;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2736];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2736] /* "failed, count = %d\n" */, t79_555);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2756];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2756] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2768];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2768] /* "    test57..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mD8 = 1;
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
        stack_storage->var_mD8 = 0;
    } __finally {
        /* finally handler @ 0x403DFB */
        if (stack_storage->var_mD8 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_mDC = 1;
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
                stack_storage->var_mDC = 0;
            } __finally {
                /* finally handler @ 0x403E38 */
                if (stack_storage->var_mDC == 0) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }
    if ((int32_t)stack_storage->var_m20 != 9) {
        t79_558 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_558;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2784];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2784] /* "failed, count = %d\n" */, t79_558);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2804];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2804] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2816];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2816] /* "    test58..." */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2832];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2832] /* "skipped\n" */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2844];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2844] /* "    test59..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
        *(uint32_t *)&stack_storage->var_m138 = 0;
        stack_storage->var_m13C = 0;
        stack_storage->var_m140 = 0xC0000095;
        _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        __asm { fwait };
    } __except ((int32_t)stack_storage->var_m20) {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            stack_storage->var_m140 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
            __asm { fwait };
        } __except (stack_storage->var_m20 - 3) {
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 9) {
        t79_571 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_571;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2860];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2860] /* "failed, count = %d\n" */, t79_571);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2880];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2880] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2892];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2892] /* "    test60..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            __asm { fwait };
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
        *(uint32_t *)&stack_storage->var_m138 = 0;
        stack_storage->var_m13C = 0;
        stack_storage->var_m140 = 0xC0000095;
        _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 3;
    }
    if ((int32_t)stack_storage->var_m20 != 3) {
        t79_577 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_577;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2908];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2908] /* "failed, count = %d\n" */, t79_577);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2928];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2928] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2940];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2940] /* "    test61..." */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2956];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2956] /* "skipped\n" */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2968];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2968] /* "    test62..." */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
    *(uint32_t *)&stack_storage->var_m138 = 0;
    stack_storage->var_m13C = (uintptr_t)&stack_storage->var_m34;
    _controlfp_s((uint32_t *)&stack_storage->var_m34, 0, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0x8001F;
    t79_579 = stack_storage->var_m34;
    *(int32_t *)&stack_storage->var_m138 = t79_579 & 0xFFFFFFFB;
    stack_storage->var_m13C = (uintptr_t)&stack_storage->var_m34;
    _controlfp_s((uint32_t *)&stack_storage->var_m34, t79_579 & 0xFFFFFFFB, 0x8001F);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        t184 = 0x7E444ECD0D33972B;
        stack_storage->var_m138 = t184;
        v525 = __builtin_bit_cast(unsigned _BitInt(80), (long double)(sub_401540((int32_t)t184, (int32_t)((uint64_t)t184 >> 32))));
        *(uint64_t *)&stack_storage->var_mE4 = __builtin_bit_cast(uint64_t, (double)(neverd_x87_narrow64(__builtin_bit_cast(long double, (unsigned _BitInt(80))(v525)))));
        __asm { fwait };
        __try {
            t184_2 = 0x3FF0000000000000;
            stack_storage->var_m138 = t184_2;
            v526 = __builtin_bit_cast(unsigned _BitInt(80), (long double)(sub_401540((int32_t)t184_2, (int32_t)((uint64_t)t184_2 >> 32))));
            *(uint64_t *)&stack_storage->var_mE4 = __builtin_bit_cast(uint64_t, (double)(neverd_x87_narrow64(__builtin_bit_cast(long double, (unsigned _BitInt(80))(v526)))));
            __asm { fwait };
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    if ((int32_t)stack_storage->var_m20 != 1) {
        t79_586 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_586;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[2984];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[2984] /* "failed, count = %d\n" */, t79_586);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3004];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3004] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0x8001F;
    t79_587 = stack_storage->var_m34;
    *(int32_t *)&stack_storage->var_m138 = t79_587;
    stack_storage->var_m13C = (uintptr_t)&stack_storage->var_m34;
    _controlfp_s((uint32_t *)&stack_storage->var_m34, t79_587, 0x8001F);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3016];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3016] /* "    test63..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404156 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }
    if ((int32_t)stack_storage->var_m20 != 10) {
        t79_594 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_594;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3032];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3032] /* "failed, count = %d\n" */, t79_594);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3052];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3052] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3064];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3064] /* "    test64..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            stack_storage->var_m140 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404209 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }
    if ((int32_t)stack_storage->var_m20 != 10) {
        t79_600 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_600;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3080];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3080] /* "failed, count = %d\n" */, t79_600);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3100];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3100] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3112];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3112] /* "    test65..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4042AA */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_604 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_606 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_604 + t79_606;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }
    if ((int32_t)stack_storage->var_m20 != 10) {
        t79_612 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_612;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3128];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3128] /* "failed, count = %d\n" */, t79_612);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3148];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3148] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3160];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3160] /* "    test66..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_615 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_617 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_615 + t79_617;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404369 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_622 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_624 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_622 + t79_624;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }
    if ((int32_t)stack_storage->var_m20 != 10) {
        t79_630 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_630;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3176];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3176] /* "failed, count = %d\n" */, t79_630);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3196];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3196] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3208];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3208] /* "    test67..." */, 0);
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t79_632 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_634 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_632 + t79_634;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40440F */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40442D */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_638 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_640 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_638 + t79_640;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_647 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_647;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3224];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3224] /* "failed, count = %d\n" */, t79_647);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3244];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3244] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3256];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3256] /* "    test68..." */, 0);
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            stack_storage->var_m140 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044DD */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4044FB */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (__typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))*)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_654 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_654;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3272];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3272] /* "failed, count = %d\n" */, t79_654);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3292];
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3292] /* "succeeded\n" */, 0);
    }
    sub_4053F0();
    sub_4065D0();
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40B000_bytes.b[3304];
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3304] /* "End of exception test\n" */, 0);
    return 0;
}

/* neverd.entry: 0x4045A0 */
int32_t sub_4045A0(int32_t arg0, int32_t arg1) {
    return (uint32_t)({ uint32_t neverd_atomic_value = (uint32_t)(uintptr_t)(arg1); __asm__ __volatile__("lock xaddl %0, (%1)" : "+r"(neverd_atomic_value) : "r"((uint32_t)(uintptr_t)((uint32_t)arg0)) : "memory", "cc"); neverd_atomic_value; }) + (uint32_t)arg1;
}

/* neverd.entry: 0x4045C0 */
int32_t sub_4045C0(void);

/* neverd.entry: 0x4045D0 */
int32_t sub_4045D0(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

/* neverd.entry: 0x404600 */
int32_t sub_404600(int32_t arg0, int32_t arg1) {if (!arg0) ExitProcess(49); int n = printf("%s",(const char*)arg0); fflush(0); return n;}

/* neverd.entry: 0x404640 */
int32_t sub_404640(void) {
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3328] /* "filter entered..." */, 0);
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404660 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404660, 0x40474B)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409DA0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404676, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x4046F1, handler=0x40471B
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4046BD
 * registration.state_store[0]: store=0x404686, end=0x40468D, level=0, width=4
 * registration.state_store[1]: store=0x40468D, end=0x404694, level=1, width=4
 * registration.state_store[2]: store=0x4046A8, end=0x4046AF, level=0, width=4
 * registration.state_store[3]: store=0x4046E8, end=0x4046EF, level=-1, width=4
 * registration.state_store[4]: store=0x404733, end=0x40473A, level=-1, width=4
 */
void sub_404660(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t t18_11;
    uint32_t t18_2;
    uint32_t t18_23;
    uint32_t t18_8;

    __try {
        __try {
            var_m24 = 1;
            t18_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_2 + 1;
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x4046BD */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 1) {
                    t18_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_11 + 1;
                } else {
                    t18_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_8 + 1;
                }
            }
        }
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 1) ? (sub_404640()) : (EXCEPTION_CONTINUE_SEARCH)) {
        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 2) {
            t18_23 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_23 + 1;
        }
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404750 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404750, 0x404836)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409D88, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404766, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x4047E5, handler=0x40480E
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4047AD
 * registration.state_store[0]: store=0x404776, end=0x40477D, level=0, width=4
 * registration.state_store[1]: store=0x40477D, end=0x404784, level=1, width=4
 * registration.state_store[2]: store=0x404798, end=0x40479F, level=0, width=4
 * registration.state_store[3]: store=0x4047C3, end=0x4047CA, level=-1, width=4
 * registration.state_store[4]: store=0x4047DC, end=0x4047E3, level=-1, width=4
 * registration.state_store[5]: store=0x40481E, end=0x404825, level=-1, width=4
 */
void sub_404750(void* arg0, void* arg1) {
    uint32_t var_m24;
    uint32_t t18_19;
    uint32_t t18_2;
    uint32_t t18_9;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404825;
        #endif
        __try {
            var_m24 = 1;
            t18_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_2 + 1;
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x4047AD */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 2) {
                    sub_404640();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404825;
                    #endif
                }
                t18_9 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_9 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 2), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 2) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        t18_19 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(uint32_t *)((uint32_t)((uintptr_t)arg1)) = t18_19 + 1;
    }
L_404825:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404840 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404840, 0x404987)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409E30, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404856, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404935, handler=0x40495F
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404901
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x4048AB
 * registration.state_store[0]: store=0x404866, end=0x40486D, level=0, width=4
 * registration.state_store[1]: store=0x40486D, end=0x404874, level=1, width=4
 * registration.state_store[2]: store=0x40487B, end=0x404882, level=2, width=4
 * registration.state_store[3]: store=0x404896, end=0x40489D, level=1, width=4
 * registration.state_store[4]: store=0x4048EC, end=0x4048F3, level=0, width=4
 * registration.state_store[5]: store=0x40492C, end=0x404933, level=-1, width=4
 * registration.state_store[6]: store=0x40496F, end=0x404976, level=-1, width=4
 */
void sub_404840(void* arg0, void* arg1) {
    uint32_t var_m28;
    uint32_t var_m24;
    uint32_t t21_13;
    uint32_t t21_19;
    uint32_t t21_2;
    uint32_t t21_22;
    uint32_t t21_32;
    uint32_t t21_8;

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
                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4048D7;
            #endif
            __try {
                var_m24 = 1;
                t21_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_2 + 1;
                var_m24 = 0;
            } __finally {
                /* finally handler @ 0x4048AB */
                if (var_m24) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 3) {
                        t21_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_8 + 3;
                        #if defined(__clang__) && defined(_MSC_VER)
                        __neverd_seh_restore(__neverd_seh_state, 1);
                        #else
                        goto L_4048D7;
                        #endif
                    }
                    t21_13 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_13 + 1;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
            var_m28 = 0;
        } __finally {
            /* finally handler @ 0x404901 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_cleaned) {
                __neverd_seh_cleaned = 1;
            #endif
            if (var_m28) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 6) {
                    t21_22 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_22 + 1;
                } else {
                    t21_19 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_19 + 3;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 3), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 3) ? (sub_404640()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t21_32 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_32 + 1;
        goto L_404976;
    }
    goto L_404976;
L_4048D7:
    ;
L_404976:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404990 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404990, 0x404ADC)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409E08, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4049A6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404A8B, handler=0x404AB4
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404A51
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x4049FB
 * registration.state_store[0]: store=0x4049B6, end=0x4049BD, level=0, width=4
 * registration.state_store[1]: store=0x4049BD, end=0x4049C4, level=1, width=4
 * registration.state_store[2]: store=0x4049CB, end=0x4049D2, level=2, width=4
 * registration.state_store[3]: store=0x4049E6, end=0x4049ED, level=1, width=4
 * registration.state_store[4]: store=0x404A3C, end=0x404A43, level=0, width=4
 * registration.state_store[5]: store=0x404A82, end=0x404A89, level=-1, width=4
 * registration.state_store[6]: store=0x404AC4, end=0x404ACB, level=-1, width=4
 */
void sub_404990(void* arg0, void* arg1) {
    uint32_t var_m28;
    uint32_t var_m24;
    uint32_t t21_13;
    uint32_t t21_19;
    uint32_t t21_2;
    uint32_t t21_22;
    uint32_t t21_32;
    uint32_t t21_8;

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
                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404A27;
            #endif
            __try {
                var_m24 = 1;
                t21_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_2 + 1;
                var_m24 = 0;
            } __finally {
                /* finally handler @ 0x4049FB */
                if (var_m24) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 4) {
                        t21_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_8 + 4;
                        #if defined(__clang__) && defined(_MSC_VER)
                        __neverd_seh_restore(__neverd_seh_state, 1);
                        #else
                        goto L_404A27;
                        #endif
                    }
                    t21_13 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_13 + 1;
                }
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
            var_m28 = 0;
        } __finally {
            /* finally handler @ 0x404A51 */
            #if defined(__clang__) && defined(_MSC_VER)
            if (!__neverd_seh_cleaned) {
                __neverd_seh_cleaned = 1;
            #endif
            if (var_m28) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 8) {
                    t21_22 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_22 + 1;
                } else {
                    t21_19 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_19 + 4;
                    sub_404640();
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
        t21_32 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_32 + 1;
        goto L_404ACB;
    }
    goto L_404ACB;
L_404A27:
    ;
L_404ACB:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404AE0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404AE0, 0x404C1D)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409DE0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404AF6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404BCB, handler=0x404BF5
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404B8B
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404B4B
 * registration.state_store[0]: store=0x404B06, end=0x404B0D, level=0, width=4
 * registration.state_store[1]: store=0x404B0D, end=0x404B14, level=1, width=4
 * registration.state_store[2]: store=0x404B1B, end=0x404B22, level=2, width=4
 * registration.state_store[3]: store=0x404B36, end=0x404B3D, level=1, width=4
 * registration.state_store[4]: store=0x404B76, end=0x404B7D, level=0, width=4
 * registration.state_store[5]: store=0x404BA9, end=0x404BB0, level=-1, width=4
 * registration.state_store[6]: store=0x404BC2, end=0x404BC9, level=-1, width=4
 * registration.state_store[7]: store=0x404C05, end=0x404C0C, level=-1, width=4
 */
void sub_404AE0(void* arg0, void* arg1) {
    uint32_t var_m28;
    uint32_t var_m24;
    uint32_t t19_11;
    uint32_t t19_17;
    uint32_t t19_2;
    uint32_t t19_21;
    uint32_t t19_31;
    uint32_t t19_8;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404C0C;
        #endif
        __try {
            var_m28 = 1;
            __try {
                var_m24 = 1;
                t19_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_2 + 1;
                var_m24 = 0;
            } __finally {
                /* finally handler @ 0x404B4B */
                if (var_m24) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 5) {
                        t19_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_11 + 1;
                    } else {
                        t19_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_8 + 5;
                    }
                }
            }
            var_m28 = 0;
        } __finally {
            /* finally handler @ 0x404B8B */
            if (var_m28) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 10) {
                    t19_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = t19_17 + 5;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404C0C;
                    #endif
                }
                t19_21 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(uint32_t *)((uint32_t)((uintptr_t)arg1)) = t19_21 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 5), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 5) ? (sub_404640()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t19_31 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_31 + 1;
    }
L_404C0C:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404C20 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404C20, 0x404D61)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409DB8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404C36, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404D10, handler=0x404D39
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404CCB
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404C8B
 * registration.state_store[0]: store=0x404C46, end=0x404C4D, level=0, width=4
 * registration.state_store[1]: store=0x404C4D, end=0x404C54, level=1, width=4
 * registration.state_store[2]: store=0x404C5B, end=0x404C62, level=2, width=4
 * registration.state_store[3]: store=0x404C76, end=0x404C7D, level=1, width=4
 * registration.state_store[4]: store=0x404CB6, end=0x404CBD, level=0, width=4
 * registration.state_store[5]: store=0x404CEE, end=0x404CF5, level=-1, width=4
 * registration.state_store[6]: store=0x404D07, end=0x404D0E, level=-1, width=4
 * registration.state_store[7]: store=0x404D49, end=0x404D50, level=-1, width=4
 */
void sub_404C20(void* arg0, void* arg1) {
    uint32_t var_m28;
    uint32_t var_m24;
    uint32_t t19_11;
    uint32_t t19_17;
    uint32_t t19_2;
    uint32_t t19_21;
    uint32_t t19_31;
    uint32_t t19_8;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404D50;
        #endif
        __try {
            var_m28 = 1;
            __try {
                var_m24 = 1;
                t19_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_2 + 1;
                var_m24 = 0;
            } __finally {
                /* finally handler @ 0x404C8B */
                if (var_m24) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 6) {
                        t19_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_11 + 1;
                    } else {
                        t19_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_8 + 6;
                    }
                }
            }
            var_m28 = 0;
        } __finally {
            /* finally handler @ 0x404CCB */
            if (var_m28) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0xC) {
                    t19_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_17 + 6;
                    sub_404640();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404D50;
                    #endif
                }
                t19_21 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(uint32_t *)((uint32_t)((uintptr_t)arg1)) = t19_21 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 6), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 6) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        t19_31 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_31 + 1;
    }
L_404D50:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404D70 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404D70, 0x404F0A)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409EE8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404D86, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404EB8, handler=0x404EE2
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404E78
 * registration.scope[2]: except, enclosing=1, filter=0x404E23, handler=0x404E4C
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x404DE2
 * registration.state_store[0]: store=0x404D96, end=0x404D9D, level=0, width=4
 * registration.state_store[1]: store=0x404D9D, end=0x404DA4, level=1, width=4
 * registration.state_store[2]: store=0x404DAB, end=0x404DB2, level=2, width=4
 * registration.state_store[3]: store=0x404DB2, end=0x404DB9, level=3, width=4
 * registration.state_store[4]: store=0x404DCD, end=0x404DD4, level=2, width=4
 * registration.state_store[5]: store=0x404E1A, end=0x404E21, level=1, width=4
 * registration.state_store[6]: store=0x404E5C, end=0x404E63, level=1, width=4
 * registration.state_store[7]: store=0x404E63, end=0x404E6A, level=0, width=4
 * registration.state_store[8]: store=0x404E96, end=0x404E9D, level=-1, width=4
 * registration.state_store[9]: store=0x404EAF, end=0x404EB6, level=-1, width=4
 * registration.state_store[10]: store=0x404EF2, end=0x404EF9, level=-1, width=4
 */
void sub_404D70(void* arg0, void* arg1) {
    uint32_t var_m2C;
    uint32_t var_m28;
    uint32_t t20_11;
    uint32_t t20_14;
    uint32_t t20_2;
    uint32_t t20_24;
    uint32_t t20_30;
    uint32_t t20_34;
    uint32_t t20_44;
    uint32_t t20_8;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404EF9;
        #endif
        __try {
            var_m2C = 1;
            __try {
                __try {
                    var_m28 = 1;
                    t20_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_2 + 1;
                    var_m28 = 0;
                } __finally {
                    /* finally handler @ 0x404DE2 */
                    if (var_m28) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 7) {
                            t20_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_14 + 10;
                        } else {
                            t20_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_8 + 7;
                            t20_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_11 + 1;
                        }
                    }
                }
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 7), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 7) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
                t20_24 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_24 + 1;
            }
            var_m2C = 0;
        } __finally {
            /* finally handler @ 0x404E78 */
            if (var_m2C) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) {
                    t20_30 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_30 + 7;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404EF9;
                    #endif
                }
                t20_34 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_34 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 7), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) ? (sub_404640()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t20_44 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_44 + 1;
    }
L_404EF9:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404F10 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404F10, 0x4050AE)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409EB8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404F26, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x40505D, handler=0x405086
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x405018
 * registration.scope[2]: except, enclosing=1, filter=0x404FC3, handler=0x404FEC
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x404F82
 * registration.state_store[0]: store=0x404F36, end=0x404F3D, level=0, width=4
 * registration.state_store[1]: store=0x404F3D, end=0x404F44, level=1, width=4
 * registration.state_store[2]: store=0x404F4B, end=0x404F52, level=2, width=4
 * registration.state_store[3]: store=0x404F52, end=0x404F59, level=3, width=4
 * registration.state_store[4]: store=0x404F6D, end=0x404F74, level=2, width=4
 * registration.state_store[5]: store=0x404FBA, end=0x404FC1, level=1, width=4
 * registration.state_store[6]: store=0x404FFC, end=0x405003, level=1, width=4
 * registration.state_store[7]: store=0x405003, end=0x40500A, level=0, width=4
 * registration.state_store[8]: store=0x40503B, end=0x405042, level=-1, width=4
 * registration.state_store[9]: store=0x405054, end=0x40505B, level=-1, width=4
 * registration.state_store[10]: store=0x405096, end=0x40509D, level=-1, width=4
 */
void sub_404F10(void* arg0, void* arg1) {
    uint32_t var_m2C;
    uint32_t var_m28;
    uint32_t t20_11;
    uint32_t t20_14;
    uint32_t t20_2;
    uint32_t t20_24;
    uint32_t t20_30;
    uint32_t t20_34;
    uint32_t t20_44;
    uint32_t t20_8;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40509D;
        #endif
        __try {
            var_m2C = 1;
            __try {
                __try {
                    var_m28 = 1;
                    t20_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_2 + 1;
                    var_m28 = 0;
                } __finally {
                    /* finally handler @ 0x404F82 */
                    if (var_m28) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 8) {
                            t20_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_14 + 10;
                        } else {
                            t20_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_8 + 8;
                            t20_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_11 + 1;
                        }
                    }
                }
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 8), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 8) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
                t20_24 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_24 + 1;
            }
            var_m2C = 0;
        } __finally {
            /* finally handler @ 0x405018 */
            if (var_m2C) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x20) {
                    t20_30 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_30 + 8;
                    sub_404640();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_40509D;
                    #endif
                }
                t20_34 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_34 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 8), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x20) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        t20_44 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_44 + 1;
    }
L_40509D:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4050B0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4050B0, 0x40524A)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409E88, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4050C6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x4051F9, handler=0x405222
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4051B9
 * registration.scope[2]: except, enclosing=1, filter=0x405163, handler=0x40518D
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x405122
 * registration.state_store[0]: store=0x4050D6, end=0x4050DD, level=0, width=4
 * registration.state_store[1]: store=0x4050DD, end=0x4050E4, level=1, width=4
 * registration.state_store[2]: store=0x4050EB, end=0x4050F2, level=2, width=4
 * registration.state_store[3]: store=0x4050F2, end=0x4050F9, level=3, width=4
 * registration.state_store[4]: store=0x40510D, end=0x405114, level=2, width=4
 * registration.state_store[5]: store=0x40515A, end=0x405161, level=1, width=4
 * registration.state_store[6]: store=0x40519D, end=0x4051A4, level=1, width=4
 * registration.state_store[7]: store=0x4051A4, end=0x4051AB, level=0, width=4
 * registration.state_store[8]: store=0x4051D7, end=0x4051DE, level=-1, width=4
 * registration.state_store[9]: store=0x4051F0, end=0x4051F7, level=-1, width=4
 * registration.state_store[10]: store=0x405232, end=0x405239, level=-1, width=4
 */
void sub_4050B0(void* arg0, void* arg1) {
    uint32_t var_m2C;
    uint32_t var_m28;
    uint32_t t20_11;
    uint32_t t20_14;
    uint32_t t20_2;
    uint32_t t20_24;
    uint32_t t20_30;
    uint32_t t20_34;
    uint32_t t20_44;
    uint32_t t20_8;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_405239;
        #endif
        __try {
            var_m2C = 1;
            __try {
                __try {
                    var_m28 = 1;
                    t20_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_2 + 1;
                    var_m28 = 0;
                } __finally {
                    /* finally handler @ 0x405122 */
                    if (var_m28) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 9) {
                            t20_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_14 + 10;
                        } else {
                            t20_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_8 + 9;
                            t20_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_11 + 1;
                        }
                    }
                }
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 9), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 9) ? (sub_404640()) : (EXCEPTION_CONTINUE_SEARCH)) {
                t20_24 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_24 + 1;
            }
            var_m2C = 0;
        } __finally {
            /* finally handler @ 0x4051B9 */
            if (var_m2C) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x24) {
                    t20_30 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_30 + 9;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_405239;
                    #endif
                }
                t20_34 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_34 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 9), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x24) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        t20_44 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_44 + 1;
    }
L_405239:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405250 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405250, 0x4053EE)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409E58, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405266, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x40539D, handler=0x4053C6
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40535D
 * registration.scope[2]: except, enclosing=1, filter=0x405308, handler=0x405331
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x4052C2
 * registration.state_store[0]: store=0x405276, end=0x40527D, level=0, width=4
 * registration.state_store[1]: store=0x40527D, end=0x405284, level=1, width=4
 * registration.state_store[2]: store=0x40528B, end=0x405292, level=2, width=4
 * registration.state_store[3]: store=0x405292, end=0x405299, level=3, width=4
 * registration.state_store[4]: store=0x4052AD, end=0x4052B4, level=2, width=4
 * registration.state_store[5]: store=0x4052FF, end=0x405306, level=1, width=4
 * registration.state_store[6]: store=0x405341, end=0x405348, level=1, width=4
 * registration.state_store[7]: store=0x405348, end=0x40534F, level=0, width=4
 * registration.state_store[8]: store=0x40537B, end=0x405382, level=-1, width=4
 * registration.state_store[9]: store=0x405394, end=0x40539B, level=-1, width=4
 * registration.state_store[10]: store=0x4053D6, end=0x4053DD, level=-1, width=4
 */
void sub_405250(void* arg0, void* arg1) {
    uint32_t var_m2C;
    uint32_t var_m28;
    uint32_t t20_11;
    uint32_t t20_14;
    uint32_t t20_2;
    uint32_t t20_24;
    uint32_t t20_30;
    uint32_t t20_34;
    uint32_t t20_44;
    uint32_t t20_8;

    __try {
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4053DD;
        #endif
        __try {
            var_m2C = 1;
            __try {
                __try {
                    var_m28 = 1;
                    t20_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                    *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_2 + 1;
                    var_m28 = 0;
                } __finally {
                    /* finally handler @ 0x4052C2 */
                    if (var_m28) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 10) {
                            t20_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_14 + 10;
                        } else {
                            t20_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_8 + 10;
                            sub_404640();
                            t20_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_11 + 1;
                        }
                    }
                }
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 10), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 10) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
                t20_24 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_24 + 1;
            }
            var_m2C = 0;
        } __finally {
            /* finally handler @ 0x40535D */
            if (var_m2C) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x28) {
                    t20_30 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_30 + 10;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_4053DD;
                    #endif
                }
                t20_34 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_34 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 10), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x28) ? (EXCEPTION_EXECUTE_HANDLER) : (EXCEPTION_CONTINUE_SEARCH)) {
        t20_44 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_44 + 1;
    }
L_4053DD:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4053F0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4053F0, 0x4058D4)
 * highir.structured_regions=10, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409F18, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405406, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x405451, handler=0x405457
 * registration.scope[1]: except, enclosing=-1, filter=0x4054C8, handler=0x4054CE
 * registration.scope[2]: except, enclosing=-1, filter=0x40553F, handler=0x405545
 * registration.scope[3]: except, enclosing=-1, filter=0x4055B6, handler=0x4055BC
 * registration.scope[4]: except, enclosing=-1, filter=0x40562D, handler=0x405633
 * registration.scope[5]: except, enclosing=-1, filter=0x4056A4, handler=0x4056AA
 * registration.scope[6]: except, enclosing=-1, filter=0x40571B, handler=0x405721
 * registration.scope[7]: except, enclosing=-1, filter=0x405792, handler=0x405798
 * registration.scope[8]: except, enclosing=-1, filter=0x405809, handler=0x40580F
 * registration.scope[9]: except, enclosing=-1, filter=0x405880, handler=0x405886
 * registration.state_store[0]: store=0x405431, end=0x405438, level=0, width=4
 * registration.state_store[1]: store=0x405448, end=0x40544F, level=-1, width=4
 * registration.state_store[2]: store=0x405467, end=0x40546E, level=-1, width=4
 * registration.state_store[3]: store=0x4054A8, end=0x4054AF, level=1, width=4
 * registration.state_store[4]: store=0x4054BF, end=0x4054C6, level=-1, width=4
 * registration.state_store[5]: store=0x4054DE, end=0x4054E5, level=-1, width=4
 * registration.state_store[6]: store=0x40551F, end=0x405526, level=2, width=4
 * registration.state_store[7]: store=0x405536, end=0x40553D, level=-1, width=4
 * registration.state_store[8]: store=0x405555, end=0x40555C, level=-1, width=4
 * registration.state_store[9]: store=0x405596, end=0x40559D, level=3, width=4
 * registration.state_store[10]: store=0x4055AD, end=0x4055B4, level=-1, width=4
 * registration.state_store[11]: store=0x4055CC, end=0x4055D3, level=-1, width=4
 * registration.state_store[12]: store=0x40560D, end=0x405614, level=4, width=4
 * registration.state_store[13]: store=0x405624, end=0x40562B, level=-1, width=4
 * registration.state_store[14]: store=0x405643, end=0x40564A, level=-1, width=4
 * registration.state_store[15]: store=0x405684, end=0x40568B, level=5, width=4
 * registration.state_store[16]: store=0x40569B, end=0x4056A2, level=-1, width=4
 * registration.state_store[17]: store=0x4056BA, end=0x4056C1, level=-1, width=4
 * registration.state_store[18]: store=0x4056FB, end=0x405702, level=6, width=4
 * registration.state_store[19]: store=0x405712, end=0x405719, level=-1, width=4
 * registration.state_store[20]: store=0x405731, end=0x405738, level=-1, width=4
 * registration.state_store[21]: store=0x405772, end=0x405779, level=7, width=4
 * registration.state_store[22]: store=0x405789, end=0x405790, level=-1, width=4
 * registration.state_store[23]: store=0x4057A8, end=0x4057AF, level=-1, width=4
 * registration.state_store[24]: store=0x4057E9, end=0x4057F0, level=8, width=4
 * registration.state_store[25]: store=0x405800, end=0x405807, level=-1, width=4
 * registration.state_store[26]: store=0x40581F, end=0x405826, level=-1, width=4
 * registration.state_store[27]: store=0x405860, end=0x405867, level=9, width=4
 * registration.state_store[28]: store=0x405877, end=0x40587E, level=-1, width=4
 * registration.state_store[29]: store=0x405896, end=0x40589D, level=-1, width=4
 */
int32_t sub_4053F0(void) {
    _Alignas(16) struct frame_4053F0 {
        uint8_t gap0[12];
        uint8_t var_m34[4];
        uint8_t var_m30[12];
        int32_t var_m24;
        int32_t var_m20;
        uint8_t gap24[8];
        int32_t var_m14;
        uint8_t gap30[32];
    } stack_storage;
    int32_t v81;
    int32_t v82;
    int32_t v83;

    stack_storage.var_m24 = 0;
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3348] /* "    test69..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404660((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3364] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 2) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3388] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3408] /* "succeeded\n" */, 0);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3420] /* "    test70..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404750((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3436] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 2) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3460] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3480] /* "succeeded\n" */, 0);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3492] /* "    test71..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404840((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3508] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 9) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3532] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3552] /* "succeeded\n" */, 0);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3564] /* "    test72..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404990((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3580] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0xC) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3604] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3624] /* "succeeded\n" */, 0);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3636] /* "    test73..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404AE0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3652] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0xF) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3676] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3696] /* "succeeded\n" */, 0);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3708] /* "    test74..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404C20((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3724] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0x12) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3748] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3768] /* "succeeded\n" */, 0);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3780] /* "    test75..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404D70((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3796] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0x23) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3820] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3840] /* "succeeded\n" */, 0);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3852] /* "    test76..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404F10((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3868] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0x28) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3892] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3912] /* "succeeded\n" */, 0);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3924] /* "    test77..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_4050B0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3940] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0x2D) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3964] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3984] /* "succeeded\n" */, 0);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[3996] /* "    test78..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_405250((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4012] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 == 0x32) {
        v81 = sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4056] /* "succeeded\n" */, 0);
        v82 = v81;
    } else {
        v83 = sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4036] /* "failed, count = %d\n" */, stack_storage.var_m20);
        v82 = v83;
    }
    return v82;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4058E0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4058E0, 0x4059AE)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x40A020, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4058F6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x405976, handler=0x405993
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40595F
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x405936
 * registration.state_store[0]: store=0x405906, end=0x40590D, level=0, width=4
 * registration.state_store[1]: store=0x40590D, end=0x405914, level=1, width=4
 * registration.state_store[2]: store=0x405914, end=0x40591B, level=2, width=4
 * registration.state_store[3]: store=0x405928, end=0x40592F, level=1, width=4
 * registration.state_store[4]: store=0x405951, end=0x405958, level=0, width=4
 * registration.state_store[5]: store=0x40596D, end=0x405974, level=-1, width=4
 * registration.state_store[6]: store=0x405996, end=0x40599D, level=-1, width=4
 */
void sub_4058E0(void* arg0, void* arg1) {
    uint32_t t17_2;
    uint32_t t17_5;

    __try {
        __try {
            __try {
                t17_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_2 + 1;
            } __finally {
                /* finally handler @ 0x405936 */
                sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4068] /* "finally 1..." */, 0);
                t17_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_5 + 1;
            }
        } __finally {
            /* finally handler @ 0x40595F */
            sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4084] /* "finally 2..." */, 0);
        }
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4100] /* "filter 1..." */, 0), EXCEPTION_CONTINUE_SEARCH) {
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4059B0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4059B0, 0x405A77)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409FB8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4059C6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x405A59
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x405A3E
 * registration.state_store[0]: store=0x4059DD, end=0x4059E4, level=0, width=4
 * registration.state_store[1]: store=0x4059ED, end=0x4059F4, level=1, width=4
 * registration.state_store[2]: store=0x405A30, end=0x405A37, level=0, width=4
 * registration.state_store[3]: store=0x405A4B, end=0x405A52, level=-1, width=4
 */
int32_t sub_4059B0(void) {
    uint32_t var_m20;
    int32_t v2;

    *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[5540]) = 1;
    __try {
        while (1) {
            while (1) {
                if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[5540])) {
                    __try {
                        if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[5540]) != 10) {
                            if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[5540]) != 1) {
                                goto L_405A37;
                            } else {
                                goto L_405A2E;
                            }
                        }
                        var_m20 = 1;
                        goto L_405A12;
                    } __finally {
                        /* finally handler @ 0x405A3E */
                        *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[5540]) = 0;
                    }
                }
                __leave;
L_405A2E:
                ;
            }
L_405A37:
            ;
        }
    } __finally {
        /* finally handler @ 0x405A59 */
        *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[5540]) = 10;
    }
    v2 = 0;
    while (1) {
        return v2;
L_405A12:
        ;
        v2 = var_m20;
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405A80 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405A80, 0x405B10)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409FA0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405A96, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x405AF1
 * registration.scope[1]: except, enclosing=0, filter=0x405ACA, handler=0x405AD0
 * registration.state_store[0]: store=0x405AAD, end=0x405AB4, level=0, width=4
 * registration.state_store[1]: store=0x405AB4, end=0x405ABB, level=1, width=4
 * registration.state_store[2]: store=0x405AC1, end=0x405AC8, level=0, width=4
 * registration.state_store[3]: store=0x405AD3, end=0x405ADA, level=0, width=4
 * registration.state_store[4]: store=0x405ADC, end=0x405AE3, level=0, width=4
 * registration.state_store[5]: store=0x405AE3, end=0x405AEA, level=-1, width=4
 */
void sub_405A80(void* arg0) {
    uint32_t var_m20;
    uint32_t t16_5;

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
        /* finally handler @ 0x405AF1 */
        t16_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t16_5 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405B10 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405B10, 0x405C03)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409FF8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405B26, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x405BE5
 * registration.scope[1]: except, enclosing=0, filter=0x405BBE, handler=0x405BC4
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x405BA8
 * registration.state_store[0]: store=0x405B40, end=0x405B47, level=0, width=4
 * registration.state_store[1]: store=0x405B47, end=0x405B4E, level=1, width=4
 * registration.state_store[2]: store=0x405B57, end=0x405B5E, level=2, width=4
 * registration.state_store[3]: store=0x405B9A, end=0x405BA1, level=1, width=4
 * registration.state_store[4]: store=0x405BB5, end=0x405BBC, level=0, width=4
 * registration.state_store[5]: store=0x405BC7, end=0x405BCE, level=0, width=4
 * registration.state_store[6]: store=0x405BD0, end=0x405BD7, level=0, width=4
 * registration.state_store[7]: store=0x405BD7, end=0x405BDE, level=-1, width=4
 */
int32_t sub_405B10(void) {
    uint32_t var_m20;
    int32_t v1;

    *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[5540]) = 1;
    __try {
        __try {
            while (1) {
                while (1) {
                    if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[5540])) {
                        __try {
                            if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[5540]) != 10) {
                                if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[5540]) != 1) {
                                    goto L_405BA1;
                                } else {
                                    goto L_405B98;
                                }
                            }
                            var_m20 = 1;
                            goto L_405B7C;
                        } __finally {
                            /* finally handler @ 0x405BA8 */
                            *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[5540]) = 0;
                        }
                    }
                    __leave;
L_405B98:
                    ;
                }
L_405BA1:
                ;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x405BE5 */
        *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[5540]) = 10;
    }
    v1 = 0;
    while (1) {
        return v1;
L_405B7C:
        ;
        v1 = var_m20;
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405C10 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405C10, 0x405CE5)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409FD0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405C26, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x405CC0
 * registration.scope[1]: except, enclosing=0, filter=0x405C68, handler=0x405C6E
 * registration.scope[2]: finally, enclosing=0, filter=0x0, handler=0x405C96
 * registration.state_store[0]: store=0x405C3D, end=0x405C44, level=0, width=4
 * registration.state_store[1]: store=0x405C4B, end=0x405C52, level=1, width=4
 * registration.state_store[2]: store=0x405C5F, end=0x405C66, level=0, width=4
 * registration.state_store[3]: store=0x405C71, end=0x405C78, level=2, width=4
 * registration.state_store[4]: store=0x405C88, end=0x405C8F, level=0, width=4
 * registration.state_store[5]: store=0x405CA4, end=0x405CAB, level=0, width=4
 * registration.state_store[6]: store=0x405CAB, end=0x405CB2, level=-1, width=4
 */
void sub_405C10(void* arg0) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t19_11;
    uint32_t t19_2;
    uint32_t t19_7;

    var_m20 = 0;
    __try {
        var_m24 = 1;
        __try {
            t19_2 = *(uint32_t *)var_m20;
            *(int32_t *)var_m20 = t19_2 + 1;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            __try {
                goto L_405C86;
            } __finally {
                /* finally handler @ 0x405C96 */
                t19_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_7 + 1;
            }
        }
        var_m24 = 0;
    } __finally {
        /* finally handler @ 0x405CC0 */
        if (var_m24) {
            t19_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_11 + 1;
        }
    }
    goto L_405CD4;
L_405C86:
    ;
L_405CD4:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405CF0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405CF0, 0x405EC5)
 * highir.structured_regions=6, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x40A078, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405D06, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x405EA1
 * registration.scope[1]: except, enclosing=0, filter=0x405E69, handler=0x405E6F
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x405E3B
 * registration.scope[3]: except, enclosing=2, filter=0x405E02, handler=0x405E08
 * registration.scope[4]: finally, enclosing=3, filter=0x0, handler=0x405DD4
 * registration.scope[5]: except, enclosing=4, filter=0x405D9A, handler=0x405DA0
 * registration.state_store[0]: store=0x405D27, end=0x405D2E, level=0, width=4
 * registration.state_store[1]: store=0x405D2E, end=0x405D35, level=1, width=4
 * registration.state_store[2]: store=0x405D35, end=0x405D3C, level=2, width=4
 * registration.state_store[3]: store=0x405D49, end=0x405D50, level=3, width=4
 * registration.state_store[4]: store=0x405D50, end=0x405D57, level=4, width=4
 * registration.state_store[5]: store=0x405D7D, end=0x405D84, level=5, width=4
 * registration.state_store[6]: store=0x405D91, end=0x405D98, level=4, width=4
 * registration.state_store[7]: store=0x405DA3, end=0x405DAA, level=4, width=4
 * registration.state_store[8]: store=0x405DC6, end=0x405DCD, level=3, width=4
 * registration.state_store[9]: store=0x405DF9, end=0x405E00, level=2, width=4
 * registration.state_store[10]: store=0x405E18, end=0x405E1F, level=2, width=4
 * registration.state_store[11]: store=0x405E21, end=0x405E28, level=2, width=4
 * registration.state_store[12]: store=0x405E2D, end=0x405E34, level=1, width=4
 * registration.state_store[13]: store=0x405E60, end=0x405E67, level=0, width=4
 * registration.state_store[14]: store=0x405E7F, end=0x405E86, level=0, width=4
 * registration.state_store[15]: store=0x405E93, end=0x405E9A, level=-1, width=4
 */
int32_t sub_405CF0(void* arg0) {
    uint32_t var_m24;
    uint32_t var_m20;
    uint32_t t19_12;
    uint32_t t19_15;
    uint32_t t19_19;
    uint32_t t19_22;
    uint32_t t19_25;
    uint32_t t19_29;
    uint32_t t19_32;
    uint32_t t19_35;
    uint32_t t19_6;
    int32_t v4;

    var_m20 = 0;
    *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[5540]) = 1;
    __try {
        __try {
            __try {
                while (1) {
                    while (1) {
                        if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[5540])) {
                            __try {
                                __try {
                                    if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[5540]) != 10) {
                                        __try {
                                            t19_6 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_6 + 1;
                                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                                        }
                                    } else {
                                        var_m24 = 1;
                                        goto L_405D75;
                                    }
                                    if (*(int32_t *)(uintptr_t)(&g_40B000_bytes.b[5540]) == 1) {
                                        goto L_405DC1;
                                    }
                                } __finally {
                                    /* finally handler @ 0x405DD4 */
                                    *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[5540]) = 0;
                                    t19_12 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_12 + 1;
                                    t19_15 = *(uint32_t *)var_m20;
                                    *(int32_t *)var_m20 = t19_15 + 1;
                                }
                            } __except (EXCEPTION_EXECUTE_HANDLER) {
                                t19_19 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_19 + 1;
                                __leave;
                            }
                            continue;
                        }
                        __leave;
                    }
L_405DC1:
                    ;
                }
            } __finally {
                /* finally handler @ 0x405E3B */
                *(uint32_t *)(uintptr_t)(&g_40B000_bytes.b[5540]) = 10;
                t19_22 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_22 + 1;
                t19_25 = *(uint32_t *)var_m20;
                *(int32_t *)var_m20 = t19_25 + 1;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            t19_29 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_29 + 1;
        }
        t19_32 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_32 + 1;
    } __finally {
        /* finally handler @ 0x405EA1 */
        t19_35 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_35 + 1;
    }
    v4 = 1;
    while (1) {
        return v4;
L_405D75:
        ;
        v4 = var_m24;
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405ED0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405ED0, 0x40602C)
 * highir.structured_regions=7, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x40A118, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405EE6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x40600D
 * registration.scope[1]: except, enclosing=0, filter=0x405FE6, handler=0x405FEC
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x405FCF
 * registration.scope[3]: except, enclosing=2, filter=0x405FA8, handler=0x405FAE
 * registration.scope[4]: finally, enclosing=3, filter=0x0, handler=0x405F91
 * registration.scope[5]: except, enclosing=4, filter=0x405F3D, handler=0x405F43
 * registration.scope[6]: finally, enclosing=4, filter=0x0, handler=0x405F6E
 * registration.state_store[0]: store=0x405EFD, end=0x405F04, level=0, width=4
 * registration.state_store[1]: store=0x405F04, end=0x405F0B, level=1, width=4
 * registration.state_store[2]: store=0x405F0B, end=0x405F12, level=2, width=4
 * registration.state_store[3]: store=0x405F12, end=0x405F19, level=3, width=4
 * registration.state_store[4]: store=0x405F19, end=0x405F20, level=4, width=4
 * registration.state_store[5]: store=0x405F20, end=0x405F27, level=5, width=4
 * registration.state_store[6]: store=0x405F34, end=0x405F3B, level=4, width=4
 * registration.state_store[7]: store=0x405F46, end=0x405F4D, level=6, width=4
 * registration.state_store[8]: store=0x405F60, end=0x405F67, level=4, width=4
 * registration.state_store[9]: store=0x405F7C, end=0x405F83, level=4, width=4
 * registration.state_store[10]: store=0x405F83, end=0x405F8A, level=3, width=4
 * registration.state_store[11]: store=0x405F9F, end=0x405FA6, level=2, width=4
 * registration.state_store[12]: store=0x405FB1, end=0x405FB8, level=2, width=4
 * registration.state_store[13]: store=0x405FBA, end=0x405FC1, level=2, width=4
 * registration.state_store[14]: store=0x405FC1, end=0x405FC8, level=1, width=4
 * registration.state_store[15]: store=0x405FDD, end=0x405FE4, level=0, width=4
 * registration.state_store[16]: store=0x405FEF, end=0x405FF6, level=0, width=4
 * registration.state_store[17]: store=0x405FF8, end=0x405FFF, level=0, width=4
 * registration.state_store[18]: store=0x405FFF, end=0x406006, level=-1, width=4
 */
void sub_405ED0(void* arg0) {
    uint32_t var_m20;
    uint32_t t18_10;
    uint32_t t18_14;
    uint32_t t18_18;
    uint32_t t18_2;
    uint32_t t18_7;

    var_m20 = 0;
    __try {
        __try {
            __try {
                __try {
                    __try {
                        __try {
                            t18_2 = *(uint32_t *)var_m20;
                            *(int32_t *)var_m20 = t18_2 + 1;
                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                            __try {
                                goto L_405F5B;
                            } __finally {
                                /* finally handler @ 0x405F6E */
                                t18_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_7 + 1;
                            }
                        }
                    } __finally {
                        /* finally handler @ 0x405F91 */
                        t18_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_10 + 1;
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                }
            } __finally {
                /* finally handler @ 0x405FCF */
                t18_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_14 + 1;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x40600D */
        t18_18 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_18 + 1;
    }
    goto L_40601B;
L_405F5B:
    ;
L_40601B:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406030 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x406030, 0x40629B)
 * highir.structured_regions=7, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x40A0C0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x406046, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x406269
 * registration.scope[1]: except, enclosing=0, filter=0x4061BA, handler=0x4061E3
 * registration.scope[2]: except, enclosing=1, filter=0x40616E, handler=0x406197
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x406144
 * registration.scope[4]: finally, enclosing=3, filter=0x0, handler=0x4060EE
 * registration.scope[5]: finally, enclosing=4, filter=0x0, handler=0x4060C5
 * registration.scope[6]: finally, enclosing=0, filter=0x0, handler=0x406226
 * registration.state_store[0]: store=0x40605D, end=0x406064, level=0, width=4
 * registration.state_store[1]: store=0x40606B, end=0x406072, level=1, width=4
 * registration.state_store[2]: store=0x406072, end=0x406079, level=2, width=4
 * registration.state_store[3]: store=0x406079, end=0x406080, level=3, width=4
 * registration.state_store[4]: store=0x406087, end=0x40608E, level=4, width=4
 * registration.state_store[5]: store=0x4060A2, end=0x4060A9, level=5, width=4
 * registration.state_store[6]: store=0x4060B0, end=0x4060B7, level=4, width=4
 * registration.state_store[7]: store=0x4060D9, end=0x4060E0, level=3, width=4
 * registration.state_store[8]: store=0x40612F, end=0x406136, level=2, width=4
 * registration.state_store[9]: store=0x406165, end=0x40616C, level=1, width=4
 * registration.state_store[10]: store=0x4061A7, end=0x4061AE, level=1, width=4
 * registration.state_store[11]: store=0x4061AE, end=0x4061B5, level=0, width=4
 * registration.state_store[12]: store=0x4061E6, end=0x4061ED, level=6, width=4
 * registration.state_store[13]: store=0x406211, end=0x406218, level=0, width=4
 * registration.state_store[14]: store=0x40624D, end=0x406254, level=0, width=4
 * registration.state_store[15]: store=0x406254, end=0x40625B, level=-1, width=4
 */
void sub_406030(void* arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4062A0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4062A0, 0x40645B)
 * highir.structured_regions=8, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x40A170, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4062B6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x40643C
 * registration.scope[1]: except, enclosing=0, filter=0x406415, handler=0x40641B
 * registration.scope[2]: except, enclosing=1, filter=0x4063FC, handler=0x406402
 * registration.scope[3]: except, enclosing=2, filter=0x4063E3, handler=0x4063E9
 * registration.scope[4]: except, enclosing=3, filter=0x4063B7, handler=0x4063C7
 * registration.scope[5]: except, enclosing=4, filter=0x40638B, handler=0x40639B
 * registration.scope[6]: except, enclosing=5, filter=0x406358, handler=0x40636B
 * registration.scope[7]: except, enclosing=6, filter=0x40631B, handler=0x406345
 * registration.state_store[0]: store=0x4062CD, end=0x4062D4, level=0, width=4
 * registration.state_store[1]: store=0x4062D4, end=0x4062DB, level=1, width=4
 * registration.state_store[2]: store=0x4062DB, end=0x4062E2, level=2, width=4
 * registration.state_store[3]: store=0x4062E2, end=0x4062E9, level=3, width=4
 * registration.state_store[4]: store=0x4062E9, end=0x4062F0, level=4, width=4
 * registration.state_store[5]: store=0x4062F0, end=0x4062F7, level=5, width=4
 * registration.state_store[6]: store=0x4062F7, end=0x4062FE, level=6, width=4
 * registration.state_store[7]: store=0x4062FE, end=0x406305, level=7, width=4
 * registration.state_store[8]: store=0x406312, end=0x406319, level=6, width=4
 * registration.state_store[9]: store=0x406348, end=0x40634F, level=6, width=4
 * registration.state_store[10]: store=0x40634F, end=0x406356, level=5, width=4
 * registration.state_store[11]: store=0x40637B, end=0x406382, level=5, width=4
 * registration.state_store[12]: store=0x406382, end=0x406389, level=4, width=4
 * registration.state_store[13]: store=0x40639E, end=0x4063A5, level=4, width=4
 * registration.state_store[14]: store=0x4063A7, end=0x4063AE, level=4, width=4
 * registration.state_store[15]: store=0x4063AE, end=0x4063B5, level=3, width=4
 * registration.state_store[16]: store=0x4063CA, end=0x4063D1, level=3, width=4
 * registration.state_store[17]: store=0x4063D3, end=0x4063DA, level=3, width=4
 * registration.state_store[18]: store=0x4063DA, end=0x4063E1, level=2, width=4
 * registration.state_store[19]: store=0x4063EC, end=0x4063F3, level=2, width=4
 * registration.state_store[20]: store=0x4063F3, end=0x4063FA, level=1, width=4
 * registration.state_store[21]: store=0x406405, end=0x40640C, level=1, width=4
 * registration.state_store[22]: store=0x40640C, end=0x406413, level=0, width=4
 * registration.state_store[23]: store=0x40641E, end=0x406425, level=0, width=4
 * registration.state_store[24]: store=0x406427, end=0x40642E, level=0, width=4
 * registration.state_store[25]: store=0x40642E, end=0x406435, level=-1, width=4
 */
void sub_4062A0(void* arg0) {
    uint32_t var_m20;
    uint32_t t17_18;
    uint32_t t17_2;
    uint32_t t17_33;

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
                                    t17_2 = *(uint32_t *)var_m20;
                                    *(int32_t *)var_m20 = t17_2 + 1;
                                } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 1) ? (*(int32_t *)var_m20) : (EXCEPTION_CONTINUE_SEARCH)) {
                                }
                            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), EXCEPTION_EXECUTE_HANDLER) {
                                t17_18 = *(uint32_t *)var_m20;
                                *(int32_t *)var_m20 = t17_18 + 2;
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
        /* finally handler @ 0x40643C */
        t17_33 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_33 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406460 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x406460, 0x4065D0)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x40A048, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x406476, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x40657F, handler=0x4065A8
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x406555
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x406516
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x4064ED
 * registration.state_store[0]: store=0x40648D, end=0x406494, level=0, width=4
 * registration.state_store[1]: store=0x406494, end=0x40649B, level=1, width=4
 * registration.state_store[2]: store=0x4064A2, end=0x4064A9, level=2, width=4
 * registration.state_store[3]: store=0x4064BD, end=0x4064C4, level=3, width=4
 * registration.state_store[4]: store=0x4064D8, end=0x4064DF, level=2, width=4
 * registration.state_store[5]: store=0x406501, end=0x406508, level=1, width=4
 * registration.state_store[6]: store=0x406540, end=0x406547, level=0, width=4
 * registration.state_store[7]: store=0x406576, end=0x40657D, level=-1, width=4
 * registration.state_store[8]: store=0x4065B8, end=0x4065BF, level=-1, width=4
 */
void sub_406460(void* arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4065D0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4065D0, 0x4068FC)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x409F90, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4065E6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x406631, handler=0x406644
 * registration.state_store[0]: store=0x406611, end=0x406618, level=0, width=4
 * registration.state_store[1]: store=0x406628, end=0x40662F, level=-1, width=4
 * registration.state_store[2]: store=0x406650, end=0x406657, level=-1, width=4
 */
int32_t sub_4065D0(void) {
    _Alignas(16) struct frame_4065D0 {
        uint8_t gap0[12];
        uint8_t var_m34[4];
        uint8_t var_m30[12];
        int32_t var_m24;
        uint32_t var_m20;
        uint8_t gap24[8];
        int32_t var_m14;
        uint8_t gap30[32];
    } stack_storage;
    int32_t v65;
    int32_t v66;
    int32_t v67;

    stack_storage.var_m24 = 0;
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4112] /* "    test79..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_4058E0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4128] /* "filter 2..." */, 0), EXCEPTION_EXECUTE_HANDLER) {
        stack_storage.var_m20 = stack_storage.var_m20 + 1;
    }
    if ((int32_t)stack_storage.var_m20 != 3) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4148] /* "failed\n" */, 0);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4140] /* "passed\n" */, 0);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4156] /* "    test80..." */, 0);
    if (sub_4059B0()) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4172] /* "failed\n" */, 0);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4180] /* "passed\n" */, 0);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4188] /* "    test81..." */, 0);
    stack_storage.var_m20 = 0;
    sub_405A80((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 1) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4212] /* "passed\n" */, 0);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4204] /* "failed\n" */, 0);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4220] /* "    test82..." */, 0);
    stack_storage.var_m20 = 1;
    sub_406920((uintptr_t)&stack_storage.var_m20, (void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 0) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4244] /* "passed\n" */, 0);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4236] /* "failed\n" */, 0);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4252] /* "    test83..." */, 0);
    if (sub_405B10()) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4268] /* "failed\n" */, 0);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4276] /* "passed\n" */, 0);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4284] /* "    test84..." */, 0);
    stack_storage.var_m20 = 0;
    sub_405C10((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 2) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4308] /* "passed\n" */, 0);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4300] /* "failed\n" */, 0);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4316] /* "    test85..." */, 0);
    stack_storage.var_m20 = 0;
    sub_405CF0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 7) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4340] /* "passed\n" */, 0);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4332] /* "failed\n" */, 0);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4348] /* "    test86..." */, 0);
    stack_storage.var_m20 = 0;
    sub_405ED0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 4) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4376] /* "passed\n" */, 0);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4364] /* "failed %d\n" */, (int32_t)stack_storage.var_m20);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4384] /* "    test87..." */, 0);
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4400] /* "skipped\n" */, 0);
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4412] /* "    test88..." */, 0);
    stack_storage.var_m20 = 0;
    sub_4062A0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 6) {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4440] /* "passed\n" */, 0);
    } else {
        sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4428] /* "failed %d\n" */, (int32_t)stack_storage.var_m20);
    }
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4448] /* "    test89..." */, 0);
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4464] /* "skipped\n" */, 0);
    sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4476] /* "    test90..." */, 0);
    stack_storage.var_m20 = 0;
    sub_406B00((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 0) {
        v65 = sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4504] /* "passed\n" */, 0);
        v66 = v65;
    } else {
        v67 = sub_404600((uint32_t)(uintptr_t)&g_40B000_bytes.b[4492] /* "failed %d\n" */, (int32_t)stack_storage.var_m20);
        v66 = v67;
    }
    return v66;
}

/* neverd.entry: 0x406900 */
_Noreturn void sub_406900(int32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406920 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x406920, 0x406A50)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x407E73, scope_table=0x40A1E0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x406936, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x406A09, handler=0x406A0F
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x406972
 * registration.state_store[0]: store=0x40694D, end=0x406954, level=0, width=4
 * registration.state_store[1]: store=0x406954, end=0x40695B, level=1, width=4
 * registration.state_store[2]: store=0x406961, end=0x406968, level=0, width=4
 * registration.state_store[3]: store=0x406A00, end=0x406A07, level=-1, width=4
 * registration.state_store[4]: store=0x406A12, end=0x406A19, level=-1, width=4
 */
int32_t sub_406920(int32_t arg0, void* arg1) {extern void Test82(long *); Test82((long *)arg0);return 0;}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406A50 */
/* neverd.exception: encoding=x86-cxx-funcinfo, status=complete, personality=__CxxFrameHandler3
 * code=[0x406A50, 0x406AFB)
 * highir.structured_regions=0, fallback_regions=2
 * registration.handler=0x408075, scope_table=0x40A1F8, frame_offset=-12, try_level_offset=-4, entry_level=-1, install=0x406A61, remove=0x0
 * registration.state_store[0]: store=0x406A75, end=0x406A7C, level=0, width=4
 * registration.state_store[1]: store=0x406AAB, end=0x406AAF, level=1, width=1
 * registration.state_store[2]: store=0x406ABB, end=0x406ABF, level=0, width=1
 * registration.state_store[3]: store=0x406ADD, end=0x406AE4, level=-1, width=4
 * cxx.format=fh3, states=2, try_blocks=0, ip_states=0
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x408060
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x408068
 */
int32_t sub_406A50(void);

/* neverd.entry: 0x406B00 */
int32_t sub_406B00(void* arg0) {extern void Test90(long *); Test90((long *)arg0);return 0;}

/* neverd.entry: 0x406B20 */
int32_t sub_406B20(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x406B50 */
int32_t sub_406B50(int32_t arg0);

/* neverd.entry: 0x406B68 */
/* neverd.prototype: windows-user-x86: VOID __stdcall RaiseException(DWORD dwExceptionCode, DWORD dwExceptionFlags, DWORD nNumberOfArguments, const ULONG_PTR *lpArguments) */
__attribute__((stdcall)) void RaiseException(DWORD dwExceptionCode, DWORD dwExceptionFlags, DWORD nNumberOfArguments, __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))* lpArguments);

/* neverd.entry: 0x406B75 */
int32_t sub_406B75(void* arg0, int32_t arg1);

/* neverd.entry: 0x406B98 */
int32_t sub_406B98(void);

/* neverd.entry: 0x406C43 */
int32_t sub_406C43(void);

/* neverd.entry: 0x406C4B */
int32_t sub_406C4B(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406C67 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x406C67, 0x406DF9)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4075C4, scope_table=0x40A250, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x406C6E, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x406D91, handler=0x406DA5
 * registration.state_store[0]: store=0x406C88, end=0x406C8F, level=0, width=4
 * registration.state_store[1]: store=0x406CC6, end=0x406CCD, level=-2, width=4
 * registration.state_store[2]: store=0x406D86, end=0x406D8D, level=-2, width=4
 * registration.state_store[3]: store=0x406DBC, end=0x406DC3, level=-2, width=4
 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) int32_t sub_406C67(void);
static int32_t __fastcall neverd_startup_sub_406C67(uint32_t neverd_startup_reg) __asm__("neverd_startup_sub_406C67");
static __attribute__((used, noinline)) int32_t __fastcall neverd_startup_sub_406C67(uint32_t neverd_startup_reg);

/* neverd.entry: 0x406E49 */
int32_t sub_406E49(void);

/* neverd.entry: 0x406E53 */
void sub_406E53(int32_t arg0);

/* neverd.entry: 0x406E61 */
int32_t sub_406E61(void* arg0, int32_t arg1);

/* neverd.entry: 0x406EA3 */
int32_t sub_406EA3(void* arg0);

/* neverd.entry: 0x406EDD */
int32_t sub_406EDD(void);

/* neverd.entry: 0x406F74 */
int32_t sub_406F74(int32_t arg0, int32_t arg1, int32_t arg2, void* arg3, int32_t arg4, int32_t arg5);

/* neverd.entry: 0x406FD8 */
int8_t sub_406FD8(int32_t arg0);

/* neverd.entry: 0x407011 */
int8_t sub_407011(int32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x407098 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x407098, 0x40712F)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4075C4, scope_table=0x40A270, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40709F, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x407100, handler=0x407113
 * registration.state_store[0]: store=0x4070A4, end=0x4070AB, level=0, width=4
 * registration.state_store[1]: store=0x4070F5, end=0x4070FC, level=-2, width=4
 * registration.state_store[2]: store=0x407116, end=0x40711D, level=-2, width=4
 */
int8_t sub_407098(int32_t arg0);

/* neverd.entry: 0x40712F */
int32_t sub_40712F(int32_t arg0);

/* neverd.entry: 0x40714C */
int8_t sub_40714C(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407174 */
int32_t sub_407174(int32_t arg0);

/* neverd.entry: 0x4071A2 */
int32_t sub_4071A2(int32_t arg0);

/* neverd.entry: 0x4071C5 */
int32_t sub_4071C5(int32_t arg0);

/* neverd.entry: 0x4071DA */
int32_t sub_4071DA(void);

/* neverd.entry: 0x407227 */
void sub_407227(void);

/* neverd.entry: 0x407272 */
int32_t sub_407272(void);

/* neverd.entry: 0x407275 */
int32_t sub_407275(void);

/* neverd.entry: 0x407279 */
int32_t sub_407279(void);

/* neverd.entry: 0x40727C */
int32_t sub_40727C(void);

/* neverd.entry: 0x407282 */
int32_t sub_407282(void);

/* neverd.entry: 0x407285 */
int32_t sub_407285(void);

/* neverd.entry: 0x407288 */
void sub_407288(void);

/* neverd.entry: 0x4072A0 */
int8_t sub_4072A0(void);

/* neverd.entry: 0x4072A3 */
int32_t sub_4072A3(void);

/* neverd.entry: 0x4072C4 */
void sub_4072C4(void);

/* neverd.entry: 0x4072C7 */
void sub_4072C7(void);

/* neverd.entry: 0x4072CA */
int32_t sub_4072CA(void);

/* neverd.entry: 0x4072D0 */
int32_t sub_4072D0(void);

/* neverd.entry: 0x4072ED */
int32_t sub_4072ED(void);

/* neverd.entry: 0x4072F9 */
int32_t sub_4072F9(void);

/* neverd.entry: 0x4072FF */
int32_t sub_4072FF(void);

/* neverd.entry: 0x407305 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) int32_t sub_407305(int32_t arg0);

/* neverd.entry: 0x40741A */
int32_t sub_40741A(void);

/* neverd.entry: 0x40744A */
int32_t sub_40744A(void);

/* neverd.entry: 0x40744F */
int32_t sub_40744F(void);

/* neverd.entry: 0x407452 */
int32_t sub_407452(void);

/* neverd.entry: 0x407494 */
int32_t sub_407494(void);

/* neverd.entry: 0x4074A0 */
int32_t sub_4074A0(void);

/* neverd.entry: 0x4074A3 */
int32_t sub_4074A3(void* arg0);

/* neverd.entry: 0x4074F9 */
void sub_4074F9(void);

/* neverd.entry: 0x407504 */
void sub_407504(void);

/* neverd.entry: 0x407530 */
void sub_407530(void);

/* neverd.entry: 0x407540 */
void sub_407540(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407560 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,naked)) static void neverd_cookie4_sub_407560(void);
__attribute__((used,naked)) static uint32_t neverd_handler4_sub_407560(uint32_t record, uint32_t frame, uint32_t context, uint32_t dispatcher);
__attribute__((naked)) int32_t sub_407560(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4075B0 */
void sub_4075B0(void);

/* neverd.entry: 0x4075C4 */
int32_t sub_4075C4(int32_t arg0, void* arg1, int32_t arg2, int32_t arg3, int32_t arg4);

/* neverd.entry: 0x4075F3 */
void sub_4075F3(void);

/* neverd.entry: 0x4075F6 */
int32_t sub_4075F6(void* arg0);

/* neverd.entry: 0x407600 */
int32_t sub_407600(void* arg0);

/* neverd.entry: 0x40760A */
int32_t sub_40760A(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407617 */
int32_t sub_407617(int32_t arg0);

/* neverd.entry: 0x407632 */
int32_t sub_407632(int32_t arg0);

/* neverd.entry: 0x407654 */
int32_t sub_407654(int32_t arg0);

/* neverd.entry: 0x40767A */
int32_t sub_40767A(void);

/* neverd.entry: 0x40768B */
int32_t sub_40768B(int32_t arg0);

/* neverd.entry: 0x4076BF */
void sub_4076BF(int32_t arg0);

/* neverd.entry: 0x4076DE */
int32_t sub_4076DE(int32_t arg0);

/* neverd.entry: 0x4076F9 */
int32_t sub_4076F9(int32_t arg0);

/* neverd.entry: 0x407708 */
int32_t sub_407708(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x407735 */
int32_t sub_407735(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x407769 */
int32_t sub_407769(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x4077A5 */
void sub_4077A5(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x4077D0 */
void sub_4077D0(void);

/* neverd.entry: 0x4077EC */
int32_t sub_4077EC(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x407818 */
void sub_407818(int32_t arg0);

/* neverd.entry: 0x40781D */
__attribute__((target("xsave")))
int32_t sub_40781D(void);

/* neverd.entry: 0x407B37 */
int32_t sub_407B37(void);

/* neverd.entry: 0x407B43 */
void sub_407B43(int32_t arg0);

/* neverd.entry: 0x407B51 */
int32_t sub_407B51(int32_t arg0);

/* neverd.entry: 0x407B79 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_407B79(const uint32_t *saved);
__attribute__((naked)) int32_t sub_407B79(void);

/* neverd.entry: 0x407C74 */
int32_t sub_407C74(void);

/* neverd.entry: 0x407C81 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_407C81(const uint32_t *saved);
__attribute__((naked)) int32_t sub_407C81(int32_t arg0);

/* neverd.entry: 0x407D51 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_407D51(const uint32_t *saved);
__attribute__((naked)) int32_t sub_407D51(int32_t arg0, int32_t arg1, void* arg2);

/* neverd.entry: 0x407E6D */
_Noreturn void sub_407E6D(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407E73 */
int32_t sub_407E73(void);

/* neverd.entry: 0x407E79 */
int32_t sub_407E79(void);

/* neverd.entry: 0x407E7F */
int32_t sub_407E7F(void) {
    return (int32_t)_seh_longjmp_unwind();
}

/* neverd.entry: 0x407E85 */
/* sub_407E85 jumps to the import _setjmp3 through _imp___setjmp3,
   which receives every argument passed here, the variadic ones too.
   C cannot pass those on: the stub is the import, and a call to it
   is a call to _setjmp3. */

/* neverd.entry: 0x407E8B */
_Noreturn void sub_407E8B(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407E91 */
int32_t sub_407E91(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

/* neverd.entry: 0x407E97 */
int32_t sub_407E97(void);

/* neverd.entry: 0x407E9D */
void sub_407E9D(int32_t arg0);

/* neverd.entry: 0x407EA3 */
int32_t sub_407EA3(void);

/* neverd.entry: 0x407EA9 */
int32_t sub_407EA9(void);

/* neverd.entry: 0x407EAF */
int32_t sub_407EAF(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x407EB5 */
int32_t sub_407EB5(void);

/* neverd.entry: 0x407EBB */
int32_t sub_407EBB(int32_t arg0);

/* neverd.entry: 0x407EC1 */
int32_t sub_407EC1(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5);

/* neverd.entry: 0x407EC7 */
int32_t sub_407EC7(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x407ECD */
double sub_407ECD(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407ED3 */
double sub_407ED3(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407ED9 */
int32_t sub_407ED9(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407EDF */
void sub_407EDF(int32_t arg0);

/* neverd.entry: 0x407EE5 */
void sub_407EE5(int32_t arg0);

/* neverd.entry: 0x407EEB */
int32_t sub_407EEB(int32_t arg0);

/* neverd.entry: 0x407EF1 */
int32_t sub_407EF1(void);

/* neverd.entry: 0x407EF7 */
int32_t sub_407EF7(void);

/* neverd.entry: 0x407EFD */
void sub_407EFD(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407F03 */
int32_t sub_407F03(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407F09 */
_Noreturn void sub_407F09(int32_t arg0);

/* neverd.entry: 0x407F0F */
_Noreturn void sub_407F0F(int32_t arg0);

/* neverd.entry: 0x407F15 */
int32_t sub_407F15(int32_t arg0);

/* neverd.entry: 0x407F1B */
int32_t sub_407F1B(void);

/* neverd.entry: 0x407F21 */
int32_t sub_407F21(void);

/* neverd.entry: 0x407F27 */
void sub_407F27(void);

/* neverd.entry: 0x407F2D */
void sub_407F2D(void);

/* neverd.entry: 0x407F33 */
void sub_407F33(int32_t arg0);

/* neverd.entry: 0x407F39 */
int32_t sub_407F39(int32_t arg0);

/* neverd.entry: 0x407F3F */
int32_t sub_407F3F(int32_t arg0);

/* neverd.entry: 0x407F45 */
int32_t sub_407F45(void);

/* neverd.entry: 0x407F4B */
int32_t sub_407F4B(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407F51 */
int32_t sub_407F51(int32_t arg0);

/* neverd.entry: 0x407F57 */
int32_t sub_407F57(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407F5D */
int32_t sub_407F5D(int32_t arg0);

/* neverd.entry: 0x407F63 */
int32_t sub_407F63(int32_t arg0);

/* neverd.entry: 0x407F69 */
int32_t sub_407F69(int32_t arg0);

/* neverd.entry: 0x407F6F */
_Noreturn void sub_407F6F(void);

/* neverd.entry: 0x407F75 */
void sub_407F75(int32_t arg0);

/* neverd.entry: 0x407F7B */
/* neverd.prototype: windows-user-x86: WINBOOL __stdcall QueryPerformanceCounter(LARGE_INTEGER *lpPerformanceCount) */
__attribute__((stdcall)) WINBOOL QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);

/* neverd.entry: 0x407F81 */
/* neverd.prototype: windows-user-x86: DWORD __stdcall GetCurrentProcessId(void) */
__attribute__((stdcall)) DWORD GetCurrentProcessId(void);

/* neverd.entry: 0x407F87 */
/* neverd.prototype: windows-user-x86: DWORD __stdcall GetCurrentThreadId(void) */
__attribute__((stdcall)) DWORD GetCurrentThreadId(void);

/* neverd.entry: 0x407F8D */
/* neverd.prototype: windows-user-x86: VOID __stdcall GetSystemTimeAsFileTime(LPFILETIME lpSystemTimeAsFileTime) */
__attribute__((stdcall)) void GetSystemTimeAsFileTime(LPFILETIME lpSystemTimeAsFileTime);

/* neverd.entry: 0x407F93 */
/* neverd.prototype: windows-user-x86: VOID __stdcall InitializeSListHead(PSLIST_HEADER ListHead) */
__attribute__((stdcall)) void InitializeSListHead(PSLIST_HEADER ListHead);

/* neverd.entry: 0x407F99 */
/* neverd.prototype: windows-user-x86: WINBOOL __stdcall IsDebuggerPresent(void) */
__attribute__((stdcall)) WINBOOL IsDebuggerPresent(void);

/* neverd.entry: 0x407F9F */
/* neverd.prototype: windows-user-x86: LONG __stdcall UnhandledExceptionFilter(struct _EXCEPTION_POINTERS *ExceptionInfo) */
__attribute__((stdcall)) __typeof__(__builtin_choose_expr(sizeof(long) == 4, (long)0, (int32_t)0)) UnhandledExceptionFilter(struct _EXCEPTION_POINTERS* ExceptionInfo);

/* neverd.entry: 0x407FA5 */
/* neverd.prototype: windows-user-x86: LPTOP_LEVEL_EXCEPTION_FILTER __stdcall SetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER lpTopLevelExceptionFilter) */
__attribute__((stdcall)) LPTOP_LEVEL_EXCEPTION_FILTER SetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER lpTopLevelExceptionFilter);

/* neverd.entry: 0x407FAB */
/* neverd.prototype: windows-user-x86: VOID __stdcall GetStartupInfoW(LPSTARTUPINFOW lpStartupInfo) */
__attribute__((stdcall)) void GetStartupInfoW(LPSTARTUPINFOW lpStartupInfo);

/* neverd.entry: 0x407FB1 */
/* neverd.prototype: windows-user-x86: WINBOOL __stdcall IsProcessorFeaturePresent(DWORD ProcessorFeature) */
__attribute__((stdcall)) WINBOOL IsProcessorFeaturePresent(DWORD ProcessorFeature);

/* neverd.entry: 0x407FB7 */
/* neverd.prototype: windows-user-x86: HMODULE __stdcall GetModuleHandleW(LPCWSTR lpModuleName) */
__attribute__((stdcall)) HMODULE GetModuleHandleW(LPCWSTR lpModuleName);

/* neverd.entry: 0x407FBD */
/* neverd.prototype: windows-user-x86: HANDLE __stdcall GetCurrentProcess(void) */
__attribute__((stdcall)) HANDLE GetCurrentProcess(void);

/* neverd.entry: 0x407FC3 */
/* neverd.prototype: windows-user-x86: WINBOOL __stdcall TerminateProcess(HANDLE hProcess, UINT uExitCode) */
__attribute__((stdcall)) WINBOOL TerminateProcess(HANDLE hProcess, uint32_t uExitCode);

/* neverd.entry: 0x407FC9 */
int8_t sub_407FC9(void);

/* neverd.entry: 0x407FCC */
int8_t sub_407FCC(void);

/* neverd.entry: 0x407FCF */
int8_t sub_407FCF(void);

/* neverd.entry: 0x407FD2 */
int8_t sub_407FD2(void);

/* neverd.entry: 0x407FD5 */
int8_t sub_407FD5(void);

/* neverd.entry: 0x407FD8 */
int32_t sub_407FD8(void);

/* neverd.entry: 0x407FDB */
int32_t sub_407FDB(int32_t arg0, int32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x408060 */
void sub_408060(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x408068 */
void sub_408068(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x408075 */
int32_t sub_408075(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

int _fltused;
void mainCRTStartup(void) {  unsigned val=sub_401580();fflush(0);ExitProcess(val); }
