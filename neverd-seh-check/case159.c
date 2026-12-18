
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
int32_t sub_404590(int32_t, int32_t);
int32_t sub_4045B0(void);
int32_t sub_4045C0(int32_t, int32_t, int32_t, int32_t);
int32_t sub_4045F0(int32_t, int32_t);
int32_t sub_404630(void);
void sub_404650(void*, void*);
void sub_404740(void*, void*);
void sub_404830(void*, void*);
void sub_404980(void*, void*);
void sub_404AD0(void*, void*);
void sub_404C10(void*, void*);
void sub_404D60(void*, void*);
void sub_404F00(void*, void*);
void sub_4050A0(void*, void*);
void sub_405240(void*, void*);
int32_t sub_4053E0(void);
void sub_4058D0(void*, void*);
int32_t sub_4059A0(void);
void sub_405A70(void*);
int32_t sub_405B00(void);
void sub_405C00(void*);
int32_t sub_405CE0(void*);
void sub_405EC0(void*);
void sub_406290(void*);
int32_t sub_4065C0(void);
_Noreturn void sub_4068F0(int32_t);
int32_t sub_406910(int32_t, void*);
int32_t sub_406A40(void);
int32_t sub_406AF0(void*);
int32_t sub_406B10(int32_t, int32_t);
int32_t sub_406B40(int32_t);
int32_t sub_406B65(void*, int32_t);
int32_t sub_406B88(void);
int32_t sub_406C33(void);
int32_t sub_406C3B(void);
int32_t sub_406C57(void);
void sub_406E40(int32_t);
int32_t sub_406E4E(void*, int32_t);
int32_t sub_406ECD(void);
int8_t sub_406FC8(int32_t);
int8_t sub_407001(int32_t);
int8_t sub_407088(int32_t);
int32_t sub_40711C(int32_t);
int8_t sub_407139(int32_t, int32_t);
int32_t sub_407161(int32_t);
int32_t sub_4071B1(int32_t);
int32_t sub_4071C6(void);
void sub_407213(void);
int32_t sub_40725E(void);
int32_t sub_407261(void);
int32_t sub_407265(void);
int32_t sub_407268(void);
int32_t sub_40726E(void);
int32_t sub_407271(void);
void sub_407274(void);
int8_t sub_40728C(void);
int32_t sub_40728F(void);
void sub_4072B0(void);
void sub_4072B3(void);
int32_t sub_4072B6(void);
int32_t sub_4072BC(void);
int32_t sub_4072D9(void);
int32_t sub_4072E5(void);
int32_t sub_4072EB(void);
int32_t sub_4072F1(int32_t);
int32_t sub_40743D(void);
int32_t sub_407442(void);
int32_t sub_407445(void);
int32_t sub_407488(void);
int32_t sub_407494(void);
int32_t sub_407497(void*);
void sub_4074ED(void);
void sub_4074F5(void);
void sub_407521(void);
int32_t sub_4075B4(int32_t, void*, int32_t, int32_t, int32_t);
void sub_4075E3(void);
int32_t sub_407720(void);
void sub_407764(int32_t);
int32_t sub_407769(void);
int32_t sub_40793A(void);
void sub_407946(int32_t);
int32_t sub_407954(int32_t);
int32_t sub_40797C(void);
int32_t sub_407A82(int32_t);
int32_t sub_407C78(void);
int32_t sub_407C90(void);
int8_t sub_407DC2(void);
int8_t sub_407DCB(void);
int32_t sub_407DD4(int32_t, int32_t);
void sub_407E50(void);
void sub_407E58(void);
int32_t sub_407E65(int32_t, int32_t, int32_t, int32_t);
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
union g_406A24_bytes_words { uintptr_t w[7]; unsigned char b[28]; };
extern union g_406A24_bytes_words g_406A24_bytes;
union g_408000_bytes_words { uintptr_t w[1577]; unsigned char b[6308]; };
extern union g_408000_bytes_words g_408000_bytes;
union g_40A000_bytes_words { uintptr_t w[1370]; unsigned char b[5480]; };
extern union g_40A000_bytes_words g_40A000_bytes;
/* neverd.image: 0x406A24 .. 0x406A40 */
union g_406A24_bytes_words g_406A24_bytes = { .w = { 0x406979u, 0x40698Fu, 0x406998u, 0x4069AEu, 0x4069C4u, 0x4069DAu, 0xCCCCCCCCu } };
/* neverd.image: 0x408000 .. 0x4098A2 */
union g_408000_bytes_words g_408000_bytes = { .w = {
  0x934Cu, 0x987Au, 0x9866u, 0x984Au, 0x9838u, 0x981Au, 0x97FEu, 0x97EAu,
  0x97D4u, 0x97BAu, 0x97A4u, 0x978Eu, 0x9774u, 0x988Eu, 0, 0x93D8u,
  0x9462u, 0x936Cu, 0x93EEu, 0x9404u, 0x9424u, 0x943Au, 0x93B6u, 0x93A0u,
  0x938Eu, 0x93C2u, 0x9458u, 0x937Au, 0, 0x96C8u, 0x9616u, 0,
  0x9600u, 0, 0x94D0u, 0x94F8u, 0x94CAu, 0, 0x95C8u, 0x950Cu,
  0x9636u, 0x9648u, 0x95BEu, 0x9680u, 0x9698u, 0x96A6u, 0x96BCu, 0x9548u,
  0x95A2u, 0x94E8u, 0x9526u, 0x956Au, 0x958Cu, 0x94D6u, 0x9584u, 0x9664u,
  0x94BAu, 0x9576u, 0x95D2u, 0x95B0u, 0, 0x9594u, 0x94A0u, 0x948Eu,
  0x9626u, 0, 0x4075E3u, 0x4075E3u, 0, 0x406C3Bu, 0, 0,
  0x406B88u, 0x406C33u, 0, 0, 0, 0, 0, 0,
  0, 0x3FF00000u, 0, 0x40000000u, 0xD33972Bu, 0x7E444ECDu, 0x656D6F73u, 0x6E696874u,
  0x61662067u, 0x64656C69u, 0xA21u, 0x20776F68u, 0x20646964u, 0x20756F79u, 0x20746567u, 0x65726568u,
  0xA3Fu, 0x74616877u, 0xA3F213Fu, 0, 0x20746F6Eu, 0x72726F63u, 0xA746365u, 0,
  0x6F727265u, 0xA2172u, (uintptr_t)&g_408000_bytes.b[712], 0x406B65u, (uintptr_t)&g_40A000_bytes.b[4664], (uintptr_t)&g_40A000_bytes.b[4744], 0, 0x1F96A712u,
  0, 0xDu, 0x2FCu, 0x83D0u, 0x77D0u, 0, 0x1F96A712u, 0,
  0x10u, 0x24u, 0x86CCu, 0x7ACCu, 0xBCu, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, (uintptr_t)&g_40A000_bytes.b[4536], (uintptr_t)&g_408000_bytes.b[784], 0x3u, (uintptr_t)&g_408000_bytes.b[264], 0,
  0, 0, 0x100u, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, (uintptr_t)&g_408000_bytes.b[796], 0, 0, 0,
  0, 0, (uintptr_t)&g_40A000_bytes.b[4652], 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, (uintptr_t)&g_40A000_bytes.b[4556], (uintptr_t)&g_408000_bytes.b[732], 0,
  0, 0x1u, (uintptr_t)&g_408000_bytes.b[748], (uintptr_t)&g_408000_bytes.b[756], 0, (uintptr_t)&g_40A000_bytes.b[4556], 0, 0,
  0xFFFFFFFFu, 0, 0x40u, (uintptr_t)&g_408000_bytes.b[732], 0x75B4u, 0x7C6Cu, 0x7E65u, 0x18u,
  0x80028002u, 0x8334u, 0x8Cu, 0x83C0u, 0x10u, 0x2811u, 0x2817u, 0x2844u,
  0x284Au, 0x5A96u, 0x5AABu, 0x5C45u, 0x5C4Du, 0x5DDEu, 0x5DE6u, 0x5E45u,
  0x5E4Du, 0x5F1Au, 0x5F22u, 0x6088u, 0x6090u, 0x60BEu, 0x60C6u, 0x6114u,
  0x611Cu, 0x614Au, 0x6152u, 0x618Du, 0x6195u, 0x62F8u, 0x6300u, 0x6323u,
  0x6361u, 0x6369u, 0x64A3u, 0x64ABu, 0x64BEu, 0x64C6u, 0x655Bu, 0x6563u,
  0x1000u, 0x5B58u, 0x7E50u, 0x21u, 0, 0x1000u, 0x6E50u, 0x7865742Eu,
  0x6E6D2474u, 0, 0x7E50u, 0x21u, 0x7865742Eu, 0x782474u, 0x8000u, 0x108u,
  0x6164692Eu, 0x35246174u, 0, 0x8108u, 0x8u, 0x6330302Eu, 0x6766u, 0x8110u,
  0x4u, 0x5452432Eu, 0x41435824u, 0, 0x8114u, 0x4u, 0x5452432Eu, 0x41435824u,
  0x41u, 0x8118u, 0x4u, 0x5452432Eu, 0x5A435824u, 0, 0x811Cu, 0x4u,
  0x5452432Eu, 0x41495824u, 0, 0x8120u, 0x4u, 0x5452432Eu, 0x41495824u, 0x41u,
  0x8124u, 0x4u, 0x5452432Eu, 0x41495824u, 0x43u, 0x8128u, 0x4u, 0x5452432Eu,
  0x5A495824u, 0, 0x812Cu, 0x4u, 0x5452432Eu, 0x41505824u, 0, 0x8130u,
  0x4u, 0x5452432Eu, 0x5A505824u, 0, 0x8134u, 0x4u, 0x5452432Eu, 0x41545824u,
  0, 0x8138u, 0x8u, 0x5452432Eu, 0x5A545824u, 0, 0x8140u, 0x180u,
  0x6164722Eu, 0x6174u, 0x82C0u, 0x4u, 0x6164722Eu, 0x43246174u, 0x47747361u, 0x64726175u,
  0x61746656u, 0x73656C62u, 0x41u, 0x82C4u, 0x4u, 0x6164722Eu, 0x43246174u, 0x47747361u,
  0x64726175u, 0x61746656u, 0x73656C62u, 0x43u, 0x82C8u, 0x48u, 0x6164722Eu, 0x72246174u,
  0, 0x8310u, 0xCu, 0x6164722Eu, 0x73246174u, 0x74616478u, 0x61u, 0x831Cu,
  0xB4u, 0x6164722Eu, 0x76246174u, 0x6D746C6Fu, 0x64u, 0x83D0u, 0x320u, 0x6164722Eu,
  0x7A246174u, 0x62647A7Au, 0x67u, 0x86F0u, 0x4u, 0x6374722Eu, 0x41414924u, 0,
  0x86F4u, 0x4u, 0x6374722Eu, 0x5A5A4924u, 0, 0x86F8u, 0x4u, 0x6374722Eu,
  0x41415424u, 0, 0x86FCu, 0x4u, 0x6374722Eu, 0x5A5A5424u, 0, 0x8700u,
  0xAA4u, 0x6164782Eu, 0x78246174u, 0, 0x91A4u, 0x8Cu, 0x6164692Eu, 0x32246174u,
  0, 0x9230u, 0x14u, 0x6164692Eu, 0x33246174u, 0, 0x9244u, 0x108u,
  0x6164692Eu, 0x34246174u, 0, 0x934Cu, 0x556u, 0x6164692Eu, 0x36246174u, 0,
  0xA000u, 0x11C0u, 0x7461642Eu, 0x61u, 0xB1C0u, 0xCu, 0x7461642Eu, 0x722461u,
  0xB1CCu, 0x1Cu, 0x7461642Eu, 0x73722461u, 0, 0xB1E8u, 0x380u, 0x7373622Eu,
  0, 0xC000u, 0x60u, 0x7273722Eu, 0x31302463u, 0, 0xC060u, 0x180u,
  0x7273722Eu, 0x32302463u, 0, 0x20u, 0x952571C3u, 0x57D8BB50u, 0x8C595AAAu, 0x89639F6Fu,
  0xF21CDBD5u, 0x15E0825Du, 0x9F4C068Cu, 0x1F96A712u, 0, 0, 0, 0,
  0xFFFFFFFFu, 0x401444u, 0x401455u, 0, 0xFFFFFFFFu, 0, 0x401168u, 0,
  0xFFFFFFFFu, 0, 0x4010E2u, 0, 0xFFFFFFFFu, 0, 0x40150Eu, 0,
  0, 0x4014DFu, 0xFFFFFFFFu, 0, 0x4012F4u, 0, 0x401299u, 0x4012BFu,
  0xFFFFFFFFu, 0, 0x401219u, 0, 0, 0x4011FDu, 0xFFFFFFFFu, 0,
  0x40161Eu, 0xFFFFFFFFu, 0x401683u, 0x401687u, 0xFFFFFFFFu, 0x401700u, 0x401704u, 0xFFFFFFFFu,
  0x40177Du, 0x401781u, 0xFFFFFFFFu, 0x4017F8u, 0x4017FCu, 0xFFFFFFFFu, 0x4018AAu, 0x4018AEu,
  0x5u, 0, 0x401890u, 0xFFFFFFFFu, 0x401969u, 0x40196Du, 0x7u, 0,
  0x40194Cu, 0xFFFFFFFFu, 0x4019E8u, 0x401A15u, 0xFFFFFFFFu, 0x401A8Fu, 0x401ABCu, 0xFFFFFFFFu,
  0x401B2Cu, 0x401B59u, 0xFFFFFFFFu, 0x401BCCu, 0x401BF9u, 0xFFFFFFFFu, 0x401C68u, 0x401C95u,
  0xFFFFFFFFu, 0x401CBDu, 0x401CE7u, 0xFFFFFFFFu, 0x401D88u, 0x401DB5u, 0xFFFFFFFFu, 0x401DDDu,
  0x401E07u, 0xFFFFFFFFu, 0, 0x401F08u, 0x11u, 0x401EA8u, 0x401ED5u, 0xFFFFFFFFu,
  0, 0x401FA1u, 0x13u, 0, 0x401F74u, 0xFFFFFFFFu, 0, 0x40206Fu,
  0x15u, 0, 0x402056u, 0x16u, 0x40201Du, 0x402023u, 0xFFFFFFFFu, 0,
  0x402101u, 0x18u, 0, 0x4020DBu, 0xFFFFFFFFu, 0, 0x402176u, 0xFFFFFFFFu,
  0, 0x4021E6u, 0xFFFFFFFFu, 0, 0x4022E8u, 0xFFFFFFFFu, 0, 0x402391u,
  0xFFFFFFFFu, 0x40246Eu, 0x402474u, 0x1Eu, 0, 0x40244Cu, 0xFFFFFFFFu, 0x40258Eu,
  0x402594u, 0x20u, 0, 0x40257Au, 0x21u, 0, 0x402553u, 0x22u,
  0, 0x40253Au, 0xFFFFFFFFu, 0x402681u, 0x402687u, 0x24u, 0, 0x40266Du,
  0x25u, 0, 0x402654u, 0xFFFFFFFFu, 0x4027A3u, 0x4027A9u, 0x27u, 0,
  0x40278Fu, 0x28u, 0, 0x402768u, 0x29u, 0, 0x40274Fu, 0xFFFFFFFFu,
  0x40285Eu, 0x402864u, 0x2Bu, 0x402830u, 0x402841u, 0xFFFFFFFFu, 0x4028E2u, 0x40290Fu,
  0xFFFFFFFFu, 0x4029BDu, 0x4029C3u, 0xFFFFFFFFu, 0, 0x402A6Eu, 0xFFFFFFFFu, 0x402B3Cu,
  0x402B42u, 0x30u, 0x402B10u, 0x402B16u, 0xFFFFFFFFu, 0, 0x402C1Au, 0x32u,
  0, 0x402BF8u, 0xFFFFFFFFu, 0, 0x402CACu, 0xFFFFFFFFu, 0, 0x402D7Eu,
  0x35u, 0, 0x402D48u, 0xFFFFFFFFu, 0, 0x402E3Au, 0x37u, 0,
  0x402E18u, 0xFFFFFFFFu, 0x402ED5u, 0x402EDBu, 0xFFFFFFFFu, 0, 0x402F86u, 0xFFFFFFFFu,
  0x403054u, 0x40305Au, 0x3Bu, 0x403028u, 0x40302Eu, 0xFFFFFFFFu, 0, 0x403132u,
  0x3Du, 0, 0x403110u, 0xFFFFFFFFu, 0, 0x4031C4u, 0xFFFFFFFFu, 0,
  0x403296u, 0x40u, 0, 0x403260u, 0xFFFFFFFFu, 0, 0x403352u, 0x42u,
  0, 0x403330u, 0xFFFFFFFFu, 0x4033FBu, 0x403401u, 0xFFFFFFFFu, 0, 0x4034B8u,
  0xFFFFFFFFu, 0x403594u, 0x40359Au, 0x46u, 0x403568u, 0x40356Eu, 0xFFFFFFFFu, 0,
  0x40367Eu, 0x48u, 0, 0x40365Cu, 0xFFFFFFFFu, 0, 0x403719u, 0xFFFFFFFFu,
  0, 0x4037FAu, 0x4Bu, 0, 0x4037C4u, 0xFFFFFFFFu, 0, 0x4038BFu,
  0x4Du, 0, 0x40389Du, 0xFFFFFFFFu, 0, 0x403963u, 0xFFFFFFFFu, 0,
  0x403A1Au, 0xFFFFFFFFu, 0, 0x403ABCu, 0xFFFFFFFFu, 0, 0x403BC0u, 0x52u,
  0, 0x403B6Du, 0xFFFFFFFFu, 0, 0x403CB3u, 0x54u, 0, 0x403C71u,
  0xFFFFFFFFu, 0x403D2Cu, 0x403D30u, 0xFFFFFFFFu, 0, 0x403D67u, 0xFFFFFFFFu, 0,
  0x403DEFu, 0xFFFFFFFFu, 0, 0x403E2Cu, 0xFFFFFFFFu, 0x403EC0u, 0x403EC4u, 0xFFFFFFFFu,
  0x403EF3u, 0x403EFAu, 0xFFFFFFFFu, 0x403FA6u, 0x403FACu, 0x5Cu, 0x403F72u, 0x403F78u,
  0xFFFFFFFFu, 0x4040B6u, 0x4040BCu, 0x5Eu, 0x404093u, 0x404099u, 0xFFFFFFFFu, 0x40416Cu,
  0x404172u, 0x60u, 0, 0x404147u, 0xFFFFFFFFu, 0x40421Du, 0x404223u, 0x62u,
  0, 0x4041F8u, 0xFFFFFFFFu, 0x4042C4u, 0x4042CAu, 0x64u, 0, 0x404298u,
  0xFFFFFFFFu, 0x404383u, 0x404389u, 0x66u, 0, 0x404357u, 0xFFFFFFFFu, 0x40444Eu,
  0x404454u, 0x68u, 0, 0x4043FDu, 0x68u, 0, 0x40441Bu, 0xFFFFFFFFu,
  0x40451Du, 0x404523u, 0x6Bu, 0, 0x4044CAu, 0x6Bu, 0, 0x4044E8u,
  0xFFFFFFFFu, 0x4047D5u, 0x4047FEu, 0, 0, 0x40479Du, 0xFFFFFFFFu, 0x4046E1u,
  0x40470Bu, 0, 0, 0x4046ADu, 0xFFFFFFFFu, 0x404D00u, 0x404D29u, 0,
  0, 0x404CBBu, 0x1u, 0, 0x404C7Bu, 0, 0xFFFFFFFFu, 0x404BBBu,
  0x404BE5u, 0, 0, 0x404B7Bu, 0x1u, 0, 0x404B3Bu, 0,
  0xFFFFFFFFu, 0x404A7Au, 0x404AA3u, 0, 0, 0x404A41u, 0x1u, 0,
  0x4049EBu, 0, 0xFFFFFFFFu, 0x404925u, 0x40494Fu, 0, 0, 0x4048F1u,
  0x1u, 0, 0x40489Bu, 0, 0xFFFFFFFFu, 0x40538Du, 0x4053B6u, 0,
  0, 0x40534Du, 0x1u, 0x4052F8u, 0x405321u, 0x2u, 0, 0x4052B2u,
  0xFFFFFFFFu, 0x4051E9u, 0x405212u, 0, 0, 0x4051A9u, 0x1u, 0x405153u,
  0x40517Du, 0x2u, 0, 0x405112u, 0xFFFFFFFFu, 0x40504Du, 0x405076u, 0,
  0, 0x405008u, 0x1u, 0x404FB3u, 0x404FDCu, 0x2u, 0, 0x404F72u,
  0xFFFFFFFFu, 0x404EA8u, 0x404ED2u, 0, 0, 0x404E68u, 0x1u, 0x404E13u,
  0x404E3Cu, 0x2u, 0, 0x404DD2u, 0xFFFFFFFFu, 0x405441u, 0x405447u, 0xFFFFFFFFu,
  0x4054B8u, 0x4054BEu, 0xFFFFFFFFu, 0x40552Fu, 0x405535u, 0xFFFFFFFFu, 0x4055A6u, 0x4055ACu,
  0xFFFFFFFFu, 0x40561Du, 0x405623u, 0xFFFFFFFFu, 0x405694u, 0x40569Au, 0xFFFFFFFFu, 0x40570Bu,
  0x405711u, 0xFFFFFFFFu, 0x405782u, 0x405788u, 0xFFFFFFFFu, 0x4057F9u, 0x4057FFu, 0xFFFFFFFFu,
  0x405870u, 0x405876u, 0xFFFFFFFFu, 0x406621u, 0x406634u, 0, 0xFFFFFFFFu, 0,
  0x405AE1u, 0, 0x405ABAu, 0x405AC0u, 0xFFFFFFFFu, 0, 0x405A49u, 0,
  0, 0x405A2Eu, 0xFFFFFFFFu, 0, 0x405CB0u, 0, 0x405C58u, 0x405C5Eu,
  0, 0, 0x405C86u, 0, 0xFFFFFFFFu, 0, 0x405BD5u, 0,
  0x405BAEu, 0x405BB4u, 0x1u, 0, 0x405B98u, 0, 0xFFFFFFFFu, 0x405966u,
  0x405983u, 0, 0, 0x40594Fu, 0x1u, 0, 0x405926u, 0,
  0xFFFFFFFFu, 0x40656Fu, 0x406598u, 0, 0, 0x406545u, 0x1u, 0,
  0x406506u, 0x2u, 0, 0x4064DDu, 0xFFFFFFFFu, 0, 0x405E91u, 0,
  0x405E59u, 0x405E5Fu, 0x1u, 0, 0x405E2Bu, 0x2u, 0x405DF2u, 0x405DF8u,
  0x3u, 0, 0x405DC4u, 0x4u, 0x405D8Au, 0x405D90u, 0xFFFFFFFFu, 0,
  0x406259u, 0, 0x4061AAu, 0x4061D3u, 0x1u, 0x40615Eu, 0x406187u, 0x2u,
  0, 0x406134u, 0x3u, 0, 0x4060DEu, 0x4u, 0, 0x4060B5u,
  0, 0, 0x406216u, 0, 0xFFFFFFFFu, 0, 0x405FFDu, 0,
  0x405FD6u, 0x405FDCu, 0x1u, 0, 0x405FBFu, 0x2u, 0x405F98u, 0x405F9Eu,
  0x3u, 0, 0x405F81u, 0x4u, 0x405F2Du, 0x405F33u, 0x4u, 0,
  0x405F5Eu, 0, 0xFFFFFFFFu, 0, 0x40642Cu, 0, 0x406405u, 0x40640Bu,
  0x1u, 0x4063ECu, 0x4063F2u, 0x2u, 0x4063D3u, 0x4063D9u, 0x3u, 0x4063A7u,
  0x4063B7u, 0x4u, 0x40637Bu, 0x40638Bu, 0x5u, 0x406348u, 0x40635Bu, 0x6u,
  0x40630Bu, 0x406335u, 0xFFFFFFFFu, 0x407E50u, 0, 0x407E58u, 0xFFFFFFFFu, 0x4069F8u,
  0x4069FEu, 0, 0, 0x406961u, 0x19930522u, 0x2u, (uintptr_t)&g_408000_bytes.b[4328], 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  (uintptr_t)&g_408000_bytes.b[4420], 0x1u, (uintptr_t)&g_408000_bytes.b[4428], 0x1u, (uintptr_t)&g_40A000_bytes.b[4544], 0, 0xFFFFFFFFu, 0,
  0x4u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFCCu, 0, 0xFFFFFFFEu, 0x406D7Eu,
  0x406D92u, 0, 0xFFFFFFFEu, 0, 0xFFFFFFD8u, 0, 0xFFFFFFFEu, 0x4070EDu,
  0x407100u, 0x9244u, 0, 0, 0x935Eu, 0x8000u, 0x9280u, 0,
  0, 0x947Cu, 0x803Cu, 0x9338u, 0, 0, 0x96D0u, 0x80F4u,
  0x92DCu, 0, 0, 0x96F0u, 0x8098u, 0x92CCu, 0, 0,
  0x9712u, 0x8088u, 0x92C4u, 0, 0, 0x9732u, 0x8080u, 0x92B8u,
  0, 0, 0x9754u, 0x8074u, 0, 0, 0, 0,
  0, 0x934Cu, 0x987Au, 0x9866u, 0x984Au, 0x9838u, 0x981Au, 0x97FEu,
  0x97EAu, 0x97D4u, 0x97BAu, 0x97A4u, 0x978Eu, 0x9774u, 0x988Eu, 0,
  0x93D8u, 0x9462u, 0x936Cu, 0x93EEu, 0x9404u, 0x9424u, 0x943Au, 0x93B6u,
  0x93A0u, 0x938Eu, 0x93C2u, 0x9458u, 0x937Au, 0, 0x96C8u, 0x9616u,
  0, 0x9600u, 0, 0x94D0u, 0x94F8u, 0x94CAu, 0, 0x95C8u,
  0x950Cu, 0x9636u, 0x9648u, 0x95BEu, 0x9680u, 0x9698u, 0x96A6u, 0x96BCu,
  0x9548u, 0x95A2u, 0x94E8u, 0x9526u, 0x956Au, 0x958Cu, 0x94D6u, 0x9584u,
  0x9664u, 0x94BAu, 0x9576u, 0x95D2u, 0x95B0u, 0, 0x9594u, 0x94A0u,
  0x948Eu, 0x9626u, 0, 0x61520494u, 0x45657369u, 0x70656378u, 0x6E6F6974u, 0x454B0000u,
  0x4C454E52u, 0x642E3233u, 0x6C6Cu, 0x6C5F003Cu, 0x6A676E6Fu, 0x7865706Du, 0x340000u, 0x6378655Fu,
  0x5F747065u, 0x646E6168u, 0x3372656Cu, 0x3A0000u, 0x636F6C5Fu, 0x755F6C61u, 0x6E69776Eu, 0x3264u,
  0x735F003Eu, 0x6C5F6865u, 0x6A676E6Fu, 0x755F706Du, 0x6E69776Eu, 0x420064u, 0x7465735Fu, 0x33706D6Au,
  0x10000u, 0x7878435Fu, 0x6F726854u, 0x63784577u, 0x69747065u, 0x6E6Fu, 0x5F5F0010u, 0x46787843u,
  0x656D6172u, 0x646E6148u, 0x3372656Cu, 0x110000u, 0x78435F5Fu, 0x6E6F4C78u, 0x706D6A67u, 0x69776E55u,
  0x646Eu, 0x5F5F0025u, 0x5F647473u, 0x65707974u, 0x666E695Fu, 0x65645F6Fu, 0x6F727473u, 0x696C5F79u,
  0x7473u, 0x5F5F001Cu, 0x72727563u, 0x5F746E65u, 0x65637865u, 0x6F697470u, 0x1D006Eu, 0x75635F5Fu,
  0x6E657272u, 0x78655F74u, 0x74706563u, 0x5F6E6F69u, 0x746E6F63u, 0x747865u, 0x656D0048u, 0x7465736Du,
  0x350000u, 0x6378655Fu, 0x5F747065u, 0x646E6168u, 0x3472656Cu, 0x6D6F635Fu, 0x6E6F6Du, 0x55524356u,
  0x4D49544Eu, 0x30343145u, 0x6C6C642Eu, 0, 0x63615F5Fu, 0x695F7472u, 0x665F626Fu, 0x636E75u,
  0x5F5F0003u, 0x69647473u, 0x6F635F6Fu, 0x6E6F6D6Du, 0x7066765Fu, 0x746E6972u, 0x1D0066u, 0x6E6F635Fu,
  0x6C6F7274u, 0x735F7066u, 0xD50000u, 0x707865u, 0x6F6C00FAu, 0x420067u, 0x6865735Fu, 0x6C69665Fu,
  0x5F726574u, 0x657865u, 0x735F0044u, 0x615F7465u, 0x745F7070u, 0x657079u, 0x5F5F002Eu, 0x75746573u,
  0x6D726573u, 0x65687461u, 0x7272u, 0x635F0019u, 0x69666E6Fu, 0x65727567u, 0x72616E5Fu, 0x5F776F72u,
  0x76677261u, 0x350000u, 0x696E695Fu, 0x6C616974u, 0x5F657A69u, 0x7272616Eu, 0x655F776Fu, 0x7269766Eu,
  0x656D6E6Fu, 0x746Eu, 0x675F002Au, 0x695F7465u, 0x6974696Eu, 0x6E5F6C61u, 0x6F727261u, 0x6E655F77u,
  0x6F726976u, 0x6E656D6Eu, 0x380074u, 0x696E695Fu, 0x72657474u, 0x39006Du, 0x696E695Fu, 0x72657474u,
  0x655F6Du, 0x78650058u, 0x7469u, 0x655F0025u, 0x746978u, 0x735F0054u, 0x665F7465u, 0x65646F6Du,
  0x50000u, 0x5F705F5Fu, 0x72615F5Fu, 0x6367u, 0x5F5F0006u, 0x5F5F5F70u, 0x76677261u, 0x170000u,
  0x7865635Fu, 0x7469u, 0x635F0016u, 0x6978655Fu, 0x3F0074u, 0x6765725Fu, 0x65747369u, 0x68745F72u,
  0x64616572u, 0x636F6C5Fu, 0x655F6C61u, 0x615F6578u, 0x69786574u, 0x61635F74u, 0x61626C6Cu, 0x6B63u,
  0x635F0008u, 0x69666E6Fu, 0x72687467u, 0x6C646165u, 0x6C61636Fu, 0x160065u, 0x7465735Fu, 0x77656E5Fu,
  0x646F6D5Fu, 0x10065u, 0x5F705F5Fu, 0x6D6F635Fu, 0x65646F6Du, 0x410000u, 0x6865735Fu, 0x6C69665Fu,
  0x5F726574u, 0x6C6C64u, 0x695F0036u, 0x6974696Eu, 0x7A696C61u, 0x6E6F5F65u, 0x74697865u, 0x6261745Fu,
  0x656Cu, 0x725F003Eu, 0x73696765u, 0x5F726574u, 0x78656E6Fu, 0x665F7469u, 0x74636E75u, 0x6E6F69u,
  0x655F0024u, 0x75636578u, 0x6F5F6574u, 0x6978656Eu, 0x61745F74u, 0x656C62u, 0x635F001Fu, 0x615F7472u,
  0x69786574u, 0x1E0074u, 0x7472635Fu, 0x5F74615Fu, 0x63697571u, 0x78655F6Bu, 0x7469u, 0x6574006Au,
  0x6E696D72u, 0x657461u, 0x72660018u, 0x6565u, 0x2D697061u, 0x772D736Du, 0x632D6E69u, 0x732D7472u,
  0x6F696474u, 0x2D316C2Du, 0x2E302D31u, 0x6C6C64u, 0x2D697061u, 0x772D736Du, 0x632D6E69u, 0x722D7472u,
  0x69746E75u, 0x6C2D656Du, 0x2D312D31u, 0x6C642E30u, 0x7061006Cu, 0x736D2D69u, 0x6E69772Du, 0x7472632Du,
  0x74616D2Du, 0x316C2D68u, 0x302D312Du, 0x6C6C642Eu, 0x70610000u, 0x736D2D69u, 0x6E69772Du, 0x7472632Du,
  0x636F6C2Du, 0x2D656C61u, 0x312D316Cu, 0x642E302Du, 0x6C6Cu, 0x2D697061u, 0x772D736Du, 0x632D6E69u,
  0x682D7472u, 0x2D706165u, 0x312D316Cu, 0x642E302Du, 0x6C6Cu, 0x7551047Eu, 0x50797265u, 0x6F667265u,
  0x6E616D72u, 0x6F436563u, 0x65746E75u, 0x23C0072u, 0x43746547u, 0x65727275u, 0x7250746Eu, 0x7365636Fu,
  0x644973u, 0x65470240u, 0x72754374u, 0x746E6572u, 0x65726854u, 0x64496461u, 0x3130000u, 0x53746547u,
  0x65747379u, 0x6D69546Du, 0x46734165u, 0x54656C69u, 0x656D69u, 0x6E490391u, 0x61697469u, 0x657A696Cu,
  0x73694C53u, 0x61654874u, 0x3AD0064u, 0x65447349u, 0x67677562u, 0x72507265u, 0x6E657365u, 0x5EA0074u,
  0x61686E55u, 0x656C646Eu, 0x63784564u, 0x69747065u, 0x69466E6Fu, 0x7265746Cu, 0x5A80000u, 0x55746553u,
  0x6E61686Eu, 0x64656C64u, 0x65637845u, 0x6F697470u, 0x6C69466Eu, 0x726574u, 0x654702FAu, 0x61745374u,
  0x70757472u, 0x6F666E49u, 0x3B50057u, 0x72507349u, 0x7365636Fu, 0x46726F73u, 0x75746165u, 0x72506572u,
  0x6E657365u, 0x29F0074u, 0x4D746547u, 0x6C75646Fu, 0x6E614865u, 0x57656C64u, 0x23B0000u, 0x43746547u,
  0x65727275u, 0x7250746Eu, 0x7365636Fu, 0x5C80073u, 0x6D726554u, 0x74616E69u, 0x6F725065u, 0x73736563u,
  0
} };
/* neverd.image: 0x40A000 .. 0x40B568 */
union g_40A000_bytes_words g_40A000_bytes = { .w = {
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
  0x9875u, 0xFFFFFFFFu, 0x1u, 0, 0x1u, 0x44BF19B1u, 0xBB40E64Eu, 0x1u,
  (uintptr_t)&g_408000_bytes.b[428], 0, 0x482Eu, (uintptr_t)&g_408000_bytes.b[428], 0, 0x56413F2Eu, 0x65707974u, 0x666E695Fu,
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
        v3 = sub_404590((uintptr_t)arg1, 0);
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
 * registration.handler=0x407C6C, scope_table=0x408720, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4010A6, remove=0x0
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
 * registration.handler=0x407C6C, scope_table=0x408710, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x401126, remove=0x0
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
 * code=[0x4011A0, 0x401243)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408760, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4011B6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x401219
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4011FD
 * registration.state_store[0]: store=0x4011C3, end=0x4011CA, level=0, width=4
 * registration.state_store[1]: store=0x4011CA, end=0x4011D1, level=1, width=4
 * registration.state_store[2]: store=0x4011EF, end=0x4011F6, level=0, width=4
 * registration.state_store[3]: store=0x40120B, end=0x401212, level=-1, width=4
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
            /* finally handler @ 0x4011FD */
            t21_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_5 + 1;
        }
    } __finally {
        /* finally handler @ 0x401219 */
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
 * registration.handler=0x407C6C, scope_table=0x408748, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x401266, remove=0x0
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
 * code=[0x4013F0, 0x40148A)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408700, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x401406, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x401444, handler=0x401455
 * registration.state_store[0]: store=0x401416, end=0x40141D, level=0, width=4
 * registration.state_store[1]: store=0x40143B, end=0x401442, level=-1, width=4
 * registration.state_store[2]: store=0x401465, end=0x40146C, level=-1, width=4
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
 * registration.handler=0x407C6C, scope_table=0x408730, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4014A6, remove=0x0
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
 * code=[0x401580, 0x404586)
 * highir.structured_regions=110, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408778, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x401596, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x40161E
 * registration.scope[1]: except, enclosing=-1, filter=0x401683, handler=0x401687
 * registration.scope[2]: except, enclosing=-1, filter=0x401700, handler=0x401704
 * registration.scope[3]: except, enclosing=-1, filter=0x40177D, handler=0x401781
 * registration.scope[4]: except, enclosing=-1, filter=0x4017F8, handler=0x4017FC
 * registration.scope[5]: except, enclosing=-1, filter=0x4018AA, handler=0x4018AE
 * registration.scope[6]: finally, enclosing=5, filter=0x0, handler=0x401890
 * registration.scope[7]: except, enclosing=-1, filter=0x401969, handler=0x40196D
 * registration.scope[8]: finally, enclosing=7, filter=0x0, handler=0x40194C
 * registration.scope[9]: except, enclosing=-1, filter=0x4019E8, handler=0x401A15
 * registration.scope[10]: except, enclosing=-1, filter=0x401A8F, handler=0x401ABC
 * registration.scope[11]: except, enclosing=-1, filter=0x401B2C, handler=0x401B59
 * registration.scope[12]: except, enclosing=-1, filter=0x401BCC, handler=0x401BF9
 * registration.scope[13]: except, enclosing=-1, filter=0x401C68, handler=0x401C95
 * registration.scope[14]: except, enclosing=-1, filter=0x401CBD, handler=0x401CE7
 * registration.scope[15]: except, enclosing=-1, filter=0x401D88, handler=0x401DB5
 * registration.scope[16]: except, enclosing=-1, filter=0x401DDD, handler=0x401E07
 * registration.scope[17]: finally, enclosing=-1, filter=0x0, handler=0x401F08
 * registration.scope[18]: except, enclosing=17, filter=0x401EA8, handler=0x401ED5
 * registration.scope[19]: finally, enclosing=-1, filter=0x0, handler=0x401FA1
 * registration.scope[20]: finally, enclosing=19, filter=0x0, handler=0x401F74
 * registration.scope[21]: finally, enclosing=-1, filter=0x0, handler=0x40206F
 * registration.scope[22]: finally, enclosing=21, filter=0x0, handler=0x402056
 * registration.scope[23]: except, enclosing=22, filter=0x40201D, handler=0x402023
 * registration.scope[24]: finally, enclosing=-1, filter=0x0, handler=0x402101
 * registration.scope[25]: finally, enclosing=24, filter=0x0, handler=0x4020DB
 * registration.scope[26]: finally, enclosing=-1, filter=0x0, handler=0x402176
 * registration.scope[27]: finally, enclosing=-1, filter=0x0, handler=0x4021E6
 * registration.scope[28]: finally, enclosing=-1, filter=0x0, handler=0x4022E8
 * registration.scope[29]: finally, enclosing=-1, filter=0x0, handler=0x402391
 * registration.scope[30]: except, enclosing=-1, filter=0x40246E, handler=0x402474
 * registration.scope[31]: finally, enclosing=30, filter=0x0, handler=0x40244C
 * registration.scope[32]: except, enclosing=-1, filter=0x40258E, handler=0x402594
 * registration.scope[33]: finally, enclosing=32, filter=0x0, handler=0x40257A
 * registration.scope[34]: finally, enclosing=33, filter=0x0, handler=0x402553
 * registration.scope[35]: finally, enclosing=34, filter=0x0, handler=0x40253A
 * registration.scope[36]: except, enclosing=-1, filter=0x402681, handler=0x402687
 * registration.scope[37]: finally, enclosing=36, filter=0x0, handler=0x40266D
 * registration.scope[38]: finally, enclosing=37, filter=0x0, handler=0x402654
 * registration.scope[39]: except, enclosing=-1, filter=0x4027A3, handler=0x4027A9
 * registration.scope[40]: finally, enclosing=39, filter=0x0, handler=0x40278F
 * registration.scope[41]: finally, enclosing=40, filter=0x0, handler=0x402768
 * registration.scope[42]: finally, enclosing=41, filter=0x0, handler=0x40274F
 * registration.scope[43]: except, enclosing=-1, filter=0x40285E, handler=0x402864
 * registration.scope[44]: except, enclosing=43, filter=0x402830, handler=0x402841
 * registration.scope[45]: except, enclosing=-1, filter=0x4028E2, handler=0x40290F
 * registration.scope[46]: except, enclosing=-1, filter=0x4029BD, handler=0x4029C3
 * registration.scope[47]: finally, enclosing=-1, filter=0x0, handler=0x402A6E
 * registration.scope[48]: except, enclosing=-1, filter=0x402B3C, handler=0x402B42
 * registration.scope[49]: except, enclosing=48, filter=0x402B10, handler=0x402B16
 * registration.scope[50]: finally, enclosing=-1, filter=0x0, handler=0x402C1A
 * registration.scope[51]: finally, enclosing=50, filter=0x0, handler=0x402BF8
 * registration.scope[52]: finally, enclosing=-1, filter=0x0, handler=0x402CAC
 * registration.scope[53]: finally, enclosing=-1, filter=0x0, handler=0x402D7E
 * registration.scope[54]: finally, enclosing=53, filter=0x0, handler=0x402D48
 * registration.scope[55]: finally, enclosing=-1, filter=0x0, handler=0x402E3A
 * registration.scope[56]: finally, enclosing=55, filter=0x0, handler=0x402E18
 * registration.scope[57]: except, enclosing=-1, filter=0x402ED5, handler=0x402EDB
 * registration.scope[58]: finally, enclosing=-1, filter=0x0, handler=0x402F86
 * registration.scope[59]: except, enclosing=-1, filter=0x403054, handler=0x40305A
 * registration.scope[60]: except, enclosing=59, filter=0x403028, handler=0x40302E
 * registration.scope[61]: finally, enclosing=-1, filter=0x0, handler=0x403132
 * registration.scope[62]: finally, enclosing=61, filter=0x0, handler=0x403110
 * registration.scope[63]: finally, enclosing=-1, filter=0x0, handler=0x4031C4
 * registration.scope[64]: finally, enclosing=-1, filter=0x0, handler=0x403296
 * registration.scope[65]: finally, enclosing=64, filter=0x0, handler=0x403260
 * registration.scope[66]: finally, enclosing=-1, filter=0x0, handler=0x403352
 * registration.scope[67]: finally, enclosing=66, filter=0x0, handler=0x403330
 * registration.scope[68]: except, enclosing=-1, filter=0x4033FB, handler=0x403401
 * registration.scope[69]: finally, enclosing=-1, filter=0x0, handler=0x4034B8
 * registration.scope[70]: except, enclosing=-1, filter=0x403594, handler=0x40359A
 * registration.scope[71]: except, enclosing=70, filter=0x403568, handler=0x40356E
 * registration.scope[72]: finally, enclosing=-1, filter=0x0, handler=0x40367E
 * registration.scope[73]: finally, enclosing=72, filter=0x0, handler=0x40365C
 * registration.scope[74]: finally, enclosing=-1, filter=0x0, handler=0x403719
 * registration.scope[75]: finally, enclosing=-1, filter=0x0, handler=0x4037FA
 * registration.scope[76]: finally, enclosing=75, filter=0x0, handler=0x4037C4
 * registration.scope[77]: finally, enclosing=-1, filter=0x0, handler=0x4038BF
 * registration.scope[78]: finally, enclosing=77, filter=0x0, handler=0x40389D
 * registration.scope[79]: finally, enclosing=-1, filter=0x0, handler=0x403963
 * registration.scope[80]: finally, enclosing=-1, filter=0x0, handler=0x403A1A
 * registration.scope[81]: finally, enclosing=-1, filter=0x0, handler=0x403ABC
 * registration.scope[82]: finally, enclosing=-1, filter=0x0, handler=0x403BC0
 * registration.scope[83]: finally, enclosing=82, filter=0x0, handler=0x403B6D
 * registration.scope[84]: finally, enclosing=-1, filter=0x0, handler=0x403CB3
 * registration.scope[85]: finally, enclosing=84, filter=0x0, handler=0x403C71
 * registration.scope[86]: except, enclosing=-1, filter=0x403D2C, handler=0x403D30
 * registration.scope[87]: finally, enclosing=-1, filter=0x0, handler=0x403D67
 * registration.scope[88]: finally, enclosing=-1, filter=0x0, handler=0x403DEF
 * registration.scope[89]: finally, enclosing=-1, filter=0x0, handler=0x403E2C
 * registration.scope[90]: except, enclosing=-1, filter=0x403EC0, handler=0x403EC4
 * registration.scope[91]: except, enclosing=-1, filter=0x403EF3, handler=0x403EFA
 * registration.scope[92]: except, enclosing=-1, filter=0x403FA6, handler=0x403FAC
 * registration.scope[93]: except, enclosing=92, filter=0x403F72, handler=0x403F78
 * registration.scope[94]: except, enclosing=-1, filter=0x4040B6, handler=0x4040BC
 * registration.scope[95]: except, enclosing=94, filter=0x404093, handler=0x404099
 * registration.scope[96]: except, enclosing=-1, filter=0x40416C, handler=0x404172
 * registration.scope[97]: finally, enclosing=96, filter=0x0, handler=0x404147
 * registration.scope[98]: except, enclosing=-1, filter=0x40421D, handler=0x404223
 * registration.scope[99]: finally, enclosing=98, filter=0x0, handler=0x4041F8
 * registration.scope[100]: except, enclosing=-1, filter=0x4042C4, handler=0x4042CA
 * registration.scope[101]: finally, enclosing=100, filter=0x0, handler=0x404298
 * registration.scope[102]: except, enclosing=-1, filter=0x404383, handler=0x404389
 * registration.scope[103]: finally, enclosing=102, filter=0x0, handler=0x404357
 * registration.scope[104]: except, enclosing=-1, filter=0x40444E, handler=0x404454
 * registration.scope[105]: finally, enclosing=104, filter=0x0, handler=0x4043FD
 * registration.scope[106]: finally, enclosing=104, filter=0x0, handler=0x40441B
 * registration.scope[107]: except, enclosing=-1, filter=0x40451D, handler=0x404523
 * registration.scope[108]: finally, enclosing=107, filter=0x0, handler=0x4044CA
 * registration.scope[109]: finally, enclosing=107, filter=0x0, handler=0x4044E8
 * registration.state_store[0]: store=0x4015F1, end=0x4015F8, level=0, width=4
 * registration.state_store[1]: store=0x401609, end=0x401610, level=-1, width=4
 * registration.state_store[2]: store=0x401669, end=0x401670, level=1, width=4
 * registration.state_store[3]: store=0x40167A, end=0x401681, level=-1, width=4
 * registration.state_store[4]: store=0x401693, end=0x40169A, level=-1, width=4
 * registration.state_store[5]: store=0x4016D5, end=0x4016DC, level=2, width=4
 * registration.state_store[6]: store=0x4016F7, end=0x4016FE, level=-1, width=4
 * registration.state_store[7]: store=0x401710, end=0x401717, level=-1, width=4
 * registration.state_store[8]: store=0x401752, end=0x401759, level=3, width=4
 * registration.state_store[9]: store=0x401774, end=0x40177B, level=-1, width=4
 * registration.state_store[10]: store=0x40178D, end=0x401794, level=-1, width=4
 * registration.state_store[11]: store=0x4017CF, end=0x4017D6, level=4, width=4
 * registration.state_store[12]: store=0x4017EF, end=0x4017F6, level=-1, width=4
 * registration.state_store[13]: store=0x401808, end=0x40180F, level=-1, width=4
 * registration.state_store[14]: store=0x40184A, end=0x401851, level=5, width=4
 * registration.state_store[15]: store=0x401852, end=0x401859, level=6, width=4
 * registration.state_store[16]: store=0x40187B, end=0x401882, level=5, width=4
 * registration.state_store[17]: store=0x4018A1, end=0x4018A8, level=-1, width=4
 * registration.state_store[18]: store=0x4018C0, end=0x4018C7, level=-1, width=4
 * registration.state_store[19]: store=0x401902, end=0x401909, level=7, width=4
 * registration.state_store[20]: store=0x40190A, end=0x401911, level=8, width=4
 * registration.state_store[21]: store=0x401934, end=0x40193B, level=7, width=4
 * registration.state_store[22]: store=0x401960, end=0x401967, level=-1, width=4
 * registration.state_store[23]: store=0x40197F, end=0x401986, level=-1, width=4
 * registration.state_store[24]: store=0x4019C1, end=0x4019C8, level=9, width=4
 * registration.state_store[25]: store=0x4019DF, end=0x4019E6, level=-1, width=4
 * registration.state_store[26]: store=0x401A21, end=0x401A28, level=-1, width=4
 * registration.state_store[27]: store=0x401A63, end=0x401A6A, level=10, width=4
 * registration.state_store[28]: store=0x401A86, end=0x401A8D, level=-1, width=4
 * registration.state_store[29]: store=0x401AC8, end=0x401ACF, level=-1, width=4
 * registration.state_store[30]: store=0x401B0A, end=0x401B11, level=11, width=4
 * registration.state_store[31]: store=0x401B23, end=0x401B2A, level=-1, width=4
 * registration.state_store[32]: store=0x401B65, end=0x401B6C, level=-1, width=4
 * registration.state_store[33]: store=0x401BA7, end=0x401BAE, level=12, width=4
 * registration.state_store[34]: store=0x401BC3, end=0x401BCA, level=-1, width=4
 * registration.state_store[35]: store=0x401C05, end=0x401C0C, level=-1, width=4
 * registration.state_store[36]: store=0x401C47, end=0x401C4E, level=13, width=4
 * registration.state_store[37]: store=0x401C5C, end=0x401C63, level=-1, width=4
 * registration.state_store[38]: store=0x401CA2, end=0x401CA9, level=14, width=4
 * registration.state_store[39]: store=0x401CB4, end=0x401CBB, level=-1, width=4
 * registration.state_store[40]: store=0x401D19, end=0x401D20, level=-1, width=4
 * registration.state_store[41]: store=0x401D20, end=0x401D27, level=-1, width=4
 * registration.state_store[42]: store=0x401D62, end=0x401D69, level=15, width=4
 * registration.state_store[43]: store=0x401D7C, end=0x401D83, level=-1, width=4
 * registration.state_store[44]: store=0x401DC2, end=0x401DC9, level=16, width=4
 * registration.state_store[45]: store=0x401DD4, end=0x401DDB, level=-1, width=4
 * registration.state_store[46]: store=0x401E39, end=0x401E40, level=-1, width=4
 * registration.state_store[47]: store=0x401E40, end=0x401E47, level=-1, width=4
 * registration.state_store[48]: store=0x401E82, end=0x401E89, level=17, width=4
 * registration.state_store[49]: store=0x401E8A, end=0x401E91, level=18, width=4
 * registration.state_store[50]: store=0x401E9F, end=0x401EA6, level=17, width=4
 * registration.state_store[51]: store=0x401EF2, end=0x401EF9, level=17, width=4
 * registration.state_store[52]: store=0x401EFA, end=0x401F01, level=-1, width=4
 * registration.state_store[53]: store=0x401F4D, end=0x401F54, level=19, width=4
 * registration.state_store[54]: store=0x401F55, end=0x401F5C, level=20, width=4
 * registration.state_store[55]: store=0x401F66, end=0x401F6D, level=19, width=4
 * registration.state_store[56]: store=0x401F93, end=0x401F9A, level=-1, width=4
 * registration.state_store[57]: store=0x401FE6, end=0x401FED, level=21, width=4
 * registration.state_store[58]: store=0x401FEE, end=0x401FF5, level=22, width=4
 * registration.state_store[59]: store=0x401FF6, end=0x401FFD, level=23, width=4
 * registration.state_store[60]: store=0x402014, end=0x40201B, level=22, width=4
 * registration.state_store[61]: store=0x402040, end=0x402047, level=22, width=4
 * registration.state_store[62]: store=0x402048, end=0x40204F, level=21, width=4
 * registration.state_store[63]: store=0x402061, end=0x402068, level=-1, width=4
 * registration.state_store[64]: store=0x4020B4, end=0x4020BB, level=24, width=4
 * registration.state_store[65]: store=0x4020BC, end=0x4020C3, level=25, width=4
 * registration.state_store[66]: store=0x4020CD, end=0x4020D4, level=24, width=4
 * registration.state_store[67]: store=0x4020E8, end=0x4020EF, level=24, width=4
 * registration.state_store[68]: store=0x4020F3, end=0x4020FA, level=-1, width=4
 * registration.state_store[69]: store=0x402146, end=0x40214D, level=26, width=4
 * registration.state_store[70]: store=0x402168, end=0x40216F, level=-1, width=4
 * registration.state_store[71]: store=0x4021BB, end=0x4021C2, level=27, width=4
 * registration.state_store[72]: store=0x4021D8, end=0x4021DF, level=-1, width=4
 * registration.state_store[73]: store=0x4022C9, end=0x4022D0, level=28, width=4
 * registration.state_store[74]: store=0x4022DA, end=0x4022E1, level=-1, width=4
 * registration.state_store[75]: store=0x402346, end=0x40234D, level=29, width=4
 * registration.state_store[76]: store=0x402383, end=0x40238A, level=-1, width=4
 * registration.state_store[77]: store=0x402414, end=0x40241B, level=30, width=4
 * registration.state_store[78]: store=0x40241C, end=0x402423, level=31, width=4
 * registration.state_store[79]: store=0x40243E, end=0x402445, level=30, width=4
 * registration.state_store[80]: store=0x402465, end=0x40246C, level=-1, width=4
 * registration.state_store[81]: store=0x402480, end=0x402487, level=-1, width=4
 * registration.state_store[82]: store=0x4024F2, end=0x4024F9, level=32, width=4
 * registration.state_store[83]: store=0x4024FA, end=0x402501, level=33, width=4
 * registration.state_store[84]: store=0x402502, end=0x402509, level=34, width=4
 * registration.state_store[85]: store=0x40250A, end=0x402511, level=35, width=4
 * registration.state_store[86]: store=0x40252C, end=0x402533, level=34, width=4
 * registration.state_store[87]: store=0x402545, end=0x40254C, level=33, width=4
 * registration.state_store[88]: store=0x40256C, end=0x402573, level=32, width=4
 * registration.state_store[89]: store=0x402585, end=0x40258C, level=-1, width=4
 * registration.state_store[90]: store=0x4025A0, end=0x4025A7, level=-1, width=4
 * registration.state_store[91]: store=0x402612, end=0x402619, level=36, width=4
 * registration.state_store[92]: store=0x40261A, end=0x402621, level=37, width=4
 * registration.state_store[93]: store=0x402622, end=0x402629, level=38, width=4
 * registration.state_store[94]: store=0x402646, end=0x40264D, level=37, width=4
 * registration.state_store[95]: store=0x40265F, end=0x402666, level=36, width=4
 * registration.state_store[96]: store=0x402678, end=0x40267F, level=-1, width=4
 * registration.state_store[97]: store=0x402693, end=0x40269A, level=-1, width=4
 * registration.state_store[98]: store=0x402705, end=0x40270C, level=39, width=4
 * registration.state_store[99]: store=0x40270D, end=0x402714, level=40, width=4
 * registration.state_store[100]: store=0x402715, end=0x40271C, level=41, width=4
 * registration.state_store[101]: store=0x40271D, end=0x402724, level=42, width=4
 * registration.state_store[102]: store=0x402741, end=0x402748, level=41, width=4
 * registration.state_store[103]: store=0x40275A, end=0x402761, level=40, width=4
 * registration.state_store[104]: store=0x402781, end=0x402788, level=39, width=4
 * registration.state_store[105]: store=0x40279A, end=0x4027A1, level=-1, width=4
 * registration.state_store[106]: store=0x4027B5, end=0x4027BC, level=-1, width=4
 * registration.state_store[107]: store=0x402802, end=0x402809, level=43, width=4
 * registration.state_store[108]: store=0x40280A, end=0x402811, level=44, width=4
 * registration.state_store[109]: store=0x402827, end=0x40282E, level=43, width=4
 * registration.state_store[110]: store=0x40284D, end=0x402854, level=43, width=4
 * registration.state_store[111]: store=0x402855, end=0x40285C, level=-1, width=4
 * registration.state_store[112]: store=0x402870, end=0x402877, level=-1, width=4
 * registration.state_store[113]: store=0x4028B2, end=0x4028B9, level=45, width=4
 * registration.state_store[114]: store=0x4028D9, end=0x4028E0, level=-1, width=4
 * registration.state_store[115]: store=0x40291B, end=0x402922, level=-1, width=4
 * registration.state_store[116]: store=0x40298F, end=0x402996, level=46, width=4
 * registration.state_store[117]: store=0x40299F, end=0x4029A6, level=-1, width=4
 * registration.state_store[118]: store=0x4029B4, end=0x4029BB, level=-1, width=4
 * registration.state_store[119]: store=0x4029CF, end=0x4029D6, level=-1, width=4
 * registration.state_store[120]: store=0x402A34, end=0x402A3B, level=47, width=4
 * registration.state_store[121]: store=0x402A60, end=0x402A67, level=-1, width=4
 * registration.state_store[122]: store=0x402ADA, end=0x402AE1, level=48, width=4
 * registration.state_store[123]: store=0x402AE2, end=0x402AE9, level=49, width=4
 * registration.state_store[124]: store=0x402AF2, end=0x402AF9, level=-1, width=4
 * registration.state_store[125]: store=0x402B07, end=0x402B0E, level=48, width=4
 * registration.state_store[126]: store=0x402B22, end=0x402B29, level=48, width=4
 * registration.state_store[127]: store=0x402B33, end=0x402B3A, level=-1, width=4
 * registration.state_store[128]: store=0x402B4E, end=0x402B55, level=-1, width=4
 * registration.state_store[129]: store=0x402BB6, end=0x402BBD, level=50, width=4
 * registration.state_store[130]: store=0x402BBE, end=0x402BC5, level=51, width=4
 * registration.state_store[131]: store=0x402BEA, end=0x402BF1, level=50, width=4
 * registration.state_store[132]: store=0x402C0C, end=0x402C13, level=-1, width=4
 * registration.state_store[133]: store=0x402C85, end=0x402C8C, level=52, width=4
 * registration.state_store[134]: store=0x402C9E, end=0x402CA5, level=-1, width=4
 * registration.state_store[135]: store=0x402D19, end=0x402D20, level=53, width=4
 * registration.state_store[136]: store=0x402D21, end=0x402D28, level=54, width=4
 * registration.state_store[137]: store=0x402D3A, end=0x402D41, level=53, width=4
 * registration.state_store[138]: store=0x402D70, end=0x402D77, level=-1, width=4
 * registration.state_store[139]: store=0x402DE9, end=0x402DF0, level=55, width=4
 * registration.state_store[140]: store=0x402DF1, end=0x402DF8, level=56, width=4
 * registration.state_store[141]: store=0x402E0A, end=0x402E11, level=55, width=4
 * registration.state_store[142]: store=0x402E2C, end=0x402E33, level=-1, width=4
 * registration.state_store[143]: store=0x402EA7, end=0x402EAE, level=57, width=4
 * registration.state_store[144]: store=0x402EB7, end=0x402EBE, level=-1, width=4
 * registration.state_store[145]: store=0x402ECC, end=0x402ED3, level=-1, width=4
 * registration.state_store[146]: store=0x402EE7, end=0x402EEE, level=-1, width=4
 * registration.state_store[147]: store=0x402F4C, end=0x402F53, level=58, width=4
 * registration.state_store[148]: store=0x402F78, end=0x402F7F, level=-1, width=4
 * registration.state_store[149]: store=0x402FF2, end=0x402FF9, level=59, width=4
 * registration.state_store[150]: store=0x402FFA, end=0x403001, level=60, width=4
 * registration.state_store[151]: store=0x40300A, end=0x403011, level=-1, width=4
 * registration.state_store[152]: store=0x40301F, end=0x403026, level=59, width=4
 * registration.state_store[153]: store=0x40303A, end=0x403041, level=59, width=4
 * registration.state_store[154]: store=0x40304B, end=0x403052, level=-1, width=4
 * registration.state_store[155]: store=0x403066, end=0x40306D, level=-1, width=4
 * registration.state_store[156]: store=0x4030CE, end=0x4030D5, level=61, width=4
 * registration.state_store[157]: store=0x4030D6, end=0x4030DD, level=62, width=4
 * registration.state_store[158]: store=0x403102, end=0x403109, level=61, width=4
 * registration.state_store[159]: store=0x403124, end=0x40312B, level=-1, width=4
 * registration.state_store[160]: store=0x40319D, end=0x4031A4, level=63, width=4
 * registration.state_store[161]: store=0x4031B6, end=0x4031BD, level=-1, width=4
 * registration.state_store[162]: store=0x403231, end=0x403238, level=64, width=4
 * registration.state_store[163]: store=0x403239, end=0x403240, level=65, width=4
 * registration.state_store[164]: store=0x403252, end=0x403259, level=64, width=4
 * registration.state_store[165]: store=0x403288, end=0x40328F, level=-1, width=4
 * registration.state_store[166]: store=0x403301, end=0x403308, level=66, width=4
 * registration.state_store[167]: store=0x403309, end=0x403310, level=67, width=4
 * registration.state_store[168]: store=0x403322, end=0x403329, level=66, width=4
 * registration.state_store[169]: store=0x403344, end=0x40334B, level=-1, width=4
 * registration.state_store[170]: store=0x4033CD, end=0x4033D4, level=68, width=4
 * registration.state_store[171]: store=0x4033DD, end=0x4033E4, level=-1, width=4
 * registration.state_store[172]: store=0x4033F2, end=0x4033F9, level=-1, width=4
 * registration.state_store[173]: store=0x40340D, end=0x403414, level=-1, width=4
 * registration.state_store[174]: store=0x40347E, end=0x403485, level=69, width=4
 * registration.state_store[175]: store=0x4034AA, end=0x4034B1, level=-1, width=4
 * registration.state_store[176]: store=0x403532, end=0x403539, level=70, width=4
 * registration.state_store[177]: store=0x40353A, end=0x403541, level=71, width=4
 * registration.state_store[178]: store=0x40354A, end=0x403551, level=-1, width=4
 * registration.state_store[179]: store=0x40355F, end=0x403566, level=70, width=4
 * registration.state_store[180]: store=0x40357A, end=0x403581, level=70, width=4
 * registration.state_store[181]: store=0x40358B, end=0x403592, level=-1, width=4
 * registration.state_store[182]: store=0x4035A6, end=0x4035AD, level=-1, width=4
 * registration.state_store[183]: store=0x40361A, end=0x403621, level=72, width=4
 * registration.state_store[184]: store=0x403622, end=0x403629, level=73, width=4
 * registration.state_store[185]: store=0x40364E, end=0x403655, level=72, width=4
 * registration.state_store[186]: store=0x403670, end=0x403677, level=-1, width=4
 * registration.state_store[187]: store=0x4036F2, end=0x4036F9, level=74, width=4
 * registration.state_store[188]: store=0x40370B, end=0x403712, level=-1, width=4
 * registration.state_store[189]: store=0x403795, end=0x40379C, level=75, width=4
 * registration.state_store[190]: store=0x40379D, end=0x4037A4, level=76, width=4
 * registration.state_store[191]: store=0x4037B6, end=0x4037BD, level=75, width=4
 * registration.state_store[192]: store=0x4037EC, end=0x4037F3, level=-1, width=4
 * registration.state_store[193]: store=0x40386E, end=0x403875, level=77, width=4
 * registration.state_store[194]: store=0x403876, end=0x40387D, level=78, width=4
 * registration.state_store[195]: store=0x40388F, end=0x403896, level=77, width=4
 * registration.state_store[196]: store=0x4038B1, end=0x4038B8, level=-1, width=4
 * registration.state_store[197]: store=0x403912, end=0x403919, level=79, width=4
 * registration.state_store[198]: store=0x40394B, end=0x403952, level=-1, width=4
 * registration.state_store[199]: store=0x4039B1, end=0x4039B8, level=80, width=4
 * registration.state_store[200]: store=0x403A02, end=0x403A09, level=-1, width=4
 * registration.state_store[201]: store=0x403A68, end=0x403A6F, level=81, width=4
 * registration.state_store[202]: store=0x403AA4, end=0x403AAB, level=-1, width=4
 * registration.state_store[203]: store=0x403B0A, end=0x403B11, level=82, width=4
 * registration.state_store[204]: store=0x403B1C, end=0x403B23, level=83, width=4
 * registration.state_store[205]: store=0x403B55, end=0x403B5C, level=82, width=4
 * registration.state_store[206]: store=0x403BA8, end=0x403BAF, level=-1, width=4
 * registration.state_store[207]: store=0x403C0E, end=0x403C15, level=84, width=4
 * registration.state_store[208]: store=0x403C20, end=0x403C27, level=85, width=4
 * registration.state_store[209]: store=0x403C59, end=0x403C60, level=84, width=4
 * registration.state_store[210]: store=0x403C87, end=0x403C8E, level=84, width=4
 * registration.state_store[211]: store=0x403C9B, end=0x403CA2, level=-1, width=4
 * registration.state_store[212]: store=0x403D01, end=0x403D08, level=86, width=4
 * registration.state_store[213]: store=0x403D23, end=0x403D2A, level=-1, width=4
 * registration.state_store[214]: store=0x403D34, end=0x403D3B, level=87, width=4
 * registration.state_store[215]: store=0x403D4F, end=0x403D56, level=-1, width=4
 * registration.state_store[216]: store=0x403D7A, end=0x403D81, level=-1, width=4
 * registration.state_store[217]: store=0x403DBC, end=0x403DC3, level=88, width=4
 * registration.state_store[218]: store=0x403DD7, end=0x403DDE, level=-1, width=4
 * registration.state_store[219]: store=0x403DF9, end=0x403E00, level=89, width=4
 * registration.state_store[220]: store=0x403E14, end=0x403E1B, level=-1, width=4
 * registration.state_store[221]: store=0x403E95, end=0x403E9C, level=90, width=4
 * registration.state_store[222]: store=0x403EB7, end=0x403EBE, level=-1, width=4
 * registration.state_store[223]: store=0x403EC8, end=0x403ECF, level=91, width=4
 * registration.state_store[224]: store=0x403EEA, end=0x403EF1, level=-1, width=4
 * registration.state_store[225]: store=0x403F06, end=0x403F0D, level=-1, width=4
 * registration.state_store[226]: store=0x403F0D, end=0x403F14, level=-1, width=4
 * registration.state_store[227]: store=0x403F4F, end=0x403F56, level=92, width=4
 * registration.state_store[228]: store=0x403F57, end=0x403F5E, level=93, width=4
 * registration.state_store[229]: store=0x403F5F, end=0x403F66, level=92, width=4
 * registration.state_store[230]: store=0x403F69, end=0x403F70, level=92, width=4
 * registration.state_store[231]: store=0x403F84, end=0x403F8B, level=92, width=4
 * registration.state_store[232]: store=0x403F9D, end=0x403FA4, level=-1, width=4
 * registration.state_store[233]: store=0x403FB8, end=0x403FBF, level=-1, width=4
 * registration.state_store[234]: store=0x40403E, end=0x404045, level=94, width=4
 * registration.state_store[235]: store=0x404064, end=0x40406B, level=95, width=4
 * registration.state_store[236]: store=0x40408A, end=0x404091, level=94, width=4
 * registration.state_store[237]: store=0x4040A5, end=0x4040AC, level=94, width=4
 * registration.state_store[238]: store=0x4040AD, end=0x4040B4, level=-1, width=4
 * registration.state_store[239]: store=0x4040C8, end=0x4040CF, level=-1, width=4
 * registration.state_store[240]: store=0x404120, end=0x404127, level=96, width=4
 * registration.state_store[241]: store=0x404128, end=0x40412F, level=97, width=4
 * registration.state_store[242]: store=0x404139, end=0x404140, level=96, width=4
 * registration.state_store[243]: store=0x404163, end=0x40416A, level=-1, width=4
 * registration.state_store[244]: store=0x40417E, end=0x404185, level=-1, width=4
 * registration.state_store[245]: store=0x4041C0, end=0x4041C7, level=98, width=4
 * registration.state_store[246]: store=0x4041C8, end=0x4041CF, level=99, width=4
 * registration.state_store[247]: store=0x4041EA, end=0x4041F1, level=98, width=4
 * registration.state_store[248]: store=0x404214, end=0x40421B, level=-1, width=4
 * registration.state_store[249]: store=0x40422F, end=0x404236, level=-1, width=4
 * registration.state_store[250]: store=0x404271, end=0x404278, level=100, width=4
 * registration.state_store[251]: store=0x404279, end=0x404280, level=101, width=4
 * registration.state_store[252]: store=0x40428A, end=0x404291, level=100, width=4
 * registration.state_store[253]: store=0x4042BB, end=0x4042C2, level=-1, width=4
 * registration.state_store[254]: store=0x4042D6, end=0x4042DD, level=-1, width=4
 * registration.state_store[255]: store=0x404318, end=0x40431F, level=102, width=4
 * registration.state_store[256]: store=0x404320, end=0x404327, level=103, width=4
 * registration.state_store[257]: store=0x404349, end=0x404350, level=102, width=4
 * registration.state_store[258]: store=0x40437A, end=0x404381, level=-1, width=4
 * registration.state_store[259]: store=0x404395, end=0x40439C, level=-1, width=4
 * registration.state_store[260]: store=0x4043D0, end=0x4043D7, level=104, width=4
 * registration.state_store[261]: store=0x4043D8, end=0x4043DF, level=105, width=4
 * registration.state_store[262]: store=0x4043EF, end=0x4043F6, level=104, width=4
 * registration.state_store[263]: store=0x4043FE, end=0x404405, level=106, width=4
 * registration.state_store[264]: store=0x40440D, end=0x404414, level=104, width=4
 * registration.state_store[265]: store=0x404445, end=0x40444C, level=-1, width=4
 * registration.state_store[266]: store=0x404460, end=0x404467, level=-1, width=4
 * registration.state_store[267]: store=0x40449B, end=0x4044A2, level=107, width=4
 * registration.state_store[268]: store=0x4044A3, end=0x4044AA, level=108, width=4
 * registration.state_store[269]: store=0x4044BC, end=0x4044C3, level=107, width=4
 * registration.state_store[270]: store=0x4044CB, end=0x4044D2, level=109, width=4
 * registration.state_store[271]: store=0x4044DA, end=0x4044E1, level=107, width=4
 * registration.state_store[272]: store=0x404514, end=0x40451B, level=-1, width=4
 * registration.state_store[273]: store=0x40452F, end=0x404536, level=-1, width=4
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
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[0];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[0] /* "Start of exception test\n" */, 0);
    stack_storage->var_m2C = 0;
    stack_storage->var_m38 = 0;
    stack_storage->var_m38 = stack_storage->var_m38 + 0xFFF;
    stack_storage->var_m28 = (uintptr_t)&stack_storage->var_m20;
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[28];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[28] /* "    test1..." */, 0);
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[44];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[44] /* "failed, count = %d\n" */, t79_5);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[64];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[64] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[76];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[76] /* "    test2..." */, 0);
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[92];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[92] /* "failed, count = %d\n" */, t79_13);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[112];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[112] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[124];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[124] /* "    test3..." */, 0);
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[140];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[140] /* "failed, count = %d\n" */, t79_19);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[160];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[160] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[172];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[172] /* "    test4..." */, 0);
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[188];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[188] /* "failed, count = %d\n" */, t79_25);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[208];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[208] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[220];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[220] /* "    test5..." */, 0);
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[236];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[236] /* "failed, count = %d\n" */, t79_36);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[256];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[256] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[268];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[268] /* "    test6..." */, 0);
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
            /* finally handler @ 0x401890 */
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[284];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[284] /* "failed, count = %d\n" */, t79_45);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[304];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[304] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[316];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[316] /* "    test7..." */, 0);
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
            /* finally handler @ 0x40194C */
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[332];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[332] /* "failed, count = %d\n" */, t79_59);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[352];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[352] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[364];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[364] /* "    test8..." */, 0);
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[380];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[380] /* "failed, count = %d\n" */, t79_69);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[400];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[400] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[412];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[412] /* "    test9..." */, 0);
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[428];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[428] /* "failed, count = %d\n" */, t79_81);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[448];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[448] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[460];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[460] /* "    test10..." */, 0);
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[476];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[476] /* "failed, count = %d\n" */, t79_91);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[496];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[496] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[508];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[508] /* "    test11..." */, 0);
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[524];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[524] /* "failed, count = %d\n" */, t79_103);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[544];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[544] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[556];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[556] /* "    test12..." */, 0);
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
                *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[572];
                sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[572] /* "failed, count = %d\n" */, t79_118);
            } else {
                *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[592];
                sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[592] /* "succeeded..." */, 0);
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_121 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_121;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[608];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[608] /* "failed, count = %d\n" */, t79_121);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[628];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[628] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[640];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[640] /* "    test13..." */, 0);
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
                *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[656];
                sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[656] /* "failed, count = %d\n" */, t79_138);
            } else {
                *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[676];
                sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[676] /* "succeeded..." */, 0);
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_141 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_141;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[692];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[692] /* "failed, count = %d\n" */, t79_141);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[712];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[712] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[724];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[724] /* "    test14..." */, 0);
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
            goto L_401EF0;
        }
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x401F08 */
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    goto L_401F12;
L_401EF0:
    ;
