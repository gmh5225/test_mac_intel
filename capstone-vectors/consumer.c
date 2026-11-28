#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Same ABI and same indirect call for both libraries. The output policy is
 * selected once before scanning any bytes. No code in either decoder changes. */
typedef uint64_t (*consumer)(const unsigned char *, const unsigned char *, size_t);
static uint64_t original(const unsigned char *a, const unsigned char *b, size_t n)
{
    if (!b)
        return n + (n ? a[n - 1] : 0);
    size_t m = strlen((const char *)a);
    n = strlen((const char *)b);
    return m + (m ? a[m - 1] : 0) + n + (n ? b[n - 1] : 0);
}
static uint64_t emitted(const unsigned char *a, const unsigned char *b, size_t n)
{
    __asm__ volatile("" : : "r"(a), "r"(b), "r"(n) : "memory");
    return 0;
}
static uint64_t count, hash = UINT64_C(14695981039346656037);
static consumer policy;
consumer observe_output;
static void fingerprint(const unsigned char *s, size_t n)
{
    hash = (hash ^ n) * UINT64_C(1099511628211);
    for (size_t i = 0; i < n; ++i)
        hash = (hash ^ s[i]) * UINT64_C(1099511628211);
}
static uint64_t audited(const unsigned char *a, const unsigned char *b, size_t n)
{
    ++count;
    if (b) {
        fingerprint(a, strlen((const char *)a));
        fingerprint(b, strlen((const char *)b));
    } else {
        fingerprint(a, n);
    }
    return policy(a, b, n);
}
static void report(void)
{
    fprintf(stderr, "text-records %llu %llu\n", (unsigned long long)count,
            (unsigned long long)hash);
}
void choose_observer(int consume, int check)
{
    policy = consume ? original : emitted;
    observe_output = check ? audited : policy;
    if (check)
        atexit(report);
}
