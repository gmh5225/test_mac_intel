#define _GNU_SOURCE
#include <dlfcn.h>
#include <link.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

struct site {
    uintptr_t pc;
    size_t length;
    unsigned char value;
    unsigned long long calls;
};
static struct site sites[8192];
static uintptr_t first, limit;
static int active, edges;
static void *(*original_memset)(void *, int, size_t);
static clock_t (*original_clock)(void);

static int executable_segment(struct dl_phdr_info *obj, size_t ignored, void *unused)
{
    (void)ignored;
    (void)unused;
    if (obj->dlpi_name && obj->dlpi_name[0])
        return 0;
    for (unsigned i=0; i<obj->dlpi_phnum; ++i) {
        const ElfW(Phdr) *segment = obj->dlpi_phdr+i;
        if (segment->p_type==PT_LOAD && (segment->p_flags&PF_X)) {
            if (limit) _exit(81);
            first = obj->dlpi_addr+segment->p_vaddr;
            limit = first+segment->p_memsz;
        }
    }
    return 1;
}

__attribute__((constructor)) static void setup(void)
{
    original_memset=dlsym(RTLD_NEXT,"memset");
    original_clock=dlsym(RTLD_NEXT,"clock");
    dl_iterate_phdr(executable_segment,NULL);
    if (!original_memset || !original_clock || !limit)
        _exit(82);
}

clock_t clock(void)
{
    if (!original_clock) _exit(83);
    clock_t result=original_clock();
    if (++edges>2) _exit(84);
    active=(edges==1);
    return result;
}

void *memset(void *dest, int value, size_t length)
{
    if (!original_memset) {
        volatile unsigned char *p=dest;
        for (size_t i=0; i<length; ++i) p[i]=(unsigned char)value;
        return dest;
    }
    if (active) {
        uintptr_t pc=(uintptr_t)__builtin_return_address(0)-1;
        if (pc<first || pc>=limit) pc=1;
        unsigned char byte=(unsigned char)value;
        for (size_t i=0; i<8192; ++i) {
            struct site *s=&sites[((pc>>2)+length+byte+i)&8191];
            if (!s->pc || (s->pc==pc && s->length==length && s->value==byte)) {
                s->pc=pc;
                s->length=length;
                s->value=byte;
                ++s->calls;
                return original_memset(dest,value,length);
            }
        }
        _exit(85);
    }
    return original_memset(dest,value,length);
}

__attribute__((destructor)) static void report(void)
{
    if (edges!=2) _exit(86);
    FILE *out=fopen(getenv("DECODER_ZERO_SITES"),"w");
    if (!out) _exit(87);
    for (size_t i=0; i<8192; ++i)
        if (sites[i].pc)
            fprintf(out,"%" PRIxPTR " %zu %u %llu\n",sites[i].pc,sites[i].length,sites[i].value,sites[i].calls);
    if (fclose(out)) _exit(88);
}