L_401F12:
    ;
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_152 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_152;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[740];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[740] /* "failed, count = %d\n" */, t79_152);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[760];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[760] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[772];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[772] /* "    test15..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_401F82;
        #endif
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x401F74 */
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_401F82;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_401F82:
        __asm { fwait };
        goto L_401F8C;
    } __finally {
        /* finally handler @ 0x401FA1 */
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
L_401F8C:
    ;
    if ((int32_t)stack_storage->var_m20 != 3) {
        t79_158 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_158;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[788];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[788] /* "failed, count = %d\n" */, t79_158);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[808];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[808] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[820];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[820] /* "    test16..." */, 0);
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
                goto L_40203E;
            }
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x402056 */
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
        }
        goto L_402060;
L_40203E:
        ;
L_402060:
        ;
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x40206F */
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    if ((int32_t)stack_storage->var_m20 != 4) {
        t79_166 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_166;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[836];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[836] /* "failed, count = %d\n" */, t79_166);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[856];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[856] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[868];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[868] /* "    test17..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4020E4;
        #endif
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4020DB */
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_4020E4;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_4020E4:
        ;
        __asm { fwait };
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x402101 */
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    if ((int32_t)stack_storage->var_m20 != 3) {
        t79_172 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_172;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[884];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[884] /* "failed, count = %d\n" */, t79_172);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[904];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[904] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[916];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[916] /* "    test18..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uintptr_t)&stack_storage->var_m20;
        *(uint32_t *)&stack_storage->var_m138 = 0xC0000005;
        sub_401250(0xC0000005, (void*)(uintptr_t)((uintptr_t)&stack_storage->var_m20));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x402176 */
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    if ((int32_t)stack_storage->var_m20 != 4) {
        t79_176 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_176;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[932];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[932] /* "failed, count = %d\n" */, t79_176);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[952];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[952] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[964];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[964] /* "    test19..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uintptr_t)&stack_storage->var_m20;
        sub_401490((void*)(uintptr_t)((uintptr_t)&stack_storage->var_m20));
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x4021E6 */
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }
    if ((int32_t)stack_storage->var_m20 != 5) {
        t79_180 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_180;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[980];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[980] /* "failed, count = %d\n" */, t79_180);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1000];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1000] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1012];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1012] /* "    test20..." */, 0);
    stack_storage->var_m20 = 0;
    t79_182 = stack_storage->var_m8;
    *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_182;
    *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)sub_407C78;
    stack_storage->var_m13C = 2;
    if (!__neverd_eh3_setjmp((int32_t *)&stack_storage->var_m124, 2, sub_407C78, t79_182)) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 1;
        *(uint32_t *)&stack_storage->var_m138 = (uintptr_t)&stack_storage->var_m124;
        __neverd_eh_resume_jump((int32_t *)&stack_storage->var_m124, 1);
    }
    stack_storage->var_m20 = stack_storage->var_m20 + 1;
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_187 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_187;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1028];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1028] /* "failed, count = %d\n" */, t79_187);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1048];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1048] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1060];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1060] /* "    test21..." */, 0);
    stack_storage->var_m20 = 0;
    t79_189 = stack_storage->var_m8;
    *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_189;
    *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)sub_407C78;
    stack_storage->var_m13C = 2;
    if (!__neverd_eh3_setjmp((int32_t *)&stack_storage->var_m124, 2, sub_407C78, t79_189)) {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4022E8 */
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1076];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1076] /* "failed, count = %d\n" */, t79_193);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1096];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1096] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1108];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1108] /* "    test22..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        t79_195 = stack_storage->var_m8;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_195;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)sub_407C78;
        stack_storage->var_m13C = 2;
        if (!__neverd_eh3_setjmp((int32_t *)&stack_storage->var_m124, 2, sub_407C78, t79_195)) {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
        } else {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
        }
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x402391 */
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1124];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1124] /* "failed, count = %d\n" */, t79_199);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1144];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1144] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1156];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1156] /* "    test23..." */, 0);
    stack_storage->var_m20 = 0;
    t79_201 = stack_storage->var_m8;
    *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_201;
    *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)sub_407C78;
    stack_storage->var_m13C = 2;
    if (!__neverd_eh3_setjmp((int32_t *)&stack_storage->var_m124, 2, sub_407C78, t79_201)) {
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
                /* finally handler @ 0x40244C */
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
                *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 1;
                *(int32_t *)&stack_storage->var_m138 = (uintptr_t)&stack_storage->var_m124;
                __neverd_eh_resume_jump((int32_t *)&stack_storage->var_m124, 1);
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            goto L_402492;
        }
    }
    stack_storage->var_m20 = stack_storage->var_m20 + 1;
