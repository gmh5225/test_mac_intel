#define _POSIX_C_SOURCE 200809L
#include <capstone/capstone.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

static unsigned aligned_calls, fail_aligned, watched, allocs, frees, fail_at;
#ifndef LOCAL_RENAME
extern int __real_posix_memalign(void **, size_t, size_t);
#define observe_posix_memalign __wrap_posix_memalign
#else
#define __real_posix_memalign posix_memalign
#endif
int observe_posix_memalign(void **p, size_t align, size_t n)
{
    ++aligned_calls;
    if (align != 64 || n != sizeof(cs_detail)) abort();
    return fail_aligned ? ENOMEM : __real_posix_memalign(p, align, n);
}
static void *checked_malloc(size_t n)
{
    if (watched && ++allocs == fail_at) return NULL;
    return malloc(n);
}
static void checked_free(void *p)
{
    if (watched && p) ++frees;
    free(p);
}

int main(int argc, char **argv)
{
    if (argc != 2) return 2;
    unsigned enabled = (unsigned)atoi(argv[1]);
    csh h = 0;
    if (cs_open(CS_ARCH_X86, CS_MODE_64, &h) ||
        cs_option(h, CS_OPT_DETAIL, CS_OPT_ON)) return 3;
    cs_insn *items[64];
    for (size_t i=0; i<64; ++i) {
        items[i] = cs_malloc(h);
        if (!items[i] || !items[i]->detail ||
            (enabled && (uintptr_t)items[i]->detail % 64)) return 4;
        memset(items[i]->detail, 0x49, sizeof(*items[i]->detail));
        static const uint8_t bytes[] = {0x48,0x89,0xc3};
        const uint8_t *cursor=bytes;
        size_t left=sizeof(bytes);
        uint64_t ip=0x1000;
        if (!cs_disasm_iter(h,&cursor,&left,&ip,items[i]) || left ||
            items[i]->detail->x86.op_count != 2) return 5;
    }
    for (size_t i=64; i--;) cs_free(items[i],1);
    if (aligned_calls != enabled*64) return 6;
    if (enabled) {
        fail_aligned=1;
        if (cs_malloc(h) || cs_errno(h)!=CS_ERR_MEM) return 7;
        fail_aligned=0;
    }
    if (cs_close(&h)!=CS_ERR_OK) return 8;
    cs_opt_mem callbacks={checked_malloc,calloc,realloc,checked_free,vsnprintf};
    if (cs_option(0,CS_OPT_MEM,(size_t)&callbacks) ||
        cs_open(CS_ARCH_X86,CS_MODE_32,&h)) return 9;
    unsigned before=aligned_calls;
    for (unsigned detail=0; detail<2; ++detail) {
        if (cs_option(h,CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF)) return 10;
        unsigned total=detail+1;
        for (unsigned fail=0; fail<=total; ++fail) {
            allocs=frees=0; fail_at=fail; watched=1;
            cs_insn *op=cs_malloc(h);
            if (fail) {
                if (op || cs_errno(h)!=CS_ERR_MEM || allocs!=fail || frees!=fail-1) return 11;
            } else {
                if (!op || (op->detail!=NULL)!=detail || allocs!=total) return 12;
                cs_free(op,1);
                if (frees!=total) return 13;
            }
            watched=0;
        }
    }
    if (cs_close(&h) || aligned_calls!=before) return 14;
    printf("%u 64 5\n",enabled);
    return 0;
}
