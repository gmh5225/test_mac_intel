#define _GNU_SOURCE
#include <dlfcn.h>
#include <link.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

struct site { uintptr_t pc; unsigned long long calls, bytes; };
static struct site table[2048];
static int timing, edges;
static uintptr_t lo, hi;
static size_t (*nextlen)(const char *);
static clock_t (*nextclock)(void);
static int main_text(struct dl_phdr_info *info, size_t size, void *context)
{
    (void)size; (void)context;
    if (info->dlpi_name && info->dlpi_name[0]) return 0;
    for (unsigned i=0;i<info->dlpi_phnum;i++) {
        const ElfW(Phdr) *seg=&info->dlpi_phdr[i];
        if (seg->p_type==PT_LOAD && (seg->p_flags&PF_X)) {
            if (hi) _exit(81);
            lo=info->dlpi_addr+seg->p_vaddr; hi=lo+seg->p_memsz;
        }
    }
    return 1;
}
__attribute__((constructor)) static void setup(void)
{
    nextlen=dlsym(RTLD_NEXT,"strlen"); nextclock=dlsym(RTLD_NEXT,"clock");
    dl_iterate_phdr(main_text,NULL);
    if (!hi || !nextlen || !nextclock) _exit(82);
}
clock_t clock(void)
{
    if (!nextclock) _exit(83);
    clock_t val=nextclock();
    if (++edges>2) _exit(84);
    timing=edges==1;
    return val;
}
size_t strlen(const char *s)
{
    if (!nextlen) {
        const volatile char *p=s;
        while (*p) ++p;
        return p-(const volatile char *)s;
    }
    size_t n=nextlen(s);
    if (timing) {
        uintptr_t pc=(uintptr_t)__builtin_return_address(0)-1;
        if (pc<lo || pc>=hi) pc=1;
        for (unsigned i=0;i<2048;i++) {
            struct site *v=&table[((pc>>2)+i)&2047];
            if (!v->pc || v->pc==pc) { v->pc=pc; ++v->calls; v->bytes+=n; return n; }
        }
        _exit(85);
    }
    return n;
}
__attribute__((destructor)) static void done(void)
{
    if (edges!=2) _exit(86);
    FILE *out=fopen(getenv("DECODER_LENGTH_SITES"),"w");
    if (!out) _exit(87);
    for (unsigned i=0;i<2048;i++) if (table[i].pc)
        fprintf(out,"%" PRIxPTR " %llu %llu\n",table[i].pc,table[i].calls,table[i].bytes);
    if (fclose(out)) _exit(88);
}