L_402492:
    ;
    if ((int32_t)stack_storage->var_m20 != 3) {
        t79_218 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_218;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1172];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1172] /* "failed, count = %d\n" */, t79_218);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1192];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1192] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1204];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1204] /* "    test24..." */, 0);
    stack_storage->var_m20 = 0;
    t79_220 = stack_storage->var_m8;
    *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_220;
    *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)sub_407C78;
    stack_storage->var_m13C = 2;
    if (!__neverd_eh3_setjmp((int32_t *)&stack_storage->var_m124, 2, sub_407C78, t79_220)) {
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
                        /* finally handler @ 0x40253A */
                        stack_storage->var_m20 = stack_storage->var_m20 + 1;
                    }
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402553 */
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 1;
                    *(int32_t *)&stack_storage->var_m138 = (uintptr_t)&stack_storage->var_m124;
                    __neverd_eh_resume_jump((int32_t *)&stack_storage->var_m124, 1);
                }
            } __finally {
                /* finally handler @ 0x40257A */
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            goto L_4025B2;
        }
    }
    stack_storage->var_m20 = stack_storage->var_m20 + 1;
L_4025B2:
    ;
    if ((int32_t)stack_storage->var_m20 != 5) {
        t79_230 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_230;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1220];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1220] /* "failed, count = %d\n" */, t79_230);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1240];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1240] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1252];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1252] /* "    test25..." */, 0);
    stack_storage->var_m20 = 0;
    t79_232 = stack_storage->var_m8;
    *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_232;
    *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)sub_407C78;
    stack_storage->var_m13C = 2;
    if (__neverd_eh3_setjmp((int32_t *)&stack_storage->var_m124, 2, sub_407C78, t79_232)) {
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
                    /* finally handler @ 0x402654 */
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40266D */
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1268];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1268] /* "failed, count = %d\n" */, t79_242);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1288];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1288] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1300];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1300] /* "    test26..." */, 0);
    stack_storage->var_m20 = 0;
    t79_244 = stack_storage->var_m8;
    *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_244;
    *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)sub_407C78;
    stack_storage->var_m13C = 2;
    if (!__neverd_eh3_setjmp((int32_t *)&stack_storage->var_m124, 2, sub_407C78, t79_244)) {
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
                        /* finally handler @ 0x40274F */
                        stack_storage->var_m20 = stack_storage->var_m20 + 1;
                    }
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402768 */
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 1;
                    *(uint32_t *)&stack_storage->var_m138 = (uintptr_t)&stack_storage->var_m124;
                    __neverd_eh_resume_jump((int32_t *)&stack_storage->var_m124, 1);
                }
            } __finally {
                /* finally handler @ 0x40278F */
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            goto L_4027C7;
        }
    }
    stack_storage->var_m20 = stack_storage->var_m20 + 1;
