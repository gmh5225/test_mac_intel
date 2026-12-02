#include <stdint.h>

extern uint64_t consume_four(uint64_t x, uint64_t y, uint64_t z, uint64_t fourth);
/* External Win64 integer calls with no recorded parameter types. */
#if defined(__cplusplus) || (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L)
#define __NEVERD_WIN64_OPEN(result, name) extern result name(...)
#elif defined(__clang__)
#define __NEVERD_WIN64_OPEN(result, name) extern result name(...) __attribute__((overloadable, enable_if(1, "")))
#elif defined(__GNUC__) && __GNUC__ >= 13
#define __NEVERD_WIN64_OPEN(result, name) __extension__ extern __typeof__(*(result (*)(...))0) name
#else
#define __NEVERD_WIN64_OPEN(result, name) extern result name()
#endif
#define __NEVERD_WIN64_STR_INNER(x) #x
#define __NEVERD_WIN64_STR(x) __NEVERD_WIN64_STR_INNER(x)
__NEVERD_WIN64_OPEN(int64_t, read_cpu_leaf) __asm__(__NEVERD_WIN64_STR(__USER_LABEL_PREFIX__) "read_cpu_leaf");
#undef __NEVERD_WIN64_STR
#undef __NEVERD_WIN64_STR_INNER
#undef __NEVERD_WIN64_OPEN

/* neverd.entry: 0x140001000 */
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=none
 * code=[0x140001000, 0x14000101A), unwind=0x1400020F8
 * highir.structured_regions=0, fallback_regions=0
 */
int64_t forward_4(int64_t arg0, int64_t arg1, int64_t arg2, int64_t arg3) {
    read_cpu_leaf();
    return consume_four(0, 0, 0, arg3);
}
