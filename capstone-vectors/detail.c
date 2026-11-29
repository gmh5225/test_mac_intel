#include <stddef.h>
#define _POSIX_C_SOURCE 200112L
#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The benchmark has one live iterator record. Move only its detail storage,
 * restore ownership before calling the library's real deallocator. */
extern cs_insn *__real_cs_malloc(csh);
extern void __real_cs_free(cs_insn *, size_t);
static cs_insn *record;
static cs_detail *usual;
static void *allocation;
static unsigned alternative, tracing;
static unsigned long long visited, replaced;
extern void *__real_memset(void *,int,size_t);
enum { x86_detail_size = offsetof(cs_detail, x86) + sizeof(cs_x86) };

__attribute__((noinline)) void measured_clear_detail(void *p)
{
    __builtin_memset_inline(p, 0, x86_detail_size);
}

void *__wrap_memset(void *p, int c, size_t n)
{
    if (record && p == record->detail && c == 0 && n == x86_detail_size) {
        if (tracing) {
            ++visited;
            replaced += alternative;
        }
        if (alternative) {
            measured_clear_detail(p);
            return p;
        }
    }
    return __real_memset(p, c, n);
}


cs_insn *__wrap_cs_malloc(csh handle)
{
    cs_insn *insn = __real_cs_malloc(handle);
    const char *choice = getenv("DETAIL_POSITION");
    if (!choice || !insn || !insn->detail || record || allocation) abort();
    const char *kind = getenv("CLEAR_KIND");
    if (!kind || (kind[0] != '0' && kind[0] != '1') || kind[1]) abort();
    alternative = kind[0] == '1';
    tracing = getenv("DETAIL_TRACE") != NULL;
    int offset = atoi(choice);
    if (offset < -1 || offset > 96 || (offset >= 0 && offset % 16)) abort();
    if (posix_memalign(&allocation, 128, sizeof(cs_detail) + 128)) abort();
    record = insn;
    usual = insn->detail;
    if (offset >= 0) {
        insn->detail = (cs_detail *)((char *)allocation + offset);
        memcpy(insn->detail, usual, sizeof(*usual));
    }
    if (getenv("DETAIL_TRACE"))
        fprintf(stderr, "%" PRIuPTR " %" PRIuPTR " %" PRIuPTR " %" PRIuPTR " %" PRIuPTR "\n",
                (uintptr_t)handle, (uintptr_t)insn, (uintptr_t)usual,
                (uintptr_t)allocation, (uintptr_t)insn->detail);
    return insn;
}

void __wrap_cs_free(cs_insn *insn, size_t count)
{
    if (insn != record || count != 1 || !allocation) abort();
    if (tracing)
        fprintf(stderr,"%llu %llu\n",visited,replaced);
    insn->detail = usual;
    free(allocation);
    record = NULL;
    allocation = NULL;
    __real_cs_free(insn, count);
}