L_4027C7:
    ;
    if ((int32_t)stack_storage->var_m20 != 8) {
        t79_256 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_256;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1316];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1316] /* "failed, count = %d\n" */, t79_256);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1336];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1336] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1348];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1348] /* "    test27..." */, 0);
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1364];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1364] /* "failed, count = %d\n" */, t79_266);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1384];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1384] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1396];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1396] /* "    test28..." */, 0);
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1412];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1412] /* "failed, count = %d\n" */, t79_277);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1432];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1432] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1444];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1444] /* "    test29..." */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1460];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1460] /* "skipped\n" */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1472];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1472] /* "    test30..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    goto L_402988;
    while (1) {
        t79_278 = stack_storage->var_m24;
        stack_storage->var_m24 = t79_278 + 1;
L_402988:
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
            goto L_402988;
        }
        break;
    }
    if ((int32_t)stack_storage->var_m20 != 0xF) {
        t79_283 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_283;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1488];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1488] /* "failed, count = %d\n" */, t79_283);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1508];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1508] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1520];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1520] /* "    test31..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    goto L_402A2D;
L_402A52:
    ;
    while (1) {
        stack_storage->var_m24 = stack_storage->var_m24 + 1;
L_402A2D:
        ;
        if (stack_storage->var_m24 < 10) {
            __asm { fwait };
            __try {
                if (((int32_t)stack_storage->var_m24 & 1) == 0) {
                    __asm { fwait };
                    goto L_402A52;
                }
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x402A6E */
                stack_storage->var_m20 = stack_storage->var_m20 + 2;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            continue;
        }
        if ((int32_t)stack_storage->var_m20 != 0x28) {
            t79_291 = (int32_t)stack_storage->var_m20;
            *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_291;
            *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1536];
            sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1536] /* "failed, count = %d\n" */, t79_291);
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1556];
            sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1556] /* "succeeded\n" */, 0);
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1568];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1568] /* "    test32..." */, 0);
        stack_storage->var_m20 = 0;
        stack_storage->var_m24 = 0;
        goto L_402ACF;
    }
    while (1) {
        t79_296 = stack_storage->var_m24;
        stack_storage->var_m24 = t79_296 + 1;
L_402ACF:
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
            goto L_402ACF;
        }
        break;
    }
    if ((int32_t)stack_storage->var_m20 != 0x1E) {
        t79_301 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_301;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1584];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1584] /* "failed, count = %d\n" */, t79_301);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1604];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1604] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1616];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1616] /* "    test33..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    goto L_402BAF;
L_402BDC:
    ;
    while (1) {
        stack_storage->var_m24 = stack_storage->var_m24 + 1;
L_402BAF:
        ;
        if (stack_storage->var_m24 < 10) {
            __asm { fwait };
            __try {
                __asm { fwait };
                __try {
                    if (((int32_t)stack_storage->var_m24 & 1) == 0) {
                        __asm { fwait };
                        goto L_402BDC;
                    }
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402BF8 */
                    stack_storage->var_m20 = stack_storage->var_m20 + 2;
                }
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x402C1A */
                stack_storage->var_m20 = stack_storage->var_m20 + 4;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
            continue;
        }
        if ((int32_t)stack_storage->var_m20 != 0x69) {
            t79_310 = (int32_t)stack_storage->var_m20;
            *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_310;
            *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1632];
            sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1632] /* "failed, count = %d\n" */, t79_310);
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1652];
            sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1652] /* "succeeded\n" */, 0);
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1664];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1664] /* "    test34..." */, 0);
        stack_storage->var_m20 = 0;
        stack_storage->var_m24 = 0;
        goto L_402C7E;
    }
