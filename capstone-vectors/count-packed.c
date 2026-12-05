#include <stdio.h>
#include <inttypes.h>
#include <capstone/capstone.h>
static uint64_t calls;
uint32_t __real_X86_readPackedScanRecord(cs_mode, const uint8_t *, size_t);
uint32_t __wrap_X86_readPackedScanRecord(cs_mode mode, const uint8_t *code, size_t len)
{
    ++calls;
    return __real_X86_readPackedScanRecord(mode, code, len);
}
__attribute__((destructor)) static void report_count(void)
{
    fprintf(stderr, "%" PRIu64 "\n", calls);
}
