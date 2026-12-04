#include <stddef.h>
#include <stdint.h>

/* The buffer escapes both callers at the same separately compiled boundary.
 * The null-pointer control uses this exact function and the same lengths. */
void observe_text(const char *first, size_t n, const char *second, size_t m)
{
    __asm__ volatile("" : : "r"(first), "r"(n), "r"(second), "r"(m) : "memory");
}

static uint64_t add_bytes(uint64_t hash, const char *s, size_t n)
{
    for (size_t i = 0; i < n; ++i)
        hash = (hash ^ (unsigned char)s[i]) * UINT64_C(1099511628211);
    return hash;
}

uint64_t digest_text(const char *first, size_t n, const char *second, size_t m)
{
    uint64_t hash = add_bytes(UINT64_C(14695981039346656037), first, n);
    if (m) {
        hash = (hash ^ ' ') * UINT64_C(1099511628211);
        hash = add_bytes(hash, second, m);
    }
    return hash;
}

#ifdef OBSERVER_TEST
int main(void)
{
    observe_text(NULL, 3, NULL, 3);
    observe_text("mov", 3, "rax", 3);
    return digest_text("mov", 3, "rax", 3) != digest_text("mov rax", 7, NULL, 0) ||
           digest_text("mov", 3, "rax", 3) == digest_text("mxv rax", 7, NULL, 0) ||
           digest_text("nop", 3, "", 0) != UINT64_C(2403464356601698430);
}
#endif