L_402C75:
    ;
    stack_storage->var_m24 = stack_storage->var_m24 + 1;
L_402C7E:
    ;
    if (stack_storage->var_m24 < 10) {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402C75;
        #endif
        __try {
            if (((int32_t)stack_storage->var_m24 & 1) == 0) {
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
            }
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x402CAC */
            stack_storage->var_m20 = stack_storage->var_m20 + 2;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_402C75;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    }
    if ((int32_t)stack_storage->var_m20 != 0x19) {
        t79_323 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_323;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1680];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1680] /* "failed, count = %d\n" */, t79_323);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1700];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1700] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1712];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1712] /* "    test35..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    goto L_402D12;
    while (1) {
        stack_storage->var_m24 = stack_storage->var_m24 + 1;
L_402D12:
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
                    if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402D56;
                #endif
                __try {
                    if (((int32_t)stack_storage->var_m24 & 1) == 0) {
                        stack_storage->var_m20 = stack_storage->var_m20 + 1;
                    }
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x402D48 */
                    stack_storage->var_m20 = stack_storage->var_m20 + 2;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_402D56;
                    #endif
                }
                #if defined(__clang__) && defined(_MSC_VER)
                }
                #endif
L_402D56:
                __asm { fwait };
                continue;
            } __finally {
                /* finally handler @ 0x402D7E */
                stack_storage->var_m20 = stack_storage->var_m20 + 5;
            }
        }
        break;
    }
    if ((int32_t)stack_storage->var_m20 != 0x4B) {
        t79_331 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_331;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1728];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1728] /* "failed, count = %d\n" */, t79_331);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1748];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1748] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1760];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1760] /* "    test36..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    goto L_402DE2;
L_402DD9:
    ;
    stack_storage->var_m24 = stack_storage->var_m24 + 1;
L_402DE2:
    ;
    if (stack_storage->var_m24 < 10) {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_402DD9;
        #endif
        __try {
            __asm { fwait };
            __try {
                if (((int32_t)stack_storage->var_m24 & 1) == 0) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x402E18 */
                stack_storage->var_m20 = stack_storage->var_m20 + 2;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 4;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x402E3A */
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_402DD9;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    }
    if ((int32_t)stack_storage->var_m20 != 0x73) {
        t79_342 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_342;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1776];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1776] /* "failed, count = %d\n" */, t79_342);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1796];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1796] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1808];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1808] /* "    test37..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    while (1) {
        if (stack_storage->var_m24 < 10) {
            __asm { fwait };
            __try {
                if ((int32_t)stack_storage->var_m24 & 1) {
                    __asm { fwait };
                    goto L_402EF9;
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
L_402EF9:
    ;
    if ((int32_t)stack_storage->var_m20 != 3) {
        t79_351 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_351;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1824];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1824] /* "failed, count = %d\n" */, t79_351);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1844];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1844] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1856];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1856] /* "    test38..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    while (1) {
        if (stack_storage->var_m24 < 10) {
            __asm { fwait };
            __try {
                if ((int32_t)stack_storage->var_m24 & 1) {
                    __asm { fwait };
                    goto L_402F6A;
                }
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x402F86 */
                stack_storage->var_m20 = stack_storage->var_m20 + 2;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            stack_storage->var_m24 = stack_storage->var_m24 + 1;
            continue;
        }
        break;
    }
L_402F6A:
    ;
    if ((int32_t)stack_storage->var_m20 != 8) {
        t79_359 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_359;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1872];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1872] /* "failed, count = %d\n" */, t79_359);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1892];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1892] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1904];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1904] /* "    test39..." */, 0);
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
                        goto L_40307B;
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
L_40307B:
    ;
    if ((int32_t)stack_storage->var_m20 != 6) {
        t79_369 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_369;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1920];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1920] /* "failed, count = %d\n" */, t79_369);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1940];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1940] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1952];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1952] /* "    test40..." */, 0);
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
                        goto L_4030F4;
                    }
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                    __asm { fwait };
                } __finally {
                    /* finally handler @ 0x403110 */
                    stack_storage->var_m20 = stack_storage->var_m20 + 2;
                }
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x403132 */
                stack_storage->var_m20 = stack_storage->var_m20 + 4;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
            stack_storage->var_m24 = stack_storage->var_m24 + 1;
            continue;
        }
        break;
    }
L_4030F4:
    ;
    if ((int32_t)stack_storage->var_m20 != 0x15) {
        t79_378 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_378;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1968];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1968] /* "failed, count = %d\n" */, t79_378);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[1988];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[1988] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2000];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2000] /* "    test41..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    if (stack_storage->var_m24 < 10) {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4031D0;
        #endif
        __try {
            if ((int32_t)stack_storage->var_m24 & 1) {
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
            }
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4031C4 */
            stack_storage->var_m20 = stack_storage->var_m20 + 2;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_4031D0;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_4031D0:
        ;
    }
    if ((int32_t)stack_storage->var_m20 != 2) {
        t79_394 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_394;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2016];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2016] /* "failed, count = %d\n" */, t79_394);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2036];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2036] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2048];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2048] /* "    test42..." */, 0);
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
                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40326E;
            #endif
            __try {
                if ((int32_t)stack_storage->var_m24 & 1) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x403260 */
                stack_storage->var_m20 = stack_storage->var_m20 + 2;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_40326E;
                #endif
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
L_40326E:
            __asm { fwait };
            goto L_40327B;
        } __finally {
            /* finally handler @ 0x403296 */
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
        }
L_40327B:
        ;
    }
    if ((int32_t)stack_storage->var_m20 != 7) {
        t79_403 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_403;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2064];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2064] /* "failed, count = %d\n" */, t79_403);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2084];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2084] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2096];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2096] /* "    test43..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 0;
    if (stack_storage->var_m24 < 10) {
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40335E;
        #endif
        __try {
            __asm { fwait };
            __try {
                if ((int32_t)stack_storage->var_m24 & 1) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x403330 */
                stack_storage->var_m20 = stack_storage->var_m20 + 2;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 4;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x403352 */
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_40335E;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
L_40335E:
        ;
    }
    if ((int32_t)stack_storage->var_m20 != 0xB) {
        t79_412 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_412;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2112];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2112] /* "failed, count = %d\n" */, t79_412);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2132];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2132] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2144];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2144] /* "    test44..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 1;
    stack_storage->var_m64 = stack_storage->var_m30;
    if (stack_storage->var_m64) {
        if (stack_storage->var_m64 != 1) {
            goto L_40341D;
        }
    } else {
        stack_storage->var_m20 = stack_storage->var_m20 + 100;
        goto L_40341D;
    }
    __asm { fwait };
    __try {
        if ((int32_t)stack_storage->var_m24 & 1) {
            __asm { fwait };
            goto L_40341D;
        }
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 0x28;
    }
    stack_storage->var_m20 = stack_storage->var_m20 + 2;
L_40341D:
    ;
    if ((int32_t)stack_storage->var_m20) {
        t79_423 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_423;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2160];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2160] /* "failed, count = %d\n" */, t79_423);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2180];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2180] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2192];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2192] /* "    test45..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 1;
    stack_storage->var_m68 = stack_storage->var_m30;
    if (stack_storage->var_m68) {
        if (stack_storage->var_m68 != 1) {
            goto L_4034CB;
        }
    } else {
        stack_storage->var_m20 = stack_storage->var_m20 + 100;
        goto L_4034CB;
    }
    __asm { fwait };
    __try {
        if ((int32_t)stack_storage->var_m24 & 1) {
            __asm { fwait };
            goto L_40349C;
        }
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x4034B8 */
        stack_storage->var_m20 = stack_storage->var_m20 + 2;
    }
    stack_storage->var_m20 = stack_storage->var_m20 + 3;
L_4034CB:
    while (1) {
        if ((int32_t)stack_storage->var_m20 != 2) {
            t79_433 = (int32_t)stack_storage->var_m20;
            *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_433;
            *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2208];
            sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2208] /* "failed, count = %d\n" */, t79_433);
            break;
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2228];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2228] /* "succeeded\n" */, 0);
        break;
L_40349C:
        ;
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2240];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2240] /* "    test46..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 1;
    stack_storage->var_m6C = stack_storage->var_m30;
    if (stack_storage->var_m6C) {
        if (stack_storage->var_m6C != 1) {
            goto L_4035B6;
        }
    } else {
        stack_storage->var_m20 = stack_storage->var_m20 + 100;
        goto L_4035B6;
    }
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            if ((int32_t)stack_storage->var_m24 & 1) {
                __asm { fwait };
                goto L_4035B6;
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
L_4035B6:
    ;
    if ((int32_t)stack_storage->var_m20) {
        t79_448 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_448;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2256];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2256] /* "failed, count = %d\n" */, t79_448);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2276];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2276] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2288];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2288] /* "    test47..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 1;
    stack_storage->var_m70 = stack_storage->var_m30;
    if (stack_storage->var_m70) {
        if (stack_storage->var_m70 != 1) {
            goto L_403691;
        }
    } else {
        stack_storage->var_m20 = stack_storage->var_m20 + 100;
        goto L_403691;
    }
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            if ((int32_t)stack_storage->var_m24 & 1) {
                __asm { fwait };
                goto L_403640;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40365C */
            stack_storage->var_m20 = stack_storage->var_m20 + 2;
        }
        stack_storage->var_m20 = stack_storage->var_m20 + 3;
        __asm { fwait };
    } __finally {
        /* finally handler @ 0x40367E */
        stack_storage->var_m20 = stack_storage->var_m20 + 4;
    }
    stack_storage->var_m20 = stack_storage->var_m20 + 5;
L_403691:
    while (1) {
        if ((int32_t)stack_storage->var_m20 != 6) {
            t79_459 = (int32_t)stack_storage->var_m20;
            *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_459;
            *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2304];
            sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2304] /* "failed, count = %d\n" */, t79_459);
            break;
        }
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2324];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2324] /* "succeeded\n" */, 0);
        break;
L_403640:
        ;
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2336];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2336] /* "    test48..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 1;
    stack_storage->var_m74 = stack_storage->var_m30;
    if (stack_storage->var_m74) {
        if (stack_storage->var_m74 != 1) {
            goto L_403731;
        }
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403725;
        #endif
        __try {
            if ((int32_t)stack_storage->var_m24 & 1) {
                stack_storage->var_m20 = stack_storage->var_m20 + 1;
            }
            __asm { fwait };
            goto L_403712;
        } __finally {
            /* finally handler @ 0x403719 */
            stack_storage->var_m20 = stack_storage->var_m20 + 2;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_403725;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } else {
        stack_storage->var_m20 = stack_storage->var_m20 + 100;
L_403712:
        ;
L_403725:
        ;
L_403731:
        ;
        if ((int32_t)stack_storage->var_m20 != 3) {
            t79_471 = (int32_t)stack_storage->var_m20;
            *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_471;
            *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2352];
            sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2352] /* "failed, count = %d\n" */, t79_471);
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2372];
            sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2372] /* "succeeded\n" */, 0);
        }
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2384];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2384] /* "    test49..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 1;
    stack_storage->var_m78 = stack_storage->var_m30;
    if (stack_storage->var_m78) {
        if (stack_storage->var_m78 != 1) {
            goto L_40380D;
        }
        __asm { fwait };
        __try {
            __asm { fwait };
            #if defined(__clang__) && defined(_MSC_VER)
            {
                extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
                extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
                int __neverd_seh_state[16];
                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4037D2;
            #endif
            __try {
                if ((int32_t)stack_storage->var_m24 & 1) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4037C4 */
                stack_storage->var_m20 = stack_storage->var_m20 + 2;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_4037D2;
                #endif
            }
            #if defined(__clang__) && defined(_MSC_VER)
            }
            #endif
L_4037D2:
            __asm { fwait };
            goto L_4037DF;
        } __finally {
            /* finally handler @ 0x4037FA */
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
        }
    } else {
        stack_storage->var_m20 = stack_storage->var_m20 + 100;
        goto L_40380D;
L_4037DF:
        ;
L_40380D:
        ;
        if ((int32_t)stack_storage->var_m20 != 8) {
            t79_483 = (int32_t)stack_storage->var_m20;
            *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_483;
            *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2400];
            sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2400] /* "failed, count = %d\n" */, t79_483);
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2420];
            sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2420] /* "succeeded\n" */, 0);
        }
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2432];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2432] /* "    test50..." */, 0);
    stack_storage->var_m20 = 0;
    stack_storage->var_m24 = 1;
    stack_storage->var_m7C = stack_storage->var_m30;
    if (stack_storage->var_m7C) {
        if (stack_storage->var_m7C != 1) {
            goto L_4038D7;
        }
        __asm { fwait };
        #if defined(__clang__) && defined(_MSC_VER)
        {
            extern __attribute__((returns_twice)) int __cdecl __neverd_seh_save(int *, int, ...) __asm__("__setjmp3");
            extern void __cdecl __neverd_seh_restore(void *, int) __asm__("_longjmp");
            int __neverd_seh_state[16];
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4038CB;
        #endif
        __try {
            __asm { fwait };
            __try {
                if ((int32_t)stack_storage->var_m24 & 1) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40389D */
                stack_storage->var_m20 = stack_storage->var_m20 + 2;
            }
            stack_storage->var_m20 = stack_storage->var_m20 + 4;
            __asm { fwait };
            goto L_4038B8;
        } __finally {
            /* finally handler @ 0x4038BF */
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
            #if defined(__clang__) && defined(_MSC_VER)
            __neverd_seh_restore(__neverd_seh_state, 1);
            #else
            goto L_4038CB;
            #endif
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } else {
        stack_storage->var_m20 = stack_storage->var_m20 + 100;
L_4038B8:
        ;
L_4038CB:
        ;
L_4038D7:
        ;
        if ((int32_t)stack_storage->var_m20 != 0xC) {
            t79_495 = (int32_t)stack_storage->var_m20;
            *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_495;
            *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2448];
            sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2448] /* "failed, count = %d\n" */, t79_495);
        } else {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2468];
            sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2468] /* "succeeded\n" */, 0);
        }
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2480];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2480] /* "    test51..." */, 0);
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
        /* finally handler @ 0x403963 */
        if (stack_storage->var_mB4 == 0) {
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 8) {
        t79_501 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_501;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2496];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2496] /* "failed, count = %d\n" */, t79_501);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2516];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2516] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2528];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2528] /* "    test52..." */, 0);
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
        /* finally handler @ 0x403A1A */
        if (stack_storage->var_mB8 == 0) {
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 8) {
        t79_509 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_509;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2544];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2544] /* "failed, count = %d\n" */, t79_509);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2564];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2564] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2576];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2576] /* "    test53..." */, 0);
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
        /* finally handler @ 0x403ABC */
        if (stack_storage->var_mC0 == 0) {
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 8) {
        t79_515 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_515;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2592];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2592] /* "failed, count = %d\n" */, t79_515);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2612];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2612] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2624];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2624] /* "    test54..." */, 0);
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
            /* finally handler @ 0x403B6D */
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
        /* finally handler @ 0x403BC0 */
        if (stack_storage->var_mC8 == 0) {
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 0x10) {
        t79_525 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_525;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2640];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2640] /* "failed, count = %d\n" */, t79_525);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2660];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2660] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2672];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2672] /* "    test55..." */, 0);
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_403C86;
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
            /* finally handler @ 0x403C71 */
            if (stack_storage->var_mCC == 0) {
                stack_storage->var_m20 = stack_storage->var_m20 + 5;
                #if defined(__clang__) && defined(_MSC_VER)
                __neverd_seh_restore(__neverd_seh_state, 1);
                #else
                goto L_403C86;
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
L_403C86:
            __asm { fwait };
        }
    } __finally {
        /* finally handler @ 0x403CB3 */
        if (stack_storage->var_mD0 == 0) {
            stack_storage->var_m20 = stack_storage->var_m20 + 5;
        }
    }
    if ((int32_t)stack_storage->var_m20 != 0xD) {
        t79_545 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_545;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2688];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2688] /* "failed, count = %d\n" */, t79_545);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2708];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2708] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2720];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2720] /* "    test56..." */, 0);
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
            /* finally handler @ 0x403D67 */
            if (stack_storage->var_mD4 == 0) {
                stack_storage->var_m20 = stack_storage->var_m20 + 5;
            }
        }
    }
    if ((int32_t)stack_storage->var_m20 != 9) {
        t79_555 = (int32_t)stack_storage->var_m20;
        *(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = t79_555;
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2736];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2736] /* "failed, count = %d\n" */, t79_555);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2756];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2756] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2768];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2768] /* "    test57..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mD8 = 1;
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
        stack_storage->var_mD8 = 0;
    } __finally {
        /* finally handler @ 0x403DEF */
        if (stack_storage->var_mD8 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_mDC = 1;
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
                stack_storage->var_mDC = 0;
            } __finally {
                /* finally handler @ 0x403E2C */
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2784];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2784] /* "failed, count = %d\n" */, t79_558);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2804];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2804] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2816];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2816] /* "    test58..." */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2832];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2832] /* "skipped\n" */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2844];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2844] /* "    test59..." */, 0);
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2860];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2860] /* "failed, count = %d\n" */, t79_571);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2880];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2880] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2892];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2892] /* "    test60..." */, 0);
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2908];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2908] /* "failed, count = %d\n" */, t79_577);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2928];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2928] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2940];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2940] /* "    test61..." */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2956];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2956] /* "skipped\n" */, 0);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2968];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2968] /* "    test62..." */, 0);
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[2984];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[2984] /* "failed, count = %d\n" */, t79_586);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3004];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3004] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0x8001F;
    t79_587 = stack_storage->var_m34;
    *(int32_t *)&stack_storage->var_m138 = t79_587;
    stack_storage->var_m13C = (uintptr_t)&stack_storage->var_m34;
    _controlfp_s((uint32_t *)&stack_storage->var_m34, t79_587, 0x8001F);
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3016];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3016] /* "    test63..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404147 */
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3032];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3032] /* "failed, count = %d\n" */, t79_594);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3052];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3052] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3064];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3064] /* "    test64..." */, 0);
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
            /* finally handler @ 0x4041F8 */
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3080];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3080] /* "failed, count = %d\n" */, t79_600);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3100];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3100] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3112];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3112] /* "    test65..." */, 0);
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404298 */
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3128];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3128] /* "failed, count = %d\n" */, t79_612);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3148];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3148] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3160];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3160] /* "    test66..." */, 0);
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
            /* finally handler @ 0x404357 */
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3176];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3176] /* "failed, count = %d\n" */, t79_630);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3196];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3196] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3208];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3208] /* "    test67..." */, 0);
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t79_632 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_634 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_632 + t79_634;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043FD */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40441B */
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3224];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3224] /* "failed, count = %d\n" */, t79_647);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3244];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3244] /* "succeeded\n" */, 0);
    }
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3256];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3256] /* "    test68..." */, 0);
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
            /* finally handler @ 0x4044CA */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4044E8 */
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
        *(uint32_t *)&stack_storage->var_m138 = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3272];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3272] /* "failed, count = %d\n" */, t79_654);
    } else {
        *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3292];
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3292] /* "succeeded\n" */, 0);
    }
    sub_4053E0();
    sub_4065C0();
    *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = (uint32_t)(uintptr_t)&g_40A000_bytes.b[3304];
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3304] /* "End of exception test\n" */, 0);
    return 0;
}

/* neverd.entry: 0x404590 */
int32_t sub_404590(int32_t arg0, int32_t arg1) {
    return (uint32_t)({ uint32_t neverd_atomic_value = (uint32_t)(uintptr_t)(arg1); __asm__ __volatile__("lock xaddl %0, (%1)" : "+r"(neverd_atomic_value) : "r"((uint32_t)(uintptr_t)((uint32_t)arg0)) : "memory", "cc"); neverd_atomic_value; }) + (uint32_t)arg1;
}

/* neverd.entry: 0x4045B0 */
int32_t sub_4045B0(void);

/* neverd.entry: 0x4045C0 */
int32_t sub_4045C0(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

/* neverd.entry: 0x4045F0 */
int32_t sub_4045F0(int32_t arg0, int32_t arg1) {if (!arg0) ExitProcess(49); int n = printf("%s",(const char*)arg0); fflush(0); return n;}

/* neverd.entry: 0x404630 */
int32_t sub_404630(void) {
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3328] /* "filter entered..." */, 0);
    return 1;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404650 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404650, 0x40473B)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408CB8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404666, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x4046E1, handler=0x40470B
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4046AD
 * registration.state_store[0]: store=0x404676, end=0x40467D, level=0, width=4
 * registration.state_store[1]: store=0x40467D, end=0x404684, level=1, width=4
 * registration.state_store[2]: store=0x404698, end=0x40469F, level=0, width=4
 * registration.state_store[3]: store=0x4046D8, end=0x4046DF, level=-1, width=4
 * registration.state_store[4]: store=0x404723, end=0x40472A, level=-1, width=4
 */
