#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum { Copy, Move, Clear, Length, Kinds };
static const char *const names[Kinds] = { "memcpy", "memmove", "memset", "strlen" };
enum { Sites = 8192, Buckets = 42 };
struct counts {
    uintptr_t pc;
    unsigned kind;
    uint64_t calls, bytes;
    uint64_t hist[Buckets];
};
static struct counts sites[Sites];
static unsigned clocks;
static _Thread_local int active;

static void record(unsigned kind, uintptr_t pc, size_t n)
{
    unsigned at = (unsigned)(((pc >> 4) ^ pc ^ (kind * 2654435761U)) & (Sites - 1));
    for (unsigned tries = 0; tries < Sites; ++tries) {
        struct counts *s = &sites[at];
        if (!s->pc || (s->pc == pc && s->kind == kind)) {
            s->pc = pc;
            s->kind = kind;
            ++s->calls;
            s->bytes += n;
            unsigned bucket = n <= 32 ? (unsigned)n : 33 + (unsigned)(63 - __builtin_clzll(n)) - 5;
            if (bucket >= Buckets) bucket = Buckets - 1;
            ++s->hist[bucket];
            return;
        }
        at = (at + 1) & (Sites - 1);
    }
    abort();
}
void *__real_memcpy(void *, const void *, size_t);
void *__real_memmove(void *, const void *, size_t);
void *__real_memset(void *, int, size_t);
size_t __real_strlen(const char *);
clock_t __real_clock(void);
#define PC ((uintptr_t)__builtin_extract_return_addr(__builtin_return_address(0)) - 1)
void *__wrap_memcpy(void *out, const void *in, size_t n)
{
    if (active) record(Copy, PC, n);
    return __real_memcpy(out, in, n);
}
void *__wrap_memmove(void *out, const void *in, size_t n)
{
    if (active) record(Move, PC, n);
    return __real_memmove(out, in, n);
}
void *__wrap_memset(void *out, int value, size_t n)
{
    if (active) record(Clear, PC, n);
    return __real_memset(out, value, n);
}
size_t __wrap_strlen(const char *s)
{
    size_t n = __real_strlen(s);
    if (active) record(Length, PC, n);
    return n;
}
clock_t __wrap_clock(void)
{
    if (++clocks == 2) active = 0;
    clock_t t = __real_clock();
    if (clocks == 1) active = 1;
    else if (clocks != 2) abort();
    return t;
}
__attribute__((destructor)) static void finish(void)
{
    if (clocks != 2 || active) abort();
    FILE *f = fopen(getenv("CAPSTONE_COPY_CALLS"), "w");
    if (!f) abort();
    for (unsigned i = 0; i < Sites; ++i) {
        const struct counts *s = &sites[i];
        if (!s->pc) continue;
        fprintf(f,"%" PRIxPTR " %s %" PRIu64 " %" PRIu64,s->pc,names[s->kind],s->calls,s->bytes);
        for (unsigned j = 0; j < Buckets; ++j)
            if (s->hist[j]) fprintf(f," %u=%" PRIu64,j,s->hist[j]);
        fputc('\n',f);
    }
    if (fclose(f)) abort();
}