void sub_404650(void* arg0, void* arg1) {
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
            /* finally handler @ 0x4046AD */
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
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 1) ? (sub_404630()) : (EXCEPTION_CONTINUE_SEARCH)) {
        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 2) {
            t18_23 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_23 + 1;
        }
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404740 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404740, 0x404826)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408CA0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404756, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x4047D5, handler=0x4047FE
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40479D
 * registration.state_store[0]: store=0x404766, end=0x40476D, level=0, width=4
 * registration.state_store[1]: store=0x40476D, end=0x404774, level=1, width=4
 * registration.state_store[2]: store=0x404788, end=0x40478F, level=0, width=4
 * registration.state_store[3]: store=0x4047B3, end=0x4047BA, level=-1, width=4
 * registration.state_store[4]: store=0x4047CC, end=0x4047D3, level=-1, width=4
 * registration.state_store[5]: store=0x40480E, end=0x404815, level=-1, width=4
 */
void sub_404740(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404815;
        #endif
        __try {
            var_m24 = 1;
            t18_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
            *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t18_2 + 1;
            var_m24 = 0;
        } __finally {
            /* finally handler @ 0x40479D */
            if (var_m24) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 2) {
                    sub_404630();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404815;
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
L_404815:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404830 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404830, 0x404977)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408D48, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404846, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404925, handler=0x40494F
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4048F1
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x40489B
 * registration.state_store[0]: store=0x404856, end=0x40485D, level=0, width=4
 * registration.state_store[1]: store=0x40485D, end=0x404864, level=1, width=4
 * registration.state_store[2]: store=0x40486B, end=0x404872, level=2, width=4
 * registration.state_store[3]: store=0x404886, end=0x40488D, level=1, width=4
 * registration.state_store[4]: store=0x4048DC, end=0x4048E3, level=0, width=4
 * registration.state_store[5]: store=0x40491C, end=0x404923, level=-1, width=4
 * registration.state_store[6]: store=0x40495F, end=0x404966, level=-1, width=4
 */
void sub_404830(void* arg0, void* arg1) {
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
                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4048C7;
            #endif
            __try {
                var_m24 = 1;
                t21_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_2 + 1;
                var_m24 = 0;
            } __finally {
                /* finally handler @ 0x40489B */
                if (var_m24) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 3) {
                        t21_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_8 + 3;
                        #if defined(__clang__) && defined(_MSC_VER)
                        __neverd_seh_restore(__neverd_seh_state, 1);
                        #else
                        goto L_4048C7;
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
            /* finally handler @ 0x4048F1 */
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
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 3), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 3) ? (sub_404630()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t21_32 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_32 + 1;
        goto L_404966;
    }
    goto L_404966;
L_4048C7:
    ;
L_404966:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404980 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404980, 0x404ACB)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408D20, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404996, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404A7A, handler=0x404AA3
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404A41
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x4049EB
 * registration.state_store[0]: store=0x4049A6, end=0x4049AD, level=0, width=4
 * registration.state_store[1]: store=0x4049AD, end=0x4049B4, level=1, width=4
 * registration.state_store[2]: store=0x4049BB, end=0x4049C2, level=2, width=4
 * registration.state_store[3]: store=0x4049D6, end=0x4049DD, level=1, width=4
 * registration.state_store[4]: store=0x404A2C, end=0x404A33, level=0, width=4
 * registration.state_store[5]: store=0x404A71, end=0x404A78, level=-1, width=4
 * registration.state_store[6]: store=0x404AB3, end=0x404ABA, level=-1, width=4
 */
void sub_404980(void* arg0, void* arg1) {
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
                if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404A17;
            #endif
            __try {
                var_m24 = 1;
                t21_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t21_2 + 1;
                var_m24 = 0;
            } __finally {
                /* finally handler @ 0x4049EB */
                if (var_m24) {
                    if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 4) {
                        t21_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t21_8 + 4;
                        #if defined(__clang__) && defined(_MSC_VER)
                        __neverd_seh_restore(__neverd_seh_state, 1);
                        #else
                        goto L_404A17;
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
            /* finally handler @ 0x404A41 */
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
                    sub_404630();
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
        goto L_404ABA;
    }
    goto L_404ABA;
L_404A17:
    ;
L_404ABA:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404AD0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404AD0, 0x404C0D)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408CF8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404AE6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404BBB, handler=0x404BE5
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404B7B
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404B3B
 * registration.state_store[0]: store=0x404AF6, end=0x404AFD, level=0, width=4
 * registration.state_store[1]: store=0x404AFD, end=0x404B04, level=1, width=4
 * registration.state_store[2]: store=0x404B0B, end=0x404B12, level=2, width=4
 * registration.state_store[3]: store=0x404B26, end=0x404B2D, level=1, width=4
 * registration.state_store[4]: store=0x404B66, end=0x404B6D, level=0, width=4
 * registration.state_store[5]: store=0x404B99, end=0x404BA0, level=-1, width=4
 * registration.state_store[6]: store=0x404BB2, end=0x404BB9, level=-1, width=4
 * registration.state_store[7]: store=0x404BF5, end=0x404BFC, level=-1, width=4
 */
void sub_404AD0(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404BFC;
        #endif
        __try {
            var_m28 = 1;
            __try {
                var_m24 = 1;
                t19_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_2 + 1;
                var_m24 = 0;
            } __finally {
                /* finally handler @ 0x404B3B */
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
            /* finally handler @ 0x404B7B */
            if (var_m28) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 10) {
                    t19_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(uint32_t *)((uint32_t)((uintptr_t)arg0)) = t19_17 + 5;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404BFC;
                    #endif
                }
                t19_21 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(uint32_t *)((uint32_t)((uintptr_t)arg1)) = t19_21 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 5), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 5) ? (sub_404630()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t19_31 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_31 + 1;
    }
L_404BFC:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404C10 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404C10, 0x404D51)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408CD0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404C26, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404D00, handler=0x404D29
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404CBB
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x404C7B
 * registration.state_store[0]: store=0x404C36, end=0x404C3D, level=0, width=4
 * registration.state_store[1]: store=0x404C3D, end=0x404C44, level=1, width=4
 * registration.state_store[2]: store=0x404C4B, end=0x404C52, level=2, width=4
 * registration.state_store[3]: store=0x404C66, end=0x404C6D, level=1, width=4
 * registration.state_store[4]: store=0x404CA6, end=0x404CAD, level=0, width=4
 * registration.state_store[5]: store=0x404CDE, end=0x404CE5, level=-1, width=4
 * registration.state_store[6]: store=0x404CF7, end=0x404CFE, level=-1, width=4
 * registration.state_store[7]: store=0x404D39, end=0x404D40, level=-1, width=4
 */
void sub_404C10(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404D40;
        #endif
        __try {
            var_m28 = 1;
            __try {
                var_m24 = 1;
                t19_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t19_2 + 1;
                var_m24 = 0;
            } __finally {
                /* finally handler @ 0x404C7B */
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
            /* finally handler @ 0x404CBB */
            if (var_m28) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0xC) {
                    t19_17 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_17 + 6;
                    sub_404630();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404D40;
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
L_404D40:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404D60 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404D60, 0x404EFA)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408E00, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404D76, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x404EA8, handler=0x404ED2
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x404E68
 * registration.scope[2]: except, enclosing=1, filter=0x404E13, handler=0x404E3C
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x404DD2
 * registration.state_store[0]: store=0x404D86, end=0x404D8D, level=0, width=4
 * registration.state_store[1]: store=0x404D8D, end=0x404D94, level=1, width=4
 * registration.state_store[2]: store=0x404D9B, end=0x404DA2, level=2, width=4
 * registration.state_store[3]: store=0x404DA2, end=0x404DA9, level=3, width=4
 * registration.state_store[4]: store=0x404DBD, end=0x404DC4, level=2, width=4
 * registration.state_store[5]: store=0x404E0A, end=0x404E11, level=1, width=4
 * registration.state_store[6]: store=0x404E4C, end=0x404E53, level=1, width=4
 * registration.state_store[7]: store=0x404E53, end=0x404E5A, level=0, width=4
 * registration.state_store[8]: store=0x404E86, end=0x404E8D, level=-1, width=4
 * registration.state_store[9]: store=0x404E9F, end=0x404EA6, level=-1, width=4
 * registration.state_store[10]: store=0x404EE2, end=0x404EE9, level=-1, width=4
 */
void sub_404D60(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_404EE9;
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
                    /* finally handler @ 0x404DD2 */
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
            /* finally handler @ 0x404E68 */
            if (var_m2C) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) {
                    t20_30 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_30 + 7;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_404EE9;
                    #endif
                }
                t20_34 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_34 + 1;
            }
        }
        #if defined(__clang__) && defined(_MSC_VER)
        }
        #endif
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 7), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x1C) ? (sub_404630()) : (EXCEPTION_CONTINUE_SEARCH)) {
        t20_44 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
        *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_44 + 1;
    }
L_404EE9:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x404F00 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x404F00, 0x40509E)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408DD0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x404F16, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x40504D, handler=0x405076
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x405008
 * registration.scope[2]: except, enclosing=1, filter=0x404FB3, handler=0x404FDC
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x404F72
 * registration.state_store[0]: store=0x404F26, end=0x404F2D, level=0, width=4
 * registration.state_store[1]: store=0x404F2D, end=0x404F34, level=1, width=4
 * registration.state_store[2]: store=0x404F3B, end=0x404F42, level=2, width=4
 * registration.state_store[3]: store=0x404F42, end=0x404F49, level=3, width=4
 * registration.state_store[4]: store=0x404F5D, end=0x404F64, level=2, width=4
 * registration.state_store[5]: store=0x404FAA, end=0x404FB1, level=1, width=4
 * registration.state_store[6]: store=0x404FEC, end=0x404FF3, level=1, width=4
 * registration.state_store[7]: store=0x404FF3, end=0x404FFA, level=0, width=4
 * registration.state_store[8]: store=0x40502B, end=0x405032, level=-1, width=4
 * registration.state_store[9]: store=0x405044, end=0x40504B, level=-1, width=4
 * registration.state_store[10]: store=0x405086, end=0x40508D, level=-1, width=4
 */
void sub_404F00(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_40508D;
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
                    /* finally handler @ 0x404F72 */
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
            /* finally handler @ 0x405008 */
            if (var_m2C) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x20) {
                    t20_30 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_30 + 8;
                    sub_404630();
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_40508D;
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
L_40508D:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4050A0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4050A0, 0x40523A)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408DA0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4050B6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x4051E9, handler=0x405212
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x4051A9
 * registration.scope[2]: except, enclosing=1, filter=0x405153, handler=0x40517D
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x405112
 * registration.state_store[0]: store=0x4050C6, end=0x4050CD, level=0, width=4
 * registration.state_store[1]: store=0x4050CD, end=0x4050D4, level=1, width=4
 * registration.state_store[2]: store=0x4050DB, end=0x4050E2, level=2, width=4
 * registration.state_store[3]: store=0x4050E2, end=0x4050E9, level=3, width=4
 * registration.state_store[4]: store=0x4050FD, end=0x405104, level=2, width=4
 * registration.state_store[5]: store=0x40514A, end=0x405151, level=1, width=4
 * registration.state_store[6]: store=0x40518D, end=0x405194, level=1, width=4
 * registration.state_store[7]: store=0x405194, end=0x40519B, level=0, width=4
 * registration.state_store[8]: store=0x4051C7, end=0x4051CE, level=-1, width=4
 * registration.state_store[9]: store=0x4051E0, end=0x4051E7, level=-1, width=4
 * registration.state_store[10]: store=0x405222, end=0x405229, level=-1, width=4
 */
void sub_4050A0(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_405229;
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
                    /* finally handler @ 0x405112 */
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
            } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 9), (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 9) ? (sub_404630()) : (EXCEPTION_CONTINUE_SEARCH)) {
                t20_24 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t20_24 + 1;
            }
            var_m2C = 0;
        } __finally {
            /* finally handler @ 0x4051A9 */
            if (var_m2C) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x24) {
                    t20_30 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_30 + 9;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_405229;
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
L_405229:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405240 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405240, 0x4053DE)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408D70, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405256, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x40538D, handler=0x4053B6
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40534D
 * registration.scope[2]: except, enclosing=1, filter=0x4052F8, handler=0x405321
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x4052B2
 * registration.state_store[0]: store=0x405266, end=0x40526D, level=0, width=4
 * registration.state_store[1]: store=0x40526D, end=0x405274, level=1, width=4
 * registration.state_store[2]: store=0x40527B, end=0x405282, level=2, width=4
 * registration.state_store[3]: store=0x405282, end=0x405289, level=3, width=4
 * registration.state_store[4]: store=0x40529D, end=0x4052A4, level=2, width=4
 * registration.state_store[5]: store=0x4052EF, end=0x4052F6, level=1, width=4
 * registration.state_store[6]: store=0x405331, end=0x405338, level=1, width=4
 * registration.state_store[7]: store=0x405338, end=0x40533F, level=0, width=4
 * registration.state_store[8]: store=0x40536B, end=0x405372, level=-1, width=4
 * registration.state_store[9]: store=0x405384, end=0x40538B, level=-1, width=4
 * registration.state_store[10]: store=0x4053C6, end=0x4053CD, level=-1, width=4
 */
void sub_405240(void* arg0, void* arg1) {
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
            if (__neverd_seh_save(__neverd_seh_state, 0)) goto L_4053CD;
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
                    /* finally handler @ 0x4052B2 */
                    if (var_m28) {
                        if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) != 10) {
                            t20_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_14 + 10;
                        } else {
                            t20_8 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_8 + 10;
                            sub_404630();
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
            /* finally handler @ 0x40534D */
            if (var_m2C) {
                if (*(int32_t *)((uint32_t)((uintptr_t)arg0)) == 0x28) {
                    t20_30 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                    *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t20_30 + 10;
                    #if defined(__clang__) && defined(_MSC_VER)
                    __neverd_seh_restore(__neverd_seh_state, 1);
                    #else
                    goto L_4053CD;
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
L_4053CD:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4053E0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4053E0, 0x4058C4)
 * highir.structured_regions=10, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408E30, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4053F6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x405441, handler=0x405447
 * registration.scope[1]: except, enclosing=-1, filter=0x4054B8, handler=0x4054BE
 * registration.scope[2]: except, enclosing=-1, filter=0x40552F, handler=0x405535
 * registration.scope[3]: except, enclosing=-1, filter=0x4055A6, handler=0x4055AC
 * registration.scope[4]: except, enclosing=-1, filter=0x40561D, handler=0x405623
 * registration.scope[5]: except, enclosing=-1, filter=0x405694, handler=0x40569A
 * registration.scope[6]: except, enclosing=-1, filter=0x40570B, handler=0x405711
 * registration.scope[7]: except, enclosing=-1, filter=0x405782, handler=0x405788
 * registration.scope[8]: except, enclosing=-1, filter=0x4057F9, handler=0x4057FF
 * registration.scope[9]: except, enclosing=-1, filter=0x405870, handler=0x405876
 * registration.state_store[0]: store=0x405421, end=0x405428, level=0, width=4
 * registration.state_store[1]: store=0x405438, end=0x40543F, level=-1, width=4
 * registration.state_store[2]: store=0x405457, end=0x40545E, level=-1, width=4
 * registration.state_store[3]: store=0x405498, end=0x40549F, level=1, width=4
 * registration.state_store[4]: store=0x4054AF, end=0x4054B6, level=-1, width=4
 * registration.state_store[5]: store=0x4054CE, end=0x4054D5, level=-1, width=4
 * registration.state_store[6]: store=0x40550F, end=0x405516, level=2, width=4
 * registration.state_store[7]: store=0x405526, end=0x40552D, level=-1, width=4
 * registration.state_store[8]: store=0x405545, end=0x40554C, level=-1, width=4
 * registration.state_store[9]: store=0x405586, end=0x40558D, level=3, width=4
 * registration.state_store[10]: store=0x40559D, end=0x4055A4, level=-1, width=4
 * registration.state_store[11]: store=0x4055BC, end=0x4055C3, level=-1, width=4
 * registration.state_store[12]: store=0x4055FD, end=0x405604, level=4, width=4
 * registration.state_store[13]: store=0x405614, end=0x40561B, level=-1, width=4
 * registration.state_store[14]: store=0x405633, end=0x40563A, level=-1, width=4
 * registration.state_store[15]: store=0x405674, end=0x40567B, level=5, width=4
 * registration.state_store[16]: store=0x40568B, end=0x405692, level=-1, width=4
 * registration.state_store[17]: store=0x4056AA, end=0x4056B1, level=-1, width=4
 * registration.state_store[18]: store=0x4056EB, end=0x4056F2, level=6, width=4
 * registration.state_store[19]: store=0x405702, end=0x405709, level=-1, width=4
 * registration.state_store[20]: store=0x405721, end=0x405728, level=-1, width=4
 * registration.state_store[21]: store=0x405762, end=0x405769, level=7, width=4
 * registration.state_store[22]: store=0x405779, end=0x405780, level=-1, width=4
 * registration.state_store[23]: store=0x405798, end=0x40579F, level=-1, width=4
 * registration.state_store[24]: store=0x4057D9, end=0x4057E0, level=8, width=4
 * registration.state_store[25]: store=0x4057F0, end=0x4057F7, level=-1, width=4
 * registration.state_store[26]: store=0x40580F, end=0x405816, level=-1, width=4
 * registration.state_store[27]: store=0x405850, end=0x405857, level=9, width=4
 * registration.state_store[28]: store=0x405867, end=0x40586E, level=-1, width=4
 * registration.state_store[29]: store=0x405886, end=0x40588D, level=-1, width=4
 */
int32_t sub_4053E0(void) {
    _Alignas(16) struct frame_4053E0 {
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
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3348] /* "    test69..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404650((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3364] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 2) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3388] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3408] /* "succeeded\n" */, 0);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3420] /* "    test70..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404740((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3436] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 2) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3460] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3480] /* "succeeded\n" */, 0);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3492] /* "    test71..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404830((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3508] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 9) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3532] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3552] /* "succeeded\n" */, 0);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3564] /* "    test72..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404980((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3580] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0xC) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3604] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3624] /* "succeeded\n" */, 0);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3636] /* "    test73..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404AD0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3652] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0xF) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3676] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3696] /* "succeeded\n" */, 0);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3708] /* "    test74..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404C10((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3724] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0x12) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3748] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3768] /* "succeeded\n" */, 0);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3780] /* "    test75..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404D60((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3796] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0x23) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3820] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3840] /* "succeeded\n" */, 0);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3852] /* "    test76..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_404F00((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3868] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0x28) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3892] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3912] /* "succeeded\n" */, 0);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3924] /* "    test77..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_4050A0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3940] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 != 0x2D) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3964] /* "failed, count = %d\n" */, stack_storage.var_m20);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3984] /* "succeeded\n" */, 0);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[3996] /* "    test78..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_405240((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4012] /* "unexpected exception..." */, 0);
    }
    if (stack_storage.var_m20 == 0x32) {
        v81 = sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4056] /* "succeeded\n" */, 0);
        v82 = v81;
    } else {
        v83 = sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4036] /* "failed, count = %d\n" */, stack_storage.var_m20);
        v82 = v83;
    }
    return v82;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4058D0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4058D0, 0x40599E)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408F38, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4058E6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x405966, handler=0x405983
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x40594F
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x405926
 * registration.state_store[0]: store=0x4058F6, end=0x4058FD, level=0, width=4
 * registration.state_store[1]: store=0x4058FD, end=0x405904, level=1, width=4
 * registration.state_store[2]: store=0x405904, end=0x40590B, level=2, width=4
 * registration.state_store[3]: store=0x405918, end=0x40591F, level=1, width=4
 * registration.state_store[4]: store=0x405941, end=0x405948, level=0, width=4
 * registration.state_store[5]: store=0x40595D, end=0x405964, level=-1, width=4
 * registration.state_store[6]: store=0x405986, end=0x40598D, level=-1, width=4
 */
void sub_4058D0(void* arg0, void* arg1) {
    uint32_t t17_2;
    uint32_t t17_5;

    __try {
        __try {
            __try {
                t17_2 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_2 + 1;
            } __finally {
                /* finally handler @ 0x405926 */
                sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4068] /* "finally 1..." */, 0);
                t17_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg1));
                *(int32_t *)((uint32_t)((uintptr_t)arg1)) = t17_5 + 1;
            }
        } __finally {
            /* finally handler @ 0x40594F */
            sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4084] /* "finally 2..." */, 0);
        }
    } __except ((*(uint32_t *)((uint32_t)((uintptr_t)arg0)) = *(uint32_t *)((uint32_t)((uintptr_t)arg0)) + 1), sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4100] /* "filter 1..." */, 0), EXCEPTION_CONTINUE_SEARCH) {
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4059A0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4059A0, 0x405A67)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408ED0, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4059B6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x405A49
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x405A2E
 * registration.state_store[0]: store=0x4059CD, end=0x4059D4, level=0, width=4
 * registration.state_store[1]: store=0x4059DD, end=0x4059E4, level=1, width=4
 * registration.state_store[2]: store=0x405A20, end=0x405A27, level=0, width=4
 * registration.state_store[3]: store=0x405A3B, end=0x405A42, level=-1, width=4
 */
int32_t sub_4059A0(void) {
    uint32_t var_m20;
    int32_t v2;

    *(uint32_t *)(uintptr_t)(&g_40A000_bytes.b[5460]) = 1;
    __try {
        while (1) {
            while (1) {
                if (*(int32_t *)(uintptr_t)(&g_40A000_bytes.b[5460])) {
                    __try {
                        if (*(int32_t *)(uintptr_t)(&g_40A000_bytes.b[5460]) != 10) {
                            if (*(int32_t *)(uintptr_t)(&g_40A000_bytes.b[5460]) != 1) {
                                goto L_405A27;
                            } else {
                                goto L_405A1E;
                            }
                        }
                        var_m20 = 1;
                        goto L_405A02;
                    } __finally {
                        /* finally handler @ 0x405A2E */
                        *(uint32_t *)(uintptr_t)(&g_40A000_bytes.b[5460]) = 0;
                    }
                }
                __leave;
L_405A1E:
                ;
            }
L_405A27:
            ;
        }
    } __finally {
        /* finally handler @ 0x405A49 */
        *(uint32_t *)(uintptr_t)(&g_40A000_bytes.b[5460]) = 10;
    }
    v2 = 0;
    while (1) {
        return v2;
L_405A02:
        ;
        v2 = var_m20;
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405A70 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405A70, 0x405B00)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408EB8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405A86, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x405AE1
 * registration.scope[1]: except, enclosing=0, filter=0x405ABA, handler=0x405AC0
 * registration.state_store[0]: store=0x405A9D, end=0x405AA4, level=0, width=4
 * registration.state_store[1]: store=0x405AA4, end=0x405AAB, level=1, width=4
 * registration.state_store[2]: store=0x405AB1, end=0x405AB8, level=0, width=4
 * registration.state_store[3]: store=0x405AC3, end=0x405ACA, level=0, width=4
 * registration.state_store[4]: store=0x405ACC, end=0x405AD3, level=0, width=4
 * registration.state_store[5]: store=0x405AD3, end=0x405ADA, level=-1, width=4
 */
void sub_405A70(void* arg0) {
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
        /* finally handler @ 0x405AE1 */
        t16_5 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t16_5 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405B00 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405B00, 0x405BF3)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408F10, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405B16, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x405BD5
 * registration.scope[1]: except, enclosing=0, filter=0x405BAE, handler=0x405BB4
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x405B98
 * registration.state_store[0]: store=0x405B30, end=0x405B37, level=0, width=4
 * registration.state_store[1]: store=0x405B37, end=0x405B3E, level=1, width=4
 * registration.state_store[2]: store=0x405B47, end=0x405B4E, level=2, width=4
 * registration.state_store[3]: store=0x405B8A, end=0x405B91, level=1, width=4
 * registration.state_store[4]: store=0x405BA5, end=0x405BAC, level=0, width=4
 * registration.state_store[5]: store=0x405BB7, end=0x405BBE, level=0, width=4
 * registration.state_store[6]: store=0x405BC0, end=0x405BC7, level=0, width=4
 * registration.state_store[7]: store=0x405BC7, end=0x405BCE, level=-1, width=4
 */
int32_t sub_405B00(void) {
    uint32_t var_m20;
    int32_t v1;

    *(uint32_t *)(uintptr_t)(&g_40A000_bytes.b[5460]) = 1;
    __try {
        __try {
            while (1) {
                while (1) {
                    if (*(int32_t *)(uintptr_t)(&g_40A000_bytes.b[5460])) {
                        __try {
                            if (*(int32_t *)(uintptr_t)(&g_40A000_bytes.b[5460]) != 10) {
                                if (*(int32_t *)(uintptr_t)(&g_40A000_bytes.b[5460]) != 1) {
                                    goto L_405B91;
                                } else {
                                    goto L_405B88;
                                }
                            }
                            var_m20 = 1;
                            goto L_405B6C;
                        } __finally {
                            /* finally handler @ 0x405B98 */
                            *(uint32_t *)(uintptr_t)(&g_40A000_bytes.b[5460]) = 0;
                        }
                    }
                    __leave;
L_405B88:
                    ;
                }
L_405B91:
                ;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x405BD5 */
        *(uint32_t *)(uintptr_t)(&g_40A000_bytes.b[5460]) = 10;
    }
    v1 = 0;
    while (1) {
        return v1;
L_405B6C:
        ;
        v1 = var_m20;
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405C00 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405C00, 0x405CD5)
 * highir.structured_regions=3, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408EE8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405C16, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x405CB0
 * registration.scope[1]: except, enclosing=0, filter=0x405C58, handler=0x405C5E
 * registration.scope[2]: finally, enclosing=0, filter=0x0, handler=0x405C86
 * registration.state_store[0]: store=0x405C2D, end=0x405C34, level=0, width=4
 * registration.state_store[1]: store=0x405C3B, end=0x405C42, level=1, width=4
 * registration.state_store[2]: store=0x405C4F, end=0x405C56, level=0, width=4
 * registration.state_store[3]: store=0x405C61, end=0x405C68, level=2, width=4
 * registration.state_store[4]: store=0x405C78, end=0x405C7F, level=0, width=4
 * registration.state_store[5]: store=0x405C94, end=0x405C9B, level=0, width=4
 * registration.state_store[6]: store=0x405C9B, end=0x405CA2, level=-1, width=4
 */
void sub_405C00(void* arg0) {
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
                goto L_405C76;
            } __finally {
                /* finally handler @ 0x405C86 */
                t19_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_7 + 1;
            }
        }
        var_m24 = 0;
    } __finally {
        /* finally handler @ 0x405CB0 */
        if (var_m24) {
            t19_11 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_11 + 1;
        }
    }
    goto L_405CC4;
L_405C76:
    ;
L_405CC4:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405CE0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405CE0, 0x405EB5)
 * highir.structured_regions=6, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408F90, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405CF6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x405E91
 * registration.scope[1]: except, enclosing=0, filter=0x405E59, handler=0x405E5F
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x405E2B
 * registration.scope[3]: except, enclosing=2, filter=0x405DF2, handler=0x405DF8
 * registration.scope[4]: finally, enclosing=3, filter=0x0, handler=0x405DC4
 * registration.scope[5]: except, enclosing=4, filter=0x405D8A, handler=0x405D90
 * registration.state_store[0]: store=0x405D17, end=0x405D1E, level=0, width=4
 * registration.state_store[1]: store=0x405D1E, end=0x405D25, level=1, width=4
 * registration.state_store[2]: store=0x405D25, end=0x405D2C, level=2, width=4
 * registration.state_store[3]: store=0x405D39, end=0x405D40, level=3, width=4
 * registration.state_store[4]: store=0x405D40, end=0x405D47, level=4, width=4
 * registration.state_store[5]: store=0x405D6D, end=0x405D74, level=5, width=4
 * registration.state_store[6]: store=0x405D81, end=0x405D88, level=4, width=4
 * registration.state_store[7]: store=0x405D93, end=0x405D9A, level=4, width=4
 * registration.state_store[8]: store=0x405DB6, end=0x405DBD, level=3, width=4
 * registration.state_store[9]: store=0x405DE9, end=0x405DF0, level=2, width=4
 * registration.state_store[10]: store=0x405E08, end=0x405E0F, level=2, width=4
 * registration.state_store[11]: store=0x405E11, end=0x405E18, level=2, width=4
 * registration.state_store[12]: store=0x405E1D, end=0x405E24, level=1, width=4
 * registration.state_store[13]: store=0x405E50, end=0x405E57, level=0, width=4
 * registration.state_store[14]: store=0x405E6F, end=0x405E76, level=0, width=4
 * registration.state_store[15]: store=0x405E83, end=0x405E8A, level=-1, width=4
 */
int32_t sub_405CE0(void* arg0) {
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
    *(uint32_t *)(uintptr_t)(&g_40A000_bytes.b[5460]) = 1;
    __try {
        __try {
            __try {
                while (1) {
                    while (1) {
                        if (*(int32_t *)(uintptr_t)(&g_40A000_bytes.b[5460])) {
                            __try {
                                __try {
                                    if (*(int32_t *)(uintptr_t)(&g_40A000_bytes.b[5460]) != 10) {
                                        __try {
                                            t19_6 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                            *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_6 + 1;
                                        } __except (EXCEPTION_EXECUTE_HANDLER) {
                                        }
                                    } else {
                                        var_m24 = 1;
                                        goto L_405D65;
                                    }
                                    if (*(int32_t *)(uintptr_t)(&g_40A000_bytes.b[5460]) == 1) {
                                        goto L_405DB1;
                                    }
                                } __finally {
                                    /* finally handler @ 0x405DC4 */
                                    *(uint32_t *)(uintptr_t)(&g_40A000_bytes.b[5460]) = 0;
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
L_405DB1:
                    ;
                }
            } __finally {
                /* finally handler @ 0x405E2B */
                *(uint32_t *)(uintptr_t)(&g_40A000_bytes.b[5460]) = 10;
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
        /* finally handler @ 0x405E91 */
        t19_35 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t19_35 + 1;
    }
    v4 = 1;
    while (1) {
        return v4;
L_405D65:
        ;
        v4 = var_m24;
    }
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x405EC0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x405EC0, 0x40601C)
 * highir.structured_regions=7, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x409030, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x405ED6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x405FFD
 * registration.scope[1]: except, enclosing=0, filter=0x405FD6, handler=0x405FDC
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x405FBF
 * registration.scope[3]: except, enclosing=2, filter=0x405F98, handler=0x405F9E
 * registration.scope[4]: finally, enclosing=3, filter=0x0, handler=0x405F81
 * registration.scope[5]: except, enclosing=4, filter=0x405F2D, handler=0x405F33
 * registration.scope[6]: finally, enclosing=4, filter=0x0, handler=0x405F5E
 * registration.state_store[0]: store=0x405EED, end=0x405EF4, level=0, width=4
 * registration.state_store[1]: store=0x405EF4, end=0x405EFB, level=1, width=4
 * registration.state_store[2]: store=0x405EFB, end=0x405F02, level=2, width=4
 * registration.state_store[3]: store=0x405F02, end=0x405F09, level=3, width=4
 * registration.state_store[4]: store=0x405F09, end=0x405F10, level=4, width=4
 * registration.state_store[5]: store=0x405F10, end=0x405F17, level=5, width=4
 * registration.state_store[6]: store=0x405F24, end=0x405F2B, level=4, width=4
 * registration.state_store[7]: store=0x405F36, end=0x405F3D, level=6, width=4
 * registration.state_store[8]: store=0x405F50, end=0x405F57, level=4, width=4
 * registration.state_store[9]: store=0x405F6C, end=0x405F73, level=4, width=4
 * registration.state_store[10]: store=0x405F73, end=0x405F7A, level=3, width=4
 * registration.state_store[11]: store=0x405F8F, end=0x405F96, level=2, width=4
 * registration.state_store[12]: store=0x405FA1, end=0x405FA8, level=2, width=4
 * registration.state_store[13]: store=0x405FAA, end=0x405FB1, level=2, width=4
 * registration.state_store[14]: store=0x405FB1, end=0x405FB8, level=1, width=4
 * registration.state_store[15]: store=0x405FCD, end=0x405FD4, level=0, width=4
 * registration.state_store[16]: store=0x405FDF, end=0x405FE6, level=0, width=4
 * registration.state_store[17]: store=0x405FE8, end=0x405FEF, level=0, width=4
 * registration.state_store[18]: store=0x405FEF, end=0x405FF6, level=-1, width=4
 */
void sub_405EC0(void* arg0) {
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
                                goto L_405F4B;
                            } __finally {
                                /* finally handler @ 0x405F5E */
                                t18_7 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_7 + 1;
                            }
                        }
                    } __finally {
                        /* finally handler @ 0x405F81 */
                        t18_10 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_10 + 1;
                    }
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                }
            } __finally {
                /* finally handler @ 0x405FBF */
                t18_14 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
                *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_14 + 1;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    } __finally {
        /* finally handler @ 0x405FFD */
        t18_18 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t18_18 + 1;
    }
    goto L_40600B;
L_405F4B:
    ;
L_40600B:
    ;
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406020 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x406020, 0x40628B)
 * highir.structured_regions=7, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408FD8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x406036, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x406259
 * registration.scope[1]: except, enclosing=0, filter=0x4061AA, handler=0x4061D3
 * registration.scope[2]: except, enclosing=1, filter=0x40615E, handler=0x406187
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x406134
 * registration.scope[4]: finally, enclosing=3, filter=0x0, handler=0x4060DE
 * registration.scope[5]: finally, enclosing=4, filter=0x0, handler=0x4060B5
 * registration.scope[6]: finally, enclosing=0, filter=0x0, handler=0x406216
 * registration.state_store[0]: store=0x40604D, end=0x406054, level=0, width=4
 * registration.state_store[1]: store=0x40605B, end=0x406062, level=1, width=4
 * registration.state_store[2]: store=0x406062, end=0x406069, level=2, width=4
 * registration.state_store[3]: store=0x406069, end=0x406070, level=3, width=4
 * registration.state_store[4]: store=0x406077, end=0x40607E, level=4, width=4
 * registration.state_store[5]: store=0x406092, end=0x406099, level=5, width=4
 * registration.state_store[6]: store=0x4060A0, end=0x4060A7, level=4, width=4
 * registration.state_store[7]: store=0x4060C9, end=0x4060D0, level=3, width=4
 * registration.state_store[8]: store=0x40611F, end=0x406126, level=2, width=4
 * registration.state_store[9]: store=0x406155, end=0x40615C, level=1, width=4
 * registration.state_store[10]: store=0x406197, end=0x40619E, level=1, width=4
 * registration.state_store[11]: store=0x40619E, end=0x4061A5, level=0, width=4
 * registration.state_store[12]: store=0x4061D6, end=0x4061DD, level=6, width=4
 * registration.state_store[13]: store=0x406201, end=0x406208, level=0, width=4
 * registration.state_store[14]: store=0x40623D, end=0x406244, level=0, width=4
 * registration.state_store[15]: store=0x406244, end=0x40624B, level=-1, width=4
 */
void sub_406020(void* arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406290 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x406290, 0x40644B)
 * highir.structured_regions=8, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x409088, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4062A6, remove=0x0
 * registration.scope[0]: finally, enclosing=-1, filter=0x0, handler=0x40642C
 * registration.scope[1]: except, enclosing=0, filter=0x406405, handler=0x40640B
 * registration.scope[2]: except, enclosing=1, filter=0x4063EC, handler=0x4063F2
 * registration.scope[3]: except, enclosing=2, filter=0x4063D3, handler=0x4063D9
 * registration.scope[4]: except, enclosing=3, filter=0x4063A7, handler=0x4063B7
 * registration.scope[5]: except, enclosing=4, filter=0x40637B, handler=0x40638B
 * registration.scope[6]: except, enclosing=5, filter=0x406348, handler=0x40635B
 * registration.scope[7]: except, enclosing=6, filter=0x40630B, handler=0x406335
 * registration.state_store[0]: store=0x4062BD, end=0x4062C4, level=0, width=4
 * registration.state_store[1]: store=0x4062C4, end=0x4062CB, level=1, width=4
 * registration.state_store[2]: store=0x4062CB, end=0x4062D2, level=2, width=4
 * registration.state_store[3]: store=0x4062D2, end=0x4062D9, level=3, width=4
 * registration.state_store[4]: store=0x4062D9, end=0x4062E0, level=4, width=4
 * registration.state_store[5]: store=0x4062E0, end=0x4062E7, level=5, width=4
 * registration.state_store[6]: store=0x4062E7, end=0x4062EE, level=6, width=4
 * registration.state_store[7]: store=0x4062EE, end=0x4062F5, level=7, width=4
 * registration.state_store[8]: store=0x406302, end=0x406309, level=6, width=4
 * registration.state_store[9]: store=0x406338, end=0x40633F, level=6, width=4
 * registration.state_store[10]: store=0x40633F, end=0x406346, level=5, width=4
 * registration.state_store[11]: store=0x40636B, end=0x406372, level=5, width=4
 * registration.state_store[12]: store=0x406372, end=0x406379, level=4, width=4
 * registration.state_store[13]: store=0x40638E, end=0x406395, level=4, width=4
 * registration.state_store[14]: store=0x406397, end=0x40639E, level=4, width=4
 * registration.state_store[15]: store=0x40639E, end=0x4063A5, level=3, width=4
 * registration.state_store[16]: store=0x4063BA, end=0x4063C1, level=3, width=4
 * registration.state_store[17]: store=0x4063C3, end=0x4063CA, level=3, width=4
 * registration.state_store[18]: store=0x4063CA, end=0x4063D1, level=2, width=4
 * registration.state_store[19]: store=0x4063DC, end=0x4063E3, level=2, width=4
 * registration.state_store[20]: store=0x4063E3, end=0x4063EA, level=1, width=4
 * registration.state_store[21]: store=0x4063F5, end=0x4063FC, level=1, width=4
 * registration.state_store[22]: store=0x4063FC, end=0x406403, level=0, width=4
 * registration.state_store[23]: store=0x40640E, end=0x406415, level=0, width=4
 * registration.state_store[24]: store=0x406417, end=0x40641E, level=0, width=4
 * registration.state_store[25]: store=0x40641E, end=0x406425, level=-1, width=4
 */
void sub_406290(void* arg0) {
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
        /* finally handler @ 0x40642C */
        t17_33 = *(uint32_t *)((uint32_t)((uintptr_t)arg0));
        *(int32_t *)((uint32_t)((uintptr_t)arg0)) = t17_33 + 1;
    }
    return;
}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406450 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x406450, 0x4065C0)
 * highir.structured_regions=4, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408F60, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x406466, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x40656F, handler=0x406598
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x406545
 * registration.scope[2]: finally, enclosing=1, filter=0x0, handler=0x406506
 * registration.scope[3]: finally, enclosing=2, filter=0x0, handler=0x4064DD
 * registration.state_store[0]: store=0x40647D, end=0x406484, level=0, width=4
 * registration.state_store[1]: store=0x406484, end=0x40648B, level=1, width=4
 * registration.state_store[2]: store=0x406492, end=0x406499, level=2, width=4
 * registration.state_store[3]: store=0x4064AD, end=0x4064B4, level=3, width=4
 * registration.state_store[4]: store=0x4064C8, end=0x4064CF, level=2, width=4
 * registration.state_store[5]: store=0x4064F1, end=0x4064F8, level=1, width=4
 * registration.state_store[6]: store=0x406530, end=0x406537, level=0, width=4
 * registration.state_store[7]: store=0x406566, end=0x40656D, level=-1, width=4
 * registration.state_store[8]: store=0x4065A8, end=0x4065AF, level=-1, width=4
 */
void sub_406450(void* arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x4065C0 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x4065C0, 0x4068EC)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x408EA8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x4065D6, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x406621, handler=0x406634
 * registration.state_store[0]: store=0x406601, end=0x406608, level=0, width=4
 * registration.state_store[1]: store=0x406618, end=0x40661F, level=-1, width=4
 * registration.state_store[2]: store=0x406640, end=0x406647, level=-1, width=4
 */
int32_t sub_4065C0(void) {
    _Alignas(16) struct frame_4065C0 {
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
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4112] /* "    test79..." */, 0);
    stack_storage.var_m20 = 0;
    __try {
        sub_4058D0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20), (void*)(uintptr_t)(stack_storage.var_m24));
    } __except (sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4128] /* "filter 2..." */, 0), EXCEPTION_EXECUTE_HANDLER) {
        stack_storage.var_m20 = stack_storage.var_m20 + 1;
    }
    if ((int32_t)stack_storage.var_m20 != 3) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4148] /* "failed\n" */, 0);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4140] /* "passed\n" */, 0);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4156] /* "    test80..." */, 0);
    if (sub_4059A0()) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4172] /* "failed\n" */, 0);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4180] /* "passed\n" */, 0);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4188] /* "    test81..." */, 0);
    stack_storage.var_m20 = 0;
    sub_405A70((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 1) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4212] /* "passed\n" */, 0);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4204] /* "failed\n" */, 0);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4220] /* "    test82..." */, 0);
    stack_storage.var_m20 = 1;
    sub_406910((uintptr_t)&stack_storage.var_m20, (void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 0) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4244] /* "passed\n" */, 0);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4236] /* "failed\n" */, 0);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4252] /* "    test83..." */, 0);
    if (sub_405B00()) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4268] /* "failed\n" */, 0);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4276] /* "passed\n" */, 0);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4284] /* "    test84..." */, 0);
    stack_storage.var_m20 = 0;
    sub_405C00((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 2) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4308] /* "passed\n" */, 0);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4300] /* "failed\n" */, 0);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4316] /* "    test85..." */, 0);
    stack_storage.var_m20 = 0;
    sub_405CE0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 7) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4340] /* "passed\n" */, 0);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4332] /* "failed\n" */, 0);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4348] /* "    test86..." */, 0);
    stack_storage.var_m20 = 0;
    sub_405EC0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 4) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4376] /* "passed\n" */, 0);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4364] /* "failed %d\n" */, (int32_t)stack_storage.var_m20);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4384] /* "    test87..." */, 0);
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4400] /* "skipped\n" */, 0);
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4412] /* "    test88..." */, 0);
    stack_storage.var_m20 = 0;
    sub_406290((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 6) {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4440] /* "passed\n" */, 0);
    } else {
        sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4428] /* "failed %d\n" */, (int32_t)stack_storage.var_m20);
    }
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4448] /* "    test89..." */, 0);
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4464] /* "skipped\n" */, 0);
    sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4476] /* "    test90..." */, 0);
    stack_storage.var_m20 = 0;
    sub_406AF0((void*)(uintptr_t)((uintptr_t)&stack_storage.var_m20));
    if ((int32_t)stack_storage.var_m20 == 0) {
        v65 = sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4504] /* "passed\n" */, 0);
        v66 = v65;
    } else {
        v67 = sub_4045F0((uint32_t)(uintptr_t)&g_40A000_bytes.b[4492] /* "failed %d\n" */, (int32_t)stack_storage.var_m20);
        v66 = v67;
    }
    return v66;
}

/* neverd.entry: 0x4068F0 */
_Noreturn void sub_4068F0(int32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406910 */
/* neverd.exception: encoding=x86-scope-table-eh3, status=complete, personality=_except_handler3
 * code=[0x406910, 0x406A40)
 * highir.structured_regions=2, fallback_regions=0
 * registration.handler=0x407C6C, scope_table=0x4090F8, frame_offset=-16, try_level_offset=-4, entry_level=-1, install=0x406926, remove=0x0
 * registration.scope[0]: except, enclosing=-1, filter=0x4069F8, handler=0x4069FE
 * registration.scope[1]: finally, enclosing=0, filter=0x0, handler=0x406961
 * registration.state_store[0]: store=0x40693D, end=0x406944, level=0, width=4
 * registration.state_store[1]: store=0x406944, end=0x40694B, level=1, width=4
 * registration.state_store[2]: store=0x406950, end=0x406957, level=0, width=4
 * registration.state_store[3]: store=0x4069EF, end=0x4069F6, level=-1, width=4
 * registration.state_store[4]: store=0x406A01, end=0x406A08, level=-1, width=4
 */
int32_t sub_406910(int32_t arg0, void* arg1) {extern void Test82(long *); Test82((long *)arg0);return 0;}

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406A40 */
/* neverd.exception: encoding=x86-cxx-funcinfo, status=complete, personality=__CxxFrameHandler3
 * code=[0x406A40, 0x406AE7)
 * highir.structured_regions=0, fallback_regions=2
 * registration.handler=0x407E65, scope_table=0x409110, frame_offset=-12, try_level_offset=-4, entry_level=-1, install=0x406A51, remove=0x0
 * registration.state_store[0]: store=0x406A65, end=0x406A6C, level=0, width=4
 * registration.state_store[1]: store=0x406A9B, end=0x406A9F, level=1, width=1
 * registration.state_store[2]: store=0x406AAA, end=0x406AAE, level=0, width=1
 * registration.state_store[3]: store=0x406ACA, end=0x406AD1, level=-1, width=4
 * cxx.format=fh3, states=2, try_blocks=0, ip_states=0
 * cxx.unwind[0]: to_state=-1, kind=direct, action=0x407E50
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x407E58
 */
int32_t sub_406A40(void);

/* neverd.entry: 0x406AF0 */
int32_t sub_406AF0(void* arg0) {extern void Test90(long *); Test90((long *)arg0);return 0;}

/* neverd.entry: 0x406B10 */
int32_t sub_406B10(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x406B40 */
int32_t sub_406B40(int32_t arg0);

/* neverd.entry: 0x406B58 */
/* neverd.prototype: windows-user-x86: VOID __stdcall RaiseException(DWORD dwExceptionCode, DWORD dwExceptionFlags, DWORD nNumberOfArguments, const ULONG_PTR *lpArguments) */
__attribute__((stdcall)) void RaiseException(DWORD dwExceptionCode, DWORD dwExceptionFlags, DWORD nNumberOfArguments, __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0))* lpArguments);

/* neverd.entry: 0x406B65 */
int32_t sub_406B65(void* arg0, int32_t arg1);

/* neverd.entry: 0x406B88 */
int32_t sub_406B88(void);

/* neverd.entry: 0x406C33 */
int32_t sub_406C33(void);

/* neverd.entry: 0x406C3B */
int32_t sub_406C3B(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x406C57 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x406C57, 0x406DE6)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4075B4, scope_table=0x409168, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x406C5E, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x406D7E, handler=0x406D92
 * registration.state_store[0]: store=0x406CB3, end=0x406CBA, level=-2, width=4
 * registration.state_store[1]: store=0x406D73, end=0x406D7A, level=-2, width=4
 * registration.state_store[2]: store=0x406DA9, end=0x406DB0, level=-2, width=4
 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) int32_t sub_406C57(void);
static int32_t __fastcall neverd_startup_sub_406C57(uint32_t neverd_startup_reg) __asm__("neverd_startup_sub_406C57");
static __attribute__((used, noinline)) int32_t __fastcall neverd_startup_sub_406C57(uint32_t neverd_startup_reg);

/* neverd.entry: 0x406E00 */
int32_t sub_406E00(void* arg0);

/* neverd.entry: 0x406E36 */
int32_t sub_406E36(void);

/* neverd.entry: 0x406E40 */
void sub_406E40(int32_t arg0);

/* neverd.entry: 0x406E4E */
int32_t sub_406E4E(void* arg0, int32_t arg1);

/* neverd.entry: 0x406E92 */
int32_t sub_406E92(void* arg0);

/* neverd.entry: 0x406ECD */
int32_t sub_406ECD(void);

/* neverd.entry: 0x406F64 */
int32_t sub_406F64(int32_t arg0, int32_t arg1, int32_t arg2, void* arg3, int32_t arg4, int32_t arg5);

/* neverd.entry: 0x406FC8 */
int8_t sub_406FC8(int32_t arg0);

/* neverd.entry: 0x407001 */
int8_t sub_407001(int32_t arg0);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x407088 */
/* neverd.exception: encoding=x86-scope-table-eh4, status=complete, personality=_except_handler4
 * code=[0x407088, 0x40711C)
 * highir.structured_regions=1, fallback_regions=0
 * registration.handler=0x4075B4, scope_table=0x409188, frame_offset=-16, try_level_offset=-4, entry_level=-2, install=0x40708F, remove=0x0
 * registration.scope[0]: except, enclosing=-2, filter=0x4070ED, handler=0x407100
 * registration.state_store[0]: store=0x4070E2, end=0x4070E9, level=-2, width=4
 * registration.state_store[1]: store=0x407103, end=0x40710A, level=-2, width=4
 */
int8_t sub_407088(int32_t arg0);

/* neverd.entry: 0x40711C */
int32_t sub_40711C(int32_t arg0);

/* neverd.entry: 0x407139 */
int8_t sub_407139(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407161 */
int32_t sub_407161(int32_t arg0);

/* neverd.entry: 0x40718E */
int32_t sub_40718E(int32_t arg0);

/* neverd.entry: 0x4071B1 */
int32_t sub_4071B1(int32_t arg0);

/* neverd.entry: 0x4071C6 */
int32_t sub_4071C6(void);

/* neverd.entry: 0x407213 */
void sub_407213(void);

/* neverd.entry: 0x40725E */
int32_t sub_40725E(void);

/* neverd.entry: 0x407261 */
int32_t sub_407261(void);

/* neverd.entry: 0x407265 */
int32_t sub_407265(void);

/* neverd.entry: 0x407268 */
int32_t sub_407268(void);

/* neverd.entry: 0x40726E */
int32_t sub_40726E(void);

/* neverd.entry: 0x407271 */
int32_t sub_407271(void);

/* neverd.entry: 0x407274 */
void sub_407274(void);

/* neverd.entry: 0x40728C */
int8_t sub_40728C(void);

/* neverd.entry: 0x40728F */
int32_t sub_40728F(void);

/* neverd.entry: 0x4072B0 */
void sub_4072B0(void);

/* neverd.entry: 0x4072B3 */
void sub_4072B3(void);

/* neverd.entry: 0x4072B6 */
int32_t sub_4072B6(void);

/* neverd.entry: 0x4072BC */
int32_t sub_4072BC(void);

/* neverd.entry: 0x4072D9 */
int32_t sub_4072D9(void);

/* neverd.entry: 0x4072E5 */
int32_t sub_4072E5(void);

/* neverd.entry: 0x4072EB */
int32_t sub_4072EB(void);

/* neverd.entry: 0x4072F1 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((naked)) int32_t sub_4072F1(int32_t arg0);

/* neverd.entry: 0x40740C */
int32_t sub_40740C(void);

/* neverd.entry: 0x40743D */
int32_t sub_40743D(void);

/* neverd.entry: 0x407442 */
int32_t sub_407442(void);

/* neverd.entry: 0x407445 */
int32_t sub_407445(void);

/* neverd.entry: 0x407488 */
int32_t sub_407488(void);

/* neverd.entry: 0x407494 */
int32_t sub_407494(void);

/* neverd.entry: 0x407497 */
int32_t sub_407497(void* arg0);

/* neverd.entry: 0x4074ED */
void sub_4074ED(void);

/* neverd.entry: 0x4074F5 */
void sub_4074F5(void);

/* neverd.entry: 0x407521 */
void sub_407521(void);

/* neverd.entry: 0x407550 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,naked)) static void neverd_cookie4_sub_407550(void);
__attribute__((used,naked)) static uint32_t neverd_handler4_sub_407550(uint32_t record, uint32_t frame, uint32_t context, uint32_t dispatcher);
__attribute__((naked)) int32_t sub_407550(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x4075A0 */
void sub_4075A0(void);

/* neverd.entry: 0x4075B4 */
int32_t sub_4075B4(int32_t arg0, void* arg1, int32_t arg2, int32_t arg3, int32_t arg4);

/* neverd.entry: 0x4075E3 */
void sub_4075E3(void);

/* neverd.entry: 0x4075E6 */
int32_t sub_4075E6(void* arg0);

/* neverd.entry: 0x4075F0 */
int32_t sub_4075F0(void* arg0);

/* neverd.entry: 0x4075FA */
int32_t sub_4075FA(int32_t arg0);

/* neverd.entry: 0x407615 */
int32_t sub_407615(int32_t arg0);

/* neverd.entry: 0x407637 */
int32_t sub_407637(int32_t arg0);

/* neverd.entry: 0x407670 */
int32_t sub_407670(int32_t arg0);

/* neverd.entry: 0x40768B */
int32_t sub_40768B(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x4076B8 */
int32_t sub_4076B8(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x4076EC */
int32_t sub_4076EC(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x407720 */
int32_t sub_407720(void);

/* neverd.entry: 0x407738 */
int32_t sub_407738(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x407764 */
void sub_407764(int32_t arg0);

/* neverd.entry: 0x407769 */
__attribute__((target("xsave")))
int32_t sub_407769(void);

/* neverd.entry: 0x40793A */
int32_t sub_40793A(void);

/* neverd.entry: 0x407946 */
void sub_407946(int32_t arg0);

/* neverd.entry: 0x407954 */
int32_t sub_407954(int32_t arg0);

/* neverd.entry: 0x40797C */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_40797C(const uint32_t *saved);
__attribute__((naked)) int32_t sub_40797C(void);

/* neverd.entry: 0x407A76 */
int32_t sub_407A76(void);

/* neverd.entry: 0x407A82 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_407A82(const uint32_t *saved);
__attribute__((naked)) int32_t sub_407A82(int32_t arg0);

/* neverd.entry: 0x407B51 */
#if !defined(__i386__) || !defined(_WIN32)

#endif
__attribute__((used,noinline,cdecl)) static uint32_t neverd_context_sub_407B51(const uint32_t *saved);
__attribute__((naked)) int32_t sub_407B51(int32_t arg0, int32_t arg1, void* arg2);

/* neverd.entry: 0x407C66 */
_Noreturn void sub_407C66(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407C6C */
int32_t sub_407C6C(void);

/* neverd.entry: 0x407C72 */
int32_t sub_407C72(void);

/* neverd.entry: 0x407C78 */
int32_t sub_407C78(void) {
    return (int32_t)_seh_longjmp_unwind();
}

/* neverd.entry: 0x407C7E */
/* sub_407C7E jumps to the import _setjmp3 through _imp___setjmp3,
   which receives every argument passed here, the variadic ones too.
   C cannot pass those on: the stub is the import, and a call to it
   is a call to _setjmp3. */

/* neverd.entry: 0x407C84 */
_Noreturn void sub_407C84(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407C8A */
int32_t sub_407C8A(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

/* neverd.entry: 0x407C90 */
int32_t sub_407C90(void);

/* neverd.entry: 0x407C96 */
void sub_407C96(int32_t arg0);

/* neverd.entry: 0x407C9C */
int32_t sub_407C9C(void);

/* neverd.entry: 0x407CA2 */
int32_t sub_407CA2(void);

/* neverd.entry: 0x407CA8 */
int32_t sub_407CA8(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x407CAE */
int32_t sub_407CAE(void);

/* neverd.entry: 0x407CB4 */
int32_t sub_407CB4(int32_t arg0);

/* neverd.entry: 0x407CBA */
int32_t sub_407CBA(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5);

/* neverd.entry: 0x407CC0 */
int32_t sub_407CC0(int32_t arg0, int32_t arg1, int32_t arg2);

/* neverd.entry: 0x407CC6 */
double sub_407CC6(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407CCC */
double sub_407CCC(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407CD2 */
int32_t sub_407CD2(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407CD8 */
void sub_407CD8(int32_t arg0);

/* neverd.entry: 0x407CDE */
void sub_407CDE(int32_t arg0);

/* neverd.entry: 0x407CE4 */
int32_t sub_407CE4(int32_t arg0);

/* neverd.entry: 0x407CEA */
int32_t sub_407CEA(void);

/* neverd.entry: 0x407CF0 */
int32_t sub_407CF0(void);

/* neverd.entry: 0x407CF6 */
void sub_407CF6(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407CFC */
int32_t sub_407CFC(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407D02 */
_Noreturn void sub_407D02(int32_t arg0);

/* neverd.entry: 0x407D08 */
_Noreturn void sub_407D08(int32_t arg0);

/* neverd.entry: 0x407D0E */
int32_t sub_407D0E(int32_t arg0);

/* neverd.entry: 0x407D14 */
int32_t sub_407D14(void);

/* neverd.entry: 0x407D1A */
int32_t sub_407D1A(void);

/* neverd.entry: 0x407D20 */
void sub_407D20(void);

/* neverd.entry: 0x407D26 */
void sub_407D26(void);

/* neverd.entry: 0x407D2C */
void sub_407D2C(int32_t arg0);

/* neverd.entry: 0x407D32 */
int32_t sub_407D32(int32_t arg0);

/* neverd.entry: 0x407D38 */
int32_t sub_407D38(int32_t arg0);

/* neverd.entry: 0x407D3E */
int32_t sub_407D3E(void);

/* neverd.entry: 0x407D44 */
int32_t sub_407D44(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407D4A */
int32_t sub_407D4A(int32_t arg0);

/* neverd.entry: 0x407D50 */
int32_t sub_407D50(int32_t arg0, int32_t arg1);

/* neverd.entry: 0x407D56 */
int32_t sub_407D56(int32_t arg0);

/* neverd.entry: 0x407D5C */
int32_t sub_407D5C(int32_t arg0);

/* neverd.entry: 0x407D62 */
int32_t sub_407D62(int32_t arg0);

/* neverd.entry: 0x407D68 */
_Noreturn void sub_407D68(void);

/* neverd.entry: 0x407D6E */
void sub_407D6E(int32_t arg0);

/* neverd.entry: 0x407D74 */
/* neverd.prototype: windows-user-x86: WINBOOL __stdcall QueryPerformanceCounter(LARGE_INTEGER *lpPerformanceCount) */
__attribute__((stdcall)) WINBOOL QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);

/* neverd.entry: 0x407D7A */
/* neverd.prototype: windows-user-x86: DWORD __stdcall GetCurrentProcessId(void) */
__attribute__((stdcall)) DWORD GetCurrentProcessId(void);

/* neverd.entry: 0x407D80 */
/* neverd.prototype: windows-user-x86: DWORD __stdcall GetCurrentThreadId(void) */
__attribute__((stdcall)) DWORD GetCurrentThreadId(void);

/* neverd.entry: 0x407D86 */
/* neverd.prototype: windows-user-x86: VOID __stdcall GetSystemTimeAsFileTime(LPFILETIME lpSystemTimeAsFileTime) */
__attribute__((stdcall)) void GetSystemTimeAsFileTime(LPFILETIME lpSystemTimeAsFileTime);

/* neverd.entry: 0x407D8C */
/* neverd.prototype: windows-user-x86: VOID __stdcall InitializeSListHead(PSLIST_HEADER ListHead) */
__attribute__((stdcall)) void InitializeSListHead(PSLIST_HEADER ListHead);

/* neverd.entry: 0x407D92 */
/* neverd.prototype: windows-user-x86: WINBOOL __stdcall IsDebuggerPresent(void) */
__attribute__((stdcall)) WINBOOL IsDebuggerPresent(void);

/* neverd.entry: 0x407D98 */
/* neverd.prototype: windows-user-x86: LONG __stdcall UnhandledExceptionFilter(struct _EXCEPTION_POINTERS *ExceptionInfo) */
__attribute__((stdcall)) __typeof__(__builtin_choose_expr(sizeof(long) == 4, (long)0, (int32_t)0)) UnhandledExceptionFilter(struct _EXCEPTION_POINTERS* ExceptionInfo);

/* neverd.entry: 0x407D9E */
/* neverd.prototype: windows-user-x86: LPTOP_LEVEL_EXCEPTION_FILTER __stdcall SetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER lpTopLevelExceptionFilter) */
__attribute__((stdcall)) LPTOP_LEVEL_EXCEPTION_FILTER SetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER lpTopLevelExceptionFilter);

/* neverd.entry: 0x407DA4 */
/* neverd.prototype: windows-user-x86: VOID __stdcall GetStartupInfoW(LPSTARTUPINFOW lpStartupInfo) */
__attribute__((stdcall)) void GetStartupInfoW(LPSTARTUPINFOW lpStartupInfo);

/* neverd.entry: 0x407DAA */
/* neverd.prototype: windows-user-x86: WINBOOL __stdcall IsProcessorFeaturePresent(DWORD ProcessorFeature) */
__attribute__((stdcall)) WINBOOL IsProcessorFeaturePresent(DWORD ProcessorFeature);

/* neverd.entry: 0x407DB0 */
/* neverd.prototype: windows-user-x86: HMODULE __stdcall GetModuleHandleW(LPCWSTR lpModuleName) */
__attribute__((stdcall)) HMODULE GetModuleHandleW(LPCWSTR lpModuleName);

/* neverd.entry: 0x407DB6 */
/* neverd.prototype: windows-user-x86: HANDLE __stdcall GetCurrentProcess(void) */
__attribute__((stdcall)) HANDLE GetCurrentProcess(void);

/* neverd.entry: 0x407DBC */
/* neverd.prototype: windows-user-x86: WINBOOL __stdcall TerminateProcess(HANDLE hProcess, UINT uExitCode) */
__attribute__((stdcall)) WINBOOL TerminateProcess(HANDLE hProcess, uint32_t uExitCode);

/* neverd.entry: 0x407DC2 */
int8_t sub_407DC2(void);

/* neverd.entry: 0x407DC5 */
int8_t sub_407DC5(void);

/* neverd.entry: 0x407DC8 */
int8_t sub_407DC8(void);

/* neverd.entry: 0x407DCB */
int8_t sub_407DCB(void);

/* neverd.entry: 0x407DCE */
int8_t sub_407DCE(void);

/* neverd.entry: 0x407DD1 */
int32_t sub_407DD1(void);

/* neverd.entry: 0x407DD4 */
int32_t sub_407DD4(int32_t arg0, int32_t arg1);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x407E50 */
void sub_407E50(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x407E58 */
void sub_407E58(void);

/* neverd.analysis-only: tentative control flow or deferred native state proof; not binary-output evidence. */
/* neverd.entry: 0x407E65 */
int32_t sub_407E65(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3);

int _fltused;
void mainCRTStartup(void) {  unsigned val=sub_401580();fflush(0);ExitProcess(val); }
